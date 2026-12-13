// [Alien pure view (rust) | 88 fns, 0 structs | 5 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits
fn al_f64_floor(x: f64) -> f64 { f64::floor(x) }
fn al_f64_ceil(x: f64) -> f64 { f64::ceil(x) }
fn al_f64_trunc(x: f64) -> f64 { f64::trunc(x) }

/// Binds the arena stack, dead/arena generation sets and memory captured from `st` for the
/// `xaire-call-rt*` runtime-routine groups (expects `st` in scope).
// macro
pub fn xaire_with_rt_ctx(body: Val) -> Val {
    vec![sym("let"), vec![vec![sym("astk"), vec![sym("xaire-st-astk"), sym("st")]], vec![sym("dgen"), vec![sym("xaire-st-dgen"), sym("st")]], vec![sym("agen"), vec![sym("xaire-st-agen"), sym("st")]], vec![sym("mem"), vec![sym("xaire-st-mem"), sym("st")]]], unquote_splicing(body)]
}

/// Box the result of a pure float builtin using AIR's independent integer reference implementations.
// local
// !caps: !try
fn xaire_call_rt_fpx(rname: String, vals: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_rt_ctx({
        match rname {
            "rt_b_f16_bits_to_f32" => {
                xaire_req_arity(
                    1,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (h(xaire_deref_mem(head(vals), dgen, mem)))(),
                        (if (!al_truthy(&(integerp(h)))) { xaire_trap("type", "f16-bits->f32 expects an integer") } else { (if ((h < -9223372036854775808) || (h > 9223372036854775807)) { xaire_trap("overflow", "f16-bits->f32 expects an integer in i64 range") } else { (true, vec![xaire_wrap_arena(xaire_bits32_to_f64(xaire_f16_widen_bits(xaire_uwrap(h, 16))), astk)]) }) })
                    )
                )
            }
            "rt_b_f32_to_f16_bits" => {
                xaire_req_arity(
                    1,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (a(xaire_rt_unbox_f64(head(vals), dgen, mem)))(),
                        (true, vec![xaire_f16_narrow_bits(xaire_f64_to_bits32(a))])
                    )
                )
            }
            _ => {
                xaire_req_arity(
                    3,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (a(xaire_rt_unbox_f64(head(vals), dgen, mem)))(
                            b(xaire_rt_unbox_f64(nth(1, vals), dgen, mem)),
                            c(xaire_rt_unbox_f64(nth(2, vals), dgen, mem))
                        ),
                        {
                            let f = if (rname == "rt_b_f32_fma") {
                                xaire_f32_fma(xaire_round_f32(a), xaire_round_f32(b), xaire_round_f32(c))
                            } else {
                                xaire_f64_fma(a, b, c)
                            };
                            (true, vec![xaire_wrap_arena(f, astk)])
                        }
                    )
                )
            }
        }
    })
}

/// Runtime routine fallback for call.rt / tailcall.rt: list accessors, text, futures, f64 boxing and
/// f64 arithmetic here, then the `xaire-call-rt-num-str` -> `-conv` -> `-map` groups for other names.
// !caps: !try
pub fn xaire_call_rt(rname: String, vals: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_rt_ctx({
        match rname {
            "rt_b_car" | "rt_b_cdr" | "rt_b_caar" | "rt_b_cadr" | "rt_b_cdar" | "rt_b_cddr" => {
                xaire_rt_accessor(rname, vals, dgen, mem)
            }
            "rt_b_len" | "rt_b_at" | "rt_b_elt" => {
                xaire_rt_sequence(rname, vals, dgen, mem, st)
            }
            "rt_b_member" | "rt_b_assoc" => {
                xaire_req_arity(
                    2,
                    rname,
                    vals,
                    xaire_rt_list_search(head(vals), nth(1, vals), (rname == "rt_b_assoc"), dgen, mem)
                )
            }
            "rt_b_append" => {
                xaire_rt_append_loop(head(vals), tail(vals), None, dgen, mem, astk)
            }
            "rt_b_map_keys" | "rt_b_map_del" | "rt_b_map_from_pairs" | "rt_b_map_merge" => {
                xaire_rt_map_op(rname, vals, dgen, agen, mem, astk)
            }
            "rt_b_str" | "rt_b_number_to_string" | "rt_b_symbol_to_string" | "rt_b_format_sexp" | "rt_b_format_program" | "rt_b_parse_lisp" | "rt_b_sha256" | "rt_b_hmac_sha256" => {
                xaire_rt_text_op(rname, vals, dgen, agen, mem, astk)
            }
            "rt_b_future" => {
                xaire_req_arity(
                    1,
                    "rt_b_future",
                    vals,
                    xaire_ok_star_(
                        (dc(xaire_deref(nth(0, vals), dgen)))(),
                        if al_truthy(&(xaire_tag_head_p(dc, sym("xaire-clo")))) {
                            (true, vec![xaire_wrap_arena(xaire_mk_fut(nth(0, vals)), astk)])
                        } else {
                            xaire_trap("type", "rt_b_future expects closure")
                        }
                    )
                )
            }
            "rt_b_futurep" | "rt_b_strbufp" => {
                xaire_req_arity(
                    1,
                    rname,
                    vals,
                    {
                        let kind = (if (rname == "rt_b_strbufp") { "strbuf" } else { "future" });
                        xaire_ok_star_(
                            (res(xaire_val_is_kind_p(head(vals), kind, dgen, mem)))(),
                            (true, vec![(if al_truthy(&(res)) { true } else { None })])
                        )
                    }
                )
            }
            "rt_cons_slow" | "rt_b_cons" => {
                xaire_req_arity(
                    2,
                    rname,
                    vals,
                    (true, vec![xaire_wrap_arena(cons(nth(0, vals), nth(1, vals)), astk)])
                )
            }
            "rt_f64_box" => {
                xaire_req_arity(
                    1,
                    "rt_f64_box",
                    vals,
                    {
                        let fv = xaire_unwrap_f64(nth(0, vals));
                        if f64p(fv) {
                            (true, vec![xaire_wrap_arena(fv, astk)])
                        } else {
                            xaire_trap("type", "rt_f64_box expects f64")
                        }
                    }
                )
            }
            "rt_f64_unbox" => {
                xaire_req_arity(
                    1,
                    "rt_f64_unbox",
                    vals,
                    xaire_ok_star_((fv(xaire_rt_unbox_f64(nth(0, vals), dgen, mem)))(), (true, vec![xaire_mk_f64(fv)]))
                )
            }
            "rt_b_f64_vec_sum_u" | "rt_b_f64_vec_dot_u" => {
                let bname = (if (rname == "rt_b_f64_vec_sum_u") { "rt_b_f64_vec_sum" } else { "rt_b_f64_vec_dot" });
                xaire_ok_star_(
                    (rs(xaire_call_packed_rt(bname, xaire_packed_rt_spec(bname), vals, st)))(),
                    xaire_ok_star_((fv(xaire_rt_unbox_f64(head(rs), dgen, mem)))(), (true, vec![xaire_mk_f64(fv)]))
                )
            }
            "rt_b_f64_vec_axpy_u" | "rt_fbip_f64_vec_axpy_u" | "rt_b_f64_vec_scale_u" => {
                let scale_p = (rname == "rt_b_f64_vec_scale_u");
                let bname = (if al_truthy(&(scale_p)) { "rt_b_f64_vec_scale" } else { "rt_b_f64_vec_axpy" });
                let fv = if (xaire_list_len(vals) == (if al_truthy(&(scale_p)) { 2 } else { 3 })) {
                    xaire_unwrap_f64(nth((if al_truthy(&(scale_p)) { 1 } else { 0 }), vals))
                } else {
                    None
                };
                if (!f64p(fv)) {
                    xaire_trap("type", concat(rname, " expects its operands and an f64 scalar"))
                } else {
                    let bv = xaire_wrap_arena(fv, astk);
                    xaire_call_packed_rt(
                        bname,
                        xaire_packed_rt_spec(bname),
                        (if al_truthy(&(scale_p)) { vec![head(vals), bv] } else { cons(bv, tail(vals)) }),
                        st
                    )
                }
            }
            "rt_val_to_i64" | "rt_val_to_raw_i64" => {
                xaire_req_arity(
                    1,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        (if (!numberp(dv)) { xaire_trap("type", concat(rname, " expects integer")) } else { (if ((dv < -9223372036854775808) || (dv > 9223372036854775807)) { xaire_trap(
                            "overflow",
                            if (rname == "rt_val_to_raw_i64") {
                                "i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)"
                            } else {
                                "rt_val_to_i64 integer out of i64 range"
                            }
                        ) } else { (true, vec![xaire_mk_i64(dv)]) }) })
                    )
                )
            }
            "rt_i64_to_val" | "rt_w1d_i64_to_val" => {
                xaire_req_arity(
                    1,
                    rname,
                    vals,
                    {
                        let iv = xaire_unwrap_int(nth(0, vals));
                        if numberp(iv) {
                            (true, vec![(if al_truthy(&(xaire_fixnum_p(iv))) { iv } else { xaire_wrap_arena(iv, astk) })])
                        } else {
                            xaire_trap("type", concat(rname, " expects i64"))
                        }
                    }
                )
            }
            "rt_u64_to_val" | "rt_w1d_u64_to_val" => {
                xaire_req_arity(
                    1,
                    rname,
                    vals,
                    {
                        let iv = xaire_unwrap_int(nth(0, vals));
                        if numberp(iv) {
                            let u = xaire_uwrap(iv, 64);
                            (true, vec![(if al_truthy(&(xaire_fixnum_p(u))) { u } else { xaire_wrap_arena(u, astk) })])
                        } else {
                            xaire_trap("type", concat(rname, " expects i64"))
                        }
                    }
                )
            }
            "rt_w1d_val_to_low_u64" => {
                xaire_req_arity(
                    1,
                    "rt_w1d_val_to_low_u64",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        if (numberp(dv) && (!f64p(dv))) {
                            (true, vec![xaire_mk_i64(xaire_i64_wrap(dv))])
                        } else {
                            xaire_trap("type", "Expected integer")
                        }
                    )
                )
            }
            "rt_w1d_in_nursery" | "rt_w1d_strbuf_writable" | "rt_w1d_vec_writable" => {
                xaire_req_arity(1, rname, vals, (true, vec![xaire_mk_i64(0)]))
            }
            "rt_b_f64_add" | "rt_b_f64_sub" | "rt_b_f64_mul" | "rt_b_f64_div" => {
                xaire_req_arity(
                    2,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (fa(xaire_rt_unbox_f64(nth(0, vals), dgen, mem)))(fb(xaire_rt_unbox_f64(nth(1, vals), dgen, mem))),
                        {
                            let r = {
                                match rname {
                                    "rt_b_f64_add" => {
                                        (fa + fb)
                                    }
                                    "rt_b_f64_sub" => {
                                        (fa - fb)
                                    }
                                    "rt_b_f64_mul" => {
                                        (fa * fb)
                                    }
                                    _ => {
                                        (fa / fb)
                                    }
                                }
                            };
                            (true, vec![xaire_wrap_arena(r, astk)])
                        }
                    )
                )
            }
            "rt_b_f64_fma" | "rt_b_f32_fma" | "rt_b_f16_bits_to_f32" | "rt_b_f32_to_f16_bits" => {
                xaire_call_rt_fpx(rname, vals, st)
            }
            "rt_b_f64_sqrt" | "rt_b_f64_floor" | "rt_b_f64_ceil" | "rt_b_f64_trunc" => {
                xaire_req_arity(
                    1,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (fa(xaire_rt_unbox_f64(nth(0, vals), dgen, mem)))(),
                        {
                            let r = {
                                match rname {
                                    "rt_b_f64_sqrt" => {
                                        f64sqrt(fa)
                                    }
                                    "rt_b_f64_floor" => {
                                        al_f64_floor(fa)
                                    }
                                    "rt_b_f64_ceil" => {
                                        al_f64_ceil(fa)
                                    }
                                    _ => {
                                        al_f64_trunc(fa)
                                    }
                                }
                            };
                            (true, vec![xaire_wrap_arena(r, astk)])
                        }
                    )
                )
            }
            "rt_b_f64_lt" | "rt_b_f64_gt" | "rt_b_f64_eq" => {
                xaire_req_arity(
                    2,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (fa(xaire_rt_unbox_f64(nth(0, vals), dgen, mem)))(fb(xaire_rt_unbox_f64(nth(1, vals), dgen, mem))),
                        {
                            let res = {
                                match rname {
                                    "rt_b_f64_lt" => {
                                        (fa < fb)
                                    }
                                    "rt_b_f64_gt" => {
                                        (fa > fb)
                                    }
                                    _ => {
                                        (fa == fb)
                                    }
                                }
                            };
                            (true, vec![(if al_truthy(&(res)) { true } else { None })])
                        }
                    )
                )
            }
            _ => {
                xaire_call_rt_num_str(rname, vals, st)
            }
        }
    })
}

/// Runtime routines for generic arithmetic/comparison, equality, vectors and string access,
/// falling through to `xaire-call-rt-conv` for unmatched names.
// local
// !caps: !try
fn xaire_call_rt_num_str(rname: String, vals: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_rt_ctx({
        match rname {
            "rt_add2" | "rt_sub2" | "rt_mul2" | "rt_div2" | "rt_mod2" | "rt_b_add" | "rt_b_sub" | "rt_b_mul" => {
                xaire_rt_num_binop(rname, vals, dgen, astk, mem)
            }
            "rt_add2_fold" | "rt_sub2_fold" | "rt_mul2_fold" => {
                xaire_rt_num_binop(xaire_rt_fold_base(rname), vals, dgen, astk, mem)
            }
            "rt_b_lt" | "rt_b_le" | "rt_b_gt" | "rt_b_ge" | "rt_b_num_eq" => {
                xaire_rt_num_cmp(rname, vals, dgen, mem)
            }
            "rt_b_equal" => {
                xaire_req_arity(
                    2,
                    "rt_b_equal",
                    vals,
                    xaire_ok_star_(
                        (eqr(xaire_deep_equal_wl(vec![cons(nth(0, vals), nth(1, vals))], dgen, mem)))(),
                        (true, vec![(if al_truthy(&(eqr)) { true } else { None })])
                    )
                )
            }
            "rt_b_numberp" => {
                xaire_req_arity(
                    1,
                    "rt_b_numberp",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        (true, vec![(if ((!al_truthy(&(xaire_raw_p(dv)))) && numberp(dv)) { true } else { None })])
                    )
                )
            }
            "rt_b_vec" => {
                (true, vec![xaire_wrap_arena(xaire_list_to_vec(vals), astk)])
            }
            "rt_b_vec_make" => {
                xaire_req_arity(
                    2,
                    "rt_b_vec_make",
                    vals,
                    xaire_ok_star_(
                        (dn(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        xaire_packed_apply("rt_b_vec_make", vec_make, vec![dn, nth(1, vals)], astk, mem)
                    )
                )
            }
            "rt_b_list_to_vec" => {
                xaire_req_arity(
                    1,
                    "rt_b_list_to_vec",
                    vals,
                    xaire_ok_star_(
                        (elems(xaire_flatten_apply_tail(nth(0, vals), dgen, mem, None)))(),
                        if (xaire_list_len(elems) > 33554432) {
                            xaire_trap("bounds", "rt_b_list_to_vec: vector size out of range")
                        } else {
                            (true, vec![xaire_wrap_arena(xaire_list_to_vec(elems), astk)])
                        }
                    )
                )
            }
            "rt_b_vec_len" | "rt_b_length" => {
                xaire_req_arity(
                    1,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        {
                            let vlen = xaire_vec_len_val(dv, mem);
                            if (!vlen.is_none()) {
                                (true, vec![vlen])
                            } else if ((rname == "rt_b_length") && stringp(dv)) {
                                (true, vec![dv.len()])
                            } else if (rname == "rt_b_length") {
                                xaire_rt_list_length(dv, dgen, mem, 0)
                            } else {
                                xaire_trap("type", "rt_b_vec_len expects vec or struct")
                            }
                        }
                    )
                )
            }
            "rt_b_vec_ref" => {
                xaire_req_arity(
                    2,
                    "rt_b_vec_ref",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(rv(xaire_vec_ref_val(dv, nth(1, vals), "rt_b_vec_ref", mem, astk))),
                        (true, vec![rv])
                    )
                )
            }
            "rt_b_vec_set" | "rt_fbip_vec_set" => {
                xaire_req_arity(
                    3,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        (if vecp(dv) { xaire_ok_star_(
                            (idx(xaire_resolve_idx(nth(1, vals), dv.len(), rname)))(),
                            (true, vec![xaire_wrap_arena(vec_set(dv, idx, nth(2, vals)), astk)])
                        ) } else { (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) { {
                            let fs = nth(2, dv);
                            xaire_ok_star_(
                                (idx(xaire_resolve_idx(nth(1, vals), xaire_list_len(fs), rname)))(),
                                (true, vec![xaire_wrap_arena(xaire_mk_struct(nth(1, dv), xaire_list_set(fs, idx, nth(2, vals))), astk)])
                            )
                        } } else { (if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) &&
                            (nth(2, dv) == 5) &&
                            (xaire_href_hdr_kind(nth(1, dv), mem) == 104)) { {
                            let addr = nth(1, dv);
                            let vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"));
                            xaire_ok_star_(
                                (idx(xaire_resolve_idx(nth(1, vals), vlen, rname)))(),
                                {
                                    let nv = xaire_list_to_vec(xaire_href_vec_to_list(mem, addr, 0, vlen, None));
                                    (true, vec![xaire_wrap_arena(vec_set(nv, idx, nth(2, vals)), astk)])
                                }
                            )
                        } } else { xaire_trap("type", concat(rname, " expects vec or struct")) }) }) })
                    )
                )
            }
            "rt_b_vecx_append" | "rt_b_vecx_push" | "rt_b_vecx_sub" | "rt_b_vecx_take" | "rt_b_vecx_drop" | "rt_b_vecx_tail" => {
                xaire_rt_vecx(rname, vals, st)
            }
            "rt_b_string_eq_at" => {
                xaire_rt_string_eq_at(vals, dgen, mem)
            }
            "rt_b_string_join" => {
                xaire_rt_string_join(vals, dgen, mem, astk)
            }
            "rt_b_string_length" => {
                xaire_req_arity(
                    1,
                    "rt_b_string_length",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        if stringp(dv) {
                            (true, vec![dv.len()])
                        } else {
                            xaire_trap("type", "rt_b_string_length expects string")
                        }
                    )
                )
            }
            "rt_b_string_find" => {
                xaire_rt_string_find(vals, dgen)
            }
            "rt_b_char_code_at" => {
                xaire_req_arity(
                    2,
                    "rt_b_char_code_at",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        if (!stringp(dv)) {
                            xaire_trap("type", "rt_b_char_code_at expects string")
                        } else {
                            xaire_ok_star_(
                                (idx(xaire_resolve_idx(nth(1, vals), dv.len(), "rt_b_char_code_at")))(),
                                (true, vec![al_at(dv, idx)])
                            )
                        }
                    )
                )
            }
            "rt_b_string_ref" => {
                xaire_req_arity(
                    2,
                    "rt_b_string_ref",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        if (!stringp(dv)) {
                            xaire_trap("type", "rt_b_string_ref expects string")
                        } else {
                            xaire_ok_star_(
                                (iv(xaire_req_fixnum(nth(1, vals), dgen, "rt_b_string_ref")))(idx(xaire_resolve_idx(iv, dv.len(), "rt_b_string_ref"))),
                                (true, vec![xaire_wrap_arena(string_ref(dv, idx), astk)])
                            )
                        }
                    )
                )
            }
            "rt_b_char_code" => {
                xaire_req_arity(
                    1,
                    "rt_b_char_code",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        if (!stringp(dv)) {
                            xaire_trap("type", "rt_b_char_code expects string")
                        } else {
                            (true, vec![(if (dv.len() == 0) { 0 } else { char_code(dv) })])
                        }
                    )
                )
            }
            "rt_b_substring" => {
                xaire_req_arity(
                    3,
                    "rt_b_substring",
                    vals,
                    xaire_ok_star_(
                        (ds(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        if (!stringp(ds)) {
                            xaire_trap("type", "rt_b_substring expects string")
                        } else {
                            xaire_ok_star_(
                                (s0(xaire_req_fixnum(nth(1, vals), dgen, "rt_b_substring")))(e0(xaire_req_fixnum(nth(2, vals), dgen, "rt_b_substring"))),
                                {
                                    let slen = ds.len();
                                    let si = xaire_clamp_str_idx(s0, slen);
                                    let ei = xaire_clamp_str_idx(e0, slen);
                                    (true, vec![
                                        xaire_wrap_arena(
                                            if (ei <= si) {
                                                ""
                                            } else {
                                                (&ds[si..ei] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                                            },
                                            astk
                                        )
                                    ])
                                }
                            )
                        }
                    )
                )
            }
            "rt_b_string_downcase" => {
                xaire_req_arity(
                    1,
                    "rt_b_string_downcase",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        if stringp(dv) {
                            (true, vec![xaire_wrap_arena(string_downcase(dv), astk)])
                        } else {
                            xaire_trap("type", "rt_b_string_downcase expects string")
                        }
                    )
                )
            }
            "rt_b_bytes_ascii_upcase" | "rt_b_bytes_ascii_downcase" => {
                xaire_req_arity(
                    1,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        (if (!stringp(dv)) { xaire_trap("type", "Expected string") } else { (if (rname == "rt_b_bytes_ascii_upcase") { (true, vec![xaire_wrap_arena(bytes_ascii_upcase(dv), astk)]) } else { (true, vec![xaire_wrap_arena(bytes_ascii_downcase(dv), astk)]) }) })
                    )
                )
            }
            "rt_b_string_to_number" => {
                xaire_req_arity(
                    1,
                    "rt_b_string_to_number",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        if (!stringp(dv)) {
                            xaire_trap("type", "rt_b_string_to_number expects string")
                        } else {
                            {
                                let iv = string_to_number(dv);
                                (true, vec![(if al_truthy(&(xaire_fixnum_p(iv))) { iv } else { xaire_wrap_arena(iv, astk) })])
                            }
                        }
                    )
                )
            }
            "rt_b_string_to_symbol" => {
                xaire_req_arity(
                    1,
                    "rt_b_string_to_symbol",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        if stringp(dv) {
                            (true, vec![string_to_symbol(dv)])
                        } else {
                            xaire_trap("type", "rt_b_string_to_symbol expects string")
                        }
                    )
                )
            }
            _ => {
                xaire_call_rt_conv(rname, vals, st)
            }
        }
    })
}

/// Runtime routines for symbol/int/f64 conversions, list `nth`/`reverse`, string append and map
/// construction/length, falling through to `xaire-call-rt-map`.
// local
// !caps: !try
fn xaire_call_rt_conv(rname: String, vals: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_rt_ctx({
        match rname {
            "rt_b_sym" => {
                xaire_req_arity(
                    1,
                    "rt_b_sym",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        (if ((!dv.is_none()) && symbolp(dv)) { (true, vec![dv]) } else { (if stringp(dv) { (true, vec![string_to_symbol(dv)]) } else { (if al_truthy(&(slicep(dv))) { (true, vec![string_to_symbol(slice_to_string(dv))]) } else { xaire_trap("type", "rt_b_sym expects symbol, string, or slice") }) }) })
                    )
                )
            }
            "rt_b_int" => {
                xaire_req_arity(
                    1,
                    "rt_b_int",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        (if al_truthy(&(xaire_raw_p(dv))) { xaire_trap("type", "rt_b_int expects number, f64, or string") } else { (if (numberp(dv) && (!f64p(dv))) { (true, vec![(if al_truthy(&(xaire_fixnum_p(dv))) { dv } else { xaire_wrap_arena(dv, astk) })]) } else { (if stringp(dv) { {
                            let iv = string_to_number(dv);
                            (true, vec![(if al_truthy(&(xaire_fixnum_p(iv))) { iv } else { xaire_wrap_arena(iv, astk) })])
                        } } else { (if f64p(dv) { xaire_rt_f64_to_int(dv, astk) } else { xaire_trap("type", "rt_b_int expects number, f64, or string") }) }) }) })
                    )
                )
            }
            "rt_b_f64" => {
                xaire_req_arity(
                    1,
                    "rt_b_f64",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        (if al_truthy(&(xaire_raw_p(dv))) { xaire_trap("type", "rt_b_f64 expects number or string") } else { (if f64p(dv) { (true, vec![xaire_wrap_arena(dv, astk)]) } else { (if (numberp(dv) || stringp(dv)) { (true, vec![xaire_wrap_arena(f64(dv), astk)]) } else { xaire_trap("type", "rt_b_f64 expects number or string") }) }) })
                    )
                )
            }
            "rt_b_f64_to_int" => {
                xaire_req_arity(
                    1,
                    "rt_b_f64_to_int",
                    vals,
                    xaire_ok_star_((fv(xaire_rt_unbox_f64(nth(0, vals), dgen, mem)))(), xaire_rt_f64_to_int(fv, astk))
                )
            }
            "rt_b_f64_to_str" => {
                xaire_req_arity(
                    1,
                    "rt_b_f64_to_str",
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_live_href(nth(0, vals), dgen, agen)))(),
                        {
                            let (okf, fv) = xaire_rt_unbox_f64(dv, dgen, mem);
                            if al_truthy(&(okf)) {
                                (true, vec![xaire_wrap_arena(f64_to_str(fv), astk)])
                            } else if (al_truthy(&(xaire_tag_head_p(fv, sym("trap")))) && (nth(1, fv) == "type")) {
                                xaire_trap("type", "Expected integer")
                            } else {
                                (None, fv)
                            }
                        }
                    )
                )
            }
            "rt_f64_to_str_raw" => {
                xaire_req_arity(
                    1,
                    "rt_f64_to_str_raw",
                    vals,
                    {
                        let fv = xaire_unwrap_f64(nth(0, vals));
                        if f64p(fv) {
                            (true, vec![xaire_wrap_arena(f64_to_str(fv), astk)])
                        } else {
                            xaire_trap("type", "rt_f64_to_str_raw expects f64")
                        }
                    }
                )
            }
            "rt_b_nth" => {
                xaire_req_arity(
                    2,
                    "rt_b_nth",
                    vals,
                    xaire_ok_star_(
                        (idx(xaire_req_fixnum(nth(0, vals), dgen, "rt_b_nth")))(),
                        (if (idx < 0) { (true, vec![None]) } else { xaire_rt_nth_loop(idx, nth(1, vals), dgen, mem) })
                    )
                )
            }
            "rt_b_reverse" => {
                xaire_req_arity(
                    1,
                    "rt_b_reverse",
                    vals,
                    xaire_ok_star_(
                        (revl(xaire_rt_reverse_loop(nth(0, vals), None, dgen, mem)))(),
                        (true, vec![xaire_wrap_arena(revl, astk)])
                    )
                )
            }
            "rt_str_append2" | "rt_b_string_append" => {
                if ((rname == "rt_str_append2") && (!(xaire_list_len(vals) == 2))) {
                    xaire_trap("arity", "rt_str_append2 expects 2 args")
                } else {
                    xaire_ok_star_(
                        (dvals(xaire_deref_list(vals, dgen, None)))(),
                        if al_truthy(&(xaire_all_strs_p(dvals))) {
                            (true, vec![xaire_wrap_arena(bytes_concat(dvals), astk)])
                        } else {
                            xaire_trap("type", concat(rname, " expects strings"))
                        }
                    )
                }
            }
            "rt_b_make_map" => {
                xaire_req_arity(0, "rt_b_make_map", vals, (true, vec![xaire_wrap_arena(HashMap::new(), astk)]))
            }
            "rt_b_map_len" => {
                xaire_req_arity(
                    1,
                    "rt_b_map_len",
                    vals,
                    xaire_ok_star_(
                        (dm(xaire_deref_live_href(nth(0, vals), dgen, agen)))(),
                        (if mapp(dm) { (true, vec![xaire_map_count(dm)]) } else { (if (al_truthy(&(xaire_tag_head_p(dm, sym("xaire-href")))) &&
                            (nth(2, dm) == 5) &&
                            (xaire_href_hdr_kind(nth(1, dm), mem) == 168)) { (true, vec![xaire_unwrap_int(xaire_mem_load(mem, (nth(1, dm) + 8), "i64"))]) } else { xaire_trap("type", "Expected map") }) })
                    )
                )
            }
            _ => {
                xaire_call_rt_map(rname, vals, st)
            }
        }
    })
}

/// Runtime routines for map get/has/put, FBIP reverse, string ranges and `rt_b_put`, then the
/// fixnum, packed-vector and byte-op fallbacks or an unknown-routine trap.
// local
// !caps: !try
fn xaire_call_rt_map(rname: String, vals: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_rt_ctx({
        match rname {
            "rt_w1d_hash_seed" => {
                xaire_req_arity(0, "rt_w1d_hash_seed", vals, (true, vec![xaire_mk_i64(0)]))
            }
            "rt_b_map_get" | "rt_b_map_get_sym_raw" | "rt_b_map_get_raw" => {
                xaire_req_arity(
                    2,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (dm(xaire_deref_mem(nth(0, vals), dgen, mem)))(
                            _err(xaire_check_no_dead_wl(vec![nth(1, vals)], dgen, agen)),
                            dk(xaire_deref_mem(nth(1, vals), dgen, mem))
                        ),
                        if mapp(dm) {
                            (true, vec![xaire_map_get_key(dm, dk, mem)])
                        } else {
                            xaire_trap("type", concat(rname, " expects map"))
                        }
                    )
                )
            }
            "rt_b_map_has" | "rt_b_map_has_sym_raw" | "rt_b_map_has_raw" => {
                xaire_req_arity(
                    2,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (dm(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        if (!mapp(dm)) {
                            xaire_trap("type", concat(rname, " expects map"))
                        } else {
                            xaire_ok_star_(
                                (_err(xaire_check_no_dead_wl(vec![nth(1, vals)], dgen, agen)))(dk(xaire_deref_mem(nth(1, vals), dgen, mem))),
                                (true, vec![(if dm.contains_key(xaire_map_key(dk, mem)) { true } else { None })])
                            )
                        }
                    )
                )
            }
            "rt_b_map_put" | "rt_fbip_map_put" => {
                xaire_req_arity(
                    3,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (dm(xaire_deref_mem(nth(0, vals), dgen, mem)))(
                            _err(xaire_check_no_dead_wl(vec![nth(1, vals)], dgen, agen)),
                            dk(xaire_deref_mem(nth(1, vals), dgen, mem))
                        ),
                        if mapp(dm) {
                            (true, vec![xaire_wrap_arena(xaire_map_put_key(dm, dk, nth(2, vals), mem), astk)])
                        } else {
                            xaire_trap("type", concat(rname, " expects map"))
                        }
                    )
                )
            }
            "rt_fbip_reverse" => {
                if ((xaire_list_len(vals) < 1) || (xaire_list_len(vals) > 2)) {
                    xaire_trap("arity", "rt_fbip_reverse expects 1 or 2 args")
                } else {
                    let tail_2 = (if (xaire_list_len(vals) >= 2) { nth(1, vals) } else { None });
                    xaire_ok_star_(
                        (revl(xaire_rev_append_deref(nth(0, vals), tail_2, dgen, mem)))(),
                        (true, vec![xaire_wrap_arena(revl, astk)])
                    )
                }
            }
            "rt_slice_chk" | "rt_str_range_to_str" | "rt_str_range_to_sym" => {
                xaire_req_arity(
                    3,
                    rname,
                    vals,
                    xaire_ok_star_(
                        (rinfo(xaire_check_str_range(nth(0, vals), nth(1, vals), nth(2, vals), dgen, rname)))(),
                        {
                            match rname {
                                "rt_slice_chk" => {
                                    (true, vec![None])
                                }
                                "rt_str_range_to_str" => {
                                    (true, vec![
                                        xaire_wrap_arena(
                                            (&(nth(0, rinfo))[nth(1, rinfo)..nth(2, rinfo)] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                                            astk
                                        )
                                    ])
                                }
                                _ => {
                                    (true, vec![string_to_symbol((&(nth(0, rinfo))[nth(1, rinfo)..nth(2, rinfo)] /* approximate: byte-string sub, panics off a UTF-8 boundary */))])
                                }
                            }
                        }
                    )
                )
            }
            "rt_map_get_str_range" => {
                xaire_req_arity(
                    4,
                    "rt_map_get_str_range",
                    vals,
                    xaire_ok_star_(
                        (dm(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        if (!mapp(dm)) {
                            xaire_trap("type", "rt_map_get_str_range expects map")
                        } else {
                            xaire_ok_star_(
                                (rinfo(xaire_check_str_range(nth(1, vals), nth(2, vals), nth(3, vals), dgen, rname)))(),
                                (true, vec![xaire_mkv_val(dm.get((&(nth(0, rinfo))[nth(1, rinfo)..nth(2, rinfo)] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))])
                            )
                        }
                    )
                )
            }
            "rt_str_range_eq" => {
                xaire_req_arity(
                    4,
                    "rt_str_range_eq",
                    vals,
                    xaire_ok_star_(
                        (rinfo(xaire_check_str_range(nth(0, vals), nth(1, vals), nth(2, vals), dgen, rname)))(d4(xaire_deref(nth(3, vals), dgen))),
                        if (stringp(d4) || al_truthy(&(slicep(d4)))) {
                            {
                                let s4 = (if al_truthy(&(slicep(d4))) { slice_to_string(d4) } else { d4 });
                                (true, vec![
                                    if ((&(nth(0, rinfo))[nth(1, rinfo)..nth(2, rinfo)] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == s4) {
                                        true
                                    } else {
                                        None
                                    }
                                ])
                            }
                        } else {
                            (true, vec![None])
                        }
                    )
                )
            }
            "rt_b_put" => {
                xaire_req_arity(
                    3,
                    "rt_b_put",
                    vals,
                    xaire_ok_star_(
                        (coll(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        (if mapp(coll) { xaire_ok_star_(
                            (_err(xaire_check_no_dead_wl(vec![nth(1, vals)], dgen, agen)))(dk(xaire_deref_mem(nth(1, vals), dgen, mem))),
                            (true, vec![xaire_wrap_arena(xaire_map_put_key(coll, dk, nth(2, vals), mem), astk)])
                        ) } else { (if vecp(coll) { xaire_ok_star_(
                            (idx(xaire_resolve_idx(nth(1, vals), coll.len(), "rt_b_put")))(),
                            (true, vec![xaire_wrap_arena(vec_set(coll, idx, nth(2, vals)), astk)])
                        ) } else { (if (i64_vecp(coll) || f64_vecp(coll) || f32_vecp(coll) || i32_vecp(coll) || u8_vecp(coll)) { xaire_call_packed_rt(rname, cons(3, put), vals, st) } else { xaire_trap("type", "rt_b_put expects map or vec") }) }) })
                    )
                )
            }
            _ => {
                if al_truthy(&(string_eq_at(rname, 0, "rt_b_fx"))) {
                    let op = xaire_rt_fx_name(rname);
                    if op.is_none() {
                        xaire_trap("user", concat("unknown runtime routine: ", rname))
                    } else {
                        xaire_rt_fx(op, vals, dgen)
                    }
                } else {
                    let pspec = xaire_packed_rt_spec(rname);
                    if (!pspec.is_none()) {
                        xaire_call_packed_rt(rname, pspec, vals, st)
                    } else {
                        let bspec = xaire_byte_op(rname);
                        if bspec.is_none() {
                            xaire_trap("user", concat("unknown runtime routine: ", rname))
                        } else {
                            xaire_call_byte_op(bspec, vals, st)
                        }
                    }
                }
            }
        }
    })
}

/// Checks that every element in a list is a host string for string concatenation routines.
pub fn xaire_all_strs_p(xs: XaaeAnyList) -> bool {
    xaire_list_every(
        (|x: Val| -> bool {
            stringp(x)
        }),
        xs
    )
}

/// Dereferences every element of a list against `dead-gens`, trapping immediately on any dead arena object.
pub fn xaire_deref_list(xs: XaaeAnyList, dead_gens: XaaeGenSet, acc: XaaeAnyList) -> (bool, Val) {
    if xs.is_none() {
        (true, reverse(acc))
    } else {
        let (ok, dv): (bool, _) = xaire_deref(head(xs), dead_gens);
        if ok.is_none() {
            (None, dv)
        } else {
            xaire_deref_list(tail(xs), dead_gens, cons(dv, acc))
        }
    }
}

/// Check integer index (raw i64 or val int) and support negative indexing
pub fn xaire_resolve_idx(iv: Val, len_n: i64, opname: String) -> Val {
    let idx = xaire_unwrap_strict_int(iv);
    if idx.is_none() {
        (None, vec![sym("trap"), "type", concat(opname, ": index must be integer")])
    } else {
        let idx1 = (if (idx < 0) { (len_n + idx) } else { idx });
        if ((idx1 < 0) || (idx1 >= len_n)) {
            (None, vec![
                sym("trap"),
                "bounds",
                concat(opname, ": index ", concat(idx.to_string(), concat(" out of bounds [0..", concat(len_n.to_string(), ")"))))
            ])
        } else {
            (true, idx1)
        }
    }
}

/// Evaluate generic AIR-H arithmetic with the same integer/f64 split as native code.
pub fn xaire_eval_h_num_op(op: String, a: Val, b: Val, astk: XaaeArenaStack) -> Val {
    if (f64p(a) && f64p(b) && (!(op == "h.mod"))) {
        (true, xaire_boxed_f64_binop(op, a, b, astk))
    } else if ((!numberp(a)) || (!numberp(b))) {
        (None, vec![sym("trap"), "type", concat(op, ": expected integer operands")])
    } else if (op == "h.add") {
        let r = (a + b);
        (true, (if al_truthy(&(xaire_fixnum_p(r))) { r } else { xaire_wrap_arena(r, astk) }))
    } else if (op == "h.sub") {
        let r = (a - b);
        (true, (if al_truthy(&(xaire_fixnum_p(r))) { r } else { xaire_wrap_arena(r, astk) }))
    } else if (op == "h.mul") {
        let r = (a * b);
        (true, (if al_truthy(&(xaire_fixnum_p(r))) { r } else { xaire_wrap_arena(r, astk) }))
    } else if (op == "h.div") {
        if (b == 0) {
            (None, vec![sym("trap"), "div0", "h.div division by zero"])
        } else {
            let r = al_div(a, b);
            (true, (if al_truthy(&(xaire_fixnum_p(r))) { r } else { xaire_wrap_arena(r, astk) }))
        }
    } else if (op == "h.mod") {
        if (b == 0) {
            (None, vec![sym("trap"), "div0", "h.mod division by zero"])
        } else {
            let r = al_mod(a, b);
            (true, (if al_truthy(&(xaire_fixnum_p(r))) { r } else { xaire_wrap_arena(r, astk) }))
        }
    } else {
        (None, vec![sym("trap"), "user", concat("unknown h num op ", op)])
    }
}

/// Evaluates 61-bit wrapping fixnum arithmetic and bitwise/shift-mod-64 ops (`h.fx.*`), trapping on non-fixnums or div0.
pub fn xaire_eval_h_fx_op(op: String, a: Val, b: Val) -> Val {
    if ((!al_truthy(&(xaire_fixnum_p(a)))) || (!al_truthy(&(xaire_fixnum_p(b))))) {
        (None, vec![sym("trap"), "type", concat(op, ": expected fixnum operands")])
    } else if (op == "h.fx.add") {
        (true, xaire_fx_wrap((a + b)))
    } else if (op == "h.fx.sub") {
        (true, xaire_fx_wrap((a - b)))
    } else if (op == "h.fx.mul") {
        (true, xaire_fx_wrap((a * b)))
    } else if (op == "h.fx.div") {
        if (b == 0) {
            (None, vec![sym("trap"), "div0", "h.fx.div division by zero"])
        } else {
            (true, xaire_fx_wrap(al_div(a, b)))
        }
    } else if (op == "h.fx.mod") {
        if (b == 0) {
            (None, vec![sym("trap"), "div0", "h.fx.mod division by zero"])
        } else {
            (true, xaire_fx_wrap(al_mod(a, b)))
        }
    } else if (op == "h.fx.and") {
        (true, (a & b))
    } else if (op == "h.fx.or") {
        (true, (a | b))
    } else if (op == "h.fx.xor") {
        (true, (a ^ b))
    } else if (op == "h.fx.shl") {
        (true, al_wrap((a << ((b & 63) & 63))))
    } else if (op == "h.fx.shr") {
        (true, (a >> ((b & 63) & 63)))
    } else {
        (None, vec![sym("trap"), "user", concat("unknown h.fx op ", op)])
    }
}

/// Evaluate AIR-H identity, deep equality, and fixnum or generic numeric comparisons.
pub fn xaire_eval_h_cmp(op: String, a: Val, b: Val, dead_gens: XaaeGenSet, mem: XaaeMemMap) -> Val {
    match op {
        "h.eq" | "h.ne" => {
            let same = if (al_truthy(&(xaire_tag_head_p(a, sym("xaire-href")))) &&
                    al_truthy(&(xaire_tag_head_p(b, sym("xaire-href"))))) {
                ((nth(1, a) == nth(1, b)) && (nth(2, a) == nth(2, b)))
            } else {
                al_eq(a, b)
            };
            (true, xaire_mk_b1((if (op == "h.eq") { same } else { (!al_truthy(&(same))) })))
        }
        "h.equal" => {
            xaire_ok_star_(
                (eqr(xaire_deep_equal_wl(vec![cons(a, b)], dead_gens, mem)))(),
                (true, xaire_mk_b1(eqr))
            )
        }
        "h.fx.eq" | "h.fx.lt" | "h.fx.le" | "h.fx.gt" | "h.fx.ge" => {
            if ((!al_truthy(&(xaire_fixnum_p(a)))) || (!al_truthy(&(xaire_fixnum_p(b))))) {
                xaire_trap("type", concat(op, ": expected fixnum operands"))
            } else {
                (true, xaire_mk_b1(
                    {
                        match op {
                            "h.fx.eq" => {
                                (a == b)
                            }
                            "h.fx.lt" => {
                                (a < b)
                            }
                            "h.fx.le" => {
                                (a <= b)
                            }
                            "h.fx.gt" => {
                                (a > b)
                            }
                            _ => {
                                (a >= b)
                            }
                        }
                    }
                ))
            }
        }
        _ => {
            xaire_ok_star_(
                (aa(xaire_deref_mem(a, dead_gens, mem)))(bb(xaire_deref_mem(b, dead_gens, mem))),
                (if (numberp(aa) && numberp(bb)) { (true, xaire_mk_b1(
                    {
                        match op {
                            "h.num.eq" => {
                                (aa == bb)
                            }
                            "h.lt" => {
                                (aa < bb)
                            }
                            "h.le" => {
                                (aa <= bb)
                            }
                            "h.gt" => {
                                (aa > bb)
                            }
                            "h.ge" => {
                                (aa >= bb)
                            }
                            _ => {
                                None
                            }
                        }
                    }
                )) } else { (if (((op == "h.num.eq") || (op == "h.lt") || (op == "h.gt")) && f64p(aa) && f64p(bb)) { (true, xaire_mk_b1(xaire_boxed_f64_cmp(op, aa, bb))) } else { xaire_trap("type", concat(op, ": expected integer operands")) }) })
            )
        }
    }
}

/// Evaluates width-masked AIR-L binary integer ops, including `l.sdiv`/`l.srem` INT64_MIN/-1
/// edge cases, 128-bit high-half multiplies (`l.mulh`/`l.umulh`), and `l.rotr32`.
pub fn xaire_eval_l_int2(op: String, a: Val, b: Val, w: i64) -> Val {
    let wty = (if (w == 64) { "i64" } else { concat("i", w.to_string()) });
    match op {
        "l.add" => {
            (true, xaire_mk_int_typed((a + b), wty))
        }
        "l.sub" => {
            (true, xaire_mk_int_typed((a - b), wty))
        }
        "l.mul" => {
            (true, xaire_mk_int_typed((a * b), wty))
        }
        "l.and" => {
            (true, xaire_mk_int_typed(xaire_u64_and(a, b), wty))
        }
        "l.or" => {
            (true, xaire_mk_int_typed(xaire_u64_or(a, b), wty))
        }
        "l.xor" => {
            (true, xaire_mk_int_typed(xaire_u64_xor(a, b), wty))
        }
        "l.shl" => {
            (true, xaire_mk_i64(xaire_int_wrap((xaire_uwrap(a, w) * xaire_pow2(al_mod(b, 64))), w)))
        }
        "l.shr" => {
            (true, xaire_mk_i64(xaire_int_wrap(al_div(xaire_uwrap(a, w), xaire_pow2(al_mod(b, 64))), w)))
        }
        "l.sar" => {
            (true, xaire_mk_i64(xaire_int_wrap(al_div(xaire_int_wrap(a, w), xaire_pow2(al_mod(b, 64))), w)))
        }
        "l.sdiv" | "l.srem" => {
            let sa = xaire_int_wrap(a, w);
            let sb = xaire_int_wrap(b, w);
            let wmin = (0 - xaire_pow2((w - 1)));
            if (sb == 0) {
                xaire_trap("div0", concat(op, " division by zero"))
            } else if ((sa == wmin) && (sb == -1)) {
                (true, xaire_mk_i64((if (op == "l.sdiv") { wmin } else { 0 })))
            } else {
                (true, xaire_mk_i64(
                    xaire_int_wrap(
                        (if (op == "l.sdiv") { xaire_trunc_div(sa, sb) } else { xaire_trunc_rem(sa, sb) }),
                        w
                    )
                ))
            }
        }
        "l.udiv" | "l.urem" => {
            let ua = xaire_uwrap(a, w);
            let ub = xaire_uwrap(b, w);
            if (ub == 0) {
                xaire_trap("div0", concat(op, " division by zero"))
            } else {
                (true, xaire_mk_i64(xaire_int_wrap((if (op == "l.udiv") { al_div(ua, ub) } else { al_mod(ua, ub) }), w)))
            }
        }
        "l.mulh" => {
            (true, xaire_mk_i64(xaire_i64_wrap(al_div((xaire_i64_wrap(a) * xaire_i64_wrap(b)), xaire_u64_mod()))))
        }
        "l.umulh" => {
            (true, xaire_mk_i64(xaire_i64_wrap(al_div((xaire_uwrap(a, 64) * xaire_uwrap(b, 64)), xaire_u64_mod()))))
        }
        "l.rotr32" => {
            (true, xaire_mk_i64(xaire_rotr32(a, b, w)))
        }
        _ => {
            xaire_trap("user", concat("unknown l int2 op ", op))
        }
    }
}

/// Maps a host boxed tag-5 value (vec, struct, map, f64, typed vecs, etc.) to its Alien heap header subtag byte.
pub fn xaire_host_tag5_subtag(dv: Val) -> Val {
    if vecp(dv) {
        104
    } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
        let ki = xaire_kind_info(nth(1, dv));
        if ki.is_none() {
            104
        } else {
            nth(0, ki)
        }
    } else if mapp(dv) {
        168
    } else if f64p(dv) {
        216
    } else if al_truthy(&(slicep(dv))) {
        200
    } else if al_truthy(&(strbufp(dv))) {
        208
    } else if f64_vecp(dv) {
        56
    } else if f32_vecp(dv) {
        88
    } else if i64_vecp(dv) {
        136
    } else if i32_vecp(dv) {
        184
    } else if u8_vecp(dv) {
        248
    } else if al_truthy(&(pidp(dv))) {
        72
    } else if (al_truthy(&(futurep(dv))) || al_truthy(&(xaire_tag_head_p(dv, sym("xaire-fut"))))) {
        176
    } else {
        None
    }
}

/// Fast-path `l.load*` over host-represented boxed values (pairs, closures, f64, vecs, strings, maps, headers at -5).
pub fn xaire_host_load_shortcut(op: String, mty: Val, base: Val, off: Val, dgen: XaaeGenSet) -> Val {
    if (!((op == "l.load") || (op == "l.load.imm") || (op == "l.load.vol"))) {
        (None, None)
    } else {
        let (okd, dv) = xaire_deref(base, dgen);
        if okd.is_none() {
            (sym("err"), dv)
        } else if (pairp(dv) && (!al_truthy(&(xaire_raw_p(dv)))) && (!al_truthy(&(xaire_special_val_p(dv))))) {
            if (off == 7) {
                (true, head(dv))
            } else if (off == 15) {
                (true, tail(dv))
            } else {
                (None, None)
            }
        } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-clo")))) {
            if ((off >= 36) && (al_mod((off - 36), 8) == 0)) {
                let idx = al_div((off - 36), 8);
                let caps = nth(2, dv);
                if ((idx >= 0) && (idx < xaire_list_len(caps))) {
                    (true, nth(idx, caps))
                } else {
                    (None, None)
                }
            } else {
                (None, None)
            }
        } else if (f64p(dv) && (off == 3)) {
            (true, xaire_mk_f64(dv))
        } else if (vecp(dv) && (off == 3)) {
            (true, xaire_mk_i64(dv.len()))
        } else if (vecp(dv) && (off >= 11) && (al_mod((off - 11), 8) == 0)) {
            let idx = al_div((off - 11), 8);
            if ((idx >= 0) && (idx < dv.len())) {
                (true, al_vec_ref(dv, idx))
            } else {
                (None, None)
            }
        } else if (i64_vecp(dv) && (off == 3)) {
            (true, xaire_mk_i64(dv.len()))
        } else if (i64_vecp(dv) && (mty == "i64") && (off >= 11) && (al_mod((off - 11), 8) == 0)) {
            let idx = al_div((off - 11), 8);
            if ((idx >= 0) && (idx < dv.len())) {
                (true, xaire_mk_i64(al_vec_ref(dv, idx)))
            } else {
                (None, None)
            }
        } else if (f64_vecp(dv) && (off == 3)) {
            (true, xaire_mk_i64(dv.len()))
        } else if (f64_vecp(dv) && (mty == "f64") && (off >= 11) && (al_mod((off - 11), 8) == 0)) {
            let idx = al_div((off - 11), 8);
            if ((idx >= 0) && (idx < dv.len())) {
                (true, xaire_mk_f64(al_vec_ref(dv, idx)))
            } else {
                (None, None)
            }
        } else if (f32_vecp(dv) && (off == 3)) {
            (true, xaire_mk_i64(dv.len()))
        } else if (i32_vecp(dv) && (off == 3)) {
            (true, xaire_mk_i64(dv.len()))
        } else if (u8_vecp(dv) && (off == 3)) {
            (true, xaire_mk_i64(dv.len()))
        } else if (stringp(dv) && (off == 6)) {
            (true, xaire_mk_i64(dv.len()))
        } else if (stringp(dv) && (mty == "i8") && (off >= 14)) {
            let idx = (off - 14);
            if ((idx >= 0) && (idx < dv.len())) {
                (true, xaire_mk_int_typed(al_at(dv, idx), "i8"))
            } else if (idx == dv.len()) {
                (true, xaire_mk_int_typed(0, "i8"))
            } else {
                (None, None)
            }
        } else if (stringp(dv) && (mty == "i64") && (off >= 14) && ((off - 14) < dv.len())) {
            (true, xaire_mk_i64(xaire_str_word(dv, (off - 14), 0, 1, 0)))
        } else if (stringp(dv) && ((mty == "i16") || (mty == "i32") || (mty == "i64"))) {
            let word = xaire_host_str_load(dv, (off + 2), xaire_type_bytes(mty), 0, 0);
            if word.is_none() {
                (None, None)
            } else {
                (true, xaire_mk_int_typed(word, mty))
            }
        } else if (stringp(dv) &&
            ((mty == "f64") || (mty == "f32")) &&
            (off >= 14) &&
            (((off - 14) + (if (mty == "f64") { 8 } else { 4 })) <= dv.len())) {
            (true, xaire_mk_f64((if (mty == "f64") { bytes_f64_at(dv, (off - 14)) } else { bytes_f32_at(dv, (off - 14)) })))
        } else if (mapp(dv) && (off == 3)) {
            (true, xaire_mk_i64(xaire_map_count(dv)))
        } else if (mapp(dv) && (off == 11)) {
            if (xaire_map_count(dv) == 0) {
                (true, None)
            } else {
                (true, vec![sym("xaire-hamt-fallback")])
            }
        } else if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-hamt-fallback")))) && (off == 3)) {
            (true, xaire_mk_i64(4294967296))
        } else if ((al_eq(dv, true) || ((!dv.is_none()) && symbolp(dv))) && (mty == "val") && (off == 5)) {
            (true, (if al_eq(dv, true) { "t" } else { string_downcase(symbol_to_string(dv)) }))
        } else if ((!dv.is_none()) && symbolp(dv) && (off == 13)) {
            (true, xaire_mk_i64(0))
        } else if (off == -5) {
            let st5 = xaire_host_tag5_subtag(dv);
            if st5.is_none() {
                (None, None)
            } else {
                let totb = (if vecp(dv) { (16 + (dv.len() * 8)) } else { (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) { if (nth(1, dv) == "vec") {
                    (16 + (xaire_list_len(nth(2, dv)) * 8))
                } else {
                    ((1 + xaire_list_len(nth(2, dv))) * 8)
                } } else { 16 }) });
                (true, xaire_mk_i64(((totb * 256) + st5)))
            }
        } else {
            (None, None)
        }
    }
}

/// Byte at object offset `o` of a host string's heap image (header word, length word, payload, NUL terminator), or nil
/// outside the object.
// local
fn xaire_host_str_byte(s: String, o: i64) -> Val {
    let n = s.len();
    if ((o < 0) || (o > (16 + n))) {
        None
    } else if (o < 8) {
        al_mod(al_div(((((n + 24) - al_mod((n + 24), 8)) * 256) + 16), xaire_pow2((8 * o))), 256)
    } else if (o < 16) {
        al_mod(al_div(n, xaire_pow2((8 * (o - 8)))), 256)
    } else if (o < (16 + n)) {
        al_at(s, (o - 16))
    } else {
        0
    }
}

/// Little-endian `w`-byte word at object offset `o` of a host string's heap image (the unaligned word loads read the
/// length word and payload), or nil when any byte lies outside the object.
// local
fn xaire_host_str_load(s: String, o: i64, w: i64, k: i64, acc: Val) -> Val {
    if (k >= w) {
        acc
    } else {
        let b = xaire_host_str_byte(s, (o + k));
        if b.is_none() {
            None
        } else {
            xaire_host_str_load(s, o, w, (k + 1), (acc + (b * xaire_pow2((8 * k)))))
        }
    }
}

/// Fast-path indexed `l.loadx` over host vectors (scale 8, disp 11) and strings (i8 payload bytes; i16, i32 and i64
/// words anywhere in the string object; f64 and f32 payload floats, f32 held widened like every interpreted f32).
pub fn xaire_host_loadx_shortcut(base: Val, idx: Val, scale: Val, disp: Val, mty: Val, dgen: XaaeGenSet) -> Val {
    let (okd, dv) = xaire_deref(base, dgen);
    if okd.is_none() {
        (sym("err"), dv)
    } else if (vecp(dv) && (mty == "val") && (scale == 8) && (disp == 11) && (idx >= 0) && (idx < dv.len())) {
        (true, al_vec_ref(dv, idx))
    } else if (i64_vecp(dv) &&
        (mty == "i64") &&
        (scale == 8) &&
        (disp == 11) &&
        (idx >= 0) &&
        (idx < dv.len())) {
        (true, xaire_mk_i64(al_vec_ref(dv, idx)))
    } else if (f64_vecp(dv) &&
        (mty == "f64") &&
        (scale == 8) &&
        (disp == 11) &&
        (idx >= 0) &&
        (idx < dv.len())) {
        (true, xaire_mk_f64(al_vec_ref(dv, idx)))
    } else if (stringp(dv) &&
        (mty == "i8") &&
        (scale == 1) &&
        ((idx + (disp - 14)) >= 0) &&
        ((idx + (disp - 14)) <= dv.len())) {
        let p = (idx + (disp - 14));
        (true, xaire_mk_int_typed((if (p < dv.len()) { al_at(dv, p) } else { 0 }), "i8"))
    } else if (stringp(dv) && ((mty == "i16") || (mty == "i32") || (mty == "i64"))) {
        let word = xaire_host_str_load(dv, ((idx * scale) + (disp + 2)), xaire_type_bytes(mty), 0, 0);
        if word.is_none() {
            (sym("err"), vec![sym("trap"), "bounds", concat("l.loadx ", mty.to_string(), " outside the string object")])
        } else {
            (true, xaire_mk_int_typed(word, mty))
        }
    } else if (stringp(dv) && ((mty == "f64") || (mty == "f32"))) {
        let p = (((idx * scale) + disp) - 14);
        if ((p < 0) || ((p + (if (mty == "f64") { 8 } else { 4 })) > dv.len())) {
            (sym("err"), vec![sym("trap"), "bounds", concat("l.loadx ", mty.to_string(), " outside the string payload")])
        } else {
            (true, xaire_mk_f64((if (mty == "f64") { bytes_f64_at(dv, p) } else { bytes_f32_at(dv, p) })))
        }
    } else {
        (None, None)
    }
}

/// Evaluates 64-bit overflow- and carry/borrow-flagging ops (`l.add.ovf`, `l.sub.ovf`, `l.mul.ovf`, `l.add.c`, `l.sub.c`).
pub fn xaire_eval_l_ovf(op: String, a: Val, b: Val) -> Val {
    let sa = xaire_i64_wrap(a);
    let sb = xaire_i64_wrap(b);
    if (op == "l.add.ovf") {
        let sum_2 = (sa + sb);
        let res = xaire_i64_wrap(sum_2);
        (true, vec![xaire_mk_i64(res), xaire_mk_b1((!(sum_2 == res)))])
    } else if (op == "l.sub.ovf") {
        let diff = (sa - sb);
        let res = xaire_i64_wrap(diff);
        (true, vec![xaire_mk_i64(res), xaire_mk_b1((!(diff == res)))])
    } else if (op == "l.mul.ovf") {
        let prod = (sa * sb);
        let res = xaire_i64_wrap(prod);
        (true, vec![xaire_mk_i64(res), xaire_mk_b1((!(prod == res)))])
    } else if (op == "l.add.c") {
        let ua = xaire_uwrap(a, 64);
        let ub = xaire_uwrap(b, 64);
        let usum = (ua + ub);
        let carry = (usum >= xaire_u64_mod());
        (true, vec![xaire_mk_i64(xaire_i64_wrap(usum)), xaire_mk_b1(carry)])
    } else if (op == "l.sub.c") {
        let ua = xaire_uwrap(a, 64);
        let ub = xaire_uwrap(b, 64);
        let borrow = (ua < ub);
        (true, vec![xaire_mk_i64(xaire_i64_wrap((ua - ub))), xaire_mk_b1(borrow)])
    } else {
        (None, vec![sym("trap"), "user", concat("unknown ovf op ", op)])
    }
}

/// Evaluates signed and unsigned 64-bit AIR-L integer comparisons (`l.eq`..`l.uge`) returning a `b1`.
pub fn xaire_eval_l_cmp(op: String, a: Val, b: Val) -> Val {
    let sa = xaire_i64_wrap(a);
    let sb = xaire_i64_wrap(b);
    let ua = xaire_uwrap(a, 64);
    let ub = xaire_uwrap(b, 64);
    xaire_mk_b1((if (op == "l.eq") { (ua == ub) } else { (if (op == "l.ne") { (!(ua == ub)) } else { (if (op == "l.lt") { (sa < sb) } else { (if (op == "l.le") { (sa <= sb) } else { (if (op == "l.gt") { (sa > sb) } else { (if (op == "l.ge") { (sa >= sb) } else { (if (op == "l.ult") { (ua < ub) } else { (if (op == "l.ule") { (ua <= ub) } else { (if (op == "l.ugt") { (ua > ub) } else { (if (op == "l.uge") { (ua >= ub) } else { None }) }) }) }) }) }) }) }) }) }))
}

/// Evaluates AIR-L scalar IEEE-754 f64/f32 arithmetic, sqrt, exact FMA, and float/int conversions with INT64_MIN sentinel.
pub fn xaire_eval_l_float(op: String, args: XaaeAnyList, d0ty: Val) -> Val {
    let is_f32 = (d0ty == "f32");
    match op {
        "l.fadd" | "l.fsub" | "l.fmul" | "l.fdiv" => {
            xaire_req_min_arity(
                2,
                op,
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(b(xaire_req_f64(nth(1, args), op))),
                    {
                        let r = {
                            match op {
                                "l.fadd" => {
                                    (a + b)
                                }
                                "l.fsub" => {
                                    (a - b)
                                }
                                "l.fmul" => {
                                    (a * b)
                                }
                                _ => {
                                    (a / b)
                                }
                            }
                        };
                        (true, xaire_mk_f64((if al_truthy(&(is_f32)) { xaire_round_f32(r) } else { r })))
                    }
                )
            )
        }
        "l.fmin" | "l.fmax" => {
            xaire_req_min_arity(
                2,
                op,
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(b(xaire_req_f64(nth(1, args), op))),
                    (true, xaire_mk_f64(
                        if al_truthy(&(xaire_fcmp((if (op == "l.fmin") { "olt" } else { "ogt" }), a, b))) {
                            a
                        } else {
                            b
                        }
                    ))
                )
            )
        }
        "l.fsqrt" => {
            xaire_req_min_arity(
                1,
                "l.fsqrt",
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(),
                    {
                        let r = f64sqrt(a);
                        (true, xaire_mk_f64((if al_truthy(&(is_f32)) { xaire_round_f32(r) } else { r })))
                    }
                )
            )
        }
        "l.ffloor" | "l.fceil" | "l.ftrunc" => {
            xaire_req_min_arity(
                1,
                op,
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(),
                    {
                        let r = {
                            match op {
                                "l.ffloor" => {
                                    al_f64_floor(a)
                                }
                                "l.fceil" => {
                                    al_f64_ceil(a)
                                }
                                _ => {
                                    al_f64_trunc(a)
                                }
                            }
                        };
                        (true, xaire_mk_f64(r))
                    }
                )
            )
        }
        "l.fma" => {
            xaire_req_min_arity(
                3,
                "l.fma",
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(
                        b(xaire_req_f64(nth(1, args), op)),
                        c(xaire_req_f64(nth(2, args), op))
                    ),
                    (true, xaire_mk_f64((if al_truthy(&(is_f32)) { xaire_f32_fma(a, b, c) } else { xaire_f64_fma(a, b, c) })))
                )
            )
        }
        "l.fmsub" => {
            xaire_req_min_arity(
                3,
                "l.fmsub",
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(
                        b(xaire_req_f64(nth(1, args), op)),
                        c(xaire_req_f64(nth(2, args), op))
                    ),
                    {
                        let nb = xaire_f64_neg_bits(b);
                        (true, xaire_mk_f64((if al_truthy(&(is_f32)) { xaire_f32_fma(a, nb, c) } else { xaire_f64_fma(a, nb, c) })))
                    }
                )
            )
        }
        "l.f16.widen" => {
            xaire_req_min_arity(
                1,
                op,
                args,
                xaire_ok_star_(
                    (h(xaire_req_int(head(args), op)))(),
                    (true, xaire_mk_f64(xaire_bits32_to_f64(xaire_f16_widen_bits(xaire_uwrap(h, 16)))))
                )
            )
        }
        "l.f16.narrow" => {
            xaire_req_min_arity(
                1,
                op,
                args,
                xaire_ok_star_(
                    (f(xaire_req_f64(head(args), op)))(),
                    (true, xaire_mk_i64(xaire_f16_narrow_bits(xaire_f64_to_bits32(f))))
                )
            )
        }
        "l.cvt.i64.f64" => {
            xaire_req_min_arity(
                1,
                "l.cvt.i64.f64",
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(),
                    (true, xaire_mk_i64(xaire_cvt_f64_to_i64(a)))
                )
            )
        }
        "l.cvt.f64.i64" => {
            xaire_req_min_arity(
                1,
                "l.cvt.f64.i64",
                args,
                xaire_ok_star_((a(xaire_req_int(nth(0, args), op)))(), (true, xaire_mk_f64(f64(xaire_i64_wrap(a)))))
            )
        }
        "l.cvt.f32.f64" => {
            xaire_req_min_arity(
                1,
                "l.cvt.f32.f64",
                args,
                xaire_ok_star_((a(xaire_req_f64(nth(0, args), op)))(), (true, xaire_mk_f64(xaire_round_f32(a))))
            )
        }
        "l.cvt.f64.f32" => {
            xaire_req_min_arity(
                1,
                "l.cvt.f64.f32",
                args,
                xaire_ok_star_((a(xaire_req_f64(nth(0, args), op)))(), (true, xaire_mk_f64(a)))
            )
        }
        _ => {
            xaire_trap("user", concat("unknown float op ", op))
        }
    }
}

/// SIMD helpers (float lanes stored as raw bits u64/u32)
/// Decodes a raw binary32 or binary64 SIMD lane bit pattern into a host f64.
pub fn xaire_simd_lane_to_f64(ety: String, bits: Val) -> f64 {
    if (ety == "f32") {
        xaire_bits32_to_f64(bits)
    } else {
        xaire_bits_to_f64(bits)
    }
}

/// Encodes a host f64 into a raw binary32 or binary64 SIMD lane bit pattern.
pub fn xaire_simd_f64_to_lane(ety: String, fv: f64) -> Val {
    if (ety == "f32") {
        xaire_f64_to_bits32(fv)
    } else {
        xaire_f64_to_bits(fv)
    }
}

/// Computes single-lane SIMD addition with binary32/binary64 float rounding or width-masked integer wrap.
pub fn xaire_simd_lane_add(ety: String, a: Val, b: Val) -> Val {
    if ((ety == "f64") || (ety == "f32")) {
        let fa = xaire_simd_lane_to_f64(ety, a);
        let fb = xaire_simd_lane_to_f64(ety, b);
        xaire_simd_f64_to_lane(ety, {
            let r = (fa + fb);
            if (ety == "f32") {
                xaire_round_f32(r)
            } else {
                r
            }
        })
    } else {
        xaire_int_wrap((a + b), xaire_type_bits(ety))
    }
}

/// Computes single-lane SIMD subtraction with binary32/binary64 float rounding or width-masked integer wrap.
pub fn xaire_simd_lane_sub(ety: String, a: Val, b: Val) -> Val {
    if ((ety == "f64") || (ety == "f32")) {
        let fa = xaire_simd_lane_to_f64(ety, a);
        let fb = xaire_simd_lane_to_f64(ety, b);
        xaire_simd_f64_to_lane(ety, {
            let r = (fa - fb);
            if (ety == "f32") {
                xaire_round_f32(r)
            } else {
                r
            }
        })
    } else {
        xaire_int_wrap((a - b), xaire_type_bits(ety))
    }
}

/// Computes single-lane SIMD multiplication with binary32/binary64 float rounding or width-masked integer wrap.
pub fn xaire_simd_lane_mul(ety: String, a: Val, b: Val) -> Val {
    if ((ety == "f64") || (ety == "f32")) {
        let fa = xaire_simd_lane_to_f64(ety, a);
        let fb = xaire_simd_lane_to_f64(ety, b);
        xaire_simd_f64_to_lane(ety, {
            let r = (fa * fb);
            if (ety == "f32") {
                xaire_round_f32(r)
            } else {
                r
            }
        })
    } else {
        xaire_int_wrap((a * b), xaire_type_bits(ety))
    }
}

/// Computes single-lane SIMD fused multiply-add using exact single-rounding FMA for floats or wrapped int math.
pub fn xaire_simd_lane_fma(ety: String, a: Val, b: Val, c: Val) -> Val {
    if ((ety == "f64") || (ety == "f32")) {
        let fa = xaire_simd_lane_to_f64(ety, a);
        let fb = xaire_simd_lane_to_f64(ety, b);
        let fc = xaire_simd_lane_to_f64(ety, c);
        xaire_simd_f64_to_lane(ety, (if (ety == "f32") { xaire_f32_fma(fa, fb, fc) } else { xaire_f64_fma(fa, fb, fc) }))
    } else {
        xaire_int_wrap(((a * b) + c), xaire_type_bits(ety))
    }
}

/// Computes single-lane SIMD equality mask (all-ones bitmask on equal non-NaN lanes, 0 otherwise).
pub fn xaire_simd_lane_cmpeq(ety: String, a: Val, b: Val) -> Val {
    if ((ety == "f64") || (ety == "f32")) {
        let fa = xaire_simd_lane_to_f64(ety, a);
        let fb = xaire_simd_lane_to_f64(ety, b);
        let eqp = ((fa == fa) && ((fb == fb) && (fa == fb)));
        if al_truthy(&(eqp)) {
            if (ety == "f32") {
                4294967295
            } else {
                18446744073709551615i128
            }
        } else {
            0
        }
    } else if (a == b) {
        -1
    } else {
        0
    }
}

/// Computes single-lane SIMD signed greater-than mask (all-ones bitmask on ordered a > b, 0 otherwise).
pub fn xaire_simd_lane_cmpgt(ety: String, a: Val, b: Val) -> Val {
    if ((ety == "f64") || (ety == "f32")) {
        let fa = xaire_simd_lane_to_f64(ety, a);
        let fb = xaire_simd_lane_to_f64(ety, b);
        let gtp = ((fa == fa) && ((fb == fb) && (fa > fb)));
        if al_truthy(&(gtp)) {
            if (ety == "f32") {
                4294967295
            } else {
                18446744073709551615i128
            }
        } else {
            0
        }
    } else if (a > b) {
        -1
    } else {
        0
    }
}

/// Computes single-lane SIMD min (`min-p = t`: a < b ? a : b) or max (`min-p = nil`: a > b ? a : b), matching SSE min/max.
pub fn xaire_simd_lane_minmax(ety: String, a: Val, b: Val, min_p: bool) -> Val {
    if ((ety == "f64") || (ety == "f32")) {
        let fa = xaire_simd_lane_to_f64(ety, a);
        let fb = xaire_simd_lane_to_f64(ety, b);
        let take_a = if (fa == fa) {
            (if (fb == fb) { (if al_truthy(&(min_p)) { (fa < fb) } else { (fa > fb) }) } else { None })
        } else {
            None
        };
        if al_truthy(&(take_a)) {
            a
        } else {
            b
        }
    } else if al_truthy(&(min_p)) {
        if (a < b) {
            a
        } else {
            b
        }
    } else {
        if (a > b) {
            a
        } else {
            b
        }
    }
}

/// Applies a binary lane op (`v.add`, `v.mul`, `v.min`, `v.max`, `v.cmpeq`, `v.cmpgt`) pairwise across two SIMD lane lists.
pub fn xaire_simd_map2(op: String, ety: String, xs: XaaeAnyList, ys: XaaeAnyList, acc: XaaeAnyList) -> XaaeAnyList {
    if (xs.is_none() || ys.is_none()) {
        reverse(acc)
    } else {
        let a = head(xs);
        let b = head(ys);
        let r = (if (op == "v.add") { xaire_simd_lane_add(ety, a, b) } else { (if (op == "v.sub") { xaire_simd_lane_sub(ety, a, b) } else { (if (op == "v.mul") { xaire_simd_lane_mul(ety, a, b) } else { (if (op == "v.min") { xaire_simd_lane_minmax(ety, a, b, true) } else { (if (op == "v.max") { xaire_simd_lane_minmax(ety, a, b, None) } else { (if (op == "v.cmpgt") { xaire_simd_lane_cmpgt(ety, a, b) } else { xaire_simd_lane_cmpeq(ety, a, b) }) }) }) }) }) });
        xaire_simd_map2(op, ety, tail(xs), tail(ys), cons(r, acc))
    }
}

/// Lane-wise `v.div` (xs[i] / ys[i]) or `v.sqrt` (sqrt of xs[i]) over f64 bit-pattern lanes, with the host IEEE-754
/// `f64/` and `f64sqrt` that scalar `l.fdiv` / `l.fsqrt` use (so every lane is bit-identical to the scalar op).
pub fn xaire_simd_fdiv_sqrt_loop(op: String, xs: XaaeAnyList, ys: XaaeAnyList, acc: XaaeAnyList) -> XaaeAnyList {
    if (xs.is_none() || ys.is_none()) {
        reverse(acc)
    } else {
        let a = xaire_simd_lane_to_f64("f64", head(xs));
        let r = (if (op == "v.div") { (a / xaire_simd_lane_to_f64("f64", head(ys))) } else { f64sqrt(a) });
        xaire_simd_fdiv_sqrt_loop(op, tail(xs), tail(ys), cons(xaire_simd_f64_to_lane("f64", r), acc))
    }
}

/// Applies bitwise `v.or`/`v.and`/`v.xor` lane-wise on integer or raw float bit patterns.
pub fn xaire_simd_bit_loop(op: Val, ety: Val, xs: Val, ys: Val, acc: Val) -> Val {
    if (xs.is_none() || ys.is_none()) {
        reverse(acc)
    } else {
        let k = (if (op == "v.and") { 0 } else { (if (op == "v.or") { 1 } else { 2 }) });
        let r = if ((ety == "f64") || (ety == "f32")) {
            xaire_u64_binop(head(xs), head(ys), k)
        } else {
            {
                let w = xaire_type_bits(ety);
                xaire_int_wrap(xaire_u64_binop(xaire_uwrap(head(xs), w), xaire_uwrap(head(ys), w), k), w)
            }
        };
        xaire_simd_bit_loop(op, ety, tail(xs), tail(ys), cons(r, acc))
    }
}

/// Widens the n low lanes for `v.widen`: f32 bit patterns to f64 bit patterns, i32 lanes (already sign-wrapped) to i64.
pub fn xaire_simd_widen_loop(sety: Val, dety: Val, xs: Val, n: Val, acc: Val) -> Val {
    if ((n <= 0) || xs.is_none()) {
        reverse(acc)
    } else {
        xaire_simd_widen_loop(sety, dety, tail(xs), (n - 1), cons(
            if (dety == "f64") {
                xaire_simd_f64_to_lane("f64", xaire_simd_lane_to_f64(sety, head(xs)))
            } else {
                head(xs)
            },
            acc
        ))
    }
}

/// Drops the first k lanes of a lane list.
pub fn xaire_simd_drop(xs: Val, k: Val) -> Val {
    if ((k <= 0) || xs.is_none()) {
        xs
    } else {
        xaire_simd_drop(tail(xs), (k - 1))
    }
}

/// Takes the first n lanes of a lane list.
pub fn xaire_simd_take(xs: Val, n: Val, acc: Val) -> Val {
    if ((n <= 0) || xs.is_none()) {
        reverse(acc)
    } else {
        xaire_simd_take(tail(xs), (n - 1), cons(head(xs), acc))
    }
}

/// Applies `xaire-simd-lane-fma` element-wise across three SIMD lane lists for `v.fma`.
pub fn xaire_simd_map3(ety: String, xs: XaaeAnyList, ys: XaaeAnyList, zs: XaaeAnyList, acc: XaaeAnyList) -> XaaeAnyList {
    if (xs.is_none() || ys.is_none() || zs.is_none()) {
        reverse(acc)
    } else {
        xaire_simd_map3(ety, tail(xs), tail(ys), tail(zs), cons(xaire_simd_lane_fma(ety, head(xs), head(ys), head(zs)), acc))
    }
}

/// Builds a lane list of length n filled with a single broadcast scalar value.
pub fn xaire_simd_bcast_loop<A>(n: i64, v: A, acc: Vec<A>) -> Vec<A> {
    if (n <= 0) {
        acc
    } else {
        xaire_simd_bcast_loop((n - 1), v, cons(v, acc))
    }
}

/// Loads n contiguous little-endian SIMD lanes from virtual memory (keeping float lanes as raw bits).
pub fn xaire_simd_load_loop(mem: XaaeMemMap, addr: Val, ety: String, eb: i64, i: i64, n: i64, acc: XaaeAnyList) -> XaaeAnyList {
    if (i >= n) {
        reverse(acc)
    } else {
        let raw = (if (ety == "f64") { xaire_read_bytes_le_loop(mem, (addr + (i * eb)), 0, 8, 0) } else { (if (ety == "f32") { xaire_read_bytes_le_loop(mem, (addr + (i * eb)), 0, 4, 0) } else { xaire_unwrap_int(xaire_mem_load(mem, (addr + (i * eb)), ety)) }) });
        xaire_simd_load_loop(mem, addr, ety, eb, al_wrap((i + 1)), n, cons(raw, acc))
    }
}

/// Stores SIMD lane values contiguously into virtual memory in little-endian element order.
pub fn xaire_simd_store_loop(mem: XaaeMemMap, addr: Val, ety: String, eb: i64, elems: XaaeAnyList, i: i64) -> XaaeMemMap {
    if elems.is_none() {
        mem
    } else {
        let nm = (if (ety == "f64") { xaire_write_bytes_le_loop(mem, (addr + (i * eb)), head(elems), 0, 8) } else { (if (ety == "f32") { xaire_write_bytes_le_loop(mem, (addr + (i * eb)), head(elems), 0, 4) } else { xaire_mem_store(mem, (addr + (i * eb)), ety, xaire_mk_i64(head(elems))) }) });
        xaire_simd_store_loop(nm, addr, ety, eb, tail(elems), al_wrap((i + 1)))
    }
}

/// Packs the sign/MSB bit of each SIMD lane into an integer bitmask for `v.movemask`.
pub fn xaire_simd_movemask_loop(ety: String, elems: XaaeAnyList, bit: Val, acc: Val) -> Val {
    if elems.is_none() {
        acc
    } else {
        let el = head(elems);
        let msb = (if (ety == "f64") { (xaire_uwrap(el, 64) >= xaire_i64_half()) } else { (if (ety == "f32") { (xaire_uwrap(el, 32) >= 2147483648) } else { (xaire_int_wrap(el, xaire_type_bits(ety)) < 0) }) });
        xaire_simd_movemask_loop(ety, tail(elems), (bit * 2), (if al_truthy(&(msb)) { (acc + bit) } else { acc }))
    }
}

/// Verifies that a SIMD vector value matches an optional explicit `(vec ETY LANES)` type operand.
pub fn xaire_simd_vec_matches_mty_p(v0: XaaeAnyList, mty: Val) -> bool {
    (
        mty.is_none() ||
        (
            pairp(mty) &&
            (
                al_eq(head(mty), sym("vec")) &&
                ((nth(1, mty) == nth(1, v0)) && (nth(2, mty) == xaire_list_len(nth(2, v0))))
            )
        )
    )
}

/// Checks whether a horizontal `v.reduce` reduction operator is valid for integer or float lanes.
pub fn xaire_simd_reduce_op_ok_p(rop: String, is_fl: bool) -> bool {
    if ((rop == "add") || (rop == "mul") || (rop == "min") || (rop == "max")) {
        true
    } else if ((rop == "and") || (rop == "or") || (rop == "xor")) {
        (!al_truthy(&(is_fl)))
    } else {
        None
    }
}

/// Horizontally reduces SIMD lanes via add, mul, min, max, and, or, or xor for `v.reduce`.
/// Float add/mul accumulate in f64 (one final f32 rounding in the caller), and float min/max propagate NaN from any lane.
pub fn xaire_simd_reduce_loop(rop: String, ety: String, elems: XaaeAnyList, acc: Val) -> Val {
    if elems.is_none() {
        acc
    } else {
        let raw = head(elems);
        let is_fl = ((ety == "f64") || (ety == "f32"));
        let x = (if al_truthy(&(is_fl)) { xaire_simd_lane_to_f64(ety, raw) } else { raw });
        let nxt = (if (rop == "mul") { (if al_truthy(&(is_fl)) { (acc * x) } else { xaire_int_wrap((acc * x), xaire_type_bits(ety)) }) } else { (if (rop == "min") { (if al_truthy(&(is_fl)) { (if (!(acc == acc)) { acc } else { (if (!(x == x)) { x } else { (if (x < acc) { x } else { acc }) }) }) } else { (if (x < acc) { x } else { acc }) }) } else { (if (rop == "max") { (if al_truthy(&(is_fl)) { (if (!(acc == acc)) { acc } else { (if (!(x == x)) { x } else { (if (x > acc) { x } else { acc }) }) }) } else { (if (x > acc) { x } else { acc }) }) } else { (if (rop == "and") { xaire_int_wrap(xaire_u64_and(acc, x), xaire_type_bits(ety)) } else { (if (rop == "or") { xaire_int_wrap(xaire_u64_or(acc, x), xaire_type_bits(ety)) } else { (if (rop == "xor") { xaire_int_wrap(xaire_u64_xor(acc, x), xaire_type_bits(ety)) } else { (if al_truthy(&(is_fl)) { (acc + x) } else { xaire_int_wrap((acc + x), xaire_type_bits(ety)) }) }) }) }) }) }) });
        xaire_simd_reduce_loop(rop, ety, tail(elems), nxt)
    }
}

/// Models baseline x86-64 ISA capabilities reported by `l.cpu.has` (avx2, fma, the vectorizer's `avx2-fma` select, sse2,
/// sse4.2, lzcnt, tzcnt, popcnt, bmi1/2).
pub fn xaire_cpu_has_p(feat: String) -> bool {
    let f = string_downcase(feat);
    (
        (f == "avx2") ||
        (
            (f == "fma") ||
            (
                (f == "avx2-fma") ||
                (
                    (f == "sse2") ||
                    (
                        (f == "sse4.2") ||
                        ((f == "lzcnt") || ((f == "tzcnt") || ((f == "popcnt") || ((f == "bmi1") || (f == "bmi2")))))
                    )
                )
            )
        )
    )
}

/// Separates an optional leading `imm-type` operand from the remaining instruction operands.
pub fn xaire_extract_mty_and_rest(args: XaaeAnyList, default_ty: Val) -> (Val, XaaeAnyList) {
    if (pairp(args) && al_eq(head(head(args)), sym("imm-type"))) {
        cons(nth(1, head(args)), tail(args))
    } else {
        cons(default_ty, args)
    }
}

/// Performs width- and representation-exact equality comparison for atomic `l.cas` (bitwise for floats, width-masked for ints).
pub fn xaire_cas_eq_p(mty: Val, cur: Val, expv: Val) -> bool {
    if (mty == "val") {
        if (al_truthy(&(xaire_tag_head_p(cur, sym("xaire-href")))) &&
            al_truthy(&(xaire_tag_head_p(expv, sym("xaire-href"))))) {
            ((nth(1, cur) == nth(1, expv)) && (nth(2, cur) == nth(2, expv)))
        } else {
            al_eq(cur, expv)
        }
    } else if (mty == "f64") {
        let fc = xaire_unwrap_f64(cur);
        let fe = xaire_unwrap_f64(expv);
        (f64p(fc) && (f64p(fe) && (xaire_f64_to_bits(fc) == xaire_f64_to_bits(fe))))
    } else if (mty == "f32") {
        let fc = xaire_unwrap_f64(cur);
        let fe = xaire_unwrap_f64(expv);
        (f64p(fc) && (f64p(fe) && (xaire_f64_to_bits32(fc) == xaire_f64_to_bits32(fe))))
    } else if (mty == "b1") {
        (xaire_b1_true_p(cur) == xaire_b1_true_p(expv))
    } else {
        let w = xaire_type_bits(mty);
        let ic = xaire_unwrap_int(cur);
        let ie = xaire_unwrap_int(expv);
        (numberp(ic) && (numberp(ie) && (xaire_uwrap(ic, w) == xaire_uwrap(ie, w))))
    }
}

/// Binds instruction result values `rvals` to `dsts`, checks facts, and advances the interpreter PC by 1.
// local
fn xaire_finish_vals(st: XaaeState, dsts: XaaeAnyList, rvals: XaaeAnyList, facts: XaaeAnyList) -> Val {
    let fn_ = xaire_st_fn(st);
    xaire_ok_star_(
        (nenv(
            xaire_bind_dsts_loop(
                dsts,
                rvals,
                xaire_st_env(st),
                facts,
                xaire_st_chkf(st),
                xaire_st_dgen(st),
                xaire_st_mem(st),
                al_at(fn_, 1)
            )
        ))(),
        (true, xaire_st_with_pc(st, fn_, xaire_st_blk(st), al_wrap((xaire_st_pc(st) + 1)), nenv))
    )
}

/// Binds a single instruction result value `res` to `dsts`, checks facts, and advances the interpreter PC by 1.
// local
fn xaire_finish1(st: XaaeState, dsts: XaaeAnyList, res: Val, facts: XaaeAnyList) -> Val {
    xaire_finish_vals(st, dsts, vec![res], facts)
}

/// Binds instruction results against updated memory `nm` and commits the new memory/heap/TC/fuel state.
// local
fn xaire_finish_mem(st: XaaeState, dsts: XaaeAnyList, rvals: XaaeAnyList, facts: XaaeAnyList, agen: XaaeIntMap, nm: XaaeMemMap, hp: i64, tc: XaaeMemMap, fcost: i64, asize: XaaeIntMap) -> Val {
    let fn_ = xaire_st_fn(st);
    xaire_ok_star_(
        (nenv(
            xaire_bind_dsts_loop(
                dsts,
                rvals,
                xaire_st_env(st),
                facts,
                xaire_st_chkf(st),
                xaire_st_dgen(st),
                nm,
                al_at(fn_, 1)
            )
        ))(),
        (true, xaire_st_with_mem(st, al_wrap((xaire_st_pc(st) + 1)), nenv, agen, nm, hp, tc, fcost, asize))
    )
}

/// Resolves a base pointer and byte offset into a live effective address, optionally enforcing atomic alignment `align-w`.
// local
fn xaire_resolve_mem_addr(base_v: Val, off_v: Val, op: String, dgen: XaaeGenSet, agen: XaaeIntMap, align_w: Val) -> Val {
    xaire_ok_star_(
        (baddr(xaire_base_addr(base_v, dgen, agen)))(
            off(xaire_req_int(off_v, op)),
            eff(xaire_check_addr_live((baddr + off), dgen, agen))
        ),
        if (al_truthy(&(align_w)) && (!(al_mod(eff, align_w) == 0))) {
            xaire_trap("bounds", concat(op, ": unaligned atomic access"))
        } else {
            (true, eff)
        }
    )
}

/// Binds the operands, destination type and interpreter state fields shared by the AIR-L memory
/// handlers `xaire-eval-l-mem` and `xaire-eval-l-mem-atomic` (expects `inst` and `st` in scope).
// macro
pub fn xaire_with_lmem_ctx(body: Val) -> Val {
    vec![sym("let*"), vec![vec![sym("op"), vec![sym("nth"), 2, sym("inst")]], vec![sym("args"), vec![sym("nth"), 3, sym("inst")]], vec![sym("dsts"), vec![sym("nth"), 1, sym("inst")]], vec![sym("facts"), vec![sym("nth"), 4, sym("inst")]], vec![sym("d0ty"), vec![sym("if"), vec![sym("pairp"), sym("dsts")], vec![sym("nth"), 1, vec![sym("car"), sym("dsts")]], "i64"]], vec![sym("fn"), vec![sym("xaire-st-fn"), sym("st")]], vec![sym("pc"), vec![sym("xaire-st-pc"), sym("st")]], vec![sym("env"), vec![sym("xaire-st-env"), sym("st")]], vec![sym("vt"), vec![sym("at"), sym("fn"), 6]], vec![sym("dgen"), vec![sym("xaire-st-dgen"), sym("st")]], vec![sym("agen"), vec![sym("xaire-st-agen"), sym("st")]], vec![sym("asize"), vec![sym("xaire-st-asize"), sym("st")]], vec![sym("mem"), vec![sym("xaire-st-mem"), sym("st")]], vec![sym("hp"), vec![sym("xaire-st-hp"), sym("st")]], vec![sym("tc"), vec![sym("xaire-st-tc"), sym("st")]], vec![sym("mdata"), vec![sym("xaire-st-data"), sym("st")]]], unquote_splicing(body)]
}

/// Executes AIR-L heap allocation, tagging, `l.addr` and plain/atomic loads and stores (incl. indexed),
/// delegating atomics, memcpy/memset and TC slot ops to `xaire-eval-l-mem-atomic`.
pub fn xaire_eval_l_mem(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_lmem_ctx({
        match op {
            "l.alloc" | "l.alloc.fill" => {
                let need = (if (op == "l.alloc.fill") { 3 } else { 2 });
                if (xaire_list_len(args) < need) {
                    xaire_trap("arity", concat(op, " missing args"))
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(args, env, mdata, vt)))(
                            sz(xaire_req_int(nth(0, vals), op)),
                            hdr(xaire_req_int(nth(1, vals), op))
                        ),
                        if (sz < 0) {
                            xaire_trap("bounds", "l.alloc negative size")
                        } else {
                            {
                                let asz = {
                                    let a = (al_div((sz + 7), 8) * 8);
                                    if (a < 8) {
                                        8
                                    } else {
                                        a
                                    }
                                };
                                let fcost = (if (op == "l.alloc.fill") { (1 + al_div(asz, 8)) } else { 1 });
                                if ((xaire_st_fuel(st) - fcost) < 0) {
                                    xaire_trap("fuel", concat(op, " fuel limit exhausted"))
                                } else {
                                    let base = hp;
                                    let m1 = xaire_mem_store(mem, base, "i64", xaire_mk_i64(hdr));
                                    let m2 = if (op == "l.alloc.fill") {
                                        xaire_alloc_fill_loop(m1, base, 8, asz, nth(2, vals))
                                    } else {
                                        m1
                                    };
                                    let agen1 = if xaire_st_astk(st).is_none() {
                                        agen
                                    } else {
                                        xaire_record_alloc_gen(agen, base, 0, asz, head(head(xaire_st_astk(st))))
                                    };
                                    xaire_finish_mem(st, dsts, vec![xaire_mk_ptr(base)], facts, agen1, m2, (hp + asz), tc, fcost, map_put(asize, base, asz))
                                }
                            }
                        }
                    )
                }
            }
            "l.tag" => {
                xaire_req_min_arity(
                    2,
                    "l.tag",
                    args,
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(args, env, mdata, vt)))(addr(xaire_base_addr(nth(0, vals), dgen, agen))),
                        {
                            let tg = xaire_unwrap_int(nth(1, vals));
                            if (tg.is_none() || (tg < 0) || (tg > 7)) {
                                xaire_trap("bounds", "l.tag invalid tag")
                            } else {
                                xaire_finish1(st, dsts, xaire_mk_href(addr, tg), facts)
                            }
                        }
                    )
                )
            }
            "l.addr" => {
                xaire_req_min_arity(
                    1,
                    "l.addr",
                    args,
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(args, env, mdata, vt)))(dv(xaire_deref(nth(0, vals), dgen))),
                        {
                            let addr = (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) { nth(1, dv) } else { (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-ptr")))) { {
                                let p = nth(1, dv);
                                (p - al_mod(p, 8))
                            } } else { (if dv.is_none() { 0 } else { (if al_truthy(&(xaire_fixnum_p(dv))) { xaire_uwrap((dv * 8), 64) } else { 0 }) }) }) });
                            xaire_finish1(st, dsts, xaire_mk_ptr(addr), facts)
                        }
                    )
                )
            }
            "l.load" | "l.load.imm" | "l.load.vol" | "l.load.acq" | "l.load.sc" => {
                let mr = xaire_extract_mty_and_rest(args, d0ty);
                let mty = head(mr);
                let rem = tail(mr);
                if (xaire_list_len(rem) < 2) {
                    xaire_trap("arity", concat(op, " expects base and off"))
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(rem, env, mdata, vt)))(off(xaire_req_int(nth(1, vals), op))),
                        {
                            let (okh, hres) = xaire_host_load_shortcut(op, mty, nth(0, vals), off, dgen);
                            if al_eq(okh, sym("err")) {
                                (None, hres)
                            } else if (!okh.is_none()) {
                                xaire_finish1(st, dsts, hres, facts)
                            } else {
                                let is_atom = ((op == "l.load.acq") || (op == "l.load.sc"));
                                xaire_ok_star_(
                                    (baddr(xaire_base_addr(nth(0, vals), dgen, agen)))(eff(xaire_check_addr_live((baddr + off), dgen, agen))),
                                    if (al_truthy(&(is_atom)) && (!(al_mod(eff, xaire_type_bytes(mty)) == 0))) {
                                        xaire_trap("bounds", concat(op, ": unaligned atomic access"))
                                    } else {
                                        xaire_finish1(st, dsts, xaire_mem_load(mem, eff, mty), facts)
                                    }
                                )
                            }
                        }
                    )
                }
            }
            "l.store" | "l.store.vol" | "l.store.rel" | "l.store.sc" | "l.store.wb" => {
                let mr = xaire_extract_mty_and_rest(args, (if (op == "l.store.wb") { "val" } else { None }));
                let mty0 = head(mr);
                let rem = tail(mr);
                if (xaire_list_len(rem) < 3) {
                    xaire_trap("arity", concat(op, " expects base, off, val"))
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
                        {
                            let mty = (if mty0.is_none() { xaire_op_val_type(nth(2, rem), vt) } else { mty0 });
                            let align_w = (if ((op == "l.store.rel") || (op == "l.store.sc")) { xaire_type_bytes(mty) } else { None });
                            xaire_ok_star_(
                                (eff(xaire_resolve_mem_addr(nth(0, vals), nth(1, vals), op, dgen, agen, align_w)))(nm(xaire_mem_store_safe(mem, eff, mty, nth(2, vals), op))),
                                (true, xaire_st_with_mem(st, al_wrap((pc + 1)), env, agen, nm, hp, tc, 1, asize))
                            )
                        }
                    )
                }
            }
            "l.loadx" => {
                let mr = xaire_extract_mty_and_rest(args, d0ty);
                let mty = head(mr);
                let rem = tail(mr);
                if (xaire_list_len(rem) < 2) {
                    xaire_trap("arity", "l.loadx expects base and idx")
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(rem, env, mdata, vt)))(idx(xaire_req_int(nth(1, vals), op))),
                        {
                            let scale = (if (xaire_list_len(vals) >= 3) { xaire_unwrap_int(nth(2, vals)) } else { 8 });
                            let disp = (if (xaire_list_len(vals) >= 4) { xaire_unwrap_int(nth(3, vals)) } else { 0 });
                            if (scale.is_none() || disp.is_none()) {
                                xaire_trap("type", "l.loadx scale/disp must be integer")
                            } else {
                                let (okh, hres) = xaire_host_loadx_shortcut(nth(0, vals), idx, scale, disp, mty, dgen);
                                if al_eq(okh, sym("err")) {
                                    (None, hres)
                                } else if (!okh.is_none()) {
                                    xaire_finish1(st, dsts, hres, facts)
                                } else {
                                    xaire_ok_star_(
                                        (baddr(xaire_base_addr(nth(0, vals), dgen, agen)))(eff(xaire_check_addr_live((baddr + ((idx * scale) + disp)), dgen, agen))),
                                        xaire_finish1(st, dsts, xaire_mem_load(mem, eff, mty), facts)
                                    )
                                }
                            }
                        }
                    )
                }
            }
            "l.storex" => {
                let mr = xaire_extract_mty_and_rest(args, None);
                let mty0 = head(mr);
                let rem = tail(mr);
                if (xaire_list_len(rem) < 3) {
                    xaire_trap("arity", "l.storex expects base, idx, val")
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(rem, env, mdata, vt)))(
                            baddr(xaire_base_addr(nth(0, vals), dgen, agen)),
                            idx(xaire_req_int(nth(1, vals), op))
                        ),
                        {
                            let nvals = xaire_list_len(vals);
                            let scale = (if (nvals >= 4) { xaire_unwrap_int(nth(2, vals)) } else { 8 });
                            let disp = (if (nvals >= 5) { xaire_unwrap_int(nth(3, vals)) } else { 0 });
                            let sval = head(reverse(vals));
                            let mty = (if mty0.is_none() { xaire_op_val_type(head(reverse(rem)), vt) } else { mty0 });
                            if (scale.is_none() || disp.is_none()) {
                                xaire_trap("type", "l.storex scale/disp must be integer")
                            } else {
                                xaire_ok_star_(
                                    (eff(xaire_check_addr_live((baddr + ((idx * scale) + disp)), dgen, agen)))(nm(xaire_mem_store_safe(mem, eff, mty, sval, op))),
                                    (true, xaire_st_with_mem(st, al_wrap((pc + 1)), env, agen, nm, hp, tc, 1, asize))
                                )
                            }
                        }
                    )
                }
            }
            _ => {
                xaire_eval_l_mem_atomic(inst, st)
            }
        }
    })
}

/// Executes AIR-L atomics (`l.cas`, `l.xchg`, `l.xadd`), fuel-charged `l.memcpy`/`l.memset`,
/// and TC slot `l.tc.load`/`l.tc.store`, trapping on any other memory op.
// local
fn xaire_eval_l_mem_atomic(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_lmem_ctx({
        match op {
            "l.cas" => {
                let mr = xaire_extract_mty_and_rest(args, d0ty);
                let mty = head(mr);
                let rem = tail(mr);
                if (xaire_list_len(rem) < 4) {
                    xaire_trap("arity", "l.cas expects base, off, old, new")
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(rem, env, mdata, vt)))(eff(xaire_resolve_mem_addr(nth(0, vals), nth(1, vals), op, dgen, agen, xaire_type_bytes(mty)))),
                        {
                            let cur = xaire_mem_load(mem, eff, mty);
                            let eqp = xaire_cas_eq_p(mty, cur, nth(2, vals));
                            xaire_ok_star_(
                                (nm(
                                    if al_truthy(&(eqp)) {
                                        xaire_mem_store_safe(mem, eff, mty, nth(3, vals), op)
                                    } else {
                                        (true, mem)
                                    }
                                ))(),
                                {
                                    let res = (if (xaire_list_len(dsts) == 2) { vec![cur, xaire_mk_b1(eqp)] } else { vec![cur] });
                                    xaire_finish_mem(st, dsts, res, facts, agen, nm, hp, tc, 1, asize)
                                }
                            )
                        }
                    )
                }
            }
            "l.xchg" | "l.xadd" => {
                let mr = xaire_extract_mty_and_rest(args, d0ty);
                let mty = head(mr);
                let rem = tail(mr);
                if (xaire_list_len(rem) < 3) {
                    xaire_trap("arity", concat(op, " expects base, off, val"))
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(rem, env, mdata, vt)))(eff(xaire_resolve_mem_addr(nth(0, vals), nth(1, vals), op, dgen, agen, xaire_type_bytes(mty)))),
                        {
                            let cur = xaire_mem_load(mem, eff, mty);
                            let arg = nth(2, vals);
                            xaire_ok_star_(
                                (newv(
                                    if (op == "l.xchg") {
                                        (true, arg)
                                    } else {
                                        xaire_ok_star_(
                                            (ia(xaire_req_int(arg, op)))(),
                                            {
                                                let ic = xaire_unwrap_int(cur);
                                                (true, xaire_mk_int_typed(((if numberp(ic) { ic } else { 0 }) + ia), mty))
                                            }
                                        )
                                    }
                                ))(nm(xaire_mem_store_safe(mem, eff, mty, newv, op))),
                                xaire_finish_mem(st, dsts, vec![cur], facts, agen, nm, hp, tc, 1, asize)
                            )
                        }
                    )
                }
            }
            "l.memcpy" | "l.memset" => {
                xaire_req_min_arity(
                    3,
                    op,
                    args,
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(args, env, mdata, vt)))(
                            daddr(xaire_base_addr(nth(0, vals), dgen, agen)),
                            arg1(
                                if (op == "l.memcpy") {
                                    xaire_base_addr(nth(1, vals), dgen, agen)
                                } else {
                                    xaire_req_int(nth(1, vals), op)
                                }
                            ),
                            n(xaire_req_int(nth(2, vals), op))
                        ),
                        (if (n < 0) { xaire_trap("bounds", concat(op, " negative length")) } else { (if ((xaire_st_fuel(st) - (1 + n)) < 0) { xaire_trap("fuel", concat(op, " fuel limit exhausted")) } else { {
                            let nm = if (op == "l.memcpy") {
                                xaire_memcpy(mem, daddr, arg1, n)
                            } else {
                                xaire_memset_loop(mem, daddr, arg1, 0, n)
                            };
                            (true, xaire_st_with_mem(st, al_wrap((pc + 1)), env, agen, nm, hp, tc, (1 + n), asize))
                        } }) })
                    )
                )
            }
            "l.tc.load" => {
                let mr = xaire_extract_mty_and_rest(args, d0ty);
                let mty = head(mr);
                let rem = tail(mr);
                let nrem = xaire_list_len(rem);
                let sname = (if (pairp(rem) && pairp(head(rem))) { nth(1, head(rem)) } else { "" });
                let sinfo = xaire_tc_slot_info(sname);
                let qw = xaire_tc_slot_qwords(sname);
                if sinfo.is_none() {
                    xaire_trap("user", concat("unknown TC slot: ", sname))
                } else if ((!(nrem == 1)) && (!(nrem == 2))) {
                    xaire_trap("arity", "l.tc.load expects slot [idx]")
                } else {
                    xaire_ok_star_(
                        (ivals(xaire_eval_ops(tail(rem), env, mdata, vt)))(idx((if pairp(ivals) { xaire_req_int(head(ivals), op) } else { (true, 0) }))),
                        if (pairp(ivals) && ((idx < 0) || (idx >= qw))) {
                            xaire_trap("bounds", concat("l.tc.load index out of bounds for ", sname))
                        } else {
                            {
                                let raw_v = tc.get((nth(0, sinfo) + (idx * 8)));
                                let res = (if (!raw_v.is_none()) { raw_v } else { (if al_truthy(&(nth(1, sinfo))) { None } else { (if (mty == "val") { None } else { (if (mty == "ptr") { xaire_mk_ptr(0) } else { (if (mty == "f64") { xaire_mk_f64(f64(0)) } else { xaire_mk_i64(0) }) }) }) }) });
                                xaire_finish1(st, dsts, res, facts)
                            }
                        }
                    )
                }
            }
            "l.tc.store" => {
                let mr = xaire_extract_mty_and_rest(args, None);
                let rem = tail(mr);
                let sname = (if (pairp(rem) && pairp(head(rem))) { nth(1, head(rem)) } else { "" });
                let sinfo = xaire_tc_slot_info(sname);
                let qw = xaire_tc_slot_qwords(sname);
                if sinfo.is_none() {
                    xaire_trap("user", concat("unknown TC slot: ", sname))
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(tail(rem), env, mdata, vt)))(),
                        {
                            let nvals = xaire_list_len(vals);
                            if ((nvals < 1) || (nvals > 2)) {
                                xaire_trap("arity", "l.tc.store expects slot [idx] val")
                            } else {
                                xaire_ok_star_(
                                    (idx((if (nvals == 2) { xaire_req_int(nth(0, vals), op) } else { (true, 0) })))(),
                                    if ((nvals == 2) && ((idx < 0) || (idx >= qw))) {
                                        xaire_trap("bounds", concat("l.tc.store index out of bounds for ", sname))
                                    } else {
                                        {
                                            let sv = (if (nvals == 2) { nth(1, vals) } else { nth(0, vals) });
                                            let ntc = map_put(tc, (nth(0, sinfo) + (idx * 8)), sv);
                                            (true, xaire_st_with_mem(st, al_wrap((pc + 1)), env, agen, mem, hp, ntc, 1, asize))
                                        }
                                    }
                                )
                            }
                        }
                    )
                }
            }
            _ => {
                xaire_trap("user", concat("unhandled mem op ", op))
            }
        }
    })
}

/// Initializes payload slots (from offset 8 to limit) of an `l.alloc.fill` allocation with a repeated fill value.
pub fn xaire_alloc_fill_loop(mem: XaaeMemMap, base: Val, off: Val, limit: Val, v: Val) -> XaaeMemMap {
    if (off >= limit) {
        mem
    } else {
        xaire_alloc_fill_loop(xaire_mem_store(mem, (base + off), "val", v), base, (off + 8), limit, v)
    }
}

/// Binds the operands, destination type and interpreter state fields shared by the AIR-L SIMD
/// handlers `xaire-eval-simd` and `xaire-eval-simd-lanes` (expects `inst` and `st` in scope).
// macro
pub fn xaire_with_simd_ctx(body: Val) -> Val {
    vec![sym("let*"), vec![vec![sym("op"), vec![sym("nth"), 2, sym("inst")]], vec![sym("args"), vec![sym("nth"), 3, sym("inst")]], vec![sym("dsts"), vec![sym("nth"), 1, sym("inst")]], vec![sym("facts"), vec![sym("nth"), 4, sym("inst")]], vec![sym("d0ty"), vec![sym("if"), vec![sym("pairp"), sym("dsts")], vec![sym("nth"), 1, vec![sym("car"), sym("dsts")]], None]], vec![sym("fn"), vec![sym("xaire-st-fn"), sym("st")]], vec![sym("blk"), vec![sym("xaire-st-blk"), sym("st")]], vec![sym("pc"), vec![sym("xaire-st-pc"), sym("st")]], vec![sym("env"), vec![sym("xaire-st-env"), sym("st")]], vec![sym("vt"), vec![sym("at"), sym("fn"), 6]], vec![sym("dgen"), vec![sym("xaire-st-dgen"), sym("st")]], vec![sym("agen"), vec![sym("xaire-st-agen"), sym("st")]], vec![sym("mem"), vec![sym("xaire-st-mem"), sym("st")]], vec![sym("mdata"), vec![sym("xaire-st-data"), sym("st")]]], unquote_splicing(body)]
}

/// Sum a group of signed products exactly so the caller can wrap once at the specified output width.
// local
fn xaire_sdot_sum(xs: Val, ys: Val, count: Val, acc: Val) -> Val {
    if (count == 0) {
        acc
    } else {
        xaire_sdot_sum(tail(xs), tail(ys), al_wrap((count - 1)), (acc + (head(xs) * head(ys))))
    }
}

/// Walk the disjoint groups and accumulate modulo 2^32 in each output lane.
// local
fn xaire_sdot_lanes(cs: Val, xs: Val, ys: Val, count: Val, out: Val) -> Val {
    if cs.is_none() {
        reverse(out)
    } else {
        xaire_sdot_lanes(tail(cs), xaire_simd_drop(xs, count), xaire_simd_drop(ys, count), count, cons(xaire_int_wrap(xaire_sdot_sum(xs, ys, count, head(cs)), 32), out))
    }
}

/// Check operand lane kinds and widths before interpreting the signed-dot groups.
// local
fn xaire_sdot(cs: Val, xs: Val, ys: Val) -> Val {
    let ety = nth(1, xs);
    let count = (if (ety == "i8") { 4 } else { (if (ety == "i16") { 2 } else { 0 }) });
    if ((count > 0) &&
        al_truthy(&(xaire_tag_head_p(cs, sym("xaire-vec")))) &&
        al_truthy(&(xaire_tag_head_p(xs, sym("xaire-vec")))) &&
        al_truthy(&(xaire_tag_head_p(ys, sym("xaire-vec")))) &&
        (nth(1, cs) == "i32") &&
        (nth(1, ys) == ety) &&
        (xaire_list_len(nth(2, cs)) == 4) &&
        (xaire_list_len(nth(2, xs)) == al_wrap((count * 4))) &&
        (xaire_list_len(nth(2, ys)) == al_wrap((count * 4)))) {
        (true, xaire_mk_vec("i32", xaire_sdot_lanes(nth(2, cs), nth(2, xs), nth(2, ys), count, None)))
    } else {
        xaire_trap("type", "v.sdot expects i32x4 and matching i8x16 or i16x8 operands")
    }
}

/// Convert raw lane bits directly so host float conversion cannot alter a NaN payload.
// local
fn xaire_f16_lanes(widen: bool, xs: Vec<Val>, n: i64, out: Vec<Val>) -> Vec<Val> {
    if (n == 0) {
        reverse(out)
    } else {
        let bits = if al_truthy(&(widen)) {
            xaire_f16_widen_bits(head(xs))
        } else {
            xaire_int_wrap(xaire_f16_narrow_bits(head(xs)), 16)
        };
        xaire_f16_lanes(widen, tail(xs), al_wrap((n - 1)), cons(bits, out))
    }
}

/// Interpret both vector conversion shapes and reject invalid half selectors or lane types.
// local
fn xaire_eval_v_f16(op: String, args: XaaeAnyList, env: Val, mdata: Val, vt: Val) -> Val {
    xaire_req_min_arity(
        2,
        op,
        args,
        xaire_ok_star_(
            (xs(xaire_eval_ops(args, env, mdata, vt)))(),
            {
                let lo = nth(0, xs);
                let hi = nth(1, xs);
                if (op == "v.f16.widen") {
                    xaire_ok_star_(
                        (half(xaire_req_int(hi, op)))(),
                        if (al_truthy(&(xaire_tag_head_p(lo, sym("xaire-vec")))) &&
                                al_truthy(&(xaire_simd_vec_matches_mty_p(lo, vec![sym("vec"), "i16", 8]))) &&
                                ((half == 0) || (half == 1))) {
                            (true, xaire_mk_vec("f32", xaire_f16_lanes(true, xaire_simd_drop(nth(2, lo), (half * 4)), 4, None)))
                        } else {
                            xaire_trap("type", "v.f16.widen expects i16x8 and a half selector (0 or 1)")
                        }
                    )
                } else if (al_truthy(&(xaire_tag_head_p(lo, sym("xaire-vec")))) &&
                    al_truthy(&(xaire_tag_head_p(hi, sym("xaire-vec")))) &&
                    al_truthy(&(xaire_simd_vec_matches_mty_p(lo, vec![sym("vec"), "f32", 4]))) &&
                    al_truthy(&(xaire_simd_vec_matches_mty_p(hi, vec![sym("vec"), "f32", 4])))) {
                    (true, xaire_mk_vec("i16", xaire_f16_lanes(None, append(nth(2, lo), nth(2, hi)), 8, None)))
                } else {
                    xaire_trap("type", "v.f16.narrow expects two f32x4 vectors")
                }
            }
        )
    )
}

/// Executes AIR-L SIMD memory, elementwise, fused and dot operations, delegating lane operations to
/// `xaire-eval-simd-lanes`.
pub fn xaire_eval_simd(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_simd_ctx({
        match op {
            "v.load" => {
                let mr = xaire_extract_mty_and_rest(args, d0ty);
                let vty = head(mr);
                let rem = tail(mr);
                if ((!(pairp(vty) && al_eq(head(vty), sym("vec")))) || (xaire_list_len(rem) < 2)) {
                    xaire_trap("type", "v.load invalid vector type or args")
                } else {
                    let ety = nth(1, vty);
                    let lanes = nth(2, vty);
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(rem, env, mdata, vt)))(eff(xaire_resolve_mem_addr(nth(0, vals), nth(1, vals), op, dgen, agen, None))),
                        xaire_finish1(st, dsts, xaire_mk_vec(ety, xaire_simd_load_loop(mem, eff, ety, xaire_type_bytes(ety), 0, lanes, None)), facts)
                    )
                }
            }
            "v.store" => {
                let mr = xaire_extract_mty_and_rest(args, None);
                let rem = tail(mr);
                if (xaire_list_len(rem) < 3) {
                    xaire_trap("arity", "v.store expects base, off, vec")
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
                        {
                            let vv = nth(2, vals);
                            if (!(al_truthy(&(xaire_tag_head_p(vv, sym("xaire-vec")))))) {
                                xaire_trap("type", "v.store expects vector value")
                            } else {
                                xaire_ok_star_(
                                    (eff(xaire_resolve_mem_addr(nth(0, vals), nth(1, vals), op, dgen, agen, None)))(),
                                    {
                                        let ety = nth(1, vv);
                                        let nm = xaire_simd_store_loop(mem, eff, ety, xaire_type_bytes(ety), nth(2, vv), 0);
                                        (true, xaire_st_with_mem(st, al_wrap((pc + 1)), env, agen, nm, st[11], st[12], 1, st[20]))
                                    }
                                )
                            }
                        }
                    )
                }
            }
            "v.broadcast" => {
                let mr = xaire_extract_mty_and_rest(args, d0ty);
                let vty = head(mr);
                let rem = tail(mr);
                if ((!(pairp(vty) && al_eq(head(vty), sym("vec")))) || (xaire_list_len(rem) < 1)) {
                    xaire_trap("type", "v.broadcast invalid vector type or args")
                } else {
                    let ety = nth(1, vty);
                    let lanes = nth(2, vty);
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(rem, env, mdata, vt)))(
                            sv(
                                if ((ety == "f64") || (ety == "f32")) {
                                    xaire_ok_star_(
                                        (fv(xaire_req_f64(nth(0, vals), op)))(),
                                        (true, xaire_simd_f64_to_lane(ety, (if (ety == "f32") { xaire_round_f32(fv) } else { fv })))
                                    )
                                } else {
                                    xaire_ok_star_(
                                        (iv(xaire_req_int(nth(0, vals), op)))(),
                                        (true, xaire_int_wrap(iv, xaire_type_bits(ety)))
                                    )
                                }
                            )
                        ),
                        xaire_finish1(st, dsts, xaire_mk_vec(ety, xaire_simd_bcast_loop(lanes, sv, None)), facts)
                    )
                }
            }
            "v.add" | "v.sub" | "v.mul" | "v.min" | "v.max" | "v.cmpeq" | "v.cmpgt" | "v.or" | "v.and" | "v.xor" => {
                if (xaire_list_len(args) < 2) {
                    xaire_trap("arity", concat(op, " expects 2 vectors"))
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(args, env, mdata, vt)))(),
                        {
                            let v0 = nth(0, vals);
                            let v1 = nth(1, vals);
                            if ((!(al_truthy(&(xaire_tag_head_p(v0, sym("xaire-vec")))))) ||
                                (!(al_truthy(&(xaire_tag_head_p(v1, sym("xaire-vec")))))) ||
                                (!(nth(1, v0) == nth(1, v1))) ||
                                (!(xaire_list_len(nth(2, v0)) == xaire_list_len(nth(2, v1))))) {
                                xaire_trap("type", concat(op, " expects matching xaire-vec operands"))
                            } else {
                                let ety = nth(1, v0);
                                let lanes = if ((op == "v.or") || (op == "v.and") || (op == "v.xor")) {
                                    xaire_simd_bit_loop(op, ety, nth(2, v0), nth(2, v1), None)
                                } else {
                                    xaire_simd_map2(op, ety, nth(2, v0), nth(2, v1), None)
                                };
                                xaire_finish1(st, dsts, xaire_mk_vec(ety, lanes), facts)
                            }
                        }
                    )
                }
            }
            "v.sdot" => {
                xaire_ok_star_(
                    (vs(xaire_eval_ops(args, env, mdata, vt)))(v(xaire_sdot(nth(0, vs), nth(1, vs), nth(2, vs)))),
                    xaire_finish1(st, dsts, v, facts)
                )
            }
            "v.fma" => {
                if (xaire_list_len(args) < 3) {
                    xaire_trap("arity", "v.fma expects 3 vectors")
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(args, env, mdata, vt)))(),
                        {
                            let v0 = nth(0, vals);
                            let v1 = nth(1, vals);
                            let v2 = nth(2, vals);
                            if ((!(al_truthy(&(xaire_tag_head_p(v0, sym("xaire-vec")))))) ||
                                (!(al_truthy(&(xaire_tag_head_p(v1, sym("xaire-vec")))))) ||
                                (!(al_truthy(&(xaire_tag_head_p(v2, sym("xaire-vec")))))) ||
                                (!(nth(1, v0) == nth(1, v1))) ||
                                (!(nth(1, v0) == nth(1, v2))) ||
                                (!(xaire_list_len(nth(2, v0)) == xaire_list_len(nth(2, v1)))) ||
                                (!(xaire_list_len(nth(2, v0)) == xaire_list_len(nth(2, v2))))) {
                                xaire_trap("type", "v.fma expects matching xaire-vec operands")
                            } else {
                                let ety = nth(1, v0);
                                xaire_finish1(st, dsts, xaire_mk_vec(ety, xaire_simd_map3(ety, nth(2, v0), nth(2, v1), nth(2, v2), None)), facts)
                            }
                        }
                    )
                }
            }
            "v.movemask" => {
                let has_ty = (pairp(args) && al_eq(head(head(args)), sym("imm-type")));
                let mty = (if al_truthy(&(has_ty)) { nth(1, head(args)) } else { None });
                let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
                if (!(xaire_list_len(rem) == 1)) {
                    xaire_trap("arity", "v.movemask expects exactly 1 vector")
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
                        {
                            let v0 = nth(0, vals);
                            if (!(al_truthy(&(xaire_tag_head_p(v0, sym("xaire-vec")))))) {
                                xaire_trap("type", "v.movemask expects xaire-vec")
                            } else if (!(al_truthy(&(xaire_simd_vec_matches_mty_p(v0, mty))))) {
                                xaire_trap("type", "v.movemask operand mismatches imm-type")
                            } else {
                                xaire_finish1(st, dsts, xaire_mk_i64(xaire_simd_movemask_loop(nth(1, v0), nth(2, v0), 1, 0)), facts)
                            }
                        }
                    )
                }
            }
            _ => {
                xaire_eval_simd_lanes(inst, st)
            }
        }
    })
}

/// Executes the lane-wise SIMD ops `v.div`, `v.sqrt` (f64 lanes only), `v.reduce`, `v.widen`, `v.extract` and the
/// no-op `v.zeroupper`, trapping on any other SIMD op.
// local
fn xaire_eval_simd_lanes(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_simd_ctx({
        match op {
            "v.f16.widen" | "v.f16.narrow" => {
                xaire_ok_star_((v(xaire_eval_v_f16(op, args, env, mdata, vt)))(), xaire_finish1(st, dsts, v, facts))
            }
            "v.div" | "v.sqrt" => {
                let n = (if (op == "v.div") { 2 } else { 1 });
                if (!(xaire_list_len(args) == n)) {
                    xaire_trap("arity", concat(op, (if (n == 2) { " expects 2 vectors" } else { " expects 1 vector" })))
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(args, env, mdata, vt)))(),
                        {
                            let v0 = nth(0, vals);
                            let v1 = nth(al_wrap((n - 1)), vals);
                            if ((!(al_truthy(&(xaire_tag_head_p(v0, sym("xaire-vec")))))) ||
                                (!(al_truthy(&(xaire_tag_head_p(v1, sym("xaire-vec")))))) ||
                                (!(nth(1, v0) == "f64")) ||
                                (!(nth(1, v1) == "f64")) ||
                                (!(xaire_list_len(nth(2, v0)) == xaire_list_len(nth(2, v1))))) {
                                xaire_trap("type", concat(op, " expects matching f64 xaire-vec operands"))
                            } else {
                                xaire_finish1(st, dsts, xaire_mk_vec("f64", xaire_simd_fdiv_sqrt_loop(op, nth(2, v0), nth(2, v1), None)), facts)
                            }
                        }
                    )
                }
            }
            "v.reduce" => {
                let has_rop = (pairp(args) && al_eq(head(head(args)), sym("imm-sym")));
                let rop = (if al_truthy(&(has_rop)) { string_downcase(nth(1, head(args))) } else { "add" });
                let rem0 = (if al_truthy(&(has_rop)) { tail(args) } else { args });
                let has_ty = (pairp(rem0) && al_eq(head(head(rem0)), sym("imm-type")));
                let mty = (if al_truthy(&(has_ty)) { nth(1, head(rem0)) } else { None });
                let rem = (if al_truthy(&(has_ty)) { tail(rem0) } else { rem0 });
                if (!(xaire_list_len(rem) == 1)) {
                    xaire_trap("arity", "v.reduce expects exactly 1 vector")
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
                        {
                            let v0 = nth(0, vals);
                            if ((!(al_truthy(&(xaire_tag_head_p(v0, sym("xaire-vec")))))) || (nth(2, v0)).is_none()) {
                                xaire_trap("type", "v.reduce expects non-empty xaire-vec")
                            } else if (!(al_truthy(&(xaire_simd_vec_matches_mty_p(v0, mty))))) {
                                xaire_trap("type", "v.reduce operand mismatches imm-type")
                            } else {
                                let ety = nth(1, v0);
                                let es = nth(2, v0);
                                let is_fl = ((ety == "f64") || (ety == "f32"));
                                if (!(al_truthy(&(xaire_simd_reduce_op_ok_p(rop, is_fl))))) {
                                    xaire_trap("type", concat("v.reduce invalid reduction op ", rop))
                                } else {
                                    let init = (if al_truthy(&(is_fl)) { xaire_simd_lane_to_f64(ety, head(es)) } else { head(es) });
                                    let red0 = xaire_simd_reduce_loop(rop, ety, tail(es), init);
                                    let red = (if (ety == "f32") { xaire_round_f32(red0) } else { red0 });
                                    let res = (if al_truthy(&(is_fl)) { xaire_mk_f64(red) } else { xaire_mk_int_typed(red, ety) });
                                    xaire_finish1(st, dsts, res, facts)
                                }
                            }
                        }
                    )
                }
            }
            "v.widen" => {
                let mr = xaire_extract_mty_and_rest(args, d0ty);
                let vty = head(mr);
                let rem = tail(mr);
                if ((!(pairp(vty) && al_eq(head(vty), sym("vec")))) || (!(xaire_list_len(rem) == 1))) {
                    xaire_trap("type", "v.widen invalid vector type or args")
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
                        {
                            let v0 = nth(0, vals);
                            if ((!(al_truthy(&(xaire_tag_head_p(v0, sym("xaire-vec")))))) ||
                                (xaire_list_len(nth(2, v0)) < nth(2, vty))) {
                                xaire_trap("type", "v.widen expects a xaire-vec with enough lanes")
                            } else {
                                let res = xaire_mk_vec(
                                    nth(1, vty),
                                    xaire_simd_widen_loop(nth(1, v0), nth(1, vty), nth(2, v0), nth(2, vty), None)
                                );
                                xaire_finish1(st, dsts, res, facts)
                            }
                        }
                    )
                }
            }
            "v.extract" => {
                let mr = xaire_extract_mty_and_rest(args, d0ty);
                let rty = head(mr);
                let rem = tail(mr);
                let k_op = (if (pairp(rem) && pairp(tail(rem))) { nth(1, rem) } else { None });
                let k = (if (pairp(k_op) && al_eq(head(k_op), sym("imm-i"))) { nth(1, k_op) } else { -1 });
                if (rty.is_none() || (k < 0) || (!(xaire_list_len(rem) == 2))) {
                    xaire_trap("type", "v.extract expects a type, a vector and an immediate index")
                } else {
                    xaire_ok_star_(
                        (vals(xaire_eval_ops_loop(vec![head(rem)], env, mdata, vt, None)))(),
                        {
                            let v0 = nth(0, vals);
                            let ety = (if al_truthy(&(xaire_tag_head_p(v0, sym("xaire-vec")))) { nth(1, v0) } else { None });
                            let es = (if ety.is_none() { None } else { nth(2, v0) });
                            let vec_p = (pairp(rty) && al_eq(head(rty), sym("vec")));
                            let m = (if al_truthy(&(vec_p)) { nth(2, rty) } else { 1 });
                            let first = (k * m);
                            if (ety.is_none() || ((first + m) > xaire_list_len(es))) {
                                xaire_trap("type", "v.extract lane or part out of range")
                            } else {
                                let part = xaire_simd_take(xaire_simd_drop(es, first), m, None);
                                let lane = head(part);
                                let res = (if al_truthy(&(vec_p)) { xaire_mk_vec(ety, part) } else { (if ((ety == "f64") || (ety == "f32")) { xaire_mk_f64(xaire_simd_lane_to_f64(ety, lane)) } else { xaire_mk_int_typed(lane, ety) }) });
                                xaire_finish1(st, dsts, res, facts)
                            }
                        }
                    )
                }
            }
            "v.zeroupper" => {
                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), env))
            }
            _ => {
                xaire_trap("user", concat("unknown simd op ", op))
            }
        }
    })
}

/// Allocates a fresh mutable register-file `!vec` (for `nregs <= 48`) with slot 0 = nil, slot 1 = slot-map, slots 2..n-1 = unbound.
// !unique: -> (!vec any)
pub fn xaire_new_regs_mut(nregs: i64, smap: XaaeStrMap) -> Vec<Val> {
    let v: Vec<Val> = vec![xaire_missing_operand; (nregs) as usize]; // !unique
    map_put(map_put(v, 0, None), 1, smap)
}

/// Allocates an initial SSA environment: dense `vec` when `nregs` is in `2..48`, or empty `(map)` for large functions (`nregs == 0`).
pub fn xaire_new_regs(nregs: i64, smap: Val) -> XaaeEnvMap {
    if ((nregs >= 2) && (nregs <= 48)) {
        let v: Vec<Val> = vec![xaire_missing_operand; (nregs) as usize]; // !unique
        map_put(map_put(v, 0, None), 1, smap)
    } else {
        HashMap::new()
    }
}

/// Resets SSA slots `i..n-1` of a reused register-file `!vec` back to unbound in place (zero allocation).
// local
// !unique: v: (!vec any), -> (!vec any)
fn xaire_clear_regs_loop(v: Vec<Val>, i: i64, n: i64) -> Vec<Val> {
    if (i >= n) {
        v
    } else {
        xaire_clear_regs_loop(map_put(v, i, xaire_missing_operand), al_wrap((i + 1)), n)
    }
}

/// Clears MV-count slot 0 and SSA slots `2..n-1` in place for zero-allocation self-tailcall reuse.
// !unique: v: (!vec any), -> (!vec any)
pub fn xaire_clear_regs(v: Vec<Val>, n: i64) -> Vec<Val> {
    xaire_clear_regs_loop(map_put(v, 0, None), 2, n)
}

/// Copies elements `i..n-1` from an immutable register-file `vec` into a fresh mutable `!vec`.
// local
// !unique: dst: (!vec any), -> (!vec any)
fn xaire_thaw_regs_loop(src: Vec<Val>, dst: Vec<Val>, i: i64, n: i64) -> Vec<Val> {
    if (i >= n) {
        dst
    } else {
        xaire_thaw_regs_loop(src, map_put(dst, i, al_at(src, i)), al_wrap((i + 1)), n)
    }
}

/// Thaws a snapshot register-file `vec` into a fresh `!vec` for in-place execution in `xaire-step-loop-fast`.
// !unique: -> (!vec any)
pub fn xaire_thaw_regs(env: XaaeEnvMap) -> Vec<Val> {
    let n = env.len();
    xaire_thaw_regs_loop(env, vec![xaire_missing_operand; (n) as usize], 0, n)
}

/// Interns an SSA name into `smap` at dense slot `nxt` (`>= 2`) if absent.
// local
fn xaire_slot_add(nm: String, smap: XaaeStrMap, nxt: i64) -> Val {
    if smap.contains_key(nm) {
        (smap, nxt)
    } else {
        (map_put(smap, nm, nxt), al_wrap((nxt + 1)))
    }
}

/// Assigns dense register slots to every parameter in `params`.
// local
fn xaire_collect_params_slots(params: XaaeAnyList, smap: XaaeStrMap, nxt: i64) -> Val {
    if params.is_none() {
        (smap, nxt)
    } else {
        let (m1, n1) = xaire_slot_add(head(head(params)), smap, nxt);
        xaire_collect_params_slots(tail(params), m1, n1)
    }
}

/// Assigns dense register slots to every instruction destination in `dsts`.
// local
fn xaire_collect_dsts_slots(dsts: XaaeAnyList, smap: XaaeStrMap, nxt: i64) -> Val {
    if dsts.is_none() {
        (smap, nxt)
    } else {
        let (m1, n1) = xaire_slot_add(head(head(dsts)), smap, nxt);
        xaire_collect_dsts_slots(tail(dsts), m1, n1)
    }
}

/// Assigns dense register slots to all instruction destinations in a block, bailing out early once `nxt > 48`.
// local
fn xaire_collect_insts_slots(insts: XaaeAnyVec, i: i64, n: i64, smap: XaaeStrMap, nxt: i64) -> Val {
    if ((i >= n) || (nxt > 48)) {
        (smap, nxt)
    } else {
        let (m1, n1) = xaire_collect_dsts_slots(nth(1, al_at(insts, i)), smap, nxt);
        xaire_collect_insts_slots(insts, al_wrap((i + 1)), n, m1, n1)
    }
}

/// Walks blocks of a function assigning dense slots, bailing out immediately once `nxt > 48` (large function fallback).
// local
fn xaire_collect_blks_slots(blks: XaaeAnyList, smap: XaaeStrMap, nxt: i64) -> Val {
    if (blks.is_none() || (nxt > 48)) {
        (smap, nxt)
    } else {
        let blk = head(blks);
        let insts = nth(3, blk);
        let (m1, n1) = xaire_collect_params_slots(nth(2, blk), smap, nxt);
        if (n1 > 48) {
            (m1, n1)
        } else {
            let (m2, n2) = xaire_collect_insts_slots(insts, 0, insts.len(), m1, n1);
            xaire_collect_blks_slots(tail(blks), m2, n2)
        }
    }
}

/// Attaches pre-resolved dense slots onto every `'var` operand (recursing into `blk-ref` and `sw-arm` args).
// local
fn xaire_resolve_op(op: Val, smap: XaaeStrMap) -> Val {
    if (!pairp(op)) {
        op
    } else {
        let tag = head(op);
        if al_eq(tag, sym("var")) {
            let nm = head(tail(op));
            vec![sym("var"), nm, al_map_get_or(smap, nm, -1)]
        } else if al_eq(tag, sym("blk-ref")) {
            vec![sym("blk-ref"), head(tail(op)), xaire_resolve_ops(nth(2, op), smap, None)]
        } else if al_eq(tag, sym("sw-arm")) {
            vec![sym("sw-arm"), head(tail(op)), xaire_resolve_op(nth(2, op), smap)]
        } else {
            op
        }
    }
}

/// Maps `xaire-resolve-op` over an operand list, preserving order.
// local
fn xaire_resolve_ops(ops: XaaeAnyList, smap: XaaeStrMap, acc: XaaeAnyList) -> XaaeAnyList {
    if ops.is_none() {
        reverse(acc)
    } else {
        xaire_resolve_ops(tail(ops), smap, cons(xaire_resolve_op(head(ops), smap), acc))
    }
}

/// Attaches dense slots onto every parameter entry `(nm ty facts)` -> `(nm ty facts slot)`.
// local
fn xaire_resolve_params(params: XaaeAnyList, smap: XaaeStrMap, acc: XaaeAnyList) -> XaaeAnyList {
    if params.is_none() {
        reverse(acc)
    } else {
        let p = head(params);
        xaire_resolve_params(tail(params), smap, cons(vec![nth(0, p), nth(1, p), nth(2, p), al_map_get_or(smap, nth(0, p), -1)], acc))
    }
}

/// Attaches dense slots onto every destination entry `(nm ty)` -> `(nm ty slot)`.
// local
fn xaire_resolve_dsts(dsts: XaaeAnyList, smap: XaaeStrMap, acc: XaaeAnyList) -> XaaeAnyList {
    if dsts.is_none() {
        reverse(acc)
    } else {
        let d = head(dsts);
        xaire_resolve_dsts(tail(dsts), smap, cons(vec![nth(0, d), nth(1, d), al_map_get_or(smap, nth(0, d), -1)], acc))
    }
}

/// Collects the integer slot vector for a resolved parameter list.
// local
fn xaire_param_slots_vec(params: XaaeAnyList, acc: XaaeAnyList) -> Vec<Val> {
    if params.is_none() {
        xaire_list_to_vec(reverse(acc))
    } else {
        xaire_param_slots_vec(tail(params), cons(nth(3, head(params)), acc))
    }
}

/// Maps fast-path AIR-H and 64-bit AIR-L opcodes to dense integer jump-table tags (`0` = slow path).
// local
fn xaire_fop_code(tag: Val, dty: Val) -> i64 {
    let __xar_case_k = tag;
    if __xar_case_k == sym("h.const") {
        1
    } else if __xar_case_k == sym("h.add") {
        2
    } else if __xar_case_k == sym("h.sub") {
        3
    } else if __xar_case_k == sym("h.mul") {
        4
    } else if __xar_case_k == sym("h.div") {
        5
    } else if __xar_case_k == sym("h.mod") {
        6
    } else if __xar_case_k == sym("h.lt") {
        7
    } else if __xar_case_k == sym("h.le") {
        8
    } else if __xar_case_k == sym("h.gt") {
        9
    } else if __xar_case_k == sym("h.ge") {
        10
    } else if __xar_case_k == sym("h.num.eq") {
        11
    } else if __xar_case_k == sym("h.fx.add") {
        12
    } else if __xar_case_k == sym("h.fx.sub") {
        13
    } else if __xar_case_k == sym("h.fx.mul") {
        14
    } else if __xar_case_k == sym("h.fx.and") {
        15
    } else if __xar_case_k == sym("h.fx.or") {
        16
    } else if __xar_case_k == sym("h.fx.xor") {
        17
    } else if __xar_case_k == sym("h.fx.shl") {
        18
    } else if __xar_case_k == sym("h.fx.shr") {
        19
    } else if __xar_case_k == sym("h.fx.eq") {
        20
    } else if __xar_case_k == sym("h.fx.lt") {
        21
    } else if __xar_case_k == sym("h.fx.le") {
        22
    } else if __xar_case_k == sym("h.fx.gt") {
        23
    } else if __xar_case_k == sym("h.fx.ge") {
        24
    } else if __xar_case_k == sym("h.eq") {
        25
    } else if __xar_case_k == sym("h.ne") {
        26
    } else if __xar_case_k == sym("h.null?") {
        27
    } else if __xar_case_k == sym("l.add") {
        if (dty == "i64") {
            28
        } else {
            0
        }
    } else if __xar_case_k == sym("l.sub") {
        if (dty == "i64") {
            29
        } else {
            0
        }
    } else if __xar_case_k == sym("l.mul") {
        if (dty == "i64") {
            30
        } else {
            0
        }
    } else if __xar_case_k == sym("l.eq") {
        31
    } else if __xar_case_k == sym("l.ne") {
        32
    } else if __xar_case_k == sym("l.lt") {
        33
    } else if __xar_case_k == sym("l.le") {
        34
    } else if __xar_case_k == sym("l.gt") {
        35
    } else if __xar_case_k == sym("l.ge") {
        36
    } else {
        0
    }
}

/// Extracts a resolved `'var` slot (`>= 2`), or `-1` for non-var/unresolved operands.
// local
fn xaire_op_var_slot(op: Val) -> i64 {
    if (pairp(op) && al_eq(head(op), sym("var")) && pairp(tail(tail(op)))) {
        nth(2, op)
    } else {
        -1
    }
}

/// Extracts either a resolved `'var` slot (`>= 2`) or a pre-wrapped `imm-i` `(xaire-i64 val)` for AIR-L fast ops.
// local
fn xaire_l_fast_opnd(op: Val) -> Val {
    if pairp(op) {
        let t0 = head(op);
        if (al_eq(t0, sym("var")) && pairp(tail(tail(op))) && (nth(2, op) >= 2)) {
            nth(2, op)
        } else if al_eq(t0, sym("imm-i")) {
            xaire_mk_i64(head(tail(op)))
        } else {
            None
        }
    } else {
        None
    }
}

/// Pre-compiles one resolved instruction into `#(fop dslot a0 a1)` for `xaire-step-fast-inst`, or `nil` for slow fallback.
// local
fn xaire_compile_finst(inst: XaaeAnyList) -> Val {
    let dsts = head(tail(inst));
    let args = nth(3, inst);
    let facts = nth(4, inst);
    if (!(pairp(dsts) && tail(dsts).is_none() && facts.is_none())) {
        None
    } else {
        let d0 = head(dsts);
        let dty = nth(1, d0);
        let dsl = nth(2, d0);
        let fop = xaire_fop_code(head(inst), dty);
        if ((fop <= 0) || (dsl < 2)) {
            None
        } else if (fop == 1) {
            if (pairp(args) && tail(args).is_none()) {
                let op0 = head(args);
                let t0 = head(op0);
                if (al_eq(t0, sym("imm-i")) ||
                    al_eq(t0, sym("imm-f")) ||
                    al_eq(t0, sym("imm-str")) ||
                    al_eq(t0, sym("imm-quote"))) {
                    vec![1, dsl, head(tail(op0)), 0]
                } else if al_eq(t0, sym("imm-nil")) {
                    vec![1, dsl, None, 0]
                } else if al_eq(t0, sym("imm-t")) {
                    vec![1, dsl, true, 0]
                } else {
                    None
                }
            } else {
                None
            }
        } else if (fop == 27) {
            if (pairp(args) && tail(args).is_none()) {
                let s0 = xaire_op_var_slot(head(args));
                if (s0 >= 2) {
                    vec![27, dsl, s0, 0]
                } else {
                    None
                }
            } else {
                None
            }
        } else if (fop >= 28) {
            if (pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
                let o0 = xaire_l_fast_opnd(head(args));
                let o1 = xaire_l_fast_opnd(head(tail(args)));
                if ((!o0.is_none()) && (!o1.is_none())) {
                    vec![fop, dsl, o0, o1]
                } else {
                    None
                }
            } else {
                None
            }
        } else if (pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
            let s0 = xaire_op_var_slot(head(args));
            let s1 = xaire_op_var_slot(head(tail(args)));
            if ((s0 >= 2) && (s1 >= 2)) {
                vec![fop, dsl, s0, s1]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Resolves all instructions of a block into `(values resolved-insts-vec finsts-vec)` using in-place `!vec` fills.
// local
// !unique: rvec: (!vec any), fvec: (!vec any)
fn xaire_compile_insts_loop(src: Vec<Val>, i: i64, n: i64, smap: XaaeStrMap, rvec: Vec<Val>, fvec: Vec<Val>) -> Val {
    if (i >= n) {
        (rvec, fvec)
    } else {
        let ins = al_at(src, i);
        let rins = vec![
            nth(0, ins),
            xaire_resolve_dsts(nth(1, ins), smap, None),
            nth(2, ins),
            xaire_resolve_ops(nth(3, ins), smap, None),
            nth(4, ins),
            nth(5, ins),
            nth(6, ins)
        ];
        let fi = xaire_compile_finst(rins);
        xaire_compile_insts_loop(src, al_wrap((i + 1)), n, smap, map_put(rvec, i, rins), map_put(fvec, i, fi))
    }
}

/// Extracts a 0..3-element vector of resolved `'var` slot indices for fast edge/call binding, or `nil` on mismatch.
// local
fn xaire_edge_arg_slots(aops: XaaeAnyList, want: i64) -> Val {
    if (want == 0) {
        if aops.is_none() {
            vec![]
        } else {
            None
        }
    } else if (want == 1) {
        if (pairp(aops) && tail(aops).is_none()) {
            let s0 = xaire_op_var_slot(head(aops));
            if (s0 >= 2) {
                vec![s0]
            } else {
                None
            }
        } else {
            None
        }
    } else if (want == 2) {
        if (pairp(aops) && pairp(tail(aops)) && tail(tail(aops)).is_none()) {
            let s0 = xaire_op_var_slot(head(aops));
            let s1 = xaire_op_var_slot(head(tail(aops)));
            if ((s0 >= 2) && (s1 >= 2)) {
                vec![s0, s1]
            } else {
                None
            }
        } else {
            None
        }
    } else if (want == 3) {
        if (pairp(aops) &&
            pairp(tail(aops)) &&
            pairp(tail(tail(aops))) &&
            tail(tail(tail(aops))).is_none()) {
            let s0 = xaire_op_var_slot(head(aops));
            let s1 = xaire_op_var_slot(head(tail(aops)));
            let s2 = xaire_op_var_slot(nth(2, aops));
            if ((s0 >= 2) && (s1 >= 2) && (s2 >= 2)) {
                vec![s0, s1, s2]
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

/// Pre-compiles a block terminator (`br`, `jump`, `tailcall*`) with direct target block IDs and slot vectors, or `nil`.
// local
fn xaire_compile_fterm(fname: String, term: XaaeAnyList, bid_map: XaaeStrMap, bps_map: XaaeStrMap) -> Val {
    let ttag = head(term);
    let targs = nth(2, term);
    let __xar_case_k = ttag;
    if __xar_case_k == sym("br") {
        if (pairp(targs) && pairp(tail(targs)) && pairp(tail(tail(targs)))) {
            let csl = xaire_op_var_slot(head(targs));
            let bt = head(tail(targs));
            let bf = nth(2, targs);
            let idt = al_map_get_or(bid_map, head(tail(bt)), -1);
            let idf = al_map_get_or(bid_map, head(tail(bf)), -1);
            if ((csl >= 2) && (idt >= 0) && (idf >= 0)) {
                let pst = bps_map.get(head(tail(bt)));
                let psf = bps_map.get(head(tail(bf)));
                let ast = xaire_edge_arg_slots(nth(2, bt), pst.len());
                let asf = xaire_edge_arg_slots(nth(2, bf), psf.len());
                if ((!ast.is_none()) && (!asf.is_none())) {
                    vec![1, csl, idt, pst, ast, idf, psf, asf]
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if __xar_case_k == sym("jump") {
        if ((if pairp(tail(tail(tail(term)))) { nth(3, term) } else { None }).is_none() &&
            pairp(targs) &&
            al_eq(head(head(targs)), sym("blk-ref"))) {
            let br = head(targs);
            let id = al_map_get_or(bid_map, head(tail(br)), -1);
            if (id >= 0) {
                let ps = bps_map.get(head(tail(br)));
                let as_ = xaire_edge_arg_slots(nth(2, br), ps.len());
                if (!as_.is_none()) {
                    vec![2, id, ps, as_]
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if __xar_case_k == sym("tailcall") || __xar_case_k == sym("tailcall.u") {
        if ((if pairp(tail(tail(tail(term)))) { nth(3, term) } else { None }).is_none() &&
            pairp(targs) &&
            stringp(head(tail(head(targs))))) {
            let cname = head(tail(head(targs)));
            let ca = tail(targs);
            let na = xaire_list_len(ca);
            let as_ = (if (na <= 3) { xaire_edge_arg_slots(ca, na) } else { None });
            if (!as_.is_none()) {
                if (cname == fname) {
                    vec![4, cname, as_]
                } else {
                    vec![3, cname, as_]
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

/// Indexes parsed blocks by integer ID `0..nb-1` and pre-resolves each block's parameter slot vector.
// local
fn xaire_index_blks_loop(blks: XaaeAnyList, bid: i64, smap: XaaeStrMap, bid_map: XaaeStrMap, bps_map: XaaeStrMap) -> Val {
    if blks.is_none() {
        (bid_map, bps_map, bid)
    } else {
        let blk = head(blks);
        let bn = nth(1, blk);
        let rps = xaire_resolve_params(nth(2, blk), smap, None);
        xaire_index_blks_loop(tail(blks), al_wrap((bid + 1)), smap, map_put(bid_map, bn, bid), map_put(bps_map, bn, xaire_param_slots_vec(rps, None)))
    }
}

/// Finalizes all blocks of a function into 8-slot `blk` vectors stored in both `blk-map` and `blks-vec`.
// local
// !unique: bvec: (!vec any)
fn xaire_build_blks_loop(fname: String, blks: XaaeAnyList, bid: i64, smap: XaaeStrMap, bid_map: XaaeStrMap, bps_map: XaaeStrMap, bmap: XaaeStrMap, bvec: Vec<Val>) -> Val {
    if blks.is_none() {
        (bmap, bvec)
    } else {
        let blk = head(blks);
        let bn = nth(1, blk);
        let rps = xaire_resolve_params(nth(2, blk), smap, None);
        let insts = nth(3, blk);
        let ni = insts.len();
        let term0 = nth(4, blk);
        let tattrs = (if pairp(tail(tail(tail(term0)))) { nth(3, term0) } else { None });
        let rterm = vec![nth(0, term0), nth(1, term0), xaire_resolve_ops(nth(2, term0), smap, None), tattrs];
        let fterm = xaire_compile_fterm(fname, rterm, bid_map, bps_map);
        let (rinsts, finsts) = xaire_compile_insts_loop(insts, 0, ni, smap, vec![None; (ni) as usize], vec![None; (ni) as usize]);
        let bobj = vec![sym("blk"), bn, rps, rinsts, rterm, finsts, fterm, bps_map.get(bn)];
        xaire_build_blks_loop(fname, tail(blks), al_wrap((bid + 1)), smap, bid_map, bps_map, map_put(bmap, bn, bobj), map_put(bvec, bid, bobj))
    }
}

/// Builds lightweight 8-slot `blk` vectors in `blk-map` for large functions (`> 48` SSA slots) with zero per-instruction pre-pass.
// local
fn xaire_build_raw_blks_loop(blks: XaaeAnyList, bmap: XaaeStrMap) -> XaaeStrMap {
    if blks.is_none() {
        bmap
    } else {
        let blk = head(blks);
        let bn = nth(1, blk);
        let bobj = vec![sym("blk"), bn, nth(2, blk), nth(3, blk), nth(4, blk), None, None, None];
        xaire_build_raw_blks_loop(tail(blks), map_put(bmap, bn, bobj))
    }
}

/// Compiles parsed function metadata and block list into a 13-slot `fn` vector: dense `!vec` slots + fast opcodes when
/// `nregs <= 48`, or lightweight raw `blk` vectors (`nregs = 0`, string-map env) when `nregs > 48` with O(nb) cost.
pub fn xaire_compile_fn(fname: String, fparams: XaaeAnyList, rets: XaaeAnyList, blks: XaaeAnyList, entry_bname: String, valtypes: XaaeStrMap, attrs: XaaeAnyList) -> Vec<Val> {
    let (sm0, n0) = xaire_collect_params_slots(fparams, HashMap::new(), 2);
    let (smap, nregs) = xaire_collect_blks_slots(blks, sm0, n0);
    if (nregs > 48) {
        let bmap = xaire_build_raw_blks_loop(blks, HashMap::new());
        vec![
            sym("fn"),
            fname,
            fparams,
            rets,
            bmap,
            entry_bname,
            valtypes,
            attrs,
            bmap.get(entry_bname),
            0,
            None,
            None,
            None
        ]
    } else {
        let rfparams = xaire_resolve_params(fparams, smap, None);
        let fpslots = xaire_param_slots_vec(rfparams, None);
        let (bid_map, bps_map, nb) = xaire_index_blks_loop(blks, 0, smap, HashMap::new(), HashMap::new());
        let (bmap, bvec) = xaire_build_blks_loop(fname, blks, 0, smap, bid_map, bps_map, HashMap::new(), vec![None; (nb) as usize]);
        vec![
            sym("fn"),
            fname,
            rfparams,
            rets,
            bmap,
            entry_bname,
            valtypes,
            attrs,
            bmap.get(entry_bname),
            nregs,
            smap,
            fpslots,
            bvec
        ]
    }
}

/// Lazily compiles a parsed `fn` descriptor on first invocation (`slot 9 == -1`) and caches it in `fmap`.
pub fn xaire_ensure_fn(fn_: Vec<Val>, fmap: XaaeStrMap) -> Val {
    if (al_at(fn_, 9) >= 0) {
        (fn_, fmap)
    } else {
        let cfn = xaire_compile_fn(al_at(fn_, 1), al_at(fn_, 2), al_at(fn_, 3), al_at(fn_, 10), al_at(fn_, 5), al_at(fn_, 6), al_at(fn_, 7));
        (cfn, map_put(fmap, al_at(fn_, 1), cfn))
    }
}

