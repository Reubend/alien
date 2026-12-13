// [Alien pure view (rust) | 22 fns, 0 structs | 5 effectful]
// effects: sys-exec=6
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

/// Helper that parses `src` via canonical try-parse-lisp and runs Typed Alien-S analysis + emission.
pub fn xal_as_translate_str(src: String, cfg: HashMap<String, Val>) -> XalRespair {
    let pr = try_parse_lisp(src);
    if (!(al_eq(al_at(pr, 0), sym("ok")))) {
        cons(None, concat("parse error: ", (al_at(pr, 1)).to_string()))
    } else {
        xal_let_ok(
            (amod(xal_as_analyze_module(al_at(pr, 1), cfg)))(),
            cons(true, xal_as_emit_module(amod, cfg))
        )
    }
}

/// Helper that verifies every `(src cfg expected-substr)` case in a negative list fails closed.
// local
fn xal_as_check_neg_cases(cases: Vec<Vec<Val>>, idx: i64) -> XalRespair {
    if cases.is_none() {
        cons(true, idx)
    } else {
        let c = head(cases);
        let src = nth(0, c);
        let cfg = nth(1, c);
        let want = nth(2, c);
        let r = xal_as_translate_str(src, cfg);
        if al_truthy(&(head(r))) {
            cons(None, concat("case ", idx.to_string(), " unexpectedly succeeded: ", src))
        } else if ((want.len() > 0) && (!(al_truthy(&(xal_str_contains_p(tail(r), want)))))) {
            cons(None, concat("case ", idx.to_string(), " wrong error '", tail(r), "' (expected '", want, "')"))
        } else {
            xal_as_check_neg_cases(tail(cases), al_wrap((idx + 1)))
        }
    }
}

/// Builds negative validation cases part 1: syntax, ABI, DAG, aliasing, ISR, name collisions, keywords, L4 dead-leaf.
// local
fn xal_as_neg_matrix_a() -> Vec<Vec<Val>> {
    let d = HashMap::new();
    let st = map_put(HashMap::new(), "standalone-leaves", true);
    let rk = map_put(HashMap::new(), "roots", vec!["keep"]);
    vec![
        vec!["(def rt_bad ((x i64)) -> i64 (return x))", d, "reserved leaf name"],
        vec!["(def main () -> i64 (return 0))", d, "reserved leaf name"],
        vec!["(def xa_bad () -> i64 (return 0))", d, "reserved leaf name"],
        vec![
            "(def foo-bar () -> i64 (return 1)) (def foo_bar () -> i64 (return 2))",
            d,
            "emitted Lean definition collision"
        ],
        vec!["(def end () -> i64 (return 0))", d, "Lean keyword"],
        vec!["(def none () -> i64 (return 0))", d, "Lean keyword"],
        vec!["(def match () -> i64 (return 0))", d, "Lean keyword"],
        vec!["(def oracle () -> i64 (return 0))", d, "AlienSModel prelude symbol"],
        vec!["(def io () -> i64 (return 0))", d, "AlienSModel prelude symbol"],
        vec!["(def fuel () -> i64 (return 0))", d, "collides with"],
        vec![
            "(def too_many ((a i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64)) -> i64 (return a))",
            d,
            "6 flattened ABI"
        ],
        vec![
            "(def too_many_sl ((a (slice u8)) (b (slice u8)) (c (slice u8)) (d i64)) -> i64 (return d))",
            d,
            "6 flattened ABI"
        ],
        vec![
            "(struct-layout S (a u8)) (def f () -> i64 (return (sizeof S)))",
            st,
            "not allowed in --standalone-leaves"
        ],
        vec![
            "(def a () -> i64 (return 1)) (def b () -> i64 (return (call-leaf a)))",
            st,
            "not allowed in --standalone-leaves"
        ],
        vec!["(def a () -> i64 (return (call-leaf a)))", d, "recursive call-leaf cycle"],
        vec![
            "(def a () -> i64 (return (call-leaf b))) (def b () -> i64 (return (call-leaf a)))",
            d,
            "recursive call-leaf cycle"
        ],
        vec![
            "(def cal ((a (slice u8 mut)) (b (slice u8 mut))) -> i64 (put! a 0 1) (put! b 0 2) (return 0)) (def top ((s (slice u8 mut))) -> i64 (return (call-leaf cal s s)))",
            d,
            "same slice twice"
        ],
        vec![
            "(def cal ((a (slice u8 mut)) (b (slice u8))) -> i64 (put! a 0 1) (return (at b 0))) (def top ((s (slice u8 mut))) -> i64 (return (call-leaf cal s s)))",
            d,
            "same slice twice"
        ],
        vec![
            "(def cal ((a (slice u8 mut))) -> i64 (put! a 0 1) (return 0)) (def top ((s (slice u8))) -> i64 (return (call-leaf cal s)))",
            d,
            "(slice u8 mut)"
        ],
        vec!["(def f ((x i64)) -> i64 (attrs isr) (return (popcnt x)))", d, "popcnt is not ISR-safe"],
        vec![
            "(def norm () -> i64 (return 1)) (def irq () -> i64 (attrs isr) (return (call-leaf norm)))",
            d,
            "ISR leaf cannot call non-ISR"
        ],
        vec!["(def fall ((x i64)) -> i64 (if (= x 0) (return 1)))", d, "missing return"],
        vec!["(def wfall ((x i64)) -> i64 (while (< x 10) (return 1)))", d, "missing return"],
        vec![
            "(def keep () -> i64 (return 1)) (def dead_bad ((x i64)) -> i64 (if (= x 0) (return 1)))",
            rk,
            "missing return"
        ],
        vec!["(def f () -> i64 (break) (return 0))", d, "break outside while"],
        vec!["(def f ((s (slice u8))) -> i64 (return (at-unchecked s 0)))", d, "at-unchecked fails closed"],
        vec!["(def f ((s (slice u8))) -> i64 (put! s 0 1) (return 0))", d, "(slice u8 mut)"],
        vec!["(def f ((x i64)) -> i64 (let ((a i64 1) (a i64 2)) (return a)))", d, "duplicate let binding"],
        vec!["(def f ((x i64)) -> i64 (let ((a i64 1) . 2) (return a)))", d, "unsupported statement let"],
        vec!["(def f ((x i64)) -> i64 (let* ((a i64 1) . 2) (return a)))", d, "unsupported statement let*"],
        vec!["(def f ((x i64)) -> i64 (let 123 (return x)))", d, "unsupported statement let"],
        vec!["(def f ((x i64)) -> i64 (return 1.5))", d, "f64"]
    ]
}

/// Builds negative validation cases part 2: mixed RAM+MMIO slices (direct & transitive, incl. at-unchecked) and ISA/sysreg gating.
// local
fn xal_as_neg_matrix_b() -> Vec<Vec<Val>> {
    let d = HashMap::new();
    let u = map_put(HashMap::new(), "model-unchecked", true);
    let a64 = map_put(HashMap::new(), "isa-oracle", "aarch64");
    let x64 = map_put(HashMap::new(), "isa-oracle", "x86-64");
    let ram = map_put(HashMap::new(), "mmio-model", "ram");
    vec![
        vec![
            "(def f ((s (slice u8))) -> i64 (return (+ (at s 0) (mmio-load-u32 s 0))))",
            d,
            "both RAM and MMIO"
        ],
        vec![
            "(def f ((s (slice u8))) -> i64 (return (+ (at-unchecked s 0) (mmio-load-u32 s 0))))",
            u,
            "both RAM and MMIO"
        ],
        vec![
            "(def r ((s (slice u8))) -> i64 (return (at s 0))) (def m ((s (slice u8))) -> i64 (return (mmio-load-u32 s 0))) (def both ((s (slice u8))) -> i64 (return (+ (call-leaf r s) (call-leaf m s))))",
            d,
            "both RAM and MMIO"
        ],
        vec![
            "(def f ((s (slice u8))) -> i64 (return (+ (at s 0) (mmio-load-u32 s 0))))",
            ram,
            "both RAM and MMIO"
        ],
        vec!["(def f () -> i64 (return (x64-rdtsc)))", d, "requires --isa-oracle"],
        vec!["(def f () -> i64 (return (a64-mrs MPIDR_EL1)))", d, "requires --isa-oracle"],
        vec!["(def f () -> i64 (return (x64-rdtsc)))", a64, "does not match --isa-oracle"],
        vec!["(def f () -> i64 (a64-isb) (return 0))", x64, "does not match --isa-oracle"],
        vec!["(def f () -> i64 (x64-hlt) (return 0))", x64, "excluded in v1"],
        vec!["(def f () -> i64 (a64-wfi) (return 0))", a64, "excluded in v1"],
        vec!["(def f ((a i64)) -> i64 (a64-dc-ivac a) (return 0))", a64, "excluded in v1"],
        vec![
            "(def f () -> i64 (let-mv ((r0 i64) (r1 i64) (r2 i64) (r3 i64)) (a64-hvc0 0 0 0 0) (return r0)))",
            a64,
            "excluded in v1"
        ],
        vec![
            "(def f () -> i64 (let-mv ((r0 i64) (r1 i64) (r2 i64) (r3 i64)) (a64-smc0 0 0 0 0) (return r0)))",
            a64,
            "excluded in v1"
        ],
        vec!["(def f () -> i64 (return (a64-mrs UNKNOWN_REG)))", a64, "disallowed or unknown"],
        vec!["(def f () -> i64 (return (a64-mrs ICC_EOIR1_EL1)))", a64, "cannot read write-only"],
        vec!["(def f () -> i64 (a64-msr! MPIDR_EL1 0) (return 0))", a64, "cannot write read-only"]
    ]
}

/// Builds a depth-`n` quoted-def append chain `(def d0 () (append (d1))) ...` to test strict depth < 16.
// local
fn xal_as_mk_depth_chain(i: i64, n: i64, acc: Vec<String>) -> String {
    if (i == n) {
        bytes_concat(reverse(cons(concat("(def d", n.to_string(), " () '((def ok () -> i64 (return 0))))"), acc)))
    } else {
        xal_as_mk_depth_chain(al_wrap((i + 1)), n, cons(concat("(def d", i.to_string(), " () (append (d", (al_wrap((i + 1))).to_string(), "))) "), acc))
    }
}

/// Builds a 13-level doubling diamond `(append (b_{i+1}) (b_{i+1}))` yielding 8192 forms (> 4096 cap) to test blowup protection.
// local
fn xal_as_mk_diamond(i: i64, n: i64, acc: Vec<String>) -> String {
    if (i == n) {
        bytes_concat(reverse(cons(concat("(def b", n.to_string(), " () '((def ok () -> i64 (return 0))))"), acc)))
    } else {
        let nx = (al_wrap((i + 1))).to_string();
        xal_as_mk_diamond(al_wrap((i + 1)), n, cons(concat("(def b", i.to_string(), " () (append (b", nx, ") (b", nx, "))) "), acc))
    }
}

/// Tests closed syntactic `--quoted-def` shapes: quote, append, standalone-leaves, cycles, depth >= 16, >4096 diamond blowup.
// local
fn xal_as_st_quoted_defs() -> XalRespair {
    let good_src = "(def a () '((def fa () -> i64 (return 1)))) (def b () '((def fb () -> i64 (return 2)))) (def ab () (append (a) (b)))";
    let ext1 = xal_as_extract_quoted_defs(al_at(try_parse_lisp(good_src), 1), vec!["ab"], None);
    let st_src = "(def rt1 () (xa-air-rt-s-expand '(def rt_ok () -> i64 (return 7))))";
    let pr2 = try_parse_lisp(st_src);
    let ext_st_bad = xal_as_extract_quoted_defs(al_at(pr2, 1), vec!["rt1"], None);
    let ext_st_ok = xal_as_extract_quoted_defs(al_at(pr2, 1), vec!["rt1"], true);
    let cyc_src = "(def c1 () (append (c2))) (def c2 () (append (c1)))";
    let ext_cyc = xal_as_extract_quoted_defs(al_at(try_parse_lisp(cyc_src), 1), vec!["c1"], None);
    let dyn_src = "(def d1 () (list 1 2))";
    let ext_dyn = xal_as_extract_quoted_defs(al_at(try_parse_lisp(dyn_src), 1), vec!["d1"], None);
    let dup_src = "(def x () '()) (def x () '())";
    let ext_dup = xal_as_extract_quoted_defs(al_at(try_parse_lisp(dup_src), 1), vec!["x"], None);
    let arg_src = "(def g (x) '())";
    let ext_arg = xal_as_extract_quoted_defs(al_at(try_parse_lisp(arg_src), 1), vec!["g"], None);
    let ext_d16 = xal_as_extract_quoted_defs(
        al_at(try_parse_lisp(xal_as_mk_depth_chain(0, 16, None)), 1),
        vec!["d0"],
        None
    );
    let ext_dia = xal_as_extract_quoted_defs(
        al_at(try_parse_lisp(xal_as_mk_diamond(0, 13, None)), 1),
        vec!["b0"],
        None
    );
    if (head(ext1).is_none() || (!(xal_proper_list_len(tail(ext1)) == 2))) {
        cons(None, "quoted-def append extraction failed")
    } else if al_truthy(&(head(ext_st_bad))) {
        cons(None, "xa-air-rt-s-expand should fail without --standalone-leaves")
    } else if (head(ext_st_ok).is_none() || (!(xal_proper_list_len(tail(ext_st_ok)) == 1))) {
        cons(None, "xa-air-rt-s-expand should succeed with --standalone-leaves")
    } else if (al_truthy(&(head(ext_cyc))) || (!(al_truthy(&(xal_str_contains_p(tail(ext_cyc), "cycle")))))) {
        cons(None, "quoted-def cycle was not rejected")
    } else if al_truthy(&(head(ext_dyn))) {
        cons(None, "dynamic quoted-def body was not rejected")
    } else if al_truthy(&(head(ext_dup))) {
        cons(None, "duplicate quoted-def name was not rejected")
    } else if al_truthy(&(head(ext_arg))) {
        cons(None, "non-zero-arity quoted-def was not rejected")
    } else if (al_truthy(&(head(ext_d16))) || (!(al_truthy(&(xal_str_contains_p(tail(ext_d16), "depth")))))) {
        cons(None, "quoted-def depth 16 was not rejected")
    } else if (al_truthy(&(head(ext_dia))) || (!(al_truthy(&(xal_str_contains_p(tail(ext_dia), "4096")))))) {
        cons(None, "quoted-def >4096 diamond blowup was not rejected")
    } else {
        cons(true, "9 quoted-def checks ok (incl. depth=16 & 4096 diamond cap)")
    }
}

/// Trims leading and trailing ASCII spaces/CR/tabs from a string slice.
// local
fn xal_as_trim_spaces(s: String) -> String {
    let n = s.len();
    let lo = xal_as_skip_ws_l(s, 0, n);
    let hi = xal_as_skip_ws_r(s, lo, n);
    (&s[lo..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Finds the first non-whitespace index in `s` starting at `i`.
// local
fn xal_as_skip_ws_l(s: String, i: i64, n: i64) -> i64 {
    if ((i >= n) || (!((al_at(s, i) == 32) || (al_at(s, i) == 9) || (al_at(s, i) == 13)))) {
        i
    } else {
        xal_as_skip_ws_l(s, al_wrap((i + 1)), n)
    }
}

/// Finds one past the last non-whitespace index in `s[lo..hi)`.
// local
fn xal_as_skip_ws_r(s: String, lo: i64, hi: i64) -> i64 {
    if ((hi <= lo) ||
        (!((al_at(s, al_wrap((hi - 1))) == 32) ||
            (al_at(s, al_wrap((hi - 1))) == 9) ||
            (al_at(s, al_wrap((hi - 1))) == 13)))) {
        hi
    } else {
        xal_as_skip_ws_r(s, lo, al_wrap((hi - 1)))
    }
}

/// Checks that every comma-separated axiom token inside `[...]` is strictly in `{propext, Classical.choice, Quot.sound}`.
// local
fn xal_as_check_ax_list(toks: Vec<String>) -> bool {
    if toks.is_none() {
        true
    } else {
        let ax = xal_as_trim_spaces(head(toks));
        if ((ax == "propext") || (ax == "Classical.choice") || (ax == "Quot.sound")) {
            xal_as_check_ax_list(tail(toks))
        } else {
            None
        }
    }
}

/// Splits string `s` at byte `sep` into a list of substrings.
// local
fn xal_as_split_byte(s: String, sep: i64, i: i64, start: i64, acc: Vec<String>) -> Vec<String> {
    if (i >= s.len()) {
        reverse(cons((&s[start..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else if (al_at(s, i) == sep) {
        xal_as_split_byte(s, sep, al_wrap((i + 1)), al_wrap((i + 1)), cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else {
        xal_as_split_byte(s, sep, al_wrap((i + 1)), start, acc)
    }
}

/// Audits every non-empty `#print axioms` output line, rejecting any unexpected axiom or non-axiom output.
// local
fn xal_as_audit_ax_lines(lines: Vec<String>, cnt: i64) -> i64 {
    if lines.is_none() {
        cnt
    } else {
        let ln = xal_as_trim_spaces(head(lines));
        if (ln.len() == 0) {
            xal_as_audit_ax_lines(tail(lines), cnt)
        } else if al_truthy(&(xal_str_contains_p(ln, " does not depend on any axioms"))) {
            xal_as_audit_ax_lines(tail(lines), al_wrap((cnt + 1)))
        } else if al_truthy(&(xal_str_contains_p(ln, " depends on axioms: ["))) {
            let lb = bytes_find_byte(ln, 0, 91);
            let rb = bytes_find_byte(ln, 0, 93);
            if ((lb < 0) || (rb <= lb) || (!(al_wrap((rb + 1)) == ln.len()))) {
                -1
            } else {
                let inner = (&ln[al_wrap((lb + 1))..rb] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let toks = xal_as_split_byte(inner, 44, 0, 0, None);
                if al_truthy(&(xal_as_check_ax_list(toks))) {
                    xal_as_audit_ax_lines(tail(lines), al_wrap((cnt + 1)))
                } else {
                    -1
                }
            }
        } else {
            -1
        }
    }
}

/// Strictly verifies Lean `#print axioms` output: empty stderr, >= `min-reports` reports, only standard Lean 4 axioms.
pub fn xal_as_axioms_strict_p(out: String, err: String, min_reports: i64) -> bool {
    if ((err.len() > 0) || al_truthy(&(xal_str_contains_p(out, "sorry")))) {
        None
    } else {
        let cnt = xal_as_audit_ax_lines(xal_as_split_byte(out, 10, 0, 0, None), 0);
        (cnt >= min_reports)
    }
}

/// Tests fence-only signatures across trace/ram/ram+isa, region-neutral `len`, `--roots`, L7 module names, and strict axiom audit.
// local
fn xal_as_st_modes_and_neutral() -> XalRespair {
    let fsrc = "(def fence_only () -> i64 (fence-seq) (return 0))";
    let r_tr = xal_as_translate_str(fsrc, map_put(HashMap::new(), "mmio-model", "trace"));
    let r_rm = xal_as_translate_str(fsrc, map_put(HashMap::new(), "mmio-model", "ram"));
    let r_ri = xal_as_translate_str(fsrc, map_put(map_put(HashMap::new(), "mmio-model", "ram"), "isa-oracle", "aarch64"));
    let nsrc = concat("(def slen ((s (slice u8))) -> i64 (return (len s)))\n", "(def both_ok ((r (slice u8)) (m (slice u8))) -> i64\n", "  (let* ((a i64 (+ (call-leaf slen r) (at r 0)))\n", "         (b i64 (+ (call-leaf slen m) (mmio-load-u32 m 0))))\n", "    (return (+ a b))))");
    let r_neu = xal_as_translate_str(nsrc, map_put(HashMap::new(), "mmio-model", "trace"));
    let usrc = "(def u ((s (slice u8))) -> i64 (return (at-unchecked s 0)))";
    let r_u = xal_as_translate_str(usrc, map_put(HashMap::new(), "model-unchecked", true));
    let rsrc = concat("(struct-layout Used (x u64)) (struct-layout Unused (y u64))\n", "(def dead () -> i64 (return (sizeof Unused)))\n", "(def keep () -> i64 (return (sizeof Used)))");
    let r_sh = xal_as_translate_str(rsrc, map_put(HashMap::new(), "roots", vec!["keep"]));
    let mod_ok = if al_truthy(&(xal_as_valid_lean_mod_p("Foo.Bar"))) {
        if (!al_truthy(&(xal_as_valid_lean_mod_p("Foo.end")))) {
            if al_truthy(&(xal_as_valid_lean_seg_p("AlienSModel"))) {
                (
                    (!al_truthy(&(xal_as_valid_lean_seg_p("Foo.Bar")))) &&
                    (!al_truthy(&(xal_as_valid_lean_seg_p("end"))))
                )
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let ax_ok = if al_truthy(&(xal_as_axioms_strict_p("'t1' depends on axioms: [propext, Quot.sound]\n't2' does not depend on any axioms\n", "", 2))) {
        (
            (!(al_truthy(&(xal_as_axioms_strict_p("'t1' depends on axioms: [propext, Lean.ofReduceBool]\n", "", 1))))) &&
            (!(al_truthy(&(xal_as_axioms_strict_p("'t1' depends on axioms: [myCustomAx]\n", "", 1)))))
        )
    } else {
        None
    };
    if (head(r_tr).is_none() ||
        (!(al_truthy(&(xal_str_contains_p(al_at(tail(r_tr), 0), "def fence_only {σ : Type}")))))) {
        cons(None, "fence_only trace mode should thread IoEnv")
    } else if (head(r_rm).is_none() ||
        al_truthy(&(xal_str_contains_p(al_at(tail(r_rm), 0), "def fence_only {σ : Type}"))) ||
        (!(al_truthy(&(xal_str_contains_p(al_at(tail(r_rm), 0), "def fence_only : SRes Word (Unit)")))))) {
        cons(None, "fence_only ram mode should be pure Unit without IoEnv")
    } else if (head(r_ri).is_none() ||
        (!(al_truthy(&(xal_str_contains_p(al_at(tail(r_ri), 0), "def fence_only {σ : Type}")))))) {
        cons(None, "fence_only ram+isa mode should thread IoEnv")
    } else if head(r_neu).is_none() {
        cons(None, concat("region-neutral len helper failed: ", tail(r_neu)))
    } else if (head(r_u).is_none() ||
        (!(al_truthy(&(xal_str_contains_p(al_at(tail(r_u), 0), "PROVENANCE: --model-unchecked-as-checked")))))) {
        cons(None, "at-unchecked provenance comment missing")
    } else if (head(r_sh).is_none() ||
        al_truthy(&(xal_str_contains_p(al_at(tail(r_sh), 0), "def dead"))) ||
        al_truthy(&(xal_str_contains_p(al_at(tail(r_sh), 0), "unused_sizeof"))) ||
        (!(al_truthy(&(xal_str_contains_p(al_at(tail(r_sh), 0), "used_sizeof")))))) {
        cons(None, "--roots dependency shaking failed")
    } else if (!al_truthy(&(mod_ok))) {
        cons(None, "L7 Lean module/prelude-module keyword or dotted validation failed")
    } else if (!al_truthy(&(ax_ok))) {
        cons(None, "strict #print axioms allowlist parser failed")
    } else {
        cons(true, "fence trace/ram/ram+isa, neutral len, provenance, --roots, L7 mod, strict axioms ok")
    }
}

/// Alien-S source program covering structs, mut->ro, callee-trap wb, CAS spinlock, short-circuit, MMIO+ISA, and variable-capture immunity.
// local
fn xal_as_live_kernel_src() -> String {
    concat("(struct-layout MyRec (a u8) (b u16) (c u32) (d u64))\n", "(struct-layout :packed MyPRec (a u8) (b u16))\n", "(def slen ((s (slice u8))) -> i64 (return (len s)))\n", "(def bump ((s (slice u8 mut))) -> i64 (put! s 0 (+ (at s 0) 1)) (return (at s 0)))\n", "(def read0 ((s (slice u8))) -> i64 (return (at s 0)))\n", "(def mut_to_ro ((w (slice u8 mut))) -> i64\n", "  (let ((v1 i64 (call-leaf bump w)))\n", "    (return (+ v1 (call-leaf read0 w)))))\n", "(def trap_after_write ((a (slice u8 mut))) -> i64\n", "  (put! a 0 99)\n", "  (return (at a 999)))\n", "(def caller_trap_wb ((a (slice u8 mut)) (b (slice u8 mut))) -> i64\n", "  (put! b 0 77)\n", "  (return (call-leaf trap_after_write a)))\n", "(def spin_lock ((lock (slice u8 mut))) -> i64 (attrs isr)\n", "  (let ((spins i64 0))\n", "    (while (!= (atomic-cas-u64! lock 0 0 1) 0)\n", "      (set! spins (+ spins 1)))\n", "    (return (+ spins (popcnt-swar 255)))))\n", "(def sc_and ((a (slice u8 mut))) -> i64\n", "  (if (and (= (atomic-xadd-u64! a 0 5) 999) (= (atomic-xadd-u64! a 0 100) 0))\n", "    (return 1)\n", "    (return 0)))\n", "(def shadow_let ((x i64)) -> i64\n", "  (let ((x i64 10) (y i64 x))\n", "    (let ((x i64 20))\n", "      (set! x 30))\n", "    (return (+ x y))))\n", "(def cap_x1 ((x i64) (x_1 i64)) -> i64\n", "  (let ((y i64 x_1))\n", "    (set! x (+ x 1))\n", "    (return (+ x_1 y))))\n", "(def cap_dash ((a-b i64) (a_b i64)) -> i64\n", "  (return (+ (* a-b 10) a_b)))\n", "(def cap_resv ((oracle i64) (p_oracle i64) (_x i64) (p_x i64) (none i64) (some i64)) -> i64\n", "  (return (+ (+ (+ oracle p_oracle) (+ _x p_x)) (+ none some))))\n", "(def cap_bitvec ((|BitVec| i64) (|Nat| i64) (io i64) (fuel i64)) -> i64\n", "  (while (> fuel 0)\n", "    (set! fuel (- fuel 1))\n", "    (set! io (+ io 1)))\n", "  (return (+ (+ |BitVec| |Nat|) io)))\n", "(def le_struct ((buf (slice u8 mut))) -> i64\n", "  (field-put! MyRec b buf 0 513)\n", "  (return (+ (field-get MyRec b buf 0) (+ (sizeof MyRec) (sizeof MyPRec)))))\n", "(def mixed_mmio_isa ((regs (slice u8 mut)) (ram (slice u8))) -> i64\n", "  (let* ((n1 i64 (call-leaf slen regs))\n", "         (n2 i64 (call-leaf slen ram))\n", "         (m0 i64 (mmio-load-u32 regs 0))\n", "         (sr i64 (a64-mrs mpidr_el1)))\n", "    (a64-isb)\n", "    (mmio-put-u32! regs 4 (bit-or m0 (bit-and sr 255)))\n", "    (return (+ n1 n2))))\n")
}

/// Lean 4 kernel theorems verifying operational semantics and variable-capture immunity of the extracted suite.
// local
fn xal_as_live_kernel_checks() -> String {
    concat("\nopen AlienSModel\n", "private def mkSlice (b l : Word) (f : Nat → UInt8) : Slice := { base := b, len := l, data := f }\n", "private def zSlice (b l : Word) : Slice := mkSlice b l (fun _ => 0)\n", "theorem st_mut_to_ro :\n", "    (match AlienSSelfTest.mut_to_ro (mkSlice 0#64 4#64 (fun i => if i == 0 then 10 else 0)) with\n", "    | SRes.ok v s' => v == 22#64 && s'.data 0 == 11\n", "    | _ => false) = true := rfl\n", "theorem st_callee_trap_wb :\n", "    (match AlienSSelfTest.caller_trap_wb (zSlice 0#64 4#64) (zSlice 64#64 4#64) with\n", "    | SRes.trap (a', b') => a'.data 0 == 99 && b'.data 0 == 77\n", "    | _ => false) = true := rfl\n", "theorem st_spin_lock_cas :\n", "    (match AlienSSelfTest.spin_lock_loop_0 2 0#64 (zSlice 0#64 8#64) with\n", "    | SRes.ok (Flow.next sp) s' => sp == 0#64 && s'.data 0 == 1\n", "    | _ => false) = true := rfl\n", "theorem st_align_trap_1_7 :\n", "    (match Slice.atomicLoadAcq (zSlice 1#64 16#64) 7#64 with\n", "    | none => true\n", "    | some _ => false) = true := rfl\n", "theorem st_sc_and_lhs_mut :\n", "    (match AlienSSelfTest.sc_and (zSlice 0#64 8#64) with\n", "    | SRes.ok v s' => v == 0#64 && s'.data 0 == 5\n", "    | _ => false) = true := rfl\n", "theorem st_shadow_let :\n", "    (match AlienSSelfTest.shadow_let 7#64 with\n", "    | SRes.ok v () => v == 17#64\n", "    | _ => false) = true := rfl\n", "theorem st_cap_x1 :\n", "    (match AlienSSelfTest.cap_x1 5#64 7#64 with\n", "    | SRes.ok v () => v == 14#64\n", "    | _ => false) = true := rfl\n", "theorem st_cap_dash :\n", "    (match AlienSSelfTest.cap_dash 3#64 4#64 with\n", "    | SRes.ok v () => v == 34#64\n", "    | _ => false) = true := rfl\n", "theorem st_cap_resv :\n", "    (match AlienSSelfTest.cap_resv 1#64 2#64 3#64 4#64 5#64 6#64 with\n", "    | SRes.ok v () => v == 21#64\n", "    | _ => false) = true := rfl\n", "theorem st_cap_bitvec :\n", "    (match AlienSSelfTest.cap_bitvec_loop_0 10 3#64 5#64 with\n", "    | SRes.ok (Flow.next (f', io')) () => f' == 0#64 && io' == 8#64\n", "    | _ => false) = true := rfl\n", "theorem st_le_struct :\n", "    (match AlienSSelfTest.le_struct (zSlice 0#64 32#64) with\n", "    | SRes.ok v s' => v == 532#64 && s'.data 2 == 1 && s'.data 3 == 2\n", "    | _ => false) = true := rfl\n", "private def testOracle : Unit → IoOp → IoReply × Unit\n", "  | (), .mmioLoad _ _ _ => (.word 0x100#64, ())\n", "  | (), .a64Mrs _ => (.word 0x42#64, ())\n", "  | (), _ => (.unit, ())\n", "theorem st_mixed_mmio_isa_order :\n", "    (match AlienSSelfTest.mixed_mmio_isa (zSlice 0x1000#64 16#64) (zSlice 0x2000#64 8#64) testOracle ⟨(), []⟩ with\n", "    | SRes.ok v io' =>\n", "      v == 24#64 &&\n", "      io'.events == [\n", "        IoEvent.mmioLoad 0x1000#64 4 0#64 0x100#64,\n", "        IoEvent.a64Mrs \"MPIDR_EL1\" 0x42#64,\n", "        IoEvent.a64Isb,\n", "        IoEvent.mmioStore 0x1000#64 4 4#64 0x142#64\n", "      ]\n", "    | _ => false) = true := rfl\n", "#print axioms AlienSModel.sPopcntSwar_eq_sPopcnt\n", "#print axioms st_mut_to_ro\n", "#print axioms st_callee_trap_wb\n", "#print axioms st_spin_lock_cas\n", "#print axioms st_sc_and_lhs_mut\n", "#print axioms st_cap_x1\n", "#print axioms st_cap_dash\n", "#print axioms st_cap_resv\n", "#print axioms st_cap_bitvec\n", "#print axioms st_mixed_mmio_isa_order\n")
}

/// Runs Lean 4 with `-DwarningAsError=true` in private `tmp-dir` with isolated `LEAN_PATH`.
// !caps: !exec
pub fn xal_as_run_lean_strict(lean_bin: String, tmp_dir: String, path: String, use_lp: bool, out_olean: Option<String>) -> Vec<Val> {
    let args = vec![lean_bin, "-DwarningAsError=true", concat("--root=", tmp_dir)];
    let cmd = append(args, (if out_olean.is_none() { vec![path] } else { vec!["-o", out_olean, path] }));
    let lp = (if al_truthy(&(use_lp)) { tmp_dir } else { "" });
    sys_exec(
        append(
            vec![
                "/bin/sh",
                "-c",
                "if [ -n \"$1\" ]; then LEAN_PATH=\"$1\"; export LEAN_PATH; else unset LEAN_PATH; fi; shift; exec -- \"$@\"",
                "_",
                lp
            ],
            cmd
        ),
        ""
    )
}

/// Runs the live `alien-lean` binary via `/bin/sh` so relative or PATH-resolved `argv[0]` executes cleanly without stderr leakage.
// local
// !caps: (!io !exec)
fn xal_as_exec_self(args: Vec<String>) -> Vec<Val> {
    sys_exec(append(vec!["/bin/sh", "-c", "exec -- \"$@\"", "_", head(sys_argv())], args), "")
}

/// Exercises the REAL CLI `--check` path (exact match exits 0, 1-byte tamper exits 1) and L7 CLI flag checks via subprocess.
// local
// !caps: (!io !fs !exec !try)
fn xal_as_st_cli_check(as_dir: String, src: String) -> bool {
    let src_path = concat(as_dir, "/cli_check.aln");
    let out_path = concat(as_dir, "/cli_check.lean");
    let _ws = write_file(src_path, src);
    let base = vec![
        "--alien-s",
        "--file",
        src_path,
        "--out",
        out_path,
        "--module",
        "AlienSSelfTest",
        "--import-prelude",
        "--mmio-model",
        "trace",
        "--isa-oracle",
        "aarch64"
    ];
    let ex_gen = xal_as_exec_self(base);
    let gen_ok = (if (nth(0, ex_gen) == 0) { xal_regular_file_p(out_path) } else { None });
    let ex_ok = if al_truthy(&(gen_ok)) {
        xal_as_exec_self(append(base, vec!["--check"]))
    } else {
        vec![1, "", "gen failed"]
    };
    let _wt = if al_truthy(&(gen_ok)) {
        write_file(out_path, concat(read_file(out_path), " "))
    } else {
        None
    };
    let ex_bad = if al_truthy(&(gen_ok)) {
        xal_as_exec_self(append(base, vec!["--check"]))
    } else {
        vec![0, "", ""]
    };
    let ex_m = xal_as_exec_self(vec!["--alien-s", "--file", src_path, "--module", "Foo.end"]);
    let ex_p = xal_as_exec_self(vec!["--alien-s", "--file", src_path, "--import-prelude", "--prelude-module", "Foo.Bar"]);
    let pure_p = concat(as_dir, "/pure_mod.aln");
    let _wp = write_file(pure_p, "(def f ((x i64)) -> i64 (+ x 1))\n");
    let ex_pm = xal_as_exec_self(vec!["--file", pure_p, "--module", "Bad\naxiom evil : False"]);
    let badlet_p = concat(as_dir, "/bad_let.aln");
    let _wb = write_file(badlet_p, "(def f () (let (x) x))\n");
    let ex_bl = xal_as_exec_self(vec!["--file", badlet_p]);
    let bl_ok = ((!(nth(0, ex_bl) == 0)) && (!(al_truthy(&(xal_str_contains_p(nth(2, ex_bl), "Backtrace"))))));
    let sym_tgt = concat(as_dir, "/sym_tgt.txt");
    let sym_out = concat(as_dir, "/sym.out");
    let _wtgt = write_file(sym_tgt, "KEEP");
    let _wln = sys_exec(vec!["/bin/ln", "-s", sym_tgt, sym_out], "");
    let ex_sym = xal_as_exec_self(vec!["--file", pure_p, "--out", sym_out]);
    let sym_ok = ((!(nth(0, ex_sym) == 0)) && (read_file(sym_tgt) == "KEEP"));
    let ex_ali = xal_as_exec_self(vec!["--file", pure_p, "--out", pure_p]);
    let ali_ok = (if (!(nth(0, ex_ali) == 0)) { xal_str_contains_p(read_file(pure_p), "(def f") } else { None });
    let col_dir = concat(as_dir, "/c:dir");
    let col_src = concat(col_dir, "/col_src.aln");
    let _mkc = sys_mkdir(col_dir);
    let _wc = write_file(col_src, src);
    let ex_cali = xal_as_exec_self(vec!["--alien-s", "--source", concat(col_src, ":add_one"), "--out", col_src]);
    let cali_ok = ((!(nth(0, ex_cali) == 0)) && (read_file(col_src) == src));
    let ex_cplain = xal_as_exec_self(vec![
        "--alien-s",
        "--source",
        col_src,
        "--module",
        "AlienSSelfTest",
        "--import-prelude",
        "--mmio-model",
        "trace",
        "--isa-oracle",
        "aarch64"
    ]);
    let cplain_ok = (nth(0, ex_cplain) == 0);
    let nr_path = concat(col_dir, "/no_read.aln");
    let _wnr = write_file(nr_path, src);
    let _ch0 = sys_exec(vec!["/bin/chmod", "000", nr_path], "");
    let ex_nr = xal_as_exec_self(vec!["--alien-s", "--file", nr_path]);
    let _ch6 = sys_exec(vec!["/bin/chmod", "644", nr_path], "");
    let nr_ok = ((!(nth(0, ex_nr) == 0)) && (!(al_truthy(&(xal_str_contains_p(nth(2, ex_nr), "Backtrace"))))));
    let ex_jb = xal_as_exec_self(vec!["--jobs", "999999999999999999999999999999"]);
    let jb_ok = (nth(0, ex_jb) == 2);
    let ex_dir = xal_as_exec_self(vec!["--file", pure_p, "--out", as_dir]);
    let dir_ok = ((!(nth(0, ex_dir) == 0)) && (!(al_truthy(&(xal_str_contains_p(nth(2, ex_dir), "Backtrace"))))));
    let ex_dd = xal_as_exec_self(vec!["--file", pure_p, "--", "--bogus"]);
    let dd_ok = (!(nth(0, ex_dd) == 0));
    let fifo_p = concat(as_dir, "/in.fifo");
    let loop_a = concat(as_dir, "/eloop_a");
    let loop_b = concat(as_dir, "/eloop_b");
    let _mkfe = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "mkfifo \"$1\" && ln -s \"$3\" \"$2\" && ln -s \"$2\" \"$3\"",
            "_",
            fifo_p,
            loop_a,
            loop_b
        ],
        ""
    );
    let ex_fifo = xal_as_exec_self(vec!["--file", fifo_p]);
    let ex_loop = xal_as_exec_self(vec!["--file", loop_a]);
    let fe_ok = (
        (!(nth(0, ex_fifo) == 0)) &&
        (
            (!(al_truthy(&(xal_str_contains_p(nth(2, ex_fifo), "Backtrace"))))) &&
            (
                (!(nth(0, ex_loop) == 0)) &&
                (
                    (!(al_truthy(&(xal_str_contains_p(nth(2, ex_loop), "Backtrace"))))) &&
                    (
                        (!al_truthy(&(xal_regular_file_p(fifo_p)))) &&
                        (
                            (!al_truthy(&(xal_regular_file_p(loop_a)))) &&
                            ((!al_truthy(&(xal_executable_p(fifo_p)))) && (!al_truthy(&(xal_executable_p(loop_a)))))
                        )
                    )
                )
            )
        )
    );
    let ok = if al_truthy(&(gen_ok)) {
        if (nth(0, ex_ok) == 0) {
            if (!(nth(0, ex_bad) == 0)) {
                if (!(nth(0, ex_m) == 0)) {
                    if (!(nth(0, ex_p) == 0)) {
                        if (!(nth(0, ex_pm) == 0)) {
                            if al_truthy(&(bl_ok)) {
                                if al_truthy(&(sym_ok)) {
                                    if al_truthy(&(ali_ok)) {
                                        if al_truthy(&(cali_ok)) {
                                            if al_truthy(&(cplain_ok)) {
                                                if al_truthy(&(nr_ok)) {
                                                    if al_truthy(&(jb_ok)) {
                                                        (if al_truthy(&(dir_ok)) { (if al_truthy(&(dd_ok)) { fe_ok } else { None }) } else { None })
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
    };
    xal_st_report(
        "alien-s-cli-check-and-flags",
        ok,
        if al_truthy(&(ok)) {
            "real CLI --check match=0, 1-byte tamper!=0, bad --module/--prelude-module rejected"
        } else {
            concat("gen=", (nth(0, ex_gen)).to_string(), " ok=", (nth(0, ex_ok)).to_string(), " bad=", (nth(0, ex_bad)).to_string(), " mod=", (nth(0, ex_m)).to_string(), " pre=", (nth(0, ex_p)).to_string(), " err=", nth(2, ex_gen))
        }
    )
}

/// Runs real `--import-prelude --verify-lean` CLI path + live Lean 4.36.0 kernel verification with strict axiom audit.
// local
// !caps: (!io !fs !exec !try)
fn xal_as_st_live_lean(lean_bin: Option<String>, tmp_dir: String) -> (bool, i64) {
    let as_dir = concat(tmp_dir, "/alien_s_st");
    let _mk = sys_mkdir(as_dir);
    let src = xal_as_live_kernel_src();
    let dk = xal_as_st_cli_check(as_dir, src);
    let cfg = map_put(map_put(map_put(map_put(HashMap::new(), "module", "AlienSSelfTest"), "import-prelude", true), "mmio-model", "trace"), "isa-oracle", "aarch64");
    let tr = xal_as_translate_str(src, cfg);
    if head(tr).is_none() {
        cons((if al_truthy(&(dk)) { xal_st_report("alien-s-live-lean4", None, tail(tr)) } else { None }), 0)
    } else if lean_bin.is_none() {
        cons((if al_truthy(&(dk)) { xal_st_skip("alien-s-live-lean4") } else { None }), 1)
    } else {
        let emitted = al_at(tail(tr), 0);
        let vopts = map_put(HashMap::new(), "lean", lean_bin);
        let vcli = xal_as_verify_lean(vopts, "AlienSSelfTest", emitted, true, "AlienSModel");
        let pre_lean = concat(as_dir, "/AlienSModel.lean");
        let pre_olean = concat(as_dir, "/AlienSModel.olean");
        let _wp = write_file(pre_lean, xal_as_emit_prelude_standalone("AlienSModel"));
        let ex_pre = xal_as_run_lean_strict(lean_bin, as_dir, pre_lean, None, pre_olean);
        let test_lean = concat(as_dir, "/AlienSSelfTest.lean");
        let full_src = concat(emitted, xal_as_live_kernel_checks());
        let _wt = write_file(test_lean, full_src);
        let ex_t = if (nth(0, ex_pre) == 0) {
            xal_as_run_lean_strict(lean_bin, as_dir, test_lean, true, None)
        } else {
            ex_pre
        };
        let rc = nth(0, ex_t);
        let out = nth(1, ex_t);
        let err = nth(2, ex_t);
        let ax_ok = xal_as_axioms_strict_p(out, err, 10);
        let ok = if al_truthy(&(head(vcli))) {
            (if (nth(0, ex_pre) == 0) { (if (rc == 0) { ax_ok } else { None }) } else { None })
        } else {
            None
        };
        cons(
            if al_truthy(&(dk)) {
                xal_st_report(
                    "alien-s-live-lean4",
                    ok,
                    if al_truthy(&(ok)) {
                        concat("exit=0 warnings=0 axioms=strict(10) verify-lean=ok import-prelude=AlienSModel lines=", (al_at(al_at(tail(tr), 1), 4)).to_string())
                    } else {
                        concat("vcli=", (if al_truthy(&(head(vcli))) { "ok" } else { tail(vcli) }), " rc=", rc.to_string(), " ax=", (if al_truthy(&(ax_ok)) { "ok" } else { "bad" }), " out=", out, " err=", err)
                    }
                )
            } else {
                None
            },
            0
        )
    }
}

/// Runs all Typed Alien-S extractor self-tests (negative validation, quoted-def, modes, real CLI --check, live Lean 4).
// !caps: (!io !fs !exec !try)
pub fn xal_st_run_alien_s(lean_bin: Option<String>, tmp_dir: String) -> (bool, i64) {
    let na = xal_as_check_neg_cases(xal_as_neg_matrix_a(), 0);
    let nb = xal_as_check_neg_cases(xal_as_neg_matrix_b(), 0);
    let k_neg = xal_st_report(
        "alien-s-negative-validation",
        (if al_truthy(&(head(na))) { head(nb) } else { None }),
        (if (al_truthy(&(head(na))) && al_truthy(&(head(nb)))) { concat("rejected=", (al_wrap((tail(na) + tail(nb)))).to_string(), " (syntax/ABI/DAG/alias/ISR/collisions/keywords/L4-dead-leaf/RAM+MMIO/ISA/sysreg)") } else { (if head(na).is_none() { tail(na) } else { tail(nb) }) })
    );
    let qd = xal_as_st_quoted_defs();
    let k_qd = xal_st_report("alien-s-quoted-defs", head(qd), tail(qd));
    let md = xal_as_st_modes_and_neutral();
    let k_md = xal_st_report("alien-s-modes-and-neutral", head(md), tail(md));
    let lv = xal_as_st_live_lean(lean_bin, tmp_dir);
    cons(
        if al_truthy(&(k_neg)) {
            (if al_truthy(&(k_qd)) { (if al_truthy(&(k_md)) { head(lv) } else { None }) } else { None })
        } else {
            None
        },
        tail(lv)
    )
}

