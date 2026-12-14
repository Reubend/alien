// [Alien pure view (rust) | 91 fns, 0 structs | 0 effectful]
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

/// Classifies a value into one of the six vector families (excluding raw structs and nan-maps), or nil.
// local
fn xae_t21_vecx_fam(v: Val) -> Option<Symbol> {
    if al_truthy(&(xae_plain_vec_p(v))) {
        sym("vec")
    } else if i64_vecp(v) {
        sym("i64")
    } else if f64_vecp(v) {
        sym("f64")
    } else if f32_vecp(v) {
        sym("f32")
    } else if i32_vecp(v) {
        sym("i32")
    } else if u8_vecp(v) {
        sym("u8")
    } else {
        None
    }
}

/// Returns the element count of a classified vector value.
// local
fn xae_t21_vecx_len(fam: Symbol, v: Val) -> i64 {
    let __xar_case_k = fam;
    if __xar_case_k == sym("vec") {
        v.len()
    } else if __xar_case_k == sym("i64") {
        v.len()
    } else if __xar_case_k == sym("f64") {
        v.len()
    } else if __xar_case_k == sym("f32") {
        v.len()
    } else if __xar_case_k == sym("i32") {
        v.len()
    } else {
        v.len()
    }
}

/// Returns the runtime maximum element count enforced for a vector family.
// local
fn xae_t21_vecx_max(fam: Symbol) -> i64 {
    let __xar_case_k = fam;
    if __xar_case_k == sym("vec") || __xar_case_k == sym("i64") || __xar_case_k == sym("f64") {
        33554432
    } else if __xar_case_k == sym("f32") || __xar_case_k == sym("i32") {
        134217724
    } else {
        268435456
    }
}

/// Tail-recursively copies `cnt` boxed vector slots from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !vec, -> !vec
fn xae_t21_copy_vec(dst: Vec<Val>, src: Vec<Val>, s_off: i64, d_off: i64, cnt: i64) -> Vec<Val> {
    if (cnt <= 0) {
        dst
    } else {
        xae_t21_copy_vec(vec_set(dst, d_off, al_vec_ref(src, s_off)), src, al_wrap((s_off + 1)), al_wrap((d_off + 1)), al_wrap((cnt - 1)))
    }
}

/// Tail-recursively copies `cnt` i64-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !i64-vec, -> !i64-vec
fn xae_t21_copy_i64(dst: Vec<i64>, src: Vec<i64>, s_off: i64, d_off: i64, cnt: i64) -> Vec<i64> {
    if (cnt <= 0) {
        dst
    } else {
        xae_t21_copy_i64(i64_vec_set(dst, d_off, al_vec_ref(src, s_off)), src, al_wrap((s_off + 1)), al_wrap((d_off + 1)), al_wrap((cnt - 1)))
    }
}

/// Tail-recursively copies `cnt` f64-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !f64-vec, -> !f64-vec
fn xae_t21_copy_f64(dst: Vec<f64>, src: Vec<f64>, s_off: i64, d_off: i64, cnt: i64) -> Vec<f64> {
    if (cnt <= 0) {
        dst
    } else {
        xae_t21_copy_f64(f64_vec_set(dst, d_off, al_vec_ref(src, s_off)), src, al_wrap((s_off + 1)), al_wrap((d_off + 1)), al_wrap((cnt - 1)))
    }
}

/// Tail-recursively copies `cnt` f32-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !f32-vec, -> !f32-vec
fn xae_t21_copy_f32(dst: Vec<f32>, src: Vec<f32>, s_off: i64, d_off: i64, cnt: i64) -> Vec<f32> {
    if (cnt <= 0) {
        dst
    } else {
        xae_t21_copy_f32(f32_vec_set(dst, d_off, al_vec_ref(src, s_off)), src, al_wrap((s_off + 1)), al_wrap((d_off + 1)), al_wrap((cnt - 1)))
    }
}

/// Tail-recursively copies `cnt` i32-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !i32-vec, -> !i32-vec
fn xae_t21_copy_i32(dst: Vec<i32>, src: Vec<i32>, s_off: i64, d_off: i64, cnt: i64) -> Vec<i32> {
    if (cnt <= 0) {
        dst
    } else {
        xae_t21_copy_i32(i32_vec_set(dst, d_off, al_vec_ref(src, s_off)), src, al_wrap((s_off + 1)), al_wrap((d_off + 1)), al_wrap((cnt - 1)))
    }
}

/// Tail-recursively copies `cnt` u8-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !u8-vec, -> !u8-vec
fn xae_t21_copy_u8(dst: Vec<u8>, src: Vec<u8>, s_off: i64, d_off: i64, cnt: i64) -> Vec<u8> {
    if (cnt <= 0) {
        dst
    } else {
        xae_t21_copy_u8(u8_vec_set(dst, d_off, al_vec_ref(src, s_off)), src, al_wrap((s_off + 1)), al_wrap((d_off + 1)), al_wrap((cnt - 1)))
    }
}

/// Allocates a fresh vector of `fam` containing `a[0..na)` followed by `b[0..nb)`.
// local
fn xae_t21_append_fam(fam: Symbol, a: Val, b: Val, na: i64, nb: i64) -> Val {
    let tot = al_wrap((na + nb));
    let __xar_case_k = fam;
    if __xar_case_k == sym("vec") {
        xae_t21_copy_vec(xae_t21_copy_vec(vec![None; (tot) as usize], a, 0, 0, na), b, 0, na, nb)
    } else if __xar_case_k == sym("i64") {
        xae_t21_copy_i64(xae_t21_copy_i64(vec![0; (tot) as usize], a, 0, 0, na), b, 0, na, nb)
    } else if __xar_case_k == sym("f64") {
        xae_t21_copy_f64(xae_t21_copy_f64(vec![(0.0) as f64; (tot) as usize], a, 0, 0, na), b, 0, na, nb)
    } else if __xar_case_k == sym("f32") {
        xae_t21_copy_f32(xae_t21_copy_f32(vec![0.0; (tot) as usize], a, 0, 0, na), b, 0, na, nb)
    } else if __xar_case_k == sym("i32") {
        xae_t21_copy_i32(xae_t21_copy_i32(vec![0; (tot) as usize], a, 0, 0, na), b, 0, na, nb)
    } else {
        xae_t21_copy_u8(xae_t21_copy_u8(vec![0; (tot) as usize], a, 0, 0, na), b, 0, na, nb)
    }
}

/// Allocates a fresh vector of `fam` containing `v[0..n)` followed by validated element `x`.
// local
fn xae_t21_push_fam(fam: Symbol, v: Val, n: i64, x: Val) -> Val {
    let tot = al_wrap((n + 1));
    let __xar_case_k = fam;
    if __xar_case_k == sym("vec") {
        vec_set(xae_t21_copy_vec(vec![None; (tot) as usize], v, 0, 0, n), n, x)
    } else if __xar_case_k == sym("i64") {
        i64_vec_set(xae_t21_copy_i64(vec![0; (tot) as usize], v, 0, 0, n), n, x)
    } else if __xar_case_k == sym("f64") {
        f64_vec_set(xae_t21_copy_f64(vec![(0.0) as f64; (tot) as usize], v, 0, 0, n), n, x)
    } else if __xar_case_k == sym("f32") {
        f32_vec_set(xae_t21_copy_f32(vec![0.0; (tot) as usize], v, 0, 0, n), n, x)
    } else if __xar_case_k == sym("i32") {
        i32_vec_set(xae_t21_copy_i32(vec![0; (tot) as usize], v, 0, 0, n), n, x)
    } else {
        u8_vec_set(xae_t21_copy_u8(vec![0; (tot) as usize], v, 0, 0, n), n, x)
    }
}

/// Allocates a fresh vector of `fam` containing `v[lo..lo+cnt)`.
// local
fn xae_t21_sub_fam(fam: Symbol, v: Val, lo: i64, cnt: i64) -> Val {
    let __xar_case_k = fam;
    if __xar_case_k == sym("vec") {
        xae_t21_copy_vec(vec![None; (cnt) as usize], v, lo, 0, cnt)
    } else if __xar_case_k == sym("i64") {
        xae_t21_copy_i64(vec![0; (cnt) as usize], v, lo, 0, cnt)
    } else if __xar_case_k == sym("f64") {
        xae_t21_copy_f64(vec![(0.0) as f64; (cnt) as usize], v, lo, 0, cnt)
    } else if __xar_case_k == sym("f32") {
        xae_t21_copy_f32(vec![0.0; (cnt) as usize], v, lo, 0, cnt)
    } else if __xar_case_k == sym("i32") {
        xae_t21_copy_i32(vec![0; (cnt) as usize], v, lo, 0, cnt)
    } else {
        xae_t21_copy_u8(vec![0; (cnt) as usize], v, lo, 0, cnt)
    }
}

/// Validates an element for `vec-push` with exact compiled `<k>-set` error wording and signed 64-bit i64 lanes.
// local
fn xae_t21_chk_elem(fam: Symbol, x: Val) -> Val {
    let __xar_case_k = fam;
    if __xar_case_k == sym("vec") {
        x
    } else if __xar_case_k == sym("i64") {
        if al_truthy(&(xae_fix64p(x))) {
            x
        } else {
            xae_raise("Expected integer")
        }
    } else if __xar_case_k == sym("f64") {
        if (f64p(x) || numberp(x)) {
            x
        } else {
            xae_raise(concat("expected an f64 value, got ", xae_type_name(x)))
        }
    } else if __xar_case_k == sym("f32") {
        if (f64p(x) || numberp(x)) {
            x
        } else {
            xae_raise("Expected integer")
        }
    } else if __xar_case_k == sym("i32") {
        if ((!numberp(x)) || f64p(x)) {
            xae_raise("Expected integer")
        } else if ((x < -2147483648) || (x > 2147483647)) {
            xae_raise("i32 element out of range (expected -2147483648..2147483647)")
        } else {
            x
        }
    } else {
        if ((!numberp(x)) || f64p(x)) {
            xae_raise("Expected integer")
        } else if ((x < 0) || (x > 255)) {
            xae_raise("u8 element out of range (expected 0..255)")
        } else {
            x
        }
    }
}

/// Requires a 61-bit fixnum index for slicing forms, raising Runtime type error (precedence level 2) otherwise.
// local
fn xae_t21_req_fx(v: Val) -> i64 {
    if (numberp(v) && (!f64p(v)) && al_truthy(&(xae_fix61p(v)))) {
        v
    } else {
        xae_raise("Runtime type error")
    }
}

/// Builtin handler for `vec-append`: checks arg0 kind, arg1 matching family, and family size cap before copying.
// local
fn xae_b_vec_append(args: Val) -> Val {
    xae_arity2(args, "vec-append");
    let a = head(args);
    let b = head(tail(args));
    let fa = xae_t21_vecx_fam(a);
    if fa.is_none() {
        xae_raise("Runtime type error")
    } else {
        let fb = xae_t21_vecx_fam(b);
        if (!(al_eq(fa, fb))) {
            xae_raise("Runtime type error")
        } else {
            let na = xae_t21_vecx_len(fa, a);
            let nb = xae_t21_vecx_len(fa, b);
            if ((na + nb) > xae_t21_vecx_max(fa)) {
                xae_raise("Index out of bounds")
            } else {
                xae_t21_append_fam(fa, a, b, na, nb)
            }
        }
    }
}

/// Builtin handler for `vec-push`: checks arg0 kind, element conversion, and family size cap before copying.
// local
fn xae_b_vec_push(args: Val) -> Val {
    xae_arity2(args, "vec-push");
    let v = head(args);
    let fam = xae_t21_vecx_fam(v);
    if fam.is_none() {
        xae_raise("Runtime type error")
    } else {
        let x = xae_t21_chk_elem(fam, head(tail(args)));
        let n = xae_t21_vecx_len(fam, v);
        if ((n + 1) > xae_t21_vecx_max(fam)) {
            xae_raise("Index out of bounds")
        } else {
            xae_t21_push_fam(fam, v, n, x)
        }
    }
}

/// Builtin handler for `vec-sub`: checks arg0 kind, fixnum lo/hi, and 0 <= lo <= hi <= len before copying.
// local
fn xae_b_vec_sub(args: Val) -> Val {
    xae_arity3(args, "vec-sub");
    let v = head(args);
    let fam = xae_t21_vecx_fam(v);
    if fam.is_none() {
        xae_raise("Runtime type error")
    } else {
        let lo = xae_t21_req_fx(head(tail(args)));
        let hi = xae_t21_req_fx(nth(2, args));
        let n = xae_t21_vecx_len(fam, v);
        if ((lo < 0) || (hi < lo) || (hi > n)) {
            xae_raise("Index out of bounds")
        } else {
            xae_t21_sub_fam(fam, v, lo, al_wrap((hi - lo)))
        }
    }
}

/// Builtin handler for `vec-take` and `vec-drop`: checks arg0 kind, fixnum k, and 0 <= k <= len before slicing.
// local
fn xae_b_vec_take_drop(is_take: bool, bname: String, args: Val) -> Val {
    xae_arity2(args, bname);
    let v = head(args);
    let fam = xae_t21_vecx_fam(v);
    if fam.is_none() {
        xae_raise("Runtime type error")
    } else {
        let k = xae_t21_req_fx(head(tail(args)));
        let n = xae_t21_vecx_len(fam, v);
        if ((k < 0) || (k > n)) {
            xae_raise("Index out of bounds")
        } else {
            xae_t21_sub_fam(fam, v, (if al_truthy(&(is_take)) { 0 } else { k }), (if al_truthy(&(is_take)) { k } else { al_wrap((n - k)) }))
        }
    }
}

/// Builtin handler for `vec-tail`: checks arg0 kind and 1 <= len before returning slice [1, len).
// local
fn xae_b_vec_tail(args: Val) -> Val {
    let v = xae_arity1(args, "vec-tail");
    let fam = xae_t21_vecx_fam(v);
    if fam.is_none() {
        xae_raise("Runtime type error")
    } else {
        let n = xae_t21_vecx_len(fam, v);
        if (n < 1) {
            xae_raise("Index out of bounds")
        } else {
            xae_t21_sub_fam(fam, v, 1, al_wrap((n - 1)))
        }
    }
}

/// Registers the six Wave-T21 Pillar C vector builtins in the global evaluator binding map.
pub fn xae_t21_reg_builtins(m: XaeSymMap) -> XaeSymMap {
    xae_reg_builtins(
        m,
        vec![
            sym("vec-append"),
            sym("vec-push"),
            sym("vec-sub"),
            sym("vec-take"),
            sym("vec-drop"),
            sym("vec-tail")
        ]
    )
}

/// Dispatches the six Wave-T21 Pillar C vector builtins from `xae-dispatch-pure-tail`.
pub fn xae_t21_dispatch(bname: Val, arg_vals: Val, genv: Val) -> Val {
    let __xar_case_k = bname;
    if __xar_case_k == sym("vec-append") {
        xae_b_vec_append(arg_vals)
    } else if __xar_case_k == sym("vec-push") {
        xae_b_vec_push(arg_vals)
    } else if __xar_case_k == sym("vec-sub") {
        xae_b_vec_sub(arg_vals)
    } else if __xar_case_k == sym("vec-take") {
        xae_b_vec_take_drop(true, "vec-take", arg_vals)
    } else if __xar_case_k == sym("vec-drop") {
        xae_b_vec_take_drop(None, "vec-drop", arg_vals)
    } else {
        xae_b_vec_tail(arg_vals)
    }
}

/// Recognizes a canonical compound linear length slot `("lin" c0 ((v1 . c1) ...))`.
pub fn xae_t21_vlin_p(x: Val) -> bool {
    (pairp(x) && (head(x) == "lin"))
}

/// Recognizes a reader/normalizer float literal (`4.0` or `(quote 4.0)` after `xae-norm-f64-lits`).
pub fn xae_t21_f64_lit_p(x: Val) -> bool {
    (
        f64p(x) ||
        (
            pairp(x) &&
            (
                al_eq(head(x), sym("quote")) &&
                (pairp(tail(x)) && (tail(tail(x)).is_none() && f64p(head(tail(x)))))
            )
        )
    )
}

/// Tests whether `x` is an integer literal (fixnum or BigInt, not float).
// local
fn xae_t21_int_lit_p(x: Val) -> bool {
    (numberp(x) && (!f64p(x)))
}

/// Checks whether integer `x` lies within the signed bound `[-lim, lim]`.
// local
fn xae_t21_in_bound_p(x: Val, lim: i64) -> bool {
    (if al_truthy(&(xae_t21_int_lit_p(x))) { ((x >= (0 - lim)) && (x <= lim)) } else { None })
}

/// Compares two strings lexicographically by byte value, returning -1, 0, or 1.
// local
fn xae_t21_str_cmp_loop(a: String, b: String, i: i64, na: i64, nb: i64) -> i64 {
    if ((i >= na) && (i >= nb)) {
        0
    } else if (i >= na) {
        -1
    } else if (i >= nb) {
        1
    } else {
        let ca = al_at(a, i);
        let cb = al_at(b, i);
        if (ca < cb) {
            -1
        } else if (ca > cb) {
            1
        } else {
            xae_t21_str_cmp_loop(a, b, al_wrap((i + 1)), na, nb)
        }
    }
}

/// Lexicographic string comparator for sorting canonical linear length variables by lowercase name.
// local
fn xae_t21_str_cmp(a: String, b: String) -> i64 {
    xae_t21_str_cmp_loop(a, b, 0, a.len(), b.len())
}

/// Expands a canonical slot (integer, variable string, or `("lin" c ts)`) into `(c ts)`.
// local
fn xae_t21_parts(x: Val) -> Val {
    if al_truthy(&(xae_t21_vlin_p(x))) {
        tail(x)
    } else if al_truthy(&(xae_t21_int_lit_p(x))) {
        vec![x, None]
    } else if stringp(x) {
        vec![0, vec![cons(x, 1)]]
    } else {
        None
    }
}

/// Inserts signed term `(v . c)` into sorted alist `ts`, merging equal keys and dropping zero terms.
// local
fn xae_t21_insert(v: String, c: i64, ts: Val, acc: Val) -> Val {
    if (c == 0) {
        cons(true, append(reverse(acc), ts))
    } else if ts.is_none() {
        cons(true, reverse(cons(cons(v, c), acc)))
    } else {
        let e = head(ts);
        let cmp = xae_t21_str_cmp(v, head(e));
        if (cmp < 0) {
            cons(true, append(reverse(cons(cons(v, c), acc)), ts))
        } else if (cmp > 0) {
            xae_t21_insert(v, c, tail(ts), cons(e, acc))
        } else {
            let n = (c + tail(e));
            if (!(al_truthy(&(xae_t21_in_bound_p(n, 1073741824))))) {
                None
            } else if (n == 0) {
                cons(true, append(reverse(acc), tail(ts)))
            } else {
                cons(true, append(reverse(cons(cons(v, n), acc)), tail(ts)))
            }
        }
    }
}

/// Merges all `(v . c)` terms in `xs` into sorted alist `ts`, returning nil on intermediate overflow.
// local
fn xae_t21_insert_all(xs: Val, ts: Val) -> Val {
    if xs.is_none() {
        cons(true, ts)
    } else {
        let it = head(xs);
        let c = tail(it);
        let r = if al_truthy(&(xae_t21_in_bound_p(c, 1073741824))) {
            xae_t21_insert(head(it), c, ts, None)
        } else {
            None
        };
        if r.is_none() {
            None
        } else {
            xae_t21_insert_all(tail(xs), tail(r))
        }
    }
}

/// Checks that every term coefficient in `ts` stays within `[-lim, lim]`.
// local
fn xae_t21_coeffs_in_bound_p(ts: Val, lim: i64) -> bool {
    if ts.is_none() {
        true
    } else if al_truthy(&(xae_t21_in_bound_p(tail(head(ts)), lim))) {
        xae_t21_coeffs_in_bound_p(tail(ts), lim)
    } else {
        None
    }
}

/// Collapses a canonical `(c ts)` pair to an integer or atomic variable string when possible.
// local
fn xae_t21_collapse(c: Val, ts: Val) -> Val {
    if ts.is_none() {
        c
    } else if ((c == 0) && tail(ts).is_none() && (tail(head(ts)) == 1)) {
        head(head(ts))
    } else {
        vec!["lin", c, ts]
    }
}

/// Scales every coefficient in work term list `ts` by `k` under the 2^30 intermediate limit.
// local
fn xae_t21_scale_terms(ts: Val, k: Val, acc: Val) -> Val {
    if ts.is_none() {
        cons(true, reverse(acc))
    } else {
        let n = (k * tail(head(ts)));
        if al_truthy(&(xae_t21_in_bound_p(n, 1073741824))) {
            xae_t21_scale_terms(tail(ts), k, (if (n == 0) { acc } else { cons(cons(head(head(ts)), n), acc) }))
        } else {
            None
        }
    }
}

/// Adds two bounded work forms `(c ts)` under the 2^30 intermediate limit and 16-term cap.
// local
fn xae_t21_work_add(a: Val, b: Val) -> Val {
    if (al_truthy(&(a)) && al_truthy(&(b))) {
        let c = (head(a) + head(b));
        let r = xae_t21_insert_all(head(tail(b)), head(tail(a)));
        if (al_truthy(&(r)) &&
            al_truthy(&(xae_t21_in_bound_p(c, 1073741824))) &&
            (xae_proper_list_len_loop(tail(r), 0) <= 16)) {
            vec![c, tail(r)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Scales a bounded work form `(c ts)` by `k` under the 2^30 intermediate limit.
// local
fn xae_t21_work_scale(a: Val, k: Val) -> Val {
    if (al_truthy(&(a)) && al_truthy(&(xae_t21_in_bound_p(k, 1073741824)))) {
        let c = (head(a) * k);
        let r = xae_t21_scale_terms(head(tail(a)), k, None);
        if (al_truthy(&(r)) && al_truthy(&(xae_t21_in_bound_p(c, 1073741824)))) {
            vec![c, tail(r)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Finalizes a work form into a canonical slot only when constant and coefficients lie within [-1048576, 1048576].
// local
fn xae_t21_work_slot(w: Val) -> Val {
    if (al_truthy(&(w)) &&
        al_truthy(&(xae_t21_in_bound_p(head(w), 1048576))) &&
        al_truthy(&(xae_t21_coeffs_in_bound_p(head(tail(w)), 1048576)))) {
        xae_t21_collapse(head(w), head(tail(w)))
    } else {
        None
    }
}

/// Raises C7 when a declared length expression exceeds parse, variable, or canonicalization budgets.
// local
fn xae_t21_budget_error(expr: Val) -> Val {
    xae_raise(concat("Type error: length ", xae_format_sexp(expr), " exceeds the length budget"))
}

/// Raises C1 when a declared length literal or folded constant is negative.
// local
fn xae_t21_negative_error(n: Val) -> Val {
    xae_raise(concat("Type error: length ", n.to_string(), " is negative"))
}

/// Pushes operand nodes onto the bounded parser scan worklist with incremented depth.
// local
fn xae_t21_push_nodes(xs: Val, depth: i64, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xae_t21_push_nodes(tail(xs), depth, cons(cons(head(xs), depth), acc))
    }
}

/// Scans a length expression for the 32-node, depth-8, and 8-distinct-variable budgets, collecting all source names.
// local
fn xae_t21_scan(pending: Val, count: i64, names: Val, expr: Val, signed: bool) -> Val {
    if pending.is_none() {
        let ks = map_keys(names);
        if (xae_proper_list_len_loop(ks, 0) > 8) {
            xae_t21_budget_error(expr)
        } else {
            ks
        }
    } else if ((count >= 32) || (tail(head(pending)) > 8)) {
        xae_t21_budget_error(expr)
    } else {
        let node = head(head(pending));
        let depth = tail(head(pending));
        let rem = tail(pending);
        let nm = (if al_truthy(&(xae_t12_len_sym_p(node))) { string_downcase(node.to_string()) } else { None });
        if al_truthy(&(xae_t21_f64_lit_p(node))) {
            xae_t21_budget_error(expr)
        } else if (pairp(node) && al_truthy(&(xae_case_proper_p(node)))) {
            xae_t21_scan(xae_t21_push_nodes(tail(node), al_wrap((depth + 1)), rem), al_wrap((count + 1)), names, expr, signed)
        } else if (al_truthy(&(xae_t21_int_lit_p(node))) && (!al_truthy(&(signed))) && (node < 0)) {
            xae_t21_negative_error(node)
        } else {
            xae_t21_scan(rem, al_wrap((count + 1)), (if nm.is_none() { names } else { map_put(names, nm, true) }), expr, signed)
        }
    }
}

/// Reduces a variadic `+` sum of length subexpressions into a bounded work form.
// local
fn xae_t21_parse_sum(xs: Val, w: Val, expr: Val, signed: bool) -> Val {
    if (xs.is_none() || w.is_none()) {
        w
    } else {
        xae_t21_parse_sum(tail(xs), xae_t21_work_add(w, xae_t21_parse_work(head(xs), expr, signed)), expr, signed)
    }
}

/// Normalizes one compound length operator (`+`, `-`, `*`), raising exact C2/C7/C8 diagnostics on invalid forms.
// local
fn xae_t21_parse_op(x: Val, expr: Val, signed: bool) -> Val {
    let op = if (symbolp(head(x)) && (!head(x).is_none())) {
        string_downcase(head(x).to_string())
    } else {
        xae_format_sexp(head(x))
    };
    let xs = tail(x);
    let n = xae_proper_list_len_loop(xs, 0);
    if (op == "+") {
        if ((n >= 2) && (n <= 8)) {
            xae_t21_parse_sum(xs, vec![0, None], expr, signed)
        } else {
            xae_t21_budget_error(expr)
        }
    } else if (op == "-") {
        if (n == 2) {
            xae_t21_work_add(xae_t21_parse_work(head(xs), expr, signed), xae_t21_work_scale(xae_t21_parse_work(head(tail(xs)), expr, signed), -1))
        } else {
            xae_t21_budget_error(expr)
        }
    } else if (op == "*") {
        if (!(n == 2)) {
            xae_t21_budget_error(expr)
        } else if al_truthy(&(xae_t21_in_bound_p(head(xs), 1048576))) {
            xae_t21_work_scale(xae_t21_parse_work(head(tail(xs)), expr, signed), head(xs))
        } else if al_truthy(&(xae_t21_in_bound_p(head(tail(xs)), 1048576))) {
            xae_t21_work_scale(xae_t21_parse_work(head(xs), expr, signed), head(tail(xs)))
        } else if (al_truthy(&(xae_t21_int_lit_p(head(xs)))) || al_truthy(&(xae_t21_int_lit_p(head(tail(xs)))))) {
            xae_t21_budget_error(expr)
        } else {
            xae_raise(concat("Type error: nonlinear length ", xae_format_sexp(x), ": a length may multiply a variable only by a non-negative integer literal"))
        }
    } else {
        xae_raise(concat("Type error: ", op, " is not a length operator; lengths use +, - and * by an integer literal"))
    }
}

/// Parses a length subexpression into a bounded work form `(c ts)`.
// local
fn xae_t21_parse_work(x: Val, expr: Val, signed: bool) -> Val {
    let nm = (if al_truthy(&(xae_t12_len_sym_p(x))) { string_downcase(x.to_string()) } else { None });
    if al_truthy(&(xae_t21_f64_lit_p(x))) {
        xae_t21_budget_error(expr)
    } else if al_truthy(&(xae_t21_in_bound_p(x, 1048576))) {
        vec![x, None]
    } else if al_truthy(&(xae_t21_int_lit_p(x))) {
        xae_t21_budget_error(expr)
    } else if (!nm.is_none()) {
        vec![0, vec![cons(nm, 1)]]
    } else if (pairp(x) && al_truthy(&(xae_case_proper_p(x)))) {
        xae_t21_parse_op(x, expr, signed)
    } else {
        xae_raise(concat("Type error: ", xae_format_sexp(x), " is not a length operator; lengths use +, - and * by an integer literal"))
    }
}

/// Parses and canonicalizes a length expression, returning `(slot source-names)` or raising exact C1/C2/C7/C8.
pub fn xae_t21_parse_data(expr: Val, signed: bool) -> Val {
    let names = xae_t21_scan(vec![cons(expr, 1)], 0, HashMap::new(), expr, signed);
    let slot = xae_t21_work_slot(xae_t21_parse_work(expr, expr, signed));
    if slot.is_none() {
        xae_t21_budget_error(expr)
    } else if ((!al_truthy(&(signed))) && al_truthy(&(xae_t21_int_lit_p(slot))) && (slot < 0)) {
        xae_t21_negative_error(slot)
    } else {
        vec![slot, names]
    }
}

/// Non-raising shape check recognizing compound linear length expressions (`+`, `-`, `*`) for type disambiguation.
pub fn xae_t21_len_shape_p(x: Val) -> bool {
    if pairp(x) {
        if al_truthy(&(xae_case_proper_p(x))) {
            if symbolp(head(x)) {
                if (!head(x).is_none()) {
                    {
                        let op = string_downcase(head(x).to_string());
                        ((op == "+") || ((op == "-") || (op == "*")))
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

/// Chunks sums with more than eight terms into deterministic right-associated seven-term groups.
// local
fn xae_t21_sum_tail(xs: Val, n: i64) -> Val {
    if xs.is_none() {
        None
    } else if ((n == 0) && pairp(tail(xs))) {
        vec![cons(sym("+"), xae_t21_sum_tail(xs, 7))]
    } else {
        cons(head(xs), xae_t21_sum_tail(tail(xs), al_wrap((n - 1))))
    }
}

/// Formats a list of summands into an atomic expression or a bounded `+` S-expression.
// local
fn xae_t21_sum_tree(xs: Val) -> Val {
    if xs.is_none() {
        0
    } else if tail(xs).is_none() {
        head(xs)
    } else if (xae_proper_list_len_loop(xs, 0) <= 8) {
        cons(sym("+"), xs)
    } else {
        cons(sym("+"), xae_t21_sum_tail(xs, 7))
    }
}

/// Collects printed terms matching `sign` (0: all signed, 1: positive, -1: negated negative).
// local
fn xae_t21_print_terms(ts: Val, sign: i64, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else {
        let it = head(ts);
        let c = tail(it);
        let v = string_to_symbol(head(it));
        let k = (if (sign == -1) { (0 - c) } else { c });
        xae_t21_print_terms(tail(ts), sign, if ((sign == 0) || (k > 0)) {
            cons((if (k == 1) { v } else { vec![sym("*"), k, v] }), acc)
        } else {
            acc
        })
    }
}

/// Formats a canonical length slot into grammar-valid user-facing text without negative literals.
pub fn xae_t21_fmt_user(x: Val) -> String {
    let w = xae_t21_parts(x);
    let c = head(w);
    let ts = head(tail(w));
    let ps = xae_t21_print_terms(ts, 1, (if (c > 0) { vec![c] } else { None }));
    let ns = xae_t21_print_terms(ts, -1, (if (c < 0) { vec![(0 - c)] } else { None }));
    xae_format_sexp(
        if ns.is_none() {
            xae_t21_sum_tree(ps)
        } else {
            vec![sym("-"), xae_t21_sum_tree(ps), xae_t21_sum_tree(ns)]
        }
    )
}

/// Encodes a compound canonical slot using the uppercase `#L:` prefix unreachable by lowercased variable names.
pub fn xae_t21_desc_suffix(lin: Val) -> String {
    let c = head(tail(lin));
    let ts = nth(2, lin);
    let xs = xae_t21_print_terms(ts, 0, (if (c == 0) { None } else { vec![c] }));
    concat("#L:", xae_format_sexp(xae_t21_sum_tree(xs)))
}

/// Parses a `#L:...` descriptor suffix back into its canonical compound length slot, or nil.
pub fn xae_t21_desc_parse(suf: String) -> Val {
    if ((suf.len() >= 3) && al_truthy(&(string_eq_at(suf, 0, "#L:")))) {
        head(xae_t21_parse_data(head(parse_lisp((&suf[3..suf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))), true))
    } else {
        None
    }
}

/// Normalizes a compound length argument of `(vec T L)` or `(<fam> L)` into its runtime descriptor.
pub fn xae_t21_norm_vec_len(kind: String, expr: Val) -> String {
    let slot = head(xae_t21_parse_data(expr, None));
    if al_truthy(&(xae_t21_vlin_p(slot))) {
        concat(xae_t12_len_pfx(kind), xae_t21_desc_suffix(slot))
    } else if stringp(slot) {
        xae_t12_lenvar_pt(kind, string_to_symbol(slot))
    } else {
        concat(xae_t12_len_pfx(kind), slot.to_string())
    }
}

/// Validates that every source variable in a compound length (including cancelled ones) is declared in `tpset`.
// local
fn xae_t21_chk_names(ns: Val, tpset: Val, texpr: Val) -> Val {
    if ns.is_none() {
        true
    } else if al_truthy(&(xae_lr_tp_p(tpset, head(ns)))) {
        xae_t21_chk_names(tail(ns), tpset, texpr)
    } else {
        xae_raise(concat("Type error: undeclared length variable ", head(ns), " in ", xae_format_sexp(texpr)))
    }
}

/// Validates variable scoping for an atomic or compound length slot against the enclosing header's `tpset`.
pub fn xae_t21_chk_len_scope(x: Val, tpset: Val, texpr: Val) -> Val {
    if pairp(x) {
        xae_t21_chk_names(head(tail(xae_t21_parse_data(x, None))), tpset, texpr)
    } else {
        xae_t12_chk_lenvar_scope(x, tpset, texpr)
    }
}

/// Extracts the base vector family head from a length-indexed descriptor prefix, or nil.
// local
fn xae_t21_pfx_kind(pt: String) -> Option<String> {
    if al_truthy(&(xae_str_pfx_p(pt, "vecn:"))) {
        "vec"
    } else if al_truthy(&(xae_str_pfx_p(pt, "f64vn:"))) {
        "f64-vec"
    } else if al_truthy(&(xae_str_pfx_p(pt, "i64vn:"))) {
        "i64-vec"
    } else if al_truthy(&(xae_str_pfx_p(pt, "f32vn:"))) {
        "f32-vec"
    } else if al_truthy(&(xae_str_pfx_p(pt, "i32vn:"))) {
        "i32-vec"
    } else if al_truthy(&(xae_str_pfx_p(pt, "u8vn:"))) {
        "u8-vec"
    } else {
        None
    }
}

/// Extracts the suffix after the first colon in a length-indexed vector descriptor.
// local
fn xae_t21_pt_suffix(pt: String) -> String {
    let ci = string_find(pt, ":", 0);
    if (ci >= 0) {
        (&pt[al_wrap((ci + 1))..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        ""
    }
}

/// Recognizes a non-optional compound-length vector descriptor (`vecn:#L:...`, `f64vn:#L:...`, etc.).
pub fn xae_t21_vlin_pt_p(pt: Val) -> bool {
    if stringp(pt) {
        if (!xae_t21_pfx_kind(pt).is_none()) {
            {
                let suf = xae_t21_pt_suffix(pt);
                (if (suf.len() >= 3) { string_eq_at(suf, 0, "#L:") } else { None })
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Returns the vector family head of a plain or optional compound-length descriptor, or nil.
pub fn xae_t21_vlin_pt_kind(pt: Val) -> Option<String> {
    if (!stringp(pt)) {
        None
    } else {
        let inner = if al_truthy(&(xae_str_pfx_p(pt, "opt:"))) {
            (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            pt
        };
        if al_truthy(&(xae_t21_vlin_pt_p(inner))) {
            xae_t21_pfx_kind(inner)
        } else {
            None
        }
    }
}

/// Recovers the canonical compound length slot from a plain or optional descriptor, or nil.
pub fn xae_t21_vlin_pt_lin(pt: Val) -> Val {
    if (!stringp(pt)) {
        None
    } else {
        let inner = if al_truthy(&(xae_str_pfx_p(pt, "opt:"))) {
            (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            pt
        };
        if al_truthy(&(xae_t21_vlin_pt_p(inner))) {
            xae_t21_desc_parse(xae_t21_pt_suffix(inner))
        } else {
            None
        }
    }
}

/// Checks the runtime vector family kind for a compound-length descriptor.
pub fn xae_t21_vlin_kind_ok_p(pt: String, v: Val) -> bool {
    let k = xae_t21_pfx_kind(pt);
    if (k == "vec") {
        xae_plain_vec_p(v)
    } else if (k == "f64-vec") {
        f64_vecp(v)
    } else if (k == "i64-vec") {
        i64_vecp(v)
    } else if (k == "f32-vec") {
        f32_vecp(v)
    } else if (k == "i32-vec") {
        i32_vecp(v)
    } else if (k == "u8-vec") {
        u8_vecp(v)
    } else {
        None
    }
}

/// Formats a compound-length descriptor into readable user-facing type text for diagnostics.
pub fn xae_t21_vlin_pt_name(pt: String) -> String {
    let k = xae_t21_pfx_kind(pt);
    let lin = xae_t21_desc_parse(xae_t21_pt_suffix(pt));
    let ls = xae_t21_fmt_user(lin);
    if k.is_none() {
        pt
    } else if (k == "vec") {
        concat("(vec _ ", ls, ")")
    } else {
        concat("(", k, " ", ls, ")")
    }
}

/// Rejects any compound length expression nested inside a record field type with exact C9 wording.
pub fn xae_t21_chk_rec_field_no_lin(ft: Val) -> bool {
    xae_t21_chk_rec_field_loop(vec![ft])
}

/// Iterative worklist enforcing atomic-only vector lengths inside record fields.
// local
fn xae_t21_chk_rec_field_loop(stk: Val) -> bool {
    if stk.is_none() {
        true
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if ((!pairp(x)) || al_truthy(&(xae_t12_quote_type_p(x)))) {
            xae_t21_chk_rec_field_loop(rem)
        } else if (symbolp(head(x)) && (!head(x).is_none()) && al_truthy(&(xae_case_proper_p(x)))) {
            let hs = xae_unbang_type_str(head(x));
            let args = tail(x);
            let n = xae_proper_list_len_loop(args, 0);
            if ((hs == "vec") && (n == 2) && pairp(head(tail(args)))) {
                xae_raise(concat("Type error: record field length ", xae_format_sexp(head(tail(args))), " must be a length variable or a literal"))
            } else if (al_truthy(&(xae_typed_vec_head_p(hs))) && (n == 1) && pairp(head(args))) {
                xae_raise(concat("Type error: record field length ", xae_format_sexp(head(args)), " must be a length variable or a literal"))
            } else {
                xae_t21_chk_rec_field_loop(append(args, rem))
            }
        } else {
            xae_t21_chk_rec_field_loop(cons(head(x), cons(tail(x), rem)))
        }
    }
}

/// Converts an atomic `xlen:<hd>:<var>` descriptor back into a printable type sexp for `"rec:..."` encoding.
pub fn xae_t21_lenvar_to_sexp(pt: String) -> Val {
    let hd = xae_t12_lenvar_head(pt);
    let vs = string_to_symbol(xae_t12_lenvar_var(pt));
    if (hd == "vec") {
        vec![sym("vec"), sym("any"), vs]
    } else {
        vec![string_to_symbol(hd), vs]
    }
}

/// Non-raising walk pushing every plausible length variable in compound `l` onto the role-check worklist.
pub fn xae_t21_roles_push_len(l: Val, rem: Val) -> Val {
    xae_t21_roles_len_loop(vec![l], rem)
}

/// Iterative leaf collector for compound length role checks in `xa_eval_t12s.aln`.
// local
fn xae_t21_roles_len_loop(stk: Val, rem: Val) -> Val {
    if stk.is_none() {
        rem
    } else {
        let x = head(stk);
        let r = tail(stk);
        if (pairp(x) && al_truthy(&(xae_case_proper_p(x)))) {
            xae_t21_roles_len_loop(append(tail(x), r), rem)
        } else if al_truthy(&(xae_t12_len_sym_p(x))) {
            xae_t21_roles_len_loop(r, cons(cons(x, true), rem))
        } else {
            xae_t21_roles_len_loop(r, rem)
        }
    }
}

/// Recognizes expressions that could denote a Wave-T21 length expression for `xae-t12s-packed-sty` `<k>-make`.
pub fn xae_t21_maybe_len_expr_p(x: Val) -> bool {
    if (symbolp(x) && (!x.is_none())) {
        true
    } else if (pairp(x) && symbolp(head(x)) && (!head(x).is_none())) {
        let h = string_downcase(head(x).to_string());
        (
            (h == "+") ||
            (
                (h == "-") ||
                (
                    (h == "*") ||
                    (
                        (h == "len") ||
                        (
                            (h == "vec-len") ||
                            (
                                (h == "f64-vec-len") ||
                                (
                                    (h == "i64-vec-len") ||
                                    ((h == "f32-vec-len") || ((h == "i32-vec-len") || (h == "u8-vec-len")))
                                )
                            )
                        )
                    )
                )
            )
        )
    } else {
        None
    }
}

/// True when every coefficient and the constant of a canonical linear slot are non-negative.
// local
fn xae_t21_terms_nonneg_p(ts: Val) -> bool {
    if ts.is_none() {
        true
    } else if (tail(head(ts)) > 0) {
        xae_t21_terms_nonneg_p(tail(ts))
    } else {
        None
    }
}

/// Tests syntactic non-negativity (`c0 >= 0` and every `ci > 0`) of a canonical compound length slot.
pub fn xae_t21_nonneg_syn_p(lin: Val) -> bool {
    let w = xae_t21_parts(lin);
    if (!w.is_none()) {
        (if (head(w) >= 0) { xae_t21_terms_nonneg_p(head(tail(w))) } else { None })
    } else {
        None
    }
}

/// True when any parameter descriptor or the return descriptor carries a compound linear length.
pub fn xae_t21_sig_has_lin_p(pts: Val, rt: Val) -> bool {
    (if (!xae_t21_vlin_pt_lin(rt).is_none()) { true } else { xae_t21_pts_has_lin_p(pts) })
}

/// Checks whether any descriptor in parameter list `pts` carries a compound linear length.
// local
fn xae_t21_pts_has_lin_p(pts: Val) -> bool {
    if pairp(pts) {
        if (!xae_t21_vlin_pt_lin(head(pts)).is_none()) {
            true
        } else {
            xae_t21_pts_has_lin_p(tail(pts))
        }
    } else {
        None
    }
}

/// Extracts direct required atomic length-variable field occurrences from a non-nullable `"rec:..."` descriptor.
// local
fn xae_t21_rec_field_occs(idx: i64, fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        let f = head(fields);
        let ksym = string_to_symbol(al_at(f, 0));
        let optp = al_at(f, 1);
        let ft = al_at(f, 2);
        let vn = (if al_truthy(&(optp)) { None } else { (if (pairp(ft) && symbolp(head(ft)) && (!head(ft).is_none()) && al_truthy(&(xae_case_proper_p(ft)))) { {
            let hs = string_downcase(head(ft).to_string());
            let as_ = tail(ft);
            let n = xae_proper_list_len_loop(as_, 0);
            if ((hs == "vec") && (n == 2) && al_truthy(&(xae_t12_len_sym_p(head(tail(as_)))))) {
                string_downcase(head(tail(as_)).to_string())
            } else if (al_truthy(&(xae_typed_vec_head_p(hs))) &&
                (n == 1) &&
                al_truthy(&(xae_t12_len_sym_p(head(as_))))) {
                string_downcase(head(as_).to_string())
            } else {
                None
            }
        } } else { None }) });
        xae_t21_rec_field_occs(idx, tail(fields), (if vn.is_none() { acc } else { cons(vec![idx, ksym, vn, None], acc) }))
    }
}

/// Extracts length occurrences `#(param-idx field-ksym slot optp)` for one normalized parameter descriptor.
// local
fn xae_t21_pt_occs(idx: i64, pt: Val) -> Val {
    if (!stringp(pt)) {
        None
    } else {
        let optp = xae_str_pfx_p(pt, "opt:");
        let inn = if al_truthy(&(optp)) {
            (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            pt
        };
        let lin = xae_t21_vlin_pt_lin(pt);
        if (!lin.is_none()) {
            vec![vec![idx, None, lin, optp]]
        } else if al_truthy(&(xae_t12_lenvar_pt_p(inn))) {
            vec![vec![idx, None, xae_t12_lenvar_var(inn), optp]]
        } else if ((!al_truthy(&(optp))) && al_truthy(&(xae_str_pfx_p(pt, "rec:")))) {
            let parsed = parse_lisp((&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            if (pairp(parsed) && al_truthy(&(xae_t15_record_form_p(head(parsed))))) {
                xae_t21_rec_field_occs(idx, al_at(xae_t15_parse_record(head(parsed)), 1), None)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Collects all parameter length occurrences in source order across `pts`.
// local
fn xae_t21_collect_occs(pts: Val, idx: i64, acc: Val) -> Val {
    if pts.is_none() {
        acc
    } else {
        xae_t21_collect_occs(tail(pts), al_wrap((idx + 1)), append(acc, xae_t21_pt_occs(idx, head(pts))))
    }
}

/// True when variable name `v` appears in any occurrence in `occs` (atomic or compound).
// local
fn xae_t21_mentioned_p(v: String, occs: Val) -> bool {
    if occs.is_none() {
        None
    } else {
        let slot = al_at(head(occs), 2);
        if (stringp(slot) && (v == slot)) {
            true
        } else {
            al_or(
                if al_truthy(&(xae_t21_vlin_p(slot))) {
                    (!((assoc(v, nth(2, slot))).is_none()))
                } else {
                    None
                },
                || xae_t21_mentioned_p(v, tail(occs))
            )
        }
    }
}

/// Pass 1 of anchor discovery: records the leftmost non-nullable atomic anchor for each variable.
// local
fn xae_t21_anchor_atoms(occs: Val, amap: Val) -> Val {
    if occs.is_none() {
        amap
    } else {
        let o = head(occs);
        let slot = al_at(o, 2);
        let optp = al_at(o, 3);
        xae_t21_anchor_atoms(tail(occs), if (stringp(slot) && (!al_truthy(&(optp))) && (!amap.contains_key(slot))) {
            map_put(amap, slot, vec![sym("atom"), al_at(o, 0), al_at(o, 1)])
        } else {
            amap
        })
    }
}

/// Pass 2 of anchor discovery: installs self-anchors `c0 + k*v` (k >= 1, sole occurrence, non-nullable).
// local
fn xae_t21_anchor_selves(occs: Val, before: Val, amap: Val) -> Val {
    if occs.is_none() {
        amap
    } else {
        let o = head(occs);
        let slot = al_at(o, 2);
        let optp = al_at(o, 3);
        let ts = (if al_truthy(&(xae_t21_vlin_p(slot))) { nth(2, slot) } else { None });
        let others = append(before, tail(occs));
        let amap1 = if ((!al_truthy(&(optp))) &&
                pairp(ts) &&
                tail(ts).is_none() &&
                (tail(head(ts)) > 0) &&
                (!amap.contains_key(head(head(ts)))) &&
                (!(al_truthy(&(xae_t21_mentioned_p(head(head(ts)), others)))))) {
            map_put(amap, head(head(ts)), vec![sym("self"), al_at(o, 0), head(tail(slot)), tail(head(ts))])
        } else {
            amap
        };
        xae_t21_anchor_selves(tail(occs), cons(o, before), amap1)
    }
}

/// Builds the anchor map `var -> #(atom idx ksym) | #(self idx c0 k)` for a signature's occurrences.
// local
fn xae_t21_anchor_map(occs: Val) -> Val {
    xae_t21_anchor_selves(occs, None, xae_t21_anchor_atoms(occs, HashMap::new()))
}

/// Verifies every variable in compound slot `lin` has an anchor in `amap`, raising exact C3 otherwise.
// local
fn xae_t21_chk_terms_anchored(ts: Val, lin: Val, amap: Val) -> bool {
    if ts.is_none() {
        true
    } else {
        let v = head(head(ts));
        if amap.contains_key(v) {
            xae_t21_chk_terms_anchored(tail(ts), lin, amap)
        } else {
            xae_raise(concat("Type error: length parameter ", v, " in ", xae_t21_fmt_user(lin), " has no guaranteed-present anchor; give some non-nullable parameter the length ", v))
        }
    }
}

/// Verifies anchoring for every compound parameter occurrence in `occs`.
// local
fn xae_t21_chk_occs_anchored(occs: Val, amap: Val) -> bool {
    if occs.is_none() {
        true
    } else {
        let slot = al_at(head(occs), 2);
        if al_truthy(&(xae_t21_vlin_p(slot))) {
            xae_t21_chk_terms_anchored(nth(2, slot), slot, amap);
        } else {
            true;
        }
        xae_t21_chk_occs_anchored(tail(occs), amap)
    }
}

/// Validates at definition time that every compound length variable in `pts` or `rt` has a guaranteed anchor (C3).
pub fn xae_t21_chk_sig_anchors(pts: Val, rt: Val) -> bool {
    if (!(al_truthy(&(xae_t21_sig_has_lin_p(pts, rt))))) {
        true
    } else {
        let occs = xae_t21_collect_occs(pts, 0, None);
        let amap = xae_t21_anchor_map(occs);
        let rlin = xae_t21_vlin_pt_lin(rt);
        xae_t21_chk_occs_anchored(occs, amap);
        if (!rlin.is_none()) {
            xae_t21_chk_terms_anchored(nth(2, rlin), rlin, amap)
        } else {
            true
        }
    }
}

/// Evaluates Phase 2 anchors (`atom` reads and `self` prerequisite checks) into exact integer bindings.
// local
fn xae_t21_eval_anchors_loop(ks: Val, amap: Val, vals: Val, vmap: Val) -> Val {
    if ks.is_none() {
        vmap
    } else {
        let v = head(ks);
        let ent = amap.get(v);
        let tag = al_at(ent, 0);
        let idx = al_at(ent, 1);
        if al_eq(tag, sym("atom")) {
            let ksym = al_at(ent, 2);
            let raw = nth(idx, vals);
            let tgt = (if ksym.is_none() { raw } else { raw.get(ksym) });
            let l = xae_t12_val_len(tgt);
            if (l < 0) {
                xae_raise("Runtime type error")
            } else {
                xae_t21_eval_anchors_loop(tail(ks), amap, vals, map_put(vmap, v, l))
            }
        } else {
            let c0 = al_at(ent, 2);
            let k = al_at(ent, 3);
            let l = xae_t12_val_len(nth(idx, vals));
            if ((l < 0) || (l < c0) || ((k > 1) && (!(al_mod((l - c0), k) == 0)))) {
                xae_raise("Runtime type error")
            } else {
                xae_t21_eval_anchors_loop(tail(ks), amap, vals, map_put(vmap, v, al_div((l - c0), k)))
            }
        }
    }
}

/// Evaluates a canonical compound length `lin` against exact integer anchor bindings `vmap` without wrapping.
// local
fn xae_t21_eval_lin_terms(ts: Val, vmap: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        let it = head(ts);
        let av = vmap.get(head(it));
        xae_t21_eval_lin_terms(tail(ts), vmap, (acc + (tail(it) * av)))
    }
}

/// Evaluates `c0 + sum(ci * vmap[vi])` using arbitrary-precision integer arithmetic.
// local
fn xae_t21_eval_lin(lin: Val, vmap: Val) -> Val {
    xae_t21_eval_lin_terms(nth(2, lin), vmap, head(tail(lin)))
}

/// True when compound occurrence `(idx, lin)` is the self-anchor of its sole variable in `amap`.
// local
fn xae_t21_is_self_occ_p(idx: i64, lin: Val, amap: Val) -> bool {
    let ts = nth(2, lin);
    if (pairp(ts) && tail(ts).is_none()) {
        let ent = amap.get(head(head(ts)));
        ((!ent.is_none()) && (al_eq(al_at(ent, 0), sym("self")) && (al_at(ent, 1) == idx)))
    } else {
        None
    }
}

/// Phase 3a: verifies every atomic length occurrence agrees with its anchor or earlier nullable peer.
// local
fn xae_t21_chk_atomic_occs(occs: Val, vals: Val, vmap: Val, seen: Val) -> Val {
    if occs.is_none() {
        true
    } else {
        let o = head(occs);
        let slot = al_at(o, 2);
        if (!stringp(slot)) {
            xae_t21_chk_atomic_occs(tail(occs), vals, vmap, seen)
        } else {
            let idx = al_at(o, 0);
            let ksym = al_at(o, 1);
            let optp = al_at(o, 3);
            let raw = nth(idx, vals);
            if (al_truthy(&(optp)) && raw.is_none()) {
                xae_t21_chk_atomic_occs(tail(occs), vals, vmap, seen)
            } else {
                let tgt = (if ksym.is_none() { raw } else { raw.get(ksym) });
                let l = xae_t12_val_len(tgt);
                if vmap.contains_key(slot) {
                    if (l == vmap.get(slot)) {
                        xae_t21_chk_atomic_occs(tail(occs), vals, vmap, seen)
                    } else {
                        xae_raise("Runtime type error")
                    }
                } else if seen.contains_key(slot) {
                    if (l == seen.get(slot)) {
                        xae_t21_chk_atomic_occs(tail(occs), vals, vmap, seen)
                    } else {
                        xae_raise("Runtime type error")
                    }
                } else {
                    xae_t21_chk_atomic_occs(tail(occs), vals, vmap, map_put(seen, slot, l))
                }
            }
        }
    }
}

/// Phase 3b: verifies non-negativity for every compound parameter (even when nullable nil) and equality when present.
// local
fn xae_t21_chk_lin_occs(occs: Val, vals: Val, amap: Val, vmap: Val) -> Val {
    if occs.is_none() {
        true
    } else {
        let o = head(occs);
        let slot = al_at(o, 2);
        if ((!al_truthy(&(xae_t21_vlin_p(slot)))) ||
            al_truthy(&(xae_t21_is_self_occ_p(al_at(o, 0), slot, amap)))) {
            xae_t21_chk_lin_occs(tail(occs), vals, amap, vmap)
        } else {
            let raw = nth(al_at(o, 0), vals);
            let optp = al_at(o, 3);
            let exp = xae_t21_eval_lin(slot, vmap);
            if ((!al_truthy(&(xae_t21_nonneg_syn_p(slot)))) && (exp < 0)) {
                xae_raise("Runtime type error")
            } else if (al_truthy(&(optp)) && raw.is_none()) {
                xae_t21_chk_lin_occs(tail(occs), vals, amap, vmap)
            } else if (!(xae_t12_val_len(raw) == exp)) {
                xae_raise("Runtime type error")
            } else {
                xae_t21_chk_lin_occs(tail(occs), vals, amap, vmap)
            }
        }
    }
}

/// Runs Phase 2 and Phase 3 entry length guards (after Phase 1 kinds/presence), including return nonneg before body.
pub fn xae_t21_check_entry_guards(pts: Val, rt: Val, vals: Val, cname: String) -> Val {
    if (!(al_truthy(&(xae_t21_sig_has_lin_p(pts, rt))))) {
        xae_t12_check_lenvars(pts, vals, cname)
    } else {
        let occs = xae_t21_collect_occs(pts, 0, None);
        let amap = xae_t21_anchor_map(occs);
        let vmap = xae_t21_eval_anchors_loop(map_keys(amap), amap, vals, HashMap::new());
        let rlin = xae_t21_vlin_pt_lin(rt);
        xae_t21_chk_atomic_occs(occs, vals, vmap, HashMap::new());
        xae_t21_chk_lin_occs(occs, vals, amap, vmap);
        if ((!rlin.is_none()) &&
            (!al_truthy(&(xae_t21_nonneg_syn_p(rlin)))) &&
            (xae_t21_eval_lin(rlin, vmap) < 0)) {
            xae_raise("Runtime type error")
        } else {
            true
        }
    }
}

/// Recognizes a resolved Wave-T21 runtime return-length guard descriptor `#(xae-vlin-ret kind expected optp)`.
pub fn xae_t21_ret_pt_p(pt: Val) -> bool {
    (vecp(pt) && ((pt.len() == 4) && al_eq(al_at(pt, 0), sym("xae-vlin-ret"))))
}

/// Checks a returned value against a resolved `#(xae-vlin-ret kind expected optp)` exact-length descriptor.
pub fn xae_t21_ret_ok_p(pt: Vec<Val>, v: Val) -> bool {
    let kind = al_at(pt, 1);
    let exp = al_at(pt, 2);
    let optp = al_at(pt, 3);
    if (al_truthy(&(optp)) && v.is_none()) {
        true
    } else {
        let k_ok = (if (kind == "vec") { xae_plain_vec_p(v) } else { (if (kind == "f64-vec") { f64_vecp(v) } else { (if (kind == "i64-vec") { i64_vecp(v) } else { (if (kind == "f32-vec") { f32_vecp(v) } else { (if (kind == "i32-vec") { i32_vecp(v) } else { (if (kind == "u8-vec") { u8_vecp(v) } else { None }) }) }) }) }) });
        (if al_truthy(&(k_ok)) { (xae_t12_val_len(v) == exp) } else { None })
    }
}

/// Resolves a compound or self/record-anchored atomic return length against entry arguments before body runs.
pub fn xae_t21_rt_lenvar(rt: Val, pts: Val, vals: Val) -> Val {
    if (!(al_truthy(&(xae_t21_sig_has_lin_p(pts, rt))))) {
        xae_t12_rt_lenvar(rt, pts, vals)
    } else {
        let occs = xae_t21_collect_occs(pts, 0, None);
        let amap = xae_t21_anchor_map(occs);
        let vmap = xae_t21_eval_anchors_loop(map_keys(amap), amap, vals, HashMap::new());
        let rlin = xae_t21_vlin_pt_lin(rt);
        if (!rlin.is_none()) {
            vec![
                sym("xae-vlin-ret"),
                xae_t21_vlin_pt_kind(rt),
                xae_t21_eval_lin(rlin, vmap),
                xae_str_pfx_p(rt, "opt:")
            ]
        } else if (stringp(rt) &&
            al_truthy(&({
                let inn = if al_truthy(&(xae_str_pfx_p(rt, "opt:"))) {
                    (&rt[4..rt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                } else {
                    rt
                };
                xae_t12_lenvar_pt_p(inn)
            }))) {
            let optp = xae_str_pfx_p(rt, "opt:");
            let inn = if al_truthy(&(optp)) {
                (&rt[4..rt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                rt
            };
            let hd = xae_t12_lenvar_head(inn);
            let v = xae_t12_lenvar_var(inn);
            if vmap.contains_key(v) {
                vec![sym("xae-vlin-ret"), hd, vmap.get(v), optp]
            } else {
                xae_t12_rt_lenvar(rt, pts, vals)
            }
        } else {
            rt
        }
    }
}

