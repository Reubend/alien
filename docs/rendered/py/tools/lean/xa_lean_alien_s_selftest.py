# [Alien pure view (python) | 22 fns, 0 structs | 5 effectful]
# effects: sys-exec=6
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Helper that parses `src` via canonical try-parse-lisp and runs Typed Alien-S analysis + emission.
def xal_as_translate_str(src: str, cfg: dict[str, Any]) -> XalRespair:
    pr = try_parse_lisp(src)
    if (not al_eq(al_at(pr, 0), sym("ok"))):
        return cons(None, ("parse error: " + str(al_at(pr, 1))))
    else:
        return xal_let_ok(
            (amod(xal_as_analyze_module(al_at(pr, 1), cfg)))(),
            cons(True, xal_as_emit_module(amod, cfg))
        )

# Helper that verifies every `(src cfg expected-substr)` case in a negative list fails closed.
# local
def xal_as_check_neg_cases(cases: list[list[Any]], idx: int) -> XalRespair:
    if (cases is None):
        return cons(True, idx)
    else:
        c = head(cases)
        src = nth(0, c)
        cfg = nth(1, c)
        want = nth(2, c)
        r = xal_as_translate_str(src, cfg)
        if al_truthy(head(r)):
            return cons(None, ("case " + str(idx) + " unexpectedly succeeded: " + src))
        elif ((al_len(want) > 0) and (not al_truthy(xal_str_contains_p(tail(r), want)))):
            return cons(None, ("case " + str(idx) + " wrong error '" + tail(r) + "' (expected '" + want + "')"))
        else:
            return xal_as_check_neg_cases(tail(cases), al_wrap((idx + 1)))

# Builds negative validation cases part 1: syntax, ABI, DAG, aliasing, ISR, name collisions, keywords, L4 dead-leaf.
# local
def xal_as_neg_matrix_a() -> list[list[Any]]:
    d = {}
    st = map_put({}, "standalone-leaves", True)
    rk = map_put({}, "roots", ["keep"])
    return [
        ["(def rt_bad ((x i64)) -> i64 (return x))", d, "reserved leaf name"],
        ["(def main () -> i64 (return 0))", d, "reserved leaf name"],
        ["(def xa_bad () -> i64 (return 0))", d, "reserved leaf name"],
        [
            "(def foo-bar () -> i64 (return 1)) (def foo_bar () -> i64 (return 2))",
            d,
            "emitted Lean definition collision"
        ],
        ["(def end () -> i64 (return 0))", d, "Lean keyword"],
        ["(def none () -> i64 (return 0))", d, "Lean keyword"],
        ["(def match () -> i64 (return 0))", d, "Lean keyword"],
        ["(def oracle () -> i64 (return 0))", d, "AlienSModel prelude symbol"],
        ["(def io () -> i64 (return 0))", d, "AlienSModel prelude symbol"],
        ["(def fuel () -> i64 (return 0))", d, "collides with"],
        [
            "(def too_many ((a i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64)) -> i64 (return a))",
            d,
            "6 flattened ABI"
        ],
        [
            "(def too_many_sl ((a (slice u8)) (b (slice u8)) (c (slice u8)) (d i64)) -> i64 (return d))",
            d,
            "6 flattened ABI"
        ],
        [
            "(struct-layout S (a u8)) (def f () -> i64 (return (sizeof S)))",
            st,
            "not allowed in --standalone-leaves"
        ],
        [
            "(def a () -> i64 (return 1)) (def b () -> i64 (return (call-leaf a)))",
            st,
            "not allowed in --standalone-leaves"
        ],
        ["(def a () -> i64 (return (call-leaf a)))", d, "recursive call-leaf cycle"],
        [
            "(def a () -> i64 (return (call-leaf b))) (def b () -> i64 (return (call-leaf a)))",
            d,
            "recursive call-leaf cycle"
        ],
        [
            "(def cal ((a (slice u8 mut)) (b (slice u8 mut))) -> i64 (put! a 0 1) (put! b 0 2) (return 0)) (def top ((s (slice u8 mut))) -> i64 (return (call-leaf cal s s)))",
            d,
            "same slice twice"
        ],
        [
            "(def cal ((a (slice u8 mut)) (b (slice u8))) -> i64 (put! a 0 1) (return (at b 0))) (def top ((s (slice u8 mut))) -> i64 (return (call-leaf cal s s)))",
            d,
            "same slice twice"
        ],
        [
            "(def cal ((a (slice u8 mut))) -> i64 (put! a 0 1) (return 0)) (def top ((s (slice u8))) -> i64 (return (call-leaf cal s)))",
            d,
            "(slice u8 mut)"
        ],
        ["(def f ((x i64)) -> i64 (attrs isr) (return (popcnt x)))", d, "popcnt is not ISR-safe"],
        [
            "(def norm () -> i64 (return 1)) (def irq () -> i64 (attrs isr) (return (call-leaf norm)))",
            d,
            "ISR leaf cannot call non-ISR"
        ],
        ["(def fall ((x i64)) -> i64 (if (= x 0) (return 1)))", d, "missing return"],
        ["(def wfall ((x i64)) -> i64 (while (< x 10) (return 1)))", d, "missing return"],
        [
            "(def keep () -> i64 (return 1)) (def dead_bad ((x i64)) -> i64 (if (= x 0) (return 1)))",
            rk,
            "missing return"
        ],
        ["(def f () -> i64 (break) (return 0))", d, "break outside while"],
        ["(def f ((s (slice u8))) -> i64 (return (at-unchecked s 0)))", d, "at-unchecked fails closed"],
        ["(def f ((s (slice u8))) -> i64 (put! s 0 1) (return 0))", d, "(slice u8 mut)"],
        ["(def f ((x i64)) -> i64 (let ((a i64 1) (a i64 2)) (return a)))", d, "duplicate let binding"],
        ["(def f ((x i64)) -> i64 (let ((a i64 1) . 2) (return a)))", d, "unsupported statement let"],
        ["(def f ((x i64)) -> i64 (let* ((a i64 1) . 2) (return a)))", d, "unsupported statement let*"],
        ["(def f ((x i64)) -> i64 (let 123 (return x)))", d, "unsupported statement let"],
        ["(def f ((x i64)) -> i64 (return 1.5))", d, "f64"]
    ]

# Builds negative validation cases part 2: mixed RAM+MMIO slices (direct & transitive, incl. at-unchecked) and ISA/sysreg gating.
# local
def xal_as_neg_matrix_b() -> list[list[Any]]:
    d = {}
    u = map_put({}, "model-unchecked", True)
    a64 = map_put({}, "isa-oracle", "aarch64")
    x64 = map_put({}, "isa-oracle", "x86-64")
    ram = map_put({}, "mmio-model", "ram")
    return [
        [
            "(def f ((s (slice u8))) -> i64 (return (+ (at s 0) (mmio-load-u32 s 0))))",
            d,
            "both RAM and MMIO"
        ],
        [
            "(def f ((s (slice u8))) -> i64 (return (+ (at-unchecked s 0) (mmio-load-u32 s 0))))",
            u,
            "both RAM and MMIO"
        ],
        [
            "(def r ((s (slice u8))) -> i64 (return (at s 0))) (def m ((s (slice u8))) -> i64 (return (mmio-load-u32 s 0))) (def both ((s (slice u8))) -> i64 (return (+ (call-leaf r s) (call-leaf m s))))",
            d,
            "both RAM and MMIO"
        ],
        [
            "(def f ((s (slice u8))) -> i64 (return (+ (at s 0) (mmio-load-u32 s 0))))",
            ram,
            "both RAM and MMIO"
        ],
        ["(def f () -> i64 (return (x64-rdtsc)))", d, "requires --isa-oracle"],
        ["(def f () -> i64 (return (a64-mrs MPIDR_EL1)))", d, "requires --isa-oracle"],
        ["(def f () -> i64 (return (x64-rdtsc)))", a64, "does not match --isa-oracle"],
        ["(def f () -> i64 (a64-isb) (return 0))", x64, "does not match --isa-oracle"],
        ["(def f () -> i64 (x64-hlt) (return 0))", x64, "excluded in v1"],
        ["(def f () -> i64 (a64-wfi) (return 0))", a64, "excluded in v1"],
        ["(def f ((a i64)) -> i64 (a64-dc-ivac a) (return 0))", a64, "excluded in v1"],
        [
            "(def f () -> i64 (let-mv ((r0 i64) (r1 i64) (r2 i64) (r3 i64)) (a64-hvc0 0 0 0 0) (return r0)))",
            a64,
            "excluded in v1"
        ],
        [
            "(def f () -> i64 (let-mv ((r0 i64) (r1 i64) (r2 i64) (r3 i64)) (a64-smc0 0 0 0 0) (return r0)))",
            a64,
            "excluded in v1"
        ],
        ["(def f () -> i64 (return (a64-mrs UNKNOWN_REG)))", a64, "disallowed or unknown"],
        ["(def f () -> i64 (return (a64-mrs ICC_EOIR1_EL1)))", a64, "cannot read write-only"],
        ["(def f () -> i64 (a64-msr! MPIDR_EL1 0) (return 0))", a64, "cannot write read-only"]
    ]

# Builds a depth-`n` quoted-def append chain `(def d0 () (append (d1))) ...` to test strict depth < 16.
# local
def xal_as_mk_depth_chain(i: int, n: int, acc: list[str]) -> str:
    if al_num_eq(i, n):
        return bytes_concat(reverse(cons(("(def d" + str(n) + " () '((def ok () -> i64 (return 0))))"), acc)))
    else:
        return xal_as_mk_depth_chain(al_wrap((i + 1)), n, cons(("(def d" + str(i) + " () (append (d" + str(al_wrap((i + 1))) + "))) "), acc))

# Builds a 13-level doubling diamond `(append (b_{i+1}) (b_{i+1}))` yielding 8192 forms (> 4096 cap) to test blowup protection.
# local
def xal_as_mk_diamond(i: int, n: int, acc: list[str]) -> str:
    if al_num_eq(i, n):
        return bytes_concat(reverse(cons(("(def b" + str(n) + " () '((def ok () -> i64 (return 0))))"), acc)))
    else:
        nx = str(al_wrap((i + 1)))
        return xal_as_mk_diamond(al_wrap((i + 1)), n, cons(("(def b" + str(i) + " () (append (b" + nx + ") (b" + nx + "))) "), acc))

# Tests closed syntactic `--quoted-def` shapes: quote, append, standalone-leaves, cycles, depth >= 16, >4096 diamond blowup.
# local
def xal_as_st_quoted_defs() -> XalRespair:
    good_src = "(def a () '((def fa () -> i64 (return 1)))) (def b () '((def fb () -> i64 (return 2)))) (def ab () (append (a) (b)))"
    ext1 = xal_as_extract_quoted_defs(al_at(try_parse_lisp(good_src), 1), ["ab"], None)
    st_src = "(def rt1 () (xa-air-rt-s-expand '(def rt_ok () -> i64 (return 7))))"
    pr2 = try_parse_lisp(st_src)
    ext_st_bad = xal_as_extract_quoted_defs(al_at(pr2, 1), ["rt1"], None)
    ext_st_ok = xal_as_extract_quoted_defs(al_at(pr2, 1), ["rt1"], True)
    cyc_src = "(def c1 () (append (c2))) (def c2 () (append (c1)))"
    ext_cyc = xal_as_extract_quoted_defs(al_at(try_parse_lisp(cyc_src), 1), ["c1"], None)
    dyn_src = "(def d1 () (list 1 2))"
    ext_dyn = xal_as_extract_quoted_defs(al_at(try_parse_lisp(dyn_src), 1), ["d1"], None)
    dup_src = "(def x () '()) (def x () '())"
    ext_dup = xal_as_extract_quoted_defs(al_at(try_parse_lisp(dup_src), 1), ["x"], None)
    arg_src = "(def g (x) '())"
    ext_arg = xal_as_extract_quoted_defs(al_at(try_parse_lisp(arg_src), 1), ["g"], None)
    ext_d16 = xal_as_extract_quoted_defs(
        al_at(try_parse_lisp(xal_as_mk_depth_chain(0, 16, None)), 1),
        ["d0"],
        None
    )
    ext_dia = xal_as_extract_quoted_defs(al_at(try_parse_lisp(xal_as_mk_diamond(0, 13, None)), 1), ["b0"], None)
    if ((head(ext1) is None) or (not al_num_eq(xal_proper_list_len(tail(ext1)), 2))):
        return cons(None, "quoted-def append extraction failed")
    elif al_truthy(head(ext_st_bad)):
        return cons(None, "xa-air-rt-s-expand should fail without --standalone-leaves")
    elif ((head(ext_st_ok) is None) or (not al_num_eq(xal_proper_list_len(tail(ext_st_ok)), 1))):
        return cons(None, "xa-air-rt-s-expand should succeed with --standalone-leaves")
    elif (al_truthy(head(ext_cyc)) or (not al_truthy(xal_str_contains_p(tail(ext_cyc), "cycle")))):
        return cons(None, "quoted-def cycle was not rejected")
    elif al_truthy(head(ext_dyn)):
        return cons(None, "dynamic quoted-def body was not rejected")
    elif al_truthy(head(ext_dup)):
        return cons(None, "duplicate quoted-def name was not rejected")
    elif al_truthy(head(ext_arg)):
        return cons(None, "non-zero-arity quoted-def was not rejected")
    elif (al_truthy(head(ext_d16)) or (not al_truthy(xal_str_contains_p(tail(ext_d16), "depth")))):
        return cons(None, "quoted-def depth 16 was not rejected")
    elif (al_truthy(head(ext_dia)) or (not al_truthy(xal_str_contains_p(tail(ext_dia), "4096")))):
        return cons(None, "quoted-def >4096 diamond blowup was not rejected")
    else:
        return cons(True, "9 quoted-def checks ok (incl. depth=16 & 4096 diamond cap)")

# Trims leading and trailing ASCII spaces/CR/tabs from a string slice.
# local
def xal_as_trim_spaces(s: str) -> str:
    n = al_len(s)
    lo = xal_as_skip_ws_l(s, 0, n)
    hi = xal_as_skip_ws_r(s, lo, n)
    return al_sub(s, lo, hi)

# Finds the first non-whitespace index in `s` starting at `i`.
# local
def xal_as_skip_ws_l(s: str, i: int, n: int) -> int:
    if ((i >= n) or
        (not (al_num_eq(al_at(s, i), 32) or al_num_eq(al_at(s, i), 9) or al_num_eq(al_at(s, i), 13)))):
        return i
    else:
        return xal_as_skip_ws_l(s, al_wrap((i + 1)), n)

# Finds one past the last non-whitespace index in `s[lo..hi)`.
# local
def xal_as_skip_ws_r(s: str, lo: int, hi: int) -> int:
    if ((hi <= lo) or
        (not (al_num_eq(al_at(s, al_wrap((hi - 1))), 32) or
            al_num_eq(al_at(s, al_wrap((hi - 1))), 9) or
            al_num_eq(al_at(s, al_wrap((hi - 1))), 13)))):
        return hi
    else:
        return xal_as_skip_ws_r(s, lo, al_wrap((hi - 1)))

# Checks that every comma-separated axiom token inside `[...]` is strictly in `{propext, Classical.choice, Quot.sound}`.
# local
def xal_as_check_ax_list(toks: list[str]) -> bool:
    if (toks is None):
        return True
    else:
        ax = xal_as_trim_spaces(head(toks))
        if (al_equal(ax, "propext") or al_equal(ax, "Classical.choice") or al_equal(ax, "Quot.sound")):
            return xal_as_check_ax_list(tail(toks))
        else:
            return None

# Splits string `s` at byte `sep` into a list of substrings.
# local
def xal_as_split_byte(s: str, sep: int, i: int, start: int, acc: list[str]) -> list[str]:
    if (i >= al_len(s)):
        return reverse(cons(al_sub(s, start, al_len(s)), acc))
    elif al_num_eq(al_at(s, i), sep):
        return xal_as_split_byte(s, sep, al_wrap((i + 1)), al_wrap((i + 1)), cons(al_sub(s, start, i), acc))
    else:
        return xal_as_split_byte(s, sep, al_wrap((i + 1)), start, acc)

# Audits every non-empty `#print axioms` output line, rejecting any unexpected axiom or non-axiom output.
# local
def xal_as_audit_ax_lines(lines: list[str], cnt: int) -> int:
    if (lines is None):
        return cnt
    else:
        ln = xal_as_trim_spaces(head(lines))
        if al_num_eq(al_len(ln), 0):
            return xal_as_audit_ax_lines(tail(lines), cnt)
        elif al_truthy(xal_str_contains_p(ln, " does not depend on any axioms")):
            return xal_as_audit_ax_lines(tail(lines), al_wrap((cnt + 1)))
        elif al_truthy(xal_str_contains_p(ln, " depends on axioms: [")):
            lb = bytes_find_byte(ln, 0, 91)
            rb = bytes_find_byte(ln, 0, 93)
            if ((lb < 0) or (rb <= lb) or (not al_num_eq(al_wrap((rb + 1)), al_len(ln)))):
                return -1
            else:
                inner = al_sub(ln, al_wrap((lb + 1)), rb)
                toks = xal_as_split_byte(inner, 44, 0, 0, None)
                if al_truthy(xal_as_check_ax_list(toks)):
                    return xal_as_audit_ax_lines(tail(lines), al_wrap((cnt + 1)))
                else:
                    return -1
        else:
            return -1

# Strictly verifies Lean `#print axioms` output: empty stderr, >= `min-reports` reports, only standard Lean 4 axioms.
def xal_as_axioms_strict_p(out: str, err: str, min_reports: int) -> bool:
    if ((al_len(err) > 0) or al_truthy(xal_str_contains_p(out, "sorry"))):
        return None
    else:
        cnt = xal_as_audit_ax_lines(xal_as_split_byte(out, 10, 0, 0, None), 0)
        return al_bool((cnt >= min_reports))

# Tests fence-only signatures across trace/ram/ram+isa, region-neutral `len`, `--roots`, L7 module names, and strict axiom audit.
# local
def xal_as_st_modes_and_neutral() -> XalRespair:
    fsrc = "(def fence_only () -> i64 (fence-seq) (return 0))"
    r_tr = xal_as_translate_str(fsrc, map_put({}, "mmio-model", "trace"))
    r_rm = xal_as_translate_str(fsrc, map_put({}, "mmio-model", "ram"))
    r_ri = xal_as_translate_str(fsrc, map_put(map_put({}, "mmio-model", "ram"), "isa-oracle", "aarch64"))
    nsrc = ("(def slen ((s (slice u8))) -> i64 (return (len s)))\n" + "(def both_ok ((r (slice u8)) (m (slice u8))) -> i64\n" + "  (let* ((a i64 (+ (call-leaf slen r) (at r 0)))\n" + "         (b i64 (+ (call-leaf slen m) (mmio-load-u32 m 0))))\n" + "    (return (+ a b))))")
    r_neu = xal_as_translate_str(nsrc, map_put({}, "mmio-model", "trace"))
    usrc = "(def u ((s (slice u8))) -> i64 (return (at-unchecked s 0)))"
    r_u = xal_as_translate_str(usrc, map_put({}, "model-unchecked", True))
    rsrc = ("(struct-layout Used (x u64)) (struct-layout Unused (y u64))\n" + "(def dead () -> i64 (return (sizeof Unused)))\n" + "(def keep () -> i64 (return (sizeof Used)))")
    r_sh = xal_as_translate_str(rsrc, map_put({}, "roots", ["keep"]))
    mod_ok = (
        (
            (
                (
                    al_bool((not al_truthy(xal_as_valid_lean_seg_p("Foo.Bar")))) and
                    al_bool((not al_truthy(xal_as_valid_lean_seg_p("end"))))
                )
                if al_truthy(xal_as_valid_lean_seg_p("AlienSModel"))
                else None
            )
            if (not al_truthy(xal_as_valid_lean_mod_p("Foo.end")))
            else None
        )
        if al_truthy(xal_as_valid_lean_mod_p("Foo.Bar"))
        else None
    )
    ax_ok = (
        (
            al_bool((not al_truthy(xal_as_axioms_strict_p("'t1' depends on axioms: [propext, Lean.ofReduceBool]\n", "", 1)))) and
            al_bool((not al_truthy(xal_as_axioms_strict_p("'t1' depends on axioms: [myCustomAx]\n", "", 1))))
        )
        if al_truthy(xal_as_axioms_strict_p("'t1' depends on axioms: [propext, Quot.sound]\n't2' does not depend on any axioms\n", "", 2))
        else None
    )
    if ((head(r_tr) is None) or
        (not al_truthy(xal_str_contains_p(al_at(tail(r_tr), 0), "def fence_only {σ : Type}")))):
        return cons(None, "fence_only trace mode should thread IoEnv")
    elif ((head(r_rm) is None) or
        al_truthy(xal_str_contains_p(al_at(tail(r_rm), 0), "def fence_only {σ : Type}")) or
        (not al_truthy(xal_str_contains_p(al_at(tail(r_rm), 0), "def fence_only : SRes Word (Unit)")))):
        return cons(None, "fence_only ram mode should be pure Unit without IoEnv")
    elif ((head(r_ri) is None) or
        (not al_truthy(xal_str_contains_p(al_at(tail(r_ri), 0), "def fence_only {σ : Type}")))):
        return cons(None, "fence_only ram+isa mode should thread IoEnv")
    elif (head(r_neu) is None):
        return cons(None, ("region-neutral len helper failed: " + tail(r_neu)))
    elif ((head(r_u) is None) or
        (not al_truthy(xal_str_contains_p(al_at(tail(r_u), 0), "PROVENANCE: --model-unchecked-as-checked")))):
        return cons(None, "at-unchecked provenance comment missing")
    elif ((head(r_sh) is None) or
        al_truthy(xal_str_contains_p(al_at(tail(r_sh), 0), "def dead")) or
        al_truthy(xal_str_contains_p(al_at(tail(r_sh), 0), "unused_sizeof")) or
        (not al_truthy(xal_str_contains_p(al_at(tail(r_sh), 0), "used_sizeof")))):
        return cons(None, "--roots dependency shaking failed")
    elif (not al_truthy(mod_ok)):
        return cons(None, "L7 Lean module/prelude-module keyword or dotted validation failed")
    elif (not al_truthy(ax_ok)):
        return cons(None, "strict #print axioms allowlist parser failed")
    else:
        return cons(True, "fence trace/ram/ram+isa, neutral len, provenance, --roots, L7 mod, strict axioms ok")

# Alien-S source program covering structs, mut->ro, callee-trap wb, CAS spinlock, short-circuit, MMIO+ISA, and variable-capture immunity.
# local
def xal_as_live_kernel_src() -> str:
    return ("(struct-layout MyRec (a u8) (b u16) (c u32) (d u64))\n" + "(struct-layout :packed MyPRec (a u8) (b u16))\n" + "(def slen ((s (slice u8))) -> i64 (return (len s)))\n" + "(def bump ((s (slice u8 mut))) -> i64 (put! s 0 (+ (at s 0) 1)) (return (at s 0)))\n" + "(def read0 ((s (slice u8))) -> i64 (return (at s 0)))\n" + "(def mut_to_ro ((w (slice u8 mut))) -> i64\n" + "  (let ((v1 i64 (call-leaf bump w)))\n" + "    (return (+ v1 (call-leaf read0 w)))))\n" + "(def trap_after_write ((a (slice u8 mut))) -> i64\n" + "  (put! a 0 99)\n" + "  (return (at a 999)))\n" + "(def caller_trap_wb ((a (slice u8 mut)) (b (slice u8 mut))) -> i64\n" + "  (put! b 0 77)\n" + "  (return (call-leaf trap_after_write a)))\n" + "(def spin_lock ((lock (slice u8 mut))) -> i64 (attrs isr)\n" + "  (let ((spins i64 0))\n" + "    (while (!= (atomic-cas-u64! lock 0 0 1) 0)\n" + "      (set! spins (+ spins 1)))\n" + "    (return (+ spins (popcnt-swar 255)))))\n" + "(def sc_and ((a (slice u8 mut))) -> i64\n" + "  (if (and (= (atomic-xadd-u64! a 0 5) 999) (= (atomic-xadd-u64! a 0 100) 0))\n" + "    (return 1)\n" + "    (return 0)))\n" + "(def shadow_let ((x i64)) -> i64\n" + "  (let ((x i64 10) (y i64 x))\n" + "    (let ((x i64 20))\n" + "      (set! x 30))\n" + "    (return (+ x y))))\n" + "(def cap_x1 ((x i64) (x_1 i64)) -> i64\n" + "  (let ((y i64 x_1))\n" + "    (set! x (+ x 1))\n" + "    (return (+ x_1 y))))\n" + "(def cap_dash ((a-b i64) (a_b i64)) -> i64\n" + "  (return (+ (* a-b 10) a_b)))\n" + "(def cap_resv ((oracle i64) (p_oracle i64) (_x i64) (p_x i64) (none i64) (some i64)) -> i64\n" + "  (return (+ (+ (+ oracle p_oracle) (+ _x p_x)) (+ none some))))\n" + "(def cap_bitvec ((|BitVec| i64) (|Nat| i64) (io i64) (fuel i64)) -> i64\n" + "  (while (> fuel 0)\n" + "    (set! fuel (- fuel 1))\n" + "    (set! io (+ io 1)))\n" + "  (return (+ (+ |BitVec| |Nat|) io)))\n" + "(def le_struct ((buf (slice u8 mut))) -> i64\n" + "  (field-put! MyRec b buf 0 513)\n" + "  (return (+ (field-get MyRec b buf 0) (+ (sizeof MyRec) (sizeof MyPRec)))))\n" + "(def mixed_mmio_isa ((regs (slice u8 mut)) (ram (slice u8))) -> i64\n" + "  (let* ((n1 i64 (call-leaf slen regs))\n" + "         (n2 i64 (call-leaf slen ram))\n" + "         (m0 i64 (mmio-load-u32 regs 0))\n" + "         (sr i64 (a64-mrs mpidr_el1)))\n" + "    (a64-isb)\n" + "    (mmio-put-u32! regs 4 (bit-or m0 (bit-and sr 255)))\n" + "    (return (+ n1 n2))))\n")

# Lean 4 kernel theorems verifying operational semantics and variable-capture immunity of the extracted suite.
# local
def xal_as_live_kernel_checks() -> str:
    return ("\nopen AlienSModel\n" + "private def mkSlice (b l : Word) (f : Nat → UInt8) : Slice := { base := b, len := l, data := f }\n" + "private def zSlice (b l : Word) : Slice := mkSlice b l (fun _ => 0)\n" + "theorem st_mut_to_ro :\n" + "    (match AlienSSelfTest.mut_to_ro (mkSlice 0#64 4#64 (fun i => if i == 0 then 10 else 0)) with\n" + "    | SRes.ok v s' => v == 22#64 && s'.data 0 == 11\n" + "    | _ => false) = true := rfl\n" + "theorem st_callee_trap_wb :\n" + "    (match AlienSSelfTest.caller_trap_wb (zSlice 0#64 4#64) (zSlice 64#64 4#64) with\n" + "    | SRes.trap (a', b') => a'.data 0 == 99 && b'.data 0 == 77\n" + "    | _ => false) = true := rfl\n" + "theorem st_spin_lock_cas :\n" + "    (match AlienSSelfTest.spin_lock_loop_0 2 0#64 (zSlice 0#64 8#64) with\n" + "    | SRes.ok (Flow.next sp) s' => sp == 0#64 && s'.data 0 == 1\n" + "    | _ => false) = true := rfl\n" + "theorem st_align_trap_1_7 :\n" + "    (match Slice.atomicLoadAcq (zSlice 1#64 16#64) 7#64 with\n" + "    | none => true\n" + "    | some _ => false) = true := rfl\n" + "theorem st_sc_and_lhs_mut :\n" + "    (match AlienSSelfTest.sc_and (zSlice 0#64 8#64) with\n" + "    | SRes.ok v s' => v == 0#64 && s'.data 0 == 5\n" + "    | _ => false) = true := rfl\n" + "theorem st_shadow_let :\n" + "    (match AlienSSelfTest.shadow_let 7#64 with\n" + "    | SRes.ok v () => v == 17#64\n" + "    | _ => false) = true := rfl\n" + "theorem st_cap_x1 :\n" + "    (match AlienSSelfTest.cap_x1 5#64 7#64 with\n" + "    | SRes.ok v () => v == 14#64\n" + "    | _ => false) = true := rfl\n" + "theorem st_cap_dash :\n" + "    (match AlienSSelfTest.cap_dash 3#64 4#64 with\n" + "    | SRes.ok v () => v == 34#64\n" + "    | _ => false) = true := rfl\n" + "theorem st_cap_resv :\n" + "    (match AlienSSelfTest.cap_resv 1#64 2#64 3#64 4#64 5#64 6#64 with\n" + "    | SRes.ok v () => v == 21#64\n" + "    | _ => false) = true := rfl\n" + "theorem st_cap_bitvec :\n" + "    (match AlienSSelfTest.cap_bitvec_loop_0 10 3#64 5#64 with\n" + "    | SRes.ok (Flow.next (f', io')) () => f' == 0#64 && io' == 8#64\n" + "    | _ => false) = true := rfl\n" + "theorem st_le_struct :\n" + "    (match AlienSSelfTest.le_struct (zSlice 0#64 32#64) with\n" + "    | SRes.ok v s' => v == 532#64 && s'.data 2 == 1 && s'.data 3 == 2\n" + "    | _ => false) = true := rfl\n" + "private def testOracle : Unit → IoOp → IoReply × Unit\n" + "  | (), .mmioLoad _ _ _ => (.word 0x100#64, ())\n" + "  | (), .a64Mrs _ => (.word 0x42#64, ())\n" + "  | (), _ => (.unit, ())\n" + "theorem st_mixed_mmio_isa_order :\n" + "    (match AlienSSelfTest.mixed_mmio_isa (zSlice 0x1000#64 16#64) (zSlice 0x2000#64 8#64) testOracle ⟨(), []⟩ with\n" + "    | SRes.ok v io' =>\n" + "      v == 24#64 &&\n" + "      io'.events == [\n" + "        IoEvent.mmioLoad 0x1000#64 4 0#64 0x100#64,\n" + "        IoEvent.a64Mrs \"MPIDR_EL1\" 0x42#64,\n" + "        IoEvent.a64Isb,\n" + "        IoEvent.mmioStore 0x1000#64 4 4#64 0x142#64\n" + "      ]\n" + "    | _ => false) = true := rfl\n" + "#print axioms AlienSModel.sPopcntSwar_eq_sPopcnt\n" + "#print axioms st_mut_to_ro\n" + "#print axioms st_callee_trap_wb\n" + "#print axioms st_spin_lock_cas\n" + "#print axioms st_sc_and_lhs_mut\n" + "#print axioms st_cap_x1\n" + "#print axioms st_cap_dash\n" + "#print axioms st_cap_resv\n" + "#print axioms st_cap_bitvec\n" + "#print axioms st_mixed_mmio_isa_order\n")

# Runs Lean 4 with `-DwarningAsError=true` in private `tmp-dir` with isolated `LEAN_PATH`.
# !caps: !exec
def xal_as_run_lean_strict(lean_bin: str, tmp_dir: str, path: str, use_lp: bool, out_olean: str | None) -> list[Any]:
    args = [lean_bin, "-DwarningAsError=true", ("--root=" + tmp_dir)]
    cmd = append(args, ([path] if (out_olean is None) else ["-o", out_olean, path]))
    lp = (tmp_dir if al_truthy(use_lp) else "")
    return sys_exec(
        append(
            [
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

# Runs the live `alien-lean` binary via `/bin/sh` so relative or PATH-resolved `argv[0]` executes cleanly without stderr leakage.
# local
# !caps: (!io !exec)
def xal_as_exec_self(args: list[str]) -> list[Any]:
    return sys_exec(append(["/bin/sh", "-c", "exec -- \"$@\"", "_", head(sys_argv())], args), "")

# Exercises the REAL CLI `--check` path (exact match exits 0, 1-byte tamper exits 1) and L7 CLI flag checks via subprocess.
# local
# !caps: (!io !fs !exec !try)
def xal_as_st_cli_check(as_dir: str, src: str) -> bool:
    src_path = (as_dir + "/cli_check.aln")
    out_path = (as_dir + "/cli_check.lean")
    _ws = write_file(src_path, src)
    base = [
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
    ]
    ex_gen = xal_as_exec_self(base)
    gen_ok = (xal_regular_file_p(out_path) if al_num_eq(nth(0, ex_gen), 0) else None)
    ex_ok = (xal_as_exec_self(append(base, ["--check"])) if al_truthy(gen_ok) else [1, "", "gen failed"])
    _wt = (write_file(out_path, (read_file(out_path) + " ")) if al_truthy(gen_ok) else None)
    ex_bad = (xal_as_exec_self(append(base, ["--check"])) if al_truthy(gen_ok) else [0, "", ""])
    ex_m = xal_as_exec_self(["--alien-s", "--file", src_path, "--module", "Foo.end"])
    ex_p = xal_as_exec_self(["--alien-s", "--file", src_path, "--import-prelude", "--prelude-module", "Foo.Bar"])
    pure_p = (as_dir + "/pure_mod.aln")
    _wp = write_file(pure_p, "(def f ((x i64)) -> i64 (+ x 1))\n")
    ex_pm = xal_as_exec_self(["--file", pure_p, "--module", "Bad\naxiom evil : False"])
    badlet_p = (as_dir + "/bad_let.aln")
    _wb = write_file(badlet_p, "(def f () (let (x) x))\n")
    ex_bl = xal_as_exec_self(["--file", badlet_p])
    bl_ok = (
        al_bool((not al_num_eq(nth(0, ex_bl), 0))) and
        al_bool((not al_truthy(xal_str_contains_p(nth(2, ex_bl), "Backtrace"))))
    )
    sym_tgt = (as_dir + "/sym_tgt.txt")
    sym_out = (as_dir + "/sym.out")
    _wtgt = write_file(sym_tgt, "KEEP")
    _wln = sys_exec(["/bin/ln", "-s", sym_tgt, sym_out], "")
    ex_sym = xal_as_exec_self(["--file", pure_p, "--out", sym_out])
    sym_ok = (al_bool((not al_num_eq(nth(0, ex_sym), 0))) and al_equal(read_file(sym_tgt), "KEEP"))
    ex_ali = xal_as_exec_self(["--file", pure_p, "--out", pure_p])
    ali_ok = (
        xal_str_contains_p(read_file(pure_p), "(def f")
        if (not al_num_eq(nth(0, ex_ali), 0))
        else None
    )
    col_dir = (as_dir + "/c:dir")
    col_src = (col_dir + "/col_src.aln")
    _mkc = sys_mkdir(col_dir)
    _wc = write_file(col_src, src)
    ex_cali = xal_as_exec_self(["--alien-s", "--source", (col_src + ":add_one"), "--out", col_src])
    cali_ok = (al_bool((not al_num_eq(nth(0, ex_cali), 0))) and al_equal(read_file(col_src), src))
    ex_cplain = xal_as_exec_self([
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
    ])
    cplain_ok = al_bool(al_num_eq(nth(0, ex_cplain), 0))
    nr_path = (col_dir + "/no_read.aln")
    _wnr = write_file(nr_path, src)
    _ch0 = sys_exec(["/bin/chmod", "000", nr_path], "")
    ex_nr = xal_as_exec_self(["--alien-s", "--file", nr_path])
    _ch6 = sys_exec(["/bin/chmod", "644", nr_path], "")
    nr_ok = (
        al_bool((not al_num_eq(nth(0, ex_nr), 0))) and
        al_bool((not al_truthy(xal_str_contains_p(nth(2, ex_nr), "Backtrace"))))
    )
    ex_jb = xal_as_exec_self(["--jobs", "999999999999999999999999999999"])
    jb_ok = al_bool(al_num_eq(nth(0, ex_jb), 2))
    ex_dir = xal_as_exec_self(["--file", pure_p, "--out", as_dir])
    dir_ok = (
        al_bool((not al_num_eq(nth(0, ex_dir), 0))) and
        al_bool((not al_truthy(xal_str_contains_p(nth(2, ex_dir), "Backtrace"))))
    )
    ex_dd = xal_as_exec_self(["--file", pure_p, "--", "--bogus"])
    dd_ok = al_bool((not al_num_eq(nth(0, ex_dd), 0)))
    fifo_p = (as_dir + "/in.fifo")
    loop_a = (as_dir + "/eloop_a")
    loop_b = (as_dir + "/eloop_b")
    _mkfe = sys_exec(
        [
            "/bin/sh",
            "-c",
            "mkfifo \"$1\" && ln -s \"$3\" \"$2\" && ln -s \"$2\" \"$3\"",
            "_",
            fifo_p,
            loop_a,
            loop_b
        ],
        ""
    )
    ex_fifo = xal_as_exec_self(["--file", fifo_p])
    ex_loop = xal_as_exec_self(["--file", loop_a])
    fe_ok = (
        al_bool((not al_num_eq(nth(0, ex_fifo), 0))) and
        (
            al_bool((not al_truthy(xal_str_contains_p(nth(2, ex_fifo), "Backtrace")))) and
            (
                al_bool((not al_num_eq(nth(0, ex_loop), 0))) and
                (
                    al_bool((not al_truthy(xal_str_contains_p(nth(2, ex_loop), "Backtrace")))) and
                    (
                        al_bool((not al_truthy(xal_regular_file_p(fifo_p)))) and
                        (
                            al_bool((not al_truthy(xal_regular_file_p(loop_a)))) and
                            (
                                al_bool((not al_truthy(xal_executable_p(fifo_p)))) and
                                al_bool((not al_truthy(xal_executable_p(loop_a))))
                            )
                        )
                    )
                )
            )
        )
    )
    ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        ((fe_ok if al_truthy(dd_ok) else None) if al_truthy(dir_ok) else None)
                                                        if al_truthy(jb_ok)
                                                        else None
                                                    )
                                                    if al_truthy(nr_ok)
                                                    else None
                                                )
                                                if al_truthy(cplain_ok)
                                                else None
                                            )
                                            if al_truthy(cali_ok)
                                            else None
                                        )
                                        if al_truthy(ali_ok)
                                        else None
                                    )
                                    if al_truthy(sym_ok)
                                    else None
                                )
                                if al_truthy(bl_ok)
                                else None
                            )
                            if (not al_num_eq(nth(0, ex_pm), 0))
                            else None
                        )
                        if (not al_num_eq(nth(0, ex_p), 0))
                        else None
                    )
                    if (not al_num_eq(nth(0, ex_m), 0))
                    else None
                )
                if (not al_num_eq(nth(0, ex_bad), 0))
                else None
            )
            if al_num_eq(nth(0, ex_ok), 0)
            else None
        )
        if al_truthy(gen_ok)
        else None
    )
    return xal_st_report(
        "alien-s-cli-check-and-flags",
        ok,
        (
            "real CLI --check match=0, 1-byte tamper!=0, bad --module/--prelude-module rejected"
            if al_truthy(ok)
            else ("gen=" + str(nth(0, ex_gen)) + " ok=" + str(nth(0, ex_ok)) + " bad=" + str(nth(0, ex_bad)) + " mod=" + str(nth(0, ex_m)) + " pre=" + str(nth(0, ex_p)) + " err=" + nth(2, ex_gen))
        )
    )

# Runs real `--import-prelude --verify-lean` CLI path + live Lean 4.36.0 kernel verification with strict axiom audit.
# local
# !caps: (!io !fs !exec !try)
def xal_as_st_live_lean(lean_bin: str | None, tmp_dir: str) -> tuple[bool, int]:
    as_dir = (tmp_dir + "/alien_s_st")
    _mk = sys_mkdir(as_dir)
    src = xal_as_live_kernel_src()
    dk = xal_as_st_cli_check(as_dir, src)
    cfg = map_put(map_put(map_put(map_put({}, "module", "AlienSSelfTest"), "import-prelude", True), "mmio-model", "trace"), "isa-oracle", "aarch64")
    tr = xal_as_translate_str(src, cfg)
    if (head(tr) is None):
        return cons((xal_st_report("alien-s-live-lean4", None, tail(tr)) if al_truthy(dk) else None), 0)
    elif (lean_bin is None):
        return cons((xal_st_skip("alien-s-live-lean4") if al_truthy(dk) else None), 1)
    else:
        emitted = al_at(tail(tr), 0)
        vopts = map_put({}, "lean", lean_bin)
        vcli = xal_as_verify_lean(vopts, "AlienSSelfTest", emitted, True, "AlienSModel")
        pre_lean = (as_dir + "/AlienSModel.lean")
        pre_olean = (as_dir + "/AlienSModel.olean")
        _wp = write_file(pre_lean, xal_as_emit_prelude_standalone("AlienSModel"))
        ex_pre = xal_as_run_lean_strict(lean_bin, as_dir, pre_lean, None, pre_olean)
        test_lean = (as_dir + "/AlienSSelfTest.lean")
        full_src = (emitted + xal_as_live_kernel_checks())
        _wt = write_file(test_lean, full_src)
        ex_t = (
            xal_as_run_lean_strict(lean_bin, as_dir, test_lean, True, None)
            if al_num_eq(nth(0, ex_pre), 0)
            else ex_pre
        )
        rc = nth(0, ex_t)
        out = nth(1, ex_t)
        err = nth(2, ex_t)
        ax_ok = xal_as_axioms_strict_p(out, err, 10)
        ok = (
            ((ax_ok if al_num_eq(rc, 0) else None) if al_num_eq(nth(0, ex_pre), 0) else None)
            if al_truthy(head(vcli))
            else None
        )
        return cons(
            (
                xal_st_report(
                    "alien-s-live-lean4",
                    ok,
                    (
                        ("exit=0 warnings=0 axioms=strict(10) verify-lean=ok import-prelude=AlienSModel lines=" + str(al_at(al_at(tail(tr), 1), 4)))
                        if al_truthy(ok)
                        else ("vcli=" + ("ok" if al_truthy(head(vcli)) else tail(vcli)) + " rc=" + str(rc) + " ax=" + ("ok" if al_truthy(ax_ok) else "bad") + " out=" + out + " err=" + err)
                    )
                )
                if al_truthy(dk)
                else None
            ),
            0
        )

# Runs all Typed Alien-S extractor self-tests (negative validation, quoted-def, modes, real CLI --check, live Lean 4).
# !caps: (!io !fs !exec !try)
def xal_st_run_alien_s(lean_bin: str | None, tmp_dir: str) -> tuple[bool, int]:
    na = xal_as_check_neg_cases(xal_as_neg_matrix_a(), 0)
    nb = xal_as_check_neg_cases(xal_as_neg_matrix_b(), 0)
    k_neg = xal_st_report(
        "alien-s-negative-validation",
        (head(nb) if al_truthy(head(na)) else None),
        (("rejected=" + str(al_wrap((tail(na) + tail(nb)))) + " (syntax/ABI/DAG/alias/ISR/collisions/keywords/L4-dead-leaf/RAM+MMIO/ISA/sysreg)") if (al_truthy(head(na)) and al_truthy(head(nb))) else (tail(na) if (head(na) is None) else tail(nb)))
    )
    qd = xal_as_st_quoted_defs()
    k_qd = xal_st_report("alien-s-quoted-defs", head(qd), tail(qd))
    md = xal_as_st_modes_and_neutral()
    k_md = xal_st_report("alien-s-modes-and-neutral", head(md), tail(md))
    lv = xal_as_st_live_lean(lean_bin, tmp_dir)
    return cons(
        (
            ((head(lv) if al_truthy(k_md) else None) if al_truthy(k_qd) else None)
            if al_truthy(k_neg)
            else None
        ),
        tail(lv)
    )

