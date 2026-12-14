// [Alien pure view (rust) | 196 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// List of x86-64 register names, labels, or symbol strings.
pub type XaBeX64StrList = Vec<String>;

/// List of 64-bit integer register IDs, offsets, or immediates for x86-64 codegen.
pub type XaBeX64I64List = Vec<i64>;

/// Pair of 64-bit integers representing x86-64 offsets, bounds, or register pairs.
pub type XaBeX64I64Pair = (i64, i64);

/// Map from integer vreg or slot indices to 64-bit stack frame offsets.
pub type XaBeX64SlotMap = HashMap<i64, i64>;

/// Association list pairing physical register names with saved stack offsets.
pub type XaBeX64RegOffList = Vec<(String, i64)>;

/// Generic association list mapping keys of type `k` to values of type `v`.
pub type XaBeX64Alist<K, V> = Vec<(K, V)>;

/// Check whether a signed integer fits in Alien's 61-bit tagged fixnum range
/// ([-2^60, 2^60 - 1]) so immediate constants can avoid heap bigint boxing.
pub fn xa_be_x64_fixnum_fits(n: Val) -> Val {
    ((n >= -1152921504606846976) && (n <= 1152921504606846975))
}

/// Check whether a signed integer fits in x86-64's sign-extended imm32/disp32
/// encoding window ([-2^31, 2^31 - 1]) for compact ALU and memory forms.
pub fn xa_be_x64_i32_fits(n: Val) -> Val {
    ((n >= -2147483648) && (n <= 2147483647))
}

/// Round a non-negative byte size up to the next multiple of the alignment
/// boundary for stack frames, SIMD spill slots, and static data objects.
pub fn xa_be_x64_align_up(n: i64, align: i64) -> i64 {
    if ((align <= 1) || (n <= 0)) {
        if (n < 0) {
            0
        } else {
            n
        }
    } else {
        let rem = al_mod(n, align);
        if (rem == 0) {
            n
        } else {
            al_wrap((n + al_wrap((align - rem))))
        }
    }
}

/// Return the larger of two fixnums; used when sizing per-function staging slots.
pub fn xa_be_x64_max2(a: i64, b: i64) -> i64 {
    if (a >= b) {
        a
    } else {
        b
    }
}

/// Structural membership predicate over a list; used to avoid forbidden scratch
/// registers when picking temporary GPRs or XMM registers.
pub fn xa_be_x64_in_list_p<A>(x: A, xs: Vec<A>) -> bool {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xa_be_x64_in_list_p(x, tail(xs))
    }
}

/// Tail-recursive accumulator that joins diagnostic items with "; " separators.
pub fn xa_be_x64_join_errs_loop(errs: Val, acc: Val) -> Val {
    if errs.is_none() {
        acc
    } else if pairp(errs) {
        let s = (if stringp(head(errs)) { head(errs) } else { format_sexp(head(errs)) });
        xa_be_x64_join_errs_loop(tail(errs), (if (acc == "") { s } else { xa_cat3(acc, "; ", s) }))
    } else {
        if stringp(errs) {
            errs
        } else {
            format_sexp(errs)
        }
    }
}

/// Format a list of verification or checker error objects into one diagnostic string.
pub fn xa_be_x64_join_errs(errs: Val) -> Val {
    xa_be_x64_join_errs_loop(errs, "")
}

/// Convert an ASCII code point for '0'-'9', 'a'-'f', or 'A'-'F' to 0..15, or -1.
pub fn xa_be_x64_hex_digit(cc: i64) -> i64 {
    if ((cc >= 48) && (cc <= 57)) {
        al_wrap((cc - 48))
    } else if ((cc >= 97) && (cc <= 102)) {
        al_wrap((10 + al_wrap((cc - 97))))
    } else if ((cc >= 65) && (cc <= 70)) {
        al_wrap((10 + al_wrap((cc - 65))))
    } else {
        -1
    }
}

/// Tail-recursively parse hexadecimal digits into an unsigned integer accumulator.
pub fn xa_be_x64_parse_hex_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let d = xa_be_x64_hex_digit(al_at(s, i));
        if (d < 0) {
            acc
        } else {
            xa_be_x64_parse_hex_loop(s, al_wrap((i + 1)), n, ((acc * 16) + d))
        }
    }
}

/// Reinterpret an unsigned 64-bit integer above INT64_MAX as a signed two's-complement i64.
pub fn xa_be_x64_u64_to_i64(u: Val) -> Val {
    if (u > 9223372036854775807) {
        (u - 18446744073709551616i128)
    } else {
        u
    }
}

/// Parse a "0x..." hex float bit-pattern literal into a signed 64-bit bit pattern.
pub fn xa_be_x64_parse_hex_i64(s: Val) -> Val {
    xa_be_x64_u64_to_i64(xa_be_x64_parse_hex_loop(s, 2, s.len(), 0))
}

/// Map symbolic IEEE-754 special float literals (+inf, -inf, nan) to their
/// signed 64-bit bit patterns for static f64 boxing and immediate loads.
pub fn xa_be_x64_float_special_bits(s: Val) -> Val {
    let low = string_downcase(s);
    if ((low == "inf") || (low == "+inf")) {
        9218868437227405312
    } else if (low == "-inf") {
        -4503599627370496
    } else if (low == "nan") {
        9221120237041090560
    } else {
        None
    }
}

/// Push vector elements in reverse index order onto the quote-normalizer work stack.
pub fn xa_be_x64_norm_qval_push_vec(v: Val, i: Val, n: Val, stk: Val) -> Val {
    if (i < 0) {
        stk
    } else {
        xa_be_x64_norm_qval_push_vec(v, al_wrap((i - 1)), n, cons(vec![sym("eval"), al_vec_ref(v, i)], stk))
    }
}

/// Convert a compile-time map literal into an association list for quote serialization.
pub fn xa_be_x64_norm_qval_map_alist<Tk, Tv>(ks: Vec<Tk>, m: HashMap<Tk, Tv>, acc: XaBeX64Alist<Tk, Tv>) -> XaBeX64Alist<Tk, Tv> {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        xa_be_x64_norm_qval_map_alist(tail(ks), m, cons(cons(k, m.get(k)), acc))
    }
}

/// Iterative stack machine that rewrites maps and vectors inside quoted AIR data
/// into tagged __xa_map_lit / __xa_vec_lit lists consumable by xa-cmod-add-quote.
pub fn xa_be_x64_norm_qval_loop(stk: Val, valstk: Val) -> Val {
    if stk.is_none() {
        if pairp(valstk) {
            head(valstk)
        } else {
            None
        }
    } else {
        let cmd = head(stk);
        let rem = tail(stk);
        let tag = head(cmd);
        if al_eq(tag, sym("eval")) {
            let x = nth(1, cmd);
            if mapp(x) {
                let alist = xa_be_x64_norm_qval_map_alist(map_keys(x), x, None);
                xa_be_x64_norm_qval_loop(cons(vec![sym("eval"), alist], cons(vec![sym("mkmap")], rem)), valstk)
            } else if vecp(x) {
                let n = x.len();
                xa_be_x64_norm_qval_loop(xa_be_x64_norm_qval_push_vec(x, al_wrap((n - 1)), n, cons(vec![sym("mkvec"), n], rem)), valstk)
            } else if pairp(x) {
                xa_be_x64_norm_qval_loop(cons(vec![sym("eval"), head(x)], cons(vec![sym("eval"), tail(x)], cons(vec![sym("mkcons")], rem))), valstk)
            } else {
                xa_be_x64_norm_qval_loop(rem, cons(x, valstk))
            }
        } else if al_eq(tag, sym("mkcons")) {
            let d = head(valstk);
            let a = head(tail(valstk));
            xa_be_x64_norm_qval_loop(rem, cons(cons(a, d), tail(tail(valstk))))
        } else if al_eq(tag, sym("mkmap")) {
            xa_be_x64_norm_qval_loop(rem, cons(cons(sym("__xa_map_lit"), head(valstk)), tail(valstk)))
        } else if al_eq(tag, sym("mkvec")) {
            xa_be_x64_norm_qval_take(nth(1, cmd), rem, valstk, None)
        } else {
            xa_be_x64_norm_qval_loop(rem, valstk)
        }
    }
}

/// Pop k normalized elements off the value stack and wrap them in a __xa_vec_lit form.
pub fn xa_be_x64_norm_qval_take(k: Val, rem: Val, valstk: Val, acc: Val) -> Val {
    if (k <= 0) {
        xa_be_x64_norm_qval_loop(rem, cons(cons(sym("__xa_vec_lit"), acc), valstk))
    } else {
        xa_be_x64_norm_qval_take(al_wrap((k - 1)), rem, tail(valstk), cons(head(valstk), acc))
    }
}

/// Normalize a quoted constant datum (pairs, vectors, maps) for module quote interning.
pub fn xa_be_x64_norm_qval(x: Val) -> Val {
    xa_be_x64_norm_qval_loop(vec![vec![sym("eval"), x]], None)
}

/// Resolve an AIR function name to its x86-64 code label, defaulting to "xfn_<name>".
pub fn xa_be_x64_fn_lbl(fname: Val, fn_lbl_map: Val) -> Val {
    let h = (if fn_lbl_map.is_none() { None } else { fn_lbl_map.get(fname) });
    if h.is_none() {
        concat("xfn_", fname)
    } else {
        nth(0, h)
    }
}

/// Resolve a function or __xa_b_ builtin name to its static closure label, keeping
/// builtin closure lookup immune to user-function label map hijacking.
pub fn xa_be_x64_clo_lbl(fname: Val, fn_lbl_map: Val) -> Val {
    if ((fname.len() >= 7) &&
        ((&fname[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_b_")) {
        let bi = xa_builtin_info((&fname[7..fname.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if (!bi.is_none()) {
            nth(2, bi)
        } else {
            None
        }
    } else {
        let h = (if fn_lbl_map.is_none() { None } else { fn_lbl_map.get(fname) });
        if (!h.is_none()) {
            nth(1, h)
        } else {
            let bi = xa_builtin_info(fname);
            if (!bi.is_none()) {
                nth(2, bi)
            } else {
                concat("xclo_", fname)
            }
        }
    }
}

/// Look up a compiled function's declared fixed arity in the function label table, or -1.
pub fn xa_be_x64_fn_arity(fname: Val, fn_lbl_map: Val) -> Val {
    let h = (if fn_lbl_map.is_none() { None } else { fn_lbl_map.get(fname) });
    if h.is_none() {
        -1
    } else {
        nth(2, h)
    }
}

/// Return all 25 caller-saved x86-64 registers (9 GPRs + 16 XMMs) clobbered
/// across C/runtime ABI calls.
pub fn xa_be_x64_c_clobbers() -> XaBeX64StrList {
    vec![
        "rax",
        "rcx",
        "rdx",
        "rsi",
        "rdi",
        "r8",
        "r9",
        "r10",
        "r11",
        "xmm0",
        "xmm1",
        "xmm2",
        "xmm3",
        "xmm4",
        "xmm5",
        "xmm6",
        "xmm7",
        "xmm8",
        "xmm9",
        "xmm10",
        "xmm11",
        "xmm12",
        "xmm13",
        "xmm14",
        "xmm15"
    ]
}

/// Identify runtime entry points that use the variadic (argc, argv_ptr) ABI
/// instead of fixed SysV argument registers (O(1) char-bucketed dispatch).
pub fn xa_be_x64_rt_variadic_p(rt_name: String) -> bool {
    if ((rt_name.len() < 8) || (!(al_at(rt_name, 3) == 98)) || (!(al_at(rt_name, 4) == 95))) {
        None
    } else {
        match al_at(rt_name, 5) {
            97 => {
                ((rt_name == "rt_b_append") || ((rt_name == "rt_b_apply") || (rt_name == "rt_b_add")))
            }
            101 => {
                (rt_name == "rt_b_error")
            }
            102 => {
                ((rt_name == "rt_b_funcall") || (rt_name == "rt_b_fx_sub_v"))
            }
            108 => {
                (rt_name == "rt_b_list")
            }
            109 => {
                ((rt_name == "rt_b_mul") || (rt_name == "rt_b_map_new"))
            }
            112 => {
                ((rt_name == "rt_b_print") || (rt_name == "rt_b_print_err"))
            }
            115 => {
                ((rt_name == "rt_b_string_append") || (rt_name == "rt_b_sub"))
            }
            118 => {
                (rt_name == "rt_b_vec")
            }
            120 => {
                (
                    (rt_name == "rt_b_xa_jit_sandbox") ||
                    ((rt_name == "rt_b_xa_jit_sandbox_stats") || (rt_name == "rt_b_xa_jit_sandbox_isolated"))
                )
            }
            _ => {
                None
            }
        }
    }
}

/// Classify x86-64 non-allocating FFI runtime helpers: shared portable FFI nogc leaves plus the 3 x86-64 BMI2 leaves.
// local
fn xa_be_x64_ffi_nogc_p(nm: Val) -> Val {
    al_or(
        xa_air_ffi_nogc_p(nm),
        || (
            (nm == "rt_ffi_bmi2_probe") ||
            ((nm == "rt_ffi_leb128_dec_bmi2") || (nm == "rt_ffi_leb128_enc_bmi2"))
        )
    )
}

/// Whitelist runtime routines proven not to trigger GC so call.rt sites can omit
/// safepoint flags and avoid forcing a counted GC frame (O(1) char-bucketed dispatch).
pub fn xa_be_x64_rt_nogc_p(rt_name: String) -> bool {
    if (rt_name.len() < 6) {
        None
    } else if ((rt_name == "rt_w1d_in_nursery") ||
        (rt_name == "rt_w1d_vec_writable") ||
        (rt_name == "rt_w1d_hash_seed") ||
        (rt_name == "rt_err_i32_rng") ||
        (rt_name == "rt_err_u8_rng")) {
        true
    } else if al_truthy(&(xa_be_x64_fpx_soft_nogc_p(rt_name))) {
        true
    } else if al_truthy(&(xa_word_rt_nogc_p(rt_name))) {
        true
    } else if ((al_at(rt_name, 3) == 98) && (al_at(rt_name, 4) == 95)) {
        match al_at(rt_name, 5) {
            98 => {
                (
                    (rt_name == "rt_b_bytes_byte") ||
                    (
                        (rt_name == "rt_b_bytes_u32_at") ||
                        (
                            (rt_name == "rt_b_bytes_find_byte") ||
                            (
                                (rt_name == "rt_b_bytes_find_non_ascii") ||
                                (
                                    (rt_name == "rt_b_bytes_skip_ws") ||
                                    (
                                        (rt_name == "rt_b_bytes_find_html_special") ||
                                        (
                                            (rt_name == "rt_b_bytes_find_byte_in") ||
                                            (
                                                (rt_name == "rt_b_bytes_scan_atom") ||
                                                ((rt_name == "rt_b_bytes_find_json_special") || (rt_name == "rt_b_bytes_skip_json_ws"))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            }
            99 => {
                ((rt_name == "rt_b_char_code") || (rt_name == "rt_b_char_code_at"))
            }
            101 => {
                ((rt_name == "rt_b_eq") || (rt_name == "rt_b_equal"))
            }
            102 => {
                (
                    (rt_name == "rt_b_fx_add") ||
                    (
                        (rt_name == "rt_b_fx_sub") ||
                        (
                            (rt_name == "rt_b_fx_mul") ||
                            (
                                (rt_name == "rt_b_fx_div") ||
                                (
                                    (rt_name == "rt_b_fx_mod") ||
                                    (
                                        (rt_name == "rt_b_fx_lt") ||
                                        (
                                            (rt_name == "rt_b_fx_gt") ||
                                            (
                                                (rt_name == "rt_b_fx_le") ||
                                                (
                                                    (rt_name == "rt_b_fx_ge") ||
                                                    (
                                                        (rt_name == "rt_b_fx_eq") ||
                                                        (
                                                            (rt_name == "rt_b_fxand") ||
                                                            (
                                                                (rt_name == "rt_b_fxor") ||
                                                                (
                                                                    (rt_name == "rt_b_fxxor") ||
                                                                    (
                                                                        (rt_name == "rt_b_fxshl") ||
                                                                        (
                                                                            (rt_name == "rt_b_fxshr") ||
                                                                            (
                                                                                (rt_name == "rt_b_fx_sub_v") ||
                                                                                (
                                                                                    (rt_name == "rt_b_functionp") ||
                                                                                    (
                                                                                        (rt_name == "rt_b_futurep") ||
                                                                                        (
                                                                                            (rt_name == "rt_b_f64p") ||
                                                                                            (
                                                                                                (rt_name == "rt_b_f64_vecp") ||
                                                                                                (
                                                                                                    (rt_name == "rt_b_f32_vecp") ||
                                                                                                    (
                                                                                                        (rt_name == "rt_b_f64_vec_len") ||
                                                                                                        (
                                                                                                            (rt_name == "rt_b_f32_vec_len") ||
                                                                                                            (
                                                                                                                (rt_name == "rt_b_f64_lt") ||
                                                                                                                (
                                                                                                                    (rt_name == "rt_b_f64_gt") ||
                                                                                                                    (
                                                                                                                        (rt_name == "rt_b_f64_eq") ||
                                                                                                                        ((rt_name == "rt_b_f64_vec_sum_u") || (rt_name == "rt_b_f64_vec_dot_u"))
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
            103 => {
                ((rt_name == "rt_b_gt") || (rt_name == "rt_b_ge"))
            }
            105 => {
                (
                    (rt_name == "rt_b_i64_vecp") ||
                    (
                        (rt_name == "rt_b_i32_vecp") ||
                        (
                            (rt_name == "rt_b_i64_vec_len") ||
                            ((rt_name == "rt_b_i32_vec_len") || (rt_name == "rt_b_i32_vec_ref"))
                        )
                    )
                )
            }
            108 => {
                (
                    (rt_name == "rt_b_len") ||
                    ((rt_name == "rt_b_length") || ((rt_name == "rt_b_lt") || (rt_name == "rt_b_le")))
                )
            }
            109 => {
                (
                    (rt_name == "rt_b_map_get") ||
                    (
                        (rt_name == "rt_b_map_has") ||
                        (
                            (rt_name == "rt_b_map_len") ||
                            (
                                (rt_name == "rt_b_mapp") ||
                                (
                                    (rt_name == "rt_b_map_get_raw") ||
                                    (
                                        (rt_name == "rt_b_map_has_raw") ||
                                        (
                                            (rt_name == "rt_b_map_get_sym_raw") ||
                                            (
                                                (rt_name == "rt_b_map_has_sym_raw") ||
                                                ((rt_name == "rt_b_map_get_id_sub") || (rt_name == "rt_b_map_get_str_sub"))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            }
            110 => {
                (
                    (rt_name == "rt_b_null") ||
                    (
                        (rt_name == "rt_b_not") ||
                        ((rt_name == "rt_b_numberp") || ((rt_name == "rt_b_num_eq") || (rt_name == "rt_b_nth")))
                    )
                )
            }
            112 => {
                ((rt_name == "rt_b_pairp") || (rt_name == "rt_b_pidp"))
            }
            114 => {
                (
                    (rt_name == "rt_b_recv_stash_take") ||
                    ((rt_name == "rt_b_recv_stash_put") || (rt_name == "rt_b_recv_deadline"))
                )
            }
            115 => {
                (
                    (rt_name == "rt_b_symbolp") ||
                    (
                        (rt_name == "rt_b_stringp") ||
                        (
                            (rt_name == "rt_b_slicep") ||
                            (
                                (rt_name == "rt_b_string_length") ||
                                (
                                    (rt_name == "rt_b_slice_len") ||
                                    (
                                        (rt_name == "rt_b_string_eq_at") ||
                                        (
                                            (rt_name == "rt_b_string_find") ||
                                            (
                                                (rt_name == "rt_b_slice_ref") ||
                                                (
                                                    (rt_name == "rt_b_slice_eq") ||
                                                    ((rt_name == "rt_b_shm_ring_attach") || (rt_name == "rt_b_shm_ring_close"))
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
            117 => {
                (
                    (rt_name == "rt_b_u8_vecp") ||
                    (
                        (rt_name == "rt_b_u8_vec_len") ||
                        (
                            (rt_name == "rt_b_u8_vec_ref") ||
                            (
                                (rt_name == "rt_b_u8_vec_find") ||
                                ((rt_name == "rt_b_u8_vec_sum") || (rt_name == "rt_b_unix_close"))
                            )
                        )
                    )
                )
            }
            118 => {
                ((rt_name == "rt_b_vecp") || (rt_name == "rt_b_vec_len"))
            }
            _ => {
                None
            }
        }
    } else {
        match al_at(rt_name, 3) {
            97 => {
                (
                    (rt_name == "rt_arena_enter") ||
                    (
                        (rt_name == "rt_arena_exit_mv") ||
                        ((rt_name == "rt_arena_unwind_to") || (rt_name == "rt_arena_unwind_to_depth"))
                    )
                )
            }
            98 => {
                (rt_name == "rt_big_cmp_abs")
            }
            99 => {
                ((rt_name == "rt_cmp") || ((rt_name == "rt_cmp_i") || (rt_name == "rt_crc32c_hw")))
            }
            101 => {
                ((rt_name == "rt_equal_bool") || (rt_name == "rt_el_core"))
            }
            102 => {
                if (rt_name == "rt_f64_unbox") {
                    true
                } else {
                    if (rt_name == "rt_f64_from_i64_u") {
                        true
                    } else {
                        if (rt_name == "rt_f64_both") {
                            true
                        } else {
                            (if (rt_name == "rt_fatal_str") { true } else { xa_be_x64_ffi_nogc_p(rt_name) })
                        }
                    }
                }
            }
            109 => {
                (rt_name == "rt_map_get_str_range")
            }
            114 => {
                ((rt_name == "rt_rem_slot") || (rt_name == "rt_ryu_ent_mv"))
            }
            115 => {
                (
                    (rt_name == "rt_slice_chk") ||
                    (
                        (rt_name == "rt_str_range_eq") ||
                        ((rt_name == "rt_sha256_blocks_shani") || (rt_name == "rt_sha1_blocks_shani"))
                    )
                )
            }
            118 => {
                ((rt_name == "rt_val_to_i64") || (rt_name == "rt_val_to_raw_i64"))
            }
            120 => {
                (
                    (rt_name == "rt_x64_detect_avx2_fma") ||
                    (
                        (rt_name == "rt_x64_detect_avx512vl_dq") ||
                        ((rt_name == "rt_x64_detect_sse41") || (rt_name == "rt_x64_detect_sha_ni"))
                    )
                )
            }
            _ => {
                None
            }
        }
    }
}

/// `rt_b_*` arity-lookup helper for the low char buckets 'a'..'i' (handles 'a','b','c','e','f','g','h','i').
pub fn xa_be_x64_rt_fixed_arity_b_lo(rt_name: Val, c5: Val) -> Val {
    match c5 {
        97 => {
            if ((rt_name == "rt_b_at") || (rt_name == "rt_b_assoc") || (rt_name == "rt_b_append_file")) {
                2
            } else {
                -1
            }
        }
        98 => {
            if ((rt_name == "rt_b_bytes_byte") ||
                (rt_name == "rt_b_bytes_u32") ||
                (rt_name == "rt_b_bytes_u64") ||
                (rt_name == "rt_b_bytes_concat")) {
                1
            } else if ((rt_name == "rt_b_bytes_u32_at") ||
                (rt_name == "rt_b_bytes_u64_at") ||
                (rt_name == "rt_b_bytes_i64_at") ||
                (rt_name == "rt_b_bytes_skip_ws") ||
                (rt_name == "rt_b_bytes_find_non_ascii") ||
                (rt_name == "rt_b_bytes_find_html_special") ||
                (rt_name == "rt_b_bytes_scan_atom")) {
                2
            } else if ((rt_name == "rt_b_bytes_patch_u32") ||
                (rt_name == "rt_b_bytes_write_file") ||
                (rt_name == "rt_b_bytes_find_byte")) {
                3
            } else {
                -1
            }
        }
        99 => {
            if (rt_name == "rt_b_cons") {
                2
            } else if ((rt_name == "rt_b_car") ||
                (rt_name == "rt_b_cdr") ||
                (rt_name == "rt_b_cadr") ||
                (rt_name == "rt_b_cddr") ||
                (rt_name == "rt_b_caar") ||
                (rt_name == "rt_b_cdar") ||
                (rt_name == "rt_b_char_code")) {
                1
            } else if (rt_name == "rt_b_char_code_at") {
                2
            } else if (rt_name == "rt_b_cli_args") {
                0
            } else {
                -1
            }
        }
        101 => {
            if ((rt_name == "rt_b_eq") || (rt_name == "rt_b_equal") || (rt_name == "rt_b_elt")) {
                2
            } else {
                -1
            }
        }
        102 => {
            if ((rt_name == "rt_b_fx_add") ||
                (rt_name == "rt_b_fx_sub") ||
                (rt_name == "rt_b_fx_mul") ||
                (rt_name == "rt_b_fx_div") ||
                (rt_name == "rt_b_fx_mod") ||
                (rt_name == "rt_b_fx_lt") ||
                (rt_name == "rt_b_fx_gt") ||
                (rt_name == "rt_b_fx_le") ||
                (rt_name == "rt_b_fx_ge") ||
                (rt_name == "rt_b_fx_eq") ||
                (rt_name == "rt_b_fxand") ||
                (rt_name == "rt_b_fxor") ||
                (rt_name == "rt_b_fxxor") ||
                (rt_name == "rt_b_fxshl") ||
                (rt_name == "rt_b_fxshr") ||
                (rt_name == "rt_b_f64_add") ||
                (rt_name == "rt_b_f64_sub") ||
                (rt_name == "rt_b_f64_mul") ||
                (rt_name == "rt_b_f64_div") ||
                (rt_name == "rt_b_f64_lt") ||
                (rt_name == "rt_b_f64_gt") ||
                (rt_name == "rt_b_f64_eq") ||
                (rt_name == "rt_b_f64_vec_ref") ||
                (rt_name == "rt_b_f64_vec_dot") ||
                (rt_name == "rt_b_f64_vec_dot_u") ||
                (rt_name == "rt_b_f64_vec_add") ||
                (rt_name == "rt_b_f64_vec_mul") ||
                (rt_name == "rt_b_f64_vec_scale") ||
                (rt_name == "rt_b_f32_vec_make") ||
                (rt_name == "rt_b_f32_vec_ref") ||
                (rt_name == "rt_b_f32_vec_dot") ||
                (rt_name == "rt_b_f32_vec_add") ||
                (rt_name == "rt_b_f32_vec_scale")) {
                2
            } else if ((rt_name == "rt_b_functionp") ||
                (rt_name == "rt_b_futurep") ||
                (rt_name == "rt_b_f64p") ||
                (rt_name == "rt_b_f64_vecp") ||
                (rt_name == "rt_b_f32_vecp") ||
                (rt_name == "rt_b_f64") ||
                (rt_name == "rt_b_f64_i64") ||
                (rt_name == "rt_b_f64_to_int") ||
                (rt_name == "rt_b_f64_to_str") ||
                (rt_name == "rt_b_f64_sqrt") ||
                (rt_name == "rt_b_f64_floor") ||
                (rt_name == "rt_b_f64_ceil") ||
                (rt_name == "rt_b_f64_trunc") ||
                (rt_name == "rt_b_format_sexp") ||
                (rt_name == "rt_b_format_program") ||
                (rt_name == "rt_b_force") ||
                (rt_name == "rt_b_future") ||
                (rt_name == "rt_b_f64_vec_from_list") ||
                (rt_name == "rt_b_f64_vec_len") ||
                (rt_name == "rt_b_f64_vec_sum") ||
                (rt_name == "rt_b_f64_vec_sum_u") ||
                (rt_name == "rt_b_f64_vec_scale_u") ||
                (rt_name == "rt_b_f32_vec_from_list") ||
                (rt_name == "rt_b_f32_vec_len") ||
                (rt_name == "rt_b_f32_vec_sum")) {
                1
            } else if (rt_name == "rt_b_f64_vec_axpy_u") {
                2
            } else if ((rt_name == "rt_b_f64_vec_axpy") ||
                (rt_name == "rt_b_f64_vec_set") ||
                (rt_name == "rt_b_f32_vec_set")) {
                3
            } else {
                -1
            }
        }
        103 => {
            if ((rt_name == "rt_b_gt") || (rt_name == "rt_b_ge")) {
                2
            } else {
                -1
            }
        }
        104 => {
            if (rt_name == "rt_b_hmac_sha256") {
                2
            } else {
                -1
            }
        }
        105 => {
            if ((rt_name == "rt_b_int") ||
                (rt_name == "rt_b_i64_vecp") ||
                (rt_name == "rt_b_i32_vecp") ||
                (rt_name == "rt_b_i64_vec_from_list") ||
                (rt_name == "rt_b_i64_vec_len") ||
                (rt_name == "rt_b_i64_vec_sum") ||
                (rt_name == "rt_b_i32_vec_from_list") ||
                (rt_name == "rt_b_i32_vec_len") ||
                (rt_name == "rt_b_i32_vec_sum")) {
                1
            } else if ((rt_name == "rt_b_i64_vec_make") ||
                (rt_name == "rt_b_i64_vec_ref") ||
                (rt_name == "rt_b_i32_vec_make") ||
                (rt_name == "rt_b_i32_vec_ref") ||
                (rt_name == "rt_b_i32_vec_add") ||
                (rt_name == "rt_b_i32_vec_dot")) {
                2
            } else if ((rt_name == "rt_b_i64_vec_set") || (rt_name == "rt_b_i32_vec_set")) {
                3
            } else {
                -1
            }
        }
        _ => {
            -1
        }
    }
}

/// `rt_b_*` arity-lookup helper for the high char buckets 'l'..'x' (handles 'l','m','n','p','r','s','u','v','w','x').
pub fn xa_be_x64_rt_fixed_arity_b_hi(rt_name: Val, c5: Val) -> Val {
    match c5 {
        108 => {
            if ((rt_name == "rt_b_len") || (rt_name == "rt_b_length")) {
                1
            } else if ((rt_name == "rt_b_lt") || (rt_name == "rt_b_le")) {
                2
            } else {
                -1
            }
        }
        109 => {
            if ((rt_name == "rt_b_map_get") ||
                (rt_name == "rt_b_map_has") ||
                (rt_name == "rt_b_map_del") ||
                (rt_name == "rt_b_map_get_raw") ||
                (rt_name == "rt_b_map_has_raw") ||
                (rt_name == "rt_b_map_get_sym_raw") ||
                (rt_name == "rt_b_map_has_sym_raw") ||
                (rt_name == "rt_b_map_merge") ||
                (rt_name == "rt_b_member") ||
                (rt_name == "rt_b_make_pid")) {
                2
            } else if ((rt_name == "rt_b_map_put") ||
                (rt_name == "rt_b_map_fold") ||
                (rt_name == "rt_b_map_get_id_sub") ||
                (rt_name == "rt_b_map_get_str_sub")) {
                3
            } else if ((rt_name == "rt_b_mapp") ||
                (rt_name == "rt_b_map_len") ||
                (rt_name == "rt_b_map_keys") ||
                (rt_name == "rt_b_map_from_pairs") ||
                (rt_name == "rt_b_mmap_file") ||
                (rt_name == "rt_b_monitor")) {
                1
            } else if (rt_name == "rt_b_make_map") {
                0
            } else {
                -1
            }
        }
        110 => {
            if (rt_name == "rt_b_nth") {
                2
            } else if ((rt_name == "rt_b_null") ||
                (rt_name == "rt_b_not") ||
                (rt_name == "rt_b_numberp") ||
                (rt_name == "rt_b_number_to_string")) {
                1
            } else if ((rt_name == "rt_b_num_eq") || (rt_name == "rt_b_node_listen")) {
                2
            } else if (rt_name == "rt_b_node_connect") {
                3
            } else {
                -1
            }
        }
        112 => {
            if ((rt_name == "rt_b_pairp") ||
                (rt_name == "rt_b_pidp") ||
                (rt_name == "rt_b_parse_lisp") ||
                (rt_name == "rt_b_par_run") ||
                (rt_name == "rt_b_print_str") ||
                (rt_name == "rt_b_print_err_str") ||
                (rt_name == "rt_b_proc_spawn") ||
                (rt_name == "rt_b_proc_read_line") ||
                (rt_name == "rt_b_proc_wait")) {
                1
            } else if ((rt_name == "rt_b_pmap") || (rt_name == "rt_b_pmap_vec") || (rt_name == "rt_b_proc_write")) {
                2
            } else if (rt_name == "rt_b_put") {
                3
            } else if (rt_name == "rt_b_pfold") {
                4
            } else {
                -1
            }
        }
        114 => {
            if ((rt_name == "rt_b_reverse") ||
                (rt_name == "rt_b_read_file") ||
                (rt_name == "rt_b_recv_timeout") ||
                (rt_name == "rt_b_recv_deadline") ||
                (rt_name == "rt_b_recv_mbox_raw") ||
                (rt_name == "rt_b_recv_stash_put")) {
                1
            } else if ((rt_name == "rt_b_read_line") ||
                (rt_name == "rt_b_recv") ||
                (rt_name == "rt_b_recv_stash_take")) {
                0
            } else {
                -1
            }
        }
        115 => {
            if ((rt_name == "rt_b_symbolp") ||
                (rt_name == "rt_b_stringp") ||
                (rt_name == "rt_b_slicep") ||
                (rt_name == "rt_b_string_length") ||
                (rt_name == "rt_b_slice_len") ||
                (rt_name == "rt_b_str") ||
                (rt_name == "rt_b_sym") ||
                (rt_name == "rt_b_string_downcase") ||
                (rt_name == "rt_b_string_to_symbol") ||
                (rt_name == "rt_b_symbol_to_string") ||
                (rt_name == "rt_b_string_to_number") ||
                (rt_name == "rt_b_sha256") ||
                (rt_name == "rt_b_sys_stat") ||
                (rt_name == "rt_b_sys_lstat") ||
                (rt_name == "rt_b_sys_readlink") ||
                (rt_name == "rt_b_sys_mkdir") ||
                (rt_name == "rt_b_sys_unlink") ||
                (rt_name == "rt_b_sys_readdir") ||
                (rt_name == "rt_b_sys_random_bytes") ||
                (rt_name == "rt_b_slice_to_string") ||
                (rt_name == "rt_b_slice_to_symbol") ||
                (rt_name == "rt_b_shm_ring_attach") ||
                (rt_name == "rt_b_shm_ring_close")) {
                1
            } else if ((rt_name == "rt_b_string_ref") ||
                (rt_name == "rt_b_string_join") ||
                (rt_name == "rt_b_spawn") ||
                (rt_name == "rt_b_send") ||
                (rt_name == "rt_b_sys_rename") ||
                (rt_name == "rt_b_sys_exec") ||
                (rt_name == "rt_b_sys_fd_read_bytes") ||
                (rt_name == "rt_b_slice_ref") ||
                (rt_name == "rt_b_slice_eq")) {
                2
            } else if ((rt_name == "rt_b_substring") ||
                (rt_name == "rt_b_string_eq_at") ||
                (rt_name == "rt_b_string_find") ||
                (rt_name == "rt_b_slice") ||
                (rt_name == "rt_b_shm_ring_call") ||
                (rt_name == "rt_b_sys_fd_read_ptr") ||
                (rt_name == "rt_b_sys_fd_read_exact_ptr") ||
                (rt_name == "rt_b_sys_fd_write_ptr")) {
                3
            } else if (rt_name == "rt_b_sys_fd_write_bytes") {
                4
            } else if ((rt_name == "rt_b_sys_argv") ||
                (rt_name == "rt_b_sys_time_ns") ||
                (rt_name == "rt_b_sys_wall_seconds") ||
                (rt_name == "rt_b_sys_getcwd") ||
                (rt_name == "rt_b_self")) {
                0
            } else {
                -1
            }
        }
        117 => {
            if ((rt_name == "rt_b_unix_listen") ||
                (rt_name == "rt_b_unix_accept") ||
                (rt_name == "rt_b_unix_connect") ||
                (rt_name == "rt_b_unix_read_line") ||
                (rt_name == "rt_b_unix_close") ||
                (rt_name == "rt_b_u8_vecp") ||
                (rt_name == "rt_b_u8_vec_from_list") ||
                (rt_name == "rt_b_u8_vec_len") ||
                (rt_name == "rt_b_u8_vec_sum")) {
                1
            } else if ((rt_name == "rt_b_unix_write") ||
                (rt_name == "rt_b_u8_vec_make") ||
                (rt_name == "rt_b_u8_vec_ref")) {
                2
            } else if ((rt_name == "rt_b_unix_read_line_bounded") ||
                (rt_name == "rt_b_unix_write_bounded") ||
                (rt_name == "rt_b_u8_vec_set") ||
                (rt_name == "rt_b_u8_vec_find")) {
                3
            } else {
                -1
            }
        }
        118 => {
            if (rt_name == "rt_b_vec_ref") {
                2
            } else if ((rt_name == "rt_b_vecp") || (rt_name == "rt_b_vec_len")) {
                1
            } else if (rt_name == "rt_b_vec_set") {
                3
            } else {
                -1
            }
        }
        119 => {
            if (rt_name == "rt_b_write_stdout") {
                1
            } else if ((rt_name == "rt_b_write_file") || (rt_name == "rt_b_write_elf_raw")) {
                2
            } else {
                -1
            }
        }
        120 => {
            if (rt_name == "rt_b_xa_try") {
                1
            } else if (rt_name == "rt_b_xa_jit_call") {
                3
            } else {
                -1
            }
        }
        _ => {
            -1
        }
    }
}

/// Fast O(1) char-bucketed arity lookup for `rt_b_*` fixed-arity runtime helpers (returns -1 if unknown).
/// Dispatches to -lo (buckets 'a'..'i') or -hi (buckets 'l'..'x') to stay under the 150-LOC fn cap.
pub fn xa_be_x64_rt_fixed_arity_b(rt_name: Val) -> Val {
    let c5 = al_at(rt_name, 5);
    if (c5 < 108) {
        xa_be_x64_rt_fixed_arity_b_lo(rt_name, c5)
    } else {
        xa_be_x64_rt_fixed_arity_b_hi(rt_name, c5)
    }
}

/// Lookup table for fixed-arity runtime helpers (O(1) char-bucketed dispatch; returns -1 if unknown).
pub fn xa_be_x64_rt_fixed_arity_1(rt_name: Val) -> Val {
    if (rt_name.len() < 6) {
        -1
    } else if al_truthy(&(xa_word_rt_arity2_p(rt_name))) {
        2
    } else if al_truthy(&(xa_word_rt_arity1_p(rt_name))) {
        1
    } else if al_truthy(&(xa_word_rt_arity4_p(rt_name))) {
        4
    } else if al_truthy(&(xa_word_rt_arity3_p(rt_name))) {
        3
    } else if al_truthy(&(xa_word_rt_arity5_p(rt_name))) {
        5
    } else if al_truthy(&(xa_word_rt_arity6_p(rt_name))) {
        6
    } else if al_truthy(&(xa_word_rt_arity7_p(rt_name))) {
        7
    } else if al_truthy(&(xa_word_rt_arity8_p(rt_name))) {
        8
    } else if al_truthy(&(xa_word_rt_arity9_p(rt_name))) {
        9
    } else if ((al_at(rt_name, 3) == 98) && (al_at(rt_name, 4) == 95)) {
        xa_be_x64_rt_fixed_arity_b(rt_name)
    } else {
        xa_be_x64_rt_fixed_arity_2(rt_name)
    }
}

/// Lookup table for non-`rt_b_*` fixed-arity runtime helpers, or -1 if unknown.
pub fn xa_be_x64_rt_fixed_arity_2(rt_name: Val) -> Val {
    match al_at(rt_name, 3) {
        97 => {
            if (rt_name == "rt_alloc") {
                1
            } else if ((rt_name == "rt_add2") || (rt_name == "rt_add2_fold")) {
                2
            } else if (rt_name == "rt_alloc_clo") {
                4
            } else if ((rt_name == "rt_arena_enter") || (rt_name == "rt_arena_exit_mv")) {
                0
            } else if (rt_name == "rt_arena_exit") {
                1
            } else if ((rt_name == "rt_arena_unwind_to") || (rt_name == "rt_arena_unwind_to_depth")) {
                2
            } else {
                -1
            }
        }
        99 => {
            if ((rt_name == "rt_cmp") ||
                (rt_name == "rt_cmp_i") ||
                (rt_name == "rt_cstr_to_num") ||
                (rt_name == "rt_call_clo_vec")) {
                2
            } else if ((rt_name == "rt_call_clo") || (rt_name == "rt_crc32c_hw")) {
                3
            } else if (rt_name == "rt_clone_thread") {
                4
            } else {
                -1
            }
        }
        100 => {
            if (rt_name == "rt_div2") {
                2
            } else {
                -1
            }
        }
        101 => {
            if (rt_name == "rt_equal_bool") {
                2
            } else if ((rt_name == "rt_err_i32_rng") || (rt_name == "rt_err_u8_rng")) {
                0
            } else {
                -1
            }
        }
        102 => {
            if (rt_name == "rt_ffi_state_get") {
                0
            } else if ((rt_name == "rt_f64_unbox") ||
                (rt_name == "rt_f64_from_i64_u") ||
                (rt_name == "rt_f64_box") ||
                (rt_name == "rt_f64_box_slow") ||
                (rt_name == "rt_f64_to_str_raw") ||
                (rt_name == "rt_fbip_reverse") ||
                (rt_name == "rt_ffi_alloc_buf") ||
                (rt_name == "rt_ffi_state_set") ||
                (rt_name == "rt_ffi_secret_alloc") ||
                (rt_name == "rt_ffi_handle_new") ||
                (rt_name == "rt_ffi_handle_get") ||
                (rt_name == "rt_ffi_handle_take") ||
                (rt_name == "rt_ffi_handle_poison") ||
                (rt_name == "rt_ffi_handle_free") ||
                (rt_name == "rt_ffi_handle_valid_p") ||
                (rt_name == "rt_ffi_bmi2_probe")) {
                1
            } else if ((rt_name == "rt_ffi_free_buf") ||
                (rt_name == "rt_ffi_zeroize") ||
                (rt_name == "rt_ffi_cbytes_to_val") ||
                (rt_name == "rt_ffi_cmutbytes_to_val") ||
                (rt_name == "rt_ffi_handle_set") ||
                (rt_name == "rt_ffi_handle_put")) {
                2
            } else if ((rt_name == "rt_fbip_vec_set") ||
                (rt_name == "rt_fbip_map_put") ||
                (rt_name == "rt_fbip_ffi_read_f64_vec_into") ||
                (rt_name == "rt_ffi_f64_dot_ptr_u")) {
                3
            } else if (rt_name == "rt_fbip_f64_vec_axpy_u") {
                2
            } else if ((rt_name == "rt_ffi_leb128_dec_bmi2") || (rt_name == "rt_ffi_leb128_enc_bmi2")) {
                5
            } else {
                -1
            }
        }
        105 => {
            if (rt_name == "rt_i64_to_val") {
                1
            } else {
                -1
            }
        }
        106 => {
            if (rt_name == "rt_jit_invoke_tramp") {
                7
            } else {
                -1
            }
        }
        109 => {
            if ((rt_name == "rt_mul2") || (rt_name == "rt_mod2") || (rt_name == "rt_mul2_fold")) {
                2
            } else if (rt_name == "rt_map_get_str_range") {
                4
            } else {
                -1
            }
        }
        110 => {
            if (rt_name == "rt_neg") {
                1
            } else {
                -1
            }
        }
        112 => {
            if ((rt_name == "rt_prim_oob") || (rt_name == "rt_prim_oob_val")) {
                0
            } else {
                -1
            }
        }
        114 => {
            if (rt_name == "rt_rem_slot") {
                2
            } else {
                -1
            }
        }
        115 => {
            if ((rt_name == "rt_sub2") || (rt_name == "rt_str_append2") || (rt_name == "rt_sub2_fold")) {
                2
            } else if (rt_name == "rt_sb_longjmp") {
                1
            } else if ((rt_name == "rt_slice_chk") ||
                (rt_name == "rt_str_range_to_str") ||
                (rt_name == "rt_str_range_to_sym") ||
                (rt_name == "rt_sha256_blocks_shani") ||
                (rt_name == "rt_sha1_blocks_shani")) {
                3
            } else if (rt_name == "rt_str_range_eq") {
                4
            } else {
                -1
            }
        }
        117 => {
            if ((rt_name == "rt_unwind_return") || (rt_name == "rt_u64_to_val")) {
                1
            } else {
                -1
            }
        }
        118 => {
            if ((rt_name == "rt_val_to_i64") || (rt_name == "rt_val_to_raw_i64")) {
                1
            } else if ((rt_name == "rt_vref_f64s") || (rt_name == "rt_vref_i64s")) {
                2
            } else {
                -1
            }
        }
        120 => {
            if ((rt_name == "rt_x64_detect_avx2_fma") ||
                (rt_name == "rt_x64_detect_avx512vl_dq") ||
                (rt_name == "rt_x64_detect_sse41") ||
                (rt_name == "rt_x64_detect_sha_ni")) {
                0
            } else {
                -1
            }
        }
        _ => {
            -1
        }
    }
}

/// Build the runtime ABI descriptor (name, arity, variadic-p, gc-p, clobbers, kind)
/// driving MIR safepoint flags and call.rt / tailcall.rt lowering.
pub fn xa_be_x64_rt_abi(rt_name: Val) -> Val {
    let var_p = xa_be_x64_rt_variadic_p(rt_name);
    let arity = (if al_truthy(&(var_p)) { -1 } else { xa_be_x64_rt_fixed_arity_1(rt_name) });
    let gc_p = (!al_truthy(&(xa_be_x64_rt_nogc_p(rt_name))));
    let clobs = xa_be_x64_c_clobbers();
    let kind = (if al_truthy(&(var_p)) { sym("variadic") } else { sym("fixed") });
    vec![rt_name, arity, var_p, gc_p, clobs, kind]
}

/// Map an x86-64 GPR name ("rax".."r15") to its hardware encoding index 0..15, or -1.
pub fn xa_be_x64_gpr_id(rname: Val) -> Val {
    if (!stringp(rname)) {
        -1
    } else {
        let n = rname.len();
        if (n == 3) {
            if (!(al_at(rname, 0) == 114)) {
                -1
            } else {
                match al_at(rname, 1) {
                    97 => {
                        if (al_at(rname, 2) == 120) {
                            0
                        } else {
                            -1
                        }
                    }
                    99 => {
                        if (al_at(rname, 2) == 120) {
                            1
                        } else {
                            -1
                        }
                    }
                    100 => {
                        match al_at(rname, 2) {
                            120 => {
                                2
                            }
                            105 => {
                                7
                            }
                            _ => {
                                -1
                            }
                        }
                    }
                    98 => {
                        match al_at(rname, 2) {
                            120 => {
                                3
                            }
                            112 => {
                                5
                            }
                            _ => {
                                -1
                            }
                        }
                    }
                    115 => {
                        match al_at(rname, 2) {
                            112 => {
                                4
                            }
                            105 => {
                                6
                            }
                            _ => {
                                -1
                            }
                        }
                    }
                    49 => {
                        let c2 = al_at(rname, 2);
                        if ((c2 >= 48) && (c2 <= 53)) {
                            al_wrap((10 + al_wrap((c2 - 48))))
                        } else {
                            -1
                        }
                    }
                    _ => {
                        -1
                    }
                }
            }
        } else if (n == 2) {
            if (!(al_at(rname, 0) == 114)) {
                -1
            } else {
                match al_at(rname, 1) {
                    56 => {
                        8
                    }
                    57 => {
                        9
                    }
                    _ => {
                        -1
                    }
                }
            }
        } else {
            -1
        }
    }
}

/// Map an x86-64 XMM register name ("xmm0".."xmm15") to its index 0..15, or -1.
pub fn xa_be_x64_xmm_id(rname: Val) -> Val {
    if (!stringp(rname)) {
        -1
    } else {
        let n = rname.len();
        if ((n == 4) && (al_at(rname, 0) == 120) && (al_at(rname, 1) == 109) && (al_at(rname, 2) == 109)) {
            let c3 = al_at(rname, 3);
            if ((c3 >= 48) && (c3 <= 57)) {
                al_wrap((c3 - 48))
            } else {
                -1
            }
        } else if ((n == 5) &&
            (al_at(rname, 0) == 120) &&
            (al_at(rname, 1) == 109) &&
            (al_at(rname, 2) == 109) &&
            (al_at(rname, 3) == 49)) {
            let c4 = al_at(rname, 4);
            if ((c4 >= 48) && (c4 <= 53)) {
                al_wrap((10 + al_wrap((c4 - 48))))
            } else {
                -1
            }
        } else {
            -1
        }
    }
}

/// Parse a 256-bit "ymmN" edge-copy location name (tagged by `xa-be-x64-ymm-loc` for 32-byte vector vregs) to its
/// register id, or -1.
pub fn xa_be_x64_ymm_id(rname: Val) -> Val {
    if (!stringp(rname)) {
        -1
    } else {
        let n = rname.len();
        if ((n == 4) && (al_at(rname, 0) == 121) && (al_at(rname, 1) == 109) && (al_at(rname, 2) == 109)) {
            let c3 = al_at(rname, 3);
            if ((c3 >= 48) && (c3 <= 57)) {
                al_wrap((c3 - 48))
            } else {
                -1
            }
        } else if ((n == 5) &&
            (al_at(rname, 0) == 121) &&
            (al_at(rname, 1) == 109) &&
            (al_at(rname, 2) == 109) &&
            (al_at(rname, 3) == 49)) {
            let c4 = al_at(rname, 4);
            if ((c4 >= 48) && (c4 <= 53)) {
                al_wrap((10 + al_wrap((c4 - 48))))
            } else {
                -1
            }
        } else {
            -1
        }
    }
}

/// Retag an XMM register location of a 32-byte vector vreg as "ymmN" so parallel copies move all 256 bits; a
/// 256-bit vector is never spilled (its 16-byte slots cannot hold it), so any other location fails closed.
pub fn xa_be_x64_ymm_loc(loc: Val) -> Val {
    let xid = xa_be_x64_xmm_id(loc);
    if (xid >= 0) {
        concat("ymm", xid.to_string())
    } else {
        panic!("{}", concat("x64 SIMD: 256-bit vector not register-resident at a block edge: ", format_sexp(loc)));
    }
}

/// Frame descriptor:
/// (vec 'x64-frame counted-p frameless-p n-gc-ra max-stage-slots n-tot
///      stage-start saved-roots-regs saved-raw-offs raw-off-map
///      tmp0-off tmp1-off tmp2-off tmp3-off raw-sub total-frame-bytes vrep-m has-simd live-m
///      prof-fid prof-off alloca-base alloca-map
///      pos-after-prof top-used xloc-map fscan-fl tier2-out-bytes [xmm15-scratch-p])
/// Frame accessor: whether the prologue emits a GC-scanned counted slot header.
pub fn xa_be_x64_fr_counted_p(fr: Val) -> Val {
    fr[1]
}

/// Frame accessor: whether the function omits push rbp / mov rbp, rsp completely.
pub fn xa_be_x64_fr_frameless_p(fr: Val) -> Val {
    fr[2]
}

/// Frame accessor: count of RA-assigned GC spill slots plus saved callee-root slots.
pub fn xa_be_x64_fr_n_gc_ra(fr: Val) -> Val {
    fr[3]
}

/// Frame accessor: peak GC-rooted call/closure/arena staging slots needed in this function.
pub fn xa_be_x64_fr_max_stage(fr: Val) -> Val {
    fr[4]
}

/// Frame accessor: total GC-scanned qwords pushed below rbp (RA GC slots + staging slots).
pub fn xa_be_x64_fr_n_tot(fr: Val) -> Val {
    fr[5]
}

/// Frame accessor: starting GC-slot index of the reusable call/closure staging area.
pub fn xa_be_x64_fr_stage_start(fr: Val) -> Val {
    fr[6]
}

/// Frame accessor: ordered list of callee-saved root GPR names preserved across the call.
pub fn xa_be_x64_fr_saved_roots(fr: Val) -> Val {
    fr[7]
}

/// Frame accessor: (reg . rbp-disp) pairs for saving callee-saved roots in uncounted frames.
pub fn xa_be_x64_fr_saved_raw_offs(fr: Val) -> Val {
    fr[8]
}

/// Frame accessor: map from RA raw/SIMD spill slot index to negative rbp byte displacement.
pub fn xa_be_x64_fr_raw_map(fr: Val) -> Val {
    fr[9]
}

/// Frame accessor: rbp offset of 16B-aligned backend scratch region tmp0.
pub fn xa_be_x64_fr_tmp0(fr: Val) -> Val {
    fr[10]
}

/// Frame accessor: rbp offset of 16B-aligned backend scratch region tmp1.
pub fn xa_be_x64_fr_tmp1(fr: Val) -> Val {
    fr[11]
}

/// Frame accessor: rbp offset of 16B-aligned backend scratch region tmp2.
pub fn xa_be_x64_fr_tmp2(fr: Val) -> Val {
    fr[12]
}

/// Frame accessor: rbp offset of 16B-aligned backend scratch region tmp3.
pub fn xa_be_x64_fr_tmp3(fr: Val) -> Val {
    fr[13]
}

/// Frame accessor: bytes to subtract from rsp below the pushed GC header+slots.
pub fn xa_be_x64_fr_raw_sub(fr: Val) -> Val {
    fr[14]
}

/// Frame accessor: total 16B-aligned frame bytes allocated below saved rbp.
pub fn xa_be_x64_fr_tot_bytes(fr: Val) -> Val {
    fr[15]
}

/// Frame accessor: vreg id -> normalized representation (e.g. "simd", "f64", "val"), the MIR bridge's vector indexed by
/// vreg id or a map; read it through xa-air-ra-vrep-get.
pub fn xa_be_x64_fr_vrep_m(fr: Val) -> Val {
    fr[16]
}

/// Frame accessor: whether any vreg uses 128-bit SIMD, forcing 16-byte XMM save/restore.
pub fn xa_be_x64_fr_has_simd(fr: Val) -> Val {
    fr[17]
}

/// Frame accessor: set of vreg ids with non-negative live intervals (filters dead defs/params).
pub fn xa_be_x64_fr_live_m(fr: Val) -> Val {
    fr[18]
}

/// Frame accessor: numeric profiler function id from (prof-fid N), or nil when unprofiled.
pub fn xa_be_x64_fr_prof_fid(fr: Val) -> Val {
    fr[19]
}

/// Frame accessor: rbp offset of the 8-byte RDTSC entry timestamp slot when profiling is enabled.
pub fn xa_be_x64_fr_prof_off(fr: Val) -> Val {
    fr[20]
}

/// Frame accessor: lowest negative rbp displacement anchoring l.alloca raw stack buffers.
pub fn xa_be_x64_fr_alloca_base(fr: Val) -> Val {
    fr[21]
}

/// Frame accessor: map from l.alloca destination vreg name to byte offset from alloca-base.
pub fn xa_be_x64_fr_alloca_map(fr: Val) -> Val {
    fr[22]
}

/// Frame accessor: frame byte offset immediately after the optional profiler timestamp slot.
pub fn xa_be_x64_fr_pos_after_prof(fr: Val) -> Val {
    fr[23]
}

/// Frame accessor: total bytes occupied by GC header and slots above the raw frame area.
pub fn xa_be_x64_fr_top_used(fr: Val) -> Val {
    fr[24]
}

/// Frame accessor: pre-resolved concrete x86-64 operands, a vector indexed by vreg id (xa-be-x64-build-xloc-vec) or an
/// AIR vreg name -> operand map; read them through xa-be-x64-vreg-loc.
pub fn xa_be_x64_fr_xloc_map(fr: Val) -> Val {
    fr[25]
}

/// Frame accessor: bytes of the Tier-2 outgoing argument area reserved below the frame (0 for hand-built frames), so
/// frame trimming and compaction never shrink it.
pub fn xa_be_x64_fr_tier2_out_bytes(fr: Val) -> Val {
    if (fr.len() > 27) {
        fr[27]
    } else {
        0
    }
}

/// Test whether an AIR attribute list carries a truthy boolean flag (bare or (key val)).
pub fn xa_be_x64_attr_flag_p(attrs: Val, key: Val) -> Val {
    let h = xa_air_v_get_attr(attrs, key);
    if h.is_none() {
        xa_air_v_has_attr_p(attrs, key)
    } else {
        (!tail(h).is_none())
    }
}

/// True when operand `op` is a vreg defined by `l.shl x k` with a constant 3 <= k < 64: its low three bits are
/// already zero, so an `l.fix.word` tag mask on it is a no-op.
pub fn xa_be_x64_op_shl3_p(op: Val, air_fn: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        None
    } else {
        let ve = xa_air_v_val_entry(xa_air_v_op_arg1(op), xa_air_fn_valtbl(air_fn));
        if (ve.is_none() ||
            (!((nth(5, ve)).to_string() == "l.shl")) ||
            (!(numberp(nth(3, ve)))) ||
            (!(numberp(nth(4, ve)))) ||
            (nth(3, ve) < 0) ||
            (nth(4, ve) < 0) ||
            (nth(3, ve) >= xa_air_v_nblks(xa_air_fn_blocks(air_fn)))) {
            None
        } else {
            let blk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), nth(3, ve));
            let insts = xa_air_blk_insts(blk);
            let dins = (if (nth(4, ve) < xa_air_v_ninsts(insts)) { xa_air_v_inst_at(insts, nth(4, ve)) } else { None });
            let dds = (if dins.is_none() { None } else { xa_air_inst_dsts(dins) });
            let a = (if dins.is_none() { None } else { xa_air_inst_args(dins) });
            (
                (!dins.is_none()) &&
                (
                    (xa_air_inst_op(dins).to_string() == "l.shl") &&
                    (
                        pairp(dds) &&
                        (
                            tail(dds).is_none() &&
                            (
                                (xa_air_v_dst_name(head(dds)) == xa_air_v_op_arg1(op)) &&
                                (
                                    (xa_air_v_dst_type(head(dds)).to_string() == "i64") &&
                                    (
                                        pairp(a) &&
                                        (
                                            pairp(tail(a)) &&
                                            (
                                                al_eq(xa_air_v_op_tag(nth(1, a)), sym("imm-i")) &&
                                                (
                                                    numberp(xa_air_v_op_arg1(nth(1, a))) &&
                                                    ((xa_air_v_op_arg1(nth(1, a)) >= 3) && (xa_air_v_op_arg1(nth(1, a)) < 64))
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
    }
}

/// Verify all switch arm keys are fixnum-sized integers and find their [min, max] bounds.
pub fn xa_be_x64_switch_jtbl_scan(arms: Val, scrut_val_p: Val, mn: Val, mx: Val, n: Val) -> Val {
    if arms.is_none() {
        vec![n, mn, mx]
    } else {
        let key = xa_air_v_op_arg1(head(arms));
        if ((!numberp(key)) || f64p(key) || (!al_truthy(&(xa_be_x64_fixnum_fits(key))))) {
            None
        } else {
            let nmn = (if (mn.is_none() || (key < mn)) { key } else { mn });
            let nmx = (if (mx.is_none() || (key > mx)) { key } else { mx });
            xa_be_x64_switch_jtbl_scan(tail(arms), scrut_val_p, nmn, nmx, al_wrap((n + 1)))
        }
    }
}

/// Jump-table metadata of a switch in air-fn, or nil for a small switch of a `leaf-nojt` clone (compare chain instead).
pub fn xa_be_x64_switch_jtbl_info_fn(air_fn: Val, args: Val, valtbl: Val) -> Val {
    xa_be_leaf_nojt_jinfo(xa_be_leaf_nojt_p(air_fn), xa_be_x64_switch_jtbl_info(args, valtbl))
}

/// Decide whether a switch terminator qualifies for dense jump-table lowering
/// (>=4 integer arms, span <= 256, density <= 2*n + 8) and extract its dispatch descriptor.
pub fn xa_be_x64_switch_jtbl_info(args: Val, valtbl: Val) -> Val {
    if (!pairp(args)) {
        None
    } else {
        let op_scrut = head(args);
        let sty = xa_air_v_op_type(op_scrut, valtbl);
        let scrut_val_p = xa_air_v_type_is_p(sty, "val");
        let rev_rest = reverse(tail(args));
        let def_bref = head(rev_rest);
        let arms = reverse(tail(rev_rest));
        let sc = xa_be_x64_switch_jtbl_scan(arms, scrut_val_p, None, None, 0);
        if sc.is_none() {
            None
        } else {
            let n = nth(0, sc);
            let mn = nth(1, sc);
            let mx = nth(2, sc);
            let span = ((mx - mn) + 1);
            if ((n >= 4) && (span > 0) && (span <= 256) && (span <= (al_wrap((2 * n)) + 8))) {
                vec![op_scrut, scrut_val_p, mn, span, arms, def_bref]
            } else {
                None
            }
        }
    }
}

/// Survey raw spill slots and SIMD reps together. Cache each assigned location in reverse vreg order,
/// using RA's dense allocation when available and its id-keyed map for the unchecked/legacy path.
// local
fn xa_be_x64_scan_raw_slots(vregs: Val, i: Val, n: Val, loc_map: Val, loc_vec: Val, simd_m: Val, max_idx: Val, has_simd: Val, locs: Val) -> Val {
    if (i >= n) {
        vec![simd_m, max_idx, locs, has_simd]
    } else {
        let vr = al_vec_ref(vregs, i);
        let simd_p = (xa_air_ra_vreg_rep(vr) == "simd");
        let loc = if al_truthy(&(loc_vec)) {
            al_vec_ref(loc_vec, i)
        } else {
            loc_map.get(xa_air_ra_vreg_id(vr))
        };
        if al_truthy(&(xa_air_ra_raw_slot_p(loc))) {
            let sidx = nth(1, loc);
            let nmax = (if (sidx > max_idx) { sidx } else { max_idx });
            let nsm = (if al_truthy(&(simd_p)) { map_put(simd_m, sidx, true) } else { simd_m });
            xa_be_x64_scan_raw_slots(vregs, al_wrap((i + 1)), n, loc_map, loc_vec, nsm, nmax, (if al_truthy(&(has_simd)) { has_simd } else { simd_p }), cons(loc, locs))
        } else {
            xa_be_x64_scan_raw_slots(vregs, al_wrap((i + 1)), n, loc_map, loc_vec, simd_m, max_idx, (if al_truthy(&(has_simd)) { has_simd } else { simd_p }), cons(loc, locs))
        }
    }
}

/// Partition raw spill slot indices 0..max into 16-byte SIMD slots and 8-byte scalar slots.
pub fn xa_be_x64_split_raw_slots(i: i64, max_idx: i64, simd_m: Val, s16_acc: XaBeX64I64List, s8_acc: XaBeX64I64List) -> (XaBeX64I64List, XaBeX64I64List) {
    if (i > max_idx) {
        cons(reverse(s16_acc), reverse(s8_acc))
    } else if simd_m.contains_key(i) {
        xa_be_x64_split_raw_slots(al_wrap((i + 1)), max_idx, simd_m, cons(i, s16_acc), s8_acc)
    } else {
        xa_be_x64_split_raw_slots(al_wrap((i + 1)), max_idx, simd_m, s16_acc, cons(i, s8_acc))
    }
}

/// Assign 16-byte-aligned negative rbp offsets to each SIMD raw spill slot.
pub fn xa_be_x64_map_16b_slots(slots: XaBeX64I64List, base_pos: i64, m: XaBeX64SlotMap) -> XaBeX64SlotMap {
    if slots.is_none() {
        m
    } else {
        let npos = al_wrap((base_pos + 16));
        xa_be_x64_map_16b_slots(tail(slots), npos, map_put(m, head(slots), al_wrap((0 - npos))))
    }
}

/// Assign 8-byte negative rbp offsets to each scalar raw spill slot.
pub fn xa_be_x64_map_8b_slots(slots: XaBeX64I64List, base_pos: i64, m: XaBeX64SlotMap) -> XaBeX64SlotMap {
    if slots.is_none() {
        m
    } else {
        let npos = al_wrap((base_pos + 8));
        xa_be_x64_map_8b_slots(tail(slots), npos, map_put(m, head(slots), al_wrap((0 - npos))))
    }
}

/// Unwrap RA saved-root entries into a plain list of callee-saved GPR names.
pub fn xa_be_x64_extract_root_regs(saved_roots: Val, acc: XaBeX64StrList) -> XaBeX64StrList {
    if saved_roots.is_none() {
        reverse(acc)
    } else {
        let it = head(saved_roots);
        let r = (if pairp(it) { tail(it) } else { it });
        xa_be_x64_extract_root_regs(tail(saved_roots), cons(r, acc))
    }
}

/// Assign 8-byte negative rbp save offsets for callee-saved roots in uncounted frames.
pub fn xa_be_x64_map_saved_regs(regs: XaBeX64StrList, base_pos: i64, acc: XaBeX64RegOffList) -> XaBeX64RegOffList {
    if regs.is_none() {
        reverse(acc)
    } else {
        let npos = al_wrap((base_pos + 8));
        xa_be_x64_map_saved_regs(tail(regs), npos, cons(cons(head(regs), al_wrap((0 - npos))), acc))
    }
}

/// Scan uncounted `(reg-name . rbp-off)` pairs to collect qword slot indices `q12`/`q13` (`(-off)/8` in 2..6).
// local
fn xa_be_x64_nhr_hdr_scan(pairs: Val, q12: Val, q13: Val) -> Val {
    if pairs.is_none() {
        if ((q12 == 0) && (q13 == 0)) {
            0
        } else {
            (1515870720 | (al_wrap((q12 << 4)) | q13))
        }
    } else {
        let p = head(pairs);
        let rn = head(p);
        let q = (al_wrap((0 - tail(p))) >> 3);
        if (rn == "r12") {
            if ((q >= 2) && (q <= 6)) {
                xa_be_x64_nhr_hdr_scan(tail(pairs), q, q13)
            } else {
                panic!("{}", "x64: r12 save slot out of compact no-heap-regs range");
            }
        } else if (rn == "r13") {
            if ((q >= 2) && (q <= 6)) {
                xa_be_x64_nhr_hdr_scan(tail(pairs), q12, q)
            } else {
                panic!("{}", "x64: r13 save slot out of compact no-heap-regs range");
            }
        } else {
            xa_be_x64_nhr_hdr_scan(tail(pairs), q12, q13)
        }
    }
}

/// Compute the uncounted `[rbp - 8]` header immediate: `0` normally, or `0x5A5A5A00 | (q12 << 4) | q13` when `r12`/`r13`
/// are saved (skipped by GC since `>= 65536`; walked and cleared by `rt_restore_heap_regs` on error traps).
pub fn xa_be_x64_nhr_hdr_tag(saved_raw_offs: Val) -> Val {
    xa_be_x64_nhr_hdr_scan(saved_raw_offs, 0, 0)
}

/// True when a register name list contains either nursery heap register (`r12` or `r13`).
// local
fn xa_be_x64_has_heap_reg_p(regs: Val) -> Val {
    if regs.is_none() {
        None
    } else if ((head(regs) == "r12") || (head(regs) == "r13")) {
        true
    } else {
        xa_be_x64_has_heap_reg_p(tail(regs))
    }
}

/// Count GPR versus FP/SIMD function parameters to detect SysV register overflow (>6 GPR or >8 XMM).
pub fn xa_be_x64_count_params_kinds(params: Val, gcnt: i64, fcnt: i64) -> XaBeX64I64Pair {
    if params.is_none() {
        cons(gcnt, fcnt)
    } else {
        let pty = xa_air_v_param_type(head(params));
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep((if pty.is_none() { "val" } else { pty })));
        if (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd"))) {
            xa_be_x64_count_params_kinds(tail(params), gcnt, al_wrap((fcnt + 1)))
        } else {
            xa_be_x64_count_params_kinds(tail(params), al_wrap((gcnt + 1)), fcnt)
        }
    }
}

/// Count GPR versus FP/SIMD call arguments to detect extra-arg staging needs.
pub fn xa_be_x64_count_args_kinds(args: Val, gcnt: i64, fcnt: i64, valtbl: Val) -> XaBeX64I64Pair {
    if args.is_none() {
        cons(gcnt, fcnt)
    } else {
        let oty = xa_air_v_op_type(head(args), valtbl);
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep((if oty.is_none() { "val" } else { oty })));
        if (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd"))) {
            xa_be_x64_count_args_kinds(tail(args), gcnt, al_wrap((fcnt + 1)), valtbl)
        } else {
            xa_be_x64_count_args_kinds(tail(args), al_wrap((gcnt + 1)), fcnt, valtbl)
        }
    }
}

/// Return true if a call's arguments exceed x86-64's 6 GPR or 8 XMM argument registers.
pub fn xa_be_x64_extra_args_need_p(args: Val, valtbl: Val) -> Val {
    let kc = xa_be_x64_count_args_kinds(args, 0, 0, valtbl);
    ((head(kc) > 6) || (tail(kc) > 8))
}

/// Check whether a resolved parallel-copy sequence touches frame-relative scratch slots.
pub fn xa_be_x64_movs_need_tmp_p(movs: Val) -> Val {
    if movs.is_none() {
        None
    } else if al_truthy(&({
        let d = nth(1, head(movs));
        let s = nth(2, head(movs));
        (
            (
                pairp(d) &&
                (
                    al_eq(head(d), sym("scratch-slot")) ||
                    (
                        al_eq(head(d), sym("fp-tmp")) ||
                        (
                            al_eq(head(d), sym("fp-tmp2")) ||
                            (
                                al_eq(head(d), sym("simd-tmp")) ||
                                (al_eq(head(d), sym("simd-tmp2")) || al_eq(head(d), sym("ymm-tmp")))
                            )
                        )
                    )
                )
            ) ||
            (
                pairp(s) &&
                (
                    al_eq(head(s), sym("scratch-slot")) ||
                    (
                        al_eq(head(s), sym("fp-tmp")) ||
                        (
                            al_eq(head(s), sym("fp-tmp2")) ||
                            (
                                al_eq(head(s), sym("simd-tmp")) ||
                                (al_eq(head(s), sym("simd-tmp2")) || al_eq(head(s), sym("ymm-tmp")))
                            )
                        )
                    )
                )
            )
        )
    })) {
        true
    } else {
        xa_be_x64_movs_need_tmp_p(tail(movs))
    }
}

/// Check whether any RA-generated parallel copy in the function requires frame scratch slots.
pub fn xa_be_x64_parcopies_need_tmp_p(pcs: Val) -> Val {
    if pcs.is_none() {
        None
    } else if al_truthy(&(xa_be_x64_movs_need_tmp_p(nth(2, head(pcs))))) {
        true
    } else {
        xa_be_x64_parcopies_need_tmp_p(tail(pcs))
    }
}

/// Scan all blocks to determine if any instruction or terminator can invoke a runtime/callee
/// (disqualifying frameless leaf emission).
pub fn xa_be_x64_fn_has_any_call_p(blks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(blk);
        let ni = xa_air_v_ninsts(insts);
        let term = xa_air_blk_term(blk);
        let tm_op = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        if (al_truthy(&(xa_be_x64_insts_have_call_p(insts, 0, ni))) ||
            (tm_op == "tailcall.clo") ||
            (tm_op == "tailcall.rt") ||
            (tm_op == "h.catch-ret") ||
            ((tm_op == "trap") &&
                pairp(xa_air_term_args(term)) &&
                (xa_air_v_op_arg1(head(xa_air_term_args(term))).to_string() == "user"))) {
            true
        } else {
            xa_be_x64_fn_has_any_call_p(blks, al_wrap((i + 1)), n)
        }
    }
}

/// Check whether a block's instruction vector contains any call, allocation, WB, arena, catch, or memset op.
pub fn xa_be_x64_insts_have_call_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if ((op == "call") ||
            (op == "call.u") ||
            (op == "call.clo") ||
            (op == "call.rt") ||
            (op == "call.ext") ||
            (op == "call.ext.raw") ||
            (op == "h.mv.call") ||
            (op == "l.alloc") ||
            (op == "l.alloc.fill") ||
            (op == "l.store.wb") ||
            (op == "h.arena.enter") ||
            (op == "h.arena.exit") ||
            (op == "h.catch.enter") ||
            (op == "l.memset") ||
            ((op == "h.clo.new") && (xa_list_len(args) > 1))) {
            true
        } else {
            xa_be_x64_insts_have_call_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Compute how many GC-rooted staging qwords one instruction needs across a safepoint
/// (closure/variadic argv, multi-value arena exit, closure env capture, or alloc.fill).
pub fn xa_be_x64_inst_stage_need(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    if ((op == "call.clo") || (op == "h.mv.call")) {
        xa_be_x64_max2(0, al_wrap((xa_list_len(args) - 1)))
    } else if (op == "call.rt") {
        let rt_name = xa_air_v_callee_name(args);
        if (stringp(rt_name) && al_truthy(&(xa_be_x64_rt_variadic_p(rt_name)))) {
            xa_be_x64_max2(0, al_wrap((xa_list_len(args) - 1)))
        } else {
            0
        }
    } else if (op == "h.arena.exit") {
        if (xa_list_len(dsts) > 1) {
            xa_list_len(args)
        } else {
            0
        }
    } else if ((op == "h.clo.new") && (xa_list_len(args) > 1)) {
        xa_list_len(args)
    } else if (op == "l.alloc.fill") {
        1
    } else {
        0
    }
}

/// Compute GC-rooted staging qwords required by tailcall.clo, variadic tailcall.rt, or user trap.
pub fn xa_be_x64_term_stage_need(term: Val) -> Val {
    if term.is_none() {
        0
    } else {
        let op = xa_air_term_op(term).to_string();
        let args = xa_air_term_args(term);
        if (op == "tailcall.clo") {
            xa_be_x64_max2(0, al_wrap((xa_list_len(args) - 1)))
        } else if (op == "tailcall.rt") {
            let rt_name = xa_air_v_callee_name(args);
            if (stringp(rt_name) && al_truthy(&(xa_be_x64_rt_variadic_p(rt_name)))) {
                xa_be_x64_max2(0, al_wrap((xa_list_len(args) - 1)))
            } else {
                0
            }
        } else if (op == "trap") {
            if (pairp(args) && (xa_air_v_op_arg1(head(args)).to_string() == "user")) {
                xa_be_x64_max2(0, al_wrap((xa_list_len(args) - 1)))
            } else {
                0
            }
        } else {
            0
        }
    }
}

/// Compute the maximum staging slot requirement across a single block's instructions.
pub fn xa_be_x64_blk_max_stage(insts: Val, i: Val, n: Val, mx: Val) -> Val {
    if (i >= n) {
        mx
    } else {
        let need = xa_be_x64_inst_stage_need(xa_air_v_inst_at(insts, i));
        xa_be_x64_blk_max_stage(insts, al_wrap((i + 1)), n, xa_be_x64_max2(mx, need))
    }
}

/// True when `l.cpu.has` arguments `args` name `avx2-fma`, which lowers to one load of a cached runtime flag (no CPUID,
/// so no fixed-register clobbers and no rbx save slot).
pub fn xa_be_x64_cpu_has_flag_p(args: Val) -> Val {
    if pairp(args) {
        if pairp(head(args)) {
            if stringp(xa_air_v_op_arg1(head(args))) {
                {
                    let f = string_downcase(xa_air_v_op_arg1(head(args)));
                    ((f == "avx2-fma") || ((f == "f16c") || (f == "sse41")))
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

/// Conservatively detect instructions whose lowering may spill a register to [rbp+tmp0..tmp3].
pub fn xa_be_x64_inst_may_use_tmp_p(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    (
        (op == "l.bswap") ||
        (
            (op == "l.rotr32") ||
            (
                ((op == "l.cpu.has") && (!al_truthy(&(xa_be_x64_cpu_has_flag_p(xa_air_inst_args(ins)))))) ||
                (
                    (op == "l.fence") ||
                    (
                        (op == "l.sys") ||
                        (
                            (op == "l.xchg") ||
                            (
                                (op == "l.xadd") ||
                                (
                                    (op == "l.cas") ||
                                    (
                                        (op == "l.fma") ||
                                        (
                                            (op == "l.fmsub") ||
                                            (
                                                (op == "l.fsqrt") ||
                                                (
                                                    (op == "l.ffloor") ||
                                                    (
                                                        (op == "l.fceil") ||
                                                        (
                                                            (op == "l.ftrunc") ||
                                                            (
                                                                (op == "l.fadd") ||
                                                                (
                                                                    (op == "l.fsub") ||
                                                                    (
                                                                        (op == "l.fmul") ||
                                                                        (
                                                                            (op == "l.fdiv") ||
                                                                            (
                                                                                (op == "l.fmin") ||
                                                                                (
                                                                                    (op == "l.fmax") ||
                                                                                    (
                                                                                        (op == "l.fcmp") ||
                                                                                        (
                                                                                            (op == "l.cvt.i64.f64") ||
                                                                                            (
                                                                                                (op == "l.cvt.f64.i64") ||
                                                                                                (
                                                                                                    (op == "l.cvt.f32.f64") ||
                                                                                                    (
                                                                                                        (op == "l.cvt.f64.f32") ||
                                                                                                        (
                                                                                                            (op == "l.add.ovf") ||
                                                                                                            (
                                                                                                                (op == "l.sub.ovf") ||
                                                                                                                (
                                                                                                                    (op == "l.mul.ovf") ||
                                                                                                                    (
                                                                                                                        (op == "l.add.c") ||
                                                                                                                        (
                                                                                                                            (op == "l.sub.c") ||
                                                                                                                            (
                                                                                                                                (op == "l.load") ||
                                                                                                                                (
                                                                                                                                    (op == "l.load.imm") ||
                                                                                                                                    (
                                                                                                                                        (op == "l.load.vol") ||
                                                                                                                                        (
                                                                                                                                            (op == "l.load.acq") ||
                                                                                                                                            (
                                                                                                                                                (op == "l.load.sc") ||
                                                                                                                                                (
                                                                                                                                                    (op == "l.loadx") ||
                                                                                                                                                    (
                                                                                                                                                        (op == "l.store") ||
                                                                                                                                                        (
                                                                                                                                                            (op == "l.store.vol") ||
                                                                                                                                                            (
                                                                                                                                                                (op == "l.store.rel") ||
                                                                                                                                                                (
                                                                                                                                                                    (op == "l.store.sc") ||
                                                                                                                                                                    (
                                                                                                                                                                        (op == "l.storex") ||
                                                                                                                                                                        (
                                                                                                                                                                            (op == "l.tc.load") ||
                                                                                                                                                                            (
                                                                                                                                                                                (op == "l.tc.store") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (op == "v.load") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (op == "v.store") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (op == "v.add") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (op == "v.mul") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (op == "v.min") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (op == "v.max") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (op == "v.div") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (op == "v.sqrt") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (op == "v.fma") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (op == "v.cmpeq") ||
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (op == "v.cmpgt") ||
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (op == "v.movemask") ||
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (op == "v.broadcast") ||
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        (op == "v.pack") ||
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (op == "v.packh") ||
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (op == "v.reduce") ||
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
                                                                                                                                                                                                                                                                        ((op == "l.ult") || ((op == "l.ule") || ((op == "l.ugt") || (op == "l.uge"))))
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

/// Conservatively detect terminators (multi-arg tailcalls, jump-table switches, MV ret)
/// that may require rbp-relative scratch slots.
pub fn xa_be_x64_term_may_use_tmp_p(tm: Val, valtbl: Val, nojt: Val) -> Val {
    if tm.is_none() {
        None
    } else {
        let op = xa_air_term_op(tm).to_string();
        let args = xa_air_term_args(tm);
        al_or(
            if ((op == "tailcall") || (op == "tailcall.u") || (op == "tailcall.rt")) {
                if pairp(args) {
                    {
                        let kc = xa_be_x64_count_args_kinds(tail(args), 0, 0, valtbl);
                        ((head(kc) > 6) || (tail(kc) >= 2))
                    }
                } else {
                    None
                }
            } else {
                None
            },
            || (
                (
                    (op == "switch") &&
                    (
                        pairp(args) &&
                        (
                            (!(al_eq(xa_air_v_op_tag(head(args)), sym("var")))) ||
                            (!((xa_be_leaf_nojt_jinfo(nojt, xa_be_x64_switch_jtbl_info(args, valtbl))).is_none()))
                        )
                    )
                ) ||
                ((op == "ret") && (xa_list_len(args) > 1))
            )
        )
    }
}

/// Check whether any instruction in a block may use frame scratch slots.
pub fn xa_be_x64_blk_uses_tmp_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_be_x64_inst_may_use_tmp_p(xa_air_v_inst_at(insts, i)))) {
        true
    } else {
        xa_be_x64_blk_uses_tmp_p(insts, al_wrap((i + 1)), n)
    }
}

/// Check whether any block or terminator in a function may require rbp-relative scratch slots (nojt: a `leaf-nojt` fn,
/// whose small switches lower without jump tables; see xa-be-x64-switch-jtbl-info-fn).
pub fn xa_be_x64_fn_uses_tmp_p(blks: Val, i: Val, n: Val, valtbl: Val, nojt: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(blk);
        if (al_truthy(&(xa_be_x64_blk_uses_tmp_p(insts, 0, xa_air_v_ninsts(insts)))) ||
            al_truthy(&(xa_be_x64_term_may_use_tmp_p(xa_air_blk_term(blk), valtbl, nojt)))) {
            true
        } else {
            xa_be_x64_fn_uses_tmp_p(blks, al_wrap((i + 1)), n, valtbl, nojt)
        }
    }
}

/// Compute the peak GC-rooted staging slot count across all blocks and terminators of a function.
pub fn xa_be_x64_fn_max_stage(blks: Val, i: Val, n: Val, mx: Val) -> Val {
    if (i >= n) {
        mx
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(blk);
        let m1 = xa_be_x64_blk_max_stage(insts, 0, xa_air_v_ninsts(insts), mx);
        let m2 = xa_be_x64_term_stage_need(xa_air_blk_term(blk));
        xa_be_x64_fn_max_stage(blks, al_wrap((i + 1)), n, xa_be_x64_max2(m1, m2))
    }
}

/// Single-pass scan for (cons max-stage flags) over a block's instructions;
/// flags bits: 1=has-call, 2=has-alloca, 4=has-fp-get, 8=has-switch.
pub fn xa_be_x64_scan_blk_frame(insts: Val, i: Val, n: Val, mx: Val, fl: Val) -> Val {
    if (i >= n) {
        cons(mx, fl)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { (if symbolp(op0) { symbol_to_string(op0) } else { op0.to_string() }) });
        let c0 = (if (op.len() > 0) { al_at(op, 0) } else { 0 });
        if (c0 == 108) {
            let c2 = (if (op.len() > 2) { al_at(op, 2) } else { 0 });
            if (c2 == 97) {
                if (op == "l.alloc.fill") {
                    xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_x64_max2(mx, 1), (fl | 1))
                } else if (op == "l.alloc") {
                    xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, (fl | 1))
                } else if (op == "l.alloca") {
                    xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, (fl | 2))
                } else {
                    xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, fl)
                }
            } else if ((c2 == 115) && (op == "l.store.wb")) {
                xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, (fl | 1))
            } else if ((c2 == 109) && (op == "l.memset")) {
                xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, (fl | 1))
            } else if ((c2 == 102) && (op == "l.fp.get")) {
                xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, (fl | 4))
            } else {
                xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, fl)
            }
        } else if (c0 == 99) {
            let need = (if (op == "call.clo") { xa_be_x64_max2(0, al_wrap((xa_list_len(xa_air_inst_args(ins)) - 1))) } else { (if (op == "call.rt") { {
                let args = xa_air_inst_args(ins);
                let rt_name = xa_air_v_callee_name(args);
                if (stringp(rt_name) && al_truthy(&(xa_be_x64_rt_variadic_p(rt_name)))) {
                    xa_be_x64_max2(0, al_wrap((xa_list_len(args) - 1)))
                } else {
                    0
                }
            } } else { 0 }) });
            xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_x64_max2(mx, need), (fl | 1))
        } else if (c0 == 104) {
            if (op == "h.mv.call") {
                let need = xa_be_x64_max2(0, al_wrap((xa_list_len(xa_air_inst_args(ins)) - 1)));
                xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_x64_max2(mx, need), (fl | 1))
            } else if (op == "h.arena.exit") {
                let need = (if (xa_list_len(xa_air_inst_dsts(ins)) > 1) { xa_list_len(xa_air_inst_args(ins)) } else { 0 });
                xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_x64_max2(mx, need), (fl | 1))
            } else if (op == "h.clo.new") {
                let na = xa_list_len(xa_air_inst_args(ins));
                if (na > 1) {
                    xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_x64_max2(mx, na), (fl | 1))
                } else {
                    xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, fl)
                }
            } else if ((op == "h.arena.enter") || (op == "h.catch.enter")) {
                xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, (fl | 1))
            } else {
                xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, fl)
            }
        } else {
            xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, fl)
        }
    }
}

/// Single-pass function scan returning (cons max-stage flags) with bits 1=call, 2=alloca, 4=fp.get, 8=switch.
pub fn xa_be_x64_scan_fn_frame(blks: Val, i: Val, n: Val, mx: Val, fl: Val) -> Val {
    if (i >= n) {
        cons(mx, fl)
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(blk);
        let r1 = xa_be_x64_scan_blk_frame(insts, 0, xa_air_v_ninsts(insts), mx, fl);
        let mx1 = head(r1);
        let fl1 = tail(r1);
        let term = xa_air_blk_term(blk);
        if term.is_none() {
            xa_be_x64_scan_fn_frame(blks, al_wrap((i + 1)), n, mx1, fl1)
        } else {
            let tm_op0 = xa_air_term_op(term);
            let tm_op = (if stringp(tm_op0) { tm_op0 } else { (if symbolp(tm_op0) { symbol_to_string(tm_op0) } else { tm_op0.to_string() }) });
            let c0 = (if (tm_op.len() > 0) { al_at(tm_op, 0) } else { 0 });
            if (c0 == 116) {
                let targs = xa_air_term_args(term);
                let tneed = xa_be_x64_term_stage_need(term);
                let thc = (
                    (tm_op == "tailcall.clo") ||
                    (
                        (tm_op == "tailcall.rt") ||
                        ((tm_op == "trap") && (pairp(targs) && (xa_air_v_op_arg1(head(targs)).to_string() == "user")))
                    )
                );
                let tdtc = ((tm_op == "tailcall") || (tm_op == "tailcall.u"));
                let fl2 = (if al_truthy(&(thc)) { (fl1 | 1) } else { fl1 });
                let fl3 = (if al_truthy(&(tdtc)) { (fl2 | 16) } else { fl2 });
                xa_be_x64_scan_fn_frame(blks, al_wrap((i + 1)), n, xa_be_x64_max2(mx1, tneed), fl3)
            } else if ((c0 == 115) && (tm_op == "switch")) {
                xa_be_x64_scan_fn_frame(blks, al_wrap((i + 1)), n, mx1, (fl1 | 8))
            } else if ((c0 == 104) && (tm_op == "h.catch-ret")) {
                xa_be_x64_scan_fn_frame(blks, al_wrap((i + 1)), n, mx1, (fl1 | 1))
            } else {
                xa_be_x64_scan_fn_frame(blks, al_wrap((i + 1)), n, mx1, fl1)
            }
        }
    }
}

/// Concrete x86-64 operand of RA location `loc` for vreg record `vr` (nil when it has none here, so
/// `xa-be-x64-vreg-loc` falls back to its checked slow path).
pub fn xa_be_x64_xloc_of_loc(loc: Val, vr: Val, rmap1: Val, tmp0: Val, tmp1: Val) -> Val {
    if stringp(loc) {
        let gid = xa_be_x64_gpr_id(loc);
        if (gid >= 0) {
            cons(sym("gpr"), gid)
        } else {
            let xid = xa_be_x64_xmm_id(loc);
            if (xid >= 0) {
                cons(sym("xmm"), xid)
            } else {
                None
            }
        }
    } else if pairp(loc) {
        let tag = head(loc);
        if al_eq(tag, sym("gc-slot")) {
            cons(sym("mem"), al_wrap((-16 - al_wrap((8 * nth(1, loc))))))
        } else if al_eq(tag, sym("raw-slot")) {
            let off = rmap1.get(nth(1, loc));
            if off.is_none() {
                None
            } else {
                cons((if (xa_air_ra_vreg_rep(vr) == "simd") { sym("mem-simd") } else { sym("mem") }), off)
            }
        } else if al_eq(tag, sym("simd-slot")) {
            let off = rmap1.get(nth(1, loc));
            if off.is_none() {
                None
            } else {
                cons(sym("mem-simd"), off)
            }
        } else if al_eq(tag, sym("scratch-slot")) {
            cons(sym("mem"), tmp0)
        } else if al_eq(tag, sym("fp-tmp")) {
            cons(sym("mem-16tmp"), tmp0)
        } else if al_eq(tag, sym("fp-tmp2")) {
            cons(sym("mem-16tmp"), tmp1)
        } else if al_eq(tag, sym("simd-tmp")) {
            cons(sym("mem-simd"), tmp0)
        } else if al_eq(tag, sym("simd-tmp2")) {
            cons(sym("mem-simd"), tmp1)
        } else {
            None
        }
    } else {
        None
    }
}

/// Pre-resolve every allocated vreg's concrete x86-64 operand into a single `vname -> xloc` map once per function
/// (the fallback form of `xa-be-x64-build-xloc-vec` for vreg tables whose ids are not their indices).
pub fn xa_be_x64_build_xloc_map(vregs: Val, i: Val, n: Val, loc_map: Val, rmap1: Val, tmp0: Val, tmp1: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let vr = al_vec_ref(vregs, i);
        let vid = xa_air_ra_vreg_id(vr);
        let loc = loc_map.get(vid);
        if loc.is_none() {
            xa_be_x64_build_xloc_map(vregs, al_wrap((i + 1)), n, loc_map, rmap1, tmp0, tmp1, acc)
        } else {
            let xloc = xa_be_x64_xloc_of_loc(loc, vr, rmap1, tmp0, tmp1);
            let nacc = (if xloc.is_none() { acc } else { map_put(acc, xa_air_ra_vreg_name(vr), xloc) });
            xa_be_x64_build_xloc_map(vregs, al_wrap((i + 1)), n, loc_map, rmap1, tmp0, tmp1, nacc)
        }
    }
}

/// Resolve the reverse-order allocation list into forward vreg order without a list reversal.
/// Sparse vreg ids keep the existing name-keyed fallback.
// local
fn xa_be_x64_build_xloc_vec(vregs: Val, i: Val, locs: Val, rmap1: Val, tmp0: Val, tmp1: Val, acc: Val) -> Val {
    if (i < 0) {
        xa_air_list_to_vec(acc)
    } else {
        let vr = al_vec_ref(vregs, i);
        let vid = xa_air_ra_vreg_id(vr);
        if (!(numberp(vid) && (vid == i))) {
            None
        } else {
            let loc = head(locs);
            xa_be_x64_build_xloc_vec(vregs, al_wrap((i - 1)), tail(locs), rmap1, tmp0, tmp1, cons((if loc.is_none() { None } else { xa_be_x64_xloc_of_loc(loc, vr, rmap1, tmp0, tmp1) }), acc))
        }
    }
}

/// Compute the complete x86-64 stack frame layout (counted vs uncounted vs frameless,
/// GC header/slots, 16B SIMD + 8B raw spill offsets, tmp0..tmp3, prof slot, and l.alloca area).
pub fn xa_be_x64_build_frame_opts(air_fn: Val, mfn: Val, ra_res: Val, vrep_m: Val, frameless_mode: Val) -> Val {
    let blks = xa_air_fn_blocks(air_fn);
    let nb = xa_air_v_nblks(blks);
    let valtbl = xa_air_fn_valtbl(air_fn);
    let vregs = xa_air_ra_mfn_vregs(mfn);
    let nv = vregs.len();
    let loc_map = xa_air_ra_res_loc_map(ra_res);
    let ra_counted = xa_air_ra_res_counted_p(ra_res);
    let ra_ngc = xa_air_ra_res_n_gc_slots(ra_res);
    let fscan = xa_be_x64_scan_fn_frame(blks, 0, nb, 0, 0);
    let max_stage = head(fscan);
    let fscan_fl = tail(fscan);
    let has_call = (!((fscan_fl & 1) == 0));
    let live_m = xa_be_x64_live_vids(xa_air_ra_ivinfo_ivs(xa_air_ra_res_ivinfo(ra_res)), nv);
    let pc_tmp = xa_be_x64_parcopies_need_tmp_p(xa_air_ra_res_parcopies(ra_res));
    let saved_roots = xa_be_x64_extract_root_regs(xa_air_ra_res_saved_roots(ra_res), None);
    let k_roots = xa_list_len(saved_roots);
    let eff_counted = (if al_truthy(&(ra_counted)) { ra_counted } else { (max_stage > 0) });
    let _nhr_chk = if (al_truthy(&(eff_counted)) && al_truthy(&(xa_be_x64_has_heap_reg_p(saved_roots)))) {
        panic!("{}", "x64: r12/r13 cannot be allocated in a counted GC frame")
    } else {
        None
    };
    let eff_ngc_ra = if al_truthy(&(eff_counted)) {
        (if al_truthy(&(ra_counted)) { ra_ngc } else { k_roots })
    } else {
        0
    };
    let n_tot = (if al_truthy(&(eff_counted)) { al_wrap((eff_ngc_ra + max_stage)) } else { 0 });
    let stage_start = eff_ngc_ra;
    let rscan = xa_be_x64_scan_raw_slots(vregs, 0, nv, loc_map, xa_air_ra_res_loc_vec(ra_res), HashMap::new(), -1, None, None);
    let has_simd = rscan[3];
    let simd_m = rscan[0];
    let max_raw_idx = xa_be_x64_plan_max_raw(xa_air_ra_res_save_plan(ra_res), rscan[1]);
    let has_raw = (max_raw_idx >= 0);
    let prof_h = xa_air_v_get_attr(xa_air_fn_attrs(air_fn), "prof-fid");
    let prof_fid = (if ((!prof_h.is_none()) && numberp(tail(prof_h))) { tail(prof_h) } else { None });
    let alloca_scan = (if ((fscan_fl & 2) == 0) { cons(0, HashMap::new()) } else { xa_air_ra_scan_allocas(air_fn) });
    let total_alloca_bytes = head(alloca_scan);
    let alloca_offs_map = tail(alloca_scan);
    let has_alloca = (total_alloca_bytes > 0);
    let has_mv_extras = (xa_list_len(xa_air_fn_rets(air_fn)) > 4);
    let isr_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "isr");
    let t2_out = xa_be_x64_tier2_out_bytes(air_fn);
    let can_frameless_base = (
        (!al_truthy(&(eff_counted))) &&
        (
            (t2_out == 0) &&
            (
                (!al_truthy(&(xa_be_x64_tier2_in_p(air_fn)))) &&
                (
                    (!al_truthy(&(isr_p))) &&
                    (
                        (!al_truthy(&(has_call))) &&
                        (
                            saved_roots.is_none() &&
                            (
                                (!al_truthy(&(has_raw))) &&
                                (prof_fid.is_none() && ((!al_truthy(&(has_alloca))) && (!al_truthy(&(has_mv_extras)))))
                            )
                        )
                    )
                )
            )
        )
    );
    let frameless_p = (if al_eq(frameless_mode, sym("force-frame")) { None } else { (if al_eq(frameless_mode, sym("try-frameless")) { (if al_truthy(&(can_frameless_base)) { (!al_truthy(&(pc_tmp))) } else { None }) } else { if al_truthy(&(can_frameless_base)) {
        if (!al_truthy(&(pc_tmp))) {
            if (!al_truthy(&(has_simd))) {
                if al_truthy(&({
                        let pk = xa_be_x64_count_params_kinds(xa_air_fn_params(air_fn), 0, 0);
                        ((head(pk) <= 6) && (tail(pk) < 2))
                    })) {
                    (!(al_truthy(&(xa_be_x64_fn_uses_tmp_p(blks, 0, nb, valtbl, xa_be_leaf_nojt_p(air_fn))))))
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
    } }) });
    let rsplit = if al_truthy(&(has_raw)) {
        xa_be_x64_split_raw_slots(0, max_raw_idx, simd_m, None, None)
    } else {
        cons(None, None)
    };
    let s16 = head(rsplit);
    let s8 = tail(rsplit);
    let n16 = xa_list_len(s16);
    let n8 = xa_list_len(s8);
    let top_used = al_wrap((8 * al_wrap((1 + n_tot))));
    let saved_raw_regs = (if al_truthy(&(eff_counted)) { None } else { (if al_truthy(&(isr_p)) { xa_append_fast(saved_roots, vec!["rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11"]) } else { saved_roots }) });
    let n_saved_raw = xa_list_len(saved_raw_regs);
    let saved_raw_offs = xa_be_x64_map_saved_regs(saved_raw_regs, top_used, None);
    let pos_after_saved = al_wrap((top_used + al_wrap((8 * n_saved_raw))));
    let pos_after_16 = if (n16 > 0) {
        {
            let first16 = xa_be_x64_align_up(pos_after_saved, 16);
            al_wrap((first16 + al_wrap((16 * n16))))
        }
    } else {
        pos_after_saved
    };
    let rmap0 = if (n16 > 0) {
        xa_be_x64_map_16b_slots(s16, xa_be_x64_align_up(pos_after_saved, 16), HashMap::new())
    } else {
        HashMap::new()
    };
    let rmap1 = xa_be_x64_map_8b_slots(s8, pos_after_16, rmap0);
    let pos_after_8 = al_wrap((pos_after_16 + al_wrap((8 * n8))));
    let prof_off = (if prof_fid.is_none() { 0 } else { al_wrap((0 - al_wrap((pos_after_8 + 8)))) });
    let pos_after_prof = (if prof_fid.is_none() { pos_after_8 } else { al_wrap((pos_after_8 + 8)) });
    let tmp_base = xa_be_x64_align_up(pos_after_prof, 16);
    let tmp0_off = al_wrap((0 - al_wrap((tmp_base + 16))));
    let tmp1_off = al_wrap((0 - al_wrap((tmp_base + 32))));
    let tmp2_off = al_wrap((0 - al_wrap((tmp_base + 48))));
    let tmp3_off = al_wrap((0 - al_wrap((tmp_base + 64))));
    let alloca_start_pos = xa_be_x64_align_up(al_wrap((tmp_base + 64)), 16);
    let alloca_end_pos = xa_be_x64_align_up(al_wrap((alloca_start_pos + total_alloca_bytes)), 16);
    let alloca_base_rbp_off = (if al_truthy(&(has_alloca)) { al_wrap((0 - alloca_end_pos)) } else { 0 });
    let total_below = (if al_truthy(&(frameless_p)) { 0 } else { (if al_truthy(&(has_alloca)) { al_wrap((alloca_end_pos + t2_out)) } else { al_wrap((xa_be_x64_align_up(al_wrap((tmp_base + 64)), 16) + t2_out)) }) });
    let raw_sub = (if al_truthy(&(frameless_p)) { 0 } else { al_wrap((total_below - top_used)) });
    let xloc_v = xa_be_x64_build_xloc_vec(vregs, al_wrap((nv - 1)), rscan[2], rmap1, tmp0_off, tmp1_off, None);
    let xloc_map = if xloc_v.is_none() {
        xa_be_x64_build_xloc_map(vregs, 0, nv, loc_map, rmap1, tmp0_off, tmp1_off, HashMap::new())
    } else {
        xloc_v
    };
    vec![
        sym("x64-frame"),
        eff_counted,
        frameless_p,
        eff_ngc_ra,
        max_stage,
        n_tot,
        stage_start,
        saved_roots,
        saved_raw_offs,
        rmap1,
        tmp0_off,
        tmp1_off,
        tmp2_off,
        tmp3_off,
        raw_sub,
        total_below,
        vrep_m,
        has_simd,
        live_m,
        prof_fid,
        prof_off,
        alloca_base_rbp_off,
        alloca_offs_map,
        pos_after_prof,
        top_used,
        xloc_map,
        fscan_fl,
        t2_out
    ]
}

/// Build the default x86-64 frame descriptor using conservative frameless eligibility.
pub fn xa_be_x64_build_frame(air_fn: Val, mfn: Val, ra_res: Val, vrep_m: Val) -> Val {
    xa_be_x64_build_frame_opts(air_fn, mfn, ra_res, vrep_m, None)
}

/// Convert RA loc -> concrete x64 operand:
/// (cons 'gpr id) | (cons 'xmm id) | (cons 'mem off) | (cons 'mem-simd off) | (cons 'mem-16tmp off)
pub fn xa_be_x64_resolve_loc_typed(loc: Val, simd_p: Val, fr: Val) -> Val {
    if stringp(loc) {
        let gid = xa_be_x64_gpr_id(loc);
        if (gid >= 0) {
            cons(sym("gpr"), gid)
        } else {
            let xid = xa_be_x64_xmm_id(loc);
            if (xid >= 0) {
                cons(sym("xmm"), xid)
            } else {
                let yid = xa_be_x64_ymm_id(loc);
                if (yid >= 0) {
                    cons(sym("ymm"), yid)
                } else {
                    panic!("{}", concat("Unknown x64 register: ", loc));
                }
            }
        }
    } else if pairp(loc) {
        let tag = head(loc);
        if al_eq(tag, sym("gc-slot")) {
            cons(sym("mem"), al_wrap((-16 - al_wrap((8 * nth(1, loc))))))
        } else if al_eq(tag, sym("raw-slot")) {
            let off = xa_be_x64_fr_raw_map(fr).get(nth(1, loc));
            if off.is_none() {
                panic!("{}", concat("Missing raw-slot offset: ", (nth(1, loc)).to_string()));
            } else {
                cons((if al_truthy(&(simd_p)) { sym("mem-simd") } else { sym("mem") }), off)
            }
        } else if al_eq(tag, sym("simd-slot")) {
            let off = xa_be_x64_fr_raw_map(fr).get(nth(1, loc));
            if off.is_none() {
                panic!("{}", concat("Missing simd-slot offset: ", (nth(1, loc)).to_string()));
            } else {
                cons(sym("mem-simd"), off)
            }
        } else if al_eq(tag, sym("scratch-slot")) {
            cons(sym("mem"), xa_be_x64_fr_tmp0(fr))
        } else if al_eq(tag, sym("fp-tmp")) {
            cons(sym("mem-16tmp"), xa_be_x64_fr_tmp0(fr))
        } else if al_eq(tag, sym("fp-tmp2")) {
            cons(sym("mem-16tmp"), xa_be_x64_fr_tmp1(fr))
        } else if al_eq(tag, sym("simd-tmp")) {
            cons(sym("mem-simd"), xa_be_x64_fr_tmp0(fr))
        } else if al_eq(tag, sym("simd-tmp2")) {
            cons(sym("mem-simd"), xa_be_x64_fr_tmp1(fr))
        } else if al_eq(tag, sym("ymm-tmp")) {
            cons(sym("mem-ymm"), xa_be_x64_fr_tmp3(fr))
        } else {
            panic!("{}", concat("Unsupported loc: ", format_sexp(loc)));
        }
    } else {
        panic!("{}", concat("Invalid loc: ", format_sexp(loc)));
    }
}

/// Resolve an RA location to a non-SIMD concrete x86-64 operand (gpr, xmm, or rbp-relative mem).
pub fn xa_be_x64_resolve_loc(loc: Val, fr: Val) -> Val {
    xa_be_x64_resolve_loc_typed(loc, None, fr)
}

/// Compute the rbp displacement for counted GC slot s: -16 - 8*s (below saved rbp and slot-count header).
pub fn xa_be_x64_gc_slot_off(s: Val) -> Val {
    al_wrap((-16 - al_wrap((8 * s))))
}

/// Compute the rbp displacement for reusable GC staging slot idx.
pub fn xa_be_x64_stage_slot_off(fr: Val, idx: Val) -> Val {
    xa_be_x64_gc_slot_off(al_wrap((xa_be_x64_fr_stage_start(fr) + idx)))
}

/// Return the lowest rbp displacement of a reversed-order staged argv array so [argv + 8*j] ascends.
pub fn xa_be_x64_stage_argv_off(fr: Val, argc: Val) -> Val {
    xa_be_x64_gc_slot_off(al_wrap((xa_be_x64_fr_stage_start(fr) + al_wrap((argc - 1)))))
}

/// State threaded through codegen:
/// (list acc cold-acc cmod)
/// Prepend one x86-64 IR instruction onto the hot code accumulator in codegen state.
pub fn xa_be_x64_emit(ins: Val, st: Val) -> Val {
    cons(cons(ins, head(st)), tail(st))
}

/// Prepend `ins` onto the hot code accumulator only when `p` holds (an optional step of an `->>` emission chain).
pub fn xa_be_x64_emit_if(p: Val, ins: Val, st: Val) -> Val {
    if al_truthy(&(p)) {
        xa_be_x64_emit(ins, st)
    } else {
        st
    }
}

/// Prepend one x86-64 IR instruction onto the out-of-line cold code accumulator.
pub fn xa_be_x64_emit_cold(ins: Val, st: Val) -> Val {
    vec![nth(0, st), cons(ins, nth(1, st)), nth(2, st)]
}

/// Allocate a fresh local code label from the module state while preserving accumulators.
pub fn xa_be_x64_new_lbl(pfx: Val, st: Val) -> Val {
    let lp = xa_cmod_label(pfx, nth(2, st));
    cons(head(lp), vec![nth(0, st), nth(1, st), tail(lp)])
}

/// Extract the hardware GPR id (0..15) from a resolved operand, or -1 if memory/XMM.
pub fn xa_be_x64_op_gpr_id(xloc: Val) -> Val {
    if (pairp(xloc) && al_eq(head(xloc), sym("gpr"))) {
        tail(xloc)
    } else {
        -1
    }
}

/// Extract the hardware XMM id (0..15) from a resolved operand, or -1 if memory/GPR.
pub fn xa_be_x64_op_xmm_id(xloc: Val) -> Val {
    if (pairp(xloc) && al_eq(head(xloc), sym("xmm"))) {
        tail(xloc)
    } else {
        -1
    }
}

/// Return the first candidate register id not present in the forbidden set.
pub fn xa_be_x64_pick_temp_loop(cands: XaBeX64I64List, forbid: XaBeX64I64List) -> i64 {
    if cands.is_none() {
        0
    } else if al_truthy(&(xa_be_x64_in_list_p(head(cands), forbid))) {
        xa_be_x64_pick_temp_loop(tail(cands), forbid)
    } else {
        head(cands)
    }
}

/// Pick a temporary GPR outside the forbidden list (preferring caller-saved regs) for save/restore use.
pub fn xa_be_x64_pick_gpr_temp(forbid: XaBeX64I64List) -> i64 {
    xa_be_x64_pick_temp_loop(vec![0, 1, 2, 6, 7, 8, 9, 10], forbid)
}

/// Pick a temporary XMM register outside the forbidden list from frame fr's candidate list: `(15 14 0 1 2 3)` for every
/// frame except a Win64 leaf frame, whose list `(5 4 3 2 1 0)` (frame slot 29) keeps every pick volatile, so no Win64 leaf
/// lowering ever names xmm6..xmm15 (docs/ALIEN-LEAF-CABI-DESIGN.md Section 3.6).
pub fn xa_be_x64_pick_xmm_temp(fr: Val, forbid: XaBeX64I64List) -> i64 {
    xa_be_x64_pick_temp_loop(xa_be_x64_fr_xmm_cands(fr), forbid)
}

/// XMM temporary candidate list of frame fr (slot 29 when present, else the shared `(15 14 0 1 2 3)`).
pub fn xa_be_x64_fr_xmm_cands(fr: Val) -> XaBeX64I64List {
    if (vecp(fr) && (fr.len() > 29) && pairp(fr[29])) {
        fr[29]
    } else {
        vec![15, 14, 0, 1, 2, 3]
    }
}

/// Frame fr with slot 29 set to the XMM temporary candidate list cands (fr unchanged when cands is nil).
pub fn xa_be_x64_fr_with_xmm_cands(fr: Val, cands: Val) -> Val {
    if (cands.is_none() || (!(fr.len() == 29))) {
        fr
    } else {
        xa_air_list_to_vec(append(xa_be_x64_vec_to_list(fr), vec![cands]))
    }
}

/// Emit a move loading a resolved GPR, any rbp-relative slot (8 bytes), or XMM operand into a target GPR; a dead
/// (nil) location is a no-op and any other location fails closed.
pub fn xa_be_x64_load_gpr(xloc: Val, reg: Val, st: Val) -> Val {
    let tag = (if pairp(xloc) { head(xloc) } else { None });
    let val = (if pairp(xloc) { tail(xloc) } else { None });
    if al_eq(tag, sym("gpr")) {
        if (val == reg) {
            st
        } else {
            xa_be_x64_emit(vec![1, reg, val], st)
        }
    } else if (al_eq(tag, sym("mem")) ||
        al_eq(tag, sym("mem-simd")) ||
        al_eq(tag, sym("mem-16tmp")) ||
        al_eq(tag, sym("mem-ymm"))) {
        xa_be_x64_emit(vec![2, reg, 5, val], st)
    } else if al_eq(tag, sym("xmm")) {
        xa_be_x64_emit(vec![80, reg, val], st)
    } else if tag.is_none() {
        st
    } else {
        panic!("{}", concat("x64: GPR load from unsupported location ", format_sexp(xloc)));
    }
}

/// Emit a move storing a GPR value into a resolved GPR, any rbp-relative slot (8 bytes), or XMM operand; a dead
/// (nil) location is a no-op and any other location fails closed.
pub fn xa_be_x64_store_gpr(xloc: Val, reg: Val, st: Val) -> Val {
    let tag = (if pairp(xloc) { head(xloc) } else { None });
    let val = (if pairp(xloc) { tail(xloc) } else { None });
    if al_eq(tag, sym("gpr")) {
        if (val == reg) {
            st
        } else {
            xa_be_x64_emit(vec![1, val, reg], st)
        }
    } else if (al_eq(tag, sym("mem")) ||
        al_eq(tag, sym("mem-simd")) ||
        al_eq(tag, sym("mem-16tmp")) ||
        al_eq(tag, sym("mem-ymm"))) {
        xa_be_x64_emit(vec![3, 5, val, reg], st)
    } else if al_eq(tag, sym("xmm")) {
        xa_be_x64_emit(vec![79, val, reg], st)
    } else if tag.is_none() {
        st
    } else {
        panic!("{}", concat("x64: GPR store to unsupported location ", format_sexp(xloc)));
    }
}

/// Load a resolved operand into an XMM register, copying all 128 bits with a register `movdqa` when the function
/// uses SIMD (movsd only copies the low 64 bits; a stack round trip would sit on every loop-carried vector).
pub fn xa_be_x64_load_xmm(xloc: Val, xreg: Val, fr: Val, st: Val) -> Val {
    let tag = head(xloc);
    let val = tail(xloc);
    if al_eq(tag, sym("xmm")) {
        if (val == xreg) {
            st
        } else if al_truthy(&(xa_be_x64_fr_has_simd(fr))) {
            xa_be_x64_emit(vec![152, xreg, val], st)
        } else {
            xa_be_x64_emit(vec![94, xreg, val], st)
        }
    } else if al_eq(tag, sym("mem")) {
        xa_be_x64_emit(vec![95, xreg, 5, val], st)
    } else if (al_eq(tag, sym("mem-simd")) || al_eq(tag, sym("mem-16tmp"))) {
        xa_be_x64_emit(vec![97, xreg, 5, val], st)
    } else if al_eq(tag, sym("gpr")) {
        xa_be_x64_emit(vec![79, xreg, val], st)
    } else if (al_eq(tag, sym("ymm")) || al_eq(tag, sym("mem-ymm"))) {
        panic!("{}", concat("x64 SIMD: 128-bit load from a 256-bit location ", format_sexp(xloc)));
    } else {
        st
    }
}

/// Construct a width-appropriate XMM save instruction (movups if SIMD is active, else movsd).
pub fn xa_be_x64_xmm_save_ins(fr: Val, base: Val, disp: Val, xreg: Val) -> Val {
    vec![(if al_truthy(&(xa_be_x64_fr_has_simd(fr))) { 98 } else { 96 }), base, disp, xreg]
}

/// Construct a width-appropriate XMM restore instruction (movups if SIMD is active, else movsd).
pub fn xa_be_x64_xmm_rest_ins(fr: Val, xreg: Val, base: Val, disp: Val) -> Val {
    vec![(if al_truthy(&(xa_be_x64_fr_has_simd(fr))) { 97 } else { 95 }), xreg, base, disp]
}

/// True when XMM `x` is the target's reserved FP scratch (`xmm15` on SysV and Android x86-64: the allocator never
/// assigns it and no caller expects it preserved), so a lowering temporary there needs no save or restore.
pub fn xa_be_x64_xmm_free_p(fr: Val, x: Val) -> Val {
    ((x == 15) && ((fr.len() > 28) && (!fr[28].is_none())))
}

/// Save XMM temporary `x` to `[base + disp]` before a lowering clobbers it, unless it is the free FP scratch.
pub fn xa_be_x64_emit_xmm_tmp_save(fr: Val, base: Val, disp: Val, x: Val, st: Val) -> Val {
    if al_truthy(&(xa_be_x64_xmm_free_p(fr, x))) {
        st
    } else {
        xa_be_x64_emit(xa_be_x64_xmm_save_ins(fr, base, disp, x), st)
    }
}

/// Restore XMM temporary `x` from `[base + disp]` after a lowering clobbered it, unless it is the free FP scratch.
pub fn xa_be_x64_emit_xmm_tmp_rest(fr: Val, x: Val, base: Val, disp: Val, st: Val) -> Val {
    if al_truthy(&(xa_be_x64_xmm_free_p(fr, x))) {
        st
    } else {
        xa_be_x64_emit(xa_be_x64_xmm_rest_ins(fr, x, base, disp), st)
    }
}

/// Save XMM temporary `x` with explicit store opcode `op` (96 movsd, 98 movupd) unless it is the free FP scratch.
pub fn xa_be_x64_emit_xmm_tmp_save_op(fr: Val, op: Val, disp: Val, x: Val, st: Val) -> Val {
    if al_truthy(&(xa_be_x64_xmm_free_p(fr, x))) {
        st
    } else {
        xa_be_x64_emit(vec![op, 5, disp, x], st)
    }
}

/// Restore XMM temporary `x` with explicit load opcode `op` (95 movsd, 97 movupd) unless it is the free FP scratch.
pub fn xa_be_x64_emit_xmm_tmp_rest_op(fr: Val, op: Val, x: Val, disp: Val, st: Val) -> Val {
    if al_truthy(&(xa_be_x64_xmm_free_p(fr, x))) {
        st
    } else {
        xa_be_x64_emit(vec![op, x, 5, disp], st)
    }
}

/// Frame `fr` extended with slot 28: whether the RA target reserves `xmm15` as the free FP scratch (shorter
/// hand-built frames are first padded with a nil `fscan-fl` and a 0 Tier-2 outgoing area).
pub fn xa_be_x64_fr_with_scratch(fr: Val, target: Val) -> Val {
    if (fr.len() > 28) {
        fr
    } else {
        let pad = (if (fr.len() == 26) { vec![None, 0] } else { (if (fr.len() == 27) { vec![0] } else { None }) });
        xa_air_list_to_vec(append(xa_be_x64_vec_to_list(fr), append(pad, vec![xa_air_ra_tgt_is_reserved_p(target, "xmm15")])))
    }
}

/// Store an XMM register into a resolved destination, preserving 128-bit SIMD lanes when active.
pub fn xa_be_x64_store_xmm(xloc: Val, xreg: Val, fr: Val, st: Val) -> Val {
    let tag = head(xloc);
    let val = tail(xloc);
    if al_eq(tag, sym("xmm")) {
        if (val == xreg) {
            st
        } else if al_truthy(&(xa_be_x64_fr_has_simd(fr))) {
            let tmp3 = xa_be_x64_fr_tmp3(fr);
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![98, 5, tmp3, xreg], __th_1);
            xa_be_x64_emit(vec![97, val, 5, tmp3], __th_2)
        } else {
            xa_be_x64_emit(vec![94, val, xreg], st)
        }
    } else if al_eq(tag, sym("mem")) {
        xa_be_x64_emit(vec![96, 5, val, xreg], st)
    } else if (al_eq(tag, sym("mem-simd")) || al_eq(tag, sym("mem-16tmp"))) {
        xa_be_x64_emit(vec![98, 5, val, xreg], st)
    } else if al_eq(tag, sym("gpr")) {
        xa_be_x64_emit(vec![80, val, xreg], st)
    } else if (al_eq(tag, sym("ymm")) || al_eq(tag, sym("mem-ymm"))) {
        panic!("{}", concat("x64 SIMD: 128-bit store to a 256-bit location ", format_sexp(xloc)));
    } else {
        st
    }
}

/// Narrow a widened 256-bit location to its 128-bit view: `ymm` -> `xmm` register, `mem-ymm` temp -> `mem-simd`.
pub fn xa_be_x64_narrow_xloc(xloc: Val) -> Val {
    if al_eq(head(xloc), sym("ymm")) {
        cons(sym("xmm"), tail(xloc))
    } else if al_eq(head(xloc), sym("mem-ymm")) {
        cons(sym("mem-simd"), tail(xloc))
    } else {
        xloc
    }
}

/// Emit a move between any two resolved x86-64 locations, routing mem-to-mem copies through
/// unallocated scratch r11 (two 8-byte moves for 16-byte SIMD slots). 256-bit `ymm` registers move to each other
/// (`vmovapd`) and to the 32-byte `mem-ymm` cycle temp (`vmovupd`); any other `ymm`/`mem-ymm` move is narrowed.
pub fn xa_be_x64_mov_xloc(dst_xloc: Val, src_xloc: Val, fr: Val, st: Val) -> Val {
    if (dst_xloc == src_xloc) {
        st
    } else {
        let dt = head(dst_xloc);
        let dv = tail(dst_xloc);
        let s_t = head(src_xloc);
        let sv = tail(src_xloc);
        if (al_eq(dt, sym("ymm")) ||
            al_eq(s_t, sym("ymm")) ||
            al_eq(dt, sym("mem-ymm")) ||
            al_eq(s_t, sym("mem-ymm"))) {
            if (al_eq(dt, sym("ymm")) && al_eq(s_t, sym("ymm"))) {
                xa_be_x64_emit(vec![164, dv, sv], st)
            } else if (al_eq(dt, sym("ymm")) && al_eq(s_t, sym("mem-ymm"))) {
                xa_be_x64_emit(vec![106, dv, 5, sv], st)
            } else if (al_eq(dt, sym("mem-ymm")) && al_eq(s_t, sym("ymm"))) {
                xa_be_x64_emit(vec![107, 5, dv, sv], st)
            } else if (al_eq(dt, sym("mem-ymm")) && al_eq(s_t, sym("mem-ymm"))) {
                panic!("{}", "x64 SIMD: 256-bit cycle temp copied onto itself");
            } else {
                xa_be_x64_mov_xloc(xa_be_x64_narrow_xloc(dst_xloc), xa_be_x64_narrow_xloc(src_xloc), fr, st)
            }
        } else if al_eq(dt, sym("gpr")) {
            xa_be_x64_load_gpr(src_xloc, dv, st)
        } else if al_eq(s_t, sym("gpr")) {
            xa_be_x64_store_gpr(dst_xloc, sv, st)
        } else if al_eq(dt, sym("xmm")) {
            xa_be_x64_load_xmm(src_xloc, dv, fr, st)
        } else if al_eq(s_t, sym("xmm")) {
            xa_be_x64_store_xmm(dst_xloc, sv, fr, st)
        } else if ((al_eq(dt, sym("mem-simd")) || al_eq(dt, sym("mem-16tmp"))) &&
            (al_eq(s_t, sym("mem-simd")) || al_eq(s_t, sym("mem-16tmp")))) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![2, 11, 5, sv], __th_1);
            let __th_3 = xa_be_x64_emit(vec![3, 5, dv, 11], __th_2);
            let __th_4 = xa_be_x64_emit(vec![2, 11, 5, al_wrap((sv + 8))], __th_3);
            xa_be_x64_emit(vec![3, 5, al_wrap((dv + 8)), 11], __th_4)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![2, 11, 5, sv], __th_1);
            xa_be_x64_emit(vec![3, 5, dv, 11], __th_2)
        }
    }
}

/// Lower a cycle-free sequence of RA parallel-copy moves into concrete x86-64 instructions.
pub fn xa_be_x64_emit_parcopy_movs(movs: Val, fr: Val, st: Val) -> Val {
    if movs.is_none() {
        st
    } else {
        let m = head(movs);
        let dloc = xa_be_x64_resolve_loc(nth(1, m), fr);
        let sloc = xa_be_x64_resolve_loc(nth(2, m), fr);
        xa_be_x64_emit_parcopy_movs(tail(movs), fr, xa_be_x64_mov_xloc(dloc, sloc, fr, st))
    }
}

/// Allocate a parallel-safe, unique static data label prefixed with the module's object prefix.
pub fn xa_be_x64_new_data_lbl(pfx: Val, st: Val) -> Val {
    let lp = xa_cmod_next_id(nth(2, st));
    let cm1 = tail(lp);
    cons(xa_obj_sym(pfx, head(lp), cm1), vec![nth(0, st), nth(1, st), cm1])
}

/// Emit an 8B-aligned immutable static f64 heap box (header 4312 + raw bits) in .data
/// and load its tag-5 pointer into reg.
pub fn xa_be_x64_emit_static_f64_box(bits: Val, reg: Val, st: Val) -> Val {
    let lp = xa_be_x64_new_data_lbl("xbx_df64_", st);
    let lbl = head(lp);
    let st1 = tail(lp);
    let __th_1 = {
        let __th_1 = nth(2, st1);
        let __th_2 = xa_cmod_emit_data(vec![50], __th_1);
        let __th_3 = xa_cmod_emit_data(vec![0, lbl], __th_2);
        let __th_4 = xa_cmod_emit_data(vec![46, 4312], __th_3);
        xa_cmod_emit_data(vec![46, bits], __th_4)
    };
    let __th_2 = vec![nth(0, st1), nth(1, st1), __th_1];
    let __th_3 = xa_be_x64_emit(vec![15, reg, lbl], __th_2);
    xa_be_x64_emit(vec![11, reg, 5], __th_3)
}

/// Append a raw string .data record: 8-aligned label, the bytes, then 1..8 NULs so it stays NUL-terminated AND ends
/// 8-aligned. Records after it assume an aligned start (a static closure at an odd address tags as 5, "Not callable").
pub fn xa_be_x64_emit_raw_str_data(lbl: Val, payload: Val, cm: Val) -> Val {
    let n = payload.len();
    let __th_1 = cm;
    let __th_2 = xa_cmod_emit_data(vec![50], __th_1);
    let __th_3 = xa_cmod_emit_data(vec![0, lbl], __th_2);
    let __th_4 = xa_cmod_emit_data(vec![48, payload], __th_3);
    xa_cmod_emit_data(vec![49, al_wrap((xa_be_x64_align_up(al_wrap((n + 1)), 8) - n))], __th_4)
}

/// Self-test helper: a (data "rs" "raw" s) operand of every length n..0, materialized by xa-be-x64-load-const-reg and laid
/// out from an odd offset, must get an 8-aligned label and >= 1 NUL, and end 8-aligned.
pub fn xa_be_x64_raw_str_align_ok_p(n: Val) -> Val {
    if (n < 0) {
        true
    } else {
        let dm = map_put(HashMap::new(), "rs", vec![
            "raw",
            (&"0123456789abcdefghijklmnopqrstuvwxyz"[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        ]);
        let st = xa_be_x64_load_const_reg(vec![sym("imm-data"), "rs"], 0, None, dm, vec![None, None, xa_cmod_new()]);
        let items = reverse(xa_cmod_xcmdata(nth(2, st)));
        let p1 = xa_pass1_loop(items, 3, 0, None);
        let li = nth(1, items);
        if ((head(li) == 0) &&
            (xa_lookup_label(nth(1, li), tail(p1)) == 8) &&
            (head(p1) == al_wrap((8 + xa_be_x64_align_up(al_wrap((n + 1)), 8))))) {
            xa_be_x64_raw_str_align_ok_p(al_wrap((n - 1)))
        } else {
            None
        }
    }
}

/// Self-test helper: an xa-rt-data-bclo static closure record laid out from an odd offset must self-align to 8 (its
/// tagged value is address + 4) and span exactly 40 bytes.
pub fn xa_be_x64_bclo_align_ok_p() -> Val {
    let p1 = xa_pass1_loop(reverse(xa_rt_data_bclo("c", "f", 1, None)), 3, 0, None);
    ((xa_lookup_label("c", tail(p1)) == 8) && (head(p1) == 48))
}

/// Pack a list of byte values little-endian into 64-bit data words in the module data section.
pub fn xa_be_x64_emit_byte_list_data(xs: Val, cm: Val) -> Val {
    if xs.is_none() {
        cm
    } else {
        let b0 = (head(xs) & 255);
        let r1 = tail(xs);
        let b1 = (if pairp(r1) { (head(r1) & 255) } else { 0 });
        let r2 = (if pairp(r1) { tail(r1) } else { None });
        let b2 = (if pairp(r2) { (head(r2) & 255) } else { 0 });
        let r3 = (if pairp(r2) { tail(r2) } else { None });
        let b3 = (if pairp(r3) { (head(r3) & 255) } else { 0 });
        let r4 = (if pairp(r3) { tail(r3) } else { None });
        let b4 = (if pairp(r4) { (head(r4) & 255) } else { 0 });
        let r5 = (if pairp(r4) { tail(r4) } else { None });
        let b5 = (if pairp(r5) { (head(r5) & 255) } else { 0 });
        let r6 = (if pairp(r5) { tail(r5) } else { None });
        let b6 = (if pairp(r6) { (head(r6) & 255) } else { 0 });
        let r7 = (if pairp(r6) { tail(r6) } else { None });
        let b7 = (if pairp(r7) { (head(r7) & 255) } else { 0 });
        let rest = (if pairp(r7) { tail(r7) } else { None });
        let lo32 = (b0 + ((b1 * 256) + ((b2 * 65536) + (b3 * 16777216))));
        let hi32 = (b4 + ((b5 * 256) + ((b6 * 65536) + (b7 * 16777216))));
        let qw = xa_be_x64_u64_to_i64((lo32 + (hi32 * 4294967296)));
        xa_be_x64_emit_byte_list_data(rest, xa_cmod_emit_data(vec![46, qw], cm))
    }
}

/// Emit a sequence of 64-bit integer words into the module data section.
pub fn xa_be_x64_emit_i64_list_data(xs: Val, cm: Val) -> Val {
    if xs.is_none() {
        cm
    } else {
        xa_be_x64_emit_i64_list_data(tail(xs), xa_cmod_emit_data(vec![46, head(xs)], cm))
    }
}

/// Pack pairs of 32-bit integers little-endian into 64-bit words in the module data section.
pub fn xa_be_x64_emit_i32_list_data(xs: Val, cm: Val) -> Val {
    if xs.is_none() {
        cm
    } else {
        let w0 = al_mod((head(xs) + 4294967296), 4294967296);
        let w1 = (if pairp(tail(xs)) { al_mod((head(tail(xs)) + 4294967296), 4294967296) } else { 0 });
        let rest = (if pairp(tail(xs)) { tail(tail(xs)) } else { None });
        let qw = xa_be_x64_u64_to_i64((w0 + (w1 * 4294967296)));
        xa_be_x64_emit_i32_list_data(rest, xa_cmod_emit_data(vec![46, qw], cm))
    }
}

/// Tail-recursively convert a vector slice to a list.
pub fn xa_be_x64_vec_to_list_loop<A>(v: Vec<A>, i: i64, n: i64, acc: Vec<A>) -> Vec<A> {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_be_x64_vec_to_list_loop(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))
    }
}

/// Normalize a compile-time vector or list datum into a plain list for static data emission.
pub fn xa_be_x64_vec_to_list(v: Val) -> Val {
    if vecp(v) {
        xa_be_x64_vec_to_list_loop(v, 0, v.len(), None)
    } else {
        v
    }
}

/// Load constant operand into GPR `reg`, updating `cmod` in `st`
pub fn xa_be_x64_load_const_reg(op: Val, reg: Val, box_int_p: Val, data_map: Val, st: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    let a1 = xa_air_v_op_arg1(op);
    if al_eq(tag, sym("imm-nil")) {
        xa_be_x64_emit(vec![4, reg, 7], st)
    } else if al_eq(tag, sym("imm-t")) {
        xa_be_x64_emit(vec![16, reg, "rt_val_t"], st)
    } else if al_eq(tag, sym("imm-i")) {
        if al_truthy(&(box_int_p)) {
            if al_truthy(&(xa_be_x64_fixnum_fits(a1))) {
                xa_be_x64_emit(vec![4, reg, (a1 * 8)], st)
            } else {
                let pair = xa_cmod_intern_big(number_to_string(a1), nth(2, st));
                let lbl = xa_obj_sym("xbig_", head(pair), tail(pair));
                let st1 = vec![nth(0, st), nth(1, st), tail(pair)];
                xa_be_x64_emit(vec![16, reg, lbl], st1)
            }
        } else {
            xa_be_x64_emit(vec![4, reg, a1], st)
        }
    } else if al_eq(tag, sym("imm-sym")) {
        let low = string_downcase(a1);
        if (low == "t") {
            xa_be_x64_emit(vec![16, reg, "rt_val_t"], st)
        } else {
            let pair = xa_cmod_intern_sym(low, nth(2, st));
            let lbl = xa_obj_sym("xsym_", head(pair), tail(pair));
            let st1 = vec![nth(0, st), nth(1, st), tail(pair)];
            xa_be_x64_emit(vec![16, reg, lbl], st1)
        }
    } else if al_eq(tag, sym("imm-str")) {
        if (a1.len() == 0) {
            xa_be_x64_emit(vec![16, reg, "rt_val_empty_str"], st)
        } else {
            let pair = xa_cmod_intern_str(a1, nth(2, st));
            let lbl = xa_obj_sym("xstr_", head(pair), tail(pair));
            let st1 = vec![nth(0, st), nth(1, st), tail(pair)];
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![15, reg, lbl], __th_1);
            xa_be_x64_emit(vec![11, reg, 2], __th_2)
        }
    } else if al_eq(tag, sym("imm-f")) {
        let spbits = xa_be_x64_float_special_bits(a1);
        if (!spbits.is_none()) {
            if al_truthy(&(box_int_p)) {
                xa_be_x64_emit_static_f64_box(spbits, reg, st)
            } else {
                xa_be_x64_emit(vec![4, reg, spbits], st)
            }
        } else if al_truthy(&(xa_air_hex_imm_p(a1))) {
            let hbits = xa_be_x64_parse_hex_i64(a1);
            if al_truthy(&(box_int_p)) {
                xa_be_x64_emit_static_f64_box(hbits, reg, st)
            } else {
                xa_be_x64_emit(vec![4, reg, hbits], st)
            }
        } else {
            let fv = f64(a1);
            let pair = xa_cmod_add_quote(fv, nth(2, st));
            let lbl = xa_obj_sym("xq_", head(pair), tail(pair));
            let st1 = vec![nth(0, st), nth(1, st), tail(pair)];
            if al_truthy(&(box_int_p)) {
                xa_be_x64_emit(vec![16, reg, lbl], st1)
            } else {
                let __th_1 = st1;
                let __th_2 = xa_be_x64_emit(vec![16, reg, lbl], __th_1);
                xa_be_x64_emit(vec![2, reg, reg, 3], __th_2)
            }
        }
    } else if al_eq(tag, sym("imm-data")) {
        let entry = (if data_map.is_none() { None } else { data_map.get(a1) });
        if entry.is_none() {
            xa_be_x64_emit(vec![4, reg, 7], st)
        } else {
            let kind = nth(0, entry);
            let payload = nth(1, entry);
            if (kind == "string") {
                xa_be_x64_load_const_reg(vec![sym("imm-str"), payload], reg, box_int_p, data_map, st)
            } else if (kind == "bytes") {
                if stringp(payload) {
                    xa_be_x64_load_const_reg(vec![sym("imm-str"), payload], reg, box_int_p, data_map, st)
                } else {
                    let lp = xa_be_x64_new_data_lbl("xbx_db_", st);
                    let lbl = head(lp);
                    let st1 = tail(lp);
                    let bs = xa_be_x64_vec_to_list(payload);
                    let n = xa_list_len(bs);
                    let aligned = xa_be_x64_align_up((17 + n), 8);
                    let hdr = (16 + (aligned * 256));
                    let cm0 = {
                        let __th_1 = nth(2, st1);
                        let __th_2 = xa_cmod_emit_data(vec![50], __th_1);
                        let __th_3 = xa_cmod_emit_data(vec![0, lbl], __th_2);
                        let __th_4 = xa_cmod_emit_data(vec![46, hdr], __th_3);
                        let __th_5 = xa_cmod_emit_data(vec![46, n], __th_4);
                        xa_be_x64_emit_byte_list_data(bs, __th_5)
                    };
                    let cm1 = (if (al_mod(n, 8) == 0) { xa_cmod_emit_data(vec![46, 0], cm0) } else { cm0 });
                    let __th_1 = vec![nth(0, st1), nth(1, st1), cm1];
                    let __th_2 = xa_be_x64_emit(vec![15, reg, lbl], __th_1);
                    xa_be_x64_emit(vec![11, reg, 2], __th_2)
                }
            } else if (kind == "raw") {
                if numberp(payload) {
                    xa_be_x64_emit(vec![4, reg, payload], st)
                } else if stringp(payload) {
                    let lp = xa_be_x64_new_data_lbl("xbx_dr_", st);
                    let lbl = head(lp);
                    let st1 = tail(lp);
                    let cm1 = xa_be_x64_emit_raw_str_data(lbl, payload, nth(2, st1));
                    xa_be_x64_emit(vec![15, reg, lbl], vec![nth(0, st1), nth(1, st1), cm1])
                } else if (pairp(payload) || vecp(payload)) {
                    let lp = xa_be_x64_new_data_lbl("xbx_dr_", st);
                    let lbl = head(lp);
                    let st1 = tail(lp);
                    let bs = xa_be_x64_vec_to_list(payload);
                    let cm1 = xa_be_x64_emit_byte_list_data(bs, xa_cmod_emit_data(vec![0, lbl], xa_cmod_emit_data(vec![50], nth(2, st1))));
                    xa_be_x64_emit(vec![15, reg, lbl], vec![nth(0, st1), nth(1, st1), cm1])
                } else {
                    xa_be_x64_emit(vec![4, reg, 0], st)
                }
            } else if (kind == "symbol") {
                xa_be_x64_load_const_reg(vec![sym("imm-sym"), payload.to_string()], reg, box_int_p, data_map, st)
            } else if (kind == "bigint") {
                let dec = (if stringp(payload) { payload } else { number_to_string(payload) });
                let pair = xa_cmod_intern_big(dec, nth(2, st));
                let lbl = xa_obj_sym("xbig_", head(pair), tail(pair));
                let st1 = vec![nth(0, st), nth(1, st), tail(pair)];
                xa_be_x64_emit(vec![16, reg, lbl], st1)
            } else if (kind == "f64") {
                let s = (if f64p(payload) { f64_to_str(payload) } else { payload.to_string() });
                if (f64p(payload) && xa_be_x64_float_special_bits(s).is_none()) {
                    let pair = xa_be_x64_data_quote(kind, a1, payload, nth(2, st));
                    let lbl = xa_obj_sym("xq_", head(pair), tail(pair));
                    let st1 = vec![nth(0, st), nth(1, st), tail(pair)];
                    if al_truthy(&(box_int_p)) {
                        xa_be_x64_emit(vec![16, reg, lbl], st1)
                    } else {
                        let __th_1 = st1;
                        let __th_2 = xa_be_x64_emit(vec![16, reg, lbl], __th_1);
                        xa_be_x64_emit(vec![2, reg, reg, 3], __th_2)
                    }
                } else {
                    xa_be_x64_load_const_reg(vec![sym("imm-f"), s], reg, box_int_p, data_map, st)
                }
            } else if ((kind == "u8-vec") || (kind == "i32-vec") || (kind == "i64-vec")) {
                let lp = xa_be_x64_new_data_lbl("xbx_dtv_", st);
                let lbl = head(lp);
                let st1 = tail(lp);
                let xs = (if payload.is_none() { None } else { xa_be_x64_vec_to_list(payload) });
                let n = xa_list_len(xs);
                let knum = (if (kind == "u8-vec") { 248 } else { (if (kind == "i32-vec") { 184 } else { 136 }) });
                let eb = (if (kind == "u8-vec") { 1 } else { (if (kind == "i32-vec") { 4 } else { 8 }) });
                let aligned = xa_be_x64_align_up((16 + (n * eb)), 8);
                let hdr = (knum + (aligned * 256));
                let cm1 = {
                    let __th_1 = nth(2, st1);
                    let __th_2 = xa_cmod_emit_data(vec![50], __th_1);
                    let __th_3 = xa_cmod_emit_data(vec![0, lbl], __th_2);
                    let __th_4 = xa_cmod_emit_data(vec![46, hdr], __th_3);
                    xa_cmod_emit_data(vec![46, n], __th_4)
                };
                let __th_1 = (if (kind == "u8-vec") { xa_be_x64_emit_byte_list_data(xs, cm1) } else { (if (kind == "i32-vec") { xa_be_x64_emit_i32_list_data(xs, cm1) } else { xa_be_x64_emit_i64_list_data(xs, cm1) }) });
                let __th_2 = vec![nth(0, st1), nth(1, st1), __th_1];
                let __th_3 = xa_be_x64_emit(vec![15, reg, lbl], __th_2);
                xa_be_x64_emit(vec![11, reg, 5], __th_3)
            } else if ((kind == "pair") || (kind == "vec") || (kind == "map")) {
                let cm = nth(2, st);
                let pair = xa_be_x64_data_quote(kind, a1, payload, cm);
                let lbl = xa_obj_sym("xq_", head(pair), tail(pair));
                let st1 = vec![nth(0, st), nth(1, st), tail(pair)];
                xa_be_x64_emit(vec![16, reg, lbl], st1)
            } else {
                xa_be_x64_emit(vec![4, reg, 7], st)
            }
        }
    } else {
        xa_be_x64_emit(vec![4, reg, 7], st)
    }
}

/// Look up an AIR vreg's pre-resolved concrete x86-64 operand in O(1) (frame slot 25: the vreg-id-indexed vector of
/// `xa-be-x64-build-xloc-vec`, or a `vname -> xloc` map), falling back to exact error diagnostics on a miss.
pub fn xa_be_x64_vreg_loc(vname: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    let xm = al_at(fr, 25);
    if vecp(xm) {
        let vid = xa_air_ra_vmap_get(vmap, vname);
        let xloc = (if (numberp(vid) && (vid >= 0) && (vid < xm.len())) { al_vec_ref(xm, vid) } else { None });
        if xloc.is_none() {
            xa_be_x64_vreg_loc_slow(vname, vid, loc_map, fr)
        } else {
            xloc
        }
    } else {
        let xloc = xm.get(vname);
        if xloc.is_none() {
            xa_be_x64_vreg_loc_slow(vname, xa_air_ra_vmap_get(vmap, vname), loc_map, fr)
        } else {
            xloc
        }
    }
}

/// Checked resolution of a vreg (`vid`: its id, nil when unknown) with no pre-resolved operand.
pub fn xa_be_x64_vreg_loc_slow(vname: Val, vid: Val, loc_map: Val, fr: Val) -> Val {
    if vid.is_none() {
        panic!("{}", concat("Unknown AIR vreg: ", vname));
    } else {
        let loc = loc_map.get(vid);
        if loc.is_none() {
            panic!("{}", concat("Unallocated AIR vreg: ", vname));
        } else if stringp(loc) {
            let gid = xa_be_x64_gpr_id(loc);
            if (gid >= 0) {
                cons(sym("gpr"), gid)
            } else {
                let xid = xa_be_x64_xmm_id(loc);
                if (xid >= 0) {
                    cons(sym("xmm"), xid)
                } else {
                    panic!("{}", concat("Unknown x64 register: ", loc));
                }
            }
        } else {
            let rep = xa_air_ra_vrep_get(xa_be_x64_fr_vrep_m(fr), vid);
            let simd_p = ((!rep.is_none()) && (rep == "simd"));
            xa_be_x64_resolve_loc_typed(loc, simd_p, fr)
        }
    }
}

/// Load either a vreg or a constant AIR operand into a target GPR.
pub fn xa_be_x64_load_op_gpr(op: Val, reg: Val, loc_map: Val, vmap: Val, fr: Val, box_int_p: Val, data_map: Val, st: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        xa_be_x64_load_gpr(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr), reg, st)
    } else {
        xa_be_x64_load_const_reg(op, reg, box_int_p, data_map, st)
    }
}

/// Load a vreg or constant AIR operand into an XMM register (routing immediates via r11 + movq).
pub fn xa_be_x64_load_op_xmm(op: Val, xreg: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    if al_eq(tag, sym("var")) {
        xa_be_x64_load_xmm(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr), xreg, fr, st)
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_const_reg(op, 11, None, data_map, __th_1);
        xa_be_x64_emit(vec![79, xreg, 11], __th_2)
    }
}

/// Extract a sign-extended imm32 value for direct mov qword [mem], imm32 stores, or nil if unencodable.
pub fn xa_be_x64_const_i32_if_ok(op: Val, box_int_p: Val, data_map: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    let a1 = xa_air_v_op_arg1(op);
    if al_eq(tag, sym("imm-nil")) {
        7
    } else if al_eq(tag, sym("imm-i")) {
        if al_truthy(&(box_int_p)) {
            if al_truthy(&(xa_be_x64_fixnum_fits(a1))) {
                let v = (a1 * 8);
                if al_truthy(&(xa_be_x64_i32_fits(v))) {
                    v
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_truthy(&(xa_be_x64_i32_fits(a1))) {
            a1
        } else {
            None
        }
    } else if al_eq(tag, sym("imm-data")) {
        let entry = (if data_map.is_none() { None } else { data_map.get(a1) });
        if ((!entry.is_none()) &&
            (nth(0, entry) == "raw") &&
            numberp(nth(1, entry)) &&
            al_truthy(&(xa_be_x64_i32_fits(nth(1, entry))))) {
            nth(1, entry)
        } else {
            None
        }
    } else {
        None
    }
}

/// Materialize a constant AIR operand directly into a GPR or memory slot (using mov-mi64 when imm32 fits).
pub fn xa_be_x64_store_const_xloc(dst_xloc: Val, op: Val, box_int_p: Val, data_map: Val, st: Val) -> Val {
    if al_eq(head(dst_xloc), sym("gpr")) {
        xa_be_x64_load_const_reg(op, tail(dst_xloc), box_int_p, data_map, st)
    } else {
        let imm32 = if al_eq(head(dst_xloc), sym("mem")) {
            xa_be_x64_const_i32_if_ok(op, box_int_p, data_map)
        } else {
            None
        };
        if (!imm32.is_none()) {
            xa_be_x64_emit(vec![142, 5, tail(dst_xloc), imm32], st)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_const_reg(op, 11, box_int_p, data_map, __th_1);
            xa_be_x64_store_gpr(dst_xloc, 11, __th_2)
        }
    }
}

/// Move any AIR operand (vreg or constant) into any resolved destination (GPR, XMM, or memory).
pub fn xa_be_x64_move_op_to_xloc(dst_xloc: Val, op: Val, loc_map: Val, vmap: Val, fr: Val, box_int_p: Val, data_map: Val, st: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        let sloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr);
        xa_be_x64_mov_xloc(dst_xloc, sloc, fr, st)
    } else if al_eq(head(dst_xloc), sym("xmm")) {
        xa_be_x64_load_op_xmm(op, tail(dst_xloc), loc_map, vmap, fr, data_map, st)
    } else {
        xa_be_x64_store_const_xloc(dst_xloc, op, box_int_p, data_map, st)
    }
}

/// Decode low-level MIR constraints once: low 3 bits are the fixed-use family,
/// 8 prefers tying the result to input zero, and 16/32 fix result zero to rax/rdx.
// local
fn xa_be_x64_mir_l_constraints(op: Val, c2: Val) -> Val {
    match c2 {
        97 => {
            if ((op == "l.add") || (op == "l.and") || (op == "l.add.ovf") || (op == "l.add.c")) {
                8
            } else {
                0
            }
        }
        115 => {
            if (op == "l.sdiv") {
                17
            } else if (op == "l.srem") {
                33
            } else if (op == "l.sys") {
                21
            } else if ((op == "l.shl") || (op == "l.shr") || (op == "l.sar")) {
                10
            } else if ((op == "l.sub") || (op == "l.sub.ovf") || (op == "l.sub.c")) {
                8
            } else {
                0
            }
        }
        117 => {
            if (op == "l.udiv") {
                17
            } else if ((op == "l.urem") || (op == "l.umulh")) {
                33
            } else {
                0
            }
        }
        109 => {
            if (op == "l.mulh") {
                33
            } else if (op == "l.memcpy") {
                4
            } else {
                0
            }
        }
        99 => {
            if (op == "l.cas") {
                19
            } else if (op == "l.cycles") {
                16
            } else {
                0
            }
        }
        111 => {
            if (op == "l.or") {
                8
            } else {
                0
            }
        }
        120 => {
            if (op == "l.xor") {
                8
            } else {
                0
            }
        }
        102 => {
            if ((op == "l.fadd") ||
                (op == "l.fsub") ||
                (op == "l.fmul") ||
                (op == "l.fdiv") ||
                (op == "l.fmin") ||
                (op == "l.fmax")) {
                8
            } else {
                0
            }
        }
        112 => {
            if (op == "l.ptr.add") {
                8
            } else {
                0
            }
        }
        _ => {
            0
        }
    }
}

/// Cache the ABI register lists and GPR count for a fixed call or return's operand walk, plus the layout `lay` (call
/// or function layout, nil for today's convention) at element 6 and `ret-p` (read FP results, not arguments) at 7.
// local
fn xa_be_x64_mir_call_use_cfg(target: Val, ret_p: Val, lay: Val) -> Val {
    let regs = (if al_truthy(&(ret_p)) { xa_air_ra_tgt_rets(target) } else { xa_air_ra_tgt_args(target) });
    vec![0, regs, xa_air_ra_tgt_fp(target), true, 2, xa_list_len(regs), lay, ret_p]
}

/// Fast path when an instruction has NO fixed-register operand constraints (90%+ of MIR instructions).
/// When `has-fp-p` is nil, skips `vrep-m` lookup and 3 string comparisons per operand.
pub fn xa_be_x64_mir_add_uses_nofixed_int(raw_args: Val, vmap: Val, acc: Val) -> Val {
    if raw_args.is_none() {
        reverse(acc)
    } else {
        let a = head(raw_args);
        if (!(al_eq(xa_air_v_op_tag(a), sym("var")))) {
            xa_be_x64_mir_add_uses_nofixed_int(tail(raw_args), vmap, acc)
        } else {
            let vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a));
            if vid.is_none() {
                xa_be_x64_mir_add_uses_nofixed_int(tail(raw_args), vmap, acc)
            } else {
                xa_be_x64_mir_add_uses_nofixed_int(tail(raw_args), vmap, cons(xa_air_ra_mk_use(vid, sym("any")), acc))
            }
        }
    }
}

/// Fast path when an instruction has NO fixed-register operand constraints in a function with FP/SIMD vregs.
pub fn xa_be_x64_mir_add_uses_nofixed(raw_args: Val, vmap: Val, vrep_m: Val, acc: Val) -> Val {
    if raw_args.is_none() {
        reverse(acc)
    } else {
        let a = head(raw_args);
        if (!(al_eq(xa_air_v_op_tag(a), sym("var")))) {
            xa_be_x64_mir_add_uses_nofixed(tail(raw_args), vmap, vrep_m, acc)
        } else {
            let vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a));
            if vid.is_none() {
                xa_be_x64_mir_add_uses_nofixed(tail(raw_args), vmap, vrep_m, acc)
            } else {
                let rep0 = xa_air_ra_vrep_get(vrep_m, vid);
                let con = if ((!rep0.is_none()) && ((rep0 == "f64") || (rep0 == "f32") || (rep0 == "simd"))) {
                    sym("fp")
                } else {
                    sym("any")
                };
                xa_be_x64_mir_add_uses_nofixed(tail(raw_args), vmap, vrep_m, cons(xa_air_ra_mk_use(vid, con), acc))
            }
        }
    }
}

/// Detect whether any vreg in the function has FP or SIMD representation so integer-only functions skip vrep-m lookups.
pub fn xa_be_x64_vregs_has_fp_p(vregs: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let rep = xa_air_ra_vreg_rep(al_vec_ref(vregs, i));
        if ((rep == "f64") || (rep == "f32") || (rep == "simd")) {
            true
        } else {
            xa_be_x64_vregs_has_fp_p(vregs, al_wrap((i + 1)), n)
        }
    }
}

/// Translate AIR operand uses into MIR RA use constraints (SysV call/ret regs, rax for div/mulh/cas,
/// rcx for shifts, rdi/rsi/rdx for memcpy, Linux syscall regs), relaxing duplicate fixed uses of one vreg.
pub fn xa_be_x64_mir_add_uses_raw(raw_args: Val, raw_idx: Val, vmap: Val, vrep_m: Val, ucfg: Val, gidx: Val, fidx: Val, fixed_seen: Val, acc: Val) -> Val {
    if raw_args.is_none() {
        reverse(acc)
    } else {
        let a = head(raw_args);
        if (!(al_eq(xa_air_v_op_tag(a), sym("var")))) {
            xa_be_x64_mir_add_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, ucfg, gidx, fidx, fixed_seen, acc)
        } else {
            let vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a));
            if vid.is_none() {
                xa_be_x64_mir_add_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, ucfg, gidx, fidx, fixed_seen, acc)
            } else {
                let rep0 = (if vrep_m.is_none() { None } else { xa_air_ra_vrep_get(vrep_m, vid) });
                let fp_or_simd = ((!rep0.is_none()) && ((rep0 == "f64") || ((rep0 == "f32") || (rep0 == "simd"))));
                let ukind = nth(0, ucfg);
                let targs = nth(1, ucfg);
                let tfp = nth(2, ucfg);
                let fixed_call_p = nth(3, ucfg);
                let cas_old_idx = nth(4, ucfg);
                let n_targs = nth(5, ucfg);
                let con_raw = (if al_truthy(&(fixed_call_p)) { (if al_truthy(&(fp_or_simd)) { if al_truthy(&(if al_truthy(&(nth(7, ucfg))) {
                        xa_air_int_fp_ret_reg_p(nth(6, ucfg), fidx)
                    } else {
                        xa_air_int_fp_arg_reg_p(nth(6, ucfg), fidx)
                    })) {
                    vec![sym("fixed"), nth(fidx, tfp)]
                } else {
                    sym("fp")
                } } else { (if (gidx < n_targs) { vec![sym("fixed"), nth(gidx, targs)] } else { sym("any") }) }) } else { (if ((ukind == 1) && (raw_idx == 0)) { vec![sym("fixed"), "rax"] } else { (if ((ukind == 2) && (raw_idx == 1)) { vec![sym("fixed"), "rcx"] } else { (if ((ukind == 3) && (raw_idx == cas_old_idx)) { vec![sym("fixed"), "rax"] } else { (if ((ukind == 4) && (raw_idx == 0)) { vec![sym("fixed"), "rdi"] } else { (if ((ukind == 4) && (raw_idx == 1)) { vec![sym("fixed"), "rsi"] } else { (if ((ukind == 4) && (raw_idx == 2)) { vec![sym("fixed"), "rdx"] } else { (if ((ukind == 5) && (raw_idx < 7)) { vec![sym("fixed"), nth(raw_idx, vec!["rax", "rdi", "rsi", "rdx", "r10", "r8", "r9"])] } else { (if al_truthy(&(fp_or_simd)) { sym("fp") } else { sym("any") }) }) }) }) }) }) }) }) });
                let is_fixed = (pairp(con_raw) && al_eq(head(con_raw), sym("fixed")));
                let dup_fixed = if al_truthy(&(is_fixed)) {
                    ((!fixed_seen.is_none()) && fixed_seen.contains_key(vid))
                } else {
                    None
                };
                let con = if al_truthy(&(dup_fixed)) {
                    (if al_truthy(&(fp_or_simd)) { sym("fp") } else { sym("any") })
                } else {
                    con_raw
                };
                let fseen1 = if (al_truthy(&(is_fixed)) && (!al_truthy(&(dup_fixed)))) {
                    map_put((if fixed_seen.is_none() { HashMap::new() } else { fixed_seen }), vid, true)
                } else {
                    fixed_seen
                };
                let gidx1 = if (al_truthy(&(fixed_call_p)) && (!al_truthy(&(fp_or_simd)))) {
                    al_wrap((gidx + 1))
                } else {
                    gidx
                };
                let fidx1 = if (al_truthy(&(fixed_call_p)) && al_truthy(&(fp_or_simd))) {
                    al_wrap((fidx + 1))
                } else {
                    fidx
                };
                xa_be_x64_mir_add_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, ucfg, gidx1, fidx1, fseen1, cons(xa_air_ra_mk_use(vid, con), acc))
            }
        }
    }
}

/// Use index the destination of a SIMD op prefers to share (RA `tied` hint), or nil: `v.fma` accumulates into its
/// addend (vfmadd231 dst = a*b + dst), 128-bit `v.add`/`v.mul`/`v.div`/`v.cmpeq` are 2-address SSE (dst op= src),
/// and a `v.extract`/`v.widen`/`v.sqrt` reusing its dying source register needs no copy.
pub fn xa_be_x64_mir_v_tie_idx(opstr: Val, raw_args: Val, dsts: Val) -> Val {
    if (opstr == "v.fma") {
        if ((xa_list_len(raw_args) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, raw_args)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, raw_args)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, raw_args)), sym("var"))) {
            2
        } else {
            None
        }
    } else if ((opstr == "v.add") ||
        (opstr == "v.sub") ||
        (opstr == "v.mul") ||
        (opstr == "v.min") ||
        (opstr == "v.max") ||
        (opstr == "v.cmpeq") ||
        (opstr == "v.cmpgt") ||
        (opstr == "v.or") ||
        (opstr == "v.and") ||
        (opstr == "v.xor") ||
        (opstr == "v.div")) {
        if (pairp(raw_args) &&
            al_eq(xa_air_v_op_tag(head(raw_args)), sym("var")) &&
            pairp(dsts) &&
            (xa_air_type_bytes(xa_air_v_dst_type(head(dsts))) <= 16)) {
            0
        } else {
            None
        }
    } else if ((opstr == "v.extract") ||
        (opstr == "v.widen") ||
        (opstr == "v.sqrt") ||
        (opstr == "v.pack") ||
        (opstr == "v.packh")) {
        let src = if (pairp(raw_args) && al_eq(xa_air_v_op_tag(head(raw_args)), sym("imm-type"))) {
            tail(raw_args)
        } else {
            raw_args
        };
        if (pairp(src) && al_eq(xa_air_v_op_tag(head(src)), sym("var"))) {
            0
        } else {
            None
        }
    } else {
        None
    }
}

/// Fast-path def list builder for integer/val-only functions (no FP/SIMD vregs, skips vrep-m lookups).
pub fn xa_be_x64_mir_build_defs_int(dvids: Val, idx: Val, fixed0: Val, trets: Val, n_trets: Val, call_or_ret: Val, tied0_ok: Val, gidx: Val, acc: Val) -> Val {
    if dvids.is_none() {
        reverse(acc)
    } else {
        let vid = head(dvids);
        let con = (if ((idx == 0) && (!fixed0.is_none())) { vec![sym("fixed"), fixed0] } else { (if ((idx == 0) && al_truthy(&(tied0_ok))) { vec![sym("tied"), (if numberp(tied0_ok) { tied0_ok } else { 0 })] } else { (if al_truthy(&(call_or_ret)) { (if (gidx < n_trets) { vec![sym("fixed"), nth(gidx, trets)] } else { sym("any") }) } else { sym("any") }) }) });
        let gidx1 = (if al_truthy(&(call_or_ret)) { al_wrap((gidx + 1)) } else { gidx });
        xa_be_x64_mir_build_defs_int(tail(dvids), al_wrap((idx + 1)), fixed0, trets, n_trets, call_or_ret, tied0_ok, gidx1, cons(xa_air_ra_mk_def(vid, con), acc))
    }
}

/// Attach x86-64 RA definition constraints across both GPR and FP/SIMD vregs.
pub fn xa_be_x64_mir_build_defs_loop(dvids: Val, idx: Val, vrep_m: Val, fixed0: Val, trets: Val, n_trets: Val, tfp: Val, call_or_ret: Val, tied0_ok: Val, gidx: Val, fidx: Val, acc: Val, lay: Val) -> Val {
    if vrep_m.is_none() {
        xa_be_x64_mir_build_defs_int(dvids, idx, fixed0, trets, n_trets, call_or_ret, tied0_ok, gidx, acc)
    } else if dvids.is_none() {
        reverse(acc)
    } else {
        let vid = head(dvids);
        let rep0 = xa_air_ra_vrep_get(vrep_m, vid);
        let fp_or_simd = ((!rep0.is_none()) && ((rep0 == "f64") || ((rep0 == "f32") || (rep0 == "simd"))));
        let con = (if ((idx == 0) && (!fixed0.is_none())) { vec![sym("fixed"), fixed0] } else { (if ((idx == 0) && al_truthy(&(tied0_ok))) { vec![sym("tied"), (if numberp(tied0_ok) { tied0_ok } else { 0 })] } else { (if al_truthy(&(call_or_ret)) { (if al_truthy(&(fp_or_simd)) { if al_truthy(&(xa_air_int_fp_ret_reg_p(lay, fidx))) {
            vec![sym("fixed"), nth(fidx, tfp)]
        } else {
            sym("fp")
        } } else { (if (gidx < n_trets) { vec![sym("fixed"), nth(gidx, trets)] } else { sym("any") }) }) } else { (if al_truthy(&(fp_or_simd)) { sym("fp") } else { sym("any") }) }) }) });
        let gidx1 = if (al_truthy(&(call_or_ret)) && (!al_truthy(&(fp_or_simd)))) {
            al_wrap((gidx + 1))
        } else {
            gidx
        };
        let fidx1 = if (al_truthy(&(call_or_ret)) && al_truthy(&(fp_or_simd))) {
            al_wrap((fidx + 1))
        } else {
            fidx
        };
        xa_be_x64_mir_build_defs_loop(tail(dvids), al_wrap((idx + 1)), vrep_m, fixed0, trets, n_trets, tfp, call_or_ret, tied0_ok, gidx1, fidx1, cons(xa_air_ra_mk_def(vid, con), acc), lay)
    }
}

/// Attach result ABI constraints for calls (from the result half of the call's layout `lay`, nil for today's
/// convention), or default constraints for other non-l instructions.
// local
fn xa_be_x64_mir_build_call_defs(dvids: Val, vrep_m: Val, target: Val, call_p: Val, lay: Val) -> Val {
    let trets = (if al_truthy(&(call_p)) { xa_air_ra_tgt_rets(target) } else { None });
    xa_be_x64_mir_build_defs_loop(dvids, 0, vrep_m, None, trets, xa_list_len(trets), (if al_truthy(&(call_p)) { xa_air_ra_tgt_fp(target) } else { None }), call_p, None, 0, 0, None, lay)
}

/// Lower one AIR instruction to an RA MIR instruction with exact safepoint/call/arena/catch
/// flags, hardware clobber sets, and fixed/tied operand constraints.
pub fn xa_be_x64_mir_inst(ins: Val, vmap: Val, vrep_m: Val, target: Val, all_caller_clobs: Val) -> Val {
    let op0 = xa_air_inst_op(ins);
    let opstr = (if stringp(op0) { op0 } else { op0.to_string() });
    let c0 = (if (opstr.len() > 0) { al_at(opstr, 0) } else { 0 });
    xa_be_x64_mir_inst_op(ins, opstr, c0, vmap, vrep_m, target, all_caller_clobs, None)
}

/// Returns the x86-64 register clobber list for an `l.*` op with decoded constraint mask `con` (shared by MIR lowering and LSR).
pub fn xa_be_x64_mir_l_clobbers_con(opstr: Val, c2: i64, con: i64, raw_args: Val, all_caller_clobs: Val) -> Val {
    let ukind = (con & 7);
    if ((c2 == 97) && (opstr == "l.alloc")) {
        vec!["rax", "rcx"]
    } else if (((c2 == 97) && (opstr == "l.alloc.fill")) ||
        ((c2 == 115) && (opstr == "l.store.wb")) ||
        ((c2 == 109) && (opstr == "l.memset"))) {
        all_caller_clobs
    } else if ((c2 == 105) && (opstr == "l.isa")) {
        vec!["rax", "rcx", "rdx", "flags"]
    } else if ((c2 == 99) && (opstr == "l.cpu.has") && (!al_truthy(&(xa_be_x64_cpu_has_flag_p(raw_args))))) {
        vec!["rax", "rcx", "rdx"]
    } else if ((ukind == 1) || (con == 16)) {
        vec!["rax", "rdx"]
    } else if ((ukind == 2) &&
        pairp(tail(raw_args)) &&
        (!(al_eq(xa_air_v_op_tag(head(tail(raw_args))), sym("imm-i"))))) {
        vec!["rcx"]
    } else if (ukind == 3) {
        vec!["rax"]
    } else if (ukind == 4) {
        vec!["rdi", "rsi", "rdx", "rcx"]
    } else if (ukind == 5) {
        vec!["rax", "rcx", "r11", "rdi", "rsi", "rdx", "r10", "r8", "r9"]
    } else {
        None
    }
}

/// Returns the x86-64 register clobber list for an `l.*` AIR-L instruction (delegates to `xa-be-x64-mir-l-clobbers-con`).
pub fn xa_be_x64_mir_l_clobbers(opstr: Val, c2: i64, raw_args: Val, all_caller_clobs: Val) -> Val {
    xa_be_x64_mir_l_clobbers_con(opstr, c2, xa_be_x64_mir_l_constraints(opstr, c2), raw_args, all_caller_clobs)
}

/// Lower an instruction using the opcode already decoded by the MIR block walk.
// local
fn xa_be_x64_mir_inst_op(ins: Val, opstr: Val, c0: Val, vmap: Val, vrep_m: Val, target: Val, all_caller_clobs: Val, nogc_fns: Val) -> Val {
    let raw_args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    let def_vids = (if dsts.is_none() { None } else { (if tail(dsts).is_none() { {
        let dv = xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(head(dsts)));
        if dv.is_none() {
            None
        } else {
            vec![dv]
        }
    } } else { xa_air_ra_bridge_dst_vids(dsts, vmap, None) }) });
    if (c0 == 108) {
        let c2 = (if (opstr.len() > 2) { al_at(opstr, 2) } else { 0 });
        let alloc_p = ((c2 == 97) && ((opstr == "l.alloc") || (opstr == "l.alloc.fill")));
        let cold_alloc_p = (if al_truthy(&(alloc_p)) { (opstr == "l.alloc") } else { None });
        let flags = (if al_truthy(&(cold_alloc_p)) { 257 } else { (if al_truthy(&(alloc_p)) { 1 } else { 0 }) });
        let con = xa_be_x64_mir_l_constraints(opstr, c2);
        let ukind = (con & 7);
        let clobbers = xa_be_x64_mir_l_clobbers_con(opstr, c2, con, raw_args, all_caller_clobs);
        let uses = if (ukind == 0) {
            if vrep_m.is_none() {
                xa_be_x64_mir_add_uses_nofixed_int(raw_args, vmap, None)
            } else {
                xa_be_x64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, None)
            }
        } else {
            {
                let cas_old_idx = if ((ukind == 3) && pairp(raw_args) && al_eq(xa_air_v_op_tag(head(raw_args)), sym("imm-type"))) {
                    3
                } else {
                    2
                };
                xa_be_x64_mir_add_uses_raw(raw_args, 0, vmap, vrep_m, vec![ukind, None, None, None, cas_old_idx, 0], 0, 0, None, None)
            }
        };
        let tied0_ok = if ((con & 8) == 8) {
            (if pairp(uses) { xa_air_ra_bridge_raw_arg0_var_p(raw_args) } else { None })
        } else {
            None
        };
        let fixed0 = {
            match (con & 48) {
                16 => {
                    "rax"
                }
                32 => {
                    "rdx"
                }
                _ => {
                    None
                }
            }
        };
        let defs = (if def_vids.is_none() { None } else { (if ((c2 == 99) && (opstr == "l.clo.self")) { None } else { (if (vrep_m.is_none() && tail(def_vids).is_none()) { vec![
            xa_air_ra_mk_def(
                head(def_vids),
                (if (!fixed0.is_none()) { vec![sym("fixed"), fixed0] } else { (if al_truthy(&(tied0_ok)) { vec![sym("tied"), 0] } else { sym("any") }) })
            )
        ] } else { xa_be_x64_mir_build_defs_loop(def_vids, 0, vrep_m, fixed0, None, 0, None, None, tied0_ok, 0, 0, None, None) }) }) });
        xa_air_ra_mk_minst(opstr, uses, defs, clobbers, flags)
    } else if (c0 == 118) {
        let uses = xa_be_x64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, None);
        let tie = if (pairp(uses) && pairp(def_vids)) {
            xa_be_x64_mir_v_tie_idx(opstr, raw_args, xa_air_inst_dsts(ins))
        } else {
            None
        };
        let defs = if def_vids.is_none() {
            None
        } else {
            xa_be_x64_mir_build_defs_loop(def_vids, 0, vrep_m, None, None, 0, None, None, tie, 0, 0, None, None)
        };
        xa_air_ra_mk_minst(opstr, uses, defs, None, 0)
    } else {
        let attrs = xa_air_inst_attrs(ins);
        let rt_call_p = ((c0 == 99) && (opstr == "call.rt"));
        let ext_call_p = ((c0 == 99) && (opstr == "call.ext"));
        let ext_raw_p = ((c0 == 99) && (opstr == "call.ext.raw"));
        let rt_callee = if (al_truthy(&(rt_call_p)) && pairp(raw_args)) {
            xa_air_v_callee_name(raw_args)
        } else {
            None
        };
        let seed_p = if al_truthy(&(rt_call_p)) {
            (
                (rt_callee == "rt_w1d_hash_seed") &&
                ((xa_list_len(raw_args) == 1) && (xa_list_len(def_vids) == 1))
            )
        } else {
            None
        };
        let in_nurs_p = if al_truthy(&(rt_call_p)) {
            (
                ((rt_callee == "rt_w1d_in_nursery") || (rt_callee == "rt_w1d_vec_writable")) &&
                ((xa_list_len(raw_args) == 2) && (xa_list_len(def_vids) == 1))
            )
        } else {
            None
        };
        let call_p = (if (al_truthy(&(in_nurs_p)) || al_truthy(&(seed_p))) { None } else { (if (c0 == 99) { (
            (opstr == "call") ||
            (
                (opstr == "call.u") ||
                (
                    (opstr == "call.clo") ||
                    ((opstr == "call.rt") || ((opstr == "call.ext") || (opstr == "call.ext.raw")))
                )
            )
        ) } else { (opstr == "h.mv.call") }) });
        let clo_call_p = ((opstr == "call.clo") || (opstr == "h.mv.call"));
        let rt_gc_p = (if rt_callee.is_none() { true } else { (!al_truthy(&(xa_be_x64_rt_nogc_p(rt_callee)))) });
        let nogc_call_p = if al_truthy(&(ext_raw_p)) {
            ext_raw_p
        } else {
            al_or(
                if al_truthy(&(rt_call_p)) {
                    if al_truthy(&(if (!al_truthy(&(rt_gc_p))) {
                            true
                        } else {
                            if pairp(attrs) {
                                {
                                    let ng_attr = xa_air_v_get_attr(attrs, "nogc");
                                    (
                                        (!ng_attr.is_none()) &&
                                        ((!tail(ng_attr).is_none()) && ((tail(xa_air_v_attr_eff_mask(attrs, 0, None)) & 28) == 0))
                                    )
                                }
                            } else {
                                None
                            }
                        })) {
                        (attrs.is_none() || (xa_air_v_has_attr_p(attrs, "safepoint")).is_none())
                    } else {
                        None
                    }
                } else {
                    None
                },
                || if al_truthy(&(nogc_fns)) {
                    if al_truthy(&(call_p)) {
                        if al_truthy(&(xa_air_v_call_op_p(opstr))) {
                            if (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "safepoint"))))) {
                                {
                                    let callee = xa_air_v_callee_name(raw_args);
                                    (if al_truthy(&(callee)) { nogc_fns.contains_key(callee) } else { None })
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
            )
        };
        let arena_enter_p = ((c0 == 104) && (opstr == "h.arena.enter"));
        let arena_exit_p = ((c0 == 104) && (opstr == "h.arena.exit"));
        let catch_enter_p = ((c0 == 104) && (opstr == "h.catch.enter"));
        let catch_exit_p = ((c0 == 104) && (opstr == "h.catch.exit"));
        let clo_new_sp_p = ((c0 == 104) && ((opstr == "h.clo.new") && (xa_list_len(raw_args) > 1)));
        let safepoint_p = al_or(
            (if al_truthy(&(call_p)) { (!al_truthy(&(nogc_call_p))) } else { None }),
            || if al_truthy(&(arena_exit_p)) {
                arena_exit_p
            } else {
                if al_truthy(&(catch_enter_p)) {
                    catch_enter_p
                } else {
                    if al_truthy(&(clo_new_sp_p)) {
                        clo_new_sp_p
                    } else {
                        (if (c0 == 104) { xa_air_ra_bridge_is_h_gc_op_p(opstr) } else { None })
                    }
                }
            }
        );
        let f0 = (if al_truthy(&(safepoint_p)) { 1 } else { 0 });
        let f1 = (if al_truthy(&(call_p)) { (f0 | 2) } else { f0 });
        let f4 = (if al_truthy(&(arena_enter_p)) { (f1 | 16) } else { f1 });
        let f5 = (if al_truthy(&(arena_exit_p)) { (f4 | 32) } else { f4 });
        let f6 = (if al_truthy(&(catch_enter_p)) { (f5 | 64) } else { f5 });
        let flags = (if al_truthy(&(catch_exit_p)) { (f6 | 128) } else { f6 });
        let clobbers = (if al_truthy(&(ext_call_p)) { append(all_caller_clobs, xa_air_ra_tgt_root(target)) } else { (if (al_truthy(&(call_p)) ||
            al_truthy(&(arena_exit_p)) ||
            al_truthy(&(safepoint_p)) ||
            al_truthy(&(arena_enter_p))) { all_caller_clobs } else { (if al_truthy(&(in_nurs_p)) { vec!["r10", "flags"] } else { None }) }) });
        let var_rt_p = if al_truthy(&(rt_call_p)) {
            (if (!rt_callee.is_none()) { xa_be_x64_rt_variadic_p(rt_callee) } else { None })
        } else {
            None
        };
        let lay = (if al_truthy(&(call_p)) { xa_air_int_call_layout(ins, target) } else { None });
        let fixed_call_p = if al_truthy(&(call_p)) {
            ((!al_truthy(&(clo_call_p))) && (!al_truthy(&(var_rt_p))))
        } else {
            None
        };
        let use_args = if (al_truthy(&(ext_call_p)) || al_truthy(&(ext_raw_p))) {
            (if (pairp(raw_args) && pairp(tail(raw_args))) { tail(tail(raw_args)) } else { None })
        } else {
            raw_args
        };
        let uses = (if al_truthy(&(fixed_call_p)) { {
            let ucfg = xa_be_x64_mir_call_use_cfg(target, None, lay);
            xa_be_x64_mir_add_uses_raw(use_args, 0, vmap, vrep_m, ucfg, 0, 0, None, None)
        } } else { (if vrep_m.is_none() { xa_be_x64_mir_add_uses_nofixed_int(use_args, vmap, None) } else { xa_be_x64_mir_add_uses_nofixed(use_args, vmap, vrep_m, None) }) });
        let defs = if def_vids.is_none() {
            None
        } else {
            xa_be_x64_mir_build_call_defs(def_vids, vrep_m, target, call_p, lay)
        };
        xa_air_ra_mk_minst(opstr, uses, defs, clobbers, flags)
    }
}

/// Convert a block's AIR instructions into a list of RA MIR instructions.
pub fn xa_be_x64_mir_insts_loop(insts: Val, i: Val, n: Val, vmap: Val, vrep_m: Val, target: Val, all_caller_clobs: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_be_x64_mir_insts_loop(insts, al_wrap((i + 1)), n, vmap, vrep_m, target, all_caller_clobs, cons(xa_be_x64_mir_inst(xa_air_v_inst_at(insts, i), vmap, vrep_m, target, all_caller_clobs), acc))
    }
}

/// Match adjacent fusible `(l.mul a b)` + `(l.umulh|l.mulh a b)` (same condition as `xa-be-x64-try-mul-mulh`) and
/// emit a 1-to-1 two-instruction MIR pair: `i` uses `(a, b)` and clobbers `rax`/`rdx` while `i+1` defines both
/// `lo` (any -> `%rax`) and `hi` (`fixed "rdx"`) with zero clobbers, so `lo` never steals a non-clobbered GPR.
// local
fn xa_be_x64_mir_try_mul_mulh(ins0: Val, op0: Val, ins1: Val, vmap: Val) -> Val {
    let op1_raw = xa_air_inst_op(ins1);
    let op1 = (if stringp(op1_raw) { op1_raw } else { op1_raw.to_string() });
    let fwd_p = ((op0 == "l.mul") && ((op1 == "l.umulh") || (op1 == "l.mulh")));
    let rev_p = ((!al_truthy(&(fwd_p))) && ((op1 == "l.mul") && ((op0 == "l.umulh") || (op0 == "l.mulh"))));
    if (!(al_truthy(&(fwd_p)) || al_truthy(&(rev_p)))) {
        None
    } else {
        let d0s = xa_air_inst_dsts(ins0);
        let d1s = xa_air_inst_dsts(ins1);
        if (!(pairp(d0s) &&
            tail(d0s).is_none() &&
            pairp(d1s) &&
            tail(d1s).is_none() &&
            al_truthy(&(xa_be_x64_w64_p(xa_air_v_dst_type(head(d0s)).to_string()))) &&
            al_truthy(&(xa_be_x64_w64_p(xa_air_v_dst_type(head(d1s)).to_string()))))) {
            None
        } else {
            let a0s = xa_air_inst_args(ins0);
            let a1s = xa_air_inst_args(ins1);
            let x0 = nth(0, a0s);
            let y0 = nth(1, a0s);
            let x1 = nth(0, a1s);
            let y1 = nth(1, a1s);
            if (!(((x0 == x1) && (y0 == y1)) || ((x0 == y1) && (y0 == x1)))) {
                None
            } else {
                let lo_d = (if al_truthy(&(fwd_p)) { head(d0s) } else { head(d1s) });
                let hi_d = (if al_truthy(&(fwd_p)) { head(d1s) } else { head(d0s) });
                let lo_v = xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(lo_d));
                let hi_v = xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(hi_d));
                if (lo_v.is_none() || hi_v.is_none() || (lo_v == hi_v)) {
                    None
                } else {
                    let u0 = if al_eq(xa_air_v_op_tag(x0), sym("var")) {
                        {
                            let v = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(x0));
                            if v.is_none() {
                                None
                            } else {
                                vec![xa_air_ra_mk_use(v, vec![sym("fixed"), "rax"])]
                            }
                        }
                    } else {
                        None
                    };
                    let u1 = if al_eq(xa_air_v_op_tag(y0), sym("var")) {
                        {
                            let v = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(y0));
                            if v.is_none() {
                                u0
                            } else {
                                xa_append_fast(u0, vec![xa_air_ra_mk_use(v, sym("any"))])
                            }
                        }
                    } else {
                        u0
                    };
                    let mi0 = xa_air_ra_mk_minst(op0, u1, None, vec!["rax", "rdx"], 0);
                    let mi1 = xa_air_ra_mk_minst(
                        op1,
                        None,
                        vec![xa_air_ra_mk_def(lo_v, sym("any")), xa_air_ra_mk_def(hi_v, vec![sym("fixed"), "rdx"])],
                        None,
                        0
                    );
                    cons(mi0, mi1)
                }
            }
        }
    }
}

/// Collect closure-self vregs and per-block facts in the MIR walk, without rescanning AIR.
/// Bits 512 and 1024 flag h.case and cold blocks; bit 2048 suppresses cold-call inference at entry; bit 4096 keeps a
/// cold block's calls ordinary calls (xa-be-x64-cold-csp-ok-p); bit 8192 (a no-heap-regs target) makes only its nogc
/// calls cold safepoints: their saves use raw slots, so the frame stays uncounted for the `r12`/`r13` unlock.
// local
fn xa_be_x64_mir_insts_rev(insts: Val, i: Val, n: Val, vmap: Val, vrep_m: Val, target: Val, all_caller_clobs: Val, nogc_fns: Val, acc: Val, fmask: Val, clo_rev: Val) -> Val {
    if (i >= n) {
        vec![acc, fmask, clo_rev]
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let c0 = (if (op.len() > 0) { al_at(op, 0) } else { 0 });
        let mm = if ((c0 == 108) &&
                (al_wrap((i + 1)) < n) &&
                ((op == "l.mul") || (op == "l.umulh") || (op == "l.mulh"))) {
            xa_be_x64_mir_try_mul_mulh(ins, op, xa_air_v_inst_at(insts, al_wrap((i + 1))), vmap)
        } else {
            None
        };
        if (!mm.is_none()) {
            xa_be_x64_mir_insts_rev(insts, al_wrap((i + 2)), n, vmap, vrep_m, target, all_caller_clobs, nogc_fns, cons(tail(mm), cons(head(mm), acc)), fmask, clo_rev)
        } else {
            let mi0 = xa_be_x64_mir_inst_op(ins, op, c0, vmap, vrep_m, target, all_caller_clobs, nogc_fns);
            let mi = (if ((fmask & 13312) == 1024) { xa_be_x64_mir_cold_call(op, mi0, None) } else { (if ((fmask & 13312) == 9216) { xa_be_x64_mir_cold_call(op, mi0, true) } else { mi0 }) });
            let extra = (if ((c0 == 104) && (op == "h.case")) { 512 } else { (if ((c0 == 99) &&
                ((fmask & 3072) == 0) &&
                ((op == "call.rt") || (op == "call") || (op == "call.u")) &&
                al_truthy(&(xa_be_x64_noreturn_rt_p(xa_air_v_callee_name(xa_air_inst_args(ins)))))) { 1024 } else { 0 }) });
            let clo1 = if ((c0 == 108) && (op == "l.clo.self")) {
                xa_rev_prepend(xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(ins), vmap, None), clo_rev)
            } else {
                clo_rev
            };
            xa_be_x64_mir_insts_rev(insts, al_wrap((i + 1)), n, vmap, vrep_m, target, all_caller_clobs, nogc_fns, cons(mi, acc), (fmask | (xa_air_ra_minst_flags(mi) | extra)), clo1)
        }
    }
}

/// True when no block opens a catch region or an arena (`handler` block, `h.catch.enter`, `h.arena.enter`), so a
/// cold block's call may become a cold safepoint: an unwind into this frame would skip the reload after the call, and
/// the arena scrub plan does not cover the save slots.
pub fn xa_be_x64_cold_csp_ok_p(blocks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blocks, i)), "handler"))) {
        None
    } else if al_truthy(&(xa_be_x64_insts_open_region_p(xa_air_blk_insts(xa_air_v_blk_at(blocks, i)), 0, xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(blocks, i)))))) {
        None
    } else {
        xa_be_x64_cold_csp_ok_p(blocks, al_wrap((i + 1)), n)
    }
}

/// True when insts[i..n) holds an `h.catch.enter` or `h.arena.enter`.
pub fn xa_be_x64_insts_open_region_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let op = (xa_air_inst_op(xa_air_v_inst_at(insts, i))).to_string();
        ((op == "h.catch.enter") || (op == "h.arena.enter"))
    })) {
        true
    } else {
        xa_be_x64_insts_open_region_p(insts, al_wrap((i + 1)), n)
    }
}

/// A call inside a cold block (a slow path) becomes a cold safepoint (MIR flag 256) without caller-saved clobbers: values
/// live across it keep their registers through the hot path, and the backend saves and reloads the caller-saved ones
/// around the call itself (RA save plan), instead of the allocator spilling them for their whole lifetime.
pub fn xa_be_x64_mir_cold_call(op: Val, mi: Val, nogc_only_p: Val) -> Val {
    let fl = xa_air_ra_minst_flags(mi);
    if ((!((fl & 2) == 0)) &&
        ((fl & 256) == 0) &&
        ((!al_truthy(&(nogc_only_p))) || ((fl & 1) == 0)) &&
        ((op == "call.rt") || (op == "call") || (op == "call.u") || (op == "call.clo"))) {
        xa_air_ra_mk_minst(mi[0], mi[1], mi[2], None, (fl | 256))
    } else {
        mi
    }
}

/// True for verified noreturn runtime error routines (`rt_err_*` except returning `rt_err_i64_msg`, plus fatal/OOB traps);
/// used by both cold-block layout and post-RA deadness/peephole passes, so returning helpers must never match.
pub fn xa_be_x64_noreturn_rt_p(nm: Val) -> Val {
    if stringp(nm) {
        if (!(nm == "rt_err_i64_msg")) {
            al_or(
                (if (nm.len() > 7) { string_eq_at(nm, 0, "rt_err_") } else { None }),
                || (
                    (nm == "rt_prim_oob") ||
                    (
                        (nm == "rt_prim_oob_val") ||
                        (
                            (nm == "rt_div_zero") ||
                            (
                                (nm == "rt_fatal_str") ||
                                (
                                    (nm == "rt_gc_oom") ||
                                    ((nm == "rt_sb_stack_err") || ((nm == "rt_b_error") || (nm == "rt_sandbox_fuel_err")))
                                )
                            )
                        )
                    )
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Lower blocks and wire abnormal catch edges, then append all closure-self vregs to the entry parameters.
/// Frame-retaining tailcalls stay safepoints, even when no outgoing argument slots are required.
// local
fn xa_be_x64_mir_blocks_loop(blocks: Val, i: Val, n: Val, bmap: Val, bpvids: Val, vmap: Val, vrep_m: Val, abn_edges_m: Val, target: Val, all_caller_clobs: Val, nogc_fns: Val, clo_rev: Val, blk_acc: Val, sp_p: Val, catch_p: Val, csp_off: Val, fn_lay: Val) -> Val {
    if (i >= n) {
        let clo_vids = reverse(clo_rev);
        let blks = xa_air_list_to_vec(reverse(blk_acc));
        let bs = if clo_vids.is_none() {
            blks
        } else {
            {
                let entry = blks[0];
                vec_set(blks, 0, vec_set(entry, 3, xa_append_fast(xa_air_ra_mblk_params(entry), clo_vids)))
            }
        };
        vec![bs, sp_p, catch_p, clo_vids]
    } else {
        let blk = xa_air_v_blk_at(blocks, i);
        let bname = xa_air_blk_name(blk);
        let battrs = xa_air_blk_attrs(blk);
        let insts = xa_air_blk_insts(blk);
        let ni = xa_air_v_ninsts(insts);
        let cold_seed = (csp_off | (if (pairp(battrs) &&
            (al_truthy(&(xa_air_v_has_attr_p(battrs, "cold"))) ||
                al_truthy(&(xa_air_v_has_attr_p(battrs, "pwf-cold"))))) { 1024 } else { (if (i == 0) { 2048 } else { 0 }) }));
        let handler_p = (if pairp(battrs) { xa_air_v_has_attr_p(battrs, "handler") } else { None });
        let params = al_vec_ref(bpvids, i);
        let mi_res = xa_be_x64_mir_insts_rev(insts, 0, ni, vmap, vrep_m, target, all_caller_clobs, nogc_fns, None, cold_seed, clo_rev);
        let minsts_rev = mi_res[0];
        let body_fmask = mi_res[1];
        let cold_p = (!((body_fmask & 1024) == 0));
        let tm = xa_air_blk_term(blk);
        let tm_op0 = xa_air_term_op(tm);
        let tm_op = (if stringp(tm_op0) { tm_op0 } else { tm_op0.to_string() });
        let tm_args = xa_air_term_args(tm);
        let tcall_p = xa_air_v_tailcall_op_p(tm_op);
        let clo_tcall_p = (tm_op == "tailcall.clo");
        let ret_p = (tm_op == "ret");
        let cret_p = (tm_op == "h.catch-ret");
        let user_trap_p = (
            (tm_op == "trap") &&
            (pairp(tm_args) && (xa_air_v_op_arg1(head(tm_args)).to_string() == "user"))
        );
        let var_trt_p = if (tm_op == "tailcall.rt") {
            (if pairp(tm_args) { xa_be_x64_rt_variadic_p(xa_air_v_callee_name(tm_args)) } else { None })
        } else {
            None
        };
        let tm_fixed_call_p = if al_truthy(&((if al_truthy(&(ret_p)) { ret_p } else { tcall_p }))) {
            ((!al_truthy(&(clo_tcall_p))) && (!al_truthy(&(var_trt_p))))
        } else {
            None
        };
        let tm_uses = (if al_truthy(&(tm_fixed_call_p)) { {
            let tm_ucfg = xa_be_x64_mir_call_use_cfg(target, ret_p, xa_air_int_term_layout(tm, tm_op, fn_lay, target));
            xa_be_x64_mir_add_uses_raw(tm_args, 0, vmap, vrep_m, tm_ucfg, 0, 0, None, None)
        } } else { (if vrep_m.is_none() { xa_be_x64_mir_add_uses_nofixed_int(tm_args, vmap, None) } else { xa_be_x64_mir_add_uses_nofixed(tm_args, vmap, vrep_m, None) }) });
        let retaining_call_p = (if al_truthy(&(clo_tcall_p)) { clo_tcall_p } else { var_trt_p });
        let tm_flags = ((if al_truthy(&(retaining_call_p)) { 2 } else { 0 }) | if (al_truthy(&(retaining_call_p)) || al_truthy(&(cret_p)) || al_truthy(&(user_trap_p))) {
            1
        } else {
            0
        });
        let tm_minst = xa_air_ra_mk_minst(tm_op, tm_uses, None, None, tm_flags);
        let minsts = reverse(cons(tm_minst, minsts_rev));
        let all_fmask = (body_fmask | tm_flags);
        let hcase_refs = if ((body_fmask & 512) == 0) {
            cons(None, None)
        } else {
            xa_air_ra_bridge_hcase_refs_insts(insts, 0, ni, bmap, bpvids, vmap, None, None)
        };
        let trefs = xa_air_ra_bridge_blk_refs_loop(tm_args, bmap, bpvids, vmap, None, None);
        let abn_succs = abn_edges_m.get(i);
        let norm_succs = xa_air_ra_iset_from_list(xa_append_fast(head(hcase_refs), head(trefs)));
        let succs = (if abn_succs.is_none() { norm_succs } else { xa_air_ra_iset_union(abn_succs, norm_succs) });
        let ecs = xa_append_fast(tail(hcase_refs), tail(trefs));
        let ce_targets = if (!((body_fmask & 64) == 0)) {
            xa_air_ra_bridge_catch_enters_insts(insts, 0, ni, bmap, None)
        } else {
            None
        };
        let blk_catch = if al_truthy(&(handler_p)) {
            handler_p
        } else {
            (if (!((all_fmask & 192) == 0)) { true } else { cret_p })
        };
        let blk_sp = (if al_truthy(&(blk_catch)) { blk_catch } else { (!((all_fmask & 1) == 0)) });
        let mblk = if abn_succs.is_none() {
            xa_air_ra_mk_mblk_hc(i, bname, cold_p, handler_p, params, minsts, succs, ecs, ce_targets)
        } else {
            xa_air_ra_mk_mblk_hca(
                i,
                bname,
                cold_p,
                handler_p,
                params,
                minsts,
                succs,
                ecs,
                ce_targets,
                norm_succs
            )
        };
        xa_be_x64_mir_blocks_loop(blocks, al_wrap((i + 1)), n, bmap, bpvids, vmap, vrep_m, abn_edges_m, target, all_caller_clobs, nogc_fns, mi_res[2], cons(mblk, blk_acc), (if al_truthy(&(sp_p)) { sp_p } else { blk_sp }), (if al_truthy(&(catch_p)) { catch_p } else { blk_catch }), csp_off, fn_lay)
    }
}

/// Build the x86-64 MIR function, vreg/block maps, representation map, and closure-self
/// vreg list needed to drive register allocation.
pub fn xa_be_x64_build_mir_nogc(air_fn: Val, target: Val, nogc_fns: Val) -> Val {
    let blocks = xa_air_fn_blocks(air_fn);
    let nblks = xa_air_v_nblks(blocks);
    let valtbl = xa_air_fn_valtbl(air_fn);
    let vars = xa_air_v_ordered_vars(air_fn);
    let vr = xa_air_ra_bridge_vregs_v(vars, valtbl);
    let vmap = nth(0, vr);
    let vrep_m = nth(1, vr);
    let vregs = nth(2, vr);
    let bi0 = xa_air_fn_blkidx(air_fn);
    let bmap = if (mapp(bi0) && (bi0.len() == nblks)) {
        bi0
    } else {
        xa_air_ra_bridge_blk_map_loop(blocks, 0, nblks, HashMap::new())
    };
    let bpvids = xa_air_ra_bridge_blk_param_vids_loop(blocks, 0, nblks, vmap, None);
    let all_caller_clobs = xa_air_ra_tgt_all_caller(target);
    let abn_edges_m = if ((nblks == 0) || (!(al_truthy(&(xa_air_ra_blocks_have_handler_p(blocks, 0, nblks)))))) {
        HashMap::new()
    } else {
        xa_air_ra_bridge_catch_wl(
            xa_air_ra_q_push(0, cons(None, None)),
            map_put(HashMap::new(), 0, true),
            blocks,
            bmap,
            map_put(HashMap::new(), 0, None),
            HashMap::new()
        )
    };
    let mir_vrep_m = (if al_truthy(&(xa_be_x64_vregs_has_fp_p(vregs, 0, vregs.len()))) { vrep_m } else { None });
    let csp_off = (if (!(al_truthy(&(xa_be_x64_cold_csp_ok_p(blocks, 0, nblks))))) { 4096 } else { (if al_truthy(&(xa_air_ra_tgt_is_pinned_p(target, "r12"))) { 0 } else { 8192 }) });
    let bres = xa_be_x64_mir_blocks_loop(blocks, 0, nblks, bmap, bpvids, vmap, mir_vrep_m, abn_edges_m, target, all_caller_clobs, nogc_fns, None, None, None, None, csp_off, xa_air_int_fn_layout(air_fn, target));
    vec![
        xa_air_ra_mk_mfn(
            xa_air_fn_name(air_fn),
            vregs,
            nth(0, bres),
            nth(1, bres),
            nth(2, bres),
            xa_air_fn_attrs(air_fn)
        ),
        vmap,
        vrep_m,
        bmap,
        nth(3, bres)
    ]
}

/// Build MIR for a single function without assuming anything about direct callees.
pub fn xa_be_x64_build_mir(air_fn: Val, target: Val) -> Val {
    xa_be_x64_build_mir_nogc(air_fn, target, None)
}

/// Map the only two reserved feature words to their cached-flag selectors.
// local
fn xa_be_x64_fpx_feature(label: Val) -> Val {
    if (label == "rt_has_avx2_fma") {
        "avx2-fma"
    } else if (label == "rt_has_f16c") {
        "f16c"
    } else if (label == "rt_has_sse41") {
        "sse41"
    } else if (label == "rt_has_avx512vl_dq") {
        "avx512vl-dq"
    } else {
        None
    }
}

/// Recover the SSA name of an operand, without mistaking a symbolic immediate for a use.
pub fn xa_be_x64_fpx_var(op: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        xa_air_v_op_arg1(op)
    } else {
        None
    }
}

/// Index the two permitted intermediates in separate passes, allowing shared casts and loads after CSE.
// local
fn xa_be_x64_fpx_chain(ins: Val, phase: Val, addrs: Val, acc: Val) -> Val {
    let op = xa_air_inst_op(ins);
    let args = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    let d = head(ds);
    let one = (pairp(ds) && (tail(ds).is_none() && (pairp(args) && tail(args).is_none())));
    let feature = (if (phase == 0) { if (al_truthy(&(one)) &&
            (op == "l.sym.addr") &&
            (xa_air_v_dst_type(d) == "i64") &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
        xa_be_x64_fpx_feature(xa_air_v_op_arg1(head(args)))
    } else {
        None
    } } else { (if (al_truthy(&(one)) && (op == "l.i64.to.ptr") && (xa_air_v_dst_type(d) == "ptr")) { xa_sb_get_val(xa_be_x64_fpx_var(head(args)), addrs) } else { None }) });
    if al_truthy(&(feature)) {
        xa_sb_put(xa_air_v_dst_name(d), feature, acc)
    } else {
        acc
    }
}

/// Walk all definitions, including cold and unreachable blocks, so an invalid address use cannot survive selection.
// local
fn xa_be_x64_fpx_chain_walk(bs: Val, b: Val, i: Val, phase: Val, addrs: Val, acc: Val) -> Val {
    if (b >= xa_air_v_nblks(bs)) {
        acc
    } else {
        let is = xa_air_blk_insts(xa_air_v_blk_at(bs, b));
        if (i >= xa_air_v_ninsts(is)) {
            xa_be_x64_fpx_chain_walk(bs, al_wrap((b + 1)), 0, phase, addrs, acc)
        } else {
            xa_be_x64_fpx_chain_walk(bs, b, al_wrap((i + 1)), phase, addrs, xa_be_x64_fpx_chain(xa_air_v_inst_at(is, i), phase, addrs, acc))
        }
    }
}

/// Reject any address/cast use outside the matching chain, including nested block arguments.
// local
fn xa_be_x64_fpx_check_uses(vars: Val, except: Val, addrs: Val, casts: Val) -> Val {
    if vars.is_none() {
        true
    } else if ((!(head(vars) == except)) &&
        (al_truthy(&(xa_sb_get_val(head(vars), addrs))) ||
            al_truthy(&(xa_sb_get_val(head(vars), casts))))) {
        panic!("{}", "x64 FP feature flag address escapes its offset-zero i64 load");
    } else {
        xa_be_x64_fpx_check_uses(tail(vars), except, addrs, casts)
    }
}

/// Reserved words may not be materialized by alternate symbolic address operands either.
// local
fn xa_be_x64_fpx_check_symbols(args: Val) -> Val {
    if args.is_none() {
        true
    } else {
        let a = head(args);
        let tag = xa_air_v_op_tag(a);
        if ((al_eq(tag, sym("imm-data")) || al_eq(tag, sym("imm-sym"))) &&
            al_truthy(&(xa_be_x64_fpx_feature(xa_air_v_op_arg1(a))))) {
            panic!("{}", "x64 FP feature word must be read through l.sym.addr / l.i64.to.ptr / l.load");
        } else if al_eq(tag, sym("blk-ref")) {
            xa_be_x64_fpx_check_symbols(xa_append_fast(xa_air_v_op_arg2(a), tail(args)))
        } else if al_eq(tag, sym("sw-arm")) {
            xa_be_x64_fpx_check_symbols(cons(xa_air_v_op_arg2(a), tail(args)))
        } else {
            xa_be_x64_fpx_check_symbols(tail(args))
        }
    }
}

/// Fold every checked read to the existing cached RIP-load selector and discard its address definitions.
// local
fn xa_be_x64_fpx_fold_inst(ins: Val, addrs: Val, casts: Val) -> Val {
    let op = xa_air_inst_op(ins);
    let a = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    let dn = (if pairp(ds) { xa_air_v_dst_name(head(ds)) } else { None });
    let addr = (if al_truthy(&(dn)) { xa_sb_get_val(dn, addrs) } else { None });
    let cast = (if al_truthy(&(dn)) { xa_sb_get_val(dn, casts) } else { None });
    let base = xa_be_x64_fpx_var(nth(1, a));
    let load = if (op == "l.load") {
        if al_truthy(&(base)) {
            if (nth(0, a) == vec![sym("imm-type"), "i64"]) {
                if (xa_list_len(a) == 3) {
                    if (nth(2, a) == vec![sym("imm-i"), 0]) {
                        if tail(ds).is_none() {
                            (if (xa_air_v_dst_type(head(ds)) == "i64") { xa_sb_get_val(base, casts) } else { None })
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
    let _sym = (if al_truthy(&(addr)) { true } else { xa_be_x64_fpx_check_symbols(a) });
    let _use = if al_truthy(&(addrs)) {
        xa_be_x64_fpx_check_uses(xa_air_v_inst_vars(ins), (if al_truthy(&(cast)) { xa_be_x64_fpx_var(head(a)) } else { (if al_truthy(&(load)) { base } else { None }) }), addrs, casts)
    } else {
        true
    };
    if (al_truthy(&(addr)) || al_truthy(&(cast))) {
        None
    } else if al_truthy(&(load)) {
        xa_air_mk_inst(ds, "l.cpu.has", vec![vec![sym("imm-sym"), load]], None, xa_air_inst_src(ins), None)
    } else {
        ins
    }
}

/// Rewrite one instruction vector without retaining dead flag address vregs.
// local
fn xa_be_x64_fpx_fold_insts(is: Val, i: Val, addrs: Val, casts: Val, rev: Val, changed: Val) -> Val {
    if (i >= xa_air_v_ninsts(is)) {
        if al_truthy(&(changed)) {
            xa_air_list_to_vec(reverse(rev))
        } else {
            is
        }
    } else {
        let old = xa_air_v_inst_at(is, i);
        let new = xa_be_x64_fpx_fold_inst(old, addrs, casts);
        xa_be_x64_fpx_fold_insts(is, al_wrap((i + 1)), addrs, casts, (if (al_truthy(&(addrs)) && al_truthy(&(new))) { cons(new, rev) } else { rev }), (if al_truthy(&(changed)) { changed } else { (!(al_eq(old, new))) }))
    }
}

/// Preserve block identity when nothing folded, but validate every terminator's value and symbolic operands.
// local
fn xa_be_x64_fpx_fold_blocks(bs: Val, b: Val, addrs: Val, casts: Val, rev: Val, changed: Val) -> Val {
    if (b >= xa_air_v_nblks(bs)) {
        if al_truthy(&(changed)) {
            xa_air_list_to_vec(reverse(rev))
        } else {
            None
        }
    } else {
        let blk = xa_air_v_blk_at(bs, b);
        let tm = xa_air_blk_term(blk);
        let is = xa_air_blk_insts(blk);
        let _sym = xa_be_x64_fpx_check_symbols(xa_air_term_args(tm));
        let _use = if al_truthy(&(addrs)) {
            xa_be_x64_fpx_check_uses(xa_air_v_term_vars(tm), None, addrs, casts)
        } else {
            true
        };
        let out = xa_be_x64_fpx_fold_insts(is, 0, addrs, casts, None, None);
        let same = al_eq(is, out);
        xa_be_x64_fpx_fold_blocks(bs, al_wrap((b + 1)), addrs, casts, if al_truthy(&(addrs)) {
            cons(
                if al_truthy(&(same)) {
                    blk
                } else {
                    xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), out, tm, xa_air_blk_attrs(blk))
                },
                rev
            )
        } else {
            None
        }, (if al_truthy(&(changed)) { changed } else { (!al_truthy(&(same))) }))
    }
}

/// Share the same canonical interpretation of cached feature reads between analysis and code generation.
pub fn xa_be_x64_fpx_fold(fn_: Val) -> Val {
    let bs = xa_air_fn_blocks(fn_);
    let a = xa_be_x64_fpx_chain_walk(bs, 0, 0, 0, None, None);
    let c = (if al_truthy(&(a)) { xa_be_x64_fpx_chain_walk(bs, 0, 0, 1, a, None) } else { None });
    let out = xa_be_x64_fpx_fold_blocks(bs, 0, a, c, None, None);
    if al_truthy(&(out)) {
        xa_air_opt_rebuild_fn(fn_, out)
    } else {
        fn_
    }
}

/// Zero-alloc scan: true iff any non-entry block in `blks[i..n)` has the `"loop-header"` attribute.
pub fn xa_be_x64_blks_has_lh_p(blks: Val, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let attrs = xa_air_blk_attrs(xa_air_v_blk_at(blks, i));
        (if pairp(attrs) { xa_air_v_has_attr_p(attrs, "loop-header") } else { None })
    })) {
        true
    } else {
        xa_be_x64_blks_has_lh_p(blks, al_wrap((i + 1)), n)
    }
}

/// Classify FP v.fma by result width; check opcode first so non-v.fma instructions skip destination unpacking.
pub fn xa_be_x64_fpx_width(ins: Val) -> Val {
    if (!(xa_air_inst_op(ins) == "v.fma")) {
        0
    } else {
        let ty = xa_air_v_dst_type(head(xa_air_inst_dsts(ins)));
        if (al_truthy(&(xa_air_v_vec_type_p(ty))) && al_truthy(&(xa_air_v_float_type_p(nth(1, ty))))) {
            al_wrap(((if ((nth(1, ty)).to_string() == "f32") { 4 } else { 8 }) * nth(2, ty)))
        } else {
            0
        }
    }
}

/// Identify native operations that require a backend-generated dispatch diamond.
pub fn xa_be_x64_fpx_marker(op: Val, width: Val) -> Val {
    if ((op == "l.fma") || (op == "l.fmsub") || (width == 16)) {
        "fma3"
    } else if ((op == "l.f16.widen") ||
        (op == "l.f16.narrow") ||
        (op == "v.f16.widen") ||
        (op == "v.f16.narrow")) {
        "f16c"
    } else if ((op == "l.ffloor") || (op == "l.fceil") || (op == "l.ftrunc")) {
        "sse41"
    } else {
        None
    }
}

/// Allocate a name guaranteed not to collide with original SSA or block names.
pub fn xa_be_x64_fpx_fresh(prefix: Val, n: Val, fn_: Val) -> Val {
    let s = concat(prefix, n.to_string());
    if (al_truthy(&(xa_sb_get_val(s, xa_air_fn_valtbl(fn_)))) ||
        al_truthy(&(xa_sb_get_val(s, xa_air_fn_blkidx(fn_))))) {
        xa_be_x64_fpx_fresh(prefix, al_wrap((n + 1)), fn_)
    } else {
        cons(s, al_wrap((n + 1)))
    }
}

/// Emit a cold vector scratch sequence; wrappers overwrite the first 16 bytes, with the half selector kept immediate.
/// The result reloads through the buffer address the wrapper returns (`ret`), so no frame address lives across the call.
pub fn xa_be_x64_fpx_scratch(ins: Val, ds: Val, ptr: Val, raw: Val, ret: Val, nm: Val) -> Val {
    let op = xa_air_inst_op(ins);
    let args = xa_air_inst_args(ins);
    let w = (op == "v.f16.widen");
    let f = (op == "v.fma");
    let size = (if al_truthy(&(w)) { 16 } else { (if al_truthy(&(f)) { 48 } else { 32 }) });
    let ty = xa_air_v_dst_type(head(ds));
    let stype = (if al_truthy(&(f)) { ty } else { (if al_truthy(&(w)) { vec![sym("vec"), "i16", 8] } else { vec![sym("vec"), "f32", 4] }) });
    let p = vec![sym("var"), ptr];
    let r = vec![sym("var"), raw];
    let mt = vec![sym("imm-type"), stype];
    append(
        vec![
            xa_air_mk_inst(vec![vec![ptr, "ptr"]], "l.alloca", vec![vec![sym("imm-i"), size]], None, None, None),
            xa_air_mk_inst(None, "v.store", vec![mt, p, vec![sym("imm-i"), 0], head(args)], None, None, None)
        ],
        if al_truthy(&(w)) {
            None
        } else {
            vec![xa_air_mk_inst(None, "v.store", vec![mt, p, vec![sym("imm-i"), 16], nth(1, args)], None, None, None)]
        },
        if al_truthy(&(f)) {
            vec![xa_air_mk_inst(None, "v.store", vec![mt, p, vec![sym("imm-i"), 32], nth(2, args)], None, None, None)]
        } else {
            None
        },
        vec![
            xa_air_mk_inst(vec![vec![raw, "i64"]], "l.ptr.to.i64", vec![p], None, None, None),
            xa_air_mk_inst(
                vec![vec![head(ret), "i64"]],
                "call.rt",
                cons(vec![sym("imm-sym"), nm], (if al_truthy(&(w)) { vec![r, nth(1, args)] } else { vec![r] })),
                None,
                xa_air_inst_src(ins),
                vec![vec!["nogc", true]]
            ),
            xa_air_mk_inst(
                vec![vec![tail(ret), "ptr"]],
                "l.i64.to.ptr",
                vec![vec![sym("var"), head(ret)]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                ds,
                "v.load",
                vec![vec![sym("imm-type"), ty], vec![sym("var"), tail(ret)], vec![sym("imm-i"), 0]],
                None,
                None,
                None
            )
        ]
    )
}

/// Exact software helpers neither allocate nor use the moving heap.
// local
fn xa_be_x64_fpx_soft_nogc_p(nm: Val) -> Val {
    (
        (nm == "rt_fma_soft_f64") ||
        (
            (nm == "rt_fma_soft_f32") ||
            (
                (nm == "rt_fmsub_soft_f64") ||
                (
                    (nm == "rt_fmsub_soft_f32") ||
                    (
                        (nm == "rt_fma_soft_v2f64") ||
                        (
                            (nm == "rt_fma_soft_v4f32") ||
                            (
                                (nm == "rt_f16_to_f32") ||
                                (
                                    (nm == "rt_f32_to_f16") ||
                                    (
                                        (nm == "rt_f16_widen_v") ||
                                        (
                                            (nm == "rt_f16_narrow_v") ||
                                            (
                                                (nm == "rt_soft_f64_floor") ||
                                                ((nm == "rt_soft_f64_ceil") || ((nm == "rt_soft_f64_trunc") || (nm == "rt_soft_f64_round")))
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

/// Classify a redundant in-place `movsx-rr` `(145 w d d)` after a zero-extending producer or before a narrow
/// consumer (`bswap32`, `mov-rr32`, `and` mask, or dead-dst 32-bit SIB store): returns 'drop2 (drop `145` and the
/// redundant next zero-extend), 'drop1 (drop `145` alone), or nil.
pub fn xa_be_x64_peep_145_skip(w: Val, d: Val, s: Val, r1: Val, acc: Val, ref_m: Val) -> Val {
    if ((!(d == s)) || r1.is_none()) {
        None
    } else {
        let nx = head(r1);
        let nop = head(nx);
        let prev = (if pairp(acc) { head(acc) } else { None });
        let pop = (if pairp(prev) { head(prev) } else { -1 });
        if ((w == 32) &&
            (nop == 56) &&
            (nth(1, nx) == d) &&
            (nth(2, nx) == d) &&
            ((pop == 138) || (pop == 135) || (pop == 42) || (pop == 247)) &&
            (nth(1, prev) == d)) {
            sym("drop2")
        } else if ((w == 16) &&
            (nop == 31) &&
            (nth(1, nx) == d) &&
            (nth(2, nx) == 65535) &&
            (pop == 35) &&
            (nth(1, prev) == d) &&
            (nth(2, prev) == 16) &&
            pairp(tail(acc)) &&
            (head(tail(acc)) == vec![138, d]) &&
            al_truthy(&(xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 16)))) {
            sym("drop2")
        } else if (((w == 8) && (nop == 31) && (nth(1, nx) == d) && (nth(2, nx) == 255)) ||
            ((w == 16) && (nop == 31) && (nth(1, nx) == d) && (nth(2, nx) == 65535)) ||
            ((w == 32) && (nop == 138) && (nth(1, nx) == d)) ||
            ((w == 32) && (nop == 56) && (nth(1, nx) == d) && (nth(2, nx) == d)) ||
            ((w == 32) &&
                ((nop == 43) || (nop == 248)) &&
                (nth(3, nx) == d) &&
                (!(nth(1, nx) == d)) &&
                (!(nth(2, nx) == d)) &&
                al_truthy(&(xa_be_x64_peep_dead_after_p(d, tail(r1), 4))))) {
            sym("drop1")
        } else {
            None
        }
    }
}

/// Emit flag-preserving `h2 = hi + phi + CF` via `adc-rr` (opcode 29) after `add` left CF live; returns updated state
/// or nil when both operands and destination are memory slots (falling back to regular lowering).
// local
fn xa_be_x64_emit_adc_pair(h2_xloc: Val, hi_xloc: Val, phi_xloc: Val, st: Val) -> Val {
    let dg = xa_be_x64_op_gpr_id(h2_xloc);
    let hg = xa_be_x64_op_gpr_id(hi_xloc);
    let pg = xa_be_x64_op_gpr_id(phi_xloc);
    if ((dg >= 0) && (dg == hg) && (pg >= 0)) {
        xa_be_x64_emit(vec![29, dg, pg], st)
    } else if ((dg >= 0) && (dg == hg)) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_gpr(phi_xloc, 11, __th_1);
        xa_be_x64_emit(vec![29, dg, 11], __th_2)
    } else if ((dg >= 0) && (dg == pg) && (hg >= 0)) {
        xa_be_x64_emit(vec![29, dg, hg], st)
    } else if ((dg >= 0) && (dg == pg)) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_gpr(hi_xloc, 11, __th_1);
        xa_be_x64_emit(vec![29, dg, 11], __th_2)
    } else if ((dg >= 0) && (pg >= 0)) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_gpr(hi_xloc, dg, __th_1);
        xa_be_x64_emit(vec![29, dg, pg], __th_2)
    } else if (dg >= 0) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_gpr(hi_xloc, dg, __th_1);
        let __th_3 = xa_be_x64_load_gpr(phi_xloc, 11, __th_2);
        xa_be_x64_emit(vec![29, dg, 11], __th_3)
    } else if (pg >= 0) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_gpr(hi_xloc, 11, __th_1);
        let __th_3 = xa_be_x64_emit(vec![29, 11, pg], __th_2);
        xa_be_x64_store_gpr(h2_xloc, 11, __th_3)
    } else if (hg >= 0) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_gpr(phi_xloc, 11, __th_1);
        let __th_3 = xa_be_x64_emit(vec![29, 11, hg], __th_2);
        xa_be_x64_store_gpr(h2_xloc, 11, __th_3)
    } else {
        None
    }
}

/// True when `xloc` is a resolved GPR or i32-displacement rbp-relative memory slot (mov-only, preserves RFLAGS).
// local
fn xa_be_x64_addc_xloc_ok_p(xloc: Val) -> Val {
    if pairp(xloc) {
        if al_eq(head(xloc), sym("gpr")) {
            true
        } else {
            (if al_eq(head(xloc), sym("mem")) { xa_be_x64_i32_fits(tail(xloc)) } else { None })
        }
    } else {
        None
    }
}

/// Fuse the 4-instruction 128-bit carry-add idiom (`l.add.c` + `l.zext` + `l.add hi phi` + `l.add h1 cz`) at `i..i+3`
/// into `add` + `adc` directly on CF without `setb`/`movzx`/`and`. Returns updated state or nil.
pub fn xa_be_x64_try_addc_adc(insts: Val, i: Val, n: Val, ctx: Val, st: Val) -> Val {
    if (al_wrap((i + 3)) >= n) {
        None
    } else {
        let ins0 = xa_air_v_inst_at(insts, i);
        let ins1 = xa_air_v_inst_at(insts, al_wrap((i + 1)));
        let ins2 = xa_air_v_inst_at(insts, al_wrap((i + 2)));
        let ins3 = xa_air_v_inst_at(insts, al_wrap((i + 3)));
        if (!((xa_air_inst_op(ins0).to_string() == "l.add.c") &&
            (xa_air_inst_op(ins1).to_string() == "l.zext") &&
            (xa_air_inst_op(ins2).to_string() == "l.add") &&
            (xa_air_inst_op(ins3).to_string() == "l.add"))) {
            None
        } else {
            let d0s = xa_air_inst_dsts(ins0);
            let d1s = xa_air_inst_dsts(ins1);
            let d2s = xa_air_inst_dsts(ins2);
            let d3s = xa_air_inst_dsts(ins3);
            let a0s = xa_air_inst_args(ins0);
            let a1s = xa_air_inst_args(ins1);
            let a2s = xa_air_inst_args(ins2);
            let a3s = xa_air_inst_args(ins3);
            if (!(pairp(d0s) &&
                pairp(tail(d0s)) &&
                tail(tail(d0s)).is_none() &&
                pairp(d1s) &&
                tail(d1s).is_none() &&
                pairp(d2s) &&
                tail(d2s).is_none() &&
                pairp(d3s) &&
                tail(d3s).is_none() &&
                ((xa_air_v_dst_type(nth(0, d0s))).to_string() == "i64") &&
                ((xa_air_v_dst_type(nth(0, d1s))).to_string() == "i64") &&
                ((xa_air_v_dst_type(nth(0, d2s))).to_string() == "i64") &&
                ((xa_air_v_dst_type(nth(0, d3s))).to_string() == "i64") &&
                (xa_list_len(a0s) == 2) &&
                (xa_list_len(a1s) == 2) &&
                (xa_list_len(a2s) == 2) &&
                (xa_list_len(a3s) == 2))) {
                None
            } else {
                let sn = xa_air_v_dst_name(nth(0, d0s));
                let cfn = xa_air_v_dst_name(nth(1, d0s));
                let czn = xa_air_v_dst_name(nth(0, d1s));
                let h1n = xa_air_v_dst_name(nth(0, d2s));
                let h2n = xa_air_v_dst_name(nth(0, d3s));
                let uc = al_at(ctx, 8);
                let hi = nth(0, a2s);
                let phi = nth(1, a2s);
                let u30 = nth(0, a3s);
                let u31 = nth(1, a3s);
                if (!(al_eq(xa_air_v_op_tag(nth(1, a1s)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, a1s)) == cfn) &&
                    (xa_be_x64_use_cnt(uc, cfn) == 1) &&
                    (xa_be_x64_use_cnt(uc, h1n) == 1) &&
                    (xa_be_x64_use_cnt(uc, czn) == 1) &&
                    al_eq(xa_air_v_op_tag(hi), sym("var")) &&
                    al_eq(xa_air_v_op_tag(phi), sym("var")) &&
                    (!(xa_air_v_op_arg1(hi) == sn)) &&
                    (!(xa_air_v_op_arg1(phi) == sn)) &&
                    (!(xa_air_v_op_arg1(hi) == czn)) &&
                    (!(xa_air_v_op_arg1(phi) == czn)) &&
                    ((al_eq(xa_air_v_op_tag(u30), sym("var")) &&
                            (xa_air_v_op_arg1(u30) == h1n) &&
                            al_eq(xa_air_v_op_tag(u31), sym("var")) &&
                            (xa_air_v_op_arg1(u31) == czn)) ||
                        (al_eq(xa_air_v_op_tag(u30), sym("var")) &&
                            (xa_air_v_op_arg1(u30) == czn) &&
                            al_eq(xa_air_v_op_tag(u31), sym("var")) &&
                            (xa_air_v_op_arg1(u31) == h1n))))) {
                    None
                } else {
                    let data_map = al_at(ctx, 1);
                    let loc_map = al_at(ctx, 2);
                    let vmap = al_at(ctx, 3);
                    let fr = al_at(ctx, 4);
                    let s_xloc = xa_be_x64_vreg_loc(sn, loc_map, vmap, fr);
                    let hi_xloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(hi), loc_map, vmap, fr);
                    let phi_xloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(phi), loc_map, vmap, fr);
                    let h2_xloc = xa_be_x64_vreg_loc(h2n, loc_map, vmap, fr);
                    let dg = xa_be_x64_op_gpr_id(s_xloc);
                    let hg = xa_be_x64_op_gpr_id(hi_xloc);
                    let pg = xa_be_x64_op_gpr_id(phi_xloc);
                    let dg2 = xa_be_x64_op_gpr_id(h2_xloc);
                    if ((!al_truthy(&(xa_be_x64_addc_xloc_ok_p(s_xloc)))) ||
                        (!al_truthy(&(xa_be_x64_addc_xloc_ok_p(hi_xloc)))) ||
                        (!al_truthy(&(xa_be_x64_addc_xloc_ok_p(phi_xloc)))) ||
                        (!al_truthy(&(xa_be_x64_addc_xloc_ok_p(h2_xloc)))) ||
                        (s_xloc == hi_xloc) ||
                        (s_xloc == phi_xloc) ||
                        ((dg2 < 0) && (hg < 0) && (pg < 0))) {
                        None
                    } else {
                        let op_a0 = nth(0, a0s);
                        let op_b0 = nth(1, a0s);
                        let ag = if al_eq(xa_air_v_op_tag(op_a0), sym("var")) {
                            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a0), loc_map, vmap, fr))
                        } else {
                            -1
                        };
                        let bg = if al_eq(xa_air_v_op_tag(op_b0), sym("var")) {
                            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b0), loc_map, vmap, fr))
                        } else {
                            -1
                        };
                        let sw = ((dg >= 0) && ((bg == dg) && (!(ag == dg))));
                        let st1 = xa_be_x64_emit_alu_ovf_core(
                            23,
                            "b",
                            s_xloc,
                            None,
                            None,
                            (if al_truthy(&(sw)) { op_b0 } else { op_a0 }),
                            (if al_truthy(&(sw)) { op_a0 } else { op_b0 }),
                            loc_map,
                            vmap,
                            fr,
                            data_map,
                            st
                        );
                        xa_be_x64_emit_adc_pair(h2_xloc, hi_xloc, phi_xloc, st1)
                    }
                }
            }
        }
    }
}

/// Straight-line GPR liveness proof supporting `add`/`sub`/`adc`/`sbb`/`and`/`or`/`xor`/`imul` and unreferenced labels.
// local
fn xa_be_x64_peep_dead_rr_p(d: Val, xs: Val, ref_m: Val, fuel: i64) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 0) {
            if ((!ref_m.is_none()) && (!(head(ref_m).contains_key(nth(1, ins))))) {
                xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, fuel)
            } else {
                None
            }
        } else if ((op == 51) || (op == 191)) {
            xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, fuel)
        } else if (op == 21) {
            xa_be_x64_peep_dead_at_ret_p(d)
        } else if (op == 4) {
            if (head(tail(ins)) == d) {
                true
            } else {
                xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
            }
        } else if (((op == 27) || (op == 163)) && (head(tail(ins)) == nth(2, ins))) {
            if (head(tail(ins)) == d) {
                true
            } else {
                xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
            }
        } else if ((op == 1) ||
            (op == 2) ||
            (op == 14) ||
            (op == 38) ||
            (op == 135) ||
            (op == 143) ||
            (op == 245) ||
            (op == 261)) {
            if ((head(tail(ins)) == d) && (!(nth(2, ins) == d))) {
                true
            } else if (nth(2, ins) == d) {
                None
            } else {
                xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
            }
        } else if ((op == 40) ||
            (op == 42) ||
            (op == 44) ||
            (op == 148) ||
            (op == 187) ||
            (op == 246) ||
            (op == 247)) {
            if ((head(tail(ins)) == d) && (!(nth(2, ins) == d)) && (!(nth(3, ins) == d))) {
                true
            } else if ((nth(2, ins) == d) || (nth(3, ins) == d)) {
                None
            } else {
                xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
            }
        } else if ((op == 22) ||
            (op == 23) ||
            (op == 24) ||
            (op == 25) ||
            (op == 26) ||
            (op == 27) ||
            (op == 28) ||
            (op == 29) ||
            (op == 30) ||
            (op == 37) ||
            (op == 263)) {
            if ((head(tail(ins)) == d) || (nth(2, ins) == d)) {
                None
            } else {
                xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
            }
        } else if ((op == 10) ||
            (op == 11) ||
            (op == 12) ||
            (op == 13) ||
            (op == 31) ||
            (op == 32) ||
            (op == 33) ||
            (op == 34) ||
            (op == 35) ||
            (op == 36)) {
            if ((head(tail(ins)) == d) || (!(numberp(nth(2, ins))))) {
                None
            } else {
                xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
            }
        } else if ((op == 39) || (op == 136) || (op == 144) || (op == 3)) {
            if ((head(tail(ins)) == d) || (nth(3, ins) == d)) {
                None
            } else {
                xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
            }
        } else {
            None
        }
    }
}

/// Fold `(1 tmp dst) (1 dst src) (23/25/26/27/37 dst tmp)` -> `(op dst src)` when `tmp` is dead after the ALU op
/// (exact value and RFLAGS identity by commutativity of add/or/and/xor/imul). Returns rewritten instruction or nil.
pub fn xa_be_x64_peep_try_comm_swap(tmp: Val, dst: Val, r1: Val, ref_m: Val) -> Val {
    if ((tmp == 4) ||
        (tmp == 5) ||
        (dst == 4) ||
        (dst == 5) ||
        (tmp == dst) ||
        (!pairp(r1)) ||
        (!pairp(tail(r1)))) {
        None
    } else {
        let i1 = head(r1);
        let i2 = head(tail(r1));
        if ((head(i1) == 1) &&
            (head(tail(i1)) == dst) &&
            al_truthy(&({
                let src = nth(2, i1);
                ((!(src == dst)) && (!(src == tmp)))
            })) &&
            al_truthy(&({
                let op2 = head(i2);
                ((op2 == 23) || ((op2 == 25) || ((op2 == 26) || ((op2 == 27) || (op2 == 37)))))
            })) &&
            (head(tail(i2)) == dst) &&
            (nth(2, i2) == tmp) &&
            al_truthy(&(xa_be_x64_peep_dead_rr_p(tmp, tail(tail(r1)), ref_m, 12)))) {
            vec![head(i2), dst, nth(2, i1)]
        } else {
            None
        }
    }
}

/// True when conditional-jump code `cc` reads only SF or ZF (never OF or CF), matching `add`/`sub` identically to `test r, r`.
// local
fn xa_be_x64_pp_sf_zf_cc_p(cc: Val) -> Val {
    ((cc == "s") || ((cc == "ns") || ((cc == "e") || (cc == "ne"))))
}

/// Like `xa-be-x64-pp-flags-dead-p`, also counting `mul`/`imul` (`63`/`64`) as flag-clobbering and following `jmp` (`7`).
// local
fn xa_be_x64_pp_flags_dead_jmp_p(xs: Val, lt_m: Val, fuel: i64) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 63) || (op == 64)) {
            true
        } else if (op == 7) {
            xa_be_x64_pp_flags_dead_jmp_p(lt_m.get(head(tail(ins))), lt_m, al_wrap((fuel - 1)))
        } else if al_truthy(&(xa_be_x64_pp_flags_dead_p(vec![ins], 2))) {
            true
        } else if ((op == 0) ||
            (op == 1) ||
            (op == 2) ||
            (op == 3) ||
            (op == 4) ||
            (op == 14) ||
            (op == 38) ||
            (op == 39) ||
            (op == 51) ||
            (op == 186) ||
            (op == 191) ||
            (op == 148)) {
            xa_be_x64_pp_flags_dead_jmp_p(tail(xs), lt_m, al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Fuse `(lea/add/sub d d k) (test d d) (jcc s|ns|e|ne tgt)` into `(add/sub d k) (jcc tgt)` when flags die after `jcc`.
// local
fn xa_be_x64_pp_add_jcc_loop(xs: Val, lt_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (((op == 11) ||
                (op == 12) ||
                ((op == 14) &&
                    (head(tail(ins)) == nth(2, ins)) &&
                    (!(nth(3, ins) == 0)) &&
                    al_truthy(&(xa_be_x64_i32_fits(nth(3, ins)))))) &&
            al_truthy(&({
                let d = head(tail(ins));
                if (!(d == 4)) {
                    if (!(d == 5)) {
                        if pairp(r1) {
                            if pairp(tail(r1)) {
                                {
                                    let i1 = head(r1);
                                    let i2 = head(tail(r1));
                                    if (head(i1) == 28) {
                                        if (head(tail(i1)) == d) {
                                            if (nth(2, i1) == d) {
                                                if ((head(i2) == 5) || (head(i2) == 6)) {
                                                    if al_truthy(&(xa_be_x64_pp_sf_zf_cc_p(head(tail(i2))))) {
                                                        if al_truthy(&(xa_be_x64_pp_flags_dead_jmp_p(tail(tail(r1)), lt_m, 16))) {
                                                            xa_be_x64_pp_flags_dead_jmp_p(lt_m.get(nth(2, i2)), lt_m, 16)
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
            }))) {
            let d = head(tail(ins));
            let nins = (if (op == 14) { vec![11, d, nth(3, ins)] } else { ins });
            xa_be_x64_pp_add_jcc_loop(tail(tail(r1)), lt_m, cons(head(tail(r1)), cons(nins, acc)))
        } else {
            xa_be_x64_pp_add_jcc_loop(r1, lt_m, cons(ins, acc))
        }
    }
}

/// Run the `lea/add/sub + test + js/jns/je/jne` flag-fusion pass over x86-64 MIR `ir`.
pub fn xa_be_x64_pp_add_jcc_pass(ir: Val) -> Val {
    if ir.is_none() {
        ir
    } else {
        xa_be_x64_pp_add_jcc_loop(ir, xa_be_x64_pp_lbl_tails(ir, HashMap::new()), None)
    }
}

