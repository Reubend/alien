// [Alien pure view (rust) | 21 fns, 0 structs | 7 effectful]
// effects: sys-exec=1, xa-jit-call=1, spawn=1, pmap=1, io=5
// Alien `int` is an exact integer; this Rust view spells it i128 (AlienInt): int arithmetic is checked and
// panics past the i128 range, and an integer literal outside it is a compile error.
pub type AlienInt = i128;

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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Finish pure dispatch with scalar floats, persistent vectors, aliases, and foreign-operation diagnostics.
// local
fn xae_dispatch_pure_tail(bname: Val, arg_vals: Val, genv: Val) -> Val {
    let __xar_case_k = bname;
    if __xar_case_k == sym("f64") {
        xae_b_f64(arg_vals, genv)
    } else if __xar_case_k == sym("f64->int") {
        xae_b_f64_to_int(arg_vals, genv)
    } else if __xar_case_k == sym("f64->str") {
        xae_b_f64_to_str(arg_vals, genv)
    } else if __xar_case_k == sym("f64p") {
        xae_b_f64p(arg_vals, genv)
    } else if __xar_case_k == sym("f64+") {
        xae_b_f64_add(arg_vals, genv)
    } else if __xar_case_k == sym("f64-") {
        xae_b_f64_sub(arg_vals, genv)
    } else if __xar_case_k == sym("f64*") {
        xae_b_f64_mul(arg_vals, genv)
    } else if __xar_case_k == sym("f64/") {
        xae_b_f64_div(arg_vals, genv)
    } else if __xar_case_k == sym("f64sqrt") {
        xae_b_f64sqrt(arg_vals, genv)
    } else if __xar_case_k == sym("f64-floor") {
        xae_b_f64_floor(arg_vals, genv)
    } else if __xar_case_k == sym("f64-ceil") {
        xae_b_f64_ceil(arg_vals, genv)
    } else if __xar_case_k == sym("f64-trunc") {
        xae_b_f64_trunc(arg_vals, genv)
    } else if __xar_case_k == sym("f64-fma") {
        xae_b_f64_fma(arg_vals, genv)
    } else if __xar_case_k == sym("f32-fma") {
        xae_b_f32_fma(arg_vals, genv)
    } else if __xar_case_k == sym("f16-bits->f32") {
        xae_b_f16_widen(arg_vals, genv)
    } else if __xar_case_k == sym("f32->f16-bits") {
        xae_b_f16_narrow(arg_vals, genv)
    } else if __xar_case_k == sym("f64<") {
        xae_b_f64_lt(arg_vals, genv)
    } else if __xar_case_k == sym("f64>") {
        xae_b_f64_gt(arg_vals, genv)
    } else if __xar_case_k == sym("f64=") {
        xae_b_f64_eq(arg_vals, genv)
    } else if __xar_case_k == sym("pvec-empty") {
        xae_b_pvec_empty(arg_vals, genv)
    } else if __xar_case_k == sym("pvecp") {
        xae_b_pvecp(arg_vals, genv)
    } else if __xar_case_k == sym("pvec-len") {
        xae_b_pvec_len(arg_vals, genv)
    } else if __xar_case_k == sym("pvec-ref") {
        xae_b_pvec_ref(arg_vals, genv)
    } else if __xar_case_k == sym("pvec-set") {
        xae_b_pvec_set(arg_vals, genv)
    } else if __xar_case_k == sym("pvec-push") {
        xae_b_pvec_push(arg_vals, genv)
    } else if __xar_case_k == sym("xa-pvec-ok-p") {
        xae_b_xa_pvec_ok_p(arg_vals, genv)
    } else if __xar_case_k == sym("xa-pvec-len") {
        xae_b_xa_pvec_len(arg_vals, genv)
    } else if __xar_case_k == sym("xa-pvec-ref") {
        xae_b_xa_pvec_ref(arg_vals, genv)
    } else if __xar_case_k == sym("map") {
        xae_b_map(arg_vals, genv)
    } else if __xar_case_k == sym("len") {
        xae_b_len(arg_vals, genv)
    } else if __xar_case_k == sym("at") {
        xae_b_at(arg_vals, genv)
    } else if __xar_case_k == sym("put") {
        xae_b_put(arg_vals, genv)
    } else if __xar_case_k == sym("str") {
        xae_b_str(arg_vals, genv)
    } else if __xar_case_k == sym("sym") {
        xae_b_sym(arg_vals, genv)
    } else if __xar_case_k == sym("int") {
        xae_b_int(arg_vals, genv)
    } else if __xar_case_k == sym("cat") {
        xae_b_string_append(arg_vals, genv)
    } else if __xar_case_k == sym("sub") {
        xae_b_substring(arg_vals, genv)
    } else if __xar_case_k == sym("byte") {
        xae_b_byte(arg_vals, genv)
    } else if __xar_case_k == sym("get") {
        xae_b_map_get(arg_vals, genv)
    } else if __xar_case_k == sym("has") {
        xae_b_map_has(arg_vals, genv)
    } else if __xar_case_k == sym("del") {
        xae_b_map_del(arg_vals, genv)
    } else if __xar_case_k == sym("map-get-or") {
        xae_b_map_get_or(arg_vals, genv)
    } else if __xar_case_k == sym("get-or") {
        xae_b_map_get_or(arg_vals, genv)
    } else if __xar_case_k == sym("vec-get-or") {
        xae_b_vec_get_or(arg_vals, genv)
    } else if __xar_case_k == sym("pvec-get-or") {
        xae_b_pvec_get_or(arg_vals, genv)
    } else if __xar_case_k == sym("list-head-or") {
        xae_b_list_head_or(arg_vals, genv)
    } else if __xar_case_k == sym("try-parse-lisp") {
        xae_b_try_parse_lisp(arg_vals, genv)
    } else if __xar_case_k == sym("xa-std-parse-lisp-try") {
        xae_b_xa_std_parse_lisp_try(arg_vals, genv)
    } else if __xar_case_k == sym("futurep") {
        xae_b_futurep(arg_vals, genv)
    } else if __xar_case_k == sym("vec-append") || __xar_case_k == sym("vec-push") || __xar_case_k == sym("vec-sub") || __xar_case_k == sym("vec-take") || __xar_case_k == sym("vec-drop") || __xar_case_k == sym("vec-tail") {
        xae_t21_dispatch(bname, arg_vals, genv)
    } else if __xar_case_k == sym("ffi-null-ptr") {
        xae_arity0(arg_vals, "ffi-null-ptr");
        0
    } else if __xar_case_k == sym("ffi-ptr-null?") {
        let p = xae_expect_int(xae_arity1(arg_vals, "ffi-ptr-null?"), "ffi-ptr-null?");
        (p == 0)
    } else if __xar_case_k == sym("ffi-ptr-add") || __xar_case_k == sym("ffi-read-bytes") || __xar_case_k == sym("ffi-write-bytes") || __xar_case_k == sym("ffi-read-str") || __xar_case_k == sym("ffi-read-cstr") || __xar_case_k == sym("ffi-read-i64") || __xar_case_k == sym("ffi-read-i64-fx") || __xar_case_k == sym("ffi-write-i64") || __xar_case_k == sym("ffi-read-i32") || __xar_case_k == sym("ffi-read-u32") || __xar_case_k == sym("ffi-write-i32") || __xar_case_k == sym("ffi-read-f64") || __xar_case_k == sym("ffi-write-f64") || __xar_case_k == sym("ffi-read-f32") || __xar_case_k == sym("ffi-write-f32") || __xar_case_k == sym("ffi-read-u32-be") || __xar_case_k == sym("ffi-write-u32-be") || __xar_case_k == sym("ffi-read-u64-be") || __xar_case_k == sym("ffi-write-u64-be") || __xar_case_k == sym("ffi-find-json-special") || __xar_case_k == sym("ffi-skip-json-ws") || __xar_case_k == sym("ffi-read-u8") || __xar_case_k == sym("ffi-write-u8") || __xar_case_k == sym("ffi-memcpy") || __xar_case_k == sym("ffi-memset") || __xar_case_k == sym("ffi-span-eq") || __xar_case_k == sym("ffi-memeq") || __xar_case_k == sym("ffi-copy-at") || __xar_case_k == sym("ffi-scan-copy-json-str") || __xar_case_k == sym("ffi-parse-i64-to") || __xar_case_k == sym("ffi-parse-f64-to") || __xar_case_k == sym("ffi-read-leb128-to") || __xar_case_k == sym("ffi-read-zigzag-to") || __xar_case_k == sym("ffi-read-zigzag-array") || __xar_case_k == sym("ffi-write-leb128") || __xar_case_k == sym("ffi-write-zigzag") || __xar_case_k == sym("ffi-write-zigzag-from") || __xar_case_k == sym("ffi-write-zigzag-array") || __xar_case_k == sym("ffi-write-i64-dec") || __xar_case_k == sym("ffi-read-f64-vec") || __xar_case_k == sym("ffi-read-f64-vec-into!") || __xar_case_k == sym("ffi-write-f64-vec") || __xar_case_k == sym("ffi-read-i64-vec") || __xar_case_k == sym("ffi-write-i64-vec") || __xar_case_k == sym("ffi-f64-dot-ptr") || __xar_case_k == sym("ffi-f64-dot-norm-ptr") || __xar_case_k == sym("ffi-alloc-buf") || __xar_case_k == sym("ffi-free-buf") || __xar_case_k == sym("ffi-state-get") || __xar_case_k == sym("ffi-state-set") || __xar_case_k == sym("ffi-secret-alloc") || __xar_case_k == sym("ffi-zeroize!") || __xar_case_k == sym("secret-slot-from-ffi") || __xar_case_k == sym("ffi-aes128-gcm-seal") || __xar_case_k == sym("ffi-aes128-gcm-open") || __xar_case_k == sym("ffi-aes256-gcm-seal") || __xar_case_k == sym("ffi-aes256-gcm-open") || __xar_case_k == sym("ffi-chacha20-poly1305-seal") || __xar_case_k == sym("ffi-chacha20-poly1305-open") || __xar_case_k == sym("ffi-sha256") || __xar_case_k == sym("ffi-hmac-sha256") {
        xae_raise(concat("FFI error: cannot execute foreign memory builtin '", bname.to_string(), "' in alien-eval interpreter (compile with --out-obj)"))
    } else if __xar_case_k == sym("sys-fd-read-ptr") || __xar_case_k == sym("sys-fd-read-exact-ptr") || __xar_case_k == sym("sys-fd-write-ptr") || __xar_case_k == sym("sys-fd-read-bytes") || __xar_case_k == sym("sys-fd-write-bytes") {
        xae_raise(concat("IO error: cannot execute raw-fd I/O builtin '", bname.to_string(), "' in alien-eval interpreter (compile with --out-obj)"))
    } else {
        xae_dispatch_word(bname, arg_vals, genv)
    }
}

/// Dispatch fixnum, byte, slice, map, and packed vector operations before the remaining pure builtins.
pub fn xae_dispatch_pure_2(bname: Val, arg_vals: Val, genv: Val) -> Val {
    let __xar_case_k = bname;
    if __xar_case_k == sym("fx+") {
        xae_b_fx_add(arg_vals, genv)
    } else if __xar_case_k == sym("fx-") {
        xae_b_fx_sub(arg_vals, genv)
    } else if __xar_case_k == sym("fx*") {
        xae_b_fx_mul(arg_vals, genv)
    } else if __xar_case_k == sym("fx/") {
        xae_b_fx_div(arg_vals, genv)
    } else if __xar_case_k == sym("fxmod") {
        xae_b_fx_mod(arg_vals, genv)
    } else if __xar_case_k == sym("fx<") {
        xae_b_fx_lt(arg_vals, genv)
    } else if __xar_case_k == sym("fx>") {
        xae_b_fx_gt(arg_vals, genv)
    } else if __xar_case_k == sym("fx<=") {
        xae_b_fx_le(arg_vals, genv)
    } else if __xar_case_k == sym("fx>=") {
        xae_b_fx_ge(arg_vals, genv)
    } else if __xar_case_k == sym("fx=") {
        xae_b_fx_eq(arg_vals, genv)
    } else if __xar_case_k == sym("fxand") {
        xae_b_fxand(arg_vals, genv)
    } else if __xar_case_k == sym("fxor") {
        xae_b_fxor(arg_vals, genv)
    } else if __xar_case_k == sym("fxxor") {
        xae_b_fxxor(arg_vals, genv)
    } else if __xar_case_k == sym("fxshl") {
        xae_b_fxshl(arg_vals, genv)
    } else if __xar_case_k == sym("fxshr") {
        xae_b_fxshr(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-skip-ws") {
        xae_b_bytes_skip_ws(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-scan-atom") {
        xae_b_bytes_scan_atom(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-find-byte") {
        xae_b_bytes_find_byte(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-find-non-ascii") {
        xae_b_bytes_find_non_ascii(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-find-html-special") {
        xae_b_bytes_find_html_special(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-find-byte-in") {
        xae_b_bounded_scan(arg_vals, "bytes-find-byte-in", sym("find"))
    } else if __xar_case_k == sym("bytes-find-json-special") {
        xae_b_bounded_scan(arg_vals, "bytes-find-json-special", sym("special"))
    } else if __xar_case_k == sym("bytes-skip-json-ws") {
        xae_b_bounded_scan(arg_vals, "bytes-skip-json-ws", sym("ws"))
    } else if __xar_case_k == sym("bytes-span-eq") {
        xae_b_string_eq_at(arg_vals, genv)
    } else if __xar_case_k == sym("strbuf-new") {
        xae_b_strbuf_new(arg_vals, genv)
    } else if __xar_case_k == sym("strbufp") {
        xae_b_strbufp(arg_vals, genv)
    } else if __xar_case_k == sym("strbuf-len") {
        xae_b_strbuf_len(arg_vals, genv)
    } else if __xar_case_k == sym("strbuf-push-byte!") {
        xae_b_strbuf_push_byte(arg_vals, genv)
    } else if __xar_case_k == sym("strbuf-push-str!") {
        xae_b_strbuf_push_str(arg_vals, genv)
    } else if __xar_case_k == sym("strbuf-push-slice!") {
        xae_b_strbuf_push_slice(arg_vals, genv)
    } else if __xar_case_k == sym("strbuf-push-backref!") {
        xae_b_strbuf_push_backref(arg_vals, genv)
    } else if __xar_case_k == sym("strbuf-push-i64!") {
        xae_b_strbuf_push_i64(arg_vals, genv)
    } else if __xar_case_k == sym("strbuf-to-str") {
        xae_b_strbuf_to_str(arg_vals, genv)
    } else if __xar_case_k == sym("strbuf-clear!") {
        xae_b_strbuf_clear(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-i64-at") {
        xae_b_bytes_i64_at(arg_vals, genv)
    } else if __xar_case_k == sym("slice") {
        xae_b_slice(arg_vals, genv)
    } else if __xar_case_k == sym("slicep") {
        xae_b_slicep(arg_vals, genv)
    } else if __xar_case_k == sym("slice-len") {
        xae_b_slice_len(arg_vals, genv)
    } else if __xar_case_k == sym("slice-ref") {
        xae_b_slice_ref(arg_vals, genv)
    } else if __xar_case_k == sym("slice-to-string") {
        xae_b_slice_to_string(arg_vals, genv)
    } else if __xar_case_k == sym("slice-to-symbol") {
        xae_b_slice_to_symbol(arg_vals, genv)
    } else if __xar_case_k == sym("slice-eq") {
        xae_b_slice_eq(arg_vals, genv)
    } else if __xar_case_k == sym("map-from-pairs") {
        xae_b_map_from_pairs(arg_vals, genv)
    } else if __xar_case_k == sym("map-merge") {
        xae_b_map_merge(arg_vals, genv)
    } else if __xar_case_k == sym("f64-vec-from-list") {
        xae_b_f64_vec_from_list(arg_vals, genv)
    } else if __xar_case_k == sym("f64-vec-len") {
        xae_b_f64_vec_len(arg_vals, genv)
    } else if __xar_case_k == sym("f64-vec-ref") {
        xae_b_f64_vec_ref(arg_vals, genv)
    } else if __xar_case_k == sym("f64-vec-set") {
        xae_b_f64_vec_set(arg_vals, genv)
    } else if __xar_case_k == sym("f64-vec-dot") {
        xae_b_f64_vec_dot(arg_vals, genv)
    } else if __xar_case_k == sym("f64-vec-add") {
        xae_b_f64_vec_add(arg_vals, genv)
    } else if __xar_case_k == sym("f64-vec-mul") {
        xae_b_f64_vec_mul(arg_vals, genv)
    } else if __xar_case_k == sym("f64-vec-scale") {
        xae_b_f64_vec_scale(arg_vals, genv)
    } else if __xar_case_k == sym("f64-vec-sum") {
        xae_b_f64_vec_sum(arg_vals, genv)
    } else if __xar_case_k == sym("f64-vecp") {
        xae_b_f64_vecp(arg_vals, genv)
    } else if __xar_case_k == sym("f64-vec-axpy") {
        xae_b_f64_vec_axpy(arg_vals, genv)
    } else if __xar_case_k == sym("i64-vec-make") {
        xae_b_i64_vec_make(arg_vals, genv)
    } else if __xar_case_k == sym("i64-vec-from-list") {
        xae_b_i64_vec_from_list(arg_vals, genv)
    } else if __xar_case_k == sym("i64-vec-len") {
        xae_b_i64_vec_len(arg_vals, genv)
    } else if __xar_case_k == sym("i64-vec-ref") {
        xae_b_i64_vec_ref(arg_vals, genv)
    } else if __xar_case_k == sym("i64-vec-set") {
        xae_b_i64_vec_set(arg_vals, genv)
    } else if __xar_case_k == sym("i64-vec-sum") {
        xae_b_i64_vec_sum(arg_vals, genv)
    } else if __xar_case_k == sym("i64-vecp") {
        xae_b_i64_vecp(arg_vals, genv)
    } else if __xar_case_k == sym("f32-vec-make") {
        xae_b_f32_vec_make(arg_vals, genv)
    } else if __xar_case_k == sym("f32-vec-from-list") {
        xae_b_f32_vec_from_list(arg_vals, genv)
    } else if __xar_case_k == sym("f32-vecp") {
        xae_b_f32_vecp(arg_vals, genv)
    } else if __xar_case_k == sym("f32-vec-len") {
        xae_b_f32_vec_len(arg_vals, genv)
    } else if __xar_case_k == sym("f32-vec-ref") {
        xae_b_f32_vec_ref(arg_vals, genv)
    } else if __xar_case_k == sym("f32-vec-set") {
        xae_b_f32_vec_set(arg_vals, genv)
    } else if __xar_case_k == sym("f32-vec-dot") {
        xae_b_f32_vec_dot(arg_vals, genv)
    } else if __xar_case_k == sym("f32-vec-add") {
        xae_b_f32_vec_add(arg_vals, genv)
    } else if __xar_case_k == sym("f32-vec-scale") {
        xae_b_f32_vec_scale(arg_vals, genv)
    } else if __xar_case_k == sym("f32-vec-sum") {
        xae_b_f32_vec_sum(arg_vals, genv)
    } else if __xar_case_k == sym("i32-vec-make") {
        xae_b_i32_vec_make(arg_vals, genv)
    } else if __xar_case_k == sym("i32-vec-from-list") {
        xae_b_i32_vec_from_list(arg_vals, genv)
    } else if __xar_case_k == sym("i32-vecp") {
        xae_b_i32_vecp(arg_vals, genv)
    } else if __xar_case_k == sym("i32-vec-len") {
        xae_b_i32_vec_len(arg_vals, genv)
    } else if __xar_case_k == sym("i32-vec-ref") {
        xae_b_i32_vec_ref(arg_vals, genv)
    } else if __xar_case_k == sym("i32-vec-set") {
        xae_b_i32_vec_set(arg_vals, genv)
    } else if __xar_case_k == sym("i32-vec-add") {
        xae_b_i32_vec_add(arg_vals, genv)
    } else if __xar_case_k == sym("i32-vec-dot") {
        xae_b_i32_vec_dot(arg_vals, genv)
    } else if __xar_case_k == sym("i32-vec-sum") {
        xae_b_i32_vec_sum(arg_vals, genv)
    } else if __xar_case_k == sym("u8-vec-make") {
        xae_b_u8_vec_make(arg_vals, genv)
    } else if __xar_case_k == sym("u8-vec-from-list") {
        xae_b_u8_vec_from_list(arg_vals, genv)
    } else if __xar_case_k == sym("u8-vecp") {
        xae_b_u8_vecp(arg_vals, genv)
    } else if __xar_case_k == sym("u8-vec-len") {
        xae_b_u8_vec_len(arg_vals, genv)
    } else if __xar_case_k == sym("u8-vec-ref") {
        xae_b_u8_vec_ref(arg_vals, genv)
    } else if __xar_case_k == sym("u8-vec-set") {
        xae_b_u8_vec_set(arg_vals, genv)
    } else if __xar_case_k == sym("u8-vec-copy-str") {
        xae_b_u8_vec_copy_str(arg_vals, genv)
    } else if __xar_case_k == sym("u8-vec-copy-str-2d") {
        xae_b_u8_vec_copy_str_2d(arg_vals, genv)
    } else if __xar_case_k == sym("u8-vec-blit-2d") {
        xae_b_u8_vec_blit_2d(arg_vals, genv)
    } else if __xar_case_k == sym("u8-vec-find") {
        xae_b_u8_vec_find(arg_vals, genv)
    } else if __xar_case_k == sym("u8-vec-sum") {
        xae_b_u8_vec_sum(arg_vals, genv)
    } else {
        xae_dispatch_pure_tail(bname, arg_vals, genv)
    }
}

/// First-stage pure builtin case dispatcher covering pairs, arithmetic, strings, vecs, maps, bytes, and formatting.
pub fn xae_dispatch_pure_1(bname: Val, arg_vals: Val, genv: Val) -> Val {
    let __xar_case_k = bname;
    if __xar_case_k == sym("cons") {
        xae_b_cons(arg_vals, genv)
    } else if __xar_case_k == sym("car") {
        xae_b_car(arg_vals, genv)
    } else if __xar_case_k == sym("cdr") {
        xae_b_cdr(arg_vals, genv)
    } else if __xar_case_k == sym("cadr") {
        xae_b_cadr(arg_vals, genv)
    } else if __xar_case_k == sym("cddr") {
        xae_b_cddr(arg_vals, genv)
    } else if __xar_case_k == sym("caar") {
        xae_b_caar(arg_vals, genv)
    } else if __xar_case_k == sym("cdar") {
        xae_b_cdar(arg_vals, genv)
    } else if __xar_case_k == sym("list") {
        xae_b_list(arg_vals, genv)
    } else if __xar_case_k == sym("null") {
        xae_b_null(arg_vals, genv)
    } else if __xar_case_k == sym("not") {
        xae_b_not(arg_vals, genv)
    } else if __xar_case_k == sym("pairp") {
        xae_b_pairp(arg_vals, genv)
    } else if __xar_case_k == sym("symbolp") {
        xae_b_symbolp(arg_vals, genv)
    } else if __xar_case_k == sym("stringp") {
        xae_b_stringp(arg_vals, genv)
    } else if __xar_case_k == sym("numberp") || __xar_case_k == sym("integerp") {
        xae_b_numberp(arg_vals, genv)
    } else if __xar_case_k == sym("fixnump") {
        xae_b_fixnump(arg_vals, genv)
    } else if __xar_case_k == sym("functionp") {
        xae_b_functionp(arg_vals, genv)
    } else if __xar_case_k == sym("eq") {
        xae_b_eq(arg_vals, genv)
    } else if __xar_case_k == sym("equal") {
        xae_b_equal(arg_vals, genv)
    } else if __xar_case_k == sym("append") {
        xae_b_append(arg_vals, genv)
    } else if __xar_case_k == sym("reverse") {
        xae_b_reverse(arg_vals, genv)
    } else if __xar_case_k == sym("length") {
        xae_b_length(arg_vals, genv)
    } else if __xar_case_k == sym("nth") {
        xae_b_nth(arg_vals, genv)
    } else if __xar_case_k == sym("elt") {
        xae_b_elt(arg_vals, genv)
    } else if __xar_case_k == sym("assoc") {
        xae_b_assoc(arg_vals, genv)
    } else if __xar_case_k == sym("member") {
        xae_b_member(arg_vals, genv)
    } else if __xar_case_k == sym("+") {
        xae_b_add(arg_vals, genv)
    } else if __xar_case_k == sym("-") {
        xae_b_sub(arg_vals, genv)
    } else if __xar_case_k == sym("*") {
        xae_b_mul(arg_vals, genv)
    } else if __xar_case_k == sym("/") {
        xae_b_div(arg_vals, genv)
    } else if __xar_case_k == sym("mod") {
        xae_b_mod(arg_vals, genv)
    } else if __xar_case_k == sym("<") {
        xae_b_lt(arg_vals, genv)
    } else if __xar_case_k == sym(">") {
        xae_b_gt(arg_vals, genv)
    } else if __xar_case_k == sym("<=") {
        xae_b_le(arg_vals, genv)
    } else if __xar_case_k == sym(">=") {
        xae_b_ge(arg_vals, genv)
    } else if __xar_case_k == sym("=") {
        xae_b_num_eq(arg_vals, genv)
    } else if __xar_case_k == sym("string-length") {
        xae_b_string_length(arg_vals, genv)
    } else if __xar_case_k == sym("string-ref") {
        xae_b_string_ref(arg_vals, genv)
    } else if __xar_case_k == sym("substring") {
        xae_b_substring(arg_vals, genv)
    } else if __xar_case_k == sym("string-append") {
        xae_b_string_append(arg_vals, genv)
    } else if __xar_case_k == sym("string-downcase") {
        xae_b_string_downcase(arg_vals, genv)
    } else if __xar_case_k == sym("sha256") {
        xae_b_sha256(arg_vals, genv)
    } else if __xar_case_k == sym("hmac-sha256") {
        xae_b_hmac_sha256(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-sha256-slice") {
        xae_b_bytes_sha256_slice(arg_vals, genv)
    } else if __xar_case_k == sym("char-code") {
        xae_b_char_code(arg_vals, genv)
    } else if __xar_case_k == sym("string-to-symbol") {
        xae_b_string_to_symbol(arg_vals, genv)
    } else if __xar_case_k == sym("symbol-to-string") {
        xae_b_symbol_to_string(arg_vals, genv)
    } else if __xar_case_k == sym("string-to-number") {
        xae_b_string_to_number(arg_vals, genv)
    } else if __xar_case_k == sym("number-to-string") {
        xae_b_number_to_string(arg_vals, genv)
    } else if __xar_case_k == sym("format-sexp") {
        xae_b_format_sexp(arg_vals, genv)
    } else if __xar_case_k == sym("format-program") {
        xae_b_format_program(arg_vals, genv)
    } else if __xar_case_k == sym("parse-lisp") {
        xae_b_parse_lisp(arg_vals, genv)
    } else if __xar_case_k == sym("error") {
        xae_b_error(arg_vals, genv)
    } else if __xar_case_k == sym("vec") {
        xae_b_vec(arg_vals, genv)
    } else if __xar_case_k == sym("vec-ref") {
        xae_b_vec_ref(arg_vals, genv)
    } else if __xar_case_k == sym("vec-set") {
        xae_b_vec_set(arg_vals, genv)
    } else if __xar_case_k == sym("vec-len") {
        xae_b_vec_len(arg_vals, genv)
    } else if __xar_case_k == sym("vecp") {
        xae_b_vecp(arg_vals, genv)
    } else if __xar_case_k == sym("plain-vec-p") {
        xae_plain_vec_p(head(arg_vals))
    } else if __xar_case_k == sym("raw-f64-struct-p") {
        let v = head(arg_vals);
        let nf = head(tail(arg_vals));
        let tag = nth(2, arg_vals);
        if al_truthy(&(xae_raw_struct_p(v))) {
            if al_eq(xae_raw_struct_rkind(v), sym("raw-f64")) {
                {
                    let iv = xae_raw_struct_inner(v);
                    ((iv.len() == al_wrap((nf + 1))) && al_eq(al_at(iv, 0), tag))
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if __xar_case_k == sym("raw-i64-struct-p") {
        let v = head(arg_vals);
        let nf = head(tail(arg_vals));
        let tag = nth(2, arg_vals);
        if al_truthy(&(xae_raw_struct_p(v))) {
            if al_eq(xae_raw_struct_rkind(v), sym("raw-i64")) {
                {
                    let iv = xae_raw_struct_inner(v);
                    ((iv.len() == al_wrap((nf + 1))) && al_eq(al_at(iv, 0), tag))
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if __xar_case_k == sym("make-map") {
        xae_b_make_map(arg_vals, genv)
    } else if __xar_case_k == sym("map-get") {
        xae_b_map_get(arg_vals, genv)
    } else if __xar_case_k == sym("map-put") {
        xae_b_map_put(arg_vals, genv)
    } else if __xar_case_k == sym("map-del") {
        xae_b_map_del(arg_vals, genv)
    } else if __xar_case_k == sym("map-has") {
        xae_b_map_has(arg_vals, genv)
    } else if __xar_case_k == sym("map-len") {
        xae_b_map_len(arg_vals, genv)
    } else if __xar_case_k == sym("map-keys") {
        xae_b_map_keys(arg_vals, genv)
    } else if __xar_case_k == sym("mapp") {
        xae_b_mapp(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-byte") {
        xae_b_bytes_byte(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-u32") {
        xae_b_bytes_u32(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-u64") {
        xae_b_bytes_u64(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-concat") {
        xae_b_bytes_concat(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-patch-u32") {
        xae_b_bytes_patch_u32(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-u32-at") {
        xae_b_bytes_u32_at(arg_vals, genv)
    } else if __xar_case_k == sym("bytes-u64-at") {
        xae_b_bytes_u64_at(arg_vals, genv)
    } else if __xar_case_k == sym("char-code-at") {
        xae_b_char_code_at(arg_vals, genv)
    } else if __xar_case_k == sym("string-eq-at") {
        xae_b_string_eq_at(arg_vals, genv)
    } else if __xar_case_k == sym("string-find") {
        xae_b_string_find(arg_vals, genv)
    } else if __xar_case_k == sym("string-join") {
        xae_b_string_join(arg_vals, genv)
    } else if __xar_case_k == sym("pidp") {
        xae_b_pidp(arg_vals, genv)
    } else {
        xae_dispatch_pure_2(bname, arg_vals, genv)
    }
}

/// Unwraps a host-guarded leaf builtin result #(ok #(xae-ok-sentinel v ng)) or unwinds evaluator/host errors cleanly.
pub fn xae_unwrap_guard_mv(tr: Val) -> Val {
    if (vecp(tr) && al_eq(al_at(tr, 0), sym("ok"))) {
        let res = al_at(tr, 1);
        if (vecp(res) && (res.len() == 3) && al_eq(al_at(res, 0), xae_ok_sentinel)) {
            (al_at(res, 1), al_at(res, 2))
        } else {
            return res;
        }
    } else {
        xae_raise_nonl(al_at(tr, 1))
    }
}

/// Dispatches leaf effectful and host-throwing builtins returning (values result new-genv) for guarded execution.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_dispatch_leaf(bname: Val, arg_vals: Val, genv: Val) -> Val {
    let __xar_case_k = bname;
    if __xar_case_k == sym("read-file") {
        (xae_b_read_file(arg_vals, genv), genv)
    } else if __xar_case_k == sym("mmap-file") {
        (xae_b_read_file(arg_vals, genv), genv)
    } else if __xar_case_k == sym("write-file") {
        (xae_b_write_file(arg_vals, genv), genv)
    } else if __xar_case_k == sym("write-stdout") {
        (xae_b_write_stdout(arg_vals, genv), genv)
    } else if __xar_case_k == sym("append-file") {
        (xae_b_append_file(arg_vals, genv), genv)
    } else if __xar_case_k == sym("read-line") {
        (xae_b_read_line(arg_vals, genv), genv)
    } else if __xar_case_k == sym("bytes-write-file") {
        (xae_b_bytes_write_file(arg_vals, genv), genv)
    } else if __xar_case_k == sym("spawn") {
        (xae_b_spawn(arg_vals, genv), genv)
    } else if __xar_case_k == sym("make-pid") {
        (xae_b_make_pid(arg_vals, genv), genv)
    } else if __xar_case_k == sym("send") {
        (xae_b_send(arg_vals, genv), genv)
    } else if __xar_case_k == sym("recv") {
        xae_b_recv(arg_vals, genv)
    } else if __xar_case_k == sym("recv-timeout") {
        xae_b_recv_timeout(arg_vals, genv)
    } else if __xar_case_k == sym("monitor") {
        (xae_b_monitor(arg_vals, genv), genv)
    } else if __xar_case_k == sym("node-listen") {
        xae_b_node_listen(arg_vals, genv)
    } else if __xar_case_k == sym("node-connect") {
        xae_b_node_connect(arg_vals, genv)
    } else if __xar_case_k == sym("sys-stat") {
        (xae_b_sys_stat(arg_vals, genv), genv)
    } else if __xar_case_k == sym("sys-lstat") {
        (xae_b_sys_lstat(arg_vals, genv), genv)
    } else if __xar_case_k == sym("sys-readlink") {
        (xae_b_sys_readlink(arg_vals, genv), genv)
    } else if __xar_case_k == sym("sys-getcwd") {
        (xae_b_sys_getcwd(arg_vals, genv), genv)
    } else if __xar_case_k == sym("sys-mkdir") {
        (xae_b_sys_mkdir(arg_vals, genv), genv)
    } else if __xar_case_k == sym("sys-rename") {
        (xae_b_sys_rename(arg_vals, genv), genv)
    } else if __xar_case_k == sym("sys-unlink") {
        (xae_b_sys_unlink(arg_vals, genv), genv)
    } else if __xar_case_k == sym("sys-readdir") {
        (xae_b_sys_readdir(arg_vals, genv), genv)
    } else if __xar_case_k == sym("sys-exec") {
        (xae_b_sys_exec(arg_vals, genv), genv)
    } else if __xar_case_k == sym("proc-spawn") {
        (xae_b_proc_spawn(arg_vals, genv), genv)
    } else if __xar_case_k == sym("proc-write") {
        (xae_b_proc_write(arg_vals, genv), genv)
    } else if __xar_case_k == sym("proc-read-line") {
        (xae_b_proc_read_line(arg_vals, genv), genv)
    } else if __xar_case_k == sym("proc-wait") {
        (xae_b_proc_wait(arg_vals, genv), genv)
    } else {
        (xae_dispatch_pure_1(bname, arg_vals, genv), genv)
    }
}

/// Preserve native builder errors, translating the host representation of interpreter-only wrapper values.
// local
// !caps: !try
fn xae_dispatch_strbuf(bname: Symbol, args: Vec<Val>, genv: Val) -> Val {
    let r = xa_try(
        (|| {
            catch_return(|| {
                vec![xae_ok_sentinel, xae_dispatch_pure_1(bname, args, genv), genv]
            })
        })
    );
    let prefix = "strbuf: expected builder, got ";
    if (al_eq(al_at(r, 0), sym("err")) && al_truthy(&(xae_str_pfx_p(al_at(r, 1), prefix)))) {
        xae_raise_nonl(concat(prefix, xae_type_name(head(args)), "\n"))
    } else {
        xae_unwrap_guard_mv(r)
    }
}

/// Top-level builtin dispatcher guarding leaf effectful and host-throwing builtins with xa-try while keeping recursion
/// unclamped. An effectful builtin first checks the running function's capability context (`xae-caps-check`).
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_dispatch_builtin(bname: Val, arg_vals: Val, genv: Val) -> Val {
    xae_caps_check(bname, arg_vals, genv);
    xae_dispatch_builtin_go(bname, arg_vals, genv)
}

/// Builtin dispatch proper, after the capability check.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_dispatch_builtin_go(bname: Val, arg_vals: Val, genv: Val) -> Val {
    let __xar_case_k = bname;
    if __xar_case_k == sym("funcall") {
        xae_b_funcall(arg_vals, genv)
    } else if __xar_case_k == sym("apply") {
        xae_b_apply(arg_vals, genv)
    } else if __xar_case_k == sym("cli-args") {
        (xae_b_cli_args(arg_vals, genv), genv)
    } else if __xar_case_k == sym("print") {
        (xae_b_print(arg_vals, genv), genv)
    } else if __xar_case_k == sym("print-err") {
        (xae_b_print_err(arg_vals, genv), genv)
    } else if __xar_case_k == sym("self") {
        (xae_b_self(arg_vals, genv), genv)
    } else if __xar_case_k == sym("sys-argv") {
        (xae_b_sys_argv(arg_vals, genv), genv)
    } else if __xar_case_k == sym("sys-time-ns") {
        (xae_b_sys_time_ns(arg_vals, genv), genv)
    } else if __xar_case_k == sym("sys-wall-seconds") {
        (xae_b_sys_wall_seconds(arg_vals, genv), genv)
    } else if __xar_case_k == sym("xa-jit-call") {
        (xae_b_xa_jit_call(arg_vals, genv), (if al_eq(al_at(genv, 17), sym("plain-maps")) { map_put(genv, 17, None) } else { genv }))
    } else if __xar_case_k == sym("pmap") {
        xae_b_pmap(arg_vals, genv)
    } else if __xar_case_k == sym("xa-try") {
        let (v, ng) = xae_b_xa_try(arg_vals, genv);
        (v, xae_genv_with_caps(ng, xae_genv_caps(genv)))
    } else if __xar_case_k == sym("pmap-vec") {
        xae_b_pmap_vec(arg_vals, genv)
    } else if __xar_case_k == sym("pfold") {
        xae_b_pfold(arg_vals, genv)
    } else if __xar_case_k == sym("map-fold") {
        xae_b_map_fold(arg_vals, genv)
    } else if __xar_case_k == sym("force") {
        xae_b_force(arg_vals, genv)
    } else if __xar_case_k == sym("strbuf-new") || __xar_case_k == sym("strbuf-len") || __xar_case_k == sym("strbuf-push-byte!") || __xar_case_k == sym("strbuf-push-str!") || __xar_case_k == sym("strbuf-push-slice!") || __xar_case_k == sym("strbuf-push-i64!") || __xar_case_k == sym("strbuf-push-backref!") || __xar_case_k == sym("strbuf-to-str") || __xar_case_k == sym("strbuf-clear!") || __xar_case_k == sym("strbuf-push-u16!") || __xar_case_k == sym("strbuf-push-u32!") || __xar_case_k == sym("strbuf-push-u56!") || __xar_case_k == sym("strbuf-push-u64!") || __xar_case_k == sym("strbuf-push-f64!") || __xar_case_k == sym("strbuf-push-f32!") {
        xae_dispatch_strbuf(bname, arg_vals, genv)
    } else if __xar_case_k == sym("read-file") || __xar_case_k == sym("mmap-file") || __xar_case_k == sym("write-file") || __xar_case_k == sym("write-stdout") || __xar_case_k == sym("append-file") || __xar_case_k == sym("read-line") || __xar_case_k == sym("bytes-write-file") || __xar_case_k == sym("spawn") || __xar_case_k == sym("make-pid") || __xar_case_k == sym("send") || __xar_case_k == sym("recv") || __xar_case_k == sym("recv-timeout") || __xar_case_k == sym("monitor") || __xar_case_k == sym("node-listen") || __xar_case_k == sym("node-connect") || __xar_case_k == sym("sys-stat") || __xar_case_k == sym("sys-lstat") || __xar_case_k == sym("sys-readlink") || __xar_case_k == sym("sys-getcwd") || __xar_case_k == sym("sys-mkdir") || __xar_case_k == sym("sys-rename") || __xar_case_k == sym("sys-unlink") || __xar_case_k == sym("sys-readdir") || __xar_case_k == sym("sys-exec") || __xar_case_k == sym("proc-spawn") || __xar_case_k == sym("proc-write") || __xar_case_k == sym("proc-read-line") || __xar_case_k == sym("proc-wait") || __xar_case_k == sym("f64") || __xar_case_k == sym("f64->int") || __xar_case_k == sym("int") || __xar_case_k == sym("string-to-number") || __xar_case_k == sym("f64->str") || __xar_case_k == sym("f64sqrt") || __xar_case_k == sym("f64-floor") || __xar_case_k == sym("f64-ceil") || __xar_case_k == sym("f64-trunc") || __xar_case_k == sym("f64-fma") || __xar_case_k == sym("f32-fma") || __xar_case_k == sym("f16-bits->f32") || __xar_case_k == sym("f32->f16-bits") || __xar_case_k == sym("f64-vec-from-list") || __xar_case_k == sym("f64-vec-dot") || __xar_case_k == sym("f64-vec-add") || __xar_case_k == sym("f64-vec-mul") || __xar_case_k == sym("f64-vec-scale") || __xar_case_k == sym("f64-vec-axpy") || __xar_case_k == sym("i64-vec-make") || __xar_case_k == sym("i64-vec-from-list") || __xar_case_k == sym("i64-vec-sum") || __xar_case_k == sym("f32-vec-make") || __xar_case_k == sym("f32-vec-from-list") || __xar_case_k == sym("f32-vec-dot") || __xar_case_k == sym("f32-vec-add") || __xar_case_k == sym("f32-vec-scale") || __xar_case_k == sym("i32-vec-make") || __xar_case_k == sym("i32-vec-from-list") || __xar_case_k == sym("i32-vec-sum") || __xar_case_k == sym("u8-vec-make") || __xar_case_k == sym("u8-vec-from-list") || __xar_case_k == sym("u8-vec-sum") || __xar_case_k == sym("bytes-byte") || __xar_case_k == sym("bytes-u32") || __xar_case_k == sym("bytes-u64") || __xar_case_k == sym("bytes-concat") || __xar_case_k == sym("bytes-patch-u32") || __xar_case_k == sym("bytes-u32-at") || __xar_case_k == sym("bytes-u64-at") || __xar_case_k == sym("bytes-i64-at") || __xar_case_k == sym("bytes-xxh32") || __xar_case_k == sym("bytes-xxh64") || __xar_case_k == sym("bytes-xxh64-low") || __xar_case_k == sym("f64-vec-make") || __xar_case_k == sym("vec-make") || __xar_case_k == sym("f64->bits") || __xar_case_k == sym("bits->f64") || __xar_case_k == sym("i64-popcnt") || __xar_case_k == sym("i64-ctz") || __xar_case_k == sym("i64-clz") || __xar_case_k == sym("crc32-ieee-str") || __xar_case_k == sym("crc32-ieee-u8-vec") || __xar_case_k == sym("adler32-update") || __xar_case_k == sym("adler32-combine") || __xar_case_k == sym("u8-vec-u16-at") || __xar_case_k == sym("u8-vec-u32-at") || __xar_case_k == sym("u8-vec-u56-at") || __xar_case_k == sym("u8-vec-set-u16") || __xar_case_k == sym("u8-vec-set-u32") || __xar_case_k == sym("u8-vec-set-u56") || __xar_case_k == sym("u8-vec-copy") || __xar_case_k == sym("u8-vec-fill") || __xar_case_k == sym("u8-vec-eq-range") || __xar_case_k == sym("u64") || __xar_case_k == sym("u64->i64") || __xar_case_k == sym("u64-not") || __xar_case_k == sym("u64-bswap") || __xar_case_k == sym("u64+") || __xar_case_k == sym("u64-") || __xar_case_k == sym("u64*") || __xar_case_k == sym("u64-mulhi") || __xar_case_k == sym("u64-div") || __xar_case_k == sym("u64-rem") || __xar_case_k == sym("u64-add-carry") || __xar_case_k == sym("u64-sub-borrow") || __xar_case_k == sym("u64-and") || __xar_case_k == sym("u64-or") || __xar_case_k == sym("u64-xor") || __xar_case_k == sym("u64-shl") || __xar_case_k == sym("u64-shr") || __xar_case_k == sym("u64-sar") || __xar_case_k == sym("u64-rotl") || __xar_case_k == sym("u64-rotr") || __xar_case_k == sym("u64=") || __xar_case_k == sym("u64<") || __xar_case_k == sym("u64<=") || __xar_case_k == sym("u64>") || __xar_case_k == sym("u64>=") || __xar_case_k == sym("sha256") || __xar_case_k == sym("hmac-sha256") || __xar_case_k == sym("bytes-sha256-slice") {
        if (xae_genv_try_depth(genv) > 0) {
            xae_dispatch_leaf(bname, arg_vals, genv)
        } else {
            xae_unwrap_guard_mv(xa_try(
                (|| {
                    catch_return(|| {
                        let (v, ng) = xae_dispatch_leaf(bname, arg_vals, genv);
                        vec![xae_ok_sentinel, v, ng]
                    })
                })
            ))
        }
    } else {
        (xae_dispatch_pure_1(bname, arg_vals, genv), genv)
    }
}

/// Registers a list of builtin symbol names as descriptor closures in the global binding map.
pub fn xae_reg_builtins(m: XaeSymMap, specs: XaeSymList) -> XaeSymMap {
    if specs.is_none() {
        m
    } else {
        let sym_2 = head(specs);
        xae_reg_builtins(map_put(m, sym_2, xae_make_builtin(sym_2)), tail(specs))
    }
}

/// Constructs a fresh full evaluator genv populated with all 115+ builtins and child-actor flag.
/// Populates a symbol-to-integer dispatch table from a static alternating `#(sym code ...)` vector.
// local
fn xae_put_sym_codes(v: Vec<Val>, i: i64, n: i64, m: HashMap<Symbol, i64>) -> HashMap<Symbol, i64> {
    if (i >= n) {
        m
    } else {
        xae_put_sym_codes(v, al_wrap((i + 2)), n, map_put(m, al_at(v, i), al_at(v, al_wrap((i + 1)))))
    }
}

/// Builds the O(1) symbol-to-opcode map stored in `genv` slot 19 for `xae-eval-special-d`.
// local
fn xae_make_special_map() -> HashMap<Symbol, i64> {
    let v = cons(sym("byte"), cons(1, cons(sym("mod"), cons(2, cons(sym("*"), cons(3, cons(sym("<"), cons(4, cons(sym(">"), cons(5, cons(sym("<="), cons(6, cons(sym(">="), cons(7, cons(sym("cadr"), cons(8, cons(sym("cddr"), cons(9, cons(sym("nth"), cons(10, cons(sym("numberp"), cons(11, cons(sym("symbolp"), cons(12, cons(sym("pairp"), cons(13, cons(sym("stringp"), cons(14, cons(sym("equal"), cons(15, cons(sym("map-get"), cons(16, cons(sym("get"), cons(16, cons(sym("map-put"), cons(17, cons(sym("fx*"), cons(18, cons(sym("list"), cons(19, cons(sym("null"), cons(20, cons(sym("not"), cons(20, cons(sym("eq"), cons(21, cons(sym("funcall"), cons(22, cons(sym("apply"), cons(23, cons(sym("f64+"), cons(24, cons(sym("f64-"), cons(25, cons(sym("fx>"), cons(26, cons(sym("fx<="), cons(27, cons(sym("fx>="), cons(28, cons(sym("quote"), cons(29, cons(sym("ffi-callback"), cons(30, cons(sym("par-let"), cons(31, cons(sym("values"), cons(32, cons(sym("mv-let"), cons(33, cons(sym("bind"), cons(33, cons(sym("progn"), cons(34, cons(sym("with-arena"), cons(35, cons(sym("and"), cons(36, cons(sym("or"), cons(37, cons(sym("cond"), cons(38, cons(sym("case"), cons(39, cons(sym("lambda"), cons(40, cons(sym("let*"), cons(41, cons(sym("future"), cons(42, cons(sym("quasiquote"), cons(43, cons(sym("unquote"), cons(44, cons(sym("unquote-splicing"), cons(45, cons(sym("->>"), cons(46, cons(sym("defvar"), cons(47, cons(sym("setq"), cons(47, cons(sym("while"), cons(47, cons(sym("catch-return"), cons(48, cons(sym("return-val"), cons(49, cons(sym("export"), cons(50, cons(sym("defun"), cons(51, cons(sym("defun-local"), cons(51, cons(sym("def"), cons(51, cons(sym("def-"), cons(51, cons(sym("extern-c"), cons(51, cons(sym("export-c"), cons(51, cons(sym("defstruct"), cons(51, cons(sym("struct"), cons(51, cons(sym("data"), cons(51, cons(sym("trait"), cons(51, cons(sym("impl"), cons(51, cons(sym("pack-dyn"), cons(52, cons(sym("__xae_b_tcon_chk"), cons(53, cons(sym("__xae_b_ref_all"), cons(54, cons(sym("__xae_b_nt_ok_p"), cons(55, cons(sym("newtype"), cons(56, cons(sym("match"), cons(57, cons(sym("recv-match"), cons(58, cons(sym("if-some"), cons(59, cons(sym("when-some"), cons(59, cons(sym("if-match"), cons(60, cons(sym("when-match"), cons(60, cons(sym("module"), cons(61, cons(sym("import"), cons(62, vec![
        63,
        sym("__xae_b_vec"),
        64,
        sym("__xae_b_vecp"),
        64,
        sym("__xae_b_vec-len"),
        64,
        sym("__xae_b_vec-ref"),
        64,
        sym("__xae_b_vec-set"),
        64,
        sym("__xae_b_plain-vec-p"),
        64,
        sym("__xae_b_raw-f64-struct-p"),
        64,
        sym("__xae_b_raw-i64-struct-p"),
        64,
        sym("__xae_b_eq"),
        64,
        sym("__xae_b_fx="),
        64,
        sym("__xae_b_fx>="),
        64,
        sym("__xae_b_fx<"),
        64,
        sym("__xae_b_fx-"),
        64,
        sym("__xae_b_fx+"),
        64,
        sym("__xae_b_>="),
        64,
        sym("__xae_b_<"),
        64,
        sym("__xae_b_numberp"),
        64,
        sym("fxshl"),
        65,
        sym("fxshr"),
        65
    ]))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))));
    xae_put_sym_codes(v, 0, v.len(), HashMap::new())
}

/// Constructs a fresh evaluator environment with all builtins, capability mask, and slot-19 special-form opcode map.
pub fn xae_make_env_ex(is_child: bool) -> Vec<Val> {
    let m0 = HashMap::new();
    let m1 = xae_reg_builtins(m0, vec![
        sym("cons"),
        sym("car"),
        sym("cdr"),
        sym("cadr"),
        sym("cddr"),
        sym("caar"),
        sym("cdar"),
        sym("list"),
        sym("null"),
        sym("not"),
        sym("pairp"),
        sym("symbolp"),
        sym("stringp"),
        sym("numberp"),
        sym("integerp"),
        sym("fixnump"),
        sym("functionp"),
        sym("eq"),
        sym("equal"),
        sym("append"),
        sym("reverse"),
        sym("length"),
        sym("nth"),
        sym("elt"),
        sym("assoc"),
        sym("member"),
        sym("+"),
        sym("-"),
        sym("*"),
        sym("/"),
        sym("mod"),
        sym("<"),
        sym(">"),
        sym("<="),
        sym(">="),
        sym("="),
        sym("string-length"),
        sym("string-ref"),
        sym("substring"),
        sym("string-append"),
        sym("string-downcase"),
        sym("sha256"),
        sym("hmac-sha256"),
        sym("bytes-sha256-slice"),
        sym("char-code"),
        sym("string-to-symbol"),
        sym("symbol-to-string"),
        sym("string-to-number"),
        sym("number-to-string"),
        sym("funcall"),
        sym("apply"),
        sym("read-file"),
        sym("mmap-file"),
        sym("write-file"),
        sym("write-stdout"),
        sym("append-file"),
        sym("read-line"),
        sym("cli-args"),
        sym("format-sexp"),
        sym("format-program"),
        sym("parse-lisp"),
        sym("print"),
        sym("print-err"),
        sym("error")
    ]);
    let m2 = xae_reg_builtins(m1, vec![
        sym("vec"),
        sym("vec-ref"),
        sym("vec-set"),
        sym("vec-len"),
        sym("vecp"),
        sym("make-map"),
        sym("map-get"),
        sym("map-put"),
        sym("map-del"),
        sym("map-has"),
        sym("map-len"),
        sym("map-keys"),
        sym("mapp"),
        sym("bytes-byte"),
        sym("bytes-u32"),
        sym("bytes-u64"),
        sym("bytes-concat"),
        sym("bytes-patch-u32"),
        sym("bytes-write-file"),
        sym("bytes-u32-at"),
        sym("bytes-u64-at"),
        sym("char-code-at"),
        sym("string-eq-at"),
        sym("string-find"),
        sym("string-join"),
        sym("fx+"),
        sym("fx-"),
        sym("fx*"),
        sym("fx/"),
        sym("fxmod"),
        sym("fx<"),
        sym("fx>"),
        sym("fx<="),
        sym("fx>="),
        sym("fx="),
        sym("fxand"),
        sym("fxor"),
        sym("fxxor"),
        sym("fxshl"),
        sym("fxshr"),
        sym("spawn"),
        sym("self"),
        sym("pidp"),
        sym("make-pid"),
        sym("send"),
        sym("recv"),
        sym("recv-timeout"),
        sym("monitor"),
        sym("node-listen"),
        sym("node-connect"),
        sym("xa-jit-call"),
        sym("sys-argv"),
        sym("sys-stat"),
        sym("sys-lstat"),
        sym("sys-readlink"),
        sym("sys-getcwd"),
        sym("sys-mkdir"),
        sym("sys-rename"),
        sym("sys-unlink"),
        sym("sys-time-ns"),
        sym("sys-wall-seconds"),
        sym("sys-readdir"),
        sym("sys-exec"),
        sym("proc-spawn"),
        sym("proc-write"),
        sym("proc-read-line"),
        sym("proc-wait"),
        sym("pmap"),
        sym("pmap-vec"),
        sym("pfold"),
        sym("force"),
        sym("futurep"),
        sym("bytes-skip-ws"),
        sym("bytes-scan-atom"),
        sym("bytes-find-byte"),
        sym("bytes-find-non-ascii"),
        sym("bytes-find-html-special"),
        sym("bytes-i64-at"),
        sym("bytes-find-byte-in"),
        sym("bytes-find-json-special"),
        sym("bytes-skip-json-ws"),
        sym("bytes-span-eq"),
        sym("strbuf-new"),
        sym("strbufp"),
        sym("strbuf-len"),
        sym("strbuf-push-byte!"),
        sym("strbuf-push-str!"),
        sym("strbuf-push-slice!"),
        sym("strbuf-push-i64!"),
        sym("strbuf-push-backref!"),
        sym("strbuf-to-str"),
        sym("strbuf-clear!"),
        sym("slice"),
        sym("slicep"),
        sym("slice-len"),
        sym("slice-ref"),
        sym("slice-to-string"),
        sym("slice-to-symbol"),
        sym("slice-eq"),
        sym("map-from-pairs"),
        sym("map-merge"),
        sym("map-fold"),
        sym("f64-vec-from-list"),
        sym("f64-vec-len"),
        sym("f64-vec-ref"),
        sym("f64-vec-set"),
        sym("f64-vec-dot"),
        sym("f64-vec-add"),
        sym("f64-vec-mul"),
        sym("f64-vec-scale"),
        sym("f64-vec-sum"),
        sym("f64-vecp"),
        sym("f64-vec-axpy"),
        sym("i64-vec-make"),
        sym("i64-vec-from-list"),
        sym("i64-vec-len"),
        sym("i64-vec-ref"),
        sym("i64-vec-set"),
        sym("i64-vec-sum"),
        sym("i64-vecp"),
        sym("f32-vec-make"),
        sym("f32-vec-from-list"),
        sym("f32-vecp"),
        sym("f32-vec-len"),
        sym("f32-vec-ref"),
        sym("f32-vec-set"),
        sym("f32-vec-dot"),
        sym("f32-vec-add"),
        sym("f32-vec-scale"),
        sym("f32-vec-sum"),
        sym("i32-vec-make"),
        sym("i32-vec-from-list"),
        sym("i32-vecp"),
        sym("i32-vec-len"),
        sym("i32-vec-ref"),
        sym("i32-vec-set"),
        sym("i32-vec-add"),
        sym("i32-vec-dot"),
        sym("i32-vec-sum"),
        sym("u8-vec-make"),
        sym("u8-vec-from-list"),
        sym("u8-vecp"),
        sym("u8-vec-len"),
        sym("u8-vec-ref"),
        sym("u8-vec-set"),
        sym("u8-vec-copy-str"),
        sym("u8-vec-copy-str-2d"),
        sym("u8-vec-blit-2d"),
        sym("u8-vec-find"),
        sym("u8-vec-sum"),
        sym("f64"),
        sym("f64->int"),
        sym("f64->str"),
        sym("f64p"),
        sym("f64+"),
        sym("f64-"),
        sym("f64*"),
        sym("f64/"),
        sym("f64sqrt"),
        sym("f64-floor"),
        sym("f64-ceil"),
        sym("f64-trunc"),
        sym("f64<"),
        sym("f64>"),
        sym("f64="),
        sym("f64-fma"),
        sym("f32-fma"),
        sym("f16-bits->f32"),
        sym("f32->f16-bits"),
        sym("pvec-empty"),
        sym("pvecp"),
        sym("pvec-len"),
        sym("pvec-ref"),
        sym("pvec-set"),
        sym("pvec-push"),
        sym("xa-pvec-ok-p"),
        sym("xa-pvec-len"),
        sym("xa-pvec-ref"),
        sym("xa-std-parse-lisp-try"),
        sym("map"),
        sym("len"),
        sym("at"),
        sym("put"),
        sym("str"),
        sym("sym"),
        sym("int"),
        sym("cat"),
        sym("sub"),
        sym("byte"),
        sym("xa-try"),
        sym("get"),
        sym("has"),
        sym("del"),
        sym("map-get-or"),
        sym("get-or"),
        sym("vec-get-or"),
        sym("pvec-get-or"),
        sym("list-head-or"),
        sym("try-parse-lisp"),
        sym("ffi-null-ptr"),
        sym("ffi-ptr-null?"),
        sym("ffi-ptr-add"),
        sym("ffi-read-bytes"),
        sym("ffi-write-bytes"),
        sym("ffi-find-json-special"),
        sym("ffi-skip-json-ws"),
        sym("ffi-read-str"),
        sym("ffi-read-cstr"),
        sym("ffi-read-i64"),
        sym("ffi-read-i64-fx"),
        sym("ffi-write-i64"),
        sym("ffi-read-i32"),
        sym("ffi-read-u32"),
        sym("ffi-write-i32"),
        sym("ffi-read-f64"),
        sym("ffi-write-f64"),
        sym("ffi-read-f32"),
        sym("ffi-write-f32"),
        sym("ffi-read-u32-be"),
        sym("ffi-write-u32-be"),
        sym("ffi-read-u64-be"),
        sym("ffi-write-u64-be"),
        sym("ffi-span-eq"),
        sym("ffi-memeq"),
        sym("ffi-copy-at"),
        sym("ffi-scan-copy-json-str"),
        sym("ffi-parse-i64-to"),
        sym("ffi-parse-f64-to"),
        sym("ffi-read-leb128-to"),
        sym("ffi-read-zigzag-to"),
        sym("ffi-read-zigzag-array"),
        sym("ffi-write-leb128"),
        sym("ffi-write-zigzag"),
        sym("ffi-write-zigzag-from"),
        sym("ffi-write-zigzag-array"),
        sym("ffi-write-i64-dec"),
        sym("ffi-read-u8"),
        sym("ffi-write-u8"),
        sym("ffi-memcpy"),
        sym("ffi-memset"),
        sym("ffi-read-f64-vec"),
        sym("ffi-read-f64-vec-into!"),
        sym("ffi-write-f64-vec"),
        sym("ffi-read-i64-vec"),
        sym("ffi-write-i64-vec"),
        sym("ffi-f64-dot-ptr"),
        sym("ffi-f64-dot-norm-ptr"),
        sym("ffi-alloc-buf"),
        sym("ffi-free-buf"),
        sym("ffi-state-get"),
        sym("ffi-state-set"),
        sym("ffi-secret-alloc"),
        sym("ffi-zeroize!"),
        sym("secret-slot-from-ffi"),
        sym("ffi-aes128-gcm-seal"),
        sym("ffi-aes128-gcm-open"),
        sym("ffi-aes256-gcm-seal"),
        sym("ffi-aes256-gcm-open"),
        sym("ffi-chacha20-poly1305-seal"),
        sym("ffi-chacha20-poly1305-open"),
        sym("ffi-sha256"),
        sym("ffi-hmac-sha256"),
        sym("sys-fd-read-ptr"),
        sym("sys-fd-read-exact-ptr"),
        sym("sys-fd-write-ptr"),
        sym("sys-fd-read-bytes"),
        sym("sys-fd-write-bytes")
    ]);
    vec![
        xae_t21_reg_builtins(xae_word_reg_builtins(m2)),
        0,
        HashMap::new(),
        HashMap::new(),
        is_child,
        HashMap::new(),
        None,
        cons(sym("env-id"), is_child),
        0,
        None,
        None,
        cons(0, HashMap::new()),
        None,
        0,
        0,
        0,
        0,
        None,
        xae_caps_all(),
        xae_make_special_map()
    ]
}

/// Removes a list of keys from a map (used to strip impure builtins from macro environments).
pub fn xae_del_syms<K, V>(m: HashMap<K, V>, syms: Vec<K>) -> HashMap<K, V> {
    if syms.is_none() {
        m
    } else {
        xae_del_syms(map_del(m, head(syms)), tail(syms))
    }
}

/// Constructs a sandboxed pure evaluator environment for macro expansion by stripping all IO/FS/net/actor/JIT builtins.
pub fn xae_make_pure_env() -> Vec<Val> {
    let env = xae_make_env_ex(None);
    let bm = xae_del_syms(xae_genv_bindings(env), vec![
        sym("read-file"),
        sym("mmap-file"),
        sym("write-file"),
        sym("write-stdout"),
        sym("append-file"),
        sym("read-line"),
        sym("cli-args"),
        sym("print"),
        sym("print-err"),
        sym("bytes-write-file"),
        sym("spawn"),
        sym("self"),
        sym("make-pid"),
        sym("send"),
        sym("recv"),
        sym("recv-timeout"),
        sym("monitor"),
        sym("node-listen"),
        sym("node-connect"),
        sym("xa-jit-call"),
        sym("sys-argv"),
        sym("sys-stat"),
        sym("sys-lstat"),
        sym("sys-readlink"),
        sym("sys-getcwd"),
        sym("sys-mkdir"),
        sym("sys-rename"),
        sym("sys-unlink"),
        sym("sys-time-ns"),
        sym("sys-wall-seconds"),
        sym("sys-readdir"),
        sym("sys-exec"),
        sym("proc-spawn"),
        sym("proc-write"),
        sym("proc-read-line"),
        sym("proc-wait"),
        sym("xa-try"),
        sym("ffi-ptr-add"),
        sym("ffi-read-bytes"),
        sym("ffi-write-bytes"),
        sym("ffi-read-str"),
        sym("ffi-read-cstr"),
        sym("ffi-find-json-special"),
        sym("ffi-skip-json-ws"),
        sym("ffi-read-i64"),
        sym("ffi-read-i64-fx"),
        sym("ffi-write-i64"),
        sym("ffi-read-i32"),
        sym("ffi-read-u32"),
        sym("ffi-write-i32"),
        sym("ffi-read-f64"),
        sym("ffi-write-f64"),
        sym("ffi-read-f32"),
        sym("ffi-write-f32"),
        sym("ffi-read-u32-be"),
        sym("ffi-write-u32-be"),
        sym("ffi-read-u64-be"),
        sym("ffi-write-u64-be"),
        sym("ffi-span-eq"),
        sym("ffi-memeq"),
        sym("ffi-copy-at"),
        sym("ffi-scan-copy-json-str"),
        sym("ffi-parse-i64-to"),
        sym("ffi-parse-f64-to"),
        sym("ffi-read-leb128-to"),
        sym("ffi-read-zigzag-to"),
        sym("ffi-read-zigzag-array"),
        sym("ffi-write-leb128"),
        sym("ffi-write-zigzag"),
        sym("ffi-write-zigzag-from"),
        sym("ffi-write-zigzag-array"),
        sym("ffi-write-i64-dec"),
        sym("ffi-read-u8"),
        sym("ffi-write-u8"),
        sym("ffi-memcpy"),
        sym("ffi-memset"),
        sym("ffi-read-f64-vec"),
        sym("ffi-read-f64-vec-into!"),
        sym("ffi-write-f64-vec"),
        sym("ffi-read-i64-vec"),
        sym("ffi-write-i64-vec"),
        sym("ffi-f64-dot-ptr"),
        sym("ffi-f64-dot-norm-ptr"),
        sym("ffi-alloc-buf"),
        sym("ffi-free-buf"),
        sym("ffi-state-get"),
        sym("ffi-state-set"),
        sym("ffi-secret-alloc"),
        sym("ffi-zeroize!"),
        sym("secret-slot-from-ffi"),
        sym("ffi-aes128-gcm-seal"),
        sym("ffi-aes128-gcm-open"),
        sym("ffi-aes256-gcm-seal"),
        sym("ffi-aes256-gcm-open"),
        sym("ffi-chacha20-poly1305-seal"),
        sym("ffi-chacha20-poly1305-open"),
        sym("ffi-sha256"),
        sym("ffi-hmac-sha256"),
        sym("sys-fd-read-ptr"),
        sym("sys-fd-read-exact-ptr"),
        sym("sys-fd-write-ptr"),
        sym("sys-fd-read-bytes"),
        sym("sys-fd-write-bytes")
    ]);
    map_put(xae_genv_with_bindings(env, bm), 7, cons(sym("pure-env"), None))
}

/// Constructs a fresh top-level evaluator environment with default (non-contract-checking) settings.
pub fn xae_make_env() -> Vec<Val> {
    xae_make_env_ex(None)
}

/// Contracts (requires/ensures/decreases/refinements) are only checked when
/// enabled (CLI --check-contracts), matching the compiled default.
pub fn xae_make_env_ct() -> Vec<Val> {
    xae_genv_with_ctr(xae_make_env_ex(None), true)
}

/// Strips a single trailing newline from a caught host runtime error string for clean CLI reporting.
pub fn xae_strip_trailing_nl(s: String) -> String {
    let n = s.len();
    if ((n > 0) && (al_at(s, al_wrap((n - 1))) == 10)) {
        (&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        s
    }
}

/// Evaluates Alien source inside catch-return with host-guarded parsing and builtins, returning (values ok-p val-or-err new-genv).
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_try_run_ex(src: String, genv: Vec<Val>) -> Val {
    let res = catch_return(|| {
        let ptr = xa_try(
            (|| {
                catch_return(|| {
                    vec![xae_ok_sentinel, xae_parse_lisp(src)]
                })
            })
        );
        let forms = if (vecp(ptr) && al_eq(al_at(ptr, 0), sym("ok"))) {
            {
                let pr = al_at(ptr, 1);
                if (vecp(pr) && (pr.len() == 2) && al_eq(al_at(pr, 0), xae_ok_sentinel)) {
                    al_at(pr, 1)
                } else {
                    return pr;
                }
            }
        } else {
            xae_raise_nonl(al_at(ptr, 1))
        };
        let (v, ng) = xae_eval_program(forms, genv);
        vec![xae_ok_sentinel, v, ng]
    });
    if (vecp(res) && (res.len() == 3) && al_eq(al_at(res, 0), xae_ok_sentinel)) {
        (true, al_at(res, 1), al_at(res, 2))
    } else if (pairp(res) && al_eq(head(res), xae_err_sentinel)) {
        (None, xae_strip_trailing_nl(xae_err_text(tail(res))), genv)
    } else {
        (None, "Uncaught return-val outside catch-return", genv)
    }
}

/// Returns (cons t value) on success, or (cons nil err-msg) on interpreter error.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_try_run(src: String, genv: Vec<Val>) -> XaeTryRes {
    let (ok, v, _ng) = xae_try_run_ex(src, genv);
    cons(ok, v)
}

/// Invokes a named global function with pre-parsed args inside catch-return, returning (t . val) or (nil . err).
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_try_call(genv: Vec<Val>, fn_name: String, call_args: Vec<Val>) -> XaeTryRes {
    let res = catch_return(|| {
        let fn_ = xae_env_lookup(string_to_symbol(fn_name), None, genv);
        let (v, _ng) = xae_apply_tail(fn_, call_args, genv);
        cons(xae_ok_sentinel, xae_single(v))
    });
    if (pairp(res) && al_eq(head(res), xae_ok_sentinel)) {
        cons(true, tail(res))
    } else if (pairp(res) && al_eq(head(res), xae_err_sentinel)) {
        cons(None, xae_strip_trailing_nl(xae_err_text(tail(res))))
    } else {
        cons(None, "Uncaught return-val outside catch-return")
    }
}

/// Parses the CLI --args string and validates it is a single proper list S-expression.
pub fn xae_try_parse_args(args_str: String) -> XaeTryRes {
    let res = catch_return(|| {
        let forms = xae_parse_lisp(args_str);
        if (pairp(forms) && tail(forms).is_none()) {
            let al = head(forms);
            xae_check_proper_list(al, "cli --args");
            cons(xae_ok_sentinel, al)
        } else {
            xae_raise("--args must be a single proper list S-expression")
        }
    });
    if (pairp(res) && al_eq(head(res), xae_ok_sentinel)) {
        cons(true, tail(res))
    } else {
        cons(None, xae_err_text(tail(res)))
    }
}

