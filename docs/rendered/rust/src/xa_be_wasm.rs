// [Alien pure view (rust) | 258 fns, 0 structs | 5 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Thread-context base address (TC slots of docs/AIR.md Appendix B, 128 KiB).
pub fn xa_be_wasm_tc_base() -> Val {
    4096
}

/// Lowest address of the shadow root stack (1 MiB, 192 KiB under --wasm-compact; grows down from xa-be-wasm-shadow-hi).
pub fn xa_be_wasm_shadow_lo() -> Val {
    135168
}

/// One-past-highest shadow stack address (initial $ssp): --wasm-stack-size <KiB> when set, else 192 KiB compact / 1 MiB default.
pub fn xa_be_wasm_shadow_hi(mc: Val) -> Val {
    let sk = xa_be_wasm_o(mc, "stack-kib");
    if al_truthy(&(mc.get("mcu-nogc"))) {
        36864
    } else if numberp(sk) {
        al_wrap((xa_be_wasm_shadow_lo() + al_wrap((sk * 1024))))
    } else if al_truthy(&(xa_be_wasm_o(mc, "compact"))) {
        331776
    } else {
        1183744
    }
}

/// Output capture buffer used by wasm32-unknown-unknown writes, right above the shadow stack.
pub fn xa_be_wasm_outbuf(mc: Val) -> Val {
    xa_be_wasm_shadow_hi(mc)
}

/// Output capture buffer capacity in bytes (1 MiB, 4 KiB under --wasm-compact).
pub fn xa_be_wasm_outbuf_cap(mc: Val) -> Val {
    if al_truthy(&(xa_be_wasm_o(mc, "compact"))) {
        4096
    } else {
        1048576
    }
}

/// NUL-terminated last-error buffer returned by `alien_last_error` (4 KiB, right after the output buffer).
pub fn xa_be_wasm_lasterr(mc: Val) -> Val {
    (xa_be_wasm_outbuf(mc) + xa_be_wasm_outbuf_cap(mc))
}

/// Scratch cells for capture length, exit code, WASI ciovec, errno scratch and the clock result.
pub fn xa_be_wasm_scratch(mc: Val) -> Val {
    (xa_be_wasm_lasterr(mc) + 4096)
}

/// Base address of the static data image (runtime + user data).
pub fn xa_be_wasm_data_base(mc: Val) -> Val {
    (xa_be_wasm_scratch(mc) + 4096)
}

/// Initial extent of the non-moving host FFI exchange arena after static data (4 MiB, 64 KiB under --wasm-compact).
pub fn xa_be_wasm_ffi_size(mc: Val) -> Val {
    if al_truthy(&(mc.get("mcu-nogc"))) {
        0
    } else if al_truthy(&(xa_be_wasm_o(mc, "compact"))) {
        65536
    } else {
        4194304
    }
}

/// Default maximum linear memory pages (256 MiB; override via --wasm-max-pages up to 65536 = 4 GiB).
pub fn xa_be_wasm_max_pages() -> Val {
    4096
}

/// Global index of the heap pointer ($hp).
pub fn xa_be_wasm_g_hp() -> Val {
    0
}

/// Global index of the heap limit ($hl).
pub fn xa_be_wasm_g_hl() -> Val {
    1
}

/// Global index of the current shadow frame pointer ($fp, 0 = none).
pub fn xa_be_wasm_g_fp() -> Val {
    2
}

/// Global index of the shadow stack pointer ($ssp, lowest used byte).
pub fn xa_be_wasm_g_ssp() -> Val {
    3
}

/// Global index of the current closure ($clo, read by l.clo.self).
pub fn xa_be_wasm_g_clo() -> Val {
    4
}

/// Global index of the dynamic result count ($mvn, i32).
pub fn xa_be_wasm_g_mvn() -> Val {
    5
}

/// Global index of extra result register k (1..7).
pub fn xa_be_wasm_g_mv(k: Val) -> Val {
    al_wrap((5 + k))
}

/// Global index of the memory limit minus the 4 KiB guard ($memlim4k, i64).
pub fn xa_be_wasm_g_memlim() -> Val {
    13
}

/// Global index of the runtime-initialized flag ($inited, i32).
pub fn xa_be_wasm_g_inited() -> Val {
    14
}

/// Global index of the FFI arena bump pointer ($ffibrk, i64).
pub fn xa_be_wasm_g_ffibrk() -> Val {
    15
}

/// Global index of the FFI arena end ($ffiend, i64).
pub fn xa_be_wasm_g_ffiend() -> Val {
    16
}

/// Global index of the allocation stress flag (i32, off by default).
pub fn xa_be_wasm_g_gc_stress() -> Val {
    17
}

/// Global index of the number of collections requested by the stress flag.
pub fn xa_be_wasm_g_gc_stress_count() -> Val {
    18
}

/// Global index of the in-wasm flag ($act, i32): set while an export-c wrapper or the entry point runs wasm code and
/// cleared around host import calls, so a host entry that still finds it set knows an uncatchable trap killed the
/// previous activation.
pub fn xa_be_wasm_g_act() -> Val {
    19
}

/// Global index of the innermost suspended host import record ($imp_rec, i64 shadow-stack address, 0 = none).
pub fn xa_be_wasm_g_imp_rec() -> Val {
    20
}

/// Per-width limit globals ($memlim4k - nb for nb = 1, 2, 4, 8, 16) of the inline bounds check, or nil for other widths.
pub fn xa_be_wasm_g_lim(nb: Val) -> Val {
    if (nb == 1) {
        21
    } else if (nb == 2) {
        22
    } else if (nb == 4) {
        23
    } else if (nb == 8) {
        24
    } else if (nb == 16) {
        25
    } else {
        None
    }
}

/// Global index of the cached current shadow-frame root-slot base ($tsb, i32 linear address, mirrors $fp - 8*(N+1)).
pub fn xa_be_wasm_g_tsb() -> Val {
    26
}

/// Lowest shadow-stack address ordinary functions may allocate down to; the 64 KiB red zone below it is reserved for
/// noguard runtime routines (the fatal-error path) so reporting an overflow never needs more stack.
pub fn xa_be_wasm_shadow_soft() -> Val {
    al_wrap((xa_be_wasm_shadow_lo() + 65536))
}

/// Absolute address of the with-arena depth TC slot (TC[65496]).
pub fn xa_be_wasm_tc_arena_depth() -> Val {
    al_wrap((xa_be_wasm_tc_base() + 65496))
}

/// Absolute address of the FFI cleanup list head TC slot (TC[70064], ffi-cleanup-top).
pub fn xa_be_wasm_tc_ffi_top() -> Val {
    al_wrap((xa_be_wasm_tc_base() + 70064))
}

/// Absolute address of the c-str scratch arena top offset (TC[70080]).
pub fn xa_be_wasm_tc_cstr_top() -> Val {
    al_wrap((xa_be_wasm_tc_base() + 70080))
}

/// Absolute address of the saved with-arena snapshot stack head (TC[70088], wasm32 fresh-arena tasks).
pub fn xa_be_wasm_tc_arena_save() -> Val {
    al_wrap((xa_be_wasm_tc_base() + 70088))
}

/// Bytes of a host import record on the shadow stack: {prev record, $fp, arena depth, FFI cleanup head, c-str scratch
/// top, $act} at offsets 0..40.
pub fn xa_be_wasm_host_rec_size() -> Val {
    48
}

/// Static message reported by rt_wasm_oob_trap (formatted like rt_fatal_str output).
pub fn xa_be_wasm_msg_oob() -> Val {
    "LispError: Memory access out of bounds\n"
}

/// Static message reported by rt_wasm_stack_trap when the shadow stack floor is reached.
pub fn xa_be_wasm_msg_stk() -> Val {
    "LispError: Stack overflow\n"
}

/// Type index of the uniform closure signature (env i64, argv i32, argc i32) -> i64.
pub fn xa_be_wasm_clo_type() -> Val {
    0
}

/// Type index of the empty () -> () signature (exception tags).
pub fn xa_be_wasm_void_type() -> Val {
    1
}

/// Exception tag index used to unwind the wasm stack on process exit (unknown-unknown and lib modes).
pub fn xa_be_wasm_exit_tag() -> Val {
    0
}

/// Exception tag index used by catch-return / xa-try non-local exits.
pub fn xa_be_wasm_nlx_tag() -> Val {
    1
}

/// Round up to a multiple of a power-of-two alignment.
pub fn xa_be_wasm_align(n: Val, a: Val) -> Val {
    (al_div((n + (a - 1)), a) * a)
}

/// Thread-last friendly map update (`(->> m (xa-be-wasm-mput k v))` == `(put m k v)`).
pub fn xa_be_wasm_mput(k: Val, v: Val, m: Val) -> Val {
    map_put(m, k, v)
}

/// Fetch a string-keyed entry from a persistent map context, or nil.
pub fn xa_be_wasm_mg(m: Val, k: Val) -> Val {
    m.get(k)
}

/// Prepend every element of a forward list onto a reversed accumulator.
pub fn xa_be_wasm_revcat(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_be_wasm_revcat(tail(xs), cons(head(xs), acc))
    }
}

/// Expand a list of string keys into (equal v ...) tests for xa-be-wasm-str-case.
// local
fn xa_be_wasm_str_eqs(v: Val, ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_str_eqs(v, tail(ks), cons(vec![sym("equal"), v, head(ks)], acc))
    }
}

/// Lower xa-be-wasm-str-case clauses into cond clauses (supports string, list of strings, or else/t).
// local
fn xa_be_wasm_str_clauses(v: Val, cls: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else {
        let cl = head(cls);
        let pat = head(cl);
        let body = tail(cl);
        if (symbolp(pat) && (al_eq(pat, true) || (string_downcase(pat.to_string()) == "else"))) {
            xa_be_wasm_str_clauses(v, tail(cls), cons(cons(true, body), acc))
        } else if stringp(pat) {
            xa_be_wasm_str_clauses(v, tail(cls), cons(cons(vec![sym("equal"), v, pat], body), acc))
        } else if (pairp(pat) && tail(pat).is_none() && stringp(head(pat))) {
            xa_be_wasm_str_clauses(v, tail(cls), cons(cons(vec![sym("equal"), v, head(pat)], body), acc))
        } else if pairp(pat) {
            xa_be_wasm_str_clauses(v, tail(cls), cons(cons(cons(sym("or"), xa_be_wasm_str_eqs(v, pat, None)), body), acc))
        } else {
            panic!("{}", "xa-be-wasm-str-case: invalid key pattern");
        }
    }
}

/// Stage-0 string dispatch macro expanding to cond over equal tests with single scrutinee evaluation.
// macro
pub fn xa_be_wasm_str_case(v: Val, clauses: Val) -> Val {
    if (symbolp(v) && (!v.is_none()) && (!(al_eq(v, true)))) {
        cons(sym("cond"), xa_be_wasm_str_clauses(v, clauses, None))
    } else {
        let sv = sym("v#");
        vec![sym("let"), vec![vec![sv, v]], cons(sym("cond"), xa_be_wasm_str_clauses(sv, clauses, None))]
    }
}

/// Lower one xa-be-wasm-asm step into a forward list of ->> pipeline forms; unknown forms pass through unchanged.
// local
fn xa_be_wasm_asm_step(form: Val) -> Val {
    if (symbolp(form) && (!form.is_none()) && (!(al_eq(form, true)))) {
        vec![form]
    } else if (pairp(form) && symbolp(head(form))) {
        let h = string_downcase(head(form).to_string());
        let a = tail(form);
        xa_be_wasm_str_case(h, "lget"(vec![cons(sym("xa-obj-wasm-local-get"), a)]), "lset"(vec![cons(sym("xa-obj-wasm-local-set"), a)]), "ltee"(vec![cons(sym("xa-obj-wasm-local-tee"), a)]), "gget"(vec![cons(sym("xa-obj-wasm-global-get"), a)]), "gset"(vec![cons(sym("xa-obj-wasm-global-set"), a)]), "i32"(vec![cons(sym("xa-obj-wasm-i32-const"), a)]), "i64"(vec![cons(sym("xa-obj-wasm-i64-const"), a)]), "f64b"(vec![cons(sym("xa-obj-wasm-f64-const-bits"), a)]), "op"(vec![cons(sym("xa-obj-wasm-op"), a)]), "mem"(vec![cons(sym("xa-obj-wasm-mem"), a)]), "call"(vec![cons(sym("xa-obj-wasm-call"), a)]), "call-fn"(vec![vec![sym("xa-obj-wasm-call"), vec![sym("xa-be-wasm-fidx"), head(a), head(tail(a))]]]), "rcall"(vec![cons(sym("xa-be-wasm-rcall"), a)]), "icall"(vec![cons(sym("xa-obj-wasm-call-indirect"), a)]), "ricall"(vec![cons(sym("xa-be-wasm-ricall"), a)]), "if"(vec![cons(sym("xa-obj-wasm-if"), a)]), "else"(vec![vec![sym("xa-obj-wasm-else")]]), "end"(vec![vec![sym("xa-obj-wasm-end")]]), "br"(vec![cons(sym("xa-obj-wasm-br"), a)]), "drop"(vec![vec![sym("xa-obj-wasm-drop")]]), "ret"(vec![vec![sym("xa-obj-wasm-return")]]), "unreach"(vec![vec![sym("xa-obj-wasm-unreachable")]]), "select"(vec![vec![sym("xa-obj-wasm-select")]]), "try"(vec![cons(sym("xa-obj-wasm-try"), a)]), "catch"(vec![cons(sym("xa-obj-wasm-catch"), a)]), "catch-all"(vec![vec![sym("xa-obj-wasm-catch-all")]]), "rethrow"(vec![cons(sym("xa-obj-wasm-rethrow"), a)]), "throw"(vec![cons(sym("xa-obj-wasm-throw"), a)]), "mcopy"(vec![vec![sym("xa-obj-wasm-memory-copy")]]), "mfill"(vec![vec![sym("xa-obj-wasm-memory-fill")]]), "msize"(vec![vec![sym("xa-obj-wasm-memory-size")]]), "mgrow"(vec![vec![sym("xa-obj-wasm-memory-grow")]]), "trap-if"(
            vec![
                vec![sym("xa-obj-wasm-if"), 64],
                vec![sym("xa-obj-wasm-call"), vec![sym("xa-be-wasm-fidx"), head(a), head(tail(a))]],
                vec![sym("xa-obj-wasm-unreachable")],
                vec![sym("xa-obj-wasm-end")]
            ]
        ), else_(vec![form]))
    } else {
        panic!("{}", "xa-be-wasm-asm: invalid instruction form");
    }
}

/// Tail-recursively lower all xa-be-wasm-asm forms into a forward list of ->> steps.
// local
fn xa_be_wasm_asm_steps(ops: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_asm_steps(tail(ops), xa_be_wasm_revcat(xa_be_wasm_asm_step(head(ops)), acc))
    }
}

/// Stage-0 macro threading concise Wasm instructions and helpers onto a reversed byte accumulator via ->>.
// macro
pub fn xa_be_wasm_asm(acc: Val, ops: Val) -> Val {
    cons(sym("->>"), cons(acc, xa_be_wasm_asm_steps(ops, None)))
}

/// Append a reversed-accumulator fragment (newest first) onto another reversed accumulator.
pub fn xa_be_wasm_acc_append(frag_rev: Val, acc: Val) -> Val {
    xa_be_wasm_revcat(reverse(frag_rev), acc)
}

/// Map an AIR type to its wasm valtype byte (126 i64 for val/int/ptr, 127 i32 for b1, 124 f64, 125 f32, 123 v128).
pub fn xa_be_wasm_vt(ty: Val) -> Val {
    let s = (if stringp(ty) { ty } else { (if symbolp(ty) { ty.to_string() } else { (if pairp(ty) { "vec" } else { "val" }) }) });
    if (s == "f64") {
        124
    } else if (s == "f32") {
        125
    } else if (s == "b1") {
        127
    } else if (s == "vec") {
        123
    } else {
        126
    }
}

/// Normalize an AIR type to a plain string name ("vec" for SIMD vector types).
pub fn xa_be_wasm_tyname(ty: Val) -> Val {
    if stringp(ty) {
        ty
    } else if symbolp(ty) {
        ty.to_string()
    } else if pairp(ty) {
        "vec"
    } else {
        "val"
    }
}

/// Map an AIR result-type list to the wasm result list (first result only; extras travel in $mv globals).
pub fn xa_be_wasm_res_vts(rets: Val) -> Val {
    if rets.is_none() {
        None
    } else {
        vec![xa_be_wasm_vt(head(rets))]
    }
}

/// Map an AIR parameter list ((name type facts) ...) to wasm valtypes.
pub fn xa_be_wasm_param_vts(params: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_param_vts(tail(params), cons(xa_be_wasm_vt(xa_air_v_param_type(head(params))), acc))
    }
}

/// Return a list of n copies of x.
pub fn xa_be_wasm_repeat(x: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_be_wasm_repeat(x, al_wrap((n - 1)), cons(x, acc))
    }
}

/// Push an address placeholder for data label `lbl` + `addend` as an `i64.const` (resolved after data layout).
pub fn xa_be_wasm_addr64(lbl: Val, addend: Val, acc: Val) -> Val {
    cons(vec![sym("a64"), lbl, addend], acc)
}

/// Push an address placeholder for data label `lbl` + `addend` as an `i32.const`.
pub fn xa_be_wasm_addr32(lbl: Val, addend: Val, acc: Val) -> Val {
    cons(vec![sym("a32"), lbl, addend], acc)
}

/// Expand a reversed body accumulator with address and thunk-slot placeholders into a forward byte list using
/// `amap` and `thunks`; `(tbr)` trap branches pass through to the post-pass of xa-obj-wasm-pp-body.
pub fn xa_be_wasm_resolve_body(rev: Val, amap: Val, thunks: Val, out: Val) -> Val {
    if rev.is_none() {
        out
    } else {
        let x = head(rev);
        if (pairp(x) && (al_eq(head(x), sym("a64")) || al_eq(head(x), sym("a32")))) {
            let lbl = nth(1, x);
            let a = amap.get(lbl);
            let _ = if a.is_none() {
                panic!("{}", concat("xa-be-wasm: unresolved data label ", lbl.to_string()))
            } else {
                true
            };
            let v = (a + nth(2, x));
            let bs = if al_eq(head(x), sym("a64")) {
                xa_obj_wasm_i64_const(v, None)
            } else {
                xa_obj_wasm_i32_const(v, None)
            };
            xa_be_wasm_resolve_body(tail(rev), amap, thunks, xa_be_wasm_revcat(bs, out))
        } else if (pairp(x) && al_eq(head(x), sym("tslot"))) {
            let fnm = nth(1, x);
            let sl = (if thunks.is_none() { None } else { thunks.get(fnm) });
            let _ = if sl.is_none() {
                panic!("{}", concat("xa-be-wasm: unresolved thunk slot ", fnm.to_string()))
            } else {
                true
            };
            let bs = xa_obj_wasm_i64_const(sl, None);
            xa_be_wasm_resolve_body(tail(rev), amap, thunks, xa_be_wasm_revcat(bs, out))
        } else {
            xa_be_wasm_resolve_body(tail(rev), amap, thunks, cons(x, out))
        }
    }
}

/// Return types of the hand-written wasm intrinsics called from Alien-S routines (added to the lowering sigs).
pub fn xa_be_wasm_intrinsic_sigs(m: Val) -> Val {
    let __th_1 = m;
    let __th_2 = xa_sb_put("rt_wasm_memory_size", vec!["i64"], __th_1);
    let __th_3 = xa_sb_put("rt_wasm_memory_grow", vec!["i64"], __th_2);
    let __th_4 = xa_sb_put("rt_wasm_host_write", vec!["i64"], __th_3);
    let __th_5 = xa_sb_put("rt_wasm_host_read", vec!["i64"], __th_4);
    let __th_6 = xa_sb_put("rt_wasm_host_exit", None, __th_5);
    let __th_7 = xa_sb_put("rt_wasm_clock_ns", vec!["i64"], __th_6);
    let __th_8 = xa_sb_put("rt_wasm_wall_ns", vec!["i64"], __th_7);
    xa_sb_put("rt_wasm_stack_trap", None, __th_8)
}

/// Wasm emulation of the Linux syscalls the portable runtime issues, plus fail-closed reporting helpers.
pub fn xa_be_wasm_rt_sys_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_wasm_sys_mmap",
            vec![
                vec![sym("addr"), sym("i64")],
                vec![sym("len"), sym("i64")],
                vec![sym("prot"), sym("i64")],
                vec![sym("flags"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("off"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("!="), sym("fd"), -1], vec![sym("ret"), -19]],
            vec![sym("if"), vec![sym("<="), sym("len"), 0], vec![sym("ret"), -22]],
            vec![sym("if"), vec![sym("u>"), sym("len"), 1073741824], vec![sym("ret"), -12]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sz"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("len"), 4095], -4096]],
                    vec![sym("prev"), sym("i64"), vec![sym("sym-addr"), "rt_wasm_mm_free"]],
                    vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 0]],
                    vec![sym("bc"), sym("i64"), vec![sym("sym-addr"), "rt_wasm_mm_brk"]],
                    vec![sym("top"), sym("i64"), vec![sym("shl"), vec![sym("call"), "rt_wasm_memory_size"], 16]],
                    vec![sym("zl"), sym("i64"), sym("sz")]
                ],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![sym("u<"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8], sym("sz")]
                    ],
                    vec![sym("set!"), sym("prev"), sym("cur")],
                    vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("cur"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("brk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bc")], 0]],
                            vec![sym("need"), sym("i64"), vec![sym("+"), sym("brk"), sym("sz")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u>"), sym("need"), sym("top")],
                                vec![
                                    sym("<"),
                                    vec![
                                        sym("call"),
                                        "rt_wasm_memory_grow",
                                        vec![sym("shr"), vec![sym("-"), vec![sym("+"), sym("need"), 65535], sym("top")], 16]
                                    ],
                                    0
                                ]
                            ],
                            vec![sym("ret"), -12]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bc")], 0, sym("need")],
                        vec![
                            sym("set!"),
                            sym("zl"),
                            vec![
                                sym("select"),
                                vec![sym("u<"), sym("need"), sym("top")],
                                sym("sz"),
                                vec![sym("-"), sym("top"), sym("brk")]
                            ]
                        ],
                        vec![sym("set!"), sym("cur"), sym("brk")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("csz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]],
                            vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("csz"), sym("sz")],
                            vec![
                                sym("let"),
                                vec![vec![sym("rem"), sym("i64"), vec![sym("+"), sym("cur"), sym("sz")]]],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rem")], 0, sym("nxt")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("rem")],
                                    8,
                                    vec![sym("-"), sym("csz"), sym("sz")]
                                ],
                                vec![sym("set!"), sym("nxt"), sym("rem")]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                    ]
                ],
                vec![sym("memset"), vec![sym("i64->ptr"), sym("cur")], 0, sym("zl")],
                vec![sym("ret"), sym("cur")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_sys_munmap",
            vec![vec![sym("addr"), sym("i64")], vec![sym("len"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("bc"), sym("i64"), vec![sym("sym-addr"), "rt_wasm_mm_brk"]],
                    vec![
                        sym("end"),
                        sym("i64"),
                        vec![sym("+"), sym("addr"), vec![sym("and"), vec![sym("+"), sym("len"), 4095], -4096]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<="), sym("len"), 0],
                        vec![sym("!="), vec![sym("and"), sym("addr"), 4095], 0],
                        vec![sym("<"), sym("addr"), vec![sym("sym-addr"), "rt_wasm_mmap_base"]],
                        vec![sym("u>"), sym("end"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bc")], 0]]
                    ],
                    vec![sym("ret"), -22]
                ],
                vec![
                    sym("tailcall"),
                    "rt_wasm_fl_put",
                    vec![sym("sym-addr"), "rt_wasm_mm_free"],
                    sym("addr"),
                    sym("end"),
                    sym("bc")
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_fl_put",
            vec![
                vec![sym("head"), sym("i64")],
                vec![sym("h"), sym("i64")],
                vec![sym("end"), sym("i64")],
                vec![sym("bc"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("pp"), sym("i64"), sym("head")],
                    vec![sym("p"), sym("i64"), sym("head")],
                    vec![sym("c"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("head")], 0]],
                    vec![sym("a"), sym("i64"), sym("h")]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), vec![sym("-"), sym("c"), 1], vec![sym("-"), sym("h"), 1]],
                    vec![sym("set!"), sym("pp"), sym("p")],
                    vec![sym("set!"), sym("p"), sym("c")],
                    vec![sym("set!"), sym("c"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 0]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("pe"),
                            sym("i64"),
                            vec![
                                sym("select"),
                                vec![sym("=="), sym("p"), sym("head")],
                                0,
                                vec![sym("+"), sym("p"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("pe"), sym("h")],
                            vec![sym("u<"), vec![sym("-"), sym("c"), 1], vec![sym("-"), sym("end"), 1]]
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("c"), sym("end")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("set!"),
                                sym("end"),
                                vec![sym("+"), sym("c"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 8]]
                            ],
                            vec![sym("set!"), sym("c"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 0]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("pe"), sym("h")],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 8, 0],
                            vec![sym("set!"), sym("a"), sym("p")],
                            vec![sym("set!"), sym("p"), sym("pp")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("bc"), 0],
                            vec![sym("=="), sym("end"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bc")], 0]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bc")], 0, sym("a")],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 0, sym("c")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("a")],
                                8,
                                vec![sym("-"), sym("end"), sym("a")]
                            ],
                            vec![sym("set!"), sym("c"), sym("a")]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0, sym("c")],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_sys_write",
            vec![vec![sym("fd"), sym("i64")], vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("n"), 0], vec![sym("ret"), -22]],
            vec![sym("tailcall"), "rt_wasm_host_write", sym("fd"), sym("buf"), sym("n")]
        ],
        vec![
            sym("routine"),
            "rt_wasm_sys_read",
            vec![vec![sym("fd"), sym("i64")], vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("n"), 0], vec![sym("ret"), -22]],
            vec![sym("tailcall"), "rt_wasm_host_read", sym("fd"), sym("buf"), sym("n")]
        ],
        vec![
            sym("routine"),
            "rt_wasm_sys_exit_group",
            vec![vec![sym("code"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_wasm_host_exit", sym("code")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_wasm_sys_exit",
            vec![vec![sym("code"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_wasm_host_exit", sym("code")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_wasm_sys_clock_gettime",
            vec![vec![sym("clk"), sym("i64")], vec![sym("ts"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ns"), sym("i64"), vec![sym("call"), "rt_wasm_clock_ns", sym("clk")]]],
                vec![sym("if"), vec![sym("<"), sym("ns"), 0], vec![sym("ret"), sym("ns")]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("ts")],
                    0,
                    vec![sym("udiv"), sym("ns"), 1000000000]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("ts")],
                    8,
                    vec![sym("urem"), sym("ns"), 1000000000]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_retguard",
            vec![vec![sym("v"), sym("val")], vec![sym("code"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]],
                    vec![
                        sym("kd"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tg"), 5],
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ],
                            -1
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("code"), 0], vec![sym("ret"), sym("v")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 1],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("=="), sym("tg"), 0], vec![sym("ret"), sym("v")]],
                        vec![sym("call-void"), "rt_err_i64_val", sym("w")],
                        vec![sym("ret"), sym("v")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 2],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 216], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 3],
                    vec![sym("if"), vec![sym("=="), sym("tg"), 2], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 4],
                    vec![sym("if"), vec![sym("=="), sym("tg"), 3], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 5],
                    vec![sym("if"), vec![sym("=="), sym("tg"), 1], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 6],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("w"), 7], vec![sym("=="), sym("tg"), 1]],
                        vec![sym("ret"), sym("v")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 7],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("kd"), 104],
                            vec![sym("=="), sym("kd"), 120],
                            vec![sym("=="), sym("kd"), 152]
                        ],
                        vec![sym("ret"), sym("v")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 8],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 168], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 9],
                    vec![sym("if"), vec![sym("=="), sym("tg"), 4], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 10],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 200], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 11],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 72], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 12],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 136], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 13],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 56], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 14],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 88], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 15],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 184], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 16],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 248], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 17],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("tg"), 0],
                            vec![sym("=="), sym("tg"), 6],
                            vec![sym("=="), sym("kd"), 216]
                        ],
                        vec![sym("ret"), sym("v")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 18],
                    vec![sym("if"), vec![sym("=="), sym("tg"), 6], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 19],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 176], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 20],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 120], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 21],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 152], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 22],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 64], vec![sym("ret"), sym("v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("code"), 23],
                    vec![sym("if"), vec![sym("=="), sym("kd"), 96], vec![sym("ret"), sym("v")]]
                ],
                vec![sym("call-void"), "rt_err_type"],
                vec![sym("ret"), sym("v")]
            ]
        ]
    ]
}

/// Wasm replacements for portable runtime routines whose portable bodies need host libc or native stacks.
pub fn xa_be_wasm_rt_override_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_stack_limit_raw",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret"), 266240]
        ],
        vec![
            sym("routine"),
            "rt_pal_stack_limit",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 266240]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_time_ns",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 1],
            vec![
                sym("let"),
                vec![vec![sym("ns"), sym("i64"), vec![sym("call"), "rt_wasm_clock_ns", 1]]],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("ns"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("sar"), vec![sym("shl"), sym("ns"), 3], 3], sym("ns")],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("ns"), 3]]]
                ],
                vec![sym("tailcall"), "rt_u64_to_val", sym("ns")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_wall_seconds",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 1],
            vec![
                sym("let"),
                vec![vec![sym("ns"), sym("i64"), vec![sym("call"), "rt_wasm_wall_ns"]]],
                vec![sym("if"), vec![sym("<"), sym("ns"), 0], vec![sym("ret"), vec![sym("fix-word"), -8]]],
                vec![
                    sym("let"),
                    vec![vec![sym("sec"), sym("i64"), vec![sym("sdiv"), sym("ns"), 1000000000]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym(">="), sym("sec"), 0],
                            vec![sym("=="), vec![sym("sar"), vec![sym("shl"), sym("sec"), 3], 3], sym("sec")]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("sec"), 3]]]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), -8]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_print_backtrace",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_fatal_str",
            vec![vec![sym("msg"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_restore_heap_regs"],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_err_pfx"]],
            vec![sym("call-void"), "rt_write_cstr", 2, sym("msg")],
            vec![sym("call-void"), "rt_fatal_nl", sym("msg")],
            vec![sym("sys-void"), sym("exit_group"), 1],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_pal_init_fsgsbase",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_sigaction_ign_pipe",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_init_main_stk",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_main_stk_limit"]],
                0,
                266240
            ],
            vec![sym("tc-store"), sym("stack-limit"), 266240],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_sb_stack_err",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_wasm_stack_trap"],
            vec![sym("ret")]
        ]
    ]
}

/// Collect every SSA variable name referenced by a parsed operand (vars, block refs, switch arms) onto acc.
pub fn xa_be_wasm_op_vars(op: Val, acc: Val) -> Val {
    if (!pairp(op)) {
        acc
    } else if al_eq(head(op), sym("var")) {
        cons(nth(1, op), acc)
    } else if al_eq(head(op), sym("blk-ref")) {
        xa_be_wasm_ops_vars(nth(2, op), acc)
    } else if symbolp(head(op)) {
        xa_be_wasm_ops_vars(tail(op), acc)
    } else {
        xa_be_wasm_ops_vars(op, acc)
    }
}

/// Collect SSA variable names referenced by a list of operands.
pub fn xa_be_wasm_ops_vars(ops: Val, acc: Val) -> Val {
    if (!pairp(ops)) {
        acc
    } else {
        xa_be_wasm_ops_vars(tail(ops), xa_be_wasm_op_vars(head(ops), acc))
    }
}

/// Collect block-ref target names reachable from an operand tree onto acc.
pub fn xa_be_wasm_op_brefs(op: Val, acc: Val) -> Val {
    if (!pairp(op)) {
        acc
    } else if al_eq(head(op), sym("blk-ref")) {
        cons(nth(1, op), acc)
    } else if al_eq(head(op), sym("var")) {
        acc
    } else if symbolp(head(op)) {
        xa_be_wasm_ops_brefs(tail(op), acc)
    } else {
        xa_be_wasm_ops_brefs(op, acc)
    }
}

/// Collect block-ref target names from a list of operands.
pub fn xa_be_wasm_ops_brefs(ops: Val, acc: Val) -> Val {
    if (!pairp(ops)) {
        acc
    } else {
        xa_be_wasm_ops_brefs(tail(ops), xa_be_wasm_op_brefs(head(ops), acc))
    }
}

/// Return the successor block names of a terminator (empty for ret/tailcall/trap/unreachable).
pub fn xa_be_wasm_term_succs(tm: Val) -> Val {
    if tm.is_none() {
        None
    } else {
        reverse(xa_be_wasm_ops_brefs(xa_air_term_args(tm), None))
    }
}

/// Return the AIR type string of a value name from the function value table (defaults to "val").
pub fn xa_be_wasm_vty(name: Val, valtbl: Val) -> Val {
    let e = (if valtbl.is_none() { None } else { valtbl.get(name) });
    if e.is_none() {
        "val"
    } else {
        xa_be_wasm_tyname(nth(1, e))
    }
}

/// Test whether a value name is GC-traced (AIR type val without proven immediate fact `fix` or `nogc-imm`).
pub fn xa_be_wasm_val_p(name: Val, valtbl: Val) -> Val {
    let e = (if valtbl.is_none() { None } else { valtbl.get(name) });
    (
        ((if e.is_none() { "val" } else { xa_be_wasm_tyname(nth(1, e)) }) == "val") &&
        (!(pairp(e) &&
            (al_truthy(&(xa_air_v_has_fact_p(nth(2, e), "fix"))) ||
                al_truthy(&(xa_air_v_has_fact_p(nth(2, e), "nogc-imm"))))))
    )
}

/// Runtime routines proven not to collect (wasm intrinsics, sys emulation, and the AArch64 kit's nogc list).
pub fn xa_be_wasm_rt_nogc_p(nm: Val) -> Val {
    if ((nm.len() >= 8) &&
            ((&nm[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_wasm_") &&
            (!(nm == "rt_wasm_retguard")) &&
            (!(nm == "rt_wasm_f64_from_num"))) {
        true
    } else {
        (if (nm == "rt_rem_slot") { true } else { xa_be_a64_rt_nogc_p(nm) })
    }
}

/// Classify whether an instruction is a GC safepoint (may allocate or move objects). A direct call to a function in
/// the no-collection set ng (xa-be-wasm-nogc-set) is not a safepoint.
pub fn xa_be_wasm_safepoint_p(ins: Val, ng: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    if (((op == "call") || (op == "call.u") || (op == "call.rt")) &&
        (!ng.get(xa_air_v_callee_name(args)).is_none())) {
        None
    } else if ((op == "call") ||
        (op == "call.u") ||
        (op == "call.clo") ||
        (op == "h.mv.call") ||
        (op == "call.ext") ||
        (op == "l.alloc") ||
        (op == "l.alloc.fill") ||
        (op == "h.arena.enter") ||
        (op == "h.arena.exit")) {
        true
    } else if (op == "h.clo.new") {
        (xa_list_len(args) > 1)
    } else if (op == "call.rt") {
        let nm = xa_air_v_callee_name(args);
        (!(stringp(nm) && al_truthy(&(xa_be_wasm_rt_nogc_p(nm)))))
    } else {
        None
    }
}

/// Collection summary of one AIR function for xa-be-wasm-nogc-set: (gc-p . callees). gc-p is set by any safepoint
/// that is not a direct call to a function in known; callees lists the known functions it calls or tail-calls.
pub fn xa_be_wasm_gc_scan_fn(f: Val, known: Val) -> Val {
    let blks = xa_air_fn_blocks(f);
    xa_be_wasm_gc_scan_blks(blks, 0, xa_air_v_nblks(blks), known, None, None)
}

/// Scan blocks i..n-1 (instructions and terminators) for xa-be-wasm-gc-scan-fn.
pub fn xa_be_wasm_gc_scan_blks(blks: Val, i: Val, n: Val, known: Val, gc: Val, cs: Val) -> Val {
    if (i >= n) {
        cons(gc, cs)
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(b);
        let r = xa_be_wasm_gc_scan_insts(insts, 0, xa_air_v_ninsts(insts), known, gc, cs);
        let tr = xa_be_wasm_gc_scan_term(xa_air_blk_term(b), known, head(r), tail(r));
        xa_be_wasm_gc_scan_blks(blks, al_wrap((i + 1)), n, known, head(tr), tail(tr))
    }
}

/// Classify one direct call of nm (rt-p for call.rt / tailcall.rt): (gc-p . callees) after it.
pub fn xa_be_wasm_gc_call(nm: Val, rt_p: Val, known: Val, gc: Val, cs: Val) -> Val {
    if (!stringp(nm)) {
        cons(true, cs)
    } else if (al_truthy(&(rt_p)) && al_truthy(&(xa_be_wasm_rt_nogc_p(nm)))) {
        cons(gc, cs)
    } else if (!known.get(nm).is_none()) {
        cons(gc, cons(nm, cs))
    } else {
        cons(true, cs)
    }
}

/// Scan instructions i..n-1 of a block for xa-be-wasm-gc-scan-fn.
pub fn xa_be_wasm_gc_scan_insts(insts: Val, i: Val, n: Val, known: Val, gc: Val, cs: Val) -> Val {
    if (i >= n) {
        cons(gc, cs)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let r = (if ((op == "call") || (op == "call.u") || (op == "call.rt")) { xa_be_wasm_gc_call(xa_air_v_callee_name(xa_air_inst_args(ins)), (op == "call.rt"), known, gc, cs) } else { (if al_truthy(&(xa_be_wasm_safepoint_p(ins, HashMap::new()))) { cons(true, cs) } else { cons(gc, cs) }) });
        xa_be_wasm_gc_scan_insts(insts, al_wrap((i + 1)), n, known, head(r), tail(r))
    }
}

/// Classify a terminator: direct tail calls are call edges (a return guard may collect), closure tail calls collect;
/// returns, branches and traps (which never resume a wasm caller frame) do not.
pub fn xa_be_wasm_gc_scan_term(tm: Val, known: Val, gc: Val, cs: Val) -> Val {
    let op = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    if ((op == "tailcall") || (op == "tailcall.u") || (op == "tailcall.rt")) {
        let r = xa_be_wasm_gc_call(xa_air_v_callee_name(xa_air_term_args(tm)), (op == "tailcall.rt"), known, gc, cs);
        cons(al_or(head(r), || (!xa_be_wasm_retguard(xa_air_term_attrs(tm)).is_none())), tail(r))
    } else if ((op == "jump") ||
        (op == "br") ||
        (op == "br.cond") ||
        (op == "switch") ||
        (op == "trap") ||
        (op == "unreachable")) {
        cons(gc, cs)
    } else if ((op == "ret") || (op == "ret.u")) {
        cons(
            (if al_truthy(&(gc)) { gc } else { (!xa_be_wasm_retguard(xa_air_term_attrs(tm)).is_none()) }),
            cs
        )
    } else {
        cons(true, cs)
    }
}

/// Name -> t map of the given AIR functions.
pub fn xa_be_wasm_fn_name_set(fns: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        xa_be_wasm_fn_name_set(tail(fns), map_put(m, xa_air_fn_name(head(fns)), true))
    }
}

/// Scan every function: (seed-gc-names . callee->callers map).
pub fn xa_be_wasm_gc_summaries(fns: Val, known: Val, seeds: Val, rev: Val) -> Val {
    if fns.is_none() {
        cons(seeds, rev)
    } else {
        let nm = xa_air_fn_name(head(fns));
        let r = xa_be_wasm_gc_scan_fn(head(fns), known);
        xa_be_wasm_gc_summaries(tail(fns), known, (if al_truthy(&(head(r))) { cons(nm, seeds) } else { seeds }), xa_be_wasm_gc_add_callers(tail(r), nm, rev))
    }
}

/// List stored under key k of map m (nil when absent).
pub fn xa_be_wasm_mg_list(m: Val, k: Val) -> Val {
    let v = m.get(k);
    if v.is_none() {
        None
    } else {
        v
    }
}

/// Record nm as a caller of each callee in cs.
pub fn xa_be_wasm_gc_add_callers(cs: Val, nm: Val, rev: Val) -> Val {
    if cs.is_none() {
        rev
    } else {
        xa_be_wasm_gc_add_callers(tail(cs), nm, map_put(rev, head(cs), cons(nm, xa_be_wasm_mg_list(rev, head(cs)))))
    }
}

/// Mark the worklist names and, transitively, all their callers as able to collect.
pub fn xa_be_wasm_gc_close(work: Val, rev: Val, gcs: Val) -> Val {
    if work.is_none() {
        gcs
    } else if (!gcs.get(head(work)).is_none()) {
        xa_be_wasm_gc_close(tail(work), rev, gcs)
    } else {
        xa_be_wasm_gc_close(xa_append_fast(xa_be_wasm_mg_list(rev, head(work)), tail(work)), rev, map_put(gcs, head(work), true))
    }
}

/// Known functions outside the collecting set.
pub fn xa_be_wasm_gc_complement(fns: Val, gcs: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else if (!gcs.get(xa_air_fn_name(head(fns))).is_none()) {
        xa_be_wasm_gc_complement(tail(fns), gcs, m)
    } else {
        xa_be_wasm_gc_complement(tail(fns), gcs, map_put(m, xa_air_fn_name(head(fns)), true))
    }
}

/// Inter-procedural no-collection set (name -> t) over all AIR functions of the module: a function is in it when no
/// path that returns to its caller can reach a safepoint (allocation, arena exit, closure or host call, or a call to
/// a function outside the set). Calls to such functions need no shadow-stack spill and reload around them.
pub fn xa_be_wasm_nogc_set(fns: Val) -> Val {
    let known = xa_be_wasm_fn_name_set(fns, HashMap::new());
    let sm = xa_be_wasm_gc_summaries(fns, known, None, HashMap::new());
    xa_be_wasm_gc_complement(fns, xa_be_wasm_gc_close(head(sm), tail(sm), HashMap::new()), HashMap::new())
}

/// Val operands that must survive (be reloaded after) a safepoint because the op consumes them after allocating.
pub fn xa_be_wasm_post_uses(ins: Val, valtbl: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    if (op == "h.clo.new") {
        xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(tail(args), None), valtbl, None)
    } else if (op == "l.alloc.fill") {
        xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(tail(tail(args)), None), valtbl, None)
    } else {
        None
    }
}

/// Keep only val-typed names from a list.
pub fn xa_be_wasm_filter_vals(names: Val, valtbl: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else if al_truthy(&(xa_be_wasm_val_p(head(names), valtbl))) {
        xa_be_wasm_filter_vals(tail(names), valtbl, cons(head(names), acc))
    } else {
        xa_be_wasm_filter_vals(tail(names), valtbl, acc)
    }
}

/// Add a list of names to a set map.
pub fn xa_be_wasm_set_add_list(names: Val, m: Val) -> Val {
    if names.is_none() {
        m
    } else {
        xa_be_wasm_set_add_list(tail(names), map_put(m, head(names), true))
    }
}

/// Remove a list of names from a set map.
pub fn xa_be_wasm_set_del_list(names: Val, m: Val) -> Val {
    if names.is_none() {
        m
    } else {
        xa_be_wasm_set_del_list(tail(names), map_del(m, head(names)))
    }
}

/// Union of set maps b into a.
pub fn xa_be_wasm_set_union(a: Val, b: Val) -> Val {
    xa_be_wasm_set_add_list(map_keys(b), a)
}

/// Names of an instruction's destinations.
pub fn xa_be_wasm_dst_names(dsts: Val, acc: Val) -> Val {
    if dsts.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_dst_names(tail(dsts), cons(xa_air_v_dst_name(head(dsts)), acc))
    }
}

/// Names of a block's parameters.
pub fn xa_be_wasm_param_names(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_param_names(tail(ps), cons(xa_air_v_param_name(head(ps)), acc))
    }
}

/// Compute (gen . kill) val sets of one block (gen = upward-exposed val uses).
pub fn xa_be_wasm_blk_genkill(blk: Val, valtbl: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let kill0 = xa_be_wasm_set_add_list(xa_be_wasm_param_names(xa_air_blk_params(blk), None), HashMap::new());
    let r = xa_be_wasm_genkill_loop(insts, 0, xa_air_v_ninsts(insts), valtbl, HashMap::new(), kill0);
    let tm = xa_air_blk_term(blk);
    let tuses = if tm.is_none() {
        None
    } else {
        xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(xa_air_term_args(tm), None), valtbl, None)
    };
    let gen = xa_be_wasm_gen_add(tuses, tail(r), head(r));
    cons(gen, tail(r))
}

/// Add uses not yet killed to gen.
pub fn xa_be_wasm_gen_add(uses: Val, kill: Val, gen: Val) -> Val {
    if uses.is_none() {
        gen
    } else if (!kill.get(head(uses)).is_none()) {
        xa_be_wasm_gen_add(tail(uses), kill, gen)
    } else {
        xa_be_wasm_gen_add(tail(uses), kill, map_put(gen, head(uses), true))
    }
}

/// Walk a block's instructions forward accumulating (gen . kill).
pub fn xa_be_wasm_genkill_loop(insts: Val, i: Val, n: Val, valtbl: Val, gen: Val, kill: Val) -> Val {
    if (i >= n) {
        cons(gen, kill)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let uses = xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(xa_air_inst_args(ins), None), valtbl, None);
        let gen1 = xa_be_wasm_gen_add(uses, kill, gen);
        let kill1 = xa_be_wasm_set_add_list(xa_be_wasm_dst_names(xa_air_inst_dsts(ins), None), kill);
        xa_be_wasm_genkill_loop(insts, al_wrap((i + 1)), n, valtbl, gen1, kill1)
    }
}

/// Build per-block vectors: names, succ index lists, gen and kill sets.
pub fn xa_be_wasm_cfg_info(blks: Val, valtbl: Val) -> Val {
    let n = xa_air_v_nblks(blks);
    let bidx = xa_be_wasm_bidx_loop(blks, 0, n, HashMap::new());
    vec![n, bidx, xa_be_wasm_blk_infos(blks, 0, n, bidx, valtbl, HashMap::new())]
}

/// Map block names to dispatcher indices.
pub fn xa_be_wasm_bidx_loop(blks: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_be_wasm_bidx_loop(blks, al_wrap((i + 1)), n, map_put(m, xa_air_blk_name(xa_air_v_blk_at(blks, i)), i))
    }
}

/// Per-block (succ-indices gen kill) records as an index-keyed map.
pub fn xa_be_wasm_blk_infos(blks: Val, i: Val, n: Val, bidx: Val, valtbl: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let succs = xa_be_wasm_names_to_idx(xa_be_wasm_term_succs(xa_air_blk_term(b)), bidx, None);
        let gk = xa_be_wasm_blk_genkill(b, valtbl);
        xa_be_wasm_blk_infos(blks, al_wrap((i + 1)), n, bidx, valtbl, map_put(acc, i, vec![succs, head(gk), tail(gk)]))
    }
}

/// Translate block names to indices.
pub fn xa_be_wasm_names_to_idx(names: Val, bidx: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let i = bidx.get(head(names));
        if i.is_none() {
            panic!("{}", concat("xa-be-wasm: unknown block target ", head(names).to_string()));
        } else {
            xa_be_wasm_names_to_idx(tail(names), bidx, cons(i, acc))
        }
    }
}

/// Fetch the live-in set of block i (empty map when not yet computed).
pub fn xa_be_wasm_set_of(livein: Val, i: Val) -> Val {
    let s = livein.get(i);
    if s.is_none() {
        HashMap::new()
    } else {
        s
    }
}

/// Live-out of block i = union of successor live-ins.
pub fn xa_be_wasm_live_out(succs: Val, livein: Val, acc: Val) -> Val {
    if succs.is_none() {
        acc
    } else {
        xa_be_wasm_live_out(tail(succs), livein, xa_be_wasm_set_union(acc, xa_be_wasm_set_of(livein, head(succs))))
    }
}

/// One backward sweep of live-in recomputation; returns (changed-p . livein-vec).
pub fn xa_be_wasm_live_sweep(infos: Val, livein: Val, i: Val, changed: Val) -> Val {
    if (i < 0) {
        cons(changed, livein)
    } else {
        let inf = infos.get(i);
        let out = xa_be_wasm_live_out(nth(0, inf), livein, HashMap::new());
        let in_ = xa_be_wasm_set_union(nth(1, inf), xa_be_wasm_set_del_list(map_keys(nth(2, inf)), out));
        let old = xa_be_wasm_set_of(livein, i);
        let same = (map_keys(in_).len() == map_keys(old).len());
        if al_truthy(&(same)) {
            xa_be_wasm_live_sweep(infos, livein, al_wrap((i - 1)), changed)
        } else {
            xa_be_wasm_live_sweep(infos, map_put(livein, i, in_), al_wrap((i - 1)), true)
        }
    }
}

/// Iterate live-in sweeps to a fixed point (sets only grow, so equal sizes mean equal sets).
pub fn xa_be_wasm_live_fix(infos: Val, livein: Val, n: Val) -> Val {
    let r = xa_be_wasm_live_sweep(infos, livein, al_wrap((n - 1)), None);
    if al_truthy(&(head(r))) {
        xa_be_wasm_live_fix(infos, tail(r), n)
    } else {
        tail(r)
    }
}

/// Backward walk over one block recording, for each safepoint instruction, the val names live across it.
pub fn xa_be_wasm_across_blk(insts: Val, i: Val, live: Val, valtbl: Val, bi: Val, ng: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let dn = xa_be_wasm_dst_names(xa_air_inst_dsts(ins), None);
        let after = xa_be_wasm_set_del_list(dn, live);
        let acc1 = if al_truthy(&(xa_be_wasm_safepoint_p(ins, ng))) {
            {
                let xs = xa_be_wasm_set_add_list(xa_be_wasm_post_uses(ins, valtbl), after);
                map_put(acc, al_wrap((al_wrap((bi * 100000)) + i)), map_keys(xs))
            }
        } else {
            acc
        };
        let uses = xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(xa_air_inst_args(ins), None), valtbl, None);
        let before = xa_be_wasm_set_add_list(uses, after);
        xa_be_wasm_across_blk(insts, al_wrap((i - 1)), before, valtbl, bi, ng, acc1)
    }
}

/// Compute the across map (key bi*100000+ii -> val names) over all blocks.
pub fn xa_be_wasm_across_all(blks: Val, infos: Val, livein: Val, i: Val, n: Val, valtbl: Val, ng: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let inf = infos.get(i);
        let out = xa_be_wasm_live_out(nth(0, inf), livein, HashMap::new());
        let tm = xa_air_blk_term(b);
        let tuses = if tm.is_none() {
            None
        } else {
            xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(xa_air_term_args(tm), None), valtbl, None)
        };
        let live = xa_be_wasm_set_add_list(tuses, out);
        let insts = xa_air_blk_insts(b);
        xa_be_wasm_across_all(blks, infos, livein, al_wrap((i + 1)), n, valtbl, ng, xa_be_wasm_across_blk(insts, al_wrap((xa_air_v_ninsts(insts) - 1)), live, valtbl, i, ng, acc))
    }
}

/// Count how many non-cold safepoints each val name crosses across the `across` map.
pub fn xa_be_wasm_across_counts(keys: Val, across: Val, blks: Val, m: Val) -> Val {
    if keys.is_none() {
        m
    } else {
        let b = (if blks.is_none() { None } else { xa_air_v_blk_at(blks, al_div(head(keys), 100000)) });
        xa_be_wasm_across_counts(tail(keys), across, blks, if ((!b.is_none()) && al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold")))) {
            m
        } else {
            xa_be_wasm_kconst_count(across.get(head(keys)), m)
        })
    }
}

/// Count how many distinct val names map to each shadow slot index in `slots`.
pub fn xa_be_wasm_slot_mult(ks: Val, slots: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let sl = slots.get(head(ks));
        let c = {
            let v = m.get(sl);
            if v.is_none() {
                0
            } else {
                v
            }
        };
        xa_be_wasm_slot_mult(tail(ks), slots, map_put(m, sl, al_wrap((c + 1))))
    }
}

/// Choose val names kept directly in exclusive shadow slots (zero spills, zero reloads, zero local):
/// restricted to slots with multiplicity 1 and profitable whenever 3 * uses <= 7 * safepoints crossed.
pub fn xa_be_wasm_slot_res_loop(names: Val, slots: Val, mult: Val, acnt: Val, uses: Val, m: Val) -> Val {
    if names.is_none() {
        m
    } else {
        let nm = head(names);
        let sl = slots.get(nm);
        let s = {
            let v = acnt.get(nm);
            if v.is_none() {
                0
            } else {
                v
            }
        };
        let u = {
            let v = uses.get(nm);
            if v.is_none() {
                0
            } else {
                v
            }
        };
        xa_be_wasm_slot_res_loop(tail(names), slots, mult, acnt, uses, if ((mult.get(sl) == 1) && (s >= 1) && (al_wrap((3 * u)) <= al_wrap((7 * s)))) {
            map_put(m, nm, sl)
        } else {
            m
        })
    }
}

/// Build the exclusive slot-resident map (val-name -> shadow slot index) for a function's `slots` and `across` sets.
pub fn xa_be_wasm_slot_res_map(slots: Val, across: Val, uses: Val, blks: Val) -> Val {
    let ks = map_keys(slots);
    if ks.is_none() {
        HashMap::new()
    } else {
        xa_be_wasm_slot_res_loop(ks, slots, xa_be_wasm_slot_mult(ks, slots, HashMap::new()), xa_be_wasm_across_counts(map_keys(across), across, blks, HashMap::new()), uses, HashMap::new())
    }
}

/// Assign compacted shadow slots starting at `k` via greedy interference-graph coloring over `across`, returning `(slot-map . K)`.
pub fn xa_be_wasm_assign_slots(keys: Val, across: Val, m: Val, k: Val) -> Val {
    if keys.is_none() {
        cons(m, k)
    } else {
        let adj = xa_be_wasm_build_adj(keys, across, HashMap::new());
        xa_be_wasm_color_loop(map_keys(adj), adj, m, k, k)
    }
}

/// Tagged word of an h.const operand that is a single i64.const (nil or a fixnum), or nil.
pub fn xa_be_wasm_kconst_word(op: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    let a1 = xa_air_v_op_arg1(op);
    if al_eq(tag, sym("imm-nil")) {
        7
    } else if (al_eq(tag, sym("imm-i")) &&
        numberp(a1) &&
        (!f64p(a1)) &&
        al_truthy(&(xa_be_a64_fixnum_fits(a1)))) {
        (a1 * 8)
    } else {
        None
    }
}

/// Count every variable operand of instructions i..n-1 (and the block terminators) of blocks bi..nb-1.
pub fn xa_be_wasm_kconst_uses(blks: Val, bi: Val, nb: Val, m: Val) -> Val {
    if (bi >= nb) {
        m
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let tm = xa_air_blk_term(b);
        let m1 = xa_be_wasm_kconst_count((if tm.is_none() { None } else { xa_be_wasm_ops_vars(xa_air_term_args(tm), None) }), m);
        xa_be_wasm_kconst_uses(blks, al_wrap((bi + 1)), nb, xa_be_wasm_kconst_uses_insts(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), m1))
    }
}

/// Count the variable operands of instructions i..n-1 onto m.
pub fn xa_be_wasm_kconst_uses_insts(insts: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_be_wasm_kconst_uses_insts(insts, al_wrap((i + 1)), n, xa_be_wasm_kconst_count(xa_be_wasm_ops_vars(xa_air_inst_args(xa_air_v_inst_at(insts, i)), None), m))
    }
}

/// Add one use for each name of the list.
pub fn xa_be_wasm_kconst_count(names: Val, m: Val) -> Val {
    if names.is_none() {
        m
    } else {
        xa_be_wasm_kconst_count(tail(names), map_put(m, head(names), al_wrap((1 + {
            let c = m.get(head(names));
            if c.is_none() {
                0
            } else {
                c
            }
        }))))
    }
}

/// True for an h.const operand lowered to the address of a static, pointer-free object (a non-empty string literal or a
/// boxed f64): static data lies below the collected heap, so such a value never moves and needs no GC root.
pub fn xa_be_wasm_static_const_p(op: Val, dm: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    let a1 = xa_air_v_op_arg1(op);
    if al_eq(tag, sym("imm-str")) {
        (stringp(a1) && (a1.len() > 0))
    } else if al_eq(tag, sym("imm-f")) {
        true
    } else if al_eq(tag, sym("imm-data")) {
        let e = (if dm.is_none() { None } else { dm.get(a1) });
        ((!e.is_none()) && ((nth(0, e) == "string") && (stringp(nth(1, e)) && ((nth(1, e)).len() > 0))))
    } else {
        None
    }
}

/// Scan of the h.const destinations: (remat . nonptr), remat mapping each rematerialized name to its tagged word and
/// nonptr holding every h.const destination that is never a heap pointer (fixnums, nil, static pointer-free objects).
pub fn xa_be_wasm_kconst_map(blks: Val, nb: Val, lvt: Val, dm: Val) -> Val {
    if (nb == 0) {
        cons(HashMap::new(), HashMap::new())
    } else {
        xa_be_wasm_kconst_blks(blks, 0, nb, lvt, dm, xa_be_wasm_kconst_uses(blks, 0, nb, HashMap::new()), cons(HashMap::new(), HashMap::new()))
    }
}

/// Scan blocks bi..nb-1 for xa-be-wasm-kconst-map.
pub fn xa_be_wasm_kconst_blks(blks: Val, bi: Val, nb: Val, lvt: Val, dm: Val, uses: Val, m: Val) -> Val {
    if (bi >= nb) {
        m
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
        xa_be_wasm_kconst_blks(blks, al_wrap((bi + 1)), nb, lvt, dm, uses, xa_be_wasm_kconst_insts(insts, 0, xa_air_v_ninsts(insts), lvt, dm, uses, m))
    }
}

/// Scan instructions i..n-1 for xa-be-wasm-kconst-blks.
pub fn xa_be_wasm_kconst_insts(insts: Val, i: Val, n: Val, lvt: Val, dm: Val, uses: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let onm = xa_air_inst_op(ins).to_string();
        let hc = ((onm == "h.const") && (pairp(ds) && tail(ds).is_none()));
        let fw = ((onm == "l.fix.word") && (pairp(ds) && tail(ds).is_none()));
        let op = (if al_truthy(&(hc)) { head(xa_air_inst_args(ins)) } else { None });
        let w = (if al_truthy(&(hc)) { xa_be_wasm_kconst_word(op) } else { None });
        let nm = (if (al_truthy(&(hc)) || al_truthy(&(fw))) { xa_air_v_dst_name(head(ds)) } else { None });
        let k = if nm.is_none() {
            0
        } else {
            {
                let c = uses.get(nm);
                if c.is_none() {
                    0
                } else {
                    c
                }
            }
        };
        let rm = if ((!w.is_none()) && al_eq(lvt.get(nm), 126) && ((k <= 1) || ((w >= -64) && (w < 64)))) {
            map_put(head(m), nm, w)
        } else {
            head(m)
        };
        let np = if (al_truthy(&(fw)) ||
                (al_truthy(&(hc)) && ((!w.is_none()) || al_truthy(&(xa_be_wasm_static_const_p(op, dm)))))) {
            map_put(tail(m), nm, true)
        } else {
            tail(m)
        };
        xa_be_wasm_kconst_insts(insts, al_wrap((i + 1)), n, lvt, dm, uses, cons(rm, np))
    }
}

/// Value table for the GC liveness analysis: non-pointer constants are retyped i64, so they get no shadow slot.
pub fn xa_be_wasm_kconst_valtbl(names: Val, valtbl: Val) -> Val {
    if names.is_none() {
        valtbl
    } else {
        xa_be_wasm_kconst_valtbl(tail(names), map_put((if valtbl.is_none() { HashMap::new() } else { valtbl }), head(names), vec![head(names), "i64", None]))
    }
}

/// True when an l.alloc with size operand op-n takes the inline bump path, which spills only on its slow branch.
pub fn xa_be_wasm_alloc_imm_p(op_n: Val) -> Val {
    (
        al_eq(xa_air_v_op_tag(op_n), sym("imm-i")) &&
        ((xa_air_v_op_arg1(op_n) > 0) && (xa_air_v_op_arg1(op_n) <= 536870912))
    )
}

/// Sync set after instruction ins at across key k: spilling `xs` invalidates any different variable sharing a slot
/// with `xs` (including on inline `l.alloc` slow branches), adds `xs` on unconditional safepoints, scrubs on arena exit,
/// and kills redefined destinations.
pub fn xa_be_wasm_ssync_step(ins: Val, k: Val, s: Val, across: Val, slots: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let xs = across.get(k);
    let s0 = if (xs.is_none() || slots.is_none() || (s.len() == 0)) {
        s
    } else {
        xa_be_wasm_ssync_kill_clob(
            map_keys(s),
            s,
            slots,
            xa_be_wasm_ssync_owners(xs, slots, HashMap::new())
        )
    };
    let s1 = (if (op == "h.arena.exit") { xa_be_wasm_set_add_list(xs, HashMap::new()) } else { (if ((op == "l.alloc") && al_truthy(&(xa_be_wasm_alloc_imm_p(head(xa_air_inst_args(ins)))))) { s0 } else { xa_be_wasm_set_add_list(xs, s0) }) });
    xa_be_wasm_set_del_list(xa_be_wasm_dst_names(xa_air_inst_dsts(ins), None), s1)
}

/// Walk instructions i..n-1 of block bi from sync set s, returning the exit set; when skip is a map, also record at
/// each safepoint key the across names whose slot already matches (returns (exit-set . skip) then).
pub fn xa_be_wasm_ssync_insts(insts: Val, i: Val, n: Val, bi: Val, s: Val, across: Val, slots: Val, skip: Val) -> Val {
    if (i >= n) {
        cons(s, skip)
    } else {
        let k = al_wrap((al_wrap((bi * 100000)) + i));
        let xs = across.get(k);
        let skip1 = if (skip.is_none() || xs.is_none()) {
            skip
        } else {
            map_put(skip, k, xa_be_wasm_ssync_inter(xs, s, HashMap::new()))
        };
        xa_be_wasm_ssync_insts(insts, al_wrap((i + 1)), n, bi, xa_be_wasm_ssync_step(xa_air_v_inst_at(insts, i), k, s, across, slots), across, slots, skip1)
    }
}

/// Set of the names in list ks that set map b holds.
pub fn xa_be_wasm_ssync_inter(ks: Val, b: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if b.get(head(ks)).is_none() {
        xa_be_wasm_ssync_inter(tail(ks), b, acc)
    } else {
        xa_be_wasm_ssync_inter(tail(ks), b, map_put(acc, head(ks), true))
    }
}

/// Meet of the computed exit sets (outs entries are (set)) of predecessors ps: (found-p . intersection).
pub fn xa_be_wasm_ssync_meet(ps: Val, outs: Val, found: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(found, acc)
    } else if outs.get(head(ps)).is_none() {
        xa_be_wasm_ssync_meet(tail(ps), outs, found, acc)
    } else if (!al_truthy(&(found))) {
        xa_be_wasm_ssync_meet(tail(ps), outs, true, head(outs.get(head(ps))))
    } else {
        xa_be_wasm_ssync_meet(tail(ps), outs, true, xa_be_wasm_ssync_inter(map_keys(acc), head(outs.get(head(ps))), HashMap::new()))
    }
}

/// Entry sync set of block bi, or nil while every predecessor is still unknown (optimistic top). The function
/// entry block and blocks without predecessors start empty; block parameters are rewritten by edge copies.
pub fn xa_be_wasm_ssync_in(bi: Val, preds: Val, outs: Val, bparams: Val) -> Val {
    let ps = xa_be_wasm_mg_list(preds, bi);
    if ((bi == 0) || ps.is_none()) {
        HashMap::new()
    } else {
        let r = xa_be_wasm_ssync_meet(ps, outs, None, None);
        if al_truthy(&(head(r))) {
            xa_be_wasm_set_del_list(bparams.get(bi), tail(r))
        } else {
            None
        }
    }
}

/// Predecessor lists (block index -> list) from the per-block successor indices in infos.
pub fn xa_be_wasm_ssync_preds(infos: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_be_wasm_ssync_preds(infos, al_wrap((i + 1)), n, xa_be_wasm_gc_add_callers(nth(0, infos.get(i)), i, m))
    }
}

/// One forward sweep over blocks i..n-1 recomputing exit sets (outs entries are (set)); returns (changed-p . outs).
/// Sets only shrink once known, so an unchanged size means an unchanged set.
pub fn xa_be_wasm_ssync_sweep(blks: Val, i: Val, n: Val, preds: Val, bparams: Val, across: Val, slots: Val, outs: Val, changed: Val) -> Val {
    if (i >= n) {
        cons(changed, outs)
    } else {
        let s = xa_be_wasm_ssync_in(i, preds, outs, bparams);
        if s.is_none() {
            xa_be_wasm_ssync_sweep(blks, al_wrap((i + 1)), n, preds, bparams, across, slots, outs, changed)
        } else {
            let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
            let out = head(xa_be_wasm_ssync_insts(insts, 0, xa_air_v_ninsts(insts), i, s, across, slots, None));
            let old = outs.get(i);
            let same = ((!old.is_none()) && (head(old).len() == out.len()));
            xa_be_wasm_ssync_sweep(blks, al_wrap((i + 1)), n, preds, bparams, across, slots, (if al_truthy(&(same)) { outs } else { map_put(outs, i, vec![out]) }), (if al_truthy(&(changed)) { changed } else { (!al_truthy(&(same))) }))
        }
    }
}

/// Iterate sweeps to the greatest fixed point.
pub fn xa_be_wasm_ssync_fix(blks: Val, n: Val, preds: Val, bparams: Val, across: Val, slots: Val, outs: Val) -> Val {
    let r = xa_be_wasm_ssync_sweep(blks, 0, n, preds, bparams, across, slots, outs, None);
    if al_truthy(&(head(r))) {
        xa_be_wasm_ssync_fix(blks, n, preds, bparams, across, slots, tail(r))
    } else {
        tail(r)
    }
}

/// Record the skip sets of blocks i..n-1 from the fixed point (a block whose entry stays unknown is unreachable).
pub fn xa_be_wasm_ssync_record(blks: Val, i: Val, n: Val, preds: Val, bparams: Val, across: Val, slots: Val, outs: Val, skip: Val) -> Val {
    if (i >= n) {
        skip
    } else {
        let s = xa_be_wasm_ssync_in(i, preds, outs, bparams);
        xa_be_wasm_ssync_record(blks, al_wrap((i + 1)), n, preds, bparams, across, slots, outs, if s.is_none() {
            skip
        } else {
            {
                let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i));
                tail(xa_be_wasm_ssync_insts(insts, 0, xa_air_v_ninsts(insts), i, s, across, slots, skip))
            }
        })
    }
}

/// Map across key -> set of the names whose slot already matches their local at that safepoint (no spill needed).
pub fn xa_be_wasm_ssync_skip(blks: Val, infos: Val, n: Val, across: Val, bparams: Val, slots: Val) -> Val {
    if (across.len() == 0) {
        HashMap::new()
    } else {
        let preds = xa_be_wasm_ssync_preds(infos, 0, n, HashMap::new());
        let outs = xa_be_wasm_ssync_fix(blks, n, preds, bparams, across, slots, HashMap::new());
        xa_be_wasm_ssync_record(blks, 0, n, preds, bparams, across, slots, outs, HashMap::new())
    }
}

/// Arithmetic, memory, and non-allocating string-print helpers the lowering calls.
pub fn xa_be_wasm_rt_helper_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_wasm_bswap64",
            vec![vec![sym("x"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("a"),
                        sym("i64"),
                        vec![
                            sym("or"),
                            vec![sym("and"), vec![sym("shr"), sym("x"), 8], 71777214294589695],
                            vec![sym("shl"), vec![sym("and"), sym("x"), 71777214294589695], 8]
                        ]
                    ],
                    vec![
                        sym("b"),
                        sym("i64"),
                        vec![
                            sym("or"),
                            vec![sym("and"), vec![sym("shr"), sym("a"), 16], 281470681808895],
                            vec![sym("shl"), vec![sym("and"), sym("a"), 281470681808895], 16]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("or"), vec![sym("shr"), sym("b"), 32], vec![sym("shl"), sym("b"), 32]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_umulh",
            vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("alo"), sym("i64"), vec![sym("and"), sym("a"), 4294967295]],
                    vec![sym("ahi"), sym("i64"), vec![sym("shr"), sym("a"), 32]],
                    vec![sym("blo"), sym("i64"), vec![sym("and"), sym("b"), 4294967295]],
                    vec![sym("bhi"), sym("i64"), vec![sym("shr"), sym("b"), 32]],
                    vec![sym("p0"), sym("i64"), vec![sym("*"), sym("alo"), sym("blo")]],
                    vec![sym("p1"), sym("i64"), vec![sym("*"), sym("alo"), sym("bhi")]],
                    vec![sym("p2"), sym("i64"), vec![sym("*"), sym("ahi"), sym("blo")]],
                    vec![sym("p3"), sym("i64"), vec![sym("*"), sym("ahi"), sym("bhi")]],
                    vec![
                        sym("mid"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("shr"), sym("p0"), 32], vec![sym("and"), sym("p1"), 4294967295]],
                            vec![sym("and"), sym("p2"), 4294967295]
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("+"),
                        vec![
                            sym("+"),
                            vec![sym("+"), sym("p3"), vec![sym("shr"), sym("p1"), 32]],
                            vec![sym("shr"), sym("p2"), 32]
                        ],
                        vec![sym("shr"), sym("mid"), 32]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_mulh",
            vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("h"), sym("i64"), vec![sym("call"), "rt_wasm_umulh", sym("a"), sym("b")]]],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("a"), 0],
                    vec![sym("set!"), sym("h"), vec![sym("-"), sym("h"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("b"), 0],
                    vec![sym("set!"), sym("h"), vec![sym("-"), sym("h"), sym("a")]]
                ],
                vec![sym("ret"), sym("h")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_alloc_fill",
            vec![
                vec![sym("p"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("v"), sym("i64")],
                vec![sym("wbs"), sym("i64")],
                vec![sym("valp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("sz"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<="), sym("n"), 0], 8, vec![sym("and"), vec![sym("+"), sym("n"), 7], -8]]
                    ],
                    vec![sym("i"), sym("i64"), 8],
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("i"), sym("sz")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("i")]],
                        0,
                        sym("v")
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("valp"), 0],
                        vec![sym("!="), vec![sym("and"), sym("v"), 7], 0],
                        vec![sym("!="), sym("v"), 7]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("u>="),
                                vec![
                                    sym("-"),
                                    sym("p"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 16]], 0]
                                ],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 32]], 0]
                            ],
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65496]], 0],
                                0
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("i"), sym("wbs")],
                            vec![
                                sym("while"),
                                vec![sym("u<"), sym("i"), sym("sz")],
                                vec![sym("call-void"), "rt_rem_slot", vec![sym("+"), sym("p"), sym("i")], sym("v")],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_write_all",
            vec![vec![sym("fd"), sym("i64")], vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("off"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("off"), sym("n")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_wasm_host_write",
                                    sym("fd"),
                                    vec![sym("+"), sym("buf"), sym("off")],
                                    vec![sym("-"), sym("n"), sym("off")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("rc"), -4],
                            vec![sym("continue")],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("rc"), 0],
                                vec![sym("break")],
                                vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_print_str_sp",
            vec![vec![sym("fd"), sym("i64")], vec![sym("s"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]]],
                vec![
                    sym("call-void"),
                    "rt_wasm_write_all",
                    sym("fd"),
                    vec![sym("+"), sym("obj"), 16],
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]
                ],
                vec![sym("call-void"), "rt_wasm_write_all", sym("fd"), vec![sym("sym-addr"), "rt_wasm_sp_nl"], 1],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_print_str_fd",
            vec![vec![sym("fd"), sym("i64")], vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]]],
                vec![
                    sym("call-void"),
                    "rt_wasm_write_all",
                    sym("fd"),
                    vec![sym("+"), sym("obj"), 16],
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]
                ],
                vec![
                    sym("call-void"),
                    "rt_wasm_write_all",
                    sym("fd"),
                    vec![sym("+"), vec![sym("sym-addr"), "rt_wasm_sp_nl"], 1],
                    1
                ],
                vec![sym("ret"), sym("s")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_print_nl_fd",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("call-void"),
                "rt_wasm_write_all",
                sym("fd"),
                vec![sym("+"), vec![sym("sym-addr"), "rt_wasm_sp_nl"], 1],
                1
            ],
            vec![sym("ret"), vec![None]]
        ]
    ]
}

/// Index of a callable by name (error when missing).
pub fn xa_be_wasm_fidx(nm: Val, mc: Val) -> Val {
    let info = xa_be_wasm_fn_info(nm, mc);
    if info.is_none() {
        panic!("{}", concat("xa-be-wasm: missing function ", nm));
    } else {
        nth(0, info)
    }
}

/// Hot-offset 64-bit load helper specs (single i64 base arg -> i64) for common Alien object/struct offsets.
pub fn xa_be_wasm_ld64_specs() -> Val {
    vec![
        vec!["__wasm_ld64", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld64_o", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_ld64_m5", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld64_3", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld64_6", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld64_7", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld64_8", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld64_11", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld64_14", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld64_15", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld64_16", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld64_19", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld64_24", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld64_27", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld8", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld8_o", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_st8", vec!["i64", "i64"], None, vec![126, 126], None],
        vec!["__wasm_st8_o", vec!["i64", "i64", "i64"], None, vec![126, 126, 126], None]
    ]
}

/// Outlined bounds-checked store, address-check, shadow-frame, and bump-alloc helper specs (placed at low indices < 128).
pub fn xa_be_wasm_compact_specs() -> Val {
    xa_append_fast(
        xa_be_wasm_ld64_specs(),
        xa_append_fast(
            xa_be_wasm_diet_stub_specs(),
            vec![
                vec!["__wasm_st64", vec!["i64", "i64"], None, vec![126, 126], None],
                vec!["__wasm_st64_o", vec!["i64", "i64", "i64"], None, vec![126, 126, 126], None],
                vec!["__wasm_st64_8", vec!["i64", "i64"], None, vec![126, 126], None],
                vec!["__wasm_st64_16", vec!["i64", "i64"], None, vec![126, 126], None],
                vec!["__wasm_st64_24", vec!["i64", "i64"], None, vec![126, 126], None],
                vec!["__wasm_st64_32", vec!["i64", "i64"], None, vec![126, 126], None],
                vec!["__wasm_chk1", vec!["i64"], vec!["i32"], vec![126], vec![127]],
                vec!["__wasm_chk2", vec!["i64"], vec!["i32"], vec![126], vec![127]],
                vec!["__wasm_chk4", vec!["i64"], vec!["i32"], vec![126], vec![127]],
                vec!["__wasm_chk8", vec!["i64"], vec!["i32"], vec![126], vec![127]],
                vec!["__wasm_chk16", vec!["i64"], vec!["i32"], vec![126], vec![127]],
                vec!["__wasm_chk16_off", vec!["i64", "i64"], vec!["i32"], vec![126, 126], vec![127]],
                vec!["__wasm_pro", vec!["i32", "i32"], vec!["i32"], vec![127, 127], vec![127]],
                vec!["__wasm_pro_ng", vec!["i32", "i32"], vec!["i32"], vec![127, 127], vec![127]],
                vec!["__wasm_pro_v", vec!["i32", "i32"], None, vec![127, 127], None],
                vec!["__wasm_pro_v_ng", vec!["i32", "i32"], None, vec![127, 127], None],
                vec!["__wasm_pro0", None, None, None, None],
                vec!["__wasm_pro0_ng", None, None, None, None],
                vec!["__wasm_epi", None, None, None, None],
                vec!["__wasm_epi1", None, None, None, None],
                vec!["__wasm_try_alloc", vec!["i64"], vec!["i64"], vec![126], vec![126]],
                vec!["__wasm_alloc_hdr", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]]
            ]
        )
    )
}

/// Hand-written wasm stub specs: (name air-param-types air-rets wasm-params wasm-results).
pub fn xa_be_wasm_stub_specs() -> Val {
    xa_append_fast(
        xa_be_wasm_compact_specs(),
        vec![
            vec!["rt_gc_entry", None, None, None, None],
            vec!["rt_call_clo", vec!["val", "i64", "ptr"], vec!["val"], vec![126, 126, 126], vec![126]],
            vec!["rt_call_clo_vec", vec!["val", "val"], vec!["val"], vec![126, 126], vec![126]],
            vec!["rt_sha256_blocks_shani", vec!["i64", "i64", "i64"], None, vec![126, 126, 126], None],
            vec!["rt_crc32c_hw", vec!["i64", "i64", "i64"], vec!["i64"], vec![126, 126, 126], vec![126]],
            vec!["rt_wasm_memory_size", None, vec!["i64"], None, vec![126]],
            vec!["rt_wasm_memory_grow", vec!["i64"], vec!["i64"], vec![126], vec![126]],
            vec!["rt_wasm_host_write", vec!["i64", "i64", "i64"], vec!["i64"], vec![126, 126, 126], vec![126]],
            vec!["rt_wasm_host_read", vec!["i64", "i64", "i64"], vec!["i64"], vec![126, 126, 126], vec![126]],
            vec!["rt_wasm_host_exit", vec!["i64"], None, vec![126], None],
            vec!["rt_wasm_clock_ns", vec!["i64"], vec!["i64"], vec![126], vec![126]],
            vec!["rt_wasm_wall_ns", None, vec!["i64"], None, vec![126]],
            vec!["rt_sb_longjmp", vec!["i64"], None, vec![126], None],
            vec![
                "rt_jit_invoke_tramp",
                vec!["i64", "i64", "i64", "i64", "i64", "i64", "i64"],
                vec!["val"],
                vec![126, 126, 126, 126, 126, 126, 126],
                vec![126]
            ],
            vec![
                "rt_clone_thread",
                vec!["i64", "i64", "i64", "i64"],
                vec!["i64"],
                vec![126, 126, 126, 126],
                vec![126]
            ],
            vec!["rt_lib_run_init_on_tc", vec!["i64"], vec!["i64"], vec![126], vec![126]],
            vec!["rt_wasm_oob_trap", None, None, None, None],
            vec!["rt_wasm_stack_trap", None, None, None, None],
            vec!["rt_wasm_reset_state", None, None, None, None],
            vec![
                "rt_wasm_restore_state",
                vec!["i64", "i64", "i64", "i64", "i64", "i64"],
                None,
                vec![126, 126, 126, 126, 126, 126],
                None
            ],
            vec!["rt_wasm_host_return", None, None, None, None],
            vec!["rt_wasm_sync_memlim", None, None, None, None],
            vec!["rt_wasm_leaf_cold", vec!["i32"], None, vec![127], None]
        ]
    )
}

/// Append bytes [lsrc, lsrc+ln) into a capped linear-memory buffer whose i32 length lives at len-addr, optionally NUL-terminating.
pub fn xa_be_wasm_buf_append(buf: Val, cap: Val, len_addr: Val, lsrc: Val, ln: Val, lt: Val, nul_term_p: Val, acc: Val) -> Val {
    let base = xa_be_wasm_asm(acc, i32(cap), i32(len_addr), mem(40, 2, 0), op(107), lget(ln), op(167), ltee(lt), i32(cap), i32(len_addr), mem(40, 2, 0), op(107), lget(lt), op(73), select(), lset(lt), i32(buf), i32(len_addr), mem(40, 2, 0), op(106), lget(lsrc), op(167), lget(lt), mcopy(), i32(len_addr), i32(len_addr), mem(40, 2, 0), lget(lt), op(106));
    if al_truthy(&(nul_term_p)) {
        xa_be_wasm_asm(base, ltee(lt), mem(54, 2, 0), i32(buf), lget(lt), op(106), i32(0), mem(58, 0, 0))
    } else {
        xa_obj_wasm_mem(54, 2, 0, base)
    }
}

/// Append bytes copying [src, src+n) (i64 locals) to the last-error buffer (capped at 4095, NUL-terminated)
/// and mark `g_inited = 3` and `g_leaf_err = 3` so pure-leaf fast paths detect dirty `lasterr` without a linear-memory load.
pub fn xa_be_wasm_lasterr_append(lsrc: Val, ln: Val, lt: Val, mc: Val, acc: Val) -> Val {
    xa_be_wasm_lasterr_append_vec(lsrc, ln, lt, mc, acc)
}

/// Load the table index only after checking the untagged closure address.
pub fn xa_be_wasm_load_clo_index(clo: Val, fx: Val, mc: Val, acc: Val) -> Val {
    xa_be_wasm_asm(acc, lget(clo), i64(-8), op(131), xa_be_wasm_chk_addr(16, fx, mc), mem(41, 3, 8), op(167))
}

/// Dispatch apply's vector through a counted, non-moving copy of its argument values.
pub fn xa_be_wasm_call_vector_body(mc: Val) -> Val {
    let fx = xa_be_wasm_gen_fx(2, 1030);
    let vec_2 = fx.get("ti");
    let argc = fx.get("ti2");
    vec![
        xa_be_wasm_gen_locals(),
        xa_be_wasm_asm(None, lget(0), i64(7), op(131), i64(4), op(82), trap_if("rt_err_notfn", mc), lget(1), i64(7), op(131), i64(5), op(82), trap_if("rt_err_not_vec", mc), lget(1), i64(5), op(125), xa_be_wasm_chk_addr(16, fx, mc), ltee(vec_2), mem(41, 3, 0), i64(248), op(131), i64(104), op(82), trap_if("rt_err_not_vec", mc), lget(vec_2), mem(41, 3, 8), ltee(fx.get("tb")), i64(1030), op(86), trap_if("rt_prim_oob", mc), lget(fx.get("tb")), op(167), lset(argc), lget(vec_2), op(173), i64(4080), op(125), lget(fx.get("tb")), i64(3), op(134), op(124), gget(xa_be_wasm_g_memlim()), op(86), xa_be_wasm_oob_br(), xa_be_wasm_pro(fx, mc), lget(fx.get("tsb")), lget(vec_2), i32(16), op(106), lget(argc), i32(3), op(116), mcopy(), lget(0), lget(fx.get("tsb")), lget(argc), xa_be_wasm_load_clo_index(0, fx, mc), icall(xa_be_wasm_clo_type()), xa_be_wasm_epi(fx, mc))
    ]
}

/// Emit a WASI preview1 fd_write/fd_read call using one ciovec at scratch+16 and nwritten/nread at scratch+32.
pub fn xa_be_wasm_wasi_fd_io(scr: Val, wasi_fn: Val, mc: Val, pre: Val) -> Val {
    vec![
        vec![127],
        xa_be_wasm_asm(pre, i32((scr + 16)), lget(1), op(167), mem(54, 2, 0), i32((scr + 20)), lget(2), op(167), mem(54, 2, 0), lget(0), op(167), i32((scr + 16)), i32(1), i32((scr + 32)), call_fn(wasi_fn, mc), ltee(3), if_(126), i64(0), lget(3), op(173), op(125), else_(), i32((scr + 32)), mem(53, 2, 0), end())
    ]
}

/// Refresh the checked-access memory limit global and its per-width limits from the current page count (top of
/// stack: i64 pages).
pub fn xa_be_wasm_sync_memlim(acc: Val) -> Val {
    xa_be_wasm_sync_lims(vec![1, 2, 4, 8, 16], xa_be_wasm_asm(acc, i64(16), op(134), i64(4096), op(125), gset(xa_be_wasm_g_memlim())))
}

/// Set each per-width limit global of widths nbs to $memlim4k - nb.
pub fn xa_be_wasm_sync_lims(nbs: Val, acc: Val) -> Val {
    if nbs.is_none() {
        acc
    } else {
        xa_be_wasm_sync_lims(tail(nbs), xa_be_wasm_asm(acc, gget(xa_be_wasm_g_memlim()), i64(head(nbs)), op(125), gset(xa_be_wasm_g_lim(head(nbs)))))
    }
}

/// Build the wasm body (reversed) of a handwritten runtime intrinsic; returns (locals body-rev).
pub fn xa_be_wasm_stub_body(nm: Val, mc: Val) -> Val {
    let wasi = mc.get("wasi");
    let scr = xa_be_wasm_scratch(mc);
    xa_be_wasm_str_case(nm, "rt_gc_entry"(vec![None, xa_obj_wasm_call(xa_be_wasm_fidx("rt_gc_run", mc), None)]), "rt_call_clo"(
        vec![
            vec![126],
            xa_be_wasm_asm(None, lget(0), i64(7), op(131), i64(4), op(82), trap_if("rt_err_notfn", mc), lget(0), lget(2), op(167), lget(1), op(167), xa_be_wasm_load_clo_index(0, map_put(HashMap::new(), "ta", 3), mc), ricall(xa_be_wasm_clo_type(), mc))
        ]
    ), "rt_call_clo_vec"(xa_be_wasm_call_vector_body(mc)), ("rt_sha256_blocks_shani"("rt_sb_longjmp", "rt_jit_invoke_tramp", "rt_lib_run_init_on_tc"))(vec![None, xa_obj_wasm_unreachable(None)]), "rt_crc32c_hw"(vec![None, xa_obj_wasm_i64_const(0, None)]), "rt_clone_thread"(vec![None, xa_obj_wasm_i64_const(-38, None)]), "rt_wasm_memory_size"(vec![vec![126], xa_be_wasm_asm(None, msize(), op(173), ltee(0), xa_be_wasm_sync_memlim(), lget(0))]), "rt_wasm_memory_grow"(
        vec![
            vec![127],
            xa_be_wasm_asm(None, lget(0), i64(65536), op(86), if_(64), i64(-1), ret(), end(), lget(0), op(167), mgrow(), ltee(1), i32(-1), op(71), if_(64), msize(), op(173), xa_be_wasm_sync_memlim(), end(), lget(1), op(172))
        ]
    ), "rt_wasm_host_write"(
        {
            let pre = xa_be_wasm_asm(None, lget(0), i64(2), op(81), if_(64), xa_be_wasm_lasterr_append(1, 2, 3, mc), end());
            if al_truthy(&(wasi)) {
                xa_be_wasm_wasi_fd_io(scr, "wasi_fd_write", mc, pre)
            } else {
                vec![
                    vec![127],
                    xa_be_wasm_asm(pre, lget(0), i64(1), op(81), lget(0), i64(2), op(81), op(114), op(69), if_(64), i64(-9), ret(), end(), xa_be_wasm_buf_append(xa_be_wasm_outbuf(mc), xa_be_wasm_outbuf_cap(mc), scr, 1, 2, 3, None), lget(2))
                ]
            }
        }
    ), "rt_wasm_host_read"(
        if al_truthy(&(wasi)) {
            xa_be_wasm_wasi_fd_io(scr, "wasi_fd_read", mc, None)
        } else {
            vec![None, xa_obj_wasm_i64_const(0, None)]
        }
    ), "rt_wasm_host_exit"(
        if (al_truthy(&(wasi)) && (!al_truthy(&(mc.get("lib-p"))))) {
            vec![None, xa_be_wasm_asm(None, lget(0), op(167), call_fn("wasi_proc_exit", mc), unreach())]
        } else {
            vec![None, xa_be_wasm_asm(None, i32((scr + 8)), lget(0), mem(55, 3, 0), xa_be_wasm_exit_throw(mc))]
        }
    ), "rt_wasm_clock_ns"(
        if al_truthy(&(wasi)) {
            vec![
                None,
                xa_be_wasm_asm(None, lget(0), i64(3), op(86), if_(127), i32(1), else_(), lget(0), op(167), end(), i64(1), i32((scr + 48)), call_fn("wasi_clock_time_get", mc), if_(126), i64(-5), else_(), i32((scr + 48)), mem(41, 3, 0), end())
            ]
        } else {
            vec![
                None,
                xa_be_wasm_asm(None, i32((scr + 48)), i32((scr + 48)), mem(41, 3, 0), i64(1000), op(124), mem(55, 3, 0), i32((scr + 48)), mem(41, 3, 0))
            ]
        }
    ), "rt_wasm_wall_ns"(
        vec![
            None,
            if al_truthy(&(wasi)) {
                xa_be_wasm_asm(None, i32(0), i64(1), i32((scr + 48)), call_fn("wasi_clock_time_get", mc), if_(126), i64(-5), else_(), i32((scr + 48)), mem(41, 3, 0), end())
            } else {
                xa_obj_wasm_i64_const(-5, None)
            }
        ]
    ), "rt_wasm_oob_trap"(vec![None, xa_be_wasm_fatal_stub_body("rt_wasm_msg_oob", xa_be_wasm_msg_oob().len(), mc)]), "rt_wasm_stack_trap"(vec![None, xa_be_wasm_fatal_stub_body("rt_wasm_msg_stk", xa_be_wasm_msg_stk().len(), mc)]), "rt_wasm_reset_state"(vec![vec![127, 127], xa_be_wasm_reset_state_body(mc)]), "rt_wasm_restore_state"(vec![vec![127], xa_be_wasm_restore_state_body(mc)]), "rt_wasm_host_return"(vec![vec![127, 127], xa_be_wasm_host_return_body(mc)]), "rt_wasm_sync_memlim"(
        vec![
            vec![126],
            xa_be_wasm_asm(None, msize(), op(173), i64(16), op(134), i64(4096), op(125), ltee(0), gget(xa_be_wasm_g_memlim()), op(82), if_(64), lget(0), gset(xa_be_wasm_g_memlim()), xa_be_wasm_sync_lims(vec![1, 2, 4, 8, 16]), end())
        ]
    ), "rt_wasm_leaf_cold"(vec![None, xa_be_wasm_leaf_cold_body(mc)]), else_(xa_be_wasm_compact_stub_body(nm, mc)))
}

/// Body of an outlined bounds-checked address check `(addr: i64) -> i32` for width nb (1/2/4/8/16).
pub fn xa_be_wasm_chk_body(nb: Val, mc: Val) -> Val {
    vec![
        None,
        xa_be_wasm_asm(None, lget(0), i64(4096), op(125), gget(xa_be_wasm_g_lim(nb)), op(86), trap_if("rt_wasm_oob_trap", mc), lget(0), op(167))
    ]
}

/// Body of an outlined bounds-checked 64-bit load at constant offset `off` `(base: i64) -> i64`.
pub fn xa_be_wasm_ld64_k_body(off: Val, mc: Val) -> Val {
    vec![
        vec![126],
        xa_be_wasm_asm(None, lget(0), i64((off - 4096)), op(124), ltee(1), gget(xa_be_wasm_g_lim(8)), op(86), trap_if("rt_wasm_oob_trap", mc), lget(1), op(167), mem(41, 3, 4096))
    ]
}

/// Body of an outlined bounds-checked 64-bit store at constant offset `off` `(base: i64, val: i64) -> ()`.
pub fn xa_be_wasm_st64_k_body(off: Val, mc: Val) -> Val {
    vec![
        vec![126],
        xa_be_wasm_asm(None, lget(0), i64((off - 4096)), op(124), ltee(2), gget(xa_be_wasm_g_lim(8)), op(86), trap_if("rt_wasm_oob_trap", mc), lget(2), op(167), lget(1), mem(55, 3, 4096))
    ]
}

/// Body of an outlined shadow-stack frame prologue `(rb: i32, n: i32) -> i32` (or void when `void-p`) computing `tot = rb + 8*(n+2)`.
pub fn xa_be_wasm_pro_body(ng: Val, void_p: Val, mc: Val) -> Val {
    let lim = (if al_truthy(&(ng)) { xa_be_wasm_shadow_lo_mc(mc) } else { xa_be_wasm_shadow_soft_mc(mc) });
    let err = if (al_truthy(&(ng)) || (xa_be_wasm_fn_info("rt_sb_stack_err", mc)).is_none()) {
        "rt_wasm_stack_trap"
    } else {
        "rt_sb_stack_err"
    };
    let core = xa_be_wasm_asm(None, gget(xa_be_wasm_g_ssp()), lget(1), i32(3), op(116), ltee(4), lget(0), op(106), i32(16), op(106), op(173), op(125), ltee(2), i64(lim), op(83), trap_if(err, mc), lget(2), op(167), lget(0), op(106), ltee(3), lget(4), op(106), ltee(5), gget(xa_be_wasm_g_fp()), mem(55, 3, 8), lget(5), lget(1), op(173), mem(55, 3, 0), xa_be_wasm_pro_zero_slots(3, 1, 4), lget(5), i32(8), op(106), op(173), gset(xa_be_wasm_g_fp()), lget(2), gset(xa_be_wasm_g_ssp()), xa_be_wasm_set_tsb_opt(3, mc));
    vec![
        vec![126, 127, 127, 127],
        (if al_truthy(&(void_p)) { core } else { xa_obj_wasm_local_get(3, core) })
    ]
}

/// Body of an outlined 16-byte shadow-stack frame prologue `() -> ()` (strictly for framed N=0, R=0, tot=16 fns).
pub fn xa_be_wasm_pro0_body(ng: Val, mc: Val) -> Val {
    let lim = (if al_truthy(&(ng)) { xa_be_wasm_shadow_lo_mc(mc) } else { xa_be_wasm_shadow_soft_mc(mc) });
    let err = if (al_truthy(&(ng)) || (xa_be_wasm_fn_info("rt_sb_stack_err", mc)).is_none()) {
        "rt_wasm_stack_trap"
    } else {
        "rt_sb_stack_err"
    };
    vec![
        vec![126, 127],
        xa_be_wasm_asm(None, gget(xa_be_wasm_g_ssp()), i64(16), op(125), ltee(0), i64(lim), op(83), trap_if(err, mc), lget(0), op(167), ltee(1), gget(xa_be_wasm_g_fp()), mem(55, 3, 8), lget(1), i64(0), mem(55, 3, 0), lget(1), i32(8), op(106), op(173), gset(xa_be_wasm_g_fp()), lget(0), gset(xa_be_wasm_g_ssp()))
    ]
}

/// Bodies of outlined memory, shadow-frame, and bump-allocator helper stubs.
pub fn xa_be_wasm_compact_stub_body(nm: Val, mc: Val) -> Val {
    xa_be_wasm_str_case(nm, "__wasm_ld64"(xa_be_wasm_ld64_k_body(0, mc)), "__wasm_ld64_o"(xa_be_wasm_ld_o_body(8, 41, 3, mc)), "__wasm_ld64_m5"(xa_be_wasm_ld64_k_body(-5, mc)), "__wasm_ld64_3"(xa_be_wasm_ld64_k_body(3, mc)), "__wasm_ld64_6"(xa_be_wasm_ld64_k_body(6, mc)), "__wasm_ld64_7"(xa_be_wasm_ld64_k_body(7, mc)), "__wasm_ld64_8"(xa_be_wasm_ld64_k_body(8, mc)), "__wasm_ld64_11"(xa_be_wasm_ld64_k_body(11, mc)), "__wasm_ld64_14"(xa_be_wasm_ld64_k_body(14, mc)), "__wasm_ld64_15"(xa_be_wasm_ld64_k_body(15, mc)), "__wasm_ld64_16"(xa_be_wasm_ld64_k_body(16, mc)), "__wasm_ld64_19"(xa_be_wasm_ld64_k_body(19, mc)), "__wasm_ld64_24"(xa_be_wasm_ld64_k_body(24, mc)), "__wasm_ld64_27"(xa_be_wasm_ld64_k_body(27, mc)), "__wasm_ld8"(xa_be_wasm_ld_k_body(0, 1, 48, 0, mc)), "__wasm_ld8_o"(xa_be_wasm_ld_o_body(1, 48, 0, mc)), "__wasm_st8"(xa_be_wasm_st_k_body(0, 1, 60, 0, mc)), "__wasm_st8_o"(xa_be_wasm_st_o_body(1, 60, 0, mc)), "__wasm_st64"(xa_be_wasm_st64_k_body(0, mc)), "__wasm_st64_o"(xa_be_wasm_st_o_body(8, 55, 3, mc)), "__wasm_st64_8"(xa_be_wasm_st64_k_body(8, mc)), "__wasm_st64_16"(xa_be_wasm_st64_k_body(16, mc)), "__wasm_st64_24"(xa_be_wasm_st64_k_body(24, mc)), "__wasm_st64_32"(xa_be_wasm_st64_k_body(32, mc)), "__wasm_chk1"(xa_be_wasm_chk_body(1, mc)), "__wasm_chk2"(xa_be_wasm_chk_body(2, mc)), "__wasm_chk4"(xa_be_wasm_chk_body(4, mc)), "__wasm_chk8"(xa_be_wasm_chk_body(8, mc)), "__wasm_chk16"(xa_be_wasm_chk_body(16, mc)), "__wasm_chk16_off"(
        vec![
            None,
            xa_be_wasm_asm(None, lget(0), lget(1), op(125), gget(xa_be_wasm_g_lim(16)), op(86), trap_if("rt_wasm_oob_trap", mc), lget(0), op(167))
        ]
    ), "__wasm_pro"(xa_be_wasm_pro_body(None, None, mc)), "__wasm_pro_ng"(xa_be_wasm_pro_body(true, None, mc)), "__wasm_pro_v"(xa_be_wasm_pro_body(None, true, mc)), "__wasm_pro_v_ng"(xa_be_wasm_pro_body(true, true, mc)), "__wasm_pro0"(xa_be_wasm_pro0_body(None, mc)), "__wasm_pro0_ng"(xa_be_wasm_pro0_body(true, mc)), "__wasm_epi"(
        vec![
            vec![126, 127],
            xa_be_wasm_asm(None, gget(xa_be_wasm_g_fp()), ltee(0), op(167), mem(41, 3, 0), gset(xa_be_wasm_g_fp()), lget(0), i64(8), op(124), gset(xa_be_wasm_g_ssp()), xa_be_wasm_sync_tsb_opt(1, mc))
        ]
    ), "__wasm_epi1"(
        vec![
            vec![126, 127],
            xa_be_wasm_asm(None, i32(1), gset(xa_be_wasm_g_mvn()), gget(xa_be_wasm_g_fp()), ltee(0), op(167), mem(41, 3, 0), gset(xa_be_wasm_g_fp()), lget(0), i64(8), op(124), gset(xa_be_wasm_g_ssp()), xa_be_wasm_sync_tsb_opt(1, mc))
        ]
    ), "__wasm_try_alloc"(
        vec![
            vec![126],
            xa_be_wasm_asm(None, gget(xa_be_wasm_g_hp()), lget(0), op(124), ltee(1), gget(xa_be_wasm_g_hp()), op(90), lget(1), gget(xa_be_wasm_g_hl()), op(88), op(113), gget(xa_be_wasm_g_gc_stress()), op(69), op(113), if_(126), gget(xa_be_wasm_g_hp()), lget(1), gset(xa_be_wasm_g_hp()), else_(), i64(0), end())
        ]
    ), "__wasm_alloc_hdr"(
        vec![
            vec![126],
            xa_be_wasm_asm(None, lget(0), call_fn("__wasm_try_alloc", mc), ltee(2), op(80), if_(64), lget(0), call_fn("rt_alloc_slow", mc), lset(2), end(), lget(2), op(167), lget(1), mem(55, 3, 0), lget(2))
        ]
    ), else_(xa_be_wasm_diet_stub_body(nm, mc)))
}

/// Report a fatal runtime error from the static message at data label lbl (n bytes) without touching the shadow stack:
/// write it to stderr (also the last-error buffer of export-c callers), then leave through rt_wasm_host_exit (WASI
/// proc_exit in a standalone WASI module, else the exit tag that export-c wrappers and the entry point catch).
pub fn xa_be_wasm_fatal_stub_body(lbl: Val, n: Val, mc: Val) -> Val {
    let __th_1 = None;
    let __th_2 = xa_obj_wasm_i64_const(2, __th_1);
    let __th_3 = xa_be_wasm_addr64(lbl, 0, __th_2);
    let __th_4 = xa_obj_wasm_i64_const(n, __th_3);
    let __th_5 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_host_write", mc), __th_4);
    let __th_6 = xa_obj_wasm_drop(__th_5);
    let __th_7 = xa_obj_wasm_i64_const(1, __th_6);
    let __th_8 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_host_exit", mc), __th_7);
    xa_obj_wasm_unreachable(__th_8)
}

/// Unwind any saved wasm32 fresh-arena snapshots below $ssp (TC[70088]), then unwind with-arena depth to tgt.
/// Omitted when closed-world analysis proves the module never enters an arena.
pub fn xa_be_wasm_unwind_arena_to(tgt: Val, mc: Val, acc: Val) -> Val {
    let caps = mc.get("caps");
    if ((!caps.is_none()) && caps.get("uses-arena").is_none()) {
        acc
    } else {
        let uw = xa_be_wasm_fn_info("rt_w2p_wasm_arena_unwind", mc);
        let a0 = if uw.is_none() {
            acc
        } else {
            xa_be_wasm_asm(acc, i32(xa_be_wasm_tc_arena_save()), mem(41, 3, 0), i64(0), op(82), if_(64), gget(xa_be_wasm_g_ssp()), call(nth(0, uw)), end())
        };
        let __th_1 = a0;
        let __th_2 = xa_obj_wasm_i32_const(xa_be_wasm_tc_arena_depth(), __th_1);
        let __th_3 = xa_obj_wasm_mem(41, 3, 0, __th_2);
        let __th_4 = xa_be_wasm_acc_append(tgt, __th_3);
        let __th_5 = xa_obj_wasm_op(82, __th_4);
        let __th_6 = xa_obj_wasm_if(64, __th_5);
        let __th_7 = xa_be_wasm_acc_append(tgt, __th_6);
        let __th_8 = xa_obj_wasm_i64_const(1, __th_7);
        let __th_9 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_arena_unwind_to_depth", mc), __th_8);
        xa_obj_wasm_end(__th_9)
    }
}

/// Release FFI cleanup buffers down to the list head pushed by the reversed fragment tgt, calling rt_ffi_cleanup_unwind
/// only when it differs from TC[70064] and the module can allocate FFI cleanup buffers.
pub fn xa_be_wasm_unwind_ffi_to(tgt: Val, mc: Val, acc: Val) -> Val {
    let caps = mc.get("caps");
    if ((!caps.is_none()) && caps.get("uses-ffi-cleanup").is_none()) {
        acc
    } else {
        let __th_1 = acc;
        let __th_2 = xa_obj_wasm_i32_const(xa_be_wasm_tc_ffi_top(), __th_1);
        let __th_3 = xa_obj_wasm_mem(41, 3, 0, __th_2);
        let __th_4 = xa_be_wasm_acc_append(tgt, __th_3);
        let __th_5 = xa_obj_wasm_op(82, __th_4);
        let __th_6 = xa_obj_wasm_if(64, __th_5);
        let __th_7 = xa_be_wasm_acc_append(tgt, __th_6);
        let __th_8 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_cleanup_unwind", mc), __th_7);
        xa_obj_wasm_end(__th_8)
    }
}

/// Store the i64 pushed by the reversed fragment tgt as the c-str scratch arena top (TC[70080]); no-op in MCU mode.
pub fn xa_be_wasm_set_cstr_top(tgt: Val, mc: Val, acc: Val) -> Val {
    if al_truthy(&(mc.get("mcu-nogc"))) {
        acc
    } else {
        let __th_1 = acc;
        let __th_2 = xa_obj_wasm_i32_const(xa_be_wasm_tc_cstr_top(), __th_1);
        let __th_3 = xa_be_wasm_acc_append(tgt, __th_2);
        xa_obj_wasm_mem(55, 3, 0, __th_3)
    }
}

/// Body of rt_wasm_restore_state(ssp fp ad fc cs ir): reinstate the activation state an export-c wrapper or the entry
/// point saved on entry, releasing the arenas and FFI buffers the activation left behind.
pub fn xa_be_wasm_restore_state_body(mc: Val) -> Val {
    xa_be_wasm_asm(None, lget(0), gset(xa_be_wasm_g_ssp()), lget(1), gset(xa_be_wasm_g_fp()), xa_be_wasm_sync_tsb_from_fp(6), xa_be_wasm_unwind_arena_to(xa_obj_wasm_local_get(2, None), mc), xa_be_wasm_unwind_ffi_to(xa_obj_wasm_local_get(3, None), mc), xa_be_wasm_set_cstr_top(xa_obj_wasm_local_get(4, None), mc), lget(5), gset(xa_be_wasm_g_imp_rec()))
}

/// Load the innermost host import record into local 0 and restore $ssp, $fp, $g_tsb, arena depth, FFI cleanup head, and c-str top.
pub fn xa_be_wasm_restore_imp_rec(mc: Val, acc: Val) -> Val {
    let rec = xa_obj_wasm_local_get(0, None);
    xa_be_wasm_asm(acc, gget(xa_be_wasm_g_imp_rec()), op(167), lset(0), lget(0), op(173), gset(xa_be_wasm_g_ssp()), lget(0), mem(41, 3, 8), gset(xa_be_wasm_g_fp()), xa_be_wasm_sync_tsb_from_fp(1), xa_be_wasm_unwind_arena_to(xa_obj_wasm_mem(41, 3, 16, rec), mc), xa_be_wasm_unwind_ffi_to(xa_obj_wasm_mem(41, 3, 24, rec), mc), xa_be_wasm_set_cstr_top(xa_obj_wasm_mem(41, 3, 32, rec), mc))
}

/// Body of rt_wasm_host_return: pop the host import record at $imp_rec once the import returned, restoring the caller's
/// $ssp, $fp and in-wasm flag and unwinding arena or FFI state a nested export left behind if the host caught its trap
/// (the import result stays on the caller's operand stack). $fp is back on the caller's live frame before the unwind
/// routines run (a collection they trigger walks that chain), and the record stays reserved until its fields are read.
pub fn xa_be_wasm_host_return_body(mc: Val) -> Val {
    xa_be_wasm_asm(None, call_fn("rt_wasm_sync_memlim", mc), xa_be_wasm_restore_imp_rec(mc), lget(0), mem(41, 3, 40), op(167), gset(xa_be_wasm_g_act()), lget(0), mem(41, 3, 0), gset(xa_be_wasm_g_imp_rec()), lget(0), op(173), i64(xa_be_wasm_host_rec_size()), op(124), gset(xa_be_wasm_g_ssp()))
}

/// Poison any busy R1 library handles (TC+73704 != 0) when the module links rt_ffi_handle_poison_busy.
pub fn xa_be_wasm_poison_busy_handles(mc: Val, acc: Val) -> Val {
    let info = xa_be_wasm_fn_info("rt_ffi_handle_poison_busy", mc);
    if info.is_none() {
        acc
    } else {
        let __th_1 = acc;
        let __th_2 = xa_obj_wasm_i32_const(al_wrap((xa_be_wasm_tc_base() + 73704)), __th_1);
        let __th_3 = xa_obj_wasm_mem(41, 3, 0, __th_2);
        let __th_4 = xa_obj_wasm_i64_const(0, __th_3);
        let __th_5 = xa_obj_wasm_op(82, __th_4);
        let __th_6 = xa_obj_wasm_if(64, __th_5);
        let __th_7 = xa_obj_wasm_call(nth(0, info), __th_6);
        xa_obj_wasm_end(__th_7)
    }
}

/// Body of rt_wasm_reset_state, run when a host entry finds the in-wasm flag still set (an uncatchable trap killed the
/// previous activation): with no suspended host import return to the idle baseline, else roll back to the innermost
/// import record, whose caller may still be live. Poisons any busy R1 handles and clears the flag.
pub fn xa_be_wasm_reset_state_body(mc: Val) -> Val {
    let zero = xa_obj_wasm_i64_const(0, None);
    xa_be_wasm_asm(None, gget(xa_be_wasm_g_imp_rec()), op(80), if_(64), i64(xa_be_wasm_shadow_hi(mc)), gset(xa_be_wasm_g_ssp()), i64(0), gset(xa_be_wasm_g_fp()), i32(0), gset(xa_be_wasm_g_tsb()), xa_be_wasm_unwind_arena_to(zero, mc), xa_be_wasm_unwind_ffi_to(zero, mc), xa_be_wasm_set_cstr_top(zero, mc), else_(), xa_be_wasm_restore_imp_rec(mc), end(), xa_be_wasm_poison_busy_handles(mc), i32(0), gset(xa_be_wasm_g_act()))
}

/// Root a variadic tail handoff before calling code that can allocate or enter another closure.
pub fn xa_be_wasm_thunk_var(info: Val, rvt: Val, mc: Val, acc: Val) -> Val {
    let fx = xa_be_wasm_gen_fx(3, 1024);
    xa_be_wasm_asm(acc, lget(1), xa_be_wasm_addr32("rt_wasm_tail_argv", 0), op(70), if_((if rvt.is_none() { 64 } else { rvt })), xa_be_wasm_pro(fx, mc), lget(fx.get("tsb")), lget(1), lget(2), i32(3), op(116), mcopy(), lget(2), op(173), lget(fx.get("tsb")), op(173), call(nth(0, info)), xa_be_wasm_epi(fx, mc), else_(), lget(2), op(173), lget(1), op(173), call(nth(0, info)), end())
}

/// Build the closure-entry thunk (env i64, argv i32, argc i32) -> i64 for callable `nm`.
pub fn xa_be_wasm_thunk_body(nm: Val, mc: Val) -> Val {
    let info = xa_be_wasm_fn_info(nm, mc);
    let ptys = nth(1, info);
    let n = xa_list_len(ptys);
    let rvt = xa_be_wasm_info_rvt(info);
    if al_truthy(&(xa_be_wasm_variadic_p(nm, mc))) {
        let a = xa_be_wasm_asm(None, lget(0), gset(xa_be_wasm_g_clo()), xa_be_wasm_thunk_var(info, rvt, mc));
        xa_be_wasm_thunk_ret(rvt, a)
    } else {
        let a0 = xa_be_wasm_asm(None, lget(2), i32(n), op(71), if_(64), lget(0), lget(2), op(173), call_fn("rt_err_arity_clo", mc), unreach(), end(), lget(0), gset(xa_be_wasm_g_clo()));
        let a1 = xa_be_wasm_thunk_args(ptys, 0, a0);
        if ((!(al_truthy(&(nth(4, info))))) && (!rvt.is_none()) && (rvt == 126)) {
            xa_be_wasm_rcall(nth(0, info), mc, a1)
        } else {
            xa_be_wasm_thunk_ret(rvt, xa_be_wasm_call_legacy(info, xa_obj_wasm_call(nth(0, info), a1)))
        }
    }
}

/// Load thunk arguments argv[i] converted to the callee's parameter valtypes.
pub fn xa_be_wasm_thunk_args(ptys: Val, i: Val, acc: Val) -> Val {
    if ptys.is_none() {
        acc
    } else {
        xa_be_wasm_thunk_args(tail(ptys), al_wrap((i + 1)), xa_be_wasm_conv(
            126,
            xa_be_wasm_vt(head(ptys)),
            xa_obj_wasm_mem(41, 3, al_wrap((8 * i)), xa_obj_wasm_local_get(1, acc))
        ))
    }
}

/// Convert a thunk callee's primary result to the uniform i64 result.
pub fn xa_be_wasm_thunk_ret(rvt: Val, acc: Val) -> Val {
    if rvt.is_none() {
        let __th_1 = acc;
        let __th_2 = xa_obj_wasm_i32_const(1, __th_1);
        let __th_3 = xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), __th_2);
        xa_obj_wasm_i64_const(7, __th_3)
    } else {
        xa_be_wasm_conv(rvt, 126, acc)
    }
}

/// The exchange starts at 4 MiB and grows from the linear-memory tail shared with mmap. The configured
/// instance limit (default 256 MiB, up to 4 GiB) includes runtime/heap, static data, and headers.
/// Hosts must refresh views after growth and normalize exported i32 pointers with `>>> 0`.
/// Allocate contiguous, non-moving FFI blocks and return 0 if no range can satisfy a request.
pub fn xa_be_wasm_rt_ffi_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_wasm_ffi_take",
            vec![
                vec![sym("h"), sym("i64")],
                vec![sym("sz"), sym("i64")],
                vec![sym("avail"), sym("i64")],
                vec![sym("link"), sym("i64")],
                vec![sym("next"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>"), sym("avail"), sym("sz")],
                vec![
                    sym("let"),
                    vec![vec![sym("rem"), sym("i64"), vec![sym("+"), sym("h"), sym("sz")]]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rem")], 0, sym("next")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("rem")],
                        8,
                        vec![sym("-"), sym("avail"), sym("sz")]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("link")], 0, sym("rem")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("link")], 0, sym("next")]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 8, vec![sym("or"), sym("sz"), 1]],
            vec![sym("ret"), vec![sym("+"), sym("h"), 16]]
        ],
        vec![
            sym("routine"),
            "rt_wasm_ffi_grow",
            vec![vec![sym("sz"), sym("i64")], vec![sym("last"), sym("i64")], vec![sym("last-link"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("head"), sym("i64"), vec![sym("sym-addr"), "rt_wasm_ffi_free_head"]],
                    vec![sym("extent-cell"), sym("i64"), vec![sym("sym-addr"), "rt_wasm_ffi_extent"]],
                    vec![
                        sym("extent"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("extent-cell")], 0]
                    ],
                    vec![sym("end"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("extent")], 8]],
                    vec![sym("mm"), sym("i64"), vec![sym("sym-addr"), "rt_wasm_mm_brk"]],
                    vec![sym("brk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mm")], 0]],
                    vec![sym("h"), sym("i64"), vec![sym("+"), sym("brk"), 16]],
                    vec![sym("link"), sym("i64"), sym("last")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("brk"), sym("end")],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("h"), sym("brk")],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("last"), sym("head")],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("+"), sym("last"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("last")], 8]],
                                    sym("brk")
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("h"), sym("last")],
                                    vec![sym("set!"), sym("link"), sym("last-link")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("need"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("h"), sym("sz"), 65535], -65536]],
                        vec![sym("top"), sym("i64"), vec![sym("shl"), vec![sym("call"), "rt_wasm_memory_size"], 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("need"), sym("top")],
                        vec![
                            sym("if"),
                            vec![
                                sym("<"),
                                vec![
                                    sym("call"),
                                    "rt_wasm_memory_grow",
                                    vec![sym("shr"), vec![sym("-"), sym("need"), sym("top")], 16]
                                ],
                                0
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("brk"), sym("end")],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("brk")], 0, sym("extent")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("extent-cell")], 0, sym("brk")],
                            vec![sym("set!"), sym("extent"), sym("brk")]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("extent")], 8, sym("need")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mm")], 0, sym("need")],
                    vec![
                        sym("ret"),
                        vec![
                            sym("call"),
                            "rt_wasm_ffi_take",
                            sym("h"),
                            sym("sz"),
                            vec![sym("-"), sym("need"), sym("h")],
                            sym("link"),
                            0
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_ffi_alloc",
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<="), sym("n"), 0], vec![sym("set!"), sym("n"), 16]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sz"), sym("i64"), vec![sym("+"), vec![sym("and"), vec![sym("+"), sym("n"), 15], -16], 16]],
                    vec![sym("prev"), sym("i64"), vec![sym("sym-addr"), "rt_wasm_ffi_free_head"]],
                    vec![sym("prev-link"), sym("i64"), sym("prev")],
                    vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 0]]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("csz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]],
                            vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("csz"), sym("sz")],
                            vec![
                                sym("ret"),
                                vec![sym("call"), "rt_wasm_ffi_take", sym("cur"), sym("sz"), sym("csz"), sym("prev"), sym("nxt")]
                            ]
                        ],
                        vec![sym("set!"), sym("prev-link"), sym("prev")],
                        vec![sym("set!"), sym("prev"), sym("cur")],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                vec![sym("ret"), vec![sym("call"), "rt_wasm_ffi_grow", sym("sz"), sym("prev"), sym("prev-link")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_ffi_free",
            vec![vec![sym("p"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("base"), sym("i64"), vec![sym("sym-addr"), "rt_wasm_ffi_base"]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("p"), vec![sym("+"), sym("base"), 32]],
                        vec![sym("!="), vec![sym("and"), sym("p"), 15], 0]
                    ],
                    vec![sym("ret")]
                ],
                vec![sym("if"), vec![sym("<="), sym("n"), 0], vec![sym("set!"), sym("n"), 16]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("h"), sym("i64"), vec![sym("-"), sym("p"), 16]],
                        vec![sym("sz"), sym("i64"), vec![sym("+"), vec![sym("and"), vec![sym("+"), sym("n"), 15], -16], 16]],
                        vec![sym("end"), sym("i64"), vec![sym("+"), sym("h"), sym("sz")]],
                        vec![
                            sym("extent"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_wasm_ffi_extent"]], 0]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("extent"), 0],
                            vec![sym("u<"), sym("h"), vec![sym("+"), sym("extent"), 16]]
                        ],
                        vec![
                            sym("set!"),
                            sym("extent"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("extent")], 0]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("extent"), 0], vec![sym("ret")]],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("end"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("extent")], 8]],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 8],
                            vec![sym("or"), sym("sz"), 1]
                        ],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("r"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_wasm_fl_put",
                                    vec![sym("sym-addr"), "rt_wasm_ffi_free_head"],
                                    sym("h"),
                                    sym("end"),
                                    0
                                ]
                            ]
                        ],
                        vec![sym("ret")]
                    ]
                ]
            ]
        ]
    ]
}

/// A minimal framed function context for generated code with np params and n GC slots.
pub fn xa_be_wasm_gen_fx(np: Val, n: Val) -> Val {
    let __th_1 = HashMap::new();
    let __th_2 = xa_be_wasm_mput("name", "__wasm_gen", __th_1);
    let __th_3 = xa_be_wasm_mput("loc", HashMap::new(), __th_2);
    let __th_4 = xa_be_wasm_mput("lvt", HashMap::new(), __th_3);
    let __th_5 = xa_be_wasm_mput("ta", np, __th_4);
    let __th_6 = xa_be_wasm_mput("tb", al_wrap((np + 1)), __th_5);
    let __th_7 = xa_be_wasm_mput("tc", al_wrap((np + 2)), __th_6);
    let __th_8 = xa_be_wasm_mput("tf", al_wrap((np + 3)), __th_7);
    let __th_9 = xa_be_wasm_mput("tf2", al_wrap((np + 4)), __th_8);
    let __th_10 = xa_be_wasm_mput("tg", al_wrap((np + 5)), __th_9);
    let __th_11 = xa_be_wasm_mput("tg2", al_wrap((np + 6)), __th_10);
    let __th_12 = xa_be_wasm_mput("ti", al_wrap((np + 7)), __th_11);
    let __th_13 = xa_be_wasm_mput("ti2", al_wrap((np + 8)), __th_12);
    let __th_14 = xa_be_wasm_mput("tpc", al_wrap((np + 9)), __th_13);
    let __th_15 = xa_be_wasm_mput("tsb", al_wrap((np + 10)), __th_14);
    let __th_16 = xa_be_wasm_mput("tlow", al_wrap((np + 11)), __th_15);
    let __th_17 = xa_be_wasm_mput("tprev", al_wrap((np + 12)), __th_16);
    let __th_18 = xa_be_wasm_mput("slots", HashMap::new(), __th_17);
    let __th_19 = xa_be_wasm_mput("K", n, __th_18);
    let __th_20 = xa_be_wasm_mput("S", 0, __th_19);
    let __th_21 = xa_be_wasm_mput("N", n, __th_20);
    let __th_22 = xa_be_wasm_mput("R", 0, __th_21);
    let __th_23 = xa_be_wasm_mput("framed", true, __th_22);
    xa_be_wasm_mput("res", None, __th_23)
}

/// Local valtypes of a generated function context (the 13 standard temps).
pub fn xa_be_wasm_gen_locals() -> Val {
    vec![126, 126, 126, 124, 124, 125, 125, 127, 127, 127, 127, 127, 126]
}

/// Push frame slot k's value.
pub fn xa_be_wasm_slot_get(k: Val, fx: Val, acc: Val) -> Val {
    xa_obj_wasm_mem(41, 3, al_wrap((8 * k)), xa_obj_wasm_local_get(fx.get("tsb"), acc))
}

/// Store the i64 produced by `push-rev` (a reversed fragment) into frame slot k.
pub fn xa_be_wasm_slot_put(k: Val, push_rev: Val, fx: Val, acc: Val) -> Val {
    xa_obj_wasm_mem(
        55,
        3,
        al_wrap((8 * k)),
        xa_be_wasm_acc_append(push_rev, xa_obj_wasm_local_get(fx.get("tsb"), acc))
    )
}

/// Pre-intern every symbol, BigInt and string a quoted literal mentions (so startup init sees final tables).
pub fn xa_be_wasm_q_intern(qv: Val, mc: Val) -> Val {
    if qv.is_none() {
        mc
    } else if symbolp(qv) {
        if (string_downcase(qv.to_string()) == "t") {
            mc
        } else {
            map_put(mc, "cmod", tail(xa_cmod_intern_sym(string_downcase(qv.to_string()), mc.get("cmod"))))
        }
    } else if (numberp(qv) && (!f64p(qv)) && (!al_truthy(&(xa_be_a64_fixnum_fits(qv))))) {
        map_put(mc, "cmod", tail(xa_cmod_intern_big(number_to_string(qv), mc.get("cmod"))))
    } else if pairp(qv) {
        xa_be_wasm_q_intern_list(qv, mc)
    } else {
        mc
    }
}

/// Pre-intern each element of a quoted list spine (and its dotted tail).
pub fn xa_be_wasm_q_intern_list(xs: Val, mc: Val) -> Val {
    if xs.is_none() {
        mc
    } else if pairp(xs) {
        xa_be_wasm_q_intern_list(tail(xs), xa_be_wasm_q_intern(head(xs), mc))
    } else {
        xa_be_wasm_q_intern(xs, mc)
    }
}

/// Pre-intern all quotes of the cmod.
pub fn xa_be_wasm_q_intern_all(quos: Val, mc: Val) -> Val {
    if quos.is_none() {
        mc
    } else {
        xa_be_wasm_q_intern_all(tail(quos), xa_be_wasm_q_intern(tail(head(quos)), mc))
    }
}

/// Schedule reversed list elements without consuming one shadow slot per spine node.
pub fn xa_be_wasm_q_pairs(elems: Val, d: Val, tasks: Val) -> Val {
    if elems.is_none() {
        tasks
    } else {
        xa_be_wasm_q_pairs(tail(elems), d, cons(vec![sym("visit"), al_wrap((d + 1)), head(elems)], cons(vec![sym("pair"), d, None], tasks)))
    }
}

/// Schedule vector elements into consecutive, GC-visible shadow slots.
pub fn xa_be_wasm_q_vector(rev: Val, k: Val, tasks: Val) -> Val {
    if rev.is_none() {
        tasks
    } else {
        xa_be_wasm_q_vector(tail(rev), al_wrap((k - 1)), cons(vec![sym("visit"), k, head(rev)], tasks))
    }
}

/// Emit an atomic quote value; compound values are handled by the worklist.
pub fn xa_be_wasm_q_atom(qv: Val, mc: Val) -> Val {
    if qv.is_none() {
        cons(xa_obj_wasm_i64_const(7, None), mc)
    } else if stringp(qv) {
        xa_be_wasm_str_const(qv, mc, None)
    } else if symbolp(qv) {
        xa_be_wasm_sym_const(qv.to_string(), mc, None)
    } else if f64p(qv) {
        xa_be_wasm_static_f64_box(xa_be_a64_f64_to_bits(qv), mc, None)
    } else if numberp(qv) {
        xa_be_wasm_int_val(qv, mc, None)
    } else {
        panic!("{}", concat("unsupported on wasm32: quoted literal ", format_sexp(qv)));
    }
}

/// Construct quote objects in postorder, leaving every intermediate rooted across calls.
pub fn xa_be_wasm_q_work(tasks: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if tasks.is_none() {
        cons(acc, mc)
    } else {
        let op = nth(0, head(tasks));
        let d = nth(1, head(tasks));
        let rest = tail(tasks);
        let qv = nth(2, head(tasks));
        if al_eq(op, sym("pair")) {
            let call = {
                let __th_1 = None;
                let __th_2 = xa_be_wasm_slot_get(al_wrap((d + 1)), fx, __th_1);
                let __th_3 = xa_be_wasm_slot_get(d, fx, __th_2);
                xa_obj_wasm_call(xa_be_wasm_fidx("rt_b_cons", mc), __th_3)
            };
            xa_be_wasm_q_work(rest, fx, mc, xa_be_wasm_slot_put(d, call, fx, acc))
        } else if al_eq(op, sym("map")) {
            let call = xa_obj_wasm_call(
                xa_be_wasm_fidx("rt_b_map_from_pairs", mc),
                xa_be_wasm_slot_get(al_wrap((d + 1)), fx, None)
            );
            xa_be_wasm_q_work(rest, fx, mc, xa_be_wasm_slot_put(d, call, fx, acc))
        } else if al_eq(op, sym("vec")) {
            let call = {
                let __th_1 = None;
                let __th_2 = xa_obj_wasm_i64_const(qv, __th_1);
                let __th_3 = xa_obj_wasm_local_get(fx.get("tsb"), __th_2);
                let __th_4 = xa_obj_wasm_i32_const(al_wrap((8 * al_wrap((d + 1)))), __th_3);
                let __th_5 = xa_obj_wasm_op(106, __th_4);
                let __th_6 = xa_obj_wasm_op(173, __th_5);
                xa_obj_wasm_call(xa_be_wasm_fidx("rt_b_vec", mc), __th_6)
            };
            xa_be_wasm_q_work(rest, fx, mc, xa_be_wasm_slot_put(d, call, fx, acc))
        } else if al_eq(op, sym("vset")) {
            let a1 = {
                let __th_1 = acc;
                let __th_2 = xa_be_wasm_slot_get(d, fx, __th_1);
                let __th_3 = xa_obj_wasm_i64_const(al_wrap((11 + al_wrap((8 * qv)))), __th_2);
                let __th_4 = xa_obj_wasm_op(124, __th_3);
                let __th_5 = xa_be_wasm_slot_get(al_wrap((d + 1)), fx, __th_4);
                xa_obj_wasm_call(xa_be_wasm_fidx("rt_rem_slot", mc), __th_5)
            };
            xa_be_wasm_q_work(rest, fx, mc, a1)
        } else if (d >= fx.get("N")) {
            panic!("{}", "unsupported on wasm32: quoted literal exceeds startup shadow slots");
        } else if (pairp(qv) && al_eq(head(qv), sym("__xa_vec_lit"))) {
            if (!al_truthy(&(xa_air_proper_list_p(tail(qv))))) {
                panic!("{}", "Malformed vector literal: improper argument list");
            } else {
                let n = xa_list_len(tail(qv));
                if (n >= 32) {
                    if (al_wrap((d + 1)) >= fx.get("N")) {
                        panic!("{}", "unsupported on wasm32: quoted vector exceeds startup shadow slots");
                    } else {
                        let alloc = {
                            let __th_1 = None;
                            let __th_2 = xa_obj_wasm_i64_const(n, __th_1);
                            xa_obj_wasm_call(xa_be_wasm_fidx("rt_w2p_alloc_vec_nil", mc), __th_2)
                        };
                        let a1 = xa_be_wasm_slot_put(d, alloc, fx, acc);
                        xa_be_wasm_q_work(xa_be_wasm_q_vec_fill(reverse(tail(qv)), d, al_wrap((n - 1)), rest), fx, mc, a1)
                    }
                } else if (al_wrap((d + n)) >= fx.get("N")) {
                    panic!("{}", "unsupported on wasm32: quoted vector exceeds startup shadow slots");
                } else {
                    xa_be_wasm_q_work(xa_be_wasm_q_vector(reverse(tail(qv)), al_wrap((d + n)), cons(vec![sym("vec"), d, n], rest)), fx, mc, acc)
                }
            }
        } else if (pairp(qv) && al_eq(head(qv), sym("__xa_map_lit"))) {
            xa_be_wasm_q_work(cons(vec![sym("visit"), al_wrap((d + 1)), tail(qv)], cons(vec![sym("map"), d, None], rest)), fx, mc, acc)
        } else if pairp(qv) {
            let sp = xa_qpair_split(qv, None);
            xa_be_wasm_q_work(cons(vec![sym("visit"), d, tail(sp)], xa_be_wasm_q_pairs(reverse(head(sp)), d, rest)), fx, mc, acc)
        } else {
            let r = xa_be_wasm_q_atom(qv, mc);
            xa_be_wasm_q_work(rest, fx, tail(r), xa_be_wasm_slot_put(d, head(r), fx, acc))
        }
    }
}

/// Build a quoted value into one slot, using higher slots as rooted scratch.
pub fn xa_be_wasm_qbuild(qv: Val, d: Val, fx: Val, mc: Val, acc: Val) -> Val {
    xa_be_wasm_q_work(vec![vec![sym("visit"), d, qv]], fx, mc, acc)
}

/// Emit construction of every quoted aggregate into its xq_N slot.
pub fn xa_be_wasm_init_quotes(quos: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if quos.is_none() {
        cons(acc, mc)
    } else {
        let ent = head(quos);
        let r = xa_be_wasm_qbuild(tail(ent), 0, fx, mc, acc);
        let lbl = xa_obj_sym("xq_", head(ent), tail(r).get("cmod"));
        let a1 = {
            let __th_1 = head(r);
            let __th_2 = xa_be_wasm_addr32(lbl, 0, __th_1);
            let __th_3 = xa_be_wasm_slot_get(0, fx, __th_2);
            xa_obj_wasm_mem(55, 3, 0, __th_3)
        };
        xa_be_wasm_init_quotes(tail(quos), fx, tail(r), a1)
    }
}

/// Generate the one-time runtime initializer (TC, shadow stack, heap via rt_init_main_tc with the --gc-size nursery
/// recorded in mc, program init).
pub fn xa_be_wasm_gen_rt_init(mc: Val) -> Val {
    let tc = xa_be_wasm_tc_base();
    let a = xa_be_wasm_asm(None, gget(xa_be_wasm_g_inited()), i32(2), op(78), if_(64), ret(), end(), gget(xa_be_wasm_g_inited()), if_(64), xa_be_wasm_exit_throw(mc), end(), i32(1), gset(xa_be_wasm_g_inited()), i64(1152921504606846980), gset(xa_be_wasm_g_leaf_err()), xa_be_wasm_init_try(mc), i32(tc), i64(tc), mem(55, 3, 0), i32((tc + 504)), i64((if al_truthy(&(mc.get("mcu-nogc"))) { 12288 } else { 266240 })), mem(55, 3, 0), xa_be_wasm_init_sync_memlim(mc), xa_be_wasm_addr32("rt_wasm_mm_brk", 0), xa_be_wasm_addr64("rt_wasm_mmap_base", 0), mem(55, 3, 0), xa_be_wasm_init_ffi_arena(mc), i64(xa_be_wasm_shadow_hi(mc)), gset(xa_be_wasm_g_ssp()), i64(0), gset(xa_be_wasm_g_fp()), i64(0), i64(0), i64(xa_be_wasm_mg(mc, "nursery")), call_fn("rt_init_main_tc", mc), xa_be_wasm_init_call_prog(mc), xa_be_wasm_init_gc_stress(mc), i32(2), gset(xa_be_wasm_g_inited()), i64(0), gset(xa_be_wasm_g_leaf_err()), xa_be_wasm_init_catch(mc));
    vec!["__wasm_rt_init", None, None, None, a]
}

/// Pre-initialize old-gen during startup only when `alien_wasm_gc_stress(1)` is armed before init.
// local
fn xa_be_wasm_init_gc_stress(mc: Val, acc: Val) -> Val {
    if (al_truthy(&(mc.get("caps").get("uses-heap"))) &&
        (!((xa_be_wasm_fn_info("rt_gc_run", mc)).is_none()))) {
        xa_be_wasm_asm(acc, gget(xa_be_wasm_g_gc_stress()), if_(64), call_fn("rt_gc_run", mc), end())
    } else {
        acc
    }
}

/// Emit `call xa_init_program` only when the program actually has startup symbols, BigInts, quotes, or top-level forms.
pub fn xa_be_wasm_init_call_prog(mc: Val, acc: Val) -> Val {
    if al_truthy(&(mc.get("has-init"))) {
        xa_obj_wasm_call(xa_be_wasm_fidx("xa_init_program", mc), acc)
    } else {
        acc
    }
}

/// Open the try of the runtime initializer (nothing under --wasm-no-eh, where a failed init traps with $inited at 1).
pub fn xa_be_wasm_init_try(mc: Val, acc: Val) -> Val {
    if al_truthy(&(xa_be_wasm_o(mc, "no-eh"))) {
        acc
    } else {
        xa_obj_wasm_try(64, acc)
    }
}

/// Close the initializer try: a host exception marks initialization failed (-1) and propagates.
pub fn xa_be_wasm_init_catch(mc: Val, acc: Val) -> Val {
    if al_truthy(&(xa_be_wasm_o(mc, "no-eh"))) {
        acc
    } else {
        xa_be_wasm_asm(acc, catch_all(), i32(-1), gset(xa_be_wasm_g_inited()), rethrow(0), end())
    }
}

/// Enter wasm from the host: refresh the linear-memory bounds-check globals after any host memory.grow(); when the
/// in-wasm flag is still set, an uncatchable trap killed the previous activation, so rt_wasm_reset_state recovers its
/// shadow stack, arenas and FFI buffers first; then mark wasm code as running.
pub fn xa_be_wasm_enter(mc: Val, acc: Val) -> Val {
    xa_be_wasm_asm(acc, call_fn("rt_wasm_sync_memlim", mc), gget(xa_be_wasm_g_act()), if_(64), call_fn("rt_wasm_reset_state", mc), end(), i32(1), gset(xa_be_wasm_g_act()))
}

/// Leave wasm for the host: clear the in-wasm flag.
pub fn xa_be_wasm_leave(acc: Val) -> Val {
    xa_obj_wasm_global_set(xa_be_wasm_g_act(), xa_obj_wasm_i32_const(0, acc))
}

/// Restore the state xa-be-wasm-save-state stored at sv (stack-neutral, so a pending result stays on the stack).
pub fn xa_be_wasm_restore_state(sv: Val, mc: Val, acc: Val) -> Val {
    xa_be_wasm_asm(acc, lget(sv), lget(al_wrap((sv + 1))), lget(al_wrap((sv + 2))), lget(al_wrap((sv + 3))), lget(al_wrap((sv + 4))), lget(al_wrap((sv + 5))), call_fn("rt_wasm_restore_state", mc))
}

/// Wasm valtypes of the six saved-state locals of an export-c wrapper or the entry point.
pub fn xa_be_wasm_state_locals() -> Val {
    vec![126, 126, 126, 126, 126, 126]
}

/// Generate the standalone entry: init + entry function, exit code from a fixnum result, exit-tag catch. Like an
/// export-c wrapper it follows the activation protocol, so exports called later start from clean state even after
/// the program exited through the exit tag, a host exception (catch_all) or an uncatchable trap.
pub fn xa_be_wasm_gen_main(entry: Val, mc: Val) -> Val {
    let scr = xa_be_wasm_scratch(mc);
    let wasi = mc.get("wasi");
    let sv = (if al_truthy(&(wasi)) { 2 } else { 1 });
    let einfo = (if entry.is_none() { None } else { xa_be_wasm_fn_info(entry, mc) });
    let _ = if (pairp(einfo) && pairp(nth(1, einfo))) {
        panic!("{}", concat("unsupported on wasm32: entry function requires arguments: ", entry))
    } else {
        true
    };
    let call_entry = (if einfo.is_none() { xa_obj_wasm_i64_const(7, None) } else { (if xa_be_wasm_info_rvt(einfo).is_none() { xa_obj_wasm_i64_const(7, xa_obj_wasm_call(nth(0, einfo), None)) } else { xa_be_wasm_conv(
        xa_be_wasm_info_rvt(einfo),
        126,
        xa_be_wasm_call_legacy(einfo, xa_obj_wasm_call(nth(0, einfo), None))
    ) }) });
    let body = xa_be_wasm_asm(None, call_fn("__wasm_rt_init", mc), xa_be_wasm_acc_append(call_entry), ltee(0), i64(7), op(131), op(80), if_(127), lget(0), i64(3), op(135), op(167), else_(), i32(0), end());
    let dflt = xa_be_wasm_asm(None, i32((scr + 8)), mem(40, 2, 0));
    let a0 = xa_be_wasm_helper_guard(sv, 127, body, dflt, mc);
    if al_truthy(&(wasi)) {
        vec![
            "_start",
            None,
            None,
            xa_append_fast(vec![126, 127], xa_be_wasm_state_locals()),
            xa_be_wasm_asm(a0, ltee(1), if_(64), lget(1), call_fn("wasi_proc_exit", mc), end())
        ]
    } else {
        vec!["main", None, vec![127], cons(126, xa_be_wasm_state_locals()), a0]
    }
}

/// Runtime routine converting an FFI parameter of type ty (wasm valtype already on stack) into a val; a bool keeps only
/// its C ABI low byte (as the native movzbq / ldrb loads do), so dirty upper bits never read as true.
pub fn xa_be_wasm_ffi_in(ty: Val, mc: Val, acc: Val) -> Val {
    let s = ty.to_string();
    xa_be_wasm_str_case(s, "i64"("int")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_i64_to_val", mc), acc)), "u64"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_u64_to_val", mc), acc)), "i32"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_i64_to_val", mc), cons(172, acc))), "u32"("c-ptr")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_u64_to_val", mc), cons(173, acc))), "bool"(xa_be_wasm_asm(acc, i32(255), cons(113), cons(173), call_fn("rt_ffi_bool_to_val", mc))), "f64"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_box_f64", mc), acc)), "f32"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_box_f64", mc), cons(187, acc))), "c-str"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_cstr_to_val", mc), cons(173, acc))), else_(panic!("{}", concat("unsupported on wasm32: export-c parameter type ", s))))
}

/// Convert the val on the stack to an FFI result of type ty (wasm valtype), or drop for void.
pub fn xa_be_wasm_ffi_out(ty: Val, mc: Val, acc: Val) -> Val {
    let s = ty.to_string();
    xa_be_wasm_str_case(s, "i64"("int")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_i64", mc), acc)), "u64"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_u64", mc), acc)), "i32"(cons(167, xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_i32", mc), acc))), "u32"("c-ptr")(cons(167, xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_u32", mc), acc))), "bool"(cons(167, xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_bool", mc), acc))), "f64"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_f64", mc), acc)), "f32"(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_f32", mc), acc)), "void"(xa_obj_wasm_drop(acc)), "c-str"(panic!("{}", "unsupported on wasm32: export-c returning c-str (moving-heap pointers never cross wasm exports)")), else_(panic!("{}", concat("unsupported on wasm32: export-c result type ", s))))
}

/// Error sentinel value of an FFI result valtype for export-c error returns.
pub fn xa_be_wasm_ffi_err_val(ty: Val, on_err: Val, acc: Val) -> Val {
    let vt = xa_be_wasm_ffi_vt(ty);
    let s = ty.to_string();
    let v = (if on_err.is_none() { 0 } else { on_err });
    if (s == "void") {
        acc
    } else if (vt == 126) {
        xa_obj_wasm_i64_const(v, acc)
    } else if (vt == 124) {
        xa_obj_wasm_f64_const_bits(0, acc)
    } else if (vt == 125) {
        xa_obj_wasm_f32_const_bits(0, acc)
    } else {
        xa_obj_wasm_i32_const(v, acc)
    }
}

/// Zero/sentinel value of an FFI result valtype for error returns.
pub fn xa_be_wasm_ffi_zero(ty: Val, acc: Val) -> Val {
    xa_be_wasm_ffi_err_val(ty, 0, acc)
}

/// Push frame slots 0..n-1.
pub fn xa_be_wasm_push_slots(i: Val, n: Val, fx: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_be_wasm_push_slots(al_wrap((i + 1)), n, fx, xa_be_wasm_slot_get(i, fx, acc))
    }
}

/// Generate one export-c wrapper: recover from a trapped previous activation, init, marshal params into GC slots, call,
/// marshal the result. Every exit (return, the exit tag of an Alien error, or a host exception through catch_all)
/// restores the entry shadow stack, arena depth, FFI cleanup list and c-str scratch top, so a failed call leaks nothing.
pub fn xa_be_wasm_gen_export(d: Val, mc: Val) -> Val {
    let csym = xa_ffi_exp_c_sym(d);
    let afn = xa_ffi_exp_alien_fn(d);
    let ps = xa_ffi_exp_params(d);
    let ret = xa_ffi_exp_ret(d);
    let np = xa_list_len(ps);
    let pvts = xa_be_wasm_ffi_pvts(ps, None);
    let nwp = xa_list_len(pvts);
    let rvt = (if (ret.to_string() == "void") { None } else { xa_be_wasm_ffi_vt(ret) });
    let info = xa_be_wasm_fn_info(afn, mc);
    let _ = if info.is_none() {
        panic!("{}", concat("xa-be-wasm: export-c target not found: ", afn.to_string()))
    } else {
        true
    };
    if (al_truthy(&(xa_be_wasm_o(mc, "no-eh"))) &&
        al_truthy(&({
            let imps = mc.get("imports");
            let caps = mc.get("caps");
            let nogc = mc.get("nogc");
            if (imps.is_none() || (imps.len() == 0)) {
                if caps.get("uses-heap").is_none() {
                    if caps.get("uses-arena").is_none() {
                        if caps.get("uses-ffi-cleanup").is_none() {
                            if (!nogc.get(afn.to_string()).is_none()) {
                                xa_be_wasm_mcu_marshals_nogc_p(nogc, mc)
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
        })) &&
        al_truthy(&(xa_be_wasm_exp_nogc_int_p(d)))) {
        xa_be_wasm_gen_export_mcu(csym, pvts, rvt, ps, info, ret, mc)
    } else {
        let fx = map_put(xa_be_wasm_gen_fx(nwp, (if (np > 0) { np } else { 1 })), "has-hnd", true);
        let sv = al_wrap((nwp + 13));
        let bt = (if rvt.is_none() { 64 } else { rvt });
        let call = {
            let a = xa_obj_wasm_call(nth(0, info), xa_be_wasm_push_slots(0, np, fx, None));
            if xa_be_wasm_info_rvt(info).is_none() {
                xa_obj_wasm_i64_const(7, a)
            } else {
                xa_be_wasm_conv(xa_be_wasm_info_rvt(info), 126, xa_be_wasm_call_legacy(info, a))
            }
        };
        let body = xa_be_wasm_asm(None, call_fn("__wasm_rt_init", mc), i32((xa_be_wasm_scratch(mc) + 24)), i32(0), mem(54, 2, 0), i32(xa_be_wasm_lasterr(mc)), i32(0), mem(58, 0, 0), i32(2), gset(xa_be_wasm_g_inited()), i64(0), gset(xa_be_wasm_g_leaf_err()), xa_be_wasm_pro(fx, mc), xa_be_wasm_exp_params(ps, 0, fx, mc), xa_be_wasm_acc_append(call), xa_be_wasm_ffi_out(ret, mc));
        let a0 = xa_be_wasm_helper_guard(sv, bt, body, xa_be_wasm_ffi_err_val(ret, xa_ffi_exp_on_error(d), None), mc);
        vec![
            csym,
            pvts,
            (if rvt.is_none() { None } else { vec![rvt] }),
            xa_append_fast(xa_be_wasm_gen_locals(), xa_be_wasm_state_locals()),
            a0
        ]
    }
}

/// Opt-in embedded option k of the module context: the --wasm-* map the CLI stores in target descriptor slot 8
/// ("no-eh", "no-simd", "no-tail-call", "compact", "strip", "min-pages", "max-pages", "import-memory"); nil when unset.
pub fn xa_be_wasm_o(mc: Val, k: Val) -> Val {
    let o = mc.get("wo");
    if o.is_none() {
        None
    } else {
        o.get(k)
    }
}

/// Wrap a host helper body under the activation protocol of export-c wrappers: recover a trapped previous activation,
/// save the state into the six locals from sv, run the reversed fragment body (leaving a bt-typed value) inside try,
/// yield the reversed fragment dflt on the exit tag, and restore the state on every exit. Under --wasm-no-eh the body
/// runs without try: an Alien error traps and the next host entry recovers through the in-wasm flag, but a host
/// exception thrown out of an extern-c import leaves its import record, so the host must call alien_wasm_reset() at
/// top level before reusing the instance (without catch_all that state looks like a legitimate reentrant call).
pub fn xa_be_wasm_helper_guard(sv: Val, bt: Val, body: Val, dflt: Val, mc: Val) -> Val {
    if al_truthy(&(xa_be_wasm_o(mc, "no-eh"))) {
        xa_be_wasm_asm(None, xa_be_wasm_enter(mc), xa_be_wasm_save_state(sv, mc), xa_be_wasm_acc_append(body), xa_be_wasm_restore_state(sv, mc), xa_be_wasm_leave())
    } else {
        xa_be_wasm_asm(None, xa_be_wasm_enter(mc), xa_be_wasm_save_state(sv, mc), try_(bt), xa_be_wasm_acc_append(body), catch(xa_be_wasm_exit_tag()), xa_be_wasm_poison_busy_handles(mc), xa_be_wasm_acc_append(dflt), catch_all(), xa_be_wasm_poison_busy_handles(mc), xa_be_wasm_restore_state(sv, mc), xa_be_wasm_leave(), rethrow(0), end(), xa_be_wasm_restore_state(sv, mc), xa_be_wasm_leave())
    }
}

/// Leave through the exit tag, or trap with `unreachable` under --wasm-no-eh (which emits no exception handling).
pub fn xa_be_wasm_exit_throw(mc: Val, acc: Val) -> Val {
    if al_truthy(&(xa_be_wasm_o(mc, "no-eh"))) {
        xa_obj_wasm_unreachable(acc)
    } else {
        xa_obj_wasm_throw(xa_be_wasm_exit_tag(), acc)
    }
}

/// Generate the host helper exports (allocator, prefixed lifecycle, last error, output capture, exit code, and the
/// alien_wasm_reset recovery call). The helpers that run wasm code follow the export-c activation protocol.
pub fn xa_be_wasm_gen_helpers(mc: Val, lib_pfx: Val) -> Val {
    let scr = xa_be_wasm_scratch(mc);
    let init = xa_be_wasm_fidx("__wasm_rt_init", mc);
    let pfx = (if stringp(lib_pfx) { lib_pfx } else { "" });
    let mcu = mc.get("mcu-nogc");
    vec![
        if al_truthy(&(mcu)) {
            vec!["alien_wasm_alloc", vec![127], vec![127], None, xa_obj_wasm_i32_const(0, None)]
        } else {
            vec![
                "alien_wasm_alloc",
                vec![127],
                vec![127],
                xa_be_wasm_state_locals(),
                xa_be_wasm_helper_guard(1, 127, xa_be_wasm_asm(None, call(init), lget(0), op(173), call_fn("rt_wasm_ffi_alloc", mc), op(167)), xa_obj_wasm_i32_const(0, None), mc)
            ]
        },
        if al_truthy(&(mcu)) {
            vec!["alien_wasm_free", vec![127, 127], None, None, None]
        } else {
            vec![
                "alien_wasm_free",
                vec![127, 127],
                None,
                xa_be_wasm_state_locals(),
                xa_be_wasm_helper_guard(2, 64, xa_be_wasm_asm(None, call(init), lget(0), op(173), lget(1), op(173), call_fn("rt_wasm_ffi_free", mc)), None, mc)
            ]
        },
        vec![
            "alien_wasm_reset",
            None,
            None,
            None,
            xa_be_wasm_asm(None, i64(0), gset(xa_be_wasm_g_imp_rec()), call_fn("rt_wasm_reset_state", mc))
        ],
        vec![concat(pfx, "alien_abi_version"), None, vec![127], None, xa_obj_wasm_i32_const(1, None)],
        vec![concat(pfx, "alien_last_error"), None, vec![127], None, xa_be_wasm_last_error_body(mc)],
        vec![
            "alien_wasm_gc_stress",
            vec![127],
            None,
            None,
            xa_obj_wasm_global_set(xa_be_wasm_g_gc_stress(), xa_obj_wasm_local_get(0, None))
        ],
        vec![
            "alien_wasm_gc_stress_count",
            None,
            vec![126],
            None,
            xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress_count(), None)
        ],
        vec!["alien_out_ptr", None, vec![127], None, xa_obj_wasm_i32_const(xa_be_wasm_outbuf(mc), None)],
        vec![
            "alien_out_len",
            None,
            vec![127],
            None,
            xa_obj_wasm_mem(40, 2, 0, xa_obj_wasm_i32_const(scr, None))
        ],
        vec!["alien_out_reset", None, None, None, xa_be_wasm_asm(None, i32(scr), i32(0), mem(54, 2, 0))],
        vec![
            "alien_exit_code",
            None,
            vec![127],
            None,
            xa_obj_wasm_mem(40, 2, 0, xa_obj_wasm_i32_const((scr + 8), None))
        ],
        if (al_truthy(&(mcu)) && al_truthy(&(xa_be_wasm_o(mc, "no-eh")))) {
            vec![
                concat(pfx, "alien_lib_init"),
                None,
                vec![127],
                None,
                xa_be_wasm_asm(None, xa_be_wasm_enter(mc), call(init), xa_be_wasm_leave(), i32(0))
            ]
        } else {
            vec![
                concat(pfx, "alien_lib_init"),
                None,
                vec![127],
                xa_be_wasm_state_locals(),
                xa_be_wasm_helper_guard(0, 127, xa_be_wasm_asm(None, call(init), i32(0)), xa_obj_wasm_i32_const(-1, None), mc)
            ]
        },
        vec![concat(pfx, "alien_lib_thread_detach"), None, vec![127], None, xa_obj_wasm_i32_const(0, None)],
        vec![concat(pfx, "alien_lib_shutdown"), None, vec![127], None, xa_obj_wasm_i32_const(0, None)]
    ]
}

/// Pass 1: assign addresses to every data label (quad 8, ascii len, zero-bytes n, align8/16).
pub fn xa_be_wasm_data_pass1(ins: Val, pos: Val, amap: Val) -> Val {
    if ins.is_none() {
        cons(pos, amap)
    } else {
        let x = head(ins);
        let op = head(x);
        if (op == 0) {
            xa_be_wasm_data_pass1(tail(ins), pos, map_put(amap, nth(1, x), pos))
        } else if ((op == 46) || (op == 47)) {
            xa_be_wasm_data_pass1(tail(ins), al_wrap((pos + 8)), amap)
        } else if (op == 48) {
            xa_be_wasm_data_pass1(tail(ins), al_wrap((pos + (nth(1, x)).len())), amap)
        } else if (op == 49) {
            xa_be_wasm_data_pass1(tail(ins), al_wrap((pos + nth(1, x))), amap)
        } else if (op == 50) {
            xa_be_wasm_data_pass1(tail(ins), xa_be_wasm_align(pos, 8), amap)
        } else if (op == 51) {
            xa_be_wasm_data_pass1(tail(ins), xa_be_wasm_align(pos, 16), amap)
        } else {
            panic!("{}", concat("xa-be-wasm: unsupported data IR op ", op.to_string()));
        }
    }
}

/// Pass 2: emit data bytes (reversed) resolving quad-labels to addresses or closure-thunk table slots.
pub fn xa_be_wasm_data_pass2(ins: Val, pos: Val, amap: Val, mc: Val, acc: Val) -> Val {
    if ins.is_none() {
        cons(acc, mc)
    } else {
        let x = head(ins);
        let op = head(x);
        if (op == 0) {
            xa_be_wasm_data_pass2(tail(ins), pos, amap, mc, acc)
        } else if (op == 46) {
            xa_be_wasm_data_pass2(tail(ins), al_wrap((pos + 8)), amap, mc, xa_obj_wasm_le(al_mod(nth(1, x), 18446744073709551616i128), 8, acc))
        } else if (op == 47) {
            let lbl = nth(1, x);
            let fnm = xa_be_wasm_code_lbl_name(lbl, mc);
            if (!fnm.is_none()) {
                let sr = xa_be_wasm_thunk_slot(fnm, mc);
                xa_be_wasm_data_pass2(tail(ins), al_wrap((pos + 8)), amap, tail(sr), xa_obj_wasm_le(head(sr), 8, acc))
            } else {
                let a = amap.get(lbl);
                if a.is_none() {
                    panic!("{}", concat("xa-be-wasm: unresolved data label ", lbl.to_string()));
                } else {
                    xa_be_wasm_data_pass2(tail(ins), al_wrap((pos + 8)), amap, mc, xa_obj_wasm_le(a, 8, acc))
                }
            }
        } else if (op == 48) {
            xa_be_wasm_data_pass2(tail(ins), al_wrap((pos + (nth(1, x)).len())), amap, mc, xa_obj_wasm_str_bytes(nth(1, x), 0, (nth(1, x)).len(), acc))
        } else if (op == 49) {
            xa_be_wasm_data_pass2(tail(ins), al_wrap((pos + nth(1, x))), amap, mc, xa_be_wasm_repeat(0, nth(1, x), acc))
        } else if (op == 50) {
            let np = xa_be_wasm_align(pos, 8);
            xa_be_wasm_data_pass2(tail(ins), np, amap, mc, xa_be_wasm_repeat(0, al_wrap((np - pos)), acc))
        } else if (op == 51) {
            let np = xa_be_wasm_align(pos, 16);
            xa_be_wasm_data_pass2(tail(ins), np, amap, mc, xa_be_wasm_repeat(0, al_wrap((np - pos)), acc))
        } else {
            panic!("{}", concat("xa-be-wasm: unsupported data IR op ", op.to_string()));
        }
    }
}

/// Split zero-initialized memory into active segments without exceeding V8's 100,000-segment limit.
pub fn xa_be_wasm_segments(bs: Val, pos: Val) -> Val {
    xa_be_wasm_segments_loop(bs, pos, None, 0, 0, 100000, None)
}

/// Skip zero runs of 16+ bytes while reserving one segment for the remaining payload.
/// Sixteen pays for the new offset/length header and avoids splitting common qword padding.
pub fn xa_be_wasm_segments_loop(bs: Val, pos: Val, cur: Val, cur_start: Val, zrun: Val, remaining: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(
            if cur.is_none() {
                acc
            } else {
                cons(vec![cur_start, reverse(xa_be_wasm_drop_n(cur, zrun))], acc)
            }
        )
    } else if (head(bs) == 0) {
        if cur.is_none() {
            xa_be_wasm_segments_loop(tail(bs), al_wrap((pos + 1)), None, cur_start, 0, remaining, acc)
        } else if ((remaining > 1) && (al_wrap((zrun + 1)) >= 16)) {
            xa_be_wasm_segments_loop(tail(bs), al_wrap((pos + 1)), None, 0, 0, al_wrap((remaining - 1)), cons(vec![cur_start, reverse(xa_be_wasm_drop_n(cur, zrun))], acc))
        } else {
            xa_be_wasm_segments_loop(tail(bs), al_wrap((pos + 1)), cons(0, cur), cur_start, al_wrap((zrun + 1)), remaining, acc)
        }
    } else {
        if cur.is_none() {
            xa_be_wasm_segments_loop(tail(bs), al_wrap((pos + 1)), vec![head(bs)], pos, 0, remaining, acc)
        } else {
            xa_be_wasm_segments_loop(tail(bs), al_wrap((pos + 1)), cons(head(bs), cur), cur_start, 0, remaining, acc)
        }
    }
}

/// Drop the first n elements of a list.
pub fn xa_be_wasm_drop_n(xs: Val, n: Val) -> Val {
    if ((n <= 0) || xs.is_none()) {
        xs
    } else {
        xa_be_wasm_drop_n(tail(xs), al_wrap((n - 1)))
    }
}

/// Wasm-specific static cells appended to the data image (lazy CRC32C BSS table, static `t` symbol, allocator heads,
/// tail-call handoff buffer, and the messages of the frameless fatal-error stubs).
pub fn xa_be_wasm_own_data() -> Val {
    vec![
        vec![50],
        vec![0, "rt_wasm_crc32c_init"],
        vec![46, 0],
        vec![0, "rt_wasm_crc32c_tab"],
        vec![49, 4096],
        vec![0, "rt_wasm_sp_nl"],
        vec![48, " \n"],
        vec![50],
        vec![0, "rt_wasm_static_str_t"],
        vec![46, 6160],
        vec![46, 1],
        vec![48, "t"],
        vec![49, 7],
        vec![0, "rt_wasm_static_sym_t"],
        vec![46, 8216],
        vec![46, 0],
        vec![46, 3928219553431546053],
        vec![46, 0],
        vec![50],
        vec![0, "rt_wasm_mm_free"],
        vec![46, 0],
        vec![0, "rt_wasm_mm_brk"],
        vec![46, 0],
        vec![0, "rt_wasm_ffi_extent"],
        vec![46, 0],
        vec![0, "rt_wasm_ffi_free_head"],
        vec![46, 0],
        vec![0, "rt_wasm_tail_argv"],
        vec![49, 8192],
        vec![0, "rt_wasm_msg_oob"],
        vec![48, xa_be_wasm_msg_oob()],
        vec![0, "rt_wasm_msg_stk"],
        vec![48, xa_be_wasm_msg_stk()],
        vec![0, "rt_wasm_msg_i64ovf"],
        vec![48, xa_be_wasm_msg_i64ovf()],
        vec![49, 1],
        vec![50],
        vec![0, "rt_wasm_image_end"]
    ]
}

/// Collect the label set defined by a normalized data IR list.
pub fn xa_be_wasm_data_lbls(ins: Val, m: Val) -> Val {
    if ins.is_none() {
        m
    } else {
        xa_be_wasm_data_lbls(tail(ins), (if (head(head(ins)) == 0) { map_put(m, nth(1, head(ins)), true) } else { m }))
    }
}

/// Register AIR callables, enabling native fixed multi-results only for user code.
pub fn xa_be_wasm_reg_air(fns: Val, idx: Val, mc: Val, user_p: Val) -> Val {
    if fns.is_none() {
        cons(mc, idx)
    } else {
        let f = head(fns);
        let rets = xa_air_fn_rets(f);
        let var_p = xa_air_v_has_attr_p(xa_air_fn_attrs(f), "var-results");
        let rec = vec![
            idx,
            xa_be_wasm_ptypes(xa_air_fn_params(f), None),
            rets,
            var_p,
            if al_truthy(&(user_p)) {
                if (!al_truthy(&(var_p))) {
                    if pairp(tail(rets)) {
                        if (xa_list_len(rets) <= 8) {
                            xa_be_wasm_native_rets_p(xa_air_fn_blocks(f), 0, xa_list_len(rets))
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
        ];
        xa_be_wasm_reg_air(tail(fns), al_wrap((idx + 1)), map_put(mc, "fns", map_put(mc.get("fns"), xa_air_fn_name(f), rec)), user_p)
    }
}

/// AIR parameter type names of a parameter list.
pub fn xa_be_wasm_ptypes(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_ptypes(tail(ps), cons(xa_be_wasm_tyname(xa_air_v_param_type(head(ps))), acc))
    }
}

/// Register named callables with explicit records (name air-params air-rets) at consecutive indices.
pub fn xa_be_wasm_reg_named(specs: Val, idx: Val, mc: Val) -> Val {
    if specs.is_none() {
        cons(mc, idx)
    } else {
        let s = head(specs);
        xa_be_wasm_reg_named(tail(specs), al_wrap((idx + 1)), map_put(mc, "fns", map_put(mc.get("fns"), nth(0, s), vec![idx, nth(1, s), nth(2, s), None])))
    }
}

/// Label -> AIR name map from a fn-lbl-map (flbl and clbl both resolve to the function).
pub fn xa_be_wasm_lbl_map(flm: Val, ks: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let h = flm.get(head(ks));
        xa_be_wasm_lbl_map(flm, tail(ks), (if h.is_none() { m } else { map_put(m, nth(0, h), head(ks)) }))
    }
}

/// Add identity label entries for a runtime label map (routine name -> label).
pub fn xa_be_wasm_rt_lbl_map(rlm: Val, ks: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let l = rlm.get(head(ks));
        xa_be_wasm_rt_lbl_map(rlm, tail(ks), (if stringp(l) { map_put(m, l, head(ks)) } else { m }))
    }
}

/// Extern-c imports: (list import-entries imports-map) with entries (module field pvts rvts).
pub fn xa_be_wasm_ext_imports(exts: Val, idx: Val, ents: Val, m: Val) -> Val {
    if exts.is_none() {
        vec![reverse(ents), m, idx]
    } else {
        let d = head(exts);
        let sym_2 = xa_ffi_ext_c_sym(d);
        let pvts = xa_be_wasm_ffi_pvts(xa_ffi_ext_params(d), None);
        let rt = xa_ffi_ext_ret(d);
        let rvt = (if (rt.to_string() == "void") { None } else { xa_be_wasm_ffi_vt(rt) });
        let signed = ((rt.to_string() == "i32") || (rt.to_string() == "int"));
        if (!m.get(sym_2).is_none()) {
            xa_be_wasm_ext_imports(tail(exts), idx, ents, m)
        } else {
            xa_be_wasm_ext_imports(tail(exts), al_wrap((idx + 1)), cons(vec!["env", sym_2, pvts, (if rvt.is_none() { None } else { vec![rvt] })], ents), map_put(m, sym_2, vec![idx, pvts, rvt, signed]))
        }
    }
}

/// Intern a function type (params . results) returning (typeidx . mc).
pub fn xa_be_wasm_type_idx(pv: Val, rv: Val, mc: Val) -> Val {
    let key = format_sexp(cons(pv, rv));
    let hit = mc.get("types").get(key);
    if (!hit.is_none()) {
        cons(hit, mc)
    } else {
        let k = mc.get("ntypes");
        cons(
            k,
            {
                let __th_1 = mc;
                let __th_2 = xa_be_wasm_mput("types", map_put(mc.get("types"), key, k), __th_1);
                let __th_3 = xa_be_wasm_mput("ntypes", al_wrap((k + 1)), __th_2);
                xa_be_wasm_mput("typelist", cons(vec![pv, rv], mc.get("typelist")), __th_3)
            }
        )
    }
}

/// Build an inverse map `new-idx -> debug-name` for all surviving functions in `remap`.
pub fn xa_be_wasm_name_by_new(names: Val, i: Val, remap: Val, m: Val) -> Val {
    if names.is_none() {
        m
    } else if remap.get(i).is_none() {
        xa_be_wasm_name_by_new(tail(names), al_wrap((i + 1)), remap, m)
    } else {
        xa_be_wasm_name_by_new(tail(names), al_wrap((i + 1)), remap, map_put(m, remap.get(i), xa_be_wasm_debug_name(head(names))))
    }
}

/// Collect debug names in consecutive new-index order `i .. n-1` from `nmap`.
pub fn xa_be_wasm_names_in_order(i: Val, n: Val, nmap: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_be_wasm_names_in_order(al_wrap((i + 1)), n, nmap, cons(nmap.get(i), acc))
    }
}

/// Keep the names of the functions that survive xa-obj-wasm-pp-shake in their final (new) index order.
pub fn xa_be_wasm_keep_names(names: Val, i: Val, remap: Val, acc: Val) -> Val {
    let nmap = xa_be_wasm_name_by_new(names, i, remap, HashMap::new());
    xa_be_wasm_names_in_order(0, nmap.len(), nmap, None)
}

/// Name-section name of a function: closure-entry thunks (`__thunk_<f>`, one argument-unpacking trampoline per
/// closure-callable function) stay unnamed, since the next stack frame already names their callee.
pub fn xa_be_wasm_debug_name(nm: Val) -> Val {
    if (stringp(nm) &&
        (nm.len() > 8) &&
        ((&nm[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__thunk_")) {
        None
    } else {
        nm
    }
}

/// Renumber function export entries (name kind index) through remap.
pub fn xa_be_wasm_remap_exports(es: Val, remap: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else if (nth(1, head(es)) == 0) {
        xa_be_wasm_remap_exports(tail(es), remap, cons(vec![nth(0, head(es)), 0, remap.get(nth(2, head(es)))], acc))
    } else {
        xa_be_wasm_remap_exports(tail(es), remap, cons(head(es), acc))
    }
}

/// Renumber a list of function indices through remap.
pub fn xa_be_wasm_remap_idxs(xs: Val, remap: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_remap_idxs(tail(xs), remap, cons(remap.get(head(xs)), acc))
    }
}

/// Function indices of the function exports (name kind index).
pub fn xa_be_wasm_export_fidxs(es: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else if (nth(1, head(es)) == 0) {
        xa_be_wasm_export_fidxs(tail(es), cons(nth(2, head(es)), acc))
    } else {
        xa_be_wasm_export_fidxs(tail(es), acc)
    }
}

/// Build thunk records for every allocated closure slot (slot order 1..n).
pub fn xa_be_wasm_thunk_recs(ord: Val, mc: Val, acc: Val) -> Val {
    if ord.is_none() {
        acc
    } else {
        let nm = head(ord);
        let locals = (if al_truthy(&(xa_be_wasm_variadic_p(nm, mc))) { xa_be_wasm_gen_locals() } else { None });
        xa_be_wasm_thunk_recs(tail(ord), mc, cons(
            vec![concat("__thunk_", nm), vec![126, 127, 127], vec![126], locals, xa_be_wasm_thunk_body(nm, mc)],
            acc
        ))
    }
}

/// Stub records from stub specs (dead stubs with unrooted deps use a placeholder; `xa-be-wasm-verify-live-stubs` fails closed if reachable).
pub fn xa_be_wasm_stub_recs(specs: Val, mc: Val, acc: Val) -> Val {
    if specs.is_none() {
        reverse(acc)
    } else {
        let s = head(specs);
        let nm = nth(0, s);
        let b = if (xa_be_wasm_stub_missing_dep(nm, mc)).is_none() {
            xa_be_wasm_stub_body(nm, mc)
        } else {
            vec![None, xa_obj_wasm_unreachable(None)]
        };
        xa_be_wasm_stub_recs(tail(specs), mc, cons(vec![nm, nth(3, s), nth(4, s), nth(0, b), nth(1, b)], acc))
    }
}

/// Export entries for generated helper and entry records.
pub fn xa_be_wasm_exports_for(names: Val, idx: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_exports_for(tail(names), al_wrap((idx + 1)), cons(vec![head(names), 0, idx], acc))
    }
}

/// Record names of a record list.
pub fn xa_be_wasm_rec_names(recs: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_rec_names(tail(recs), cons(nth(0, head(recs)), acc))
    }
}

/// Entry function choice (xa-cli-main, else main) among compiled user functions.
pub fn xa_be_wasm_entry_name(mc: Val) -> Val {
    if (!((xa_be_wasm_fn_info("xa-cli-main", mc)).is_none())) {
        "xa-cli-main"
    } else if (!((xa_be_wasm_fn_info("main", mc)).is_none())) {
        "main"
    } else {
        None
    }
}

/// Specs (name air-params air-rets) of the generated functions in emission order.
pub fn xa_be_wasm_gen_specs(lib_p: Val, exps: Val) -> Val {
    let base = vec![vec!["xa_init_program", None, None], vec!["__wasm_rt_init", None, None]];
    let especs = xa_be_wasm_exp_specs(exps, None);
    xa_append_fast(
        base,
        (if al_truthy(&(lib_p)) { especs } else { cons(vec!["__wasm_main", None, None], especs) })
    )
}

/// Specs of export-c wrappers.
pub fn xa_be_wasm_exp_specs(exps: Val, acc: Val) -> Val {
    if exps.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_exp_specs(tail(exps), cons(vec![concat("__wasm_exp_", xa_ffi_exp_c_sym(head(exps))), None, None], acc))
    }
}

/// Generate export-c wrapper records.
pub fn xa_be_wasm_gen_exports(exps: Val, mc: Val, acc: Val) -> Val {
    if exps.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_gen_exports(tail(exps), mc, cons(xa_be_wasm_gen_export(head(exps), mc), acc))
    }
}

/// Filter function names to those whose static closure or export-name label is referenced in `ref-lbls`.
pub fn xa_be_wasm_used_fnclos(names: Val, mod_: Val, ref_lbls: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let fname = head(names);
        let frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod_)));
        let fid = head(frec);
        let clbl = xa_clo_lbl_of(fid, fname, mod_);
        let elbl = xa_obj_sym("xen_", fid, mod_);
        xa_be_wasm_used_fnclos(tail(names), mod_, ref_lbls, if ((!ref_lbls.get(clbl).is_none()) || (!ref_lbls.get(elbl).is_none())) {
            cons(fname, acc)
        } else {
            acc
        })
    }
}

/// Collect every data label referenced by `(47 lbl)` quad-label directives in normalized data IR `ins`.
pub fn xa_be_wasm_collect_data_refs(ins: Val, m: Val) -> Val {
    if ins.is_none() {
        m
    } else {
        let x = head(ins);
        xa_be_wasm_collect_data_refs(tail(ins), if (pairp(x) && (head(x) == 47) && stringp(nth(1, x))) {
            map_put(m, nth(1, x), true)
        } else {
            m
        })
    }
}

/// Filter interned string entries `(sid . sval)` to those whose `xstr_<sid>` label is in `ref-lbls`.
pub fn xa_be_wasm_used_strs(strord: Val, mod_: Val, ref_lbls: Val, acc: Val) -> Val {
    if strord.is_none() {
        reverse(acc)
    } else {
        let ent = head(strord);
        let lbl = xa_obj_sym("xstr_", head(ent), mod_);
        xa_be_wasm_used_strs(tail(strord), mod_, ref_lbls, (if (!ref_lbls.get(lbl).is_none()) { cons(ent, acc) } else { acc }))
    }
}

/// Compute least-fixpoint reachability of static closures and interned strings from initial `ref` label set.
pub fn xa_be_wasm_data_ref_fix(mod_: Val, funord: Val, strord: Val, ref_: Val) -> Val {
    let used_clos = xa_be_wasm_used_fnclos(funord, mod_, ref_, None);
    let used_strs = xa_be_wasm_used_strs(strord, mod_, ref_, None);
    let ref1 = xa_be_wasm_collect_data_refs(xa_norm_insts(reverse(xa_emit_data_fnclos(used_clos, mod_, None))), ref_);
    let ref2 = xa_be_wasm_collect_data_refs(xa_norm_insts(reverse(xa_emit_data_strs(used_strs, mod_, None))), ref1);
    if (ref2.len() > ref_.len()) {
        xa_be_wasm_data_ref_fix(mod_, funord, strord, ref2)
    } else {
        cons(used_strs, used_clos)
    }
}

/// Assemble pooled wasm32 user data: keeps all `xa-export-names-for` entries as roots and computes a fixpoint over
/// all emitted data tables (`d0..d7`, `raw-pooled`, `exports`, `prof`, `fnclos`, `strs`) for referenced strings/closures.
pub fn xa_be_wasm_user_data_for(mod_: Val, ref_lbls: Val) -> Val {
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
    let raw_pooled = xa_air_pool_raw_data(xa_cmod_xcmdata(mod_));
    let all_exps = xa_export_names_for(mod_);
    let tail_rev = {
        let __th_1 = xa_asm(None, label("xa_exports_table"));
        let __th_2 = xa_emit_data_exports_body(all_exps, mod_, __th_1);
        let __th_3 = xa_emit_exports_term_onto(__th_2);
        xa_emit_data_prof_table(mod_, __th_3)
    };
    let strord = reverse(xa_cmod_xcmstrord(mod_));
    let funord = xa_cmod_xcmfunord(mod_);
    let picked = if ref_lbls.is_none() {
        cons(strord, funord)
    } else {
        {
            let __th_1 = ref_lbls;
            let __th_2 = xa_be_wasm_collect_data_refs(xa_norm_insts(reverse(d7)), __th_1);
            let __th_3 = xa_be_wasm_collect_data_refs(xa_norm_insts(raw_pooled), __th_2);
            let __th_4 = xa_be_wasm_collect_data_refs(xa_norm_insts(reverse(tail_rev)), __th_3);
            xa_be_wasm_data_ref_fix(mod_, funord, strord, __th_4)
        }
    };
    let __th_1 = d7;
    let __th_2 = xa_emit_data_strs(head(picked), mod_, __th_1);
    let __th_3 = xa_rev_prepend(raw_pooled, __th_2);
    let __th_4 = xa_emit_data_fnclos(tail(picked), mod_, __th_3);
    let __th_5 = xa_rev_prepend(reverse(tail_rev), __th_4);
    let __th_6 = reverse(__th_5);
    xa_norm_insts(__th_6)
}

/// Keep the public export table for label discovery; emission filters to referenced closures via xa-be-wasm-user-data-for.
pub fn xa_be_wasm_user_data(cmod: Val) -> Val {
    xa_be_wasm_user_data_for(cmod, None)
}

/// Runtime `.data` forms of a wasm32 module: the portable M4b runtime data plus the PAL-only globals (perm slab head,
/// library lifecycle state) that relocatable builds keep out of the static zero-libc table.
pub fn xa_be_wasm_rt_data(bclo_refs: Val) -> Val {
    xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, None), xa_air_m4b_rt_data_pal())
}

/// WASI preview1 function imports (module field params results) of a wasm32-wasi module, none for wasm32-web.
pub fn xa_be_wasm_wasi_imports(wasi: Val) -> Val {
    if al_truthy(&(wasi)) {
        vec![
            vec!["wasi_snapshot_preview1", "fd_write", vec![127, 127, 127, 127], vec![127]],
            vec!["wasi_snapshot_preview1", "fd_read", vec![127, 127, 127, 127], vec![127]],
            vec!["wasi_snapshot_preview1", "clock_time_get", vec![127, 126, 127], vec![127]],
            vec!["wasi_snapshot_preview1", "proc_exit", vec![127], None]
        ]
    } else {
        None
    }
}

/// Verify user AIR before emitting Wasm, honoring `shake-p` (nil for `--no-shake`) and `check-p` (`--verify-ir`).
/// Lowering marks modules with validated extern-c imports privileged for FFI.
// !caps: (!fs-ro !exec !try)
pub fn xa_be_wasm_compile_mod_opts_v(cmod: Val, lmod: Val, top_fn: Val, fn_lbl_map: Val, data_map: Val, lib_p: Val, lib_pfx: Val, exps: Val, exts: Val, tgt_desc: Val, nursery_bytes: Val, shake_p: Val, check_p: Val) -> Val {
    let ffi_priv_p = (if pairp(exts) { xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "privileged") } else { None });
    let check = xa_air_verify_mod_opts(lmod, ffi_priv_p);
    let _ = if al_truthy(&(head(check))) {
        true
    } else {
        panic!("{}", xa_air_drv_join_errs(nth(1, check), ""))
    };
    let td = tgt_desc;
    let wasi = xa_tgt_wasi_p(td);
    let has_ffi = ((!exps.is_none()) || (!exts.is_none()));
    let lmod1 = if al_truthy(&(shake_p)) {
        xa_be_wasm_shake_user_lmod(lmod, cmod, top_fn, fn_lbl_map, lib_p, exps)
    } else {
        lmod
    };
    let wl_pr = xa_be_wasm_prep_leaf_mod(lmod1, exps, td);
    let lmod2 = xa_be_wasm_spec_f64_mod(xa_be_wasm_spec_print_mod(head(wl_pr), data_map), cmod, td);
    let bclo_tbl = xa_air_rt_bclo_table();
    let bclo_refs0 = xa_air_rt_collect_bclo_refs(lmod2, cmod);
    let bclo_flbls0 = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, None);
    let bclo_flbls1 = if al_truthy(&(xa_be_wasm_exps_has_ty_p(exps, "c-bytes"))) {
        cons("rt_ffi_cbytes_to_val", bclo_flbls0)
    } else {
        bclo_flbls0
    };
    let bclo_flbls = if al_truthy(&(xa_be_wasm_exps_has_ty_p(exps, "c-mut-bytes"))) {
        cons("rt_ffi_cmutbytes_to_val", bclo_flbls1)
    } else {
        bclo_flbls1
    };
    let caps0 = xa_be_wasm_analyze_caps(lmod2, data_map, exps, exts, bclo_flbls);
    let rt_chk = xa_be_wasm_build_rt_checked(
        td,
        lmod2,
        cmod,
        data_map,
        bclo_flbls,
        bclo_refs0,
        exps,
        exts,
        caps0,
        lib_p
    );
    let rt_built = head(rt_chk);
    let mcu_ok = tail(rt_chk);
    let rfns = nth(0, rt_built);
    let own_fns = nth(1, rt_built);
    let rt_dm = nth(2, rt_built);
    let rt_lbl_map = nth(3, rt_built);
    let rt_mod_data = nth(4, rt_built);
    let caps = nth(5, rt_built);
    let bclo_refs1 = nth(6, rt_built);
    let cmod1 = (if rt_mod_data.is_none() { cmod } else { xa_air_preintern_data_loop(rt_mod_data, cmod) });
    let ufns = xa_air_mod_funcs(lmod2);
    let wasi_imps = xa_be_wasm_wasi_imports(wasi);
    let nwi = xa_list_len(wasi_imps);
    let ei = xa_be_wasm_ext_imports(exts, nwi, None, HashMap::new());
    let imports = xa_append_fast(wasi_imps, nth(0, ei));
    let nimp = nth(2, ei);
    let mc0 = {
        let __th_1 = HashMap::new();
        let __th_2 = xa_be_wasm_mput("cmod", cmod1, __th_1);
        let __th_3 = xa_be_wasm_mput("fns", HashMap::new(), __th_2);
        let __th_4 = xa_be_wasm_mput("thunks", HashMap::new(), __th_3);
        let __th_5 = xa_be_wasm_mput("thunk-ord", None, __th_4);
        let __th_6 = xa_be_wasm_mput("nthunk", 0, __th_5);
        let __th_7 = xa_be_wasm_mput("raw-lbls", HashMap::new(), __th_6);
        let __th_8 = xa_be_wasm_mput("f64-lbls", HashMap::new(), __th_7);
        let __th_9 = xa_be_wasm_mput("caps", caps, __th_8);
        let __th_10 = xa_be_wasm_mput("wasi", wasi, __th_9);
        let __th_11 = xa_be_wasm_mput("lib-p", lib_p, __th_10);
        let __th_12 = xa_be_wasm_mput("imports", nth(1, ei), __th_11);
        let __th_13 = xa_be_wasm_mput("types", map_put(map_put(HashMap::new(), format_sexp(cons(vec![126, 127, 127], vec![126])), 0), format_sexp(cons(None, None)), 1), __th_12);
        let __th_14 = xa_be_wasm_mput("ntypes", 2, __th_13);
        let __th_15 = xa_be_wasm_mput("typelist", vec![vec![None, None], vec![vec![126, 127, 127], vec![126]]], __th_14);
        let __th_16 = xa_be_wasm_mput("flm-any", fn_lbl_map, __th_15);
        let __th_17 = xa_be_wasm_mput("wo", nth(8, td), __th_16);
        let __th_18 = xa_be_wasm_mput("mcu-nogc", mcu_ok, __th_17);
        let __th_19 = xa_be_wasm_mput("wleaf-map", tail(wl_pr), __th_18);
        let __th_20 = xa_be_wasm_mput("par-workers", xa_be_wasm_read_par_workers(), __th_19);
        xa_be_wasm_mput("nursery", (if numberp(nursery_bytes) { nursery_bytes } else { 4194304 }), __th_20)
    };
    let mc0b = if al_truthy(&(wasi)) {
        head(xa_be_wasm_reg_named(vec![
            vec!["wasi_fd_write", None, None],
            vec!["wasi_fd_read", None, None],
            vec!["wasi_clock_time_get", None, None],
            vec!["wasi_proc_exit", None, None]
        ], 0, mc0))
    } else {
        mc0
    };
    let all_air_fns = xa_append_fast(ufns, xa_append_fast(rfns, own_fns));
    let nogc0 = xa_be_wasm_nogc_set(all_air_fns);
    let mc0c = map_put(map_put(map_put(map_put(mc0b, "nogc", nogc0), "nogrow", xa_be_wasm_nogrow_set(all_air_fns)), "nat-leaf", xa_be_wasm_nat_leaf_set(all_air_fns, nogc0)), "mvn-obs", xa_be_wasm_mvn_obs_set(all_air_fns, bclo_flbls, cmod1, fn_lbl_map, rt_lbl_map));
    let stub_specs = xa_be_wasm_stub_specs();
    let r0 = xa_be_wasm_reg_named(stub_specs, nimp, mc0c);
    let r1 = xa_be_wasm_reg_air(ufns, tail(r0), head(r0), true);
    let r2 = xa_be_wasm_reg_air(rfns, tail(r1), head(r1), None);
    let r3 = xa_be_wasm_reg_air(own_fns, tail(r2), head(r2), None);
    let gspecs = xa_be_wasm_gen_specs(lib_p, exps);
    let r5 = xa_be_wasm_reg_named(gspecs, tail(r3), head(r3));
    let helpers_n = 14;
    let gen_base = tail(r3);
    let thunk_base = al_wrap((tail(r5) + helpers_n));
    let lbl2 = xa_be_wasm_rt_lbl_map(rt_lbl_map, map_keys(rt_lbl_map), xa_be_wasm_lbl_map(fn_lbl_map, map_keys(fn_lbl_map), map_put(HashMap::new(), "xa_init_program", "xa_init_program")));
    let rtdata0 = xa_norm_insts(xa_be_wasm_rt_data(bclo_refs1));
    let dlbls = xa_be_wasm_data_lbls(xa_be_wasm_user_data(cmod1), xa_be_wasm_data_lbls(rtdata0, xa_be_wasm_data_lbls(xa_be_wasm_own_data(), HashMap::new())));
    let dlbls2 = {
        let __th_1 = dlbls;
        let __th_2 = xa_be_wasm_mput("rt_wasm_scratch_cells", true, __th_1);
        let __th_3 = xa_be_wasm_mput("rt_wasm_mmap_base", true, __th_2);
        let __th_4 = xa_be_wasm_mput("rt_wasm_ffi_base", true, __th_3);
        xa_be_wasm_mput("rt_wasm_ffi_limit", true, __th_4)
    };
    let mc1 = {
        let __th_1 = head(r5);
        let __th_2 = xa_be_wasm_mput("noframe-nat", xa_be_wasm_noframe_nat_set(all_air_fns, nogc0, head(r5)), __th_1);
        let __th_3 = xa_be_wasm_mput("lbl2name", lbl2, __th_2);
        xa_be_wasm_mput("data-lbls", dlbls2, __th_3)
    };
    let cu = xa_be_wasm_compile_fns_par(ufns, data_map, fn_lbl_map, None, mc1);
    let cr = xa_be_wasm_compile_fns_par(rfns, rt_dm, rt_lbl_map, true, tail(cu));
    let co = xa_be_wasm_compile_fns_par(own_fns, rt_dm, rt_lbl_map, true, tail(cr));
    let mc2 = tail(co);
    let stubs = xa_be_wasm_stub_recs(stub_specs, mc2, None);
    let gi = xa_be_wasm_gen_init_program_diet(
        top_fn,
        xa_append_fast(head(cu), xa_append_fast(head(cr), head(co))),
        mc2
    );
    let mc3 = tail(gi);
    let rti = xa_be_wasm_gen_rt_init(mc3);
    let exp_recs = xa_be_wasm_gen_exports(exps, xa_be_wasm_mput("wleaf-recs", xa_be_wasm_index_wleaf_recs(head(cu), HashMap::new()), mc3), None);
    let gens = if al_truthy(&(lib_p)) {
        exp_recs
    } else {
        cons(xa_be_wasm_gen_main(xa_be_wasm_entry_name(mc3), mc3), exp_recs)
    };
    let helpers = xa_be_wasm_gen_helpers(mc3, lib_pfx);
    let _hn = if (xa_list_len(helpers) == helpers_n) {
        true
    } else {
        panic!("{}", concat("xa-be-wasm: ", concat(xa_list_len(helpers).to_string(), " host helper exports, but helpers-n reserves ", helpers_n.to_string())))
    };
    let pre_recs = xa_append_fast(
        stubs,
        xa_append_fast(
            reverse(head(cu)),
            xa_append_fast(
                reverse(head(cr)),
                xa_append_fast(
                    reverse(head(co)),
                    xa_append_fast(vec![head(gi), rti], xa_append_fast(gens, helpers))
                )
            )
        )
    );
    let gen_names = xa_be_wasm_rec_names(xa_append_fast(gens, helpers), None);
    let exports0 = cons(vec!["memory", 2, 0], xa_be_wasm_exports_for(gen_names, al_wrap((gen_base + 2)), None));
    let exp_fidxs = xa_be_wasm_export_fidxs(exports0, None);
    let root_fidxs = if al_truthy(&(shake_p)) {
        exp_fidxs
    } else {
        xa_append_fast(exp_fidxs, xa_be_wasm_iota_from(tail(r0), al_wrap((tail(r1) - tail(r0))), None))
    };
    let dl = xa_be_wasm_layout_data_shaken(pre_recs, nimp, root_fidxs, bclo_refs1, mc3);
    let segs = nth(0, dl);
    let amap = nth(1, dl);
    let ffi_base = nth(2, dl);
    let ffi_limit = nth(3, dl);
    let mmap_base = nth(4, dl);
    let mc4 = nth(5, dl);
    let live_seen = nth(6, dl);
    let _vstubs = xa_be_wasm_verify_live_stubs(stub_specs, live_seen, mc4);
    let thunks = xa_be_wasm_thunk_recs(mc4.get("thunk-ord"), mc4, None);
    let all_recs = xa_append_fast(pre_recs, thunks);
    let fin = xa_be_wasm_finish_funcs_live_par(all_recs, nimp, thunk_base, live_seen, amap, mc4);
    let mc5 = nth(1, fin);
    let imp_r = xa_be_wasm_import_types(imports, mc5, None);
    let mc6 = tail(imp_r);
    let image_pages = al_div(mmap_base, 65536);
    let mplan = xa_be_wasm_mem_plan(image_pages, wasi, imports, mc6);
    let init_pages = nth(0, mplan);
    let max_pages = nth(1, mplan);
    let imp_mem = nth(2, mplan);
    let nthunk = mc6.get("nthunk");
    let tslots = xa_be_wasm_iota_from(thunk_base, nthunk, None);
    let dbg = xa_be_wasm_o(mc6, "dbg");
    let shk_roots = xa_append_fast(tslots, root_fidxs);
    let all_nms = xa_append_fast(xa_be_wasm_import_names(imports, None), nth(2, fin));
    let shk = (if ((!dbg.is_none()) && al_truthy(&(xa_be_wasm_o(mc6, "compact")))) { xa_be_wasm_shake_compact_dbg(nth(0, fin), nimp, shk_roots, all_nms) } else { (if (!dbg.is_none()) { xa_obj_wasm_pp_shake_dbg(nth(0, fin), nimp, shk_roots) } else { (if al_truthy(&(xa_be_wasm_o(mc6, "compact"))) { xa_be_wasm_shake_compact(nth(0, fin), nimp, shk_roots, all_nms) } else { xa_obj_wasm_pp_shake(nth(0, fin), nimp, shk_roots) }) }) });
    let shk_fns = head(shk);
    let remap = (if dbg.is_none() { tail(shk) } else { nth(1, shk) });
    let dbg_rows = (if dbg.is_none() { None } else { nth(2, shk) });
    let dbg_lmaps = (if dbg.is_none() { None } else { nth(3, shk) });
    let exports = xa_be_wasm_remap_exports(exports0, remap, None);
    let types = xa_obj_wasm_pp_types(reverse(mc6.get("typelist")), head(imp_r), shk_fns);
    let spec = vec![
        cons(sym("types"), nth(0, types)),
        cons(sym("imports"), nth(1, types)),
        cons(sym("funcs"), nth(2, types)),
        cons(sym("table"), vec![al_wrap((nthunk + 1)), al_wrap((nthunk + 1))]),
        cons(sym("memory"), (if al_truthy(&(imp_mem)) { None } else { vec![init_pages, max_pages] })),
        cons(
            sym("mem-import"),
            (if al_truthy(&(imp_mem)) { vec!["env", "memory", init_pages, max_pages] } else { None })
        ),
        cons(
            sym("tags"),
            if al_truthy(&(xa_be_wasm_o(mc6, "no-eh"))) {
                None
            } else {
                vec![xa_be_wasm_void_type(), xa_be_wasm_void_type()]
            }
        ),
        cons(sym("globals"), xa_be_wasm_globals(((init_pages * 65536) - 4096), ffi_base, ffi_limit, mc6)),
        cons(sym("exports"), exports),
        cons(sym("start"), None),
        cons(
            sym("elems"),
            (if (nthunk == 0) { None } else { vec![vec![1, xa_be_wasm_remap_idxs(tslots, remap, None)]] })
        ),
        cons(sym("datas"), segs),
        cons(
            sym("names"),
            if al_truthy(&(xa_be_wasm_o(mc6, "strip"))) {
                None
            } else {
                xa_be_wasm_keep_names(all_nms, 0, remap, None)
            }
        ),
        cons(
            sym("customs"),
            xa_obj_wasm_dwarf_customs(
                nth(2, types),
                all_nms,
                dbg_rows,
                dbg_lmaps,
                nimp,
                tail(r0),
                tail(r1),
                remap,
                dbg,
                cmod,
                mc6.get("dbg-vmaps")
            )
        )
    ];
    let out_bytes = xa_obj_wasm_emit(spec);
    if al_truthy(&(check_p)) {
        xa_be_wasm_verify_ir_mod(ufns, out_bytes, mc6);
    }
    out_bytes
}

/// Compatibility wrapper over `xa-be-wasm-compile-mod-opts-v` with `check-p = nil`.
// !caps: (!fs-ro !exec !try)
pub fn xa_be_wasm_compile_mod_opts(cmod: Val, lmod: Val, top_fn: Val, fn_lbl_map: Val, data_map: Val, lib_p: Val, lib_pfx: Val, exps: Val, exts: Val, tgt_desc: Val, nursery_bytes: Val, shake_p: Val) -> Val {
    xa_be_wasm_compile_mod_opts_v(cmod, lmod, top_fn, fn_lbl_map, data_map, lib_p, lib_pfx, exps, exts, tgt_desc, nursery_bytes, shake_p, None)
}

/// Default-shaking wrapper over `xa-be-wasm-compile-mod-opts` for existing callers.
// !caps: (!fs-ro !exec !try)
pub fn xa_be_wasm_compile_mod(cmod: Val, lmod: Val, top_fn: Val, fn_lbl_map: Val, data_map: Val, lib_p: Val, lib_pfx: Val, exps: Val, exts: Val, tgt_desc: Val, nursery_bytes: Val) -> Val {
    xa_be_wasm_compile_mod_opts(cmod, lmod, top_fn, fn_lbl_map, data_map, lib_p, lib_pfx, exps, exts, tgt_desc, nursery_bytes, true)
}

/// Encoder import entries with interned type indices.
pub fn xa_be_wasm_import_types(imps: Val, mc: Val, acc: Val) -> Val {
    if imps.is_none() {
        cons(reverse(acc), mc)
    } else {
        let i = head(imps);
        let tr = xa_be_wasm_type_idx(nth(2, i), nth(3, i), mc);
        xa_be_wasm_import_types(tail(imps), tail(tr), cons(vec![nth(0, i), nth(1, i), head(tr)], acc))
    }
}

/// Debug names for imported functions.
pub fn xa_be_wasm_import_names(imps: Val, acc: Val) -> Val {
    if imps.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_import_names(tail(imps), cons(concat("import:", nth(1, head(imps))), acc))
    }
}

/// List base, base+1, ..., base+n-1.
pub fn xa_be_wasm_iota_from(base: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        reverse(acc)
    } else {
        xa_be_wasm_iota_from(al_wrap((base + 1)), al_wrap((n - 1)), cons(base, acc))
    }
}

/// AIR fixture for linear fallthrough, two arms to one block with different arguments, and compact loop dispatch.
pub fn xa_be_wasm_cfg_fixture() -> Val {
    vec![
        sym("air-module"),
        sym("wasmcfg"),
        vec![
            sym("func"),
            sym("forward"),
            vec![vec![sym("flag"), sym("b1")], vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("block"),
                sym("entry"),
                vec![vec![sym("flag"), sym("b1")], vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                vec![
                    sym("br"),
                    sym("flag"),
                    vec![sym("join"), sym("x"), sym("y")],
                    vec![sym("join"), sym("y"), sym("x")]
                ]
            ],
            vec![
                sym("block"),
                sym("join"),
                vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
                vec![sym("jump"), vec![sym("exit"), sym("a"), sym("b")]]
            ],
            vec![
                sym("block"),
                sym("exit"),
                vec![vec![sym("c"), sym("i64")], vec![sym("d"), sym("i64")]],
                vec![sym("="), vec![sym("r"), sym("i64")], vec![sym("l.sub"), sym("c"), sym("d")]],
                vec![sym("ret"), sym("r")]
            ]
        ],
        vec![
            sym("func"),
            sym("dispatch"),
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), vec![sym("effects"), sym("div")], vec![sym("caps")]],
            vec![
                sym("block"),
                sym("entry"),
                vec![vec![sym("n"), sym("i64")]],
                vec![sym("="), vec![sym("negative"), sym("b1")], vec![sym("l.lt"), sym("n"), vec![sym("i"), 0]]],
                vec![sym("br"), sym("negative"), vec![sym("special"), sym("n")], vec![sym("prefix"), sym("n")]]
            ],
            vec![
                sym("block"),
                sym("prefix"),
                vec![vec![sym("normal"), sym("i64")]],
                vec![sym("jump"), vec![sym("head"), sym("normal"), vec![sym("i"), 7], vec![sym("i"), 3]]]
            ],
            vec![
                sym("block"),
                sym("special"),
                vec![vec![sym("neg"), sym("i64")]],
                vec![sym("jump"), vec![sym("head"), sym("neg"), vec![sym("i"), 9], vec![sym("i"), 3]]]
            ],
            vec![
                sym("block"),
                sym("head"),
                vec![vec![sym("left"), sym("i64")], vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                vec![sym("="), vec![sym("ready"), sym("b1")], vec![sym("l.le"), sym("left"), vec![sym("i"), 0]]],
                vec![
                    sym("br"),
                    sym("ready"),
                    vec![sym("exit"), sym("x"), sym("y")],
                    vec![sym("dec"), sym("left"), sym("x"), sym("y")]
                ]
            ],
            vec![
                sym("block"),
                sym("dec"),
                vec![vec![sym("remain"), sym("i64")], vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
                vec![
                    sym("switch"),
                    sym("remain"),
                    vec![vec![sym("i"), 1], vec![sym("one"), sym("a"), sym("b")]],
                    vec![sym("default"), vec![sym("again"), sym("remain"), sym("a"), sym("b")]]
                ]
            ],
            vec![
                sym("block"),
                sym("one"),
                vec![vec![sym("u"), sym("i64")], vec![sym("v"), sym("i64")]],
                vec![sym("jump"), vec![sym("exit"), sym("u"), sym("v")]]
            ],
            vec![
                sym("block"),
                sym("again"),
                vec![vec![sym("k"), sym("i64")], vec![sym("p"), sym("i64")], vec![sym("q"), sym("i64")]],
                vec![sym("="), vec![sym("less"), sym("i64")], vec![sym("l.sub"), sym("k"), vec![sym("i"), 1]]],
                vec![sym("jump"), vec![sym("head"), sym("less"), sym("q"), sym("p")]]
            ],
            vec![
                sym("block"),
                sym("exit"),
                vec![vec![sym("c"), sym("i64")], vec![sym("d"), sym("i64")]],
                vec![sym("="), vec![sym("r"), sym("i64")], vec![sym("l.sub"), sym("c"), sym("d")]],
                vec![sym("ret"), sym("r")]
            ]
        ],
        vec![
            sym("func"),
            sym("entry_loop"),
            vec![vec![sym("n"), sym("i64")], vec![sym("s"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), vec![sym("effects"), sym("div")], vec![sym("caps")]],
            vec![
                sym("block"),
                sym("entry"),
                vec![vec![sym("n"), sym("i64")], vec![sym("s"), sym("i64")]],
                vec![sym("="), vec![sym("ready"), sym("b1")], vec![sym("l.le"), sym("n"), vec![sym("i"), 0]]],
                vec![sym("br"), sym("ready"), vec![sym("exit"), sym("s")], vec![sym("step"), sym("n"), sym("s")]]
            ],
            vec![
                sym("block"),
                sym("step"),
                vec![vec![sym("k"), sym("i64")], vec![sym("a"), sym("i64")]],
                vec![sym("="), vec![sym("less"), sym("i64")], vec![sym("l.sub"), sym("k"), vec![sym("i"), 1]]],
                vec![sym("="), vec![sym("sum"), sym("i64")], vec![sym("l.add"), sym("a"), sym("k")]],
                vec![sym("jump"), vec![sym("entry"), sym("less"), sym("sum")]]
            ],
            vec![sym("block"), sym("exit"), vec![vec![sym("r"), sym("i64")]], vec![sym("ret"), sym("r")]]
        ]
    ]
}

/// Lower a verified nonallocating fixture and check how many structured labels and dispatch cases it needs.
pub fn xa_be_wasm_opt_fixture_fn(fn_: Val, type_i: Val, expect_labels: Val, expect_dispatch: Val) -> Val {
    let mc = map_put(HashMap::new(), "nogc", HashMap::new());
    let fx = xa_be_wasm_mk_fx(fn_, None, None, None, mc);
    let r = xa_be_wasm_emit_body(fn_, fx, mc);
    let pv = xa_be_wasm_param_vts(xa_air_fn_params(fn_), None);
    let pp = xa_obj_wasm_pp_body(reverse(head(r)), xa_list_len(pv), reverse(fx.get("ltypes")), vec![126], 0);
    if (al_eq(fx.get("nlabels"), expect_labels) && (fx.get("dispatch-depths") == expect_dispatch)) {
        vec![type_i, nth(2, pp), xa_obj_wasm_pp_fix(nth(0, pp), HashMap::new(), nth(3, pp), None)]
    } else {
        panic!("{}", concat("wasm cfg fixture: incorrect label plan for ", xa_air_fn_name(fn_)));
    }
}

/// Check zero runs below and at the split threshold, plus direct execution of structured edges in the engine.
pub fn xa_be_wasm_opt_fixture_bytes() -> Val {
    let parsed = xa_air_parse_mod(xa_be_wasm_cfg_fixture());
    let m = (if al_truthy(&(xa_air_err_p(parsed))) { panic!("{}", tail(parsed)) } else { tail(parsed) });
    let check = xa_air_verify_mod_opts(m, true);
    let fs = if al_truthy(&(head(check))) {
        xa_air_mod_funcs(m)
    } else {
        panic!("{}", xa_air_drv_join_errs(nth(1, check), ""))
    };
    let short = cons(5, xa_be_wasm_repeat(0, 15, vec![9]));
    let data = vec![0, 0];
    let long = xa_append_fast(short, xa_be_wasm_repeat(0, 16, vec![7]));
    let bs = xa_append_fast(data, xa_append_fast(long, vec![0, 0, 0]));
    let segments = xa_be_wasm_segments(bs, 4096);
    let limited = xa_be_wasm_segments_loop(bs, 4096, None, 0, 0, 1, None);
    if (!((segments == vec![vec![4098, short], vec![4131, vec![7]]]) &&
        (limited == vec![vec![4098, long]]))) {
        panic!("{}", "wasm zero-run fixture: unexpected segment offsets, bytes or count");
    } else {
        xa_obj_wasm_emit(
            vec![
                cons(
                    sym("types"),
                    vec![
                        vec![vec![127, 126, 126], vec![126]],
                        vec![vec![126], vec![126]],
                        vec![vec![126, 126], vec![126]]
                    ]
                ),
                cons(
                    sym("funcs"),
                    vec![
                        xa_be_wasm_opt_fixture_fn(nth(0, fs), 0, 0, None),
                        xa_be_wasm_opt_fixture_fn(nth(1, fs), 1, 5, None),
                        xa_be_wasm_opt_fixture_fn(nth(2, fs), 2, 1, None)
                    ]
                ),
                cons(sym("memory"), vec![1, 1]),
                cons(sym("datas"), segments),
                cons(sym("globals"), xa_be_wasm_globals(61440, 0, 0, HashMap::new())),
                cons(
                    sym("exports"),
                    vec![vec!["forward", 0, 0], vec!["dispatch", 0, 1], vec!["entry_loop", 0, 2], vec!["memory", 2, 0]]
                )
            ]
        )
    }
}

/// Write the optimizer fixture from the test driver, which validates and runs it in a Wasm engine.
// !caps: (!io !fs)
pub fn xa_be_wasm_opt_selftest_cli() -> Val {
    let av = xa_obj_cli_after_dd(sys_argv());
    xa_obj_write_file(head(av), xa_be_wasm_opt_fixture_bytes());
    0
}

/// The six 128-bit lane shapes of the SIMD128 fixture, in slot-group order.
pub fn xa_be_wasm_simd_fx_tys() -> Val {
    vec![
        vec![sym("vec"), sym("i8"), 16],
        vec![sym("vec"), sym("i16"), 8],
        vec![sym("vec"), sym("i32"), 4],
        vec![sym("vec"), sym("i64"), 2],
        vec![sym("vec"), sym("f32"), 4],
        vec![sym("vec"), sym("f64"), 2]
    ]
}

/// Fixture SSA name `<pfx><t>_<k>` for type group t and item k.
pub fn xa_be_wasm_simd_fx_nm(pfx: Val, t: Val, k: Val) -> Val {
    string_to_symbol(concat(pfx, concat(t.to_string(), concat("_", k.to_string()))))
}

/// Store a scalar fixture result r of element type ety in slot (integers sign-extended to i64 first).
pub fn xa_be_wasm_simd_fx_sstore(r: Val, ety: Val, t: Val, k: Val, slot: Val, acc: Val) -> Val {
    if ((ety == "f32") || (ety == "f64")) {
        cons(
            vec![
                sym("l.store"),
                vec![sym("type"), string_to_symbol(ety)],
                sym("po"),
                vec![sym("i"), al_wrap((16 * slot))],
                r
            ],
            acc
        )
    } else {
        let x = xa_be_wasm_simd_fx_nm("x", t, k);
        let __th_1 = acc;
        let __th_2 = cons(
            vec![sym("="), vec![x, sym("i64")], vec![sym("l.sext"), vec![sym("type"), sym("i64")], r]],
            __th_1
        );
        cons(
            vec![
                sym("l.store"),
                vec![sym("type"), sym("i64")],
                sym("po"),
                vec![sym("i"), al_wrap((16 * slot))],
                x
            ],
            __th_2
        )
    }
}

/// Binary ops of one lane shape (slots 16t .. 16t+9), then fma (16t+10, integer lanes or host-fma float lanes).
pub fn xa_be_wasm_simd_fx_bins(t: Val, vty: Val, ops: Val, k: Val, acc: Val) -> Val {
    if ops.is_none() {
        let f = xa_be_wasm_simd_fx_nm("r", t, k);
        let a = xa_be_wasm_simd_fx_nm("a", t, 0);
        let __th_1 = acc;
        let __th_2 = cons(
            vec![
                sym("="),
                vec![f, vty],
                vec![sym("v.fma"), a, xa_be_wasm_simd_fx_nm("a", t, 1), xa_be_wasm_simd_fx_nm("a", t, 2)]
            ],
            __th_1
        );
        cons(
            vec![
                sym("v.store"),
                vec![sym("type"), vty],
                sym("po"),
                vec![sym("i"), al_wrap((16 * al_wrap((al_wrap((16 * t)) + k))))],
                f
            ],
            __th_2
        )
    } else {
        let r = xa_be_wasm_simd_fx_nm("r", t, k);
        xa_be_wasm_simd_fx_bins(t, vty, tail(ops), al_wrap((k + 1)), {
            let __th_1 = acc;
            let __th_2 = cons(
                vec![
                    sym("="),
                    vec![r, vty],
                    vec![head(ops), xa_be_wasm_simd_fx_nm("a", t, 0), xa_be_wasm_simd_fx_nm("a", t, 1)]
                ],
                __th_1
            );
            cons(
                vec![
                    sym("v.store"),
                    vec![sym("type"), vty],
                    sym("po"),
                    vec![sym("i"), al_wrap((16 * al_wrap((al_wrap((16 * t)) + k))))],
                    r
                ],
                __th_2
            )
        })
    }
}

/// Lane-shape group t: loads, binary ops and fma, movemask (16t+11), reduce add/min/max (16t+12..14) and the last
/// lane's extract (16t+15).
pub fn xa_be_wasm_simd_fx_group(t: Val, vty: Val, acc: Val) -> Val {
    let ety = (nth(1, vty)).to_string();
    let ty = vec![sym("type"), vty];
    let a = xa_be_wasm_simd_fx_nm("a", t, 0);
    let a0 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("="), vec![a, vty], vec![sym("v.load"), ty, sym("pa"), vec![sym("i"), 0]]], __th_1);
        let __th_3 = cons(
            vec![
                sym("="),
                vec![xa_be_wasm_simd_fx_nm("a", t, 1), vty],
                vec![sym("v.load"), ty, sym("pa"), vec![sym("i"), 16]]
            ],
            __th_2
        );
        cons(
            vec![
                sym("="),
                vec![xa_be_wasm_simd_fx_nm("a", t, 2), vty],
                vec![sym("v.load"), ty, sym("pa"), vec![sym("i"), 32]]
            ],
            __th_3
        )
    };
    let a1 = xa_be_wasm_simd_fx_bins(t, vty, vec![
        sym("v.add"),
        sym("v.sub"),
        sym("v.mul"),
        sym("v.min"),
        sym("v.max"),
        sym("v.cmpeq"),
        sym("v.cmpgt"),
        sym("v.and"),
        sym("v.or"),
        sym("v.xor")
    ], 0, a0);
    let m = xa_be_wasm_simd_fx_nm("m", t, 0);
    let a2 = {
        let __th_1 = a1;
        let __th_2 = cons(vec![sym("="), vec![m, sym("i64")], vec![sym("v.movemask"), ty, a]], __th_1);
        cons(
            vec![
                sym("l.store"),
                vec![sym("type"), sym("i64")],
                sym("po"),
                vec![sym("i"), al_wrap((16 * al_wrap((al_wrap((16 * t)) + 11))))],
                m
            ],
            __th_2
        )
    };
    let a3 = xa_be_wasm_simd_fx_reds(t, vty, a, vec![sym("add"), sym("min"), sym("max")], 12, a2);
    let e = xa_be_wasm_simd_fx_nm("e", t, 0);
    let a4 = cons(
        vec![
            sym("="),
            vec![e, nth(1, vty)],
            vec![
                sym("v.extract"),
                vec![sym("type"), nth(1, vty)],
                a,
                vec![sym("i"), al_wrap((nth(2, vty) - 1))]
            ]
        ],
        a3
    );
    xa_be_wasm_simd_fx_sstore(e, ety, t, 99, al_wrap((al_wrap((16 * t)) + 15)), a4)
}

/// v.reduce of vector a with each reduction in rops, results in consecutive slots from 16t + k.
pub fn xa_be_wasm_simd_fx_reds(t: Val, vty: Val, a: Val, rops: Val, k: Val, acc: Val) -> Val {
    if rops.is_none() {
        acc
    } else {
        let r = xa_be_wasm_simd_fx_nm("q", t, k);
        xa_be_wasm_simd_fx_reds(t, vty, a, tail(rops), al_wrap((k + 1)), xa_be_wasm_simd_fx_sstore(r, (nth(1, vty)).to_string(), t, k, (if (k < 20) { al_wrap((al_wrap((16 * t)) + k)) } else { al_wrap((96 + k)) }), cons(
            vec![
                sym("="),
                vec![r, nth(1, vty)],
                vec![sym("v.reduce"), vec![sym("sym"), head(rops)], vec![sym("type"), vty], a]
            ],
            acc
        )))
    }
}

/// Slots 96..: broadcast of a loaded scalar (96+t) and of an immediate (102+t), the two widenings (110, 111) and
/// integer reduce mul/and/or/xor plus float reduce mul (k 20.. maps to slot 96 + k).
pub fn xa_be_wasm_simd_fx_misc(tys: Val, t: Val, acc: Val) -> Val {
    if tys.is_none() {
        let __th_1 = acc;
        let __th_2 = xa_be_wasm_simd_fx_widen(2, 3, 110, __th_1);
        xa_be_wasm_simd_fx_widen(4, 5, 111, __th_2)
    } else {
        let vty = head(tys);
        let ety = nth(1, vty);
        let fl = (al_eq(ety, sym("f32")) || al_eq(ety, sym("f64")));
        let s = xa_be_wasm_simd_fx_nm("s", t, 0);
        let b = xa_be_wasm_simd_fx_nm("b", t, 0);
        let c = xa_be_wasm_simd_fx_nm("b", t, 1);
        let sty = (if al_truthy(&(fl)) { ety } else { sym("i64") });
        let __th_1 = {
            let __th_1 = acc;
            let __th_2 = cons(
                vec![
                    sym("="),
                    vec![s, sty],
                    vec![sym("l.load"), vec![sym("type"), sty], sym("pa"), vec![sym("i"), 0]]
                ],
                __th_1
            );
            let __th_3 = cons(vec![sym("="), vec![b, vty], vec![sym("v.broadcast"), vec![sym("type"), vty], s]], __th_2);
            let __th_4 = cons(
                vec![
                    sym("v.store"),
                    vec![sym("type"), vty],
                    sym("po"),
                    vec![sym("i"), al_wrap((16 * al_wrap((96 + t))))],
                    b
                ],
                __th_3
            );
            let __th_5 = cons(
                vec![
                    sym("="),
                    vec![c, vty],
                    vec![
                        sym("v.broadcast"),
                        vec![sym("type"), vty],
                        (if al_truthy(&(fl)) { vec![sym("f"), 3] } else { vec![sym("i"), -5] })
                    ]
                ],
                __th_4
            );
            cons(
                vec![
                    sym("v.store"),
                    vec![sym("type"), vty],
                    sym("po"),
                    vec![sym("i"), al_wrap((16 * al_wrap((102 + t))))],
                    c
                ],
                __th_5
            )
        };
        let __th_2 = xa_be_wasm_simd_fx_reds(t, vty, xa_be_wasm_simd_fx_nm("a", t, 0), if al_truthy(&(fl)) {
            vec![sym("mul")]
        } else {
            vec![sym("mul"), sym("and"), sym("or"), sym("xor")]
        }, al_wrap((20 + al_wrap((4 * t)))), __th_1);
        xa_be_wasm_simd_fx_misc(tail(tys), al_wrap((t + 1)), __th_2)
    }
}

/// v.widen of group ts's vector a into group td's lane shape, stored in slot.
pub fn xa_be_wasm_simd_fx_widen(ts: Val, td: Val, slot: Val, acc: Val) -> Val {
    let w = xa_be_wasm_simd_fx_nm("w", ts, 0);
    let vty = nth(td, xa_be_wasm_simd_fx_tys());
    let __th_1 = acc;
    let __th_2 = cons(
        vec![
            sym("="),
            vec![w, vty],
            vec![sym("v.widen"), vec![sym("type"), vty], xa_be_wasm_simd_fx_nm("a", ts, 0)]
        ],
        __th_1
    );
    cons(
        vec![sym("v.store"), vec![sym("type"), vty], sym("po"), vec![sym("i"), al_wrap((16 * slot))], w],
        __th_2
    )
}

/// Walk the six lane-shape groups for xa-be-wasm-simd-fixture.
pub fn xa_be_wasm_simd_fx_groups(tys: Val, t: Val, acc: Val) -> Val {
    if tys.is_none() {
        acc
    } else {
        xa_be_wasm_simd_fx_groups(tail(tys), al_wrap((t + 1)), xa_be_wasm_simd_fx_group(t, head(tys), acc))
    }
}

/// Distinct source/destination offsets expose wrong address folding on either SIMD memory instruction.
pub fn xa_be_wasm_simd_copy_cases() -> Val {
    vec![
        vec![sym("simd_copy"), 16, 32],
        vec![sym("simd_copy_zero"), 0, 16],
        vec![sym("simd_copy_neg"), -16, 0],
        vec![sym("simd_copy_wide"), 4097, 4113],
        vec![sym("simd_copy_limit"), 4096, 4112]
    ]
}

/// Emit one checked copy per offset pair, including both immediate fallback paths.
pub fn xa_be_wasm_simd_copy_fns(cases: Val, acc: Val) -> Val {
    if cases.is_none() {
        reverse(acc)
    } else {
        let c = head(cases);
        xa_be_wasm_simd_copy_fns(tail(cases), cons(
            vec![
                sym("func"),
                head(c),
                vec![vec![sym("base"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), vec![sym("effects"), sym("read"), sym("write")]],
                vec![
                    sym("block"),
                    sym("entry"),
                    vec![vec![sym("base"), sym("i64")]],
                    vec![sym("="), vec![sym("ptr"), sym("ptr")], vec![sym("l.i64.to.ptr"), sym("base")]],
                    vec![
                        sym("="),
                        vec![sym("x"), vec![sym("vec"), sym("i32"), 4]],
                        vec![
                            sym("v.load"),
                            vec![sym("type"), vec![sym("vec"), sym("i32"), 4]],
                            sym("ptr"),
                            vec![sym("i"), nth(1, c)]
                        ]
                    ],
                    vec![
                        sym("v.store"),
                        vec![sym("type"), vec![sym("vec"), sym("i32"), 4]],
                        sym("ptr"),
                        vec![sym("i"), nth(2, c)],
                        sym("x")
                    ],
                    vec![sym("ret"), vec![sym("i"), 1]]
                ]
            ],
            acc
        ))
    }
}

/// Return the wrapped product on success or 1 on overflow (not a multiple of 8).
pub fn xa_be_wasm_simd_fx_mul8() -> Val {
    vec![
        sym("func"),
        sym("mul8_overflow"),
        vec![vec![sym("x"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![
            sym("block"),
            sym("entry"),
            vec![vec![sym("x"), sym("i64")]],
            vec![
                sym("="),
                vec![vec![sym("p"), sym("i64")], vec![sym("ov"), sym("b1")]],
                vec![sym("l.mul.ovf"), sym("x"), vec![sym("i"), 8]]
            ],
            vec![sym("br"), sym("ov"), sym("overflow"), sym("ok")]
        ],
        vec![sym("block"), sym("overflow"), None, vec![sym("ret"), vec![sym("i"), 1]]],
        vec![sym("block"), sym("ok"), None, vec![sym("ret"), sym("p")]]
    ]
}

/// The SIMD128 fixture covers every lowered v.* op plus checked copies at the memarg folding boundaries.
pub fn xa_be_wasm_simd_fixture() -> Val {
    let pre = vec![
        vec![sym("="), vec![sym("pa"), sym("ptr")], vec![sym("l.i64.to.ptr"), vec![sym("i"), 4096]]],
        vec![sym("="), vec![sym("po"), sym("ptr")], vec![sym("l.i64.to.ptr"), vec![sym("i"), 8192]]]
    ];
    let body = xa_be_wasm_simd_fx_misc(xa_be_wasm_simd_fx_tys(), 0, xa_be_wasm_simd_fx_groups(xa_be_wasm_simd_fx_tys(), 0, reverse(pre)));
    cons(
        sym("air-module"),
        cons(
            sym("wasmsimd"),
            cons(
                vec![sym("attrs"), sym("privileged")],
                cons(
                    vec![
                        sym("func"),
                        sym("simd_run"),
                        None,
                        sym("->"),
                        vec![sym("i64")],
                        vec![sym("attrs"), vec![sym("effects"), sym("read"), sym("write")]],
                        append(
                            vec![sym("block"), sym("entry"), None],
                            reverse(cons(vec![sym("ret"), vec![sym("i"), 0]], body))
                        )
                    ],
                    append(
                        xa_be_wasm_simd_copy_fns(xa_be_wasm_simd_copy_cases(), None),
                        vec![xa_be_wasm_simd_fx_mul8()]
                    )
                )
            )
        )
    )
}

/// Encode a fixture function with an identity map for its calls into the shared check stub or host.
pub fn xa_be_wasm_simd_fn(fn_: Val, ty: Val, np: Val, mc: Val) -> Val {
    let fx = xa_be_wasm_mk_fx(fn_, None, None, None, mc);
    let r = xa_be_wasm_emit_body(fn_, fx, mc);
    let pp = xa_obj_wasm_pp_body(reverse(head(r)), np, reverse(fx.get("ltypes")), vec![126], 0);
    vec![
        ty,
        nth(2, pp),
        xa_obj_wasm_pp_fix(nth(0, pp), xa_obj_wasm_pp_imp_map(0, 4, HashMap::new()), nth(3, pp), None)
    ]
}

/// Append the copies and signed-overflow probe with matching export indices after the SIMD op matrix.
pub fn xa_be_wasm_simd_copy_encode(fs: Val, cases: Val, i: Val, mc: Val, bodies: Val, exports: Val) -> Val {
    if cases.is_none() {
        cons(
            reverse(cons(xa_be_wasm_simd_fn(head(fs), 4, 1, mc), bodies)),
            reverse(cons(vec!["mul8_overflow", 0, i], exports))
        )
    } else {
        xa_be_wasm_simd_copy_encode(tail(fs), tail(cases), al_wrap((i + 1)), mc, cons(xa_be_wasm_simd_fn(head(fs), 4, 1, mc), bodies), cons(vec![head(head(cases)).to_string(), 0, i], exports))
    }
}

/// Lower the SIMD128 opcode fixture with host.trap and separate f64/f32 signatures of host.fma.
/// These host stubs exercise lane assembly, not the precision of the production soft helpers.
pub fn xa_be_wasm_simd_fixture_bytes() -> Val {
    let parsed = xa_air_parse_mod(xa_be_wasm_simd_fixture());
    let m = (if al_truthy(&(xa_air_err_p(parsed))) { panic!("{}", tail(parsed)) } else { tail(parsed) });
    let check = xa_air_verify_mod_opts(m, true);
    let fs = if al_truthy(&(head(check))) {
        xa_air_mod_funcs(m)
    } else {
        panic!("{}", xa_air_drv_join_errs(nth(1, check), ""))
    };
    let infos = map_put(map_put(map_put(map_put(HashMap::new(), "rt_fma_soft_f64", vec![1]), "rt_fma_soft_f32", vec![2]), "rt_wasm_oob_trap", vec![0]), "__wasm_chk16_off", vec![3]);
    let mc = map_put(map_put(HashMap::new(), "nogc", HashMap::new()), "fns", infos);
    let chk = nth(1, xa_be_wasm_stub_body("__wasm_chk16_off", mc));
    let copies = xa_be_wasm_simd_copy_encode(tail(fs), xa_be_wasm_simd_copy_cases(), 5, mc, vec![xa_be_wasm_simd_fn(head(fs), 0, 0, mc), vec![3, None, reverse(chk)]], vec![vec!["simd_run", 0, 4], vec!["memory", 2, 0]]);
    xa_obj_wasm_emit(
        vec![
            cons(
                sym("types"),
                vec![
                    vec![None, vec![126]],
                    vec![vec![124, 124, 124], vec![124]],
                    vec![None, None],
                    vec![vec![126, 126], vec![127]],
                    vec![vec![126], vec![126]],
                    vec![vec![125, 125, 125], vec![125]]
                ]
            ),
            cons(sym("imports"), vec![vec!["host", "trap", 2], vec!["host", "fma", 1], vec!["host", "fma", 5]]),
            cons(sym("funcs"), head(copies)),
            cons(sym("memory"), vec![1, 1]),
            cons(sym("globals"), xa_be_wasm_globals(61440, 0, 0, HashMap::new())),
            cons(sym("exports"), tail(copies))
        ]
    )
}

/// Write the SIMD128 fixture from the test driver (`--call xa-be-wasm-simd-selftest-cli -- OUT.wasm`).
// !caps: (!io !fs)
pub fn xa_be_wasm_simd_selftest_cli() -> Val {
    let av = xa_obj_cli_after_dd(sys_argv());
    xa_obj_write_file(head(av), xa_be_wasm_simd_fixture_bytes());
    0
}

/// Mutable i64 global declaration with constant initial value v.
pub fn xa_be_wasm_g64(v: Val) -> Val {
    vec![126, true, reverse(xa_obj_wasm_i64_const(v, None))]
}

/// Mutable i32 global declaration with constant initial value v.
pub fn xa_be_wasm_g32(v: Val) -> Val {
    vec![127, true, reverse(xa_obj_wasm_i32_const(v, None))]
}

/// Global declarations (indices match xa-be-wasm-g-*).
pub fn xa_be_wasm_globals(memlim: Val, ffi_base: Val, ffi_limit: Val, mc: Val) -> Val {
    vec![
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(xa_be_wasm_shadow_hi(mc)),
        xa_be_wasm_g64(0),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(memlim),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(ffi_base),
        xa_be_wasm_g64(ffi_limit),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64((memlim - 1)),
        xa_be_wasm_g64((memlim - 2)),
        xa_be_wasm_g64((memlim - 4)),
        xa_be_wasm_g64((memlim - 8)),
        xa_be_wasm_g64((memlim - 16)),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(0)
    ]
}

