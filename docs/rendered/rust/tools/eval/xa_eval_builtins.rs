// [Alien pure view (rust) | 179 fns, 0 structs | 12 effectful]
// effects: spawn=1
// Alien `int` is an exact integer; this Rust view spells it i128 (AlienInt): int arithmetic is checked and
// panics past the i128 range, and an integer literal outside it is a compile error.
pub type AlienInt = i128;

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
fn al_f64_fma(a: f64, b: f64, c: f64) -> f64 { f64::mul_add(a, b, c) }
fn al_f32_fma(a: f64, b: f64, c: f64) -> f64 {
    f32::mul_add(a as f32, b as f32, c as f32) as f64
}

/// Wraps a generated builtin argument expression in the matching xae-expect-* runtime type guard.
pub fn xae_bmac_wrap_arg(expr: Val, kind: Val, bname: Val) -> Val {
    let __xar_case_k = kind;
    if __xar_case_k == sym("any") {
        expr
    } else if __xar_case_k == sym("str") {
        vec![sym("xae-expect-str"), expr, bname]
    } else if __xar_case_k == sym("int") {
        vec![sym("xae-expect-int"), expr, bname]
    } else if __xar_case_k == sym("idx") {
        vec![sym("xae-expect-idx"), expr, bname]
    } else if __xar_case_k == sym("cidx") {
        vec![sym("xae-expect-cidx"), expr, bname]
    } else if __xar_case_k == sym("vec") {
        vec![sym("xae-expect-vec"), expr, bname]
    } else if __xar_case_k == sym("map") {
        vec![sym("xae-expect-map"), expr, bname]
    } else if __xar_case_k == sym("pid") {
        vec![sym("xae-expect-pid"), expr, bname]
    } else if __xar_case_k == sym("slice") {
        vec![sym("xae-expect-slice"), expr, bname]
    } else if __xar_case_k == sym("f64") {
        vec![sym("xae-expect-f64"), expr, bname]
    } else if __xar_case_k == sym("f64num") {
        vec![sym("xae-expect-f64num"), expr, bname]
    } else if __xar_case_k == sym("f64num-f64") {
        vec![sym("f64"), vec![sym("xae-expect-f64num"), expr, bname]]
    } else if __xar_case_k == sym("f64vec") {
        vec![sym("xae-expect-f64vec"), expr, bname]
    } else if __xar_case_k == sym("i64vec") {
        vec![sym("xae-expect-i64vec"), expr, bname]
    } else if __xar_case_k == sym("f32vec") {
        vec![sym("xae-expect-f32vec"), expr, bname]
    } else if __xar_case_k == sym("i32vec") {
        vec![sym("xae-expect-i32vec"), expr, bname]
    } else if __xar_case_k == sym("u8vec") {
        vec![sym("xae-expect-u8vec"), expr, bname]
    } else if __xar_case_k == sym("i32") {
        vec![sym("xae-expect-i32"), expr, bname]
    } else if __xar_case_k == sym("u8") {
        vec![sym("xae-expect-u8"), expr, bname]
    } else if __xar_case_k == sym("pvec") {
        vec![sym("xae-expect-pvec"), expr, bname]
    } else {
        panic!("{}", concat("Unknown xae-def-b arg kind: ", kind.to_string()));
    }
}

/// Builds a 0-to-3-arg builtin handler def with arity checking, argument guards, and optional capability annotation.
pub fn xae_bmac_build(fname: Val, bname: Val, caps: Val, op: Val, kinds: Val, asym: Val, gsym: Val) -> Val {
    let body = (if kinds.is_none() { vec![vec![sym("xae-arity0"), asym, bname], vec![op]] } else { (if tail(kinds).is_none() { vec![vec![op, xae_bmac_wrap_arg(vec![sym("xae-arity1"), asym, bname], head(kinds), bname)]] } else { (if tail(tail(kinds)).is_none() { vec![
        vec![sym("xae-arity2"), asym, bname],
        vec![
            op,
            xae_bmac_wrap_arg(vec![sym("car"), asym], head(kinds), bname),
            xae_bmac_wrap_arg(vec![sym("cadr"), asym], head(tail(kinds)), bname)
        ]
    ] } else { (if tail(tail(tail(kinds))).is_none() { vec![
        vec![sym("xae-arity3"), asym, bname],
        vec![
            op,
            xae_bmac_wrap_arg(vec![sym("car"), asym], head(kinds), bname),
            xae_bmac_wrap_arg(vec![sym("cadr"), asym], head(tail(kinds)), bname),
            xae_bmac_wrap_arg(vec![sym("nth"), 2, asym], nth(2, kinds), bname)
        ]
    ] } else { panic!("{}", concat("Unsupported xae-def-b arity for ", bname)) }) }) }) });
    if caps.is_none() {
        cons(sym("def"), cons(fname, cons(vec![asym, gsym], body)))
    } else {
        cons(sym("def"), cons(fname, cons(vec![asym, gsym], cons(caps, body))))
    }
}

/// Defines a pure 0-to-3-arg builtin handler delegating to a native Alien primitive after arity/type checks.
// macro
pub fn xae_def_b(fname: Val, bname: Val, op: Val, kinds: Val) -> Val {
    xae_bmac_build(fname, bname, None, op, kinds, sym("a#"), sym("g#"))
}

/// Normalize only FMA NaNs so the source and AIR evaluators model the portable Wasm result.
// local
fn xae_fma_result(x: f64) -> f64 {
    if (x == x) {
        x
    } else {
        bits_to_f64(9221120237041090560)
    }
}

/// Delegate to the native exact fallback or fused instruction, not a multiply and add.
// local
fn xae_fma64(a: f64, b: f64, c: f64) -> f64 {
    xae_fma_result(al_f64_fma(a, b, c))
}

/// Round inputs and result at binary32 precision through the public builtin.
// local
fn xae_fma32(a: f64, b: f64, c: f64) -> f64 {
    xae_fma_result(al_f32_fma(a, b, c))
}

/// Defines a capability-annotated 0-to-3-arg builtin handler delegating to a native Alien primitive.
// macro
pub fn xae_def_b_cap(fname: Val, bname: Val, caps: Val, op: Val, kinds: Val) -> Val {
    xae_bmac_build(fname, bname, caps, op, kinds, sym("a#"), sym("g#"))
}

/// Resolves a signed index after the caller has checked the container and index types.
// local
fn xae_checked_relative_index(idx: i64, n: i64, nonl_msg: Val) -> i64 {
    let resolved = (if (idx < 0) { (idx + n) } else { idx });
    if ((resolved >= 0) && (resolved < n)) {
        resolved
    } else if al_truthy(&(nonl_msg)) {
        xae_raise_nonl(nonl_msg)
    } else {
        xae_raise("Index out of bounds")
    }
}

/// Defines a 2-arg indexed-read builtin supporting negative indexing and caller-specific out-of-bounds errors.
// macro
pub fn xae_def_b_ref(fname: Val, bname: Val, ckind: Val, ikind: Val, len_fn: Val, ref_fn: Val) -> Val {
    let asym = sym("a#");
    let gsym = sym("g#");
    let c_expr = xae_bmac_wrap_arg(vec![sym("car"), asym], ckind, bname);
    let i_expr = xae_bmac_wrap_arg(vec![sym("cadr"), asym], ikind, bname);
    let is_pvec = (bname == "pvec-ref");
    let oob = (if al_truthy(&(is_pvec)) { "pvec-ref: index out of bounds" } else { None });
    vec![sym("def"), fname, vec![asym, gsym], vec![sym("xae-arity2"), asym, bname], vec![sym("let*"), vec![vec![sym("v#"), c_expr], vec![sym("idx#"), i_expr], vec![sym("ridx#"), vec![sym("xae-checked-relative-index"), sym("idx#"), vec![len_fn, sym("v#")], oob]]], vec![ref_fn, sym("v#"), sym("ridx#")]]]
}

/// Defines a 3-arg indexed-write builtin supporting negative indexing and caller-specific out-of-bounds errors. As in
/// compiled code the index (a non-fixnum is "Expected integer" for pvec-set, else out of bounds) is checked before the value.
// macro
pub fn xae_def_b_set(fname: Val, bname: Val, ckind: Val, vkind: Val, len_fn: Val, set_fn: Val) -> Val {
    let asym = sym("a#");
    let gsym = sym("g#");
    let is_pvec = (bname == "pvec-set");
    let c_expr = xae_bmac_wrap_arg(vec![sym("car"), asym], ckind, bname);
    let i_expr = xae_bmac_wrap_arg(vec![sym("cadr"), asym], (if al_truthy(&(is_pvec)) { sym("idx") } else { sym("cidx") }), bname);
    let v_expr = xae_bmac_wrap_arg(vec![sym("nth"), 2, asym], vkind, bname);
    let oob = (if al_truthy(&(is_pvec)) { "pvec-set: index out of bounds" } else { None });
    vec![sym("def"), fname, vec![asym, gsym], vec![sym("xae-arity3"), asym, bname], vec![sym("let*"), vec![vec![sym("v#"), c_expr], vec![sym("idx#"), i_expr], vec![sym("ridx#"), vec![sym("xae-checked-relative-index"), sym("idx#"), vec![len_fn, sym("v#")], oob]]], vec![set_fn, sym("v#"), sym("ridx#"), v_expr]]]
}

/// Defines a binary typed-vector builtin that checks equal vector lengths before delegating to the native op.
// macro
pub fn xae_def_b_veclen2(fname: Val, bname: Val, vkind: Val, len_fn: Val, op: Val) -> Val {
    let asym = sym("a#");
    let gsym = sym("g#");
    let a_expr = xae_bmac_wrap_arg(vec![sym("car"), asym], vkind, bname);
    let b_expr = xae_bmac_wrap_arg(vec![sym("cadr"), asym], vkind, bname);
    let mm = if ((bname == "f32-vec-add") || (bname == "i32-vec-add")) {
        concat(bname, " length mismatch")
    } else {
        "Index out of bounds"
    };
    vec![sym("def"), fname, vec![asym, gsym], vec![sym("xae-arity2"), asym, bname], vec![sym("let"), vec![vec![sym("x#"), a_expr], vec![sym("y#"), b_expr]], vec![sym("if"), vec![sym("not"), vec![sym("fx="), vec![len_fn, sym("x#")], vec![len_fn, sym("y#")]]], vec![sym("xae-raise"), mm], vec![op, sym("x#"), sym("y#")]]]]
}

/// Defines a fixed-width binary byte-buffer reader checking offset + width bounds against string length.
// macro
pub fn xae_def_b_bytes_at(fname: Val, bname: Val, width: Val, op: Val) -> Val {
    vec![sym("def"), fname, vec![sym("a#"), sym("g#")], vec![sym("xae-arity2"), sym("a#"), bname], vec![sym("let*"), vec![vec![sym("s#"), vec![sym("xae-expect-str"), vec![sym("car"), sym("a#")], bname]], vec![sym("off#"), vec![sym("cadr"), sym("a#")]], vec![sym("n#"), vec![sym("len"), sym("s#")]]], vec![sym("if"), vec![sym("or"), vec![sym("not"), vec![sym("and"), vec![sym("numberp"), sym("off#")], vec![sym("xae-fix61p"), sym("off#")]]], vec![sym("<"), sym("off#"), 0], vec![sym(">"), vec![sym("+"), sym("off#"), width], sym("n#")]], vec![sym("xae-raise"), "Index out of bounds"], vec![op, sym("s#"), sym("off#")]]]]
}

/// Implements nil-tolerant car matching compiled runtime semantics (nil -> nil, non-pair -> error).
pub fn xae_safe_car(x: Val, who: Val) -> Val {
    if x.is_none() {
        None
    } else if pairp(x) {
        head(x)
    } else {
        xae_raise("Expected pair")
    }
}

/// Implements nil-tolerant cdr matching compiled runtime semantics (nil -> nil, non-pair -> error).
pub fn xae_safe_cdr(x: Val, who: Val) -> Val {
    if x.is_none() {
        None
    } else if pairp(x) {
        tail(x)
    } else {
        xae_raise("Expected pair")
    }
}

/// Builtin handler for car with nil-tolerance and non-pair error parity.
pub fn xae_b_car(args: Val, genv: Val) -> Val {
    xae_safe_car(xae_arity1(args, "car"), "car")
}

/// Builtin handler for cdr with nil-tolerance and non-pair error parity.
pub fn xae_b_cdr(args: Val, genv: Val) -> Val {
    xae_safe_cdr(xae_arity1(args, "cdr"), "cdr")
}

/// Builtin handler for cadr composing nil-tolerant cdr then car.
pub fn xae_b_cadr(args: Val, genv: Val) -> Val {
    xae_safe_car(xae_safe_cdr(xae_arity1(args, "cadr"), "cadr"), "cadr")
}

/// Builtin handler for cddr composing two nil-tolerant cdr steps.
pub fn xae_b_cddr(args: Val, genv: Val) -> Val {
    xae_safe_cdr(xae_safe_cdr(xae_arity1(args, "cddr"), "cddr"), "cddr")
}

/// Builtin handler for caar composing two nil-tolerant car steps.
pub fn xae_b_caar(args: Val, genv: Val) -> Val {
    xae_safe_car(xae_safe_car(xae_arity1(args, "caar"), "caar"), "caar")
}

/// Builtin handler for cdar composing nil-tolerant car then cdr.
pub fn xae_b_cdar(args: Val, genv: Val) -> Val {
    xae_safe_cdr(xae_safe_car(xae_arity1(args, "cdar"), "cdar"), "cdar")
}

/// Builtin handler for list returning its evaluated argument list directly.
pub fn xae_b_list(args: Val, genv: Val) -> Val {
    args
}

/// Builtin handler for fixnump: `t` only for an exact integer inside Alien's 61-bit tagged-fixnum
/// range [-2^60, 2^60 - 1]; a wider BigInt, an f64 and every non-number answer `nil`.
pub fn xae_b_fixnump(args: Val, genv: Val) -> Val {
    let v = xae_arity1(args, "fixnump");
    if numberp(v) {
        (if (!f64p(v)) { (if al_truthy(&(xae_fix61p(v))) { true } else { None }) } else { None })
    } else {
        None
    }
}

/// Builtin handler for functionp that excludes interpreted futures from matching as functions.
pub fn xae_b_functionp(args: Val, genv: Val) -> Val {
    let v = xae_arity1(args, "functionp");
    (if al_truthy(&(functionp(v))) { (!al_truthy(&(xae_futurep(v)))) } else { None })
}

/// Pushes paired elements of two equal-length vectors with incremented depth onto the equality work stack.
pub fn xae_push_eq_vec(a: Vec<Val>, b: Vec<Val>, i: i64, nd: i64, stk: Vec<Val>) -> Vec<Val> {
    if (i < 0) {
        stk
    } else {
        xae_push_eq_vec(a, b, al_wrap((i - 1)), nd, cons(cons(nd, cons(al_at(a, i), al_at(b, i))), stk))
    }
}

/// Scans map keys for one structurally equal to k via xae-equal, only comparing pairs where at least one side
/// contains a raw-struct wrapper (all other keys were already resolved with AOT depth-probing parity by native HAMT).
pub fn xae_map_find_eq_key_loop(m: HashMap<Val, Val>, k: Val, k_has_raw: bool, ks: Vec<Val>) -> Val {
    if ks.is_none() {
        None
    } else if ((al_truthy(&(k_has_raw)) || al_truthy(&(xae_val_has_raw_loop(vec![head(ks)], xae_eqt_new())))) &&
        al_truthy(&(xae_equal(head(ks), k)))) {
        cons(true, head(ks))
    } else {
        xae_map_find_eq_key_loop(m, k, k_has_raw, tail(ks))
    }
}

/// Scans map keys for one structurally equal to k via xae-equal when either k or a key in m wraps a raw struct.
pub fn xae_map_find_eq_key(m: HashMap<Val, Val>, k: Val, ks: Vec<Val>) -> Val {
    if ks.is_none() {
        None
    } else {
        let k_raw = xae_val_has_raw_loop(vec![k], xae_eqt_new());
        if (al_truthy(&(k_raw)) || al_truthy(&(xae_val_has_raw_loop(ks, xae_eqt_new())))) {
            xae_map_find_eq_key_loop(m, k, k_raw, ks)
        } else {
            None
        }
    }
}

/// Tests whether any element of an f64-vec is IEEE NaN.
pub fn xae_f64_vec_has_nan_p(v: Vec<f64>, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let x = al_vec_ref(v, i);
        (!(x == x))
    })) {
        true
    } else {
        xae_f64_vec_has_nan_p(v, al_wrap((i + 1)), n)
    }
}

/// Tests whether any element of an f32-vec is IEEE NaN.
pub fn xae_f32_vec_has_nan_p(v: Vec<f32>, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let x = al_vec_ref(v, i);
        (!(x == x))
    })) {
        true
    } else {
        xae_f32_vec_has_nan_p(v, al_wrap((i + 1)), n)
    }
}

/// Iteratively tests whether a value graph contains any IEEE NaN (DAG-safe via an eq-identity table).
// local
fn xae_has_nan_loop(stk: Vec<Val>, seen: HashMap<Val, Val>) -> bool {
    if stk.is_none() {
        None
    } else {
        let item = head(stk);
        let rem = tail(stk);
        if f64p(item) {
            if (!(item == item)) {
                true
            } else {
                xae_has_nan_loop(rem, seen)
            }
        } else if al_truthy(&(xae_nan_map_p(item))) {
            true
        } else if f64_vecp(item) {
            if al_truthy(&(xae_f64_vec_has_nan_p(item, 0, item.len()))) {
                true
            } else {
                xae_has_nan_loop(rem, seen)
            }
        } else if f32_vecp(item) {
            if al_truthy(&(xae_f32_vec_has_nan_p(item, 0, item.len()))) {
                true
            } else {
                xae_has_nan_loop(rem, seen)
            }
        } else if al_truthy(&(xae_raw_struct_p(item))) {
            if al_truthy(&(xae_eqt_has(seen, item))) {
                xae_has_nan_loop(rem, seen)
            } else {
                xae_has_nan_loop(cons(xae_raw_struct_inner(item), rem), xae_eqt_add(seen, item))
            }
        } else if (pairp(item) || vecp(item)) {
            if al_truthy(&(xae_eqt_has(seen, item))) {
                xae_has_nan_loop(rem, seen)
            } else {
                let ns = xae_eqt_add(seen, item);
                if pairp(item) {
                    xae_has_nan_loop(cons(head(item), cons(tail(item), rem)), ns)
                } else {
                    xae_has_nan_loop(xae_push_vec_work(item, al_wrap((item.len() - 1)), rem), ns)
                }
            }
        } else {
            xae_has_nan_loop(rem, seen)
        }
    }
}

/// The root of the walk has no pending siblings. Peel unary spines without building an identity table;
/// a real fork still uses the DAG-aware worklist so repeated branches are not expanded exponentially.
// local
fn xae_has_nan_p(v: Val) -> bool {
    if (v.is_none() ||
        numberp(v) ||
        symbolp(v) ||
        stringp(v) ||
        al_truthy(&(pidp(v))) ||
        al_truthy(&(slicep(v))) ||
        mapp(v) ||
        i64_vecp(v) ||
        i32_vecp(v) ||
        u8_vecp(v) ||
        al_truthy(&(functionp(v)))) {
        None
    } else if f64p(v) {
        (!(v == v))
    } else if (pairp(v) && tail(v).is_none()) {
        xae_has_nan_p(head(v))
    } else if (vecp(v) && (v.len() == 1)) {
        xae_has_nan_p(al_at(v, 0))
    } else if (vecp(v) && (v.len() == 2) && numberp(al_at(v, 1))) {
        xae_has_nan_p(al_at(v, 0))
    } else if al_truthy(&(xae_nan_map_p(v))) {
        true
    } else {
        xae_has_nan_loop(vec![v], xae_eqt_new())
    }
}

/// Checks whether any value in host map m contains an IEEE NaN (base keys are guaranteed NaN-free).
pub fn xae_host_map_vals_have_nan_p(m: HashMap<Val, Val>, ks: Vec<Val>) -> bool {
    if ks.is_none() {
        None
    } else if al_truthy(&(xae_has_nan_p(m.get(head(ks))))) {
        true
    } else {
        xae_host_map_vals_have_nan_p(m, tail(ks))
    }
}

/// Looks up non-NaN key k in a host map m with raw-struct-vs-vec structural key parity, returning default on miss.
pub fn xae_host_map_get_eq(m: HashMap<Val, Val>, k: Val, default: Val, plain: bool) -> Val {
    let hit = al_map_get_or(m, k, xae_unbound_sentinel);
    if (!(al_eq(hit, xae_unbound_sentinel))) {
        hit
    } else if al_truthy(&(plain)) {
        default
    } else if al_truthy(&(xae_raw_struct_p(k))) {
        let h2 = al_map_get_or(m, xae_raw_struct_inner(k), xae_unbound_sentinel);
        if (!(al_eq(h2, xae_unbound_sentinel))) {
            h2
        } else {
            default
        }
    } else if (vecp(k) || pairp(k) || mapp(k)) {
        let found = xae_map_find_eq_key(m, k, map_keys(m));
        if al_truthy(&(found)) {
            m.get(tail(found))
        } else {
            default
        }
    } else {
        default
    }
}

/// Looks up key k in map m (host map or nan-map) with raw-struct-vs-vec and IEEE NaN key parity.
pub fn xae_map_get_eq(m: Val, k: Val, default: Val, plain: bool) -> Val {
    if al_truthy(&(xae_has_nan_p(k))) {
        default
    } else {
        xae_host_map_get_eq((if al_truthy(&(xae_nan_map_p(m))) { xae_nan_map_base(m) } else { m }), k, default, plain)
    }
}

/// Tests whether map m contains any key structurally equal to k (including raw-struct/vec pairs).
pub fn xae_map_has_eq(m: Val, k: Val, plain: bool) -> bool {
    (!(al_eq(xae_map_get_eq(m, k, xae_unbound_sentinel, plain), xae_unbound_sentinel)))
}

/// Inserts non-NaN key k -> v into host map m while replacing any existing key structurally equal to k.
pub fn xae_host_map_put_eq(m: HashMap<Val, Val>, k: Val, v: Val, plain: bool) -> HashMap<Val, Val> {
    if (al_truthy(&(plain)) || (!(pairp(k) || vecp(k) || mapp(k)))) {
        map_put(m, k, v)
    } else if m.contains_key(k) {
        map_put(m, k, v)
    } else if al_truthy(&(xae_raw_struct_p(k))) {
        let iv = xae_raw_struct_inner(k);
        if m.contains_key(iv) {
            map_put(map_del(m, iv), k, v)
        } else {
            map_put(m, k, v)
        }
    } else if (vecp(k) || pairp(k) || mapp(k)) {
        let found = xae_map_find_eq_key(m, k, map_keys(m));
        if al_truthy(&(found)) {
            map_put(map_del(m, tail(found)), k, v)
        } else {
            map_put(m, k, v)
        }
    } else {
        map_put(m, k, v)
    }
}

/// Inserts k -> v into map m, maintaining the invariant that a map is a nan-map iff it contains any NaN key or value.
pub fn xae_map_put_eq(m: Val, k: Val, v: Val, plain: bool) -> Val {
    if al_truthy(&(xae_has_nan_p(k))) {
        if al_truthy(&(xae_nan_map_p(m))) {
            xae_make_nan_map(xae_nan_map_base(m), cons(cons(k, v), xae_nan_map_entries(m)))
        } else {
            xae_make_nan_map(m, vec![cons(k, v)])
        }
    } else if al_truthy(&(xae_nan_map_p(m))) {
        let nbase = xae_host_map_put_eq(xae_nan_map_base(m), k, v, plain);
        let entries = xae_nan_map_entries(m);
        if ((!entries.is_none()) ||
            al_truthy(&(xae_has_nan_p(v))) ||
            al_truthy(&(xae_host_map_vals_have_nan_p(nbase, map_keys(nbase))))) {
            xae_make_nan_map(nbase, entries)
        } else {
            nbase
        }
    } else if al_truthy(&(xae_has_nan_p(v))) {
        xae_make_nan_map(xae_host_map_put_eq(m, k, v, plain), None)
    } else {
        xae_host_map_put_eq(m, k, v, plain)
    }
}

/// Removes any key structurally equal to non-NaN key k from host map m.
pub fn xae_host_map_del_eq(m: HashMap<Val, Val>, k: Val, plain: bool) -> HashMap<Val, Val> {
    if (al_truthy(&(plain)) || (!(pairp(k) || vecp(k) || mapp(k)))) {
        map_del(m, k)
    } else if m.contains_key(k) {
        map_del(m, k)
    } else if al_truthy(&(xae_raw_struct_p(k))) {
        let iv = xae_raw_struct_inner(k);
        if m.contains_key(iv) {
            map_del(m, iv)
        } else {
            m
        }
    } else if (vecp(k) || pairp(k) || mapp(k)) {
        let found = xae_map_find_eq_key(m, k, map_keys(m));
        if al_truthy(&(found)) {
            map_del(m, tail(found))
        } else {
            m
        }
    } else {
        m
    }
}

/// Removes any key structurally equal to k from map m, unwrapping a value-only nan-map if no NaN values remain.
pub fn xae_map_del_eq(m: Val, k: Val, plain: bool) -> Val {
    if al_truthy(&(xae_has_nan_p(k))) {
        m
    } else if al_truthy(&(xae_nan_map_p(m))) {
        let base = xae_nan_map_base(m);
        let entries = xae_nan_map_entries(m);
        let nbase = xae_host_map_del_eq(base, k, plain);
        if al_eq(nbase, base) {
            m
        } else if ((!entries.is_none()) || al_truthy(&(xae_host_map_vals_have_nan_p(nbase, map_keys(nbase))))) {
            xae_make_nan_map(nbase, entries)
        } else {
            nbase
        }
    } else {
        xae_host_map_del_eq(m, k, plain)
    }
}

/// Matches key k of a map entry in host map mb for map equality: (v) when found, nil when absent. In plain mode
/// (no raw structs in the program), uses a direct native HAMT lookup without scanning for NaN or raw structs.
pub fn xae_equal_map_get(mb: HashMap<Val, Val>, k: Val, plain: bool) -> Val {
    let v = if al_truthy(&(plain)) {
        al_map_get_or(mb, k, xae_unbound_sentinel)
    } else {
        xae_map_get_eq(mb, k, xae_unbound_sentinel, None)
    };
    if al_eq(v, xae_unbound_sentinel) {
        None
    } else {
        vec![v]
    }
}

/// Orders map keys scalar-first (their lookups never reach the depth cap), then compound, so xae-equal-map-entries
/// settles every scalar-keyed entry before a compound key lookup that might raise.
pub fn xae_equal_map_key_order(ks: Vec<Val>, sc: Vec<Val>, cp: Vec<Val>) -> Vec<Val> {
    if ks.is_none() {
        append(reverse(sc), reverse(cp))
    } else if (pairp(head(ks)) || vecp(head(ks)) || mapp(head(ks))) {
        xae_equal_map_key_order(tail(ks), sc, cons(head(ks), cp))
    } else {
        xae_equal_map_key_order(tail(ks), cons(head(ks), sc), cp)
    }
}

/// Decides the entries of two non-identical equal-size host maps like AOT rt_w1d_hnode_subset, whatever the entry order:
/// nil as soon as a key is absent or a value pair is unequal, else 'undec when a value comparison (probe mode at depth
/// nd) hit the depth cap, else t; threads ok-self/ok-cnt so shared NaN-free DAG values are not rescanned per entry.
pub fn xae_equal_map_entries(ma: HashMap<Val, Val>, mb: HashMap<Val, Val>, ks: Vec<Val>, nd: i64, undec: bool, ok_self: Vec<Val>, ok_cnt: i64, plain: bool) -> Val {
    if ks.is_none() {
        ((if al_truthy(&(undec)) { sym("undec") } else { true }), ok_self, ok_cnt)
    } else {
        let k = head(ks);
        let hit = xae_equal_map_get(mb, k, plain);
        if hit.is_none() {
            (None, ok_self, ok_cnt)
        } else {
            let (r, ok2, cnt2) = xae_equal_loop(vec![cons(nd, cons(ma.get(k), head(hit)))], ok_self, ok_cnt, true, plain);
            if r.is_none() {
                (None, ok2, cnt2)
            } else if al_eq(r, true) {
                xae_equal_map_entries(ma, mb, tail(ks), nd, undec, ok2, cnt2, plain)
            } else {
                xae_equal_map_entries(ma, mb, tail(ks), nd, true, ok2, cnt2, plain)
            }
        }
    }
}

/// Resolves a depth-cap hit while expanding a container in xae-equal-loop: 'undec in probe mode, else the AOT error.
pub fn xae_equal_depth_hit(probe: bool) -> Val {
    if al_truthy(&(probe)) {
        sym("undec")
    } else {
        xae_raise("Maximum recursion depth exceeded")
    }
}

/// Checks pointer identity membership (eq) in a list without triggering structural hashing or equality.
pub fn xae_memq(x: Val, xs: Vec<Val>) -> bool {
    if xs.is_none() {
        None
    } else if al_eq(x, head(xs)) {
        true
    } else {
        xae_memq(x, tail(xs))
    }
}

/// Iteratively compares depth-tagged pairs on stk like AOT rt_w1d_eq_rec (IEEE NaN != NaN, raw-struct vs boxed-vec
/// equality): identical operands are equal iff NaN-free (depth-unlimited DAG-safe xae-has-nan-p, memoized for up to
/// 1024 objects in ok-self), and only expanding a non-identical container (pair, non-empty vec or map, raw struct) at
/// depth 512 or deeper hits the cap. Returns (values res ok-self ok-cnt) with res t, nil, or 'undec in probe mode.
pub fn xae_equal_loop(stk: Vec<Val>, ok_self: Vec<Val>, ok_cnt: i64, probe: bool, plain: bool) -> Val {
    if stk.is_none() {
        (true, ok_self, ok_cnt)
    } else {
        let ent = head(stk);
        let rem = tail(stk);
        let d = head(ent);
        let p = tail(ent);
        let a = head(p);
        let b = tail(p);
        if (al_eq(a, b) && (a.is_none() || symbolp(a) || stringp(a) || (numberp(a) && (!f64p(a))))) {
            xae_equal_loop(rem, ok_self, ok_cnt, probe, plain)
        } else if al_eq(a, b) {
            if al_truthy(&(xae_memq(a, ok_self))) {
                xae_equal_loop(rem, ok_self, ok_cnt, probe, plain)
            } else if al_truthy(&(xae_has_nan_p(a))) {
                (None, ok_self, ok_cnt)
            } else if (ok_cnt < 1024) {
                xae_equal_loop(rem, cons(a, ok_self), al_wrap((ok_cnt + 1)), probe, plain)
            } else {
                xae_equal_loop(rem, ok_self, ok_cnt, probe, plain)
            }
        } else if (al_truthy(&(xae_nan_map_p(a))) || al_truthy(&(xae_nan_map_p(b)))) {
            if ((d >= 512) &&
                al_truthy(&(xae_mapp(a))) &&
                al_truthy(&(xae_mapp(b))) &&
                (xae_map_len_val(a) == xae_map_len_val(b))) {
                (xae_equal_depth_hit(probe), ok_self, ok_cnt)
            } else {
                (None, ok_self, ok_cnt)
            }
        } else {
            let aa = (if al_truthy(&(xae_raw_struct_p(a))) { xae_raw_struct_inner(a) } else { a });
            let bb = (if al_truthy(&(xae_raw_struct_p(b))) { xae_raw_struct_inner(b) } else { b });
            if (al_truthy(&(xae_raw_struct_p(a))) &&
                al_truthy(&(xae_raw_struct_p(b))) &&
                (!(al_eq(xae_raw_struct_rkind(a), xae_raw_struct_rkind(b))))) {
                (None, ok_self, ok_cnt)
            } else if (pairp(aa) && pairp(bb)) {
                if (d >= 512) {
                    (xae_equal_depth_hit(probe), ok_self, ok_cnt)
                } else {
                    xae_equal_loop(cons(cons(al_wrap((d + 1)), cons(head(aa), head(bb))), cons(cons(d, cons(tail(aa), tail(bb))), rem)), ok_self, ok_cnt, probe, plain)
                }
            } else if (vecp(aa) && vecp(bb)) {
                if (!(aa.len() == bb.len())) {
                    (None, ok_self, ok_cnt)
                } else if (aa.len() == 0) {
                    xae_equal_loop(rem, ok_self, ok_cnt, probe, plain)
                } else if (d >= 512) {
                    (xae_equal_depth_hit(probe), ok_self, ok_cnt)
                } else {
                    xae_equal_loop(xae_push_eq_vec(aa, bb, al_wrap((aa.len() - 1)), al_wrap((d + 1)), rem), ok_self, ok_cnt, probe, plain)
                }
            } else if (mapp(aa) && mapp(bb)) {
                if (!(aa.len() == bb.len())) {
                    (None, ok_self, ok_cnt)
                } else if (aa.len() == 0) {
                    xae_equal_loop(rem, ok_self, ok_cnt, probe, plain)
                } else if (d >= 512) {
                    (xae_equal_depth_hit(probe), ok_self, ok_cnt)
                } else {
                    let (r, ok2, cnt2) = xae_equal_map_entries(aa, bb, xae_equal_map_key_order(map_keys(aa), None, None), al_wrap((d + 1)), None, ok_self, ok_cnt, plain);
                    if r.is_none() {
                        (None, ok2, cnt2)
                    } else if al_eq(r, true) {
                        xae_equal_loop(rem, ok2, cnt2, probe, plain)
                    } else {
                        (xae_equal_depth_hit(probe), ok2, cnt2)
                    }
                }
            } else if (aa == bb) {
                xae_equal_loop(rem, ok_self, ok_cnt, probe, plain)
            } else {
                (None, ok_self, ok_cnt)
            }
        }
    }
}

/// Avoids setting up an equality worklist for atoms, keeping the depth and NaN rules for compound values.
// local
fn xae_equal_mode(a: Val, b: Val, plain: bool) -> bool {
    if (pairp(a) || vecp(a) || mapp(a) || pairp(b) || vecp(b) || mapp(b)) {
        let (r, _ok, _cnt) = xae_equal_loop(vec![cons(0, cons(a, b))], None, 0, None, plain);
        al_eq(r, true)
    } else {
        (a == b)
    }
}

/// Structural equality matching AOT semantics (512-level container cap, identical operands NaN-checked at any depth,
/// order-independent map entries, raw-struct vs boxed-vec parity); uses the conservative raw-struct path when no
/// program provenance is available.
pub fn xae_equal(a: Val, b: Val) -> bool {
    xae_equal_mode(a, b, None)
}

/// Builtin handler for equal supporting raw structs, NaN maps, and DAG-safe 512-depth structural equality.
pub fn xae_b_equal(args: Val, genv: Val) -> Val {
    xae_arity2(args, "equal");
    xae_equal_mode(head(args), head(tail(args)), xae_genv_plain_maps_p(genv))
}

/// Validates that all non-final arguments to append are proper lists.
pub fn xae_append_check_prefix(xs: Val) -> Val {
    if tail(xs).is_none() {
        true
    } else {
        xae_check_proper_list(head(xs), "append");
        xae_append_check_prefix(tail(xs))
    }
}

/// Checks prefix arguments for >1030-arg append calls with compiled-runtime type error parity.
pub fn xae_append_chk_long_rev(rxs: Val) -> Val {
    if rxs.is_none() {
        true
    } else {
        let a = head(rxs);
        if (a.is_none() || pairp(a)) {
            xae_append_chk_long_rev(tail(rxs))
        } else {
            xae_raise(concat("append expects lists, got ", xae_type_name(a)))
        }
    }
}

/// Builtin handler for append matching compiled non-list tolerance for <=1030 args and strict checks above.
pub fn xae_b_append(args: Val, genv: Val) -> Val {
    if args.is_none() {
        None
    } else if al_truthy(&(xae_len_gt_p(args, 1030))) {
        xae_append_chk_long_rev(tail(reverse(args)));
        apply(append, args)
    } else {
        apply(append, args)
    }
}

/// Computes sequence length with raw-struct unwrapping (raw structs report `nf + 1`, matching AOT) and
/// nan-map isolation for AOT length parity.
pub fn xae_length_val(v: Val) -> i64 {
    if al_truthy(&(xae_nan_map_p(v))) {
        0
    } else if al_truthy(&(xae_raw_struct_p(v))) {
        xae_raw_struct_inner(v).len()
    } else {
        v.len()
    }
}

/// Walks a list up to index idx, tolerating non-list tails by returning nil for out-of-range positions.
pub fn xae_nth_walk(idx: Val, cur: Val) -> Val {
    if ((idx <= 0) || (!pairp(cur))) {
        if ((idx == 0) && pairp(cur)) {
            head(cur)
        } else {
            None
        }
    } else {
        xae_nth_walk((idx - 1), tail(cur))
    }
}

/// Builtin handler for nth rejecting BigInt indices and returning nil for negative or out-of-bounds indices.
pub fn xae_b_nth(args: Val, genv: Val) -> Val {
    xae_arity2(args, "nth");
    let idx = xae_expect_idx(head(args), "nth");
    let lst = head(tail(args));
    if (idx < 0) {
        None
    } else {
        xae_nth_walk(idx, lst)
    }
}

/// Builtin handler for polymorphic sequence indexing across plain vectors, strings (with negative index), and lists.
/// Raw structs (AOT subtags 120/152) and nan-maps fall through to nil, matching compiled `rt_elt`.
pub fn xae_b_elt(args: Val, genv: Val) -> Val {
    xae_arity2(args, "elt");
    let seq = head(args);
    let idx = xae_expect_idx(head(tail(args)), "elt");
    if al_truthy(&(xae_plain_vec_p(seq))) {
        xae_b_vec_ref(args, genv)
    } else if stringp(seq) {
        let n = seq.len();
        let ridx = (if (idx < 0) { (idx + n) } else { idx });
        if ((ridx < 0) || (ridx >= n)) {
            xae_raise("Index out of bounds")
        } else {
            string_ref(seq, ridx)
        }
    } else {
        if (idx < 0) {
            None
        } else {
            xae_nth_walk(idx, seq)
        }
    }
}

/// Tail-recursively searches an alist using xae-equal, skipping non-pair entries for AOT parity.
pub fn xae_assoc_loop(k: Val, xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if (pairp(head(xs)) && al_truthy(&(xae_equal(caar(xs), k)))) {
        head(xs)
    } else {
        xae_assoc_loop(k, tail(xs))
    }
}

/// Tail-recursively searches a list tail for an element matching k via xae-equal, tolerating non-list tails.
pub fn xae_member_loop(k: Val, xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xae_equal(head(xs), k))) {
        xs
    } else {
        xae_member_loop(k, tail(xs))
    }
}

/// Validates that a value is an f64 float, raising a descriptive type error otherwise.
pub fn xae_expect_f64(v: Val, name: Val) -> Val {
    if f64p(v) {
        v
    } else {
        xae_raise(concat("expected an f64 value, got ", xae_type_name(v)))
    }
}

/// Accumulates variadic integer addition while type-checking each operand.
pub fn xae_add_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xae_add_loop(tail(xs), (acc + xae_expect_int(head(xs), "+")))
    }
}

/// Accumulates variadic f64 addition after binary float dispatch.
pub fn xae_f64_add_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xae_f64_add_loop(tail(xs), (acc + xae_expect_f64(head(xs), "+")))
    }
}

/// Builtin handler for + supporting 0-arg identity, arbitrary-precision ints, and 2+-arg f64 addition.
pub fn xae_b_add(args: Val, genv: Val) -> Val {
    if args.is_none() {
        0
    } else if tail(args).is_none() {
        xae_expect_int(head(args), "+")
    } else if (f64p(head(args)) && f64p(head(tail(args)))) {
        xae_f64_add_loop(tail(tail(args)), (head(args) + head(tail(args))))
    } else {
        xae_add_loop(args, 0)
    }
}

/// Accumulates variadic integer subtraction while type-checking each operand.
pub fn xae_sub_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xae_sub_loop(tail(xs), (acc - xae_expect_int(head(xs), "-")))
    }
}

/// Accumulates variadic f64 subtraction after binary float dispatch.
pub fn xae_f64_sub_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xae_f64_sub_loop(tail(xs), (acc - xae_expect_f64(head(xs), "-")))
    }
}

/// Builtin handler for - supporting unary integer negation and variadic integer or f64 subtraction.
pub fn xae_b_sub(args: Val, genv: Val) -> Val {
    if args.is_none() {
        xae_raise("Arity mismatch")
    } else {
        let a0 = head(args);
        if tail(args).is_none() {
            (0 - xae_expect_int(a0, "-"))
        } else if (f64p(a0) && f64p(head(tail(args)))) {
            xae_f64_sub_loop(tail(tail(args)), (a0 - head(tail(args))))
        } else {
            xae_sub_loop(tail(args), xae_expect_int(a0, "-"))
        }
    }
}

/// Accumulates variadic integer multiplication while type-checking each operand.
pub fn xae_mul_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xae_mul_loop(tail(xs), (acc * xae_expect_int(head(xs), "*")))
    }
}

/// Accumulates variadic f64 multiplication after binary float dispatch.
pub fn xae_f64_mul_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xae_f64_mul_loop(tail(xs), (acc * xae_expect_f64(head(xs), "*")))
    }
}

/// Builtin handler for * supporting 0-arg identity, arbitrary-precision ints, and 2+-arg f64 products.
pub fn xae_b_mul(args: Val, genv: Val) -> Val {
    if args.is_none() {
        1
    } else if tail(args).is_none() {
        xae_expect_int(head(args), "*")
    } else if (f64p(head(args)) && f64p(head(tail(args)))) {
        xae_f64_mul_loop(tail(tail(args)), (head(args) * head(tail(args))))
    } else {
        xae_mul_loop(args, 1)
    }
}

/// Builtin handler for / dispatching f64 division vs exact integer division with zero-divisor error.
pub fn xae_b_div(args: Val, genv: Val) -> Val {
    xae_arity2(args, "/");
    if (f64p(head(args)) && f64p(head(tail(args)))) {
        (head(args) / head(tail(args)))
    } else {
        let a = xae_expect_int(head(args), "/");
        let b = xae_expect_int(head(tail(args)), "/");
        if (b == 0) {
            xae_raise("Division by zero")
        } else {
            al_div(a, b)
        }
    }
}

/// Builtin handler for mod enforcing integer operands and raising Division by zero on 0 divisor.
pub fn xae_b_mod(args: Val, genv: Val) -> Val {
    xae_arity2(args, "mod");
    let a = xae_expect_int(head(args), "mod");
    let b = xae_expect_int(head(tail(args)), "mod");
    if (b == 0) {
        xae_raise("Division by zero")
    } else {
        al_mod(a, b)
    }
}

/// Defines a comparator that uses IEEE semantics for two f64s and integer guards otherwise.
// macro
pub fn xae_def_b_num_cmp(fname: Val, bname: Val, int_op: Val, f64_op: Val) -> Val {
    vec![sym("def"), fname, vec![sym("args#"), sym("genv#")], vec![sym("xae-arity2"), sym("args#"), bname], vec![sym("let"), vec![vec![sym("a#"), vec![sym("car"), sym("args#")]], vec![sym("b#"), vec![sym("cadr"), sym("args#")]]], vec![sym("if"), vec![sym("and"), vec![sym("f64p"), sym("a#")], vec![sym("f64p"), sym("b#")]], vec![f64_op, sym("a#"), sym("b#")], vec![int_op, vec![sym("xae-expect-int"), sym("a#"), bname], vec![sym("xae-expect-int"), sym("b#"), bname]]]]]
}

/// Builtin handler for string-append using compiler-parity >1030-arg diagnostics and bytes-concat.
pub fn xae_b_string_append(args: Val, genv: Val) -> Val {
    if al_truthy(&(xae_len_gt_p(args, 1030))) {
        xae_check_str_list_long(args);
    } else {
        xae_check_str_list(args, "string-append");
    }
    bytes_concat(args)
}

/// Builtin handler for zero-copy bytes-sha256-slice(hdr, data, off, len) matching compiled runtime checks.
pub fn xae_b_bytes_sha256_slice(args: Val, genv: Val) -> Val {
    if (!(args.len() == 4)) {
        xae_raise("bytes-sha256-slice expects 4 arguments");
    }
    let hdr = nth(0, args);
    let data = nth(1, args);
    let off = nth(2, args);
    let slen = nth(3, args);
    if (!(stringp(hdr) && stringp(data))) {
        xae_raise("Runtime type error: bytes-sha256-slice expects str");
    }
    if (!(al_truthy(&(fixnump(off))) && al_truthy(&(fixnump(slen))))) {
        xae_raise("Runtime type error: bytes-sha256-slice expects i64");
    }
    bytes_sha256_slice(hdr, data, off, slen)
}

/// Builtin handler for symbol-to-string mapping nil to "nil" and rejecting non-symbols with Runtime type error.
pub fn xae_b_symbol_to_string(args: Val, genv: Val) -> Val {
    let x = xae_arity1(args, "symbol-to-string");
    if x.is_none() {
        "nil"
    } else if symbolp(x) {
        x.to_string()
    } else {
        xae_raise("Runtime type error")
    }
}

/// Builtin handler for string-eq-at returning nil for negative or BigInt offsets instead of trapping.
pub fn xae_b_string_eq_at(args: Val, genv: Val) -> Val {
    xae_arity3(args, "string-eq-at");
    let s = xae_expect_str(head(args), "string-eq-at");
    let pat = xae_expect_str(nth(2, args), "string-eq-at");
    let off = xae_expect_int(head(tail(args)), "string-eq-at");
    if ((off < 0) || (!al_truthy(&(xae_fix61p(off))))) {
        None
    } else {
        string_eq_at(s, off, pat)
    }
}

/// Builtin handler for string-find rejecting BigInt start indices and clamping negative starts to 0.
pub fn xae_b_string_find(args: Val, genv: Val) -> Val {
    xae_arity3(args, "string-find");
    let s = xae_expect_str(head(args), "string-find");
    let pat = xae_expect_str(head(tail(args)), "string-find");
    let st = xae_expect_idx(nth(2, args), "string-find");
    let rst = (if (st < 0) { 0 } else { st });
    string_find(s, pat, rst)
}

/// Validates a proper list of strings for string-join and bytes-concat with compiler-parity errors.
pub fn xae_check_join_list(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if stringp(head(xs)) {
            xae_check_join_list(tail(xs))
        } else {
            xae_raise("Expected string")
        }
    } else {
        xae_raise("Expected pair")
    }
}

/// Builtin handler for string-join checking separator and string-list types before delegating natively.
pub fn xae_b_string_join(args: Val, genv: Val) -> Val {
    xae_arity2(args, "string-join");
    let xs = head(args);
    let sep = head(tail(args));
    if (!stringp(sep)) {
        xae_raise("Expected string")
    } else {
        xae_check_join_list(xs);
        string_join(xs, sep)
    }
}

/// Delegate span validation and copy-on-write to the native shared append.
// local
fn xae_b_strbuf_push_slice(args: Vec<Val>, genv: Val) -> Strbuf {
    xae_arity4(args, "strbuf-push-slice!");
    strbuf_push_slice_bang(head(args), head(tail(args)), nth(2, args), nth(3, args))
}

/// Builtin handler for funcall enforcing >=1 argument and tail-applying the target callable.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_b_funcall(args: Val, genv: Val) -> Val {
    if args.is_none() {
        xae_raise_arity_min("funcall", 1, 0)
    } else {
        xae_apply_tail(head(args), tail(args), genv)
    }
}

/// Builtin handler for apply flattening prefix args with the final list under the 1030-arg limit.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_b_apply(args: Val, genv: Val) -> Val {
    if (args.is_none() || tail(args).is_none()) {
        xae_raise_arity_min("apply", 2, xae_proper_list_len_loop(args, 0))
    } else {
        xae_apply_tail(head(args), xae_flatten_apply_args(head(args), tail(args), None, 0), genv)
    }
}

/// Builtin handler for read-file verifying file existence via sys-stat before reading bytes.
// !caps: !fs-ro
pub fn xae_b_read_file(args: Val, genv: Val) -> Val {
    let p = xae_expect_str(xae_arity1(args, "read-file"), "read-file");
    if sys_stat(p).is_none() {
        xae_raise(concat("read-file failed: ", p))
    } else {
        read_file(p)
    }
}

/// Builtin handler for parse-lisp wrapping reader errors via xae-raise-nonl for compiled xa-try parity.
pub fn xae_b_parse_lisp(args: Val, genv: Val) -> Val {
    let src = xae_expect_str(xae_arity1(args, "parse-lisp"), "parse-lisp");
    let res = catch_return(|| cons(xae_ok_sentinel, xae_parse_lisp(src)));
    if (pairp(res) && al_eq(head(res), xae_ok_sentinel)) {
        tail(res)
    } else {
        xae_raise_nonl(xae_err_text(tail(res)))
    }
}

/// Builtin handler for pure try-parse-lisp returning #(ok forms) or #(err msg) without !try.
pub fn xae_b_try_parse_lisp(args: Val, genv: Val) -> Val {
    let src = xae_expect_str(xae_arity1(args, "try-parse-lisp"), "try-parse-lisp");
    let res = catch_return(|| cons(xae_ok_sentinel, xae_parse_lisp(src)));
    if (pairp(res) && al_eq(head(res), xae_ok_sentinel)) {
        vec![sym("ok"), tail(res)]
    } else {
        vec![sym("err"), xae_err_text(tail(res))]
    }
}

/// Private stdlib twin of `try-parse-lisp` (reserved by the compiler; lib/result.aln's parse-lisp-result calls it).
pub fn xae_b_xa_std_parse_lisp_try(args: Val, genv: Val) -> Val {
    xae_b_try_parse_lisp(args, genv)
}

/// Formats print/print-err/error arguments space-separated (strings unquoted) and tracks the last value.
pub fn xae_fmt_print_items(args: Val, acc: Val, last: Val) -> Val {
    if args.is_none() {
        cons(string_join(reverse(acc), " "), last)
    } else {
        let x = head(args);
        let s = (if stringp(x) { x } else { xae_format_sexp(x) });
        xae_fmt_print_items(tail(args), cons(s, acc), x)
    }
}

/// Builtin handler for print writing space-separated formatted args to stdout and returning the last value.
// !caps: !io
pub fn xae_b_print(args: Val, genv: Val) -> Val {
    let res = xae_fmt_print_items(args, None, None);
    print(head(res));
    tail(res)
}

/// Builtin handler for print-err writing space-separated formatted args to stderr and returning the last value.
// !caps: !io
pub fn xae_b_print_err(args: Val, genv: Val) -> Val {
    let res = xae_fmt_print_items(args, None, None);
    print_err(head(res));
    tail(res)
}

/// Builtin handler for user (error ...) raising a no-trailing-newline error matching compiled runtime output: every
/// argument joined by spaces (strings verbatim), or "error" when called with no arguments.
pub fn xae_b_error(args: Val, genv: Val) -> Val {
    if args.is_none() {
        xae_raise_nonl("error")
    } else {
        let res = xae_fmt_print_items(args, None, None);
        xae_raise_nonl(head(res))
    }
}

/// Builtin handler for vec constructing an immutable vector from arbitrary evaluated arguments.
pub fn xae_b_vec(args: Val, genv: Val) -> Val {
    apply(vec, args)
}

/// Returns the visible element count of a plain boxed vec or genuine raw-struct wrapper.
pub fn xae_vec_len_val(v: Vec<Val>) -> i64 {
    xae_vec_unwrap(v).len()
}

/// Reads slot idx from a plain boxed vec or genuine raw-struct wrapper.
pub fn xae_vec_ref_val(v: Vec<Val>, idx: i64) -> Val {
    al_at(xae_vec_unwrap(v), idx)
}

/// Builtin handler for vec-set matching AOT raw-struct preservation on representable field writes and widening to boxed vec otherwise.
pub fn xae_b_vec_set(args: Val, genv: Val) -> Val {
    xae_arity3(args, "vec-set");
    let v = xae_expect_vec(head(args), "vec-set");
    let idx = xae_expect_cidx(head(tail(args)), "vec-set");
    let val = nth(2, args);
    let is_raw = xae_raw_struct_p(v);
    let iv = (if al_truthy(&(is_raw)) { xae_raw_struct_inner(v) } else { v });
    let ridx = xae_checked_relative_index(idx, iv.len(), None);
    let nv = map_put(iv, ridx, val);
    if al_truthy(&(is_raw)) {
        let rk = xae_raw_struct_rkind(v);
        if ((ridx > 0) &&
            ((al_eq(rk, sym("raw-i64")) && al_truthy(&(xae_fix64p(val)))) ||
                (al_eq(rk, sym("raw-f64")) && f64p(val)))) {
            xae_make_raw_struct(rk, nv)
        } else {
            nv
        }
    } else {
        nv
    }
}

/// Shares the certified HAMT lookup between direct and first-class calls.
/// Uncertified programs can receive opaque raw keys even without a local raw type declaration.
// local
fn xae_map_get_mode(m: Val, k: Val, genv: Vec<Val>) -> Val {
    let checked = xae_expect_map(m, "map-get");
    let plain = xae_genv_plain_maps_p(genv);
    if (al_truthy(&(plain)) && (!al_truthy(&(xae_nan_map_p(checked))))) {
        al_map_get_or(checked, k, None)
    } else {
        xae_map_get_eq(checked, k, None, plain)
    }
}

/// Validates map-get arity before routing to the shared mode-aware key lookup.
pub fn xae_b_map_get(args: Val, genv: Val) -> Val {
    xae_arity2(args, "map-get");
    xae_map_get_mode(head(args), head(tail(args)), genv)
}

/// Preserves special key representation while allowing certified plain maps to use native HAMT updates.
// local
fn xae_b_map_put(args: Val, genv: Vec<Val>) -> Val {
    xae_arity3(args, "map-put");
    xae_map_put_eq(xae_expect_map(head(args), "map-put"), head(tail(args)), nth(2, args), xae_genv_plain_maps_p(genv))
}

/// Deletes a key, retaining NaN-key behavior and raw-key equivalence when applicable.
// local
fn xae_b_map_del(args: Val, genv: Vec<Val>) -> Val {
    xae_arity2(args, "map-del");
    xae_map_del_eq(xae_expect_map(head(args), "map-del"), head(tail(args)), xae_genv_plain_maps_p(genv))
}

/// Distinguishes a stored nil from a missing key in either map representation.
// local
fn xae_b_map_has(args: Val, genv: Vec<Val>) -> bool {
    xae_arity2(args, "map-has");
    xae_map_has_eq(xae_expect_map(head(args), "map-has"), head(tail(args)), xae_genv_plain_maps_p(genv))
}

/// Tests whether a key value contains any nested raw-struct wrapper (DAG-safe via an eq-identity table).
pub fn xae_val_has_raw_loop(stk: Vec<Val>, seen: HashMap<Val, Val>) -> bool {
    if stk.is_none() {
        None
    } else {
        let item = head(stk);
        let rem = tail(stk);
        if al_truthy(&(xae_raw_struct_p(item))) {
            true
        } else if (pairp(item) || vecp(item) || mapp(item)) {
            if al_truthy(&(xae_eqt_has(seen, item))) {
                xae_val_has_raw_loop(rem, seen)
            } else {
                let ns = xae_eqt_add(seen, item);
                if al_truthy(&(xae_nan_map_p(item))) {
                    let base = xae_nan_map_base(item);
                    let s1 = xae_push_entries_work(xae_nan_map_entries(item), rem);
                    let s2 = xae_push_map_work(base, map_keys(base), s1);
                    xae_val_has_raw_loop(s2, ns)
                } else if pairp(item) {
                    xae_val_has_raw_loop(cons(head(item), cons(tail(item), rem)), ns)
                } else if vecp(item) {
                    xae_val_has_raw_loop(xae_push_vec_work(item, al_wrap((item.len() - 1)), rem), ns)
                } else {
                    xae_val_has_raw_loop(xae_push_map_work(item, map_keys(item), rem), ns)
                }
            }
        } else {
            xae_val_has_raw_loop(rem, seen)
        }
    }
}

/// Recursively unwraps raw-struct wrappers inside a vector for canonical map-keys sorting (DAG-safe).
pub fn xae_unwrap_raw_vec(v: Vec<Val>, i: i64, n: i64, acc: Vec<Val>, memo: HashMap<Val, Val>) -> Val {
    if (i >= n) {
        (apply(vec, reverse(acc)), memo)
    } else {
        let (ue, m1) = xae_unwrap_raw_go(al_at(v, i), memo);
        xae_unwrap_raw_vec(v, al_wrap((i + 1)), n, cons(ue, acc), m1)
    }
}

/// Recursively unwraps raw-struct wrappers inside a host map for canonical map-keys sorting (DAG-safe).
pub fn xae_unwrap_raw_map(m: HashMap<Val, Val>, ks: Vec<Val>, acc: HashMap<Val, Val>, memo: HashMap<Val, Val>) -> Val {
    if ks.is_none() {
        (acc, memo)
    } else {
        let k = head(ks);
        let (uk, m1) = xae_unwrap_raw_go(k, memo);
        let (uv, m2) = xae_unwrap_raw_go(m.get(k), m1);
        xae_unwrap_raw_map(m, tail(ks), map_put(acc, uk, uv), m2)
    }
}

/// Inserts unwrapped (key . val) entries from a nan-map into a host map for canonical map-keys sorting.
pub fn xae_unwrap_raw_entries(entries: Vec<Val>, acc: HashMap<Val, Val>, memo: HashMap<Val, Val>) -> Val {
    if entries.is_none() {
        (acc, memo)
    } else {
        let e = head(entries);
        let (uk, m1) = xae_unwrap_raw_go(head(e), memo);
        let (uv, m2) = xae_unwrap_raw_go(tail(e), m1);
        xae_unwrap_raw_entries(tail(entries), map_put(acc, uk, uv), m2)
    }
}

/// Recursively unwraps raw-struct and nan-map wrappers into plain host containers for sort comparison,
/// memoizing by pointer identity in an eq-identity table so shared DAG nodes are rebuilt exactly once.
pub fn xae_unwrap_raw_go(v: Val, memo: HashMap<Val, Val>) -> Val {
    if (!(pairp(v) || vecp(v) || mapp(v))) {
        (v, memo)
    } else {
        let hit = xae_eqt_get(memo, v);
        if (!hit.is_none()) {
            (tail(hit), memo)
        } else {
            let (res, m1) = (if al_truthy(&(xae_raw_struct_p(v))) { xae_unwrap_raw_go(xae_raw_struct_inner(v), memo) } else { (if al_truthy(&(xae_nan_map_p(v))) { {
    let base = xae_nan_map_base(v);
    let (ub, m0) = xae_unwrap_raw_map(base, map_keys(base), HashMap::new(), memo);
    xae_unwrap_raw_entries(xae_nan_map_entries(v), ub, m0)
} } else { (if pairp(v) { {
    let (ua, m0) = xae_unwrap_raw_go(head(v), memo);
    let (ud, ma) = xae_unwrap_raw_go(tail(v), m0);
    ((if (al_eq(ua, head(v)) && al_eq(ud, tail(v))) { v } else { cons(ua, ud) }), ma)
} } else { (if vecp(v) { xae_unwrap_raw_vec(v, 0, v.len(), None, memo) } else { xae_unwrap_raw_map(v, map_keys(v), HashMap::new(), memo) }) }) }) });
            (res, xae_eqt_put(m1, v, res))
        }
    }
}

/// Recursively unwraps raw-struct wrappers to their inner boxed vectors for canonical sort comparison only.
pub fn xae_unwrap_raw_deep(v: Val) -> Val {
    let (res, _m) = xae_unwrap_raw_go(v, xae_eqt_new());
    res
}

/// Decorates each key with (xa-std-deco (xae-unwrap-raw-deep k)) while retaining original key identity.
pub fn xae_deco_keys_loop(ks: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        xae_deco_keys_loop(tail(ks), cons(cons(xa_std_deco(xae_unwrap_raw_deep(k)), k), acc))
    }
}

/// Merges two ascending decorated-key runs using xa-std-dcmp on their unwrapped sort decorations.
pub fn xae_raw_ms_merge(a: Vec<Val>, b: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if a.is_none() {
        append(reverse(acc), b)
    } else if b.is_none() {
        append(reverse(acc), a)
    } else if (xa_std_dcmp(head(head(a)), head(head(b))) <= 0) {
        xae_raw_ms_merge(tail(a), b, cons(head(a), acc))
    } else {
        xae_raw_ms_merge(a, tail(b), cons(head(b), acc))
    }
}

/// Performs one bottom-up merge pass over decorated-key runs.
pub fn xae_raw_ms_pass(runs: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xae_raw_ms_pass(tail(tail(runs)), cons(xae_raw_ms_merge(head(runs), head(tail(runs)), None), acc))
    }
}

/// Iterates bottom-up merge passes until one sorted run remains, returning the original keys.
pub fn xae_raw_ms_loop(runs: Vec<Val>) -> Vec<Val> {
    if tail(runs).is_none() {
        xae_raw_undeco(head(runs), None)
    } else {
        xae_raw_ms_loop(xae_raw_ms_pass(runs, None))
    }
}

/// Strips sort decorations from a sorted (deco . orig-key) list while preserving original key order.
pub fn xae_raw_undeco(xs: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xae_raw_undeco(tail(xs), cons(tail(head(xs)), acc))
    }
}

/// Wraps each decorated entry as a singleton run for bottom-up merge sort.
pub fn xae_raw_singles(xs: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xae_raw_singles(tail(xs), cons(vec![head(xs)], acc))
    }
}

/// Prepends entry keys from a nan-map entry list onto an existing key list.
pub fn xae_prepend_entry_keys(entries: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if entries.is_none() {
        acc
    } else {
        xae_prepend_entry_keys(tail(entries), cons(head(head(entries)), acc))
    }
}

/// Returns map keys in canonical AOT order, handling nan-maps and sorting raw-struct keys by unwrapped vector form.
pub fn xae_map_keys(m: Val, plain: bool) -> Vec<Val> {
    if al_truthy(&(xae_nan_map_p(m))) {
        let ks = xae_prepend_entry_keys(xae_nan_map_entries(m), map_keys(xae_nan_map_base(m)));
        if (ks.is_none() || tail(ks).is_none()) {
            ks
        } else {
            xae_raw_ms_loop(xae_raw_singles(xae_deco_keys_loop(ks, None), None))
        }
    } else {
        let ks = map_keys(m);
        if (al_truthy(&(plain)) ||
            ks.is_none() ||
            tail(ks).is_none() ||
            (!(al_truthy(&(xae_val_has_raw_loop(ks, xae_eqt_new())))))) {
            ks
        } else {
            xae_raw_ms_loop(xae_raw_singles(xae_deco_keys_loop(ks, None), None))
        }
    }
}

/// Returns native canonical keys directly if no raw wrapper can change their order.
// local
fn xae_b_map_keys(args: Val, genv: Vec<Val>) -> Vec<Val> {
    xae_map_keys(xae_expect_map(xae_arity1(args, "map-keys"), "map-keys"), xae_genv_plain_maps_p(genv))
}

/// Builtin handler for bytes-concat validating a proper list of byte strings before concatenating.
pub fn xae_b_bytes_concat(args: Val, genv: Val) -> Val {
    let xs = xae_arity1(args, "bytes-concat");
    xae_check_join_list(xs);
    bytes_concat(xs)
}

/// Check byte offsets before inspecting the patch value, matching native type and bounds errors.
pub fn xae_b_bytes_patch_u32(args: Val, genv: Val) -> Val {
    xae_arity3(args, "bytes-patch-u32");
    let s = xae_expect_str(head(args), "bytes-patch-u32");
    let off = head(tail(args));
    if ((!(numberp(off) && al_truthy(&(xae_fix61p(off))))) || (off < 0) || ((off + 4) > s.len())) {
        xae_raise("Index out of bounds")
    } else {
        bytes_patch_u32(s, off, al_mod(xae_expect_int(nth(2, args), "bytes-patch-u32"), 4294967296))
    }
}

/// Builtin handler for fx- supporting both unary negation and binary 61-bit fixnum subtraction.
pub fn xae_b_fx_sub(args: Val, genv: Val) -> Val {
    if (pairp(args) && tail(args).is_none()) {
        al_wrap((-(xae_expect_idx(head(args), "fx-"))))
    } else if (pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
        al_wrap((xae_expect_idx(head(args), "fx-") - xae_expect_idx(head(tail(args)), "fx-")))
    } else {
        xae_raise("Arity mismatch")
    }
}

/// Defines a fixnum division operation that validates both types before testing for zero.
// macro
pub fn xae_def_b_fx_divisor(fname: Val, bname: Val, op: Val) -> Val {
    vec![sym("def"), fname, vec![sym("args#"), sym("genv#")], vec![sym("xae-arity2"), sym("args#"), bname], vec![sym("let"), vec![vec![sym("a#"), vec![sym("xae-expect-idx"), vec![sym("car"), sym("args#")], bname]], vec![sym("b#"), vec![sym("xae-expect-idx"), vec![sym("cadr"), sym("args#")], bname]]], vec![sym("if"), vec![sym("fx="), sym("b#"), 0], vec![sym("xae-raise"), "Division by zero"], vec![op, sym("a#"), sym("b#")]]]]
}

/// Raises spawn's argument-list error with the improper tail's type, as both compiled runtimes report it (like apply).
pub fn xae_check_spawn_args(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if pairp(xs) {
        xae_check_spawn_args(tail(xs))
    } else {
        xae_raise(concat("spawn: expected proper list, got ", xae_type_name(xs)))
    }
}

/// Builtin handler for spawn snapshotting callable and genv to launch a real OS-thread actor running xae-actor-entry.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_b_spawn(args: Val, genv: Val) -> Val {
    xae_arity2(args, "spawn");
    let fn_ = head(args);
    let a_list = head(tail(args));
    if ((!al_truthy(&(functionp(fn_)))) || al_truthy(&(xae_futurep(fn_)))) {
        xae_raise("Not callable")
    } else {
        xae_check_spawn_args(a_list);
        xae_check_pure(a_list, "spawn");
        let fn_snap = xae_snap_fn(fn_);
        let genv_snap = xae_snap_genv(genv);
        spawn(xae_actor_entry, vec![fn_snap, xae_wire_pack(a_list), genv_snap, self_()])
    }
}

/// Builtin handler for make-pid validating unsigned 32-bit node and local actor ids before constructing a pid.
// !caps: !net
pub fn xae_b_make_pid(args: Val, genv: Val) -> Val {
    xae_arity2(args, "make-pid");
    let nid = head(args);
    let lid = head(tail(args));
    if ((!numberp(nid)) ||
        (!numberp(lid)) ||
        (nid < 0) ||
        (lid < 0) ||
        (nid > 4294967295) ||
        (lid > 4294967295)) {
        xae_raise("make-pid expects node and local ids in 0..4294967295")
    } else {
        make_pid(nid, lid)
    }
}

/// Builtin handler for send enforcing pure payload immutability and connected-peer checks for remote nodes. Node 0 is
/// the runtime's local alias (pids minted before node-listen keep it), so it never needs a connected peer.
// !caps: !actors
pub fn xae_b_send(args: Val, genv: Val) -> Val {
    xae_arity2(args, "send");
    let pid = xae_expect_pid(head(args), "send");
    let msg = head(tail(args));
    xae_check_pure(msg, "send");
    if (!al_truthy(&(xae_genv_is_child(genv)))) {
        let tnid = xae_pid_node_id(pid);
        let lnid = xae_pid_node_id(self_());
        if ((!(tnid == lnid)) && (!(tnid == 0)) && (!xae_genv_peers(genv).contains_key(tnid))) {
            xae_raise(concat("send: remote node ", tnid.to_string(), " is not connected"));
        }
    }
    send(pid, xae_wire_pack(msg))
}

/// Builtin handler for recv pulling from the selective-receive stash or blocking on the actor mailbox.
// !caps: !actors
pub fn xae_b_recv(args: Val, genv: Val) -> Val {
    xae_arity0(args, "recv");
    xae_recv_loop(genv)
}

/// Builtin handler for recv-timeout rejecting BigInt timeouts and draining the stash before waiting.
// !caps: !actors
pub fn xae_b_recv_timeout(args: Val, genv: Val) -> Val {
    let ms = xae_expect_int(xae_arity1(args, "recv-timeout"), "recv-timeout");
    if al_truthy(&(xae_fix61p(ms))) {
        xae_recv_timeout_loop(ms, genv)
    } else {
        xae_raise("Expected integer")
    }
}

/// Security: the interpreter delegates to the host runtime's node-listen / node-connect, so it speaks the identical
/// authenticated transport: 127.0.0.1-only bind (opt-in ALIEN_NODE_BIND), mandatory env ALIEN_NODE_COOKIE (>= 16 bytes)
/// and the mutual HMAC-SHA256 challenge-response handshake (the cookie never crosses the wire) before any frame
/// (see src/xa_air_rt_w2_par.aln); sha256 / hmac-sha256 are the same host builtins.
// !caps: !net
pub fn xae_b_node_listen(args: Val, genv: Val) -> Val {
    xae_arity2(args, "node-listen");
    let nid = xae_expect_int(head(args), "node-listen");
    let port = xae_expect_int(head(tail(args)), "node-listen");
    if ((nid < 0) || (port < 0) || (port > 65535)) {
        xae_raise("node-listen expects valid node-id and port 0..65535")
    } else {
        let r = node_listen(nid, port);
        (r, xae_genv_with_node(genv, nid))
    }
}

/// Builtin handler for node-connect validating peer id/port, opening authenticated TCP link, and recording peer in genv.
// !caps: !net
pub fn xae_b_node_connect(args: Val, genv: Val) -> Val {
    xae_arity3(args, "node-connect");
    let peer = xae_expect_int(head(args), "node-connect");
    let host = xae_expect_str(head(tail(args)), "node-connect");
    let port = xae_expect_int(nth(2, args), "node-connect");
    if ((peer < 0) || (port <= 0) || (port > 65535)) {
        xae_raise("node-connect expects valid peer-node-id and port 1..65535")
    } else {
        let r = node_connect(peer, host, port);
        (r, xae_genv_with_peers(genv, map_put(xae_genv_peers(genv), peer, true)))
    }
}

/// Checks whether an ASCII byte code is a valid leading identifier character (A-Z, a-z, _).
pub fn xae_mod_alpha_p(c: Val) -> Val {
    (((c >= 65) && (c <= 90)) || (((c >= 97) && (c <= 122)) || (c == 95)))
}

/// Checks whether an ASCII byte code is valid inside a module/alias segment (alphanumeric, _, -).
pub fn xae_mod_rest_p(c: Val) -> Val {
    al_or(xae_mod_alpha_p(c), || (((c >= 48) && (c <= 57)) || (c == 45)))
}

/// Scans remaining bytes of a module alias segment to ensure all match xae-mod-rest-p.
pub fn xae_mod_valid_seg_loop(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xae_mod_rest_p(al_at(s, i)))) {
        xae_mod_valid_seg_loop(s, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Validates a single 1..64 char module alias identifier starting with an ASCII letter or underscore.
pub fn xae_mod_valid_seg_p(s: Val) -> Val {
    if stringp(s) {
        if (s.len() >= 1) {
            if (s.len() <= 64) {
                if al_truthy(&(xae_mod_alpha_p(al_at(s, 0)))) {
                    xae_mod_valid_seg_loop(s, 1, s.len())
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

/// Validates dot-separated module path segments (at most 8 segments, each starting with alpha/_).
pub fn xae_mod_valid_name_loop(s: Val, i: Val, n: Val, dotstart: Val, seg_cnt: Val) -> Val {
    if (i >= n) {
        ((i > dotstart) && (seg_cnt <= 8))
    } else {
        let c = al_at(s, i);
        if (c == 46) {
            if ((i == dotstart) || (seg_cnt >= 8)) {
                None
            } else {
                xae_mod_valid_name_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), al_wrap((seg_cnt + 1)))
            }
        } else if (i == dotstart) {
            if al_truthy(&(xae_mod_alpha_p(c))) {
                xae_mod_valid_name_loop(s, al_wrap((i + 1)), n, dotstart, seg_cnt)
            } else {
                None
            }
        } else if al_truthy(&(xae_mod_rest_p(c))) {
            xae_mod_valid_name_loop(s, al_wrap((i + 1)), n, dotstart, seg_cnt)
        } else {
            None
        }
    }
}

/// Validates a dotted module name (1..64 bytes, 1..8 valid segments) for AOT module parity.
pub fn xae_mod_valid_name_p(s: Val) -> Val {
    if stringp(s) {
        if (s.len() >= 1) {
            (if (s.len() <= 64) { xae_mod_valid_name_loop(s, 0, s.len(), 0, 1) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Finds the byte index of the rightmost '/' in a string, or -1 if unqualified.
pub fn xae_mod_last_slash(s: String, i: i64, last: i64) -> i64 {
    if (i >= s.len()) {
        last
    } else {
        xae_mod_last_slash(s, al_wrap((i + 1)), (if (al_at(s, i) == 47) { i } else { last }))
    }
}

/// Base name of a possibly module-qualified lowercase name: everything after the last `/`. A trait declared
/// inside `(module m ...)` is named `m/Ord` and its methods `m/cmp`, while the one method they describe, and
/// every generated helper name derived from it, keeps the base name `cmp`.
pub fn xae_base_name(nm: String) -> String {
    let sl = xae_mod_last_slash(nm, 0, -1);
    if (sl < 0) {
        nm
    } else {
        (&nm[al_wrap((sl + 1))..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Module a qualified lowercase name belongs to, or nil for an unqualified one.
pub fn xae_name_mod(nm: String) -> Val {
    let sl = xae_mod_last_slash(nm, 0, -1);
    if (sl <= 0) {
        None
    } else {
        (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Tests whether a declared trait or trait-method name is a plain name, or the `mod/name` form module flattening
/// gives a declaration written inside `(module ...)`: a valid module name, one `/`, and a non-empty base name.
pub fn xae_qual_name_ok_p(nm: String) -> bool {
    let sl = xae_mod_last_slash(nm, 0, -1);
    if (nm.len() == 0) {
        None
    } else if (sl < 0) {
        true
    } else if ((sl == 0) || (sl == al_wrap((nm.len() - 1)))) {
        None
    } else if (string_find((&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "/", 0) >= 0) {
        None
    } else {
        xae_mod_valid_name_p((&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    }
}

/// Fast-path check testing whether a top-level form list contains any module or import declarations.
pub fn xae_mod_has_forms_p(forms: Vec<Val>) -> bool {
    if forms.is_none() {
        None
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "module") || (hn == "import")) {
                true
            } else {
                xae_mod_has_forms_p(tail(forms))
            }
        } else {
            xae_mod_has_forms_p(tail(forms))
        }
    }
}

/// Validates a module-local identifier symbol, rejecting any '/' character and returning lowercase text.
pub fn xae_mod_check_no_slash_sym(sym_2: Val, what: String) -> String {
    if (!symbolp(sym_2)) {
        xae_raise(concat("Module error: expected identifier for ", what))
    } else {
        let s = sym_2.to_string();
        if (string_find(s, "/", 0) >= 0) {
            xae_raise(concat("Module error: identifier cannot contain '/': ", s))
        } else {
            string_downcase(s)
        }
    }
}

/// Registers generated struct field accessors (S-f) and updaters (S-with-f) in a module's local def table, stopping at
/// an improper tail so the expanded struct's field validator reports it (as the compiler does).
pub fn xae_mod_add_struct_defs(nstr: String, fields: Val, defmap: XaeStrSet) -> XaeStrSet {
    if (!pairp(fields)) {
        defmap
    } else {
        let f0 = head(fields);
        let fsym = (if pairp(f0) { head(f0) } else { f0 });
        let fnm = string_downcase(fsym.to_string());
        let d1 = map_put(defmap, concat(nstr, "-", fnm), true);
        let d2 = map_put(d1, concat(nstr, "-with-", fnm), true);
        xae_mod_add_struct_defs(nstr, tail(fields), d2)
    }
}

/// Registers generated ADT variant field accessors (V-f) in a module's local def table, stopping at an improper tail
/// so the expanded `data` validator reports it (as the compiler does).
pub fn xae_mod_add_data_var_defs(vname: String, fspecs: Val, defmap: XaeStrSet) -> XaeStrSet {
    if (!pairp(fspecs)) {
        defmap
    } else {
        let f0 = head(fspecs);
        let fsym = (if pairp(f0) { head(f0) } else { f0 });
        let fnm = string_downcase(fsym.to_string());
        xae_mod_add_data_var_defs(vname, tail(fspecs), map_put(defmap, concat(vname, "-", fnm), true))
    }
}

/// Registers ADT variant constructors, predicates, accessors, and nullary/ctor tags for a module's data decl, rejecting a
/// `/` in a variant or field name (an improper variant list or field list is left to the expanded `data` validator,
/// matching the compiler).
pub fn xae_mod_add_data_vars(tname: String, vars: Val, defmap: XaeStrSet, adtset: HashMap<String, Symbol>) -> (XaeStrSet, HashMap<String, Symbol>) {
    if (!pairp(vars)) {
        cons(defmap, adtset)
    } else {
        let v = head(vars);
        let vsym = (if symbolp(v) { v } else { (if pairp(v) { head(v) } else { None }) });
        let vn = xae_mod_check_no_slash_sym(vsym, concat("variant of ", tname));
        let fspecs = (if symbolp(v) { None } else { tail(v) });
        let _fchk = xae_mod_chk_no_slash_names(fspecs);
        let d1 = map_put(map_put(defmap, vn, true), concat(vn, "-p"), true);
        let d2 = xae_mod_add_data_var_defs(vn, fspecs, d1);
        let a1 = map_put(adtset, vn, (if fspecs.is_none() { sym("nullary") } else { sym("ctor") }));
        xae_mod_add_data_vars(tname, tail(vars), d2, a1)
    }
}

/// Collects validated lowercase symbol names from an (export ...) form inside a module body.
pub fn xae_mod_add_exports_loop(syms: Vec<Val>, mname: String, exps: XaeStrList) -> XaeStrList {
    if syms.is_none() {
        exps
    } else {
        let nm = xae_mod_check_no_slash_sym(head(syms), concat("export in module ", mname));
        xae_mod_add_exports_loop(tail(syms), mname, cons(nm, exps))
    }
}

/// Module-pass heuristic distinguishing a typed struct field (f T) from an untyped field name list.
pub fn xae_mod_field_texpr_p(texpr: Val, tpset: XaeStrSet, typmap: XaeStrIntMap) -> bool {
    if al_truthy(&(xae_known_type_sym_p(texpr))) {
        true
    } else if al_truthy(&(xae_sym_bang_p(texpr))) {
        xae_check_bang_type(texpr);
        true
    } else if symbolp(texpr) {
        let low = string_downcase(texpr.to_string());
        ((string_find(low, "/", 0) >= 0) || (tpset.contains_key(low) || typmap.contains_key(low)))
    } else if (pairp(texpr) && (xae_proper_list_len_loop(texpr, 0) >= 0) && symbolp(head(texpr))) {
        true
    } else {
        None
    }
}

/// Normalizes parenthesized vs flat struct field lists during module definition scanning.
pub fn xae_mod_raw_struct_fields(r2: Val, tpset: Val, typmap: Val) -> Val {
    if r2.is_none() {
        None
    } else if (tail(r2).is_none() && (head(r2).is_none() || pairp(head(r2)))) {
        let f0 = head(r2);
        if f0.is_none() {
            None
        } else if (symbolp(head(f0)) &&
            pairp(tail(f0)) &&
            tail(tail(f0)).is_none() &&
            (al_truthy(&(xae_t21a_ntbase_p(head(tail(f0))))) ||
                al_truthy(&(xae_mod_field_texpr_p(head(tail(f0)), tpset, typmap))))) {
            vec![f0]
        } else {
            f0
        }
    } else {
        r2
    }
}

/// Counts elements of a type-parameter list when every element is a symbol, returning -1 otherwise.
pub fn xae_mod_sym_list_len(xs: Val, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else if (pairp(xs) && symbolp(head(xs)) && (!head(xs).is_none()) && (!(al_eq(head(xs), true)))) {
        xae_mod_sym_list_len(tail(xs), al_wrap((acc + 1)))
    } else {
        -1
    }
}

/// Non-throwing parser for a type header (`Name` or `(Name T ...)`) returning `(name . arity)` or nil.
pub fn xae_mod_try_type_hdr(hdr: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none()) && (!(al_eq(hdr, true)))) {
        cons(string_downcase(hdr.to_string()), 0)
    } else if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none()) && (!(al_eq(head(hdr), true)))) {
        let n = xae_mod_sym_list_len(tail(hdr), 0);
        if (n >= 0) {
            cons(string_downcase(head(hdr).to_string()), n)
        } else {
            None
        }
    } else {
        None
    }
}

/// Non-throwing prescan of declared struct/data/type arities in a module body for cross-module import hints.
pub fn xae_mod_prescan_types_safe(body: Val, acc: Val) -> Val {
    if body.is_none() {
        acc
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) {
                let hi = xae_mod_try_type_hdr(head(tail(f)));
                if hi.is_none() {
                    xae_mod_prescan_types_safe(tail(body), acc)
                } else {
                    xae_mod_prescan_types_safe(tail(body), map_put(acc, head(hi), tail(hi)))
                }
            } else {
                xae_mod_prescan_types_safe(tail(body), acc)
            }
        } else {
            xae_mod_prescan_types_safe(tail(body), acc)
        }
    }
}

/// Collects raw exported symbol names from one `(export ...)` clause without throwing on malformed items.
pub fn xae_mod_prescan_exp_syms(syms: Val, acc: Val) -> Val {
    if syms.is_none() {
        acc
    } else if (pairp(syms) && symbolp(head(syms))) {
        xae_mod_prescan_exp_syms(tail(syms), map_put(acc, string_downcase(head(syms).to_string()), true))
    } else if pairp(syms) {
        xae_mod_prescan_exp_syms(tail(syms), acc)
    } else {
        acc
    }
}

/// Walks a module body collecting all declared export names into a map set.
pub fn xae_mod_prescan_mod_exports(body: Val, acc: Val) -> Val {
    if body.is_none() {
        acc
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "export")) {
            xae_mod_prescan_mod_exports(tail(body), xae_mod_prescan_exp_syms(tail(f), acc))
        } else {
            xae_mod_prescan_mod_exports(tail(body), acc)
        }
    }
}

/// Restricts a module's prescanned type arity map to the type names listed in its `(export ...)` clauses.
pub fn xae_mod_filter_exp_types(ks: Val, typmap: Val, expset: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        if expset.contains_key(k) {
            xae_mod_filter_exp_types(tail(ks), typmap, expset, map_put(acc, k, typmap.get(k)))
        } else {
            xae_mod_filter_exp_types(tail(ks), typmap, expset, acc)
        }
    }
}

/// Pre-indexes every module's exported type names/arities so sibling `(import ...)` forms disambiguate 1-field structs.
pub fn xae_mod_prescan_mod_exptyps(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "module") &&
            pairp(tail(f)) &&
            symbolp(head(tail(f))) &&
            al_truthy(&(xae_proper_list_p(f)))) {
            let mname = string_downcase(head(tail(f)).to_string());
            if (al_truthy(&(xae_mod_valid_name_p(mname))) && (!acc.contains_key(mname))) {
                let body = tail(tail(f));
                let typs = xae_mod_prescan_types_safe(body, HashMap::new());
                let exps = xae_mod_prescan_mod_exports(body, HashMap::new());
                let exptyps = xae_mod_filter_exp_types(map_keys(typs), typs, exps, HashMap::new());
                xae_mod_prescan_mod_exptyps(tail(forms), map_put(acc, mname, exptyps))
            } else {
                xae_mod_prescan_mod_exptyps(tail(forms), acc)
            }
        } else {
            xae_mod_prescan_mod_exptyps(tail(forms), acc)
        }
    }
}

/// Non-throwing option scan for `(import mod ...)` returning `#(has-as has-only onlyset)` for field-type hints.
pub fn xae_mod_scan_imp_opts(opts: Val, hasas: Val, hasonly: Val, onlyset: Val) -> Val {
    if (!pairp(opts)) {
        vec![hasas, hasonly, onlyset]
    } else {
        let kw = head(opts);
        if (!symbolp(kw)) {
            vec![true, None, HashMap::new()]
        } else {
            let ks = string_downcase(kw.to_string());
            if (ks == ":as") {
                if pairp(tail(opts)) {
                    xae_mod_scan_imp_opts(tail(tail(opts)), true, hasonly, onlyset)
                } else {
                    vec![true, None, HashMap::new()]
                }
            } else if (ks == ":only") {
                if (pairp(tail(opts)) && al_truthy(&(xae_proper_list_p(head(tail(opts)))))) {
                    xae_mod_scan_imp_opts(tail(tail(opts)), hasas, true, xae_mod_prescan_exp_syms(head(tail(opts)), onlyset))
                } else {
                    vec![true, None, HashMap::new()]
                }
            } else {
                vec![true, None, HashMap::new()]
            }
        }
    }
}

/// Merges exported types from an unqualified imported module (filtered by `:only` if present) into `acc`.
pub fn xae_mod_put_imp_types(ks: Val, exptyps: Val, hasonly: Val, onlyset: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        if (al_truthy(&(hasonly)) && (!onlyset.contains_key(k))) {
            xae_mod_put_imp_types(tail(ks), exptyps, hasonly, onlyset, acc)
        } else {
            xae_mod_put_imp_types(tail(ks), exptyps, hasonly, onlyset, map_put(acc, k, exptyps.get(k)))
        }
    }
}

/// Updates a module body's field-type map when an unqualified `(import mod ...)` brings exported types in scope.
pub fn xae_mod_scan_imp_types(impform: Val, mod_exptyps: Val, field_types: Val) -> Val {
    if (al_truthy(&(xae_proper_list_p(impform))) &&
        pairp(tail(impform)) &&
        symbolp(head(tail(impform)))) {
        let tname = string_downcase(head(tail(impform)).to_string());
        if (!mod_exptyps.contains_key(tname)) {
            field_types
        } else {
            let opts = xae_mod_scan_imp_opts(tail(tail(impform)), None, None, HashMap::new());
            let hasas = al_at(opts, 0);
            let hasonly = al_at(opts, 1);
            let onlyset = al_at(opts, 2);
            let exptyps = mod_exptyps.get(tname);
            if al_truthy(&(hasas)) {
                field_types
            } else {
                xae_mod_put_imp_types(map_keys(exptyps), exptyps, hasonly, onlyset, field_types)
            }
        }
    } else {
        field_types
    }
}

/// Prescans type headers so forward declarations and outer types disambiguate one-field structs.
pub fn xae_mod_prescan_types(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        let hn = if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            string_downcase(head(f).to_string())
        } else {
            ""
        };
        if (hn == "type") {
            let hinfo = xae_parse_type_alias_hdr(head(tail(f)));
            xae_mod_prescan_types(tail(forms), map_put(acc, al_at(hinfo, 0), al_at(hinfo, 1)))
        } else if ((hn == "struct") || (hn == "defstruct") || (hn == "data")) {
            let hinfo = xae_parse_type_hdr(head(tail(f)), "Type error");
            xae_mod_prescan_types(tail(forms), map_put(acc, al_at(hinfo, 0), al_at(hinfo, 1)))
        } else {
            xae_mod_prescan_types(tail(forms), acc)
        }
    }
}

/// Scans a module body to collect exports, local definitions, type arities, and ADT constructors, rejecting nested
/// modules/defvar and a `/` in a definition, type, variant or field name.
pub fn xae_mod_scan_body(field_types: Val, mod_exptyps: Val, body: Val, mname: Val, exps: Val, defmap: Val, typmap: Val, adtset: Val) -> Val {
    if body.is_none() {
        vec![reverse(exps), defmap, typmap, adtset]
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "module") {
                xae_raise("Module error: nested modules are not allowed")
            } else if (hn == "import") {
                xae_mod_scan_body(xae_mod_scan_imp_types(f, mod_exptyps, field_types), mod_exptyps, tail(body), mname, exps, defmap, typmap, adtset)
            } else if (hn == "export") {
                if (xae_proper_list_len_loop(f, 0) < 0) {
                    xae_raise(concat("Module error: invalid export form in module ", mname))
                } else {
                    xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, xae_mod_add_exports_loop(tail(f), mname, exps), defmap, typmap, adtset)
                }
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                if (!pairp(tail(f))) {
                    xae_raise(concat("Module error: malformed definition in module ", mname))
                } else {
                    let hinfo = xae_parse_fn_hdr(head(tail(f)));
                    let nm = xae_mod_check_no_slash_sym(al_at(hinfo, 0), concat(hn, " in module ", mname));
                    xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, map_put(defmap, nm, true), typmap, adtset)
                }
            } else if (hn == "defmacro") {
                if (!pairp(tail(f))) {
                    xae_raise(concat("Module error: malformed definition in module ", mname))
                } else {
                    let nm = xae_mod_check_no_slash_sym(head(tail(f)), concat(hn, " in module ", mname));
                    xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, map_put(defmap, nm, true), typmap, adtset)
                }
            } else if (hn == "type") {
                if (!(xae_proper_list_len_loop(f, 0) == 3)) {
                    xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
                } else {
                    let hinfo = xae_parse_type_alias_hdr(head(tail(f)));
                    let aname = al_at(hinfo, 0);
                    let ntparams = al_at(hinfo, 1);
                    let _chk = if (string_find(aname, "/", 0) >= 0) {
                        xae_raise(concat("Module error: type alias name cannot contain '/': ", aname))
                    } else {
                        true
                    };
                    xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, map_put(defmap, aname, true), map_put(typmap, aname, ntparams), adtset)
                }
            } else if (hn == "defvar") {
                xae_raise("Pure error: Alien is strictly pure; defvar is not supported")
            } else if (hn == "trait") {
                xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, xae_mod_add_trait_defs(cons(xae_mod_trait_decl_name(f, mname), xae_mod_trait_method_names(tail(tail(f)), mname, None)), defmap), xae_t15_mod_add_trait_assocs(f, typmap), adtset)
            } else if (hn == "impl") {
                xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, defmap, typmap, adtset)
            } else if ((hn == "struct") || (hn == "defstruct")) {
                if (!pairp(tail(f))) {
                    xae_raise(concat("Module error: invalid struct in module ", mname))
                } else {
                    let hinfo = xae_parse_type_hdr(head(tail(f)), "Struct error");
                    let sname = al_at(hinfo, 0);
                    let ntparams = al_at(hinfo, 1);
                    let _chk = if (string_find(sname, "/", 0) >= 0) {
                        xae_raise(concat("Module error: struct name cannot contain '/': ", sname))
                    } else {
                        true
                    };
                    let _pchk = if al_truthy(&(xae_proper_list_p(f))) {
                        true
                    } else {
                        xae_raise("Struct error: malformed struct form")
                    };
                    let tpset = xae_tparam_set(al_at(hinfo, 2), HashMap::new());
                    let fields = xae_mod_raw_struct_fields(tail(tail(f)), tpset, map_merge(field_types, typmap));
                    let _fchk = xae_mod_chk_no_slash_names(fields);
                    let d0 = map_put(map_put(map_put(defmap, sname, true), concat("make-", sname), true), concat(sname, "-p"), true);
                    let d1 = xae_mod_add_struct_defs(sname, fields, d0);
                    xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, d1, map_put(typmap, sname, ntparams), adtset)
                }
            } else if (hn == "data") {
                if (!pairp(tail(f))) {
                    xae_raise(concat("Module error: invalid data type in module ", mname))
                } else {
                    let hinfo = xae_parse_type_hdr(head(tail(f)), "Data error");
                    let tname = al_at(hinfo, 0);
                    let ntparams = al_at(hinfo, 1);
                    let _chk = if (string_find(tname, "/", 0) >= 0) {
                        xae_raise(concat("Module error: data name cannot contain '/': ", tname))
                    } else {
                        true
                    };
                    let d0 = map_put(map_put(defmap, tname, true), concat(tname, "-p"), true);
                    let res = xae_mod_add_data_vars(tname, tail(tail(f)), d0, adtset);
                    xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, head(res), map_put(typmap, tname, ntparams), tail(res))
                }
            } else {
                xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, defmap, typmap, adtset)
            }
        } else {
            xae_mod_scan_body(field_types, mod_exptyps, tail(body), mname, exps, defmap, typmap, adtset)
        }
    }
}

/// Lowercase name of a `(trait (Name a) ...)` declaration inside a module, rejecting a hand-written `/`.
pub fn xae_mod_trait_decl_name(f: Val, mname: String) -> String {
    let hdr = (if pairp(tail(f)) { head(tail(f)) } else { None });
    if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) {
        xae_mod_check_no_slash_sym(head(hdr), concat("trait in module ", mname))
    } else {
        xae_raise(concat("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...) in module ", mname))
    }
}

/// Lowercase method names a module trait declares (signatures and default methods, a `:super` clause skipped),
/// each a member of the module callable as `m/<method>`; a malformed method is left for the trait validator.
pub fn xae_mod_trait_method_names(ms0: Val, mname: String, acc: XaeStrList) -> XaeStrList {
    xae_mod_trait_method_names_l(xae_trait_body_items(ms0), mname, acc)
}

/// Spine walk of xae-mod-trait-method-names over the method items.
pub fn xae_mod_trait_method_names_l(ms: Val, mname: String, acc: XaeStrList) -> XaeStrList {
    if (!pairp(ms)) {
        reverse(acc)
    } else {
        let m = head(ms);
        let mh = xae_trait_item_head(m);
        xae_mod_trait_method_names_l(tail(ms), mname, if (symbolp(mh) && (!mh.is_none())) {
            cons(xae_mod_check_no_slash_sym(mh, concat("trait method in module ", mname)), acc)
        } else {
            acc
        })
    }
}

/// Registers a module trait and its methods in the module definition table, so they are qualified, exported,
/// kept private and imported exactly as the module's functions and types are.
pub fn xae_mod_add_trait_defs(names: XaeStrList, defmap: XaeStrSet) -> XaeStrSet {
    if names.is_none() {
        defmap
    } else {
        xae_mod_add_trait_defs(tail(names), map_put(defmap, head(names), true))
    }
}

/// Maps each trait a module declares to its method names, so `(export Ord)` exports the trait's methods with it.
pub fn xae_mod_trait_exp_map(body: Vec<Val>, mname: String, acc: Val) -> Val {
    if body.is_none() {
        acc
    } else {
        let f = head(body);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "trait") &&
            pairp(tail(f))) {
            xae_mod_trait_exp_map(tail(body), mname, map_put(acc, xae_mod_trait_decl_name(f, mname), xae_mod_trait_method_names(tail(tail(f)), mname, None)))
        } else {
            xae_mod_trait_exp_map(tail(body), mname, acc)
        }
    }
}

/// Extends an export list with the methods of every exported trait: exporting a trait exports the interface it
/// declares, while an unexported trait and its methods stay private to the module.
pub fn xae_mod_add_trait_exports(exps: XaeStrList, tmap: Val, acc: XaeStrList) -> XaeStrList {
    if exps.is_none() {
        reverse(acc)
    } else {
        let e = head(exps);
        let ms = tmap.get(e);
        xae_mod_add_trait_exports(tail(exps), tmap, (if ms.is_none() { cons(e, acc) } else { xae_rev_onto(reverse(ms), cons(e, acc)) }))
    }
}

/// Verifies every symbol named in (export ...) is actually defined in the module and builds the export map.
pub fn xae_mod_verify_exports(exps: XaeStrList, defmap: XaeStrSet, mname: String, acc: XaeStrSet) -> XaeStrSet {
    if exps.is_none() {
        acc
    } else {
        let e = head(exps);
        if (!defmap.contains_key(e)) {
            xae_raise(concat("Module error: exported symbol ", e, " is not defined in module ", mname))
        } else {
            xae_mod_verify_exports(tail(exps), defmap, mname, map_put(acc, e, true))
        }
    }
}

/// Collects lowercase names of all defmacro definitions inside a module body for import conflict checks.
pub fn xae_mod_macro_names(body: Val, acc: XaeStrSet) -> XaeStrSet {
    if (!pairp(body)) {
        acc
    } else {
        let f = head(body);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "defmacro") &&
            pairp(tail(f)) &&
            symbolp(head(tail(f)))) {
            xae_mod_macro_names(tail(body), map_put(acc, string_downcase(head(tail(f)).to_string()), true))
        } else {
            xae_mod_macro_names(tail(body), acc)
        }
    }
}

/// First pass over a program indexing all modules and top-level definitions/types/ADTs before rewriting.
pub fn xae_mod_collect_loop(outer_types: Val, mod_exptyps: Val, forms: Val, modmap: Val, topdefs: Val, toptypes: Val, topadt: Val) -> Val {
    if forms.is_none() {
        vec![modmap, topdefs, toptypes, topadt]
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f))) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "module") {
                if ((xae_proper_list_len_loop(f, 0) < 0) || (!pairp(tail(f))) || (!symbolp(head(tail(f))))) {
                    xae_raise("Module error: expected (module name ...)")
                } else {
                    let mname = string_downcase(head(tail(f)).to_string());
                    if (!al_truthy(&(xae_mod_valid_name_p(mname)))) {
                        xae_raise(concat("Module error: invalid module name ", head(tail(f)).to_string()))
                    } else if modmap.contains_key(mname) {
                        xae_raise(concat("Module error: duplicate module ", mname))
                    } else {
                        let local_types = xae_mod_prescan_types(tail(tail(f)), HashMap::new());
                        let sc = xae_mod_scan_body(outer_types, mod_exptyps, tail(tail(f)), mname, None, HashMap::new(), local_types, HashMap::new());
                        let exps = xae_mod_add_trait_exports(al_at(sc, 0), xae_mod_trait_exp_map(tail(tail(f)), mname, HashMap::new()), None);
                        let expmap = xae_mod_verify_exports(exps, al_at(sc, 1), mname, HashMap::new());
                        let mrec = vec![
                            expmap,
                            al_at(sc, 1),
                            al_at(sc, 2),
                            al_at(sc, 3),
                            xae_mod_macro_names(tail(tail(f)), HashMap::new())
                        ];
                        xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), map_put(modmap, mname, mrec), topdefs, toptypes, topadt)
                    }
                }
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                if pairp(tail(f)) {
                    let hinfo = xae_parse_fn_hdr(head(tail(f)));
                    let nm = xae_mod_check_no_slash_sym(al_at(hinfo, 0), hn);
                    xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, map_put(topdefs, nm, true), toptypes, topadt)
                } else {
                    xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, topdefs, toptypes, topadt)
                }
            } else if (hn == "defmacro") {
                if pairp(tail(f)) {
                    let nm = xae_mod_check_no_slash_sym(head(tail(f)), hn);
                    xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, map_put(topdefs, nm, true), toptypes, topadt)
                } else {
                    xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, topdefs, toptypes, topadt)
                }
            } else if (hn == "type") {
                if (!(xae_proper_list_len_loop(f, 0) == 3)) {
                    xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
                } else {
                    let hinfo = xae_parse_type_alias_hdr(head(tail(f)));
                    let aname = al_at(hinfo, 0);
                    let ntparams = al_at(hinfo, 1);
                    let _chk = if (string_find(aname, "/", 0) >= 0) {
                        xae_raise(concat("Module error: identifier cannot contain '/': ", aname))
                    } else {
                        true
                    };
                    xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, topdefs, map_put(toptypes, aname, ntparams), topadt)
                }
            } else if (hn == "defvar") {
                xae_raise("Pure error: Alien is strictly pure; defvar is not supported")
            } else if ((hn == "struct") || (hn == "defstruct")) {
                if (!pairp(tail(f))) {
                    xae_raise("Struct error: invalid struct form")
                } else {
                    let hinfo = xae_parse_type_hdr(head(tail(f)), "Struct error");
                    let sname = al_at(hinfo, 0);
                    let ntparams = al_at(hinfo, 1);
                    let _chk = if (string_find(sname, "/", 0) >= 0) {
                        xae_raise(concat("Module error: identifier cannot contain '/': ", sname))
                    } else {
                        true
                    };
                    let _pchk = if al_truthy(&(xae_proper_list_p(f))) {
                        true
                    } else {
                        xae_raise("Struct error: malformed struct form")
                    };
                    xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, topdefs, map_put(toptypes, sname, ntparams), topadt)
                }
            } else if (hn == "data") {
                if (!pairp(tail(f))) {
                    xae_raise("Data error: invalid data form")
                } else {
                    let hinfo = xae_parse_type_hdr(head(tail(f)), "Data error");
                    let tname = al_at(hinfo, 0);
                    let ntparams = al_at(hinfo, 1);
                    let _chk = if (string_find(tname, "/", 0) >= 0) {
                        xae_raise(concat("Module error: identifier cannot contain '/': ", tname))
                    } else {
                        true
                    };
                    let res = xae_mod_add_data_vars(tname, tail(tail(f)), topdefs, topadt);
                    xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, head(res), map_put(toptypes, tname, ntparams), tail(res))
                }
            } else {
                xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, topdefs, toptypes, topadt)
            }
        } else {
            xae_mod_collect_loop(outer_types, mod_exptyps, tail(forms), modmap, topdefs, toptypes, topadt)
        }
    }
}

/// Validates every symbol in an import's :only (...) list against the target module's exports.
pub fn xae_mod_parse_only_list(syms: Vec<Val>, tname: String, expmap: XaeStrSet, onlyset: XaeStrSet) -> XaeStrSet {
    if syms.is_none() {
        onlyset
    } else {
        let s = xae_mod_check_no_slash_sym(head(syms), concat(":only import of ", tname));
        if (!expmap.contains_key(s)) {
            xae_raise(concat("Module error: symbol ", s, " is not exported by module ", tname))
        } else {
            xae_mod_parse_only_list(tail(syms), tname, expmap, map_put(onlyset, s, true))
        }
    }
}

/// Parses optional :as alias and :only (...) modifiers on an (import ...) form, rejecting duplicates or unknown keys.
pub fn xae_mod_parse_imp_opts(opts: Val, tname: Val, expmap: Val, alias: Val, onlyset: Val, hasonly: Val) -> Val {
    if opts.is_none() {
        vec![alias, onlyset, hasonly]
    } else {
        let kw = head(opts);
        if (!symbolp(kw)) {
            xae_raise(concat("Module error: invalid import option in import of ", tname))
        } else {
            let ks = string_downcase(kw.to_string());
            if (ks == ":as") {
                if (!alias.is_none()) {
                    xae_raise(concat("Module error: duplicate :as option in import of ", tname))
                } else if ((!pairp(tail(opts))) || (!symbolp(head(tail(opts))))) {
                    xae_raise(concat("Module error: invalid :as option in import of ", tname))
                } else {
                    let al = string_downcase(head(tail(opts)).to_string());
                    if (!al_truthy(&(xae_mod_valid_seg_p(al)))) {
                        xae_raise(concat("Module error: invalid import alias ", head(tail(opts)).to_string()))
                    } else {
                        xae_mod_parse_imp_opts(tail(tail(opts)), tname, expmap, al, onlyset, hasonly)
                    }
                }
            } else if (ks == ":only") {
                if (al_truthy(&(hasonly)) ||
                    (!pairp(tail(opts))) ||
                    (xae_proper_list_len_loop(head(tail(opts)), 0) < 0)) {
                    xae_raise(concat("Module error: invalid :only option in import of ", tname))
                } else {
                    let os = xae_mod_parse_only_list(head(tail(opts)), tname, expmap, HashMap::new());
                    xae_mod_parse_imp_opts(tail(tail(opts)), tname, expmap, alias, os, true)
                }
            } else {
                xae_raise(concat("Module error: unknown import option ", ks))
            }
        }
    }
}

/// Binds unqualified imported names while rejecting conflicts with local defs, top-level defs, top-level macros, or other imports.
pub fn xae_mod_bind_unqual_keys(keys: XaeStrList, tname: String, curmod: Val, localdefs: XaeStrSet, unqual: HashMap<String, XaeStrPair>, macset: XaeStrSet) -> HashMap<String, XaeStrPair> {
    if keys.is_none() {
        unqual
    } else {
        let k = head(keys);
        if ((!curmod.is_none()) && localdefs.contains_key(k)) {
            xae_raise(concat("Module error: ambiguous import of ", k, " conflicts with local definition in ", curmod))
        } else {
            let prev = unqual.get(k);
            let nq = concat(tname, "/", k);
            if (curmod.is_none() && localdefs.contains_key(k)) {
                if macset.contains_key(k) {
                    xae_raise(concat("Module error: local definition of ", k, " conflicts with imported macro ", nq));
                } else {
                    xae_raise(concat("Module error: top-level definition of ", k, " conflicts with imported ", nq));
                }
            }
            if ((!prev.is_none()) && (!(tail(prev) == nq))) {
                xae_raise(concat("Module error: ambiguous unqualified import of ", k, " from ", head(prev), " and ", tname))
            } else {
                xae_mod_bind_unqual_keys(tail(keys), tname, curmod, localdefs, map_put(unqual, k, cons(tname, nq)), macset)
            }
        }
    }
}

/// Validates an (import ...) declaration against modmap and updates unqualified bindings and alias tables.
pub fn xae_mod_process_import(impform: Val, curmod: Val, localdefs: Val, unqual: Val, aliases: Val, modmap: Val) -> Val {
    if ((xae_proper_list_len_loop(impform, 0) < 0) ||
        (!pairp(tail(impform))) ||
        (!symbolp(head(tail(impform))))) {
        xae_raise("Module error: invalid import declaration")
    } else {
        let tname = string_downcase(head(tail(impform)).to_string());
        if (!al_truthy(&(xae_mod_valid_name_p(tname)))) {
            xae_raise(concat("Module error: invalid module name ", head(tail(impform)).to_string()))
        } else if ((!curmod.is_none()) && (tname == curmod)) {
            xae_raise(concat("Module error: module cannot import itself: ", curmod))
        } else {
            let mrec = modmap.get(tname);
            if mrec.is_none() {
                xae_raise(concat("Module error: unknown module ", tname))
            } else {
                let expmap = al_at(mrec, 0);
                let opts = xae_mod_parse_imp_opts(tail(tail(impform)), tname, expmap, None, HashMap::new(), None);
                let alias = al_at(opts, 0);
                let onlyset = al_at(opts, 1);
                let hasonly = al_at(opts, 2);
                let allowed = (if al_truthy(&(hasonly)) { onlyset } else { expmap });
                let qallowed = (if alias.is_none() { expmap } else { allowed });
                let apfx = (if alias.is_none() { tname } else { alias });
                let aprev = aliases.get(apfx);
                if ((!aprev.is_none()) && (!(al_at(aprev, 0) == tname))) {
                    xae_raise(concat("Module error: duplicate import alias ", apfx))
                } else {
                    let naliases = map_put(aliases, apfx, vec![tname, qallowed, expmap]);
                    if alias.is_none() {
                        let nunqual = xae_mod_bind_unqual_keys(map_keys(allowed), tname, curmod, localdefs, unqual, al_at(mrec, 4));
                        cons(nunqual, naliases)
                    } else {
                        cons(unqual, naliases)
                    }
                }
            }
        }
    }
}

/// Checks whether a symbol is both exported and declared as a struct/data type by a given module.
pub fn xae_mod_is_exported_type_p(tmod: String, nm: String, modmap: HashMap<String, Vec<Val>>) -> bool {
    let mrec = modmap.get(tmod);
    if mrec.is_none() {
        None
    } else {
        ((al_at(mrec, 0)).contains_key(nm) && (al_at(mrec, 2)).contains_key(nm))
    }
}

/// Checks whether an unqualified name resolves to a local or imported nullary ADT variant constructor.
pub fn xae_mod_is_adt_ctor_p(nm: Val, unqual: Val, env: Val) -> Val {
    let curmod = al_at(env, 0);
    let adtset = al_at(env, 3);
    let modmap = al_at(env, 6);
    if ((!curmod.is_none()) && al_eq(adtset.get(nm), sym("nullary"))) {
        true
    } else {
        let uhit = unqual.get(nm);
        if uhit.is_none() {
            None
        } else {
            let mrec = modmap.get(head(uhit));
            if mrec.is_none() {
                None
            } else {
                ((al_at(mrec, 0)).contains_key(nm) && al_eq((al_at(mrec, 3)).get(nm), sym("nullary")))
            }
        }
    }
}

/// Qualifies a free symbol reference using lexical shadowing, alias/module lookup, and export visibility rules.
pub fn xae_mod_rw_sym(s: Val, lex: Val, istype: Val, env: Val) -> Val {
    if (!symbolp(s)) {
        s
    } else {
        let nm = string_downcase(s.to_string());
        if ((nm == "/") || (nm == "fx/") || (nm == "f64/") || lex.contains_key(nm)) {
            s
        } else {
            let curmod = al_at(env, 0);
            let defmap = al_at(env, 1);
            let typmap = al_at(env, 2);
            let unqual = al_at(env, 4);
            let aliases = al_at(env, 5);
            let modmap = al_at(env, 6);
            let sl = xae_mod_last_slash(nm, 0, -1);
            if (sl >= 0) {
                let pfx = (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let mem = (&nm[al_wrap((sl + 1))..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                if ((pfx.len() == 0) || (mem.len() == 0)) {
                    xae_raise(concat("Module error: invalid qualified symbol ", nm))
                } else {
                    let ahit = aliases.get(pfx);
                    if ahit.is_none() {
                        let mrec = modmap.get(pfx);
                        if mrec.is_none() {
                            xae_raise(concat("Module error: undefined alias ", pfx, " in ", nm))
                        } else if (!((al_at(mrec, 0)).contains_key(mem))) {
                            xae_raise(concat("Module error: symbol ", mem, " is not exported by module ", pfx))
                        } else {
                            xae_raise(concat("Module error: module ", pfx, " is not imported for ", nm))
                        }
                    } else {
                        let tm = al_at(ahit, 0);
                        if (!((al_at(ahit, 2)).contains_key(mem))) {
                            xae_raise(concat("Module error: symbol ", mem, " is not exported by module ", tm))
                        } else if (!((al_at(ahit, 1)).contains_key(mem))) {
                            xae_raise(concat("Module error: symbol ", mem, " is not imported from module ", tm))
                        } else {
                            string_to_symbol(concat(tm, "/", mem))
                        }
                    }
                }
            } else if al_truthy(&(istype)) {
                if ((!curmod.is_none()) && typmap.contains_key(nm)) {
                    string_to_symbol(concat(curmod, "/", nm))
                } else {
                    let uhit = unqual.get(nm);
                    if ((!uhit.is_none()) && al_truthy(&(xae_mod_is_exported_type_p(head(uhit), nm, modmap)))) {
                        string_to_symbol(tail(uhit))
                    } else {
                        s
                    }
                }
            } else if ((!curmod.is_none()) && defmap.contains_key(nm)) {
                string_to_symbol(concat(curmod, "/", nm))
            } else {
                let uhit = unqual.get(nm);
                if (!uhit.is_none()) {
                    string_to_symbol(tail(uhit))
                } else {
                    s
                }
            }
        }
    }
}

/// Reads the active function type-parameter set stored on slot 11 of a module rewrite env, or an empty map.
pub fn xae_mod_env_tpset(env: Vec<Val>) -> XaeStrSet {
    al_vec_get_or(env, 11, HashMap::new())
}

/// Returns a copy of a module rewrite env with its active function type-parameter set replaced on slot 11.
pub fn xae_mod_env_with_tpset(env: Vec<Val>, tpset: XaeStrSet) -> Vec<Val> {
    vec![
        al_at(env, 0),
        al_at(env, 1),
        al_at(env, 2),
        al_at(env, 3),
        al_at(env, 4),
        al_at(env, 5),
        al_at(env, 6),
        al_at(env, 7),
        al_at(env, 8),
        al_at(env, 9),
        al_at(env, 10),
        tpset,
        al_vec_get_or(env, 12, HashMap::new())
    ]
}

/// Qualifies user-defined struct/data/alias type names inside a type expression while leaving ! types, effects, and generics intact.
/// A singleton type and a refinement's binder and predicates are not type references, so only a refinement's base is qualified.
pub fn xae_mod_rw_type(texpr: Val, tpset: Val, env: Val) -> Val {
    if texpr.is_none() {
        None
    } else if symbolp(texpr) {
        let s = texpr.to_string();
        if ((s.len() > 0) && ((al_at(s, 0) == 33) || (al_at(s, 0) == 38))) {
            xae_t21a_mod_rw_qual_sym(texpr, tpset, env)
        } else {
            xae_mod_rw_sym(texpr, tpset, true, env)
        }
    } else if al_truthy(&(xae_t21a_ntbase_p(texpr))) {
        vec![xae_t21a_ntbase_tag, xae_mod_rw_type(head(tail(texpr)), tpset, env)]
    } else if al_truthy(&(xae_t12_quote_type_p(texpr))) {
        texpr
    } else if al_truthy(&(xae_t18b_dyn_form_p(texpr))) {
        xae_t18b_mod_rw_dyn_type(texpr, tpset, env)
    } else if al_truthy(&(xae_t15_record_form_p(texpr))) {
        xae_t15_mod_rw_record(texpr, tpset, env, HashMap::new())
    } else if (al_truthy(&(xae_t12_refine_shape_p(texpr))) &&
        al_truthy(&(xae_t12_mod_refine_base_p(head(texpr), tpset, env)))) {
        xae_t12_mod_rw_rtype(texpr, tpset, env, HashMap::new())
    } else if (pairp(texpr) && (xae_proper_list_len_loop(texpr, 0) >= 0)) {
        let hd = head(texpr);
        let args = tail(texpr);
        if (symbolp(hd) &&
            (!hd.is_none()) &&
            al_truthy(&({
                let hs = string_downcase(hd.to_string());
                ((hs == "fn") || (hs == "function"))
            })) &&
            pairp(args) &&
            pairp(tail(args)) &&
            (tail(tail(args)).is_none() || tail(tail(tail(args))).is_none())) {
            let ps = head(args);
            let rps = if (pairp(ps) && (xae_proper_list_len_loop(ps, 0) >= 0)) {
                xae_mod_rw_type_list(ps, tpset, env, None)
            } else {
                xae_mod_rw_type(ps, tpset, env)
            };
            let rret = xae_mod_rw_type(head(tail(args)), tpset, env);
            if tail(tail(args)).is_none() {
                vec![hd, rps, rret]
            } else {
                vec![hd, rps, rret, nth(2, args)]
            }
        } else {
            xae_mod_rw_type_list(texpr, tpset, env, None)
        }
    } else {
        texpr
    }
}

/// Maps xae-mod-rw-type across argument type expressions inside a compound type form.
pub fn xae_mod_rw_type_list(xs: Val, tpset: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xae_mod_rw_type_list(tail(xs), tpset, env, cons(xae_mod_rw_type(head(xs), tpset, env), acc))
    }
}

/// Rewrites pattern constructor heads/nullary ADT variants to qualified names while collecting pattern-bound variables
/// (a bare top-level else clause head binds nothing; an else nested in a pattern is a variable, like the compiler).
pub fn xae_mod_pat_eval(pat: Val, headp: Val, env: Val, pvars: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && (string_downcase(pat.to_string()) == "else")) {
        cons(pat, pvars)
    } else {
        xae_mod_subpat_eval(pat, headp, env, pvars, pvars)
    }
}

/// Rewrites one (sub-)pattern for xae-mod-pat-eval, collecting every bound variable (else included) while keeping enclosing `base-lex` for record defaults.
pub fn xae_mod_subpat_eval(pat: Val, headp: Val, env: Val, pvars: Val, base_lex: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        cons(pat, pvars)
    } else if symbolp(pat) {
        let sn = string_downcase(pat.to_string());
        if ((sn == "_") || (sn == "nil") || (sn == "t")) {
            cons(pat, pvars)
        } else if al_truthy(&(headp)) {
            cons(xae_mod_rw_sym(pat, HashMap::new(), None, env), pvars)
        } else if ((xae_mod_last_slash(sn, 0, -1) >= 0) ||
            al_truthy(&(xae_mod_is_adt_ctor_p(sn, al_at(env, 4), env)))) {
            cons(xae_mod_rw_sym(pat, HashMap::new(), None, env), pvars)
        } else {
            cons(pat, map_put(pvars, sn, true))
        }
    } else if (!pairp(pat)) {
        cons(pat, pvars)
    } else {
        let hd = head(pat);
        if (!symbolp(hd)) {
            cons(pat, pvars)
        } else {
            let hn = string_downcase(hd.to_string());
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                cons(pat, pvars)
            } else if (!al_truthy(&(xae_proper_list_p(tail(pat))))) {
                xae_raise((if (hn == "or") { "match: invalid or pattern" } else { "match: invalid pattern list" }))
            } else if ((hn == ":") && pairp(tail(pat)) && pairp(tail(tail(pat)))) {
                let r1 = xae_mod_subpat_eval(head(tail(pat)), None, env, pvars, base_lex);
                let nt = xae_mod_rw_type(nth(2, pat), xae_mod_env_tpset(env), env);
                cons(cons(hd, cons(head(r1), cons(nt, tail(tail(tail(pat)))))), tail(r1))
            } else if (hn == "record") {
                let res = xae_t18_mod_rw_rec_pat(tail(pat), base_lex, env, pvars, None);
                cons(cons(hd, head(res)), tail(res))
            } else {
                let nhd = if ((hn == "cons") || (hn == "vec") || (hn == "list") || (hn == "or")) {
                    hd
                } else {
                    xae_mod_rw_sym(hd, HashMap::new(), None, env)
                };
                let res = xae_mod_pat_list(tail(pat), env, pvars, base_lex, None);
                cons(cons(nhd, head(res)), tail(res))
            }
        }
    }
}

/// Rewrites a list of sub-patterns left-to-right, threading accumulated pattern variable bindings.
pub fn xae_mod_pat_list(xs: Val, env: Val, pvars: Val, base_lex: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), pvars)
    } else {
        let r1 = xae_mod_subpat_eval(head(xs), None, env, pvars, base_lex);
        xae_mod_pat_list(tail(xs), env, tail(r1), base_lex, cons(head(r1), acc))
    }
}

/// Adds parameter or binding variable names (bare or typed pairs) into a lexical shadowing map.
pub fn xae_mod_add_syms_lex(xs: Vec<Val>, lex: XaeStrSet) -> XaeStrSet {
    if xs.is_none() {
        lex
    } else {
        let x = head(xs);
        let s = (if pairp(x) { head(x) } else { x });
        let nlex = (if symbolp(s) { map_put(lex, string_downcase(s.to_string()), true) } else { lex });
        xae_mod_add_syms_lex(tail(xs), nlex)
    }
}

/// Rewrites the optional type annotation on a let/let* binding LHS without renaming the bound variable; a malformed typed
/// binder (no type, extra elements, or a dotted tail) keeps its shape so the binder validation still rejects it. The
/// binder's own name is in scope for its spec, as in its check (`xae-eval-let-bnds-d`): left out, `(let (((lim (i64 p
/// (= p lim))) x)) ...)` beside a module helper `lim` read the helper `m/lim`. Mirrors the compiler's `xa-mod-rw-bnd-pair`.
pub fn xae_mod_rw_bnd_pair(b: Val, lex: Val, env: Val) -> Val {
    if pairp(b) {
        let lhs = head(b);
        if (pairp(lhs) && pairp(tail(lhs))) {
            let slex = if (symbolp(head(lhs)) && (!head(lhs).is_none())) {
                map_put(lex, string_downcase(head(lhs).to_string()), true)
            } else {
                lex
            };
            cons(
                head(lhs),
                cons(xae_mod_rw_type_lex(head(tail(lhs)), xae_mod_env_tpset(env), env, slex), tail(tail(lhs)))
            )
        } else {
            lhs
        }
    } else {
        b
    }
}

/// Extracts the variable symbols from a reversed list of rewritten let binding pairs.
pub fn xae_mod_rw_bnd_names(rbnds: Val, acc: Val) -> Val {
    if rbnds.is_none() {
        reverse(acc)
    } else {
        let lhs = head(head(rbnds));
        let s = (if pairp(lhs) { head(lhs) } else { lhs });
        xae_mod_rw_bnd_names(tail(rbnds), cons(s, acc))
    }
}

/// Rewrites let/par-let/let* binding initializers and returns rewritten bindings plus the extended lexical map.
pub fn xae_mod_rw_let_bnds(bnds: Val, lex: Val, baselex: Val, isstar: Val, env: Val, acc: Val) -> Val {
    if bnds.is_none() {
        let rbnds = reverse(acc);
        cons(
            rbnds,
            if al_truthy(&(isstar)) {
                lex
            } else {
                xae_mod_add_syms_lex(xae_mod_rw_bnd_names(rbnds, None), baselex)
            }
        )
    } else {
        let b = head(bnds);
        let nlhs = xae_mod_rw_bnd_pair(b, lex, env);
        let nrhs = xae_mod_rw_expr(head(tail(b)), lex, env);
        let vname = string_downcase((if pairp(nlhs) { head(nlhs) } else { nlhs }).to_string());
        let nlex = (if al_truthy(&(isstar)) { map_put(lex, vname, true) } else { lex });
        xae_mod_rw_let_bnds(tail(bnds), nlex, baselex, isstar, env, cons(vec![nlhs, nrhs], acc))
    }
}

/// Rewrites test and body expressions across every clause of a cond form.
pub fn xae_mod_rw_cond_cls(cls: Val, lex: Val, env: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else {
        xae_mod_rw_cond_cls(tail(cls), lex, env, cons(xae_mod_rw_exprs(head(cls), lex, env), acc))
    }
}

/// Rewrites case clause bodies while leaving literal datum keys untouched.
pub fn xae_mod_rw_case_cls(cls: Val, lex: Val, env: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else {
        let cl = head(cls);
        xae_mod_rw_case_cls(tail(cls), lex, env, cons(cons(head(cl), xae_mod_rw_exprs(tail(cl), lex, env)), acc))
    }
}

/// Rewrites match and recv-match clauses (including :after timeouts) with per-arm pattern-bound lexical scopes.
pub fn xae_mod_rw_match_cls(cls: Val, isrecv: Val, lex: Val, env: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else {
        let cl = head(cls);
        if (al_truthy(&(isrecv)) &&
            pairp(head(cl)) &&
            symbolp(head(head(cl))) &&
            (string_downcase(head(head(cl)).to_string()) == ":after")) {
            let a0 = head(cl);
            let nt = xae_mod_rw_expr(head(tail(a0)), lex, env);
            let nb = xae_mod_rw_exprs(tail(cl), lex, env);
            xae_mod_rw_match_cls(tail(cls), isrecv, lex, env, cons(cons(vec![sym(":after"), nt], nb), acc))
        } else {
            let pr = xae_mod_pat_eval(head(cl), None, env, lex);
            let npat = head(pr);
            let clex = tail(pr);
            let nb = xae_mod_rw_exprs(tail(cl), clex, env);
            xae_mod_rw_match_cls(tail(cls), isrecv, lex, env, cons(cons(npat, nb), acc))
        }
    }
}

/// Extends lexical scope with function parameter names and rewrites parameter type/refinement expressions (a bare-symbol
/// or dotted parameter list adds no names and keeps its tail, so the post-expansion validation rejects it like the compiler).
pub fn xae_mod_rw_params(ps: Val, lex: Val, env: Val) -> Val {
    let nlex = if al_truthy(&(xae_proper_list_p(ps))) {
        xae_mod_add_syms_lex(xae_mod_params_binders(ps, None), lex)
    } else {
        lex
    };
    cons(xae_mod_rw_params_loop(ps, nlex, env, None), nlex)
}

/// Drops the &rest marker from a parameter list so only real binders (the typed rest binder included) shadow module names.
pub fn xae_mod_params_binders(ps: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(ps)) {
        reverse(acc)
    } else if al_truthy(&(xae_rest_marker_p(head(ps)))) {
        xae_mod_params_binders(tail(ps), acc)
    } else {
        xae_mod_params_binders(tail(ps), cons(head(ps), acc))
    }
}

/// Rewrites parameter type annotations and optional refinement predicates for each parameter entry, keeping a
/// bare-symbol or dotted tail verbatim.
pub fn xae_mod_rw_params_loop(ps: Val, lex: Val, env: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if (!pairp(ps)) {
        xae_rev_onto(acc, ps)
    } else {
        xae_mod_rw_params_loop(tail(ps), lex, env, cons(xae_mod_rw_param_spec(head(ps), lex, env), acc))
    }
}

/// Rewrites one `(x T [pred])` parameter's type and refinement predicate, keeping any other shape verbatim (`(x)`,
/// `(x . T)`, extra elements, a dotted tail), like the compiler's xa-mod-rw-param-spec, so validation still rejects it.
pub fn xae_mod_rw_param_spec(p: Val, lex: Val, env: Val) -> Val {
    if (pairp(p) && pairp(tail(p))) {
        let nt = xae_mod_rw_type_lex(head(tail(p)), xae_mod_env_tpset(env), env, lex);
        let tl = tail(tail(p));
        if pairp(tl) {
            cons(head(p), cons(nt, cons(xae_mod_rw_expr(head(tl), lex, env), tail(tl))))
        } else {
            cons(head(p), cons(nt, tl))
        }
    } else {
        p
    }
}

pub fn al_toplevel() {
    xae_def_b(xae_b_f64_fma, "f64-fma", xae_fma64, f64num_f64, f64num_f64, f64num_f64);
    xae_def_b(xae_b_f32_fma, "f32-fma", xae_fma32, f64num_f64, f64num_f64, f64num_f64);
    xae_def_b(xae_b_f64_floor, "f64-floor", f64_floor, f64num);
    xae_def_b(xae_b_f64_ceil, "f64-ceil", f64_ceil, f64num);
    xae_def_b(xae_b_f64_trunc, "f64-trunc", f64_trunc, f64num);
    xae_def_b(xae_b_f16_widen, "f16-bits->f32", f16_bits_to_f32, int);
    xae_def_b(xae_b_f16_narrow, "f32->f16-bits", f32_to_f16_bits, f64num_f64);
    xae_def_b(xae_b_cons, "cons", cons, any, any);
    xae_def_b(xae_b_null, "null", null, any);
    xae_def_b(xae_b_not, "not", not, any);
    xae_def_b(xae_b_pairp, "pairp", pairp, any);
    xae_def_b(xae_b_symbolp, "symbolp", symbolp, any);
    xae_def_b(xae_b_stringp, "stringp", stringp, any);
    xae_def_b(xae_b_numberp, "numberp", numberp, any);
    xae_def_b(xae_b_eq, "eq", eq, any, any);
    xae_def_b(xae_b_reverse, "reverse", reverse, any);
    xae_def_b(xae_b_length, "length", xae_length_val, any);
    xae_def_b(xae_b_assoc, "assoc", xae_assoc_loop, any, any);
    xae_def_b(xae_b_member, "member", xae_member_loop, any, any);
    xae_def_b_num_cmp(xae_b_lt, "<", _lt_, f64_lt_);
    xae_def_b_num_cmp(xae_b_gt, ">", _gt_, f64_gt_);
    xae_def_b(xae_b_le, "<=", _lt__eq_, int, int);
    xae_def_b(xae_b_ge, ">=", _gt__eq_, int, int);
    xae_def_b_num_cmp(xae_b_num_eq, "=", _eq_, f64_eq_);
    xae_def_b(xae_b_string_length, "string-length", len, str);
    xae_def_b_ref(xae_b_string_ref, "string-ref", str, idx, len, string_ref);
    xae_def_b(xae_b_substring, "substring", sub, str, idx, idx);
    xae_def_b(xae_b_sha256, "sha256", sha256, str);
    xae_def_b(xae_b_hmac_sha256, "hmac-sha256", hmac_sha256, str, str);
    xae_def_b(xae_b_string_downcase, "string-downcase", string_downcase, str);
    xae_def_b(xae_b_char_code, "char-code", char_code, str);
    xae_def_b(xae_b_string_to_symbol, "string-to-symbol", sym, str);
    xae_def_b(xae_b_string_to_number, "string-to-number", int, str);
    xae_def_b(xae_b_number_to_string, "number-to-string", str, int);
    xae_def_b_ref(xae_b_char_code_at, "char-code-at", str, idx, len, at);
    xae_def_b(xae_b_strbuf_new, "strbuf-new", strbuf_new, any);
    xae_def_b(xae_b_strbufp, "strbufp", strbufp, any);
    xae_def_b(xae_b_strbuf_len, "strbuf-len", strbuf_len, any);
    xae_def_b(xae_b_strbuf_push_byte, "strbuf-push-byte!", strbuf_push_byte_bang, any, any);
    xae_def_b(xae_b_strbuf_push_str, "strbuf-push-str!", strbuf_push_str_bang, any, any);
    xae_def_b(xae_b_strbuf_push_i64, "strbuf-push-i64!", strbuf_push_i64_bang, any, any);
    xae_def_b(xae_b_strbuf_to_str, "strbuf-to-str", strbuf_to_str, any);
    xae_def_b(xae_b_strbuf_clear, "strbuf-clear!", strbuf_clear_bang, any);
    xae_def_b(xae_b_strbuf_push_backref, "strbuf-push-backref!", strbuf_push_backref_bang, any, any, any);
    xae_def_b_cap(xae_b_write_file, "write-file", _bangfs, write_file, str, str);
    xae_def_b_cap(xae_b_write_stdout, "write-stdout", _bangio, write_stdout, str);
    xae_def_b_cap(xae_b_append_file, "append-file", _bangfs, append_file, str, str);
    xae_def_b_cap(xae_b_read_line, "read-line", _bangio, read_line);
    xae_def_b_cap(xae_b_cli_args, "cli-args", _bangio, cli_args);
    xae_def_b(xae_b_format_sexp, "format-sexp", xae_format_sexp, any);
    xae_def_b(xae_b_format_program, "format-program", xae_format_program, any);
    xae_def_b_ref(xae_b_vec_ref, "vec-ref", vec, cidx, xae_vec_len_val, xae_vec_ref_val);
    xae_def_b(xae_b_vec_len, "vec-len", xae_vec_len_val, vec);
    xae_def_b(xae_b_vecp, "vecp", xae_vecp, any);
    xae_def_b(xae_b_make_map, "make-map", map);
    xae_def_b(xae_b_map_len, "map-len", xae_map_len_val, map);
    xae_def_b(xae_b_mapp, "mapp", xae_mapp, any);
    xae_def_b(xae_b_bytes_byte, "bytes-byte", bytes_byte, int);
    xae_def_b(xae_b_bytes_u32, "bytes-u32", bytes_u32, int);
    xae_def_b(xae_b_bytes_u64, "bytes-u64", bytes_u64, int);
    xae_def_b_cap(xae_b_bytes_write_file, "bytes-write-file", _bangfs, bytes_write_file, str, str, idx);
    xae_def_b_bytes_at(xae_b_bytes_u32_at, "bytes-u32-at", 4, bytes_u32_at);
    xae_def_b_bytes_at(xae_b_bytes_u64_at, "bytes-u64-at", 8, bytes_u64_at);
    xae_def_b(xae_b_fx_add, "fx+", fx_plus_, idx, idx);
    xae_def_b(xae_b_fx_mul, "fx*", fx_star_, idx, idx);
    xae_def_b_fx_divisor(xae_b_fx_div, "fx/", fx_div_);
    xae_def_b_fx_divisor(xae_b_fx_mod, "fxmod", fxmod);
    xae_def_b(xae_b_fx_lt, "fx<", fx_lt_, idx, idx);
    xae_def_b(xae_b_fx_gt, "fx>", fx_gt_, idx, idx);
    xae_def_b(xae_b_fx_le, "fx<=", fx_lt__eq_, idx, idx);
    xae_def_b(xae_b_fx_ge, "fx>=", fx_gt__eq_, idx, idx);
    xae_def_b(xae_b_fx_eq, "fx=", fx_eq_, idx, idx);
    xae_def_b(xae_b_fxand, "fxand", fxand, idx, idx);
    xae_def_b(xae_b_fxor, "fxor", fxor, idx, idx);
    xae_def_b(xae_b_fxxor, "fxxor", fxxor, idx, idx);
    xae_def_b(xae_b_fxshl, "fxshl", fxshl, idx, idx);
    xae_def_b(xae_b_fxshr, "fxshr", fxshr, idx, idx);
    xae_def_b_cap(xae_b_self, "self", _bangactors, self_);
    xae_def_b(xae_b_pidp, "pidp", pidp, any);
    xae_def_b_cap(xae_b_monitor, "monitor", _bangactors, monitor, pid);
}

