// [Alien pure view (rust) | 190 fns, 0 structs | 2 effectful]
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

/// Keep the scaffolding readiness query until all SIMD128 lowering has moved to this shard.
pub fn xa_be_wasm_vec_ready_p() -> Val {
    None
}

/// Select the exact fused helper at the AIR precision; subtraction is a distinct operation, not a negation.
// local
fn xa_be_wasm_fma_helper(f32p: Val, sub_p: Val) -> Val {
    if al_truthy(&(sub_p)) {
        if al_truthy(&(f32p)) {
            "rt_fmsub_soft_f32"
        } else {
            "rt_fmsub_soft_f64"
        }
    } else if al_truthy(&(f32p)) {
        "rt_fma_soft_f32"
    } else {
        "rt_fma_soft_f64"
    }
}

/// Lower scalar fused add or c - a*b without an intermediate floating-point operation or width change.
pub fn xa_be_wasm_emit_fma(ins: Val, sub_p: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let d = head(xa_air_inst_dsts(ins));
    let f32p = (xa_be_wasm_tyname(xa_air_v_dst_type(d)) == "f32");
    let vt = (if al_truthy(&(f32p)) { 125 } else { 124 });
    let r = xa_be_wasm_ops(xa_air_inst_args(ins), vec![vt, vt, vt], fx, mc, acc);
    let a = xa_obj_wasm_call(xa_be_wasm_fidx(xa_be_wasm_fma_helper(f32p, sub_p), tail(r)), head(r));
    cons(xa_be_wasm_set(xa_air_v_dst_name(d), vt, fx, a), tail(r))
}

/// Map both FP16 shapes to the same exact bit-conversion ABI.
// local
fn xa_be_wasm_f16_helper(widen_p: Val) -> Val {
    if al_truthy(&(widen_p)) {
        "rt_f16_to_f32"
    } else {
        "rt_f32_to_f16"
    }
}

/// Convert a raw half word or a binary32 value without routing through binary64.
pub fn xa_be_wasm_emit_f16(ins: Val, widen_p: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let d = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
    let r = xa_be_wasm_op(
        head(xa_air_inst_args(ins)),
        (if al_truthy(&(widen_p)) { 126 } else { 125 }),
        None,
        fx,
        mc,
        acc
    );
    let a = xa_obj_wasm_call(xa_be_wasm_fidx(xa_be_wasm_f16_helper(widen_p), tail(r)), head(r));
    cons(xa_be_wasm_set(d, (if al_truthy(&(widen_p)) { 125 } else { 126 }), fx, a), tail(r))
}

/// Push one native-width lane without promoting f32 or altering its bit pattern.
// local
fn xa_be_wasm_lane(op: Val, code: Val, k: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r = xa_be_wasm_op(op, 123, None, fx, mc, acc);
    cons(xa_obj_wasm_simd_lane(code, k, head(r)), tail(r))
}

/// Rebuild a fused float vector by applying the exact scalar helper independently to each lane.
// local
fn xa_be_wasm_vfma_lanes(args: Val, f32p: Val, k: Val, n: Val, call_idx: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if (k >= n) {
        cons(acc, mc)
    } else {
        let code = (if al_truthy(&(f32p)) { 31 } else { 33 });
        let ra = xa_be_wasm_lane(nth(0, args), code, k, fx, mc, acc);
        let rb = xa_be_wasm_lane(nth(1, args), code, k, fx, tail(ra), head(ra));
        let rc = xa_be_wasm_lane(nth(2, args), code, k, fx, tail(rb), head(rb));
        let a = xa_obj_wasm_simd_lane(
            (if al_truthy(&(f32p)) { 32 } else { 34 }),
            k,
            xa_obj_wasm_call(call_idx, head(rc))
        );
        xa_be_wasm_vfma_lanes(args, f32p, al_wrap((k + 1)), n, call_idx, fx, tail(rc), a)
    }
}

/// Lower integer v.fma lanes as a wrapping product and wrapping sum.
// local
fn xa_be_wasm_vfma_int(args: Val, ety: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let a = nth(0, args);
    let b = nth(1, args);
    let r0 = if (ety == "i8") {
        xa_be_wasm_emit_v_i8mul(a, b, fx, mc, acc)
    } else {
        xa_be_wasm_vpush2(a, b, xa_be_wasm_vbin_code("v.mul", ety), fx, mc, acc)
    };
    let r1 = xa_be_wasm_op(nth(2, args), 123, None, fx, tail(r0), head(r0));
    cons(xa_obj_wasm_simd(xa_be_wasm_vbin_code("v.add", ety), head(r1)), tail(r1))
}

/// Select lane-wise exact float fusion or the existing wrapping integer behavior for v.fma.
pub fn xa_be_wasm_emit_vfma(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let d = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
    let vi = xa_be_wasm_vinfo(xa_be_wasm_vop_ty(head(args), fx));
    let ety = head(vi);
    let r = if al_truthy(&(xa_be_wasm_vfl_p(ety))) {
        {
            let f32p = (ety == "f32");
            let idx = xa_be_wasm_fidx(xa_be_wasm_fma_helper(f32p, None), mc);
            let r0 = xa_be_wasm_op(head(args), 123, None, fx, mc, acc);
            xa_be_wasm_vfma_lanes(args, f32p, 0, nth(1, vi), idx, fx, tail(r0), head(r0))
        }
    } else {
        xa_be_wasm_vfma_int(args, ety, fx, mc, acc)
    };
    cons(xa_be_wasm_set(d, 123, fx, head(r)), tail(r))
}

/// Widen four unsigned half-word patterns from the selected half of the source vector.
// local
fn xa_be_wasm_vf16_widen(src: Val, base: Val, k: Val, idx: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if (k >= 4) {
        cons(acc, mc)
    } else {
        let r = xa_be_wasm_lane(src, 25, al_wrap((base + k)), fx, mc, acc);
        let a = xa_obj_wasm_simd_lane(32, k, xa_obj_wasm_call(idx, cons(173, head(r))));
        xa_be_wasm_vf16_widen(src, base, al_wrap((k + 1)), idx, fx, tail(r), a)
    }
}

/// Round four binary32 lanes and insert the returned half words at the given result offset.
// local
fn xa_be_wasm_vf16_narrow(src: Val, base: Val, k: Val, idx: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if (k >= 4) {
        cons(acc, mc)
    } else {
        let r = xa_be_wasm_lane(src, 31, k, fx, mc, acc);
        let a = xa_obj_wasm_simd_lane(26, al_wrap((base + k)), cons(167, xa_obj_wasm_call(idx, head(r))));
        xa_be_wasm_vf16_narrow(src, base, al_wrap((k + 1)), idx, fx, tail(r), a)
    }
}

/// Build the FP16 SIMD result entirely on the operand stack, without raw shadow-stack scratch.
pub fn xa_be_wasm_emit_vf16(ins: Val, widen_p: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let d = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
    let idx = xa_be_wasm_fidx(xa_be_wasm_f16_helper(widen_p), mc);
    let a0 = xa_obj_wasm_simd_bytes(12, xa_be_wasm_vconst_rep(0, 8, 2, None), acc);
    let r = if al_truthy(&(widen_p)) {
        xa_be_wasm_vf16_widen(head(args), al_wrap((4 * xa_air_v_op_arg1(nth(1, args)))), 0, idx, fx, mc, a0)
    } else {
        {
            let lo = xa_be_wasm_vf16_narrow(head(args), 0, 0, idx, fx, mc, a0);
            xa_be_wasm_vf16_narrow(nth(1, args), 4, 0, idx, fx, tail(lo), head(lo))
        }
    };
    cons(xa_be_wasm_set(d, 123, fx, head(r)), tail(r))
}

/// True when reversed local-type list `lts` contains at least one `v128` (123) local.
pub fn xa_be_wasm_has_v128_local_p(lts: Val) -> Val {
    if lts.is_none() {
        None
    } else if (head(lts) == 123) {
        true
    } else {
        xa_be_wasm_has_v128_local_p(tail(lts))
    }
}

/// Push a signed byte dot's four pair sums from the selected half of both inputs.
// local
fn xa_be_wasm_sdot_byte_half(a: Val, b: Val, extend: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let ra = xa_be_wasm_op(a, 123, None, fx, mc, acc);
    let rb = xa_be_wasm_op(b, 123, None, fx, tail(ra), xa_obj_wasm_simd(extend, head(ra)));
    cons(xa_obj_wasm_simd(186, xa_obj_wasm_simd(extend, head(rb))), tail(rb))
}

/// True when any instruction in block `insts` is `v.sdot` (needs `tv0`/`tv1` v128 scratch locals).
// local
fn xa_be_wasm_insts_has_sdot_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if ((xa_air_inst_op(xa_air_v_inst_at(insts, i))).to_string() == "v.sdot") {
        true
    } else {
        xa_be_wasm_insts_has_sdot_p(insts, al_wrap((i + 1)), n)
    }
}

/// True when any block in `blks` contains a `v.sdot` instruction.
pub fn xa_be_wasm_fn_has_sdot_p(blks: Val, bi: Val, nb: Val) -> Val {
    if (bi >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
        if al_truthy(&(xa_be_wasm_insts_has_sdot_p(insts, 0, xa_air_v_ninsts(insts)))) {
            true
        } else {
            xa_be_wasm_fn_has_sdot_p(blks, al_wrap((bi + 1)), nb)
        }
    }
}

/// Combine cached low/high pair-sum locals (`tv0`, `tv1`) via an `i8x16.shuffle` mask.
// local
fn xa_be_wasm_sdot_shuf_locals(tv0: Val, tv1: Val, mask: Val, acc: Val) -> Val {
    xa_obj_wasm_simd_bytes(13, mask, xa_obj_wasm_local_get(tv1, xa_obj_wasm_local_get(tv0, acc)))
}

/// Lower signed dot and add the i32x4 accumulator with wrapping SIMD128 addition; caches each i8 half once in tv0/tv1.
pub fn xa_be_wasm_emit_vsdot(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let a = nth(1, args);
    let b = nth(2, args);
    let d0 = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
    let ety = head(xa_be_wasm_vinfo(xa_be_wasm_vop_ty(a, fx)));
    if (ety == "i16") {
        let r0 = xa_be_wasm_op(head(args), 123, None, fx, mc, acc);
        let r = xa_be_wasm_vpush2(a, b, 186, fx, tail(r0), head(r0));
        cons(xa_be_wasm_set(d0, 123, fx, xa_obj_wasm_simd(174, head(r))), tail(r))
    } else {
        let tv0 = fx.get("tv0");
        let tv1 = fx.get("tv1");
        let lo = xa_be_wasm_sdot_byte_half(a, b, 135, fx, mc, acc);
        let hi = xa_be_wasm_sdot_byte_half(a, b, 136, fx, tail(lo), xa_obj_wasm_local_set(tv0, head(lo)));
        let r0 = xa_be_wasm_op(head(args), 123, None, fx, tail(hi), xa_obj_wasm_local_set(tv1, head(hi)));
        let ev = xa_be_wasm_sdot_shuf_locals(tv0, tv1, vec![0, 1, 2, 3, 8, 9, 10, 11, 16, 17, 18, 19, 24, 25, 26, 27], head(r0));
        let od = xa_be_wasm_sdot_shuf_locals(tv0, tv1, vec![4, 5, 6, 7, 12, 13, 14, 15, 20, 21, 22, 23, 28, 29, 30, 31], ev);
        cons(xa_be_wasm_set(d0, 123, fx, xa_obj_wasm_simd(174, xa_obj_wasm_simd(174, od))), tail(r0))
    }
}

/// Lower one zero-argument AIR-L SIMD test body with the ordinary function encoder and memory-check stub.
pub fn xa_be_wasm_sdot_fixture_bytes(src: Val) -> Val {
    let parsed = xa_air_parse_str(src);
    let m = (if al_truthy(&(xa_air_err_p(parsed))) { panic!("{}", tail(parsed)) } else { tail(parsed) });
    let ok = xa_air_verify_mod_opts(m, true);
    let fns = if al_truthy(&(head(ok))) {
        xa_air_mod_funcs(m)
    } else {
        panic!("{}", xa_air_drv_join_errs(nth(1, ok), ""))
    };
    let infos = map_put(map_put(map_put(HashMap::new(), "rt_wasm_oob_trap", vec![0]), "rt_wasm_stack_trap", vec![0]), "__wasm_chk16_off", vec![2]);
    let mc = map_put(map_put(HashMap::new(), "nogc", HashMap::new()), "fns", infos);
    let chk = nth(1, xa_be_wasm_stub_body("__wasm_chk16_off", mc));
    xa_obj_wasm_emit(
        vec![
            cons(sym("types"), vec![vec![None, vec![126]], vec![None, None], vec![vec![126, 126], vec![127]]]),
            cons(sym("imports"), vec![vec!["host", "trap", 1], vec!["host", "unused", 1]]),
            cons(sym("funcs"), vec![vec![2, None, reverse(chk)], xa_be_wasm_simd_fn(head(fns), 0, 0, mc)]),
            cons(sym("memory"), vec![19, 19]),
            cons(sym("globals"), xa_be_wasm_globals(1245184, 0, 0, mc)),
            cons(sym("exports"), vec![vec!["check", 0, 3], vec!["memory", 2, 0]])
        ]
    )
}

/// Use the production shaker and emitter for raw SIMD tests that require exact runtime fallbacks.
// local
// !caps: (!io !fs-ro !exec !try !jit)
fn xa_be_wasm_fpx_fixture_bytes(src: Val) -> Val {
    let parsed = xa_air_parse_str(src);
    let raw = (if al_truthy(&(xa_air_err_p(parsed))) { panic!("{}", tail(parsed)) } else { tail(parsed) });
    let verified = xa_air_m4b_require_verified(xa_air_verify_mod_opts(raw, true));
    let td = xa_tgt_lookup("wasm32-unknown-unknown");
    let p = xa_obj_prep_lmod(
        vec![
            vec![sym("extern-c"), sym("dummy"), "dummy", None, sym("->"), sym("i64")],
            vec![sym("def"), sym("noop"), None, sym("!ffi"), vec![sym("dummy")]]
        ],
        td,
        None,
        "",
        None,
        None,
        "all",
        true,
        None,
        None,
        None,
        None
    );
    let prepared = nth(1, p);
    let m = xa_air_mk_mod(
        "fixture",
        xa_air_mod_data(prepared),
        xa_append_fast(xa_air_mod_funcs(raw), xa_air_mod_funcs(prepared)),
        cons("privileged", xa_air_mod_attrs(prepared))
    );
    xa_be_wasm_compile_mod(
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
}

/// Write the signed-dot encoding fixture or a full-runtime FP regression fixture.
// !caps: (!io !fs !exec !try !jit)
pub fn xa_be_wasm_sdot_fixture_cli() -> Val {
    let args = xa_obj_cli_after_dd(sys_argv());
    let src = read_file(head(args));
    xa_obj_write_file(
        nth(1, args),
        if al_truthy(&(nth(2, args))) {
            xa_be_wasm_fpx_fixture_bytes(src)
        } else {
            xa_be_wasm_sdot_fixture_bytes(src)
        }
    );
    0
}

/// Resolve and validate wasm32 linear-memory limits and import mode, returning `(list init-pages max-pages import-p)`.
/// The maximum must hold the static image plus the startup heap (xa-be-wasm-init-heap-pages), and an imported memory
/// owns the `env.memory` import name, which no function import of `imports` may reuse (the module could never link).
/// Placed in this shard to keep xa_be_wasm.aln below the 3,000-line file cap.
pub fn xa_be_wasm_mem_plan(image_pages: Val, wasi: Val, imports: Val, mc: Val) -> Val {
    let raw_max = xa_be_wasm_o(mc, "max-pages");
    let max_pages = (if numberp(raw_max) { raw_max } else { xa_be_wasm_max_pages() });
    let _mchk = if ((max_pages < 1) || (max_pages > 65536)) {
        panic!("{}", concat("xa-be-wasm: invalid max-pages ", max_pages.to_string(), " (expected 1..65536)"))
    } else {
        true
    };
    let imp_mem = (!((xa_be_wasm_o(mc, "import-memory")).is_none()));
    let _ichk = if (al_truthy(&(imp_mem)) && al_truthy(&(wasi))) {
        panic!("{}", "xa-be-wasm: --wasm-import-memory is only supported on wasm32-web (wasm32-unknown-unknown)")
    } else {
        true
    };
    let _cchk = if (al_truthy(&(imp_mem)) && al_truthy(&(xa_be_wasm_env_import_p(imports, "memory")))) {
        panic!("{}", concat("xa-be-wasm: --wasm-import-memory reserves the env.memory import, but extern-c symbol ", "\"memory\" also imports env.memory (rename the extern-c symbol)"))
    } else {
        true
    };
    let raw_min = xa_be_wasm_o(mc, "min-pages");
    let min_pages = (if numberp(raw_min) { raw_min } else { (if (max_pages < 128) { max_pages } else { 128 }) });
    let _nchk = if ((min_pages < 1) || (min_pages > max_pages)) {
        panic!("{}", concat("xa-be-wasm: min-pages (", min_pages.to_string(), ") exceeds max-pages (", max_pages.to_string(), ")"))
    } else {
        true
    };
    let init_pages = (if (image_pages > min_pages) { image_pages } else { min_pages });
    let heap_pages = xa_be_wasm_init_heap_pages(mc);
    let need_pages = al_wrap((image_pages + heap_pages));
    if al_truthy(&((if (heap_pages == 0) { (image_pages > max_pages) } else { (image_pages >= max_pages) }))) {
        panic!("{}", concat("xa-be-wasm: static image (", image_pages.to_string(), " pages) meets or exceeds wasm32 memory maximum (", max_pages.to_string(), " pages)"));
    } else if (need_pages > max_pages) {
        panic!("{}", concat("xa-be-wasm: wasm32 memory maximum (", max_pages.to_string(), " pages) cannot hold the static image (", image_pages.to_string(), " pages) plus the runtime startup heap; it needs at least ", need_pages.to_string(), " pages"));
    } else {
        vec![init_pages, max_pages, imp_mem]
    }
}

/// Whole 64 KiB pages the runtime maps above the static image while it starts (rt_init_main_tc): the --gc-size
/// nursery and the 135168-byte symbol table (0 when proven zero-heap & zero-syms).
pub fn xa_be_wasm_init_heap_pages(mc: Val) -> Val {
    let caps = mc.get("caps");
    if ((!caps.is_none()) && caps.get("uses-heap").is_none() && caps.get("uses-syms").is_none()) {
        0
    } else {
        let nb = xa_be_wasm_mg(mc, "nursery");
        al_div(al_wrap((al_wrap(((if numberp(nb) { nb } else { 4194304 }) + 135168)) + 65535)), 65536)
    }
}

/// True when an import entry of `imps` (`(module field ...)`) is `env.<field>`.
pub fn xa_be_wasm_env_import_p(imps: Val, field: Val) -> Val {
    if imps.is_none() {
        None
    } else if ((nth(0, head(imps)) == "env") && (nth(1, head(imps)) == field)) {
        true
    } else {
        xa_be_wasm_env_import_p(tail(imps), field)
    }
}

/// Scan one forward unresolved Wasm body for direct call/ref targets (`call`/`return_call`/`ref.func`/`tbr`),
/// data-label placeholders (`a32`/`a64`), and lazy thunk-slot placeholders (`tslot`).
pub fn xa_be_wasm_scan_rec_body(xs: Val, oob_fidx: Val, tgs: Val, refs: Val, tns: Val) -> Val {
    if xs.is_none() {
        vec![tgs, refs, tns]
    } else if pairp(head(xs)) {
        let h = head(head(xs));
        if (al_eq(h, sym("a32")) || al_eq(h, sym("a64"))) {
            xa_be_wasm_scan_rec_body(tail(xs), oob_fidx, tgs, cons(nth(1, head(xs)), refs), tns)
        } else if al_eq(h, sym("tslot")) {
            xa_be_wasm_scan_rec_body(tail(xs), oob_fidx, tgs, refs, cons(nth(1, head(xs)), tns))
        } else if al_eq(h, sym("tbr")) {
            xa_be_wasm_scan_rec_body(tail(xs), oob_fidx, cons(oob_fidx, tgs), refs, tns)
        } else {
            xa_be_wasm_scan_rec_body(tail(xs), oob_fidx, tgs, refs, tns)
        }
    } else if ((head(xs) == 16) || (head(xs) == 18) || (head(xs) == 210)) {
        let r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        xa_be_wasm_scan_rec_body(tail(r), oob_fidx, cons(head(r), tgs), refs, tns)
    } else {
        xa_be_wasm_scan_rec_body(head(xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), None)), oob_fidx, tgs, refs, tns)
    }
}

/// Scan all pre-finished records starting at index `idx`, building `(list callmap refmap tslotmap)`.
pub fn xa_be_wasm_scan_recs(recs: Val, idx: Val, oob_fidx: Val, cmap: Val, rmap: Val, tmap: Val) -> Val {
    if recs.is_none() {
        vec![cmap, rmap, tmap]
    } else {
        let sr = xa_be_wasm_scan_rec_body(reverse(nth(4, head(recs))), oob_fidx, None, None, None);
        xa_be_wasm_scan_recs(tail(recs), al_wrap((idx + 1)), oob_fidx, map_put(cmap, idx, nth(0, sr)), map_put(rmap, idx, nth(1, sr)), map_put(tmap, idx, nth(2, sr)))
    }
}

/// First non-label opcode in a forward data block, or -1 if none.
// local
fn xa_be_wasm_blk_first_op(ins: Val) -> Val {
    if ins.is_none() {
        -1
    } else if (head(head(ins)) == 0) {
        xa_be_wasm_blk_first_op(tail(ins))
    } else {
        head(head(ins))
    }
}

/// Finalize one reversed data block with its leading align directives, enforcing align8 before quad/zero payloads.
// local
fn xa_be_wasm_finalize_blk(al_rev: Val, body_rev: Val) -> Val {
    let body = reverse(body_rev);
    let fop = xa_be_wasm_blk_first_op(body);
    if pairp(al_rev) {
        xa_append_fast(reverse(al_rev), body)
    } else if ((fop == 46) || (fop == 47) || (fop == 49)) {
        cons(vec![50], body)
    } else {
        body
    }
}

/// True when reversed block body `body` contains any data payload op (anything other than label/align8/align16).
// local
fn xa_be_wasm_body_has_payload_p(body: Val) -> Val {
    if body.is_none() {
        None
    } else {
        let op = head(head(body));
        if ((op == 0) || (op == 50) || (op == 51)) {
            xa_be_wasm_body_has_payload_p(tail(body))
        } else {
            true
        }
    }
}

/// Split normalized data IR into atomic `(list labels insts)` blocks, keeping `rt_static_roots_start..end` contiguous.
/// Fails closed if any data payload appears without a preceding label.
pub fn xa_be_wasm_split_data_blocks(ins: Val, al: Val, lbls: Val, body: Val, in_roots: Val, acc: Val) -> Val {
    if ins.is_none() {
        if (pairp(body) && lbls.is_none()) {
            panic!("{}", "xa-be-wasm-split-data-blocks: unlabeled data item");
        } else {
            reverse((if pairp(lbls) { cons(vec![lbls, xa_be_wasm_finalize_blk(al, body)], acc) } else { acc }))
        }
    } else {
        let x = head(ins);
        let op = head(x);
        if al_truthy(&(in_roots)) {
            let lbls1 = (if (op == 0) { cons(nth(1, x), lbls) } else { lbls });
            let body1 = cons(x, body);
            if ((op == 0) && (nth(1, x) == "rt_static_roots_end")) {
                xa_be_wasm_split_data_blocks(tail(ins), None, None, None, None, cons(vec![lbls1, xa_be_wasm_finalize_blk(al, body1)], acc))
            } else {
                xa_be_wasm_split_data_blocks(tail(ins), al, lbls1, body1, true, acc)
            }
        } else if ((op == 50) || (op == 51)) {
            if al_truthy(&(xa_be_wasm_body_has_payload_p(body))) {
                if lbls.is_none() {
                    panic!("{}", "xa-be-wasm-split-data-blocks: unlabeled data item");
                } else {
                    xa_be_wasm_split_data_blocks(tail(ins), vec![x], None, None, None, cons(vec![lbls, xa_be_wasm_finalize_blk(al, body)], acc))
                }
            } else if pairp(body) {
                xa_be_wasm_split_data_blocks(tail(ins), al, lbls, cons(x, body), None, acc)
            } else {
                xa_be_wasm_split_data_blocks(tail(ins), cons(x, al), lbls, body, None, acc)
            }
        } else if (op == 0) {
            let nm = nth(1, x);
            if (nm == "rt_static_roots_start") {
                if (pairp(body) && lbls.is_none()) {
                    panic!("{}", "xa-be-wasm-split-data-blocks: unlabeled data item");
                } else {
                    let acc1 = (if pairp(lbls) { cons(vec![lbls, xa_be_wasm_finalize_blk(al, body)], acc) } else { acc });
                    xa_be_wasm_split_data_blocks(tail(ins), (if pairp(body) { None } else { al }), vec![nm], vec![x], true, acc1)
                }
            } else if al_truthy(&(xa_be_wasm_body_has_payload_p(body))) {
                if lbls.is_none() {
                    panic!("{}", "xa-be-wasm-split-data-blocks: unlabeled data item");
                } else {
                    xa_be_wasm_split_data_blocks(tail(ins), None, vec![nm], vec![x], None, cons(vec![lbls, xa_be_wasm_finalize_blk(al, body)], acc))
                }
            } else {
                xa_be_wasm_split_data_blocks(tail(ins), al, cons(nm, lbls), cons(x, body), None, acc)
            }
        } else if lbls.is_none() {
            panic!("{}", concat("xa-be-wasm-split-data-blocks: unlabeled data item op ", op.to_string()));
        } else {
            xa_be_wasm_split_data_blocks(tail(ins), al, lbls, cons(x, body), None, acc)
        }
    }
}

/// True when any label in `lbls` is present in `ref`.
// local
fn xa_be_wasm_blk_live_p(lbls: Val, ref_: Val) -> Val {
    if lbls.is_none() {
        None
    } else if (!ref_.get(head(lbls)).is_none()) {
        true
    } else {
        xa_be_wasm_blk_live_p(tail(lbls), ref_)
    }
}

/// Collect quad-label references from every block in `blks` that is currently live in `ref`.
// local
fn xa_be_wasm_filter_blks_refs(blks: Val, ref_: Val) -> Val {
    if blks.is_none() {
        ref_
    } else {
        let b = head(blks);
        xa_be_wasm_filter_blks_refs(tail(blks), if al_truthy(&(xa_be_wasm_blk_live_p(head(b), ref_))) {
            xa_be_wasm_collect_data_refs(nth(1, b), ref_)
        } else {
            ref_
        })
    }
}

/// Flatten instructions of all live blocks in `blks` in original emission order.
pub fn xa_be_wasm_flatten_live_blks(blks: Val, ref_: Val, acc: Val) -> Val {
    if blks.is_none() {
        reverse(acc)
    } else {
        let b = head(blks);
        xa_be_wasm_flatten_live_blks(tail(blks), ref_, if al_truthy(&(xa_be_wasm_blk_live_p(head(b), ref_))) {
            xa_rev_prepend(nth(1, b), acc)
        } else {
            acc
        })
    }
}

/// Insert every string in `xs` into label-set map `m`.
// local
fn xa_be_wasm_put_lbls(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xa_be_wasm_put_lbls(tail(xs), map_put(m, head(xs), true))
    }
}

/// Add all data-label references of reachable function indices `ks` from `rmap` into `ref`.
// local
fn xa_be_wasm_add_fidx_refs(ks: Val, rmap: Val, ref_: Val) -> Val {
    if ks.is_none() {
        ref_
    } else {
        xa_be_wasm_add_fidx_refs(tail(ks), rmap, xa_be_wasm_put_lbls(rmap.get(head(ks)), ref_))
    }
}

/// Compute least-fixpoint data reachability across `rt-blks`, `raw-blks`, `fnclos`, and `strs`.
// local
fn xa_be_wasm_data_fix(mod_: Val, funord: Val, strord: Val, rt_blks: Val, raw_blks: Val, ref_: Val) -> Val {
    let ref1 = xa_be_wasm_filter_blks_refs(rt_blks, ref_);
    let ref2 = xa_be_wasm_filter_blks_refs(raw_blks, ref1);
    let used_clos = xa_be_wasm_used_fnclos(funord, mod_, ref2, None);
    let used_strs = xa_be_wasm_used_strs(strord, mod_, ref2, None);
    let ref3 = xa_be_wasm_collect_data_refs(
        xa_norm_insts(reverse(xa_emit_data_fnclos(used_clos, mod_, None))),
        ref2
    );
    let ref4 = xa_be_wasm_collect_data_refs(xa_norm_insts(reverse(xa_emit_data_strs(used_strs, mod_, None))), ref3);
    if (ref4.len() > ref_.len()) {
        xa_be_wasm_data_fix(mod_, funord, strord, rt_blks, raw_blks, ref4)
    } else {
        vec![ref4, used_strs, used_clos]
    }
}

/// Collect all lazy thunk-slot function names referenced by reachable function indices `ks` via `tmap`.
// local
fn xa_be_wasm_add_fidx_thunks(ks: Val, tmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_be_wasm_add_fidx_thunks(tail(ks), tmap, xa_rev_prepend(tmap.get(head(ks)), acc))
    }
}

/// Scan closure-thunk bodies for newly reached function names `fnms`, threading `(list seen-th ord-rev tgs refs)`.
// local
fn xa_be_wasm_scan_thunks_list(fnms: Val, mc3: Val, oob_fidx: Val, seen_th: Val, ord_rev: Val, tgs: Val, refs: Val) -> Val {
    if fnms.is_none() {
        vec![seen_th, ord_rev, tgs, refs]
    } else {
        let fnm = head(fnms);
        if (fnm.is_none() || (!seen_th.get(fnm).is_none())) {
            xa_be_wasm_scan_thunks_list(tail(fnms), mc3, oob_fidx, seen_th, ord_rev, tgs, refs)
        } else {
            let sr = xa_be_wasm_scan_rec_body(reverse(xa_be_wasm_thunk_body(fnm, mc3)), oob_fidx, tgs, refs, None);
            xa_be_wasm_scan_thunks_list(xa_append_fast(nth(2, sr), tail(fnms)), mc3, oob_fidx, map_put(seen_th, fnm, true), cons(fnm, ord_rev), nth(0, sr), nth(1, sr))
        }
    }
}

/// Map reachable data labels `ks` that name code labels to their AIR function names onto `acc`.
// local
fn xa_be_wasm_code_lbls_to_fnms(ks: Val, mc3: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let fnm = xa_be_wasm_code_lbl_name(head(ks), mc3);
        xa_be_wasm_code_lbls_to_fnms(tail(ks), mc3, (if fnm.is_none() { acc } else { cons(fnm, acc) }))
    }
}

/// Filter `tgs` to function indices not yet present in `seen`.
// local
fn xa_be_wasm_unseen_tgs(tgs: Val, seen: Val, acc: Val) -> Val {
    if tgs.is_none() {
        acc
    } else if (!seen.get(head(tgs)).is_none()) {
        xa_be_wasm_unseen_tgs(tail(tgs), seen, acc)
    } else {
        xa_be_wasm_unseen_tgs(tail(tgs), seen, cons(head(tgs), acc))
    }
}

/// Iterate joint function + data + lazy closure-thunk reachability to a fixed point.
// local
fn xa_be_wasm_joint_loop(roots: Val, seen: Val, seen_th: Val, ord_rev: Val, ref_: Val, cmap: Val, rmap: Val, tmap: Val, mod_: Val, funord: Val, strord: Val, rt_blks: Val, raw_blks: Val, mc3: Val, oob_fidx: Val) -> Val {
    let seen1 = xa_obj_wasm_pp_reach(roots, cmap, seen);
    let ks = map_keys(seen1);
    let ref1 = xa_be_wasm_add_fidx_refs(ks, rmap, ref_);
    let df = xa_be_wasm_data_fix(mod_, funord, strord, rt_blks, raw_blks, ref1);
    let ref2 = nth(0, df);
    let th_cands = xa_be_wasm_code_lbls_to_fnms(map_keys(ref2), mc3, xa_be_wasm_add_fidx_thunks(ks, tmap, None));
    let tr = xa_be_wasm_scan_thunks_list(th_cands, mc3, oob_fidx, seen_th, ord_rev, None, None);
    let seen_th2 = nth(0, tr);
    let ord_rev2 = nth(1, tr);
    let new_tgs = xa_be_wasm_unseen_tgs(nth(2, tr), seen1, None);
    let ref3 = xa_be_wasm_put_lbls(nth(3, tr), ref2);
    if (pairp(new_tgs) || (ref3.len() > ref2.len()) || (seen_th2.len() > seen_th.len())) {
        xa_be_wasm_joint_loop(new_tgs, seen1, seen_th2, ord_rev2, ref3, cmap, rmap, tmap, mod_, funord, strord, rt_blks, raw_blks, mc3, oob_fidx)
    } else {
        vec![seen1, ref3, nth(1, df), nth(2, df), reverse(ord_rev2)]
    }
}

/// Allocate final closure table slots 1..N in deterministic order for all surviving reached thunks.
// local
fn xa_be_wasm_alloc_thunks(fnms: Val, mc: Val) -> Val {
    if fnms.is_none() {
        mc
    } else {
        xa_be_wasm_alloc_thunks(tail(fnms), tail(xa_be_wasm_thunk_slot(head(fnms), mc)))
    }
}

/// Filter public export names to functions whose static closure label is already live in `ref-final`.
// local
fn xa_be_wasm_filter_live_exports(names: Val, mod_: Val, ref_final: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let fname = head(names);
        let frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod_)));
        let clbl = xa_clo_lbl_of(head(frec), fname, mod_);
        xa_be_wasm_filter_live_exports(tail(names), mod_, ref_final, (if (!ref_final.get(clbl).is_none()) { cons(fname, acc) } else { acc }))
    }
}

/// Emit zero-initialized 8-byte slots for `xsym_*` / `xq_*` so the active data segment skips the zero run.
// local
fn xa_be_wasm_emit_zero_slots(ents: Val, pfx: Val, mod_: Val, acc: Val) -> Val {
    if ents.is_none() {
        acc
    } else {
        xa_be_wasm_emit_zero_slots(tail(ents), pfx, mod_, xa_asm(acc, label(xa_obj_sym(pfx, head(head(ents)), mod_)), quad_data(0)))
    }
}

/// Emit a packed byte blob of `(u32-le len, raw bytes)` entries for startup symbol or BigInt loops.
// local
fn xa_be_wasm_emit_packed_blob(ents: Val, acc: Val) -> Val {
    if ents.is_none() {
        acc
    } else {
        let s = tail(head(ents));
        let n = s.len();
        let b0 = (n & 255);
        let b1 = ((n >> 8) & 255);
        let b2 = ((n >> 16) & 255);
        let b3 = ((n >> 24) & 255);
        let hdr = bytes_concat(vec![bytes_byte(b0), bytes_byte(b1), bytes_byte(b2), bytes_byte(b3)]);
        xa_be_wasm_emit_packed_blob(tail(ents), cons(vec![48, s], cons(vec![48, hdr], acc)))
    }
}

/// Build the globals/slots/blobs prefix `d7` for live BigInts, quotes, symbols, static-quote DAGs, and mutable globals.
// local
fn xa_be_wasm_build_d7(mod_: Val, lbigs: Val, lquos: Val, lsyms: Val, qbss: Val, qdata: Val) -> Val {
    let d0a = {
        let __th_1 = xa_asm(None, label("xa_user_globals_start"), label("xa_const_globals_start"));
        let __th_2 = xa_asm_lbl("xa_wasm_big_slots_start", __th_1);
        let __th_3 = xa_be_wasm_emit_zero_slots(lbigs, "xbig_", mod_, __th_2);
        let __th_4 = xa_be_wasm_emit_zero_slots(lquos, "xq_", mod_, __th_3);
        let __th_5 = xa_asm_lbl("xa_wasm_sym_slots_start", __th_4);
        xa_be_wasm_emit_zero_slots(lsyms, "xsym_", mod_, __th_5)
    };
    let d0b = (if qbss.is_none() { d0a } else { xa_append_fast(qbss, d0a) });
    let d0 = {
        let __th_1 = d0b;
        let __th_2 = xa_asm_lbl("xa_const_globals_end", __th_1);
        let __th_3 = xa_asm_lbl("xa_mut_globals_start", __th_2);
        let __th_4 = xa_emit_data_globs(reverse(xa_cmod_xcmglobord(mod_)), mod_, __th_3);
        let __th_5 = xa_asm_lbl("xa_mut_globals_end", __th_4);
        xa_asm_lbl("xa_user_globals_end", __th_5)
    };
    let d1 = if lsyms.is_none() {
        d0
    } else {
        cons(vec![50], xa_be_wasm_emit_packed_blob(lsyms, xa_asm(d0, label("xa_wasm_sym_blob"))))
    };
    let d2 = if lbigs.is_none() {
        d1
    } else {
        cons(vec![50], xa_be_wasm_emit_packed_blob(lbigs, xa_asm(d1, label("xa_wasm_big_blob"))))
    };
    if qdata.is_none() {
        d2
    } else {
        xa_append_fast(qdata, d2)
    }
}

/// Build `xa_exports_table` (only for live static closures) and `xa_prof_table` strictly when referenced in `ref-final`.
// local
fn xa_be_wasm_build_tail_rev(mod_: Val, ref_final: Val) -> Val {
    let t0 = if ref_final.get("xa_exports_table").is_none() {
        None
    } else {
        {
            let __th_1 = xa_asm(None, label("xa_exports_table"));
            let __th_2 = xa_emit_data_exports_body(
                xa_be_wasm_filter_live_exports(xa_export_names_for(mod_), mod_, ref_final, None),
                mod_,
                __th_1
            );
            xa_emit_exports_term_onto(__th_2)
        }
    };
    if ref_final.get("xa_prof_table").is_none() {
        t0
    } else {
        xa_emit_data_prof_table(mod_, t0)
    }
}

/// True when data label `nm` belongs to a strictly immutable, read-only static constant family safe to deduplicate.
// local
fn xa_be_wasm_imm_lbl_p(nm: Val) -> Val {
    if stringp(nm) {
        al_or(
            string_eq_at(nm, 0, "xstr_"),
            || al_or(
                string_eq_at(nm, 0, "xsymn_"),
                || al_or(
                    string_eq_at(nm, 0, "xbign_"),
                    || al_or(
                        string_eq_at(nm, 0, "xen_"),
                        || al_or(
                            string_eq_at(nm, 0, "xbw_df64_"),
                            || al_or(string_eq_at(nm, 0, "xbw_qsf64_"), || string_eq_at(nm, 0, "xbw_dtv_"))
                        )
                    )
                )
            )
        )
    } else {
        None
    }
}

/// Collect pure payload ops (`46`/`48`/`49`) immediately following an immutable label, returning `(list ok? payload rest)`.
// local
fn xa_be_wasm_dedup_take(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        vec![(!acc.is_none()), reverse(acc), None]
    } else {
        let op = head(head(xs));
        if ((op == 0) || (op == 50) || (op == 51)) {
            vec![(!acc.is_none()), reverse(acc), xs]
        } else if ((op == 46) || (op == 48) || (op == 49)) {
            xa_be_wasm_dedup_take(tail(xs), cons(head(xs), acc))
        } else {
            vec![None, None, xs]
        }
    }
}

/// Deduplicate identical immutable static data blobs in normalized forward data IR `xs`, returning `(cons new-xs aliases)`.
pub fn xa_be_wasm_dedup_loop(xs: Val, pend_al: Val, seen: Val, aliases: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), aliases)
    } else {
        let x = head(xs);
        let op = head(x);
        if ((op == 50) || (op == 51)) {
            xa_be_wasm_dedup_loop(tail(xs), op, seen, aliases, cons(x, acc))
        } else if ((op == 0) && al_truthy(&(xa_be_wasm_imm_lbl_p(nth(1, x))))) {
            let lbl = nth(1, x);
            let tk = xa_be_wasm_dedup_take(tail(xs), None);
            if (!(al_truthy(&(nth(0, tk))))) {
                xa_be_wasm_dedup_loop(tail(xs), 0, seen, aliases, cons(x, acc))
            } else {
                let al = (if (pend_al > 0) { pend_al } else { (if al_truthy(&(string_eq_at(lbl, 0, "xstr_"))) { 50 } else { 0 }) });
                let key = format_sexp(cons(al, nth(1, tk)));
                let canon = seen.get(key);
                if canon.is_none() {
                    xa_be_wasm_dedup_loop(nth(2, tk), 0, map_put(seen, key, lbl), aliases, xa_rev_prepend(nth(1, tk), cons(x, acc)))
                } else {
                    xa_be_wasm_dedup_loop(nth(2, tk), 0, seen, map_put(aliases, lbl, canon), acc)
                }
            }
        } else {
            xa_be_wasm_dedup_loop(tail(xs), 0, seen, aliases, cons(x, acc))
        }
    }
}

/// Bind deduplicated alias labels in `aliases` to their canonical label addresses in `amap`.
// local
fn xa_be_wasm_apply_aliases(ks: Val, aliases: Val, amap: Val) -> Val {
    if ks.is_none() {
        amap
    } else {
        let lbl = head(ks);
        let a = amap.get(aliases.get(lbl));
        xa_be_wasm_apply_aliases(tail(ks), aliases, (if a.is_none() { amap } else { map_put(amap, lbl, a) }))
    }
}

/// Jointly shake wasm32 functions, runtime `.data`, pooled raw data, static closures, and interned strings.
/// Deduplicates identical immutable static data blobs and returns `(list segs amap ffi-base ffi-limit mmap-base mc4 live-seen)`.
pub fn xa_be_wasm_layout_data_shaken(pre_recs: Val, nimp: Val, export_fidxs: Val, bclo_refs: Val, mc3: Val) -> Val {
    let mod_ = mc3.get("cmod");
    let oob_fidx = xa_be_wasm_fidx("rt_wasm_oob_trap", mc3);
    let sr = xa_be_wasm_scan_recs(pre_recs, nimp, oob_fidx, HashMap::new(), HashMap::new(), HashMap::new());
    let rt_blks = xa_be_wasm_split_data_blocks(xa_norm_insts(xa_be_wasm_rt_data(bclo_refs)), None, None, None, None, None);
    let owndata = xa_be_wasm_own_data();
    let d7 = xa_be_wasm_build_d7(mod_, mc3.get("live-bigs"), mc3.get("live-quos"), mc3.get("live-syms"), mc3.get("qs-bss"), mc3.get("qs-data"));
    let raw_blks = xa_be_wasm_split_data_blocks(xa_norm_insts(xa_air_pool_raw_data(xa_cmod_xcmdata(mod_))), None, None, None, None, None);
    let base_ref = {
        let __th_1 = map_put(map_put(map_put(HashMap::new(), "rt_static_roots_start", true), "rt_str_empty", true), "rt_semi_size", true);
        let __th_2 = xa_be_wasm_collect_data_refs(owndata, __th_1);
        xa_be_wasm_collect_data_refs(xa_norm_insts(reverse(d7)), __th_2)
    };
    let jf = xa_be_wasm_joint_loop(export_fidxs, HashMap::new(), HashMap::new(), None, base_ref, nth(0, sr), nth(1, sr), nth(2, sr), mod_, xa_cmod_xcmfunord(mod_), reverse(xa_cmod_xcmstrord(mod_)), rt_blks, raw_blks, mc3, oob_fidx);
    let live_seen = nth(0, jf);
    let ref_final = nth(1, jf);
    let mc3b = xa_be_wasm_alloc_thunks(nth(4, jf), mc3);
    let tail_rev = xa_be_wasm_build_tail_rev(mod_, ref_final);
    let rtdata = xa_be_wasm_flatten_live_blks(rt_blks, ref_final, None);
    let raw_kept = xa_be_wasm_flatten_live_blks(raw_blks, ref_final, None);
    let own_kept = if al_truthy(&(mc3b.get("mcu-nogc"))) {
        xa_be_wasm_shake_own_data(owndata, ref_final, pairp(mc3b.get("thunk-ord")), None)
    } else {
        owndata
    };
    let udata = {
        let __th_1 = d7;
        let __th_2 = xa_emit_data_strs(nth(2, jf), mod_, __th_1);
        let __th_3 = xa_rev_prepend(raw_kept, __th_2);
        let __th_4 = xa_emit_data_fnclos(nth(3, jf), mod_, __th_3);
        let __th_5 = xa_rev_prepend(reverse(tail_rev), __th_4);
        let __th_6 = reverse(__th_5);
        xa_norm_insts(__th_6)
    };
    let data_raw = xa_append_fast(rtdata, xa_append_fast(udata, own_kept));
    let dd = xa_be_wasm_dedup_loop(data_raw, 0, HashMap::new(), HashMap::new(), None);
    let data_all = head(dd);
    let daliases = tail(dd);
    let base = xa_be_wasm_data_base(mc3b);
    let p1 = xa_be_wasm_data_pass1(data_all, base, HashMap::new());
    let ffi_base = xa_be_wasm_align(
        (if al_truthy(&(mc3b.get("mcu-nogc"))) { al_wrap((head(p1) + 4096)) } else { head(p1) }),
        65536
    );
    let ffi_limit = (ffi_base + xa_be_wasm_ffi_size(mc3b));
    let mmap_base = ffi_limit;
    let amap0 = xa_be_wasm_apply_aliases(map_keys(daliases), daliases, tail(p1));
    let amap = {
        let __th_1 = amap0;
        let __th_2 = xa_be_wasm_mput("rt_wasm_scratch_cells", xa_be_wasm_scratch(mc3b), __th_1);
        let __th_3 = xa_be_wasm_mput("rt_wasm_mmap_base", mmap_base, __th_2);
        let __th_4 = xa_be_wasm_mput("rt_wasm_ffi_base", ffi_base, __th_3);
        xa_be_wasm_mput("rt_wasm_ffi_limit", ffi_limit, __th_4)
    };
    let p2 = xa_be_wasm_data_pass2(data_all, base, amap, mc3b, None);
    let segs = xa_be_wasm_segments(reverse(head(p2)), base);
    vec![segs, amap, ffi_base, ffi_limit, mmap_base, tail(p2), live_seen]
}

/// Map every user function label (flbl and clbl) in `fn-lbl-map` back to its AIR function name.
// local
fn xa_be_wasm_ufn_lbl_rev(flm: Val, ks: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let nm = head(ks);
        let h = flm.get(nm);
        if h.is_none() {
            xa_be_wasm_ufn_lbl_rev(flm, tail(ks), m)
        } else {
            let m1 = (if stringp(nth(0, h)) { map_put(m, nth(0, h), nm) } else { m });
            let m2 = (if stringp(nth(1, h)) { map_put(m1, nth(1, h), nm) } else { m1 });
            xa_be_wasm_ufn_lbl_rev(flm, tail(ks), m2)
        }
    }
}

/// Resolve an AIR callee or label string `s` to a user function name in `ufn-set`, or nil.
// local
fn xa_be_wasm_ufn_resolve(s: Val, ufn_set: Val, lbl_rev: Val) -> Val {
    if (!stringp(s)) {
        None
    } else if (!ufn_set.get(s).is_none()) {
        s
    } else {
        let hit = lbl_rev.get(s);
        if (stringp(hit) && (!ufn_set.get(hit).is_none())) {
            hit
        } else {
            None
        }
    }
}

/// Collect user function names referenced by instructions `i..n-1` of a block.
// local
fn xa_be_wasm_ufn_scan_insts(insts: Val, i: Val, n: Val, ufn_set: Val, lbl_rev: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let cand = (if ((op == "call") || (op == "call.u") || (op == "h.clo.new")) { xa_air_v_callee_name(args) } else { (if (op == "l.sym.addr") { xa_air_v_op_arg1(head(args)).to_string() } else { None }) });
        let hit = (if cand.is_none() { None } else { xa_be_wasm_ufn_resolve(cand, ufn_set, lbl_rev) });
        xa_be_wasm_ufn_scan_insts(insts, al_wrap((i + 1)), n, ufn_set, lbl_rev, (if hit.is_none() { acc } else { cons(hit, acc) }))
    }
}

/// Collect user function names referenced by blocks `bi..nb-1` (instructions and terminators).
// local
fn xa_be_wasm_ufn_scan_blks(blks: Val, bi: Val, nb: Val, ufn_set: Val, lbl_rev: Val, acc: Val) -> Val {
    if (bi >= nb) {
        acc
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let insts = xa_air_blk_insts(b);
        let a1 = xa_be_wasm_ufn_scan_insts(insts, 0, xa_air_v_ninsts(insts), ufn_set, lbl_rev, acc);
        let tm = xa_air_blk_term(b);
        let op = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let hit = if ((op == "tailcall") || (op == "tailcall.u")) {
            xa_be_wasm_ufn_resolve(xa_air_v_callee_name(xa_air_term_args(tm)), ufn_set, lbl_rev)
        } else {
            None
        };
        xa_be_wasm_ufn_scan_blks(blks, al_wrap((bi + 1)), nb, ufn_set, lbl_rev, (if hit.is_none() { a1 } else { cons(hit, a1) }))
    }
}

/// Worklist DFS marking every user function transitively reachable from `wl`.
// local
fn xa_be_wasm_ufn_reach(wl: Val, seen: Val, fn_map: Val, ufn_set: Val, lbl_rev: Val) -> Val {
    if wl.is_none() {
        seen
    } else if (!seen.get(head(wl)).is_none()) {
        xa_be_wasm_ufn_reach(tail(wl), seen, fn_map, ufn_set, lbl_rev)
    } else {
        let nm = head(wl);
        let f = fn_map.get(nm);
        let blks = (if f.is_none() { None } else { xa_air_fn_blocks(f) });
        let refs = if blks.is_none() {
            None
        } else {
            xa_be_wasm_ufn_scan_blks(blks, 0, xa_air_v_nblks(blks), ufn_set, lbl_rev, None)
        };
        xa_be_wasm_ufn_reach(xa_rev_prepend(refs, tail(wl)), map_put(seen, nm, true), fn_map, ufn_set, lbl_rev)
    }
}

/// Index AIR functions by name into `(cons name->fn name->t)`.
// local
fn xa_be_wasm_index_fns(fns: Val, fn_m: Val, set_m: Val) -> Val {
    if fns.is_none() {
        cons(fn_m, set_m)
    } else {
        let f = head(fns);
        let nm = xa_air_fn_name(f);
        xa_be_wasm_index_fns(tail(fns), map_put(fn_m, nm, f), map_put(set_m, nm, true))
    }
}

/// Collect export-c Alien target names into root list `acc`.
// local
fn xa_be_wasm_exp_targets(exps: Val, acc: Val) -> Val {
    if exps.is_none() {
        acc
    } else {
        xa_be_wasm_exp_targets(tail(exps), cons(xa_ffi_exp_alien_fn(head(exps)), acc))
    }
}

/// Filter AIR functions to those marked in `seen`, preserving module order.
// local
fn xa_be_wasm_filter_air_fns(fns: Val, seen: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let f = head(fns);
        xa_be_wasm_filter_air_fns(tail(fns), seen, (if seen.get(xa_air_fn_name(f)).is_none() { acc } else { cons(f, acc) }))
    }
}

/// Collect callback Alien target names from `cbs` into root list `acc`.
// local
fn xa_be_wasm_cb_targets(cbs: Val, acc: Val) -> Val {
    if cbs.is_none() {
        acc
    } else {
        xa_be_wasm_cb_targets(tail(cbs), cons(nth(1, head(cbs)), acc))
    }
}

/// Map every live AIR function name in `kept` to its function code label `flbl` via `fn-lbl-map`.
// local
fn xa_obj_kept_flbls(kept: Val, flm: Val, m: Val) -> Val {
    if kept.is_none() {
        m
    } else {
        let nm = xa_air_fn_name(head(kept));
        let h = flm.get(nm);
        xa_obj_kept_flbls(tail(kept), flm, (if (pairp(h) && stringp(nth(0, h))) { map_put(m, nth(0, h), true) } else { m }))
    }
}

/// Shake dead user AIR functions from entry roots (`main`/`xa-cli-main`, `top-fn`, `export-c` and `ffi-callback`
/// targets) before codegen & runtime lowering. Returns `(list shaken-lmod kept-fn-map kept-flbl-map)`.
pub fn xa_obj_shake_user_lmod_pair(lmod: Val, cmod: Val, top_fn: Val, fn_lbl_map: Val, lib_p: Val, exps: Val, cbs: Val) -> Val {
    let ufns = xa_air_mod_funcs(lmod);
    let idx = xa_be_wasm_index_fns(ufns, HashMap::new(), HashMap::new());
    let fn_m = head(idx);
    let ufn_set = tail(idx);
    let lbl_rev = xa_be_wasm_ufn_lbl_rev(fn_lbl_map, map_keys(fn_lbl_map), HashMap::new());
    let r0 = xa_be_wasm_cb_targets(cbs, xa_be_wasm_exp_targets(exps, None));
    let r1 = (if (stringp(top_fn) && (!ufn_set.get(top_fn).is_none())) { cons(top_fn, r0) } else { r0 });
    let r2 = if al_truthy(&(lib_p)) {
        r1
    } else {
        {
            let ra = (if (!ufn_set.get("xa-cli-main").is_none()) { cons("xa-cli-main", r1) } else { r1 });
            if (!ufn_set.get("main").is_none()) {
                cons("main", ra)
            } else {
                ra
            }
        }
    };
    let seen = xa_be_wasm_ufn_reach(r2, HashMap::new(), fn_m, ufn_set, lbl_rev);
    let kept = xa_be_wasm_filter_air_fns(ufns, seen, None);
    let kflbls = xa_obj_kept_flbls(kept, fn_lbl_map, HashMap::new());
    vec![
        xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), kept, xa_air_mod_attrs(lmod)),
        seen,
        kflbls
    ]
}

/// Shake dead user AIR functions from Wasm32 entry roots (`main`/`xa-cli-main`, `top-fn`, `export-c` targets) before
/// runtime lowering so dead user modules never pull in runtime routines, symbols, or quotes.
pub fn xa_be_wasm_shake_user_lmod(lmod: Val, cmod: Val, top_fn: Val, fn_lbl_map: Val, lib_p: Val, exps: Val) -> Val {
    let ufns = xa_air_mod_funcs(lmod);
    let idx = xa_be_wasm_index_fns(ufns, HashMap::new(), HashMap::new());
    let fn_m = head(idx);
    let ufn_set = tail(idx);
    let lbl_rev = xa_be_wasm_ufn_lbl_rev(fn_lbl_map, map_keys(fn_lbl_map), HashMap::new());
    let r0 = xa_be_wasm_exp_targets(exps, None);
    let r1 = if ((!xa_cmod_xcmtops(cmod).is_none()) && stringp(top_fn) && (!ufn_set.get(top_fn).is_none())) {
        cons(top_fn, r0)
    } else {
        r0
    };
    let r2 = (if al_truthy(&(lib_p)) { r1 } else { (if (!ufn_set.get("xa-cli-main").is_none()) { cons("xa-cli-main", r1) } else { (if (!ufn_set.get("main").is_none()) { cons("main", r1) } else { r1 }) }) });
    let seen = xa_be_wasm_ufn_reach(r2, HashMap::new(), fn_m, ufn_set, lbl_rev);
    let kept = xa_be_wasm_filter_air_fns(ufns, seen, None);
    xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), kept, xa_air_mod_attrs(lmod))
}

/// True when string `s` contains substring `needle`.
// local
fn xa_be_wasm_str_has_p(s: Val, needle: Val) -> Val {
    (stringp(s) && (string_find(s, needle, 0) >= 0))
}

/// Mark all optional subtypes conservatively present (used when a dynamic allocation header is seen).
// local
fn xa_be_wasm_caps_all_subtypes(m: Val) -> Val {
    let __th_1 = m;
    let __th_2 = xa_be_wasm_mput("uses-heap", true, __th_1);
    let __th_3 = xa_be_wasm_mput("has-f64", true, __th_2);
    let __th_4 = xa_be_wasm_mput("has-f32v", true, __th_3);
    let __th_5 = xa_be_wasm_mput("has-f64v", true, __th_4);
    let __th_6 = xa_be_wasm_mput("has-i32v", true, __th_5);
    let __th_7 = xa_be_wasm_mput("has-i64v", true, __th_6);
    let __th_8 = xa_be_wasm_mput("has-u8v", true, __th_7);
    let __th_9 = xa_be_wasm_mput("has-f64s", true, __th_8);
    let __th_10 = xa_be_wasm_mput("has-i64s", true, __th_9);
    let __th_11 = xa_be_wasm_mput("has-slice", true, __th_10);
    let __th_12 = xa_be_wasm_mput("has-map", true, __th_11);
    let __th_13 = xa_be_wasm_mput("has-vec", true, __th_12);
    let __th_14 = xa_be_wasm_mput("has-big", true, __th_13);
    let __th_15 = xa_be_wasm_mput("has-pid", true, __th_14);
    let __th_16 = xa_be_wasm_mput("has-ext-bytes", true, __th_15);
    xa_be_wasm_mput("has-mut-bytes", true, __th_16)
}

/// Update capability flags from an immediate `l.alloc` / `l.alloc.fill` header word.
// local
fn xa_be_wasm_caps_alloc_hdr(op_h: Val, m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op_h), sym("imm-i")))) {
        xa_be_wasm_caps_all_subtypes(m)
    } else {
        let sub = (xa_air_v_op_arg1(op_h) & 248);
        if (sub == 24) {
            map_put(map_put(m, "uses-heap", true), "uses-syms", true)
        } else if (sub == 48) {
            map_put(map_put(m, "uses-heap", true), "has-big", true)
        } else if (sub == 56) {
            map_put(map_put(m, "uses-heap", true), "has-f64v", true)
        } else if (sub == 72) {
            map_put(map_put(m, "uses-heap", true), "has-pid", true)
        } else if (sub == 88) {
            map_put(map_put(m, "uses-heap", true), "has-f32v", true)
        } else if (sub == 104) {
            map_put(map_put(m, "uses-heap", true), "has-vec", true)
        } else if (sub == 120) {
            map_put(map_put(map_put(m, "uses-heap", true), "has-f64s", true), "has-f64", true)
        } else if (sub == 136) {
            map_put(map_put(m, "uses-heap", true), "has-i64v", true)
        } else if (sub == 64) {
            map_put(map_put(m, "uses-heap", true), "has-ext-bytes", true)
        } else if (sub == 96) {
            map_put(map_put(m, "uses-heap", true), "has-mut-bytes", true)
        } else if (sub == 152) {
            map_put(map_put(m, "uses-heap", true), "has-i64s", true)
        } else if (sub == 168) {
            map_put(map_put(m, "uses-heap", true), "has-map", true)
        } else if (sub == 184) {
            map_put(map_put(m, "uses-heap", true), "has-i32v", true)
        } else if (sub == 200) {
            map_put(map_put(m, "uses-heap", true), "has-slice", true)
        } else if (sub == 216) {
            map_put(map_put(m, "uses-heap", true), "has-f64", true)
        } else if (sub == 248) {
            map_put(map_put(m, "uses-heap", true), "has-u8v", true)
        } else {
            map_put(m, "uses-heap", true)
        }
    }
}

/// Update capability flags from a runtime callee or builtin-closure target name `nm`.
// local
fn xa_be_wasm_caps_rt_name(nm: Val, m: Val) -> Val {
    if ((!stringp(nm)) || (!(al_truthy(&(string_eq_at(nm, 0, "rt_")))))) {
        m
    } else {
        let m0 = if (al_truthy(&(xa_be_wasm_rt_nogc_p(nm))) ||
                al_truthy(&(string_eq_at(nm, 0, "rt_err_"))) ||
                (nm == "rt_fatal_str") ||
                (nm == "rt_div_zero") ||
                (nm == "rt_prim_oob") ||
                (nm == "rt_sb_stack_err")) {
            m
        } else {
            map_put(m, "uses-heap", true)
        };
        let m1 = if ((nm == "rt_intern_buf") ||
                (nm == "rt_intern_buf_ptr") ||
                (nm == "rt_b_string_to_symbol") ||
                (nm == "rt_b_sym") ||
                (nm == "rt_str_range_to_sym") ||
                (nm == "rt_b_slice_to_symbol") ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "parse_lisp"))) ||
                (nm == "rt_b_format_program") ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "wire_dec")))) {
            map_put(m0, "uses-syms", true)
        } else {
            m0
        };
        let m2 = if (al_truthy(&(string_eq_at(nm, 0, "rt_arena_"))) ||
                (nm == "rt_b_pmap_vec") ||
                (nm == "rt_b_pfold") ||
                (nm == "rt_b_par_run") ||
                (nm == "rt_b_future") ||
                (nm == "rt_b_force")) {
            map_put(m1, "uses-arena", true)
        } else {
            m1
        };
        let m3 = if (al_truthy(&(xa_be_wasm_str_has_p(nm, "ffi_cleanup"))) ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "val_to_cstr")))) {
            map_put(m2, "uses-ffi-cleanup", true)
        } else {
            m2
        };
        let m4 = if (al_truthy(&(xa_be_wasm_str_has_p(nm, "f64"))) ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "f32"))) ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "f16"))) ||
                (nm == "rt_b_sys_wall_seconds") ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "parse_lisp"))) ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "wire_dec")))) {
            map_put(m3, "has-f64", true)
        } else {
            m3
        };
        let m5 = if (al_truthy(&(xa_be_wasm_str_has_p(nm, "f32_vec"))) ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "ext_bytes_f32")))) {
            map_put(m4, "has-f32v", true)
        } else {
            m4
        };
        let m6 = if (al_truthy(&(xa_be_wasm_str_has_p(nm, "f64_vec"))) ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "ext_bytes_f32_dot_batch"))) ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "ext_bytes_f32_beam_search"))) ||
                (nm == "rt_b_f32_vec_dot_batch") ||
                (nm == "rt_b_f32_vec_dot_rows")) {
            map_put(m5, "has-f64v", true)
        } else {
            m5
        };
        let m7 = if (al_truthy(&(xa_be_wasm_str_has_p(nm, "i32_vec"))) ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "ext_bytes_f32_dot_batch")))) {
            map_put(m6, "has-i32v", true)
        } else {
            m6
        };
        let m8 = if (al_truthy(&(xa_be_wasm_str_has_p(nm, "i64_vec"))) ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "ext_bytes_f32_beam_search")))) {
            map_put(m7, "has-i64v", true)
        } else {
            m7
        };
        let m9 = if (al_truthy(&(xa_be_wasm_str_has_p(nm, "u8_vec"))) ||
                (nm == "rt_b_bytes_from_tvec") ||
                (nm == "rt_b_fd_pread_u8")) {
            map_put(m8, "has-u8v", true)
        } else {
            m8
        };
        let m10 = if al_truthy(&(xa_be_wasm_str_has_p(nm, "slice"))) {
            map_put(m9, "has-slice", true)
        } else {
            m9
        };
        let m10b = if al_truthy(&(xa_be_wasm_str_has_p(nm, "ext_bytes"))) {
            map_put(m10, "has-ext-bytes", true)
        } else {
            m10
        };
        let m10c = if al_truthy(&(xa_be_wasm_str_has_p(nm, "mut_bytes"))) {
            map_put(m10b, "has-mut-bytes", true)
        } else {
            m10b
        };
        let m11 = if (al_truthy(&(xa_be_wasm_str_has_p(nm, "_map"))) ||
                (nm == "rt_b_make_map") ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "parse_lisp"))) ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "wire_dec")))) {
            map_put(m10c, "has-map", true)
        } else {
            m10c
        };
        let m12 = if (al_truthy(&(xa_be_wasm_str_has_p(nm, "_vec"))) ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "vecx"))) ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "parse_lisp"))) ||
                al_truthy(&(xa_be_wasm_str_has_p(nm, "wire_dec")))) {
            map_put(m11, "has-vec", true)
        } else {
            m11
        };
        let m12b = if ((nm == "rt_b_spawn") || (nm == "rt_b_self") || (nm == "rt_b_make_pid")) {
            map_put(m12, "has-pid", true)
        } else {
            m12
        };
        let m13 = if al_truthy(&(xa_be_wasm_str_has_p(nm, "wire_dec"))) {
            xa_be_wasm_caps_all_subtypes(m12b)
        } else {
            m12b
        };
        if (al_truthy(&(xa_be_wasm_str_has_p(nm, "big"))) ||
            (nm == "rt_cstr_to_num") ||
            (nm == "rt_i64_to_val") ||
            (nm == "rt_u64_to_val") ||
            (nm == "rt_w1d_u64_to_val") ||
            (nm == "rt_w1d_i64_to_val") ||
            (nm == "rt_w1d_i128_to_val") ||
            al_truthy(&(xa_be_wasm_str_has_p(nm, "rt_b_u64"))) ||
            (nm == "rt_w1d_raws_at") ||
            (nm == "rt_add2") ||
            (nm == "rt_sub2") ||
            (nm == "rt_mul2") ||
            (nm == "rt_div2") ||
            (nm == "rt_mod2") ||
            (nm == "rt_add2_fold") ||
            (nm == "rt_sub2_fold") ||
            (nm == "rt_mul2_fold") ||
            (nm == "rt_neg") ||
            (nm == "rt_b_add") ||
            (nm == "rt_b_sub") ||
            (nm == "rt_b_mul") ||
            (nm == "rt_b_int") ||
            (nm == "rt_b_string_to_number") ||
            (nm == "rt_b_f64_to_int") ||
            (nm == "rt_b_f64_to_bits") ||
            (nm == "rt_b_sys_time_ns") ||
            (nm == "rt_b_bytes_u64_at") ||
            (nm == "rt_b_bytes_i64_at") ||
            (nm == "rt_b_bytes_xxh64") ||
            (nm == "rt_b_i32_vec_sum") ||
            (nm == "rt_b_i32_vec_dot") ||
            (nm == "rt_vref_i64s") ||
            (nm == "rt_ext_bytes_u64_at") ||
            (nm == "rt_ext_bytes_i64_at") ||
            al_truthy(&(xa_be_wasm_str_has_p(nm, "parse_lisp"))) ||
            al_truthy(&(xa_be_wasm_str_has_p(nm, "wire_dec"))) ||
            (nm == "rt_ffi_i64_to_val") ||
            (nm == "rt_ffi_u64_to_val") ||
            (nm == "rt_ffi_read_i64") ||
            (nm == "rt_ffi_read_u64_be") ||
            al_truthy(&(xa_be_wasm_str_has_p(nm, "i64_vec")))) {
            map_put(m13, "has-big", true)
        } else {
            m13
        }
    }
}

/// Push vector elements `0..i` of `v` onto worklist `wl`.
// local
fn xa_be_wasm_caps_push_vec(v: Val, i: Val, wl: Val) -> Val {
    if (i < 0) {
        wl
    } else {
        xa_be_wasm_caps_push_vec(v, al_wrap((i - 1)), cons(al_vec_ref(v, i), wl))
    }
}

/// Push map keys and values of `mp` onto worklist `wl`.
// local
fn xa_be_wasm_caps_push_map(ks: Val, mp: Val, wl: Val) -> Val {
    if ks.is_none() {
        wl
    } else {
        let k = head(ks);
        xa_be_wasm_caps_push_map(tail(ks), mp, cons(k, cons(mp.get(k), wl)))
    }
}

/// Recursively scan quoted/data constant payloads on worklist `wl` for floats, BigInts, symbols, vecs, and maps.
// local
fn xa_be_wasm_caps_scan_qval(wl: Val, m: Val) -> Val {
    if wl.is_none() {
        m
    } else {
        let x = head(wl);
        let rem = tail(wl);
        if x.is_none() {
            xa_be_wasm_caps_scan_qval(rem, m)
        } else if f64p(x) {
            xa_be_wasm_caps_scan_qval(rem, map_put(m, "has-f64", true))
        } else if numberp(x) {
            xa_be_wasm_caps_scan_qval(rem, if al_truthy(&(xa_be_a64_fixnum_fits(x))) {
                m
            } else {
                map_put(map_put(m, "has-big", true), "uses-heap", true)
            })
        } else if symbolp(x) {
            xa_be_wasm_caps_scan_qval(rem, if (string_downcase(x.to_string()) == "t") {
                m
            } else {
                map_put(map_put(m, "uses-syms", true), "uses-heap", true)
            })
        } else if (pairp(x) && al_eq(head(x), sym("__xa_vec_lit"))) {
            xa_be_wasm_caps_scan_qval(cons(tail(x), rem), map_put(map_put(m, "has-vec", true), "uses-heap", true))
        } else if (pairp(x) && al_eq(head(x), sym("__xa_map_lit"))) {
            xa_be_wasm_caps_scan_qval(cons(tail(x), rem), map_put(map_put(m, "has-map", true), "uses-heap", true))
        } else if pairp(x) {
            xa_be_wasm_caps_scan_qval(cons(head(x), cons(tail(x), rem)), map_put(m, "uses-heap", true))
        } else if vecp(x) {
            xa_be_wasm_caps_scan_qval(xa_be_wasm_caps_push_vec(x, al_wrap((x.len() - 1)), rem), map_put(map_put(map_put(m, "has-vec", true), "uses-syms", true), "uses-heap", true))
        } else if mapp(x) {
            xa_be_wasm_caps_scan_qval(xa_be_wasm_caps_push_map(map_keys(x), x, rem), map_put(map_put(map_put(m, "has-map", true), "uses-syms", true), "uses-heap", true))
        } else {
            xa_be_wasm_caps_scan_qval(rem, m)
        }
    }
}

/// Update capability flags from an `imm-data` label looked up in `dm` (scanning vector/map/pair payloads recursively).
// local
fn xa_be_wasm_caps_data_lbl(lbl: Val, dm: Val, m: Val) -> Val {
    let e = (if dm.is_none() { None } else { dm.get(lbl) });
    if e.is_none() {
        m
    } else {
        let kd = nth(0, e);
        let pl = nth(1, e);
        if (kd == "symbol") {
            map_put(map_put(m, "uses-syms", true), "uses-heap", true)
        } else if (kd == "bigint") {
            map_put(map_put(m, "has-big", true), "uses-heap", true)
        } else if (kd == "f64") {
            map_put(m, "has-f64", true)
        } else if (kd == "u8-vec") {
            map_put(m, "has-u8v", true)
        } else if (kd == "i32-vec") {
            map_put(m, "has-i32v", true)
        } else if (kd == "i64-vec") {
            map_put(m, "has-i64v", true)
        } else if (kd == "map") {
            xa_be_wasm_caps_scan_qval(vec![pl], map_put(map_put(map_put(m, "has-map", true), "uses-syms", true), "uses-heap", true))
        } else if (kd == "vec") {
            xa_be_wasm_caps_scan_qval(vec![pl], map_put(map_put(map_put(m, "has-vec", true), "uses-syms", true), "uses-heap", true))
        } else if (kd == "pair") {
            xa_be_wasm_caps_scan_qval(vec![pl], map_put(m, "uses-heap", true))
        } else {
            m
        }
    }
}

/// Update capability flags from one operand list `ops` (`const-p` true only for `h.const` where `imm-sym`/`imm-i` are values).
// local
fn xa_be_wasm_caps_ops(ops: Val, dm: Val, const_p: Val, m: Val) -> Val {
    if ops.is_none() {
        m
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        let a1 = xa_air_v_op_arg1(op);
        let m1 = (if (al_truthy(&(const_p)) && al_eq(tg, sym("imm-sym"))) { if (string_downcase(a1.to_string()) == "t") {
            m
        } else {
            map_put(map_put(m, "uses-syms", true), "uses-heap", true)
        } } else { (if al_eq(tg, sym("imm-f")) { map_put(m, "has-f64", true) } else { (if (al_truthy(&(const_p)) &&
            al_eq(tg, sym("imm-i")) &&
            numberp(a1) &&
            (!f64p(a1)) &&
            (!al_truthy(&(xa_be_a64_fixnum_fits(a1))))) { map_put(map_put(m, "has-big", true), "uses-heap", true) } else { (if al_eq(tg, sym("imm-data")) { xa_be_wasm_caps_data_lbl(a1, dm, m) } else { m }) }) }) });
        xa_be_wasm_caps_ops(tail(ops), dm, const_p, m1)
    }
}

/// Scan instructions `i..n-1` of a user AIR block updating capability flags `m`.
// local
fn xa_be_wasm_caps_insts(insts: Val, i: Val, n: Val, dm: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let m1 = xa_be_wasm_caps_ops(args, dm, (op == "h.const"), m);
        let m2 = (if ((op == "call") || (op == "call.u") || (op == "call.rt")) { xa_be_wasm_caps_rt_name(xa_air_v_callee_name(args), m1) } else { (if ((op == "l.alloc") || (op == "l.alloc.fill")) { xa_be_wasm_caps_alloc_hdr(nth(1, args), m1) } else { (if (op == "h.clo.new") { {
            let m1b = (if (xa_list_len(args) > 1) { map_put(m1, "uses-heap", true) } else { m1 });
            let bi = xa_builtin_info(xa_air_v_callee_name(args));
            if bi.is_none() {
                m1b
            } else {
                xa_be_wasm_caps_rt_name(nth(1, bi), m1b)
            }
        } } else { (if ((op == "h.arena.enter") || (op == "h.arena.exit")) { map_put(map_put(m1, "uses-arena", true), "uses-heap", true) } else { (if ((op == "call.clo") || (op == "h.mv.call")) { map_put(m1, "uses-heap", true) } else { m1 }) }) }) }) });
        xa_be_wasm_caps_insts(insts, al_wrap((i + 1)), n, dm, m2)
    }
}

/// Scan all blocks and terminators of one user AIR function updating capability flags `m`.
// local
fn xa_be_wasm_caps_blks(blks: Val, bi: Val, nb: Val, dm: Val, m: Val) -> Val {
    if (bi >= nb) {
        m
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let insts = xa_air_blk_insts(b);
        let m1 = xa_be_wasm_caps_insts(insts, 0, xa_air_v_ninsts(insts), dm, m);
        let tm = xa_air_blk_term(b);
        let op = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let args = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let m2 = xa_be_wasm_caps_ops(args, dm, None, m1);
        let m3 = if ((op == "tailcall") || (op == "tailcall.u") || (op == "tailcall.rt")) {
            xa_be_wasm_caps_rt_name(xa_air_v_callee_name(args), m2)
        } else {
            m2
        };
        xa_be_wasm_caps_blks(blks, al_wrap((bi + 1)), nb, dm, m3)
    }
}

/// Scan all user functions `fns` for capability flags.
// local
fn xa_be_wasm_caps_fns(fns: Val, dm: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        let blks = xa_air_fn_blocks(head(fns));
        xa_be_wasm_caps_fns(tail(fns), dm, xa_be_wasm_caps_blks(blks, 0, xa_air_v_nblks(blks), dm, m))
    }
}

/// Update capability flags from export-c parameter types (which allocate strings/f64/BigInts on entry).
// local
fn xa_be_wasm_caps_exp_params(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let ty = tail(head(ps)).to_string();
        let m1 = (if ((ty == "f64") || (ty == "f32")) { map_put(map_put(m, "has-f64", true), "uses-heap", true) } else { (if ((ty == "i64") || (ty == "u64") || (ty == "int")) { map_put(map_put(m, "has-big", true), "uses-heap", true) } else { (if ((ty == "c-str") || (ty == "c-bytes")) { map_put(m, "uses-heap", true) } else { (if (ty == "c-mut-bytes") { map_put(map_put(map_put(m, "uses-heap", true), "uses-ffi-cleanup", true), "has-mut-bytes", true) } else { m }) }) }) });
        xa_be_wasm_caps_exp_params(tail(ps), m1)
    }
}

/// Update capability flags across all export-c descriptors `exps`.
// local
fn xa_be_wasm_caps_exps(exps: Val, m: Val) -> Val {
    if exps.is_none() {
        m
    } else {
        xa_be_wasm_caps_exps(tail(exps), xa_be_wasm_caps_exp_params(xa_ffi_exp_params(head(exps)), m))
    }
}

/// Update capability flags from all referenced builtin-closure target names `flbls`.
// local
fn xa_be_wasm_caps_flbls(flbls: Val, m: Val) -> Val {
    if flbls.is_none() {
        m
    } else {
        xa_be_wasm_caps_flbls(tail(flbls), xa_be_wasm_caps_rt_name(head(flbls), m))
    }
}

/// Update capability flags from extern-c return types (host imports returning f64/f32/i64/u64 can introduce floats/BigInts).
// local
fn xa_be_wasm_caps_exts(exts: Val, m: Val) -> Val {
    if exts.is_none() {
        m
    } else {
        let rt = xa_ffi_ext_ret(head(exts)).to_string();
        let m1 = (if ((rt == "f64") || (rt == "f32")) { map_put(map_put(m, "has-f64", true), "uses-heap", true) } else { (if ((rt == "i64") || (rt == "u64") || (rt == "int")) { map_put(map_put(m, "has-big", true), "uses-heap", true) } else { m }) });
        xa_be_wasm_caps_exts(tail(exts), m1)
    }
}

/// Compute closed-world capability and constructible-subtype flags for a shaken wasm32 user module.
pub fn xa_be_wasm_analyze_caps(lmod: Val, dm: Val, exps: Val, exts: Val, bclo_flbls: Val) -> Val {
    let m0 = if pairp(exts) {
        xa_be_wasm_caps_exts(exts, map_put(HashMap::new(), "uses-ffi-cleanup", true))
    } else {
        HashMap::new()
    };
    let m1 = xa_be_wasm_caps_exps(exps, m0);
    let m2 = xa_be_wasm_caps_flbls(bclo_flbls, m1);
    let m3 = xa_be_wasm_caps_fns(xa_air_mod_funcs(lmod), dm, m2);
    if al_truthy(&(m3.get("uses-syms"))) {
        map_put(m3, "uses-heap", true)
    } else {
        m3
    }
}

/// Scan compiled record bodies for referenced `xsym_*`, `xbig_*`, and `xq_*` data labels into set `m`.
// local
fn xa_be_wasm_rec_data_lbls(rev: Val, m: Val) -> Val {
    if rev.is_none() {
        m
    } else {
        let x = head(rev);
        xa_be_wasm_rec_data_lbls(tail(rev), if (pairp(x) && (al_eq(head(x), sym("a32")) || al_eq(head(x), sym("a64")))) {
            map_put(m, nth(1, x), true)
        } else {
            m
        })
    }
}

/// Collect referenced data labels across a list of compiled function records.
// local
fn xa_be_wasm_recs_data_lbls(recs: Val, m: Val) -> Val {
    if recs.is_none() {
        m
    } else {
        xa_be_wasm_recs_data_lbls(tail(recs), xa_be_wasm_rec_data_lbls(nth(4, head(recs)), m))
    }
}

/// Filter `(id . val)` entries to those whose `<pfx><id>` label appears in `ref`.
// local
fn xa_be_wasm_filter_id_ents(ents: Val, pfx: Val, mod_: Val, ref_: Val, acc: Val) -> Val {
    if ents.is_none() {
        reverse(acc)
    } else {
        let ent = head(ents);
        let lbl = xa_obj_sym(pfx, head(ent), mod_);
        xa_be_wasm_filter_id_ents(tail(ents), pfx, mod_, ref_, (if ref_.get(lbl).is_none() { acc } else { cons(ent, acc) }))
    }
}

/// Collect symbol and BigInt labels needed by quoted literal `qv` onto set `ref`.
// local
fn xa_be_wasm_quote_refs(qv: Val, mod_: Val, ref_: Val) -> Val {
    if qv.is_none() {
        ref_
    } else if symbolp(qv) {
        let low = string_downcase(qv.to_string());
        if (low == "t") {
            ref_
        } else {
            let hit = xa_sb_get(low, xa_cmod_xcmsyms(mod_));
            if hit.is_none() {
                ref_
            } else {
                map_put(ref_, xa_obj_sym("xsym_", tail(hit), mod_), true)
            }
        }
    } else if (numberp(qv) && (!f64p(qv)) && (!al_truthy(&(xa_be_a64_fixnum_fits(qv))))) {
        let hit = xa_sb_get(number_to_string(qv), xa_cmod_xcmbigs(mod_));
        if hit.is_none() {
            ref_
        } else {
            map_put(ref_, xa_obj_sym("xbig_", tail(hit), mod_), true)
        }
    } else if pairp(qv) {
        xa_be_wasm_quote_refs_list(qv, mod_, ref_)
    } else {
        ref_
    }
}

/// Collect symbol and BigInt labels across a quoted list spine (including dotted tails).
// local
fn xa_be_wasm_quote_refs_list(xs: Val, mod_: Val, ref_: Val) -> Val {
    if xs.is_none() {
        ref_
    } else if pairp(xs) {
        xa_be_wasm_quote_refs_list(tail(xs), mod_, xa_be_wasm_quote_refs(head(xs), mod_, ref_))
    } else {
        xa_be_wasm_quote_refs(xs, mod_, ref_)
    }
}

/// Collect symbol and BigInt labels across all live quotes `quos`.
// local
fn xa_be_wasm_quotes_refs(quos: Val, mod_: Val, ref_: Val) -> Val {
    if quos.is_none() {
        ref_
    } else {
        xa_be_wasm_quotes_refs(tail(quos), mod_, xa_be_wasm_quote_refs(tail(head(quos)), mod_, ref_))
    }
}

/// Generate compact `xa_init_program`: loops over packed symbol/BigInt blobs and initializes only live quotes/tops.
/// Records `(live-syms live-bigs live-quos has-init)` in `mc3`; returns `(cons record mc3)`.
pub fn xa_be_wasm_gen_init_program_diet(top_fn: Val, recs: Val, mc0: Val) -> Val {
    let ref0 = xa_be_wasm_recs_data_lbls(recs, HashMap::new());
    let cm0 = mc0.get("cmod");
    let lquos = xa_be_wasm_filter_id_ents(reverse(xa_cmod_xcmquos(cm0)), "xq_", cm0, ref0, None);
    let mc = xa_be_wasm_q_intern_all(lquos, mc0);
    let cm = mc.get("cmod");
    let ref1 = xa_be_wasm_quotes_refs(lquos, cm, ref0);
    let lsyms = xa_be_wasm_filter_id_ents(reverse(xa_cmod_xcmsymord(cm)), "xsym_", cm, ref1, None);
    let lbigs = xa_be_wasm_filter_id_ents(reverse(xa_cmod_xcmbigord(cm)), "xbig_", cm, ref1, None);
    let has_top = ((!xa_cmod_xcmtops(cm).is_none()) && (!((xa_be_wasm_fn_info(top_fn, mc)).is_none())));
    let nsyms = xa_list_len(lsyms);
    let nbigs = xa_list_len(lbigs);
    let empty_p = ((nsyms == 0) && ((nbigs == 0) && (lquos.is_none() && (!al_truthy(&(has_top))))));
    if al_truthy(&(empty_p)) {
        cons(
            vec!["xa_init_program", None, None, None, None],
            {
                let __th_1 = mc;
                let __th_2 = xa_be_wasm_mput("live-syms", None, __th_1);
                let __th_3 = xa_be_wasm_mput("live-bigs", None, __th_2);
                let __th_4 = xa_be_wasm_mput("live-quos", None, __th_3);
                xa_be_wasm_mput("has-init", None, __th_4)
            }
        )
    } else {
        let qsr = xa_be_wasm_qs_build(lquos, mc);
        let equos = nth(0, qsr);
        let qbss = nth(1, qsr);
        let qdata = nth(2, qsr);
        let qnc = nth(3, qsr);
        let qnr = nth(4, qsr);
        let mc1 = nth(5, qsr);
        let need_q = pairp(equos);
        let nslots = (if al_truthy(&(need_q)) { xa_be_wasm_q_need_slots(equos) } else { 0 });
        let _chk = (if al_truthy(&(need_q)) { xa_be_wasm_q_check_cap(nslots, mc1) } else { true });
        let fx = (if al_truthy(&(need_q)) { xa_be_wasm_gen_fx(0, nslots) } else { None });
        let a0 = (if al_truthy(&(need_q)) { xa_be_wasm_pro(fx, mc1, None) } else { None });
        let a1 = if (nsyms == 0) {
            a0
        } else {
            {
                let __th_1 = a0;
                let __th_2 = xa_be_wasm_addr64("xa_wasm_sym_slots_start", 0, __th_1);
                let __th_3 = xa_obj_wasm_i64_const(nsyms, __th_2);
                let __th_4 = xa_be_wasm_addr64("xa_wasm_sym_blob", 0, __th_3);
                xa_obj_wasm_call(xa_be_wasm_fidx("rt_init_syms_wasm", mc1), __th_4)
            }
        };
        let a2 = if (nbigs == 0) {
            a1
        } else {
            {
                let __th_1 = a1;
                let __th_2 = xa_be_wasm_addr64("xa_wasm_big_slots_start", 0, __th_1);
                let __th_3 = xa_obj_wasm_i64_const(nbigs, __th_2);
                let __th_4 = xa_be_wasm_addr64("xa_wasm_big_blob", 0, __th_3);
                xa_obj_wasm_call(xa_be_wasm_fidx("rt_init_bigs_wasm", mc1), __th_4)
            }
        };
        let a2q = if (qnc == 0) {
            a2
        } else {
            {
                let __th_1 = a2;
                let __th_2 = xa_be_wasm_addr32("xa_qs_cells", 0, __th_1);
                let __th_3 = xa_be_wasm_addr32("xqp_all", 0, __th_2);
                let __th_4 = xa_obj_wasm_i32_const(qnc, __th_3);
                let __th_5 = xa_be_wasm_addr32("xa_qs_src", 0, __th_4);
                let __th_6 = xa_be_wasm_addr32("xa_qs_roots", 0, __th_5);
                let __th_7 = xa_obj_wasm_i32_const(qnr, __th_6);
                xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_qs_unpack", mc1), __th_7)
            }
        };
        let r3 = if al_truthy(&(need_q)) {
            xa_be_wasm_init_quotes(equos, fx, mc1, a2q)
        } else {
            cons(a2q, mc1)
        };
        let mc3 = tail(r3);
        let a4 = if al_truthy(&(has_top)) {
            {
                let a = xa_obj_wasm_call(xa_be_wasm_fidx(top_fn, mc3), head(r3));
                let info = xa_be_wasm_fn_info(top_fn, mc3);
                if xa_be_wasm_info_rvt(info).is_none() {
                    a
                } else {
                    xa_obj_wasm_drop(xa_be_wasm_call_legacy(info, a))
                }
            }
        } else {
            head(r3)
        };
        let a5 = (if al_truthy(&(need_q)) { xa_be_wasm_epi(fx, mc3, a4) } else { a4 });
        cons(
            vec![
                "xa_init_program",
                None,
                None,
                (if al_truthy(&(need_q)) { xa_be_wasm_gen_locals() } else { None }),
                a5
            ],
            {
                let __th_1 = mc3;
                let __th_2 = xa_be_wasm_mput("live-syms", lsyms, __th_1);
                let __th_3 = xa_be_wasm_mput("live-bigs", lbigs, __th_2);
                let __th_4 = xa_be_wasm_mput("live-quos", lquos, __th_3);
                let __th_5 = xa_be_wasm_mput("qs-bss", qbss, __th_4);
                let __th_6 = xa_be_wasm_mput("qs-data", qdata, __th_5);
                xa_be_wasm_mput("has-init", true, __th_6)
            }
        )
    }
}

/// Wrap integer `v` to signed two's-complement width of AIR type `ty` (`0`/`1` for `b1`), or nil for other types.
// local
fn xa_be_wasm_pconst_wrap(v: Val, ty: Val) -> Val {
    if (ty == "b1") {
        if (al_mod(v, 2) == 0) {
            0
        } else {
            1
        }
    } else if (ty == "i8") {
        let u = al_mod(v, 256);
        if (u >= 128) {
            (u - 256)
        } else {
            u
        }
    } else if (ty == "i16") {
        let u = al_mod(v, 65536);
        if (u >= 32768) {
            (u - 65536)
        } else {
            u
        }
    } else if (ty == "i32") {
        let u = al_mod(v, 4294967296);
        if (u >= 2147483648) {
            (u - 4294967296)
        } else {
            u
        }
    } else if ((ty == "i64") || (ty == "ptr") || (ty == "val")) {
        xa_obj_wasm_norm_i64(v)
    } else {
        None
    }
}

/// AIR type name of operand `op` using function value table `valtbl`.
// local
fn xa_be_wasm_pconst_opty(op: Val, valtbl: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        xa_be_wasm_vty(xa_air_v_op_arg1(op), valtbl)
    } else {
        xa_be_wasm_tyname(xa_air_v_op_type(op, None))
    }
}

/// Look up signed 64-bit integer constant value of operand `op` under known-constant map `cm`, or nil.
// local
fn xa_be_wasm_pconst_of(op: Val, cm: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("imm-i")) {
        let v = xa_air_v_op_arg1(op);
        if numberp(v) {
            xa_obj_wasm_norm_i64(v)
        } else {
            None
        }
    } else if al_eq(tg, sym("var")) {
        cm.get(xa_air_v_op_arg1(op))
    } else {
        None
    }
}

/// Constant-fold binary integer ALU (width-wrapped) and full signed i64 compare ops under Wasm32/AIR semantics.
// local
fn xa_be_wasm_pconst_bin(op: Val, ins: Val, args: Val, cm: Val) -> Val {
    let a = xa_be_wasm_pconst_of(nth(0, args), cm);
    let b = xa_be_wasm_pconst_of(nth(1, args), cm);
    let dt = xa_be_wasm_tyname(xa_air_v_dst_type(head(xa_air_inst_dsts(ins))));
    let cmp_p = (
        (op == "l.eq") ||
        ((op == "l.ne") || ((op == "l.lt") || ((op == "l.le") || ((op == "l.gt") || (op == "l.ge")))))
    );
    if ((op == "l.and") && ((numberp(a) && (a == 0)) || (numberp(b) && (b == 0)))) {
        0
    } else if ((op == "l.or") &&
        (dt == "b1") &&
        ((numberp(a) && (!(xa_obj_wasm_norm_i32(a) == 0))) ||
            (numberp(b) && (!(xa_obj_wasm_norm_i32(b) == 0))))) {
        1
    } else if ((!numberp(a)) || (!numberp(b))) {
        None
    } else if al_truthy(&(cmp_p)) {
        let wa = xa_obj_wasm_norm_i64(a);
        let wb = xa_obj_wasm_norm_i64(b);
        if (op == "l.eq") {
            if (wa == wb) {
                1
            } else {
                0
            }
        } else if (op == "l.ne") {
            if (!(wa == wb)) {
                1
            } else {
                0
            }
        } else if (op == "l.lt") {
            if (wa < wb) {
                1
            } else {
                0
            }
        } else if (op == "l.le") {
            if (wa <= wb) {
                1
            } else {
                0
            }
        } else if (op == "l.gt") {
            if (wa > wb) {
                1
            } else {
                0
            }
        } else {
            if (wa >= wb) {
                1
            } else {
                0
            }
        }
    } else if (dt == "b1") {
        let ba = xa_obj_wasm_norm_i32(a);
        let bb = xa_obj_wasm_norm_i32(b);
        if (op == "l.and") {
            xa_obj_wasm_norm_i32((ba & bb))
        } else if (op == "l.or") {
            xa_obj_wasm_norm_i32((ba | bb))
        } else if (op == "l.xor") {
            xa_obj_wasm_norm_i32((ba ^ bb))
        } else {
            None
        }
    } else {
        let wa = xa_be_wasm_pconst_wrap(a, dt);
        let wb = xa_be_wasm_pconst_wrap(b, dt);
        if (wa.is_none() || wb.is_none()) {
            None
        } else if (op == "l.add") {
            xa_be_wasm_pconst_wrap((wa + wb), dt)
        } else if (op == "l.sub") {
            xa_be_wasm_pconst_wrap((wa - wb), dt)
        } else if ((op == "l.and") &&
            al_truthy(&(xa_be_a64_fixnum_fits(wa))) &&
            al_truthy(&(xa_be_a64_fixnum_fits(wb)))) {
            xa_be_wasm_pconst_wrap((wa & wb), dt)
        } else if ((op == "l.or") &&
            al_truthy(&(xa_be_a64_fixnum_fits(wa))) &&
            al_truthy(&(xa_be_a64_fixnum_fits(wb)))) {
            xa_be_wasm_pconst_wrap((wa | wb), dt)
        } else if ((op == "l.xor") &&
            al_truthy(&(xa_be_a64_fixnum_fits(wa))) &&
            al_truthy(&(xa_be_a64_fixnum_fits(wb)))) {
            xa_be_wasm_pconst_wrap((wa ^ wb), dt)
        } else {
            None
        }
    }
}

/// Evaluate a constant-foldable Wasm32 instruction under `cm` (TC[base]=4096, TC[sandbox]=0, cpu.has=0); returns int or nil.
// local
fn xa_be_wasm_pconst_inst(ins: Val, cm: Val, valtbl: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    if (op == "l.tc.load") {
        let ty = xa_be_wasm_imm_type(args);
        let rem = (if ty.is_none() { args } else { tail(args) });
        let sn = xa_air_v_tc_slot_name(head(rem));
        if pairp(tail(rem)) {
            None
        } else if (sn == "base") {
            4096
        } else if (sn == "sandbox") {
            0
        } else {
            None
        }
    } else if (op == "l.cpu.has") {
        0
    } else if ((op == "l.load") || (op == "l.load.imm") || (op == "l.load.acq") || (op == "l.load.sc")) {
        let ty = xa_be_wasm_imm_type(args);
        let rem = (if ty.is_none() { args } else { tail(args) });
        let ba = xa_be_wasm_pconst_of(nth(0, rem), cm);
        let oa = (if pairp(tail(rem)) { xa_be_wasm_pconst_of(nth(1, rem), cm) } else { 0 });
        if (numberp(ba) && numberp(oa) && (xa_obj_wasm_norm_i64((ba + oa)) == 4416)) {
            0
        } else {
            None
        }
    } else if ((op == "l.i64.to.ptr") || (op == "l.ptr.to.i64") || (op == "h.refine")) {
        xa_be_wasm_pconst_of(head(args), cm)
    } else if ((op == "l.zext") || (op == "l.sext") || (op == "l.trunc")) {
        let ty = xa_be_wasm_imm_type(args);
        let src = (if ty.is_none() { head(args) } else { nth(1, args) });
        let v = xa_be_wasm_pconst_of(src, cm);
        let dt = xa_be_wasm_tyname(xa_air_v_dst_type(head(xa_air_inst_dsts(ins))));
        let sty = xa_be_wasm_pconst_opty(src, valtbl);
        if (!numberp(v)) {
            None
        } else if (v == 0) {
            0
        } else if ((op == "l.sext") && (sty == "b1")) {
            if (v == 1) {
                -1
            } else {
                None
            }
        } else if (v == 1) {
            xa_be_wasm_pconst_wrap(1, dt)
        } else {
            None
        }
    } else if (op == "l.not") {
        let d = head(xa_air_inst_dsts(ins));
        let dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
        let v = xa_be_wasm_pconst_of(head(args), cm);
        if ((dt == "b1") && numberp(v)) {
            if (v == 0) {
                1
            } else {
                0
            }
        } else {
            None
        }
    } else if (op == "l.select") {
        let c = xa_be_wasm_pconst_of(nth(0, args), cm);
        if numberp(c) {
            let v = xa_be_wasm_pconst_of((if (c == 0) { nth(2, args) } else { nth(1, args) }), cm);
            if numberp(v) {
                xa_be_wasm_pconst_wrap(v, xa_be_wasm_tyname(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))))
            } else {
                None
            }
        } else {
            None
        }
    } else if ((op == "l.add") ||
        (op == "l.sub") ||
        (op == "l.and") ||
        (op == "l.or") ||
        (op == "l.xor") ||
        (op == "l.eq") ||
        (op == "l.ne") ||
        (op == "l.lt") ||
        (op == "l.le") ||
        (op == "l.gt") ||
        (op == "l.ge")) {
        xa_be_wasm_pconst_bin(op, ins, args, cm)
    } else {
        None
    }
}

/// Scan instructions `i..n-1` of a block, recording constant results into `cm`.
// local
fn xa_be_wasm_pconst_insts(insts: Val, i: Val, n: Val, cm: Val, valtbl: Val) -> Val {
    if (i >= n) {
        cm
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let v = (if (pairp(ds) && tail(ds).is_none()) { xa_be_wasm_pconst_inst(ins, cm, valtbl) } else { None });
        xa_be_wasm_pconst_insts(insts, al_wrap((i + 1)), n, (if v.is_none() { cm } else { map_put(cm, xa_air_v_dst_name(head(ds)), v) }), valtbl)
    }
}

/// Collect known Wasm32 constants across all blocks of a function (instruction defs only, never block params).
// local
fn xa_be_wasm_pconst_blks(blks: Val, bi: Val, nb: Val, cm: Val, valtbl: Val) -> Val {
    if (bi >= nb) {
        cm
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
        xa_be_wasm_pconst_blks(blks, al_wrap((bi + 1)), nb, xa_be_wasm_pconst_insts(insts, 0, xa_air_v_ninsts(insts), cm, valtbl), valtbl)
    }
}

/// Fold constant `br` terminators to `jump` across blocks `bi..nb-1`; returns `(cons blocks-rev folded-p)`.
// local
fn xa_be_wasm_prune_fold_blks(blks: Val, bi: Val, nb: Val, cm: Val, acc: Val, folded: Val) -> Val {
    if (bi >= nb) {
        cons(acc, folded)
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let tm = xa_air_blk_term(b);
        if ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "br")) {
            let args = xa_air_term_args(tm);
            let cv = xa_be_wasm_pconst_of(nth(0, args), cm);
            if numberp(cv) {
                let tgt = (if (cv == 0) { nth(2, args) } else { nth(1, args) });
                let ntm = xa_air_mk_term("jump", vec![tgt], None, xa_air_term_attrs(tm));
                let nb1 = xa_air_mk_blk(
                    xa_air_blk_id(b),
                    xa_air_blk_name(b),
                    xa_air_blk_params(b),
                    xa_air_blk_insts(b),
                    ntm,
                    xa_air_blk_attrs(b)
                );
                xa_be_wasm_prune_fold_blks(blks, al_wrap((bi + 1)), nb, cm, cons(nb1, acc), true)
            } else {
                xa_be_wasm_prune_fold_blks(blks, al_wrap((bi + 1)), nb, cm, cons(b, acc), folded)
            }
        } else {
            xa_be_wasm_prune_fold_blks(blks, al_wrap((bi + 1)), nb, cm, cons(b, acc), folded)
        }
    }
}

/// Index block list by block name.
// local
fn xa_be_wasm_prune_blk_map(blks: Val, m: Val) -> Val {
    if blks.is_none() {
        m
    } else {
        xa_be_wasm_prune_blk_map(tail(blks), map_put(m, xa_air_blk_name(head(blks)), head(blks)))
    }
}

/// BFS marking every block name reachable from `wl`.
// local
fn xa_be_wasm_prune_reach(wl: Val, seen: Val, bmap: Val) -> Val {
    if wl.is_none() {
        seen
    } else if (!seen.get(head(wl)).is_none()) {
        xa_be_wasm_prune_reach(tail(wl), seen, bmap)
    } else {
        let b = bmap.get(head(wl));
        let succs = (if b.is_none() { None } else { xa_be_wasm_term_succs(xa_air_blk_term(b)) });
        xa_be_wasm_prune_reach(xa_rev_prepend(succs, tail(wl)), map_put(seen, head(wl), true), bmap)
    }
}

/// Filter block list to those present in `seen`, preserving original order.
// local
fn xa_be_wasm_prune_keep_blks(blks: Val, seen: Val, acc: Val) -> Val {
    if blks.is_none() {
        reverse(acc)
    } else {
        let b = head(blks);
        xa_be_wasm_prune_keep_blks(tail(blks), seen, (if seen.get(xa_air_blk_name(b)).is_none() { acc } else { cons(b, acc) }))
    }
}

/// True when an instruction is pure and safe to delete if its single result has zero uses.
// local
fn xa_be_wasm_prune_dce_op_p(ins: Val, cm: Val, valtbl: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    if ((op == "l.tc.load") ||
        (op == "l.cpu.has") ||
        (op == "l.add") ||
        (op == "l.sub") ||
        (op == "l.mul") ||
        (op == "l.and") ||
        (op == "l.or") ||
        (op == "l.xor") ||
        (op == "l.eq") ||
        (op == "l.ne") ||
        (op == "l.lt") ||
        (op == "l.le") ||
        (op == "l.gt") ||
        (op == "l.ge") ||
        (op == "l.ult") ||
        (op == "l.ule") ||
        (op == "l.ugt") ||
        (op == "l.uge") ||
        (op == "l.not") ||
        (op == "l.neg") ||
        (op == "l.select") ||
        (op == "l.zext") ||
        (op == "l.sext") ||
        (op == "l.trunc") ||
        (op == "l.i64.to.ptr") ||
        (op == "l.ptr.to.i64") ||
        (op == "l.val.bits") ||
        (op == "l.val.from.i64") ||
        (op == "h.refine") ||
        (op == "h.const")) {
        true
    } else if ((op == "l.load") || (op == "l.load.imm") || (op == "l.load.acq") || (op == "l.load.sc")) {
        (!((xa_be_wasm_pconst_inst(ins, cm, valtbl)).is_none()))
    } else {
        None
    }
}

/// Drop dead pure instructions in one block whose single destination has zero uses in `uses`.
// local
fn xa_be_wasm_prune_dce_insts(insts: Val, i: Val, n: Val, uses: Val, cm: Val, valtbl: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let drop_p = if pairp(ds) {
            if tail(ds).is_none() {
                if uses.get(xa_air_v_dst_name(head(ds))).is_none() {
                    xa_be_wasm_prune_dce_op_p(ins, cm, valtbl)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        xa_be_wasm_prune_dce_insts(insts, al_wrap((i + 1)), n, uses, cm, valtbl, (if al_truthy(&(drop_p)) { acc } else { cons(ins, acc) }))
    }
}

/// Run one DCE sweep across block list `blks`.
// local
fn xa_be_wasm_prune_dce_pass(blks: Val, uses: Val, cm: Val, valtbl: Val, acc: Val) -> Val {
    if blks.is_none() {
        reverse(acc)
    } else {
        let b = head(blks);
        let insts = xa_air_blk_insts(b);
        let ni = xa_be_wasm_prune_dce_insts(insts, 0, xa_air_v_ninsts(insts), uses, cm, valtbl, None);
        let nb1 = xa_air_mk_blk(
            xa_air_blk_id(b),
            xa_air_blk_name(b),
            xa_air_blk_params(b),
            xa_air_list_to_vec(ni),
            xa_air_blk_term(b),
            xa_air_blk_attrs(b)
        );
        xa_be_wasm_prune_dce_pass(tail(blks), uses, cm, valtbl, cons(nb1, acc))
    }
}

/// Prune Wasm32 dead sandbox (`TC[320] == 0`) and CPU-feature (`l.cpu.has == 0`) branches and unreachable blocks.
pub fn xa_be_wasm_prune_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blks);
    let valtbl = xa_air_fn_valtbl(fn_);
    if (nb <= 0) {
        fn_
    } else {
        let cm = xa_be_wasm_pconst_blks(blks, 0, nb, HashMap::new(), valtbl);
        let fr = if (cm.len() == 0) {
            cons(None, None)
        } else {
            xa_be_wasm_prune_fold_blks(blks, 0, nb, cm, None, None)
        };
        if (!al_truthy(&(tail(fr)))) {
            fn_
        } else {
            let blks1 = reverse(head(fr));
            let bmap = xa_be_wasm_prune_blk_map(blks1, HashMap::new());
            let seen = xa_be_wasm_prune_reach(vec![xa_air_blk_name(head(blks1))], HashMap::new(), bmap);
            let kept = xa_be_wasm_prune_keep_blks(blks1, seen, None);
            let v1 = xa_air_list_to_vec(kept);
            let u1 = xa_be_wasm_kconst_uses(v1, 0, xa_air_v_nblks(v1), HashMap::new());
            let k2 = xa_be_wasm_prune_dce_pass(kept, u1, cm, valtbl, None);
            let v2 = xa_air_list_to_vec(k2);
            let u2 = xa_be_wasm_kconst_uses(v2, 0, xa_air_v_nblks(v2), HashMap::new());
            let k3 = xa_be_wasm_prune_dce_pass(k2, u2, cm, valtbl, None);
            xa_air_mk_fn(
                xa_air_fn_name(fn_),
                xa_air_fn_params(fn_),
                xa_air_fn_rets(fn_),
                xa_air_fn_effects(fn_),
                xa_air_fn_caps(fn_),
                xa_air_list_to_vec(k3),
                valtbl,
                xa_air_fn_valord(fn_),
                xa_air_fn_blkidx(fn_),
                xa_air_fn_attrs(fn_)
            )
        }
    }
}

/// True when `ins` is a zero-temp, pure, non-trapping single-result op safe to tree inline at its sole same-block use.
// local
fn xa_be_wasm_treeable_op_p(op: Val) -> Val {
    xa_be_wasm_str_case(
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
        ))(true),
        else_(None)
    )
}

/// Exclude multi-eval SIMD expansions (`v.mul` on `i8`, `v.min`/`v.max` on `i64`) from expression treeing.
// local
fn xa_be_wasm_treeable_inst_p(op: Val, dty: Val) -> Val {
    if al_truthy(&(xa_be_wasm_treeable_op_p(op))) {
        (
            (!((op == "v.mul") && pairp(dty) && ((nth(1, dty)).to_string() == "i8"))) &&
            (!(((op == "v.min") || (op == "v.max")) && pairp(dty) && ((nth(1, dty)).to_string() == "i64")))
        )
    } else {
        None
    }
}

/// True when an instruction is a safepoint barrier for expression treeing.
// local
fn xa_be_wasm_tree_barrier_p(op: Val) -> Val {
    (
        (op == "call") ||
        (
            (op == "call.u") ||
            (
                (op == "call.rt") ||
                (
                    (op == "call.clo") ||
                    (
                        (op == "h.mv.call") ||
                        (
                            (op == "call.ext") ||
                            (
                                (op == "call.ext.raw") ||
                                (
                                    (op == "h.clo.new") ||
                                    (
                                        (op == "l.alloc") ||
                                        ((op == "l.alloc.fill") || ((op == "h.arena.enter") || (op == "h.arena.exit")))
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

/// True when an instruction evaluates operands AFTER an embedded safepoint (bump epoch before recording its uses).
// local
fn xa_be_wasm_tree_pre_barrier_p(op: Val) -> Val {
    (
        (op == "l.alloc") ||
        ((op == "l.alloc.fill") || ((op == "h.clo.new") || (op == "h.arena.exit")))
    )
}

/// Record variable uses `vs` occurring in block `bi` at safepoint epoch `ep` onto `(list ucnt ublk uep)`.
// local
fn xa_be_wasm_tree_rec_uses(vs: Val, bi: Val, ep: Val, st: Val) -> Val {
    if vs.is_none() {
        st
    } else {
        let v = head(vs);
        let uc = nth(0, st);
        let c = uc.get(v);
        xa_be_wasm_tree_rec_uses(tail(vs), bi, ep, vec![
            map_put(uc, v, (if c.is_none() { 1 } else { al_wrap((c + 1)) })),
            map_put(nth(1, st), v, bi),
            map_put(nth(2, st), v, ep)
        ])
    }
}

/// True when lowering evaluates `op`'s operands multiple times (disqualifying their producers from expression treeing).
// local
fn xa_be_wasm_tree_multieval_p(op: Val) -> Val {
    (
        (op == "v.fma") ||
        (
            (op == "v.f16.widen") ||
            (
                (op == "v.f16.narrow") ||
                ((op == "v.sdot") || ((op == "v.reduce") || ((op == "l.fmin") || (op == "l.fmax"))))
            )
        )
    )
}

/// Scan instructions `i..n-1` of block `bi`, recording treeable defs and safepoint-epoch uses.
// local
fn xa_be_wasm_tree_scan_insts(insts: Val, i: Val, n: Val, bi: Val, ep: Val, ust: Val, dst: Val) -> Val {
    if (i >= n) {
        vec![ep, ust, dst]
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ep0 = (if al_truthy(&(xa_be_wasm_tree_pre_barrier_p(op))) { al_wrap((ep + 1)) } else { ep });
        let avs = xa_be_wasm_ops_vars(xa_air_inst_args(ins), None);
        let ust0 = xa_be_wasm_tree_rec_uses(avs, bi, ep0, ust);
        let ust1 = if al_truthy(&(xa_be_wasm_tree_multieval_p(op))) {
            xa_be_wasm_tree_rec_uses(avs, bi, ep0, ust0)
        } else {
            ust0
        };
        let ep1 = (if al_truthy(&(xa_be_wasm_tree_barrier_p(op))) { al_wrap((ep0 + 1)) } else { ep0 });
        let ds = xa_air_inst_dsts(ins);
        let dst1 = if (pairp(ds) &&
                tail(ds).is_none() &&
                al_truthy(&(xa_be_wasm_treeable_inst_p(op, xa_air_v_dst_type(head(ds))))) &&
                (!((op == "l.fix.word") &&
                    (!((xa_air_v_get_attr(xa_air_inst_attrs(ins), "tag0")).is_none())) &&
                    (!(al_truthy(&(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0")))))))) {
            {
                let nm = xa_air_v_dst_name(head(ds));
                vec![map_put(nth(0, dst), nm, bi), map_put(nth(1, dst), nm, ep1), map_put(nth(2, dst), nm, ins)]
            }
        } else {
            dst
        };
        xa_be_wasm_tree_scan_insts(insts, al_wrap((i + 1)), n, bi, ep1, ust1, dst1)
    }
}

/// Scan all blocks for single-use same-block same-epoch treeable expressions.
// local
fn xa_be_wasm_tree_scan_blks(blks: Val, bi: Val, nb: Val, ust: Val, dst: Val) -> Val {
    if (bi >= nb) {
        cons(ust, dst)
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let insts = xa_air_blk_insts(b);
        let r = xa_be_wasm_tree_scan_insts(insts, 0, xa_air_v_ninsts(insts), bi, 0, ust, dst);
        let tm = xa_air_blk_term(b);
        let ep = nth(0, r);
        let ust1 = if tm.is_none() {
            nth(1, r)
        } else {
            {
                let op = xa_air_term_op(tm).to_string();
                let args = xa_air_term_args(tm);
                let u0 = xa_be_wasm_tree_rec_uses(xa_be_wasm_ops_vars(args, None), bi, ep, nth(1, r));
                if ((op == "switch") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
                    xa_be_wasm_tree_rec_uses(vec![xa_air_v_op_arg1(head(args))], bi, ep, u0)
                } else {
                    u0
                }
            }
        };
        xa_be_wasm_tree_scan_blks(blks, al_wrap((bi + 1)), nb, ust1, nth(2, r))
    }
}

/// Filter candidate defs `ks` to valid treed instructions `(name -> ins)`.
// local
fn xa_be_wasm_tree_select(ks: Val, ucnt: Val, ublk: Val, uep: Val, dblk: Val, dep: Val, dins: Val, kc: Val, srm: Val, slots: Val, out: Val) -> Val {
    if ks.is_none() {
        out
    } else {
        let k = head(ks);
        let ok = (
            (ucnt.get(k) == 1) &&
            (
                (dblk.get(k) == ublk.get(k)) &&
                (
                    (dep.get(k) == uep.get(k)) &&
                    (kc.get(k).is_none() && (srm.get(k).is_none() && slots.get(k).is_none()))
                )
            )
        );
        xa_be_wasm_tree_select(tail(ks), ucnt, ublk, uep, dblk, dep, dins, kc, srm, slots, (if al_truthy(&(ok)) { map_put(out, k, dins.get(k)) } else { out }))
    }
}

/// Build intra-block single-use pure expression tree map `(ssa-name -> inst)` for `xa-be-wasm-mk-fx`.
pub fn xa_be_wasm_build_trees(blks: Val, nb: Val, kc: Val, srm: Val, slots: Val) -> Val {
    let sc = xa_be_wasm_tree_scan_blks(blks, 0, nb, vec![HashMap::new(), HashMap::new(), HashMap::new()], vec![HashMap::new(), HashMap::new(), HashMap::new()]);
    let ust = head(sc);
    let dst = tail(sc);
    xa_be_wasm_tree_select(map_keys(nth(2, dst)), nth(0, ust), nth(1, ust), nth(2, ust), nth(0, dst), nth(1, dst), nth(2, dst), kc, srm, slots, HashMap::new())
}

/// Return the treed defining instruction of SSA name `nm`, or nil.
pub fn xa_be_wasm_tree_of(nm: Val, fx: Val) -> Val {
    let tm = fx.get("tree");
    if tm.is_none() {
        None
    } else {
        tm.get(nm)
    }
}

/// Match a treed `l.shl`/`l.shr` half of a 64-bit rotate (`(list kind x k)` with `1 <= k <= 63`), else nil.
// local
fn xa_be_wasm_rot_half(opnd: Val, fx: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(opnd), fx);
        if tr.is_none() {
            None
        } else {
            let op = xa_air_inst_op(tr).to_string();
            let args = xa_air_inst_args(tr);
            let ds = xa_air_inst_dsts(tr);
            if (((op == "l.shl") || (op == "l.shr")) &&
                pairp(ds) &&
                (xa_be_wasm_tyname(xa_air_v_dst_type(head(ds))) == "i64") &&
                pairp(args) &&
                pairp(tail(args)) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
                numberp(xa_air_v_op_arg1(nth(1, args))) &&
                (xa_air_v_op_arg1(nth(1, args)) >= 1) &&
                (xa_air_v_op_arg1(nth(1, args)) <= 63)) {
                vec![
                    (if (op == "l.shl") { sym("shl") } else { sym("shr") }),
                    head(args),
                    xa_air_v_op_arg1(nth(1, args))
                ]
            } else {
                None
            }
        }
    }
}

/// Match `(l.or|l.xor|l.add (l.shl x k) (l.shr x (64-k)))` over treed shift halves, returning `(x . k)` or nil.
// local
fn xa_be_wasm_rotl_pair(op64: Val, a0: Val, a1: Val, fx: Val) -> Val {
    if (!((op64 == 132) || (op64 == 133) || (op64 == 124))) {
        None
    } else {
        let h0 = xa_be_wasm_rot_half(a0, fx);
        let h1 = (if h0.is_none() { None } else { xa_be_wasm_rot_half(a1, fx) });
        if ((!h1.is_none()) &&
            (!(al_eq(head(h0), head(h1)))) &&
            (nth(1, h0) == nth(1, h1)) &&
            (al_wrap((nth(2, h0) + nth(2, h1))) == 64)) {
            cons(nth(1, h0), nth(2, (if al_eq(head(h0), sym("shl")) { h0 } else { h1 })))
        } else {
            None
        }
    }
}

/// Tail-recursively verify every leaf in worklist `wl` is a treed `l.zext (imm-type "i64") b1` over `l.and`.
// local
fn xa_be_wasm_zext_b1_wl_p(wl: Val, fx: Val, rem: Val) -> Val {
    if wl.is_none() {
        true
    } else if (rem <= 0) {
        None
    } else {
        let opnd = head(wl);
        let rest = tail(wl);
        if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
            None
        } else {
            let tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(opnd), fx);
            if tr.is_none() {
                None
            } else {
                let op = xa_air_inst_op(tr).to_string();
                let as_ = xa_air_inst_args(tr);
                if ((op == "l.zext") && (xa_list_len(as_) == 2) && (xa_be_wasm_opty(nth(1, as_), fx) == "b1")) {
                    xa_be_wasm_zext_b1_wl_p(rest, fx, al_wrap((rem - 1)))
                } else if ((op == "l.and") && (xa_list_len(as_) == 2)) {
                    xa_be_wasm_zext_b1_wl_p(cons(nth(0, as_), cons(nth(1, as_), rest)), fx, al_wrap((rem - 1)))
                } else {
                    None
                }
            }
        }
    }
}

/// Tail-recursively flatten treed `l.zext b1` / `l.and` conjunction into its `b1` leaf operands (left-to-right).
// local
fn xa_be_wasm_zext_b1_leaves(wl: Val, fx: Val, acc: Val) -> Val {
    if wl.is_none() {
        reverse(acc)
    } else {
        let opnd = head(wl);
        let rest = tail(wl);
        let tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(opnd), fx);
        let op = xa_air_inst_op(tr).to_string();
        let as_ = xa_air_inst_args(tr);
        if (op == "l.zext") {
            xa_be_wasm_zext_b1_leaves(rest, fx, cons(nth(1, as_), acc))
        } else {
            xa_be_wasm_zext_b1_leaves(cons(nth(0, as_), cons(nth(1, as_), rest)), fx, acc)
        }
    }
}

/// Emit `b1` leaf operands combined with `i32.and` onto `acc`, leaving an `i32` 0/1 result on stack.
// local
fn xa_be_wasm_emit_b1_and_i32(bs: Val, first_p: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if bs.is_none() {
        cons(acc, mc)
    } else {
        let r = xa_be_wasm_op(head(bs), 127, None, fx, mc, acc);
        let a1 = (if al_truthy(&(first_p)) { head(r) } else { cons(113, head(r)) });
        xa_be_wasm_emit_b1_and_i32(tail(bs), None, fx, tail(r), a1)
    }
}

/// Push a binary integer ALU expression onto the Wasm stack (peepholes `i64.rotl`, `i32.and` of `zext b1`, `& 0xffffffff`, `+ 0`, `- 0`).
pub fn xa_be_wasm_push_alu(ins: Val, op64: Val, op32: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let d = head(xa_air_inst_dsts(ins));
    let dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
    let b1p = (dt == "b1");
    let args = xa_air_inst_args(ins);
    let a0 = nth(0, args);
    let a1 = nth(1, args);
    let rot = (if (dt == "i64") { xa_be_wasm_rotl_pair(op64, a0, a1, fx) } else { None });
    if al_truthy(&(b1p)) {
        let r = xa_be_wasm_op2(args, 127, fx, mc, acc);
        vec![cons(op32, head(r)), tail(r), 127]
    } else if (!rot.is_none()) {
        let r = xa_be_wasm_op(head(rot), 126, None, fx, mc, acc);
        vec![cons(137, xa_obj_wasm_i64_const(tail(rot), head(r))), tail(r), 126]
    } else if ((dt == "i64") && (op64 == 131) && al_truthy(&(xa_be_wasm_zext_b1_wl_p(vec![a0, a1], fx, 16)))) {
        let bs = xa_be_wasm_zext_b1_leaves(vec![a0, a1], fx, None);
        let r = xa_be_wasm_emit_b1_and_i32(bs, true, fx, mc, acc);
        vec![cons(173, head(r)), tail(r), 126]
    } else if ((op64 == 131) &&
        al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
        (xa_air_v_op_arg1(a1) == 4294967295)) {
        let r = xa_be_wasm_op(a0, 126, None, fx, mc, acc);
        vec![xa_be_wasm_wrap(dt, cons(173, cons(167, head(r)))), tail(r), 126]
    } else if ((op64 == 131) &&
        al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
        (xa_air_v_op_arg1(a0) == 4294967295)) {
        let r = xa_be_wasm_op(a1, 126, None, fx, mc, acc);
        vec![xa_be_wasm_wrap(dt, cons(173, cons(167, head(r)))), tail(r), 126]
    } else if ((dt == "i64") &&
        ((op64 == 124) || (op64 == 125)) &&
        al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
        (xa_air_v_op_arg1(a1) == 0)) {
        let r = xa_be_wasm_op(a0, 126, None, fx, mc, acc);
        vec![head(r), tail(r), 126]
    } else if ((dt == "i64") &&
        (op64 == 124) &&
        al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
        (xa_air_v_op_arg1(a0) == 0)) {
        let r = xa_be_wasm_op(a1, 126, None, fx, mc, acc);
        vec![head(r), tail(r), 126]
    } else {
        let r = xa_be_wasm_op2(args, 126, fx, mc, acc);
        vec![xa_be_wasm_wrap(dt, cons(op64, head(r))), tail(r), 126]
    }
}

/// Match a single 16-byte `v.load`/`v.store` whose offset is affine in `iv-nm` (`(l.add iv k)`), recording its
/// instruction key in `nth 5` (`skip`) so `xa-be-wasm-emit-vmem` emits an unchecked `v128.load`/`v128.store`.
pub fn xa_be_wasm_lh_match_v128(ins: Val, ii: Val, bi: Val, is_body: Val, iv_nm: Val, defs: Val, hpm: Val, inv_map: Val, valtbl: Val, aff: Val, sar3: Val, cands: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let v128_ok = if (op == "v.load") {
        if pairp(xa_air_inst_dsts(ins)) {
            xa_be_wasm_v128_ty_p(xa_air_v_dst_type(head(xa_air_inst_dsts(ins))))
        } else {
            None
        }
    } else {
        if (xa_list_len(args) >= 4) {
            xa_be_wasm_v128_ty_p(xa_air_v_op_type(nth(3, args), valtbl))
        } else {
            None
        }
    };
    if ((!al_truthy(&(v128_ok))) || (xa_list_len(args) < 3)) {
        None
    } else {
        let bop = nth(1, args);
        let oop = nth(2, args);
        if (!(al_eq(xa_air_v_op_tag(bop), sym("var")) && al_eq(xa_air_v_op_tag(oop), sym("var")))) {
            None
        } else {
            let bsym = xa_air_v_op_arg1(bop);
            let bnm = bsym.to_string();
            let onm = xa_air_v_op_arg1(oop).to_string();
            let m0 = xa_be_wasm_lh_match_idx(onm, 1, 0, iv_nm, aff, sar3);
            if ((!m0.is_none()) && al_truthy(&(xa_be_wasm_lh_inv_p(bnm, defs, hpm, inv_map)))) {
                let sh = head(m0);
                let k = tail(m0);
                let e = (k + 16);
                let key = al_wrap((al_wrap((bi * 4294967296)) + ii));
                let ck = concat(bnm, concat(bytes_byte(0), concat("1:", sh.to_string())));
                let prev = cands.get(ck);
                let ent = if prev.is_none() {
                    vec![bsym, 1, sh, k, e, vec![key], is_body, None]
                } else {
                    vec![
                        bsym,
                        1,
                        sh,
                        (if (k < nth(3, prev)) { k } else { nth(3, prev) }),
                        (if (e > nth(4, prev)) { e } else { nth(4, prev) }),
                        cons(key, nth(5, prev)),
                        al_or(nth(6, prev), || is_body),
                        nth(7, prev)
                    ]
                };
                map_put(cands, ck, ent)
            } else {
                None
            }
        }
    }
}

/// True when scalar-only FFI type `ty` is an unboxed integer/bool (never calls `rt_ffi_box_f64` heap allocator).
// local
fn xa_be_wasm_mcu_int_ty_p(ty: Val) -> Val {
    let s = ty.to_string();
    (
        (s == "i64") ||
        ((s == "int") || ((s == "u64") || ((s == "i32") || ((s == "u32") || (s == "bool")))))
    )
}

/// True when every runtime FFI marshaler possibly called by `xa-be-wasm-gen-export-mcu` is itself proven `nogc` (zero heap allocation).
pub fn xa_be_wasm_mcu_marshals_nogc_p(nogc: Val, mc: Val) -> Val {
    (
        (
            (xa_be_wasm_fn_info("rt_ffi_i64_to_val", mc)).is_none() ||
            (!nogc.get("rt_ffi_i64_to_val").is_none())
        ) &&
        (
            (
                (xa_be_wasm_fn_info("rt_ffi_u64_to_val", mc)).is_none() ||
                (!nogc.get("rt_ffi_u64_to_val").is_none())
            ) &&
            (
                (
                    (xa_be_wasm_fn_info("rt_ffi_bool_to_val", mc)).is_none() ||
                    (!nogc.get("rt_ffi_bool_to_val").is_none())
                ) &&
                (
                    (xa_be_wasm_fn_info("rt_ffi_val_to_i64", mc)).is_none() ||
                    (!nogc.get("rt_ffi_val_to_i64").is_none())
                )
            )
        )
    )
}

/// True when export `d` has only non-allocating integer/bool params and scalar/void return.
pub fn xa_be_wasm_exp_nogc_int_p(d: Val) -> Val {
    let rt = xa_ffi_exp_ret(d).to_string();
    if al_truthy(&(xa_be_wasm_mcu_int_params_ok_p(xa_ffi_exp_params(d)))) {
        (if (rt == "void") { true } else { xa_be_wasm_mcu_scalar_ty_p(rt) })
    } else {
        None
    }
}

// local
fn xa_be_wasm_mcu_int_params_ok_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&(xa_be_wasm_mcu_int_ty_p(tail(head(ps))))) {
        xa_be_wasm_mcu_int_params_ok_p(tail(ps))
    } else {
        None
    }
}

/// True when scalar-only FFI type `ty` needs no host-memory exchange pointer (`alien_wasm_alloc`).
// local
fn xa_be_wasm_mcu_scalar_ty_p(ty: Val) -> Val {
    let s = ty.to_string();
    al_or(xa_be_wasm_mcu_int_ty_p(s), || ((s == "f64") || (s == "f32")))
}

/// True when every export parameter in `ps` is pure scalar (no `c-ptr`, `c-str`, `c-bytes`).
// local
fn xa_be_wasm_mcu_params_ok_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&(xa_be_wasm_mcu_scalar_ty_p(tail(head(ps))))) {
        xa_be_wasm_mcu_params_ok_p(tail(ps))
    } else {
        None
    }
}

/// True when every export in `exps` uses only scalar params and scalar/void return.
pub fn xa_be_wasm_exps_scalar_only_p(exps: Val) -> Val {
    if exps.is_none() {
        true
    } else {
        let d = head(exps);
        let rt = xa_ffi_exp_ret(d).to_string();
        if (al_truthy(&(xa_be_wasm_mcu_params_ok_p(xa_ffi_exp_params(d)))) &&
            ((rt == "void") || al_truthy(&(xa_be_wasm_mcu_scalar_ty_p(rt))))) {
            xa_be_wasm_exps_scalar_only_p(tail(exps))
        } else {
            None
        }
    }
}

/// Verify all instructions `i..n-1` of a block never touch a TC slot >= 4096 nor `rt_wasm_ffi_*`.
// local
fn xa_be_wasm_mcu_insts_ok_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if (op == "l.tc.addr") {
            None
        } else if ((op == "l.tc.load") || (op == "l.tc.store")) {
            let a0 = (if pairp(args) { head(args) } else { None });
            let sinfo = if ((!a0.is_none()) && al_eq(xa_air_v_op_tag(a0), sym("imm-sym"))) {
                xa_air_tc_slot_info(xa_air_v_op_arg1(a0).to_string())
            } else {
                None
            };
            if (pairp(sinfo) &&
                numberp(nth(0, sinfo)) &&
                (nth(0, sinfo) >= 0) &&
                (al_wrap((nth(0, sinfo) + 8)) <= 4096)) {
                xa_be_wasm_mcu_insts_ok_p(insts, al_wrap((i + 1)), n)
            } else {
                None
            }
        } else if (((op == "call") || (op == "call.u") || (op == "call.rt")) &&
            al_truthy(&({
                let cn = xa_air_v_callee_name(args);
                (
                    stringp(cn) &&
                    (
                        (cn == "rt_wasm_ffi_alloc") ||
                        ((cn == "rt_wasm_ffi_free") || ((cn == "rt_wasm_ffi_grow") || (cn == "rt_wasm_ffi_take")))
                    )
                )
            }))) {
            None
        } else {
            xa_be_wasm_mcu_insts_ok_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Verify all blocks `bi..nb-1` of a function obey the compact 4 KiB TC & zero-FFI-alloc invariant.
// local
fn xa_be_wasm_mcu_blks_ok_p(blks: Val, bi: Val, nb: Val) -> Val {
    if (bi >= nb) {
        true
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
        if al_truthy(&(xa_be_wasm_mcu_insts_ok_p(insts, 0, xa_air_v_ninsts(insts)))) {
            xa_be_wasm_mcu_blks_ok_p(blks, al_wrap((bi + 1)), nb)
        } else {
            None
        }
    }
}

/// Verify every AIR-L function in `fns` never touches TC offset >= 4096 nor `rt_wasm_ffi_*`.
pub fn xa_be_wasm_fns_no_high_tc_p(fns: Val) -> Val {
    if fns.is_none() {
        true
    } else {
        let blks = xa_air_fn_blocks(head(fns));
        if al_truthy(&(xa_be_wasm_mcu_blks_ok_p(blks, 0, xa_air_v_nblks(blks)))) {
            xa_be_wasm_fns_no_high_tc_p(tail(fns))
        } else {
            None
        }
    }
}

/// Pre-RT MCU candidate gate: explicit `--wasm-embedded` `--lib` module (keeps ordinary `--wasm-compact` FFI arena intact)
/// with zero heap/syms/arena/ffi-cleanup/imports and scalar-only exports.
pub fn xa_be_wasm_mcu_cand_p(td: Val, lib_p: Val, caps: Val, exps: Val, exts: Val, bclo_flbls: Val, ufns: Val) -> Val {
    let wo = nth(8, td);
    if al_truthy(&(lib_p)) {
        if pairp(exps) {
            if (!wo.is_none()) {
                if (!wo.get("compact").is_none()) {
                    if (!wo.get("no-eh").is_none()) {
                        if (!wo.get("no-simd").is_none()) {
                            if (!wo.get("no-tail-call").is_none()) {
                                if (!wo.get("strip").is_none()) {
                                    if (wo.get("min-pages") == 1) {
                                        if wo.get("stack-kib").is_none() {
                                            if caps.get("uses-heap").is_none() {
                                                if caps.get("uses-syms").is_none() {
                                                    if caps.get("uses-arena").is_none() {
                                                        if caps.get("uses-ffi-cleanup").is_none() {
                                                            if exts.is_none() {
                                                                if bclo_flbls.is_none() {
                                                                    if al_truthy(&(xa_be_wasm_exps_scalar_only_p(exps))) {
                                                                        xa_be_wasm_fns_no_high_tc_p(ufns)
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

/// Context-aware lowest shadow-stack address (8 KiB in 1-page MCU zero-GC mode, 135168 otherwise).
pub fn xa_be_wasm_shadow_lo_mc(mc: Val) -> Val {
    if al_truthy(&(mc.get("mcu-nogc"))) {
        8192
    } else {
        xa_be_wasm_shadow_lo()
    }
}

/// Context-aware soft shadow-stack limit (12 KiB in 1-page MCU zero-GC mode, 200704 otherwise).
pub fn xa_be_wasm_shadow_soft_mc(mc: Val) -> Val {
    if al_truthy(&(mc.get("mcu-nogc"))) {
        12288
    } else {
        xa_be_wasm_shadow_soft()
    }
}

/// Inline 61-bit fixnum tagging for scalar MCU export-c params (zero call on the hot path; exact `rt_ffi_*` slow path on overflow).
// local
fn xa_be_wasm_mcu_ffi_in_fast(i: Val, ty: Val, mc: Val, acc: Val) -> Val {
    let s = ty.to_string();
    if ((s == "i64") || (s == "int")) {
        xa_be_wasm_asm(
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
    } else if (s == "u64") {
        xa_be_wasm_asm(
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
    } else if (s == "i32") {
        xa_be_wasm_asm(acc, lget(i), op(172), i64(3), op(134))
    } else if (s == "u32") {
        xa_be_wasm_asm(acc, lget(i), op(173), i64(3), op(134))
    } else {
        xa_be_wasm_ffi_in(ty, mc, xa_obj_wasm_local_get(i, acc))
    }
}

/// Directly marshal scalar export-c params `i..` onto the Wasm operand stack (no shadow-stack frame, for nogc MCU exports).
pub fn xa_be_wasm_mcu_exp_params(ps: Val, i: Val, mc: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xa_be_wasm_mcu_exp_params(tail(ps), al_wrap((i + 1)), mc, xa_be_wasm_mcu_ffi_in_fast(i, tail(head(ps)), mc, acc))
    }
}

/// Inline fixnum return unboxing for `i64`/`int` MCU exports using scratch i64 local `rloc` (falls back to `rt_ffi_val_to_i64`).
// local
fn xa_be_wasm_mcu_ffi_out_fast(ret: Val, rloc: Val, mc: Val, acc: Val) -> Val {
    let s = ret.to_string();
    if ((s == "i64") || (s == "int")) {
        xa_be_wasm_asm(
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
    } else {
        xa_be_wasm_ffi_out(ret, mc, acc)
    }
}

/// Refresh bounds-check globals during `__wasm_rt_init` in 1-page MCU mode so hot exports skip `memory.size`.
pub fn xa_be_wasm_init_sync_memlim(mc: Val, acc: Val) -> Val {
    if al_truthy(&(mc.get("mcu-nogc"))) {
        xa_be_wasm_asm(acc, call_fn("rt_wasm_sync_memlim", mc))
    } else {
        acc
    }
}

/// Emit a compact zero-frame export-c wrapper for `mcu-nogc` + `--wasm-no-eh` when `afn` is `nogc`.
/// Uses a single cold-path branch for init/reset/lasterr-clear and inline 61-bit fixnum marshaling (zero runtime calls on hot path).
pub fn xa_be_wasm_gen_export_mcu(csym: Val, pvts: Val, rvt: Val, ps: Val, info: Val, ret: Val, mc: Val) -> Val {
    let wlm = mc.get("wleaf-map");
    let wle = if ((!wlm.is_none()) && mc.get("caps").get("has-big").is_none()) {
        wlm.get(csym)
    } else {
        None
    };
    if (!wle.is_none()) {
        xa_be_wasm_gen_export_leaf(csym, pvts, rvt, ps, wle, ret, mc)
    } else {
        let rloc = xa_list_len(pvts);
        let need_rloc = {
            let s = ret.to_string();
            ((s == "i64") || (s == "int"))
        };
        let call0 = xa_obj_wasm_call(nth(0, info), xa_be_wasm_mcu_exp_params(ps, 0, mc, None));
        let call = if xa_be_wasm_info_rvt(info).is_none() {
            xa_obj_wasm_i64_const(7, call0)
        } else {
            xa_be_wasm_conv(xa_be_wasm_info_rvt(info), 126, xa_be_wasm_call_legacy(info, call0))
        };
        let wo = mc.get("wo");
        let fixed1_p = ((!wo.is_none()) && (wo.get("max-pages") == 1));
        let le = xa_be_wasm_lasterr(mc);
        let scr24 = (xa_be_wasm_scratch(mc) + 24);
        let a0 = xa_be_wasm_asm(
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
        );
        let a1 = if al_truthy(&(fixed1_p)) {
            a0
        } else {
            xa_be_wasm_asm(a0, call_fn("rt_wasm_sync_memlim", mc))
        };
        let a2 = xa_be_wasm_asm(
            a1,
            xa_be_wasm_acc_append(call),
            xa_be_wasm_mcu_ffi_out_fast(ret, rloc, mc),
            xa_be_wasm_leave()
        );
        vec![
            csym,
            pvts,
            (if rvt.is_none() { None } else { vec![rvt] }),
            (if al_truthy(&(need_rloc)) { vec![126] } else { None }),
            a2
        ]
    }
}

/// Match one pure 1-inst `l.lt`/`l.eq`/`l.ne` decision node on `scrut` (`i64`) in `blk`.
/// Returns `(list kind scrut key tref eref)` where `kind` is `'lt` or `'eq`, or nil.
// local
fn xa_be_wasm_dt_match_blk(blk: Val, b: Val, scrut: Val, fdef: Val, valtbl: Val, single_p: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let ni = insts.len();
    let tm = xa_air_blk_term(blk);
    let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if (!((top == "br") &&
        (xa_list_len(ta) == 3) &&
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) &&
        al_truthy(&((if al_truthy(&(single_p)) { (ni == 1) } else { (ni >= 1) }))))) {
        None
    } else {
        let cn = xa_air_v_op_arg1(nth(0, ta));
        let ci = (if al_truthy(&(single_p)) { insts[0] } else { fdef.get(cn) });
        let ds = (if ci.is_none() { None } else { xa_air_inst_dsts(ci) });
        let dst_ok = (
            (!al_truthy(&(single_p))) ||
            (pairp(ds) && (tail(ds).is_none() && (xa_air_v_dst_name(head(ds)) == cn)))
        );
        let cop = (if (ci.is_none() || (!al_truthy(&(dst_ok)))) { "" } else { xa_air_inst_op(ci).to_string() });
        let as_ = (if (ci.is_none() || (!al_truthy(&(dst_ok)))) { None } else { xa_air_inst_args(ci) });
        if ((cop == "l.lt") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (scrut.is_none() || (xa_air_v_op_arg1(nth(0, as_)) == scrut)) &&
            al_truthy(&(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            ((xa_air_v_op_type(nth(0, as_), valtbl)).to_string() == "i64") &&
            (nth(2, nth(1, ta))).is_none() &&
            (nth(2, nth(2, ta))).is_none()) {
            vec![
                sym("lt"),
                xa_air_v_op_arg1(nth(0, as_)),
                xa_air_v_op_arg1(nth(1, as_)),
                nth(1, ta),
                nth(2, ta)
            ]
        } else if (((cop == "l.eq") || (cop == "l.ne")) &&
            (xa_list_len(as_) == 2) &&
            (nth(2, nth(1, ta))).is_none() &&
            (nth(2, nth(2, ta))).is_none()) {
            let vi = xa_air_opt_l_af_var_imm(as_);
            if ((!vi.is_none()) &&
                (scrut.is_none() || (head(vi) == scrut)) &&
                al_truthy(&(xa_air_opt_l_af_s60_p(tail(vi)))) &&
                ((xa_air_v_op_type(vec![sym("var"), head(vi)], valtbl)).to_string() == "i64")) {
                if (cop == "l.eq") {
                    vec![sym("eq"), head(vi), tail(vi), nth(1, ta), nth(2, ta)]
                } else {
                    vec![sym("eq"), head(vi), tail(vi), nth(2, ta), nth(1, ta)]
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Tail-recursively walk internal single-pred decision-tree blocks `wl` (items `(list nid lo hi)`) on `scrut`,
/// enforcing that every `l.eq` arm key lies strictly within the `[lo, hi]` interval implied by dominating `l.lt` edges.
// local
fn xa_be_wasm_dt_walk(wl: Val, scrut: Val, blks: Val, blkidx: Val, ic: Val, fdef: Val, vt: Val, ublk: Val, dref: Val, arms: Val, keys: Val, seen: Val) -> Val {
    if wl.is_none() {
        if dref.is_none() {
            None
        } else {
            vec![arms, dref, seen]
        }
    } else {
        let it = head(wl);
        let rest = tail(wl);
        let nid = nth(0, it);
        let lo = nth(1, it);
        let hi = nth(2, it);
        if ((nid == 0) ||
            seen.contains_key(nid) ||
            (!(ic.get(nid) == 1)) ||
            ((!lo.is_none()) && (!hi.is_none()) && (lo > hi))) {
            None
        } else {
            let blk = al_vec_ref(blks, nid);
            if (!xa_air_blk_params(blk).is_none()) {
                None
            } else {
                let m = xa_be_wasm_dt_match_blk(blk, nid, scrut, fdef, vt, true);
                if m.is_none() {
                    None
                } else {
                    let ds = xa_air_inst_dsts(xa_air_blk_insts(blk)[0]);
                    let cn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
                    let u = (if cn.is_none() { -1 } else { ublk.get(cn) });
                    if (!(u.is_none() || (u == nid))) {
                        None
                    } else {
                        let seen1 = map_put(seen, nid, true);
                        if al_eq(nth(0, m), sym("lt")) {
                            let piv = nth(2, m);
                            let lid = blkidx.get(nth(1, nth(3, m)));
                            let rid = blkidx.get(nth(1, nth(4, m)));
                            let l_hi = (if (hi.is_none() || ((piv - 1) < hi)) { (piv - 1) } else { hi });
                            let r_lo = (if (lo.is_none() || (piv > lo)) { piv } else { lo });
                            if (lid.is_none() || rid.is_none()) {
                                None
                            } else {
                                xa_be_wasm_dt_walk(cons(vec![lid, lo, l_hi], cons(vec![rid, r_lo, hi], rest)), scrut, blks, blkidx, ic, fdef, vt, ublk, dref, arms, keys, seen1)
                            }
                        } else {
                            let kv = nth(2, m);
                            let aref = nth(3, m);
                            let eref = nth(4, m);
                            if (keys.contains_key(kv) || ((!lo.is_none()) && (kv < lo)) || ((!hi.is_none()) && (kv > hi))) {
                                None
                            } else {
                                let arms1 = cons(cons(kv, aref), arms);
                                let keys1 = map_put(keys, kv, true);
                                if ((nth(2, eref)).is_none() &&
                                    al_truthy(&({
                                        let eid = blkidx.get(nth(1, eref));
                                        (
                                            (!eid.is_none()) &&
                                            (
                                                (ic.get(eid) == 1) &&
                                                (
                                                    (!seen1.contains_key(eid)) &&
                                                    (!((xa_be_wasm_dt_match_blk(al_vec_ref(blks, eid), eid, scrut, fdef, vt, true)).is_none()))
                                                )
                                            )
                                        )
                                    }))) {
                                    xa_be_wasm_dt_walk(cons(vec![blkidx.get(nth(1, eref)), lo, hi], rest), scrut, blks, blkidx, ic, fdef, vt, ublk, dref, arms1, keys1, seen1)
                                } else if (dref.is_none() || (dref == eref)) {
                                    xa_be_wasm_dt_walk(rest, scrut, blks, blkidx, ic, fdef, vt, ublk, eref, arms1, keys1, seen1)
                                } else {
                                    None
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Check whether all keys in `arms` are multiples of 8 (and find `lo, hi` bounds).
// local
fn xa_be_wasm_dt_keys_info(arms: Val, all8: Val, lo: Val, hi: Val) -> Val {
    if arms.is_none() {
        vec![all8, lo, hi]
    } else {
        let k = head(head(arms));
        let d8 = (if al_truthy(&(all8)) { (al_mod(k, 8) == 0) } else { None });
        xa_be_wasm_dt_keys_info(tail(arms), d8, (if (lo.is_none() || (k < lo)) { k } else { lo }), (if (hi.is_none() || (k > hi)) { k } else { hi }))
    }
}

/// Build `(sw-arm key bref)` list from `(key . bref)` pairs, optionally dividing keys by 8 for `val` switch.
// local
fn xa_be_wasm_dt_mk_arms(arms: Val, div8: Val, acc: Val) -> Val {
    if arms.is_none() {
        reverse(acc)
    } else {
        let p = head(arms);
        let k = (if al_truthy(&(div8)) { al_div(head(p), 8) } else { head(p) });
        xa_be_wasm_dt_mk_arms(tail(arms), div8, cons(vec![sym("sw-arm"), k, tail(p)], acc))
    }
}

/// Scan blocks `b..nb-1` for a pure `l.lt`/`l.eq` decision tree convertible to a dense Wasm `switch` (`br_table`).
// local
fn xa_be_wasm_dt_scan(blks: Val, b: Val, nb: Val, blkidx: Val, ic: Val, fdef: Val, vt: Val, ublk: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let m = xa_be_wasm_dt_match_blk(blk, b, None, fdef, vt, None);
        if m.is_none() {
            xa_be_wasm_dt_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
        } else {
            let scrut = nth(1, m);
            let wk = if al_eq(nth(0, m), sym("lt")) {
                {
                    let piv = nth(2, m);
                    let lid = blkidx.get(nth(1, nth(3, m)));
                    let rid = blkidx.get(nth(1, nth(4, m)));
                    if (lid.is_none() || rid.is_none()) {
                        None
                    } else {
                        xa_be_wasm_dt_walk(vec![vec![lid, None, (piv - 1)], vec![rid, piv, None]], scrut, blks, blkidx, ic, fdef, vt, ublk, None, None, HashMap::new(), map_put(HashMap::new(), b, true))
                    }
                }
            } else {
                {
                    let eref = nth(4, m);
                    if (!((nth(2, eref)).is_none())) {
                        None
                    } else {
                        let eid = blkidx.get(nth(1, eref));
                        if eid.is_none() {
                            None
                        } else {
                            xa_be_wasm_dt_walk(vec![vec![eid, None, None]], scrut, blks, blkidx, ic, fdef, vt, ublk, None, vec![cons(nth(2, m), nth(3, m))], map_put(HashMap::new(), nth(2, m), true), map_put(HashMap::new(), b, true))
                        }
                    }
                }
            };
            if wk.is_none() {
                xa_be_wasm_dt_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
            } else {
                let arms = nth(0, wk);
                let dref = nth(1, wk);
                let seen = nth(2, wk);
                let narms = xa_list_len(arms);
                if ((narms < 4) || (!(al_truthy(&(xa_air_opt_l_af_targets_safe_p(arms, dref, seen, blkidx)))))) {
                    xa_be_wasm_dt_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
                } else {
                    let ki = xa_be_wasm_dt_keys_info(arms, true, None, None);
                    let si = fdef.get(scrut);
                    let v_scrut = if (al_truthy(&(nth(0, ki))) &&
                            (!si.is_none()) &&
                            (xa_air_inst_op(si).to_string() == "l.val.bits") &&
                            pairp(xa_air_inst_args(si)) &&
                            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(si))), sym("var"))) {
                        head(xa_air_inst_args(si))
                    } else {
                        None
                    };
                    let div8 = (!v_scrut.is_none());
                    let lo = (if al_truthy(&(div8)) { al_div(nth(1, ki), 8) } else { nth(1, ki) });
                    let hi = (if al_truthy(&(div8)) { al_div(nth(2, ki), 8) } else { nth(2, ki) });
                    let span = (hi - lo);
                    if ((span <= 255) && (span <= al_wrap((3 * narms)))) {
                        vec![
                            b,
                            (if al_truthy(&(div8)) { v_scrut } else { vec![sym("var"), scrut] }),
                            xa_be_wasm_dt_mk_arms(xa_air_opt_l_af_sort_arms(arms, None), div8, None),
                            dref
                        ]
                    } else {
                        xa_be_wasm_dt_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
                    }
                }
            }
        }
    }
}

/// Convert dense `l.lt`/`l.eq` decision trees in `fn` into O(1) `switch` (`br_table`) for Wasm32.
pub fn xa_be_wasm_dtree_to_switch_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if ((nb < 5) ||
        al_truthy(&(xa_air_opt_has_handler_p(blks, 0, nb))) ||
        al_truthy(&(xa_air_opt_l_ic_has_hcase_p(blks, 0, nb)))) {
        fn_
    } else {
        let bi = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let ic = xa_air_opt_l_ic_incnts(blks, 0, nb, bi, HashMap::new());
        let fdef = xa_air_opt_l_af_fdef_blks(blks, 0, nb, HashMap::new());
        let ub = xa_air_opt_l_af_var_ublk(blks, 0, nb, HashMap::new());
        let hit = xa_be_wasm_dt_scan(blks, 0, nb, bi, ic, fdef, vt, ub);
        if hit.is_none() {
            fn_
        } else {
            let b0 = nth(0, hit);
            let blk = al_vec_ref(blks, b0);
            let nterm = xa_air_mk_term(
                "switch",
                cons(nth(1, hit), xa_append_fast(nth(2, hit), vec![nth(3, hit)])),
                xa_air_term_src(xa_air_blk_term(blk)),
                None
            );
            let nblk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                nterm,
                xa_air_blk_attrs(blk)
            );
            let nb2 = xa_air_opt_l_fd_rebuild(blks, 0, nb, map_put(HashMap::new(), b0, nblk), None);
            xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(fn_, nb2, bi)))
        }
    }
}

/// Peel linear entry fixnum guards off pure-scalar leaf `fn` into a guard-free tagged clone named `cnm`, or nil.
// local
fn xa_be_wasm_peel_tagged_leaf(fn_: Val, cnm: Val, params: Val, ret_ty: Val) -> Val {
    if (!(((ret_ty == "i64") || (ret_ty == "int")) &&
        al_truthy(&(xa_be_x64_leaf_air_ok_p(fn_, params, ret_ty))))) {
        None
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let bi = xa_air_fn_blkidx(fn_);
        let ic = xa_air_opt_l_ic_incnts(blks, 0, nb, bi, HashMap::new());
        let pl = xa_be_leaf_ut_peel(0, blks, bi, ic, HashMap::new(), 8, None);
        let body_bid = nth(0, pl);
        let aliases = reverse(nth(1, pl));
        let rc = xa_be_leaf_ut_reach(vec![body_bid], blks, bi, HashMap::new(), None);
        let ord = tail(rc);
        if ((body_bid == 0) || (!(al_truthy(&(xa_be_leaf_ut_cfg_ok_p(ord, body_bid, blks)))))) {
            None
        } else {
            let al_i = xa_be_wasm_peel_bits_insts(aliases, None);
            let nblks = xa_be_wasm_peel_rebuild(ord, 0, blks, body_bid, xa_air_fn_params(fn_), al_i, None);
            let fn0 = xa_air_mk_fn(
                cnm,
                xa_air_fn_params(fn_),
                xa_air_fn_rets(fn_),
                0,
                0,
                nblks,
                None,
                None,
                None,
                vec!["loop-opt"]
            );
            let fn1 = xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(fn0, nblks)));
            let chk = xa_air_verify_mod_opts(xa_air_mk_mod("wlt_chk", None, vec![fn1], None), None);
            if al_truthy(&(head(chk))) {
                fn1
            } else {
                None
            }
        }
    }
}

// local
fn xa_be_wasm_peel_bits_insts(aliases: Val, acc: Val) -> Val {
    if aliases.is_none() {
        reverse(acc)
    } else {
        let a = head(aliases);
        xa_be_wasm_peel_bits_insts(tail(aliases), cons(
            xa_air_mk_inst(
                vec![vec![head(a), "i64"]],
                "l.val.bits",
                vec![vec![sym("var"), tail(a)]],
                None,
                None,
                None
            ),
            acc
        ))
    }
}

// local
fn xa_be_wasm_peel_rebuild(ord: Val, idx: Val, blks: Val, body_bid: Val, fps: Val, al_i: Val, acc: Val) -> Val {
    if ord.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let b = head(ord);
        let blk = al_vec_ref(blks, b);
        let is_e = (b == body_bid);
        let bi = xa_air_blk_insts(blk);
        let ni = if al_truthy(&(is_e)) {
            xa_air_list_to_vec(xa_append_fast(al_i, reverse(xa_air_opt_l_ic_push_vec(bi, 0, bi.len(), None))))
        } else {
            bi
        };
        let nb = xa_air_mk_blk(
            idx,
            xa_air_blk_name(blk),
            (if al_truthy(&(is_e)) { fps } else { None }),
            ni,
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        );
        xa_be_wasm_peel_rebuild(tail(ord), al_wrap((idx + 1)), blks, body_bid, fps, None, cons(nb, acc))
    }
}

/// Map all user functions through `xa-be-wasm-dtree-to-switch-fn`.
// local
fn xa_be_wasm_dtree_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_dtree_fns(tail(fns), cons(xa_be_wasm_dtree_to_switch_fn(head(fns)), acc))
    }
}

/// True when every param type in `ps` is an inline-checkable integer for `xa-be-wasm-gen-export-leaf`.
// local
fn xa_be_wasm_leaf_ps_ok_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&({
        let s = tail(head(ps)).to_string();
        ((s == "i64") || ((s == "int") || ((s == "u64") || ((s == "i32") || (s == "u32")))))
    })) {
        xa_be_wasm_leaf_ps_ok_p(tail(ps))
    } else {
        None
    }
}

/// Global index of the pure-leaf error/init-state flag (`$g_leaf_err`, i64 with bit 60 set when dirty):
/// 0=clean, (1<<60)|1=i64/u64 ovf, (1<<60)|3=lasterr-buf, (1<<60)|4=init-bad.
pub fn xa_be_wasm_g_leaf_err() -> Val {
    27
}

/// Raw 61-bit overflow string matching `rt_d_msg_i64ovf` (reused at `xstr_<sid>+16` when already interned).
// local
fn xa_be_wasm_msg_i64ovf_raw() -> Val {
    "i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\n"
}

/// Static NUL-terminated overflow message returned by `alien_last_error` when `rt_d_msg_i64ovf` was shaken out.
pub fn xa_be_wasm_msg_i64ovf() -> Val {
    concat("LispError: ", xa_be_wasm_msg_i64ovf_raw())
}

/// Append bytes to the linear-memory `lasterr` buffer, resetting stale length if a zero-call leaf cleared `$g_leaf_err`.
pub fn xa_be_wasm_lasterr_append_vec(lsrc: Val, ln: Val, lt: Val, mc: Val, acc: Val) -> Val {
    let scr24 = (xa_be_wasm_scratch(mc) + 24);
    xa_be_wasm_asm(
        xa_be_wasm_buf_append(
            xa_be_wasm_lasterr(mc),
            4095,
            scr24,
            lsrc,
            ln,
            lt,
            true,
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
}

/// Build the Wasm body of `alien_last_error`, preserving the `"LispError: "` prefix on `$g_leaf_err == (1<<60)|1`:
/// when both `"LispError: "` and `rt_d_msg_i64ovf` are already interned, stitches them into `lasterr` via `memory.copy`
/// (avoiding duplicating the 107 B string); otherwise returns static `rt_wasm_msg_i64ovf` directly.
pub fn xa_be_wasm_last_error_body(mc: Val) -> Val {
    let has_wl = pairp(map_keys(mc.get("wleaf-map")));
    let le = xa_be_wasm_lasterr(mc);
    let cm = mc.get("cmod");
    let ovf_sid = if (al_truthy(&(has_wl)) && (!cm.is_none())) {
        xa_sb_get_val(xa_be_wasm_msg_i64ovf_raw(), xa_cmod_xcmstrs(cm))
    } else {
        None
    };
    let pfx_sid = (if (!ovf_sid.is_none()) { xa_sb_get_val("LispError: ", xa_cmod_xcmstrs(cm)) } else { None });
    let reuse_p = ((!ovf_sid.is_none()) && (!pfx_sid.is_none()));
    let ovf_arm = if al_truthy(&(reuse_p)) {
        xa_be_wasm_asm(
            None,
            i32(le),
            xa_be_wasm_addr32(xa_obj_sym("xstr_", pfx_sid, cm), 16),
            i32(11),
            mcopy(),
            i32((le + 11)),
            xa_be_wasm_addr32(xa_obj_sym("xstr_", ovf_sid, cm), 16),
            i32((xa_be_wasm_msg_i64ovf_raw().len() + 1)),
            mcopy(),
            i32(le)
        )
    } else {
        xa_be_wasm_addr32("rt_wasm_msg_i64ovf", 0, None)
    };
    if al_truthy(&(has_wl)) {
        xa_be_wasm_asm(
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
    } else {
        xa_be_wasm_asm(None, i32(le), mem(45, 0, 0), if_(127), i32(le), else_(), i32(0), end())
    }
}

/// Build the shared outlined cold helper `rt_wasm_leaf_cold(ov: i32)` for non-inlined leaf exports.
/// Reports 61-bit overflow via `$g_leaf_err = (1<<60)|1` + `unreachable` so `rt_ffi_i64_to_val` / `rt_d_msg_i64ovf` can shake out.
pub fn xa_be_wasm_leaf_cold_body(mc: Val) -> Val {
    let le = xa_be_wasm_lasterr(mc);
    let scr24 = (xa_be_wasm_scratch(mc) + 24);
    xa_be_wasm_asm(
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
}

/// Re-fold single-use `(l.add (l.shl x (i k)) x)` (`k in 4..16`) into 1-insn `(l.mul x (i (2^k+1)))` for compact Wasm32 leaves.
// local
fn xa_be_wasm_fold_mul2k1_insts(insts: Val, i: Val, n: Val, sh_m: Val, uc: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if ((!dn.is_none()) &&
            (op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(nth(1, as_))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= 4) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 16) &&
            (uc.get(dn) == 1)) {
            xa_be_wasm_fold_mul2k1_insts(insts, al_wrap((i + 1)), n, map_put(sh_m, dn, cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))), uc, cons(ins, acc))
        } else if ((!dn.is_none()) &&
            (op == "l.add") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            let v0 = xa_air_v_op_arg1(nth(0, as_));
            let v1 = xa_air_v_op_arg1(nth(1, as_));
            let h0 = sh_m.get(v0);
            let h1 = sh_m.get(v1);
            let hit = (if ((!h0.is_none()) && (head(h0) == v1)) { h0 } else { (if ((!h1.is_none()) && (head(h1) == v0)) { h1 } else { None }) });
            if hit.is_none() {
                xa_be_wasm_fold_mul2k1_insts(insts, al_wrap((i + 1)), n, sh_m, uc, cons(ins, acc))
            } else {
                let ni = xa_air_mk_inst(
                    ds,
                    "l.mul",
                    vec![
                        vec![sym("var"), head(hit)],
                        vec![sym("imm-i"), al_wrap((al_wrap((1 << (tail(hit) & 63))) + 1))]
                    ],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                xa_be_wasm_fold_mul2k1_insts(insts, al_wrap((i + 1)), n, sh_m, uc, cons(ni, acc))
            }
        } else {
            xa_be_wasm_fold_mul2k1_insts(insts, al_wrap((i + 1)), n, sh_m, uc, cons(ins, acc))
        }
    }
}

// local
fn xa_be_wasm_fold_mul2k1_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    if (!(blks.len() == 1)) {
        fn_
    } else {
        let blk = blks[0];
        let insts = xa_air_blk_insts(blk);
        let n = insts.len();
        let uc = tail(xa_be_leaf_ut_scan_insts(insts, 0, n, HashMap::new(), HashMap::new()));
        let ni = xa_air_list_to_vec(xa_be_wasm_fold_mul2k1_insts(insts, 0, n, HashMap::new(), uc, None));
        let nblk = xa_air_mk_blk(
            0,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            ni,
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        );
        let nblks = xa_air_list_to_vec(vec![nblk]);
        xa_air_opt_dce_fn(xa_air_opt_rebuild_fn(fn_, nblks))
    }
}

/// True when every operand in `as` is a pure scalar (`var`, `imm-i`, `type`, or `blk-ref`) with zero data/global refs.
// local
fn xa_be_wasm_pure_args_p(as_: Val) -> Val {
    if as_.is_none() {
        true
    } else if al_truthy(&({
        let tg = xa_air_v_op_tag(head(as_));
        (
            al_eq(tg, sym("var")) ||
            (al_eq(tg, sym("imm-i")) || (al_eq(tg, sym("type")) || al_eq(tg, sym("blk-ref"))))
        )
    })) {
        xa_be_wasm_pure_args_p(tail(as_))
    } else {
        None
    }
}

/// True when AIR-L op `op` is a pure total scalar ALU/compare/select/copy op reading zero memory, globals, or runtime state.
// local
fn xa_be_wasm_pure_op_p(op: Val) -> Val {
    (
        (op == "l.add") ||
        (
            (op == "l.sub") ||
            (
                (op == "l.mul") ||
                (
                    (op == "l.and") ||
                    (
                        (op == "l.or") ||
                        (
                            (op == "l.xor") ||
                            (
                                (op == "l.shl") ||
                                (
                                    (op == "l.shr") ||
                                    (
                                        (op == "l.sar") ||
                                        (
                                            (op == "l.neg") ||
                                            (
                                                (op == "l.not") ||
                                                (
                                                    (op == "l.eq") ||
                                                    (
                                                        (op == "l.ne") ||
                                                        (
                                                            (op == "l.lt") ||
                                                            (
                                                                (op == "l.le") ||
                                                                (
                                                                    (op == "l.gt") ||
                                                                    (
                                                                        (op == "l.ge") ||
                                                                        (
                                                                            (op == "l.ult") ||
                                                                            (
                                                                                (op == "l.ule") ||
                                                                                (
                                                                                    (op == "l.ugt") ||
                                                                                    (
                                                                                        (op == "l.uge") ||
                                                                                        (
                                                                                            (op == "l.select") ||
                                                                                            (
                                                                                                (op == "l.zext") ||
                                                                                                (
                                                                                                    (op == "l.sext") ||
                                                                                                    (
                                                                                                        (op == "l.trunc") ||
                                                                                                        ((op == "l.copy") || ((op == "l.val.bits") || ((op == "l.fix.word") || (op == "h.refine"))))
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

// local
fn xa_be_wasm_blk_rt_free_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        if (al_truthy(&(xa_be_wasm_pure_op_p(xa_air_inst_op(ins).to_string()))) &&
            al_truthy(&(xa_be_wasm_pure_args_p(xa_air_inst_args(ins))))) {
            xa_be_wasm_blk_rt_free_p(insts, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// True when every block in `fn` is a pure total scalar function reading zero memory/globals/rt_val_t/calls (safe pre-init).
// local
fn xa_be_wasm_fn_rt_free_p(blks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        if (al_truthy(&(xa_be_wasm_blk_rt_free_p(insts, 0, insts.len()))) &&
            ((top == "ret") || (top == "jump") || (top == "br") || (top == "switch")) &&
            al_truthy(&(xa_be_wasm_pure_args_p(xa_air_term_args(tm))))) {
            xa_be_wasm_fn_rt_free_p(blks, al_wrap((b + 1)), nb)
        } else {
            None
        }
    }
}

/// Build pure-scalar leaf clones for qualifying `export-c` entries; returns `(cons extra-fns wleaf-map)`.
// local
fn xa_be_wasm_collect_leaf_clones(exps: Val, ufns: Val, extra: Val, wlm: Val) -> Val {
    if exps.is_none() {
        cons(reverse(extra), wlm)
    } else {
        let d = head(exps);
        let csym = xa_ffi_exp_c_sym(d);
        let afn_nm = xa_ffi_exp_alien_fn(d).to_string();
        let ps = xa_ffi_exp_params(d);
        let ret_ty = xa_ffi_exp_ret(d).to_string();
        let fn_ = if (((ret_ty == "i64") || (ret_ty == "int")) && al_truthy(&(xa_be_wasm_leaf_ps_ok_p(ps)))) {
            xa_be_wasm_find_fn(afn_nm, ufns)
        } else {
            None
        };
        if fn_.is_none() {
            xa_be_wasm_collect_leaf_clones(tail(exps), ufns, extra, wlm)
        } else {
            let ut = xa_be_leaf_untag_air(fn_, ps, ret_ty);
            if (!ut.is_none()) {
                let nnz = xa_be_leaf_untag_nnz_air(ut);
                let ut0 = (if nnz.is_none() { ut } else { nnz });
                let ut1 = xa_be_wasm_fold_mul2k1_fn(ut0);
                let cnm = concat("xa__wlu_", csym);
                let cfn = xa_be_wasm_dtree_to_switch_fn(xa_air_mk_fn(
                    cnm,
                    xa_air_fn_params(ut1),
                    xa_air_fn_rets(ut1),
                    xa_air_fn_effects(ut1),
                    xa_air_fn_caps(ut1),
                    xa_air_fn_blocks(ut1),
                    xa_air_fn_valtbl(ut1),
                    xa_air_fn_valord(ut1),
                    xa_air_fn_blkidx(ut1),
                    vec!["loop-opt"]
                ));
                let cblks = xa_air_fn_blocks(cfn);
                let one_blk_p = (cblks.len() == 1);
                xa_be_wasm_collect_leaf_clones(tail(exps), ufns, cons(cfn, extra), map_put(wlm, csym, vec![sym("untagged"), cnm, (!nnz.is_none()), one_blk_p, true]))
            } else {
                let tl = xa_be_wasm_peel_tagged_leaf(fn_, concat("xa__wlt_", csym), ps, ret_ty);
                if (!tl.is_none()) {
                    let cfn = xa_be_wasm_dtree_to_switch_fn(tl);
                    let cblks = xa_air_fn_blocks(cfn);
                    let rtf_p = xa_be_wasm_fn_rt_free_p(cblks, 0, cblks.len());
                    xa_be_wasm_collect_leaf_clones(tail(exps), ufns, cons(cfn, extra), map_put(wlm, csym, vec![sym("tagged"), concat("xa__wlt_", csym), None, None, rtf_p]))
                } else {
                    xa_be_wasm_collect_leaf_clones(tail(exps), ufns, extra, wlm)
                }
            }
        }
    }
}

/// Prepare Wasm32 user module before `spec-f64-mod`: attach pure-leaf export clones + convert decision trees to `switch`.
/// Returns `(cons lmod-out wleaf-map)`.
pub fn xa_be_wasm_prep_leaf_mod(lmod: Val, exps: Val, td: Val) -> Val {
    let ufns = xa_air_mod_funcs(lmod);
    let wo = (if td.is_none() { None } else { nth(8, td) });
    let cl = if (pairp(exps) && (!wo.is_none()) && (!wo.get("no-eh").is_none())) {
        xa_be_wasm_collect_leaf_clones(exps, ufns, None, HashMap::new())
    } else {
        cons(None, HashMap::new())
    };
    let ufns2 = xa_append_fast(xa_be_wasm_dtree_fns(ufns, None), head(cl));
    cons(
        xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), ufns2, xa_air_mod_attrs(lmod)),
        tail(cl)
    )
}

/// Count `i64`/`int` params in `ps` (used to decide whether to share `1<<60` in one cold local).
// local
fn xa_be_wasm_leaf_cnt_i64(ps: Val, n: Val) -> Val {
    if ps.is_none() {
        n
    } else {
        let s = tail(head(ps)).to_string();
        xa_be_wasm_leaf_cnt_i64(tail(ps), (if ((s == "i64") || (s == "int")) { al_wrap((n + 1)) } else { n }))
    }
}

/// Emit fast non-negative 60-bit filter `i32.wrap_i64((a0 | a1 | ...) >>> 60)` across `i64`/`int`/`u64` params.
// local
fn xa_be_wasm_leaf_nn_or(ps: Val, i: Val, seen: Val, acc: Val) -> Val {
    if ps.is_none() {
        if al_truthy(&(seen)) {
            cons(true, xa_be_wasm_asm(acc, i64(60), op(136), op(167)))
        } else {
            cons(None, acc)
        }
    } else {
        let s = tail(head(ps)).to_string();
        if ((s == "i64") || (s == "int") || (s == "u64")) {
            let a1 = xa_obj_wasm_local_get(i, acc);
            xa_be_wasm_leaf_nn_or(tail(ps), al_wrap((i + 1)), true, (if al_truthy(&(seen)) { cons(132, a1) } else { a1 }))
        } else {
            xa_be_wasm_leaf_nn_or(tail(ps), al_wrap((i + 1)), seen, acc)
        }
    }
}

/// Emit combined `i32` 61-bit range-overflow check across `i64`/`int` params using `kloc` (`>= 0`) or inline `1<<60`;
/// uses direct `i32.wrap_i64` (`op 167`) after `i64.shr_u 61` (zero `i64.eqz; i32.eqz` double negation).
// local
fn xa_be_wasm_leaf_i64_or_k(ps: Val, i: Val, seen: Val, kloc: Val, acc: Val) -> Val {
    if ps.is_none() {
        if al_truthy(&(seen)) {
            cons(true, xa_be_wasm_asm(acc, i64(61), op(136), op(167)))
        } else {
            cons(None, acc)
        }
    } else {
        let s = tail(head(ps)).to_string();
        if ((s == "i64") || (s == "int")) {
            let a1 = if (kloc >= 0) {
                xa_be_wasm_asm(acc, lget(i), lget(kloc), op(124))
            } else {
                xa_be_wasm_asm(acc, lget(i), i64(1152921504606846976), op(124))
            };
            xa_be_wasm_leaf_i64_or_k(tail(ps), al_wrap((i + 1)), true, kloc, (if al_truthy(&(seen)) { cons(132, a1) } else { a1 }))
        } else {
            xa_be_wasm_leaf_i64_or_k(tail(ps), al_wrap((i + 1)), seen, kloc, acc)
        }
    }
}

/// Emit combined `i32` 61-bit range-overflow check across `i64`/`int` params onto `acc`; returns `(cons has-chk acc)`.
// local
fn xa_be_wasm_leaf_i64_or(ps: Val, i: Val, seen: Val, acc: Val) -> Val {
    xa_be_wasm_leaf_i64_or_k(ps, i, seen, -1, acc)
}

// local
fn xa_be_wasm_leaf_u64_or(ps: Val, i: Val, has_i32: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(has_i32, acc)
    } else if (tail(head(ps)).to_string() == "u64") {
        let a1 = xa_be_wasm_asm(acc, lget(i), i64(60), op(136), op(167));
        xa_be_wasm_leaf_u64_or(tail(ps), al_wrap((i + 1)), true, (if al_truthy(&(has_i32)) { cons(114, a1) } else { a1 }))
    } else {
        xa_be_wasm_leaf_u64_or(tail(ps), al_wrap((i + 1)), has_i32, acc)
    }
}

// local
fn xa_be_wasm_leaf_ovf_i32_k(ps: Val, kloc: Val, acc: Val) -> Val {
    let a0 = (if (kloc >= 0) { xa_be_wasm_asm(acc, i64(1152921504606846976), lset(kloc)) } else { acc });
    let r1 = xa_be_wasm_leaf_i64_or_k(ps, 0, None, kloc, a0);
    xa_be_wasm_leaf_u64_or(ps, 0, head(r1), tail(r1))
}

// local
fn xa_be_wasm_leaf_ovf_i32(ps: Val, acc: Val) -> Val {
    xa_be_wasm_leaf_ovf_i32_k(ps, -1, acc)
}

/// Push leaf-export args onto Wasm stack (`untagged`: raw `local.get`; `tagged`: `shl 3` directly, zero range re-check).
// local
fn xa_be_wasm_leaf_push_args(ps: Val, i: Val, untag_p: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let s = tail(head(ps)).to_string();
        if al_truthy(&(untag_p)) {
            xa_be_wasm_leaf_push_args(tail(ps), al_wrap((i + 1)), true, xa_obj_wasm_local_get(i, acc))
        } else if (s == "i32") {
            xa_be_wasm_leaf_push_args(tail(ps), al_wrap((i + 1)), None, xa_be_wasm_asm(acc, lget(i), op(172), i64(3), op(134)))
        } else if (s == "u32") {
            xa_be_wasm_leaf_push_args(tail(ps), al_wrap((i + 1)), None, xa_be_wasm_asm(acc, lget(i), op(173), i64(3), op(134)))
        } else {
            xa_be_wasm_leaf_push_args(tail(ps), al_wrap((i + 1)), None, xa_be_wasm_asm(acc, lget(i), i64(3), op(134)))
        }
    }
}

/// Index compiled `xa__wlu_*` untagged leaf function records by name for zero-call export-c inlining.
pub fn xa_be_wasm_index_wleaf_recs(recs: Val, m: Val) -> Val {
    if recs.is_none() {
        m
    } else {
        let r = head(recs);
        let nm = head(r);
        xa_be_wasm_index_wleaf_recs(tail(recs), if (stringp(nm) && (nm.len() >= 8) && al_truthy(&(string_eq_at(nm, 0, "xa__wlu_")))) {
            map_put(m, nm, r)
        } else {
            m
        })
    }
}

/// Emit fast non-negative 60-bit + `$g_leaf_err` filter `((g_leaf_err | a0 | ...) >>> 60) != 0` as a fused branch predicate.
// local
fn xa_be_wasm_leaf_nn_g64(ps: Val, i: Val, acc: Val) -> Val {
    if ps.is_none() {
        xa_be_wasm_asm(acc, i64(60), op(136), i64(0), op(82))
    } else {
        let s = tail(head(ps)).to_string();
        if ((s == "i64") || (s == "int") || (s == "u64")) {
            xa_be_wasm_leaf_nn_g64(tail(ps), al_wrap((i + 1)), cons(132, xa_obj_wasm_local_get(i, acc)))
        } else {
            xa_be_wasm_leaf_nn_g64(tail(ps), al_wrap((i + 1)), acc)
        }
    }
}

/// Emit the shared cold guard body (exact 61-bit range check, error clear, optional `nnz` return 0).
/// Safe without a `g_leaf_err == (1<<60)|4` check because callers have `has-init=nil` (init cannot trap).
// local
fn xa_be_wasm_leaf_zero_cold(ps: Val, has_64: Val, kloc: Val, nnz_p: Val, acc: Val) -> Val {
    let c1 = if al_truthy(&(has_64)) {
        {
            let ov = xa_be_wasm_leaf_ovf_i32_k(ps, kloc, acc);
            xa_be_wasm_asm(
                tail(ov),
                if_(64),
                i64(1152921504606846977),
                gset(xa_be_wasm_g_leaf_err()),
                unreach(),
                end()
            )
        }
    } else {
        acc
    };
    let c2 = xa_be_wasm_asm(c1, i64(0), gset(xa_be_wasm_g_leaf_err()));
    if (al_truthy(&(nnz_p)) && al_truthy(&(has_64))) {
        let nn2 = xa_be_wasm_leaf_nn_or(ps, 0, None, c2);
        xa_be_wasm_asm(tail(nn2), if_(64), i64(0), ret(), end())
    } else {
        c2
    }
}

/// Zero-call-guard, zero-memory Wasm32 export-c wrapper for pure-scalar leaves (`has-init=nil`).
/// Emits ZERO guard `call`s and ZERO memory ops so V8 TurboFan drops `sub rsp`, stack-limit checks, hot spills, and `memory_base` loads.
// local
fn xa_be_wasm_gen_export_leaf_zero(csym: Val, pvts: Val, rvt: Val, ps: Val, c_locs: Val, body_rev: Val, nnz_p: Val, inl_p: Val, untag_p: Val, cinfo: Val) -> Val {
    let ni64 = xa_be_wasm_leaf_cnt_i64(ps, 0);
    let use_kloc = (ni64 >= 2);
    let kloc = (if al_truthy(&(use_kloc)) { al_wrap((xa_list_len(pvts) + xa_list_len(c_locs))) } else { -1 });
    let st0 = xa_obj_wasm_global_get(xa_be_wasm_g_leaf_err(), None);
    let has_64 = (if (ni64 > 0) { true } else { head(xa_be_wasm_leaf_u64_or(ps, 0, None, None)) });
    let a0 = if al_truthy(&(has_64)) {
        xa_be_wasm_leaf_nn_g64(ps, 0, st0)
    } else {
        xa_be_wasm_asm(st0, i64(0), op(82))
    };
    let cold_end = xa_obj_wasm_end(xa_be_wasm_leaf_zero_cold(ps, has_64, kloc, nnz_p, xa_obj_wasm_if(64, a0)));
    let code_rev = if al_truthy(&(inl_p)) {
        xa_append_fast(body_rev, cold_end)
    } else {
        {
            let call0 = xa_obj_wasm_call(nth(0, cinfo), xa_be_wasm_leaf_push_args(ps, 0, untag_p, cold_end));
            if al_truthy(&(untag_p)) {
                call0
            } else {
                xa_be_wasm_asm(call0, i64(3), op(135))
            }
        }
    };
    let locs_out = (if al_truthy(&(use_kloc)) { xa_append_fast(c_locs, vec![126]) } else { c_locs });
    vec![csym, pvts, (if rvt.is_none() { None } else { vec![rvt] }), locs_out, code_rev]
}

/// Ultra-fast zero-frame Wasm32 export-c wrapper for proven pure-scalar leaves (`--wasm-no-eh`, `uses-heap=nil`, `has-big=nil`).
/// Uses the zero-call-guard path when `has-init=nil`, else outlines cold init/reset/ovf into `rt_wasm_leaf_cold`.
// local
fn xa_be_wasm_gen_export_leaf(csym: Val, pvts: Val, rvt: Val, ps: Val, wle: Val, ret: Val, mc: Val) -> Val {
    let untag_p = al_eq(head(wle), sym("untagged"));
    let cnm = nth(1, wle);
    let nnz_p = nth(2, wle);
    let rtf_p = nth(4, wle);
    let cinfo = xa_be_wasm_fn_info(cnm, mc);
    let wlr = mc.get("wleaf-recs");
    let crec = (if (al_truthy(&(untag_p)) && (!wlr.is_none())) { wlr.get(cnm) } else { None });
    let inl_p = (
        (!crec.is_none()) &&
        ((nth(1, crec) == pvts) && (nth(2, crec) == (if rvt.is_none() { None } else { vec![rvt] })))
    );
    let c_locs = (if al_truthy(&(inl_p)) { nth(3, crec) } else { None });
    if (al_truthy(&(rtf_p)) && (!al_truthy(&(mc.get("has-init"))))) {
        xa_be_wasm_gen_export_leaf_zero(csym, pvts, rvt, ps, c_locs, (if al_truthy(&(inl_p)) { nth(4, crec) } else { None }), nnz_p, inl_p, untag_p, cinfo)
    } else {
        let ovloc = al_wrap((xa_list_len(pvts) + xa_list_len(c_locs)));
        let st0 = xa_be_wasm_asm(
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
        );
        let ov = xa_be_wasm_leaf_ovf_i32(ps, st0);
        let has_ov = head(ov);
        let a0a = (if al_truthy(&(has_ov)) { xa_be_wasm_asm(tail(ov), ltee(ovloc), op(114)) } else { tail(ov) });
        let a0 = if (al_truthy(&(nnz_p)) && al_truthy(&(has_ov))) {
            cons(114, tail(xa_be_wasm_leaf_nn_or(ps, 0, None, a0a)))
        } else {
            a0a
        };
        let cold0a = {
            let c_if = xa_obj_wasm_if(64, a0);
            if al_truthy(&(has_ov)) {
                xa_obj_wasm_local_get(ovloc, c_if)
            } else {
                xa_obj_wasm_i32_const(0, c_if)
            }
        };
        let cold0 = xa_be_wasm_asm(cold0a, call_fn("rt_wasm_leaf_cold", mc));
        let cold1 = if (al_truthy(&(nnz_p)) && al_truthy(&(has_ov))) {
            xa_be_wasm_asm(tail(xa_be_wasm_leaf_nn_or(ps, 0, None, cold0)), if_(64), i64(0), ret(), end())
        } else {
            cold0
        };
        let cold2 = xa_obj_wasm_end(cold1);
        let a2 = if al_truthy(&(inl_p)) {
            xa_append_fast(nth(4, crec), cold2)
        } else {
            {
                let call0 = xa_obj_wasm_call(nth(0, cinfo), xa_be_wasm_leaf_push_args(ps, 0, untag_p, cold2));
                if al_truthy(&(untag_p)) {
                    call0
                } else {
                    xa_be_wasm_asm(call0, i64(3), op(135))
                }
            }
        };
        let locs_out = (if al_truthy(&(has_ov)) { xa_append_fast(c_locs, vec![127]) } else { c_locs });
        vec![csym, pvts, (if rvt.is_none() { None } else { vec![rvt] }), locs_out, a2]
    }
}

/// Drop unreferenced large static buffers (`rt_wasm_crc32c_tab` 4 KiB, `rt_wasm_tail_argv` 8 KiB, `rt_wasm_msg_i64ovf`) from `owndata`.
// local
fn xa_be_wasm_shake_own_data(xs: Val, ref_final: Val, has_thunks: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        if (pairp(x) &&
            (head(x) == 0) &&
            (nth(1, x) == "rt_wasm_crc32c_tab") &&
            (!ref_final.contains_key("rt_wasm_crc32c_tab")) &&
            pairp(tail(xs))) {
            xa_be_wasm_shake_own_data(tail(tail(xs)), ref_final, has_thunks, acc)
        } else if (pairp(x) &&
            (head(x) == 0) &&
            (nth(1, x) == "rt_wasm_tail_argv") &&
            (!al_truthy(&(has_thunks))) &&
            (!ref_final.contains_key("rt_wasm_tail_argv")) &&
            pairp(tail(xs))) {
            xa_be_wasm_shake_own_data(tail(tail(xs)), ref_final, has_thunks, acc)
        } else if (pairp(x) &&
            (head(x) == 0) &&
            (nth(1, x) == "rt_wasm_msg_i64ovf") &&
            (!ref_final.contains_key("rt_wasm_msg_i64ovf")) &&
            pairp(tail(xs)) &&
            pairp(tail(tail(xs)))) {
            xa_be_wasm_shake_own_data(tail(tail(tail(xs))), ref_final, has_thunks, acc)
        } else {
            xa_be_wasm_shake_own_data(tail(xs), ref_final, has_thunks, cons(x, acc))
        }
    }
}

/// Initialize the host FFI free-list extent header (omitted in 1-page zero-pointer-FFI MCU mode).
pub fn xa_be_wasm_init_ffi_arena(mc: Val, acc: Val) -> Val {
    if al_truthy(&(mc.get("mcu-nogc"))) {
        acc
    } else {
        xa_be_wasm_asm(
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
    }
}

/// Save activation state into six i64 locals from sv (skips high-TC arena/ffi/cstr reads in MCU zero-GC mode).
pub fn xa_be_wasm_save_state(sv: Val, mc: Val, acc: Val) -> Val {
    if al_truthy(&(mc.get("mcu-nogc"))) {
        xa_be_wasm_asm(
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
    } else {
        xa_be_wasm_asm(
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
    }
}

/// True when a Wasm module satisfies all MCU 1-page zero-heap / zero-FFI-arena constraints.
// local
fn xa_be_wasm_mcu_ok_p(rt_built: Val, caps: Val, rfns: Val, own_fns: Val) -> Val {
    if al_truthy(&(nth(7, rt_built))) {
        if caps.get("uses-heap").is_none() {
            if caps.get("uses-syms").is_none() {
                if caps.get("uses-arena").is_none() {
                    if caps.get("uses-ffi-cleanup").is_none() {
                        xa_be_wasm_fns_no_high_tc_p(xa_append_fast(rfns, own_fns))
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

/// Build and verify the Wasm runtime, falling back cleanly to full non-MCU runtime if late MCU verification rejects.
pub fn xa_be_wasm_build_rt_checked(td: Val, lmod2: Val, cmod: Val, data_map: Val, bclo_flbls: Val, bclo_refs0: Val, exps: Val, exts: Val, caps0: Val, lib_p: Val) -> Val {
    let r0 = xa_be_wasm_build_rt_mode(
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
        true
    );
    let ok0 = xa_be_wasm_mcu_ok_p(r0, nth(5, r0), nth(0, r0), nth(1, r0));
    if (al_truthy(&(nth(7, r0))) && (!al_truthy(&(ok0)))) {
        cons(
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
    } else {
        cons(r0, ok0)
    }
}

/// Return the inter-procedural no-memory-growth set from `mc`, defaulting to empty (conservative) in unit fixtures.
pub fn xa_be_wasm_mc_nogrow(mc: Val) -> Val {
    let g = mc.get("nogrow");
    if g.is_none() {
        HashMap::new()
    } else {
        g
    }
}

/// True for synthetic/external Wasm runtime helpers guaranteed neither to grow linear memory nor to resync `$memlim*`.
// local
fn xa_be_wasm_rt_nogrow_p(nm: Val) -> Val {
    (
        (nm == "rt_wasm_host_write") ||
        (
            (nm == "rt_wasm_host_read") ||
            (
                (nm == "rt_wasm_host_exit") ||
                (
                    (nm == "rt_wasm_clock_ns") ||
                    (
                        (nm == "rt_wasm_wall_ns") ||
                        (
                            (nm == "rt_wasm_oob_trap") ||
                            (
                                (nm == "rt_wasm_stack_trap") ||
                                ((nm == "rt_w1d_vec_writable") || ((nm == "rt_w1d_in_nursery") || (nm == "rt_w1d_hash_seed")))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Classify one direct call/tailcall for `xa-be-wasm-nogrow-set`, scanning known runtime bodies instead of trusting `nogc`.
// local
fn xa_be_wasm_grow_call(nm: Val, rt_p: Val, known: Val, gr: Val, cs: Val) -> Val {
    if (!stringp(nm)) {
        cons(true, cs)
    } else if (!known.get(nm).is_none()) {
        cons(gr, cons(nm, cs))
    } else if (al_truthy(&(rt_p)) && al_truthy(&(xa_be_wasm_rt_nogrow_p(nm)))) {
        cons(gr, cs)
    } else {
        cons(true, cs)
    }
}

/// Scan instructions `i..n-1` of a block for `xa-be-wasm-nogrow-set` (flagging `l.sys`, `l.store.wb`, `call.ext.raw`, GC).
// local
fn xa_be_wasm_grow_scan_insts(insts: Val, i: Val, n: Val, known: Val, gr: Val, cs: Val) -> Val {
    if (i >= n) {
        cons(gr, cs)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let r = (if ((op == "call") || (op == "call.u") || (op == "call.rt")) { xa_be_wasm_grow_call(xa_air_v_callee_name(xa_air_inst_args(ins)), (op == "call.rt"), known, gr, cs) } else { (if ((op == "l.sys") ||
            (op == "l.store.wb") ||
            (op == "call.ext.raw") ||
            al_truthy(&(xa_be_wasm_safepoint_p(ins, HashMap::new())))) { cons(true, cs) } else { cons(gr, cs) }) });
        xa_be_wasm_grow_scan_insts(insts, al_wrap((i + 1)), n, known, head(r), tail(r))
    }
}

/// Classify a terminator for `xa-be-wasm-nogrow-set`.
// local
fn xa_be_wasm_grow_scan_term(tm: Val, known: Val, gr: Val, cs: Val) -> Val {
    let op = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    if ((op == "tailcall") || (op == "tailcall.u") || (op == "tailcall.rt")) {
        let r = xa_be_wasm_grow_call(xa_air_v_callee_name(xa_air_term_args(tm)), (op == "tailcall.rt"), known, gr, cs);
        cons(al_or(head(r), || (!xa_be_wasm_retguard(xa_air_term_attrs(tm)).is_none())), tail(r))
    } else if ((op == "jump") ||
        (op == "br") ||
        (op == "br.cond") ||
        (op == "switch") ||
        (op == "trap") ||
        (op == "unreachable")) {
        cons(gr, cs)
    } else if ((op == "ret") || (op == "ret.u")) {
        cons(
            (if al_truthy(&(gr)) { gr } else { (!xa_be_wasm_retguard(xa_air_term_attrs(tm)).is_none()) }),
            cs
        )
    } else {
        cons(true, cs)
    }
}

/// Scan blocks `i..n-1` of one AIR function for `xa-be-wasm-nogrow-set`.
// local
fn xa_be_wasm_grow_scan_blks(blks: Val, i: Val, n: Val, known: Val, gr: Val, cs: Val) -> Val {
    if (i >= n) {
        cons(gr, cs)
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(b);
        let r = xa_be_wasm_grow_scan_insts(insts, 0, xa_air_v_ninsts(insts), known, gr, cs);
        let tr = xa_be_wasm_grow_scan_term(xa_air_blk_term(b), known, head(r), tail(r));
        xa_be_wasm_grow_scan_blks(blks, al_wrap((i + 1)), n, known, head(tr), tail(tr))
    }
}

/// Scan every function for `xa-be-wasm-nogrow-set`, returning `(seed-grow-names . callee->callers)`.
// local
fn xa_be_wasm_grow_summaries(fns: Val, known: Val, seeds: Val, rev: Val) -> Val {
    if fns.is_none() {
        cons(seeds, rev)
    } else {
        let f = head(fns);
        let nm = xa_air_fn_name(f);
        let blks = xa_air_fn_blocks(f);
        let r = xa_be_wasm_grow_scan_blks(blks, 0, xa_air_v_nblks(blks), known, None, None);
        xa_be_wasm_grow_summaries(tail(fns), known, (if al_truthy(&(head(r))) { cons(nm, seeds) } else { seeds }), xa_be_wasm_gc_add_callers(tail(r), nm, rev))
    }
}

/// Inter-procedural no-memory-growth set (strict subset of `nogc`): excludes functions that can grow linear memory
/// (via GC, `l.sys`, `l.store.wb`/`rt_rem_slot`, `call.ext.raw`, or `rt_wasm_memory_grow`) so `$tlim8` and loop hoists stay sound.
pub fn xa_be_wasm_nogrow_set(fns: Val) -> Val {
    let known = xa_be_wasm_fn_name_set(fns, HashMap::new());
    let sm = xa_be_wasm_grow_summaries(fns, known, None, HashMap::new());
    xa_be_wasm_gc_complement(
        fns,
        xa_be_wasm_gc_close(head(sm), tail(sm), HashMap::new()),
        HashMap::new()
    )
}

