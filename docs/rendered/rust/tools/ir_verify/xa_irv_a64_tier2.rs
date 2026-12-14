// [Alien pure view (rust) | 196 fns, 0 structs | 0 effectful]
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

/// Extract the first section tagged `tag` from an `(ev 1 ...)` evidence element, or nil.
pub fn xav_t2_find_ev_sec(ev: Val, tag: String) -> Val {
    if (!(pairp(ev) && (xav_list_len(ev) >= 2) && (xav_air_id(head(ev)) == "ev"))) {
        None
    } else {
        xav_t2_find_sec_loop(tail(tail(ev)), tag)
    }
}

/// Tail loop finding a section tagged `tag` in evidence sections `xs`.
// local
fn xav_t2_find_sec_loop(xs: Val, tag: String) -> Val {
    if (!pairp(xs)) {
        None
    } else if (pairp(head(xs)) && (xav_air_id(head(head(xs))) == tag)) {
        head(xs)
    } else {
        xav_t2_find_sec_loop(tail(xs), tag)
    }
}

/// Extract the `(tier2-v1 ...)` section from an `(ev 1 ...)` evidence element, or nil.
pub fn xav_t2_find_section(ev: Val) -> Val {
    xav_t2_find_ev_sec(ev, "tier2-v1")
}

/// Extract the AIR function name from an `(ev 1 ... (air-fn NAME) ...)` evidence element, or nil.
pub fn xav_t2_find_air_fn_tag(ev: Val) -> Val {
    let s = xav_t2_find_ev_sec(ev, "air-fn");
    if (pairp(s) && (xav_list_len(s) == 2)) {
        xav_air_id(nth(1, s))
    } else {
        None
    }
}

/// True when convention descriptor `conv` contains `tag`.
pub fn xav_t2_conv_has_p(conv: Val, tag: String) -> bool {
    if conv.is_none() {
        None
    } else if pairp(conv) {
        al_or(xav_t2_conv_has_p(head(conv), tag), || xav_t2_conv_has_p(tail(conv), tag))
    } else {
        (xav_air_id(conv) == tag)
    }
}

/// True when representation `r` is SIMD (list `(vec ...)` or `"simd"`).
// local
fn xav_t2_rep_simd_p(r: Val) -> bool {
    ((pairp(r) && (xav_air_id(head(r)) == "vec")) || (xav_air_id(r) == "simd"))
}

/// True when representation `r` is scalar FP (`f64` or `f32`).
// local
fn xav_t2_rep_fp_p(r: Val) -> bool {
    let id = xav_air_id(r);
    ((id == "f64") || (id == "f32"))
}

/// True when any representation in `reps` is SIMD.
// local
fn xav_t2_any_simd_p(reps: Val) -> bool {
    if (!pairp(reps)) {
        None
    } else if al_truthy(&(xav_t2_rep_simd_p(head(reps)))) {
        true
    } else {
        xav_t2_any_simd_p(tail(reps))
    }
}

/// FP register name at index `fidx` for `arch` ("x64" or "a64").
// local
fn xav_t2_fp_reg_name(arch: String, fidx: i64) -> String {
    if (arch == "a64") {
        concat("d", (if (fidx < 8) { fidx } else { al_wrap((fidx + 8)) }).to_string())
    } else {
        concat("xmm", fidx.to_string())
    }
}

/// Independently recompute `(layout-rows . m-tier2)` for `arch`, convention `conv`, and parameter reps `preps`.
pub fn xav_t2_recompute_layout(arch: String, conv: Val, preps: Val) -> Val {
    let v2_p = if al_truthy(&(xav_t2_conv_has_p(conv, "raw-f64-v2"))) {
        (!al_truthy(&(xav_t2_any_simd_p(preps))))
    } else {
        None
    };
    let a64_p = (arch == "a64");
    let gcap = (if al_truthy(&(a64_p)) { 8 } else { 6 });
    let fcap = (if (!al_truthy(&(v2_p))) { 8 } else { (if al_truthy(&(a64_p)) { 16 } else { 15 }) });
    xav_t2_recompute_loop(arch, v2_p, gcap, fcap, preps, 0, 0, 0, 0, 0, None)
}

/// Tail loop for xav-t2-recompute-layout building `(POS REP CLASS LOC)` entries.
// local
fn xav_t2_recompute_loop(arch: String, v2_p: bool, gcap: i64, fcap: i64, reps: Val, pos: i64, gi: i64, fi: i64, t2: i64, ei: i64, acc: Val) -> Val {
    if (!pairp(reps)) {
        cons(reverse(acc), t2)
    } else {
        let r = head(reps);
        let simd_p = xav_t2_rep_simd_p(r);
        let fp_p = xav_t2_rep_fp_p(r);
        if (al_truthy(&(v2_p)) && al_truthy(&(fp_p)) && (fi < fcap)) {
            xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), gi, al_wrap((fi + 1)), t2, ei, cons(vec![pos, r, "fp", xav_t2_fp_reg_name(arch, fi)], acc))
        } else if (al_truthy(&(v2_p)) && al_truthy(&(fp_p)) && (fi < 32)) {
            xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), gi, al_wrap((fi + 1)), al_wrap((t2 + 1)), ei, cons(vec![pos, r, "tier2", t2], acc))
        } else if (al_truthy(&(v2_p)) && al_truthy(&(fp_p))) {
            xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), gi, al_wrap((fi + 1)), t2, ei, cons(vec![pos, r, "boxed", None], acc))
        } else if ((!al_truthy(&(v2_p))) && (al_truthy(&(fp_p)) || al_truthy(&(simd_p))) && (fi < fcap)) {
            xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), gi, al_wrap((fi + 1)), t2, ei, cons(vec![pos, r, "fp", xav_t2_fp_reg_name(arch, fi)], acc))
        } else if ((!al_truthy(&(v2_p))) && (al_truthy(&(fp_p)) || al_truthy(&(simd_p)))) {
            xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), gi, al_wrap((fi + 1)), t2, al_wrap((ei + (if al_truthy(&(simd_p)) { 2 } else { 1 }))), cons(vec![pos, r, "extra", vec![ei, (if al_truthy(&(simd_p)) { "simd" } else { "fp" })]], acc))
        } else if (gi < gcap) {
            xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), al_wrap((gi + 1)), fi, t2, ei, cons(vec![pos, r, "gpr", gi], acc))
        } else {
            xav_t2_recompute_loop(arch, v2_p, gcap, fcap, tail(reps), al_wrap((pos + 1)), al_wrap((gi + 1)), fi, t2, al_wrap((ei + 1)), cons(vec![pos, r, "extra", vec![ei, "gpr"]], acc))
        }
    }
}

/// Compare two representation S-expressions (handles atoms and `(vec ...)` lists).
// local
fn xav_t2_rep_eq_p(a: Val, b: Val) -> bool {
    if (pairp(a) && pairp(b)) {
        if al_truthy(&(xav_t2_rep_eq_p(head(a), head(b)))) {
            xav_t2_rep_eq_p(tail(a), tail(b))
        } else {
            None
        }
    } else if (pairp(a) || pairp(b)) {
        None
    } else {
        (xav_air_id(a) == xav_air_id(b))
    }
}

/// Compare two representation lists element-by-element.
// local
fn xav_t2_reps_eq_p(xs: Val, ys: Val) -> bool {
    if (xs.is_none() && ys.is_none()) {
        true
    } else if ((!pairp(xs)) || (!pairp(ys))) {
        None
    } else if al_truthy(&(xav_t2_rep_eq_p(head(xs), head(ys)))) {
        xav_t2_reps_eq_p(tail(xs), tail(ys))
    } else {
        None
    }
}

/// Compare one dumped layout row `(POS REP CLASS LOC)` against an expected recomputed row.
// local
fn xav_t2_row_eq_p(got: Val, exp: Val) -> bool {
    if pairp(got) {
        if (xav_list_len(got) == 4) {
            if (nth(0, got) == nth(0, exp)) {
                if al_truthy(&(xav_t2_rep_eq_p(nth(1, got), nth(1, exp)))) {
                    if (xav_air_id(nth(2, got)) == nth(2, exp)) {
                        {
                            let gl = nth(3, got);
                            let el = nth(3, exp);
                            if (stringp(el) && (xav_air_id(gl) == el)) {
                                true
                            } else if (al_truthy(&(fixnump(el))) && (gl == el)) {
                                true
                            } else if (el.is_none() && gl.is_none()) {
                                true
                            } else if (pairp(el) &&
                                pairp(gl) &&
                                (xav_list_len(gl) == 2) &&
                                (nth(0, gl) == nth(0, el)) &&
                                (xav_air_id(nth(1, gl)) == nth(1, el))) {
                                true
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
    } else {
        None
    }
}

/// True when dumped layout row list `gots` matches recomputed rows `exps` entry for entry.
// local
fn xav_t2_layout_eq_p(gots: Val, exps: Val) -> bool {
    if (gots.is_none() && exps.is_none()) {
        true
    } else if ((!pairp(gots)) || (!pairp(exps))) {
        None
    } else if al_truthy(&(xav_t2_row_eq_p(head(gots), head(exps)))) {
        xav_t2_layout_eq_p(tail(gots), tail(exps))
    } else {
        None
    }
}

/// 16-byte aligned Tier-2 stack reservation in bytes for `m` slots.
pub fn xav_t2_bytes(m: i64) -> i64 {
    if (m <= 0) {
        0
    } else {
        al_wrap((al_wrap(al_div(al_wrap((al_wrap((m * 8)) + 15)), 16)) * 16))
    }
}

/// Extract `(attr abi VAL)` payload from an AIR-L S-expr instruction/terminator's trailing clauses, or nil.
// local
fn xav_t2_clauses_abi(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if (pairp(head(xs)) &&
        (xav_list_len(head(xs)) >= 3) &&
        (xav_air_id(head(head(xs))) == "attr") &&
        (xav_air_id(nth(1, head(xs))) == "abi")) {
        nth(2, head(xs))
    } else {
        xav_t2_clauses_abi(tail(xs))
    }
}

/// Collect all `(func ...)` forms from AIR-L module `lmod` in order.
pub fn xav_t2_lmod_funcs(lmod: Val) -> Val {
    if (!(pairp(lmod) && (xav_air_id(head(lmod)) == "air-module"))) {
        None
    } else {
        xav_t2_lmod_funcs_loop(tail(tail(lmod)), None)
    }
}

/// Tail loop collecting `(func ...)` items from `items`.
// local
fn xav_t2_lmod_funcs_loop(items: Val, acc: Val) -> Val {
    if (!pairp(items)) {
        reverse(acc)
    } else {
        let it = head(items);
        xav_t2_lmod_funcs_loop(tail(items), if (pairp(it) && (xav_air_id(head(it)) == "func") && pairp(tail(it))) {
            cons(it, acc)
        } else {
            acc
        })
    }
}

/// Build map `air-fn-name -> (func ...)` from list of AIR-L functions `afns`.
// local
fn xav_t2_air_fn_map(afns: Val, acc: Val) -> Val {
    if (!pairp(afns)) {
        acc
    } else {
        let it = head(afns);
        xav_t2_air_fn_map(tail(afns), map_put(acc, xav_air_id(nth(1, it)), it))
    }
}

/// Find matching `(func NAME ...)` form in AIR-L module `lmod` for MIR label `fn-name` (exact or `fn_` prefixed).
pub fn xav_t2_find_air_fn(lmod: Val, fn_name: String) -> Val {
    let afns = xav_t2_lmod_funcs(lmod);
    xav_t2_find_fn_loop(afns, fn_name)
}

/// Tail loop scanning `afns` for a `(func NAME ...)` matching `fn-name`.
// local
fn xav_t2_find_fn_loop(afns: Val, fn_name: String) -> Val {
    if (!pairp(afns)) {
        None
    } else {
        let it = head(afns);
        let nm = xav_air_id(nth(1, it));
        if ((nm == fn_name) || (concat("fn_", nm) == fn_name)) {
            it
        } else {
            xav_t2_find_fn_loop(tail(afns), fn_name)
        }
    }
}

/// Bind one MIR entry `fe` to its AIR-L function from `lmod` (using `(air-fn NAME)`, exact name, or positional `pos-afn`).
/// Returns `(values ok msg afn)`.
// local
fn xav_t2_bind_one_air_fn(fe: Vec<Val>, fn_name: String, afn_map: Val, pos_afn: Val, has_lmod: bool) -> Val {
    if (!al_truthy(&(has_lmod))) {
        (true, "OK", None)
    } else {
        let ev = (if (xav_list_len(fe) == 7) { nth(6, fe) } else { None });
        let tag = (if ev.is_none() { None } else { xav_t2_find_air_fn_tag(ev) });
        let by_tag = (if (stringp(tag) && afn_map.contains_key(tag)) { afn_map.get(tag) } else { None });
        let by_nm = (if afn_map.contains_key(fn_name) { afn_map.get(fn_name) } else { (if ((fn_name.len() > 3) &&
            al_truthy(&(string_eq_at(fn_name, 0, "fn_"))) &&
            afn_map.contains_key((&fn_name[3..fn_name.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) { afn_map.get((&fn_name[3..fn_name.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) } else { None }) });
        if (stringp(tag) && by_tag.is_none()) {
            (None, concat(fn_name, ": (air-fn ", tag, ") names unknown AIR-L function"), None)
        } else if ((!by_tag.is_none()) &&
            (!pos_afn.is_none()) &&
            (!(xav_air_id(nth(1, by_tag)) == xav_air_id(nth(1, pos_afn))))) {
            (None, concat(fn_name, ": (air-fn ", tag, ") disagrees with positional AIR-L binding ", xav_air_id(nth(1, pos_afn))), None)
        } else if (!by_tag.is_none()) {
            (true, "OK", by_tag)
        } else if (!by_nm.is_none()) {
            (true, "OK", by_nm)
        } else if (!pos_afn.is_none()) {
            (true, "OK", pos_afn)
        } else {
            (None, concat(fn_name, ": no AIR-L function binding for MIR entry"), None)
        }
    }
}

/// Extract `(params-reps rets-reps fn-attrs blocks)` from a parsed AIR-L `(func NAME PARAMS -> RETS [ATTRS] BLOCKS...)`.
pub fn xav_t2_air_fn_parts(afn: Val) -> Val {
    if (!(pairp(afn) && (xav_list_len(afn) >= 5))) {
        None
    } else {
        let params = nth(2, afn);
        let preps = xav_t2_param_reps(params, None);
        let rreps = nth(4, afn);
        let rest = tail(tail(tail(tail(tail(afn)))));
        let has_a = (pairp(rest) && (pairp(head(rest)) && (xav_air_id(head(head(rest))) == "attrs")));
        let attrs = (if al_truthy(&(has_a)) { tail(head(rest)) } else { None });
        let blks = (if al_truthy(&(has_a)) { tail(rest) } else { rest });
        vec![preps, rreps, attrs, blks]
    }
}

/// Extract parameter rep types from AIR-L parameter list `((name type) ...)`.
// local
fn xav_t2_param_reps(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xav_t2_param_reps(tail(ps), cons((if (pairp(p) && pairp(tail(p))) { nth(1, p) } else { "val" }), acc))
    }
}

/// Derive convention list (`(raw-f64-v2 raw-mv)` / `(raw-f64-v2)` / `(raw-mv)` / `'legacy`) from AIR-L function attrs.
// local
fn xav_t2_air_conv(attrs: Val) -> Val {
    let c0 = (if al_truthy(&(xav_t2_conv_has_p(attrs, "raw-mv"))) { vec!["raw-mv"] } else { None });
    let c1 = (if al_truthy(&(xav_t2_conv_has_p(attrs, "raw-f64-v2"))) { cons("raw-f64-v2", c0) } else { c0 });
    if c1.is_none() {
        "legacy"
    } else {
        c1
    }
}

/// True when two convention descriptors represent the exact same subset of `{raw-f64-v2, raw-mv}`.
// local
fn xav_t2_conv_eq_p(a: Val, b: Val) -> bool {
    (
        al_eq(xav_t2_conv_has_p(a, "raw-f64-v2"), xav_t2_conv_has_p(b, "raw-f64-v2")) &&
        al_eq(xav_t2_conv_has_p(a, "raw-mv"), xav_t2_conv_has_p(b, "raw-mv"))
    )
}

/// Extract destination binding rep types from an AIR-L `=` LHS: either `(v ty)` or `((v1 t1) (v2 t2) ...)`.
// local
fn xav_t2_lhs_reps(lhs: Val) -> Val {
    if (!pairp(lhs)) {
        None
    } else if pairp(head(lhs)) {
        xav_t2_param_reps(lhs, None)
    } else if pairp(tail(lhs)) {
        vec![nth(1, lhs)]
    } else {
        None
    }
}

/// Extract callee symbol name from an AIR-L call RHS `(call (sym NAME) ...)`, or nil.
// local
fn xav_t2_call_callee(rhs: Val) -> Val {
    if (pairp(rhs) &&
        pairp(tail(rhs)) &&
        pairp(nth(1, rhs)) &&
        (xav_air_id(head(nth(1, rhs))) == "sym") &&
        pairp(tail(nth(1, rhs)))) {
        xav_air_id(nth(1, nth(1, rhs)))
    } else {
        None
    }
}

/// Verify AIR-L call-vs-callee `(abi ...)` agreement across every function in `lmod` (Sections 6.1 & 6.2).
pub fn xav_t2_check_air_abi_mod(lmod: Val) -> (bool, String) {
    let afns = xav_t2_lmod_funcs(lmod);
    if afns.is_none() {
        (true, "OK")
    } else {
        let fmap = xav_t2_air_fn_map(afns, HashMap::new());
        xav_t2_check_air_abi_fns(afns, fmap)
    }
}

/// Check all AIR-L functions in `afns` against callee map `fmap`.
// local
fn xav_t2_check_air_abi_fns(afns: Val, fmap: Val) -> (bool, String) {
    if (!pairp(afns)) {
        (true, "OK")
    } else {
        let afn = head(afns);
        let fnm = xav_air_id(nth(1, afn));
        let parts = xav_t2_air_fn_parts(afn);
        if parts.is_none() {
            xav_t2_check_air_abi_fns(tail(afns), fmap)
        } else {
            let (ok, msg) = xav_t2_check_air_abi_blks(fnm, nth(3, parts), fmap);
            if (!al_truthy(&(ok))) {
                (None, msg)
            } else {
                xav_t2_check_air_abi_fns(tail(afns), fmap)
            }
        }
    }
}

/// Check all blocks of `fnm` for AIR-L call-vs-callee `(abi ...)` agreement.
// local
fn xav_t2_check_air_abi_blks(fnm: String, blks: Val, fmap: Val) -> (bool, String) {
    if (!pairp(blks)) {
        (true, "OK")
    } else {
        let blk = head(blks);
        if (!(pairp(blk) && (xav_air_id(head(blk)) == "block"))) {
            xav_t2_check_air_abi_blks(fnm, tail(blks), fmap)
        } else {
            let b0 = tail(tail(tail(blk)));
            let body = if (pairp(b0) && pairp(head(b0)) && (xav_air_id(head(head(b0))) == "attrs")) {
                tail(b0)
            } else {
                b0
            };
            let (ok, msg) = xav_t2_check_air_abi_body(fnm, body, fmap);
            if (!al_truthy(&(ok))) {
                (None, msg)
            } else {
                xav_t2_check_air_abi_blks(fnm, tail(blks), fmap)
            }
        }
    }
}

/// Check every call/tailcall form in one AIR-L block body against `fmap` (fast symbol identity check before string alloc).
// local
fn xav_t2_check_air_abi_body(fnm: String, forms: Val, fmap: Val) -> (bool, String) {
    if (!pairp(forms)) {
        (true, "OK")
    } else {
        let f = head(forms);
        let fh = (if pairp(f) { head(f) } else { None });
        let is_eq = (
            pairp(f) &&
            (
                (al_eq(fh, sym("=")) || (stringp(fh) && (fh == "="))) &&
                (pairp(tail(f)) && pairp(tail(tail(f))))
            )
        );
        let rhs = (if al_truthy(&(is_eq)) { nth(2, f) } else { f });
        let rh = (if pairp(rhs) { head(rhs) } else { None });
        let is_dir = if al_eq(rh, sym("call")) {
            true
        } else {
            if al_eq(rh, sym("call.u")) {
                true
            } else {
                if al_eq(rh, sym("tailcall")) {
                    true
                } else {
                    if al_eq(rh, sym("tailcall.u")) {
                        true
                    } else {
                        al_or(
                            if stringp(rh) {
                                {
                                    let op = string_downcase(rh);
                                    ((op == "call") || ((op == "call.u") || ((op == "tailcall") || (op == "tailcall.u"))))
                                }
                            } else {
                                None
                            },
                            || if symbolp(rh) {
                                if (!rh.is_none()) {
                                    {
                                        let s = rh.to_string();
                                        if (s.len() > 0) {
                                            if (al_at(s, 0) <= 90) {
                                                {
                                                    let op = string_downcase(s);
                                                    ((op == "call") || ((op == "call.u") || ((op == "tailcall") || (op == "tailcall.u"))))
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
                        )
                    }
                }
            }
        };
        let cname = (if al_truthy(&(is_dir)) { xav_t2_call_callee(rhs) } else { None });
        if (cname.is_none() || (!fmap.contains_key(cname))) {
            xav_t2_check_air_abi_body(fnm, tail(forms), fmap)
        } else {
            let lhs = (if al_truthy(&(is_eq)) { nth(1, f) } else { None });
            let cls = (if al_truthy(&(is_eq)) { tail(tail(tail(f))) } else { (if pairp(f) { tail(f) } else { None }) });
            let callee = fmap.get(cname);
            let cp = xav_t2_air_fn_parts(callee);
            let fconv = xav_t2_air_conv(nth(2, cp));
            let need_p = (!(fconv == "legacy"));
            let abi = xav_t2_clauses_abi(cls);
            if (al_truthy(&(need_p)) && abi.is_none()) {
                (None, concat(fnm, ": call to ", cname, " missing required (abi ...) clause"))
            } else if ((!al_truthy(&(need_p))) && (!abi.is_none())) {
                (None, concat(fnm, ": unexpected (abi ...) clause on call to legacy callee ", cname))
            } else if abi.is_none() {
                xav_t2_check_air_abi_body(fnm, tail(forms), fmap)
            } else if (!(pairp(abi) &&
                (xav_list_len(abi) == 3) &&
                pairp(nth(1, abi)) &&
                (xav_air_id(head(nth(1, abi))) == "params") &&
                pairp(nth(2, abi)) &&
                (xav_air_id(head(nth(2, abi))) == "rets"))) {
                (None, concat(fnm, ": malformed (abi ...) clause on call to ", cname))
            } else if (!(al_truthy(&(xav_t2_conv_eq_p(nth(0, abi), fconv))))) {
                (None, concat(fnm, ": (abi ...) CONVS disagrees with callee ", cname, " header"))
            } else if (!(al_truthy(&(xav_t2_reps_eq_p(tail(nth(1, abi)), nth(0, cp)))))) {
                (None, concat(fnm, ": (abi ...) param reps disagree with callee ", cname, " header"))
            } else if (!(al_truthy(&(xav_t2_reps_eq_p(tail(nth(2, abi)), nth(1, cp)))))) {
                (None, concat(fnm, ": (abi ...) ret reps disagree with callee ", cname, " header"))
            } else if (al_truthy(&(is_eq)) &&
                al_truthy(&(xav_t2_conv_has_p(fconv, "raw-mv"))) &&
                (!(al_truthy(&(xav_t2_reps_eq_p(xav_t2_lhs_reps(lhs), nth(1, cp))))))) {
                (None, concat(fnm, ": raw-mv call destination reps disagree with callee ", cname, " return reps"))
            } else {
                xav_t2_check_air_abi_body(fnm, tail(forms), fmap)
            }
        }
    }
}

/// Extract AIR-L operand identifier string (`var` symbol name or `"_imm"` for immediate forms).
// local
fn xav_t2_sexp_op_vid(op: Val) -> String {
    if pairp(op) {
        "_imm"
    } else {
        xav_air_id(op)
    }
}

/// Map Tier-2 slot index `J -> AIR-VID` for a call's argument list `cargs` under recomputed layout `rows`.
// local
fn xav_t2_call_slot_vids(cargs: Val, rows: Val, acc: Val) -> Val {
    if ((!pairp(cargs)) || (!pairp(rows))) {
        acc
    } else if (nth(2, head(rows)) == "tier2") {
        xav_t2_call_slot_vids(tail(cargs), tail(rows), map_put(acc, nth(3, head(rows)), xav_t2_sexp_op_vid(head(cargs))))
    } else {
        xav_t2_call_slot_vids(tail(cargs), tail(rows), acc)
    }
}

/// Scan AIR-L blocks for Tier-2 calls and forbidden Tier-2 tailcalls: `(call-specs max-m bad-tc-p)`, where each
/// call-spec is `(callee-name m-call slot-vid-map)`.
pub fn xav_t2_scan_air_calls(arch: String, blks: Val, acc: Val, maxm: i64, bad_tc: bool) -> Val {
    if (!pairp(blks)) {
        vec![reverse(acc), maxm, bad_tc]
    } else {
        let blk = head(blks);
        if (!(pairp(blk) && (xav_air_id(head(blk)) == "block"))) {
            xav_t2_scan_air_calls(arch, tail(blks), acc, maxm, bad_tc)
        } else {
            let b0 = tail(tail(tail(blk)));
            let body = if (pairp(b0) && pairp(head(b0)) && (xav_air_id(head(head(b0))) == "attrs")) {
                tail(b0)
            } else {
                b0
            };
            let r = xav_t2_scan_air_body(arch, body, acc, maxm, bad_tc);
            xav_t2_scan_air_calls(arch, tail(blks), nth(0, r), nth(1, r), nth(2, r))
        }
    }
}

/// Scan one AIR-L block's instructions and terminator for `(attr abi ...)` Tier-2 calls/tailcalls.
// local
fn xav_t2_scan_air_body(arch: String, forms: Val, acc: Val, maxm: i64, bad_tc: bool) -> Val {
    if (!pairp(forms)) {
        vec![acc, maxm, bad_tc]
    } else {
        let f = head(forms);
        let is_eq = (pairp(f) && ((xav_air_id(head(f)) == "=") && (xav_list_len(f) >= 3)));
        let rhs = (if al_truthy(&(is_eq)) { nth(2, f) } else { f });
        let cls = (if al_truthy(&(is_eq)) { tail(tail(tail(f))) } else { (if pairp(f) { tail(f) } else { None }) });
        let op = (if pairp(rhs) { xav_air_id(head(rhs)) } else { "" });
        let abi = xav_t2_clauses_abi(cls);
        if abi.is_none() {
            xav_t2_scan_air_body(arch, tail(forms), acc, maxm, bad_tc)
        } else {
            let convs = (if pairp(abi) { nth(0, abi) } else { None });
            let preps = if (pairp(abi) &&
                    pairp(tail(abi)) &&
                    pairp(nth(1, abi)) &&
                    (xav_air_id(head(nth(1, abi))) == "params")) {
                tail(nth(1, abi))
            } else {
                None
            };
            let rc = xav_t2_recompute_layout(arch, convs, preps);
            let rows = head(rc);
            let m = tail(rc);
            if (((op == "call") || (op == "call.u")) && (m > 0)) {
                let cname = xav_t2_call_callee(rhs);
                let cargs = (if (pairp(rhs) && pairp(tail(rhs))) { tail(tail(rhs)) } else { None });
                let svmap = xav_t2_call_slot_vids(cargs, rows, HashMap::new());
                xav_t2_scan_air_body(arch, tail(forms), cons(vec![(if cname.is_none() { "" } else { cname }), m, svmap], acc), (if (m > maxm) { m } else { maxm }), bad_tc)
            } else if (((op == "tailcall") || (op == "tailcall.u")) && (m > 0)) {
                xav_t2_scan_air_body(arch, tail(forms), acc, maxm, true)
            } else {
                xav_t2_scan_air_body(arch, tail(forms), acc, maxm, bad_tc)
            }
        }
    }
}

/// True when AIR-L instruction stream contains any use of parameter name `pnm`.
// local
fn xav_t2_sexp_has_id_p(x: Val, pnm: String) -> bool {
    if pairp(x) {
        al_or(xav_t2_sexp_has_id_p(head(x), pnm), || xav_t2_sexp_has_id_p(tail(x), pnm))
    } else {
        (xav_air_id(x) == pnm)
    }
}

/// Build map `slot-j -> param-name` for all Tier-2 incoming params, and count live ones in `blks`.
// local
fn xav_t2_in_param_info(params: Val, rows: Val, blks: Val, slot_m: Val, pset: Val, live: i64) -> Val {
    if ((!pairp(params)) || (!pairp(rows))) {
        vec![slot_m, pset, live]
    } else {
        let pnm = (if pairp(head(params)) { xav_air_id(head(head(params))) } else { "" });
        let row = head(rows);
        let pset1 = (if (pnm.len() > 0) { map_put(pset, pnm, true) } else { pset });
        if (nth(2, row) == "tier2") {
            xav_t2_in_param_info(tail(params), tail(rows), blks, map_put(slot_m, nth(3, row), pnm), pset1, (if al_truthy(&(xav_t2_blks_use_p(blks, pnm))) { al_wrap((live + 1)) } else { live }))
        } else {
            xav_t2_in_param_info(tail(params), tail(rows), blks, slot_m, pset1, live)
        }
    }
}

/// True when any block body in `blks` references `pnm`.
// local
fn xav_t2_blks_use_p(blks: Val, pnm: String) -> bool {
    if (!pairp(blks)) {
        None
    } else {
        let blk = head(blks);
        let b0 = (if (pairp(blk) && (xav_list_len(blk) >= 4)) { tail(tail(tail(blk))) } else { None });
        let body = if (pairp(b0) && pairp(head(b0)) && (xav_air_id(head(head(b0))) == "attrs")) {
            tail(b0)
        } else {
            b0
        };
        if al_truthy(&(xav_t2_sexp_has_id_p(body, pnm))) {
            true
        } else {
            xav_t2_blks_use_p(tail(blks), pnm)
        }
    }
}

/// Index of first call instruction (`bl`/`blr` on a64, op `9`/`59` on x64) in `imap`, or `n`.
// local
fn xav_t2_first_call_idx(arch: String, imap: Val, i: i64, n: i64) -> i64 {
    if (i >= n) {
        n
    } else {
        let ins = al_vec_ref(imap, i);
        if al_truthy(&(if (arch == "a64") {
            (pairp(ins) && (al_eq(head(ins), sym("bl")) || al_eq(head(ins), sym("blr"))))
        } else {
            (pairp(ins) && ((head(ins) == 9) || (head(ins) == 59)))
        })) {
            i
        } else {
            xav_t2_first_call_idx(arch, imap, al_wrap((i + 1)), n)
        }
    }
}

/// Destination register written by Tier-2 incoming load instruction `ins` for slot `j`, or -1 if `ins` is not a valid
/// load from `[fp + 16 + 8*j]`.
// local
fn xav_t2_in_load_dst(arch: String, ins: Val, j: i64) -> i64 {
    let want = al_wrap((16 + al_wrap((8 * j))));
    if (arch == "a64") {
        if (pairp(ins) &&
            (al_eq(head(ins), sym("ldr-d")) || al_eq(head(ins), sym("ldr-x"))) &&
            (xav_list_len(ins) >= 4) &&
            (nth(2, ins) == 29) &&
            (nth(3, ins) == want) &&
            al_truthy(&(fixnump(nth(1, ins))))) {
            nth(1, ins)
        } else if (pairp(ins) &&
            (al_eq(head(ins), sym("ldp-d-off")) || al_eq(head(ins), sym("ldp-off"))) &&
            (xav_list_len(ins) >= 5) &&
            (nth(3, ins) == 29) &&
            al_truthy(&(fixnump(nth(4, ins))))) {
            if ((nth(4, ins) == al_wrap((j + 2))) && al_truthy(&(fixnump(nth(1, ins))))) {
                nth(1, ins)
            } else if ((al_wrap((nth(4, ins) + 1)) == al_wrap((j + 2))) && al_truthy(&(fixnump(nth(2, ins))))) {
                nth(2, ins)
            } else {
                -1
            }
        } else {
            -1
        }
    } else if (pairp(ins) &&
        ((head(ins) == 2) || (head(ins) == 95)) &&
        (xav_list_len(ins) >= 4) &&
        (nth(2, ins) == 5) &&
        (nth(3, ins) == want) &&
        al_truthy(&(fixnump(nth(1, ins))))) {
        nth(1, ins)
    } else {
        -1
    }
}

/// Return true when `xs` has at least `n` cons cells (O(n) without walking the entire tail).
// local
fn xav_t2_at_least_p(xs: Val, n: i64) -> bool {
    if (n <= 0) {
        true
    } else if (!pairp(xs)) {
        None
    } else {
        xav_t2_at_least_p(tail(xs), al_wrap((n - 1)))
    }
}

/// Validate `(entry-copy START END (J AIR-VID MACH-IDX LOC) ...)` against `imap` and bound `slot-m`.
/// Returns `(values ok msg cdef-map)` where `cdef-map` maps `MACH-IDX -> (list (cons dst-reg air-vid) ...)`.
// local
fn xav_t2_check_entry(arch: String, fn_name: String, ec: Val, m_in: i64, live_in: i64, slot_m: Val, imap: Val) -> Val {
    if (!(pairp(ec) &&
        (xav_list_len(ec) >= 3) &&
        (xav_air_id(head(ec)) == "entry-copy") &&
        al_truthy(&(fixnump(nth(1, ec)))) &&
        al_truthy(&(fixnump(nth(2, ec)))))) {
        (None, concat(fn_name, ": malformed tier2-v1 entry-copy clause"), HashMap::new())
    } else {
        let s0 = nth(1, ec);
        let e0 = nth(2, ec);
        let rows = tail(tail(tail(ec)));
        if ((m_in == 0) && (!rows.is_none())) {
            (None, concat(fn_name, ": non-empty entry-copy for M-IN=0"), HashMap::new())
        } else if ((live_in > 0) && (xav_list_len(rows) < live_in)) {
            (None, concat(fn_name, ": missing Tier-2 entry-copy row for live incoming parameter"), HashMap::new())
        } else if ((m_in == 0) && rows.is_none()) {
            (true, "OK", HashMap::new())
        } else {
            let n = imap.len();
            let first_call = (if rows.is_none() { n } else { xav_t2_first_call_idx(arch, imap, 0, n) });
            if ((!rows.is_none()) && ((s0 < 0) || (e0 > n) || (s0 > e0) || (e0 > first_call))) {
                (None, concat(fn_name, ": Tier-2 entry-copy range lies after first call or out of bounds"), HashMap::new())
            } else {
                let (ok, msg, seen, cdefs) = xav_t2_check_entry_rows(arch, fn_name, rows, s0, e0, m_in, slot_m, imap, HashMap::new(), HashMap::new());
                if (!al_truthy(&(ok))) {
                    (None, msg, cdefs)
                } else {
                    let (ok2, msg2) = xav_t2_check_no_stray_in_loads(arch, fn_name, imap, 0, n, s0, e0, m_in);
                    (ok2, msg2, cdefs)
                }
            }
        }
    }
}

/// Check every `(J AIR-VID MACH-IDX LOC)` row in `entry-copy`: in-range `J`, unique `J`, `AIR-VID` & `LOC` match.
// local
fn xav_t2_check_entry_rows(arch: String, fn_name: String, rows: Val, s0: i64, e0: i64, m_in: i64, slot_m: Val, imap: Val, seen: Val, cdefs: Val) -> Val {
    if (!pairp(rows)) {
        (true, "OK", seen, cdefs)
    } else {
        let r = head(rows);
        if (!(pairp(r) &&
            (xav_list_len(r) == 4) &&
            al_truthy(&(fixnump(nth(0, r)))) &&
            al_truthy(&(fixnump(nth(2, r)))) &&
            al_truthy(&(fixnump(nth(3, r)))))) {
            (None, concat(fn_name, ": malformed entry-copy row (expected (J AIR-VID MACH-IDX LOC))"), seen, cdefs)
        } else {
            let j = nth(0, r);
            let vid = xav_air_id(nth(1, r));
            let idx = nth(2, r);
            let loc = nth(3, r);
            let dst = if ((idx >= 0) && (idx < imap.len())) {
                xav_t2_in_load_dst(arch, al_vec_ref(imap, idx), j)
            } else {
                -1
            };
            let exp_vid = (if slot_m.contains_key(j) { slot_m.get(j) } else { None });
            if ((j < 0) || (j >= m_in)) {
                (None, concat(fn_name, ": entry-copy slot out of range: ", j.to_string()), seen, cdefs)
            } else if seen.contains_key(j) {
                (None, concat(fn_name, ": duplicate entry-copy row for slot ", j.to_string()), seen, cdefs)
            } else if (stringp(exp_vid) && (!(vid == exp_vid))) {
                (None, concat(fn_name, ": entry-copy AIR-VID '", vid, "' disagrees with layout param '", exp_vid, "'"), seen, cdefs)
            } else if ((idx < s0) || (idx >= e0)) {
                (None, concat(fn_name, ": entry-copy load outside [START, END)"), seen, cdefs)
            } else if (dst < 0) {
                (None, concat(fn_name, ": entry-copy instruction does not load [fp + 16 + 8*J] for slot ", j.to_string()), seen, cdefs)
            } else if (!(dst == loc)) {
                (None, concat(fn_name, ": entry-copy LOC (", loc.to_string(), ") disagrees with load destination (", dst.to_string(), ")"), seen, cdefs)
            } else {
                let __th_1 = (if cdefs.contains_key(idx) { cdefs.get(idx) } else { None });
                let __th_2 = cons(cons(dst, vid), __th_1);
                let __th_3 = map_put(cdefs, idx, __th_2);
                xav_t2_check_entry_rows(arch, fn_name, tail(rows), s0, e0, m_in, slot_m, imap, map_put(seen, j, true), __th_3)
            }
        }
    }
}

/// Reject any load from `[fp + 16, fp + 16 + 8*m-in)` outside `[s0, e0)`.
// local
fn xav_t2_check_no_stray_in_loads(arch: String, fn_name: String, imap: Val, i: i64, n: i64, s0: i64, e0: i64, m_in: i64) -> Val {
    if ((m_in <= 0) || (i >= n)) {
        (true, "OK")
    } else if ((i >= s0) && (i < e0)) {
        xav_t2_check_no_stray_in_loads(arch, fn_name, imap, al_wrap((i + 1)), n, s0, e0, m_in)
    } else {
        let ins = al_vec_ref(imap, i);
        let hi = al_wrap((16 + al_wrap((8 * m_in))));
        let hit = (if (!pairp(ins)) { None } else { (if (arch == "a64") { {
            let op = head(ins);
            let w = xav_a64_load_width(op);
            let di = xav_a64_dyn_index(ins);
            if ((w > 0) && (di < 0)) {
                let b = if (al_eq(op, sym("ldp-off")) ||
                        al_eq(op, sym("ldp-post")) ||
                        al_eq(op, sym("ldp-d-off")) ||
                        al_eq(op, sym("ldp-q-off"))) {
                    xav_i3(ins)
                } else {
                    xav_i2(ins)
                };
                let lo = xav_a64_load_off(ins);
                ((b == 29) && ((lo < hi) && (al_wrap((lo + w)) > 16)))
            } else {
                None
            }
        } } else { {
            let (mk, base, disp, w) = xav_amir_mem_info(ins);
            (((mk == 1) || (mk == 2)) && ((base == 5) && ((disp < hi) && (al_wrap((disp + w)) > 16))))
        } }) });
        if al_truthy(&(hit)) {
            (None, concat(fn_name, "@", i.to_string(), ": Tier-2 incoming slot read outside entry-copy window"))
        } else {
            xav_t2_check_no_stray_in_loads(arch, fn_name, imap, al_wrap((i + 1)), n, s0, e0, m_in)
        }
    }
}

/// Source register + class (`"fp"` or `"gpr"`) stored to outgoing Tier-2 slot `j` by `ins`, or nil if `ins` does not
/// store `[sp + 8*j]`.
// local
fn xav_t2_out_store_src(arch: String, ins: Val, j: i64) -> Val {
    let want = al_wrap((8 * j));
    if (arch == "a64") {
        if (pairp(ins) &&
            al_eq(head(ins), sym("str-d")) &&
            (xav_list_len(ins) >= 4) &&
            (nth(2, ins) == 31) &&
            (nth(3, ins) == want) &&
            al_truthy(&(fixnump(nth(1, ins))))) {
            cons("fp", nth(1, ins))
        } else if (pairp(ins) &&
            al_eq(head(ins), sym("str-x")) &&
            (xav_list_len(ins) >= 4) &&
            (nth(2, ins) == 31) &&
            (nth(3, ins) == want) &&
            al_truthy(&(fixnump(nth(1, ins))))) {
            cons("gpr", nth(1, ins))
        } else if (pairp(ins) &&
            (al_eq(head(ins), sym("stp-d-off")) || al_eq(head(ins), sym("stp-off"))) &&
            (xav_list_len(ins) >= 5) &&
            (nth(3, ins) == 31) &&
            al_truthy(&(fixnump(nth(4, ins))))) {
            let cls = (if al_eq(head(ins), sym("stp-d-off")) { "fp" } else { "gpr" });
            if ((nth(4, ins) == j) && al_truthy(&(fixnump(nth(1, ins))))) {
                cons(cls, nth(1, ins))
            } else if ((al_wrap((nth(4, ins) + 1)) == j) && al_truthy(&(fixnump(nth(2, ins))))) {
                cons(cls, nth(2, ins))
            } else {
                None
            }
        } else {
            None
        }
    } else if (pairp(ins) &&
        (head(ins) == 96) &&
        (xav_list_len(ins) >= 4) &&
        (nth(1, ins) == 4) &&
        (nth(2, ins) == want) &&
        al_truthy(&(fixnump(nth(3, ins))))) {
        cons("fp", nth(3, ins))
    } else if (pairp(ins) &&
        (head(ins) == 3) &&
        (xav_list_len(ins) >= 4) &&
        (nth(1, ins) == 4) &&
        (nth(2, ins) == want) &&
        al_truthy(&(fixnump(nth(3, ins))))) {
        cons("gpr", nth(3, ins))
    } else {
        None
    }
}

/// True when machine instruction `ins` changes `sp` or transfers control between a Tier-2 store and its call.
// local
fn xav_t2_bar_inst_p(arch: String, ins: Val) -> bool {
    if (!pairp(ins)) {
        None
    } else if (arch == "a64") {
        let op = head(ins);
        (
            al_eq(op, sym("lbl")) ||
            (
                al_eq(op, sym("b")) ||
                (
                    al_eq(op, sym("bcond")) ||
                    (
                        al_eq(op, sym("cbz")) ||
                        (
                            al_eq(op, sym("cbnz")) ||
                            (
                                al_eq(op, sym("tbz")) ||
                                (
                                    al_eq(op, sym("tbnz")) ||
                                    (
                                        al_eq(op, sym("bl")) ||
                                        (
                                            al_eq(op, sym("blr")) ||
                                            (
                                                al_eq(op, sym("br")) ||
                                                (
                                                    al_eq(op, sym("ret")) ||
                                                    (
                                                        al_eq(op, sym("brk")) ||
                                                        (
                                                            al_eq(op, sym("stp-pre")) ||
                                                            (
                                                                al_eq(op, sym("ldp-post")) ||
                                                                (
                                                                    (
                                                                        al_eq(op, sym("sub-i")) ||
                                                                        (
                                                                            al_eq(op, sym("add-i")) ||
                                                                            (
                                                                                al_eq(op, sym("sub-i12")) ||
                                                                                (
                                                                                    al_eq(op, sym("add-i12")) ||
                                                                                    (
                                                                                        al_eq(op, sym("sub-r")) ||
                                                                                        (
                                                                                            al_eq(op, sym("add-r")) ||
                                                                                            (al_eq(op, sym("sub-ext")) || (al_eq(op, sym("add-ext")) || al_eq(op, sym("mov-rr"))))
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    ) &&
                                                                    (pairp(tail(ins)) && (nth(1, ins) == 31))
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
    } else {
        let op = head(ins);
        if (op == 0) {
            true
        } else {
            if (op == 5) {
                true
            } else {
                if (op == 6) {
                    true
                } else {
                    if (op == 7) {
                        true
                    } else {
                        if (op == 8) {
                            true
                        } else {
                            if (op == 9) {
                                true
                            } else {
                                if (op == 18) {
                                    true
                                } else {
                                    if (op == 19) {
                                        true
                                    } else {
                                        if (op == 20) {
                                            true
                                        } else {
                                            if (op == 21) {
                                                true
                                            } else {
                                                if (op == 59) {
                                                    true
                                                } else {
                                                    if (op == 60) {
                                                        true
                                                    } else {
                                                        {
                                                            let (_rm, wm, _xr, _xw) = xav_amir_rw_masks(ins);
                                                            (!((wm & 16) == 0))
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Check that no control-flow or `sp`-modifying instruction appears in `[lo, hi)` of `imap`.
// local
fn xav_t2_no_bar_p(arch: String, imap: Val, lo: i64, hi: i64) -> bool {
    if (lo >= hi) {
        true
    } else if al_truthy(&(xav_t2_bar_inst_p(arch, al_vec_ref(imap, lo)))) {
        None
    } else {
        xav_t2_no_bar_p(arch, imap, al_wrap((lo + 1)), hi)
    }
}

/// Map x86-64 SysV ABI argument index `0..5` to physical register number (`rdi=7, rsi=6, rdx=2, rcx=1, r8=8, r9=9`).
// local
fn xav_t2_x64_gpr_arg(i: i64) -> i64 {
    if (i == 0) {
        7
    } else if (i == 1) {
        6
    } else if (i == 2) {
        2
    } else if (i == 3) {
        1
    } else if (i == 4) {
        8
    } else {
        9
    }
}

/// Parse FP register number from `"xmmN"` or `"dN"`.
// local
fn xav_t2_fp_reg_num(nm: String) -> i64 {
    let n = nm.len();
    if ((n > 3) && al_truthy(&(string_eq_at(nm, 0, "xmm")))) {
        ((&nm[3..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64)
    } else if ((n > 1) && al_truthy(&(string_eq_at(nm, 0, "d")))) {
        ((&nm[1..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64)
    } else {
        -1
    }
}

/// Seed initial value-token map (`"g:R"` / `"f:R"` / `"m:DISP" -> token`) from entry register parameters and closure-self.
// local
fn xav_t2_seed_entry_tokens(arch: String, params: Val, rows: Val, acc: Val) -> Val {
    if ((!pairp(params)) || (!pairp(rows))) {
        let ck = (if (arch == "a64") { "g:9" } else { "g:10" });
        if acc.contains_key(ck) {
            acc
        } else {
            map_put(acc, ck, "clo:self")
        }
    } else {
        let pnm = (if pairp(head(params)) { xav_air_id(head(head(params))) } else { "" });
        let row = head(rows);
        let cls = nth(2, row);
        let loc = nth(3, row);
        let tok = concat("param:", pnm);
        if ((cls == "gpr") && al_truthy(&(fixnump(loc)))) {
            let r = (if (arch == "a64") { loc } else { xav_t2_x64_gpr_arg(loc) });
            xav_t2_seed_entry_tokens(arch, tail(params), tail(rows), map_put(acc, concat("g:", r.to_string()), tok))
        } else if ((cls == "fp") && stringp(loc)) {
            let r = xav_t2_fp_reg_num(loc);
            xav_t2_seed_entry_tokens(arch, tail(params), tail(rows), (if (r >= 0) { map_put(acc, concat("f:", r.to_string()), tok) } else { acc }))
        } else if ((cls == "extra") && pairp(loc) && al_truthy(&(fixnump(head(loc))))) {
            let off = al_wrap((512 + al_wrap((8 * head(loc)))));
            xav_t2_seed_entry_tokens(arch, tail(params), tail(rows), map_put(acc, concat("tc:", off.to_string()), tok))
        } else {
            xav_t2_seed_entry_tokens(arch, tail(params), tail(rows), acc)
        }
    }
}

/// Apply `cdefs` bindings at `idx` (list of `(dst-reg . vid)`) onto token map `tmap` for `ins`.
// local
fn xav_t2_apply_cdefs(arch: String, ins: Val, binds: Val, tmap: Val) -> Val {
    if (!pairp(binds)) {
        tmap
    } else {
        let b = head(binds);
        let r = head(b);
        let vid = tail(b);
        let fp_p = if (arch == "a64") {
            (pairp(ins) && (al_eq(head(ins), sym("ldr-d")) || al_eq(head(ins), sym("ldp-d-off"))))
        } else {
            (pairp(ins) && (head(ins) == 95))
        };
        let k = concat((if al_truthy(&(fp_p)) { "f:" } else { "g:" }), r.to_string());
        xav_t2_apply_cdefs(arch, ins, tail(binds), map_put(tmap, k, concat("param:", vid)))
    }
}

/// True when token key `k` names an ABI callee-saved register on `arch` (x64: rbx/rbp/r12..r15; a64: x19..x29/d8..d15).
// local
fn xav_t2_callee_saved_key_p(arch: String, k: String) -> bool {
    if (arch == "a64") {
        if ((k.len() > 2) && al_truthy(&(string_eq_at(k, 0, "g:")))) {
            let r = ((&k[2..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64);
            ((r >= 19) && (r <= 29))
        } else if ((k.len() > 2) && al_truthy(&(string_eq_at(k, 0, "f:")))) {
            let r = ((&k[2..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64);
            ((r >= 8) && (r <= 15))
        } else {
            None
        }
    } else if ((k.len() > 2) && al_truthy(&(string_eq_at(k, 0, "g:")))) {
        let r = ((&k[2..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64);
        ((r == 3) || ((r == 5) || ((r >= 12) && (r <= 15))))
    } else {
        None
    }
}

/// Clear volatile register keys and all `"tc:*"` keys across a call, keeping frame spill slots (`"m:*"`),
/// call counters (`"cc:*"`/`"rcc:*"`), `"sp"`, `"f64clean"`, and ABI callee-saved registers.
// local
fn xav_t2_keep_call_tokens(arch: String, ks: Val, tmap: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        acc
    } else {
        let k = head(ks);
        xav_t2_keep_call_tokens(arch, tail(ks), tmap, if (stringp(k) &&
                (((k.len() >= 2) && al_truthy(&(string_eq_at(k, 0, "m:")))) ||
                    al_truthy(&(xav_t2_cc_key_p(k))) ||
                    al_truthy(&(xav_t2_us_key_p(k))) ||
                    (k == "sp") ||
                    (k == "f64clean") ||
                    al_truthy(&(xav_t2_callee_saved_key_p(arch, k))))) {
            map_put(acc, k, tmap.get(k))
        } else {
            acc
        })
    }
}

/// Remove every `<pfx><DISP>` key in `tmap` whose 8-byte interval `[DISP, DISP+8)` overlaps `[lo, hi)`.
// local
fn xav_t2_drop_pfx_overlap(ks: Val, pfx: String, plen: i64, lo: i64, hi: i64, tmap: Val) -> Val {
    if (!pairp(ks)) {
        tmap
    } else {
        let k = head(ks);
        if (stringp(k) && (k.len() > plen) && al_truthy(&(string_eq_at(k, 0, pfx)))) {
            let d = ((&k[plen..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64);
            if ((d < hi) && (lo < al_wrap((d + 8)))) {
                xav_t2_drop_pfx_overlap(tail(ks), pfx, plen, lo, hi, map_del(tmap, k))
            } else {
                xav_t2_drop_pfx_overlap(tail(ks), pfx, plen, lo, hi, tmap)
            }
        } else {
            xav_t2_drop_pfx_overlap(tail(ks), pfx, plen, lo, hi, tmap)
        }
    }
}

/// Remove every `"m:DISP"` key in `tmap` whose 8-byte interval `[DISP, DISP+8)` overlaps `[lo, hi)`.
// local
fn xav_t2_drop_mem_overlap(ks: Val, lo: i64, hi: i64, tmap: Val) -> Val {
    xav_t2_drop_pfx_overlap(ks, "m:", 2, lo, hi, tmap)
}

/// Remove every `"tc:OFF"` key in `tmap` whose 8-byte interval `[OFF, OFF+8)` overlaps `[lo, hi)`.
// local
fn xav_t2_drop_tc_overlap(ks: Val, lo: i64, hi: i64, tmap: Val) -> Val {
    xav_t2_drop_pfx_overlap(ks, "tc:", 3, lo, hi, tmap)
}

/// Remove all `"m:*"` keys from `tmap` when an aliased or unknown-base store may clobber frame spill slots.
// local
fn xav_t2_drop_all_mem(ks: Val, tmap: Val) -> Val {
    if (!pairp(ks)) {
        tmap
    } else {
        let k = head(ks);
        if (stringp(k) && (k.len() > 2) && al_truthy(&(string_eq_at(k, 0, "m:")))) {
            xav_t2_drop_all_mem(tail(ks), map_del(tmap, k))
        } else {
            xav_t2_drop_all_mem(tail(ks), tmap)
        }
    }
}

/// Remove all `"tc:*"` keys from `tmap` when a TC-derived store may clobber TC extra-arg slots.
// local
fn xav_t2_drop_all_tc(ks: Val, tmap: Val) -> Val {
    if (!pairp(ks)) {
        tmap
    } else {
        let k = head(ks);
        if (stringp(k) && (k.len() > 3) && al_truthy(&(string_eq_at(k, 0, "tc:")))) {
            xav_t2_drop_all_tc(tail(ks), map_del(tmap, k))
        } else {
            xav_t2_drop_all_tc(tail(ks), tmap)
        }
    }
}

/// Filter `tmap` across a catch-unwind edge: keep only frame spills (`"m:*"`), `"sp"`, `"f64clean"`, and call counters
/// (`"cc:*"`/`"rcc:*"`); drop all registers, `"tc:*"`, and `"hclean"` (callee may have mutated the heap before unwinding).
// local
fn xav_t2_catch_keep_tokens(ks: Val, tmap: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        acc
    } else {
        let k = head(ks);
        xav_t2_catch_keep_tokens(tail(ks), tmap, if (stringp(k) &&
                (((k.len() >= 2) && al_truthy(&(string_eq_at(k, 0, "m:")))) ||
                    al_truthy(&(xav_t2_cc_key_p(k))) ||
                    al_truthy(&(xav_t2_us_key_p(k))) ||
                    (k == "sp") ||
                    (k == "f64clean"))) {
            map_put(acc, k, tmap.get(k))
        } else {
            acc
        })
    }
}

/// Stringify a label operand safely (handles symbols, strings, and numeric local labels without crashing `cat`).
// local
fn xav_t2_lbl_str(x: Val) -> String {
    let id = xav_air_id(x);
    if stringp(id) {
        id
    } else {
        x.to_string()
    }
}

/// Parse `"fp:DISP"` token into integer `DISP`, or return `nil`.
// local
fn xav_t2_parse_fp_off(tok: Val) -> Val {
    if (stringp(tok) && (tok.len() > 3) && al_truthy(&(string_eq_at(tok, 0, "fp:")))) {
        ((&tok[3..tok.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64)
    } else {
        None
    }
}

/// True when `imap` at index `i` is an x86-64 epilogue `mov rsp, rbp; pop rbp; ret/jmp`.
// local
fn xav_t2_x64_epi_p(imap: Val, i: i64, n: i64) -> bool {
    if (al_wrap((i + 2)) < n) {
        if (al_vec_ref(imap, i) == vec![1, 4, 5]) {
            if (al_vec_ref(imap, al_wrap((i + 1))) == vec![19, 5]) {
                {
                    let t2 = al_vec_ref(imap, al_wrap((i + 2)));
                    (pairp(t2) && ((head(t2) == 21) || ((head(t2) == 7) || (head(t2) == 60))))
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

/// Prove constant `sp = fp + pro-sp` at every label/branch/call across `imap[0..n)` (allowing balanced intra-block
/// AArch64 scratch-spill `sub-i/add-i 31 31 K` pairs), or return `nil` on any unbalanced or unknown `sp`/`fp` write.
// local
fn xav_t2_prove_frame_sp(arch: String, imap: Val, i: i64, n: i64, pro_sp: Val, cur_sp: Val, in_pro: bool, seen_bp: bool) -> Val {
    if (i >= n) {
        if (al_truthy(&(seen_bp)) && al_truthy(&(fixnump(pro_sp))) && (cur_sp == pro_sp)) {
            pro_sp
        } else {
            None
        }
    } else {
        let ins = al_vec_ref(imap, i);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (arch == "a64") {
            if (ins == vec![sym("mov-rr"), 29, 31]) {
                if (al_truthy(&(in_pro)) && (!al_truthy(&(seen_bp)))) {
                    xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, 0, 0, true, true)
                } else {
                    None
                }
            } else if (al_eq(op, sym("sub-i")) &&
                (xav_list_len(ins) >= 4) &&
                (nth(1, ins) == 31) &&
                (nth(2, ins) == 31) &&
                al_truthy(&(fixnump(nth(3, ins))))) {
                if (!(al_truthy(&(seen_bp)) && al_truthy(&(fixnump(pro_sp))))) {
                    None
                } else if al_truthy(&(in_pro)) {
                    let ns = al_wrap((pro_sp - nth(3, ins)));
                    xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, ns, ns, true, true)
                } else {
                    xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, pro_sp, al_wrap((cur_sp - nth(3, ins))), None, true)
                }
            } else if (al_eq(op, sym("add-i")) &&
                (xav_list_len(ins) >= 4) &&
                (nth(1, ins) == 31) &&
                (nth(2, ins) == 31) &&
                al_truthy(&(fixnump(nth(3, ins))))) {
                if (al_truthy(&(seen_bp)) && al_truthy(&(fixnump(pro_sp))) && (!al_truthy(&(in_pro)))) {
                    xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, pro_sp, al_wrap((cur_sp + nth(3, ins))), None, true)
                } else {
                    None
                }
            } else if ((ins == vec![sym("mov-rr"), 31, 29]) &&
                (al_wrap((i + 1)) < n) &&
                (al_vec_ref(imap, al_wrap((i + 1))) == vec![sym("ldp-post"), 29, 30, 31, 2])) {
                xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 2)), n, pro_sp, pro_sp, None, seen_bp)
            } else if (al_truthy(&(seen_bp)) &&
                (((al_eq(op, sym("sub-i")) ||
                            al_eq(op, sym("add-i")) ||
                            al_eq(op, sym("sub-r")) ||
                            al_eq(op, sym("add-r")) ||
                            al_eq(op, sym("mov-rr"))) &&
                        pairp(tail(ins)) &&
                        ((nth(1, ins) == 31) || (nth(1, ins) == 29))) ||
                    al_eq(op, sym("stp-pre")) ||
                    al_eq(op, sym("ldp-post")))) {
                None
            } else {
                let cf = (
                    (i > 0) &&
                    (
                        al_eq(op, sym("lbl")) ||
                        (
                            al_eq(op, sym("b")) ||
                            (
                                al_eq(op, sym("bcond")) ||
                                (
                                    al_eq(op, sym("cbz")) ||
                                    (
                                        al_eq(op, sym("cbnz")) ||
                                        (
                                            al_eq(op, sym("tbz")) ||
                                            (al_eq(op, sym("tbnz")) || (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                );
                if (al_truthy(&(seen_bp)) &&
                    al_truthy(&(cf)) &&
                    al_truthy(&(fixnump(pro_sp))) &&
                    (!(cur_sp == pro_sp))) {
                    None
                } else {
                    xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, pro_sp, cur_sp, (if al_truthy(&(in_pro)) { ((!al_truthy(&(seen_bp))) || (!al_truthy(&(cf)))) } else { None }), seen_bp)
                }
            }
        } else if (ins == vec![1, 5, 4]) {
            if (al_truthy(&(in_pro)) && (!al_truthy(&(seen_bp)))) {
                xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, 0, 0, true, true)
            } else {
                None
            }
        } else if (((op == 20) || (op == 18)) &&
            al_truthy(&(in_pro)) &&
            al_truthy(&(seen_bp)) &&
            al_truthy(&(fixnump(pro_sp)))) {
            let ns = al_wrap((pro_sp - 8));
            xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, ns, ns, true, true)
        } else if ((op == 12) &&
            (xav_list_len(ins) >= 3) &&
            (nth(1, ins) == 4) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            if (al_truthy(&(in_pro)) && al_truthy(&(seen_bp)) && al_truthy(&(fixnump(pro_sp)))) {
                let ns = al_wrap((pro_sp - nth(2, ins)));
                xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, ns, ns, true, true)
            } else {
                None
            }
        } else if al_truthy(&(xav_t2_x64_epi_p(imap, i, n))) {
            xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 2)), n, pro_sp, pro_sp, None, seen_bp)
        } else if (al_truthy(&(seen_bp)) &&
            ((op == 18) ||
                (op == 19) ||
                (op == 20) ||
                al_truthy(&({
                    let (_rm, wm, _xr, _xw) = xav_amir_rw_masks(ins);
                    (!((wm & 48) == 0))
                })))) {
            None
        } else {
            let pro1 = if al_truthy(&(in_pro)) {
                (
                    (!al_truthy(&(seen_bp))) ||
                    (!((i > 0) && ((op == 0) || (op == 5) || (op == 7) || (op == 9) || (op == 59))))
                )
            } else {
                None
            };
            xav_t2_prove_frame_sp(arch, imap, al_wrap((i + 1)), n, pro_sp, cur_sp, pro1, seen_bp)
        }
    }
}

/// Build `MIR-label -> AIR-fn-name` map across `fents` from each entry's `(ev 1 (air-fn ...) ...)` tag.
// local
fn xav_t2_lbl_to_air_map(fents: Val, acc: Val) -> Val {
    if (!pairp(fents)) {
        acc
    } else {
        let fe = head(fents);
        let lbl = (if (pairp(fe) && stringp(nth(0, fe))) { nth(0, fe) } else { None });
        let anm = (if (pairp(fe) && (xav_list_len(fe) >= 7)) { xav_t2_find_air_fn_tag(nth(6, fe)) } else { None });
        xav_t2_lbl_to_air_map(tail(fents), (if (stringp(lbl) && stringp(anm)) { map_put(acc, lbl, anm) } else { acc }))
    }
}

/// Update token map across a direct or indirect call: drop volatile regs, `tc:*`, and `hclean` (except for pure
/// runtime `rt_f64_unbox`), keep `m:*`/`cc:*`/`rcc:*`/`sp`/callee-saved, model runtime `rt_f64_unbox(arg0)` as
/// `(load <arg0> 3)`, bind `f:0`/`g:0` to `"call:C#K"` for user AIR calls resolved via `lbl-to-air` (`"cc:C"`), and
/// isolate runtime symbols in `"rtcall:T#K"` / `"rcc:T"` so they never collide with user AIR call ordinals.
// local
fn xav_t2_step_call_tok(arch: String, tgt: Val, lbl_to_air: Val, idx: i64, tmap: Val) -> Val {
    if ((arch == "x64") &&
        stringp(tgt) &&
        (!lbl_to_air.contains_key(tgt)) &&
        (tgt == "rt_x64_wr_slow")) {
        map_put(map_del(tmap, "g:11"), "g:10", concat("inst:", idx.to_string()))
    } else {
        let t1 = xav_t2_keep_call_tokens(arch, map_keys(tmap), tmap, HashMap::new());
        if (!stringp(tgt)) {
            t1
        } else if ((!lbl_to_air.contains_key(tgt)) && (tgt == "rt_f64_unbox")) {
            let t1c = (if tmap.contains_key("hclean") { map_put(t1, "hclean", "1") } else { t1 });
            let a0k = (if (arch == "a64") { "g:0" } else { "g:7" });
            let a0t = (if tmap.contains_key(a0k) { tmap.get(a0k) } else { None });
            if stringp(a0t) {
                map_put(t1c, "f:0", concat("(load ", a0t, " 3)"))
            } else {
                let ck = "rcc:rt_f64_unbox";
                let k = (if t1c.contains_key(ck) { t1c.get(ck) } else { 0 });
                if al_truthy(&(fixnump(k))) {
                    let ctok = concat("rtcall:rt_f64_unbox#", k.to_string());
                    map_put(map_put(map_put(t1c, ck, al_wrap((k + 1))), "f:0", ctok), "g:0", ctok)
                } else {
                    let itok = concat("inst:", idx.to_string());
                    map_put(map_put(map_put(t1c, ck, "?"), "f:0", itok), "g:0", itok)
                }
            }
        } else {
            let is_air = lbl_to_air.contains_key(tgt);
            let t1a = if ((!al_truthy(&(is_air))) && (tgt == "rt_w1d_vec_writable") && tmap.contains_key("hclean")) {
                map_put(t1, "hclean", "1")
            } else {
                t1
            };
            let cname = (if al_truthy(&(is_air)) { lbl_to_air.get(tgt) } else { tgt });
            let ck = concat((if al_truthy(&(is_air)) { "cc:" } else { "rcc:" }), cname);
            let pfx = (if al_truthy(&(is_air)) { "call:" } else { "rtcall:" });
            let k = (if t1a.contains_key(ck) { t1a.get(ck) } else { 0 });
            let uk = concat("us:", cname);
            let me = idx.to_string();
            let pv_u = al_map_get_or(t1a, uk, None);
            let nu = (if pv_u.is_none() { me } else { (if (pv_u == me) { me } else { "!" }) });
            let t1u = (if al_truthy(&(is_air)) { map_put(t1a, uk, nu) } else { t1a });
            if al_truthy(&(fixnump(k))) {
                let ctok = concat(pfx, cname, "#", k.to_string());
                map_put(map_put(map_put(t1u, ck, al_wrap((k + 1))), "f:0", ctok), "g:0", ctok)
            } else if (al_truthy(&(is_air)) && (nu == me)) {
                let ctok = concat("call:", cname, "#0");
                let t1b = xav_t2_drop_tok_sub(map_keys(t1u), ctok, t1u);
                map_put(map_put(map_put(t1b, ck, "?"), "f:0", ctok), "g:0", ctok)
            } else {
                let itok = concat("inst:", idx.to_string());
                map_put(map_put(map_put(t1u, ck, "?"), "f:0", itok), "g:0", itok)
            }
        }
    }
}

/// Decode ARM64 8-bit VFP `fmov` immediate `imm8` into its exact 64-bit IEEE-754 decimal bit string.
// local
fn xav_t2_a64_fmov_imm8_str(imm8: i64) -> String {
    let sgn = ((imm8 >> 7) & 1);
    let b6 = ((imm8 >> 6) & 1);
    let nb6 = al_wrap((1 - b6));
    let e10 = ((imm8 >> 4) & 3);
    let exp11 = (al_wrap((nb6 << 10)) | (al_wrap(((if (b6 == 1) { 255 } else { 0 }) << 2)) | e10));
    let mant = (imm8 & 15);
    let p48 = 281474976710656;
    let p52 = 4503599627370496;
    let mag = ((exp11 * p52) + (mant * p48));
    (if (sgn == 0) { mag } else { (mag - 18446744073709551616i128) }).to_string()
}

/// Lexicographical `<` on two strings (for canonical commutative expression tokens).
// local
fn xav_t2_str_lt_p(a: String, b: String) -> bool {
    xav_t2_str_lt_loop(a, b, 0, a.len(), b.len())
}

/// Tail loop for xav-t2-str-lt-p.
// local
fn xav_t2_str_lt_loop(a: String, b: String, i: i64, na: i64, nb: i64) -> bool {
    if (i >= na) {
        (na < nb)
    } else if (i >= nb) {
        None
    } else {
        let ca = al_at(a, i);
        let cb = al_at(b, i);
        if (ca < cb) {
            true
        } else if (ca > cb) {
            None
        } else {
            xav_t2_str_lt_loop(a, b, al_wrap((i + 1)), na, nb)
        }
    }
}

/// Canonical structural expression token for binary FP op `op` (`"fadd"`, `"fsub"`, `"fmul"`, `"fdiv"`).
// local
fn xav_t2_bin_tok(op: String, ta: String, tb: String) -> String {
    if (((op == "fadd") || (op == "fmul")) && al_truthy(&(xav_t2_str_lt_p(tb, ta)))) {
        concat("(", op, " ", tb, " ", ta, ")")
    } else {
        concat("(", op, " ", ta, " ", tb, ")")
    }
}

/// Look up expected token for AIR-L operand `op` in `air-toks` (variable name or inline `(i N)` immediate), or nil.
// local
fn xav_t2_air_op_tok(op: Val, air_toks: Val) -> Val {
    if (pairp(op) && (xav_list_len(op) == 2) && (xav_air_id(head(op)) == "i") && numberp(nth(1, op))) {
        concat("imm:", (nth(1, op)).to_string())
    } else if (!pairp(op)) {
        let id = xav_air_id(op);
        if air_toks.contains_key(id) {
            air_toks.get(id)
        } else {
            None
        }
    } else {
        None
    }
}

/// Extract parameter name list from an AIR-L block's param list `((p0 t0) ...)`.
// local
fn xav_t2_air_blk_pnames(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xav_t2_air_blk_pnames(tail(ps), cons((if pairp(p) { xav_air_id(head(p)) } else { "" }), acc))
    }
}

/// Target block name of a bare label `lbl` or parameterized branch target `(lbl a0 ...)`.
// local
fn xav_t2_air_arm_tgt(arm: Val) -> String {
    xav_air_id((if pairp(arm) { head(arm) } else { arm }))
}

/// Record incoming edge arguments of branch target `arm` (`lbl` or `(lbl a0 ...)`) into `jmap`.
// local
fn xav_t2_air_add_arm(arm: Val, jmap: Val) -> Val {
    let tgt = xav_t2_air_arm_tgt(arm);
    if (tgt.len() > 0) {
        map_put(jmap, tgt, cons((if pairp(arm) { tail(arm) } else { None }), al_map_get_or(jmap, tgt, None)))
    } else {
        jmap
    }
}

/// Record incoming edge arguments of `switch` case pairs `((k arm) ...)` into `jmap`.
// local
fn xav_t2_air_add_sw_arms(cases: Val, jmap: Val) -> Val {
    if (!pairp(cases)) {
        jmap
    } else {
        let c = head(cases);
        xav_t2_air_add_sw_arms(tail(cases), (if (pairp(c) && (xav_list_len(c) >= 2)) { xav_t2_air_add_arm(nth(1, c), jmap) } else { jmap }))
    }
}

/// Record incoming edge arguments from an AIR-L terminator (`jump`, `br`, `switch`) into `jmap`.
// local
fn xav_t2_air_add_term_jumps(term: Val, jmap: Val) -> Val {
    if (!pairp(term)) {
        jmap
    } else {
        let op = xav_air_id(head(term));
        let n = xav_list_len(term);
        if ((op == "jump") && (n >= 2)) {
            if pairp(nth(1, term)) {
                xav_t2_air_add_arm(nth(1, term), jmap)
            } else {
                let tgt = xav_air_id(nth(1, term));
                if (tgt.len() > 0) {
                    map_put(jmap, tgt, cons(tail(tail(term)), al_map_get_or(jmap, tgt, None)))
                } else {
                    jmap
                }
            }
        } else if ((op == "br") && (n >= 4)) {
            xav_t2_air_add_arm(nth(3, term), xav_t2_air_add_arm(nth(2, term), jmap))
        } else if ((op == "switch") && (n >= 3)) {
            xav_t2_air_add_sw_arms(tail(tail(tail(term))), xav_t2_air_add_arm(nth(2, term), jmap))
        } else {
            jmap
        }
    }
}

/// Collect `(bname -> param-names)` and `(bname -> list-of-incoming-arg-lists)` across AIR-L blocks `blks`.
// local
fn xav_t2_air_collect_jumps(blks: Val, bparams: Val, jmap: Val) -> Val {
    if (!pairp(blks)) {
        (bparams, jmap)
    } else {
        let blk = head(blks);
        if (!(pairp(blk) && (xav_air_id(head(blk)) == "block") && (xav_list_len(blk) >= 4))) {
            xav_t2_air_collect_jumps(tail(blks), bparams, jmap)
        } else {
            let bnm = xav_air_id(nth(1, blk));
            let bps = xav_t2_air_blk_pnames(nth(2, blk), None);
            let bp1 = (if pairp(bps) { map_put(bparams, bnm, bps) } else { bparams });
            let b0 = tail(tail(tail(blk)));
            let body = if (pairp(b0) && pairp(head(b0)) && (xav_air_id(head(head(b0))) == "attrs")) {
                tail(b0)
            } else {
                b0
            };
            let term = (if pairp(body) { head(reverse(body)) } else { None });
            let jm1 = xav_t2_air_add_term_jumps(term, jmap);
            xav_t2_air_collect_jumps(tail(blks), bp1, jm1)
        }
    }
}

/// Return the joined expected token (unanimous or 2-way `(phi A B)`) for block param `k` across all incoming edges, or nil.
// local
fn xav_t2_air_jump_param_tok(jlists: Val, k: i64, air_toks: Val, cur: Val) -> Val {
    if (!pairp(jlists)) {
        cur
    } else {
        let args = head(jlists);
        let tok = (if (k < xav_list_len(args)) { xav_t2_air_op_tok(nth(k, args), air_toks) } else { None });
        if (!stringp(tok)) {
            None
        } else if cur.is_none() {
            xav_t2_air_jump_param_tok(tail(jlists), k, air_toks, tok)
        } else {
            let m = xav_t2_phi_meet(cur, tok);
            if stringp(m) {
                xav_t2_air_jump_param_tok(tail(jlists), k, air_toks, m)
            } else {
                None
            }
        }
    }
}

/// Bind block parameters `pnames` of one block whose incoming `(jump ...)` arguments all agree on one expected token.
// local
fn xav_t2_air_bind_bparams(pnames: Val, k: i64, jlists: Val, air_toks: Val) -> Val {
    if (!pairp(pnames)) {
        air_toks
    } else {
        let pn = head(pnames);
        let tok = if ((pn.len() > 0) && (!air_toks.contains_key(pn))) {
            xav_t2_air_jump_param_tok(jlists, k, air_toks, None)
        } else {
            None
        };
        xav_t2_air_bind_bparams(tail(pnames), al_wrap((k + 1)), jlists, (if stringp(tok) { map_put(air_toks, pn, tok) } else { air_toks }))
    }
}

/// Propagate unanimous incoming `(jump ...)` tokens into all AIR-L block parameters.
// local
fn xav_t2_air_prop_bparams(bks: Val, bparams: Val, jmap: Val, air_toks: Val) -> Val {
    if (!pairp(bks)) {
        air_toks
    } else {
        let b = head(bks);
        let jlists = al_map_get_or(jmap, b, None);
        xav_t2_air_prop_bparams(tail(bks), bparams, jmap, if pairp(jlists) {
            xav_t2_air_bind_bparams(bparams.get(b), 0, jlists, air_toks)
        } else {
            air_toks
        })
    }
}

/// Extract successor block names from an AIR-L block terminator (`jump`, `br`, `switch`).
// local
fn xav_t2_air_term_succs(term: Val) -> Val {
    if (!pairp(term)) {
        None
    } else {
        let op = xav_air_id(head(term));
        let n = xav_list_len(term);
        if ((op == "jump") && (n >= 2)) {
            vec![xav_t2_air_arm_tgt(nth(1, term))]
        } else if ((op == "br") && (n >= 4)) {
            vec![xav_t2_air_arm_tgt(nth(2, term)), xav_t2_air_arm_tgt(nth(3, term))]
        } else if ((op == "switch") && (n >= 3)) {
            xav_t2_air_switch_succs(tail(tail(tail(term))), vec![xav_t2_air_arm_tgt(nth(2, term))])
        } else {
            None
        }
    }
}

/// Collect target block names from AIR-L `switch` case pairs `((k lbl) ...)`.
// local
fn xav_t2_air_switch_succs(cases: Val, acc: Val) -> Val {
    if (!pairp(cases)) {
        acc
    } else {
        let c = head(cases);
        xav_t2_air_switch_succs(tail(cases), if (pairp(c) && (xav_list_len(c) >= 2)) {
            cons(xav_t2_air_arm_tgt(nth(1, c)), acc)
        } else {
            acc
        })
    }
}

/// True when any statement in AIR-L block body `forms` may write mutable heap memory.
// local
fn xav_t2_air_blk_writes_p(forms: Val) -> bool {
    if (!pairp(forms)) {
        None
    } else {
        let f = head(forms);
        let is_eq = (pairp(f) && ((xav_air_id(head(f)) == "=") && (xav_list_len(f) >= 3)));
        let rhs = (if al_truthy(&(is_eq)) { nth(2, f) } else { f });
        let op = (if pairp(rhs) { xav_air_id(head(rhs)) } else { "" });
        if (stringp(op) && al_truthy(&(xav_t2_air_heap_write_p(op, rhs)))) {
            true
        } else {
            xav_t2_air_blk_writes_p(tail(forms))
        }
    }
}

/// Mark all block names in `succs` as heap-dirty in `hdirty`, returning `(values hdirty chg)`.
// local
fn xav_t2_air_mark_dirty(succs: Val, hdirty: Val, chg: bool) -> Val {
    if (!pairp(succs)) {
        (hdirty, chg)
    } else {
        let s = head(succs);
        if (stringp(s) && (!hdirty.contains_key(s))) {
            xav_t2_air_mark_dirty(tail(succs), map_put(hdirty, s, true), true)
        } else {
            xav_t2_air_mark_dirty(tail(succs), hdirty, chg)
        }
    }
}

/// One pass propagating AIR-L heap-dirty status across block terminators.
// local
fn xav_t2_air_dirty_pass(blks: Val, hdirty: Val, chg: bool) -> Val {
    if (!pairp(blks)) {
        (hdirty, chg)
    } else {
        let blk = head(blks);
        if (!(pairp(blk) && (xav_air_id(head(blk)) == "block") && (xav_list_len(blk) >= 4))) {
            xav_t2_air_dirty_pass(tail(blks), hdirty, chg)
        } else {
            let bnm = xav_air_id(nth(1, blk));
            let b0 = tail(tail(tail(blk)));
            let body = if (pairp(b0) && pairp(head(b0)) && (xav_air_id(head(head(b0))) == "attrs")) {
                tail(b0)
            } else {
                b0
            };
            if (hdirty.contains_key(bnm) || al_truthy(&(xav_t2_air_blk_writes_p(body)))) {
                let term = (if pairp(body) { head(reverse(body)) } else { None });
                let (hd1, chg1) = xav_t2_air_mark_dirty(xav_t2_air_term_succs(term), hdirty, chg);
                xav_t2_air_dirty_pass(tail(blks), hd1, chg1)
            } else {
                xav_t2_air_dirty_pass(tail(blks), hdirty, chg)
            }
        }
    }
}

/// Compute the fixed-point set of AIR-L block names whose entry is reachable after any heap store or call.
// local
fn xav_t2_air_dirty_fix(blks: Val, hdirty: Val, steps: i64) -> Val {
    if (steps <= 0) {
        hdirty
    } else {
        let (hd1, chg) = xav_t2_air_dirty_pass(blks, hdirty, None);
        if al_truthy(&(chg)) {
            xav_t2_air_dirty_fix(blks, hd1, al_wrap((steps - 1)))
        } else {
            hd1
        }
    }
}

/// True when s-expr `x` contains `(kind f64)` (boxed f64 fact on an AIR-L parameter or `=` statement).
// local
fn xav_t2_has_f64_kind_p(x: Val) -> bool {
    if (!pairp(x)) {
        None
    } else if ((xav_list_len(x) == 2) && (xav_air_id(head(x)) == "kind") && (xav_air_id(nth(1, x)) == "f64")) {
        true
    } else {
        al_or(xav_t2_has_f64_kind_p(head(x)), || xav_t2_has_f64_kind_p(tail(x)))
    }
}

/// Record any parameter in `ps` carrying `(kind f64)` into boxed-f64 set `f64v`.
// local
fn xav_t2_air_f64_params(ps: Val, f64v: Val) -> Val {
    if (!pairp(ps)) {
        f64v
    } else {
        let p = head(ps);
        let pnm = (if pairp(p) { xav_air_id(head(p)) } else { "" });
        xav_t2_air_f64_params(tail(ps), if ((pnm.len() > 0) && al_truthy(&(xav_t2_has_f64_kind_p(p)))) {
            map_put(f64v, pnm, true)
        } else {
            f64v
        })
    }
}

/// Poison any callee key in `m2` that is absent from `m1`.
// local
fn xav_t2_air_ccnt_meet2(ks: Val, m1: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        acc
    } else {
        let k = head(ks);
        xav_t2_air_ccnt_meet2(tail(ks), m1, (if m1.contains_key(k) { acc } else { map_put(acc, k, "?") }))
    }
}

/// Meet two AIR per-callee call-ordinal maps: keep equal counters, poison any disagreeing or one-sided callee to `"?"`.
// local
fn xav_t2_air_ccnt_meet(ks: Val, m1: Val, m2: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        xav_t2_air_ccnt_meet2(map_keys(m2), m1, acc)
    } else {
        let k = head(ks);
        xav_t2_air_ccnt_meet(tail(ks), m1, m2, if (m2.contains_key(k) && (m1.get(k) == m2.get(k))) {
            map_put(acc, k, m1.get(k))
        } else {
            map_put(acc, k, "?")
        })
    }
}

/// Extract the body statement list from an AIR-L `(block BNM PARAMS [(attrs ...)] ...)` form.
// local
fn xav_t2_air_blk_body(blk: Val) -> Val {
    let b0 = tail(tail(tail(blk)));
    if (pairp(b0) && pairp(head(b0)) && (xav_air_id(head(head(b0))) == "attrs")) {
        tail(b0)
    } else {
        b0
    }
}

/// Build `(values entry-bnm bmap)` mapping AIR-L block names to body statement lists.
// local
fn xav_t2_air_bmap(blks: Val, acc: Val, entry: Val) -> Val {
    if (!pairp(blks)) {
        (entry, acc)
    } else {
        let blk = head(blks);
        if (pairp(blk) && (xav_air_id(head(blk)) == "block") && (xav_list_len(blk) >= 4)) {
            let bnm = xav_air_id(nth(1, blk));
            xav_t2_air_bmap(tail(blks), map_put(acc, bnm, xav_t2_air_blk_body(blk)), (if entry.is_none() { bnm } else { entry }))
        } else {
            xav_t2_air_bmap(tail(blks), acc, entry)
        }
    }
}

/// Step per-callee call counters `cc` and active catch handlers `act` across one AIR-L block body `forms`,
/// recording `(handler-bnm cc outer-act)` catch-unwind edges in `cedges`.
// local
fn xav_t2_air_ccnt_step_body(forms: Val, cc: Val, act: Val, cedges: Val) -> Val {
    if (!pairp(forms)) {
        (cc, act, cedges)
    } else {
        let f = head(forms);
        let is_eq = (pairp(f) && ((xav_air_id(head(f)) == "=") && (xav_list_len(f) >= 3)));
        let rhs = (if al_truthy(&(is_eq)) { nth(2, f) } else { f });
        let op = (if pairp(rhs) { xav_air_id(head(rhs)) } else { "" });
        let n = (if pairp(rhs) { xav_list_len(rhs) } else { 0 });
        if ((op == "h.catch.enter") &&
            (n >= 2) &&
            pairp(nth(1, rhs)) &&
            (xav_air_id(head(nth(1, rhs))) == "blk") &&
            (xav_list_len(nth(1, rhs)) >= 2)) {
            let hb = xav_air_id(nth(1, nth(1, rhs)));
            let act1 = map_put(act, hb, true);
            xav_t2_air_ccnt_step_body(tail(forms), cc, act1, cons(vec![hb, cc, map_del(act1, hb)], cedges))
        } else if ((op == "call") ||
            (op == "call.dir") ||
            (op == "l.call.dir") ||
            (op == "call.clo") ||
            (op == "call.ind") ||
            (op == "call.rt")) {
            let ce1 = (if (act.len() > 0) { xav_t2_push_catch_edges(map_keys(act), cc, act, cedges) } else { cedges });
            let cname = if (((op == "call") || (op == "call.dir") || (op == "l.call.dir")) && (n >= 2)) {
                xav_t2_air_call_name(nth(1, rhs))
            } else {
                None
            };
            let cc1 = if (stringp(cname) && (cname.len() > 0)) {
                {
                    let k = (if cc.contains_key(cname) { cc.get(cname) } else { 0 });
                    map_put(cc, cname, (if al_truthy(&(fixnump(k))) { al_wrap((k + 1)) } else { "?" }))
                }
            } else {
                cc
            };
            xav_t2_air_ccnt_step_body(tail(forms), cc1, act, ce1)
        } else {
            xav_t2_air_ccnt_step_body(tail(forms), cc, act, cedges)
        }
    }
}

/// Propagate `(out-cc, out-act)` into AIR successor block names `succs`, meeting `ccnt` and enqueueing changed blocks.
// local
fn xav_t2_air_ccnt_meet_succs(succs: Val, out_cc: Val, out_act: Val, in_m: Val, act_m: Val, wl: Val) -> Val {
    if (!pairp(succs)) {
        (in_m, act_m, wl)
    } else {
        let s = head(succs);
        let old_a = al_map_get_or(act_m, s, HashMap::new());
        let new_a = (if (out_act.len() == 0) { old_a } else { xav_t2_set_union(map_keys(out_act), out_act, old_a) });
        let a_chg = (!(new_a.len() == old_a.len()));
        let act_m1 = (if al_truthy(&(a_chg)) { map_put(act_m, s, new_a) } else { act_m });
        if (!in_m.contains_key(s)) {
            xav_t2_air_ccnt_meet_succs(tail(succs), out_cc, out_act, map_put(in_m, s, out_cc), act_m1, cons(s, wl))
        } else {
            let old = in_m.get(s);
            let m = xav_t2_air_ccnt_meet(map_keys(old), old, out_cc, HashMap::new());
            let chg = if al_truthy(&(a_chg)) {
                a_chg
            } else {
                ((!(m.len() == old.len())) || (!(al_truthy(&(xav_t2_tmap_eq_p(map_keys(m), m, old))))))
            };
            xav_t2_air_ccnt_meet_succs(tail(succs), out_cc, out_act, (if al_truthy(&(chg)) { map_put(in_m, s, m) } else { in_m }), act_m1, (if al_truthy(&(chg)) { cons(s, wl) } else { wl }))
        }
    }
}

/// Propagate collected AIR catch-unwind edges `((hb cc outer-act) ...)` into handler entry maps.
// local
fn xav_t2_air_ccnt_meet_cedges(cedges: Val, in_m: Val, act_m: Val, wl: Val) -> Val {
    if (!pairp(cedges)) {
        (in_m, act_m, wl)
    } else {
        let e = head(cedges);
        let (in1, am1, wl1) = xav_t2_air_ccnt_meet_succs(vec![nth(0, e)], nth(1, e), nth(2, e), in_m, act_m, wl);
        xav_t2_air_ccnt_meet_cedges(tail(cedges), in1, am1, wl1)
    }
}

/// CFG worklist computing path-sensitive per-block entry call-ordinal maps (`bnm -> ccnt`), failing closed on timeout.
// local
fn xav_t2_air_ccnt_wl(bmap: Val, in_m: Val, act_m: Val, wl: Val, steps: i64) -> Val {
    if (!pairp(wl)) {
        in_m
    } else if (steps <= 0) {
        HashMap::new()
    } else {
        let b = head(wl);
        let body = al_map_get_or(bmap, b, None);
        let cc0 = al_map_get_or(in_m, b, HashMap::new());
        let act0 = al_map_get_or(act_m, b, HashMap::new());
        if (!pairp(body)) {
            xav_t2_air_ccnt_wl(bmap, in_m, act_m, tail(wl), al_wrap((steps - 1)))
        } else {
            let (out_cc, out_act, cedges) = xav_t2_air_ccnt_step_body(body, cc0, act0, None);
            let succs = xav_t2_air_term_succs(head(reverse(body)));
            let (in1, am1, wl1) = xav_t2_air_ccnt_meet_succs(succs, out_cc, out_act, in_m, act_m, tail(wl));
            let (in2, am2, wl2) = xav_t2_air_ccnt_meet_cedges(cedges, in1, am1, wl1);
            xav_t2_air_ccnt_wl(bmap, in2, am2, wl2, al_wrap((steps - 1)))
        }
    }
}

/// Compute path-sensitive per-block entry call-ordinal map (`bnm -> ccnt`) over AIR-L blocks `blks`.
// local
fn xav_t2_air_ccnt_fix(blks: Val) -> Val {
    let (entry, bmap) = xav_t2_air_bmap(blks, HashMap::new(), None);
    if entry.is_none() {
        HashMap::new()
    } else {
        xav_t2_air_ccnt_wl(bmap, map_put(HashMap::new(), entry, HashMap::new()), HashMap::new(), vec![entry], al_wrap((32 * al_wrap((2 + xav_list_len(blks))))))
    }
}

/// Fixed-point iteration of AIR-L expected-token discovery across block bodies and `(jump ...)` block params.
// local
fn xav_t2_air_tok_fix(blks: Val, entry: Val, bmap: Val, bparams: Val, jmap: Val, hdirty: Val, in_ccnt: Val, in_us: Val, acc: Val, f64v: Val, steps: i64) -> Val {
    let in_pc = xav_t2_air_pc_fix(entry, bmap, bparams, acc, xav_t2_air_blk_writes_p, xav_t2_air_term_succs);
    let r = xav_t2_air_tok_blks(blks, hdirty, in_ccnt, in_pc, in_us, acc, f64v);
    let acc1 = nth(0, r);
    let f64v1 = nth(1, r);
    let acc2 = xav_t2_air_prop_bparams(map_keys(bparams), bparams, jmap, acc1);
    if ((steps <= 1) || ((acc2.len() == acc.len()) && (f64v1.len() == f64v.len()))) {
        acc2
    } else {
        xav_t2_air_tok_fix(blks, entry, bmap, bparams, jmap, hdirty, in_ccnt, in_us, acc2, f64v1, al_wrap((steps - 1)))
    }
}

/// Build expected value-token map (`AIR-VID -> expected-token`) across all parameters and AIR-L blocks `blks`.
// local
fn xav_t2_build_air_tokens(params: Val, blks: Val) -> Val {
    let (bparams, jmap) = xav_t2_air_collect_jumps(blks, HashMap::new(), HashMap::new());
    let (entry, bmap) = xav_t2_air_bmap(blks, HashMap::new(), None);
    let hdirty = xav_t2_air_dirty_fix(blks, HashMap::new(), al_wrap((2 + xav_list_len(blks))));
    let in_ccnt = xav_t2_air_ccnt_fix(blks);
    let in_us = xav_t2_air_us_fix(entry, bmap, xav_t2_air_term_succs);
    let f64v0 = xav_t2_air_f64_params(params, HashMap::new());
    xav_t2_air_tok_fix(blks, entry, bmap, bparams, jmap, hdirty, in_ccnt, in_us, xav_t2_air_tok_params(params, HashMap::new()), f64v0, 6)
}

/// Seed expected token map with `"param:<pnm>"` for every function parameter.
// local
fn xav_t2_air_tok_params(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else {
        let p = head(ps);
        let pnm = (if pairp(p) { xav_air_id(head(p)) } else { "" });
        xav_t2_air_tok_params(tail(ps), (if (pnm.len() > 0) { map_put(acc, pnm, concat("param:", pnm)) } else { acc }))
    }
}

/// True when AIR-L operation `op` / `rhs` may write mutable heap memory (invalidating subsequent `l.load` tokens).
// local
fn xav_t2_air_heap_write_p(op: String, rhs: Val) -> bool {
    if (al_truthy(&(xav_str_starts_with_p(op, "l.store"))) ||
        al_truthy(&(xav_str_starts_with_p(op, "l.atomic"))) ||
        (op == "call") ||
        (op == "call.dir") ||
        (op == "l.call.dir") ||
        (op == "call.clo") ||
        (op == "call.ind")) {
        true
    } else if ((op == "call.rt") && pairp(rhs) && (xav_list_len(rhs) >= 2)) {
        let cn = xav_t2_air_call_name(nth(1, rhs));
        (!((cn == "rt_f64_unbox") || (cn == "rt_w1d_vec_writable")))
    } else {
        None
    }
}

/// Walk AIR-L blocks `blks` recording expected tokens for constants, copies, refinements, FP ops, conversions & calls
/// using each block's CFG-computed entry call-ordinal map (`in-ccnt`), clean phi-epoch (`in-pc`), and single-site (`in-us`).
// local
fn xav_t2_air_tok_blks(blks: Val, hdirty: Val, in_ccnt: Val, in_pc: Val, in_us: Val, acc: Val, f64v: Val) -> Val {
    if (!pairp(blks)) {
        vec![acc, f64v]
    } else {
        let blk = head(blks);
        if (!(pairp(blk) && (xav_air_id(head(blk)) == "block") && (xav_list_len(blk) >= 4))) {
            xav_t2_air_tok_blks(tail(blks), hdirty, in_ccnt, in_pc, in_us, acc, f64v)
        } else {
            let bnm = xav_air_id(nth(1, blk));
            let f64v0 = xav_t2_air_f64_params(nth(2, blk), f64v);
            let body = xav_t2_air_blk_body(blk);
            let cc0 = al_map_get_or(in_ccnt, bnm, None);
            let pc0 = al_map_get_or(in_pc, bnm, HashMap::new());
            let us0 = al_map_get_or(in_us, bnm, HashMap::new());
            let r = xav_t2_air_tok_body(body, bnm, 0, acc, cc0, f64v0, (!hdirty.contains_key(bnm)), pc0, us0);
            xav_t2_air_tok_blks(tail(blks), hdirty, in_ccnt, in_pc, in_us, nth(0, r), nth(2, r))
        }
    }
}

/// Extract callee name string from AIR-L direct call operand `(sym NAME)` or bare symbol/string, or nil.
// local
fn xav_t2_air_call_name(op: Val) -> Val {
    if (pairp(op) && (xav_list_len(op) >= 2) && (xav_air_id(head(op)) == "sym")) {
        xav_air_id(nth(1, op))
    } else if (!pairp(op)) {
        xav_air_id(op)
    } else {
        None
    }
}

/// True when `l.load` form `rhs` is an immutable boxed-f64 payload load `(l.load (type f64) X (i 3))` with `X` in `f64v`.
// local
fn xav_t2_air_f64_unbox_load_p(rhs: Val, f64v: Val) -> bool {
    (
        (xav_list_len(rhs) >= 4) &&
        (
            pairp(nth(3, rhs)) &&
            (
                (xav_air_id(head(nth(3, rhs))) == "i") &&
                (
                    (nth(1, nth(3, rhs)) == 3) &&
                    (
                        pairp(nth(1, rhs)) &&
                        (
                            (xav_list_len(nth(1, rhs)) >= 2) &&
                            (
                                (xav_air_id(head(nth(1, rhs))) == "type") &&
                                (
                                    (xav_air_id(nth(1, nth(1, rhs))) == "f64") &&
                                    ((!(pairp(nth(2, rhs)))) && f64v.contains_key(xav_air_id(nth(2, rhs))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Record expected tokens for one AIR-L block body `forms`, tracking path-sensitive per-callee call ordinals in `ccnt`
/// (or `nil` if unreachable), boxed-f64 value IDs in `f64v`, `hclean`, per-phi clean epoch `pc`, and single-site map `us`.
// local
fn xav_t2_air_tok_body(forms: Val, bnm: String, si: i64, acc: Val, ccnt: Val, f64v: Val, hclean: bool, pc: Val, us: Val) -> Val {
    if (!pairp(forms)) {
        vec![acc, ccnt, f64v, hclean]
    } else {
        let f = head(forms);
        let is_eq = (
            pairp(f) &&
            (
                (xav_air_id(head(f)) == "=") &&
                ((xav_list_len(f) >= 3) && (pairp(nth(1, f)) && (!(pairp(head(nth(1, f)))))))
            )
        );
        if (!al_truthy(&(is_eq))) {
            let fop = (if pairp(f) { xav_air_id(head(f)) } else { "" });
            let hw = (if stringp(fop) { xav_t2_air_heap_write_p(fop, f) } else { None });
            let hc1 = (if al_truthy(&(hw)) { None } else { hclean });
            let pc1 = (if al_truthy(&(hw)) { HashMap::new() } else { pc });
            let cn0 = if (((fop == "call") || (fop == "call.dir") || (fop == "l.call.dir")) && (xav_list_len(f) >= 2)) {
                xav_t2_air_call_name(nth(1, f))
            } else {
                None
            };
            let cc1 = if ((!ccnt.is_none()) && stringp(cn0) && (cn0.len() > 0)) {
                {
                    let k = (if ccnt.contains_key(cn0) { ccnt.get(cn0) } else { 0 });
                    map_put(ccnt, cn0, (if al_truthy(&(fixnump(k))) { al_wrap((k + 1)) } else { "?" }))
                }
            } else {
                ccnt
            };
            let us1 = if (stringp(cn0) && (cn0.len() > 0)) {
                {
                    let sid = concat(bnm, ":", si.to_string());
                    let pv = al_map_get_or(us, cn0, None);
                    map_put(us, cn0, (if pv.is_none() { sid } else { (if (pv == sid) { sid } else { "!" }) }))
                }
            } else {
                us
            };
            xav_t2_air_tok_body(tail(forms), bnm, al_wrap((si + 1)), acc, cc1, f64v, hc1, pc1, us1)
        } else {
            let vid = xav_air_id(head(nth(1, f)));
            let rhs = nth(2, f);
            let op = (if pairp(rhs) { xav_air_id(head(rhs)) } else { "" });
            let n = (if pairp(rhs) { xav_list_len(rhs) } else { 0 });
            let hw = (if stringp(op) { xav_t2_air_heap_write_p(op, rhs) } else { None });
            let hc1 = (if al_truthy(&(hw)) { None } else { hclean });
            let pc1 = (if al_truthy(&(hw)) { HashMap::new() } else { pc });
            let is_f64b = if (op == "h.f64.box") {
                true
            } else {
                al_or(
                    xav_t2_has_f64_kind_p(tail(tail(f))),
                    || (
                        ((op == "l.copy") || (op == "h.refine")) &&
                        ((n >= 2) && ((!(pairp(nth(1, rhs)))) && f64v.contains_key(xav_air_id(nth(1, rhs)))))
                    )
                )
            };
            let f64v1 = (if al_truthy(&(is_f64b)) { map_put(f64v, vid, true) } else { f64v });
            if (((op == "call") || (op == "call.dir") || (op == "l.call.dir")) && (n >= 2)) {
                let cname = xav_t2_air_call_name(nth(1, rhs));
                let sid = concat(bnm, ":", si.to_string());
                let pv = (if (stringp(cname) && (cname.len() > 0)) { al_map_get_or(us, cname, None) } else { None });
                let nu = (if pv.is_none() { sid } else { (if (pv == sid) { sid } else { "!" }) });
                let us1 = (if (stringp(cname) && (cname.len() > 0)) { map_put(us, cname, nu) } else { us });
                if (stringp(cname) && (cname.len() > 0) && (!ccnt.is_none())) {
                    let k = (if ccnt.contains_key(cname) { ccnt.get(cname) } else { 0 });
                    if al_truthy(&(fixnump(k))) {
                        let tok = concat("call:", cname, "#", k.to_string());
                        xav_t2_air_tok_body(tail(forms), bnm, al_wrap((si + 1)), map_put(acc, vid, tok), map_put(ccnt, cname, al_wrap((k + 1))), f64v1, None, HashMap::new(), us1)
                    } else {
                        let acc1 = (if (nu == sid) { map_put(acc, vid, concat("call:", cname, "#0")) } else { acc });
                        xav_t2_air_tok_body(tail(forms), bnm, al_wrap((si + 1)), acc1, map_put(ccnt, cname, "?"), f64v1, None, HashMap::new(), us1)
                    }
                } else {
                    xav_t2_air_tok_body(tail(forms), bnm, al_wrap((si + 1)), acc, ccnt, f64v1, None, HashMap::new(), us1)
                }
            } else {
                let tok = (if ((op == "l.bitcast") && (n >= 3)) { xav_t2_air_op_tok(nth(2, rhs), acc) } else { (if (((op == "l.const.i64") || (op == "l.const") || (op == "l.const.f64")) &&
                    (n >= 2) &&
                    pairp(nth(1, rhs)) &&
                    (xav_air_id(head(nth(1, rhs))) == "i") &&
                    numberp(nth(1, nth(1, rhs)))) { concat("imm:", (nth(1, nth(1, rhs))).to_string()) } else { (if ((op == "h.const") &&
                    (n >= 2) &&
                    pairp(nth(1, rhs)) &&
                    (xav_air_id(head(nth(1, rhs))) == "i") &&
                    al_truthy(&(fixnump(nth(1, nth(1, rhs)))))) { concat("imm:", (al_wrap((nth(1, nth(1, rhs)) << 3))).to_string()) } else { (if (((op == "l.copy") || (op == "h.refine") || (op == "l.bits.f64") || (op == "l.f64.bits")) &&
                    (n >= 2)) { xav_t2_air_op_tok(nth(1, rhs), acc) } else { (if (((op == "l.fadd") ||
                        (op == "l.fsub") ||
                        (op == "l.fmul") ||
                        (op == "l.fdiv") ||
                        (op == "l.fmin") ||
                        (op == "l.fmax")) &&
                    (n >= 3)) { {
                    let ta = xav_t2_air_op_tok(nth(1, rhs), acc);
                    let tb = xav_t2_air_op_tok(nth(2, rhs), acc);
                    if (stringp(ta) && stringp(tb)) {
                        xav_t2_bin_tok((&op[2..op.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ta, tb)
                    } else {
                        None
                    }
                } } else { (if ((op == "l.fneg") && (n >= 2)) { {
                    let ta = xav_t2_air_op_tok(nth(1, rhs), acc);
                    if stringp(ta) {
                        concat("(fneg ", ta, ")")
                    } else {
                        None
                    }
                } } else { (if (((op == "l.fsqrt") || (op == "l.ffloor") || (op == "l.fceil") || (op == "l.ftrunc")) &&
                    (n >= 2)) { {
                    let ta = xav_t2_air_op_tok(nth(1, rhs), acc);
                    let tag = (if (op == "l.fsqrt") { "(fsqrt " } else { (if (op == "l.ffloor") { "(ffloor " } else { (if (op == "l.fceil") { "(fceil " } else { "(ftrunc " }) }) });
                    if stringp(ta) {
                        concat(tag, ta, ")")
                    } else {
                        None
                    }
                } } else { (if (((op == "l.cvt.f64.i64") || (op == "l.i64.to.f64")) && (n >= 2)) { {
                    let ta = xav_t2_air_op_tok(nth(1, rhs), acc);
                    if stringp(ta) {
                        concat("(i2f ", ta, ")")
                    } else {
                        None
                    }
                } } else { (if (op == "l.clo.self") { "clo:self" } else { (if ((op == "h.f64.unbox") && (n >= 2)) { {
                    let ta = xav_t2_air_op_tok(nth(1, rhs), acc);
                    if stringp(ta) {
                        concat("(load ", ta, " 3)")
                    } else {
                        None
                    }
                } } else { (if ((op == "call.rt") && (n >= 3) && (xav_t2_air_call_name(nth(1, rhs)) == "rt_f64_unbox")) { {
                    let ta = xav_t2_air_op_tok(nth(2, rhs), acc);
                    if stringp(ta) {
                        concat("(load ", ta, " 3)")
                    } else {
                        None
                    }
                } } else { (if ((op == "l.load") &&
                    (n >= 4) &&
                    pairp(nth(3, rhs)) &&
                    (xav_air_id(head(nth(3, rhs))) == "i") &&
                    al_truthy(&(fixnump(nth(1, nth(3, rhs)))))) { {
                    let ta = xav_t2_air_op_tok(nth(2, rhs), acc);
                    if (stringp(ta) &&
                        (al_truthy(&(hclean)) ||
                            al_truthy(&(xav_t2_air_f64_unbox_load_p(rhs, f64v1))) ||
                            pc.contains_key(ta))) {
                        concat("(load ", ta, " ", (nth(1, nth(3, rhs))).to_string(), ")")
                    } else {
                        None
                    }
                } } else { (if (((op == "l.cvt.f64.f32") || (op == "l.f32.to.f64")) && (n >= 2)) { {
                    let ta = xav_t2_air_op_tok(nth(1, rhs), acc);
                    if stringp(ta) {
                        concat("(f32tof64 ", ta, ")")
                    } else {
                        None
                    }
                } } else { None }) }) }) }) }) }) }) }) }) }) }) }) });
                xav_t2_air_tok_body(tail(forms), bnm, al_wrap((si + 1)), (if stringp(tok) { map_put(acc, vid, tok) } else { acc }), ccnt, f64v1, hc1, pc1, us)
            }
        }
    }
}

/// Parse `(rodata (LBL BITS) ...)` rows into a `lbl -> str(bits)` map.
// local
fn xav_t2_parse_rodata_rows(rows: Val, acc: Val) -> Val {
    if (!pairp(rows)) {
        acc
    } else {
        let r = head(rows);
        xav_t2_parse_rodata_rows(tail(rows), if (pairp(r) && (xav_list_len(r) == 2) && stringp(nth(0, r)) && numberp(nth(1, r))) {
            map_put(acc, nth(0, r), (nth(1, r)).to_string())
        } else {
            acc
        })
    }
}

/// Extract optional `lbl -> str(bits)` rodata constant pool map from `(ev 1 ... (rodata ...) ...)`.
// local
fn xav_t2_rodata_map(ev: Val) -> Val {
    let ro = xav_t2_find_ev_sec(ev, "rodata");
    if pairp(ro) {
        xav_t2_parse_rodata_rows(tail(ro), HashMap::new())
    } else {
        HashMap::new()
    }
}

/// True when observed MIR token `tok` exactly equals expected AIR-L token `exp-tok` (fail-closed, no wildcards).
// local
fn xav_t2_tok_match_p(tok: Val, exp_tok: String) -> bool {
    (stringp(tok) && (tok == exp_tok))
}

/// Invalidate every register in `[0, nreg)` whose bit is set in `mask` to fresh token `tok` under prefix `pfx`.
// local
fn xav_t2_inval_mask(mask: i64, r: i64, nreg: i64, pfx: String, tok: String, tmap: Val) -> Val {
    if ((mask == 0) || (r >= nreg)) {
        tmap
    } else if (!((mask & 1) == 0)) {
        xav_t2_inval_mask((mask >> 1), al_wrap((r + 1)), nreg, pfx, tok, map_put(tmap, concat(pfx, r.to_string()), tok))
    } else {
        xav_t2_inval_mask((mask >> 1), al_wrap((r + 1)), nreg, pfx, tok, tmap)
    }
}

/// True when x86-64 MIR opcode `op` writes neither GPRs nor XMMs (stores, branches, compares, fences, nops).
// local
fn xav_t2_x64_nowrite_op_p(op: Val) -> bool {
    if al_truthy(&(fixnump(op))) {
        {
            match op {
                0 | 3 | 5 | 6 | 7 | 8 | 9 | 10 | 13 | 17 | 18 | 20 | 21 | 22 | 28 | 39 | 41 | 43 | 45 | 46 | 47 | 48 | 49 | 50 | 51 | 59 | 60 | 71 | 75 | 91 | 96 | 98 | 105 | 107 | 115 | 122 | 128 | 136 | 142 | 144 | 150 | 151 | 178 | 186 | 188 | 190 | 191 | 211 | 248 | 267 => {
                    true
                }
                _ => {
                    None
                }
            }
        }
    } else {
        None
    }
}

/// Fallback x86-64 token invalidation using exact `xav-amir-rw-masks` (fails closed on unknown opcodes by invalidating
/// both `g:dst` and `f:dst`).
// local
fn xav_t2_step_tok_x64_default(ins: Val, idx: i64, tmap: Val) -> Val {
    let (_rm, wm, _xr, xw) = xav_amir_rw_masks(ins);
    let tok = concat("inst:", idx.to_string());
    if ((!(wm == 0)) || (!(xw == 0))) {
        xav_t2_inval_mask(xw, 0, 16, "f:", tok, xav_t2_inval_mask(wm, 0, 16, "g:", tok, tmap))
    } else if ((!al_truthy(&(xav_t2_x64_nowrite_op_p(head(ins))))) &&
        (xav_list_len(ins) >= 2) &&
        al_truthy(&(fixnump(nth(1, ins))))) {
        let d = (nth(1, ins)).to_string();
        map_put(map_put(tmap, concat("g:", d), tok), concat("f:", d), tok)
    } else {
        tmap
    }
}

/// Resolve x86-64 base register `base` (`5`=rbp, `4`=rsp via `"sp"`, or `g:base` `"fp:D"`) to its fp-relative offset,
/// or `nil` when unknown.
// local
fn xav_t2_x64_base_fp_off(base: i64, tmap: Val) -> Val {
    if (base == 5) {
        0
    } else if (base == 4) {
        if tmap.contains_key("sp") {
            xav_t2_parse_fp_off(tmap.get("sp"))
        } else {
            None
        }
    } else {
        let bk = concat("g:", base.to_string());
        if tmap.contains_key(bk) {
            xav_t2_parse_fp_off(tmap.get(bk))
        } else {
            None
        }
    }
}

/// True when `tok` provably names a heap/rodata object disjoint from the current stack frame (`param:*`, `call:*`,
/// `rtcall:*`, `(load ...)`, `rodata:*`, or `clo:self`).
// local
fn xav_t2_heap_base_tok_p(tok: Val) -> bool {
    if stringp(tok) {
        al_or(
            xav_str_starts_with_p(tok, "param:"),
            || al_or(
                xav_str_starts_with_p(tok, "call:"),
                || al_or(
                    xav_str_starts_with_p(tok, "rtcall:"),
                    || al_or(
                        xav_str_starts_with_p(tok, "(load "),
                        || al_or(
                            xav_str_starts_with_p(tok, "(phi "),
                            || al_or(xav_str_starts_with_p(tok, "rodata:"), || (tok == "clo:self"))
                        )
                    )
                )
            )
        )
    } else {
        None
    }
}

/// True when `tok` is a fresh in-function runtime `rtcall:rt_alloc*#k` box-initialization base token.
// local
fn xav_t2_fresh_alloc_tok_p(tok: Val) -> bool {
    (if stringp(tok) { xav_str_starts_with_p(tok, "rtcall:rt_alloc") } else { None })
}

/// Parse `"tc:off:DISP"` token into integer `DISP`, or return `nil`.
// local
fn xav_t2_parse_tc_off(tok: Val) -> Val {
    if (stringp(tok) && (tok.len() > 7) && al_truthy(&(string_eq_at(tok, 0, "tc:off:")))) {
        ((&tok[7..tok.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) as i64)
    } else {
        None
    }
}

/// Parse `"imm:N"` token into bounded fixnum `N` (`|N| <= 1<<30`) for pointer arithmetic, or return `nil`.
// local
fn xav_t2_parse_imm_fx(tok: Val) -> Val {
    if (stringp(tok) && (tok.len() > 4) && al_truthy(&(string_eq_at(tok, 0, "imm:")))) {
        let v = string_to_number((&tok[4..tok.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if (al_truthy(&(fixnump(v))) && (v >= -1073741824) && (v <= 1073741824)) {
            v
        } else {
            None
        }
    } else {
        None
    }
}

/// Advance a TC catch-stack (`"tc:catch"`) or TC offset (`"tc:off:D"`) token by `delta`, promoting offsets `>= 8704`
/// into `"tc:catch"`, or return `nil`.
// local
fn xav_t2_tc_add(tok: Val, delta: i64) -> Val {
    if ((tok == "tc:catch") && (delta >= 0)) {
        "tc:catch"
    } else {
        let d = xav_t2_parse_tc_off(tok);
        if (!al_truthy(&(fixnump(d)))) {
            None
        } else {
            let no = al_wrap((d + delta));
            if (no >= 8704) {
                "tc:catch"
            } else if (no >= 0) {
                concat("tc:off:", no.to_string())
            } else {
                None
            }
        }
    }
}

/// Step x86-64 `add`/`sub reg, imm` (`11`/`12`): track `rsp` fp-offset, carry `fp:D±imm` on frame-derived GPRs,
/// advance `tc:off:D`/`tc:catch`, and drop frame spills on `rbp` writes.
// local
fn xav_t2_x64_step_addsub(op: i64, dst: i64, imm: i64, idx: i64, tmap: Val) -> Val {
    let delta = (if (op == 12) { al_wrap((0 - imm)) } else { imm });
    if (dst == 4) {
        let so = (if tmap.contains_key("sp") { xav_t2_parse_fp_off(tmap.get("sp")) } else { None });
        if al_truthy(&(fixnump(so))) {
            map_put(tmap, "sp", concat("fp:", (al_wrap((so + delta))).to_string()))
        } else {
            tmap
        }
    } else if (dst == 5) {
        xav_t2_drop_all_mem(map_keys(tmap), map_del(map_put(tmap, "g:5", concat("inst:", idx.to_string())), "sp"))
    } else {
        let dk = concat("g:", dst.to_string());
        let cur = al_map_get_or(tmap, dk, None);
        let boff = xav_t2_parse_fp_off(cur);
        let tc1 = xav_t2_tc_add(cur, delta);
        if al_truthy(&(fixnump(boff))) {
            map_put(tmap, dk, concat("fp:", (al_wrap((boff + delta))).to_string()))
        } else if stringp(tc1) {
            map_put(tmap, dk, tc1)
        } else {
            map_put(tmap, dk, concat("inst:", idx.to_string()))
        }
    }
}

/// Step x86-64 memory store `ins` classified by `xav-amir-mem-info`: preserve `m:*` ONLY on proven frame offsets
/// (invalidating overlaps & recording 8-byte `mov`/`movsd`), proven TC catch-stack slots (`"tc:catch"`), or provably
/// heap bases (`xav-t2-heap-base-tok-p`, clearing `"hclean"`); any unknown/SIB/non-heap base drops ALL `m:*` & `hclean`.
// local
fn xav_t2_step_store_x64(ins: Val, idx: i64, mkind: i64, base: i64, disp: i64, width: i64, tmap: Val) -> Val {
    let op = head(ins);
    let boff = (if (mkind == 7) { None } else { xav_t2_x64_base_fp_off(base, tmap) });
    let bt = (if (mkind == 7) { None } else { al_map_get_or(tmap, concat("g:", base.to_string()), None) });
    let t1 = (if (bt == "tc:catch") { xav_t2_drop_all_tc(map_keys(tmap), tmap) } else { (if al_truthy(&(fixnump(boff))) { {
        let lo = al_wrap((boff + disp));
        let hi = al_wrap((lo + (if (width > 0) { width } else { 8 })));
        let td = xav_t2_drop_mem_overlap(map_keys(tmap), lo, hi, tmap);
        if ((op == 3) && (width == 8) && (xav_list_len(ins) >= 4) && al_truthy(&(fixnump(nth(3, ins))))) {
            let sk = concat("g:", (nth(3, ins)).to_string());
            map_put(td, concat("m:", lo.to_string()), (if tmap.contains_key(sk) { tmap.get(sk) } else { concat("inst:", idx.to_string()) }))
        } else if ((op == 96) && (width == 8) && (xav_list_len(ins) >= 4) && al_truthy(&(fixnump(nth(3, ins))))) {
            let sk = concat("f:", (nth(3, ins)).to_string());
            map_put(td, concat("m:", lo.to_string()), (if tmap.contains_key(sk) { tmap.get(sk) } else { concat("inst:", idx.to_string()) }))
        } else if ((op == 142) &&
            (width == 8) &&
            (xav_list_len(ins) >= 4) &&
            al_truthy(&(fixnump(nth(3, ins)))) &&
            (nth(3, ins) >= -2147483648) &&
            (nth(3, ins) <= 2147483647)) {
            map_put(td, concat("m:", lo.to_string()), concat("imm:", (nth(3, ins)).to_string()))
        } else {
            td
        }
    } } else { (if ((!(mkind == 7)) && ((base == 4) || (base == 5))) { xav_t2_drop_all_mem(map_keys(tmap), tmap) } else { (if ((!(mkind == 7)) && al_truthy(&(xav_t2_heap_base_tok_p(bt)))) { {
        let t0 = xav_t2_drop_hclean(tmap);
        let ov = ((width <= 0) || ((disp < 11) && (3 < al_wrap((disp + width)))));
        if (al_truthy(&(ov)) && (!al_truthy(&(xav_t2_fresh_alloc_tok_p(bt))))) {
            map_del(t0, "f64clean")
        } else {
            t0
        }
    } } else { xav_t2_drop_all_mem(map_keys(tmap), map_del(xav_t2_drop_hclean(tmap), "f64clean")) }) }) }) });
    if (mkind == 4) {
        xav_t2_step_tok_x64_default(ins, idx, t1)
    } else {
        t1
    }
}

/// Advance value-token map `tmap` across one x86-64 MIR instruction `ins` at `idx` using exact opcode semantics from
/// `xa_irv_mir.aln` / `xa_irv_dataflow.aln`, rodata map `rmap`, proven frame `pro-sp`, and `lbl-to-air`.
// local
fn xav_t2_step_tok_x64(ins: Val, idx: i64, rmap: Val, pro_sp: Val, lbl_to_air: Val, tmap: Val) -> Val {
    if (!pairp(ins)) {
        tmap
    } else {
        let op = head(ins);
        if (op == 0) {
            tmap
        } else if ((op == 9) || (op == 59)) {
            let tgt = (if ((op == 9) && pairp(tail(ins)) && stringp(nth(1, ins))) { nth(1, ins) } else { None });
            xav_t2_step_call_tok("x64", tgt, lbl_to_air, idx, tmap)
        } else if (((op == 71) || (op == 150)) && (xav_list_len(ins) >= 3) && al_truthy(&(fixnump(nth(1, ins))))) {
            xav_t2_drop_tc_overlap(map_keys(tmap), nth(1, ins), al_wrap((nth(1, ins) + 8)), tmap)
        } else if (ins == vec![1, 5, 4]) {
            map_put(map_put(tmap, "sp", "fp:0"), "g:5", "fp:0")
        } else if ((op == 1) &&
            (xav_list_len(ins) >= 3) &&
            (nth(1, ins) == 4) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let boff = xav_t2_x64_base_fp_off(nth(2, ins), tmap);
            if al_truthy(&(fixnump(boff))) {
                map_put(tmap, "sp", concat("fp:", boff.to_string()))
            } else {
                map_del(tmap, "sp")
            }
        } else if ((op == 1) && (xav_list_len(ins) >= 3) && (nth(1, ins) == 5)) {
            xav_t2_drop_all_mem(map_keys(tmap), map_del(map_put(tmap, "g:5", concat("inst:", idx.to_string())), "sp"))
        } else if (((op == 12) || (op == 11)) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            xav_t2_x64_step_addsub(op, nth(1, ins), nth(2, ins), idx, tmap)
        } else if ((op == 18) || (op == 20)) {
            let so = (if tmap.contains_key("sp") { xav_t2_parse_fp_off(tmap.get("sp")) } else { None });
            if al_truthy(&(fixnump(so))) {
                let ns = al_wrap((so - 8));
                map_put(xav_t2_drop_mem_overlap(map_keys(tmap), ns, so, tmap), "sp", concat("fp:", ns.to_string()))
            } else {
                xav_t2_drop_all_mem(map_keys(tmap), tmap)
            }
        } else if ((op == 19) && (xav_list_len(ins) >= 2) && al_truthy(&(fixnump(nth(1, ins))))) {
            let dst = nth(1, ins);
            let so = (if tmap.contains_key("sp") { xav_t2_parse_fp_off(tmap.get("sp")) } else { None });
            let t1 = (if (dst == 5) { xav_t2_drop_all_mem(map_keys(tmap), map_del(tmap, "sp")) } else { (if al_truthy(&(fixnump(so))) { map_put(tmap, "sp", concat("fp:", (al_wrap((so + 8))).to_string())) } else { tmap }) });
            map_put(t1, concat("g:", dst.to_string()), concat("inst:", idx.to_string()))
        } else if ((op == 54) || (op == 55) || (op == 243) || (op == 244)) {
            xav_t2_step_tok_x64_default(ins, idx, xav_t2_drop_all_mem(map_keys(tmap), map_del(xav_t2_drop_hclean(tmap), "f64clean")))
        } else if ((op == 4) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            numberp(nth(2, ins))) {
            map_put(tmap, concat("g:", (nth(1, ins)).to_string()), concat("imm:", (nth(2, ins)).to_string()))
        } else if (((op == 24) || (op == 27) || (op == 163)) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            (nth(1, ins) == nth(2, ins))) {
            map_put(tmap, concat("g:", (nth(1, ins)).to_string()), "imm:0")
        } else if ((op == 168) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            (nth(1, ins) == nth(2, ins))) {
            map_put(tmap, concat("f:", (nth(1, ins)).to_string()), "imm:0")
        } else if ((op == 113) &&
            (xav_list_len(ins) >= 4) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            (nth(2, ins) == nth(3, ins))) {
            map_put(tmap, concat("f:", (nth(1, ins)).to_string()), "imm:0")
        } else if ((op == 180) && (xav_list_len(ins) >= 3) && al_truthy(&(fixnump(nth(1, ins))))) {
            let lbl = xav_t2_lbl_str(nth(2, ins));
            map_put(tmap, concat("f:", (nth(1, ins)).to_string()), (if rmap.contains_key(lbl) { concat("imm:", rmap.get(lbl)) } else { concat("rodata:", lbl) }))
        } else if ((op == 14) &&
            (xav_list_len(ins) >= 4) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins)))) &&
            al_truthy(&(fixnump(nth(3, ins))))) {
            let boff = xav_t2_x64_base_fp_off(nth(2, ins), tmap);
            let tc1 = xav_t2_tc_add(al_map_get_or(tmap, concat("g:", (nth(2, ins)).to_string()), None), nth(3, ins));
            map_put(tmap, concat("g:", (nth(1, ins)).to_string()), (if al_truthy(&(fixnump(boff))) { concat("fp:", (al_wrap((boff + nth(3, ins)))).to_string()) } else { (if stringp(tc1) { tc1 } else { concat("inst:", idx.to_string()) }) }))
        } else if ((op == 1) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let sr = nth(2, ins);
            let dk = concat("g:", (nth(1, ins)).to_string());
            if (sr == 5) {
                map_put(tmap, dk, "fp:0")
            } else if (sr == 4) {
                map_put(tmap, dk, (if tmap.contains_key("sp") { tmap.get("sp") } else { concat("inst:", idx.to_string()) }))
            } else {
                let sk = concat("g:", sr.to_string());
                map_put(tmap, dk, (if tmap.contains_key(sk) { tmap.get(sk) } else { concat("inst:", idx.to_string()) }))
            }
        } else if (((op == 94) || (op == 152)) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let sk = concat("f:", (nth(2, ins)).to_string());
            let dk = concat("f:", (nth(1, ins)).to_string());
            map_put(tmap, dk, (if tmap.contains_key(sk) { tmap.get(sk) } else { concat("inst:", idx.to_string()) }))
        } else if (al_truthy(&(fixnump(op))) &&
            (((op >= 86) && (op <= 89)) || (op == 184) || (op == 185)) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let dk = concat("f:", (nth(1, ins)).to_string());
            let sk = concat("f:", (nth(2, ins)).to_string());
            let ta = (if tmap.contains_key(dk) { tmap.get(dk) } else { None });
            let tb = (if tmap.contains_key(sk) { tmap.get(sk) } else { None });
            let bop = (if (op == 86) { "fadd" } else { (if (op == 87) { "fsub" } else { (if (op == 88) { "fmul" } else { (if (op == 89) { "fdiv" } else { (if (op == 184) { "fmin" } else { "fmax" }) }) }) }) });
            map_put(tmap, dk, if (stringp(ta) && stringp(tb)) {
                xav_t2_bin_tok(bop, ta, tb)
            } else {
                concat("inst:", idx.to_string())
            })
        } else if (((op == 90) ||
                ((op == 262) &&
                    (xav_list_len(ins) >= 4) &&
                    al_truthy(&(fixnump(nth(3, ins)))) &&
                    (nth(3, ins) >= 9) &&
                    (nth(3, ins) <= 11))) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let dk = concat("f:", (nth(1, ins)).to_string());
            let sk = concat("f:", (nth(2, ins)).to_string());
            let ta = (if tmap.contains_key(sk) { tmap.get(sk) } else { None });
            let tag = (if (op == 90) { "(fsqrt " } else { (if (nth(3, ins) == 9) { "(ffloor " } else { (if (nth(3, ins) == 10) { "(fceil " } else { "(ftrunc " }) }) });
            map_put(tmap, dk, (if stringp(ta) { concat(tag, ta, ")") } else { concat("inst:", idx.to_string()) }))
        } else if (((op == 92) || (op == 116)) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let dk = concat("f:", (nth(1, ins)).to_string());
            let sk = concat((if (op == 92) { "g:" } else { "f:" }), (nth(2, ins)).to_string());
            let ta = (if tmap.contains_key(sk) { tmap.get(sk) } else { None });
            let tag = (if (op == 92) { "(i2f " } else { "(f32tof64 " });
            map_put(tmap, dk, (if stringp(ta) { concat(tag, ta, ")") } else { concat("inst:", idx.to_string()) }))
        } else if (((op == 79) || (op == 259)) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let sk = concat("g:", (nth(2, ins)).to_string());
            let dk = concat("f:", (nth(1, ins)).to_string());
            map_put(tmap, dk, (if tmap.contains_key(sk) { tmap.get(sk) } else { concat("inst:", idx.to_string()) }))
        } else if (((op == 80) || (op == 260)) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let sk = concat("f:", (nth(2, ins)).to_string());
            let dk = concat("g:", (nth(1, ins)).to_string());
            map_put(tmap, dk, (if tmap.contains_key(sk) { tmap.get(sk) } else { concat("inst:", idx.to_string()) }))
        } else if ((op == 70) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let off = nth(2, ins);
            let tk = concat("tc:", (nth(2, ins)).to_string());
            let dk = concat("g:", (nth(1, ins)).to_string());
            map_put(tmap, dk, (if tmap.contains_key(tk) { tmap.get(tk) } else { (if (off == 208) { "tc:catch" } else { (if (off == 0) { "tc:off:0" } else { concat("inst:", idx.to_string()) }) }) }))
        } else if (((op == 2) || (op == 95)) &&
            (xav_list_len(ins) >= 4) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins)))) &&
            al_truthy(&(fixnump(nth(3, ins))))) {
            let boff = xav_t2_x64_base_fp_off(nth(2, ins), tmap);
            let bk = concat("g:", (nth(2, ins)).to_string());
            let bt = (if tmap.contains_key(bk) { tmap.get(bk) } else { None });
            let dk = concat((if (op == 95) { "f:" } else { "g:" }), (nth(1, ins)).to_string());
            if al_truthy(&(fixnump(boff))) {
                let mk = concat("m:", (al_wrap((boff + nth(3, ins)))).to_string());
                map_put(tmap, dk, (if tmap.contains_key(mk) { tmap.get(mk) } else { concat("inst:", idx.to_string()) }))
            } else if (al_truthy(&(xav_t2_heap_base_tok_p(bt))) &&
                (tmap.contains_key("hclean") ||
                    ((nth(3, ins) == 3) && tmap.contains_key("f64clean")) ||
                    tmap.contains_key(concat("pc:", bt)))) {
                map_put(tmap, dk, concat("(load ", bt, " ", (nth(3, ins)).to_string(), ")"))
            } else {
                map_put(tmap, dk, concat("inst:", idx.to_string()))
            }
        } else {
            let (mkind, base, disp, width) = xav_amir_mem_info(ins);
            if ((mkind == 3) || (mkind == 4) || (mkind == 5) || (mkind == 7)) {
                xav_t2_step_store_x64(ins, idx, mkind, base, disp, width, tmap)
            } else {
                xav_t2_step_tok_x64_default(ins, idx, tmap)
            }
        }
    }
}

/// Power-of-two multiplier for AArch64 16-bit lane shift `sh` (`0..3` or `0/16/32/48`), or `0` if invalid.
// local
fn xav_t2_u16_mult(sh: i64) -> Val {
    if (sh == 0) {
        1
    } else if ((sh == 1) || (sh == 16)) {
        65536
    } else if ((sh == 2) || (sh == 32)) {
        4294967296
    } else if ((sh == 3) || (sh == 48)) {
        281474976710656
    } else {
        0
    }
}

/// Shift unsigned 16-bit immediate `imm` left by `sh` (AArch64 hw `0..3` or bit-shift `0/16/32/48`) as full 64-bit integer.
// local
fn xav_t2_u16_shift(imm: i64, sh: i64) -> Val {
    ((imm & 65535) * xav_t2_u16_mult(sh))
}

/// Replace the 16-bit lane at shift `sh` of unsigned 64-bit integer `ov` with `(imm & 0xffff)` (AArch64 `movk`).
// local
fn xav_t2_u16_insert(ov: Val, imm: i64, sh: i64) -> Val {
    let m = xav_t2_u16_mult(sh);
    if (m == 0) {
        None
    } else {
        let old_lane = al_mod(al_div(ov, m), 65536);
        ((ov - (old_lane * m)) + ((imm & 65535) * m))
    }
}

/// Format unsigned 64-bit integer `u` as signed two's-complement decimal string matching AIR-L `(i N)`.
// local
fn xav_t2_u64_sstr(u: Val) -> String {
    (if (u >= 9223372036854775808i128) { (u - 18446744073709551616i128) } else { u }).to_string()
}

/// True when AArch64 MIR opcode `op` writes no GPR/FP destination register (stores, branches, compares, barriers).
// local
fn xav_t2_a64_nowrite_op_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("str-x") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("tst-i") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("fcmp-d") || __xar_case_k == sym("fcmp-s") || __xar_case_k == sym("b") || __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("ret") || __xar_case_k == sym("br") || __xar_case_k == sym("nop") || __xar_case_k == sym("dmb") || __xar_case_k == sym("dsb") || __xar_case_k == sym("isb") || __xar_case_k == sym("svc") {
        true
    } else {
        None
    }
}

/// Fallback AArch64 token invalidation: uses exact `xav-a64-fp-dest-mask` for all FP/SIMD ops (including `fsqrt-d`)
/// and invalidates `g:dst` for GPR-writing ops.
// local
fn xav_t2_step_tok_a64_default(ins: Val, idx: i64, tmap: Val) -> Val {
    let fm = xav_a64_fp_dest_mask(ins);
    let tok = concat("inst:", idx.to_string());
    if (!(fm == 0)) {
        xav_t2_inval_mask(fm, 0, 32, "f:", tok, tmap)
    } else if ((!al_truthy(&(xav_t2_a64_nowrite_op_p(head(ins))))) &&
        (xav_list_len(ins) >= 2) &&
        al_truthy(&(fixnump(nth(1, ins))))) {
        map_put(tmap, concat("g:", (nth(1, ins)).to_string()), tok)
    } else {
        tmap
    }
}

/// Classify AArch64 fixed-offset store byte span `[lo, hi)` relative to `base`, returning `(values is-store base lo hi)`.
// local
fn xav_t2_a64_store_span(ins: Vec<Val>) -> (bool, i64, i64, i64) {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-d") {
        let o = xav_i3(ins);
        (true, xav_i2(ins), o, al_wrap((o + 8)))
    } else if __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-s") {
        let o = xav_i3(ins);
        (true, xav_i2(ins), o, al_wrap((o + 4)))
    } else if __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-h") {
        let o = xav_i3(ins);
        (true, xav_i2(ins), o, al_wrap((o + 2)))
    } else if __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-b") {
        let o = xav_i3(ins);
        (true, xav_i2(ins), o, al_wrap((o + 1)))
    } else if __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") {
        let o = xav_i3(ins);
        (true, xav_i2(ins), o, al_wrap((o + 16)))
    } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-pre") {
        let o = al_wrap((8 * xav_i4(ins)));
        (true, xav_i3(ins), o, al_wrap((o + 16)))
    } else if __xar_case_k == sym("stp-q-off") {
        let o = al_wrap((16 * xav_i4(ins)));
        (true, xav_i3(ins), o, al_wrap((o + 32)))
    } else {
        (None, -1, 0, 0)
    }
}

/// True when AArch64 instruction `ins` is a register-indexed or atomic store (unknown byte offset -> drop all `m:*`).
// local
fn xav_t2_a64_dyn_store_p(ins: Vec<Val>) -> bool {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") {
        true
    } else {
        None
    }
}

/// Resolve AArch64 base register `base` (`29`=x29, `31`=sp via `"sp"`, `28`=TC `'tc`, or `g:base` `"fp:D"`).
// local
fn xav_t2_a64_base_fp_off(base: i64, tmap: Val) -> Val {
    if (base == 29) {
        0
    } else if (base == 28) {
        sym("tc")
    } else if (base == 31) {
        if tmap.contains_key("sp") {
            xav_t2_parse_fp_off(tmap.get("sp"))
        } else {
            None
        }
    } else {
        let bk = concat("g:", base.to_string());
        if tmap.contains_key(bk) {
            xav_t2_parse_fp_off(tmap.get(bk))
        } else {
            None
        }
    }
}

/// Look up AArch64 stored source value token (`fp-p` for `dN`, else `xN` with `31` = `xzr` -> `"imm:0"`).
// local
fn xav_t2_a64_src_tok(r: i64, fp_p: bool, idx: i64, tmap: Val) -> String {
    if ((!al_truthy(&(fp_p))) && (r == 31)) {
        "imm:0"
    } else {
        let sk = concat((if al_truthy(&(fp_p)) { "f:" } else { "g:" }), r.to_string());
        if tmap.contains_key(sk) {
            tmap.get(sk)
        } else {
            concat("inst:", idx.to_string())
        }
    }
}

/// Step AArch64 fixed-offset store `ins` spanning `[lo, hi)` relative to `base`: preserve `m:*` ONLY on `x28` TC
/// stores, proven TC catch-stack slots (`"tc:catch"`), proven frame offsets (invalidating overlaps & recording 8-byte
/// `str`/`stur`/`stp`), or provably heap bases (`xav-t2-heap-base-tok-p`, clearing `"hclean"`); any unknown/non-heap
/// base drops ALL `m:*` & `hclean`.
// local
fn xav_t2_step_store_a64(ins: Val, idx: i64, base: i64, lo: i64, hi: i64, tmap: Val) -> Val {
    let op = head(ins);
    let boff = xav_t2_a64_base_fp_off(base, tmap);
    let bt = al_map_get_or(tmap, concat("g:", base.to_string()), None);
    if al_eq(boff, sym("tc")) {
        xav_t2_drop_tc_overlap(map_keys(tmap), lo, hi, tmap)
    } else if (bt == "tc:catch") {
        xav_t2_drop_all_tc(map_keys(tmap), tmap)
    } else if al_truthy(&(fixnump(boff))) {
        let elo = al_wrap((boff + lo));
        let ehi = al_wrap((boff + hi));
        let td = xav_t2_drop_mem_overlap(map_keys(tmap), elo, ehi, tmap);
        if ((al_eq(op, sym("str-x")) ||
                al_eq(op, sym("str-d")) ||
                al_eq(op, sym("stur-x")) ||
                al_eq(op, sym("stur-d"))) &&
            (xav_list_len(ins) >= 4) &&
            al_truthy(&(fixnump(nth(1, ins))))) {
            map_put(td, concat("m:", elo.to_string()), xav_t2_a64_src_tok(nth(1, ins), (al_eq(op, sym("str-d")) || al_eq(op, sym("stur-d"))), idx, tmap))
        } else if ((al_eq(op, sym("stp-off")) || al_eq(op, sym("stp-d-off"))) &&
            (xav_list_len(ins) >= 5) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let fp_p = al_eq(op, sym("stp-d-off"));
            let t1 = map_put(td, concat("m:", elo.to_string()), xav_t2_a64_src_tok(nth(1, ins), fp_p, idx, tmap));
            map_put(t1, concat("m:", (al_wrap((elo + 8))).to_string()), xav_t2_a64_src_tok(nth(2, ins), fp_p, idx, tmap))
        } else if (al_eq(op, sym("stp-pre")) && (base == 31)) {
            map_put(td, "sp", concat("fp:", elo.to_string()))
        } else {
            td
        }
    } else if ((base == 29) || (base == 31)) {
        xav_t2_drop_all_mem(map_keys(tmap), tmap)
    } else if ((!(base == 28)) && al_truthy(&(xav_t2_heap_base_tok_p(bt)))) {
        let t0 = xav_t2_drop_hclean(tmap);
        if ((lo < 11) && (3 < hi) && (!al_truthy(&(xav_t2_fresh_alloc_tok_p(bt))))) {
            map_del(t0, "f64clean")
        } else {
            t0
        }
    } else {
        xav_t2_drop_all_mem(map_keys(tmap), map_del(xav_t2_drop_hclean(tmap), "f64clean"))
    }
}

/// Step AArch64 `sub-i`/`add-i`/`add-i12`: propagate `fp:D±imm` (including `sp` updates) and exact TC catch-stack
/// offsets (`tc:off:D` -> `tc:catch` at `>= 8704`).
// local
fn xav_t2_a64_step_addsub_i(op: Val, dst: i64, src: i64, imm: i64, idx: i64, tmap: Val) -> Val {
    let delta = (if al_eq(op, sym("sub-i")) { al_wrap((0 - imm)) } else { imm });
    let boff = xav_t2_a64_base_fp_off(src, tmap);
    if (dst == 29) {
        xav_t2_drop_all_mem(map_keys(tmap), map_del(map_put(tmap, "g:29", concat("inst:", idx.to_string())), "sp"))
    } else if al_truthy(&(fixnump(boff))) {
        let tok = concat("fp:", (al_wrap((boff + delta))).to_string());
        if (dst == 31) {
            map_put(tmap, "sp", tok)
        } else {
            map_put(tmap, concat("g:", dst.to_string()), tok)
        }
    } else if al_eq(boff, sym("tc")) {
        let tc1 = xav_t2_tc_add("tc:off:0", delta);
        map_put(tmap, concat("g:", dst.to_string()), (if stringp(tc1) { tc1 } else { concat("inst:", idx.to_string()) }))
    } else {
        let tc1 = xav_t2_tc_add(al_map_get_or(tmap, concat("g:", src.to_string()), None), delta);
        map_put(tmap, concat("g:", dst.to_string()), (if stringp(tc1) { tc1 } else { concat("inst:", idx.to_string()) }))
    }
}

/// Step AArch64 `add-r`/`sub-r`: carry `fp:D±K` forward when one operand is `fp:D` and the offset is `imm:K`.
// local
fn xav_t2_a64_step_addsub_r(op: Val, dst: i64, s1: i64, s2: i64, idx: i64, tmap: Val) -> Val {
    if (dst == 29) {
        xav_t2_drop_all_mem(map_keys(tmap), map_del(map_put(tmap, "g:29", concat("inst:", idx.to_string())), "sp"))
    } else if (dst == 31) {
        tmap
    } else {
        let b1 = (if (s1 == 31) { None } else { xav_t2_a64_base_fp_off(s1, tmap) });
        let k2 = xav_t2_parse_imm_fx((if (s2 == 31) { "imm:0" } else { al_map_get_or(tmap, concat("g:", s2.to_string()), None) }));
        let b2 = if (al_eq(op, sym("add-r")) && (!(s2 == 31))) {
            xav_t2_a64_base_fp_off(s2, tmap)
        } else {
            None
        };
        let k1 = if al_eq(op, sym("add-r")) {
            xav_t2_parse_imm_fx((if (s1 == 31) { "imm:0" } else { al_map_get_or(tmap, concat("g:", s1.to_string()), None) }))
        } else {
            None
        };
        let dk = concat("g:", dst.to_string());
        if (al_truthy(&(fixnump(b1))) && al_truthy(&(fixnump(k2)))) {
            map_put(tmap, dk, concat("fp:", (if al_eq(op, sym("sub-r")) { al_wrap((b1 - k2)) } else { al_wrap((b1 + k2)) }).to_string()))
        } else if (al_truthy(&(fixnump(b2))) && al_truthy(&(fixnump(k1)))) {
            map_put(tmap, dk, concat("fp:", (al_wrap((b2 + k1))).to_string()))
        } else {
            map_put(tmap, dk, concat("inst:", idx.to_string()))
        }
    }
}

/// Advance value-token map `tmap` across one AArch64 MIR instruction `ins` at `idx` using rodata map `rmap`, proven
/// frame `pro-sp`, and `lbl-to-air`.
// local
fn xav_t2_step_tok_a64(ins: Val, idx: i64, rmap: Val, pro_sp: Val, lbl_to_air: Val, tmap: Val) -> Val {
    if (!pairp(ins)) {
        tmap
    } else {
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            tmap
        } else if (al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) {
            let tgt = if (al_eq(op, sym("bl")) && pairp(tail(ins)) && stringp(nth(1, ins))) {
                nth(1, ins)
            } else {
                None
            };
            xav_t2_step_call_tok("a64", tgt, lbl_to_air, idx, tmap)
        } else if (ins == vec![sym("mov-rr"), 29, 31]) {
            map_put(map_put(tmap, "sp", "fp:0"), "g:29", "fp:0")
        } else if (ins == vec![sym("mov-rr"), 31, 29]) {
            map_put(tmap, "sp", "fp:0")
        } else if (al_eq(op, sym("fmov-di")) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            map_put(tmap, concat("f:", (nth(1, ins)).to_string()), concat("imm:", xav_t2_a64_fmov_imm8_str(nth(2, ins))))
        } else if (al_eq(op, sym("v-movi0")) && (xav_list_len(ins) >= 2) && al_truthy(&(fixnump(nth(1, ins))))) {
            map_put(tmap, concat("f:", (nth(1, ins)).to_string()), "imm:0")
        } else if (al_eq(op, sym("movz")) &&
            (xav_list_len(ins) >= 4) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins)))) &&
            al_truthy(&(fixnump(nth(3, ins))))) {
            map_put(tmap, concat("g:", (nth(1, ins)).to_string()), concat("imm:", xav_t2_u64_sstr(xav_t2_u16_shift(nth(2, ins), nth(3, ins)))))
        } else if (al_eq(op, sym("movn")) &&
            (xav_list_len(ins) >= 4) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins)))) &&
            al_truthy(&(fixnump(nth(3, ins))))) {
            map_put(tmap, concat("g:", (nth(1, ins)).to_string()), concat("imm:", xav_t2_u64_sstr((18446744073709551615i128 - xav_t2_u16_shift(nth(2, ins), nth(3, ins))))))
        } else if (al_eq(op, sym("movk")) &&
            (xav_list_len(ins) >= 4) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins)))) &&
            al_truthy(&(fixnump(nth(3, ins))))) {
            let dk = concat("g:", (nth(1, ins)).to_string());
            let old = (if tmap.contains_key(dk) { tmap.get(dk) } else { None });
            if (stringp(old) && (old.len() > 4) && al_truthy(&(string_eq_at(old, 0, "imm:")))) {
                let ov0 = string_to_number((&old[4..old.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let ov = (if (ov0 < 0) { (ov0 + 18446744073709551616i128) } else { ov0 });
                let nv = xav_t2_u16_insert(ov, nth(2, ins), nth(3, ins));
                map_put(tmap, dk, if nv.is_none() {
                    concat("inst:", idx.to_string())
                } else {
                    concat("imm:", xav_t2_u64_sstr(nv))
                })
            } else {
                map_put(tmap, dk, concat("inst:", idx.to_string()))
            }
        } else if ((al_eq(op, sym("adrp")) || al_eq(op, sym("adr-lbl"))) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins))))) {
            map_put(tmap, concat("g:", (nth(1, ins)).to_string()), concat("rodata:", xav_t2_lbl_str(nth(2, ins))))
        } else if (al_eq(op, sym("add-lo12")) && (xav_list_len(ins) >= 4) && al_truthy(&(fixnump(nth(1, ins))))) {
            map_put(tmap, concat("g:", (nth(1, ins)).to_string()), concat("rodata:", xav_t2_lbl_str(nth(3, ins))))
        } else if (al_eq(op, sym("mov-rr")) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let sr = nth(2, ins);
            let dk = concat("g:", (nth(1, ins)).to_string());
            if (sr == 29) {
                map_put(tmap, dk, "fp:0")
            } else if (sr == 31) {
                map_put(tmap, dk, al_map_get_or(tmap, "sp", concat("inst:", idx.to_string())))
            } else {
                let sk = concat("g:", sr.to_string());
                map_put(tmap, dk, (if tmap.contains_key(sk) { tmap.get(sk) } else { concat("inst:", idx.to_string()) }))
            }
        } else if ((al_eq(op, sym("fmov-dd")) || al_eq(op, sym("v-mov"))) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let sk = concat("f:", (nth(2, ins)).to_string());
            let dk = concat("f:", (nth(1, ins)).to_string());
            map_put(tmap, dk, (if tmap.contains_key(sk) { tmap.get(sk) } else { concat("inst:", idx.to_string()) }))
        } else if (al_eq(op, sym("fmov-dx")) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let dk = concat("f:", (nth(1, ins)).to_string());
            let sk = concat("g:", (nth(2, ins)).to_string());
            map_put(tmap, dk, (if (nth(2, ins) == 31) { "imm:0" } else { (if tmap.contains_key(sk) { tmap.get(sk) } else { concat("inst:", idx.to_string()) }) }))
        } else if (al_eq(op, sym("fmov-xd")) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let sk = concat("f:", (nth(2, ins)).to_string());
            let dk = concat("g:", (nth(1, ins)).to_string());
            map_put(tmap, dk, (if tmap.contains_key(sk) { tmap.get(sk) } else { concat("inst:", idx.to_string()) }))
        } else if ((al_eq(op, sym("fadd-d")) ||
                al_eq(op, sym("fsub-d")) ||
                al_eq(op, sym("fmul-d")) ||
                al_eq(op, sym("fdiv-d")) ||
                al_eq(op, sym("fmin-d")) ||
                al_eq(op, sym("fmax-d"))) &&
            (xav_list_len(ins) >= 4) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins)))) &&
            al_truthy(&(fixnump(nth(3, ins))))) {
            let dk = concat("f:", (nth(1, ins)).to_string());
            let ta = if tmap.contains_key(concat("f:", (nth(2, ins)).to_string())) {
                tmap.get(concat("f:", (nth(2, ins)).to_string()))
            } else {
                None
            };
            let tb = if tmap.contains_key(concat("f:", (nth(3, ins)).to_string())) {
                tmap.get(concat("f:", (nth(3, ins)).to_string()))
            } else {
                None
            };
            let bop = (if al_eq(op, sym("fadd-d")) { "fadd" } else { (if al_eq(op, sym("fsub-d")) { "fsub" } else { (if al_eq(op, sym("fmul-d")) { "fmul" } else { (if al_eq(op, sym("fdiv-d")) { "fdiv" } else { (if al_eq(op, sym("fmin-d")) { "fmin" } else { "fmax" }) }) }) }) });
            map_put(tmap, dk, if (stringp(ta) && stringp(tb)) {
                xav_t2_bin_tok(bop, ta, tb)
            } else {
                concat("inst:", idx.to_string())
            })
        } else if ((al_eq(op, sym("fneg-d")) ||
                al_eq(op, sym("fsqrt-d")) ||
                al_eq(op, sym("frintm-d")) ||
                al_eq(op, sym("frintp-d")) ||
                al_eq(op, sym("frintz-d")) ||
                al_eq(op, sym("fcvt-ds")) ||
                al_eq(op, sym("scvtf-dx"))) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            let dk = concat("f:", (nth(1, ins)).to_string());
            let sk = concat((if al_eq(op, sym("scvtf-dx")) { "g:" } else { "f:" }), (nth(2, ins)).to_string());
            let ta = (if (al_eq(op, sym("scvtf-dx")) && (nth(2, ins) == 31)) { "imm:0" } else { (if tmap.contains_key(sk) { tmap.get(sk) } else { None }) });
            let tag = (if al_eq(op, sym("fneg-d")) { "(fneg " } else { (if al_eq(op, sym("fsqrt-d")) { "(fsqrt " } else { (if al_eq(op, sym("frintm-d")) { "(ffloor " } else { (if al_eq(op, sym("frintp-d")) { "(fceil " } else { (if al_eq(op, sym("frintz-d")) { "(ftrunc " } else { (if al_eq(op, sym("scvtf-dx")) { "(i2f " } else { "(f32tof64 " }) }) }) }) }) });
            map_put(tmap, dk, (if stringp(ta) { concat(tag, ta, ")") } else { concat("inst:", idx.to_string()) }))
        } else if ((al_eq(op, sym("sub-i")) || al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))) &&
            (xav_list_len(ins) >= 4) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins)))) &&
            al_truthy(&(fixnump(nth(3, ins))))) {
            let imm = (if al_eq(op, sym("add-i12")) { al_wrap((nth(3, ins) << 12)) } else { nth(3, ins) });
            xav_t2_a64_step_addsub_i(op, nth(1, ins), nth(2, ins), imm, idx, tmap)
        } else if ((al_eq(op, sym("add-r")) || al_eq(op, sym("sub-r"))) &&
            (xav_list_len(ins) >= 4) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins)))) &&
            al_truthy(&(fixnump(nth(3, ins))))) {
            xav_t2_a64_step_addsub_r(op, nth(1, ins), nth(2, ins), nth(3, ins), idx, tmap)
        } else if ((al_eq(op, sym("ldr-x")) ||
                al_eq(op, sym("ldr-d")) ||
                al_eq(op, sym("ldur-x")) ||
                al_eq(op, sym("ldur-d"))) &&
            (xav_list_len(ins) >= 4) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins)))) &&
            al_truthy(&(fixnump(nth(3, ins))))) {
            let boff = xav_t2_a64_base_fp_off(nth(2, ins), tmap);
            let bk = concat("g:", (nth(2, ins)).to_string());
            let bt = (if tmap.contains_key(bk) { tmap.get(bk) } else { None });
            let dk = concat((if (al_eq(op, sym("ldr-d")) || al_eq(op, sym("ldur-d"))) { "f:" } else { "g:" }), (nth(1, ins)).to_string());
            if al_truthy(&(fixnump(boff))) {
                let mk = concat("m:", (al_wrap((boff + nth(3, ins)))).to_string());
                map_put(tmap, dk, (if tmap.contains_key(mk) { tmap.get(mk) } else { concat("inst:", idx.to_string()) }))
            } else if (al_eq(boff, sym("tc")) && (al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x")))) {
                let off = nth(3, ins);
                let tk = concat("tc:", (nth(3, ins)).to_string());
                map_put(tmap, dk, (if tmap.contains_key(tk) { tmap.get(tk) } else { (if (off == 208) { "tc:catch" } else { concat("inst:", idx.to_string()) }) }))
            } else if ((nth(3, ins) == 0) &&
                stringp(bt) &&
                (bt.len() > 7) &&
                al_truthy(&(string_eq_at(bt, 0, "rodata:")))) {
                let lbl = (&bt[7..bt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                map_put(tmap, dk, (if rmap.contains_key(lbl) { concat("imm:", rmap.get(lbl)) } else { bt }))
            } else if (al_truthy(&(xav_t2_heap_base_tok_p(bt))) &&
                (tmap.contains_key("hclean") ||
                    ((nth(3, ins) == 3) && tmap.contains_key("f64clean")) ||
                    tmap.contains_key(concat("pc:", bt)))) {
                map_put(tmap, dk, concat("(load ", bt, " ", (nth(3, ins)).to_string(), ")"))
            } else {
                map_put(tmap, dk, concat("inst:", idx.to_string()))
            }
        } else if ((al_eq(op, sym("ldp-off")) || al_eq(op, sym("ldp-d-off"))) &&
            (xav_list_len(ins) >= 5) &&
            al_truthy(&(fixnump(nth(3, ins)))) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            al_truthy(&(fixnump(nth(2, ins)))) &&
            al_truthy(&(fixnump(nth(4, ins))))) {
            let boff = xav_t2_a64_base_fp_off(nth(3, ins), tmap);
            let pfx = (if al_eq(op, sym("ldp-d-off")) { "f:" } else { "g:" });
            if al_truthy(&(fixnump(boff))) {
                let d0 = al_wrap((boff + al_wrap((nth(4, ins) * 8))));
                let m1 = concat("m:", d0.to_string());
                let m2 = concat("m:", (al_wrap((d0 + 8))).to_string());
                let t1 = map_put(tmap, concat(pfx, (nth(1, ins)).to_string()), (if tmap.contains_key(m1) { tmap.get(m1) } else { concat("inst:", idx.to_string()) }));
                map_put(t1, concat(pfx, (nth(2, ins)).to_string()), (if tmap.contains_key(m2) { tmap.get(m2) } else { concat("inst:", idx.to_string()) }))
            } else {
                map_put(map_put(tmap, concat(pfx, (nth(1, ins)).to_string()), concat("inst:", idx.to_string())), concat(pfx, (nth(2, ins)).to_string()), concat("inst:", idx.to_string()))
            }
        } else if al_truthy(&(xav_t2_a64_dyn_store_p(ins))) {
            let b = (if (xav_list_len(ins) >= 3) { nth(2, ins) } else { -1 });
            let bt = if al_truthy(&(fixnump(b))) {
                al_map_get_or(tmap, concat("g:", b.to_string()), None)
            } else {
                None
            };
            let t1 = if (al_truthy(&(fixnump(b))) &&
                    (!(b == 29)) &&
                    (!(b == 31)) &&
                    (!(b == 28)) &&
                    al_truthy(&(xav_t2_heap_base_tok_p(bt)))) {
                map_del(xav_t2_drop_hclean(tmap), "f64clean")
            } else {
                xav_t2_drop_all_mem(map_keys(tmap), map_del(xav_t2_drop_hclean(tmap), "f64clean"))
            };
            xav_t2_step_tok_a64_default(ins, idx, t1)
        } else {
            let (is_st, base, lo, hi) = xav_t2_a64_store_span(ins);
            if al_truthy(&(is_st)) {
                xav_t2_step_store_a64(ins, idx, base, lo, hi, tmap)
            } else {
                xav_t2_step_tok_a64_default(ins, idx, tmap)
            }
        }
    }
}

/// True when token map key `k` is a per-callee call ordinal (`"cc:C"` or `"rcc:T"`).
// local
fn xav_t2_cc_key_p(k: Val) -> bool {
    if stringp(k) {
        al_or(
            (if (k.len() >= 3) { string_eq_at(k, 0, "cc:") } else { None }),
            || (if (k.len() >= 4) { string_eq_at(k, 0, "rcc:") } else { None })
        )
    } else {
        None
    }
}

/// Poison any `"cc:C"` key present in `m2` that is absent from `m1`.
// local
fn xav_t2_tmap_meet_cc2(ks: Val, m1: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        acc
    } else {
        let k = head(ks);
        xav_t2_tmap_meet_cc2(tail(ks), m1, if (al_truthy(&(xav_t2_cc_key_p(k))) && (!m1.contains_key(k))) {
            map_put(acc, k, "?")
        } else {
            acc
        })
    }
}

/// Meet two token maps `m1` and `m2`: keep equal `(k . v)`, join 2-way `(phi A B)` base tokens on value keys (minting
/// `"pc:<phi>"` when neither side carried `phi` dirty), join `"us:*"` single-site call maps, and poison `"cc:C"` to `"?"`.
// local
fn xav_t2_tmap_meet(ks: Val, m1: Val, m2: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        xav_t2_tmap_meet_us2(map_keys(m2), m1, m2, xav_t2_tmap_meet_cc2(map_keys(m2), m1, acc))
    } else {
        let k = head(ks);
        xav_t2_tmap_meet(tail(ks), m1, m2, (if (m2.contains_key(k) && (m1.get(k) == m2.get(k))) { map_put(acc, k, m1.get(k)) } else { (if al_truthy(&(xav_t2_us_key_p(k))) { map_put(acc, k, (if m2.contains_key(k) { "!" } else { m1.get(k) })) } else { (if (m2.contains_key(k) && al_truthy(&(xav_t2_val_key_p(k)))) { {
            let j = xav_t2_phi_meet(m1.get(k), m2.get(k));
            if stringp(j) {
                let a1 = map_put(acc, k, j);
                if (al_truthy(&(xav_str_starts_with_p(j, "(phi "))) &&
                    al_truthy(&(xav_t2_phi_can_mint_p(m1, m2, j)))) {
                    map_put(a1, concat("pc:", j), "1")
                } else {
                    a1
                }
            } else {
                acc
            }
        } } else { (if al_truthy(&(xav_t2_cc_key_p(k))) { map_put(acc, k, "?") } else { acc }) }) }) }))
    }
}

/// True when token maps `m1` and `m2` have identical keys and equal values.
// local
fn xav_t2_tmap_eq_p(ks: Val, m1: Val, m2: Val) -> bool {
    if (!pairp(ks)) {
        true
    } else if (m2.contains_key(head(ks)) && (m1.get(head(ks)) == m2.get(head(ks)))) {
        xav_t2_tmap_eq_p(tail(ks), m1, m2)
    } else {
        None
    }
}

/// True when AArch64 opcode `op` terminates a basic block.
// local
fn xav_t2_a64_term_p(op: Val) -> bool {
    let __xar_case_k = op;
    if __xar_case_k == sym("b") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("brk") {
        true
    } else {
        None
    }
}

/// Build `(bmap l2b)` for an AArch64 instruction vector `imap[0..n)`.
// local
fn xav_t2_a64_index_loop(imap: Val, idx: i64, n: i64, cur_s: i64, nb: i64, prev_term: bool, blks_rev: Val, l2b: Val) -> Val {
    if (idx >= n) {
        let b2 = (if (idx > cur_s) { cons(cons(cur_s, idx), blks_rev) } else { blks_rev });
        (xav_t2_list_to_vec(reverse(b2)), l2b)
    } else {
        let ins = al_vec_ref(imap, idx);
        let op = (if pairp(ins) { head(ins) } else { None });
        let is_lbl = al_eq(op, sym("lbl"));
        let split = (if (idx > cur_s) { (if al_truthy(&(is_lbl)) { is_lbl } else { prev_term }) } else { None });
        let blks1 = (if al_truthy(&(split)) { cons(cons(cur_s, idx), blks_rev) } else { blks_rev });
        let ns = (if al_truthy(&(split)) { idx } else { cur_s });
        let nb1 = (if al_truthy(&(split)) { al_wrap((nb + 1)) } else { nb });
        let l2b1 = if (al_truthy(&(is_lbl)) && pairp(tail(ins))) {
            map_put(l2b, xav_lbl_key(nth(1, ins)), nb1)
        } else {
            l2b
        };
        xav_t2_a64_index_loop(imap, al_wrap((idx + 1)), n, ns, nb1, xav_t2_a64_term_p(op), blks1, l2b1)
    }
}

/// Build `tbl-lbl -> target-lbls` map from AArch64 jump-table metadata `jtbls`.
// local
fn xav_t2_a64_jtbl_map(jtbls: Val, acc: Val) -> Val {
    if (!pairp(jtbls)) {
        acc
    } else {
        let jt = head(jtbls);
        xav_t2_a64_jtbl_map(tail(jtbls), (if (pairp(jt) && stringp(head(jt))) { map_put(acc, head(jt), tail(jt)) } else { acc }))
    }
}

/// Scan AArch64 block `[i, e)` backwards for a jump-table label reference in `jtbl-m`, returning its slot list or nil.
// local
fn xav_t2_a64_find_jtbl(imap: Val, s: i64, i: i64, jtbl_m: Val) -> Val {
    if (i < s) {
        None
    } else {
        let ins = al_vec_ref(imap, i);
        let op = (if pairp(ins) { head(ins) } else { None });
        let lbl = (if ((al_eq(op, sym("adrp")) || al_eq(op, sym("adr-lbl"))) && (xav_list_len(ins) >= 3)) { xav_air_id(nth(2, ins)) } else { (if (al_eq(op, sym("add-lo12")) && (xav_list_len(ins) >= 4)) { xav_air_id(nth(3, ins)) } else { None }) });
        if (stringp(lbl) && jtbl_m.contains_key(lbl)) {
            jtbl_m.get(lbl)
        } else {
            xav_t2_a64_find_jtbl(imap, s, al_wrap((i - 1)), jtbl_m)
        }
    }
}

/// Resolve AArch64 jump-table label list `slots` into intra-function block IDs via `l2b`.
// local
fn xav_t2_a64_jtbl_succs(slots: Val, l2b: Val, acc: Val) -> Val {
    if (!pairp(slots)) {
        acc
    } else {
        let tk = xav_lbl_key(head(slots));
        xav_t2_a64_jtbl_succs(tail(slots), l2b, (if l2b.contains_key(tk) { cons(l2b.get(tk), acc) } else { acc }))
    }
}

/// Compute intra-function CFG successor block IDs for AArch64 block `b` in `[0, nb)`.
// local
fn xav_t2_a64_blk_succs(b: i64, nb: i64, bmap: Val, imap: Val, l2b: Val, jtbl_m: Val) -> Val {
    let rng = al_at(bmap, b);
    let s = head(rng);
    let e = tail(rng);
    let ins0 = al_vec_ref(imap, al_wrap((e - 1)));
    let op0 = (if pairp(ins0) { head(ins0) } else { None });
    let fall = (if (al_wrap((b + 1)) < nb) { vec![al_wrap((b + 1))] } else { None });
    let __xar_case_k = op0;
    if __xar_case_k == sym("ret") || __xar_case_k == sym("brk") {
        None
    } else if __xar_case_k == sym("b") {
        let tk = (if pairp(tail(ins0)) { xav_lbl_key(nth(1, ins0)) } else { None });
        if ((!tk.is_none()) && l2b.contains_key(tk)) {
            vec![l2b.get(tk)]
        } else {
            None
        }
    } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
        let tgt = (if ((al_eq(op0, sym("tbz")) || al_eq(op0, sym("tbnz"))) && (xav_list_len(ins0) >= 4)) { nth(3, ins0) } else { (if (xav_list_len(ins0) >= 3) { nth(2, ins0) } else { None }) });
        let tk = (if tgt.is_none() { None } else { xav_lbl_key(tgt) });
        if ((!tk.is_none()) && l2b.contains_key(tk)) {
            cons(l2b.get(tk), fall)
        } else {
            fall
        }
    } else if __xar_case_k == sym("br") {
        if (jtbl_m.len() > 0) {
            let slots = xav_t2_a64_find_jtbl(imap, s, al_wrap((e - 2)), jtbl_m);
            if pairp(slots) {
                xav_t2_a64_jtbl_succs(slots, l2b, None)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        fall
    }
}

/// Return target local block ID when `ins` takes the address of a local label (`(15 dst lbl)` on x64,
/// `(adr-lbl dst lbl)` / `(adr-lbl-add dst lbl ...)` on AArch64), or `-1` otherwise.
// local
fn xav_t2_inst_addr_blk(arch: String, ins: Val, l2b: Val) -> i64 {
    if (!(pairp(ins) && (xav_list_len(ins) >= 3))) {
        -1
    } else if (arch == "a64") {
        if (al_eq(head(ins), sym("adr-lbl")) || al_eq(head(ins), sym("adr-lbl-add"))) {
            let k = xav_lbl_key(nth(2, ins));
            if l2b.contains_key(k) {
                l2b.get(k)
            } else {
                -1
            }
        } else {
            -1
        }
    } else if (head(ins) == 15) {
        let k = xav_lbl_key(nth(2, ins));
        if l2b.contains_key(k) {
            l2b.get(k)
        } else {
            -1
        }
    } else {
        -1
    }
}

/// True when `ins` is a direct or indirect call instruction on `arch`.
// local
fn xav_t2_inst_call_p(arch: String, ins: Val) -> bool {
    if pairp(ins) {
        if (arch == "a64") {
            (al_eq(head(ins), sym("bl")) || al_eq(head(ins), sym("blr")))
        } else {
            ((head(ins) == 9) || (head(ins) == 59))
        }
    } else {
        None
    }
}

/// Append `(hb ct outer-act)` catch-unwind edges for every active handler block `hb` in `hks`.
// local
fn xav_t2_push_catch_edges(hks: Val, ct: Val, act1: Val, acc: Val) -> Val {
    if (!pairp(hks)) {
        acc
    } else {
        let hb = head(hks);
        xav_t2_push_catch_edges(tail(hks), ct, act1, cons(vec![hb, ct, map_del(act1, hb)], acc))
    }
}

/// Union keys of `m1` into `m2`.
// local
fn xav_t2_set_union(ks: Val, m1: Val, m2: Val) -> Val {
    if (!pairp(ks)) {
        m2
    } else {
        let k = head(ks);
        xav_t2_set_union(tail(ks), m1, (if m2.contains_key(k) { m2 } else { map_put(m2, k, true) }))
    }
}

/// Step value tokens through one basic block `[i, end)`, tracking active catch handlers `act`, collecting catch-unwind
/// edges `cedges`, and optionally recording pre-instruction snapshots for `want-idxs`.
// local
fn xav_t2_step_blk(arch: String, imap: Val, i: i64, end: i64, l2b: Val, cdefs: Val, rmap: Val, pro_sp: Val, lbl_to_air: Val, want_idxs: Val, snap_p: bool, tmap: Val, snaps: Val, act: Val, cedges: Val) -> Val {
    if (i >= end) {
        (tmap, snaps, act, cedges)
    } else {
        let snaps1 = if (al_truthy(&(snap_p)) && want_idxs.contains_key(i)) {
            map_put(snaps, i, tmap)
        } else {
            snaps
        };
        let ins = al_vec_ref(imap, i);
        let hb = (if al_truthy(&(snap_p)) { -1 } else { xav_t2_inst_addr_blk(arch, ins, l2b) });
        let act1 = (if (hb >= 0) { map_put(act, hb, true) } else { act });
        let cedges1 = (if al_truthy(&(snap_p)) { cedges } else { (if (hb >= 0) { cons(
            vec![hb, xav_t2_catch_keep_tokens(map_keys(tmap), tmap, HashMap::new()), map_del(act1, hb)],
            cedges
        ) } else { (if ((act1.len() > 0) && al_truthy(&(xav_t2_inst_call_p(arch, ins)))) { xav_t2_push_catch_edges(map_keys(act1), xav_t2_catch_keep_tokens(map_keys(tmap), tmap, HashMap::new()), act1, cedges) } else { cedges }) }) });
        let t1 = (if cdefs.contains_key(i) { xav_t2_apply_cdefs(arch, ins, cdefs.get(i), tmap) } else { (if (arch == "a64") { xav_t2_step_tok_a64(ins, i, rmap, pro_sp, lbl_to_air, tmap) } else { xav_t2_step_tok_x64(ins, i, rmap, pro_sp, lbl_to_air, tmap) }) });
        xav_t2_step_blk(arch, imap, al_wrap((i + 1)), end, l2b, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, snap_p, t1, snaps1, act1, cedges1)
    }
}

/// Propagate exit token map `out-t` and active handler set `out-act` to every CFG successor in `succs`, returning
/// `(values in-m act-m wl)`.
// local
fn xav_t2_tok_meet_succs(succs: Val, out_t: Val, out_act: Val, in_m: Val, act_m: Val, wl: Val) -> Val {
    if (!pairp(succs)) {
        (in_m, act_m, wl)
    } else {
        let s = head(succs);
        let old_a = al_map_get_or(act_m, s, HashMap::new());
        let new_a = (if (out_act.len() == 0) { old_a } else { xav_t2_set_union(map_keys(out_act), out_act, old_a) });
        let a_chg = (!(new_a.len() == old_a.len()));
        let act_m1 = (if al_truthy(&(a_chg)) { map_put(act_m, s, new_a) } else { act_m });
        if (!in_m.contains_key(s)) {
            xav_t2_tok_meet_succs(tail(succs), out_t, out_act, map_put(in_m, s, out_t), act_m1, cons(s, wl))
        } else {
            let old = in_m.get(s);
            let j = xav_t2_tmap_meet(map_keys(old), old, out_t, HashMap::new());
            let t_chg = (!((j.len() == old.len()) && al_truthy(&(xav_t2_tmap_eq_p(map_keys(j), j, old)))));
            if (al_truthy(&(t_chg)) || al_truthy(&(a_chg))) {
                xav_t2_tok_meet_succs(tail(succs), out_t, out_act, (if al_truthy(&(t_chg)) { map_put(in_m, s, j) } else { in_m }), act_m1, cons(s, wl))
            } else {
                xav_t2_tok_meet_succs(tail(succs), out_t, out_act, in_m, act_m1, wl)
            }
        }
    }
}

/// Propagate catch-unwind `(hb ct outer-act)` edges into `in-m` / `act-m` / `wl`, returning `(values in-m act-m wl)`.
// local
fn xav_t2_tok_meet_cedges(cedges: Val, in_m: Val, act_m: Val, wl: Val) -> Val {
    if (!pairp(cedges)) {
        (in_m, act_m, wl)
    } else {
        let ce = head(cedges);
        let (in_m1, act_m1, wl1) = xav_t2_tok_meet_succs(vec![nth(0, ce)], nth(1, ce), nth(2, ce), in_m, act_m, wl);
        xav_t2_tok_meet_cedges(tail(cedges), in_m1, act_m1, wl1)
    }
}

/// CFG worklist solver computing converged block-entry token maps `in-m` for x86-64 or AArch64 (including catch edges).
// local
fn xav_t2_tok_wl(arch: String, wl: Val, in_m: Val, act_m: Val, nb: i64, bmap: Val, imap: Val, llist: Val, l2b: Val, fn_name: String, has_jtbl: bool, jmap: Val, cdefs: Val, rmap: Val, pro_sp: Val, lbl_to_air: Val, fuel: i64) -> (bool, String, HashMap<Val, Val>) {
    if wl.is_none() {
        (true, "OK", in_m)
    } else if (fuel <= 0) {
        (None, concat(fn_name, ": Tier-2 token CFG dataflow exceeded step budget"), in_m)
    } else {
        let b = head(wl);
        let br = al_at(bmap, b);
        let t0 = in_m.get(b);
        let a0 = al_map_get_or(act_m, b, HashMap::new());
        let (out_t, _sn, out_a, cedges) = xav_t2_step_blk(arch, imap, head(br), tail(br), l2b, cdefs, rmap, pro_sp, lbl_to_air, None, None, t0, None, a0, None);
        let (in_mc, act_mc, wlc) = xav_t2_tok_meet_cedges(cedges, in_m, act_m, tail(wl));
        if (arch == "a64") {
            let succs = xav_t2_a64_blk_succs(b, nb, bmap, imap, l2b, jmap);
            let (in_m1, act_m1, wl1) = xav_t2_tok_meet_succs(succs, out_t, out_a, in_mc, act_mc, wlc);
            xav_t2_tok_wl(arch, wl1, in_m1, act_m1, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap, cdefs, rmap, pro_sp, lbl_to_air, al_wrap((fuel - 1)))
        } else {
            let (succs, _ij, err, _dt) = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap);
            if (!err.is_none()) {
                (None, concat(fn_name, ": Tier-2 token CFG error: ", err), in_m)
            } else {
                let (in_m1, act_m1, wl1) = xav_t2_tok_meet_succs(succs, out_t, out_a, in_mc, act_mc, wlc);
                xav_t2_tok_wl(arch, wl1, in_m1, act_m1, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap, cdefs, rmap, pro_sp, lbl_to_air, al_wrap((fuel - 1)))
            }
        }
    }
}

/// Snapshot pre-instruction token maps for every index in `want-idxs` from converged block-entry maps `in-m`.
// local
fn xav_t2_snap_blocks(arch: String, b: i64, nb: i64, bmap: Val, imap: Val, l2b: Val, in_m: Val, cdefs: Val, rmap: Val, pro_sp: Val, lbl_to_air: Val, want_idxs: Val, snaps: Val) -> Val {
    if (b >= nb) {
        snaps
    } else if (!in_m.contains_key(b)) {
        xav_t2_snap_blocks(arch, al_wrap((b + 1)), nb, bmap, imap, l2b, in_m, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, snaps)
    } else {
        let br = al_at(bmap, b);
        let (_out, snaps1, _oa, _ce) = xav_t2_step_blk(arch, imap, head(br), tail(br), l2b, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, true, in_m.get(b), snaps, HashMap::new(), None);
        xav_t2_snap_blocks(arch, al_wrap((b + 1)), nb, bmap, imap, l2b, in_m, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, snaps1)
    }
}

/// Run CFG worklist value-token dataflow over `fent`/`imap` and snapshot converged store-time token maps for `want-idxs`.
// local
fn xav_t2_run_tokens_cfg(arch: String, fn_name: String, fent: Val, imap: Val, cdefs: Val, rmap: Val, pro_sp: Val, lbl_to_air: Val, want_idxs: Val, tmap0: Val) -> (bool, String, HashMap<Val, Val>) {
    let n = imap.len();
    if (n <= 0) {
        (true, "OK", HashMap::new())
    } else if (arch == "a64") {
        let (bmap, l2b) = xav_t2_a64_index_loop(imap, 0, n, 0, 0, None, None, HashMap::new());
        let nb = bmap.len();
        let jtbls = (if (xav_list_len(fent) >= 6) { nth(5, fent) } else { None });
        let jmap = xav_t2_a64_jtbl_map(jtbls, HashMap::new());
        let (ok, msg, in_m) = xav_t2_tok_wl("a64", vec![0], map_put(HashMap::new(), 0, tmap0), HashMap::new(), nb, bmap, imap, None, l2b, fn_name, None, jmap, cdefs, rmap, pro_sp, lbl_to_air, al_wrap((128 + al_wrap((nb * 32)))));
        if (!al_truthy(&(ok))) {
            (None, msg, HashMap::new())
        } else {
            (true, "OK", xav_t2_snap_blocks("a64", 0, nb, bmap, imap, l2b, in_m, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, HashMap::new()))
        }
    } else {
        let ix = xav_index_fn(nth(4, fent));
        let bmap = nth(2, ix);
        let nb = nth(3, ix);
        let l2b = nth(4, ix);
        let llist = nth(5, ix);
        let has_jtbl = ((xav_list_len(fent) >= 6) && pairp(nth(5, fent)));
        let jmap = if al_truthy(&(has_jtbl)) {
            {
                let (jok, _je, jm, _cl) = xav_amir_build_jtbl_map(nth(5, fent), l2b, fn_name, HashMap::new(), HashMap::new());
                if al_truthy(&(jok)) {
                    jm
                } else {
                    HashMap::new()
                }
            }
        } else {
            HashMap::new()
        };
        let (ok, msg, in_m) = xav_t2_tok_wl("x64", vec![0], map_put(HashMap::new(), 0, tmap0), HashMap::new(), nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap, cdefs, rmap, pro_sp, lbl_to_air, al_wrap((128 + al_wrap((nb * 32)))));
        if (!al_truthy(&(ok))) {
            (None, msg, HashMap::new())
        } else {
            (true, "OK", xav_t2_snap_blocks("x64", 0, nb, bmap, imap, l2b, in_m, cdefs, rmap, pro_sp, lbl_to_air, want_idxs, HashMap::new()))
        }
    }
}

/// Collect all store instruction indices from `(calls ...)` records into a set for token snapshotting.
// local
fn xav_t2_collect_store_idxs(recs: Val, acc: Val) -> Val {
    if (!pairp(recs)) {
        acc
    } else {
        let rec = head(recs);
        xav_t2_collect_store_idxs(tail(recs), if (pairp(rec) && (xav_list_len(rec) >= 3)) {
            xav_t2_collect_slot_idxs(tail(tail(tail(rec))), acc)
        } else {
            acc
        })
    }
}

/// Helper for xav-t2-collect-store-idxs over one call's slot list `(J AIR-VID MACH-IDX)`.
// local
fn xav_t2_collect_slot_idxs(slots: Val, acc: Val) -> Val {
    if (!pairp(slots)) {
        acc
    } else {
        let s = head(slots);
        xav_t2_collect_slot_idxs(tail(slots), if (pairp(s) && (xav_list_len(s) == 3) && al_truthy(&(fixnump(nth(2, s))))) {
            map_put(acc, nth(2, s), true)
        } else {
            acc
        })
    }
}

/// Verify one `(CALL-IDX CALLEE M-CALL (J AIR-VID MACH-IDX) ...)` record against `imap`, matched AIR call `ac`, and
/// value-token snapshots `snaps`.
// local
fn xav_t2_check_one_call(arch: String, fn_name: String, rec: Val, ac: Val, imap: Val, n: i64, out_bytes: i64, pset: Val, snaps: Val, used_c: Val, used_s: Val) -> Val {
    if (!(pairp(rec) &&
        (xav_list_len(rec) >= 3) &&
        al_truthy(&(fixnump(nth(0, rec)))) &&
        al_truthy(&(fixnump(nth(2, rec)))))) {
        (None, concat(fn_name, ": malformed tier2-v1 call record"), used_c, used_s)
    } else {
        let cidx = nth(0, rec);
        let clbl = xav_air_id(nth(1, rec));
        let mc = nth(2, rec);
        let slots = tail(tail(tail(rec)));
        let cins = (if ((cidx >= 0) && (cidx < n)) { al_vec_ref(imap, cidx) } else { None });
        let mir_tgt = (if ((arch == "a64") && pairp(cins) && al_eq(head(cins), sym("bl")) && pairp(tail(cins))) { xav_air_id(nth(1, cins)) } else { (if ((!(arch == "a64")) && pairp(cins) && (head(cins) == 9) && pairp(tail(cins))) { xav_air_id(nth(1, cins)) } else { None }) });
        if ((cidx < 0) || (cidx >= n)) {
            (None, concat(fn_name, ": tier2-v1 call index out of bounds"), used_c, used_s)
        } else if used_c.contains_key(cidx) {
            (None, concat(fn_name, "@", cidx.to_string(), ": duplicate tier2-v1 call record"), used_c, used_s)
        } else if mir_tgt.is_none() {
            (None, concat(fn_name, "@", cidx.to_string(), ": tier2-v1 call index is not a direct call"), used_c, used_s)
        } else if (!(clbl == mir_tgt)) {
            (None, concat(fn_name, "@", cidx.to_string(), ": tier2-v1 callee '", clbl, "' disagrees with MIR target '", mir_tgt, "'"), used_c, used_s)
        } else if ((!ac.is_none()) && (!(mc == nth(1, ac)))) {
            (None, concat(fn_name, "@", cidx.to_string(), ": tier2-v1 M-CALL (", mc.to_string(), ") disagrees with AIR-L layout (", (nth(1, ac)).to_string(), ")"), used_c, used_s)
        } else if ((mc <= 0) || (al_wrap((mc * 8)) > out_bytes) || (!(xav_list_len(slots) == mc))) {
            (None, concat(fn_name, "@", cidx.to_string(), ": tier2-v1 call slot count mismatch or exceeds OUT-BYTES"), used_c, used_s)
        } else {
            let (ok, msg, used_s1) = xav_t2_check_call_slots(arch, fn_name, slots, cidx, mc, (if ac.is_none() { None } else { nth(2, ac) }), imap, pset, snaps, HashMap::new(), HashMap::new(), used_s);
            (ok, msg, map_put(used_c, cidx, true), used_s1)
        }
    }
}

/// Verify every `(J AIR-VID MACH-IDX)` slot of a Tier-2 call record, including full AIR-VID value-token checks.
// local
fn xav_t2_check_call_slots(arch: String, fn_name: String, slots: Val, cidx: i64, mc: i64, svmap: Val, imap: Val, air_toks: Val, snaps: Val, seen: Val, tok_vids: Val, used: Val) -> Val {
    if (!pairp(slots)) {
        (true, "OK", used)
    } else {
        let s = head(slots);
        if (!(pairp(s) &&
            (xav_list_len(s) == 3) &&
            al_truthy(&(fixnump(nth(0, s)))) &&
            al_truthy(&(fixnump(nth(2, s)))))) {
            (None, concat(fn_name, ": malformed tier2-v1 call slot entry (expected (J AIR-VID MACH-IDX))"), used)
        } else {
            let j = nth(0, s);
            let vid = xav_air_id(nth(1, s));
            let sidx = nth(2, s);
            let exp_vid = (if ((!svmap.is_none()) && svmap.contains_key(j)) { svmap.get(j) } else { None });
            let src_p = if ((sidx >= 0) && (sidx < cidx)) {
                xav_t2_out_store_src(arch, al_vec_ref(imap, sidx), j)
            } else {
                None
            };
            let tmap = (if snaps.contains_key(sidx) { snaps.get(sidx) } else { HashMap::new() });
            let sk = if src_p.is_none() {
                ""
            } else {
                concat((if (head(src_p) == "fp") { "f:" } else { "g:" }), tail(src_p).to_string())
            };
            let tok = (if ((sk.len() > 0) && tmap.contains_key(sk)) { tmap.get(sk) } else { None });
            let exp_tok = (if air_toks.contains_key(vid) { air_toks.get(vid) } else { None });
            if ((j < 0) || (j >= mc)) {
                (None, concat(fn_name, ": tier2-v1 call slot index out of range: ", j.to_string()), used)
            } else if seen.contains_key(j) {
                (None, concat(fn_name, ": duplicate Tier-2 store to out slot ", j.to_string()), used)
            } else if (stringp(exp_vid) && (!(vid == exp_vid))) {
                (None, concat(fn_name, "@", cidx.to_string(), ": slot ", j.to_string(), " AIR-VID '", vid, "' disagrees with AIR-L arg '", exp_vid, "'"), used)
            } else if ((sidx < 0) || (sidx >= cidx)) {
                (None, concat(fn_name, ": Tier-2 store not before its call"), used)
            } else if src_p.is_none() {
                (None, concat(fn_name, "@", sidx.to_string(), ": instruction is not a Tier-2 store to [sp + 8*J]"), used)
            } else if (!(al_truthy(&(xav_t2_no_bar_p(arch, imap, al_wrap((sidx + 1)), cidx))))) {
                (None, concat(fn_name, "@", sidx.to_string(), ": sp change or control transfer between Tier-2 store and call"), used)
            } else if (!stringp(exp_tok)) {
                (None, concat(fn_name, "@", sidx.to_string(), ": Tier-2 out slot ", j.to_string(), " has unmodeled AIR value '", vid, "'"), used)
            } else if (!(al_truthy(&(xav_t2_tok_match_p(tok, exp_tok))))) {
                (None, concat(fn_name, "@", sidx.to_string(), ": Tier-2 out slot ", j.to_string(), " stores token '", (if stringp(tok) { tok } else { "<undef>" }), "', expected '", exp_tok, "' for '", vid, "'"), used)
            } else {
                xav_t2_check_call_slots(arch, fn_name, tail(slots), cidx, mc, svmap, imap, air_toks, snaps, map_put(seen, j, true), tok_vids, map_put(used, sidx, true))
            }
        }
    }
}

/// Verify all `(calls ...)` records against derived `air-calls` (1-to-1) and reject any stray `[sp + 8*J]` store.
// local
fn xav_t2_check_calls(arch: String, fn_name: String, cs: Val, air_calls: Val, out_bytes: i64, tot_bytes: i64, imap: Val, pset: Val, snaps: Val) -> Val {
    if (!(pairp(cs) && (xav_air_id(head(cs)) == "calls"))) {
        (None, concat(fn_name, ": malformed tier2-v1 calls clause"))
    } else {
        let recs = tail(cs);
        let n = imap.len();
        let exp_cnt = xav_list_len(air_calls);
        if ((out_bytes > 0) && (tot_bytes < out_bytes)) {
            (None, concat(fn_name, ": frame tot-bytes smaller than Tier-2 OUT-BYTES"))
        } else if (!(xav_list_len(recs) == exp_cnt)) {
            (None, concat(fn_name, ": tier2-v1 calls count (", xav_list_len(recs).to_string(), ") disagrees with derived AIR-L Tier-2 call count (", exp_cnt.to_string(), ")"))
        } else {
            let (ok, msg, _uc, used) = xav_t2_check_calls_loop(arch, fn_name, recs, air_calls, imap, n, out_bytes, pset, snaps, HashMap::new(), HashMap::new());
            if (!al_truthy(&(ok))) {
                (None, msg)
            } else {
                xav_t2_check_no_stray_out_stores(arch, fn_name, imap, 0, n, out_bytes, used)
            }
        }
    }
}

/// Tail loop checking each `(calls ...)` record in `recs` paired with its derived AIR-L call spec `acs`.
// local
fn xav_t2_check_calls_loop(arch: String, fn_name: String, recs: Val, acs: Val, imap: Val, n: i64, out_bytes: i64, pset: Val, snaps: Val, uc: Val, us: Val) -> Val {
    if (!pairp(recs)) {
        (true, "OK", uc, us)
    } else {
        let ac = (if pairp(acs) { head(acs) } else { None });
        let (ok, msg, uc1, us1) = xav_t2_check_one_call(arch, fn_name, head(recs), ac, imap, n, out_bytes, pset, snaps, uc, us);
        if (!al_truthy(&(ok))) {
            (None, msg, uc1, us1)
        } else {
            xav_t2_check_calls_loop(arch, fn_name, tail(recs), (if pairp(acs) { tail(acs) } else { None }), imap, n, out_bytes, pset, snaps, uc1, us1)
        }
    }
}

/// Reject any `[sp + disp]` overlapping `[0, out-bytes)` store at base `sp` depth not covered by `used` (ignoring
/// AArch64 temporary `(sub-i 31 31 16) (str-x 16 31 0)` scratch spills).
// local
fn xav_t2_check_no_stray_out_stores(arch: String, fn_name: String, imap: Val, i: i64, n: i64, out_bytes: i64, used: Val) -> Val {
    if ((out_bytes <= 0) || (i >= n)) {
        (true, "OK")
    } else if used.contains_key(i) {
        xav_t2_check_no_stray_out_stores(arch, fn_name, imap, al_wrap((i + 1)), n, out_bytes, used)
    } else {
        let ins = al_vec_ref(imap, i);
        let prev = (if (i > 0) { al_vec_ref(imap, al_wrap((i - 1))) } else { None });
        let a64_tmp_spill = (
            (arch == "a64") &&
            ((ins == vec![sym("str-x"), 16, 31, 0]) && (prev == vec![sym("sub-i"), 31, 31, 16]))
        );
        let hit = (if (al_truthy(&(a64_tmp_spill)) || (!pairp(ins))) { None } else { (if (arch == "a64") { {
            let (is_st, base, lo, hi) = xav_t2_a64_store_span(ins);
            (if al_truthy(&(is_st)) { ((base == 31) && ((lo < out_bytes) && (hi > 0))) } else { None })
        } } else { {
            let (mk, base, disp, w) = xav_amir_mem_info(ins);
            (
                ((mk == 3) || ((mk == 4) || (mk == 5))) &&
                ((base == 4) && ((disp < out_bytes) && (al_wrap((disp + w)) > 0)))
            )
        } }) });
        if al_truthy(&(hit)) {
            (None, concat(fn_name, "@", i.to_string(), ": stray store into Tier-2 outgoing stack area"))
        } else {
            xav_t2_check_no_stray_out_stores(arch, fn_name, imap, al_wrap((i + 1)), n, out_bytes, used)
        }
    }
}

/// True when `imap` contains at least one call instruction (`bl`/`blr` on a64, op `9`/`59` on x64).
// local
fn xav_t2_has_any_call_p(arch: String, imap: Val, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(imap, i);
        if al_truthy(&(if (arch == "a64") {
            (pairp(ins) && (al_eq(head(ins), sym("bl")) || al_eq(head(ins), sym("blr"))))
        } else {
            (pairp(ins) && ((head(ins) == 9) || (head(ins) == 59)))
        })) {
            true
        } else {
            xav_t2_has_any_call_p(arch, imap, al_wrap((i + 1)), n)
        }
    }
}

/// Reject any TC `mv-count` (216), `mv-roots` (232..263), non-zero `mv-marker` (224), or zero `mv-marker` clear in a
/// call-free `raw-mv` function (where no dynamic MV call exists).
// local
fn xav_t2_check_raw_mv_no_tc(arch: String, fn_name: String, imap: Val, i: i64, n: i64) -> Val {
    let has_call = xav_t2_has_any_call_p(arch, imap, 0, n);
    xav_t2_check_raw_mv_no_tc_loop(arch, fn_name, imap, i, n, has_call)
}

/// Tail loop of xav-t2-check-raw-mv-no-tc.
// local
fn xav_t2_check_raw_mv_no_tc_loop(arch: String, fn_name: String, imap: Val, i: i64, n: i64, has_call: bool) -> Val {
    if (i >= n) {
        (true, "OK")
    } else {
        let ins = al_vec_ref(imap, i);
        let hit = (if (!pairp(ins)) { None } else { (if (arch == "a64") { {
            let (is_st, base, lo, hi) = xav_t2_a64_store_span(ins);
            if (al_truthy(&(is_st)) && (base == 28) && (lo < 264) && (hi > 216)) {
                (!(al_truthy(&(has_call)) &&
                    (al_eq(head(ins), sym("str-x")) || al_eq(head(ins), sym("stur-x"))) &&
                    (nth(1, ins) == 31) &&
                    (lo == 224)))
            } else {
                None
            }
        } } else { (if ((head(ins) == 71) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            (nth(1, ins) < 264) &&
            (al_wrap((nth(1, ins) + 8)) > 216)) { {
            let off = nth(1, ins);
            let reg = nth(2, ins);
            let prev = (if (i > 0) { al_vec_ref(imap, al_wrap((i - 1))) } else { None });
            let zero_clr = (if al_truthy(&(has_call)) { ((off == 224) && (prev == vec![163, reg, reg])) } else { None });
            (!al_truthy(&(zero_clr)))
        } } else { (if ((head(ins) == 150) &&
            (xav_list_len(ins) >= 3) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            (nth(1, ins) < 264) &&
            (al_wrap((nth(1, ins) + 8)) > 216)) { (!(al_truthy(&(has_call)) && (nth(1, ins) == 224) && (nth(2, ins) == 0))) } else { None }) }) }) });
        if al_truthy(&(hit)) {
            (None, concat(fn_name, "@", i.to_string(), ": raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)"))
        } else {
            xav_t2_check_raw_mv_no_tc_loop(arch, fn_name, imap, al_wrap((i + 1)), n, has_call)
        }
    }
}

/// True when AIR-L function `afn` requires Tier-2 or `raw-mv` evidence.
// local
fn xav_t2_air_fn_needs_ev_p(arch: String, afn: Val) -> bool {
    if afn.is_none() {
        None
    } else {
        let parts = xav_t2_air_fn_parts(afn);
        if parts.is_none() {
            None
        } else {
            let attrs = nth(2, parts);
            let acalls = xav_t2_scan_air_calls(arch, nth(3, parts), None, 0, None);
            al_or(
                xav_t2_conv_has_p(attrs, "raw-f64-v2"),
                || al_or(
                    xav_t2_conv_has_p(attrs, "raw-mv"),
                    || (if pairp(nth(0, acalls)) { true } else { nth(2, acalls) })
                )
            )
        }
    }
}

/// Core Tier-2 + raw-mv verifier for one bound MIR entry `fent` against its bound AIR-L function `afn`.
// local
fn xav_tier2_verify_bound(arch: String, fent: Vec<Val>, imap: Val, afn: Val, v2_p: bool, has_lmod: bool, lbl_to_air: Val) -> (bool, String) {
    let flen = xav_list_len(fent);
    let fn_name = (if (pairp(fent) && stringp(nth(0, fent))) { nth(0, fent) } else { "?" });
    let tot_bytes = if (pairp(fent) && (flen >= 3) && al_truthy(&(fixnump(nth(2, fent))))) {
        nth(2, fent)
    } else {
        0
    };
    let need_t2 = al_or(
        (if al_truthy(&(v2_p)) { has_lmod } else { None }),
        || xav_t2_air_fn_needs_ev_p(arch, afn)
    );
    if ((flen < 7) && al_truthy(&(need_t2))) {
        (None, concat(fn_name, ": missing required (ev 1 (tier2-v1 ...)) evidence"))
    } else if (flen < 7) {
        (true, "OK")
    } else {
        let t2 = xav_t2_find_section(nth(6, fent));
        if (t2.is_none() && (!al_truthy(&(need_t2)))) {
            (true, "OK")
        } else if t2.is_none() {
            (None, concat(fn_name, ": (ev 1 ...) evidence missing required (tier2-v1 ...) section"))
        } else if (!(xav_list_len(t2) == 7)) {
            (None, concat(fn_name, ": malformed (tier2-v1 ...) section (expected 7 elements)"))
        } else {
            let sig = nth(1, t2);
            let lay_cl = nth(2, t2);
            let m_in = nth(3, t2);
            let out_b = nth(4, t2);
            let ec = nth(5, t2);
            let cs = nth(6, t2);
            let sig_ok = (
                pairp(sig) &&
                (
                    (xav_list_len(sig) == 4) &&
                    (
                        (xav_air_id(head(sig)) == "sig") &&
                        (
                            pairp(nth(1, sig)) &&
                            (
                                (xav_air_id(head(nth(1, sig))) == "params") &&
                                (pairp(nth(2, sig)) && (xav_air_id(head(nth(2, sig))) == "rets"))
                            )
                        )
                    )
                )
            );
            let lay_ok = if pairp(lay_cl) {
                if (xav_air_id(head(lay_cl)) == "layout") {
                    (if al_truthy(&(fixnump(m_in))) { fixnump(out_b) } else { None })
                } else {
                    None
                }
            } else {
                None
            };
            if (!(al_truthy(&(sig_ok)) && al_truthy(&(lay_ok)))) {
                (None, concat(fn_name, ": malformed tier2-v1 sig/layout header"))
            } else if afn.is_none() {
                let sig_conv = nth(3, sig);
                if ((!al_truthy(&(has_lmod))) && (xav_air_id(sig_conv) == "legacy") && (m_in == 0) && (out_b == 0)) {
                    let recomp = xav_t2_recompute_layout(arch, sig_conv, tail(nth(1, sig)));
                    if al_truthy(&(xav_t2_layout_eq_p(tail(lay_cl), head(recomp)))) {
                        (true, "OK")
                    } else {
                        (None, concat(fn_name, ": tier2-v1 layout disagrees with recomputed signature layout"))
                    }
                } else {
                    (None, concat(fn_name, ": tier2-v1 evidence requires a bound AIR-L function"))
                }
            } else {
                let parts = xav_t2_air_fn_parts(afn);
                let air_preps = nth(0, parts);
                let air_rreps = nth(1, parts);
                let air_conv = xav_t2_air_conv(nth(2, parts));
                let air_blks = nth(3, parts);
                let sig_preps = tail(nth(1, sig));
                let sig_rreps = tail(nth(2, sig));
                let sig_conv = nth(3, sig);
                let recomp = xav_t2_recompute_layout(arch, air_conv, air_preps);
                let exp_rows = head(recomp);
                let exp_min = tail(recomp);
                let acalls = xav_t2_scan_air_calls(arch, air_blks, None, 0, None);
                let air_call_list = nth(0, acalls);
                let exp_ob = xav_t2_bytes(nth(1, acalls));
                let pinfo = if (exp_min == 0) {
                    None
                } else {
                    xav_t2_in_param_info(nth(2, afn), exp_rows, air_blks, HashMap::new(), HashMap::new(), 0)
                };
                let slot_m = (if pinfo.is_none() { HashMap::new() } else { nth(0, pinfo) });
                let live_in = (if pinfo.is_none() { 0 } else { nth(2, pinfo) });
                if (!(al_truthy(&(xav_t2_reps_eq_p(sig_preps, air_preps))) &&
                    al_truthy(&(xav_t2_reps_eq_p(sig_rreps, air_rreps))) &&
                    al_truthy(&(xav_t2_conv_eq_p(sig_conv, air_conv))))) {
                    (None, concat(fn_name, ": tier2-v1 sig disagrees with bound AIR-L function header"))
                } else if (!(al_truthy(&(xav_t2_layout_eq_p(tail(lay_cl), exp_rows))))) {
                    (None, concat(fn_name, ": tier2-v1 layout disagrees with recomputed signature layout"))
                } else if (!(m_in == exp_min)) {
                    (None, concat(fn_name, ": tier2-v1 M-IN disagrees with recomputed layout"))
                } else if al_truthy(&(nth(2, acalls))) {
                    (None, concat(fn_name, ": forbidden Tier-2 tailcall in AIR-L"))
                } else if (!(out_b == exp_ob)) {
                    (None, concat(fn_name, ": tier2-v1 OUT-BYTES disagrees with derived AIR-L Tier-2 calls"))
                } else {
                    let raw_mv_p = xav_t2_conv_has_p(air_conv, "raw-mv");
                    let need_imap = if (m_in > 0) {
                        true
                    } else {
                        if (out_b > 0) {
                            true
                        } else {
                            if pairp(air_call_list) {
                                true
                            } else {
                                if al_truthy(&(raw_mv_p)) {
                                    raw_mv_p
                                } else {
                                    if (pairp(cs) && pairp(tail(cs))) {
                                        true
                                    } else {
                                        (if pairp(ec) { xav_t2_at_least_p(ec, 4) } else { None })
                                    }
                                }
                            }
                        }
                    };
                    let imap1 = (if (!al_truthy(&(need_imap))) { vec![] } else { (if vecp(imap) { imap } else { {
                        let ins = (if (pairp(fent) && (flen >= 5)) { nth(4, fent) } else { None });
                        if pairp(ins) {
                            xav_t2_list_to_vec(ins)
                        } else {
                            vec![]
                        }
                    } }) });
                    let (ok1, msg1, cdefs) = xav_t2_check_entry(arch, fn_name, ec, m_in, live_in, slot_m, imap1);
                    if (!al_truthy(&(ok1))) {
                        (None, msg1)
                    } else {
                        let want_s = if (pairp(cs) && pairp(tail(cs)) && (xav_air_id(head(cs)) == "calls")) {
                            xav_t2_collect_store_idxs(tail(cs), HashMap::new())
                        } else {
                            HashMap::new()
                        };
                        let has_ws = (want_s.len() > 0);
                        let rmap = (if al_truthy(&(has_ws)) { xav_t2_rodata_map(nth(6, fent)) } else { HashMap::new() });
                        let pro_sp = if (!al_truthy(&(has_ws))) {
                            None
                        } else {
                            xav_t2_prove_frame_sp(arch, imap1, 0, imap1.len(), None, None, true, None)
                        };
                        let tmap0 = if (!al_truthy(&(has_ws))) {
                            HashMap::new()
                        } else {
                            xav_t2_seed_entry_tokens(arch, nth(2, afn), exp_rows, map_put(map_put(HashMap::new(), "hclean", "1"), "f64clean", "1"))
                        };
                        let (ok_s, msg_s, snaps) = if (!al_truthy(&(has_ws))) {
    (true, "OK", HashMap::new())
} else {
    xav_t2_run_tokens_cfg(arch, fn_name, fent, imap1, cdefs, rmap, pro_sp, lbl_to_air, want_s, tmap0)
};
                        if (!al_truthy(&(ok_s))) {
                            (None, msg_s)
                        } else {
                            let air_toks = if pairp(air_call_list) {
                                xav_t2_build_air_tokens(nth(2, afn), air_blks)
                            } else {
                                HashMap::new()
                            };
                            let (ok2, msg2) = xav_t2_check_calls(arch, fn_name, cs, air_call_list, out_b, tot_bytes, imap1, air_toks, snaps);
                            if (!al_truthy(&(ok2))) {
                                (None, msg2)
                            } else if al_truthy(&(raw_mv_p)) {
                                xav_t2_check_raw_mv_no_tc(arch, fn_name, imap1, 0, imap1.len())
                            } else {
                                (true, "OK")
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Fill mutable `!vec` `v` from index `i` with elements of list `xs` in O(N) in place.
// local
// !unique: v: (!vec any)
fn xav_t2_fill_vec(xs: Val, v: Vec<Val>, i: i64) -> Vec<Val> {
    if (!pairp(xs)) {
        v
    } else {
        xav_t2_fill_vec(tail(xs), map_put(v, i, head(xs)), al_wrap((i + 1)))
    }
}

/// Convert proper list `xs` into a vector of the same elements in O(N).
// local
fn xav_t2_list_to_vec(xs: Val) -> Vec<Val> {
    let n = xav_list_len(xs);
    if (n <= 0) {
        vec![]
    } else {
        xav_t2_fill_vec(xs, vec![None; (n) as usize], 0)
    }
}

/// Count leading GPR `val` return lanes in `rreps` (ignoring `f64` lanes, stopping at any non-`val` GPR like `i64`).
// local
fn xav_t2_raw_mv_val_prefix(rreps: Val, acc: i64) -> i64 {
    if (!pairp(rreps)) {
        acc
    } else {
        let id = xav_air_id(head(rreps));
        if ((id == "f64") || (id == "f32")) {
            xav_t2_raw_mv_val_prefix(tail(rreps), acc)
        } else if (id == "val") {
            xav_t2_raw_mv_val_prefix(tail(rreps), al_wrap((acc + 1)))
        } else {
            acc
        }
    }
}

/// Bitmask of the first `nv` x86-64 GPR return registers (`rax=0, rdx=2, rcx=1, r8=8`).
// local
fn xav_t2_x64_ret_mask(nv: i64) -> i64 {
    if (nv <= 0) {
        0
    } else if (nv == 1) {
        1
    } else if (nv == 2) {
        5
    } else if (nv == 3) {
        7
    } else {
        263
    }
}

/// Bitmask of incoming x86-64 GPR argument registers for `ng` GPR parameters (`rdi=7, rsi=6, rdx=2, rcx=1, r8=8, r9=9`).
// local
fn xav_t2_x64_entry_gpr_mask(preps: Val, gi: i64, acc: i64) -> i64 {
    if ((!pairp(preps)) || (gi >= 6)) {
        acc
    } else if (al_truthy(&(xav_t2_rep_fp_p(head(preps)))) || al_truthy(&(xav_t2_rep_simd_p(head(preps))))) {
        xav_t2_x64_entry_gpr_mask(tail(preps), gi, acc)
    } else {
        xav_t2_x64_entry_gpr_mask(tail(preps), al_wrap((gi + 1)), (acc | al_wrap((1 << (xav_t2_x64_gpr_arg(gi) & 63)))))
    }
}

/// Intersect two frame-slot sets (`disp -> t`).
// local
fn xav_t2_set_inter(ks: Val, a: Val, b: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        acc
    } else {
        let k = head(ks);
        xav_t2_set_inter(tail(ks), a, b, (if b.contains_key(k) { map_put(acc, k, true) } else { acc }))
    }
}

/// Update must-defined GPR bitmask `defs` across x86-64 direct call `(9 tgt)` using `cand`, `mvmin`, and `(rax-only . cca-set)`.
// local
fn xav_t2_x64_call_defs(tgt: Val, defs: i64, cand: Val, mvmin: Val, rt_p: Val) -> i64 {
    if (tgt == "rt_x64_wr_slow") {
        (defs & 63487)
    } else if (stringp(tgt) && head(rt_p).contains_key(tgt)) {
        (defs | 1)
    } else if (stringp(tgt) && tail(rt_p).contains_key(tgt)) {
        ((defs & 65465) | 1)
    } else if (stringp(tgt) && al_truthy(&(xav_str_ends_with_p(tgt, "$f64")))) {
        (defs & 61480)
    } else {
        let ntgt = (if stringp(tgt) { xav_norm_callee_fn(tgt) } else { None });
        let c1 = (if (stringp(ntgt) && cand.contains_key(ntgt)) { cand.get(ntgt) } else { 1 });
        let c2 = (if (stringp(ntgt) && mvmin.contains_key(ntgt)) { mvmin.get(ntgt) } else { 1 });
        let cnv = (if (c1 > c2) { c1 } else { c2 });
        ((defs & 61480) | xav_t2_x64_ret_mask(cnv))
    }
}

/// Step must-defined GPR bitmask `defs` and must-written `[rbp+disp]` frame-slot set `slots` through x86-64 basic
/// block `[i, end)` under candidate `raw-mv` map `cand` and already-verified `mvmin`. Returns `(values ok out-defs out-slots)`.
// local
fn xav_t2_cfg_blk_step(imap: Val, i: i64, end: i64, need: i64, defs: i64, slots: Val, cand: Val, mvmin: Val, rt_p: Val) -> (bool, i64, HashMap<Val, Val>) {
    if (i >= end) {
        (true, defs, slots)
    } else {
        let ins = al_vec_ref(imap, i);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        if (op == 21) {
            if ((defs & need) == need) {
                xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, defs, slots, cand, mvmin, rt_p)
            } else {
                (None, defs, slots)
            }
        } else if (op == 9) {
            let tgt = (if (pairp(tail(ins)) && stringp(nth(1, ins))) { nth(1, ins) } else { None });
            let d1 = xav_t2_x64_call_defs(tgt, defs, cand, mvmin, rt_p);
            xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, d1, slots, cand, mvmin, rt_p)
        } else if (op == 59) {
            xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, ((defs & 61480) | 1), slots, cand, mvmin, rt_p)
        } else if ((op == 141) &&
            (xav_list_len(ins) >= 2) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            (i > 0) &&
            al_truthy(&({
                let prev = al_vec_ref(imap, al_wrap((i - 1)));
                (
                    pairp(prev) &&
                    ((head(prev) == 140) && ((xav_list_len(prev) >= 3) && (nth(2, prev) == nth(1, ins))))
                )
            }))) {
            let dst = nth(1, ins);
            let d1 = (defs | al_wrap((1 << (dst & 63))));
            xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, d1, (if (dst == 5) { HashMap::new() } else { slots }), cand, mvmin, rt_p)
        } else if ((op == 76) &&
            (xav_list_len(ins) >= 4) &&
            (nth(1, ins) == "le") &&
            al_truthy(&(fixnump(nth(2, ins)))) &&
            al_truthy(&(fixnump(nth(3, ins)))) &&
            (i > 0)) {
            let dst = nth(2, ins);
            let src = nth(3, ins);
            let prev = al_vec_ref(imap, al_wrap((i - 1)));
            let mv_k = (if (dst == 2) { 1 } else { (if (dst == 1) { 2 } else { (if (dst == 8) { 3 } else { -1 }) }) });
            let mv_cmov = ((mv_k > 0) && ((prev == vec![10, 11, mv_k]) && (!((defs & al_wrap((1 << (src & 63)))) == 0))));
            let d1 = (if al_truthy(&(mv_cmov)) { (defs | al_wrap((1 << (dst & 63)))) } else { defs });
            xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, d1, slots, cand, mvmin, rt_p)
        } else if ((op == 3) &&
            (xav_list_len(ins) >= 4) &&
            (nth(1, ins) == 5) &&
            al_truthy(&(fixnump(nth(2, ins)))) &&
            al_truthy(&(fixnump(nth(3, ins))))) {
            let disp = nth(2, ins);
            let src = nth(3, ins);
            let known = ((defs | 12304) & 65535);
            let src_ok = (!((known & al_wrap((1 << (src & 63)))) == 0));
            let s1 = (if al_truthy(&(src_ok)) { map_put(slots, disp, true) } else { map_del(slots, disp) });
            xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, defs, s1, cand, mvmin, rt_p)
        } else if ((op == 142) &&
            (xav_list_len(ins) >= 4) &&
            (nth(1, ins) == 5) &&
            al_truthy(&(fixnump(nth(2, ins))))) {
            xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, defs, map_put(slots, nth(2, ins), true), cand, mvmin, rt_p)
        } else if ((op == 2) &&
            (xav_list_len(ins) >= 4) &&
            al_truthy(&(fixnump(nth(1, ins)))) &&
            (nth(2, ins) == 5) &&
            al_truthy(&(fixnump(nth(3, ins))))) {
            let dst = nth(1, ins);
            let disp = nth(3, ins);
            let bit = al_wrap((1 << (dst & 63)));
            let d1 = (if slots.contains_key(disp) { (defs | bit) } else { (defs & (bit ^ 65535)) });
            xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, d1, (if (dst == 5) { HashMap::new() } else { slots }), cand, mvmin, rt_p)
        } else {
            let (rm, wm, _xr, _xw) = xav_amir_rw_masks(ins);
            let full_w = (!((op == 76) || (op == 140) || (op == 78) || (op == 139) || (op == 53)));
            let rm16 = (rm & 65535);
            let wm16 = (wm & 65535);
            let known = ((defs | 12304) & 65535);
            let undef_r = (rm16 & (known ^ 65535));
            let d1 = (if (al_truthy(&(full_w)) && (undef_r == 0)) { (defs | wm16) } else { (if (!(undef_r == 0)) { (defs & (wm16 ^ 65535)) } else { defs }) });
            let s1 = (if (!((wm & 32) == 0)) { HashMap::new() } else { slots });
            xav_t2_cfg_blk_step(imap, al_wrap((i + 1)), end, need, d1, s1, cand, mvmin, rt_p)
        }
    }
}

/// Propagate `(out-defs . out-slots)` to every CFG successor in `succs` using must-def meet, returning `(values in-m wl)`.
// local
fn xav_t2_cfg_meet_succs(succs: Val, out_defs: i64, out_slots: Val, in_m: Val, wl: Val) -> Val {
    if (!pairp(succs)) {
        (in_m, wl)
    } else {
        let s = head(succs);
        if (!in_m.contains_key(s)) {
            xav_t2_cfg_meet_succs(tail(succs), out_defs, out_slots, map_put(in_m, s, cons(out_defs, out_slots)), cons(s, wl))
        } else {
            let old = in_m.get(s);
            let od = head(old);
            let os = tail(old);
            let nd = (od & out_defs);
            let ns = xav_t2_set_inter(map_keys(os), os, out_slots, HashMap::new());
            if ((nd == od) && (ns.len() == os.len())) {
                xav_t2_cfg_meet_succs(tail(succs), out_defs, out_slots, in_m, wl)
            } else {
                xav_t2_cfg_meet_succs(tail(succs), out_defs, out_slots, map_put(in_m, s, cons(nd, ns)), cons(s, wl))
            }
        }
    }
}

/// Forward must-def CFG worklist checking that every reachable `ret` defines all bits in `need`.
// local
fn xav_t2_cfg_wl(wl: Val, in_m: Val, need: i64, nb: i64, bmap: Val, imap: Val, llist: Val, l2b: Val, fn_name: String, has_jtbl: bool, jmap: Val, cand: Val, mvmin: Val, rt_p: Val, fuel: i64) -> bool {
    if wl.is_none() {
        true
    } else if (fuel <= 0) {
        None
    } else {
        let b = head(wl);
        let br = al_at(bmap, b);
        let st0 = in_m.get(b);
        let (ok, out_d, out_s) = xav_t2_cfg_blk_step(imap, head(br), tail(br), need, head(st0), tail(st0), cand, mvmin, rt_p);
        if (!al_truthy(&(ok))) {
            None
        } else {
            let (succs, _ij, err, _dt) = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap);
            if (!err.is_none()) {
                None
            } else {
                let (in_m1, wl1) = xav_t2_cfg_meet_succs(succs, out_d, out_s, in_m, tail(wl));
                xav_t2_cfg_wl(wl1, in_m1, need, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap, cand, mvmin, rt_p, al_wrap((fuel - 1)))
            }
        }
    }
}

/// Seed every address-taken local label block `(15 dst lbl)` in `imap[i..n)` with zero must-def state `(0 . {})`
/// into `(values in-m wl)` so catch handlers and their post-join successors are checked by `xav-t2-cfg-wl`.
// local
fn xav_t2_seed_x64_addr_blks(imap: Val, i: i64, n: i64, l2b: Val, in_m: Val, wl: Val) -> Val {
    if (i >= n) {
        (in_m, wl)
    } else {
        let ins = al_vec_ref(imap, i);
        let hb = xav_t2_inst_addr_blk("x64", ins, l2b);
        if ((hb >= 0) && (!in_m.contains_key(hb))) {
            xav_t2_seed_x64_addr_blks(imap, al_wrap((i + 1)), n, l2b, map_put(in_m, hb, cons(0, HashMap::new())), cons(hb, wl))
        } else {
            xav_t2_seed_x64_addr_blks(imap, al_wrap((i + 1)), n, l2b, in_m, wl)
        }
    }
}

/// Path-sensitive CFG must-def check for x86-64 MIR entry `fe`: every path to every `ret` must define all `nv` GPR
/// return registers (`rax`, `rdx`, `rcx`, `r8`). Fails closed on missing `icache`, unresolved CFG edges, or fuel limit.
// local
fn xav_t2_x64_ret_paths_ok_p(fn_name: String, fe: Val, nv: i64, entry_m: i64, icache: Val, cand: Val, mvmin: Val, rt_p: Val) -> bool {
    let idx_res = (if ((!icache.is_none()) && icache.contains_key(fn_name)) { icache.get(fn_name) } else { None });
    if idx_res.is_none() {
        None
    } else {
        let imap = nth(1, idx_res);
        let bmap = nth(2, idx_res);
        let nb = nth(3, idx_res);
        let l2b = nth(4, idx_res);
        let llist = nth(5, idx_res);
        let has_jtbl = ((xav_list_len(fe) >= 6) && pairp(nth(5, fe)));
        let jmap = if al_truthy(&(has_jtbl)) {
            {
                let (jok, _je, jm, _cl) = xav_amir_build_jtbl_map(nth(5, fe), l2b, fn_name, HashMap::new(), HashMap::new());
                if al_truthy(&(jok)) {
                    jm
                } else {
                    HashMap::new()
                }
            }
        } else {
            HashMap::new()
        };
        let need = xav_t2_x64_ret_mask(nv);
        if (nb <= 0) {
            None
        } else {
            let (in_m0, wl0) = xav_t2_seed_x64_addr_blks(imap, 0, imap.len(), l2b, map_put(HashMap::new(), 0, cons(entry_m, HashMap::new())), vec![0]);
            xav_t2_cfg_wl(wl0, in_m0, need, nb, bmap, imap, llist, l2b, fn_name, has_jtbl, jmap, cand, mvmin, rt_p, al_wrap((64 + al_wrap((nb * 16)))))
        }
    }
}

/// Collect candidate `raw-mv` entries from `fents` + bound `lmod` AIR-L headers: `(values cand meta)`.
// local
fn xav_t2_seed_mvmin_cands(fents: Val, pos_afns: Val, fmap: Val, cand: Val, meta: Val) -> Val {
    if (!pairp(fents)) {
        (cand, meta)
    } else {
        let fe = head(fents);
        let pos_afn = (if pairp(pos_afns) { head(pos_afns) } else { None });
        let fn_name = (if (pairp(fe) && stringp(nth(0, fe))) { nth(0, fe) } else { None });
        if (!stringp(fn_name)) {
            xav_t2_seed_mvmin_cands(tail(fents), (if pairp(pos_afns) { tail(pos_afns) } else { None }), fmap, cand, meta)
        } else {
            let (ok, _msg, afn) = xav_t2_bind_one_air_fn(fe, fn_name, fmap, pos_afn, true);
            let parts = (if (al_truthy(&(ok)) && (!afn.is_none())) { xav_t2_air_fn_parts(afn) } else { None });
            let air_conv = (if parts.is_none() { "legacy" } else { xav_t2_air_conv(nth(2, parts)) });
            let nv = if ((!parts.is_none()) && al_truthy(&(xav_t2_conv_has_p(air_conv, "raw-mv")))) {
                xav_t2_raw_mv_val_prefix(nth(1, parts), 0)
            } else {
                0
            };
            let entry_m = (if parts.is_none() { 12304 } else { (12304 | xav_t2_x64_entry_gpr_mask(nth(0, parts), 0, 0)) });
            xav_t2_seed_mvmin_cands(tail(fents), (if pairp(pos_afns) { tail(pos_afns) } else { None }), fmap, (if (nv >= 2) { map_put(cand, fn_name, nv) } else { cand }), (if (nv >= 2) { cons(vec![fn_name, nv, entry_m, fe], meta) } else { meta }))
        }
    }
}

/// One greatest-fixpoint pruning pass of candidate `raw-mv` map `cand` via path-sensitive CFG must-def checks.
// local
fn xav_t2_mvmin_cfg_pass(meta: Val, cand: Val, mvmin: Val, icache: Val, rt_p: Val, chg: bool) -> Val {
    if (!pairp(meta)) {
        (cand, chg)
    } else {
        let m = head(meta);
        let fn_name = nth(0, m);
        if (!cand.contains_key(fn_name)) {
            xav_t2_mvmin_cfg_pass(tail(meta), cand, mvmin, icache, rt_p, chg)
        } else if al_truthy(&(xav_t2_x64_ret_paths_ok_p(fn_name, nth(3, m), nth(1, m), nth(2, m), icache, cand, mvmin, rt_p))) {
            xav_t2_mvmin_cfg_pass(tail(meta), cand, mvmin, icache, rt_p, chg)
        } else {
            xav_t2_mvmin_cfg_pass(tail(meta), map_del(cand, fn_name), mvmin, icache, rt_p, true)
        }
    }
}

/// Iterate path-sensitive CFG must-def pruning to its greatest fixpoint (fails closed to empty map on fuel exhaustion).
// local
fn xav_t2_mvmin_cfg_fix(meta: Val, cand: Val, mvmin: Val, icache: Val, rt_p: Val, steps: i64) -> Val {
    if (steps <= 0) {
        HashMap::new()
    } else {
        let (c2, chg) = xav_t2_mvmin_cfg_pass(meta, cand, mvmin, icache, rt_p, None);
        if al_truthy(&(chg)) {
            xav_t2_mvmin_cfg_fix(meta, c2, mvmin, icache, rt_p, al_wrap((steps - 1)))
        } else {
            c2
        }
    }
}

/// Merge verified `raw-mv` counts from `cand` into `mvmin` (taking max per function).
// local
fn xav_t2_merge_mvmin(ks: Val, cand: Val, mvmin: Val) -> Val {
    if (!pairp(ks)) {
        mvmin
    } else {
        let k = head(ks);
        let nv = cand.get(k);
        let cur = al_map_get_or(mvmin, k, 0);
        xav_t2_merge_mvmin(tail(ks), cand, (if (nv > cur) { map_put(mvmin, k, nv) } else { mvmin }))
    }
}

/// Collect direct/indirect/conditional tailcall targets of x86-64 MIR `imap` (`op 5/6/7/8` to any non-local non-trap
/// target, or non-jump-table `op 60` as `'indirect`); targets outside `fset` (such as `rt_*` helpers) record `'indirect`.
// local
fn xav_t2_x64_tail_edges(imap: Val, i: i64, n: i64, l2b: Val, fset: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(imap, i);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        if ((op == 5) || (op == 6) || (op == 7) || (op == 8)) {
            let tgt = (if ((op == 5) || (op == 6)) { (if (xav_list_len(ins) >= 3) { nth(2, ins) } else { None }) } else { (if pairp(tail(ins)) { nth(1, ins) } else { None }) });
            if (tgt.is_none() || l2b.contains_key(xav_lbl_key(tgt)) || al_truthy(&(xav_trap_label_p(tgt)))) {
                xav_t2_x64_tail_edges(imap, al_wrap((i + 1)), n, l2b, fset, acc)
            } else if (stringp(tgt) && fset.contains_key(tgt)) {
                xav_t2_x64_tail_edges(imap, al_wrap((i + 1)), n, l2b, fset, cons(tgt, acc))
            } else {
                xav_t2_x64_tail_edges(imap, al_wrap((i + 1)), n, l2b, fset, cons(sym("indirect"), acc))
            }
        } else if (op == 60) {
            let (_jl, tlbl) = xav_amir_jtbl_load_site(imap, 0, al_wrap((i - 1)), xav_i1(ins), 3);
            if tlbl.is_none() {
                xav_t2_x64_tail_edges(imap, al_wrap((i + 1)), n, l2b, fset, cons(sym("indirect"), acc))
            } else {
                xav_t2_x64_tail_edges(imap, al_wrap((i + 1)), n, l2b, fset, acc)
            }
        } else {
            xav_t2_x64_tail_edges(imap, al_wrap((i + 1)), n, l2b, fset, acc)
        }
    }
}

/// Collect `(fn-name . targets)` tail-edge list across `fents` using indexed `(imap, l2b)` from `icache`.
// local
fn xav_t2_collect_tail_edges(fents: Val, fset: Val, icache: Val, acc: Val) -> Val {
    if (!pairp(fents)) {
        acc
    } else {
        let fe = head(fents);
        let fn_name = (if (pairp(fe) && stringp(nth(0, fe))) { nth(0, fe) } else { None });
        let idx_res = if (stringp(fn_name) && (!icache.is_none()) && icache.contains_key(fn_name)) {
            icache.get(fn_name)
        } else {
            None
        };
        let ts = if idx_res.is_none() {
            (if stringp(fn_name) { vec![sym("indirect")] } else { None })
        } else {
            xav_t2_x64_tail_edges(nth(1, idx_res), 0, nth(0, idx_res), nth(4, idx_res), fset, None)
        };
        xav_t2_collect_tail_edges(tail(fents), fset, icache, (if ts.is_none() { acc } else { cons(cons(fn_name, ts), acc) }))
    }
}

/// Minimum `mvmin` count across tailcall targets `ts` (indirect or unknown -> 1).
// local
fn xav_t2_mvmin_tcs(ts: Val, mvmin: Val, acc: i64) -> i64 {
    if (!pairp(ts)) {
        acc
    } else {
        let t0 = head(ts);
        let ck = (if stringp(t0) { al_map_get_or(mvmin, t0, 1) } else { 1 });
        xav_t2_mvmin_tcs(tail(ts), mvmin, (if (ck < acc) { ck } else { acc }))
    }
}

/// One greatest-fixpoint pruning pass of `mvmin` over tail-call edges `edges`.
// local
fn xav_t2_mvmin_pass(edges: Val, mvmin: Val, chg: bool) -> Val {
    if (!pairp(edges)) {
        (mvmin, chg)
    } else {
        let e = head(edges);
        let fn_ = head(e);
        let ov = al_map_get_or(mvmin, fn_, 1);
        let nv = xav_t2_mvmin_tcs(tail(e), mvmin, ov);
        if (nv == ov) {
            xav_t2_mvmin_pass(tail(edges), mvmin, chg)
        } else {
            xav_t2_mvmin_pass(tail(edges), (if (nv <= 1) { map_del(mvmin, fn_) } else { map_put(mvmin, fn_, nv) }), true)
        }
    }
}

/// Iterate `mvmin` tail-edge fixpoint to convergence (fails closed to empty map on fuel exhaustion).
// local
fn xav_t2_mvmin_fix(edges: Val, mvmin: Val, steps: i64) -> Val {
    if (steps <= 0) {
        HashMap::new()
    } else {
        let (m2, chg) = xav_t2_mvmin_pass(edges, mvmin, None);
        if al_truthy(&(chg)) {
            xav_t2_mvmin_fix(edges, m2, al_wrap((steps - 1)))
        } else {
            m2
        }
    }
}

/// Build set of all MIR function names in `fents`.
// local
fn xav_t2_fn_name_set(fents: Val, acc: Val) -> Val {
    if (!pairp(fents)) {
        acc
    } else {
        let fe = head(fents);
        xav_t2_fn_name_set(tail(fents), (if (pairp(fe) && stringp(nth(0, fe))) { map_put(acc, nth(0, fe), true) } else { acc }))
    }
}

/// Augment `mvmin` map ONLY from bound AIR-L `raw-mv` headers whose CFG passes path-sensitive must-def checks along
/// every path to every `ret`, then re-run the tail-edge greatest fixpoint (never trusts dumped `tier2-v1` `sig`).
pub fn xav_t2_seed_raw_mv_mvmin(fents: Val, lmod: Val, mvmin: Val, icache: Val) -> Val {
    let afns = xav_t2_lmod_funcs(lmod);
    if (afns.is_none() || (!pairp(fents))) {
        mvmin
    } else {
        let fmap = xav_t2_air_fn_map(afns, HashMap::new());
        let pos_ok = (xav_list_len(fents) == xav_list_len(afns));
        let (cand0, meta) = xav_t2_seed_mvmin_cands(fents, (if al_truthy(&(pos_ok)) { afns } else { None }), fmap, HashMap::new(), None);
        if (cand0.len() == 0) {
            mvmin
        } else {
            let rt_p = cons(xav_rt_rax_only_set(), xav_rt_cca_preserve_set());
            let cand1 = xav_t2_mvmin_cfg_fix(meta, cand0, mvmin, icache, rt_p, al_wrap((2 + cand0.len())));
            let m1 = xav_t2_merge_mvmin(map_keys(cand1), cand1, mvmin);
            let fset = xav_t2_fn_name_set(fents, HashMap::new());
            let edges = xav_t2_collect_tail_edges(fents, fset, icache, None);
            if edges.is_none() {
                m1
            } else {
                xav_t2_mvmin_fix(edges, m1, al_wrap((2 + al_wrap((3 * xav_list_len(fents))))))
            }
        }
    }
}

/// Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed 1-to-1 MIR<->AIR binding for `arch`.
pub fn xav_tier2_verify_mod(arch: String, fents: Val, lmod: Val, v2_p: bool) -> (bool, String) {
    let afns = xav_t2_lmod_funcs(lmod);
    let has_lmod = pairp(afns);
    let lbl_to_air = xav_t2_lbl_to_air_map(fents, HashMap::new());
    if (!al_truthy(&(has_lmod))) {
        xav_tier2_verify_loop(arch, fents, None, HashMap::new(), HashMap::new(), v2_p, None, lbl_to_air)
    } else {
        let (ok_a, msg_a) = xav_t2_check_air_abi_mod(lmod);
        if (!al_truthy(&(ok_a))) {
            (None, msg_a)
        } else {
            let fmap = xav_t2_air_fn_map(afns, HashMap::new());
            let nf = xav_list_len(fents);
            let na = xav_list_len(afns);
            if ((nf > 0) && (!(nf == na))) {
                (None, concat("MIR entry count (", nf.to_string(), ") disagrees with AIR-L function count (", na.to_string(), ")"))
            } else {
                xav_tier2_verify_loop(arch, fents, afns, fmap, HashMap::new(), v2_p, true, lbl_to_air)
            }
        }
    }
}

/// Tail loop verifying each MIR entry paired 1-to-1 with its bound AIR-L function (positional + tag + no duplicates).
// local
fn xav_tier2_verify_loop(arch: String, fents: Val, pos_afns: Val, fmap: Val, seen_afns: Val, v2_p: bool, has_lmod: bool, lbl_to_air: Val) -> (bool, String) {
    if (!pairp(fents)) {
        (true, "OK")
    } else {
        let fe = head(fents);
        let pos_afn = (if pairp(pos_afns) { head(pos_afns) } else { None });
        let fn_name = (if (pairp(fe) && stringp(nth(0, fe))) { nth(0, fe) } else { "?" });
        let (ok_b, msg_b, afn) = xav_t2_bind_one_air_fn(fe, fn_name, fmap, pos_afn, has_lmod);
        if (!al_truthy(&(ok_b))) {
            (None, msg_b)
        } else {
            let anm = (if (al_truthy(&(has_lmod)) && (!afn.is_none())) { xav_air_id(nth(1, afn)) } else { None });
            if (stringp(anm) && seen_afns.contains_key(anm)) {
                (None, concat(fn_name, ": AIR-L function '", anm, "' already bound to MIR entry '", seen_afns.get(anm), "'"))
            } else {
                let (ok, msg) = xav_tier2_verify_bound(arch, fe, None, afn, v2_p, has_lmod, lbl_to_air);
                if (!al_truthy(&(ok))) {
                    (None, msg)
                } else {
                    xav_tier2_verify_loop(arch, tail(fents), (if pairp(pos_afns) { tail(pos_afns) } else { None }), fmap, (if stringp(anm) { map_put(seen_afns, anm, fn_name) } else { seen_afns }), v2_p, has_lmod, lbl_to_air)
                }
            }
        }
    }
}

/// Collect set of bound AIR-L `raw-mv` function names across MIR entries `fents` (empty map when `lmod` is absent).
// local
fn xav_t2_raw_mv_set_loop(fents: Val, pos_afns: Val, fmap: Val, acc: XaiStrSet) -> XaiStrSet {
    if (!pairp(fents)) {
        acc
    } else {
        let fe = head(fents);
        let pafn = (if pairp(pos_afns) { head(pos_afns) } else { None });
        let next_p = (if pairp(pos_afns) { tail(pos_afns) } else { None });
        let fn_name = (if (pairp(fe) && stringp(nth(0, fe))) { nth(0, fe) } else { None });
        if (!stringp(fn_name)) {
            xav_t2_raw_mv_set_loop(tail(fents), next_p, fmap, acc)
        } else {
            let (ok, _msg, afn) = xav_t2_bind_one_air_fn(fe, fn_name, fmap, pafn, true);
            let parts = (if (al_truthy(&(ok)) && (!afn.is_none())) { xav_t2_air_fn_parts(afn) } else { None });
            let conv = (if parts.is_none() { "legacy" } else { xav_t2_air_conv(nth(2, parts)) });
            xav_t2_raw_mv_set_loop(tail(fents), next_p, fmap, if al_truthy(&(xav_t2_conv_has_p(conv, "raw-mv"))) {
                map_put(acc, fn_name, true)
            } else {
                acc
            })
        }
    }
}

/// Map each bound AIR-L `raw-mv` MIR function name in `fents` to `t` (empty map when `lmod` is absent).
pub fn xav_t2_raw_mv_set(fents: Val, lmod: Val) -> XaiStrSet {
    let afns = (if lmod.is_none() { None } else { xav_t2_lmod_funcs(lmod) });
    if (afns.is_none() || (!pairp(fents))) {
        HashMap::new()
    } else {
        xav_t2_raw_mv_set_loop(fents, (if (xav_list_len(fents) == xav_list_len(afns)) { afns } else { None }), xav_t2_air_fn_map(afns, HashMap::new()), HashMap::new())
    }
}

/// Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed MIR<->AIR binding across all x86-64 entries.
pub fn xav_x64_tier2_verify_mod(fents: Val, lmod: Val, v2_p: bool) -> (bool, String) {
    xav_tier2_verify_mod("x64", fents, lmod, v2_p)
}

/// Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed MIR<->AIR binding across all AArch64 entries.
pub fn xav_a64_tier2_verify_mod(fents: Val, lmod: Val, v2_p: bool) -> (bool, String) {
    xav_tier2_verify_mod("a64", fents, lmod, v2_p)
}

