// [Alien pure view (rust) | 93 fns, 0 structs | 45 effectful]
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

/// Tests whether a dereferenced scrutinee matches a parsed `switch` / `h.case` key descriptor.
pub fn xaire_match_sw_key_p(v: Val, kdesc: XaaeAnyList) -> bool {
    let ktag = head(kdesc);
    if al_eq(ktag, sym("k-int")) {
        let nv = xaire_unwrap_strict_int(v);
        (numberp(nv) && (nv == nth(1, kdesc)))
    } else if al_eq(ktag, sym("k-sym")) {
        (
            (!v.is_none()) &&
            ((!(al_eq(v, true))) && (symbolp(v) && (symbol_to_string(v) == nth(1, kdesc))))
        )
    } else if al_eq(ktag, sym("k-str")) {
        (stringp(v) && (v == nth(1, kdesc)))
    } else if al_eq(ktag, sym("k-nil")) {
        v.is_none()
    } else if al_eq(ktag, sym("k-t")) {
        al_eq(v, true)
    } else {
        None
    }
}

/// Scans `switch` / `h.case` arms in order, returning the first matching target block or trailing default `blk-ref`.
pub fn xaire_match_case_arms(v: Val, arms: XaaeAnyList, dead_gens: XaaeGenSet) -> Val {
    if arms.is_none() {
        None
    } else {
        let arm = head(arms);
        if al_eq(head(arm), sym("sw-arm")) {
            if al_truthy(&(xaire_match_sw_key_p(v, nth(1, arm)))) {
                nth(2, arm)
            } else {
                xaire_match_case_arms(v, tail(arms), dead_gens)
            }
        } else if al_eq(head(arm), sym("blk-ref")) {
            arm
        } else {
            xaire_match_case_arms(v, tail(arms), dead_gens)
        }
    }
}

/// Checks a function's attribute list for `var-results`, indicating variable-arity multi-value return padding.
pub fn xaire_var_results_p(attrs: XaaeAnyList) -> bool {
    if attrs.is_none() {
        None
    } else if (xaire_ident_str(head(attrs)) == "var-results") {
        true
    } else {
        xaire_var_results_p(tail(attrs))
    }
}

/// Determines whether a call site should pad/truncate multi-value returns (indirect/MV/builtin calls or `var-results` callees).
pub fn xaire_call_fills_results_p(callee_fn: Vec<Val>, st: XaaeState) -> bool {
    let ins = al_vec_ref(al_at(xaire_st_blk(st), 3), xaire_st_pc(st));
    let op = nth(2, ins);
    let args = nth(3, ins);
    let rname = (if ((op == "call.rt") && pairp(args)) { nth(1, head(args)) } else { None });
    if (op == "call.clo") {
        true
    } else {
        if (op == "h.mv.call") {
            true
        } else {
            if (rname == "rt_b_funcall") {
                true
            } else {
                if (rname == "rt_b_apply") {
                    true
                } else {
                    al_or(xaire_var_results_p(al_at(callee_fn, 7)), || (xaire_list_len(al_at(callee_fn, 3)) >= 1))
                }
            }
        }
    }
}

/// Removes any existing occurrence of guard kind `k` from a pending ret-guard list before move-to-front insertion.
pub fn xaire_rg_remove(k: Val, rgs: Val, acc: Val) -> Val {
    if rgs.is_none() {
        reverse(acc)
    } else if (k == head(rgs)) {
        xaire_rg_remove(k, tail(rgs), acc)
    } else {
        xaire_rg_remove(k, tail(rgs), cons(head(rgs), acc))
    }
}

/// Inserts guard kind `k` at the front of the active frame's pending ret-guard list (preserving inner-to-outer order).
pub fn xaire_rg_add(k: Val, rgs: Val) -> Val {
    if k.is_none() {
        rgs
    } else {
        cons(k, xaire_rg_remove(k, rgs, None))
    }
}

/// Extracts the string kind from a terminator's `(attr ret-guard <kind>)` attribute, or nil when absent.
pub fn xaire_term_retguard(attrs: Val) -> Val {
    if attrs.is_none() {
        None
    } else if (pairp(head(attrs)) &&
        (xaire_ident_str(head(head(attrs))) == "ret-guard") &&
        pairp(tail(head(attrs)))) {
        let v = nth(1, head(attrs));
        if stringp(v) {
            v
        } else if symbolp(v) {
            symbol_to_string(v)
        } else {
            None
        }
    } else {
        xaire_term_retguard(tail(attrs))
    }
}

/// Records a tailcall's ret-guard kind in O(1) space on the top call-stack frame (or a single `'root-rg` frame).
pub fn xaire_push_tail_rg(rg: Val, st: Val) -> Val {
    if rg.is_none() {
        st
    } else {
        let cstk = xaire_st_cstk(st);
        let ncstk = (if cstk.is_none() { vec![vec![sym("root-rg"), None, None, None, None, -1, None, None, vec![rg]]] } else { (if al_eq(head(head(cstk)), sym("root-rg")) { {
            let fr = head(cstk);
            cons(
                vec![sym("root-rg"), None, None, None, None, -1, None, None, xaire_rg_add(rg, nth(8, fr))],
                tail(cstk)
            )
        } } else { (if al_eq(head(head(cstk)), sym("try-frame")) { {
            let fr = head(cstk);
            cons(
                vec![
                    sym("try-frame"),
                    nth(1, fr),
                    nth(2, fr),
                    nth(3, fr),
                    nth(4, fr),
                    nth(5, fr),
                    nth(6, fr),
                    nth(7, fr),
                    xaire_rg_add(rg, nth(8, fr)),
                    nth(9, fr),
                    nth(10, fr),
                    nth(11, fr)
                ],
                tail(cstk)
            )
        } } else { (if al_eq(head(head(cstk)), sym("fold-frame")) { {
            let fr = head(cstk);
            cons(
                vec![
                    sym("fold-frame"),
                    nth(1, fr),
                    nth(2, fr),
                    nth(3, fr),
                    nth(4, fr),
                    nth(5, fr),
                    nth(6, fr),
                    nth(7, fr),
                    xaire_rg_add(rg, nth(8, fr)),
                    nth(9, fr),
                    nth(10, fr),
                    nth(11, fr),
                    nth(12, fr),
                    nth(13, fr)
                ],
                tail(cstk)
            )
        } } else { {
            let fr = head(cstk);
            cons(
                vec![
                    nth(0, fr),
                    nth(1, fr),
                    nth(2, fr),
                    nth(3, fr),
                    nth(4, fr),
                    nth(5, fr),
                    nth(6, fr),
                    nth(7, fr),
                    xaire_rg_add(rg, nth(8, fr))
                ],
                tail(cstk)
            )
        } }) }) }) });
        vec![
            st[0],
            st[1],
            st[2],
            st[3],
            ncstk,
            st[5],
            st[6],
            st[7],
            st[8],
            st[9],
            st[10],
            st[11],
            st[12],
            st[13],
            st[14],
            st[15],
            st[16],
            st[17],
            st[18],
            st[19],
            st[20],
            st[21]
        ]
    }
}

/// Checks a single return value against a pending list of ret-guard kinds in inner-to-outer order, trapping on mismatch.
pub fn xaire_check_rgs_loop(rgs: Val, v: Val, dgen: Val, mem: Val) -> Val {
    if rgs.is_none() {
        (true, true)
    } else if (head(rgs) == "any") {
        xaire_check_rgs_loop(tail(rgs), v, dgen, mem)
    } else {
        let (okm, hit) = xaire_val_is_kind_p(v, head(rgs), dgen, mem);
        if okm.is_none() {
            (None, hit)
        } else if hit.is_none() {
            (None, vec![sym("trap"), "type", concat("ret-guard failed: expected ", head(rgs))])
        } else {
            xaire_check_rgs_loop(tail(rgs), v, dgen, mem)
        }
    }
}

/// Truncates multi-value results to one value and runs any pending frame ret-guards before resuming the caller.
pub fn xaire_apply_frame_rgs(rgs: Val, rvals: Val, dgen: Val, mem: Val) -> Val {
    if rgs.is_none() {
        (true, rvals)
    } else {
        let v0 = (if pairp(rvals) { head(rvals) } else { None });
        let (ok, err) = xaire_check_rgs_loop(rgs, v0, dgen, mem);
        if ok.is_none() {
            (None, err)
        } else {
            (true, vec![v0])
        }
    }
}

/// Invokes an AIR function (with optional active closure), performing O(1) TCO frame replacement
/// on tail calls and trapping if a tail call occurs inside an active catch or arena region.
pub fn xaire_exec_call_clo(callee_fn: Vec<Val>, arg_vals: XaaeAnyList, clo_v: Val, dsts: XaaeAnyList, is_tail: bool, st: XaaeState) -> Val {
    let cfid = xaire_st_cfid(st);
    let kstk = xaire_st_kstk(st);
    let astk = xaire_st_astk(st);
    if (al_truthy(&(is_tail)) &&
        ((pairp(kstk) && (nth(0, head(kstk)) == cfid)) || (pairp(astk) && (tail(head(astk)) == cfid)))) {
        (None, vec![sym("trap"), "user", "tailcall illegal inside active catch or arena region"])
    } else {
        let (cfn, fmap1) = xaire_ensure_fn(callee_fn, xaire_st_fmap(st));
        let fparams = al_at(cfn, 2);
        let eblk = al_at(cfn, 8);
        let (ok, env1) = xaire_bind_params_loop(
    fparams,
    arg_vals,
    xaire_new_regs(al_at(cfn, 9), al_at(cfn, 10)),
    xaire_st_chkf(st),
    xaire_st_dgen(st),
    xaire_st_mem(st),
    al_at(cfn, 1)
);
        if ok.is_none() {
            (None, env1)
        } else {
            let (ok2, env2) = xaire_bind_params_loop(
    al_at(eblk, 2),
    arg_vals,
    env1,
    xaire_st_chkf(st),
    xaire_st_dgen(st),
    xaire_st_mem(st),
    concat(al_at(cfn, 1), ":entry")
);
            if ok2.is_none() {
                (None, env2)
            } else if al_truthy(&(is_tail)) {
                (true, vec![
                    cfn,
                    eblk,
                    0,
                    env2,
                    st[4],
                    kstk,
                    astk,
                    st[7],
                    st[8],
                    st[9],
                    st[10],
                    st[11],
                    st[12],
                    (st[13] - 1),
                    (st[14] + 1),
                    st[15],
                    fmap1,
                    st[17],
                    st[18],
                    cfid,
                    st[20],
                    clo_v
                ])
            } else {
                let nfid = st[18];
                let ret_frame = vec![
                    xaire_st_fn(st),
                    xaire_st_blk(st),
                    al_wrap((xaire_st_pc(st) + 1)),
                    xaire_st_env(st),
                    dsts,
                    cfid,
                    xaire_st_cur_clo(st),
                    xaire_call_fills_results_p(cfn, st),
                    None
                ];
                (true, vec![
                    cfn,
                    eblk,
                    0,
                    env2,
                    cons(ret_frame, st[4]),
                    kstk,
                    astk,
                    st[7],
                    st[8],
                    st[9],
                    st[10],
                    st[11],
                    st[12],
                    (st[13] - 1),
                    (st[14] + 1),
                    st[15],
                    fmap1,
                    st[17],
                    (nfid + 1),
                    nfid,
                    st[20],
                    clo_v
                ])
            }
        }
    }
}

/// Direct non-closure wrapper around `xaire-exec-call-clo` for `call`, `call.u`, `tailcall`, and `tailcall.u`.
pub fn xaire_exec_call(callee_fn: Vec<Val>, arg_vals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState) -> Val {
    xaire_exec_call_clo(callee_fn, arg_vals, None, dsts, is_tail, st)
}

/// Left-folds variadic builtin arithmetic (`+`, `-`, `*`) through two-argument runtime routines.
// !caps: !try
pub fn xaire_fold_rt_binop(rname: String, acc: Val, rest: XaaeAnyList, st: XaaeState) -> Val {
    if rest.is_none() {
        (true, vec![acc])
    } else {
        let (ok, r) = xaire_call_rt(rname, vec![acc, head(rest)], st);
        if ok.is_none() {
            (None, r)
        } else {
            xaire_fold_rt_binop(rname, head(r), tail(rest), st)
        }
    }
}

/// Puts flat alternating key/value closure arguments into acc for the first-class `map` builtin (rt_b_map_new).
// !caps: !try
pub fn xaire_map_new_loop(acc: Val, kvs: XaaeAnyList, st: XaaeState) -> Val {
    if kvs.is_none() {
        (true, vec![acc])
    } else {
        let (ok, r) = xaire_call_rt("rt_b_map_put", vec![acc, head(kvs), head(tail(kvs))], st);
        if ok.is_none() {
            (None, r)
        } else {
            xaire_map_new_loop(head(r), tail(tail(kvs)), st)
        }
    }
}

/// Translate the spelling of a first-class builtin to a packed runtime label, if it is supported.
pub fn xaire_packed_builtin_label(name: String, i: i64, acc: XaaeStrList) -> String {
    if (i >= name.len()) {
        concat("rt_b_", bytes_concat(reverse(acc)))
    } else {
        let ch = al_at(name, i);
        xaire_packed_builtin_label(name, al_wrap((i + 1)), cons(bytes_byte((if (ch == 45) { 95 } else { ch })), acc))
    }
}

/// Maps a first-class Alien builtin name to its direct `rt_b_*` / `rt_*` runtime routine target, or `nil`.
// local
fn xaire_builtin_rt_alias(bname: String) -> Option<String> {
    match bname {
        "vec" => {
            "rt_b_vec"
        }
        "/" => {
            "rt_div2"
        }
        "mod" => {
            "rt_mod2"
        }
        "<" => {
            "rt_b_lt"
        }
        "<=" => {
            "rt_b_le"
        }
        ">" => {
            "rt_b_gt"
        }
        ">=" => {
            "rt_b_ge"
        }
        "=" => {
            "rt_b_num_eq"
        }
        "equal" => {
            "rt_b_equal"
        }
        "cons" => {
            "rt_b_cons"
        }
        "numberp" | "integerp" => {
            "rt_b_numberp"
        }
        "strbufp" => {
            "rt_b_strbufp"
        }
        "strbuf-push-byte!" => {
            "rt_b_strbuf_push_byte"
        }
        "strbuf-push-str!" => {
            "rt_b_strbuf_push_str"
        }
        "strbuf-push-slice!" => {
            "rt_b_strbuf_push_slice"
        }
        "strbuf-push-i64!" => {
            "rt_b_strbuf_push_i64"
        }
        "strbuf-push-backref!" => {
            "rt_b_strbuf_push_backref"
        }
        "strbuf-push-u16!" => {
            "rt_b_strbuf_push_u16"
        }
        "strbuf-push-u32!" => {
            "rt_b_strbuf_push_u32"
        }
        "strbuf-push-u56!" => {
            "rt_b_strbuf_push_u56"
        }
        "strbuf-push-u64!" => {
            "rt_b_strbuf_push_u64"
        }
        "strbuf-push-f64!" => {
            "rt_b_strbuf_push_f64"
        }
        "strbuf-push-f32!" => {
            "rt_b_strbuf_push_f32"
        }
        "f64-vec-make" => {
            "rt_b_f64_vec_make"
        }
        "vec-make" => {
            "rt_b_vec_make"
        }
        "bytes-ascii-upcase" => {
            "rt_b_bytes_ascii_upcase"
        }
        "bytes-ascii-downcase" => {
            "rt_b_bytes_ascii_downcase"
        }
        "f64->bits" => {
            "rt_b_f64_to_bits"
        }
        "bits->f64" => {
            "rt_b_bits_to_f64"
        }
        "i64-popcnt" => {
            "rt_b_i64_popcnt"
        }
        "i64-ctz" => {
            "rt_b_i64_ctz"
        }
        "i64-clz" => {
            "rt_b_i64_clz"
        }
        "strbuf-clear!" => {
            "rt_b_strbuf_clear"
        }
        "vec-len" => {
            "rt_b_vec_len"
        }
        "length" => {
            "rt_b_length"
        }
        "vec-ref" => {
            "rt_b_vec_ref"
        }
        "vec-set" => {
            "rt_b_vec_set"
        }
        "vec-append" => {
            "rt_b_vecx_append"
        }
        "vec-push" => {
            "rt_b_vecx_push"
        }
        "vec-sub" => {
            "rt_b_vecx_sub"
        }
        "vec-take" => {
            "rt_b_vecx_take"
        }
        "vec-drop" => {
            "rt_b_vecx_drop"
        }
        "vec-tail" => {
            "rt_b_vecx_tail"
        }
        "string-eq-at" | "bytes-span-eq" => {
            "rt_b_string_eq_at"
        }
        "string-join" => {
            "rt_b_string_join"
        }
        "string-length" => {
            "rt_b_string_length"
        }
        "string-find" => {
            "rt_b_string_find"
        }
        "string-ref" => {
            "rt_b_string_ref"
        }
        "char-code" => {
            "rt_b_char_code"
        }
        "sub" | "substring" => {
            "rt_b_substring"
        }
        "string-downcase" => {
            "rt_b_string_downcase"
        }
        "string-to-number" => {
            "rt_b_string_to_number"
        }
        "string-to-symbol" => {
            "rt_b_string_to_symbol"
        }
        "sym" => {
            "rt_b_sym"
        }
        "int" => {
            "rt_b_int"
        }
        "f64" => {
            "rt_b_f64"
        }
        "f64->int" => {
            "rt_b_f64_to_int"
        }
        "f64->str" => {
            "rt_b_f64_to_str"
        }
        "nth" => {
            "rt_b_nth"
        }
        "char-code-at" | "byte" => {
            "rt_b_char_code_at"
        }
        "cat" | "string-append" => {
            "rt_b_string_append"
        }
        "make-map" => {
            "rt_b_make_map"
        }
        "map-len" => {
            "rt_b_map_len"
        }
        "get" | "map-get" => {
            "rt_b_map_get"
        }
        "has" | "map-has" => {
            "rt_b_map_has"
        }
        "map-put" => {
            "rt_b_map_put"
        }
        "put" => {
            "rt_b_put"
        }
        "len" => {
            "rt_b_len"
        }
        "at" => {
            "rt_b_at"
        }
        "elt" => {
            "rt_b_elt"
        }
        "append" => {
            "rt_b_append"
        }
        "assoc" => {
            "rt_b_assoc"
        }
        "member" => {
            "rt_b_member"
        }
        "map-keys" => {
            "rt_b_map_keys"
        }
        "del" | "map-del" => {
            "rt_b_map_del"
        }
        "map-from-pairs" => {
            "rt_b_map_from_pairs"
        }
        "map-merge" => {
            "rt_b_map_merge"
        }
        "map-fold" => {
            "rt_b_map_fold"
        }
        "str" => {
            "rt_b_str"
        }
        "format-sexp" => {
            "rt_b_format_sexp"
        }
        "format-program" => {
            "rt_b_format_program"
        }
        "parse-lisp" => {
            "rt_b_parse_lisp"
        }
        "number-to-string" => {
            "rt_b_number_to_string"
        }
        "symbol-to-string" => {
            "rt_b_symbol_to_string"
        }
        "sha256" => {
            "rt_b_sha256"
        }
        "hmac-sha256" => {
            "rt_b_hmac_sha256"
        }
        "f64+" => {
            "rt_b_f64_add"
        }
        "f64-" => {
            "rt_b_f64_sub"
        }
        "f64*" => {
            "rt_b_f64_mul"
        }
        "f64/" => {
            "rt_b_f64_div"
        }
        "f64<" => {
            "rt_b_f64_lt"
        }
        "f64>" => {
            "rt_b_f64_gt"
        }
        "f64=" => {
            "rt_b_f64_eq"
        }
        "f64sqrt" => {
            "rt_b_f64_sqrt"
        }
        "f64-floor" => {
            "rt_b_f64_floor"
        }
        "f64-ceil" => {
            "rt_b_f64_ceil"
        }
        "f64-trunc" => {
            "rt_b_f64_trunc"
        }
        "f64-fma" => {
            "rt_b_f64_fma"
        }
        "f32-fma" => {
            "rt_b_f32_fma"
        }
        "f16-bits->f32" => {
            "rt_b_f16_bits_to_f32"
        }
        "f32->f16-bits" => {
            "rt_b_f32_to_f16_bits"
        }
        "u64->i64" => {
            "rt_b_u64_to_i64"
        }
        "u64+" => {
            "rt_b_u64_add"
        }
        "u64-" => {
            "rt_b_u64_sub"
        }
        "u64*" => {
            "rt_b_u64_mul"
        }
        "u64=" => {
            "rt_b_u64_eq"
        }
        "u64<" => {
            "rt_b_u64_lt"
        }
        "u64<=" => {
            "rt_b_u64_le"
        }
        "u64>" => {
            "rt_b_u64_gt"
        }
        "u64>=" => {
            "rt_b_u64_ge"
        }
        "reverse" => {
            "rt_b_reverse"
        }
        _ => {
            None
        }
    }
}

/// Dispatches `__xa_b_*` first-class builtin closures inside `call.clo`.
// !caps: !try
pub fn xaire_call_builtin_vals(bname: String, vals: XaaeAnyList, st: XaaeState) -> Val {
    let dgen = xaire_st_dgen(st);
    let astk = xaire_st_astk(st);
    let mem = xaire_st_mem(st);
    let rt_alias = xaire_builtin_rt_alias(bname);
    if (!rt_alias.is_none()) {
        xaire_call_rt(rt_alias, vals, st)
    } else {
        match bname {
            "map" => {
                if ((xaire_list_len(vals) & 1) == 1) {
                    xaire_trap("user", "map expects even number of key/value arguments\n")
                } else {
                    xaire_ok_star_(
                        (r0(xaire_call_rt("rt_b_make_map", None, st)))(),
                        xaire_map_new_loop(head(r0), vals, st)
                    )
                }
            }
            "error" => {
                if vals.is_none() {
                    xaire_trap("user", "error")
                } else {
                    xaire_ok_star_(
                        (parts(xaire_fmt_trap_vals(vals, dgen, mem, None)))(),
                        xaire_trap("user", xaire_join_sp(parts))
                    )
                }
            }
            "+" => {
                if vals.is_none() {
                    (true, vec![0])
                } else if tail(vals).is_none() {
                    xaire_call_rt("rt_add2", vec![head(vals), 0], st)
                } else {
                    xaire_fold_rt_binop("rt_add2", head(vals), tail(vals), st)
                }
            }
            "-" => {
                if vals.is_none() {
                    xaire_trap("arity", "- expects at least 1 arg")
                } else if tail(vals).is_none() {
                    xaire_call_rt("rt_sub2", vec![0, head(vals)], st)
                } else {
                    xaire_fold_rt_binop("rt_sub2", head(vals), tail(vals), st)
                }
            }
            "*" => {
                if vals.is_none() {
                    (true, vec![1])
                } else if tail(vals).is_none() {
                    xaire_call_rt("rt_mul2", vec![head(vals), 1], st)
                } else {
                    xaire_fold_rt_binop("rt_mul2", head(vals), tail(vals), st)
                }
            }
            "eq" => {
                xaire_req_arity(
                    2,
                    "eq",
                    vals,
                    xaire_ok_star_(
                        (da(xaire_deref_mem(nth(0, vals), dgen, mem)))(db(xaire_deref_mem(nth(1, vals), dgen, mem))),
                        (true, vec![
                            (if (al_truthy(&(xaire_tag_head_p(da, sym("xaire-href")))) &&
                                al_truthy(&(xaire_tag_head_p(db, sym("xaire-href"))))) { (if ((nth(1, da) == nth(1, db)) && (nth(2, da) == nth(2, db))) { true } else { None }) } else { (if al_eq(da, db) { true } else { None }) })
                        ])
                    )
                )
            }
            "car" | "cdr" | "caar" | "cadr" | "cdar" | "cddr" => {
                xaire_rt_accessor(concat("rt_b_", bname), vals, dgen, mem)
            }
            "list" => {
                (true, vec![xaire_wrap_arena(vals, astk)])
            }
            "not" | "null" => {
                xaire_req_arity(
                    1,
                    bname,
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        (true, vec![(if dv.is_none() { true } else { None })])
                    )
                )
            }
            "pairp" | "stringp" | "symbolp" | "vecp" | "mapp" | "f64p" | "slicep" | "functionp" | "pidp" | "futurep" | "fixnump" => {
                xaire_req_arity(
                    1,
                    bname,
                    vals,
                    {
                        let k = {
                            match bname {
                                "functionp" => {
                                    "closure"
                                }
                                "stringp" => {
                                    "string"
                                }
                                "mapp" => {
                                    "map"
                                }
                                "fixnump" => {
                                    "fix"
                                }
                                _ => {
                                    (&bname[0..al_wrap((bname.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                                }
                            }
                        };
                        xaire_ok_star_(
                            (res(xaire_val_is_kind_p(nth(0, vals), k, dgen, mem)))(),
                            (true, vec![(if al_truthy(&(res)) { true } else { None })])
                        )
                    }
                )
            }
            "fx+" | "fx-" | "fx*" | "fx/" | "fxmod" | "fx<" | "fx>" | "fx<=" | "fx>=" | "fx=" | "fxand" | "fxor" | "fxxor" | "fxshl" | "fxshr" | "fxmulhi" => {
                xaire_rt_fx(bname, vals, dgen)
            }
            _ => {
                let rname = xaire_packed_builtin_label(bname, 0, None);
                let pspec = xaire_packed_rt_spec(rname);
                if (!pspec.is_none()) {
                    xaire_call_packed_rt(rname, pspec, vals, st)
                } else {
                    let bspec = xaire_byte_op(bname);
                    if bspec.is_none() {
                        (sym("unknown"), None)
                    } else {
                        xaire_call_byte_op(bspec, vals, st)
                    }
                }
            }
        }
    }
}

/// AIR SSA identifiers are strings. Symbol keys keep the result-count
/// tables separate from every identifier the parser can introduce.
pub fn xaire_save_result_count(env: XaaeEnvMap, kind: Symbol, name: String, count: Val) -> XaaeEnvMap {
    if vecp(env) {
        let rc0 = al_at(env, 0);
        let rc = (if rc0.is_none() { HashMap::new() } else { rc0 });
        let counts = al_map_get_or(rc, kind, HashMap::new());
        vec_set(env, 0, map_put(rc, kind, map_put(counts, name, count)))
    } else {
        let counts = al_map_get_or(env, kind, HashMap::new());
        map_put(env, kind, map_put(counts, name, count))
    }
}

/// Looks up a recorded dynamic multi-value result count from slot 0 (`vec` env) or symbol key `kind` (`map` env).
pub fn xaire_read_result_count(env: XaaeEnvMap, kind: Symbol, name: String) -> Val {
    let counts = if vecp(env) {
        {
            let rc = al_at(env, 0);
            if rc.is_none() {
                None
            } else {
                rc.get(kind)
            }
        }
    } else {
        env.get(kind)
    };
    if counts.is_none() {
        None
    } else {
        counts.get(name)
    }
}

/// Records the actual returned MV count for multi-destination calls so downstream `catch-result-count` attrs preserve arity.
pub fn xaire_save_call_result_count(dsts: XaaeAnyList, rvals: XaaeAnyList, env: XaaeEnvMap) -> XaaeEnvMap {
    if (dsts.is_none() || tail(dsts).is_none()) {
        env
    } else {
        xaire_save_result_count(env, sym("xaire-call-results"), nth(0, head(dsts)), xaire_list_len(rvals))
    }
}

/// Returns engine state with its Thread Context slot map replaced, preserving all other fields.
// local
fn xaire_st_with_tc(st: XaaeState, ntc: XaaeMemMap) -> XaaeState {
    vec![
        st[0],
        st[1],
        st[2],
        st[3],
        st[4],
        st[5],
        st[6],
        st[7],
        st[8],
        st[9],
        st[10],
        st[11],
        ntc,
        st[13],
        st[14],
        st[15],
        st[16],
        st[17],
        st[18],
        st[19],
        st[20],
        st[21]
    ]
}

/// Scans a block's instruction vector for `l.clo.self` so `call.clo` distinguishes capture-loading lambdas from legacy arg-prepended ones.
pub fn xaire_insts_has_clo_self_p(insts: XaaeAnyVec, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if (nth(2, al_vec_ref(insts, i)) == "l.clo.self") {
        true
    } else {
        xaire_insts_has_clo_self_p(insts, al_wrap((i + 1)), n)
    }
}

/// Checks whether a parsed AIR function's entry block accesses its closure via `l.clo.self`.
pub fn xaire_fn_uses_clo_self_p(fn_: Vec<Val>) -> bool {
    let eblk = al_at(fn_, 8);
    if eblk.is_none() {
        None
    } else {
        let insts = al_at(eblk, 3);
        xaire_insts_has_clo_self_p(insts, 0, insts.len())
    }
}

/// Extracts the string error payload from a `(trap kind msg)` tuple for `xa-try`'s `#(err msg)` result.
pub fn xaire_trap_err_msg(trap_res: XaaeAnyList) -> String {
    let m = nth(2, trap_res);
    if stringp(m) {
        m
    } else {
        xaire_format_val(m)
    }
}

/// Walks the call stack to locate the nearest enclosing `'try-frame` and its outer remainder.
pub fn xaire_find_try_frame(cstk: XaaeAnyList) -> Val {
    if cstk.is_none() {
        (None, None)
    } else if al_eq(head(head(cstk)), sym("try-frame")) {
        (head(cstk), tail(cstk))
    } else {
        xaire_find_try_frame(tail(cstk))
    }
}

/// Restores saved caller state from a `'try-frame` while preserving live heap, TC, fuel, and cycle updates.
pub fn xaire_restore_try_st(tf: XaaeAnyList, outer_cstk: XaaeAnyList, nastk: XaaeArenaStack, ndgen: XaaeGenSet, st: XaaeState) -> XaaeState {
    vec![
        nth(1, tf),
        nth(2, tf),
        nth(3, tf),
        nth(4, tf),
        outer_cstk,
        nth(10, tf),
        nastk,
        xaire_st_ngen(st),
        ndgen,
        xaire_st_agen(st),
        xaire_st_mem(st),
        xaire_st_hp(st),
        xaire_st_tc(st),
        xaire_st_fuel(st),
        xaire_st_cyc(st),
        xaire_st_data(st),
        xaire_st_fmap(st),
        xaire_st_chkf(st),
        xaire_st_nfid(st),
        nth(5, tf),
        xaire_st_asize(st),
        nth(6, tf)
    ]
}

/// Unwinds arenas to a specific `'try-frame`'s saved depth and delivers `#(err msg)` to its continuation.
// !caps: (!io !try)
pub fn xaire_unwind_trap_frame(trap_res: XaaeAnyList, tf: XaaeAnyList, outer_cstk: XaaeAnyList, st: XaaeState) -> Val {
    let ua = xaire_unwind_arenas_to(xaire_st_astk(st), nth(11, tf), xaire_st_dgen(st));
    let nastk = head(ua);
    let ndgen = tail(ua);
    let st_out = xaire_restore_try_st(tf, outer_cstk, nastk, ndgen, st);
    let err_vec = xaire_wrap_arena(vec![sym("err"), xaire_trap_err_msg(trap_res)], nastk);
    xaire_return_rvals(vec![err_vec], nth(7, tf), nth(9, tf), st_out)
}

/// Catches non-fuel `'trap` outcomes into the nearest enclosing `'try-frame`; passes through `'done`, `'fact-fail`, `"fuel"`, and uncaught traps.
// !caps: (!io !try)
pub fn xaire_unwind_trap(res: XaaeAnyList, st: XaaeState) -> Val {
    if (pairp(res) && al_eq(head(res), sym("trap")) && (!(nth(1, res) == "fuel"))) {
        let (tf, outer_cstk) = xaire_find_try_frame(xaire_st_cstk(st));
        if tf.is_none() {
            (None, res)
        } else {
            xaire_unwind_trap_frame(res, tf, outer_cstk, st)
        }
    } else {
        (None, res)
    }
}

/// Delivers runtime/builtin return values to the current call's destinations, or directly
/// to the caller frame (popping stale catches and unwinding `'try-frame` boundaries) on tail calls.
// !caps: (!io !try)
pub fn xaire_return_rvals(rvals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState) -> Val {
    let fn_ = xaire_st_fn(st);
    let blk = xaire_st_blk(st);
    let pc = xaire_st_pc(st);
    let env = xaire_st_env(st);
    let dgen = xaire_st_dgen(st);
    let mem = xaire_st_mem(st);
    let chkf = xaire_st_chkf(st);
    if (!al_truthy(&(is_tail))) {
        let ins = al_vec_ref(al_at(blk, 3), pc);
        let facts = nth(4, ins);
        let (ok2, nenv) = xaire_bind_dsts_loop(
    dsts,
    xaire_fit_mv_vals(rvals, xaire_list_len(dsts), None),
    xaire_save_call_result_count(dsts, rvals, env),
    facts,
    chkf,
    dgen,
    mem,
    al_at(fn_, 1)
);
        if ok2.is_none() {
            xaire_unwind_trap(nenv, st)
        } else {
            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
        }
    } else {
        let cstk = xaire_st_cstk(st);
        if cstk.is_none() {
            (None, cons(sym("done"), xaire_reify_mem_list(rvals, mem, dgen, None)))
        } else {
            let fr = head(cstk);
            let rgs = nth(8, fr);
            let (okrg, rvals1) = xaire_apply_frame_rgs(rgs, rvals, dgen, mem);
            if al_eq(head(fr), sym("try-frame")) {
                if okrg.is_none() {
                    xaire_unwind_trap_frame(rvals1, fr, tail(cstk), st)
                } else {
                    let ua = xaire_unwind_arenas_to(xaire_st_astk(st), nth(11, fr), dgen);
                    let nastk = head(ua);
                    let ndgen = tail(ua);
                    let st_out = xaire_restore_try_st(fr, tail(cstk), nastk, ndgen, st);
                    let v0 = (if pairp(rvals1) { head(rvals1) } else { None });
                    let ok_vec = xaire_wrap_arena(vec![sym("ok"), v0], nastk);
                    xaire_return_rvals(vec![ok_vec], nth(7, fr), nth(9, fr), st_out)
                }
            } else if al_eq(head(fr), sym("fold-frame")) {
                if okrg.is_none() {
                    xaire_unwind_trap(rvals1, st)
                } else {
                    let ua = xaire_unwind_arenas_to(xaire_st_astk(st), nth(11, fr), dgen);
                    let st_out = xaire_restore_try_st(fr, tail(cstk), head(ua), tail(ua), st);
                    let acc_v = (if pairp(rvals1) { head(rvals1) } else { None });
                    let rem_es = nth(13, fr);
                    if rem_es.is_none() {
                        xaire_return_rvals(vec![acc_v], nth(7, fr), nth(9, fr), st_out)
                    } else {
                        xaire_step_map_fold(nth(12, fr), acc_v, rem_es, nth(7, fr), nth(9, fr), st_out)
                    }
                }
            } else if okrg.is_none() {
                xaire_unwind_trap(rvals1, st)
            } else if al_eq(head(fr), sym("root-rg")) {
                (None, cons(sym("done"), xaire_reify_mem_list(rvals1, mem, dgen, None)))
            } else {
                let rfn = nth(0, fr);
                let rblk = nth(1, fr);
                let rpc = nth(2, fr);
                let renv = nth(3, fr);
                let rdsts = nth(4, fr);
                let rfid = nth(5, fr);
                let rclo = nth(6, fr);
                let nkstk = xaire_drop_catches_for_frame(xaire_st_kstk(st), rfid);
                let rins = al_vec_ref(al_at(rblk, 3), al_wrap((rpc - 1)));
                let rfacts = nth(4, rins);
                let (ok2, nenv) = if rdsts.is_none() {
    (true, renv)
} else {
    xaire_bind_dsts_loop(
        rdsts,
        if al_truthy(&(nth(7, fr))) {
            xaire_fit_mv_vals(rvals1, xaire_list_len(rdsts), None)
        } else {
            rvals1
        },
        xaire_save_call_result_count(rdsts, rvals1, renv),
        rfacts,
        chkf,
        dgen,
        mem,
        al_at(rfn, 1)
    )
};
                if ok2.is_none() {
                    xaire_unwind_trap(nenv, st)
                } else {
                    (true, vec![
                        rfn,
                        rblk,
                        rpc,
                        nenv,
                        tail(cstk),
                        nkstk,
                        xaire_st_astk(st),
                        xaire_st_ngen(st),
                        dgen,
                        xaire_st_agen(st),
                        mem,
                        xaire_st_hp(st),
                        xaire_st_tc(st),
                        (xaire_st_fuel(st) - 1),
                        (xaire_st_cyc(st) + 1),
                        xaire_st_data(st),
                        xaire_st_fmap(st),
                        chkf,
                        st[18],
                        rfid,
                        xaire_st_asize(st),
                        rclo
                    ])
                }
            }
        }
    }
}

/// Updates a raw-f64-struct (hk=120) or raw-i64-struct (hk=152) heap href per rt_vec_set_raw: preserves raw storage
/// in a fresh virtual-heap copy for representable field writes (idx > 0), or materializes a boxed vector otherwise.
pub fn xaire_raw_struct_set(addr: Val, hk: i64, idx_v: Val, rep_v: Val, opname: String, st: XaaeState) -> Val {
    let mem = xaire_st_mem(st);
    let dgen = xaire_st_dgen(st);
    let astk = xaire_st_astk(st);
    let totb = xaire_href_totb(addr, mem);
    let nfields = al_div((totb - 8), 8);
    if (totb < 16) {
        (None, vec![sym("trap"), "type", concat(opname, " expects vec or struct")], st)
    } else {
        let (oki, idx) = xaire_resolve_idx(idx_v, nfields, opname);
        if oki.is_none() {
            (None, idx, st)
        } else {
            let (okv, drep) = xaire_deref_mem(rep_v, dgen, mem);
            if okv.is_none() {
                (None, drep, st)
            } else {
                let is_f64 = (hk == 120);
                let raw_ok = if (idx > 0) {
                    if al_truthy(&(is_f64)) {
                        f64p(drep)
                    } else {
                        (numberp(drep) && ((!f64p(drep)) && ((drep >= xaire_i64_min()) && (drep <= xaire_i64_max()))))
                    }
                } else {
                    None
                };
                if al_truthy(&(raw_ok)) {
                    let base = xaire_st_hp(st);
                    let nhp = (base + totb);
                    let m1 = xaire_memcpy_words_loop(mem, base, addr, 0, totb);
                    let m2 = xaire_mem_store(
                        m1,
                        (base + 8 + (idx * 8)),
                        (if al_truthy(&(is_f64)) { "f64" } else { "i64" }),
                        (if al_truthy(&(is_f64)) { xaire_mk_f64(drep) } else { xaire_mk_i64(drep) })
                    );
                    let agen0 = xaire_st_agen(st);
                    let agen1 = if astk.is_none() {
                        agen0
                    } else {
                        xaire_record_alloc_gen(agen0, base, 0, totb, head(head(astk)))
                    };
                    let asize1 = map_put(xaire_st_asize(st), base, totb);
                    let st1 = xaire_st_with_mem(st, xaire_st_pc(st), xaire_st_env(st), agen1, m2, nhp, xaire_st_tc(st), 0, asize1);
                    (true, xaire_mk_href(base, 5), st1)
                } else {
                    let tag_v = xaire_mem_load(mem, (addr + 8), "val");
                    let fs = cons(tag_v, xaire_href_raw_struct_fields(mem, addr, 16, totb, is_f64, None));
                    let nv = xaire_list_to_vec(xaire_list_set(fs, idx, rep_v));
                    (true, xaire_wrap_arena(nv, astk), st)
                }
            }
        }
    }
}

/// Executes rt_b_vec_set / rt_fbip_vec_set / rt_b_put with virtual-heap state updates for raw-struct hrefs,
/// delegating all other receivers to xaire-call-rt.
// !caps: (!io !try)
pub fn xaire_exec_vec_set_or_put(rname: String, vals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState) -> Val {
    if (xaire_list_len(vals) == 3) {
        let (okd, dv) = xaire_deref_live_href(nth(0, vals), xaire_st_dgen(st), xaire_st_agen(st));
        if okd.is_none() {
            (None, dv)
        } else if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) &&
            (nth(2, dv) == 5) &&
            (!xaire_st_mem(st).is_none())) {
            let addr = nth(1, dv);
            let hk = xaire_href_hdr_kind(addr, xaire_st_mem(st));
            if ((hk == 120) || (hk == 152)) {
                let (oks, res, st1) = xaire_raw_struct_set(addr, hk, nth(1, vals), nth(2, vals), rname, st);
                if oks.is_none() {
                    (None, res)
                } else {
                    xaire_return_rvals(vec![res], dsts, is_tail, st1)
                }
            } else {
                let (okr, rvals) = xaire_call_rt(rname, vals, st);
                if okr.is_none() {
                    (None, rvals)
                } else {
                    xaire_return_rvals(rvals, dsts, is_tail, st)
                }
            }
        } else {
            let (okr, rvals) = xaire_call_rt(rname, vals, st);
            if okr.is_none() {
                (None, rvals)
            } else {
                xaire_return_rvals(rvals, dsts, is_tail, st)
            }
        }
    } else {
        let (okr, rvals) = xaire_call_rt(rname, vals, st);
        if okr.is_none() {
            (None, rvals)
        } else {
            xaire_return_rvals(rvals, dsts, is_tail, st)
        }
    }
}

/// Executes `rt_b_write_stdout` / `__xa_b_write-stdout`, emitting raw bytes to stdout (or capturing into TC slot -3 in self-tests) and returning `t`.
// !caps: (!io !try)
pub fn xaire_exec_write_stdout(vals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState) -> Val {
    if (!(xaire_list_len(vals) == 1)) {
        (None, vec![sym("trap"), "arity", "rt_b_write_stdout expects 1 arg"])
    } else {
        let (okd, dv) = xaire_deref(nth(0, vals), xaire_st_dgen(st));
        if okd.is_none() {
            (None, dv)
        } else if (!stringp(dv)) {
            (None, vec![sym("trap"), "type", "rt_b_write_stdout expects string"])
        } else {
            let tc = xaire_st_tc(st);
            let cap = tc.get(-3);
            let st1 = if (pairp(cap) && al_eq(head(cap), sym("capture"))) {
                xaire_st_with_tc(st, map_put(tc, -3, cons(sym("capture"), cons(dv, tail(cap)))))
            } else {
                {
                    write_stdout(dv);
                    st
                }
            };
            let (okr, res) = xaire_return_rvals(vec![true], dsts, is_tail, st1);
            if (!okr.is_none()) {
                (true, res)
            } else {
                (None, vec![sym("xaire-halt"), res, xaire_st_tc(st1)])
            }
        }
    }
}

/// Executes `rt_b_xa_try` / `__xa_b_xa-try`: validates closure before installing a `'try-frame` catch barrier and invokes the 0-arg thunk.
// !caps: (!io !try)
pub fn xaire_exec_xa_try(vals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState) -> Val {
    if (!(xaire_list_len(vals) == 1)) {
        (None, vec![sym("trap"), "arity", "rt_b_xa_try expects 1 arg"])
    } else {
        let clo_v = nth(0, vals);
        let (ok, dc) = xaire_deref(clo_v, xaire_st_dgen(st));
        if ok.is_none() {
            (None, dc)
        } else if (!(al_truthy(&(xaire_tag_head_p(dc, sym("xaire-clo")))))) {
            (None, vec![sym("trap"), "type", "xa-try expects a 0-arg function"])
        } else {
            let nfid = xaire_st_nfid(st);
            let try_fid = nfid;
            let astk = xaire_st_astk(st);
            let tf = vec![
                sym("try-frame"),
                xaire_st_fn(st),
                xaire_st_blk(st),
                xaire_st_pc(st),
                xaire_st_env(st),
                xaire_st_cfid(st),
                xaire_st_cur_clo(st),
                dsts,
                None,
                is_tail,
                xaire_st_kstk(st),
                xaire_list_len(astk)
            ];
            let st_try = vec![
                xaire_st_fn(st),
                xaire_st_blk(st),
                xaire_st_pc(st),
                xaire_st_env(st),
                cons(tf, xaire_st_cstk(st)),
                None,
                astk,
                xaire_st_ngen(st),
                xaire_st_dgen(st),
                xaire_st_agen(st),
                xaire_st_mem(st),
                xaire_st_hp(st),
                xaire_st_tc(st),
                xaire_st_fuel(st),
                xaire_st_cyc(st),
                xaire_st_data(st),
                xaire_st_fmap(st),
                xaire_st_chkf(st),
                (nfid + 1),
                try_fid,
                xaire_st_asize(st),
                xaire_st_cur_clo(st)
            ];
            let (okc, res) = xaire_exec_clo_call(clo_v, None, None, true, st_try);
            if (!okc.is_none()) {
                (true, res)
            } else {
                xaire_unwind_trap(res, st_try)
            }
        }
    }
}

/// Unboxes `(orig-key . val)` entry pairs from a host map for `rt_b_map_fold`.
// local
fn xaire_map_fold_orig_pairs(es: XaaePairList<Val, Val>, acc: XaaePairList<Val, Val>) -> XaaePairList<Val, Val> {
    if es.is_none() {
        reverse(acc)
    } else {
        let e = head(es);
        xaire_map_fold_orig_pairs(tail(es), cons(cons(xaire_mkv_key(head(e), tail(e)), xaire_mkv_val(tail(e))), acc))
    }
}

/// Pushes a `'fold-frame` continuation for remaining entries and invokes `(fn acc k v)` on the head entry.
// local
// !caps: (!io !try)
fn xaire_step_map_fold(clo_v: Val, acc_v: Val, entries: XaaePairList<Val, Val>, dsts: XaaeAnyList, is_tail: bool, st: XaaeState) -> Val {
    let e = head(entries);
    let nfid = xaire_st_nfid(st);
    let astk = xaire_st_astk(st);
    let ff = vec![
        sym("fold-frame"),
        xaire_st_fn(st),
        xaire_st_blk(st),
        xaire_st_pc(st),
        xaire_st_env(st),
        xaire_st_cfid(st),
        xaire_st_cur_clo(st),
        dsts,
        None,
        is_tail,
        xaire_st_kstk(st),
        xaire_list_len(astk),
        clo_v,
        tail(entries)
    ];
    let st_fold = vec![
        xaire_st_fn(st),
        xaire_st_blk(st),
        xaire_st_pc(st),
        xaire_st_env(st),
        cons(ff, xaire_st_cstk(st)),
        xaire_st_kstk(st),
        astk,
        xaire_st_ngen(st),
        xaire_st_dgen(st),
        xaire_st_agen(st),
        xaire_st_mem(st),
        xaire_st_hp(st),
        xaire_st_tc(st),
        xaire_st_fuel(st),
        xaire_st_cyc(st),
        xaire_st_data(st),
        xaire_st_fmap(st),
        xaire_st_chkf(st),
        (nfid + 1),
        nfid,
        xaire_st_asize(st),
        xaire_st_cur_clo(st)
    ];
    xaire_exec_clo_call(clo_v, vec![acc_v, head(e), tail(e)], None, true, st_fold)
}

/// Executes `rt_b_map_fold` / `__xa_b_map-fold`: validates closure and map before folding entries via `'fold-frame`.
// !caps: (!io !try)
pub fn xaire_exec_map_fold(vals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState) -> Val {
    if (!(xaire_list_len(vals) == 3)) {
        (None, vec![sym("trap"), "arity", "rt_b_map_fold expects 3 args"])
    } else {
        let clo_v = nth(0, vals);
        let init_v = nth(1, vals);
        let map_v = nth(2, vals);
        let (okc, dc) = xaire_deref(clo_v, xaire_st_dgen(st));
        if okc.is_none() {
            (None, dc)
        } else if (!(al_truthy(&(xaire_tag_head_p(dc, sym("xaire-clo")))))) {
            (None, vec![sym("trap"), "type", "Expected function"])
        } else {
            let (okm, dm) = xaire_deref_mem(map_v, xaire_st_dgen(st), xaire_st_mem(st));
            if okm.is_none() {
                (None, dm)
            } else if (!mapp(dm)) {
                (None, vec![sym("trap"), "type", "Expected map\n"])
            } else {
                let entries = xaire_map_fold_orig_pairs(xaire_map_entries(dm), None);
                if entries.is_none() {
                    xaire_return_rvals(vec![init_v], dsts, is_tail, st)
                } else {
                    xaire_step_map_fold(clo_v, init_v, entries, dsts, is_tail, st)
                }
            }
        }
    }
}

/// Evaluates `rt_b_force` by invoking the future's wrapped closure thunk in either tail or non-tail position.
// !caps: (!io !try)
pub fn xaire_exec_force(vals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState) -> Val {
    if (!(xaire_list_len(vals) == 1)) {
        (None, vec![sym("trap"), "arity", "rt_b_force expects 1 arg"])
    } else {
        let (okd, dv) = xaire_deref(nth(0, vals), xaire_st_dgen(st));
        if okd.is_none() {
            (None, dv)
        } else if (!(al_truthy(&(xaire_tag_head_p(dv, sym("xaire-fut")))))) {
            (None, vec![
                sym("trap"),
                "type",
                concat("rt_b_force: expected future, got ", xaire_format_val(nth(0, vals)))
            ])
        } else {
            let cstk0 = xaire_st_cstk(st);
            let fid0 = (if al_truthy(&(is_tail)) { xaire_st_cfid(st) } else { xaire_st_nfid(st) });
            let (okc, nst) = xaire_exec_clo_call(nth(1, dv), None, dsts, is_tail, st);
            if okc.is_none() {
                (okc, nst)
            } else if al_truthy(&(is_tail)) {
                (true, xaire_push_task_rec(nst, (if pairp(cstk0) { head(cstk0) } else { None }), fid0))
            } else if (pairp(xaire_st_cstk(nst)) &&
                (!(al_eq(xaire_st_cstk(nst), cstk0))) &&
                al_eq(tail(xaire_st_cstk(nst)), cstk0)) {
                (true, xaire_push_task_rec(nst, head(xaire_st_cstk(nst)), fid0))
            } else {
                (true, nst)
            }
        }
    }
}

/// True when frame record fr is still on the call stack (compared by identity), i.e. the task returning through it
/// has not returned or unwound yet; a nil record (a tail-forced task of the entry frame) stays live.
pub fn xaire_frame_live_p(fr: Val, cstk: XaaeAnyList) -> bool {
    if fr.is_none() {
        true
    } else if cstk.is_none() {
        None
    } else if al_eq(head(cstk), fr) {
        true
    } else {
        xaire_frame_live_p(fr, tail(cstk))
    }
}

/// Drops task records (innermost first) whose task already returned or unwound.
pub fn xaire_live_task_recs(recs: XaaeAnyList, cstk: XaaeAnyList) -> XaaeAnyList {
    if recs.is_none() {
        None
    } else if al_truthy(&(xaire_frame_live_p(head(head(recs)), cstk))) {
        recs
    } else {
        xaire_live_task_recs(tail(recs), cstk)
    }
}

/// Records a forced future body as a task in TC slot -4: (return-frame . first-frame-id), so arenas it opens get the
/// compiled runtime's fresh per-task with-arena budget (xaire-task-arena-depth).
pub fn xaire_push_task_rec(st: XaaeState, fr: Val, fid: i64) -> XaaeState {
    let tc = xaire_st_tc(st);
    let live = xaire_live_task_recs(al_map_get_or(tc, -4, None), xaire_st_cstk(st));
    xaire_st_with_tc(st, map_put(tc, -4, cons(cons(fr, fid), live)))
}

/// Counts arena entries opened by frames with id >= fid (the frames of the innermost live task).
pub fn xaire_count_arenas_from(astk: XaaeArenaStack, fid: i64, acc: i64) -> i64 {
    if astk.is_none() {
        acc
    } else if (tail(head(astk)) >= fid) {
        xaire_count_arenas_from(tail(astk), fid, al_wrap((acc + 1)))
    } else {
        xaire_count_arenas_from(tail(astk), fid, acc)
    }
}

/// Depth that counts toward the 64-level with-arena limit: all open arenas, or inside a forced future body only the
/// ones opened since that task began (the compiled runtime gives every task a fresh budget).
pub fn xaire_task_arena_depth(astk: XaaeArenaStack, cstk: XaaeAnyList, tc: XaaeMemMap) -> i64 {
    let n = xaire_list_len(astk);
    if (n < 64) {
        n
    } else {
        let recs = xaire_live_task_recs(al_map_get_or(tc, -4, None), cstk);
        if recs.is_none() {
            n
        } else {
            xaire_count_arenas_from(astk, tail(head(recs)), 0)
        }
    }
}

/// Dispatches closure calls to AIR module functions (matching explicit, captured, or self-passing
/// arity) or to `__xa_b_*` builtin routines.
// !caps: (!io !try)
pub fn xaire_exec_clo_call(clo_v: Val, call_args: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState) -> Val {
    let (ok, dc) = xaire_deref(clo_v, xaire_st_dgen(st));
    if ok.is_none() {
        (None, dc)
    } else if (!(al_truthy(&(xaire_tag_head_p(dc, sym("xaire-clo")))))) {
        (None, vec![sym("trap"), "type", concat("call.clo: expected closure, got ", xaire_format_val(clo_v))])
    } else {
        let cname = nth(1, dc);
        let caps = nth(2, dc);
        let is_bclo = (pairp(tail(tail(tail(dc)))) && al_eq(nth(3, dc), sym("builtin")));
        let callee = (if al_truthy(&(is_bclo)) { None } else { xaire_st_fmap(st).get(cname) });
        if (!callee.is_none()) {
            let (callee1, fmap1) = xaire_ensure_fn(callee, xaire_st_fmap(st));
            let st1 = (if al_eq(fmap1, xaire_st_fmap(st)) { st } else { map_put(st, 16, fmap1) });
            let nparams = xaire_list_len(al_at(callee1, 2));
            let ncaps = xaire_list_len(caps);
            let nargs = xaire_list_len(call_args);
            if (nparams == nargs) {
                xaire_exec_call_clo(callee1, call_args, clo_v, dsts, is_tail, st1)
            } else if ((ncaps > 0) &&
                (!al_truthy(&(xaire_fn_uses_clo_self_p(callee1)))) &&
                (nparams == (ncaps + nargs))) {
                xaire_exec_call_clo(callee1, xaire_append(caps, call_args), clo_v, dsts, is_tail, st1)
            } else if ((ncaps > 0) && (!al_truthy(&(xaire_fn_uses_clo_self_p(callee1)))) && (nparams == (1 + nargs))) {
                xaire_exec_call_clo(callee1, cons(dc, call_args), clo_v, dsts, is_tail, st1)
            } else {
                (None, vec![sym("trap"), "arity", concat("call.clo arity mismatch to ", cname)])
            }
        } else {
            let bargs = xaire_append(caps, call_args);
            if (cname == "write-stdout") {
                xaire_exec_write_stdout(bargs, dsts, is_tail, st)
            } else if (cname == "xa-try") {
                xaire_exec_xa_try(bargs, dsts, is_tail, st)
            } else if (cname == "map-fold") {
                xaire_exec_map_fold(bargs, dsts, is_tail, st)
            } else if (cname == "force") {
                xaire_exec_force(bargs, dsts, is_tail, st)
            } else if (cname == "vec-set") {
                xaire_exec_vec_set_or_put("rt_b_vec_set", bargs, dsts, is_tail, st)
            } else if (cname == "put") {
                xaire_exec_vec_set_or_put("rt_b_put", bargs, dsts, is_tail, st)
            } else if (cname == "funcall") {
                if bargs.is_none() {
                    (None, vec![sym("trap"), "arity", "rt_b_funcall expects closure"])
                } else {
                    xaire_exec_clo_call(head(bargs), tail(bargs), dsts, is_tail, st)
                }
            } else if (cname == "apply") {
                if (bargs.is_none() || tail(bargs).is_none()) {
                    (None, vec![sym("trap"), "arity", "rt_b_apply expects closure and args"])
                } else {
                    let (oka, args) = xaire_flatten_apply_args(tail(bargs), xaire_st_dgen(st), xaire_st_mem(st), None);
                    if al_truthy(&(oka)) {
                        xaire_exec_clo_call(head(bargs), args, dsts, is_tail, st)
                    } else {
                        (None, args)
                    }
                }
            } else {
                let (okb, rvals) = xaire_call_builtin_vals(cname, bargs, st);
                if al_eq(okb, sym("unknown")) {
                    (None, vec![sym("trap"), "user", concat("call.clo: unknown closure target ", cname)])
                } else if okb.is_none() {
                    (None, rvals)
                } else {
                    xaire_return_rvals(rvals, dsts, is_tail, st)
                }
            }
        }
    }
}

/// Dereferences and flattens the trailing proper-list argument of `rt_b_apply` into individual call arguments.
pub fn xaire_flatten_apply_tail(xs: Val, dgen: XaaeGenSet, mem: XaaeMemMap, acc: XaaeAnyList) -> Val {
    let (ok, dv) = xaire_deref_mem(xs, dgen, mem);
    if ok.is_none() {
        (None, dv)
    } else if dv.is_none() {
        (true, reverse(acc))
    } else if (pairp(dv) && (!al_truthy(&(xaire_raw_p(dv)))) && (!al_truthy(&(xaire_special_val_p(dv))))) {
        let (ok1, el) = xaire_deref(head(dv), dgen);
        if ok1.is_none() {
            (None, el)
        } else {
            xaire_flatten_apply_tail(tail(dv), dgen, mem, cons(el, acc))
        }
    } else {
        (None, vec![sym("trap"), "type", "rt_b_apply expects proper list"])
    }
}

/// Collects leading positional arguments and appends the flattened final list argument for `rt_b_apply`.
pub fn xaire_flatten_apply_args(args: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap, acc: XaaeAnyList) -> Val {
    if args.is_none() {
        (None, vec![sym("trap"), "arity", "rt_b_apply expects closure and list"])
    } else if tail(args).is_none() {
        xaire_flatten_apply_tail(head(args), dgen, mem, acc)
    } else {
        xaire_flatten_apply_args(tail(args), dgen, mem, cons(head(args), acc))
    }
}

/// Binds the instruction operands and interpreter state fields shared by the `xaire-exec-*`
/// opcode-group handlers (expects `inst` and `st` in scope).
// macro
pub fn xaire_with_inst_ctx(body: Val) -> Val {
    vec![sym("let*"), vec![vec![sym("dsts"), vec![sym("nth"), 1, sym("inst")]], vec![sym("op"), vec![sym("nth"), 2, sym("inst")]], vec![sym("args"), vec![sym("nth"), 3, sym("inst")]], vec![sym("facts"), vec![sym("nth"), 4, sym("inst")]], vec![sym("fn"), vec![sym("xaire-st-fn"), sym("st")]], vec![sym("blk"), vec![sym("xaire-st-blk"), sym("st")]], vec![sym("pc"), vec![sym("xaire-st-pc"), sym("st")]], vec![sym("env"), vec![sym("xaire-st-env"), sym("st")]], vec![sym("vt"), vec![sym("at"), sym("fn"), 6]], vec![sym("astk"), vec![sym("xaire-st-astk"), sym("st")]], vec![sym("ngen"), vec![sym("xaire-st-ngen"), sym("st")]], vec![sym("dgen"), vec![sym("xaire-st-dgen"), sym("st")]], vec![sym("mem"), vec![sym("xaire-st-mem"), sym("st")]], vec![sym("chkf"), vec![sym("xaire-st-chkf"), sym("st")]], vec![sym("mdata"), vec![sym("xaire-st-data"), sym("st")]], vec![sym("fmap"), vec![sym("xaire-st-fmap"), sym("st")]]], unquote_splicing(body)]
}

/// AIR-H constants, `h.null?`/`h.is` kind predicates, `h.check` and `h.refine` fact checks.
// local
// !caps: (!io !try)
fn xaire_exec_h_pred(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_inst_ctx({
        let __xar_case_k = head(inst);
        if __xar_case_k == sym("h.const") {
            if args.is_none() {
                (None, vec![sym("trap"), "arity", "h.const expects 1 arg"])
            } else {
                let op0 = nth(0, args);
                let t0 = head(op0);
                if al_eq(t0, sym("imm-i")) {
                    let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![nth(1, op0)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                    if ok2.is_none() {
                        (None, nenv)
                    } else {
                        (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                    }
                } else if al_eq(t0, sym("imm-f")) {
                    let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![nth(1, op0)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                    if ok2.is_none() {
                        (None, nenv)
                    } else {
                        (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                    }
                } else {
                    let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                    if ok.is_none() {
                        (None, vals)
                    } else {
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vals, env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.null?") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "h.null? expects 1 arg"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, dv) = xaire_deref_mem(nth(0, vals), dgen, mem);
                    if okd.is_none() {
                        (None, dv)
                    } else {
                        let (ok2, nenv) = xaire_bind_dsts_loop(
        dsts,
        vec![xaire_mk_b1(dv.is_none())],
        env,
        facts,
        chkf,
        dgen,
        mem,
        al_at(fn_, 1)
    );
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.is") {
            if ((xaire_list_len(args) < 2) || (!(al_eq(head(nth(0, args)), sym("imm-kind"))))) {
                (None, vec![sym("trap"), "arity", "h.is expects kind and val"])
            } else {
                let kname = nth(1, nth(0, args));
                let (ok, vals) = xaire_eval_ops(tail(args), env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okk, res) = xaire_val_is_kind_p(nth(0, vals), kname, dgen, mem);
                    if okk.is_none() {
                        (None, res)
                    } else {
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![xaire_mk_b1(res)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.check") {
            if ((xaire_list_len(args) < 2) || (!(al_eq(head(nth(0, args)), sym("imm-kind"))))) {
                (None, vec![sym("trap"), "arity", "h.check expects kind and val"])
            } else {
                let kname = nth(1, nth(0, args));
                let (ok, vals) = xaire_eval_ops(tail(args), env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okk, res) = xaire_val_is_kind_p(nth(0, vals), kname, dgen, mem);
                    if okk.is_none() {
                        (None, res)
                    } else if res.is_none() {
                        (None, vec![sym("trap"), "type", concat("h.check failed: expected ", kname)])
                    } else {
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vals, env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.refine") {
            if ((xaire_list_len(args) < 2) || (!(al_eq(head(nth(1, args)), sym("imm-fact"))))) {
                (None, vec![sym("trap"), "arity", "h.refine expects val and fact"])
            } else {
                let rfact = nth(1, nth(1, args));
                let (ok, val0) = xaire_eval_op(nth(0, args), env, mdata, vt);
                if ok.is_none() {
                    (None, val0)
                } else {
                    let (okc, err) = if al_truthy(&(chkf)) {
        xaire_check_fact(val0, rfact, env, dgen, mem, concat(al_at(fn_, 1), " h.refine"))
    } else {
        (true, None)
    };
                    if okc.is_none() {
                        (None, err)
                    } else {
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![val0], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else {
            (None, vec![sym("trap"), "user", concat("unsupported instruction: ", op)])
        }
    })
}

/// AIR-H generic/fixnum arithmetic, comparisons, f64 boxing and `h.cons`/`h.car`/`h.cdr`.
// local
// !caps: (!io !try)
fn xaire_exec_h_arith(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_inst_ctx({
        let __xar_case_k = head(inst);
        if __xar_case_k == sym("h.add") || __xar_case_k == sym("h.sub") || __xar_case_k == sym("h.mul") || __xar_case_k == sym("h.div") || __xar_case_k == sym("h.mod") {
            if (xaire_list_len(args) < 2) {
                (None, vec![sym("trap"), "arity", concat(op, " expects 2 args")])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (ok1, dv0) = xaire_deref_mem(nth(0, vals), dgen, mem);
                    if ok1.is_none() {
                        (None, dv0)
                    } else {
                        let (ok2, dv1) = xaire_deref_mem(nth(1, vals), dgen, mem);
                        if ok2.is_none() {
                            (None, dv1)
                        } else {
                            let (ok3, res) = xaire_eval_h_num_op(op, dv0, dv1, astk);
                            if ok3.is_none() {
                                (None, res)
                            } else {
                                let (ok4, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                                if ok4.is_none() {
                                    (None, nenv)
                                } else {
                                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                                }
                            }
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.fx.add") || __xar_case_k == sym("h.fx.sub") || __xar_case_k == sym("h.fx.mul") || __xar_case_k == sym("h.fx.div") || __xar_case_k == sym("h.fx.mod") || __xar_case_k == sym("h.fx.and") || __xar_case_k == sym("h.fx.or") || __xar_case_k == sym("h.fx.xor") || __xar_case_k == sym("h.fx.shl") || __xar_case_k == sym("h.fx.shr") {
            if (xaire_list_len(args) < 2) {
                (None, vec![sym("trap"), "arity", concat(op, " expects 2 args")])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, dvals) = xaire_deref_list(vals, dgen, None);
                    if okd.is_none() {
                        (None, dvals)
                    } else {
                        let (ok3, res) = xaire_eval_h_fx_op(op, nth(0, dvals), nth(1, dvals));
                        if ok3.is_none() {
                            (None, res)
                        } else {
                            let (ok4, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                            if ok4.is_none() {
                                (None, nenv)
                            } else {
                                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                            }
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.lt") || __xar_case_k == sym("h.le") || __xar_case_k == sym("h.gt") || __xar_case_k == sym("h.ge") || __xar_case_k == sym("h.num.eq") || __xar_case_k == sym("h.fx.eq") || __xar_case_k == sym("h.fx.lt") || __xar_case_k == sym("h.fx.le") || __xar_case_k == sym("h.fx.gt") || __xar_case_k == sym("h.fx.ge") || __xar_case_k == sym("h.eq") || __xar_case_k == sym("h.ne") || __xar_case_k == sym("h.equal") {
            if (xaire_list_len(args) < 2) {
                (None, vec![sym("trap"), "arity", concat(op, " expects 2 args")])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, dvals) = xaire_deref_list(vals, dgen, None);
                    if okd.is_none() {
                        (None, dvals)
                    } else {
                        let (ok3, res) = xaire_eval_h_cmp(op, nth(0, dvals), nth(1, dvals), dgen, mem);
                        if ok3.is_none() {
                            (None, res)
                        } else {
                            let (ok4, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                            if ok4.is_none() {
                                (None, nenv)
                            } else {
                                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                            }
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.f64.box") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "h.f64.box expects 1 arg"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let fv = xaire_unwrap_f64(nth(0, vals));
                    if (!f64p(fv)) {
                        (None, vec![sym("trap"), "type", "h.f64.box expects f64"])
                    } else {
                        let res = xaire_wrap_arena(fv, astk);
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.f64.unbox") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "h.f64.unbox expects 1 arg"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, dv) = xaire_deref_mem(nth(0, vals), dgen, mem);
                    if okd.is_none() {
                        (None, dv)
                    } else {
                        let fv = (if f64p(dv) { dv } else { (if numberp(dv) { f64(dv) } else { None }) });
                        if (!f64p(fv)) {
                            (None, vec![sym("trap"), "type", "h.f64.unbox expects boxed f64 or int"])
                        } else {
                            let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![xaire_mk_f64(fv)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                            if ok2.is_none() {
                                (None, nenv)
                            } else {
                                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                            }
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.cons") {
            if (xaire_list_len(args) < 2) {
                (None, vec![sym("trap"), "arity", "h.cons expects 2 args"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let res = xaire_wrap_arena(cons(nth(0, vals), nth(1, vals)), astk);
                    let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                    if ok2.is_none() {
                        (None, nenv)
                    } else {
                        (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                    }
                }
            }
        } else if __xar_case_k == sym("h.car") || __xar_case_k == sym("h.cdr") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", concat(op, " expects 1 arg")])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, dv) = xaire_deref_mem(nth(0, vals), dgen, mem);
                    if okd.is_none() {
                        (None, dv)
                    } else if dv.is_none() {
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![None], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    } else if ((!pairp(dv)) || al_truthy(&(xaire_raw_p(dv))) || al_truthy(&(xaire_special_val_p(dv)))) {
                        (None, vec![sym("trap"), "type", concat(op, ": expected pair")])
                    } else {
                        let res = (if (op == "h.car") { head(dv) } else { tail(dv) });
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else {
            (None, vec![sym("trap"), "user", concat("unsupported instruction: ", op)])
        }
    })
}

/// AIR-H vector construction, `h.vec.len` and bounds-checked `h.vec.ref` (host and AIR-L heap vectors).
// local
// !caps: (!io !try)
fn xaire_exec_h_vec(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_inst_ctx({
        let __xar_case_k = head(inst);
        if __xar_case_k == sym("h.vec.new") {
            let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
            if ok.is_none() {
                (None, vals)
            } else {
                let res = xaire_wrap_arena(xaire_list_to_vec(vals), astk);
                let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                if ok2.is_none() {
                    (None, nenv)
                } else {
                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                }
            }
        } else if __xar_case_k == sym("h.vec.len") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "h.vec.len expects 1 arg"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, dv) = xaire_deref(nth(0, vals), dgen);
                    if okd.is_none() {
                        (None, dv)
                    } else if vecp(dv) {
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![dv.len()], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
                        let (ok2, nenv) = xaire_bind_dsts_loop(
        dsts,
        vec![xaire_list_len(nth(2, dv))],
        env,
        facts,
        chkf,
        dgen,
        mem,
        al_at(fn_, 1)
    );
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    } else if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) && (nth(2, dv) == 5)) {
                        let addr = nth(1, dv);
                        let hk = xaire_href_hdr_kind(addr, mem);
                        let vlen = (if (numberp(hk) && (hk == 104)) { xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64")) } else { (if (numberp(hk) && ((hk == 120) || (hk == 152))) { al_div((xaire_href_totb(addr, mem) - 8), 8) } else { None }) });
                        if vlen.is_none() {
                            (None, vec![sym("trap"), "type", "h.vec.len expects vec or struct"])
                        } else {
                            let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![vlen], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                            if ok2.is_none() {
                                (None, nenv)
                            } else {
                                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                            }
                        }
                    } else {
                        (None, vec![sym("trap"), "type", "h.vec.len expects vec or struct"])
                    }
                }
            }
        } else if __xar_case_k == sym("h.vec.ref") {
            if (xaire_list_len(args) < 2) {
                (None, vec![sym("trap"), "arity", "h.vec.ref expects 2 args"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, dv) = xaire_deref(nth(0, vals), dgen);
                    if okd.is_none() {
                        (None, dv)
                    } else if vecp(dv) {
                        let (oki, idx) = xaire_resolve_idx(nth(1, vals), dv.len(), "h.vec.ref");
                        if oki.is_none() {
                            (None, idx)
                        } else {
                            let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![al_vec_ref(dv, idx)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                            if ok2.is_none() {
                                (None, nenv)
                            } else {
                                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                            }
                        }
                    } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
                        let fs = nth(2, dv);
                        let (oki, idx) = xaire_resolve_idx(nth(1, vals), xaire_list_len(fs), "h.vec.ref");
                        if oki.is_none() {
                            (None, idx)
                        } else {
                            let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![nth(idx, fs)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                            if ok2.is_none() {
                                (None, nenv)
                            } else {
                                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                            }
                        }
                    } else if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) && (nth(2, dv) == 5)) {
                        let addr = nth(1, dv);
                        let hk = xaire_href_hdr_kind(addr, mem);
                        if (numberp(hk) && (hk == 104)) {
                            let vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"));
                            let (oki, idx) = xaire_resolve_idx(nth(1, vals), vlen, "h.vec.ref");
                            if oki.is_none() {
                                (None, idx)
                            } else {
                                let (ok2, nenv) = xaire_bind_dsts_loop(
        dsts,
        vec![xaire_mem_load(mem, (addr + 16 + (idx * 8)), "val")],
        env,
        facts,
        chkf,
        dgen,
        mem,
        al_at(fn_, 1)
    );
                                if ok2.is_none() {
                                    (None, nenv)
                                } else {
                                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                                }
                            }
                        } else if (numberp(hk) && ((hk == 120) || (hk == 152))) {
                            let nfields = al_div((xaire_href_totb(addr, mem) - 8), 8);
                            let (oki, idx) = xaire_resolve_idx(nth(1, vals), nfields, "h.vec.ref");
                            if oki.is_none() {
                                (None, idx)
                            } else {
                                let rv = (if (idx == 0) { xaire_mem_load(mem, (addr + 8), "val") } else { (if (hk == 120) { xaire_wrap_arena(xaire_unwrap_f64(xaire_mem_load(mem, (addr + 16 + ((idx - 1) * 8)), "f64")), astk) } else { {
                                    let iv = xaire_unwrap_int(xaire_mem_load(mem, (addr + 16 + ((idx - 1) * 8)), "i64"));
                                    if al_truthy(&(xaire_fixnum_p(iv))) {
                                        iv
                                    } else {
                                        xaire_wrap_arena(iv, astk)
                                    }
                                } }) });
                                let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![rv], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                                if ok2.is_none() {
                                    (None, nenv)
                                } else {
                                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                                }
                            }
                        } else {
                            (None, vec![sym("trap"), "type", "h.vec.ref expects vec or struct"])
                        }
                    } else {
                        (None, vec![sym("trap"), "type", "h.vec.ref expects vec or struct"])
                    }
                }
            }
        } else {
            (None, vec![sym("trap"), "user", concat("unsupported instruction: ", op)])
        }
    })
}

/// AIR-H `h.vec.set[.reuse]` across host, struct and heap vectors, plus `h.str.len`/`h.str.byte`/`h.str.cat`.
// local
// !caps: (!io !try)
fn xaire_exec_h_vec_set_str(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_inst_ctx({
        let __xar_case_k = head(inst);
        if __xar_case_k == sym("h.vec.set") || __xar_case_k == sym("h.vec.set.reuse") {
            if (xaire_list_len(args) < 3) {
                (None, vec![sym("trap"), "arity", concat(op, " expects 3 args")])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, dv) = xaire_deref_live_href(nth(0, vals), dgen, xaire_st_agen(st));
                    if okd.is_none() {
                        (None, dv)
                    } else if vecp(dv) {
                        let (oki, idx) = xaire_resolve_idx(nth(1, vals), dv.len(), op);
                        if oki.is_none() {
                            (None, idx)
                        } else {
                            let res = xaire_wrap_arena(vec_set(dv, idx, nth(2, vals)), astk);
                            let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                            if ok2.is_none() {
                                (None, nenv)
                            } else {
                                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                            }
                        }
                    } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
                        let fs = nth(2, dv);
                        let sk = nth(1, dv);
                        let (oki, idx) = xaire_resolve_idx(nth(1, vals), xaire_list_len(fs), op);
                        if oki.is_none() {
                            (None, idx)
                        } else {
                            let (okv, drep) = xaire_deref_mem(nth(2, vals), dgen, mem);
                            if okv.is_none() {
                                (None, drep)
                            } else {
                                let keep_raw = (if (sk == "raw-f64-struct") { ((idx > 0) && f64p(drep)) } else { (if (sk == "raw-i64-struct") { (
                                    (idx > 0) &&
                                    (numberp(drep) && ((!f64p(drep)) && ((drep >= xaire_i64_min()) && (drep <= xaire_i64_max()))))
                                ) } else { true }) });
                                let nfs = xaire_list_set(fs, idx, nth(2, vals));
                                let res = xaire_wrap_arena(
                                    (if al_truthy(&(keep_raw)) { xaire_mk_struct(sk, nfs) } else { xaire_list_to_vec(nfs) }),
                                    astk
                                );
                                let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                                if ok2.is_none() {
                                    (None, nenv)
                                } else {
                                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                                }
                            }
                        }
                    } else if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) && (nth(2, dv) == 5) && (!mem.is_none())) {
                        let addr = nth(1, dv);
                        let hk = xaire_href_hdr_kind(addr, mem);
                        if (numberp(hk) && (hk == 104)) {
                            let vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"));
                            let (oki, idx) = xaire_resolve_idx(nth(1, vals), vlen, op);
                            if oki.is_none() {
                                (None, idx)
                            } else {
                                let nv = xaire_list_to_vec(xaire_href_vec_to_list(mem, addr, 0, vlen, None));
                                let res = xaire_wrap_arena(vec_set(nv, idx, nth(2, vals)), astk);
                                let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                                if ok2.is_none() {
                                    (None, nenv)
                                } else {
                                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                                }
                            }
                        } else if (numberp(hk) && ((hk == 120) || (hk == 152))) {
                            let (oks, res, st1) = xaire_raw_struct_set(addr, hk, nth(1, vals), nth(2, vals), op, st);
                            if oks.is_none() {
                                (None, res)
                            } else {
                                let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, xaire_st_mem(st1), al_at(fn_, 1));
                                if ok2.is_none() {
                                    (None, nenv)
                                } else {
                                    (true, xaire_st_with_pc(st1, fn_, blk, al_wrap((pc + 1)), nenv))
                                }
                            }
                        } else {
                            (None, vec![sym("trap"), "type", concat(op, " expects vec or struct")])
                        }
                    } else {
                        (None, vec![sym("trap"), "type", concat(op, " expects vec or struct")])
                    }
                }
            }
        } else if __xar_case_k == sym("h.str.len") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "h.str.len expects 1 arg"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, dv) = xaire_deref(nth(0, vals), dgen);
                    if okd.is_none() {
                        (None, dv)
                    } else if (!stringp(dv)) {
                        (None, vec![sym("trap"), "type", "h.str.len expects string"])
                    } else {
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![dv.len()], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.str.byte") {
            if (xaire_list_len(args) < 2) {
                (None, vec![sym("trap"), "arity", "h.str.byte expects 2 args"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, dv) = xaire_deref(nth(0, vals), dgen);
                    if okd.is_none() {
                        (None, dv)
                    } else if (!stringp(dv)) {
                        (None, vec![sym("trap"), "type", "h.str.byte expects string"])
                    } else {
                        let (oki, idx) = xaire_resolve_idx(nth(1, vals), dv.len(), "h.str.byte");
                        if oki.is_none() {
                            (None, idx)
                        } else {
                            let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![al_at(dv, idx)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                            if ok2.is_none() {
                                (None, nenv)
                            } else {
                                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                            }
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.str.cat") {
            let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
            if ok.is_none() {
                (None, vals)
            } else {
                let (okd, dvals) = xaire_deref_list(vals, dgen, None);
                if okd.is_none() {
                    (None, dvals)
                } else if (!al_truthy(&(xaire_all_strs_p(dvals)))) {
                    (None, vec![sym("trap"), "type", "h.str.cat expects strings"])
                } else {
                    let res = xaire_wrap_arena(bytes_concat(dvals), astk);
                    let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                    if ok2.is_none() {
                        (None, nenv)
                    } else {
                        (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                    }
                }
            }
        } else {
            (None, vec![sym("trap"), "user", concat("unsupported instruction: ", op)])
        }
    })
}

/// AIR-H map get/put, `h.rev.reuse`, struct construction/access and closure creation.
// local
// !caps: (!io !try)
fn xaire_exec_h_map_struct(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_inst_ctx({
        let __xar_case_k = head(inst);
        if __xar_case_k == sym("h.map.get") {
            if (xaire_list_len(args) < 2) {
                (None, vec![sym("trap"), "arity", "h.map.get expects 2 args"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, dm) = xaire_deref(nth(0, vals), dgen);
                    if okd.is_none() {
                        (None, dm)
                    } else {
                        let (okc, err) = xaire_check_no_dead_wl(vec![nth(1, vals)], dgen, xaire_st_agen(st));
                        if okc.is_none() {
                            (None, err)
                        } else {
                            let (okd2, dk) = xaire_deref(nth(1, vals), dgen);
                            if okd2.is_none() {
                                (None, dk)
                            } else if (!mapp(dm)) {
                                (None, vec![sym("trap"), "type", "h.map.get expects map"])
                            } else {
                                let (ok2, nenv) = xaire_bind_dsts_loop(
        dsts,
        vec![xaire_map_get_key(dm, dk, mem)],
        env,
        facts,
        chkf,
        dgen,
        mem,
        al_at(fn_, 1)
    );
                                if ok2.is_none() {
                                    (None, nenv)
                                } else {
                                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                                }
                            }
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.map.put") || __xar_case_k == sym("h.map.put.reuse") {
            if (xaire_list_len(args) < 3) {
                (None, vec![sym("trap"), "arity", concat(op, " expects 3 args")])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, dm) = xaire_deref(nth(0, vals), dgen);
                    if okd.is_none() {
                        (None, dm)
                    } else {
                        let (okc, err) = xaire_check_no_dead_wl(vec![nth(1, vals)], dgen, xaire_st_agen(st));
                        if okc.is_none() {
                            (None, err)
                        } else {
                            let (okd2, dk) = xaire_deref(nth(1, vals), dgen);
                            if okd2.is_none() {
                                (None, dk)
                            } else if (!mapp(dm)) {
                                (None, vec![sym("trap"), "type", concat(op, " expects map")])
                            } else {
                                let res = xaire_wrap_arena(xaire_map_put_key(dm, dk, nth(2, vals), mem), astk);
                                let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                                if ok2.is_none() {
                                    (None, nenv)
                                } else {
                                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                                }
                            }
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.rev.reuse") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "h.rev.reuse expects 1 or 2 args"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let tail_2 = (if (xaire_list_len(vals) >= 2) { nth(1, vals) } else { None });
                    let (okr, revl) = xaire_rev_append_deref(nth(0, vals), tail_2, dgen, mem);
                    if okr.is_none() {
                        (None, revl)
                    } else {
                        let res = xaire_wrap_arena(revl, astk);
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.struct.new") {
            let has_k = (pairp(args) && al_eq(head(nth(0, args)), sym("imm-kind")));
            let kname = (if al_truthy(&(has_k)) { nth(1, nth(0, args)) } else { "vec" });
            let fargs = (if al_truthy(&(has_k)) { tail(args) } else { args });
            let (ok, vals) = xaire_eval_ops(fargs, env, mdata, vt);
            if ok.is_none() {
                (None, vals)
            } else {
                let res = xaire_wrap_arena(xaire_mk_struct(kname, vals), astk);
                let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                if ok2.is_none() {
                    (None, nenv)
                } else {
                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                }
            }
        } else if __xar_case_k == sym("h.struct.get") {
            let has_k = (pairp(args) && al_eq(head(nth(0, args)), sym("imm-kind")));
            let kname = (if al_truthy(&(has_k)) { nth(1, nth(0, args)) } else { None });
            let rem = (if al_truthy(&(has_k)) { tail(args) } else { args });
            if (xaire_list_len(rem) < 2) {
                (None, vec![sym("trap"), "arity", "h.struct.get expects struct and index"])
            } else {
                let (ok, vals) = xaire_eval_ops(rem, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, ds) = xaire_deref(nth(0, vals), dgen);
                    if okd.is_none() {
                        (None, ds)
                    } else {
                        let idx = xaire_unwrap_strict_int(nth(1, vals));
                        if idx.is_none() {
                            (None, vec![sym("trap"), "type", "h.struct.get expects int index"])
                        } else if al_truthy(&(xaire_tag_head_p(ds, sym("xaire-struct")))) {
                            if ((!kname.is_none()) && (!(kname == nth(1, ds)))) {
                                (None, vec![sym("trap"), "type", concat("h.struct.get kind mismatch: expected ", kname)])
                            } else {
                                let fs = nth(2, ds);
                                if ((idx < 0) || (idx >= xaire_list_len(fs))) {
                                    (None, vec![sym("trap"), "bounds", "h.struct.get index out of bounds"])
                                } else {
                                    let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![nth(idx, fs)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                                    if ok2.is_none() {
                                        (None, nenv)
                                    } else {
                                        (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                                    }
                                }
                            }
                        } else if vecp(ds) {
                            if ((idx < 0) || (idx >= ds.len())) {
                                (None, vec![sym("trap"), "bounds", "h.struct.get index out of bounds"])
                            } else {
                                let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![al_vec_ref(ds, idx)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                                if ok2.is_none() {
                                    (None, nenv)
                                } else {
                                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                                }
                            }
                        } else {
                            (None, vec![sym("trap"), "type", "h.struct.get expects struct or vec"])
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.clo.new") {
            if ((xaire_list_len(args) < 1) || (nth(1, nth(0, args))).is_none()) {
                (None, vec![sym("trap"), "arity", "h.clo.new expects closure fn name"])
            } else {
                let cname = nth(1, nth(0, args));
                let (ok, caps) = xaire_eval_ops(tail(args), env, mdata, vt);
                if ok.is_none() {
                    (None, caps)
                } else {
                    let clo = if (stringp(cname) &&
                            (cname.len() > 7) &&
                            ((&cname[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_b_")) {
                        vec![
                            sym("xaire-clo"),
                            (&cname[7..cname.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                            caps,
                            sym("builtin")
                        ]
                    } else {
                        xaire_mk_clo(cname, caps)
                    };
                    let res = xaire_wrap_arena(clo, astk);
                    let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                    if ok2.is_none() {
                        (None, nenv)
                    } else {
                        (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                    }
                }
            }
        } else {
            (None, vec![sym("trap"), "user", concat("unsupported instruction: ", op)])
        }
    })
}

/// AIR-H catch frames, generational arena enter/exit with evacuation, and `h.fuel` accounting.
// local
// !caps: (!io !try)
fn xaire_exec_h_region(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_inst_ctx({
        let __xar_case_k = head(inst);
        if __xar_case_k == sym("h.catch.enter") {
            if ((xaire_list_len(args) < 1) || (!(al_eq(head(nth(0, args)), sym("blk-ref"))))) {
                (None, vec![sym("trap"), "arity", "h.catch.enter expects handler block"])
            } else {
                let bref = nth(0, args);
                let hname = nth(1, bref);
                let harg_ops = nth(2, bref);
                let (ok, hargs) = xaire_eval_ops(harg_ops, env, mdata, vt);
                if ok.is_none() {
                    (None, hargs)
                } else {
                    let nenv = xaire_save_result_count(env, sym("xaire-catch-results"), hname, None);
                    let cf = vec![xaire_st_cfid(st), fn_, hname, nenv, xaire_list_len(astk), hargs, xaire_st_cur_clo(st)];
                    let nkstk = cons(cf, xaire_st_kstk(st));
                    (true, vec![
                        fn_,
                        blk,
                        al_wrap((pc + 1)),
                        nenv,
                        st[4],
                        nkstk,
                        astk,
                        ngen,
                        dgen,
                        st[9],
                        mem,
                        st[11],
                        st[12],
                        (st[13] - 1),
                        (st[14] + 1),
                        mdata,
                        fmap,
                        chkf,
                        st[18],
                        st[19],
                        st[20],
                        st[21]
                    ])
                }
            }
        } else if __xar_case_k == sym("h.catch.exit") {
            let kstk = xaire_st_kstk(st);
            if (kstk.is_none() || (!(nth(0, head(kstk)) == xaire_st_cfid(st)))) {
                (None, vec![sym("trap"), "user", "h.catch.exit without active catch frame in current call"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (ok2, nenv) = if dsts.is_none() {
        (true, env)
    } else {
        xaire_bind_dsts_loop(dsts, vals, env, facts, chkf, dgen, mem, al_at(fn_, 1))
    };
                    if ok2.is_none() {
                        (None, nenv)
                    } else {
                        (true, vec![
                            fn_,
                            blk,
                            al_wrap((pc + 1)),
                            xaire_save_result_count(nenv, sym("xaire-catch-results"), nth(2, head(kstk)), xaire_result_count_attr(nth(6, inst), args, env)),
                            st[4],
                            tail(kstk),
                            astk,
                            ngen,
                            dgen,
                            st[9],
                            mem,
                            st[11],
                            st[12],
                            (st[13] - 1),
                            (st[14] + 1),
                            mdata,
                            fmap,
                            chkf,
                            st[18],
                            st[19],
                            st[20],
                            st[21]
                        ])
                    }
                }
            }
        } else if __xar_case_k == sym("h.arena.enter") {
            if (xaire_task_arena_depth(astk, st[4], st[12]) >= 64) {
                (None, vec![sym("trap"), "user", "with-arena nesting depth exceeded"])
            } else {
                let nastk = cons(cons(ngen, xaire_st_cfid(st)), astk);
                (true, vec![
                    fn_,
                    blk,
                    al_wrap((pc + 1)),
                    env,
                    st[4],
                    st[5],
                    nastk,
                    (ngen + 1),
                    dgen,
                    st[9],
                    mem,
                    st[11],
                    st[12],
                    (st[13] - 1),
                    (st[14] + 1),
                    mdata,
                    fmap,
                    chkf,
                    st[18],
                    st[19],
                    st[20],
                    st[21]
                ])
            }
        } else if __xar_case_k == sym("h.arena.exit") {
            if (astk.is_none() || (!(tail(head(astk)) == xaire_st_cfid(st)))) {
                (None, vec![sym("trap"), "user", "h.arena.exit without active arena in current frame"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let cur_gen = head(head(astk));
                    let rest_astk = tail(astk);
                    let outer_gen = (if rest_astk.is_none() { 0 } else { head(head(rest_astk)) });
                    let evst = vec![mem, xaire_st_hp(st), xaire_st_agen(st), xaire_st_asize(st)];
                    let (oke, eres) = xaire_evacuate_list(vals, dgen, outer_gen, evst, None);
                    if oke.is_none() {
                        (None, eres)
                    } else {
                        let evac_vals = head(eres);
                        let nev = tail(eres);
                        let nmem = nth(0, nev);
                        let nhp = nth(1, nev);
                        let nagen = nth(2, nev);
                        let nasize = nth(3, nev);
                        let ndgen = map_put(dgen, cur_gen, true);
                        let count = xaire_result_count_attr(nth(6, inst), args, env);
                        let renv = if (pairp(dsts) && pairp(tail(dsts))) {
                            xaire_save_result_count(env, sym("xaire-call-results"), nth(0, head(dsts)), count)
                        } else {
                            env
                        };
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, evac_vals, renv, facts, chkf, ndgen, nmem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, vec![
                                fn_,
                                blk,
                                al_wrap((pc + 1)),
                                nenv,
                                st[4],
                                st[5],
                                rest_astk,
                                ngen,
                                ndgen,
                                nagen,
                                nmem,
                                nhp,
                                st[12],
                                (st[13] - 1),
                                (st[14] + 1),
                                mdata,
                                fmap,
                                chkf,
                                st[18],
                                st[19],
                                nasize,
                                st[21]
                            ])
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.fuel") {
            let (ok1, amt) = if args.is_none() {
        (true, 1)
    } else {
        {
            let (okv, fv) = xaire_eval_op(nth(0, args), env, mdata, vt);
            if okv.is_none() {
                (None, fv)
            } else {
                let iv = xaire_unwrap_strict_int(fv);
                if numberp(iv) {
                    (true, iv)
                } else {
                    (None, vec![sym("trap"), "type", "h.fuel expects integer amount"])
                }
            }
        }
    };
            if ok1.is_none() {
                (None, amt)
            } else if (amt < 0) {
                (None, vec![sym("trap"), "bounds", "h.fuel negative amount"])
            } else {
                let cost = (if (amt > 0) { amt } else { 1 });
                let nf = (xaire_st_fuel(st) - cost);
                if (nf < 0) {
                    (None, vec![sym("trap"), "fuel", "h.fuel exhausted"])
                } else {
                    (true, vec![
                        fn_,
                        blk,
                        al_wrap((pc + 1)),
                        env,
                        st[4],
                        st[5],
                        astk,
                        ngen,
                        dgen,
                        st[9],
                        mem,
                        st[11],
                        st[12],
                        nf,
                        (st[14] + cost),
                        mdata,
                        fmap,
                        chkf,
                        st[18],
                        st[19],
                        st[20],
                        st[21]
                    ])
                }
            }
        } else {
            (None, vec![sym("trap"), "user", concat("unsupported instruction: ", op)])
        }
    })
}

/// AIR-H `h.case` dispatch and the `call`/`call.clo`/`call.ext`/`call.rt`/`h.mv.call` call family.
// local
// !caps: (!io !try)
fn xaire_exec_h_calls(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_inst_ctx({
        let __xar_case_k = head(inst);
        if __xar_case_k == sym("h.case") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "h.case expects scrutinee"])
            } else {
                let (ok, v0) = xaire_eval_op(nth(0, args), env, mdata, vt);
                if ok.is_none() {
                    (None, v0)
                } else {
                    let (okd, dv) = xaire_deref(v0, dgen);
                    if okd.is_none() {
                        (None, dv)
                    } else {
                        let bref = xaire_match_case_arms(dv, tail(args), dgen);
                        if bref.is_none() {
                            (None, vec![sym("trap"), "bounds", "h.case: no matching arm and no default"])
                        } else {
                            xaire_jump_to_blk(st, fn_, nth(1, bref), nth(2, bref))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("call") || __xar_case_k == sym("call.u") {
            if ((xaire_list_len(args) < 1) || (nth(1, nth(0, args))).is_none()) {
                (None, vec![sym("trap"), "arity", concat(op, " expects callee")])
            } else {
                let cname = nth(1, nth(0, args));
                let callee = fmap.get(cname);
                if callee.is_none() {
                    (None, vec![sym("trap"), "user", concat("unknown function: ", cname)])
                } else {
                    let (ok, vals) = xaire_eval_ops(tail(args), env, mdata, vt);
                    if ok.is_none() {
                        (None, vals)
                    } else {
                        xaire_exec_call(callee, vals, dsts, None, st)
                    }
                }
            }
        } else if __xar_case_k == sym("call.clo") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "call.clo expects closure"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    xaire_exec_clo_call(head(vals), tail(vals), dsts, None, st)
                }
            }
        } else if __xar_case_k == sym("call.ext") || __xar_case_k == sym("call.ext.raw") {
            if ((xaire_list_len(args) < 2) ||
                (!(al_eq(head(nth(0, args)), sym("imm-sym")))) ||
                (!(al_eq(head(nth(1, args)), sym("imm-i")))) ||
                (nth(1, nth(1, args)) < 0)) {
                (None, vec![sym("trap"), "arity", concat(op, " expects (sym C_NAME) (i nfixed) metadata operands")])
            } else {
                let cname = nth(1, nth(0, args));
                (None, vec![sym("trap"), "cap", concat(op, " not supported in alien-air-eval interpreter: ", cname)])
            }
        } else if __xar_case_k == sym("call.rt") {
            if ((xaire_list_len(args) < 1) || (nth(1, nth(0, args))).is_none()) {
                (None, vec![sym("trap"), "arity", "call.rt expects runtime fn"])
            } else {
                let rname = nth(1, nth(0, args));
                let cfn = fmap.get(nth(1, nth(0, args)));
                let (ok, vals) = xaire_eval_ops(tail(args), env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else if (!cfn.is_none()) {
                    xaire_exec_call(cfn, vals, dsts, None, st)
                } else if (rname == "rt_b_funcall") {
                    if (xaire_list_len(vals) < 1) {
                        (None, vec![sym("trap"), "arity", "rt_b_funcall expects closure"])
                    } else {
                        xaire_exec_clo_call(head(vals), tail(vals), dsts, None, st)
                    }
                } else if (rname == "rt_b_apply") {
                    if (xaire_list_len(vals) < 2) {
                        (None, vec![sym("trap"), "arity", "rt_b_apply expects closure and args"])
                    } else {
                        let (oka, fargs) = xaire_flatten_apply_args(tail(vals), dgen, mem, None);
                        if oka.is_none() {
                            (None, fargs)
                        } else {
                            xaire_exec_clo_call(head(vals), fargs, dsts, None, st)
                        }
                    }
                } else if (rname == "rt_b_write_stdout") {
                    xaire_exec_write_stdout(vals, dsts, None, st)
                } else if (rname == "rt_b_xa_try") {
                    xaire_exec_xa_try(vals, dsts, None, st)
                } else if (rname == "rt_b_map_fold") {
                    xaire_exec_map_fold(vals, dsts, None, st)
                } else if (rname == "rt_b_force") {
                    xaire_exec_force(vals, dsts, None, st)
                } else if ((rname == "rt_b_vec_set") || (rname == "rt_fbip_vec_set") || (rname == "rt_b_put")) {
                    xaire_exec_vec_set_or_put(rname, vals, dsts, None, st)
                } else {
                    let (okr, rvals) = xaire_call_rt(rname, vals, st);
                    if okr.is_none() {
                        (None, rvals)
                    } else {
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, rvals, env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("h.mv.call") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "h.mv.call expects target"])
            } else {
                let a0 = nth(0, args);
                if (al_eq(head(a0), sym("imm-sym")) || al_eq(head(a0), sym("imm-str"))) {
                    let cname = nth(1, a0);
                    let callee = fmap.get(cname);
                    if callee.is_none() {
                        (None, vec![sym("trap"), "user", concat("h.mv.call unknown fn: ", cname)])
                    } else {
                        let (ok, vals) = xaire_eval_ops(tail(args), env, mdata, vt);
                        if ok.is_none() {
                            (None, vals)
                        } else {
                            xaire_exec_call(callee, vals, dsts, None, st)
                        }
                    }
                } else {
                    let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                    if ok.is_none() {
                        (None, vals)
                    } else {
                        xaire_exec_clo_call(head(vals), tail(vals), dsts, None, st)
                    }
                }
            }
        } else {
            (None, vec![sym("trap"), "user", concat("unsupported instruction: ", op)])
        }
    })
}

/// AIR-L integer binary/overflow/unary ops, integer comparisons, `l.select` and width conversions.
// local
// !caps: (!io !try)
fn xaire_exec_l_int(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_inst_ctx({
        let __xar_case_k = head(inst);
        if __xar_case_k == sym("l.add") || __xar_case_k == sym("l.sub") || __xar_case_k == sym("l.mul") || __xar_case_k == sym("l.and") || __xar_case_k == sym("l.or") || __xar_case_k == sym("l.xor") || __xar_case_k == sym("l.shl") || __xar_case_k == sym("l.shr") || __xar_case_k == sym("l.sar") || __xar_case_k == sym("l.sdiv") || __xar_case_k == sym("l.udiv") || __xar_case_k == sym("l.srem") || __xar_case_k == sym("l.urem") || __xar_case_k == sym("l.mulh") || __xar_case_k == sym("l.umulh") || __xar_case_k == sym("l.rotr32") {
            if (xaire_list_len(args) < 2) {
                (None, vec![sym("trap"), "arity", concat(op, " expects 2 args")])
            } else {
                let w = (if pairp(dsts) { xaire_type_bits(nth(1, head(dsts))) } else { 64 });
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (ok1, ia) = xaire_req_int(nth(0, vals), op);
                    if ok1.is_none() {
                        (None, ia)
                    } else {
                        let (ok2, ib) = xaire_req_int(nth(1, vals), op);
                        if ok2.is_none() {
                            (None, ib)
                        } else {
                            let (ok3, res) = xaire_eval_l_int2(op, ia, ib, w);
                            if ok3.is_none() {
                                (None, res)
                            } else {
                                let (ok4, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                                if ok4.is_none() {
                                    (None, nenv)
                                } else {
                                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                                }
                            }
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("l.add.ovf") || __xar_case_k == sym("l.sub.ovf") || __xar_case_k == sym("l.mul.ovf") || __xar_case_k == sym("l.add.c") || __xar_case_k == sym("l.sub.c") {
            if (xaire_list_len(args) < 2) {
                (None, vec![sym("trap"), "arity", concat(op, " expects 2 args")])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (ok1, ia) = xaire_req_int(nth(0, vals), op);
                    if ok1.is_none() {
                        (None, ia)
                    } else {
                        let (ok2, ib) = xaire_req_int(nth(1, vals), op);
                        if ok2.is_none() {
                            (None, ib)
                        } else {
                            let (ok3, res) = xaire_eval_l_ovf(op, ia, ib);
                            if ok3.is_none() {
                                (None, res)
                            } else {
                                let (ok4, nenv) = xaire_bind_dsts_loop(dsts, res, env, facts, chkf, dgen, mem, al_at(fn_, 1));
                                if ok4.is_none() {
                                    (None, nenv)
                                } else {
                                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                                }
                            }
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("l.not") || __xar_case_k == sym("l.neg") || __xar_case_k == sym("l.popcnt") || __xar_case_k == sym("l.clz") || __xar_case_k == sym("l.ctz") || __xar_case_k == sym("l.bswap") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", concat(op, " expects 1 arg")])
            } else {
                let w = (if pairp(dsts) { xaire_type_bits(nth(1, head(dsts))) } else { 64 });
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (ok1, a) = xaire_req_int(nth(0, vals), op);
                    if ok1.is_none() {
                        (None, a)
                    } else {
                        let rv = (if (op == "l.not") { xaire_int_wrap(xaire_u64_not(a, w), w) } else { (if (op == "l.neg") { xaire_int_wrap((0 - a), w) } else { (if (op == "l.popcnt") { xaire_popcnt(a, w) } else { (if (op == "l.clz") { xaire_clz64(a) } else { (if (op == "l.ctz") { xaire_ctz64(a) } else { xaire_bswap(a, w) }) }) }) }) });
                        let res = xaire_mk_int_typed(rv, (if pairp(dsts) { nth(1, head(dsts)) } else { "i64" }));
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("l.eq") || __xar_case_k == sym("l.ne") || __xar_case_k == sym("l.lt") || __xar_case_k == sym("l.le") || __xar_case_k == sym("l.gt") || __xar_case_k == sym("l.ge") || __xar_case_k == sym("l.ult") || __xar_case_k == sym("l.ule") || __xar_case_k == sym("l.ugt") || __xar_case_k == sym("l.uge") {
            if (xaire_list_len(args) < 2) {
                (None, vec![sym("trap"), "arity", concat(op, " expects 2 args")])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (ok1, ia) = xaire_req_int(nth(0, vals), op);
                    if ok1.is_none() {
                        (None, ia)
                    } else {
                        let (ok2, ib) = xaire_req_int(nth(1, vals), op);
                        if ok2.is_none() {
                            (None, ib)
                        } else {
                            let res = xaire_eval_l_cmp(op, ia, ib);
                            let (ok3, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                            if ok3.is_none() {
                                (None, nenv)
                            } else {
                                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                            }
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("l.select") {
            if (xaire_list_len(args) < 3) {
                (None, vec![sym("trap"), "arity", "l.select expects 3 args"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let res = (if al_truthy(&(xaire_b1_true_p(nth(0, vals)))) { nth(1, vals) } else { nth(2, vals) });
                    let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                    if ok2.is_none() {
                        (None, nenv)
                    } else {
                        (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                    }
                }
            }
        } else if __xar_case_k == sym("l.zext") || __xar_case_k == sym("l.sext") || __xar_case_k == sym("l.trunc") {
            let dty = (if pairp(dsts) { nth(1, head(dsts)) } else { "i64" });
            let mr = xaire_extract_mty_and_rest(args, dty);
            let mty = head(mr);
            let rem = tail(mr);
            if (xaire_list_len(rem) < 1) {
                (None, vec![sym("trap"), "arity", concat(op, " expects 1 operand")])
            } else {
                let sty = xaire_op_val_type(head(rem), vt);
                let (ok, vals) = xaire_eval_ops(rem, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (ok1, raw) = xaire_req_int(nth(0, vals), op);
                    if ok1.is_none() {
                        (None, raw)
                    } else {
                        let sw = xaire_type_bits(sty);
                        let dw = xaire_type_bits(mty);
                        let rv = (if (op == "l.zext") { xaire_int_wrap(xaire_uwrap(raw, sw), dw) } else { (if (op == "l.sext") { xaire_int_wrap(xaire_int_wrap(raw, sw), dw) } else { xaire_int_wrap(xaire_uwrap(raw, dw), dw) }) });
                        let res = xaire_mk_int_typed(rv, mty);
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else {
            (None, vec![sym("trap"), "user", concat("unsupported instruction: ", op)])
        }
    })
}

/// AIR-L `l.bitcast`, `l.val.bits` tagged-word hashing, `l.fix.word` and the float arithmetic/conversion ops.
// local
// !caps: (!io !try)
fn xaire_exec_l_conv(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_inst_ctx({
        let __xar_case_k = head(inst);
        if __xar_case_k == sym("l.bitcast") {
            let dty = (if pairp(dsts) { nth(1, head(dsts)) } else { "i64" });
            let mr = xaire_extract_mty_and_rest(args, dty);
            let mty = head(mr);
            let rem = tail(mr);
            if (xaire_list_len(rem) < 1) {
                (None, vec![sym("trap"), "arity", "l.bitcast expects 1 operand"])
            } else {
                let sty = xaire_op_val_type(head(rem), vt);
                let (ok, vals) = xaire_eval_ops(rem, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let v0 = nth(0, vals);
                    let (okr, res) = (if ((mty == "f64") && ((sty == "i64") || al_truthy(&(xaire_tag_head_p(v0, sym("xaire-i64")))))) { {
        let (oki, iv) = xaire_req_int(v0, op);
        if oki.is_none() {
            (None, iv)
        } else {
            (true, xaire_mk_f64(xaire_bits_to_f64(iv)))
        }
    } } else { (if ((mty == "i64") && ((sty == "f64") || al_truthy(&(xaire_tag_head_p(v0, sym("xaire-f64")))))) { {
        let (okf, fv) = xaire_req_f64(v0, op);
        if okf.is_none() {
            (None, fv)
        } else {
            (true, xaire_mk_i64(xaire_f64_to_bits(fv)))
        }
    } } else { (if ((mty == "f32") && ((sty == "i32") || al_truthy(&(xaire_tag_head_p(v0, sym("xaire-i64")))))) { {
        let (oki, iv) = xaire_req_int(v0, op);
        if oki.is_none() {
            (None, iv)
        } else {
            (true, xaire_mk_f64(xaire_bits32_to_f64(iv)))
        }
    } } else { (if ((mty == "i32") && ((sty == "f32") || al_truthy(&(xaire_tag_head_p(v0, sym("xaire-f64")))))) { {
        let (okf, fv) = xaire_req_f64(v0, op);
        if okf.is_none() {
            (None, fv)
        } else {
            (true, xaire_mk_int_typed(xaire_f64_to_bits32(fv), "i32"))
        }
    } } else { (if ((mty == "ptr") && ((sty == "i64") || al_truthy(&(xaire_tag_head_p(v0, sym("xaire-i64")))))) { {
        let (oki, iv) = xaire_req_int(v0, op);
        if oki.is_none() {
            (None, iv)
        } else {
            (true, xaire_mk_ptr(iv))
        }
    } } else { (if ((mty == "i64") && ((sty == "ptr") || al_truthy(&(xaire_tag_head_p(v0, sym("xaire-ptr")))))) { {
        let (oki, iv) = xaire_req_int(v0, op);
        if oki.is_none() {
            (None, iv)
        } else {
            (true, xaire_mk_i64(iv))
        }
    } } else { (if ((mty == "i64") && ((sty == "val") || (!al_truthy(&(xaire_raw_p(v0)))))) { {
        let (okd, dv) = xaire_deref(v0, dgen);
        if okd.is_none() {
            (None, dv)
        } else {
            (true, xaire_mk_i64(xaire_val_to_word64(dv)))
        }
    } } else { (if ((mty == "val") &&
        ((sty == "i64") ||
            al_truthy(&(xaire_tag_head_p(v0, sym("xaire-i64")))) ||
            al_truthy(&(xaire_tag_head_p(v0, sym("xaire-ptr")))))) { {
        let (oki, iv) = xaire_req_int(v0, op);
        if oki.is_none() {
            (None, iv)
        } else {
            (true, xaire_word64_to_val(xaire_uwrap(iv, 64)))
        }
    } } else { (true, v0) }) }) }) }) }) }) }) });
                    if okr.is_none() {
                        (None, res)
                    } else {
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("l.val.bits") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "l.val.bits expects 1 operand"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okd, dv) = xaire_deref(nth(0, vals), dgen);
                    if okd.is_none() {
                        (None, dv)
                    } else {
                        let w64 = (if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) ||
                            al_truthy(&(xaire_tag_head_p(dv, sym("xaire-ptr")))) ||
                            al_truthy(&(xaire_tag_head_p(dv, sym("xaire-i64")))) ||
                            al_truthy(&(xaire_tag_head_p(dv, sym("xaire-f64")))) ||
                            al_truthy(&(xaire_tag_head_p(dv, sym("xaire-b1")))) ||
                            dv.is_none() ||
                            al_eq(dv, true) ||
                            al_truthy(&(xaire_fixnum_p(dv)))) { xaire_val_to_word64(dv) } else { (if numberp(dv) { ((xaire_str_hash56(concat("B:", dv.to_string())) * 8) + 6) } else { (if symbolp(dv) { ((xaire_str_hash56(concat("S:", symbol_to_string(dv))) * 8) + 3) } else { (if stringp(dv) { ((xaire_str_hash56(concat("T:", dv)) * 8) + 2) } else { (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-clo")))) { ((xaire_str_hash56(concat("C:", format_sexp(dv))) * 8) + 4) } else { (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-hamt-fallback")))) { 341 } else { (if f64p(dv) { ((xaire_str_hash56(concat("F:", xaire_f64_to_bits(dv).to_string())) * 8) + 5) } else { (if (pairp(dv) && (!al_truthy(&(xaire_raw_p(dv)))) && (!al_truthy(&(xaire_special_val_p(dv))))) { ((xaire_str_hash56(concat("P:", xaire_format_val(dv))) * 8) + 1) } else { {
                            let (okt, tg) = xaire_val_tag(dv, dgen, mem);
                            if (al_truthy(&(okt)) && numberp(tg) && (tg >= 1) && (tg <= 6)) {
                                ((xaire_str_hash56(concat("V:", xaire_format_val(dv))) * 8) + tg)
                            } else {
                                0
                            }
                        } }) }) }) }) }) }) }) });
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![xaire_mk_i64(w64)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("l.fix.word") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "l.fix.word expects 1 operand"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (oki, w) = xaire_req_int(nth(0, vals), op);
                    if oki.is_none() {
                        (None, w)
                    } else {
                        let (ok2, nenv) = xaire_bind_dsts_loop(
        dsts,
        vec![xaire_fix_word_to_val(w)],
        env,
        facts,
        chkf,
        dgen,
        mem,
        al_at(fn_, 1)
    );
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("l.fadd") || __xar_case_k == sym("l.fsub") || __xar_case_k == sym("l.fmul") || __xar_case_k == sym("l.fdiv") || __xar_case_k == sym("l.fsqrt") || __xar_case_k == sym("l.ffloor") || __xar_case_k == sym("l.fceil") || __xar_case_k == sym("l.ftrunc") || __xar_case_k == sym("l.fma") || __xar_case_k == sym("l.fmsub") || __xar_case_k == sym("l.fmin") || __xar_case_k == sym("l.fmax") || __xar_case_k == sym("l.cvt.i64.f64") || __xar_case_k == sym("l.cvt.f64.i64") || __xar_case_k == sym("l.cvt.f32.f64") || __xar_case_k == sym("l.cvt.f64.f32") || __xar_case_k == sym("l.f16.widen") || __xar_case_k == sym("l.f16.narrow") {
            let d0ty = (if pairp(dsts) { nth(1, head(dsts)) } else { "f64" });
            let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
            if ok.is_none() {
                (None, vals)
            } else {
                let (ok3, res) = xaire_eval_l_float(op, vals, d0ty);
                if ok3.is_none() {
                    (None, res)
                } else {
                    let (ok4, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                    if ok4.is_none() {
                        (None, nenv)
                    } else {
                        (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                    }
                }
            }
        } else {
            (None, vec![sym("trap"), "user", concat("unsupported instruction: ", op)])
        }
    })
}

/// AIR-L float compare, cycle counter, closure self, CPU feature probe and raw pointer/word conversions.
// local
// !caps: (!io !try)
fn xaire_exec_l_word(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_inst_ctx({
        let __xar_case_k = head(inst);
        if __xar_case_k == sym("l.fcmp") {
            let has_p = (pairp(args) && al_eq(head(head(args)), sym("imm-sym")));
            let pred = (if al_truthy(&(has_p)) { nth(1, head(args)) } else { "eq" });
            let rem = (if al_truthy(&(has_p)) { tail(args) } else { args });
            if (xaire_list_len(rem) < 2) {
                (None, vec![sym("trap"), "arity", "l.fcmp expects 2 float args"])
            } else {
                let (ok, vals) = xaire_eval_ops(rem, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (ok1, fa) = xaire_req_f64(nth(0, vals), op);
                    if ok1.is_none() {
                        (None, fa)
                    } else {
                        let (ok2, fb) = xaire_req_f64(nth(1, vals), op);
                        if ok2.is_none() {
                            (None, fb)
                        } else {
                            let res = xaire_mk_b1(xaire_fcmp(pred, fa, fb));
                            let (ok3, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                            if ok3.is_none() {
                                (None, nenv)
                            } else {
                                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                            }
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("l.cycles") {
            let (ok2, nenv) = xaire_bind_dsts_loop(
        dsts,
        vec![xaire_mk_i64(xaire_st_cyc(st))],
        env,
        facts,
        chkf,
        dgen,
        mem,
        al_at(fn_, 1)
    );
            if ok2.is_none() {
                (None, nenv)
            } else {
                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
            }
        } else if __xar_case_k == sym("l.clo.self") {
            let cclo = xaire_st_cur_clo(st);
            if cclo.is_none() {
                (None, vec![sym("trap"), "type", "l.clo.self called outside closure invocation"])
            } else {
                let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![cclo], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                if ok2.is_none() {
                    (None, nenv)
                } else {
                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                }
            }
        } else if __xar_case_k == sym("l.cpu.has") {
            if ((xaire_list_len(args) < 1) || (nth(1, nth(0, args))).is_none()) {
                (None, vec![sym("trap"), "arity", "l.cpu.has expects feature name"])
            } else {
                let feat = nth(1, nth(0, args));
                let (ok2, nenv) = xaire_bind_dsts_loop(
        dsts,
        vec![xaire_mk_b1(xaire_cpu_has_p(feat))],
        env,
        facts,
        chkf,
        dgen,
        mem,
        al_at(fn_, 1)
    );
                if ok2.is_none() {
                    (None, nenv)
                } else {
                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                }
            }
        } else if __xar_case_k == sym("l.ptr.to.i64") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "l.ptr.to.i64 expects 1 operand"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (oki, iv) = xaire_req_int(nth(0, vals), op);
                    if oki.is_none() {
                        (None, iv)
                    } else {
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![xaire_mk_i64(iv)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("l.i64.to.ptr") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "l.i64.to.ptr expects 1 operand"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (oki, iv) = xaire_req_int(nth(0, vals), op);
                    if oki.is_none() {
                        (None, iv)
                    } else {
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![xaire_mk_ptr(iv)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("l.ptr.add") {
            if (xaire_list_len(args) < 2) {
                (None, vec![sym("trap"), "arity", "l.ptr.add expects 2 operands"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (okb, b) = xaire_req_int(nth(0, vals), op);
                    if okb.is_none() {
                        (None, b)
                    } else {
                        let (oko, off) = xaire_req_int(nth(1, vals), op);
                        if oko.is_none() {
                            (None, off)
                        } else {
                            let (ok2, nenv) = xaire_bind_dsts_loop(
        dsts,
        vec![xaire_mk_ptr((b + off))],
        env,
        facts,
        chkf,
        dgen,
        mem,
        al_at(fn_, 1)
    );
                            if ok2.is_none() {
                                (None, nenv)
                            } else {
                                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                            }
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("l.val.from.i64") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "l.val.from.i64 expects 1 operand"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (oki, w) = xaire_req_int(nth(0, vals), op);
                    if oki.is_none() {
                        (None, w)
                    } else {
                        let (ok2, nenv) = xaire_bind_dsts_loop(
        dsts,
        vec![xaire_word64_to_val(xaire_uwrap(w, 64))],
        env,
        facts,
        chkf,
        dgen,
        mem,
        al_at(fn_, 1)
    );
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                        }
                    }
                }
            }
        } else {
            (None, vec![sym("trap"), "user", concat("unsupported instruction: ", op)])
        }
    })
}

/// AIR-L heap pointer/limit and frame pointer access, symbol addresses, `l.alloca`, icache flush,
/// fences and the trapping `l.sys`.
// local
// !caps: (!io !try)
fn xaire_exec_l_rt(inst: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_inst_ctx({
        let __xar_case_k = head(inst);
        if __xar_case_k == sym("l.hp.get") {
            let (ok2, nenv) = xaire_bind_dsts_loop(
        dsts,
        vec![xaire_mk_i64(xaire_st_hp(st))],
        env,
        facts,
        chkf,
        dgen,
        mem,
        al_at(fn_, 1)
    );
            if ok2.is_none() {
                (None, nenv)
            } else {
                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
            }
        } else if __xar_case_k == sym("l.hp.set") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "l.hp.set expects 1 operand"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (oki, nhp) = xaire_req_int(nth(0, vals), op);
                    if oki.is_none() {
                        (None, nhp)
                    } else {
                        (true, xaire_st_with_mem(
                            st,
                            al_wrap((pc + 1)),
                            env,
                            xaire_st_agen(st),
                            mem,
                            xaire_uwrap(nhp, 64),
                            xaire_st_tc(st),
                            1,
                            xaire_st_asize(st)
                        ))
                    }
                }
            }
        } else if __xar_case_k == sym("l.hl.get") {
            let tc = xaire_st_tc(st);
            let hl0 = tc.get(-1);
            let hl = if numberp(hl0) {
                hl0
            } else {
                {
                    let ne = tc.get(24);
                    if numberp(ne) {
                        ne
                    } else {
                        268500992
                    }
                }
            };
            let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![xaire_mk_i64(hl)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
            if ok2.is_none() {
                (None, nenv)
            } else {
                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
            }
        } else if __xar_case_k == sym("l.hl.set") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "l.hl.set expects 1 operand"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (oki, nhl) = xaire_req_int(nth(0, vals), op);
                    if oki.is_none() {
                        (None, nhl)
                    } else {
                        let ntc = map_put(xaire_st_tc(st), -1, xaire_uwrap(nhl, 64));
                        (true, xaire_st_with_mem(
                            st,
                            al_wrap((pc + 1)),
                            env,
                            xaire_st_agen(st),
                            mem,
                            xaire_st_hp(st),
                            ntc,
                            1,
                            xaire_st_asize(st)
                        ))
                    }
                }
            }
        } else if __xar_case_k == sym("l.fp.get") {
            let fp = (140737488355328 - ((1 + xaire_st_cfid(st)) * 64));
            let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![xaire_mk_i64(fp)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
            if ok2.is_none() {
                (None, nenv)
            } else {
                (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
            }
        } else if __xar_case_k == sym("l.sym.addr") {
            if ((xaire_list_len(args) < 1) ||
                (!(al_eq(head(nth(0, args)), sym("imm-sym")))) ||
                (!(stringp(nth(1, nth(0, args)))))) {
                (None, vec![sym("trap"), "arity", "l.sym.addr expects (sym LABEL)"])
            } else {
                let sname = nth(1, nth(0, args));
                let addr = (4194304 + (xaire_str_hash56(concat("SYM:", sname)) * 8));
                let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![xaire_mk_i64(addr)], env, facts, chkf, dgen, mem, al_at(fn_, 1));
                if ok2.is_none() {
                    (None, nenv)
                } else {
                    (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), nenv))
                }
            }
        } else if __xar_case_k == sym("l.alloca") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "l.alloca expects 1 operand"])
            } else {
                let a0 = nth(0, args);
                if (!(al_eq(head(a0), sym("imm-i")))) {
                    (None, vec![sym("trap"), "type", "l.alloca expects immediate integer size"])
                } else {
                    let sz = nth(1, a0);
                    if ((!numberp(sz)) || f64p(sz) || (sz < 1) || (sz > 65536)) {
                        (None, vec![sym("trap"), "bounds", "l.alloca size must be in 1..65536"])
                    } else if ((xaire_st_fuel(st) - 1) < 0) {
                        (None, vec![sym("trap"), "fuel", "l.alloca fuel limit exhausted"])
                    } else {
                        let asz = (al_div((sz + 15), 16) * 16);
                        let tc = xaire_st_tc(st);
                        let base = al_map_get_or(tc, -2, 536870912);
                        let nsp = (base + asz);
                        let m1 = xaire_zero_mem_loop(mem, base, 0, asz);
                        let ntc = map_put(tc, -2, nsp);
                        let res = xaire_mk_ptr(base);
                        let (ok2, nenv) = xaire_bind_dsts_loop(dsts, vec![res], env, facts, chkf, dgen, m1, al_at(fn_, 1));
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, xaire_st_with_mem(
                                st,
                                al_wrap((pc + 1)),
                                nenv,
                                xaire_st_agen(st),
                                m1,
                                xaire_st_hp(st),
                                ntc,
                                1,
                                xaire_st_asize(st)
                            ))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("l.icache.flush") {
            if (xaire_list_len(args) < 2) {
                (None, vec![sym("trap"), "arity", "l.icache.flush expects 2 operands"])
            } else {
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    let (ok0, _b) = xaire_req_int(nth(0, vals), op);
                    if ok0.is_none() {
                        (None, _b)
                    } else {
                        let (ok1, _l) = xaire_req_int(nth(1, vals), op);
                        if ok1.is_none() {
                            (None, _l)
                        } else {
                            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), env))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("l.fence") || __xar_case_k == sym("l.spin-hint") {
            (true, xaire_st_with_pc(st, fn_, blk, al_wrap((pc + 1)), env))
        } else if __xar_case_k == sym("l.sys") {
            let sname = (if (pairp(args) && stringp(nth(1, nth(0, args)))) { nth(1, nth(0, args)) } else { "" });
            (None, vec![sym("trap"), "cap", concat("l.sys syscall not permitted in interpreter: ", sname)])
        } else {
            (None, vec![sym("trap"), "user", concat("unsupported instruction: ", op)])
        }
    })
}

/// Main instruction dispatcher: routes one AIR-H or AIR-L non-terminator instruction to its opcode-group
/// handler, returning updated state or a trap (unknown opcodes trap as `user`).
// local
// !caps: (!io !try)
fn xaire_exec_inst(inst: XaaeAnyList, st: XaaeState) -> Val {
    let __xar_case_k = head(inst);
    if __xar_case_k == sym("h.const") || __xar_case_k == sym("h.null?") || __xar_case_k == sym("h.is") || __xar_case_k == sym("h.check") || __xar_case_k == sym("h.refine") {
        xaire_exec_h_pred(inst, st)
    } else if __xar_case_k == sym("h.add") || __xar_case_k == sym("h.sub") || __xar_case_k == sym("h.mul") || __xar_case_k == sym("h.div") || __xar_case_k == sym("h.mod") || __xar_case_k == sym("h.fx.add") || __xar_case_k == sym("h.fx.sub") || __xar_case_k == sym("h.fx.mul") || __xar_case_k == sym("h.fx.div") || __xar_case_k == sym("h.fx.mod") || __xar_case_k == sym("h.fx.and") || __xar_case_k == sym("h.fx.or") || __xar_case_k == sym("h.fx.xor") || __xar_case_k == sym("h.fx.shl") || __xar_case_k == sym("h.fx.shr") || __xar_case_k == sym("h.lt") || __xar_case_k == sym("h.le") || __xar_case_k == sym("h.gt") || __xar_case_k == sym("h.ge") || __xar_case_k == sym("h.num.eq") || __xar_case_k == sym("h.fx.eq") || __xar_case_k == sym("h.fx.lt") || __xar_case_k == sym("h.fx.le") || __xar_case_k == sym("h.fx.gt") || __xar_case_k == sym("h.fx.ge") || __xar_case_k == sym("h.eq") || __xar_case_k == sym("h.ne") || __xar_case_k == sym("h.equal") || __xar_case_k == sym("h.f64.box") || __xar_case_k == sym("h.f64.unbox") || __xar_case_k == sym("h.cons") || __xar_case_k == sym("h.car") || __xar_case_k == sym("h.cdr") {
        xaire_exec_h_arith(inst, st)
    } else if __xar_case_k == sym("h.vec.new") || __xar_case_k == sym("h.vec.len") || __xar_case_k == sym("h.vec.ref") {
        xaire_exec_h_vec(inst, st)
    } else if __xar_case_k == sym("h.vec.set") || __xar_case_k == sym("h.vec.set.reuse") || __xar_case_k == sym("h.str.len") || __xar_case_k == sym("h.str.byte") || __xar_case_k == sym("h.str.cat") {
        xaire_exec_h_vec_set_str(inst, st)
    } else if __xar_case_k == sym("h.map.get") || __xar_case_k == sym("h.map.put") || __xar_case_k == sym("h.map.put.reuse") || __xar_case_k == sym("h.rev.reuse") || __xar_case_k == sym("h.struct.new") || __xar_case_k == sym("h.struct.get") || __xar_case_k == sym("h.clo.new") {
        xaire_exec_h_map_struct(inst, st)
    } else if __xar_case_k == sym("h.catch.enter") || __xar_case_k == sym("h.catch.exit") || __xar_case_k == sym("h.arena.enter") || __xar_case_k == sym("h.arena.exit") || __xar_case_k == sym("h.fuel") {
        xaire_exec_h_region(inst, st)
    } else if __xar_case_k == sym("h.case") || __xar_case_k == sym("call") || __xar_case_k == sym("call.u") || __xar_case_k == sym("call.clo") || __xar_case_k == sym("call.ext") || __xar_case_k == sym("call.ext.raw") || __xar_case_k == sym("call.rt") || __xar_case_k == sym("h.mv.call") {
        xaire_exec_h_calls(inst, st)
    } else if __xar_case_k == sym("l.add") || __xar_case_k == sym("l.sub") || __xar_case_k == sym("l.mul") || __xar_case_k == sym("l.and") || __xar_case_k == sym("l.or") || __xar_case_k == sym("l.xor") || __xar_case_k == sym("l.shl") || __xar_case_k == sym("l.shr") || __xar_case_k == sym("l.sar") || __xar_case_k == sym("l.sdiv") || __xar_case_k == sym("l.udiv") || __xar_case_k == sym("l.srem") || __xar_case_k == sym("l.urem") || __xar_case_k == sym("l.mulh") || __xar_case_k == sym("l.umulh") || __xar_case_k == sym("l.rotr32") || __xar_case_k == sym("l.add.ovf") || __xar_case_k == sym("l.sub.ovf") || __xar_case_k == sym("l.mul.ovf") || __xar_case_k == sym("l.add.c") || __xar_case_k == sym("l.sub.c") || __xar_case_k == sym("l.not") || __xar_case_k == sym("l.neg") || __xar_case_k == sym("l.popcnt") || __xar_case_k == sym("l.clz") || __xar_case_k == sym("l.ctz") || __xar_case_k == sym("l.bswap") || __xar_case_k == sym("l.eq") || __xar_case_k == sym("l.ne") || __xar_case_k == sym("l.lt") || __xar_case_k == sym("l.le") || __xar_case_k == sym("l.gt") || __xar_case_k == sym("l.ge") || __xar_case_k == sym("l.ult") || __xar_case_k == sym("l.ule") || __xar_case_k == sym("l.ugt") || __xar_case_k == sym("l.uge") || __xar_case_k == sym("l.select") || __xar_case_k == sym("l.zext") || __xar_case_k == sym("l.sext") || __xar_case_k == sym("l.trunc") {
        xaire_exec_l_int(inst, st)
    } else if __xar_case_k == sym("l.bitcast") || __xar_case_k == sym("l.val.bits") || __xar_case_k == sym("l.fix.word") || __xar_case_k == sym("l.fadd") || __xar_case_k == sym("l.fsub") || __xar_case_k == sym("l.fmul") || __xar_case_k == sym("l.fdiv") || __xar_case_k == sym("l.fsqrt") || __xar_case_k == sym("l.ffloor") || __xar_case_k == sym("l.fceil") || __xar_case_k == sym("l.ftrunc") || __xar_case_k == sym("l.fma") || __xar_case_k == sym("l.fmsub") || __xar_case_k == sym("l.fmin") || __xar_case_k == sym("l.fmax") || __xar_case_k == sym("l.cvt.i64.f64") || __xar_case_k == sym("l.cvt.f64.i64") || __xar_case_k == sym("l.cvt.f32.f64") || __xar_case_k == sym("l.cvt.f64.f32") || __xar_case_k == sym("l.f16.widen") || __xar_case_k == sym("l.f16.narrow") {
        xaire_exec_l_conv(inst, st)
    } else if __xar_case_k == sym("l.fcmp") || __xar_case_k == sym("l.cycles") || __xar_case_k == sym("l.clo.self") || __xar_case_k == sym("l.cpu.has") || __xar_case_k == sym("l.ptr.to.i64") || __xar_case_k == sym("l.i64.to.ptr") || __xar_case_k == sym("l.ptr.add") || __xar_case_k == sym("l.val.from.i64") {
        xaire_exec_l_word(inst, st)
    } else if __xar_case_k == sym("l.hp.get") || __xar_case_k == sym("l.hp.set") || __xar_case_k == sym("l.hl.get") || __xar_case_k == sym("l.hl.set") || __xar_case_k == sym("l.fp.get") || __xar_case_k == sym("l.sym.addr") || __xar_case_k == sym("l.alloca") || __xar_case_k == sym("l.icache.flush") || __xar_case_k == sym("l.fence") || __xar_case_k == sym("l.spin-hint") || __xar_case_k == sym("l.sys") {
        xaire_exec_l_rt(inst, st)
    } else if __xar_case_k == sym("l.alloc") || __xar_case_k == sym("l.alloc.fill") || __xar_case_k == sym("l.tag") || __xar_case_k == sym("l.addr") || __xar_case_k == sym("l.load") || __xar_case_k == sym("l.load.imm") || __xar_case_k == sym("l.load.vol") || __xar_case_k == sym("l.store") || __xar_case_k == sym("l.store.vol") || __xar_case_k == sym("l.loadx") || __xar_case_k == sym("l.storex") || __xar_case_k == sym("l.store.wb") || __xar_case_k == sym("l.memcpy") || __xar_case_k == sym("l.memset") || __xar_case_k == sym("l.tc.load") || __xar_case_k == sym("l.tc.store") || __xar_case_k == sym("l.load.acq") || __xar_case_k == sym("l.load.sc") || __xar_case_k == sym("l.store.rel") || __xar_case_k == sym("l.store.sc") || __xar_case_k == sym("l.cas") || __xar_case_k == sym("l.xchg") || __xar_case_k == sym("l.xadd") {
        xaire_eval_l_mem(inst, st)
    } else if __xar_case_k == sym("v.load") || __xar_case_k == sym("v.store") || __xar_case_k == sym("v.add") || __xar_case_k == sym("v.sub") || __xar_case_k == sym("v.mul") || __xar_case_k == sym("v.div") || __xar_case_k == sym("v.sqrt") || __xar_case_k == sym("v.min") || __xar_case_k == sym("v.max") || __xar_case_k == sym("v.fma") || __xar_case_k == sym("v.sdot") || __xar_case_k == sym("v.f16.widen") || __xar_case_k == sym("v.f16.narrow") || __xar_case_k == sym("v.broadcast") || __xar_case_k == sym("v.cmpeq") || __xar_case_k == sym("v.cmpgt") || __xar_case_k == sym("v.movemask") || __xar_case_k == sym("v.reduce") || __xar_case_k == sym("v.or") || __xar_case_k == sym("v.and") || __xar_case_k == sym("v.xor") || __xar_case_k == sym("v.widen") || __xar_case_k == sym("v.extract") || __xar_case_k == sym("v.zeroupper") {
        xaire_eval_simd(inst, st)
    } else {
        (None, vec![sym("trap"), "user", concat("unsupported instruction: ", nth(2, inst))])
    }
}

/// Truncates excess multi-value results or pads missing slots with `nil` to match an exact target arity.
pub fn xaire_fit_mv_vals(xs: XaaeAnyList, n: i64, acc: XaaeAnyList) -> XaaeAnyList {
    if (n <= 0) {
        reverse(acc)
    } else if xs.is_none() {
        xaire_fit_mv_vals(None, (n - 1), cons(None, acc))
    } else {
        xaire_fit_mv_vals(tail(xs), (n - 1), cons(head(xs), acc))
    }
}

/// Pops any arenas owned by a returning call frame and marks their generations dead in `dead-gens`.
pub fn xaire_drop_arenas_for_frame(astk: XaaeArenaStack, dgen: XaaeGenSet, cfid: i64) -> (XaaeArenaStack, XaaeGenSet) {
    if (pairp(astk) && (tail(head(astk)) == cfid)) {
        xaire_drop_arenas_for_frame(tail(astk), map_put(dgen, head(head(astk)), true), cfid)
    } else {
        cons(astk, dgen)
    }
}

/// Resolves a `catch-result-count` attribute (literal count, prior `call`, `handler`, or `join`) for exact MV propagation.
pub fn xaire_result_count_attr(attrs: XaaeAnyList, args: XaaeAnyList, env: XaaeEnvMap) -> Val {
    if attrs.is_none() {
        None
    } else {
        let a = head(attrs);
        if (head(a) == "catch-result-count") {
            let v = nth(1, a);
            if (numberp(v) && (!f64p(v)) && (v >= 0) && (v <= 8)) {
                v
            } else if ((v == "call") && pairp(args) && al_eq(head(head(args)), sym("var"))) {
                xaire_read_result_count(env, sym("xaire-call-results"), nth(1, head(args)))
            } else if (pairp(v) && pairp(tail(v)) && stringp(nth(1, v))) {
                if (head(v) == "handler") {
                    xaire_read_result_count(env, sym("xaire-catch-results"), nth(1, v))
                } else if (head(v) == "join") {
                    xaire_read_result_count(env, sym("xaire-join-results"), nth(1, v))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            xaire_result_count_attr(tail(attrs), args, env)
        }
    }
}

/// Slices a returned value list down to the dynamic result count when fewer values were produced than static slots.
pub fn xaire_take_result_count(vals: XaaeAnyList, count: Val) -> XaaeAnyList {
    let n = xaire_list_len(vals);
    if (count.is_none() || (count >= n)) {
        vals
    } else {
        xaire_fit_mv_vals(vals, count, None)
    }
}

/// Reads a `catch-result-handler` attribute on `ret` to forward the dynamic MV count delivered to that catch handler.
pub fn xaire_ret_result_count(attrs: XaaeAnyList, env: XaaeEnvMap) -> Val {
    if attrs.is_none() {
        None
    } else {
        let a = head(attrs);
        if (head(a) == "catch-result-handler") {
            let handler = nth(1, a);
            if stringp(handler) {
                xaire_read_result_count(env, sym("xaire-catch-results"), handler)
            } else {
                None
            }
        } else {
            xaire_ret_result_count(tail(attrs), env)
        }
    }
}

/// Binds the terminator operands and interpreter state fields shared by `xaire-exec-term` and
/// its extracted terminator handlers (expects `term` and `st` in scope).
// macro
pub fn xaire_with_term_ctx(body: Val) -> Val {
    vec![sym("let*"), vec![vec![sym("op"), vec![sym("nth"), 1, sym("term")]], vec![sym("args"), vec![sym("nth"), 2, sym("term")]], vec![sym("fn"), vec![sym("xaire-st-fn"), sym("st")]], vec![sym("env"), vec![sym("xaire-st-env"), sym("st")]], vec![sym("vt"), vec![sym("at"), sym("fn"), 6]], vec![sym("dgen"), vec![sym("xaire-st-dgen"), sym("st")]], vec![sym("mem"), vec![sym("xaire-st-mem"), sym("st")]], vec![sym("chkf"), vec![sym("xaire-st-chkf"), sym("st")]], vec![sym("mdata"), vec![sym("xaire-st-data"), sym("st")]], vec![sym("fmap"), vec![sym("xaire-st-fmap"), sym("st")]]], unquote_splicing(body)]
}

/// `ret` terminator: forwards dynamic MV counts, applies frame return guards and resumes the
/// caller frame (dropping its catches and arenas) or finishes the program.
// local
// !caps: (!io !try)
fn xaire_term_ret(term: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_term_ctx({
        let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
        if ok.is_none() {
            (None, vals)
        } else {
            let attrs = nth(3, term);
            let count = al_or(xaire_result_count_attr(attrs, args, env), || xaire_ret_result_count(attrs, env));
            let rvals = xaire_take_result_count(vals, count);
            let cstk = xaire_st_cstk(st);
            if cstk.is_none() {
                (None, cons(sym("done"), xaire_reify_mem_list(rvals, mem, dgen, None)))
            } else {
                let fr = head(cstk);
                let rgs = nth(8, fr);
                if (al_eq(head(fr), sym("try-frame")) || al_eq(head(fr), sym("fold-frame"))) {
                    xaire_return_rvals(rvals, None, true, st)
                } else {
                    let (okrg, rvals1) = xaire_apply_frame_rgs(rgs, rvals, dgen, mem);
                    if okrg.is_none() {
                        (None, rvals1)
                    } else if al_eq(head(fr), sym("root-rg")) {
                        (None, cons(sym("done"), xaire_reify_mem_list(rvals1, mem, dgen, None)))
                    } else {
                        let rfn = nth(0, fr);
                        let rblk = nth(1, fr);
                        let rpc = nth(2, fr);
                        let renv = nth(3, fr);
                        let rdsts = nth(4, fr);
                        let rfid = nth(5, fr);
                        let rclo = nth(6, fr);
                        let nkstk = xaire_drop_catches_for_frame(xaire_st_kstk(st), rfid);
                        let ad = xaire_drop_arenas_for_frame(xaire_st_astk(st), dgen, xaire_st_cfid(st));
                        let nastk = head(ad);
                        let ndgen = tail(ad);
                        let rins = al_vec_ref(al_at(rblk, 3), al_wrap((rpc - 1)));
                        let rfacts = nth(4, rins);
                        let (ok2, nenv) = if rdsts.is_none() {
        (true, renv)
    } else {
        xaire_bind_dsts_loop(
            rdsts,
            if al_truthy(&(nth(7, fr))) {
                xaire_fit_mv_vals(rvals1, xaire_list_len(rdsts), None)
            } else {
                rvals1
            },
            xaire_save_call_result_count(rdsts, rvals1, renv),
            rfacts,
            chkf,
            ndgen,
            mem,
            al_at(rfn, 1)
        )
    };
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, vec![
                                rfn,
                                rblk,
                                rpc,
                                nenv,
                                tail(cstk),
                                nkstk,
                                nastk,
                                st[7],
                                ndgen,
                                st[9],
                                mem,
                                st[11],
                                st[12],
                                (st[13] - 1),
                                (st[14] + 1),
                                mdata,
                                fmap,
                                chkf,
                                st[18],
                                rfid,
                                st[20],
                                rclo
                            ])
                        }
                    }
                }
            }
        }
    })
}

/// `tailcall.rt` terminator: rejects tail calls inside active catch/arena regions, then
/// dispatches to a defined fn, closure helper or runtime routine in tail position.
// local
// !caps: (!io !try)
fn xaire_term_tailcall_rt(term: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_term_ctx(if ((xaire_list_len(args) < 1) || (nth(1, nth(0, args))).is_none()) {
        (None, vec![sym("trap"), "arity", "tailcall.rt expects runtime fn"])
    } else {
        {
            let cfid = xaire_st_cfid(st);
            let kstk = xaire_st_kstk(st);
            let astk = xaire_st_astk(st);
            let rg = xaire_term_retguard(nth(3, term));
            if ((pairp(kstk) && (nth(0, head(kstk)) == cfid)) || (pairp(astk) && (tail(head(astk)) == cfid))) {
                (None, vec![sym("trap"), "user", "tailcall.rt illegal inside active catch or arena region"])
            } else {
                let rname = nth(1, nth(0, args));
                let cfn = fmap.get(nth(1, nth(0, args)));
                let st1 = xaire_push_tail_rg(rg, st);
                let (ok, vals) = xaire_eval_ops(tail(args), env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else if (!cfn.is_none()) {
                    xaire_exec_call(cfn, vals, None, true, st1)
                } else if (rname == "rt_b_funcall") {
                    if (xaire_list_len(vals) < 1) {
                        (None, vec![sym("trap"), "arity", "rt_b_funcall expects closure"])
                    } else {
                        xaire_exec_clo_call(head(vals), tail(vals), None, true, st1)
                    }
                } else if (rname == "rt_b_apply") {
                    if (xaire_list_len(vals) < 2) {
                        (None, vec![sym("trap"), "arity", "rt_b_apply expects closure and args"])
                    } else {
                        let (oka, fargs) = xaire_flatten_apply_args(tail(vals), dgen, mem, None);
                        if oka.is_none() {
                            (None, fargs)
                        } else {
                            xaire_exec_clo_call(head(vals), fargs, None, true, st1)
                        }
                    }
                } else if (rname == "rt_b_write_stdout") {
                    xaire_exec_write_stdout(vals, None, true, st1)
                } else if (rname == "rt_b_xa_try") {
                    xaire_exec_xa_try(vals, None, true, st1)
                } else if (rname == "rt_b_map_fold") {
                    xaire_exec_map_fold(vals, None, true, st1)
                } else if (rname == "rt_b_force") {
                    xaire_exec_force(vals, None, true, st1)
                } else if ((rname == "rt_b_vec_set") || (rname == "rt_fbip_vec_set") || (rname == "rt_b_put")) {
                    xaire_exec_vec_set_or_put(rname, vals, None, true, st1)
                } else {
                    let (okr, rvals) = xaire_call_rt(rname, vals, st1);
                    if okr.is_none() {
                        (None, rvals)
                    } else {
                        xaire_return_rvals(rvals, None, true, st1)
                    }
                }
            }
        }
    })
}

/// `h.catch-ret` terminator: unwinds calls and arenas to the innermost catch frame, evacuates
/// the values and enters its handler block with exact MV binding.
// local
// !caps: (!io !try)
fn xaire_term_catch_ret(term: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_term_ctx(if xaire_st_kstk(st).is_none() {
        (None, vec![sym("trap"), "user", "h.catch-ret with no active catch frame"])
    } else {
        {
            let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
            if ok.is_none() {
                (None, vals)
            } else {
                let rvals = xaire_take_result_count(vals, xaire_result_count_attr(nth(3, term), args, env));
                let cf = head(xaire_st_kstk(st));
                let nkstk = tail(xaire_st_kstk(st));
                let target_fid = nth(0, cf);
                let target_fn = nth(1, cf);
                let hname = nth(2, cf);
                let senv = nth(3, cf);
                let sadepth = nth(4, cf);
                let extra = nth(5, cf);
                let sclo = nth(6, cf);
                let ncstk = xaire_unwind_cstk_to(xaire_st_cstk(st), target_fid);
                let outer_astk = xaire_unwind_arenas_to(xaire_st_astk(st), sadepth, dgen);
                let nastk = head(outer_astk);
                let ndgen = tail(outer_astk);
                let outer_gen = (if nastk.is_none() { 0 } else { head(head(nastk)) });
                let evst = vec![mem, xaire_st_hp(st), xaire_st_agen(st), xaire_st_asize(st)];
                let (oke, eres) = xaire_evacuate_list(rvals, dgen, outer_gen, evst, None);
                if oke.is_none() {
                    (None, eres)
                } else {
                    let evac_vals = head(eres);
                    let nev = tail(eres);
                    let nmem = nth(0, nev);
                    let nhp = nth(1, nev);
                    let nagen = nth(2, nev);
                    let nasize = nth(3, nev);
                    let hblk = (al_at(target_fn, 4)).get(hname);
                    if hblk.is_none() {
                        (None, vec![sym("trap"), "user", concat("catch handler block not found: ", hname)])
                    } else {
                        let hparams = al_at(hblk, 2);
                        let np = xaire_list_len(hparams);
                        let nv = xaire_list_len(evac_vals);
                        let ne = xaire_list_len(extra);
                        let cand = (if (np == 0) { None } else { (if ((ne > 0) && (np == nv)) { evac_vals } else { (if (ne > 0) { xaire_append(extra, evac_vals) } else { evac_vals }) }) });
                        let bind_vals = (if (np == 0) { None } else { xaire_fit_mv_vals(cand, np, None) });
                        let henv = xaire_save_result_count(senv, sym("xaire-catch-results"), hname, nv);
                        let (ok2, nenv) = xaire_bind_params_loop(
            hparams,
            bind_vals,
            henv,
            chkf,
            ndgen,
            nmem,
            concat(al_at(target_fn, 1), ":", hname)
        );
                        if ok2.is_none() {
                            (None, nenv)
                        } else {
                            (true, vec![
                                target_fn,
                                hblk,
                                0,
                                nenv,
                                ncstk,
                                nkstk,
                                nastk,
                                st[7],
                                ndgen,
                                nagen,
                                nmem,
                                nhp,
                                st[12],
                                (st[13] - 1),
                                (st[14] + 1),
                                mdata,
                                fmap,
                                chkf,
                                st[18],
                                target_fid,
                                nasize,
                                sclo
                            ])
                        }
                    }
                }
            }
        }
    })
}

/// Main terminator dispatcher for `jump`, `br`, `switch`, `tailcall`/`tailcall.clo`, `trap`, `h.case` and
/// `unreachable`, routing `ret`, `tailcall.rt` and `h.catch-ret` to their `xaire-term-*` handlers.
// local
// !caps: (!io !try)
fn xaire_exec_term(term: XaaeAnyList, st: XaaeState) -> Val {
    xaire_with_term_ctx({
        let __xar_case_k = head(term);
        if __xar_case_k == sym("jump") {
            if ((xaire_list_len(args) < 1) || (!(al_eq(head(nth(0, args)), sym("blk-ref"))))) {
                (None, vec![sym("trap"), "arity", "jump expects block ref"])
            } else {
                let bref = nth(0, args);
                let bname = nth(1, bref);
                let bargs = nth(2, bref);
                let attrs = nth(3, term);
                let count = (if attrs.is_none() { None } else { xaire_result_count_attr(attrs, bargs, env) });
                let nst = if (count.is_none() && (xaire_read_result_count(env, sym("xaire-join-results"), bname)).is_none()) {
                    st
                } else {
                    xaire_st_with_pc(
                        st,
                        fn_,
                        xaire_st_blk(st),
                        xaire_st_pc(st),
                        xaire_save_result_count(env, sym("xaire-join-results"), bname, count)
                    )
                };
                xaire_jump_to_blk(nst, fn_, bname, bargs)
            }
        } else if __xar_case_k == sym("br") {
            if (xaire_list_len(args) < 3) {
                (None, vec![sym("trap"), "arity", "br expects cond and 2 targets"])
            } else {
                let (ok, cnd) = xaire_eval_op(nth(0, args), env, mdata, vt);
                if ok.is_none() {
                    (None, cnd)
                } else {
                    let bref = (if al_truthy(&(xaire_b1_true_p(cnd))) { nth(1, args) } else { nth(2, args) });
                    xaire_jump_to_blk(st, fn_, nth(1, bref), nth(2, bref))
                }
            }
        } else if __xar_case_k == sym("switch") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "switch expects scrutinee"])
            } else {
                let (ok, v0) = xaire_eval_op(nth(0, args), env, mdata, vt);
                if ok.is_none() {
                    (None, v0)
                } else {
                    let (okd, dv) = xaire_deref(v0, dgen);
                    if okd.is_none() {
                        (None, dv)
                    } else {
                        let bref = xaire_match_case_arms(dv, tail(args), dgen);
                        if bref.is_none() {
                            (None, vec![sym("trap"), "bounds", "switch: no default block"])
                        } else {
                            xaire_jump_to_blk(st, fn_, nth(1, bref), nth(2, bref))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("ret") {
            xaire_term_ret(term, st)
        } else if __xar_case_k == sym("tailcall") || __xar_case_k == sym("tailcall.u") {
            if ((xaire_list_len(args) < 1) || (nth(1, nth(0, args))).is_none()) {
                (None, vec![sym("trap"), "arity", concat(op, " expects callee")])
            } else {
                let cname = nth(1, nth(0, args));
                let callee = fmap.get(cname);
                let rg = xaire_term_retguard(nth(3, term));
                if callee.is_none() {
                    (None, vec![sym("trap"), "user", concat("tailcall unknown fn: ", cname)])
                } else {
                    let (ok, vals) = xaire_eval_ops(tail(args), env, mdata, vt);
                    if ok.is_none() {
                        (None, vals)
                    } else {
                        xaire_exec_call(callee, vals, None, true, xaire_push_tail_rg(rg, st))
                    }
                }
            }
        } else if __xar_case_k == sym("tailcall.clo") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "tailcall.clo expects closure"])
            } else {
                let rg = xaire_term_retguard(nth(3, term));
                let (ok, vals) = xaire_eval_ops(args, env, mdata, vt);
                if ok.is_none() {
                    (None, vals)
                } else {
                    xaire_exec_clo_call(head(vals), tail(vals), None, true, xaire_push_tail_rg(rg, st))
                }
            }
        } else if __xar_case_k == sym("tailcall.rt") {
            xaire_term_tailcall_rt(term, st)
        } else if __xar_case_k == sym("h.catch-ret") {
            xaire_term_catch_ret(term, st)
        } else if __xar_case_k == sym("trap") {
            let kind = (if (pairp(args) && stringp(nth(1, nth(0, args)))) { nth(1, nth(0, args)) } else { "user" });
            let (ok, rvals) = (if pairp(args) { xaire_eval_ops(tail(args), env, mdata, vt) } else { (true, None) });
            if ok.is_none() {
                (None, rvals)
            } else if rvals.is_none() {
                (None, vec![sym("trap"), kind, kind])
            } else {
                let (okf, parts) = xaire_fmt_trap_vals(rvals, dgen, mem, None);
                if okf.is_none() {
                    (None, parts)
                } else {
                    (None, vec![sym("trap"), kind, xaire_join_sp(parts)])
                }
            }
        } else if __xar_case_k == sym("h.case") {
            if (xaire_list_len(args) < 1) {
                (None, vec![sym("trap"), "arity", "h.case expects scrutinee"])
            } else {
                let (ok, v0) = xaire_eval_op(nth(0, args), env, mdata, vt);
                if ok.is_none() {
                    (None, v0)
                } else {
                    let (okd, dv) = xaire_deref(v0, dgen);
                    if okd.is_none() {
                        (None, dv)
                    } else {
                        let bref = xaire_match_case_arms(dv, tail(args), dgen);
                        if bref.is_none() {
                            (None, vec![sym("trap"), "bounds", "h.case: no matching arm and no default"])
                        } else {
                            xaire_jump_to_blk(st, fn_, nth(1, bref), nth(2, bref))
                        }
                    }
                }
            }
        } else if __xar_case_k == sym("unreachable") {
            (None, vec![sym("trap"), "user", "reached unreachable"])
        } else {
            (None, vec![sym("trap"), "user", concat("unsupported terminator: ", op)])
        }
    })
}

/// Unwinds the call stack down to the frame owning a `h.catch-ret` target handler, never crossing a `'try-frame`.
pub fn xaire_unwind_cstk_to(cstk: XaaeAnyList, target_fid: i64) -> XaaeAnyList {
    if cstk.is_none() {
        None
    } else {
        let fr = head(cstk);
        if (al_eq(head(fr), sym("root-rg")) ||
            al_eq(head(fr), sym("try-frame")) ||
            (nth(5, fr) < target_fid)) {
            cstk
        } else {
            xaire_unwind_cstk_to(tail(cstk), target_fid)
        }
    }
}

/// Formats a list of runtime values via `xaire-format-val` for multi-value output and trap messages.
pub fn xaire_fmt_vals_list(vals: XaaeAnyList, acc: XaaeStrList) -> XaaeStrList {
    xaire_list_map_loop(xaire_format_val, vals, acc)
}

/// Formats `(trap kind arg...)` operands with strings unquoted (matching `error` / `xa-try`) and arena/href deref.
pub fn xaire_fmt_trap_vals(vals: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap, acc: XaaeStrList) -> Val {
    if vals.is_none() {
        (true, reverse(acc))
    } else {
        let (ok, dv) = xaire_deref(head(vals), dgen);
        if ok.is_none() {
            (None, dv)
        } else {
            let s = (if stringp(dv) { dv } else { xaire_format_val(xaire_reify_mem_val(dv, mem)) });
            xaire_fmt_trap_vals(tail(vals), dgen, mem, cons(s, acc))
        }
    }
}

/// Syncs unpacked hot-loop registers `(fn, blk, pc, env, fuel, cyc)` back into the 22-slot engine state vector.
// local
fn xaire_sync_st(st: XaaeState, fn_: Vec<Val>, blk: Vec<Val>, pc: i64, env: XaaeEnvMap, fuel: i64, cyc: i64) -> XaaeState {
    vec![
        fn_,
        blk,
        pc,
        env,
        st[4],
        st[5],
        st[6],
        st[7],
        st[8],
        st[9],
        st[10],
        st[11],
        st[12],
        fuel,
        cyc,
        st[15],
        st[16],
        st[17],
        st[18],
        st[19],
        st[20],
        st[21]
    ]
}

/// Fast-path lookup macro for an SSA variable operand in string-keyed map `env`.
// macro
pub fn xaire_map_var(op: Val, env: Val) -> Val {
    vec![sym("let"), vec![vec![sym("_xmv_op"), op]], vec![sym("if"), vec![sym("eq"), vec![sym("car"), sym("_xmv_op")], vec![sym("quote"), sym("var")]], vec![sym("get-or"), env, vec![sym("cadr"), sym("_xmv_op")], sym("xaire-missing-operand")], sym("xaire-missing-operand")]]
}

/// Fast-path 0..3 edge parameter binder for string-keyed map `env` (`nregs > 48`), reading all operands before writes.
// local
fn xaire_bind_edge_map(bps: XaaeAnyList, eops: XaaeAnyList, env: HashMap<Val, Val>, mdata: XaaeStrMap, vt: XaaeStrMap) -> Val {
    if (bps.is_none() && eops.is_none()) {
        (true, env)
    } else if (bps.is_none() || eops.is_none()) {
        (None, None)
    } else if (tail(bps).is_none() && tail(eops).is_none()) {
        let (ok0, rv0) = xaire_eval_op(head(eops), env, mdata, vt);
        if ok0.is_none() {
            (None, None)
        } else {
            (true, map_put(env, head(head(bps)), rv0))
        }
    } else if (pairp(tail(bps)) &&
        tail(tail(bps)).is_none() &&
        pairp(tail(eops)) &&
        tail(tail(eops)).is_none()) {
        let (ok0, rv0) = xaire_eval_op(head(eops), env, mdata, vt);
        if ok0.is_none() {
            (None, None)
        } else {
            let (ok1, rv1) = xaire_eval_op(head(tail(eops)), env, mdata, vt);
            if ok1.is_none() {
                (None, None)
            } else {
                (true, map_put(map_put(env, head(head(bps)), rv0), head(head(tail(bps))), rv1))
            }
        }
    } else {
        (None, None)
    }
}

/// Fast-path pure AIR-H binary arithmetic and comparison step on string-keyed map `env` (`nregs > 48`).
// local
// !caps: (!io !try)
fn xaire_step_map_binop(tag: Symbol, dnm: String, args: XaaeAnyList, inst: XaaeAnyList, fn_: Vec<Val>, blk: Vec<Val>, insts: Vec<Val>, ninsts: i64, pc: i64, env: HashMap<Val, Val>, fuel: i64, cyc: i64, st: XaaeState) -> Val {
    if (!(pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none())) {
        xaire_step_slow_inst(inst, fn_, blk, pc, env, fuel, cyc, st)
    } else {
        let v0 = xaire_map_var(head(args), env);
        let v1 = xaire_map_var(head(tail(args)), env);
        let __xar_case_k = tag;
        if __xar_case_k == sym("h.add") || __xar_case_k == sym("h.sub") || __xar_case_k == sym("h.mul") || __xar_case_k == sym("h.div") || __xar_case_k == sym("h.mod") {
            if (numberp(v0) &&
                numberp(v1) &&
                (((!(al_eq(tag, sym("h.div")))) && (!(al_eq(tag, sym("h.mod"))))) || (!(v1 == 0)))) {
                let r = {
                    let __xar_case_k_2 = tag;
                    if __xar_case_k_2 == sym("h.add") {
                        (v0 + v1)
                    } else if __xar_case_k_2 == sym("h.sub") {
                        (v0 - v1)
                    } else if __xar_case_k_2 == sym("h.mul") {
                        (v0 * v1)
                    } else if __xar_case_k_2 == sym("h.div") {
                        al_div(v0, v1)
                    } else {
                        al_mod(v0, v1)
                    }
                };
                if (xaire_st_astk(st).is_none() || al_truthy(&(xaire_fixnum_p(r)))) {
                    xaire_step_map_inst(fn_, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, r), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                } else {
                    xaire_step_slow_inst(inst, fn_, blk, pc, env, fuel, cyc, st)
                }
            } else {
                xaire_step_slow_inst(inst, fn_, blk, pc, env, fuel, cyc, st)
            }
        } else if __xar_case_k == sym("h.lt") || __xar_case_k == sym("h.le") || __xar_case_k == sym("h.gt") || __xar_case_k == sym("h.ge") || __xar_case_k == sym("h.num.eq") {
            if (numberp(v0) && numberp(v1)) {
                let b = {
                    let __xar_case_k_2 = tag;
                    if __xar_case_k_2 == sym("h.lt") {
                        (v0 < v1)
                    } else if __xar_case_k_2 == sym("h.le") {
                        (v0 <= v1)
                    } else if __xar_case_k_2 == sym("h.gt") {
                        (v0 > v1)
                    } else if __xar_case_k_2 == sym("h.ge") {
                        (v0 >= v1)
                    } else {
                        (v0 == v1)
                    }
                };
                xaire_step_map_inst(fn_, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, (if al_truthy(&(b)) { vec![sym("xaire-b1"), true] } else { vec![sym("xaire-b1"), None] })), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
            } else {
                xaire_step_slow_inst(inst, fn_, blk, pc, env, fuel, cyc, st)
            }
        } else if __xar_case_k == sym("h.fx.add") || __xar_case_k == sym("h.fx.sub") || __xar_case_k == sym("h.fx.mul") || __xar_case_k == sym("h.fx.and") || __xar_case_k == sym("h.fx.or") || __xar_case_k == sym("h.fx.xor") || __xar_case_k == sym("h.fx.shl") || __xar_case_k == sym("h.fx.shr") {
            if (al_truthy(&(xaire_fixnum_p(v0))) && al_truthy(&(xaire_fixnum_p(v1)))) {
                let r = {
                    let __xar_case_k_2 = tag;
                    if __xar_case_k_2 == sym("h.fx.add") {
                        al_wrap((v0 + v1))
                    } else if __xar_case_k_2 == sym("h.fx.sub") {
                        al_wrap((v0 - v1))
                    } else if __xar_case_k_2 == sym("h.fx.mul") {
                        al_wrap((v0 * v1))
                    } else if __xar_case_k_2 == sym("h.fx.and") {
                        (v0 & v1)
                    } else if __xar_case_k_2 == sym("h.fx.or") {
                        (v0 | v1)
                    } else if __xar_case_k_2 == sym("h.fx.xor") {
                        (v0 ^ v1)
                    } else if __xar_case_k_2 == sym("h.fx.shl") {
                        al_wrap((v0 << ((v1 & 63) & 63)))
                    } else {
                        (v0 >> ((v1 & 63) & 63))
                    }
                };
                xaire_step_map_inst(fn_, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, r), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
            } else {
                xaire_step_slow_inst(inst, fn_, blk, pc, env, fuel, cyc, st)
            }
        } else if __xar_case_k == sym("h.fx.eq") || __xar_case_k == sym("h.fx.lt") || __xar_case_k == sym("h.fx.le") || __xar_case_k == sym("h.fx.gt") || __xar_case_k == sym("h.fx.ge") {
            if (al_truthy(&(xaire_fixnum_p(v0))) && al_truthy(&(xaire_fixnum_p(v1)))) {
                let b = {
                    let __xar_case_k_2 = tag;
                    if __xar_case_k_2 == sym("h.fx.eq") {
                        (v0 == v1)
                    } else if __xar_case_k_2 == sym("h.fx.lt") {
                        (v0 < v1)
                    } else if __xar_case_k_2 == sym("h.fx.le") {
                        (v0 <= v1)
                    } else if __xar_case_k_2 == sym("h.fx.gt") {
                        (v0 > v1)
                    } else {
                        (v0 >= v1)
                    }
                };
                xaire_step_map_inst(fn_, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, (if al_truthy(&(b)) { vec![sym("xaire-b1"), true] } else { vec![sym("xaire-b1"), None] })), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
            } else {
                xaire_step_slow_inst(inst, fn_, blk, pc, env, fuel, cyc, st)
            }
        } else if __xar_case_k == sym("h.eq") || __xar_case_k == sym("h.ne") {
            if ((!(al_eq(v0, xaire_missing_operand))) &&
                (!(al_eq(v1, xaire_missing_operand))) &&
                (!pairp(v0)) &&
                (!pairp(v1))) {
                let b = (if al_eq(tag, sym("h.eq")) { al_eq(v0, v1) } else { (!(al_eq(v0, v1))) });
                xaire_step_map_inst(fn_, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, (if al_truthy(&(b)) { vec![sym("xaire-b1"), true] } else { vec![sym("xaire-b1"), None] })), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
            } else {
                xaire_step_slow_inst(inst, fn_, blk, pc, env, fuel, cyc, st)
            }
        } else {
            xaire_step_slow_inst(inst, fn_, blk, pc, env, fuel, cyc, st)
        }
    }
}

/// Fast-path terminator step on string-keyed map `env` (`nregs > 48`) for `br` and `jump` with zero `st` copies.
// local
// !caps: (!io !try)
fn xaire_step_map_term(fn_: Vec<Val>, blk: Vec<Val>, pc: i64, env: HashMap<Val, Val>, fuel: i64, cyc: i64, st: XaaeState) -> Val {
    let term = al_at(blk, 4);
    let ttag = head(term);
    let targs = head(tail(tail(term)));
    if (!xaire_st_chkf(st).is_none()) {
        xaire_step_slow_term(term, fn_, blk, pc, env, fuel, cyc, st)
    } else {
        let __xar_case_k = ttag;
        if __xar_case_k == sym("br") {
            if (pairp(targs) && pairp(tail(targs)) && pairp(tail(tail(targs)))) {
                let cnd = xaire_map_var(head(targs), env);
                if al_eq(cnd, xaire_missing_operand) {
                    xaire_step_slow_term(term, fn_, blk, pc, env, fuel, cyc, st)
                } else {
                    let bref = (if al_truthy(&(xaire_b1_true_p(cnd))) { head(tail(targs)) } else { head(tail(tail(targs))) });
                    let tblk = (al_at(fn_, 4)).get(head(tail(bref)));
                    if tblk.is_none() {
                        xaire_step_slow_term(term, fn_, blk, pc, env, fuel, cyc, st)
                    } else {
                        let (ok, nenv) = xaire_bind_edge_map(al_at(tblk, 2), head(tail(tail(bref))), env, xaire_st_data(st), al_at(fn_, 6));
                        if ok.is_none() {
                            xaire_step_slow_term(term, fn_, blk, pc, env, fuel, cyc, st)
                        } else {
                            let ni = al_at(tblk, 3);
                            xaire_step_map_inst(fn_, tblk, ni, ni.len(), 0, nenv, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                        }
                    }
                }
            } else {
                xaire_step_slow_term(term, fn_, blk, pc, env, fuel, cyc, st)
            }
        } else if __xar_case_k == sym("jump") {
            if (head(tail(tail(tail(term)))).is_none() &&
                pairp(targs) &&
                al_eq(head(head(targs)), sym("blk-ref")) &&
                (al_map_get_or(env, sym("xaire-join-results"), None)).is_none()) {
                let bref = head(targs);
                let tblk = (al_at(fn_, 4)).get(head(tail(bref)));
                if tblk.is_none() {
                    xaire_step_slow_term(term, fn_, blk, pc, env, fuel, cyc, st)
                } else {
                    let (ok, nenv) = xaire_bind_edge_map(al_at(tblk, 2), head(tail(tail(bref))), env, xaire_st_data(st), al_at(fn_, 6));
                    if ok.is_none() {
                        xaire_step_slow_term(term, fn_, blk, pc, env, fuel, cyc, st)
                    } else {
                        let ni = al_at(tblk, 3);
                        xaire_step_map_inst(fn_, tblk, ni, ni.len(), 0, nenv, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                    }
                }
            } else {
                xaire_step_slow_term(term, fn_, blk, pc, env, fuel, cyc, st)
            }
        } else {
            xaire_step_slow_term(term, fn_, blk, pc, env, fuel, cyc, st)
        }
    }
}

/// Unpacked tail-recursive hot step loop for large functions (`nregs > 48`) on string-keyed map `env`
/// with zero `st` copies on fast ops and zero vector copies on slow ops.
// local
// !caps: (!io !try)
fn xaire_step_map_inst(fn_: Vec<Val>, blk: Vec<Val>, insts: Vec<Val>, ninsts: i64, pc: i64, env: HashMap<Val, Val>, fuel: i64, cyc: i64, st: XaaeState) -> Val {
    if (fuel <= 0) {
        (vec![sym("trap"), "fuel", "fuel limit exhausted"], xaire_st_tc(st))
    } else if (pc >= ninsts) {
        xaire_step_map_term(fn_, blk, pc, env, fuel, cyc, st)
    } else {
        let inst = al_at(insts, pc);
        let tag = head(inst);
        let dsts = head(tail(inst));
        let args = head(tail(tail(tail(inst))));
        let facts = head(tail(tail(tail(tail(inst)))));
        if (pairp(dsts) && tail(dsts).is_none() && (xaire_st_chkf(st).is_none() || facts.is_none())) {
            let dnm = head(head(dsts));
            if al_eq(tag, sym("h.const")) {
                if (pairp(args) && tail(args).is_none()) {
                    let op0 = head(args);
                    let t0 = head(op0);
                    if (al_eq(t0, sym("imm-i")) || al_eq(t0, sym("imm-f"))) {
                        xaire_step_map_inst(fn_, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, head(tail(op0))), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                    } else {
                        xaire_step_slow_inst(inst, fn_, blk, pc, env, fuel, cyc, st)
                    }
                } else {
                    xaire_step_slow_inst(inst, fn_, blk, pc, env, fuel, cyc, st)
                }
            } else if al_eq(tag, sym("h.null?")) {
                if (pairp(args) && tail(args).is_none()) {
                    let v0 = xaire_map_var(head(args), env);
                    if ((!(al_eq(v0, xaire_missing_operand))) && (!pairp(v0))) {
                        xaire_step_map_inst(fn_, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, (if v0.is_none() { vec![sym("xaire-b1"), true] } else { vec![sym("xaire-b1"), None] })), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                    } else {
                        xaire_step_slow_inst(inst, fn_, blk, pc, env, fuel, cyc, st)
                    }
                } else {
                    xaire_step_slow_inst(inst, fn_, blk, pc, env, fuel, cyc, st)
                }
            } else {
                xaire_step_map_binop(tag, dnm, args, inst, fn_, blk, insts, ninsts, pc, env, fuel, cyc, st)
            }
        } else {
            xaire_step_slow_inst(inst, fn_, blk, pc, env, fuel, cyc, st)
        }
    }
}

/// Re-enters the `!vec` (`nregs <= 48`) or map (`nregs > 48`) fast step loop from an updated state vector `res`.
// local
// !caps: (!io !try)
fn xaire_resume_fast(res: XaaeState) -> Val {
    let nfn = res[0];
    let nblk = res[1];
    let env = res[3];
    if vecp(env) {
        let nfinsts = al_at(nblk, 5);
        xaire_step_fast_inst(nfn, nblk, nfinsts, nfinsts.len(), res[2], xaire_thaw_regs(env), al_at(nfn, 12), res[13], res[14], res)
    } else {
        let ni = al_at(nblk, 3);
        xaire_step_map_inst(nfn, nblk, ni, ni.len(), res[2], env, res[13], res[14], res)
    }
}

/// Cold fallback for instructions that mutate memory, stack, check facts, or take slow/trapping paths.
// local
// !caps: (!io !try)
fn xaire_step_slow_inst(inst: XaaeAnyList, fn_: Vec<Val>, blk: Vec<Val>, pc: i64, env: XaaeEnvMap, fuel: i64, cyc: i64, st: XaaeState) -> Val {
    let st1 = xaire_sync_st(st, fn_, blk, pc, env, fuel, cyc);
    let (ok, res) = xaire_exec_inst(inst, st1);
    if (!ok.is_none()) {
        xaire_resume_fast(res)
    } else {
        let (ok2, res2) = xaire_unwind_trap(res, st1);
        if (!ok2.is_none()) {
            xaire_resume_fast(res2)
        } else if (pairp(res2) && al_eq(head(res2), sym("xaire-halt"))) {
            (nth(1, res2), nth(2, res2))
        } else {
            (res2, xaire_st_tc(st1))
        }
    }
}

/// Cold fallback for terminators not handled inline by `xaire-step-fast-term`.
// local
// !caps: (!io !try)
fn xaire_step_slow_term(term: XaaeAnyList, fn_: Vec<Val>, blk: Vec<Val>, pc: i64, env: XaaeEnvMap, fuel: i64, cyc: i64, st: XaaeState) -> Val {
    let st1 = xaire_sync_st(st, fn_, blk, pc, env, fuel, cyc);
    let (ok, res) = xaire_exec_term(term, st1);
    if (!ok.is_none()) {
        xaire_resume_fast(res)
    } else {
        let (ok2, res2) = xaire_unwind_trap(res, st1);
        if (!ok2.is_none()) {
            xaire_resume_fast(res2)
        } else if (pairp(res2) && al_eq(head(res2), sym("xaire-halt"))) {
            (nth(1, res2), nth(2, res2))
        } else {
            (res2, xaire_st_tc(st1))
        }
    }
}

/// Fast-path 64-bit AIR-L integer ALU and comparison step writing in place into `!vec` `regs`.
// local
// !caps: (!io !try)
// !unique: regs: (!vec any)
fn xaire_step_fast_l_inst(fi: Vec<Val>, fn_: Vec<Val>, blk: Vec<Val>, finsts: Vec<Val>, ninsts: i64, pc: i64, regs: Vec<Val>, blks: Vec<Val>, fuel: i64, cyc: i64, st: XaaeState) -> Val {
    let fop = al_at(fi, 0);
    let dsl = al_at(fi, 1);
    let o0 = al_at(fi, 2);
    let o1 = al_at(fi, 3);
    let v0 = (if al_truthy(&(fixnump(o0))) { al_at(regs, o0) } else { o0 });
    let v1 = (if al_truthy(&(fixnump(o1))) { al_at(regs, o1) } else { o1 });
    if (pairp(v0) &&
        al_eq(head(v0), sym("xaire-i64")) &&
        pairp(v1) &&
        al_eq(head(v1), sym("xaire-i64"))) {
        let ia = head(tail(v0));
        let ib = head(tail(v1));
        if (fop <= 30) {
            let r = {
                match fop {
                    28 => {
                        xaire_mk_i64((ia + ib))
                    }
                    29 => {
                        xaire_mk_i64((ia - ib))
                    }
                    _ => {
                        xaire_mk_i64((ia * ib))
                    }
                }
            };
            xaire_step_fast_inst(fn_, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, r), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
        } else {
            let b = {
                match fop {
                    31 => {
                        (ia == ib)
                    }
                    32 => {
                        (!(ia == ib))
                    }
                    33 => {
                        (ia < ib)
                    }
                    34 => {
                        (ia <= ib)
                    }
                    35 => {
                        (ia > ib)
                    }
                    _ => {
                        (ia >= ib)
                    }
                }
            };
            xaire_step_fast_inst(fn_, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, (if al_truthy(&(b)) { vec![sym("xaire-b1"), true] } else { vec![sym("xaire-b1"), None] })), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
        }
    } else {
        xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn_, blk, pc, regs, fuel, cyc, st)
    }
}

/// Self-tail-recursive hot instruction loop: charges fuel and executes pre-compiled dense opcodes in place on `!vec` `regs`.
// local
// !caps: (!io !try)
// !unique: regs: (!vec any)
fn xaire_step_fast_inst(fn_: Vec<Val>, blk: Vec<Val>, finsts: Vec<Val>, ninsts: i64, pc: i64, regs: Vec<Val>, blks: Vec<Val>, fuel: i64, cyc: i64, st: XaaeState) -> Val {
    if (fuel <= 0) {
        (vec![sym("trap"), "fuel", "fuel limit exhausted"], xaire_st_tc(st))
    } else if (pc >= ninsts) {
        xaire_step_fast_term(fn_, blk, pc, regs, blks, fuel, cyc, st)
    } else {
        let fi = al_at(finsts, pc);
        if fi.is_none() {
            xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn_, blk, pc, regs, fuel, cyc, st)
        } else {
            let fop = al_at(fi, 0);
            if (fop >= 28) {
                xaire_step_fast_l_inst(fi, fn_, blk, finsts, ninsts, pc, regs, blks, fuel, cyc, st)
            } else {
                let dsl = al_at(fi, 1);
                let a0 = al_at(fi, 2);
                let a1 = al_at(fi, 3);
                match fop {
                    1 => {
                        xaire_step_fast_inst(fn_, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, a0), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                    }
                    2 | 3 | 4 | 5 | 6 => {
                        let v0 = al_at(regs, a0);
                        let v1 = al_at(regs, a1);
                        if (numberp(v0) && numberp(v1) && ((fop < 5) || (!(v1 == 0)))) {
                            let r = {
                                match fop {
                                    2 => {
                                        (v0 + v1)
                                    }
                                    3 => {
                                        (v0 - v1)
                                    }
                                    4 => {
                                        (v0 * v1)
                                    }
                                    5 => {
                                        al_div(v0, v1)
                                    }
                                    _ => {
                                        al_mod(v0, v1)
                                    }
                                }
                            };
                            if (xaire_st_astk(st).is_none() || al_truthy(&(xaire_fixnum_p(r)))) {
                                xaire_step_fast_inst(fn_, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, r), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                            } else {
                                xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn_, blk, pc, regs, fuel, cyc, st)
                            }
                        } else {
                            xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn_, blk, pc, regs, fuel, cyc, st)
                        }
                    }
                    7 | 8 | 9 | 10 | 11 => {
                        let v0 = al_at(regs, a0);
                        let v1 = al_at(regs, a1);
                        if (numberp(v0) && numberp(v1)) {
                            let b = {
                                match fop {
                                    7 => {
                                        (v0 < v1)
                                    }
                                    8 => {
                                        (v0 <= v1)
                                    }
                                    9 => {
                                        (v0 > v1)
                                    }
                                    10 => {
                                        (v0 >= v1)
                                    }
                                    _ => {
                                        (v0 == v1)
                                    }
                                }
                            };
                            xaire_step_fast_inst(fn_, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, (if al_truthy(&(b)) { vec![sym("xaire-b1"), true] } else { vec![sym("xaire-b1"), None] })), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                        } else {
                            xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn_, blk, pc, regs, fuel, cyc, st)
                        }
                    }
                    12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 => {
                        let v0 = al_at(regs, a0);
                        let v1 = al_at(regs, a1);
                        if (al_truthy(&(xaire_fixnum_p(v0))) && al_truthy(&(xaire_fixnum_p(v1)))) {
                            let r = {
                                match fop {
                                    12 => {
                                        al_wrap((v0 + v1))
                                    }
                                    13 => {
                                        al_wrap((v0 - v1))
                                    }
                                    14 => {
                                        al_wrap((v0 * v1))
                                    }
                                    15 => {
                                        (v0 & v1)
                                    }
                                    16 => {
                                        (v0 | v1)
                                    }
                                    17 => {
                                        (v0 ^ v1)
                                    }
                                    18 => {
                                        al_wrap((v0 << ((v1 & 63) & 63)))
                                    }
                                    _ => {
                                        (v0 >> ((v1 & 63) & 63))
                                    }
                                }
                            };
                            xaire_step_fast_inst(fn_, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, r), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                        } else {
                            xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn_, blk, pc, regs, fuel, cyc, st)
                        }
                    }
                    20 | 21 | 22 | 23 | 24 => {
                        let v0 = al_at(regs, a0);
                        let v1 = al_at(regs, a1);
                        if (al_truthy(&(xaire_fixnum_p(v0))) && al_truthy(&(xaire_fixnum_p(v1)))) {
                            let b = {
                                match fop {
                                    20 => {
                                        (v0 == v1)
                                    }
                                    21 => {
                                        (v0 < v1)
                                    }
                                    22 => {
                                        (v0 <= v1)
                                    }
                                    23 => {
                                        (v0 > v1)
                                    }
                                    _ => {
                                        (v0 >= v1)
                                    }
                                }
                            };
                            xaire_step_fast_inst(fn_, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, (if al_truthy(&(b)) { vec![sym("xaire-b1"), true] } else { vec![sym("xaire-b1"), None] })), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                        } else {
                            xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn_, blk, pc, regs, fuel, cyc, st)
                        }
                    }
                    25 | 26 => {
                        let v0 = al_at(regs, a0);
                        let v1 = al_at(regs, a1);
                        if ((!(al_eq(v0, xaire_missing_operand))) &&
                            (!(al_eq(v1, xaire_missing_operand))) &&
                            (!pairp(v0)) &&
                            (!pairp(v1))) {
                            let b = (if (fop == 25) { al_eq(v0, v1) } else { (!(al_eq(v0, v1))) });
                            xaire_step_fast_inst(fn_, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, (if al_truthy(&(b)) { vec![sym("xaire-b1"), true] } else { vec![sym("xaire-b1"), None] })), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                        } else {
                            xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn_, blk, pc, regs, fuel, cyc, st)
                        }
                    }
                    _ => {
                        let v0 = al_at(regs, a0);
                        if ((!(al_eq(v0, xaire_missing_operand))) && (!pairp(v0))) {
                            xaire_step_fast_inst(fn_, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, (if v0.is_none() { vec![sym("xaire-b1"), true] } else { vec![sym("xaire-b1"), None] })), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                        } else {
                            xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn_, blk, pc, regs, fuel, cyc, st)
                        }
                    }
                }
            }
        }
    }
}

/// Transfers control along a pre-resolved `br`/`jump` edge, binding 0..3 edge parameters in parallel on `!vec` `regs`.
// local
// !caps: (!io !try)
// !unique: regs: (!vec any)
fn xaire_step_fast_edge(fn_: Vec<Val>, blk: Vec<Val>, pc: i64, regs: Vec<Val>, blks: Vec<Val>, fuel: i64, cyc: i64, st: XaaeState, bid: i64, ps: Vec<Val>, as_: Vec<Val>) -> Val {
    let np = ps.len();
    let tblk = al_at(blks, bid);
    match np {
        0 => {
            let nf = al_at(tblk, 5);
            xaire_step_fast_inst(fn_, tblk, nf, nf.len(), 0, regs, blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
        }
        1 => {
            let v0 = al_at(regs, al_at(as_, 0));
            if al_eq(v0, xaire_missing_operand) {
                xaire_step_slow_term(al_at(blk, 4), fn_, blk, pc, regs, fuel, cyc, st)
            } else {
                let nf = al_at(tblk, 5);
                xaire_step_fast_inst(fn_, tblk, nf, nf.len(), 0, map_put(regs, al_at(ps, 0), v0), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
            }
        }
        2 => {
            let v0 = al_at(regs, al_at(as_, 0));
            let v1 = al_at(regs, al_at(as_, 1));
            if (al_eq(v0, xaire_missing_operand) || al_eq(v1, xaire_missing_operand)) {
                xaire_step_slow_term(al_at(blk, 4), fn_, blk, pc, regs, fuel, cyc, st)
            } else {
                let nf = al_at(tblk, 5);
                xaire_step_fast_inst(fn_, tblk, nf, nf.len(), 0, map_put(map_put(regs, al_at(ps, 0), v0), al_at(ps, 1), v1), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
            }
        }
        _ => {
            let v0 = al_at(regs, al_at(as_, 0));
            let v1 = al_at(regs, al_at(as_, 1));
            let v2 = al_at(regs, al_at(as_, 2));
            if (al_eq(v0, xaire_missing_operand) ||
                al_eq(v1, xaire_missing_operand) ||
                al_eq(v2, xaire_missing_operand)) {
                xaire_step_slow_term(al_at(blk, 4), fn_, blk, pc, regs, fuel, cyc, st)
            } else {
                let nf = al_at(tblk, 5);
                xaire_step_fast_inst(fn_, tblk, nf, nf.len(), 0, map_put(map_put(map_put(regs, al_at(ps, 0), v0), al_at(ps, 1), v1), al_at(ps, 2), v2), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
            }
        }
    }
}

/// Binds 0..3 tail-call arguments into callee's fresh or reused register file `!vec` for both func and entry params.
// local
// !unique: r0: (!vec any), -> (!vec any)
fn xaire_write_tcall_regs(r0: Vec<Val>, fps: Vec<Val>, eps: Vec<Val>, na: i64, v0: Val, v1: Val, v2: Val) -> Vec<Val> {
    match na {
        0 => {
            r0
        }
        1 => {
            let f0 = al_at(fps, 0);
            let e0 = al_at(eps, 0);
            if (f0 == e0) {
                map_put(r0, f0, v0)
            } else {
                map_put(map_put(r0, f0, v0), e0, v0)
            }
        }
        2 => {
            let f0 = al_at(fps, 0);
            let f1 = al_at(fps, 1);
            let e0 = al_at(eps, 0);
            let e1 = al_at(eps, 1);
            let r1: Vec<Val> = map_put(map_put(r0, f0, v0), f1, v1); // !unique
            let r2: Vec<Val> = (if (f0 == e0) { r1 } else { map_put(r1, e0, v0) }); // !unique
            if (f1 == e1) {
                r2
            } else {
                map_put(r2, e1, v1)
            }
        }
        _ => {
            let f0 = al_at(fps, 0);
            let f1 = al_at(fps, 1);
            let f2 = al_at(fps, 2);
            let e0 = al_at(eps, 0);
            let e1 = al_at(eps, 1);
            let e2 = al_at(eps, 2);
            let r1: Vec<Val> = map_put(map_put(map_put(r0, f0, v0), f1, v1), f2, v2); // !unique
            let r2: Vec<Val> = (if (f0 == e0) { r1 } else { map_put(r1, e0, v0) }); // !unique
            let r3: Vec<Val> = (if (f1 == e1) { r2 } else { map_put(r2, e1, v1) }); // !unique
            if (f2 == e2) {
                r3
            } else {
                map_put(r3, e2, v2)
            }
        }
    }
}

/// Executes a pre-compiled `tailcall`/`tailcall.u` with zero-allocation `!vec` reuse on self-tailcalls.
// local
// !caps: (!io !try)
// !unique: regs: (!vec any)
fn xaire_step_fast_tcall(fn_: Vec<Val>, blk: Vec<Val>, pc: i64, regs: Vec<Val>, fuel: i64, cyc: i64, st: XaaeState, self_p: bool, cname: String, as_: Vec<Val>) -> Val {
    if ((!xaire_st_kstk(st).is_none()) || (!xaire_st_astk(st).is_none())) {
        xaire_step_slow_term(al_at(blk, 4), fn_, blk, pc, regs, fuel, cyc, st)
    } else {
        let callee0 = (if al_truthy(&(self_p)) { fn_ } else { xaire_st_fmap(st).get(cname) });
        if callee0.is_none() {
            xaire_step_slow_term(al_at(blk, 4), fn_, blk, pc, regs, fuel, cyc, st)
        } else {
            let (callee, fmap1) = if al_truthy(&(self_p)) {
    (fn_, xaire_st_fmap(st))
} else {
    xaire_ensure_fn(callee0, xaire_st_fmap(st))
};
            let st_m = (if al_eq(fmap1, xaire_st_fmap(st)) { st } else { map_put(st, 16, fmap1) });
            if ((!al_truthy(&(self_p))) && (al_at(callee, 9) == 0)) {
                xaire_step_slow_term(al_at(blk, 4), fn_, blk, pc, regs, fuel, cyc, st_m)
            } else {
                let eblk = al_at(callee, 8);
                let fps = al_at(callee, 11);
                let eps = al_at(eblk, 7);
                let na = as_.len();
                if ((!(na == fps.len())) || (!(na == eps.len()))) {
                    xaire_step_slow_term(al_at(blk, 4), fn_, blk, pc, regs, fuel, cyc, st_m)
                } else {
                    let v0 = (if (na >= 1) { al_at(regs, al_at(as_, 0)) } else { None });
                    let v1 = (if (na >= 2) { al_at(regs, al_at(as_, 1)) } else { None });
                    let v2 = (if (na >= 3) { al_at(regs, al_at(as_, 2)) } else { None });
                    let miss = (
                        ((na >= 1) && al_eq(v0, xaire_missing_operand)) ||
                        (
                            ((na >= 2) && al_eq(v1, xaire_missing_operand)) ||
                            ((na >= 3) && al_eq(v2, xaire_missing_operand))
                        )
                    );
                    if al_truthy(&(miss)) {
                        xaire_step_slow_term(al_at(blk, 4), fn_, blk, pc, regs, fuel, cyc, st_m)
                    } else {
                        let nf = al_at(eblk, 5);
                        let st2 = (if xaire_st_cur_clo(st_m).is_none() { st_m } else { map_put(st_m, 21, None) });
                        let r2: Vec<Val> = xaire_write_tcall_regs(if al_truthy(&(self_p)) {
                            xaire_clear_regs(regs, al_at(callee, 9))
                        } else {
                            xaire_new_regs_mut(al_at(callee, 9), al_at(callee, 10))
                        }, fps, eps, na, v0, v1, v2); // !unique
                        xaire_step_fast_inst(callee, eblk, nf, nf.len(), 0, r2, al_at(callee, 12), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st2)
                    }
                }
            }
        }
    }
}

/// Fast-path terminator step: follows pre-compiled `br`, `jump` and `tailcall*` edges directly via block IDs.
// local
// !caps: (!io !try)
// !unique: regs: (!vec any)
fn xaire_step_fast_term(fn_: Vec<Val>, blk: Vec<Val>, pc: i64, regs: Vec<Val>, blks: Vec<Val>, fuel: i64, cyc: i64, st: XaaeState) -> Val {
    let ft = al_at(blk, 6);
    if (ft.is_none() || (!xaire_st_chkf(st).is_none())) {
        xaire_step_slow_term(al_at(blk, 4), fn_, blk, pc, regs, fuel, cyc, st)
    } else {
        match al_at(ft, 0) {
            1 => {
                let cnd = al_at(regs, al_at(ft, 1));
                if al_eq(cnd, xaire_missing_operand) {
                    xaire_step_slow_term(al_at(blk, 4), fn_, blk, pc, regs, fuel, cyc, st)
                } else if al_truthy(&(xaire_b1_true_p(cnd))) {
                    xaire_step_fast_edge(fn_, blk, pc, regs, blks, fuel, cyc, st, al_at(ft, 2), al_at(ft, 3), al_at(ft, 4))
                } else {
                    xaire_step_fast_edge(fn_, blk, pc, regs, blks, fuel, cyc, st, al_at(ft, 5), al_at(ft, 6), al_at(ft, 7))
                }
            }
            2 => {
                if (al_at(regs, 0)).is_none() {
                    xaire_step_fast_edge(fn_, blk, pc, regs, blks, fuel, cyc, st, al_at(ft, 1), al_at(ft, 2), al_at(ft, 3))
                } else {
                    xaire_step_slow_term(al_at(blk, 4), fn_, blk, pc, regs, fuel, cyc, st)
                }
            }
            4 => {
                xaire_step_fast_tcall(fn_, blk, pc, regs, fuel, cyc, st, true, al_at(ft, 1), al_at(ft, 2))
            }
            _ => {
                xaire_step_fast_tcall(fn_, blk, pc, regs, fuel, cyc, st, None, al_at(ft, 1), al_at(ft, 2))
            }
        }
    }
}

/// Main trampoline step loop (100% tail-recursive), returning (values outcome final-tc) with `xa-try` trap unwinding.
// local
// !caps: (!io !try)
fn xaire_step_loop(st: XaaeState) -> Val {
    xaire_resume_fast(st)
}

/// Coerces a parsed CLI literal argument into the raw AIR-L wrapper expected by an entry parameter's declared type.
pub fn xaire_coerce_cli_arg(arg: Val, pty: Val) -> Val {
    if (pty == "i64") {
        xaire_mk_i64((if numberp(arg) { arg } else { 0 }))
    } else if (pty == "i32") {
        xaire_mk_int_typed((if numberp(arg) { arg } else { 0 }), "i32")
    } else if (pty == "i16") {
        xaire_mk_int_typed((if numberp(arg) { arg } else { 0 }), "i16")
    } else if (pty == "i8") {
        xaire_mk_int_typed((if numberp(arg) { arg } else { 0 }), "i8")
    } else if (pty == "f64") {
        xaire_mk_f64((if f64p(arg) { arg } else { (if numberp(arg) { f64(arg) } else { f64(0) }) }))
    } else if (pty == "f32") {
        xaire_mk_f64(xaire_round_f32((if f64p(arg) { arg } else { (if numberp(arg) { f64(arg) } else { f64(0) }) })))
    } else if (pty == "b1") {
        xaire_mk_b1((!arg.is_none()))
    } else if (pty == "ptr") {
        xaire_mk_ptr((if numberp(arg) { arg } else { 0 }))
    } else {
        arg
    }
}

/// Coerces CLI arguments pairwise against the entry function's parameter list.
pub fn xaire_coerce_cli_args(args: XaaeAnyList, params: XaaeAnyList, acc: XaaeAnyList) -> XaaeAnyList {
    if args.is_none() {
        reverse(acc)
    } else if params.is_none() {
        xaire_append(reverse(acc), args)
    } else {
        xaire_coerce_cli_args(tail(args), tail(params), cons(xaire_coerce_cli_arg(head(args), nth(1, head(params))), acc))
    }
}

/// Writes a `raw` data section's byte sequence into virtual memory and yields the updated memory and byte length.
pub fn xaire_write_raw_bytes_loop(mem: XaaeMemMap, addr: Val, bs: XaaeIntList, i: i64) -> Val {
    if bs.is_none() {
        (mem, i)
    } else {
        xaire_write_raw_bytes_loop(xaire_write_byte(mem, (addr + i), head(bs)), addr, tail(bs), al_wrap((i + 1)))
    }
}

/// Allocates all `xaire-raw-bytes` module data buffers into virtual memory (8-byte aligned from
/// 0x08000000) and rebinds their data labels to raw pointers.
pub fn xaire_materialize_raw_data_loop(keys: XaaeStrList, mdata: XaaeStrMap, mem: XaaeMemMap, dptr: Val) -> Val {
    if keys.is_none() {
        (mdata, mem)
    } else {
        let k = head(keys);
        let v = mdata.get(k);
        if al_truthy(&(xaire_tag_head_p(v, sym("xaire-raw-bytes")))) {
            let (nmem, nbytes) = xaire_write_raw_bytes_loop(mem, dptr, nth(1, v), 0);
            let step = (if (nbytes <= 0) { 8 } else { (al_div((nbytes + 7), 8) * 8) });
            let nmdata = map_put(mdata, k, xaire_mk_ptr(dptr));
            xaire_materialize_raw_data_loop(tail(keys), nmdata, nmem, (dptr + step))
        } else {
            xaire_materialize_raw_data_loop(tail(keys), mdata, mem, dptr)
        }
    }
}

/// Extracts the concatenated stdout string recorded in TC slot -3 when running with I/O capture enabled.
pub fn xaire_tc_captured_stdout(tc: XaaeMemMap) -> String {
    let cap = tc.get(-3);
    if (pairp(cap) && al_eq(head(cap), sym("capture"))) {
        bytes_concat(reverse(tail(cap)))
    } else {
        ""
    }
}

/// Materializes raw data, selects the entry function, binds coerced CLI args, and runs the step loop
/// with optional stdout capture into TC slot -3 (returning `(values outcome captured-stdout)`).
// !caps: (!io !try)
pub fn xaire_eval_module_opts(mod_: XaaeAnyList, fn_name_opt: Option<String>, cli_args: XaaeAnyList, fuel: Val, check_facts: bool, capture_io: bool) -> (XaaeAnyList, String) {
    let mdata0 = nth(2, mod_);
    let fmap = nth(3, mod_);
    let forder = nth(4, mod_);
    let fname = (if (!fn_name_opt.is_none()) { fn_name_opt } else { (if fmap.contains_key("xa_main") { "xa_main" } else { (if fmap.contains_key("main") { "main" } else { al_list_head_or(forder, "xa_main") }) }) });
    let entry_fn0 = fmap.get(fname);
    if entry_fn0.is_none() {
        (vec![sym("trap"), "user", concat("function not found: ", fname)], "")
    } else {
        let (entry_fn, fmap1) = xaire_ensure_fn(entry_fn0, fmap);
        let (mdata, mem) = xaire_materialize_raw_data_loop(map_keys(mdata0), mdata0, HashMap::new(), 134217728);
        let fparams = al_at(entry_fn, 2);
        let cargs = xaire_coerce_cli_args(cli_args, fparams, None);
        let eblk = al_at(entry_fn, 8);
        let tc0 = xaire_tc_init();
        let tc = (if al_truthy(&(capture_io)) { map_put(tc0, -3, cons(sym("capture"), None)) } else { tc0 });
        let (ok, env1) = xaire_bind_params_loop(
    fparams,
    cargs,
    xaire_new_regs(al_at(entry_fn, 9), al_at(entry_fn, 10)),
    check_facts,
    HashMap::new(),
    mem,
    fname
);
        if ok.is_none() {
            (env1, "")
        } else {
            let (ok2, env2) = xaire_bind_params_loop(
    al_at(eblk, 2),
    cargs,
    env1,
    check_facts,
    HashMap::new(),
    mem,
    concat(fname, ":entry")
);
            if ok2.is_none() {
                (env2, "")
            } else {
                let (res, final_tc) = xaire_step_loop(vec![
    entry_fn,
    eblk,
    0,
    env2,
    None,
    None,
    None,
    1,
    HashMap::new(),
    HashMap::new(),
    mem,
    xaire_hp_init(),
    tc,
    fuel,
    0,
    mdata,
    fmap1,
    check_facts,
    1,
    0,
    HashMap::new(),
    None
]);
                let erets = al_at(entry_fn, 3);
                let en = xaire_list_len(erets);
                let fres = if (pairp(res) &&
                        al_eq(head(res), sym("done")) &&
                        (!(al_truthy(&(xaire_var_results_p(al_at(entry_fn, 7)))))) &&
                        (en >= 1) &&
                        (xaire_list_len(tail(res)) < en)) {
                    cons(sym("done"), xaire_fit_mv_vals(tail(res), en, None))
                } else {
                    res
                };
                (fres, xaire_tc_captured_stdout(final_tc))
            }
        }
    }
}

/// Materializes raw data, selects the entry function (`--call`, `xa_main`, `main`, or first func),
/// binds coerced CLI args, and starts the trampoline step loop.
// !caps: (!io !try)
pub fn xaire_eval_module(mod_: XaaeAnyList, fn_name_opt: Option<String>, cli_args: XaaeAnyList, fuel: Val, check_facts: bool) -> XaaeAnyList {
    let (res, _out): (XaaeAnyList, String) = xaire_eval_module_opts(mod_, fn_name_opt, cli_args, fuel, check_facts, None);
    res
}

/// Parses an AIR module source string and executes it, turning parse failures into `(trap "parse" ...)` results.
// !caps: (!io !try)
pub fn xaire_run_src(src: Val, fn_name: Option<String>, args: XaaeAnyList, fuel: Val, check_facts: bool) -> XaaeAnyList {
    let mr = xaire_parse_module(src);
    if al_truthy(&(xaire_err_p(mr))) {
        vec![sym("trap"), "parse", tail(mr)]
    } else {
        xaire_eval_module(tail(mr), fn_name, args, fuel, check_facts)
    }
}

/// Parses and runs an AIR module with stdout capture enabled, returning `(values outcome captured-stdout)`.
// !caps: (!io !try)
pub fn xaire_run_src_io(src: Val, fn_name: Option<String>, args: XaaeAnyList, fuel: Val, check_facts: bool) -> (XaaeAnyList, String) {
    let mr = xaire_parse_module(src);
    if al_truthy(&(xaire_err_p(mr))) {
        (vec![sym("trap"), "parse", tail(mr)], "")
    } else {
        xaire_eval_module_opts(tail(mr), fn_name, args, fuel, check_facts, true)
    }
}

