// [Alien pure view (rust) | 162 fns, 0 structs | 46 effectful]
// effects: sys-exec=13, spawn=1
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

/// List of string tokens (argument vectors, generator pools, variable names, lines).
pub type XafzStrList = Vec<String>;

/// In-scope generated variable binding paired with its fix61-safety flag.
pub type XafzVarEntry = (String, bool);

/// Lexical environment of generated integer variables.
pub type XafzVarList = Vec<XafzVarEntry>;

/// Map from string case ID to formatted JIT output string.
pub type XafzStrMap = HashMap<String, String>;

/// Heterogeneous runtime configuration map for fuzz flags and helper binary paths.
pub type XafzCfg = HashMap<String, Val>;

/// Sampled JIT-batch case pairing case index with Alien source text.
pub type XafzEvalCase = (i64, String);

/// List of sampled JIT-batch cases to cross-check against alien-eval.
pub type XafzEvalCaseList = Vec<XafzEvalCase>;

/// Success/failure status paired with a string payload (path or diagnostic message).
pub type XafzOkStr = (bool, String);

/// Success/failure status paired with an optional payload or diagnostic value.
pub type XafzOkAny = (bool, Val);

/// List of actor pool job descriptors.
pub type XafzJobList = Vec<Vec<Val>>;

/// Curated self-test case descriptor #(mode name src).
pub type XafzCuratedCase = (i64, String, String);

/// List of curated self-test case descriptors.
pub type XafzCuratedList = Vec<XafzCuratedCase>;

/// Active-worker job metadata #(idx case-id).
pub type XafzJobMetaT = (i64, String);

/// Settled worker result #(idx case-id err-or-nil tier2-cnt jit-eval-cnt lean-out).
pub type XafzWorkerRes = (i64, String, Option<String>, i64, i64, String);

/// Stored pool result #(case-id err-or-nil tier2-cnt jit-eval-cnt lean-out).
pub type XafzPoolRes = (String, Option<String>, i64, i64, String);

/// List of worker actor process IDs in the bounded parallel pool.
pub type XafzPidList = Vec<Pid>;

/// Map from worker actor PID to active job metadata.
pub type XafzActiveMap = HashMap<Pid, XafzJobMetaT>;

/// Map from deterministic job index to settled worker result tuple.
pub type XafzPoolResMap = HashMap<i64, XafzPoolRes>;

/// Pure predicate over an ASCII byte code for string scanning helpers.
pub type XafzBytePred = Box<dyn Fn(i64) -> bool>;

/// Thread the (seed vid) pair SV through one `xaf-gen-int-expr` call per name in NAMES (each at DEPTH over
/// VARS with FIX), binding every generated subexpression in order, then bind OUT to the final pair for BODY.
// macro
pub fn xafz_m_gen_chain(sv: Val, depth: Val, vars: Val, fix: Val, names: Val, out: Val, body: Val) -> Val {
    if names.is_none() {
        vec![sym("let"), vec![vec![head(out), head(sv)], vec![head(tail(out)), head(tail(sv))]], unquote_splicing(body)]
    } else {
        vec![sym("bind"), vec![sym("s#"), sym("v#"), head(names)], vec![sym("xaf-gen-int-expr"), head(sv), depth, vars, head(tail(sv)), fix], vec![sym("xafz-m-gen-chain"), vec![sym("s#"), sym("v#")], depth, vars, fix, tail(names), out, unquote_splicing(body)]]
    }
}

/// Check whether a byte code is ASCII whitespace (space, tab, LF, CR).
pub fn xaf_is_ws(cc: i64) -> bool {
    ((cc == 32) || ((cc == 9) || ((cc == 10) || (cc == 13))))
}

/// Check whether a byte code is an ASCII newline byte (LF or CR).
pub fn xaf_is_nl(cc: i64) -> bool {
    ((cc == 10) || (cc == 13))
}

/// Advance from idx up to n while ASCII bytes satisfy the given effect-polymorphic byte predicate.
// !caps: !e
pub fn xaf_scan_left_while(s: String, idx: i64, n: i64, pred: impl Fn(i64) -> bool) -> i64 {
    if (idx >= n) {
        n
    } else if al_truthy(&(pred(al_at(s, idx)))) {
        xaf_scan_left_while(s, al_wrap((idx + 1)), n, pred)
    } else {
        idx
    }
}

/// Retreat from end down to lo while preceding ASCII bytes satisfy the given effect-polymorphic byte predicate.
// !caps: !e
pub fn xaf_scan_right_while(s: String, end: i64, lo: i64, pred: impl Fn(i64) -> bool) -> i64 {
    if (end <= lo) {
        lo
    } else if al_truthy(&(pred(al_at(s, al_wrap((end - 1)))))) {
        xaf_scan_right_while(s, al_wrap((end - 1)), lo, pred)
    } else {
        end
    }
}

/// Advance past leading ASCII whitespace to find the first non-blank index.
pub fn xaf_trim_left(s: String, idx: i64, n: i64) -> i64 {
    xaf_scan_left_while(s, idx, n, xaf_is_ws)
}

/// Retreat past trailing ASCII whitespace to find the trimmed exclusive end index.
pub fn xaf_trim_right(s: String, end: i64, lo: i64) -> i64 {
    xaf_scan_right_while(s, end, lo, xaf_is_ws)
}

/// Strip leading and trailing ASCII whitespace from captured tool output.
pub fn xaf_trim(s: String) -> String {
    let n = s.len();
    let lo = xaf_trim_left(s, 0, n);
    let hi = xaf_trim_right(s, n, lo);
    if (lo >= hi) {
        ""
    } else {
        (&s[lo..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Test whether a substring appears anywhere in a string (used for output/axiom checks).
pub fn xaf_contains(hay: String, needle: String) -> bool {
    (string_find(hay, needle, 0) >= 0)
}

/// Truncate diagnostic output to a bounded prefix for compact failure reports.
pub fn xaf_trunc(s: String, maxn: i64) -> String {
    if (s.len() <= maxn) {
        s
    } else {
        (&s[0..maxn] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Join a directory and relative filename with a single slash separator.
pub fn xaf_path_join(dir: String, name: String) -> String {
    let n = dir.len();
    if (n == 0) {
        name
    } else if (al_at(dir, al_wrap((n - 1))) == 47) {
        concat(dir, name)
    } else {
        concat(dir, "/", name)
    }
}

/// Check that a path is a regular file (S_IFREG) with at least one execute mode bit set, failing closed on stat errors.
// !caps: (!fs-ro !try)
pub fn xaf_executable_p(path: String) -> bool {
    let sr = xa_try(
        (|| {
            sys_stat(path)
        })
    );
    let st = (if (vecp(sr) && al_eq(al_at(sr, 0), sym("ok"))) { al_at(sr, 1) } else { None });
    ((!st.is_none()) && (((nth(2, st) & 61440) == 32768) && (!((nth(2, st) & 73) == 0))))
}

/// Compute non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
// !caps: !io
pub fn xaf_ms_since(t0: Val) -> Val {
    let dt = (sys_time_ns() - t0);
    if (dt < 0) {
        0
    } else {
        al_div(dt, 1000000)
    }
}

/// Tail-recursively parse unsigned base-10 ASCII digits in 61-bit fixnum range, returning nil on non-digits or overflow.
pub fn xaf_parse_uint_loop(s: String, i: i64, n: i64, acc: i64) -> Option<i64> {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            let d = al_wrap((c - 48));
            if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
                None
            } else {
                xaf_parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
            }
        } else {
            None
        }
    }
}

/// Parse a non-empty unsigned 61-bit decimal integer string for CLI flags and batch counts.
pub fn xaf_parse_uint(s: String) -> Option<i64> {
    let n = s.len();
    if (n == 0) {
        None
    } else {
        xaf_parse_uint_loop(s, 0, n, 0)
    }
}

/// Return the element at a zero-based index in a list, or default if out of range.
pub fn xaf_nth_list_or<A>(xs: Vec<A>, idx: i64, default: A) -> A {
    if (idx <= 0) {
        al_list_head_or(xs, default)
    } else if xs.is_none() {
        default
    } else {
        xaf_nth_list_or(tail(xs), al_wrap((idx - 1)), default)
    }
}

/// Return the element at a zero-based index in a list, or nil if out of range.
pub fn xaf_nth_list<A>(xs: Vec<A>, idx: i64) -> Option<A> {
    if xs.is_none() {
        None
    } else if (idx <= 0) {
        head(xs)
    } else {
        xaf_nth_list(tail(xs), al_wrap((idx - 1)))
    }
}

/// Tail-recursive accumulator helper counting elements in a list.
pub fn xaf_list_len_loop<A>(xs: Vec<A>, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else {
        xaf_list_len_loop(tail(xs), al_wrap((acc + 1)))
    }
}

/// Compute the length of a list without deep call-stack growth.
pub fn xaf_list_len<A>(xs: Vec<A>) -> i64 {
    xaf_list_len_loop(xs, 0)
}

/// Deduplicate shadowed variables and retain only fix61-safe bindings for Lean-compatible generation.
pub fn xaf_filter_fix_vars(vars: XafzVarList, seen: XafzStrList, acc: XafzVarList) -> XafzVarList {
    if vars.is_none() {
        reverse(acc)
    } else {
        let ent = head(vars);
        let nm = head(ent);
        if al_truthy(&(member(nm, seen))) {
            xaf_filter_fix_vars(tail(vars), seen, acc)
        } else {
            xaf_filter_fix_vars(tail(vars), cons(nm, seen), (if al_truthy(&(tail(ent))) { cons(ent, acc) } else { acc }))
        }
    }
}

/// Step the deterministic 32-bit Xorshift PRNG (seeding 0 to a nonzero default) and return state + 31-bit value.
pub fn xaf_rng_next(seed: i64) -> (i64, i64) {
    let s0 = (seed & 4294967295);
    let s1 = (if (s0 == 0) { 2463534242 } else { s0 });
    let x1 = ((s1 ^ al_wrap((s1 << 13))) & 4294967295);
    let x2 = (x1 ^ (x1 >> 17));
    let x3 = ((x2 ^ al_wrap((x2 << 5))) & 4294967295);
    (x3, (x3 & 2147483647))
}

/// Sample a uniform integer in [0, n) from the pure Xorshift32 PRNG stream.
pub fn xaf_rng_range(seed: i64, n: i64) -> (i64, i64) {
    let (s2, r): (i64, i64) = xaf_rng_next(seed);
    (s2, (if (n <= 0) { 0 } else { al_mod(r, n) }))
}

/// Select a random element from a list using the pure PRNG stream, returning default if empty.
pub fn xaf_rng_pick_or<A>(seed: i64, xs: Vec<A>, default: A) -> (i64, A) {
    let n = xaf_list_len(xs);
    let (s2, idx): (i64, i64) = xaf_rng_range(seed, n);
    (s2, xaf_nth_list_or(xs, idx, default))
}

/// Select a random element from a list using the pure PRNG stream.
pub fn xaf_rng_pick<A>(seed: i64, xs: Vec<A>) -> (i64, Option<A>) {
    let n = xaf_list_len(xs);
    let (s2, idx): (i64, i64) = xaf_rng_range(seed, n);
    (s2, xaf_nth_list(xs, idx))
}

/// Pool of integer literals emphasizing zero, small values, and signed 61-bit fixnum extremes.
pub fn xaf_int_boundary_pool() -> XafzStrList {
    vec!["0", "1", "-1", "2", "-3", "7", "42", "1000", "1152921504606846975", "-1152921504606846976"]
}

/// Pool of small integer constants used for ADT leaves, struct fields, and stress parameters.
pub fn xaf_small_int_pool() -> XafzStrList {
    vec!["0", "1", "-1", "2", "3", "5", "7", "11", "42", "100"]
}

/// Map an index to a generic arbitrary-precision integer comparison operator.
pub fn xaf_int_cmp_op(idx: i64) -> String {
    xaf_nth_list_or(vec!["<", "<=", ">", ">=", "="], idx, "<")
}

/// Map an index to a fixnum-specialized comparison operator.
pub fn xaf_fx_cmp_op(idx: i64) -> String {
    xaf_nth_list_or(vec!["fx<", "fx<=", "fx>", "fx>=", "fx="], idx, "fx<")
}

/// Map an index to a generic arbitrary-precision integer binary arithmetic operator.
pub fn xaf_int_bin_op(idx: i64) -> String {
    xaf_nth_list_or(vec!["+", "-", "*"], idx, "+")
}

/// Map an index to a fixnum-specialized binary arithmetic operator.
pub fn xaf_fx_bin_op(idx: i64) -> String {
    xaf_nth_list_or(vec!["fx+", "fx-", "fx*"], idx, "fx+")
}

/// Map an index to a fixnum-specialized bitwise operator.
pub fn xaf_fx_bit_op(idx: i64) -> String {
    xaf_nth_list_or(vec!["fxand", "fxor", "fxxor"], idx, "fxand")
}

/// Pool of valid shift counts within [0, 63] for fixnum left/right shift testing.
pub fn xaf_shift_amt_pool() -> XafzStrList {
    vec!["0", "1", "2", "3", "5", "7", "13", "31", "59"]
}

/// Generate an integer expression leaf, picking an in-scope variable 50% of the time or a boundary constant.
pub fn xaf_gen_int_leaf(seed: i64, vars: XafzVarList, fix_only: bool) -> (i64, String) {
    let pool = (if al_truthy(&(fix_only)) { xaf_filter_fix_vars(vars, None, None) } else { vars });
    let (s2, k): (i64, i64) = xaf_rng_range(seed, 4);
    if ((!pool.is_none()) && (k < 2)) {
        let (s3, ent): (i64, Option<XafzVarEntry>) = xaf_rng_pick(s2, pool);
        (s3, (if (!ent.is_none()) { head(ent) } else { "0" }))
    } else {
        xaf_rng_pick_or(s2, xaf_int_boundary_pool(), "0")
    }
}

/// Emit a binary `(op e1 e2)` node whose two operands are generated in order at depth-1, threading the PRNG
/// seed and fresh-variable counter exactly like a hand-written pair of `xaf-gen-int-expr` binds.
// local
fn xaf_m_gen_bin_node(seed: i64, depth: i64, vars: XafzVarList, vid: i64, fix: bool, op: String) -> (i64, i64, String) {
    let (s1, v1, e1) = xaf_gen_int_expr(seed, al_wrap((depth - 1)), vars, vid, fix);
    let (s2, v2, e2) = xaf_gen_int_expr(s1, al_wrap((depth - 1)), vars, v1, fix);
    (s2, v2, concat("(", op, " ", e1, " ", e2, ")"))
}

/// Note: xa_lean.aln xal-fix61-expr-p accepts constants, fix-marked vars,
/// fx* binary/unary ops, and (if ...) of fix61 exprs (never let/let*/cond/case inside fx args).
/// Recursively synthesize a random integer/fixnum S-expression with arithmetic, div/mod, bitwise, shifts, unary -, cond, case, let, and shadowing let*.
pub fn xaf_gen_int_expr(seed: i64, depth: i64, vars: XafzVarList, vid: i64, fix_only: bool) -> (i64, i64, String) {
    if (depth <= 0) {
        let (s2, leaf) = xaf_gen_int_leaf(seed, vars, fix_only);
        (s2, vid, leaf)
    } else {
        let (s2, mode) = xaf_rng_range(seed, (if al_truthy(&(fix_only)) { 9 } else { 13 }));
        if (mode == 0) {
            let (s3, leaf) = xaf_gen_int_leaf(s2, vars, fix_only);
            (s3, vid, leaf)
        } else if ((mode == 1) || (mode == 2)) {
            let (s3, op_idx) = xaf_rng_range(s2, 3);
            xaf_m_gen_bin_node(s3, depth, vars, vid, fix_only, (if al_truthy(&(fix_only)) { xaf_fx_bin_op(op_idx) } else { xaf_int_bin_op(op_idx) }))
        } else if (mode == 3) {
            let (s3, op_idx) = xaf_rng_range(s2, 5);
            let cop = (if al_truthy(&(fix_only)) { xaf_fx_cmp_op(op_idx) } else { xaf_int_cmp_op(op_idx) });
            xafz_m_gen_chain(s3(vid), al_wrap((depth - 1)), vars, fix_only, c1(c2, t1, t2), s7(v5), (s7, v5, concat("(if (", cop, " ", c1, " ", c2, ") ", t1, " ", t2, ")")))
        } else if (mode == 4) {
            let (s3, op_idx) = xaf_rng_range(s2, 3);
            xaf_m_gen_bin_node(s3, depth, vars, vid, true, xaf_fx_bin_op(op_idx))
        } else if (mode == 5) {
            let (s3, op_idx) = xaf_rng_range(s2, 3);
            xaf_m_gen_bin_node(s3, depth, vars, vid, true, xaf_fx_bit_op(op_idx))
        } else if (mode == 6) {
            let (s3, sh_dir) = xaf_rng_range(s2, 2);
            let (s4, dyn_r) = xaf_rng_range(s3, 2);
            let op = (if (sh_dir == 0) { "fxshl" } else { "fxshr" });
            let (s5, v2, e1) = xaf_gen_int_expr(s4, al_wrap((depth - 1)), vars, vid, true);
            if (dyn_r == 0) {
                let (s6, amt) = xaf_rng_pick_or(s5, xaf_shift_amt_pool(), "0");
                (s6, v2, concat("(", op, " ", e1, " ", amt, ")"))
            } else {
                let (s6, leaf) = xaf_gen_int_leaf(s5, vars, true);
                (s6, v2, concat("(", op, " ", e1, " (fxand ", leaf, " 63))"))
            }
        } else if (mode == 7) {
            let (s3, dm_r) = xaf_rng_range(s2, 2);
            let op = (if (dm_r == 0) { "fx/" } else { "fxmod" });
            let (s4, v2, e1) = xaf_gen_int_expr(s3, al_wrap((depth - 1)), vars, vid, true);
            let (s5, dleaf) = xaf_gen_int_leaf(s4, vars, true);
            (s5, v2, concat("(", op, " ", e1, " (if (fx= ", dleaf, " 0) 1 ", dleaf, "))"))
        } else if (mode == 8) {
            let op = (if al_truthy(&(fix_only)) { "fx-" } else { "-" });
            let (s3, v2, e1) = xaf_gen_int_expr(s2, al_wrap((depth - 1)), vars, vid, fix_only);
            (s3, v2, concat("(", op, " ", e1, ")"))
        } else if (mode == 9) {
            let dn = concat("v", vid.to_string());
            let vid1 = al_wrap((vid + 1));
            let (s3, dm_r) = xaf_rng_range(s2, 2);
            let op = (if (dm_r == 0) { "/" } else { "mod" });
            let (s4, v2, e1) = xaf_gen_int_expr(s3, al_wrap((depth - 1)), vars, vid1, None);
            let (s5, v3, d1) = xaf_gen_int_expr(s4, al_wrap((depth - 1)), vars, v2, None);
            (s5, v3, concat("(let ((", dn, " ", d1, ")) (if (= ", dn, " 0) ", e1, " (", op, " ", e1, " ", dn, ")))"))
        } else if (mode == 10) {
            let cd = (if (depth > 1) { al_wrap((depth - 2)) } else { 0 });
            let (s3, op1) = xaf_rng_range(s2, 5);
            let (s4, op2) = xaf_rng_range(s3, 5);
            xafz_m_gen_chain(s4(vid), cd, vars, None, c1(c2, t1, c3, c4, t2, t3), s11(v8), (s11, v8, concat("(cond ((", xaf_int_cmp_op(op1), " ", c1, " ", c2, ") ", t1, ") ", "((", xaf_int_cmp_op(op2), " ", c3, " ", c4, ") ", t2, ") ", "(t ", t3, "))")))
        } else if (mode == 11) {
            let cd = (if (depth > 1) { al_wrap((depth - 2)) } else { 0 });
            let (s3, v2, sc) = xaf_gen_int_expr(s2, cd, vars, vid, true);
            xafz_m_gen_chain(s3(v2), cd, vars, None, b0(b1, b2, b3), s7(v6), (s7, v6, concat("(case (fxand ", sc, " 3) (0 ", b0, ") (1 ", b1, ") (2 ", b2, ") (else ", b3, "))")))
        } else {
            let (s3, kind) = xaf_rng_range(s2, 2);
            if (kind == 0) {
                let n1 = concat("v", vid.to_string());
                let n2 = concat("v", (al_wrap((vid + 1))).to_string());
                let vid2 = al_wrap((vid + 2));
                let (s4, f1r) = xaf_rng_range(s3, 2);
                let (s5, f2r) = xaf_rng_range(s4, 2);
                let f1 = (f1r == 0);
                let f2 = (f2r == 0);
                let (s6, v3, e1) = xaf_gen_int_expr(s5, al_wrap((depth - 1)), vars, vid2, f1);
                let (s7, v4, e2) = xaf_gen_int_expr(s6, al_wrap((depth - 1)), vars, v3, f2);
                let vars2 = cons(cons(n1, f1), cons(cons(n2, f2), vars));
                let (s8, v5, bd) = xaf_gen_int_expr(s7, al_wrap((depth - 1)), vars2, v4, None);
                (s8, v5, concat("(let ((", n1, " ", e1, ") (", n2, " ", e2, ")) ", bd, ")"))
            } else {
                let n1 = concat("v", vid.to_string());
                let vid1 = al_wrap((vid + 1));
                let (s4, sh_r) = xaf_rng_range(s3, 3);
                let (s5, f1r) = xaf_rng_range(s4, 2);
                let (s6, f2r) = xaf_rng_range(s5, 2);
                let f1 = (f1r == 0);
                let f2 = (f2r == 0);
                let shad = ((sh_r == 0) && (!vars.is_none()));
                let n2 = (if al_truthy(&(shad)) { head(head(vars)) } else { concat("v", vid1.to_string()) });
                let vid2 = (if al_truthy(&(shad)) { vid1 } else { al_wrap((vid1 + 1)) });
                let (s7, v3, e1) = xaf_gen_int_expr(s6, al_wrap((depth - 1)), vars, vid2, f1);
                let vars1 = cons(cons(n1, f1), vars);
                let (s8, v4, e2) = xaf_gen_int_expr(s7, al_wrap((depth - 1)), vars1, v3, f2);
                let vars2 = cons(cons(n2, f2), vars1);
                let (s9, v5, bd) = xaf_gen_int_expr(s8, al_wrap((depth - 1)), vars2, v4, None);
                (s9, v5, concat("(let* ((", n1, " ", e1, ") (", n2, " ", e2, ")) ", bd, ")"))
            }
        }
    }
}

/// Synthesize a full typed integer/fixnum fuzz program (f-rec + f-help + fuzz-main) compatible with Lean 4 and AIR-eval oracles.
pub fn xaf_gen_int_prog(seed: i64) -> (i64, String) {
    let hvars = vec![cons("a", true), cons("b", true)];
    let (s1, rk) = xaf_rng_pick_or(seed, vec!["1", "2", "3", "5", "7"], "1");
    let (s2, rn_raw) = xaf_rng_range(s1, 8);
    let (s3, rinit_raw) = xaf_rng_range(s2, 11);
    let (s4, v1, hbody) = xaf_gen_int_expr(s3, 2, hvars, 0, None);
    let (s5, v2, arg1) = xaf_gen_int_expr(s4, 2, None, v1, true);
    let (s6, v3, arg2) = xaf_gen_int_expr(s5, 2, None, v2, true);
    let (s7, v4, mbody) = xaf_gen_int_expr(s6, 3, None, v3, None);
    let rn = al_wrap((rn_raw + 1));
    let src = string_join(
        vec![
            "(def f-rec ((n i64) (acc i64)) -> i64",
            concat("  (if (fx<= n 0) acc (f-rec (fx- n 1) (fx+ acc (fx* n ", rk, ")))))"),
            concat("(def f-help ((a i64) (b i64)) ", hbody, ")"),
            concat("(def fuzz-main () (+ (f-help ", arg1, " ", arg2, ") (+ (f-rec ", rn.to_string(), " ", rinit_raw.to_string(), ") ", mbody, ")))")
        ],
        "\n"
    );
    (s7, src)
}

/// Recursively synthesize a random FTree ADT literal up to the requested nesting depth.
pub fn xaf_gen_ftree(seed: i64, depth: i64) -> (i64, String) {
    if (depth <= 0) {
        let (s2, kind) = xaf_rng_range(seed, 3);
        if (kind == 0) {
            (s2, "(FZero)")
        } else {
            let (s3, c) = xaf_rng_pick_or(s2, xaf_small_int_pool(), "0");
            (s3, concat("(FLeaf ", c, ")"))
        }
    } else {
        let (s2, kind) = xaf_rng_range(seed, 4);
        if (kind == 0) {
            (s2, "(FZero)")
        } else if (kind == 1) {
            let (s3, c) = xaf_rng_pick_or(s2, xaf_small_int_pool(), "0");
            (s3, concat("(FLeaf ", c, ")"))
        } else {
            let (s3, l) = xaf_gen_ftree(s2, al_wrap((depth - 1)));
            let (s4, r) = xaf_gen_ftree(s3, al_wrap((depth - 1)));
            (s4, concat("(FNode ", l, " ", r, ")"))
        }
    }
}

/// Synthesize an ADT/struct/nested-match fuzz program exercising FTree constructors, FPair updates, and wildcards.
pub fn xaf_gen_adt_prog(seed: i64) -> (i64, String) {
    let (s2, w1) = xaf_rng_pick_or(seed, xaf_small_int_pool(), "0");
    let (s3, w2) = xaf_rng_pick_or(s2, xaf_small_int_pool(), "0");
    let (s4, w3) = xaf_rng_pick_or(s3, xaf_small_int_pool(), "0");
    let (s5, w4) = xaf_rng_pick_or(s4, xaf_small_int_pool(), "0");
    let (s6, t1) = xaf_gen_ftree(s5, 3);
    let (s7, t2) = xaf_gen_ftree(s6, 2);
    let (s8, wild_kind) = xaf_rng_range(s7, 2);
    let (s9, use_update) = xaf_rng_range(s8, 2);
    let wild_tok = (if (wild_kind == 0) { "_" } else { "t" });
    let p_expr = if (use_update == 0) {
        concat("(make-fpair ", w1, " ", w2, ")")
    } else {
        concat("(fpair-with-a (make-fpair ", w1, " ", w2, ") ", w3, ")")
    };
    let src = string_join(
        vec![
            "(data FTree (FZero) (FLeaf (v i64)) (FNode (l FTree) (r FTree)))",
            "(struct FPair (a i64) (b i64))",
            "(def eval-ft ((tr FTree)) -> i64",
            "  (match tr",
            concat("    ((FZero) ", w1, ")"),
            "    ((FLeaf v) v)",
            concat("    ((FNode (FLeaf x) (FLeaf y)) (+ ", w2, " (+ x y)))"),
            concat("    ((FNode (FLeaf x) _) (+ ", w3, " x))"),
            concat("    ((FNode l r) (+ (eval-ft l) (eval-ft r)))))"),
            "(def mix-fp ((p FPair) (k i64)) -> i64",
            "  (+ (fpair-a p) (+ (fpair-b p) k)))",
            "(def nested-chk ((tr FTree)) -> i64",
            "  (match tr",
            concat("    ((FNode (FNode (FLeaf a) _) _) (+ a ", w4, "))"),
            "    ((FNode _ (FLeaf b)) b)",
            "    ((FLeaf v) v)",
            concat("    (", wild_tok, " ", w1, ")))"),
            "(def fuzz-main () -> i64",
            concat("  (let* ((tr1 ", t1, ")"),
            concat("         (tr2 ", t2, ")"),
            concat("         (fp ", p_expr, "))"),
            "    (+ (eval-ft tr1) (+ (nested-chk tr2) (mix-fp fp (eval-ft tr2))))))"
        ],
        "\n"
    );
    (s9, src)
}

/// Synthesize a -O2 stress program covering lexical shadowing, closure capture, FBIP vector loops, aliasing, real XMM/GPR LICM hoisting, and LICM hygiene bailout.
/// Avoids reserved __xa_licm_0 naming when generating programs destined for the JIT batch harness.
pub fn xaf_gen_o2_stress_prog_ex(seed: i64, for_jit: bool) -> (i64, String) {
    let (s2, n_raw) = xaf_rng_range(seed, 20);
    let (s3, it_raw) = xaf_rng_range(s2, 35);
    let (s4, k1) = xaf_rng_pick_or(s3, xaf_small_int_pool(), "0");
    let (s5, k2) = xaf_rng_pick_or(s4, xaf_small_int_pool(), "0");
    let (s6, k3) = xaf_rng_pick_or(s5, xaf_small_int_pool(), "0");
    let (s7, licm_n) = xaf_rng_range(s6, 15);
    let vlen = al_wrap((8 + n_raw));
    let iters = al_wrap((12 + it_raw));
    let ln = al_wrap((3 + licm_n));
    let guard_var = (if al_truthy(&(for_jit)) { "licm-tmp" } else { "__xa_licm_0" });
    let src = string_join(
        vec![
            "(def- o2-let-shad ((x i64) (y i64) (z i64) g)",
            "  (let ((a (cons x y)) (fx+ g))",
            "    (fx+ (fx+ x y) (fx+ (car a) z))))",
            "(def- o2-let-clo ((x i64) (k i64))",
            "  (let* ((a (cons x k))",
            "         (f (let ((c (car a))) (lambda (u) (+ u c))))",
            "         (k (fx+ k 7)))",
            "    (list (funcall f k) (cdr a))))",
            "(def- o2-iv-loop ((i i64) (n i64) (v i64-vec) (m i64)) -> i64-vec",
            "  (if (fx>= i n) v",
            "    (o2-iv-loop (fx+ i 1) n (i64-vec-set v (fxmod i m) (fx+ i 1)) m)))",
            "(def- o2-fv-loop ((i i64) (n i64) (v f64-vec) (m i64)) -> f64-vec",
            "  (if (fx>= i n) v",
            "    (o2-fv-loop (fx+ i 1) n (f64-vec-set v (fxmod i m) (f64 (fx+ i 2))) m)))",
            "(def- o2-vv-loop ((i i64) (n i64) (v vec) (m i64)) -> vec",
            "  (if (fx>= i n) v",
            "    (o2-vv-loop (fx+ i 1) n (vec-set v (fxmod i m) (fx+ i 3)) m)))",
            "(def- o2-mk-f64-list ((n i64) (acc list)) -> list",
            "  (if (fx<= n 0) acc (o2-mk-f64-list (fx- n 1) (cons (f64 1) acc))))",
            "(def- o2-vec-sum ((v vec) (i i64) (n i64) (acc i64)) -> i64",
            "  (if (fx>= i n) acc (o2-vec-sum v (fx+ i 1) n (fx+ acc (vec-ref v i)))))",
            "(def- o2-licm-hoist ((a f64) (b f64) (c f64) (n i64)) -> i64",
            "  (if (fx<= n 0) (f64->int a)",
            "    (o2-licm-hoist (f64+ a (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1))))",
            "(def- o2-licm-gpr ((i i64) (n i64) (k i64) (v i64-vec) (acc i64)) -> i64",
            "  (if (fx>= i n) acc",
            "    (o2-licm-gpr (fx+ i 1) n k v (fx+ acc (fx+ (fx* k 7) (i64-vec-len v))))))",
            "(def- o2-licm-guard ((a f64) (b f64) (c f64) (n i64)) -> i64",
            "  (if (fx<= n 0) (f64->int a)",
            concat("    (let ((", guard_var, " (f64+ a (f64 1))))"),
            concat("      (o2-licm-guard (f64+ (f64- (f64+ ", guard_var, " ", guard_var, ") a) (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1)))))"),
            "(def fuzz-main ()",
            concat("  (let* ((sh (o2-let-shad ", k1, " ", k2, " ", k3, " (lambda (u v) (+ u (* v 2)))))"),
            concat("         (cl (o2-let-clo ", k1, " ", k2, "))"),
            concat("         (iv0 (i64-vec-make ", vlen.to_string(), " 5))"),
            concat("         (iv1 (o2-iv-loop 0 ", iters.to_string(), " iv0 ", vlen.to_string(), "))"),
            concat("         (fv0 (f64-vec-from-list (o2-mk-f64-list ", vlen.to_string(), " nil)))"),
            concat("         (fv1 (o2-fv-loop 0 ", iters.to_string(), " fv0 ", vlen.to_string(), "))"),
            "         (vv0 (vec 0 0 0 0 0 0 0 0))",
            concat("         (vv1 (o2-vv-loop 0 ", iters.to_string(), " vv0 8))"),
            "         (al0 (i64-vec-make 4 7))",
            "         (al1 (o2-iv-loop 0 4 al0 4))",
            concat("         (lh (o2-licm-hoist (f64 0) (f64 ", k1, ") (f64 ", k2, ") ", ln.to_string(), "))"),
            concat("         (lg (o2-licm-gpr 0 ", ln.to_string(), " ", k3, " iv1 0))"),
            concat("         (lgr (o2-licm-guard (f64 0) (f64 ", k1, ") (f64 ", k2, ") ", ln.to_string(), ")))"),
            "    (list sh cl (i64-vec-sum iv1) (f64->int (f64-vec-sum fv1))",
            "          (o2-vec-sum vv1 0 8 0) (i64-vec-ref al0 0) (i64-vec-ref al1 0) lh lg lgr)))"
        ],
        "\n"
    );
    (s7, src)
}

/// Synthesize the default AOT -O2 stress program (including __xa_licm_0 collision testing).
pub fn xaf_gen_o2_stress_prog(seed: i64) -> (i64, String) {
    xaf_gen_o2_stress_prog_ex(seed, None)
}

/// Pool of out-of-bounds and fixnum-extreme indices for adversarial bounds-check fuzzing.
pub fn xaf_adv_oob_pool() -> XafzStrList {
    vec!["1000", "-1000", "99", "-99", "1152921504606846975", "-1152921504606846976"]
}

/// Pool of ill-typed runtime values used to provoke dynamic type-tag errors under xa-try.
pub fn xaf_adv_bad_pool() -> XafzStrList {
    vec!["0", "nil", "t", "(vec 1 2)", "'(1 2)", "(f64 1)"]
}

/// Synthesize one adversarial xa-try check probing OOB indexing or wrong-type string/vector operations.
pub fn xaf_adv_pick_one(seed: i64, idx: i64) -> (i64, String) {
    let (s2, oob) = xaf_rng_pick_or(seed, xaf_adv_oob_pool(), "1000");
    let (s3, bad) = xaf_rng_pick_or(s2, xaf_adv_bad_pool(), "0");
    let (s4, kind) = xaf_rng_range(s3, 14);
    let expr = {
        match kind {
            0 => {
                concat("(adv-err-p (xa-try (lambda () (string-ref \"a\" ", oob, "))))")
            }
            1 => {
                concat("(adv-err-p (xa-try (lambda () (char-code-at \"abc\" ", oob, "))))")
            }
            2 => {
                concat("(adv-err-p (xa-try (lambda () (vec-ref (vec 1 2) ", oob, "))))")
            }
            3 => {
                concat("(adv-err-p (xa-try (lambda () (i64-vec-ref (i64-vec-make 2 7) ", oob, "))))")
            }
            4 => {
                concat("(adv-err-p (xa-try (lambda () (f64-vec-ref (f64-vec-from-list (list (f64 1) (f64 1))) ", oob, "))))")
            }
            5 => {
                concat("(stringp (substring \"abc\" ", oob, " 2))")
            }
            6 => {
                concat("(adv-err-p (xa-try (lambda () (string-ref (adv-dyn ", bad, ") 0))))")
            }
            7 => {
                concat("(adv-err-p (xa-try (lambda () (substring (adv-dyn ", bad, ") 0 1))))")
            }
            8 => {
                concat("(adv-err-p (xa-try (lambda () (string-length (adv-dyn ", bad, ")))))")
            }
            9 => {
                concat("(adv-err-p (xa-try (lambda () (char-code (adv-dyn ", bad, ")))))")
            }
            10 => {
                concat("(adv-err-p (xa-try (lambda () (string-downcase (adv-dyn ", bad, ")))))")
            }
            11 => {
                concat("(adv-err-p (xa-try (lambda () (string-append (adv-dyn ", bad, ") \"x\"))))")
            }
            12 => {
                concat("(adv-err-p (xa-try (lambda () (string-eq-at (adv-dyn ", bad, ") 0 \"a\"))))")
            }
            _ => {
                concat("(adv-err-p (xa-try (lambda () (string-find (adv-dyn ", bad, ") \"a\" 0))))")
            }
        }
    };
    (s4, expr)
}

/// Generate a list of k adversarial safety check expressions for a single fuzz program.
pub fn xaf_adv_gen_list(seed: i64, k: i64, acc: XafzStrList) -> (i64, XafzStrList) {
    if (k <= 0) {
        (seed, reverse(acc))
    } else {
        let (s2, e) = xaf_adv_pick_one(seed, k);
        xaf_adv_gen_list(s2, al_wrap((k - 1)), cons(e, acc))
    }
}

/// Synthesize a !try adversarial safety program pairing mandatory core probes with randomized OOB/type checks.
pub fn xaf_gen_adv_prog(seed: i64) -> (i64, String) {
    let (s2, checks) = xaf_adv_gen_list(seed, 7, None);
    let all_chks = cons(
        "(adv-err-p (xa-try (lambda () (string-length (adv-dyn 0)))))",
        cons(
            "(adv-err-p (xa-try (lambda () (char-code (adv-dyn 0)))))",
            cons(
                "(adv-err-p (xa-try (lambda () (symbol-to-string (adv-dyn 0)))))",
                cons("(adv-err-p (xa-try (lambda () (string-to-number (adv-dyn 0)))))", checks)
            )
        )
    );
    let src = string_join(
        vec![
            "(def adv-dyn (x) x)",
            "(def adv-err-p (r) (and (vecp r) (eq (at r 0) 'err)))",
            "(def fuzz-main () !try",
            concat("  (list ", string_join(all_chks, " "), "))")
        ],
        "\n"
    );
    (s2, src)
}

/// Pool of large f64 factors whose product overflows fixnum into BigInt during f64->int conversion.
pub fn xaf_big_f64_mul_pool() -> XafzStrList {
    vec![
        "1500000000",
        "2000000000",
        "2500000000",
        "3000000000",
        "4000000000",
        "-2000000000",
        "-3000000000"
    ]
}

/// Pool of small prime multipliers for closure and multi-value stress expressions.
pub fn xaf_small_coef_pool() -> XafzStrList {
    vec!["2", "3", "5", "7", "11"]
}

/// First disjoint pool of string keys for HAMT map put/get/del stress.
pub fn xaf_str_key_pool_a() -> XafzStrList {
    vec!["\"ka\"", "\"alpha\"", "\"k0\"", "\"red\""]
}

/// Second disjoint pool of string keys for HAMT map put/get/del stress.
pub fn xaf_str_key_pool_b() -> XafzStrList {
    vec!["\"kb\"", "\"beta\"", "\"k1\"", "\"blue\""]
}

/// Third disjoint pool of string keys for HAMT map put/get/del stress.
pub fn xaf_str_key_pool_c() -> XafzStrList {
    vec!["\"kc\"", "\"gamma\"", "\"k2\"", "\"green\""]
}

/// First disjoint pool of integer keys for HAMT map put/get/del stress.
pub fn xaf_int_key_pool_a() -> XafzStrList {
    vec!["-7", "-3", "101", "505"]
}

/// Second disjoint pool of integer keys for HAMT map put/get/del stress.
pub fn xaf_int_key_pool_b() -> XafzStrList {
    vec!["77", "202", "999", "-42"]
}

/// Synthesize a comprehensive stress program targeting builtin shadowing, closures, multi-values, HAMT maps, f64->int BigInt, and GC64K TCO.
pub fn xaf_gen_jit_stress_prog(seed: i64) -> (i64, String) {
    let (s1, k1) = xaf_rng_pick_or(seed, xaf_small_int_pool(), "0");
    let (s2, k2) = xaf_rng_pick_or(s1, xaf_small_int_pool(), "0");
    let (s3, k3) = xaf_rng_pick_or(s2, xaf_small_int_pool(), "0");
    let (s4, c1) = xaf_rng_pick_or(s3, xaf_small_coef_pool(), "2");
    let (s5, c2) = xaf_rng_pick_or(s4, xaf_small_coef_pool(), "2");
    let (s6, c3) = xaf_rng_pick_or(s5, xaf_small_coef_pool(), "2");
    let (s7, sk1) = xaf_rng_pick_or(s6, xaf_str_key_pool_a(), "\"ka\"");
    let (s8, sk2) = xaf_rng_pick_or(s7, xaf_str_key_pool_b(), "\"kb\"");
    let (s9, sk3) = xaf_rng_pick_or(s8, xaf_str_key_pool_c(), "\"kc\"");
    let (s10, ik1) = xaf_rng_pick_or(s9, xaf_int_key_pool_a(), "-7");
    let (s11, ik2) = xaf_rng_pick_or(s10, xaf_int_key_pool_b(), "77");
    let (s12, big_mul) = xaf_rng_pick_or(s11, xaf_big_f64_mul_pool(), "1500000000");
    let (s13, mv_raw) = xaf_rng_range(s12, 12);
    let (s14, it_raw) = xaf_rng_range(s13, 141);
    let (s15, top_sh_kind) = xaf_rng_range(s14, 2);
    let (s16, bi_sh_kind) = xaf_rng_range(s15, 2);
    let mv_n = al_wrap((4 + mv_raw));
    let tco_iters = al_wrap((120 + it_raw));
    let top_sh_def = if (top_sh_kind == 0) {
        "(def i64-vec-len (x) (cat \"sh:\" (str x)))"
    } else {
        "(def i64-vec-len (x) (list \"sh\" x (+ x 1)))"
    };
    let bi_clo = if (bi_sh_kind == 0) {
        concat("(lambda (v) (cat \"v:\" (str (+ (* v ", c1, ") ", c2, "))))")
    } else {
        concat("(lambda (v) (+ (* v ", c1, ") ", c2, "))")
    };
    let src = string_join(
        vec![
            top_sh_def,
            concat("(def error (x) (if (numberp x) (+ x ", k1, ") 0))"),
            "(def- f-id (v) v)",
            "(def f-typed-id ((n int)) -> int n)",
            "(def f-shad-bi (vec-len x) (vec-len x))",
            "(def f-shad-fx (fx+ x y) (fx+ x y))",
            "(def f-shad-fx2 (fx+ x) (progn (fx+ x \"ok\") x))",
            "(def- f-mv2 ((a i64) (b i64))",
            "  (values (+ a b) (- a b)))",
            "(def- f-mv3 ((n i64) (s i64) (p i64))",
            "  (if (fx<= n 0)",
            "    (values s p (+ s p))",
            concat("    (f-mv3 (fx- n 1) (+ s n) (+ p (fx* n ", c2, ")))))"),
            "(def- f-mk-clo ((base i64) (mult i64))",
            "  (let ((tag (cons base mult)))",
            "    (lambda (u v) (+ (* (+ u (car tag)) (cdr tag)) v))))",
            "(def- f-gc-tco ((i i64) (n i64) (lacc list) (vacc vec) (macc map) (sacc i64))",
            "  (if (fx>= i n)",
            "    (list sacc (len lacc) (vec-ref vacc 0) (vec-ref vacc 3) (len macc))",
            "    (let* ((nv (vec i (fx+ i 1) (fx+ i 2) (fx+ i 3) (fx+ i 4) (fx+ i 5)))",
            "           (nl (cons (fx+ i (vec-ref nv 2)) lacc))",
            "           (nm (put macc (fxmod i 16) (vec-ref nv 1))))",
            "      (f-gc-tco (fx+ i 1) n nl nv nm (fx+ sacc (vec-ref nv 4))))))",
            "(def fuzz-main ()",
            concat("  (bind (mv-a mv-b) (f-mv2 ", k1, " ", k2, ")"),
            concat("    (bind (mv-s mv-p mv-t) (f-mv3 ", mv_n.to_string(), " mv-a mv-b)"),
            concat("      (let* ((sh-top (f-id (i64-vec-len ", k2, ")))"),
            concat("             (sh-err (if nil \"dead\" (error ", k3, ")))"),
            concat("             (sh-bi (f-shad-bi ", bi_clo, " ", k1, "))"),
            concat("             (sh-fx (f-shad-fx (lambda (u v) (+ u (* v ", c3, "))) ", k2, " ", k3, "))"),
            concat("             (sh-fx2 (f-shad-fx2 (lambda (u s) s) (f-typed-id ", k2, ")))"),
            concat("             (clo (f-mk-clo ", k1, " ", c2, "))"),
            concat("             (fc1 (funcall clo ", k2, " ", k3, "))"),
            concat("             (fc2 (apply clo (list ", k3, " ", k1, ")))"),
            concat("             (m0 (map ", sk1, " ", k1, " ", ik1, " ", k2, "))"),
            concat("             (m1 (put (put m0 ", sk2, " ", k3, ") ", ik2, " (+ ", k1, " ", k2, ")))"),
            concat("             (m2 (del m1 ", sk1, "))"),
            concat("             (m3 (put (del m2 ", ik1, ") ", sk3, " (+ ", k2, " ", k3, ")))"),
            concat("             (m-res (list (get m0 ", sk1, ") (has m2 ", sk1, ") (has m1 ", sk1, ")"),
            concat("                          (get m3 ", sk2, ") (get m3 ", sk3, ") (has m3 ", ik1, ")"),
            concat("                          (get m3 ", ik2, ") (len m3)))"),
            concat("             (fi-sm (f64->int (f64+ (f64 ", k1, ") (f64* (f64 ", k2, ") (f64 ", c3, ")))))"),
            concat("             (ii-sm (int (f64- (f64 ", k3, ") (f64 ", k1, "))))"),
            concat("             (fb-big (f64* (f64 1000000000) (f64 ", big_mul, ")))"),
            "             (bi1 (f64->int fb-big))",
            "             (bi2 (int fb-big))",
            concat("             (bi-res (list bi1 (+ bi1 ", k1, ") bi2 (- bi2 ", k2, ") (+ bi1 bi2)))"),
            concat("             (tco-res (f-gc-tco 0 ", tco_iters.to_string(), " nil (vec 0 0 0 0) (map) 0)))"),
            "        (list sh-top sh-err sh-bi sh-fx sh-fx2",
            "              (list mv-a mv-b mv-s mv-p mv-t)",
            "              (list fc1 fc2) m-res",
            "              (list fi-sm ii-sm) bi-res tco-res)))))"
        ],
        "\n"
    );
    (s16, src)
}

/// Synthesize a randomized Wave-2 fuzz program covering module/import, generic data/struct, !unique, contracts, match :when/or, defmacro, packed vectors, f64 NaN/Inf, catch-return, and !actors.
pub fn xaf_gen_wave2_prog(seed: i64) -> (i64, String) {
    let (s1, k1_raw) = xaf_rng_range(seed, 25);
    let (s2, k2_raw) = xaf_rng_range(s1, 20);
    let (s3, bv_raw) = xaf_rng_range(s2, 30);
    let (s4, th_raw) = xaf_rng_range(s3, 20);
    let (s5, bkind) = xaf_rng_range(s4, 3);
    let (s6, cr1_raw) = xaf_rng_range(s5, 12);
    let (s7, cr2_raw) = xaf_rng_range(s6, 12);
    let (s8, act_raw) = xaf_rng_range(s7, 50);
    let (s9, u8_raw) = xaf_rng_range(s8, 100);
    let (s10, i32_raw) = xaf_rng_range(s9, 25);
    let (s11, f32_raw) = xaf_rng_range(s10, 5);
    let k1 = al_wrap((k1_raw + 1));
    let k2 = al_wrap((k2_raw + 1));
    let bv = al_wrap((bv_raw + 1));
    let th = al_wrap((th_raw + 1));
    let box_expr = {
        match bkind {
            0 => {
                "(WEmpty)"
            }
            1 => {
                concat("(WFull ", bv.to_string(), ")")
            }
            _ => {
                concat("(WAlt ", bv.to_string(), ")")
            }
        }
    };
    let act_v = al_wrap((act_raw + 1));
    let i32_v = al_wrap((i32_raw - 10));
    let f32_v = al_wrap((f32_raw + 1));
    let src = string_join(
        vec![
            "(module w2m",
            "  (export add-k mk-pair)",
            "  (def add-k ((x i64) (k i64)) -> i64",
            "    (requires (>= k 0))",
            "    (ensures (>= result x))",
            "    (+ x k))",
            "  (def mk-pair ((v i64)) -> (list i64)",
            "    (list v (+ v 1))))",
            "(import w2m :as wm)",
            "(data (WBox a) (WEmpty) (WFull (v a)) (WAlt (v a)))",
            "(struct (WPair a b) (fst a) (snd b))",
            "(defmacro w2-twice (x)",
            "  `(let ((g# ,x)) (+ g# g#)))",
            "(def w2-uniq-sum ((v !i64-vec) (i i64) (n i64)) -> !i64-vec",
            "  (if (fx>= i n) v",
            "    (let (((v2 !i64-vec) (i64-vec-set v i (fx+ i 10))))",
            "      (w2-uniq-sum v2 (fx+ i 1) n))))",
            "(def w2-uniq-bump ((v (!vec i64)) (d i64)) -> (!vec i64)",
            "  (vec-set v 0 (+ (vec-ref v 0) d)))",
            "(def w2-match-guard ((b (WBox i64)) (k i64)) -> i64",
            "  (match b",
            "    ((WEmpty) -1)",
            "    ((or (WFull x) (WAlt x)) :when (> x k) (+ x 100))",
            "    ((or (WFull x) (WAlt x)) x)))",
            "(def w2-catch ((n i64)) -> i64",
            "  (catch-return",
            "    (if (> n 5) (return-val (* n 3)) nil)",
            "    (+ n 1)))",
            "(def w2-act-worker ((parent pid) (x i64)) -> any !actors",
            "  (send parent (+ x 100)))",
            "(def fuzz-main () !actors",
            concat("  (let* ((m1 (wm/add-k ", k1.to_string(), " ", k2.to_string(), "))"),
            concat("         (m2 (car (wm/mk-pair ", k1.to_string(), ")))"),
            concat("         (p (make-wpair ", k1.to_string(), " ", k2.to_string(), "))"),
            concat("         (mg1 (w2-match-guard ", box_expr, " ", th.to_string(), "))"),
            concat("         (mg2 (w2-match-guard (WAlt ", (al_wrap((th + 5))).to_string(), ") ", th.to_string(), "))"),
            concat("         (mc (w2-twice ", k2.to_string(), "))"),
            "         ((uv0 !i64-vec) (i64-vec-make 4 0))",
            "         ((uv !i64-vec) (w2-uniq-sum uv0 0 4))",
            concat("         ((pv0 (!vec i64)) (vec ", k1.to_string(), " ", k2.to_string(), "))"),
            concat("         ((pv1 (!vec i64)) (w2-uniq-bump pv0 ", k2.to_string(), "))"),
            concat("         (fv (f32-vec-set (f32-vec-make 3 (f64 1)) 1 (f64 ", f32_v.to_string(), ")))"),
            concat("         (iv32 (i32-vec-set (i32-vec-make 3 2) 2 ", i32_v.to_string(), "))"),
            concat("         (uv8 (u8-vec-set (u8-vec-make 3 10) 0 ", u8_raw.to_string(), "))"),
            "         (inf (f64/ (f64 1) (f64 0)))",
            "         (ninf (f64/ (f64 -1) (f64 0)))",
            "         (nan (f64/ (f64 0) (f64 0)))",
            "         (fp-chk (list (f64> inf (f64 1000)) (f64< ninf (f64 -1000))",
            "                       (not (f64= nan nan)) (str inf) (str ninf) (str nan)))",
            concat("         (cr (list (w2-catch ", cr1_raw.to_string(), ") (w2-catch ", cr2_raw.to_string(), ")))"),
            concat("         (w (spawn w2-act-worker (list (self) ", act_v.to_string(), ")))"),
            "         (ar (recv)))",
            "    (list m1 m2 (wpair-fst p) (wpair-snd p) mg1 mg2 mc",
            "          (i64-vec-sum uv) (vec-ref pv1 0) (f64->int (f32-vec-dot fv fv))",
            "          (i32-vec-dot iv32 iv32) (u8-vec-sum uv8) fp-chk cr ar)))"
        ],
        "\n"
    );
    (s11, src)
}

/// Return curated regression cases 0-3 covering fixnum/BigInt boundaries, ADTs/structs, -O2 stress, and safety traps.
// local
fn xaf_curated_cases_core() -> XafzCuratedList {
    vec![
        vec![
            0,
            "curated-int-boundary",
            string_join(
                vec![
                    "(def f-help ((a i64) (b i64)) -> i64",
                    "  (if (fx< a b) (fx+ a 1) (fx- b 1)))",
                    "(def fuzz-main ()",
                    "  (let* ((x 1152921504606846975)",
                    "         (y (- 0 1152921504606846976))",
                    "         (z (fx+ x 1)))",
                    "    (+ (+ x y) (+ z (f-help x 0)))))"
                ],
                "\n"
            )
        ],
        vec![
            1,
            "curated-adt-struct",
            string_join(
                vec![
                    "(data FTree (FZero) (FLeaf (v i64)) (FNode (l FTree) (r FTree)))",
                    "(struct FPair (a i64) (b i64))",
                    "(def eval-ft ((tr FTree)) -> i64",
                    "  (match tr",
                    "    ((FZero) 0)",
                    "    ((FLeaf v) v)",
                    "    ((FNode (FLeaf x) (FLeaf y)) (+ x y))",
                    "    ((FNode l r) (+ (eval-ft l) (eval-ft r)))))",
                    "(def fuzz-main () -> i64",
                    "  (let ((p (fpair-with-a (make-fpair 10 20) 30))",
                    "        (tr (FNode (FLeaf 7) (FNode (FLeaf 8) (FZero)))))",
                    "    (match tr",
                    "      ((FNode (FLeaf a) (FNode (FLeaf b) _)) (+ (+ a b) (+ (fpair-a p) (fpair-b p))))",
                    "      (t (eval-ft tr)))))"
                ],
                "\n"
            )
        ],
        vec![
            2,
            "curated-o2-stress",
            string_join(
                vec![
                    "(def- o2-shad ((x i64) (y i64) (z i64) g)",
                    "  (let ((a (cons x y)) (fx+ g))",
                    "    (fx+ (fx+ x y) (fx+ (car a) z))))",
                    "(def- o2-iv ((i i64) (n i64) (v i64-vec)) -> i64-vec",
                    "  (if (fx>= i n) v (o2-iv (fx+ i 1) n (i64-vec-set v i (fx* i 2)))))",
                    "(def- o2-licm-hoist ((a f64) (b f64) (c f64) (n i64)) -> i64",
                    "  (if (fx<= n 0) (f64->int a)",
                    "    (o2-licm-hoist (f64+ a (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1))))",
                    "(def- o2-licm-gpr ((i i64) (n i64) (k i64) (v i64-vec) (acc i64)) -> i64",
                    "  (if (fx>= i n) acc",
                    "    (o2-licm-gpr (fx+ i 1) n k v (fx+ acc (fx+ (fx* k 7) (i64-vec-len v))))))",
                    "(def- o2-licm-guard ((a f64) (b f64) (c f64) (n i64)) -> i64",
                    "  (if (fx<= n 0) (f64->int a)",
                    "    (let ((__xa_licm_0 (f64+ a (f64 1))))",
                    "      (o2-licm-guard (f64+ (f64- (f64+ __xa_licm_0 __xa_licm_0) a) (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1)))))",
                    "(def fuzz-main ()",
                    "  (let ((v (o2-iv 0 10 (i64-vec-make 10 0))))",
                    "    (list (o2-shad 3 4 5 (lambda (u v) (+ u (* v 2)))) (i64-vec-sum v)",
                    "          (o2-licm-hoist (f64 0) (f64 3) (f64 5) 4)",
                    "          (o2-licm-gpr 0 6 3 v 0)",
                    "          (o2-licm-guard (f64 0) (f64 3) (f64 5) 4))))"
                ],
                "\n"
            )
        ],
        vec![
            3,
            "curated-adv-safety",
            string_join(
                vec![
                    "(def adv-dyn (x) x)",
                    "(def adv-err-p (r) (and (vecp r) (eq (at r 0) 'err)))",
                    "(def fuzz-main () !try",
                    "  (list",
                    "    (adv-err-p (xa-try (lambda () (string-ref \"a\" 1000))))",
                    "    (adv-err-p (xa-try (lambda () (string-ref \"a\" -1000))))",
                    "    (adv-err-p (xa-try (lambda () (string-ref (adv-dyn 0) 0))))",
                    "    (adv-err-p (xa-try (lambda () (string-length (adv-dyn 0)))))",
                    "    (adv-err-p (xa-try (lambda () (char-code (adv-dyn 0)))))",
                    "    (adv-err-p (xa-try (lambda () (substring (adv-dyn 0) 0 1))))",
                    "    (adv-err-p (xa-try (lambda () (char-code-at \"abc\" 99))))",
                    "    (adv-err-p (xa-try (lambda () (vec-ref (vec 1 2) 9))))))"
                ],
                "\n"
            )
        ]
    ]
}

/// Return curated regression case 4 covering closures, builtin shadowing, HAMT maps, multi-value returns, and GC64K TCO.
// local
fn xaf_curated_cases_jit() -> XafzCuratedList {
    vec![
        vec![
            4,
            "curated-jit-shadow-hamt-mv",
            string_join(
                vec![
                    "(def i64-vec-len (x) (cat \"sh:\" (str x)))",
                    "(def error (x) (if (numberp x) (+ x 11) 0))",
                    "(def- f-id (v) v)",
                    "(def f-typed-id ((n int)) -> int n)",
                    "(def f-shad-bi (vec-len x) (vec-len x))",
                    "(def f-shad-fx (fx+ x y) (fx+ x y))",
                    "(def f-shad-fx2 (fx+ x) (progn (fx+ x \"ok\") x))",
                    "(def- f-mv2 ((a i64) (b i64)) (values (+ a b) (- a b)))",
                    "(def- f-mv3 ((n i64) (s i64) (p i64))",
                    "  (if (fx<= n 0) (values s p (+ s p))",
                    "    (f-mv3 (fx- n 1) (+ s n) (+ p (fx* n 3)))))",
                    "(def- f-mk-clo ((base i64) (mult i64))",
                    "  (let ((tag (cons base mult)))",
                    "    (lambda (u v) (+ (* (+ u (car tag)) (cdr tag)) v))))",
                    "(def- f-gc-tco ((i i64) (n i64) (lacc list) (vacc vec) (macc map) (sacc i64))",
                    "  (if (fx>= i n)",
                    "    (list sacc (len lacc) (vec-ref vacc 0) (vec-ref vacc 3) (len macc))",
                    "    (let* ((nv (vec i (fx+ i 1) (fx+ i 2) (fx+ i 3) (fx+ i 4) (fx+ i 5)))",
                    "           (nl (cons (fx+ i (vec-ref nv 2)) lacc))",
                    "           (nm (put macc (fxmod i 16) (vec-ref nv 1))))",
                    "      (f-gc-tco (fx+ i 1) n nl nv nm (fx+ sacc (vec-ref nv 4))))))",
                    "(def fuzz-main ()",
                    "  (bind (mv-a mv-b) (f-mv2 17 5)",
                    "    (bind (mv-s mv-p mv-t) (f-mv3 10 mv-a mv-b)",
                    "      (let* ((sh-top (f-id (i64-vec-len 42)))",
                    "             (sh-err (if nil \"dead\" (error 9)))",
                    "             (sh-bi (f-shad-bi (lambda (v) (cat \"v:\" (str (+ v 5)))) 7))",
                    "             (sh-fx (f-shad-fx (lambda (u v) (+ u (* v 3))) 4 6))",
                    "             (sh-fx2 (f-shad-fx2 (lambda (u s) s) (f-typed-id 7)))",
                    "             (clo (f-mk-clo 10 3))",
                    "             (fc1 (funcall clo 4 5))",
                    "             (fc2 (apply clo (list 6 7)))",
                    "             (m0 (map \"alpha\" 10 -7 20))",
                    "             (m1 (put (put m0 \"beta\" 30) 202 40))",
                    "             (m2 (del m1 \"alpha\"))",
                    "             (m3 (put (del m2 -7) \"gamma\" 50))",
                    "             (m-res (list (get m0 \"alpha\") (has m2 \"alpha\") (has m1 \"alpha\")",
                    "                          (get m3 \"beta\") (get m3 \"gamma\") (has m3 -7)",
                    "                          (get m3 202) (len m3)))",
                    "             (fi-sm (f64->int (f64+ (f64 7) (f64* (f64 11) (f64 3)))))",
                    "             (ii-sm (int (f64- (f64 42) (f64 17))))",
                    "             (fb-big (f64* (f64 1000000000) (f64 2000000000)))",
                    "             (bi1 (f64->int fb-big))",
                    "             (bi2 (int fb-big))",
                    "             (bi-res (list bi1 (+ bi1 1) bi2 (+ bi2 2) (+ bi1 bi2)))",
                    "             (tco-res (f-gc-tco 0 180 nil (vec 0 0 0 0) (map) 0)))",
                    "        (list sh-top sh-err sh-bi sh-fx sh-fx2",
                    "              (list mv-a mv-b mv-s mv-p mv-t)",
                    "              (list fc1 fc2) m-res",
                    "              (list fi-sm ii-sm) bi-res tco-res)))))"
                ],
                "\n"
            )
        ]
    ]
}

/// Return curated regression case 5 covering Wave-2 modules, generics, !unique, contracts, macros, packed vecs, and actors.
// local
fn xaf_curated_cases_wave2() -> XafzCuratedList {
    vec![
        vec![
            5,
            "curated-wave2",
            string_join(
                vec![
                    "(module w2m",
                    "  (export add-k mk-pair)",
                    "  (def add-k ((x i64) (k i64)) -> i64",
                    "    (requires (>= k 0))",
                    "    (ensures (>= result x))",
                    "    (+ x k))",
                    "  (def mk-pair ((v i64)) -> (list i64)",
                    "    (list v (+ v 1))))",
                    "(import w2m :as wm)",
                    "(data (WBox a) (WEmpty) (WFull (v a)) (WAlt (v a)))",
                    "(struct (WPair a b) (fst a) (snd b))",
                    "(defmacro w2-twice (x)",
                    "  `(let ((g# ,x)) (+ g# g#)))",
                    "(def w2-uniq-sum ((v !i64-vec) (i i64) (n i64)) -> !i64-vec",
                    "  (if (fx>= i n) v",
                    "    (let (((v2 !i64-vec) (i64-vec-set v i (fx+ i 10))))",
                    "      (w2-uniq-sum v2 (fx+ i 1) n))))",
                    "(def w2-uniq-bump ((v (!vec i64)) (d i64)) -> (!vec i64)",
                    "  (vec-set v 0 (+ (vec-ref v 0) d)))",
                    "(def w2-match-guard ((b (WBox i64)) (k i64)) -> i64",
                    "  (match b",
                    "    ((WEmpty) -1)",
                    "    ((or (WFull x) (WAlt x)) :when (> x k) (+ x 100))",
                    "    ((or (WFull x) (WAlt x)) x)))",
                    "(def w2-catch ((n i64)) -> i64",
                    "  (catch-return",
                    "    (if (> n 5) (return-val (* n 3)) nil)",
                    "    (+ n 1)))",
                    "(def w2-act-worker ((parent pid) (x i64)) -> any !actors",
                    "  (send parent (+ x 100)))",
                    "(def fuzz-main () !actors",
                    "  (let* ((m1 (wm/add-k 10 5))",
                    "         (m2 (car (wm/mk-pair 7)))",
                    "         (p (make-wpair 3 4))",
                    "         (mg1 (w2-match-guard (WFull 20) 10))",
                    "         (mg2 (w2-match-guard (WAlt 5) 10))",
                    "         (mg3 (w2-match-guard (WEmpty) 10))",
                    "         (mc (w2-twice 6))",
                    "         ((uv0 !i64-vec) (i64-vec-make 4 0))",
                    "         ((uv !i64-vec) (w2-uniq-sum uv0 0 4))",
                    "         ((pv0 (!vec i64)) (vec 10 20))",
                    "         ((pv1 (!vec i64)) (w2-uniq-bump pv0 5))",
                    "         (fv (f32-vec-set (f32-vec-make 3 (f64 1)) 1 (f64 2)))",
                    "         (iv32 (i32-vec-set (i32-vec-make 3 2) 2 5))",
                    "         (uv8 (u8-vec-set (u8-vec-make 3 10) 0 25))",
                    "         (inf (f64/ (f64 1) (f64 0)))",
                    "         (ninf (f64/ (f64 -1) (f64 0)))",
                    "         (nan (f64/ (f64 0) (f64 0)))",
                    "         (fp-chk (list (f64> inf (f64 1000)) (f64< ninf (f64 -1000))",
                    "                       (not (f64= nan nan)) (str inf) (str ninf) (str nan)))",
                    "         (cr (list (w2-catch 10) (w2-catch 3)))",
                    "         (w (spawn w2-act-worker (list (self) 23)))",
                    "         (ar (recv)))",
                    "    (list m1 m2 (wpair-fst p) (wpair-snd p) mg1 mg2 mg3 mc",
                    "          (i64-vec-sum uv) (vec-ref pv1 0) (f64->int (f32-vec-dot fv fv))",
                    "          (i32-vec-dot iv32 iv32) (u8-vec-sum uv8) fp-chk cr ar)))"
                ],
                "\n"
            )
        ]
    ]
}

/// Return the 6 deterministic curated regression programs run under --self-test across all generator families.
pub fn xaf_curated_cases() -> XafzCuratedList {
    append(xaf_curated_cases_core(), append(xaf_curated_cases_jit(), xaf_curated_cases_wave2()))
}

/// Locate an executable Lean 4 binary from an explicit path (failing closed without fallback) or owner-verified host installs/PATH.
// !caps: (!fs-ro !exec !try)
pub fn xaf_resolve_lean(explicit: Option<String>) -> Option<String> {
    if (!explicit.is_none()) {
        if al_truthy(&(xaf_executable_p(explicit))) {
            explicit
        } else {
            None
        }
    } else {
        let sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac";
        let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd], "");
        let found = (if (nth(0, ex) == 0) { xaf_trim(nth(1, ex)) } else { "" });
        if ((found.len() > 0) && al_truthy(&(xaf_executable_p(found)))) {
            found
        } else if al_truthy(&(xaf_executable_p("/usr/local/bin/lean"))) {
            "/usr/local/bin/lean"
        } else if al_truthy(&(xaf_executable_p("/usr/bin/lean"))) {
            "/usr/bin/lean"
        } else {
            None
        }
    }
}

/// Execute a subprocess under a bounded wall timeout and classify exit codes into ok output, timeout, failure, or signal crash.
// !caps: !exec
pub fn xaf_run_cmd(argv: XafzStrList, label: String) -> (bool, String) {
    let res = sys_exec(cons("timeout", cons("-k", cons("5", cons("120", argv)))), "");
    let rc = nth(0, res);
    let out = nth(1, res);
    let err = nth(2, res);
    if (rc == 124) {
        (None, concat(label, " TIMEOUT (120s) out=", xaf_trunc(out, 160), " err=", xaf_trunc(err, 160)))
    } else if ((rc < 0) || (rc >= 128)) {
        (None, concat(label, " SIGNAL CRASH rc=", rc.to_string(), " out=", xaf_trunc(out, 160), " err=", xaf_trunc(err, 160)))
    } else if (!(rc == 0)) {
        (None, concat(label, " failed rc=", rc.to_string(), " out=", xaf_trunc(out, 160), " err=", xaf_trunc(err, 160)))
    } else {
        (true, out)
    }
}

/// Parenthesize negative integer literals so they parse unambiguously in Lean 4 theorem statements.
pub fn xaf_format_lean_int(s: String) -> String {
    if ((s.len() > 0) && (al_at(s, 0) == 45)) {
        concat("(", s, ")")
    } else {
        s
    }
}

/// Scan to the next LF byte without calling a predicate for each byte; preserve the end-of-input sentinel.
pub fn xaf_find_nl(s: String, i: i64, n: i64) -> i64 {
    let hit = bytes_find_byte(s, i, 10);
    if ((hit < 0) || (hit >= n)) {
        n
    } else {
        hit
    }
}

/// Whitelist standard Lean 4 kernel axioms (propext, Classical.choice, Quot.sound) for oracle proofs.
pub fn xaf_allowed_axiom_p(ax: String) -> bool {
    ((ax == "propext") || ((ax == "Classical.choice") || (ax == "Quot.sound")))
}

/// Validate every comma-separated axiom name reported by Lean's #print axioms against the whitelist.
pub fn xaf_check_axioms_csv(s: String, i: i64, n: i64) -> XafzOkAny {
    if (i > n) {
        cons(true, None)
    } else {
        let comma = string_find(s, ",", i);
        let end = (if (comma < 0) { n } else { comma });
        let item = xaf_trim((&s[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let nxt = (if (comma < 0) { al_wrap((n + 1)) } else { al_wrap((comma + 1)) });
        if (item.len() == 0) {
            xaf_check_axioms_csv(s, nxt, n)
        } else if al_truthy(&(xaf_allowed_axiom_p(item))) {
            xaf_check_axioms_csv(s, nxt, n)
        } else {
            cons(None, item)
        }
    }
}

/// Scan Lean 4 output line by line to reject warnings/forbidden axioms and require an oracle_match axiom report.
pub fn xaf_verify_oracle_axioms_loop(text: String, i: i64, n: i64, found_ok: bool) -> XafzOkAny {
    if (i >= n) {
        if al_truthy(&(found_ok)) {
            cons(true, None)
        } else {
            cons(None, "missing #print axioms oracle_match report")
        }
    } else {
        let nl = xaf_find_nl(text, i, n);
        let line = (&text[i..nl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let nxt = (if (nl < n) { al_wrap((nl + 1)) } else { n });
        let low = string_downcase(line);
        if al_truthy(&(xaf_contains(low, "warning:"))) {
            cons(None, concat("lean emitted warning: ", xaf_trunc(line, 160)))
        } else {
            let noax_p = xaf_contains(line, "'oracle_match' does not depend on any axioms");
            let dep_pos = string_find(line, "' depends on axioms: [", 0);
            if al_truthy(&(noax_p)) {
                xaf_verify_oracle_axioms_loop(text, nxt, n, true)
            } else if (dep_pos >= 0) {
                let lb = al_wrap((dep_pos + 22));
                let rb = string_find(line, "]", lb);
                if (rb < 0) {
                    cons(None, concat("malformed axiom line: ", xaf_trunc(line, 160)))
                } else {
                    let chk = xaf_check_axioms_csv((&line[lb..rb] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0, al_wrap((rb - lb)));
                    if head(chk).is_none() {
                        cons(None, concat("forbidden axiom in Lean oracle: ", tail(chk)))
                    } else {
                        xaf_verify_oracle_axioms_loop(text, nxt, n, if al_truthy(&(found_ok)) {
                            found_ok
                        } else {
                            xaf_contains(line, "'oracle_match' depends on axioms:")
                        })
                    }
                }
            } else {
                xaf_verify_oracle_axioms_loop(text, nxt, n, found_ok)
            }
        }
    }
}

/// Scan NUL-delimited KEY=VAL records in /proc/self/environ for an exact variable name match.
// local
fn xaf_proc_env_find(buf: String, pos: i64, n: i64, name: String, nlen: i64) -> Option<String> {
    if (pos >= n) {
        None
    } else {
        let nul = bytes_find_byte(buf, pos, 0);
        let end = (if (nul < 0) { n } else { nul });
        let elen = al_wrap((end - pos));
        if ((elen > nlen) &&
            (al_at(buf, al_wrap((pos + nlen))) == 61) &&
            al_truthy(&(string_eq_at(buf, pos, name)))) {
            (&buf[al_wrap((pos + al_wrap((nlen + 1))))..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            xaf_proc_env_find(buf, al_wrap((end + 1)), n, name, nlen)
        }
    }
}

/// Read /proc/self/environ without forking, returning (cons t buf) on success or (cons nil "") when procfs is unavailable.
// local
// !caps: (!fs-ro !try)
fn xaf_proc_env_read() -> XafzOkStr {
    let r = xa_try(
        (|| -> String {
            read_file("/proc/self/environ")
        })
    );
    if (vecp(r) && al_eq(al_at(r, 0), sym("ok"))) {
        cons(true, al_at(r, 1))
    } else {
        cons(None, "")
    }
}

/// Look up an environment variable directly from /proc/self/environ without forking, returning nil if absent or procfs unreadable.
// local
// !caps: (!fs-ro !try)
fn xaf_getenv(name: String) -> Option<String> {
    let pr = xaf_proc_env_read();
    if al_truthy(&(head(pr))) {
        let buf = tail(pr);
        xaf_proc_env_find(buf, 0, buf.len(), name, name.len())
    } else {
        None
    }
}

/// Return true iff td is safe as a single colon-delimited LEAN_PATH directory entry (no ':', NUL, LF, CR).
// local
fn xaf_lean_path_dir_safe_p(td: String) -> bool {
    (
        (td.len() > 0) &&
        (
            (bytes_find_byte(td, 0, 58) < 0) &&
            (
                (bytes_find_byte(td, 0, 0) < 0) &&
                ((bytes_find_byte(td, 0, 10) < 0) && (bytes_find_byte(td, 0, 13) < 0))
            )
        )
    )
}

/// Construct LEAN_PATH=<td_dir>[:<existing>] env entry for importing the fresh per-run FuzzPrelude.olean.
// local
// !caps: (!fs-ro !try)
fn xaf_lean_path_env(td: String) -> String {
    let old = xaf_getenv("LEAN_PATH");
    if ((!old.is_none()) && (old.len() > 0)) {
        concat("LEAN_PATH=", td, ":", old)
    } else {
        concat("LEAN_PATH=", td)
    }
}

/// Extract the exact live alien-lean FuzzCheck prelude into td/FuzzPrelude.lean and return its exact prefix string, or nil.
/// Disables prelude caching cleanly when td contains ':' (unsafe for LEAN_PATH), procfs is unavailable, or extraction produces no file.
// local
// !caps: (!fs !exec !try)
fn xaf_prepare_lean_prelude(lean_tool: String, td: String) -> Option<String> {
    if ((!al_truthy(&(xaf_lean_path_dir_safe_p(td)))) || (!al_truthy(&(head(xaf_proc_env_read()))))) {
        None
    } else {
        let probe_aln = xaf_path_join(td, "_prelude_probe.aln");
        let probe_lean = xaf_path_join(td, "_prelude_probe.lean");
        let pre_lean = xaf_path_join(td, "FuzzPrelude.lean");
        let w1 = xa_try(
            (|| -> bool {
                write_file(probe_aln, "(def fuzz-main () 0)\n")
            })
        );
        if (!(vecp(w1) && al_eq(al_at(w1, 0), sym("ok")))) {
            None
        } else {
            let (ok_ex, _msg_ex): (bool, String) = xaf_run_cmd(vec![lean_tool, "--file", probe_aln, "--module", "FuzzCheck", "--out", probe_lean], "lean prelude probe");
            if ok_ex.is_none() {
                None
            } else {
                let st = sys_stat(probe_lean);
                if (st.is_none() || al_truthy(&(nth(3, st))) || (nth(0, st) <= 0)) {
                    None
                } else {
                    let rr = xa_try(
                        (|| -> String {
                            read_file(probe_lean)
                        })
                    );
                    if (!(vecp(rr) && al_eq(al_at(rr, 0), sym("ok")))) {
                        None
                    } else {
                        let psrc = al_at(rr, 1);
                        let pos = string_find(psrc, "\ndef fuzz_main : AVal :=", 0);
                        if (pos <= 0) {
                            None
                        } else {
                            let prefix = (&psrc[0..al_wrap((pos + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                            if al_truthy(&(xaf_contains(prefix, "sorry"))) {
                                None
                            } else {
                                let w2 = xa_try(
                                    (|| -> bool {
                                        write_file(pre_lean, concat(prefix, "\nend FuzzCheck\n"))
                                    })
                                );
                                if (vecp(w2) && al_eq(al_at(w2, 0), sym("ok"))) {
                                    prefix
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

/// Compile td/FuzzPrelude.lean fresh via live Lean 4 into td/FuzzPrelude.olean, requiring rc=0, zero warnings, and non-empty output.
// local
// !caps: (!fs-ro !exec)
fn xaf_compile_lean_prelude(lean_bin: String, td: String) -> bool {
    let pre_lean = xaf_path_join(td, "FuzzPrelude.lean");
    let olean = xaf_path_join(td, "FuzzPrelude.olean");
    let res = sys_exec(vec![lean_bin, "-R", td, "-j", "4", "-o", olean, pre_lean], "");
    let rc = nth(0, res);
    let out = xaf_trim(nth(1, res));
    let err = xaf_trim(nth(2, res));
    if ((rc == 0) && (out.len() == 0) && (err.len() == 0)) {
        let st = sys_stat(olean);
        ((!st.is_none()) && ((!(al_truthy(&(nth(3, st))))) && (nth(0, st) > 0)))
    } else {
        None
    }
}

/// Extract one fuzz case to Lean 4 via alien-lean into td/<case-id>.lean, verifying a non-empty file was written.
// local
// !caps: (!fs !exec !try)
fn xaf_lean_extract_case(lean_tool: String, td: String, case_id: String, lp: String) -> Option<String> {
    if (!al_truthy(&(xaf_executable_p(lean_tool)))) {
        concat(case_id, " Lean oracle requested but alien-lean unavailable")
    } else {
        let lean_file = xaf_path_join(td, concat(case_id, ".lean"));
        let (ok_ex, msg_ex): (bool, String) = xaf_run_cmd(vec![lean_tool, "--file", lp, "--module", "FuzzCheck", "--out", lean_file], concat(case_id, " alien-lean"));
        if ok_ex.is_none() {
            msg_ex
        } else {
            let st = sys_stat(lean_file);
            if ((!st.is_none()) && (!(al_truthy(&(nth(3, st))))) && (nth(0, st) > 0)) {
                None
            } else {
                concat(case_id, " alien-lean produced no output file: ", lean_file)
            }
        }
    }
}

/// Build the oracle_match suffix appended after an extracted `end FuzzCheck`. Extracted model-dependent ops take an
/// arbitrary AValModel, so the interpretation is always declared; non-recursive helpers are unfolded by `simp` before
/// falling back to fully-unfolding `rfl` (avoiding exponential call-by-name `whnf` on nested `let __xg1` guards).
// local
fn xaf_lean_oracle_thm(lsrc: String, native_out: String) -> String {
    let lint = xaf_format_lean_int(native_out);
    let has_typed = xaf_contains(lsrc, "def fuzz_main_typed");
    let has_fuel = xaf_contains(lsrc, "def fuzz_main (fuel : Nat)");
    let has_case = xaf_contains(lsrc, "aCaseHit");
    let has_fhelp = xaf_contains(lsrc, "def f_help");
    let has_nested = xaf_contains(lsrc, "def nested_chk");
    let has_mixfp = xaf_contains(lsrc, "def mix_fp");
    let case_lem = if al_truthy(&(has_case)) {
        concat("-- A NaN or data-tag/int comparison against the key depends on the interpretation.\n", "private theorem aCaseHit_int (sc : FuzzCheck.AVal) (y : Int) :\n", "    FuzzCheck.aCaseHit sc [FuzzCheck.AVal.int y] =\n", "      (if FuzzCheck.aHasNaN sc || FuzzCheck.aHasDataTagIntCmp sc (FuzzCheck.AVal.int y) then\n", "         FuzzCheck.aUnmodelled \"case-opaque\" (FuzzCheck.AVal.pair sc (FuzzCheck.AVal.int y))\n", "       else FuzzCheck.aBool (FuzzCheck.aValEq sc (FuzzCheck.AVal.int y))) := by\n", "  simp [FuzzCheck.aCaseHit, FuzzCheck.aBool]\n")
    } else {
        ""
    };
    let simp_args = concat("FuzzCheck.fuzz_main", (if al_truthy(&(has_fhelp)) { ", FuzzCheck.f_help" } else { "" }), (if al_truthy(&(has_nested)) { ", FuzzCheck.nested_chk" } else { "" }), (if al_truthy(&(has_mixfp)) { ", FuzzCheck.mix_fp" } else { "" }), (if al_truthy(&(has_case)) { ", aCaseHit_int" } else { "" }));
    let unfold_dec = "(apply of_decide_eq_true; with_unfolding_all rfl)";
    let tactic = concat("by\n  first\n  | decide\n  | decide +kernel\n", "  | (simp [", simp_args, "]; first | rfl | decide | ", unfold_dec, ")\n", "  | (simp only [", simp_args, "]; first | decide | ", unfold_dec, ")\n", "  | ", unfold_dec);
    let lhs = (if al_truthy(&(has_typed)) { "FuzzCheck.fuzz_main_typed" } else { (if al_truthy(&(has_fuel)) { "FuzzCheck.fuzz_main 100" } else { "FuzzCheck.fuzz_main" }) });
    let rhs = (if al_truthy(&(has_typed)) { lint } else { concat(".int ", lint) });
    concat("\n-- Extracted model-dependent ops take the interpretation; the oracle must hold for every one.\n", "set_option linter.unusedSectionVars false\n", "variable [FuzzCheck.AValModel]\n", case_lem, "\n-- Differential fuzz oracle\n", "set_option maxHeartbeats 1000000 in\n", "set_option linter.unusedSimpArgs false in\n", "theorem oracle_match : ", lhs, " = ", rhs, " := ", tactic, "\n", "#print axioms oracle_match\n")
}

/// Header reopening FuzzCheck over the imported FuzzPrelude.olean. Section variables do not cross module boundaries,
/// so the extracted definitions re-declare the interpretation that the prelude's model-dependent ops require.
// local
fn xaf_lean_fast_header() -> String {
    concat("import FuzzPrelude\nnamespace FuzzCheck\nset_option linter.unusedVariables false\n", "set_option linter.unusedSectionVars false\nvariable [AValModel]\n")
}

/// True when both markers occur in `s` and `a` comes first (ordering checks on generated Lean text).
// local
fn xaf_before_p(s: String, a: String, b: String) -> bool {
    let i = string_find(s, a, 0);
    let j = string_find(s, b, 0);
    ((i >= 0) && (j > i))
}

/// Pin the oracle template: every extraction shape (no `case`, `case` + helper + fuel, ADT helpers, typed) declares the
/// model before any statement that needs it, unfolds non-recursive helpers via `simp` before bare full-unfolding `rfl`
/// (excluding fuel-recursive helpers), and the fast path re-declares the model.
// local
fn xaf_lean_oracle_template_self_test() -> bool {
    let var = "\nvariable [FuzzCheck.AValModel]\n";
    let unfold_dec = "(apply of_decide_eq_true; with_unfolding_all rfl)";
    let bare_unfold = concat("\n  | ", unfold_dec, "\n");
    let plain = xaf_lean_oracle_thm("def fuzz_main : AVal :=\n  (aVecRef (AVal.vec [AVal.int 1]) (AVal.int 0))\nend FuzzCheck\n", "1");
    let cased = xaf_lean_oracle_thm(concat("def f_rec (fuel : Nat) (n : AVal) : AVal := n\n", "def f_help (a : AVal) : AVal := a\n", "def fuzz_main (fuel : Nat) : AVal :=\n", "  (if aTruth (aCaseHit (AVal.int 1) [(AVal.int 1)]) then (AVal.int 2) else (AVal.int 3))\n"), "-5");
    let adt = xaf_lean_oracle_thm(concat("def eval_ft (fuel : Nat) (tr : AVal) : AVal := tr\n", "def mix_fp (p : AVal) (k : AVal) : AVal := k\n", "def nested_chk (tr : AVal) : AVal := tr\n", "def fuzz_main : AVal := (nested_chk (mix_fp (AVal.int 1) (AVal.int 2)))\n"), "189");
    let typed = xaf_lean_oracle_thm("def fuzz_main_typed : Int := 3\n", "-3");
    let fast = xaf_lean_fast_header();
    if al_truthy(&(xaf_before_p(plain, var, "theorem oracle_match : FuzzCheck.fuzz_main = .int 1 := "))) {
        if al_truthy(&(xaf_contains(plain, unfold_dec))) {
            if al_truthy(&(xaf_before_p(plain, "  | (simp [FuzzCheck.fuzz_main]; first | rfl | decide | ", bare_unfold))) {
                if al_truthy(&(xaf_contains(plain, "simp only [FuzzCheck.fuzz_main]; "))) {
                    if (!(al_truthy(&(xaf_contains(plain, "aCaseHit_int"))))) {
                        if (!(al_truthy(&(xaf_contains(plain, "of_decide_eq_true; rfl"))))) {
                            if al_truthy(&(xaf_before_p(cased, var, "private theorem aCaseHit_int"))) {
                                if al_truthy(&(xaf_before_p(cased, "private theorem aCaseHit_int", "theorem oracle_match : FuzzCheck.fuzz_main 100 = .int (-5) := "))) {
                                    if al_truthy(&(xaf_before_p(cased, "  | (simp [FuzzCheck.fuzz_main, FuzzCheck.f_help, aCaseHit_int]; first | rfl | decide | ", bare_unfold))) {
                                        if al_truthy(&(xaf_contains(cased, "simp only [FuzzCheck.fuzz_main, FuzzCheck.f_help, aCaseHit_int]; "))) {
                                            if (!(al_truthy(&(xaf_contains(cased, "f_rec"))))) {
                                                if (!(al_truthy(&(xaf_contains(cased, "of_decide_eq_true; rfl"))))) {
                                                    if al_truthy(&(xaf_before_p(adt, var, "theorem oracle_match : FuzzCheck.fuzz_main = .int 189 := "))) {
                                                        if al_truthy(&(xaf_before_p(adt, "  | (simp [FuzzCheck.fuzz_main, FuzzCheck.nested_chk, FuzzCheck.mix_fp]; first | rfl | decide | ", bare_unfold))) {
                                                            if al_truthy(&(xaf_contains(adt, "simp only [FuzzCheck.fuzz_main, FuzzCheck.nested_chk, FuzzCheck.mix_fp]; "))) {
                                                                if (!(al_truthy(&(xaf_contains(adt, "eval_ft"))))) {
                                                                    if al_truthy(&(xaf_before_p(typed, var, "theorem oracle_match : FuzzCheck.fuzz_main_typed = (-3) := "))) {
                                                                        if al_truthy(&(xaf_before_p(fast, "\nnamespace FuzzCheck\n", "\nvariable [AValModel]\n"))) {
                                                                            xaf_before_p(fast, "import FuzzPrelude\n", "\nnamespace FuzzCheck\n")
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

/// Append oracle_match proof to extracted td/<case-id>.lean and kernel-check via live Lean 4 (importing fresh td/FuzzPrelude.olean when available).
// local
// !caps: (!fs !exec !try)
fn xaf_lean_check_extracted(lean_bin: String, td: String, case_id: String, native_out: String, prelude_prefix: Option<String>, prelude_ok: bool, lean_path_env: String) -> Option<String> {
    let lean_file = xaf_path_join(td, concat(case_id, ".lean"));
    let rr = xa_try(
        (|| -> String {
            read_file(lean_file)
        })
    );
    if (!(vecp(rr) && al_eq(al_at(rr, 0), sym("ok")))) {
        concat(case_id, " failed to read extracted Lean file: ", lean_file)
    } else {
        let lsrc = al_at(rr, 1);
        let thm = xaf_lean_oracle_thm(lsrc, native_out);
        if (al_truthy(&(xaf_contains(lsrc, "sorry"))) || al_truthy(&(xaf_contains(thm, "sorry")))) {
            concat(case_id, " generated Lean file contains sorry")
        } else {
            let use_fast = if al_truthy(&(prelude_ok)) {
                if (!prelude_prefix.is_none()) {
                    if al_truthy(&(xaf_lean_path_dir_safe_p(td))) {
                        string_eq_at(lsrc, 0, prelude_prefix)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let res = if al_truthy(&(use_fast)) {
                {
                    let fast_file = xaf_path_join(td, concat(case_id, "_fast.lean"));
                    let rest = (&lsrc[prelude_prefix.len()..lsrc.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                    let fast_src = concat(xaf_lean_fast_header(), rest, thm);
                    write_file(fast_file, fast_src);
                    sys_exec(vec!["/usr/bin/env", lean_path_env, lean_bin, "-j", "2", fast_file], "")
                }
            } else {
                {
                    write_file(lean_file, concat(lsrc, thm));
                    sys_exec(vec![lean_bin, lean_file], "")
                }
            };
            let rc = nth(0, res);
            let out = nth(1, res);
            let err = nth(2, res);
            let full_out = concat(out, "\n", err);
            let bt_sorry = concat("uses ", bytes_byte(96), "sorry", bytes_byte(96));
            if ((rc < 0) || (rc >= 128)) {
                concat(case_id, " lean SIGNAL CRASH rc=", rc.to_string())
            } else if (!(rc == 0)) {
                concat(case_id, " lean oracle mismatch rc=", rc.to_string(), " expected=", native_out, " err=", xaf_trunc(err, 240), " out=", xaf_trunc(out, 240))
            } else if (al_truthy(&(xaf_contains(full_out, "sorryAx"))) ||
                al_truthy(&(xaf_contains(full_out, "uses 'sorry'"))) ||
                al_truthy(&(xaf_contains(full_out, bt_sorry)))) {
                concat(case_id, " lean oracle used sorryAx/sorry")
            } else {
                let ax_chk = xaf_verify_oracle_axioms_loop(full_out, 0, full_out.len(), None);
                if head(ax_chk).is_none() {
                    concat(case_id, " lean oracle axiom/warning check failed: ", tail(ax_chk))
                } else {
                    None
                }
            }
        }
    }
}

/// Extract a fuzz case to Lean 4 via alien-lean, append an oracle_match proof, and kernel-check it with zero sorry/warnings.
// !caps: (!fs !exec !try)
pub fn xaf_verify_lean_oracle(cfg: XafzCfg, td: String, case_id: String, lp: String, native_out: String) -> Option<String> {
    let lean_tool = cfg.get("lean");
    let lean_bin = cfg.get("lean-bin");
    if (lean_bin.is_none() || (!al_truthy(&(xaf_executable_p(lean_tool))))) {
        concat(case_id, " Lean oracle requested but lean tool/binary unavailable")
    } else {
        let e_ex = xaf_lean_extract_case(lean_tool, td, case_id, lp);
        if (!e_ex.is_none()) {
            e_ex
        } else {
            xaf_lean_check_extracted(lean_bin, td, case_id, native_out, al_map_get_or(cfg, "prelude-prefix", None), al_map_get_or(cfg, "prelude-ok", None), al_map_get_or(cfg, "lean-path-env", ""))
        }
    }
}

/// Scan a numeric field in a live IR verification summary without copying a substring.
// local
fn xaf_ir_summary_digits(out: String, pos: i64, end: i64) -> i64 {
    if (pos < end) {
        let c = al_at(out, pos);
        if ((c >= 48) && (c <= 57)) {
            xaf_ir_summary_digits(out, al_wrap((pos + 1)), end)
        } else {
            pos
        }
    } else {
        pos
    }
}

/// Require one structured PASS line, not a mention inside other output or a mixed PASS/FAIL log.
// local
fn xaf_ir_pass_summary_p(out: String, pos: i64, n: i64, seen: bool) -> bool {
    if (pos >= n) {
        seen
    } else {
        let end = xaf_find_nl(out, pos, n);
        if al_truthy(&(string_eq_at(out, pos, "IR-VERIFY FAIL"))) {
            None
        } else if al_truthy(&(string_eq_at(out, pos, "IR-VERIFY PASS ("))) {
            let start = al_wrap((pos + 16));
            let after = xaf_ir_summary_digits(out, start, end);
            if (!al_truthy(&(seen))) {
                if (after > start) {
                    if (al_wrap((after + 6)) < end) {
                        if al_truthy(&(string_eq_at(out, after, " ms): "))) {
                            xaf_ir_pass_summary_p(out, al_wrap((end + 1)), n, true)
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
            xaf_ir_pass_summary_p(out, al_wrap((end + 1)), n, seen)
        }
    }
}

/// Return true when alien-ir-verify output contains a skipped-subcheck marker (e.g. elf_vs_gas=SKIPPED or [SKIP]).
// local
fn xaf_ir_output_has_skip_p(out: String, err: String) -> bool {
    al_or(
        xaf_contains(out, "SKIPPED"),
        || al_or(xaf_contains(out, "[SKIP]"), || xaf_contains(err, "[SKIP]"))
    )
}

/// Check statement boundaries, duplicate summaries, malformed durations, and skip detection in the IR result parser.
// local
fn xaf_ir_summary_self_test() -> bool {
    let pass = "IR-VERIFY PASS (10 ms): verified";
    let pass_skip = "IR-VERIFY PASS (10 ms): sizes=10 elf_vs_gas=SKIPPED(as not found)";
    let mixed = concat(pass, "\nIR-VERIFY FAIL (12 ms): failed\n");
    let duplicate = concat(pass, "\n", pass, "\n");
    let mention = concat("warning: expected ", pass);
    let malformed = "IR-VERIFY PASS ( ms): verified";
    if al_truthy(&(xaf_ir_pass_summary_p(pass, 0, pass.len(), None))) {
        if (!(al_truthy(&(xaf_ir_pass_summary_p(mixed, 0, mixed.len(), None))))) {
            if (!(al_truthy(&(xaf_ir_pass_summary_p(duplicate, 0, duplicate.len(), None))))) {
                if (!(al_truthy(&(xaf_ir_pass_summary_p(mention, 0, mention.len(), None))))) {
                    if (!(al_truthy(&(xaf_ir_pass_summary_p(malformed, 0, malformed.len(), None))))) {
                        if (!(al_truthy(&(xaf_ir_output_has_skip_p(pass, ""))))) {
                            if al_truthy(&(xaf_ir_output_has_skip_p(pass_skip, ""))) {
                                if al_truthy(&(xaf_ir_output_has_skip_p("[SKIP] encoder: as not found\n", ""))) {
                                    if (xaf_parse_uint("1152921504606846975") == 1152921504606846975) {
                                        if xaf_parse_uint("1152921504606846976").is_none() {
                                            if xaf_parse_uint("9999999999999999999999999999").is_none() {
                                                {
                                                    let (bok, _bm, _bt, _berr) = xaf_parse_batch_out_loop("BATCH_OK 9999999999999999999999999999 0\n", 0, 40, 1, 0, HashMap::new(), None, 0);
                                                    bok.is_none()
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

/// Run the live alien-ir-verify CFG verifier under a timeout, requiring an IR-VERIFY PASS marker and returning (values err ir-skip-count).
// local
// !caps: !exec
fn xaf_verify_ir_case_ex(cfg: XafzCfg, case_id: String, lp: String) -> (Option<String>, i64) {
    if (!al_truthy(&(cfg.get("ir-verify")))) {
        (None, 0)
    } else {
        let ir_ver = cfg.get("ir-verifier");
        let comp = cfg.get("compiler");
        let res = sys_exec(vec!["timeout", "-k", "5", "120", ir_ver, "--compiler", comp, "--file", lp], "");
        let rc = nth(0, res);
        let out = nth(1, res);
        let err = nth(2, res);
        if (rc == 124) {
            (concat(case_id, " alien-ir-verify TIMEOUT (120s) out=", xaf_trunc(out, 320), " err=", xaf_trunc(err, 320)), 0)
        } else if ((rc < 0) || (rc >= 128)) {
            (concat(case_id, " alien-ir-verify SIGNAL CRASH rc=", rc.to_string(), " out=", xaf_trunc(out, 320), " err=", xaf_trunc(err, 320)), 0)
        } else if (!(rc == 0)) {
            (concat(case_id, " alien-ir-verify FAILED rc=", rc.to_string(), " out=", xaf_trunc(out, 320), " err=", xaf_trunc(err, 320)), 0)
        } else if (!(al_truthy(&(xaf_ir_pass_summary_p(out, 0, out.len(), None))))) {
            (concat(case_id, " alien-ir-verify missing or invalid IR-VERIFY PASS summary", " out=", xaf_trunc(out, 320), " err=", xaf_trunc(err, 320)), 0)
        } else {
            (None, (if al_truthy(&(xaf_ir_output_has_skip_p(out, err))) { 1 } else { 0 }))
        }
    }
}

/// Emit AIR-H via the compiler and cross-check fuzz-main execution under alien-air-eval --check-facts.
// !caps: (!fs !exec !try)
pub fn xaf_verify_air_eval_case(cfg: XafzCfg, td: String, case_id: String, lp: String, expected: String) -> Option<String> {
    let comp = cfg.get("compiler");
    let air_bin = cfg.get("air-eval");
    let air_lp = xaf_path_join(td, concat(case_id, ".air"));
    if (!al_truthy(&(xaf_executable_p(air_bin)))) {
        concat(case_id, " alien-air-eval binary not executable: ", air_bin)
    } else {
        let (ok_em, out_em) = xaf_run_cmd(vec![
    comp,
    "--call",
    "xa-emit-air-text",
    "--aln-file-arg",
    lp,
    "--args",
    "(\"all\" nil nil)",
    "--raw"
], concat(case_id, " emit-air"));
        if ok_em.is_none() {
            out_em
        } else {
            write_file(air_lp, out_em);
            let (ok_ev, out_ev) = xaf_run_cmd(vec![air_bin, "--check-facts", "--file", air_lp, "--call", "fuzz-main"], concat(case_id, " alien-air-eval"));
            if ok_ev.is_none() {
                out_ev
            } else if (xaf_trim(out_ev) == expected) {
                None
            } else {
                concat(case_id, " air-eval mismatch: O1=", expected, " AIR=", xaf_trim(out_ev))
            }
        }
    }
}

/// Tail-recursively build a list of k copies of "t" for exact adversarial expected-output construction.
pub fn xaf_make_t_tokens(k: i64, acc: XafzStrList) -> XafzStrList {
    if (k <= 0) {
        acc
    } else {
        xaf_make_t_tokens(al_wrap((k - 1)), cons("t", acc))
    }
}

/// Construct the exact expected formatted output string "(t t ... t)" for n adversarial checks.
pub fn xaf_make_t_list_str(n: i64) -> String {
    concat("(", string_join(xaf_make_t_tokens(n, None), " "), ")")
}

/// Return the last element of a non-empty list tail-recursively.
pub fn xaf_last_elem(xs: Vec<Val>) -> Val {
    if tail(xs).is_none() {
        head(xs)
    } else {
        xaf_last_elem(tail(xs))
    }
}

/// Locate the top-level (def fuzz-main ...) form inside parsed Alien source forms.
pub fn xaf_find_fuzz_main(forms: Vec<Val>) -> Val {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) &&
        al_eq(head(head(forms)), sym("def")) &&
        pairp(tail(head(forms))) &&
        al_eq(head(tail(head(forms))), sym("fuzz-main"))) {
        head(forms)
    } else {
        xaf_find_fuzz_main(tail(forms))
    }
}

/// Parse an adversarial case source to derive its exact expected "(t ... t)" output matching the fuzz-main check count.
pub fn xaf_adv_expected_output(src: String) -> XafzOkStr {
    let forms = parse_lisp(src);
    let fdef = xaf_find_fuzz_main(forms);
    if (fdef.is_none() || (!pairp(tail(fdef)))) {
        cons(None, "adv case missing (def fuzz-main ...)")
    } else {
        let body = xaf_last_elem(fdef);
        if (pairp(body) && al_eq(head(body), sym("list"))) {
            let n = xaf_list_len(tail(body));
            if (n > 0) {
                cons(true, xaf_make_t_list_str(n))
            } else {
                cons(None, "adv case fuzz-main check list is empty")
            }
        } else {
            cons(None, "adv case fuzz-main body is not a (list ...) of checks")
        }
    }
}

/// Compile a case at -O1 (C-O1) and -O2 (C-O2), then run -O1, -O2 and -O2 under GC64K, returning
/// (values err-or-nil o1-out o2-out gc64k-out) with trimmed outputs; the first failing step's diagnostic wins.
// local
// !caps: !exec
fn xaf_m_build_run3(cfg: XafzCfg, td: String, case_id: String, lp: String, c_o1: String, c_o2: String) -> (Option<String>, String, String, String) {
    let comp = cfg.get("compiler");
    let bp1 = xaf_path_join(td, concat(case_id, "_o1"));
    let bp2 = xaf_path_join(td, concat(case_id, "_o2"));
    let (ok_c1, m_c1) = xaf_run_cmd(vec![comp, "--call", c_o1, "--aln-file-arg", lp, "--out-elf", bp1], concat(case_id, " compile -O1"));
    if ok_c1.is_none() {
        (m_c1, "", "", "")
    } else {
        let (ok_c2, m_c2) = xaf_run_cmd(vec![comp, "--call", c_o2, "--aln-file-arg", lp, "--out-elf", bp2], concat(case_id, " compile -O2"));
        if ok_c2.is_none() {
            (m_c2, "", "", "")
        } else {
            let (ok1, out1) = xaf_run_cmd(vec![bp1, "--call", "fuzz-main"], concat(case_id, " run -O1"));
            if ok1.is_none() {
                (out1, "", "", "")
            } else {
                let (ok2, out2) = xaf_run_cmd(vec![bp2, "--call", "fuzz-main"], concat(case_id, " run -O2"));
                if ok2.is_none() {
                    (out2, "", "", "")
                } else {
                    let (okg, outg) = xaf_run_cmd(vec![bp2, "--gc-size", "65536", "--call", "fuzz-main"], concat(case_id, " run GC64K"));
                    if okg.is_none() {
                        (outg, "", "", "")
                    } else {
                        (None, xaf_trim(out1), xaf_trim(out2), xaf_trim(outg))
                    }
                }
            }
        }
    }
}

/// Cross-check a case against WANT through alien-opt + -O2 (C-O2) and then alien-eval, returning nil or the
/// first diagnostic; OPT-PFX and EVAL-PFX label a mismatch (e.g. " OPT-O2 mismatch: O1=").
// local
// !caps: (!fs-ro !exec !try)
fn xaf_m_opt_eval_check(cfg: XafzCfg, td: String, case_id: String, lp: String, c_o2: String, want: String, opt_pfx: String, eval_pfx: String) -> Option<String> {
    let comp = cfg.get("compiler");
    let eval_bin = cfg.get("eval");
    let opt_bin = cfg.get("opt");
    let lp_opt = xaf_path_join(td, concat(case_id, "_opt.aln"));
    let bp_opt = xaf_path_join(td, concat(case_id, "_opt_o2"));
    let e_opt = if (!al_truthy(&(xaf_executable_p(opt_bin)))) {
        concat(case_id, " alien-opt binary not executable: ", opt_bin)
    } else {
        {
            let (oko, mo) = xaf_run_cmd(vec![opt_bin, "--file", lp, "--out", lp_opt], concat(case_id, " alien-opt"));
            if oko.is_none() {
                mo
            } else {
                let (okco, mco) = xaf_run_cmd(vec![comp, "--call", c_o2, "--aln-file-arg", lp_opt, "--out-elf", bp_opt], concat(case_id, " compile opt-O2"));
                if okco.is_none() {
                    mco
                } else {
                    let (okro, outo) = xaf_run_cmd(vec![bp_opt, "--call", "fuzz-main"], concat(case_id, " run opt-O2"));
                    if okro.is_none() {
                        outo
                    } else if (xaf_trim(outo) == want) {
                        None
                    } else {
                        concat(case_id, opt_pfx, want, " OPT=", xaf_trim(outo))
                    }
                }
            }
        }
    };
    if (!e_opt.is_none()) {
        e_opt
    } else if (!al_truthy(&(xaf_executable_p(eval_bin)))) {
        concat(case_id, " alien-eval binary not executable: ", eval_bin)
    } else {
        let (okev, outev) = xaf_run_cmd(vec![eval_bin, "--eval-file", lp, "--call", "fuzz-main"], concat(case_id, " alien-eval"));
        if okev.is_none() {
            outev
        } else if (xaf_trim(outev) == want) {
            None
        } else {
            concat(case_id, eval_pfx, want, " EVAL=", xaf_trim(outev))
        }
    }
}

/// Compile and execute an adversarial !try case across -O1, -O2, GC64K, alien-opt + -O2, alien-eval, and IR verify, returning (values err ir-skips).
// local
// !caps: (!fs !exec !try)
fn xaf_verify_adv_case_ex(cfg: XafzCfg, td: String, case_id: String, lp: String, src: String) -> (Option<String>, i64) {
    let exp_res = xaf_adv_expected_output(src);
    if head(exp_res).is_none() {
        (concat(case_id, " ", tail(exp_res)), 0)
    } else {
        let exp = tail(exp_res);
        let c_o2 = "xa-compile-air-m4b-elf-o2";
        let (err, s1, s2, sg) = xaf_m_build_run3(cfg, td, case_id, lp, "xa-compile-air-m4b-elf-packed", c_o2);
        if (!err.is_none()) {
            (err, 0)
        } else if (!(s1 == exp)) {
            (concat(case_id, " adv -O1 oracle mismatch: expected=", exp, " got=", s1), 0)
        } else if (!(s2 == exp)) {
            (concat(case_id, " adv -O2 oracle mismatch: expected=", exp, " got=", s2), 0)
        } else if (!(sg == exp)) {
            (concat(case_id, " adv GC64K oracle mismatch: expected=", exp, " got=", sg), 0)
        } else {
            let e_oe = xaf_m_opt_eval_check(cfg, td, case_id, lp, c_o2, exp, " adv OPT-O2 mismatch: expected=", " adv eval mismatch: expected=");
            if (!e_oe.is_none()) {
                (e_oe, 0)
            } else {
                xaf_verify_ir_case_ex(cfg, case_id, lp)
            }
        }
    }
}

/// Run the full differential pipeline on a pure case, returning (values err-or-nil deferred-lean-out ir-skips).
/// When defer-lean is set in cfg, runs alien-lean extraction now and returns s1 so live Lean 4 runs in Wave 2 against FuzzPrelude.olean.
// local
// !caps: (!fs !exec !try)
fn xaf_verify_pure_case_ex(cfg: XafzCfg, td: String, case_id: String, mode: i64, lp: String) -> (Option<String>, String, i64) {
    let c_o1 = (if (mode == 5) { "xa-compile-air-m4b-elf-contracts" } else { "xa-compile-air-m4b-elf-packed" });
    let c_o2 = (if (mode == 5) { "xa-compile-air-m4b-elf-contracts-o2" } else { "xa-compile-air-m4b-elf-o2" });
    let (err, s1, s2, sg) = xaf_m_build_run3(cfg, td, case_id, lp, c_o1, c_o2);
    if (!err.is_none()) {
        (err, "", 0)
    } else if (!(s1 == s2)) {
        (concat(case_id, " -O1 vs -O2 mismatch: O1=", s1, " O2=", s2), "", 0)
    } else if (!(s1 == sg)) {
        (concat(case_id, " -O2 vs GC64K mismatch: O2=", s2, " GC=", sg), "", 0)
    } else {
        let e_oe = xaf_m_opt_eval_check(cfg, td, case_id, lp, c_o2, s1, " OPT-O2 mismatch: O1=", " eval mismatch: O1=");
        if (!e_oe.is_none()) {
            (e_oe, "", 0)
        } else {
            let e_air = if ((mode == 0) || (mode == 1)) {
                xaf_verify_air_eval_case(cfg, td, case_id, lp, s1)
            } else {
                None
            };
            if (!e_air.is_none()) {
                (e_air, "", 0)
            } else {
                let (e_ir, ir_sk): (Option<String>, i64) = xaf_verify_ir_case_ex(cfg, case_id, lp);
                if (!e_ir.is_none()) {
                    (e_ir, "", ir_sk)
                } else if (al_truthy(&(cfg.get("lean-oracle"))) && ((mode == 0) || (mode == 1))) {
                    if al_truthy(&(al_map_get_or(cfg, "defer-lean", None))) {
                        let e_ex = xaf_lean_extract_case(cfg.get("lean"), td, case_id, lp);
                        if (!e_ex.is_none()) {
                            (e_ex, "", ir_sk)
                        } else {
                            (None, s1, ir_sk)
                        }
                    } else {
                        (xaf_verify_lean_oracle(cfg, td, case_id, lp, s1), "", ir_sk)
                    }
                } else {
                    (None, "", ir_sk)
                }
            }
        }
    }
}

/// Run the full differential pipeline on a pure case: -O1, -O2, GC64K, alien-opt + -O2, alien-eval, AIR-eval (modes 0/1), IR verify, and Lean 4 oracle.
// !caps: (!fs !exec !try)
pub fn xaf_verify_pure_case(cfg: XafzCfg, td: String, case_id: String, mode: i64, lp: String) -> Option<String> {
    let (err, _lo, _sk): (Option<String>, String, i64) = xaf_verify_pure_case_ex(cfg, td, case_id, mode, lp);
    err
}

/// Materialize a fuzz case source file and dispatch to adversarial or pure verification, returning (values err-or-nil deferred-lean-out ir-skips).
// local
// !caps: (!fs !exec !try)
fn xaf_run_case_ex(cfg: XafzCfg, td: String, case_id: String, mode: i64, src: String) -> (Option<String>, String, i64) {
    let lp = xaf_path_join(td, concat(case_id, ".aln"));
    write_file(lp, src);
    if (mode == 3) {
        let (err, ir_sk): (Option<String>, i64) = xaf_verify_adv_case_ex(cfg, td, case_id, lp, src);
        (err, "", ir_sk)
    } else {
        xaf_verify_pure_case_ex(cfg, td, case_id, mode, lp)
    }
}

/// Advance the (lean ir air) oracle tallies for one case: AIR-eval (and Lean when wanted) cover only the
/// integer/ADT generator modes 0 and 1, IR verification covers every case when enabled.
// local
fn xaf_m_bump_counts(want_lean: Val, want_ir: Val, mode: i64, lean_cnt: i64, ir_cnt: i64, air_cnt: i64) -> (i64, i64, i64) {
    let heavy = ((mode == 0) || (mode == 1));
    (if (al_truthy(&(want_lean)) && al_truthy(&(heavy))) {
        al_wrap((lean_cnt + 1))
    } else {
        lean_cnt
    }, (if al_truthy(&(want_ir)) { al_wrap((ir_cnt + 1)) } else { ir_cnt }), (if al_truthy(&(heavy)) { al_wrap((air_cnt + 1)) } else { air_cnt }))
}

/// Sequentially execute curated --self-test cases, stopping on the first mismatch while tallying Lean, IR, AIR-eval, and IR-skip counts.
// !caps: (!fs !exec !try)
pub fn xaf_run_curated_loop(cfg: XafzCfg, td: String, cases: XafzCuratedList, lean_cnt: i64, ir_cnt: i64, air_cnt: i64, ir_sk_cnt: i64) -> (Option<String>, i64, i64, i64, i64) {
    if cases.is_none() {
        (None, lean_cnt, ir_cnt, air_cnt, ir_sk_cnt)
    } else {
        let c = head(cases);
        let mode = al_at(c, 0);
        let cname = al_at(c, 1);
        let src = al_at(c, 2);
        let (err, _lo, ir_sk): (Option<String>, String, i64) = xaf_run_case_ex(cfg, td, cname, mode, src);
        if (!err.is_none()) {
            (err, lean_cnt, ir_cnt, air_cnt, al_wrap((ir_sk_cnt + ir_sk)))
        } else {
            let (nlean, nir, nair) = xaf_m_bump_counts(al_map_get_or(cfg, "lean-oracle", None), al_map_get_or(cfg, "ir-verify", None), mode, lean_cnt, ir_cnt, air_cnt);
            xaf_run_curated_loop(cfg, td, tail(cases), nlean, nir, nair, al_wrap((ir_sk_cnt + ir_sk)))
        }
    }
}

/// Dispatch a PRNG seed and generator mode (0..5 default, 6 opt-in t18a) to the corresponding fuzz program synthesizer.
pub fn xaf_gen_by_mode(seed: i64, mode: i64) -> (i64, String) {
    match mode {
        0 => {
            xaf_gen_int_prog(seed)
        }
        1 => {
            xaf_gen_adt_prog(seed)
        }
        2 => {
            xaf_gen_o2_stress_prog(seed)
        }
        3 => {
            xaf_gen_adv_prog(seed)
        }
        4 => {
            xaf_gen_jit_stress_prog(seed)
        }
        6 => {
            xaf_gen_t18a_prog(seed)
        }
        _ => {
            xaf_gen_wave2_prog(seed)
        }
    }
}

/// Sequentially synthesize and differentially verify random fuzz cases cycling across all 6 generator modes.
// !caps: (!fs !exec !try)
pub fn xaf_run_fuzz_loop(cfg: XafzCfg, td: String, i: i64, total: i64, seed: i64, lean_cnt: i64, ir_cnt: i64, air_cnt: i64, ir_sk_cnt: i64) -> (Option<String>, i64, i64, i64, i64, i64) {
    if (i >= total) {
        (None, lean_cnt, ir_cnt, air_cnt, seed, ir_sk_cnt)
    } else {
        let mode = al_mod(i, 6);
        let cid = concat("fuzz_", i.to_string());
        let (s2, src): (i64, String) = xaf_gen_by_mode(seed, mode);
        let (err, _lo, ir_sk): (Option<String>, String, i64) = xaf_run_case_ex(cfg, td, cid, mode, src);
        if (!err.is_none()) {
            (err, lean_cnt, ir_cnt, air_cnt, s2, al_wrap((ir_sk_cnt + ir_sk)))
        } else {
            let (nlean, nir, nair) = xaf_m_bump_counts(al_map_get_or(cfg, "lean-oracle", None), al_map_get_or(cfg, "ir-verify", None), mode, lean_cnt, ir_cnt, air_cnt);
            xaf_run_fuzz_loop(cfg, td, al_wrap((i + 1)), total, s2, nlean, nir, nair, al_wrap((ir_sk_cnt + ir_sk)))
        }
    }
}

/// Deterministic sampling predicate selecting 25% of JIT-batch cases evenly across all 4 generator modes for Tier-2 seccomp-bpf.
pub fn xaf_jit_t2_sample_p(idx: i64) -> bool {
    (al_mod(idx, 4) == al_mod((idx >> 2), 4))
}

/// Dispatch a JIT-batch generator mode (0,1,2,4) to a pure synthesizer safe for in-process JIT sandboxing.
pub fn xaf_gen_jit_batch_by_mode(seed: i64, mode: i64) -> (i64, String) {
    match mode {
        0 => {
            xaf_gen_int_prog(seed)
        }
        1 => {
            xaf_gen_adt_prog(seed)
        }
        2 => {
            xaf_gen_o2_stress_prog_ex(seed, true)
        }
        _ => {
            xaf_gen_jit_stress_prog(seed)
        }
    }
}

/// Synthesize all JIT-batch cases into one S-expression table while retaining every case for batched alien-eval and sampled cases for GC64K Tier-2 seccomp-bpf.
pub fn xaf_gen_jit_batch_loop(i: i64, n: i64, seed: i64, acc_lines: XafzStrList, eval_cases: XafzEvalCaseList, t2_cases: XafzEvalCaseList) -> (i64, String, XafzEvalCaseList, XafzEvalCaseList) {
    if (i >= n) {
        (seed, string_join(reverse(acc_lines), "\n"), reverse(eval_cases), reverse(t2_cases))
    } else {
        let mode = xaf_nth_list_or(vec![0, 1, 2, 4], al_mod(i, 4), 0);
        let (s2, src) = xaf_gen_jit_batch_by_mode(seed, mode);
        let datum = concat("(", i.to_string(), " ", format_sexp(src), " (", src, "))");
        let ent = cons(i, src);
        let nevs = cons(ent, eval_cases);
        let nt2s = (if al_truthy(&(xaf_jit_t2_sample_p(i))) { cons(ent, t2_cases) } else { t2_cases });
        xaf_gen_jit_batch_loop(al_wrap((i + 1)), n, s2, cons(datum, acc_lines), nevs, nt2s)
    }
}

/// Return the Alien driver source executed inside --jit-aln for Tier-1 + Tier-2 normal runs and GC64K Tier-1 runs.
pub fn xaf_jit_batch_driver_src() -> String {
    string_join(
        vec![
            "(def xaf-jb-ok-p (r)",
            "  (and (vecp r) (and (fx>= (len r) 2) (eq (at r 0) 'ok))))",
            "(def xaf-jb-loop (cases idx total t2-cnt run-t2) (!io !jit)",
            "  (if (null cases)",
            "    (progn",
            "      (print (cat \"BATCH_OK \" (str total) \" \" (str t2-cnt)))",
            "      0)",
            "    (let* ((ent (car cases))",
            "           (cid (nth 0 ent))",
            "           (src-str (nth 1 ent))",
            "           (forms (nth 2 ent))",
            "           (r1 (xa-jit-sandbox forms \"fuzz-main\" nil \"none\" 16777216 500000)))",
            "      (if (not (xaf-jb-ok-p r1))",
            "        (progn",
            "          (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier1 JIT failed: \" (format-sexp r1)))",
            "          1)",
            "        (let ((s1 (format-sexp (at r1 1)))",
            "              (do-t2 (and run-t2 (fx= (fxmod cid 4) (fxmod (fxshr cid 2) 4)))))",
            "          (if (not do-t2)",
            "            (progn",
            "              (print (cat \"CASE \" (str cid) \" \" s1))",
            "              (xaf-jb-loop (cdr cases) (fx+ idx 1) (fx+ total 1) t2-cnt run-t2))",
            "            (let ((r2 (xa-jit-sandbox-isolated src-str \"fuzz-main\" nil \"none\" 16777216 500000 5000)))",
            "              (if (not (xaf-jb-ok-p r2))",
            "                (progn",
            "                  (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier2 seccomp JIT failed: \" (format-sexp r2)))",
            "                  1)",
            "                (let ((s2 (format-sexp (at r2 1))))",
            "                  (if (not (equal s1 s2))",
            "                    (progn",
            "                      (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier1 vs Tier2 seccomp mismatch: T1=\" s1 \" T2=\" s2))",
            "                      1)",
            "                    (progn",
            "                      (print (cat \"CASE \" (str cid) \" \" s1))",
            "                      (xaf-jb-loop (cdr cases) (fx+ idx 1) (fx+ total 1) (fx+ t2-cnt 1) run-t2))))))))))))",
            "(def xaf-jit-batch-run (cases) (!io !jit)",
            "  (xaf-jb-loop cases 0 0 0 t))",
            "(def xaf-jit-batch-run-t1 (cases) (!io !jit)",
            "  (xaf-jb-loop cases 0 0 0 nil))"
        ],
        "\n"
    )
}

/// Parse CASE, BATCH_OK, and BATCH_ERR lines from the JIT batch driver and verify exact case and Tier-2 counts.
pub fn xaf_parse_batch_out_loop(text: String, i: i64, n: i64, exp_n: i64, exp_t2: i64, res_map: XafzStrMap, ok_p: bool, t2_cnt: i64) -> (bool, XafzStrMap, i64, Option<String>) {
    if (i >= n) {
        if (al_truthy(&(ok_p)) && (res_map.len() == exp_n)) {
            (true, res_map, t2_cnt, None)
        } else {
            (None, res_map, t2_cnt, concat("jit-batch incomplete output: parsed=", res_map.len().to_string(), " expected=", exp_n.to_string()))
        }
    } else {
        let nl = xaf_find_nl(text, i, n);
        let line = xaf_trim((&text[i..nl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let ln = line.len();
        let nxt = (if (nl < n) { al_wrap((nl + 1)) } else { n });
        if ((ln >= 10) &&
            ((&line[0..10] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "BATCH_ERR ")) {
            (None, res_map, t2_cnt, (&line[10..ln] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else if ((ln >= 5) &&
            ((&line[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "CASE ")) {
            let sp = string_find(line, " ", 5);
            if (sp <= 5) {
                (None, res_map, t2_cnt, concat("malformed CASE line: ", xaf_trunc(line, 160)))
            } else {
                let cid_s = (&line[5..sp] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let val_s = xaf_trim((&line[al_wrap((sp + 1))..ln] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                xaf_parse_batch_out_loop(text, nxt, n, exp_n, exp_t2, map_put(res_map, cid_s, val_s), ok_p, t2_cnt)
            }
        } else if ((ln >= 9) &&
            ((&line[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "BATCH_OK ")) {
            let sp = string_find(line, " ", 9);
            if (sp <= 9) {
                (None, res_map, t2_cnt, concat("malformed BATCH_OK line: ", xaf_trunc(line, 160)))
            } else {
                let cnt_n = xaf_parse_uint((&line[9..sp] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let t2_n = xaf_parse_uint(xaf_trim((&line[al_wrap((sp + 1))..ln] /* approximate: byte-string sub, panics off a UTF-8 boundary */)));
                if (cnt_n.is_none() || t2_n.is_none() || (!((cnt_n == exp_n) && (t2_n == exp_t2)))) {
                    (None, res_map, t2_cnt, concat("unexpected BATCH_OK counts: ", xaf_trunc(line, 160)))
                } else {
                    xaf_parse_batch_out_loop(text, nxt, n, exp_n, exp_t2, res_map, true, t2_n)
                }
            }
        } else {
            xaf_parse_batch_out_loop(text, nxt, n, exp_n, exp_t2, res_map, ok_p, t2_cnt)
        }
    }
}

/// Compare two JIT result maps for every case index 0..n-1, returning nil on exact parity or the first mismatch diagnostic.
pub fn xaf_diff_res_maps(m1: XafzStrMap, m2: XafzStrMap, i: i64, n: i64, label: String) -> Option<String> {
    if (i >= n) {
        None
    } else {
        let k = i.to_string();
        let v1 = al_map_get_or(m1, k, "");
        let v2 = al_map_get_or(m2, k, "");
        if (!m1.contains_key(k)) {
            concat("jit_batch_", k, " missing from Run 1 map")
        } else if (!m2.contains_key(k)) {
            concat("jit_batch_", k, " missing from ", label, " map")
        } else if (!(v1 == v2)) {
            concat("jit_batch_", k, " Run 1 vs ", label, " mismatch: NORM=", v1, " ", label, "=", v2)
        } else {
            xaf_diff_res_maps(m1, m2, al_wrap((i + 1)), n, label)
        }
    }
}

/// Emit bytes 0..I of N in little-endian order, consing from the most significant byte down.
// local
fn xaf_m_wire_le(n: i64, i: i64, acc: XafzStrList) -> String {
    if (i < 0) {
        bytes_concat(acc)
    } else {
        xaf_m_wire_le(n, al_wrap((i - 1)), cons(bytes_byte(((n >> (al_wrap((i * 8)) & 63)) & 255)), acc))
    }
}

/// Encode a 32-bit unsigned little-endian integer into 4 wire bytes for --sandbox-worker IPC.
pub fn xaf_wire_u32(n: i64) -> String {
    xaf_m_wire_le(n, 3, None)
}

/// Encode a signed 64-bit little-endian fixnum value into 8 wire bytes for --sandbox-worker IPC.
pub fn xaf_wire_i64(n: i64) -> String {
    xaf_m_wire_le(n, 7, None)
}

/// Encode a string in rt_msg_encode wire format (tag 3 + u32 length + raw bytes).
pub fn xaf_wire_str(s: String) -> String {
    bytes_concat(vec![bytes_byte(3), xaf_wire_u32(s.len()), s])
}

/// Encode a fixnum in rt_msg_encode wire format (tag 1 + i64 LE).
pub fn xaf_wire_fix(n: i64) -> String {
    bytes_concat(vec![bytes_byte(1), xaf_wire_i64(n)])
}

/// Decode a 32-bit unsigned little-endian integer from raw wire bytes at off.
pub fn xaf_wire_dec_u32(s: String, off: i64) -> i64 {
    (al_at(s, off) | (al_wrap((al_at(s, al_wrap((off + 1))) << 8)) | (al_wrap((al_at(s, al_wrap((off + 2))) << 16)) | al_wrap((al_at(s, al_wrap((off + 3))) << 24)))))
}

/// Build a length-prefixed --sandbox-worker request frame running (format-sexp (fuzz-main)) under seccomp-bpf.
pub fn xaf_wire_sbw_req(src: String) -> String {
    let src2 = concat(src, "\n(def __xaf-t2-str () (format-sexp (fuzz-main)))");
    let payload = bytes_concat(
        vec![
            bytes_byte(6),
            xaf_wire_u32(5),
            xaf_wire_str(src2),
            xaf_wire_str("__xaf-t2-str"),
            bytes_byte(0),
            xaf_wire_fix(16777216),
            xaf_wire_fix(500000)
        ]
    );
    bytes_concat(vec![xaf_wire_u32(payload.len()), payload])
}

/// Strictly decode a length-prefixed --sandbox-worker #(sym str) reply frame into (t . (sym-str . val-str)) or (nil . err).
pub fn xaf_wire_dec_sbw_reply(raw: String) -> XafzOkAny {
    let rlen = raw.len();
    if (rlen < 15) {
        cons(None, concat("truncated sandbox-worker reply bytes=", rlen.to_string()))
    } else {
        let plen = xaf_wire_dec_u32(raw, 0);
        if (!(rlen == al_wrap((4 + plen)))) {
            cons(
                None,
                concat("sandbox-worker reply length mismatch header=", plen.to_string(), " actual=", (al_wrap((rlen - 4))).to_string())
            )
        } else if (!(al_at(raw, 4) == 6)) {
            cons(None, concat("sandbox-worker reply expected vec tag 6, got ", (al_at(raw, 4)).to_string()))
        } else if (!(xaf_wire_dec_u32(raw, 5) == 2)) {
            cons(
                None,
                concat("sandbox-worker reply expected vec len 2, got ", (xaf_wire_dec_u32(raw, 5)).to_string())
            )
        } else if (!(al_at(raw, 9) == 4)) {
            cons(None, concat("sandbox-worker reply expected sym tag 4, got ", (al_at(raw, 9)).to_string()))
        } else {
            let s0len = xaf_wire_dec_u32(raw, 10);
            let p1 = al_wrap((14 + s0len));
            if ((s0len < 0) || (al_wrap((p1 + 5)) > rlen)) {
                cons(None, "sandbox-worker reply symbol length out of bounds")
            } else {
                let sym_s = (&raw[14..p1] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                if (!(al_at(raw, p1) == 3)) {
                    cons(None, concat("sandbox-worker reply expected str tag 3, got ", (al_at(raw, p1)).to_string()))
                } else {
                    let s1len = xaf_wire_dec_u32(raw, al_wrap((p1 + 1)));
                    let p2 = al_wrap((p1 + 5));
                    if ((s1len < 0) || (!(al_wrap((p2 + s1len)) == rlen))) {
                        cons(None, "sandbox-worker reply string length mismatch")
                    } else {
                        cons(
                            true,
                            cons(sym_s, (&raw[p2..rlen] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                        )
                    }
                }
            }
        }
    }
}

/// Run every sampled Tier-2 case directly under comp --sandbox-worker --gc-size 65536 and assert exact parity with Run 1.
// !caps: !exec
pub fn xaf_verify_jit_t2_gc64k_loop(comp: String, t2_cases: XafzEvalCaseList, res_map: XafzStrMap, checked: i64) -> (Option<String>, i64) {
    if t2_cases.is_none() {
        (None, checked)
    } else {
        let ent = head(t2_cases);
        let cid_s = head(ent).to_string();
        let src = tail(ent);
        let frame = xaf_wire_sbw_req(src);
        let res = sys_exec(vec![comp, "--sandbox-worker", "--gc-size", "65536"], frame);
        let rc = nth(0, res);
        let out = nth(1, res);
        let err = nth(2, res);
        if ((rc < 0) || (rc >= 128)) {
            (concat("jit_batch_", cid_s, " Tier2 GC64K seccomp SIGNAL CRASH rc=", rc.to_string(), " err=", xaf_trunc(err, 160)), checked)
        } else if (!(rc == 0)) {
            (concat("jit_batch_", cid_s, " Tier2 GC64K seccomp failed rc=", rc.to_string(), " err=", xaf_trunc(err, 160)), checked)
        } else {
            let dec = xaf_wire_dec_sbw_reply(out);
            if head(dec).is_none() {
                (concat("jit_batch_", cid_s, " Tier2 GC64K seccomp bad reply: ", tail(dec)), checked)
            } else {
                let sym_s = head(tail(dec));
                let val_s = tail(tail(dec));
                let exp = al_map_get_or(res_map, cid_s, "");
                if (sym_s == "err") {
                    (concat("jit_batch_", cid_s, " Tier2 GC64K seccomp error: ", val_s), checked)
                } else if (!(sym_s == "ok")) {
                    (concat("jit_batch_", cid_s, " Tier2 GC64K seccomp unexpected tag: ", sym_s), checked)
                } else if (!(val_s == exp)) {
                    (concat("jit_batch_", cid_s, " Tier1 vs Tier2 GC64K seccomp mismatch: T1=", exp, " T2_GC64K=", val_s), checked)
                } else {
                    xaf_verify_jit_t2_gc64k_loop(comp, tail(t2_cases), res_map, al_wrap((checked + 1)))
                }
            }
        }
    }
}

/// Split up to k elements off the front of a JIT-batch case list for chunked alien-eval verification.
pub fn xaf_take_chunk(xs: XafzEvalCaseList, k: i64, acc: XafzEvalCaseList) -> (XafzEvalCaseList, XafzEvalCaseList) {
    if (xs.is_none() || (k <= 0)) {
        (reverse(acc), xs)
    } else {
        xaf_take_chunk(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))
    }
}

/// Build one module-isolated Alien source file evaluating a chunk of JIT-batch cases inside alien-eval without name/builtin collisions.
pub fn xaf_build_eval_chunk_src(chunk: XafzEvalCaseList, mod_lines: XafzStrList, call_lines: XafzStrList, cnt: i64) -> String {
    if chunk.is_none() {
        string_join(
            vec![
                string_join(reverse(mod_lines), "\n"),
                "(def xaf-ev-batch-run () !io",
                "  (progn",
                string_join(reverse(call_lines), "\n"),
                concat("    (print \"EVAL_OK ", cnt.to_string(), "\")"),
                "    0))"
            ],
            "\n"
        )
    } else {
        let ent = head(chunk);
        let cid_s = head(ent).to_string();
        let src = tail(ent);
        let mname = concat("c", cid_s);
        let mdef = concat("(module ", mname, " (export fuzz-main)\n", src, "\n)\n(import ", mname, " :as ", mname, ")");
        let cline = concat("    (print (cat \"CASE ", cid_s, " \" (format-sexp (", mname, "/fuzz-main))))");
        xaf_build_eval_chunk_src(tail(chunk), cons(mdef, mod_lines), cons(cline, call_lines), al_wrap((cnt + 1)))
    }
}

/// Parse batched alien-eval CASE/EVAL_OK lines, asserting every case in the chunk is unique across chunks and matches JIT Tier-1 exactly.
pub fn xaf_parse_eval_chunk_out(text: String, i: i64, n: i64, exp_n: i64, res_map: XafzStrMap, seen: XafzStrMap, got_n: i64, ok_p: bool) -> (Option<String>, XafzStrMap) {
    if (i >= n) {
        if (al_truthy(&(ok_p)) && (got_n == exp_n)) {
            (None, seen)
        } else {
            (concat("jit-batch alien-eval incomplete output: parsed=", got_n.to_string(), " expected=", exp_n.to_string()), seen)
        }
    } else {
        let nl = xaf_find_nl(text, i, n);
        let line = xaf_trim((&text[i..nl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let ln = line.len();
        let nxt = (if (nl < n) { al_wrap((nl + 1)) } else { n });
        if ((ln >= 5) &&
            ((&line[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "CASE ")) {
            let sp = string_find(line, " ", 5);
            if (sp <= 5) {
                (concat("jit-batch alien-eval malformed CASE line: ", xaf_trunc(line, 160)), seen)
            } else {
                let cid_s = (&line[5..sp] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let ev_s = xaf_trim((&line[al_wrap((sp + 1))..ln] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                if (!res_map.contains_key(cid_s)) {
                    (concat("jit_batch_", cid_s, " missing JIT result for eval cross-check"), seen)
                } else if seen.contains_key(cid_s) {
                    (concat("jit_batch_", cid_s, " duplicate eval output"), seen)
                } else if (!(ev_s == al_map_get_or(res_map, cid_s, ""))) {
                    (concat("jit_batch_", cid_s, " JIT vs alien-eval mismatch: JIT=", al_map_get_or(res_map, cid_s, ""), " EVAL=", ev_s), seen)
                } else {
                    xaf_parse_eval_chunk_out(text, nxt, n, exp_n, res_map, map_put(seen, cid_s, "1"), al_wrap((got_n + 1)), ok_p)
                }
            }
        } else if ((ln >= 8) &&
            ((&line[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "EVAL_OK ")) {
            let cnt_n = xaf_parse_uint(xaf_trim((&line[8..ln] /* approximate: byte-string sub, panics off a UTF-8 boundary */)));
            if (cnt_n.is_none() || (!(cnt_n == exp_n))) {
                (concat("jit-batch alien-eval unexpected EVAL_OK count: ", xaf_trunc(line, 160)), seen)
            } else {
                xaf_parse_eval_chunk_out(text, nxt, n, exp_n, res_map, seen, got_n, true)
            }
        } else {
            xaf_parse_eval_chunk_out(text, nxt, n, exp_n, res_map, seen, got_n, ok_p)
        }
    }
}

/// Cross-check 100% of JIT-batch cases against standalone alien-eval in module-isolated chunks of 50 with a custom file prefix.
// local
// !caps: (!fs !exec)
fn xaf_verify_jit_eval_batched_pfx(eval_bin: String, td: String, pfx: String, eval_cases: XafzEvalCaseList, res_map: XafzStrMap, seen: XafzStrMap, chunk_idx: i64, checked: i64) -> (Option<String>, i64) {
    if eval_cases.is_none() {
        (None, checked)
    } else {
        let (chunk, rem) = xaf_take_chunk(eval_cases, 50, None);
        let cn = xaf_list_len(chunk);
        let lp = xaf_path_join(td, concat(pfx, chunk_idx.to_string(), ".aln"));
        let csrc = xaf_build_eval_chunk_src(chunk, None, None, 0);
        write_file(lp, csrc);
        let (okev, outev) = xaf_run_cmd(vec![eval_bin, "--eval-file", lp, "--call", "xaf-ev-batch-run"], concat("jit-batch alien-eval chunk ", chunk_idx.to_string()));
        if okev.is_none() {
            (outev, checked)
        } else {
            let (perr, seen2) = xaf_parse_eval_chunk_out(outev, 0, outev.len(), cn, res_map, seen, 0, None);
            if (!perr.is_none()) {
                (perr, checked)
            } else {
                xaf_verify_jit_eval_batched_pfx(eval_bin, td, pfx, rem, res_map, seen2, al_wrap((chunk_idx + 1)), al_wrap((checked + cn)))
            }
        }
    }
}

/// Execute one sharded slice [start-i .. end-i) of the JIT batch across Tier-1/Tier-2, GC64K Tier-1, GC64K Tier-2 seccomp-bpf, and alien-eval.
// local
// !caps: (!fs !exec)
fn xaf_run_jit_shard(cfg: XafzCfg, td: String, drv_lp: String, shard_id: i64, start_i: i64, end_i: i64, data_src: String, eval_cases: XafzEvalCaseList, t2_cases: XafzEvalCaseList) -> (Option<String>, i64, i64) {
    let comp = cfg.get("compiler");
    let eval_bin = cfg.get("eval");
    let shard_n = al_wrap((end_i - start_i));
    let exp_t2 = xaf_list_len(t2_cases);
    let data_lp = xaf_path_join(td, concat("jit_batch_s", shard_id.to_string(), ".aln"));
    write_file(data_lp, data_src);
    let (ok1, out1): (bool, String) = xaf_run_cmd(vec![comp, "--jit-aln", drv_lp, "--call", "xaf-jit-batch-run", "--aln-file-arg", data_lp], "jit-batch Run 1 (Tier1 + Tier2 seccomp)");
    if ok1.is_none() {
        (out1, 0, 0)
    } else {
        let (pok1, res_map, t2_cnt, perr1): (bool, XafzStrMap, i64, Option<String>) = xaf_parse_batch_out_loop(out1, 0, out1.len(), shard_n, exp_t2, HashMap::new(), None, 0);
        if pok1.is_none() {
            (concat("jit-batch Run 1 failed: ", (if al_truthy(&(perr1)) { perr1 } else { "unknown" })), 0, 0)
        } else {
            let (ok2, out2): (bool, String) = xaf_run_cmd(vec![
    comp,
    "--gc-size",
    "65536",
    "--jit-aln",
    drv_lp,
    "--call",
    "xaf-jit-batch-run-t1",
    "--aln-file-arg",
    data_lp
], "jit-batch Run 2 (GC64K Tier1)");
            if ok2.is_none() {
                (out2, 0, 0)
            } else {
                let (pok2, res_map2, _t2_2, perr2): (bool, XafzStrMap, i64, Option<String>) = xaf_parse_batch_out_loop(out2, 0, out2.len(), shard_n, 0, HashMap::new(), None, 0);
                if pok2.is_none() {
                    (concat("jit-batch Run 2 failed: ", (if al_truthy(&(perr2)) { perr2 } else { "unknown" })), 0, 0)
                } else {
                    let derr = xaf_diff_res_maps(res_map, res_map2, start_i, end_i, "GC64K_T1");
                    if (!derr.is_none()) {
                        (derr, 0, 0)
                    } else {
                        let (et2, t2_gc_cnt): (Option<String>, i64) = xaf_verify_jit_t2_gc64k_loop(comp, t2_cases, res_map, 0);
                        if (!et2.is_none()) {
                            (et2, 0, 0)
                        } else if (!(t2_gc_cnt == t2_cnt)) {
                            (concat("jit-batch Tier2 GC64K count mismatch: expected=", t2_cnt.to_string(), " got=", t2_gc_cnt.to_string()), 0, 0)
                        } else {
                            let (eev, je_cnt): (Option<String>, i64) = xaf_verify_jit_eval_batched_pfx(eval_bin, td, concat("jit_ev_s", shard_id.to_string(), "_chunk_"), eval_cases, res_map, HashMap::new(), 0, 0);
                            if (!eev.is_none()) {
                                (eev, 0, 0)
                            } else {
                                (None, t2_cnt, je_cnt)
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Execute the fast JIT batch harness across normal Tier-1/Tier-2, GC64K Tier-1, real GC64K Tier-2 seccomp-bpf, and 100% batched alien-eval oracle.
// !caps: (!fs !exec)
pub fn xaf_run_jit_batch(cfg: XafzCfg, td: String, jit_n: i64, seed: i64) -> (Option<String>, i64, i64) {
    if (jit_n <= 0) {
        (None, 0, 0)
    } else {
        let drv_lp = xaf_path_join(td, "jit_batch_drv.aln");
        let (_s2, data_src, eval_cases, t2_cases): (i64, String, XafzEvalCaseList, XafzEvalCaseList) = xaf_gen_jit_batch_loop(0, jit_n, (seed ^ 1659781337), None, None, None);
        write_file(drv_lp, xaf_jit_batch_driver_src());
        xaf_run_jit_shard(cfg, td, drv_lp, 0, 0, jit_n, data_src, eval_cases, t2_cases)
    }
}

/// Return the smaller of two fixnum integers.
pub fn xaf_min2(a: i64, b: i64) -> i64 {
    if (a < b) {
        a
    } else {
        b
    }
}

/// Pack the read-only worker tool paths, flags, and prelude/driver settings into a map for actor pool workers.
pub fn xaf_worker_cfg(comp: String, opt_bin: String, eval_bin: String, air_eval_bin: String, ir_ver: String, ir_verify: bool, lean_tool: String, lean_bin: Val, lean_oracle: bool, defer_lean: bool, prelude_prefix: Val, prelude_ok: bool, lean_path_env: String, jit_drv: String) -> XafzCfg {
    let m = HashMap::new();
    let m_2 = map_put(m, "compiler", comp);
    let m_3 = map_put(m_2, "opt", opt_bin);
    let m_4 = map_put(m_3, "eval", eval_bin);
    let m_5 = map_put(m_4, "air-eval", air_eval_bin);
    let m_6 = map_put(m_5, "ir-verifier", ir_ver);
    let m_7 = map_put(m_6, "ir-verify", ir_verify);
    let m_8 = map_put(m_7, "lean", lean_tool);
    let m_9 = map_put(m_8, "lean-bin", lean_bin);
    let m_10 = map_put(m_9, "lean-oracle", lean_oracle);
    let m_11 = map_put(m_10, "defer-lean", defer_lean);
    let m_12 = map_put(m_11, "prelude-prefix", prelude_prefix);
    let m_13 = map_put(m_12, "prelude-ok", prelude_ok);
    let m_14 = map_put(m_13, "lean-path-env", lean_path_env);
    let m_15 = map_put(m_14, "jit-drv", jit_drv);
    m_15
}

/// Execute one queued pool job (case, JIT shard, Lean prelude compile, or deferred Lean oracle check) inside a worker actor.
// !caps: (!fs !exec !try)
pub fn xaf_exec_pool_job(cfg: XafzCfg, td: String, job: Vec<Val>) -> XafzWorkerRes {
    let kind = nth(0, job);
    let idx = nth(1, job);
    if al_eq(kind, sym("case")) {
        let cid = nth(2, job);
        let mode = nth(3, job);
        let src = nth(4, job);
        let (err, lean_out, ir_sk): (Option<String>, String, i64) = xaf_run_case_ex(cfg, td, cid, mode, src);
        vec![idx, cid, err, ir_sk, 0, lean_out]
    } else if al_eq(kind, sym("jit-shard")) {
        let sid = nth(2, job);
        let s_start = nth(3, job);
        let s_end = nth(4, job);
        let dsrc = nth(5, job);
        let evs = nth(6, job);
        let t2s = nth(7, job);
        let (err, t2_n, je_n): (Option<String>, i64, i64) = xaf_run_jit_shard(cfg, td, cfg.get("jit-drv"), sid, s_start, s_end, dsrc, evs, t2s);
        vec![idx, concat("jit-shard-", sid.to_string()), err, t2_n, je_n, ""]
    } else if al_eq(kind, sym("lean-prelude")) {
        let ok = xaf_compile_lean_prelude(cfg.get("lean-bin"), td);
        vec![idx, "lean-prelude", (if al_truthy(&(ok)) { None } else { "prelude-fallback" }), 0, 0, ""]
    } else if al_eq(kind, sym("lean-check")) {
        let cid = nth(2, job);
        let native_out = nth(3, job);
        let err = xaf_lean_check_extracted(cfg.get("lean-bin"), td, cid, native_out, al_map_get_or(cfg, "prelude-prefix", None), al_map_get_or(cfg, "prelude-ok", None), al_map_get_or(cfg, "lean-path-env", ""));
        vec![idx, cid, err, 0, 0, ""]
    } else {
        let jit_n = nth(2, job);
        let seed_after = nth(3, job);
        let (err, t2_n, je_n): (Option<String>, i64, i64) = xaf_run_jit_batch(cfg, td, jit_n, seed_after);
        vec![idx, "jit-batch", err, t2_n, je_n, ""]
    }
}

/// Extract the job index and human-readable case id for active-worker tracking and crash attribution.
pub fn xaf_job_meta(job: Vec<Val>) -> XafzJobMetaT {
    let kind = nth(0, job);
    let idx = nth(1, job);
    if (al_eq(kind, sym("case")) || al_eq(kind, sym("lean-check"))) {
        vec![idx, nth(2, job)]
    } else if al_eq(kind, sym("lean-prelude")) {
        vec![idx, "lean-prelude"]
    } else if al_eq(kind, sym("jit-shard")) {
        vec![idx, concat("jit-shard-", (nth(2, job)).to_string())]
    } else {
        vec![idx, "jit-batch"]
    }
}

/// Receive fuzz jobs from the coordinator, run each under xa-try, and send tagged results back until nil shutdown.
// !caps: (!actors !fs !exec !try)
pub fn xaf_pool_worker_loop(parent: Pid, cfg: XafzCfg, td: String) -> Val {
    let cont = {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            None => {
                None
            }
            job => {
                let tr = xa_try(
                    (|| -> XafzWorkerRes {
                        xaf_exec_pool_job(cfg, td, job)
                    })
                );
                let res = if (vecp(tr) && al_eq(al_vec_get_or(tr, 0, None), sym("ok"))) {
                    al_vec_get_or(tr, 1, None)
                } else {
                    {
                        let meta = xaf_job_meta(job);
                        let idx = al_at(meta, 0);
                        let cid = al_at(meta, 1);
                        vec![
                            idx,
                            cid,
                            concat("fuzz worker exception: ", (al_vec_get_or(tr, 1, None)).to_string()),
                            0,
                            0,
                            ""
                        ]
                    }
                };
                send(parent, cons(self_(), res));
                true
            }
        }
    };
    if al_truthy(&(cont)) {
        xaf_pool_worker_loop(parent, cfg, td)
    } else {
        None
    }
}

/// Actor entrypoint that reconstructs worker config from spawn arguments and enters the job loop.
// !caps: (!actors !fs !exec !try)
pub fn xaf_pool_worker(parent: Pid, td: String, comp: String, opt_bin: String, eval_bin: String, air_eval_bin: String, ir_ver: String, ir_verify: bool, lean_tool: String, lean_bin: Val, lean_oracle: bool, defer_lean: bool, prelude_prefix: Val, prelude_ok: bool, lean_path_env: String, jit_drv: String) -> Val {
    let cfg = xaf_worker_cfg(comp, opt_bin, eval_bin, air_eval_bin, ir_ver, ir_verify, lean_tool, lean_bin, lean_oracle, defer_lean, prelude_prefix, prelude_ok, lean_path_env, jit_drv);
    xaf_pool_worker_loop(parent, cfg, td)
}

/// Spawn and monitor n worker actors for bounded parallel fuzz execution.
// !caps: (!actors !fs !exec !try)
pub fn xaf_spawn_pool_workers(parent: Pid, n: i64, td: String, cfg: XafzCfg, acc: XafzPidList) -> XafzPidList {
    if (n <= 0) {
        acc
    } else {
        let pid = spawn(
            xaf_pool_worker,
            vec![
                parent,
                td,
                cfg.get("compiler"),
                cfg.get("opt"),
                cfg.get("eval"),
                cfg.get("air-eval"),
                cfg.get("ir-verifier"),
                cfg.get("ir-verify"),
                cfg.get("lean"),
                cfg.get("lean-bin"),
                cfg.get("lean-oracle"),
                al_map_get_or(cfg, "defer-lean", None),
                al_map_get_or(cfg, "prelude-prefix", None),
                al_map_get_or(cfg, "prelude-ok", None),
                al_map_get_or(cfg, "lean-path-env", ""),
                al_map_get_or(cfg, "jit-drv", "")
            ]
        );
        monitor(pid);
        xaf_spawn_pool_workers(parent, al_wrap((n - 1)), td, cfg, cons(pid, acc))
    }
}

/// Build a PID-to-bool membership map tracking monitored pool workers for clean DOWN draining between waves.
// local
fn xaf_init_live_pids(pids: XafzPidList, acc: HashMap<Pid, bool>) -> HashMap<Pid, bool> {
    if pids.is_none() {
        acc
    } else {
        xaf_init_live_pids(tail(pids), map_put(acc, head(pids), true))
    }
}

/// Drain remaining worker monitor DOWN notices so none leak across Wave 1 and Wave 2.
// local
// !caps: !actors
fn xaf_drain_worker_downs(live: HashMap<Pid, bool>) -> Val {
    if (live.len() <= 0) {
        None
    } else {
        let wpid = {
            let __xar_msg = recv(); // recv-match
            if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
                (|p| live.contains_key(p))(head(tail(__xar_msg)))) {
                let p = head(tail(__xar_msg));
                p
            } else {
                None
            }
        };
        xaf_drain_worker_downs(map_del(live, wpid))
    }
}

/// Prime each spawned worker actor with its first queued job (or nil if fewer jobs than workers).
// !caps: !actors
pub fn xaf_dispatch_init(pids: XafzPidList, jobs: XafzJobList, pending: i64, active: XafzActiveMap) -> (XafzJobList, i64, XafzActiveMap) {
    if pids.is_none() {
        (jobs, pending, active)
    } else if jobs.is_none() {
        send(head(pids), None);
        xaf_dispatch_init(tail(pids), None, pending, active)
    } else {
        let wpid = head(pids);
        let job = head(jobs);
        send(wpid, job);
        xaf_dispatch_init(tail(pids), tail(jobs), al_wrap((pending + 1)), map_put(active, wpid, xaf_job_meta(job)))
    }
}

/// Mark all remaining undispatched jobs as failed when no live workers remain after worker crashes.
pub fn xaf_fail_queued(rem_jobs: XafzJobList, reason: Val, res_map: XafzPoolResMap) -> XafzPoolResMap {
    if rem_jobs.is_none() {
        res_map
    } else {
        let meta = xaf_job_meta(head(rem_jobs));
        let idx = al_at(meta, 0);
        let cid = al_at(meta, 1);
        let msg = concat("fuzz worker crashed on ", cid, ": ", reason.to_string());
        xaf_fail_queued(tail(rem_jobs), reason, map_put(res_map, idx, vec![cid, msg, 0, 0, ""]))
    }
}

/// Coordinate worker completions, monitor 'down crash notices, and feed queued jobs until all results settle.
// !caps: !actors
pub fn xaf_pool_loop(rem_jobs: XafzJobList, pending: i64, res_map: XafzPoolResMap, active: XafzActiveMap, live: HashMap<Pid, bool>) -> (XafzPoolResMap, HashMap<Pid, bool>) {
    if (pending <= 0) {
        (res_map, live)
    } else {
        let wrap = recv();
        if (pairp(wrap) && al_eq(head(wrap), sym("down"))) {
            let wpid = nth(1, wrap);
            let reason = nth(2, wrap);
            let live1 = (if live.contains_key(wpid) { map_del(live, wpid) } else { live });
            if (!active.contains_key(wpid)) {
                xaf_pool_loop(rem_jobs, pending, res_map, active, live1)
            } else {
                let meta = active.get(wpid);
                let idx = al_at(meta, 0);
                let cid = al_at(meta, 1);
                let msg = concat("fuzz worker crashed on ", cid, ": ", reason.to_string());
                let nactive = map_del(active, wpid);
                let nrm = map_put(res_map, idx, vec![cid, msg, 0, 0, ""]);
                let npend = al_wrap((pending - 1));
                if ((npend <= 0) && pairp(rem_jobs)) {
                    (xaf_fail_queued(rem_jobs, reason, nrm), live1)
                } else {
                    xaf_pool_loop(rem_jobs, npend, nrm, nactive, live1)
                }
            }
        } else {
            let wpid = head(wrap);
            let res = tail(wrap);
            let idx = al_at(res, 0);
            let nactive = (if active.contains_key(wpid) { map_del(active, wpid) } else { active });
            let nrm = map_put(res_map, idx, vec![al_at(res, 1), al_at(res, 2), al_at(res, 3), al_at(res, 4), al_at(res, 5)]);
            if rem_jobs.is_none() {
                send(wpid, None);
                xaf_pool_loop(None, al_wrap((pending - 1)), nrm, nactive, live)
            } else {
                let njob = head(rem_jobs);
                send(wpid, njob);
                xaf_pool_loop(tail(rem_jobs), pending, nrm, map_put(nactive, wpid, xaf_job_meta(njob)), live)
            }
        }
    }
}

/// Run one wave of pool jobs across up to max-workers actors and drain worker DOWN notices before returning results.
// local
// !caps: (!actors !fs !exec !try)
fn xaf_run_pool_wave(cfg: XafzCfg, td: String, jobs_list: XafzJobList, max_workers: i64) -> XafzPoolResMap {
    let tot = xaf_list_len(jobs_list);
    if (tot <= 0) {
        HashMap::new()
    } else {
        let nw = xaf_min2(max_workers, tot);
        let pids = xaf_spawn_pool_workers(self_(), nw, td, cfg, None);
        let live0 = xaf_init_live_pids(pids, HashMap::new());
        let (rem, pend, active): (XafzJobList, i64, XafzActiveMap) = xaf_dispatch_init(pids, jobs_list, 0, HashMap::new());
        let (res_map, live_rem): (XafzPoolResMap, HashMap<Pid, bool>) = xaf_pool_loop(rem, pend, HashMap::new(), active, live0);
        xaf_drain_worker_downs(live_rem);
        res_map
    }
}

/// Wrap curated --self-test cases into indexed actor pool jobs and pre-count expected Lean, IR, and AIR-eval checks.
pub fn xaf_build_curated_jobs(cases: XafzCuratedList, idx: i64, want_lean: bool, want_ir: bool, lean_cnt: i64, ir_cnt: i64, air_cnt: i64, acc: XafzJobList) -> (XafzJobList, i64, i64, i64, i64) {
    if cases.is_none() {
        (reverse(acc), idx, lean_cnt, ir_cnt, air_cnt)
    } else {
        let c = head(cases);
        let mode = al_at(c, 0);
        let cname = al_at(c, 1);
        let src = al_at(c, 2);
        let job = vec![sym("case"), idx, cname, mode, src];
        let (nlean, nir, nair) = xaf_m_bump_counts(want_lean, want_ir, mode, lean_cnt, ir_cnt, air_cnt);
        xaf_build_curated_jobs(tail(cases), al_wrap((idx + 1)), want_lean, want_ir, nlean, nir, nair, cons(job, acc))
    }
}

/// Pre-generate deterministic random fuzz programs (6 modes) into indexed actor pool jobs so parallelism preserves seed order.
pub fn xaf_build_fuzz_jobs(i: i64, total: i64, idx: i64, seed: i64, want_lean: bool, want_ir: bool, lean_cnt: i64, ir_cnt: i64, air_cnt: i64, acc: XafzJobList) -> (XafzJobList, i64, i64, i64, i64, i64) {
    if (i >= total) {
        (reverse(acc), idx, seed, lean_cnt, ir_cnt, air_cnt)
    } else {
        let mode = al_mod(i, 6);
        let cid = concat("fuzz_", i.to_string());
        let (s2, src): (i64, String) = xaf_gen_by_mode(seed, mode);
        let (nlean, nir, nair) = xaf_m_bump_counts(want_lean, want_ir, mode, lean_cnt, ir_cnt, air_cnt);
        xaf_build_fuzz_jobs(al_wrap((i + 1)), total, al_wrap((idx + 1)), s2, want_lean, want_ir, nlean, nir, nair, cons(vec![sym("case"), idx, cid, mode, src], acc))
    }
}

/// Partition jit-n deterministic JIT-batch cases into balanced shard jobs while preserving global case IDs and PRNG sequence.
// local
fn xaf_build_jit_shard_jobs(i: i64, jit_n: i64, shard_sz: i64, shard_id: i64, job_idx: i64, seed: i64, acc: XafzJobList) -> (XafzJobList, i64) {
    if (i >= jit_n) {
        (reverse(acc), job_idx)
    } else {
        let end_i = xaf_min2(al_wrap((i + shard_sz)), jit_n);
        let (s2, data_src, eval_cases, t2_cases): (i64, String, XafzEvalCaseList, XafzEvalCaseList) = xaf_gen_jit_batch_loop(i, end_i, seed, None, None, None);
        let job = vec![sym("jit-shard"), job_idx, shard_id, i, end_i, data_src, eval_cases, t2_cases];
        xaf_build_jit_shard_jobs(end_i, jit_n, shard_sz, al_wrap((shard_id + 1)), al_wrap((job_idx + 1)), s2, cons(job, acc))
    }
}

/// Scan settled pool results in deterministic index order [i .. total-1] and return the first missing or failing case error.
pub fn xaf_check_pool_cases(res_map: XafzPoolResMap, i: i64, total: i64) -> Option<String> {
    if (i >= total) {
        None
    } else if (!res_map.contains_key(i)) {
        concat("missing pool result for case idx=", i.to_string())
    } else {
        let ent = res_map.get(i);
        let err = al_at(ent, 1);
        if (!err.is_none()) {
            err
        } else {
            xaf_check_pool_cases(res_map, al_wrap((i + 1)), total)
        }
    }
}

/// Verify all JIT-shard results [i .. end-idx-1] in deterministic order and sum Tier-2 and eval counts.
// local
fn xaf_check_jit_shards(res_map: XafzPoolResMap, i: i64, end_idx: i64, t2_acc: i64, je_acc: i64) -> (Option<String>, i64, i64) {
    if (i >= end_idx) {
        (None, t2_acc, je_acc)
    } else if (!res_map.contains_key(i)) {
        (concat("missing pool result for jit-shard idx=", i.to_string()), 0, 0)
    } else {
        let ent = res_map.get(i);
        let err = al_at(ent, 1);
        if (!err.is_none()) {
            (err, 0, 0)
        } else {
            xaf_check_jit_shards(res_map, al_wrap((i + 1)), end_idx, al_wrap((t2_acc + al_at(ent, 2))), al_wrap((je_acc + al_at(ent, 3))))
        }
    }
}

/// Collect deferred Lean oracle check jobs from Wave 1 results in deterministic case index order [i .. idx2-1].
// local
fn xaf_collect_deferred_lean_jobs(res_map: XafzPoolResMap, i: i64, idx2: i64, lidx: i64, acc: XafzJobList) -> (XafzJobList, i64) {
    if (i >= idx2) {
        (reverse(acc), lidx)
    } else {
        let ent = res_map.get(i);
        let cid = al_at(ent, 0);
        let lout = al_at(ent, 4);
        if (lout.len() > 0) {
            xaf_collect_deferred_lean_jobs(res_map, al_wrap((i + 1)), idx2, al_wrap((lidx + 1)), cons(vec![sym("lean-check"), lidx, cid, lout], acc))
        } else {
            xaf_collect_deferred_lean_jobs(res_map, al_wrap((i + 1)), idx2, lidx, acc)
        }
    }
}

/// Sum IR-verifier skip counts recorded in slot 2 across settled pool case results [i .. total-1].
// local
fn xaf_sum_pool_ir_skips(res_map: XafzPoolResMap, i: i64, total: i64, acc: i64) -> i64 {
    if (i >= total) {
        acc
    } else {
        let sk = (if res_map.contains_key(i) { al_at(res_map.get(i), 2) } else { 0 });
        xaf_sum_pool_ir_skips(res_map, al_wrap((i + 1)), total, al_wrap((acc + sk)))
    }
}

/// Run curated, random, and JIT-batch fuzz suites sequentially (--jobs 1), sharing a fresh per-run FuzzPrelude.olean when >= 2 Lean cases run.
// !caps: (!fs !exec !try)
pub fn xaf_run_serial(cfg: XafzCfg, td: String, self_test: bool, count: i64, jit_n: i64) -> (Option<String>, i64, i64, i64, i64, i64, i64) {
    let want_lean = al_map_get_or(cfg, "lean-oracle", None);
    let est_lean = if al_truthy(&(want_lean)) {
        al_wrap(((if al_truthy(&(self_test)) { 2 } else { 0 }) + al_wrap((al_div(count, 3) + (if (al_mod(count, 6) > 0) { 1 } else { 0 })))))
    } else {
        0
    };
    let cfg_use = if (al_truthy(&(want_lean)) && (est_lean >= 2)) {
        {
            let ppfx = xaf_prepare_lean_prelude(cfg.get("lean"), td);
            if ppfx.is_none() {
                cfg
            } else {
                let pok = xaf_compile_lean_prelude(cfg.get("lean-bin"), td);
                map_put(map_put(map_put(cfg, "prelude-prefix", ppfx), "prelude-ok", pok), "lean-path-env", xaf_lean_path_env(td))
            }
        }
    } else {
        cfg
    };
    let (e_cur, lean_c0, ir_c0, air_c0, ir_sk0): (Option<String>, i64, i64, i64, i64) = if al_truthy(&(self_test)) {
    xaf_run_curated_loop(cfg_use, td, xaf_curated_cases(), 0, 0, 0, 0)
} else {
    (None, 0, 0, 0, 0)
};
    if (!e_cur.is_none()) {
        (e_cur, lean_c0, ir_c0, air_c0, 0, 0, ir_sk0)
    } else {
        let (e_rnd, lean_c1, ir_c1, air_c1, seed_after, ir_sk1): (Option<String>, i64, i64, i64, i64, i64) = xaf_run_fuzz_loop(cfg_use, td, 0, count, al_map_get_or(cfg_use, "seed", 1337), lean_c0, ir_c0, air_c0, ir_sk0);
        if (!e_rnd.is_none()) {
            (e_rnd, lean_c1, ir_c1, air_c1, 0, 0, ir_sk1)
        } else {
            let (e_jb, t2_n, je_n): (Option<String>, i64, i64) = xaf_run_jit_batch(cfg_use, td, jit_n, seed_after);
            if (!e_jb.is_none()) {
                (e_jb, lean_c1, ir_c1, air_c1, 0, 0, ir_sk1)
            } else {
                (None, lean_c1, ir_c1, air_c1, t2_n, je_n, ir_sk1)
            }
        }
    }
}

/// Dispatch cases that also run AIR evaluation (and possibly Lean) ahead of cheaper cases.
/// Case indices stay in seed order for result accounting; each group keeps its original order.
// local
fn xaf_prioritize_cases(jobs: XafzJobList, heavy: XafzJobList, light: XafzJobList) -> XafzJobList {
    if jobs.is_none() {
        append(reverse(heavy), reverse(light))
    } else {
        let job = head(jobs);
        let mode = nth(3, job);
        if ((mode == 0) || (mode == 1)) {
            xaf_prioritize_cases(tail(jobs), cons(job, heavy), light)
        } else {
            xaf_prioritize_cases(tail(jobs), heavy, cons(job, light))
        }
    }
}

/// Return the smallest index in [i .. total-1] with a missing result or non-nil error, or total if all succeeded.
// local
fn xaf_first_pool_err_idx(res_map: XafzPoolResMap, i: i64, total: i64) -> i64 {
    if (i >= total) {
        total
    } else if (!res_map.contains_key(i)) {
        i
    } else if (!((al_at(res_map.get(i), 1)).is_none())) {
        i
    } else {
        xaf_first_pool_err_idx(res_map, al_wrap((i + 1)), total)
    }
}

/// Run curated, random, and sharded JIT-batch fuzz suites across a bounded !actors pool with overlapped fresh FuzzPrelude.olean compilation.
/// Preserves exact deterministic first-failure ordering: deferred Lean checks for cases < err-idx run BEFORE reporting err-idx or JIT-batch errors.
// !caps: (!actors !fs !exec !try)
pub fn xaf_run_parallel(cfg: XafzCfg, td: String, self_test: bool, count: i64, jit_n: i64, jobs: i64) -> (Option<String>, i64, i64, i64, i64, i64, i64) {
    let want_lean = al_map_get_or(cfg, "lean-oracle", None);
    let want_ir = al_map_get_or(cfg, "ir-verify", None);
    let seed0 = al_map_get_or(cfg, "seed", 1337);
    let (cur_jobs, idx1, lean_c0, ir_c0, air_c0): (XafzJobList, i64, i64, i64, i64) = if al_truthy(&(self_test)) {
    xaf_build_curated_jobs(xaf_curated_cases(), 0, want_lean, want_ir, 0, 0, 0, None)
} else {
    (None, 0, 0, 0, 0)
};
    let (rnd_jobs, idx2, seed_after, lean_c1, ir_c1, air_c1): (XafzJobList, i64, i64, i64, i64, i64) = xaf_build_fuzz_jobs(0, count, idx1, seed0, want_lean, want_ir, lean_c0, ir_c0, air_c0, None);
    let drv_lp = (if (jit_n > 0) { xaf_path_join(td, "jit_batch_drv.aln") } else { "" });
    let _wdrv = (if (jit_n > 0) { write_file(drv_lp, xaf_jit_batch_driver_src()) } else { None });
    let raw_ssz = (if (jit_n > 0) { al_div(al_wrap((jit_n + al_wrap((jobs - 1)))), jobs) } else { 0 });
    let shard_sz = (if (raw_ssz < 2) { 2 } else { raw_ssz });
    let (jit_jobs, idx3): (XafzJobList, i64) = if (jit_n > 0) {
    xaf_build_jit_shard_jobs(0, jit_n, shard_sz, 0, idx2, (seed_after ^ 1659781337), None)
} else {
    (None, idx2)
};
    let prelude_prefix = if (al_truthy(&(want_lean)) && (lean_c1 >= 2)) {
        xaf_prepare_lean_prelude(cfg.get("lean"), td)
    } else {
        None
    };
    let use_defer = (!prelude_prefix.is_none());
    let case_jobs = xaf_prioritize_cases(append(cur_jobs, rnd_jobs), None, None);
    let work_jobs = append(jit_jobs, case_jobs);
    let all_jobs = if al_truthy(&(use_defer)) {
        cons(vec![sym("lean-prelude"), idx3], work_jobs)
    } else {
        work_jobs
    };
    let cfg_w1 = map_put(map_put(cfg, "defer-lean", use_defer), "jit-drv", drv_lp);
    if all_jobs.is_none() {
        (None, lean_c1, ir_c1, air_c1, 0, 0, 0)
    } else {
        let res_map = xaf_run_pool_wave(cfg_w1, td, all_jobs, jobs);
        let err_idx = xaf_first_pool_err_idx(res_map, 0, idx2);
        let ir_sk = xaf_sum_pool_ir_skips(res_map, 0, idx2, 0);
        let lean_err = if (!al_truthy(&(use_defer))) {
            None
        } else {
            {
                let (lean_jobs, ln): (XafzJobList, i64) = xaf_collect_deferred_lean_jobs(res_map, 0, err_idx, 0, None);
                if ((err_idx == idx2) && (!(ln == lean_c1))) {
                    concat("deferred Lean oracle count mismatch: expected=", lean_c1.to_string(), " got=", ln.to_string())
                } else if (ln <= 0) {
                    None
                } else {
                    let prelude_ok = (res_map.contains_key(idx3) && (al_at(res_map.get(idx3), 1)).is_none());
                    let cfg_w2 = map_put(map_put(map_put(cfg, "prelude-prefix", prelude_prefix), "prelude-ok", prelude_ok), "lean-path-env", xaf_lean_path_env(td));
                    let lmap = xaf_run_pool_wave(cfg_w2, td, lean_jobs, jobs);
                    xaf_check_pool_cases(lmap, 0, ln)
                }
            }
        };
        if (!lean_err.is_none()) {
            (lean_err, lean_c1, ir_c1, air_c1, 0, 0, ir_sk)
        } else if (err_idx < idx2) {
            (xaf_check_pool_cases(res_map, err_idx, idx2), lean_c1, ir_c1, air_c1, 0, 0, ir_sk)
        } else {
            let (jit_err, t2_n, je_n): (Option<String>, i64, i64) = xaf_check_jit_shards(res_map, idx2, idx3, 0, 0);
            if (!jit_err.is_none()) {
                (jit_err, lean_c1, ir_c1, air_c1, 0, 0, ir_sk)
            } else if ((jit_n > 0) && (!(je_n == jit_n))) {
                (concat("jit-batch eval count mismatch: expected=", jit_n.to_string(), " got=", je_n.to_string()), lean_c1, ir_c1, air_c1, 0, 0, ir_sk)
            } else {
                (None, lean_c1, ir_c1, air_c1, t2_n, je_n, ir_sk)
            }
        }
    }
}

/// Print CLI usage, flags, and default sibling-binary paths for alien-fuzz.
// !caps: !io
pub fn xaf_print_help() -> i64 {
    print("Alien Pure Differential Fuzzer + IR Verifier + AIR-Eval + Batch JIT + Lean 4 Oracle");
    print("");
    print("Usage: alien-fuzz [options]");
    print("  --seed <N>            PRNG seed (default: 1337)");
    print("  --family <name>       Opt-in generator family (t18a or t21c; t18a supports --parse-only)");
    print("  --count <K>           Full ELF/opt/eval/AIR/IR fuzz count (default: 15 self-test, 25 default)");
    print("  --jit-batch <N>       Fast batch JIT/GC64K/seccomp count (default: 40 self-test, 60 default; 0 disables)");
    print("  --jobs <N>            Parallel worker actors 1..16 (default: 6)");
    print("  --compiler <path>     Compiler binary (default: next to this executable: alien-compiler)");
    print("  --eval <path>         Evaluator binary (default: next to this executable: alien-eval)");
    print("  --air-eval <path>     AIR evaluator binary (default: next to this executable: alien-air-eval)");
    print("  --opt <path>          Optimizer binary (default: next to this executable: alien-opt)");
    print("  --ir-verifier <path>  Live IR CFG verifier binary (default: next to this executable: alien-ir-verify)");
    print("  --ir-verify           Require live IR CFG verification on every full fuzz case");
    print("  --no-ir-verify        Disable live IR CFG verification");
    print("  --lean <path>         Lean extractor binary (default: next to this executable: alien-lean)");
    print("  --lean-bin <path>     Lean 4 binary (fails closed if non-executable; auto-detects when omitted)");
    print("  --lean-oracle         Require Lean 4 differential oracle (fails closed if lean/alien-lean unavailable)");
    print("  --keep-workspace      Preserve temporary workspace directory on failure (also ALIEN_FUZZ_KEEP_WORK=1)");
    print("  --self-test           Run deterministic curated + random + batch JIT fuzz suite");
    print("  --help, -h            Show this help message");
    0
}

/// Default helper binaries are siblings of this executable (kernel view via /proc, symlinks
/// resolved), never CWD-relative: running a tool inside an untrusted checkout must not
/// execute that checkout's build/ binaries.  Explicit --flag <path> overrides still win.
/// Scan backward to find the last '/' separator in an absolute executable path.
pub fn xaf_last_slash(s: String, i: i64) -> i64 {
    if (i < 0) {
        -1
    } else if (al_at(s, i) == 47) {
        i
    } else {
        xaf_last_slash(s, al_wrap((i - 1)))
    }
}

/// Resolve the directory containing the running alien-fuzz binary via /proc/self/exe without forking (falling back to readlink).
// !caps: (!fs-ro !exec)
pub fn xaf_self_dir() -> Option<String> {
    let direct = sys_readlink("/proc/self/exe");
    if ((!direct.is_none()) && (direct.len() > 1) && (al_at(direct, 0) == 47)) {
        let i = xaf_last_slash(direct, al_wrap((direct.len() - 1)));
        if (i > 0) {
            (&direct[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            "/"
        }
    } else {
        let ex = sys_exec(vec!["/bin/sh", "-c", "/bin/readlink -f \"/proc/$PPID/exe\" 2>/dev/null"], "");
        let raw = nth(1, ex);
        let n0 = raw.len();
        let out = if ((n0 > 0) && (al_at(raw, al_wrap((n0 - 1))) == 10)) {
            (&raw[0..al_wrap((n0 - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            raw
        };
        let n = out.len();
        if ((nth(0, ex) == 0) && (n > 1) && (al_at(out, 0) == 47)) {
            let i = xaf_last_slash(out, al_wrap((n - 1)));
            if (i > 0) {
                (&out[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                "/"
            }
        } else {
            None
        }
    }
}

/// Construct a sibling binary path under the resolved executable directory.
pub fn xaf_default_path(dir: Option<String>, name: String) -> String {
    if dir.is_none() {
        ""
    } else if (dir == "/") {
        concat("/", name)
    } else {
        concat(dir, "/", name)
    }
}

/// Populate an unset tool-path config key with its default sibling executable path.
pub fn xaf_fill_default(cfg: XafzCfg, key: String, name: String, dir: Option<String>) -> XafzCfg {
    if (al_map_get_or(cfg, key, None)).is_none() {
        map_put(cfg, key, xaf_default_path(dir, name))
    } else {
        cfg
    }
}

/// Resolve sibling default paths for compiler, eval, air-eval, opt, ir-verifier, and lean helper binaries.
// !caps: (!fs-ro !exec)
pub fn xaf_fill_defaults(cfg: XafzCfg) -> XafzCfg {
    let dir = xaf_self_dir();
    let c1 = xaf_fill_default(cfg, "compiler", "alien-compiler", dir);
    let c2 = xaf_fill_default(c1, "eval", "alien-eval", dir);
    let c3 = xaf_fill_default(c2, "air-eval", "alien-air-eval", dir);
    let c4 = xaf_fill_default(c3, "opt", "alien-opt", dir);
    let c5 = xaf_fill_default(c4, "ir-verifier", "alien-ir-verify", dir);
    xaf_fill_default(c5, "lean", "alien-lean", dir)
}

/// Build the initial configuration map with default seed, concurrency, and unset tool overrides.
pub fn xaf_default_cfg() -> XafzCfg {
    let m = HashMap::new();
    let m_2 = map_put(m, "seed", 1337);
    let m_3 = map_put(m_2, "count", None);
    let m_4 = map_put(m_3, "jit-batch", None);
    let m_5 = map_put(m_4, "jobs", 6);
    let m_6 = map_put(m_5, "compiler", None);
    let m_7 = map_put(m_6, "eval", None);
    let m_8 = map_put(m_7, "air-eval", None);
    let m_9 = map_put(m_8, "opt", None);
    let m_10 = map_put(m_9, "ir-verifier", None);
    let m_11 = map_put(m_10, "ir-verify-mode", sym("auto"));
    let m_12 = map_put(m_11, "ir-verify", None);
    let m_13 = map_put(m_12, "lean", None);
    let m_14 = map_put(m_13, "lean-bin", None);
    let m_15 = map_put(m_14, "lean-oracle", None);
    let m_16 = map_put(m_15, "keep-workspace", None);
    let m_17 = map_put(m_16, "self-test", None);
    let m_18 = map_put(m_17, "help", None);
    m_18
}

/// Map a numeric flag to its (max-value . error-prefix) validation spec, or nil for any other argument;
/// --jobs alone also rejects 0.
// local
fn xaf_m_uint_flag_spec(a: String) -> Val {
    if (a == "--seed") {
        cons(4294967295, "invalid integer for --seed (expected 0..4294967295): ")
    } else if (a == "--count") {
        cons(1000000, "invalid integer for --count (expected 0..1000000): ")
    } else if (a == "--jit-batch") {
        cons(1000000, "invalid integer for --jit-batch (expected 0..1000000): ")
    } else if (a == "--jobs") {
        cons(16, "invalid value for --jobs (expected 1..16): ")
    } else {
        None
    }
}

/// True for the flags that take one tool-path value stored under the flag name without its `--`.
// local
fn xaf_m_path_flag_p(a: String) -> bool {
    (!((member(
        a,
        vec!["--compiler", "--eval", "--air-eval", "--opt", "--ir-verifier", "--lean", "--lean-bin"]
    )).is_none()))
}

/// Consume the value of a validated numeric flag described by SPEC and continue parsing.
// local
fn xaf_m_take_uint(a: String, rem: XafzStrList, cfg: XafzCfg, spec: Val) -> XafzOkAny {
    if rem.is_none() {
        cons(None, concat("missing value for ", a))
    } else {
        let v = xaf_parse_uint(head(rem));
        if (v.is_none() || ((a == "--jobs") && (v < 1)) || (v > head(spec))) {
            cons(None, concat(tail(spec), head(rem)))
        } else {
            xaf_parse_args_loop(tail(rem), map_put(cfg, (&a[2..a.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), v))
        }
    }
}

/// Parse and validate alien-fuzz CLI flags into the configuration map.
pub fn xaf_parse_args_loop(args: XafzStrList, cfg: XafzCfg) -> XafzOkAny {
    if args.is_none() {
        cons(true, cfg)
    } else {
        let a = head(args);
        let rem = tail(args);
        let uspec = xaf_m_uint_flag_spec(a);
        if ((a == "--help") || (a == "-h")) {
            xaf_parse_args_loop(rem, map_put(cfg, "help", true))
        } else if (!uspec.is_none()) {
            xaf_m_take_uint(a, rem, cfg, uspec)
        } else if al_truthy(&(xaf_m_path_flag_p(a))) {
            if rem.is_none() {
                cons(None, concat("missing value for ", a))
            } else {
                xaf_parse_args_loop(tail(rem), map_put(cfg, (&a[2..a.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), head(rem)))
            }
        } else if (a == "--ir-verify") {
            xaf_parse_args_loop(rem, map_put(cfg, "ir-verify-mode", sym("on")))
        } else if (a == "--no-ir-verify") {
            xaf_parse_args_loop(rem, map_put(cfg, "ir-verify-mode", sym("off")))
        } else if (a == "--lean-oracle") {
            xaf_parse_args_loop(rem, map_put(cfg, "lean-oracle", true))
        } else if (a == "--keep-workspace") {
            xaf_parse_args_loop(rem, map_put(cfg, "keep-workspace", true))
        } else if (a == "--self-test") {
            xaf_parse_args_loop(rem, map_put(cfg, "self-test", true))
        } else {
            cons(None, concat("unknown argument: ", a))
        }
    }
}

/// Strip trailing LF/CR bytes up to end using the shared right-scan helper.
pub fn xaf_rstrip_nl_loop(s: String, end: i64) -> String {
    let hi = xaf_scan_right_while(s, end, 0, xaf_is_nl);
    if (hi <= 0) {
        ""
    } else {
        (&s[0..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Strip trailing newline bytes from a string.
pub fn xaf_rstrip_nl(s: String) -> String {
    xaf_rstrip_nl_loop(s, s.len())
}

/// Create a private mode-0700 temporary workspace directory for per-run fuzz artifacts.
/// Uses a single mktemp exec when /proc/self/environ is readable, falling back to /bin/sh to honor $TMPDIR without procfs.
// !caps: (!fs-ro !exec !try)
pub fn xaf_mktemp_dir() -> XafzOkStr {
    let pr = xaf_proc_env_read();
    if (!al_truthy(&(head(pr)))) {
        let ex = sys_exec(
            vec![
                "/bin/sh",
                "-c",
                "PATH=/usr/bin:/bin; umask 077; base=\"${TMPDIR:-/tmp}\"; case \"$base\" in /*) ;; *) base=/tmp ;; esac; d=$(mktemp -d -- \"$base/xa_fuzz.XXXXXXXX\") && chmod 00700 -- \"$d\" && printf '%s' \"$d\""
            ],
            ""
        );
        let rc = nth(0, ex);
        let td = xaf_rstrip_nl(nth(1, ex));
        if ((rc == 0) && (td.len() > 0) && (al_at(td, 0) == 47)) {
            cons(true, td)
        } else {
            cons(None, "failed to create private temporary directory")
        }
    } else {
        let buf = tail(pr);
        let env_td = xaf_proc_env_find(buf, 0, buf.len(), "TMPDIR", 6);
        let base = if ((!env_td.is_none()) && (env_td.len() > 0) && (al_at(env_td, 0) == 47)) {
            env_td
        } else {
            "/tmp"
        };
        let template = xaf_path_join(base, "xa_fuzz.XXXXXXXX");
        let ex = sys_exec(vec!["mktemp", "-d", "--", template], "");
        let rc = nth(0, ex);
        let td = xaf_rstrip_nl(nth(1, ex));
        if ((rc == 0) && (td.len() > 0) && (al_at(td, 0) == 47)) {
            let st = sys_lstat(td);
            if ((!st.is_none()) && ((nth(2, st) & 4095) == 448)) {
                cons(true, td)
            } else {
                let ch = sys_exec(vec!["chmod", "00700", "--", td], "");
                if (nth(0, ch) == 0) {
                    cons(true, td)
                } else {
                    sys_exec(vec!["/bin/rm", "-rf", "--", td], "");
                    cons(None, "failed to create private temporary directory")
                }
            }
        } else {
            cons(None, "failed to create private temporary directory")
        }
    }
}

/// Remove the temporary fuzz workspace unless keep-work is set on failure, then print the final pass/fail banner.
// local
// !caps: (!io !exec)
fn xaf_cleanup_and_exit_opt(td: Option<String>, t0: Val, ok_p: Val, msg: String, keep_work: bool) -> i64 {
    let ms = xaf_ms_since(t0);
    let preserve = (if (!al_truthy(&(ok_p))) { keep_work } else { None });
    if ((!al_truthy(&(preserve))) && (!td.is_none()) && (td.len() > 0) && (al_at(td, 0) == 47)) {
        sys_exec(vec!["/bin/rm", "-rf", "--", td], "");
    }
    if al_truthy(&(ok_p)) {
        if stringp(ok_p) {
            print(concat("FUZZ PASSED WITH SKIPPED CHECKS (", ok_p, ") (", ms.to_string(), " ms): ", msg));
        } else {
            print(concat("FUZZ PASS (", ms.to_string(), " ms): ", msg));
        }
        0
    } else {
        print(concat("FUZZ FAIL (", ms.to_string(), " ms): ", msg));
        if (al_truthy(&(preserve)) && (!td.is_none()) && (td.len() > 0)) {
            print(concat("  reproducer workspace preserved at: ", td));
        }
        1
    }
}

/// Default workspace cleanup/exit honoring ALIEN_FUZZ_KEEP_WORK=1 on failure (zero leak by default).
// !caps: (!io !fs-ro !exec !try)
pub fn xaf_cleanup_and_exit(td: Option<String>, t0: Val, ok_p: Val, msg: String) -> i64 {
    xaf_cleanup_and_exit_opt(td, t0, ok_p, msg, (xaf_getenv("ALIEN_FUZZ_KEEP_WORK") == "1"))
}

/// Finalize a completed fuzz run: fail closed when explicit --lean-oracle executed 0 checks, surface IR skips, and print summary.
// local
// !caps: (!io !exec)
fn xaf_finish_run(td: String, t0: Val, cfg: XafzCfg, self_test: bool, count: i64, jit_n: i64, exp_lean_oracle: bool, lean_skip: bool, lean_skip_why: String, ir_skip: bool, skip_banner: Val, keep_work: bool, rv: Vec<Val>) -> i64 {
    let run_err = al_at(rv, 0);
    let lean_c1 = al_at(rv, 1);
    let ir_c1 = al_at(rv, 2);
    let air_c1 = al_at(rv, 3);
    let t2_n = al_at(rv, 4);
    let je_n = al_at(rv, 5);
    let ir_sk = al_at(rv, 6);
    let seed_s = cfg.get("seed").to_string();
    if (!run_err.is_none()) {
        xaf_cleanup_and_exit_opt(td, t0, None, concat(run_err, " (seed=", seed_s, ")"), keep_work)
    } else if (al_truthy(&(exp_lean_oracle)) && (lean_c1 <= 0)) {
        xaf_cleanup_and_exit_opt(td, t0, None, concat("[FAIL] --lean-oracle requested but 0 Lean oracle comparisons executed (seed=", seed_s, " count=", count.to_string(), ")"), keep_work)
    } else {
        let cur_n = (if al_truthy(&(self_test)) { xaf_list_len(xaf_curated_cases()) } else { 0 });
        let tot = al_wrap((al_wrap((cur_n + count)) + jit_n));
        let ir_sk_note = concat("alien-ir-verify skipped ", ir_sk.to_string(), " sub-check(s)");
        let banner = if (ir_sk > 0) {
            (if stringp(skip_banner) { concat(skip_banner, "; ", ir_sk_note) } else { ir_sk_note })
        } else {
            skip_banner
        };
        xaf_cleanup_and_exit_opt(td, t0, banner, concat("cases=", tot.to_string(), " curated=", cur_n.to_string(), " random=", count.to_string(), " seed=", seed_s, " lean_oracles=", lean_c1.to_string(), (if al_truthy(&(lean_skip)) { concat("(SKIPPED: ", lean_skip_why, ")") } else { "" }), " air_eval=", air_c1.to_string(), " ir_verified=", ir_c1.to_string(), (if al_truthy(&(ir_skip)) { "(SKIPPED: alien-ir-verify not found)" } else { "" }), " ir_skips=", ir_sk.to_string(), " jit_batch=", jit_n.to_string(), " tier2_seccomp=", t2_n.to_string(), " jit_eval=", je_n.to_string(), " mismatches=0 crashes=0"), keep_work)
    }
}

/// Standalone alien-fuzz entrypoint: parse flags, preflight tools (failing closed on explicit --lean-bin/--lean/--lean-oracle), run serial/parallel suites, and report results.
// !caps: (!io !fs !exec !actors !try)
pub fn xa_cli_main() -> i64 {
    let t0 = sys_time_ns();
    let argv = tail(sys_argv());
    if al_truthy(&(xaf_t18_cli_intercept_p(argv))) {
        xaf_t18_cli_main(argv, t0)
    } else {
        let pres = xaf_parse_args_loop(argv, xaf_default_cfg());
        if head(pres).is_none() {
            print(concat("alien-fuzz: error: ", tail(pres)));
            2
        } else {
            let raw_cfg = tail(pres);
            let exp_lean_tool = raw_cfg.get("lean");
            let exp_ir_ver = raw_cfg.get("ir-verifier");
            let cfg0 = xaf_fill_defaults(raw_cfg);
            if al_truthy(&(cfg0.get("help"))) {
                xaf_print_help()
            } else {
                let self_test = cfg0.get("self-test");
                let raw_cnt = cfg0.get("count");
                let count = (if raw_cnt.is_none() { (if al_truthy(&(self_test)) { 15 } else { 25 }) } else { raw_cnt });
                let raw_jb = cfg0.get("jit-batch");
                let jit_n = (if raw_jb.is_none() { (if al_truthy(&(self_test)) { 40 } else { 60 }) } else { raw_jb });
                let exp_lean_bin = cfg0.get("lean-bin");
                let exp_lean_oracle = cfg0.get("lean-oracle");
                let lean_tool = cfg0.get("lean");
                let lean_tool_ok = xaf_executable_p(lean_tool);
                let exp_lean_bin_bad = ((!exp_lean_bin.is_none()) && (!al_truthy(&(xaf_executable_p(exp_lean_bin)))));
                let exp_lean_tool_bad = ((!exp_lean_tool.is_none()) && (!al_truthy(&(xaf_executable_p(exp_lean_tool)))));
                let exp_ir_ver_bad = ((!exp_ir_ver.is_none()) && (!al_truthy(&(xaf_executable_p(exp_ir_ver)))));
                let lean_bin = if (al_truthy(&(exp_lean_bin_bad)) ||
                        ((!al_truthy(&(self_test))) && (!al_truthy(&(exp_lean_oracle))) && exp_lean_bin.is_none())) {
                    None
                } else {
                    xaf_resolve_lean(exp_lean_bin)
                };
                let ir_ver = cfg0.get("ir-verifier");
                let ir_mode0 = cfg0.get("ir-verify-mode");
                let ir_mode = (if (al_truthy(&(self_test)) && al_eq(ir_mode0, sym("auto"))) { sym("on") } else { ir_mode0 });
                let ir_avail = xaf_executable_p(ir_ver);
                let want_ir = (if al_eq(ir_mode, sym("on")) { true } else { (if al_eq(ir_mode, sym("off")) { None } else { ir_avail }) });
                let comp = cfg0.get("compiler");
                let opt_bin = cfg0.get("opt");
                let eval_bin = cfg0.get("eval");
                let air_eval_bin = cfg0.get("air-eval");
                let jobs = cfg0.get("jobs");
                if al_truthy(&(exp_lean_bin_bad)) {
                    print(concat("alien-fuzz: --lean-bin not executable: ", exp_lean_bin));
                    1
                } else if al_truthy(&(exp_lean_tool_bad)) {
                    print(concat("alien-fuzz: --lean not executable: ", exp_lean_tool));
                    1
                } else if al_truthy(&(exp_ir_ver_bad)) {
                    print(concat("alien-fuzz: --ir-verifier not executable: ", exp_ir_ver));
                    1
                } else if (al_truthy(&(exp_lean_oracle)) && lean_bin.is_none()) {
                    print("alien-fuzz: --lean-oracle requested but lean binary not found");
                    1
                } else if (al_truthy(&(exp_lean_oracle)) && (!al_truthy(&(lean_tool_ok)))) {
                    print(concat("alien-fuzz: --lean-oracle requested but alien-lean not executable: ", lean_tool));
                    1
                } else if (!al_truthy(&(xaf_executable_p(comp)))) {
                    print(concat("alien-fuzz: compiler not executable: ", comp));
                    1
                } else if (!al_truthy(&(xaf_executable_p(opt_bin)))) {
                    print(concat("alien-fuzz: optimizer not executable: ", opt_bin));
                    1
                } else if (!al_truthy(&(xaf_executable_p(eval_bin)))) {
                    print(concat("alien-fuzz: evaluator not executable: ", eval_bin));
                    1
                } else if (!al_truthy(&(xaf_executable_p(air_eval_bin)))) {
                    print(concat("alien-fuzz: AIR evaluator not executable: ", air_eval_bin));
                    1
                } else if (al_eq(ir_mode, sym("on")) && (!al_truthy(&(ir_avail)))) {
                    print(concat("alien-fuzz: --ir-verify enabled but verifier not executable: ", ir_ver));
                    1
                } else if (al_truthy(&(self_test)) && (!al_truthy(&(xaf_ir_summary_self_test())))) {
                    print("alien-fuzz: IR summary parser self-test failed");
                    1
                } else if (al_truthy(&(self_test)) && (!al_truthy(&(xaf_lean_oracle_template_self_test())))) {
                    print("alien-fuzz: Lean oracle template self-test failed");
                    1
                } else {
                    let lean_skip = if al_truthy(&(self_test)) {
                        ((!al_truthy(&(exp_lean_oracle))) && (lean_bin.is_none() || (!al_truthy(&(lean_tool_ok)))))
                    } else {
                        None
                    };
                    let lean_skip_why = (if lean_bin.is_none() { "lean not found" } else { "alien-lean not found" });
                    let ir_skip = (al_eq(ir_mode, sym("auto")) && (!al_truthy(&(ir_avail))));
                    let _lsk = if al_truthy(&(lean_skip)) {
                        print(concat("[SKIP] Lean 4 differential oracle: ", lean_skip_why))
                    } else {
                        None
                    };
                    let _isk = if al_truthy(&(ir_skip)) {
                        print("[SKIP] Live IR CFG verifier: alien-ir-verify not found")
                    } else {
                        None
                    };
                    let skip_banner = (if (al_truthy(&(lean_skip)) && al_truthy(&(ir_skip))) { concat(lean_skip_why, "; alien-ir-verify not found") } else { (if al_truthy(&(lean_skip)) { concat(lean_skip_why, "; Lean oracle NOT verified") } else { (if al_truthy(&(ir_skip)) { "alien-ir-verify not found; IR verification NOT run" } else { true }) }) });
                    let want_lean = if (!lean_bin.is_none()) {
                        if al_truthy(&(lean_tool_ok)) {
                            (if al_truthy(&(exp_lean_oracle)) { exp_lean_oracle } else { self_test })
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let cfg1 = map_put(cfg0, "lean-bin", lean_bin);
                    let cfg2 = map_put(cfg1, "lean-oracle", want_lean);
                    let cfg = map_put(cfg2, "ir-verify", want_ir);
                    let keep_work = ((!cfg0.get("keep-workspace").is_none()) || (xaf_getenv("ALIEN_FUZZ_KEEP_WORK") == "1"));
                    let td_res = xaf_mktemp_dir();
                    if head(td_res).is_none() {
                        print(concat("alien-fuzz: ", tail(td_res)));
                        1
                    } else {
                        let td = tail(td_res);
                        let tr = xa_try(
                            (|| -> Vec<Val> {
                                let (run_err, lean_c1, ir_c1, air_c1, t2_n, je_n, ir_sk): (Option<String>, i64, i64, i64, i64, i64, i64) = if (jobs <= 1) {
                                xaf_run_serial(cfg, td, self_test, count, jit_n)
                            } else {
                                xaf_run_parallel(cfg, td, self_test, count, jit_n, jobs)
                            };
                                vec![run_err, lean_c1, ir_c1, air_c1, t2_n, je_n, ir_sk]
                            })
                        );
                        if (!(vecp(tr) && al_eq(al_at(tr, 0), sym("ok")))) {
                            xaf_cleanup_and_exit_opt(td, t0, None, concat("fuzz runtime error: ", (al_vec_get_or(tr, 1, None)).to_string(), " (seed=", cfg.get("seed").to_string(), ")"), keep_work)
                        } else {
                            xaf_finish_run(td, t0, cfg, self_test, count, jit_n, exp_lean_oracle, lean_skip, lean_skip_why, ir_skip, skip_banner, keep_work, al_at(tr, 1))
                        }
                    }
                }
            }
        }
    }
}

