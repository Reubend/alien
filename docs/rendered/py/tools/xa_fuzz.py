# [Alien pure view (python) | 162 fns, 0 structs | 46 effectful]
# effects: sys-exec=13, spawn=1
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
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# List of string tokens (argument vectors, generator pools, variable names, lines).
type XafzStrList = list[str]

# In-scope generated variable binding paired with its fix61-safety flag.
type XafzVarEntry = tuple[str, bool]

# Lexical environment of generated integer variables.
type XafzVarList = list[XafzVarEntry]

# Map from string case ID to formatted JIT output string.
type XafzStrMap = dict[str, str]

# Heterogeneous runtime configuration map for fuzz flags and helper binary paths.
type XafzCfg = dict[str, Any]

# Sampled JIT-batch case pairing case index with Alien source text.
type XafzEvalCase = tuple[int, str]

# List of sampled JIT-batch cases to cross-check against alien-eval.
type XafzEvalCaseList = list[XafzEvalCase]

# Success/failure status paired with a string payload (path or diagnostic message).
type XafzOkStr = tuple[bool, str]

# Success/failure status paired with an optional payload or diagnostic value.
type XafzOkAny = tuple[bool, Any]

# List of actor pool job descriptors.
type XafzJobList = list[list[Any]]

# Curated self-test case descriptor #(mode name src).
type XafzCuratedCase = tuple[int, str, str]

# List of curated self-test case descriptors.
type XafzCuratedList = list[XafzCuratedCase]

# Active-worker job metadata #(idx case-id).
type XafzJobMetaT = tuple[int, str]

# Settled worker result #(idx case-id err-or-nil tier2-cnt jit-eval-cnt lean-out).
type XafzWorkerRes = tuple[int, str, str | None, int, int, str]

# Stored pool result #(case-id err-or-nil tier2-cnt jit-eval-cnt lean-out).
type XafzPoolRes = tuple[str, str | None, int, int, str]

# List of worker actor process IDs in the bounded parallel pool.
type XafzPidList = list[Pid]

# Map from worker actor PID to active job metadata.
type XafzActiveMap = dict[Pid, XafzJobMetaT]

# Map from deterministic job index to settled worker result tuple.
type XafzPoolResMap = dict[int, XafzPoolRes]

# Pure predicate over an ASCII byte code for string scanning helpers.
type XafzBytePred = Callable[[int], bool]

# Thread the (seed vid) pair SV through one `xaf-gen-int-expr` call per name in NAMES (each at DEPTH over
# VARS with FIX), binding every generated subexpression in order, then bind OUT to the final pair for BODY.
# macro
def xafz_m_gen_chain(sv, depth, vars, fix, names, out, *body):
    if (names is None):
        return [sym("let"), [[head(out), head(sv)], [head(tail(out)), head(tail(sv))]], *body]
    else:
        return [sym("bind"), [sym("s#"), sym("v#"), head(names)], [sym("xaf-gen-int-expr"), head(sv), depth, vars, head(tail(sv)), fix], [sym("xafz-m-gen-chain"), [sym("s#"), sym("v#")], depth, vars, fix, tail(names), out, *body]]

# Check whether a byte code is ASCII whitespace (space, tab, LF, CR).
def xaf_is_ws(cc: int) -> bool:
    return (
        al_bool(al_num_eq(cc, 32)) or
        (al_bool(al_num_eq(cc, 9)) or (al_bool(al_num_eq(cc, 10)) or al_bool(al_num_eq(cc, 13))))
    )

# Check whether a byte code is an ASCII newline byte (LF or CR).
def xaf_is_nl(cc: int) -> bool:
    return (al_bool(al_num_eq(cc, 10)) or al_bool(al_num_eq(cc, 13)))

# Advance from idx up to n while ASCII bytes satisfy the given effect-polymorphic byte predicate.
# !caps: !e
def xaf_scan_left_while(s: str, idx: int, n: int, pred: Callable[[int], bool]) -> int:
    if (idx >= n):
        return n
    elif al_truthy(pred(al_at(s, idx))):
        return xaf_scan_left_while(s, al_wrap((idx + 1)), n, pred)
    else:
        return idx

# Retreat from end down to lo while preceding ASCII bytes satisfy the given effect-polymorphic byte predicate.
# !caps: !e
def xaf_scan_right_while(s: str, end: int, lo: int, pred: Callable[[int], bool]) -> int:
    if (end <= lo):
        return lo
    elif al_truthy(pred(al_at(s, al_wrap((end - 1))))):
        return xaf_scan_right_while(s, al_wrap((end - 1)), lo, pred)
    else:
        return end

# Advance past leading ASCII whitespace to find the first non-blank index.
def xaf_trim_left(s: str, idx: int, n: int) -> int:
    return xaf_scan_left_while(s, idx, n, xaf_is_ws)

# Retreat past trailing ASCII whitespace to find the trimmed exclusive end index.
def xaf_trim_right(s: str, end: int, lo: int) -> int:
    return xaf_scan_right_while(s, end, lo, xaf_is_ws)

# Strip leading and trailing ASCII whitespace from captured tool output.
def xaf_trim(s: str) -> str:
    n = al_len(s)
    lo = xaf_trim_left(s, 0, n)
    hi = xaf_trim_right(s, n, lo)
    if (lo >= hi):
        return ""
    else:
        return al_sub(s, lo, hi)

# Test whether a substring appears anywhere in a string (used for output/axiom checks).
def xaf_contains(hay: str, needle: str) -> bool:
    return al_bool((string_find(hay, needle, 0) >= 0))

# Truncate diagnostic output to a bounded prefix for compact failure reports.
def xaf_trunc(s: str, maxn: int) -> str:
    if (al_len(s) <= maxn):
        return s
    else:
        return al_sub(s, 0, maxn)

# Join a directory and relative filename with a single slash separator.
def xaf_path_join(dir: str, name: str) -> str:
    n = al_len(dir)
    if al_num_eq(n, 0):
        return name
    elif al_num_eq(al_at(dir, al_wrap((n - 1))), 47):
        return (dir + name)
    else:
        return (dir + "/" + name)

# Check that a path is a regular file (S_IFREG) with at least one execute mode bit set, failing closed on stat errors.
# !caps: (!fs-ro !try)
def xaf_executable_p(path: str) -> bool:
    sr = xa_try((lambda : sys_stat(path)))
    st = (al_at(sr, 1) if (vecp(sr) and al_eq(al_at(sr, 0), sym("ok"))) else None)
    return (
        al_bool((not (st is None))) and
        (
            al_bool(al_num_eq((nth(2, st) & 61440), 32768)) and
            al_bool((not al_num_eq((nth(2, st) & 73), 0)))
        )
    )

# Compute non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
# !caps: !io
def xaf_ms_since(t0: Any) -> Any:
    dt = (sys_time_ns() - t0)
    if (dt < 0):
        return 0
    else:
        return al_div(dt, 1000000)

# Tail-recursively parse unsigned base-10 ASCII digits in 61-bit fixnum range, returning nil on non-digits or overflow.
def xaf_parse_uint_loop(s: str, i: int, n: int, acc: int) -> int | None:
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            d = al_wrap((c - 48))
            if ((acc > 115292150460684697) or (al_num_eq(acc, 115292150460684697) and (d > 5))):
                return None
            else:
                return xaf_parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
        else:
            return None

# Parse a non-empty unsigned 61-bit decimal integer string for CLI flags and batch counts.
def xaf_parse_uint(s: str) -> int | None:
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    else:
        return xaf_parse_uint_loop(s, 0, n, 0)

# Return the element at a zero-based index in a list, or default if out of range.
def xaf_nth_list_or[A](xs: list[A], idx: int, default: A) -> A:
    if (idx <= 0):
        return al_list_head_or(xs, default)
    elif (xs is None):
        return default
    else:
        return xaf_nth_list_or(tail(xs), al_wrap((idx - 1)), default)

# Return the element at a zero-based index in a list, or nil if out of range.
def xaf_nth_list[A](xs: list[A], idx: int) -> A | None:
    if (xs is None):
        return None
    elif (idx <= 0):
        return head(xs)
    else:
        return xaf_nth_list(tail(xs), al_wrap((idx - 1)))

# Tail-recursive accumulator helper counting elements in a list.
def xaf_list_len_loop[A](xs: list[A], acc: int) -> int:
    if (xs is None):
        return acc
    else:
        return xaf_list_len_loop(tail(xs), al_wrap((acc + 1)))

# Compute the length of a list without deep call-stack growth.
def xaf_list_len[A](xs: list[A]) -> int:
    return xaf_list_len_loop(xs, 0)

# Deduplicate shadowed variables and retain only fix61-safe bindings for Lean-compatible generation.
def xaf_filter_fix_vars(vars: XafzVarList, seen: XafzStrList, acc: XafzVarList) -> XafzVarList:
    if (vars is None):
        return reverse(acc)
    else:
        ent = head(vars)
        nm = head(ent)
        if al_truthy(member(nm, seen)):
            return xaf_filter_fix_vars(tail(vars), seen, acc)
        else:
            return xaf_filter_fix_vars(tail(vars), cons(nm, seen), (cons(ent, acc) if al_truthy(tail(ent)) else acc))

# Step the deterministic 32-bit Xorshift PRNG (seeding 0 to a nonzero default) and return state + 31-bit value.
def xaf_rng_next(seed: int) -> tuple[int, int]:
    s0 = (seed & 4294967295)
    s1 = (2463534242 if al_num_eq(s0, 0) else s0)
    x1 = ((s1 ^ al_wrap((s1 << 13))) & 4294967295)
    x2 = (x1 ^ (x1 >> 17))
    x3 = ((x2 ^ al_wrap((x2 << 5))) & 4294967295)
    return (x3, (x3 & 2147483647))

# Sample a uniform integer in [0, n) from the pure Xorshift32 PRNG stream.
def xaf_rng_range(seed: int, n: int) -> tuple[int, int]:
    s2, r = xaf_rng_next(seed)
    return (s2, (0 if (n <= 0) else (r % n)))

# Select a random element from a list using the pure PRNG stream, returning default if empty.
def xaf_rng_pick_or[A](seed: int, xs: list[A], default: A) -> tuple[int, A]:
    n = xaf_list_len(xs)
    s2, idx = xaf_rng_range(seed, n)
    return (s2, xaf_nth_list_or(xs, idx, default))

# Select a random element from a list using the pure PRNG stream.
def xaf_rng_pick[A](seed: int, xs: list[A]) -> tuple[int, A | None]:
    n = xaf_list_len(xs)
    s2, idx = xaf_rng_range(seed, n)
    return (s2, xaf_nth_list(xs, idx))

# Pool of integer literals emphasizing zero, small values, and signed 61-bit fixnum extremes.
def xaf_int_boundary_pool() -> XafzStrList:
    return ["0", "1", "-1", "2", "-3", "7", "42", "1000", "1152921504606846975", "-1152921504606846976"]

# Pool of small integer constants used for ADT leaves, struct fields, and stress parameters.
def xaf_small_int_pool() -> XafzStrList:
    return ["0", "1", "-1", "2", "3", "5", "7", "11", "42", "100"]

# Map an index to a generic arbitrary-precision integer comparison operator.
def xaf_int_cmp_op(idx: int) -> str:
    return xaf_nth_list_or(["<", "<=", ">", ">=", "="], idx, "<")

# Map an index to a fixnum-specialized comparison operator.
def xaf_fx_cmp_op(idx: int) -> str:
    return xaf_nth_list_or(["fx<", "fx<=", "fx>", "fx>=", "fx="], idx, "fx<")

# Map an index to a generic arbitrary-precision integer binary arithmetic operator.
def xaf_int_bin_op(idx: int) -> str:
    return xaf_nth_list_or(["+", "-", "*"], idx, "+")

# Map an index to a fixnum-specialized binary arithmetic operator.
def xaf_fx_bin_op(idx: int) -> str:
    return xaf_nth_list_or(["fx+", "fx-", "fx*"], idx, "fx+")

# Map an index to a fixnum-specialized bitwise operator.
def xaf_fx_bit_op(idx: int) -> str:
    return xaf_nth_list_or(["fxand", "fxor", "fxxor"], idx, "fxand")

# Pool of valid shift counts within [0, 63] for fixnum left/right shift testing.
def xaf_shift_amt_pool() -> XafzStrList:
    return ["0", "1", "2", "3", "5", "7", "13", "31", "59"]

# Generate an integer expression leaf, picking an in-scope variable 50% of the time or a boundary constant.
def xaf_gen_int_leaf(seed: int, vars: XafzVarList, fix_only: bool) -> tuple[int, str]:
    pool = (xaf_filter_fix_vars(vars, None, None) if al_truthy(fix_only) else vars)
    s2, k = xaf_rng_range(seed, 4)
    if ((not (pool is None)) and (k < 2)):
        s3, ent = xaf_rng_pick(s2, pool)
        return (s3, (head(ent) if (not (ent is None)) else "0"))
    else:
        return xaf_rng_pick_or(s2, xaf_int_boundary_pool(), "0")

# Emit a binary `(op e1 e2)` node whose two operands are generated in order at depth-1, threading the PRNG
# seed and fresh-variable counter exactly like a hand-written pair of `xaf-gen-int-expr` binds.
# local
def xaf_m_gen_bin_node(seed: int, depth: int, vars: XafzVarList, vid: int, fix: bool, op: str) -> tuple[int, int, str]:
    s1, v1, e1 = xaf_gen_int_expr(seed, al_wrap((depth - 1)), vars, vid, fix)
    s2, v2, e2 = xaf_gen_int_expr(s1, al_wrap((depth - 1)), vars, v1, fix)
    return (s2, v2, ("(" + op + " " + e1 + " " + e2 + ")"))

# Note: xa_lean.aln xal-fix61-expr-p accepts constants, fix-marked vars,
# fx* binary/unary ops, and (if ...) of fix61 exprs (never let/let*/cond/case inside fx args).
# Recursively synthesize a random integer/fixnum S-expression with arithmetic, div/mod, bitwise, shifts, unary -, cond, case, let, and shadowing let*.
def xaf_gen_int_expr(seed: int, depth: int, vars: XafzVarList, vid: int, fix_only: bool) -> tuple[int, int, str]:
    if (depth <= 0):
        s2, leaf = xaf_gen_int_leaf(seed, vars, fix_only)
        return (s2, vid, leaf)
    else:
        s2, mode = xaf_rng_range(seed, (9 if al_truthy(fix_only) else 13))
        if al_num_eq(mode, 0):
            s3, leaf = xaf_gen_int_leaf(s2, vars, fix_only)
            return (s3, vid, leaf)
        elif (al_num_eq(mode, 1) or al_num_eq(mode, 2)):
            s3, op_idx = xaf_rng_range(s2, 3)
            return xaf_m_gen_bin_node(s3, depth, vars, vid, fix_only, (xaf_fx_bin_op(op_idx) if al_truthy(fix_only) else xaf_int_bin_op(op_idx)))
        elif al_num_eq(mode, 3):
            s3, op_idx = xaf_rng_range(s2, 5)
            cop = (xaf_fx_cmp_op(op_idx) if al_truthy(fix_only) else xaf_int_cmp_op(op_idx))
            return xafz_m_gen_chain(s3(vid), al_wrap((depth - 1)), vars, fix_only, c1(c2, t1, t2), s7(v5), (s7, v5, ("(if (" + cop + " " + c1 + " " + c2 + ") " + t1 + " " + t2 + ")")))
        elif al_num_eq(mode, 4):
            s3, op_idx = xaf_rng_range(s2, 3)
            return xaf_m_gen_bin_node(s3, depth, vars, vid, True, xaf_fx_bin_op(op_idx))
        elif al_num_eq(mode, 5):
            s3, op_idx = xaf_rng_range(s2, 3)
            return xaf_m_gen_bin_node(s3, depth, vars, vid, True, xaf_fx_bit_op(op_idx))
        elif al_num_eq(mode, 6):
            s3, sh_dir = xaf_rng_range(s2, 2)
            s4, dyn_r = xaf_rng_range(s3, 2)
            op = ("fxshl" if al_num_eq(sh_dir, 0) else "fxshr")
            s5, v2, e1 = xaf_gen_int_expr(s4, al_wrap((depth - 1)), vars, vid, True)
            if al_num_eq(dyn_r, 0):
                s6, amt = xaf_rng_pick_or(s5, xaf_shift_amt_pool(), "0")
                return (s6, v2, ("(" + op + " " + e1 + " " + amt + ")"))
            else:
                s6, leaf = xaf_gen_int_leaf(s5, vars, True)
                return (s6, v2, ("(" + op + " " + e1 + " (fxand " + leaf + " 63))"))
        elif al_num_eq(mode, 7):
            s3, dm_r = xaf_rng_range(s2, 2)
            op = ("fx/" if al_num_eq(dm_r, 0) else "fxmod")
            s4, v2, e1 = xaf_gen_int_expr(s3, al_wrap((depth - 1)), vars, vid, True)
            s5, dleaf = xaf_gen_int_leaf(s4, vars, True)
            return (s5, v2, ("(" + op + " " + e1 + " (if (fx= " + dleaf + " 0) 1 " + dleaf + "))"))
        elif al_num_eq(mode, 8):
            op = ("fx-" if al_truthy(fix_only) else "-")
            s3, v2, e1 = xaf_gen_int_expr(s2, al_wrap((depth - 1)), vars, vid, fix_only)
            return (s3, v2, ("(" + op + " " + e1 + ")"))
        elif al_num_eq(mode, 9):
            dn = ("v" + str(vid))
            vid1 = al_wrap((vid + 1))
            s3, dm_r = xaf_rng_range(s2, 2)
            op = ("/" if al_num_eq(dm_r, 0) else "mod")
            s4, v2, e1 = xaf_gen_int_expr(s3, al_wrap((depth - 1)), vars, vid1, None)
            s5, v3, d1 = xaf_gen_int_expr(s4, al_wrap((depth - 1)), vars, v2, None)
            return (s5, v3, ("(let ((" + dn + " " + d1 + ")) (if (= " + dn + " 0) " + e1 + " (" + op + " " + e1 + " " + dn + ")))"))
        elif al_num_eq(mode, 10):
            cd = (al_wrap((depth - 2)) if (depth > 1) else 0)
            s3, op1 = xaf_rng_range(s2, 5)
            s4, op2 = xaf_rng_range(s3, 5)
            return xafz_m_gen_chain(s4(vid), cd, vars, None, c1(c2, t1, c3, c4, t2, t3), s11(v8), (s11, v8, ("(cond ((" + xaf_int_cmp_op(op1) + " " + c1 + " " + c2 + ") " + t1 + ") " + "((" + xaf_int_cmp_op(op2) + " " + c3 + " " + c4 + ") " + t2 + ") " + "(t " + t3 + "))")))
        elif al_num_eq(mode, 11):
            cd = (al_wrap((depth - 2)) if (depth > 1) else 0)
            s3, v2, sc = xaf_gen_int_expr(s2, cd, vars, vid, True)
            return xafz_m_gen_chain(s3(v2), cd, vars, None, b0(b1, b2, b3), s7(v6), (s7, v6, ("(case (fxand " + sc + " 3) (0 " + b0 + ") (1 " + b1 + ") (2 " + b2 + ") (else " + b3 + "))")))
        else:
            s3, kind = xaf_rng_range(s2, 2)
            if al_num_eq(kind, 0):
                n1 = ("v" + str(vid))
                n2 = ("v" + str(al_wrap((vid + 1))))
                vid2 = al_wrap((vid + 2))
                s4, f1r = xaf_rng_range(s3, 2)
                s5, f2r = xaf_rng_range(s4, 2)
                f1 = al_bool(al_num_eq(f1r, 0))
                f2 = al_bool(al_num_eq(f2r, 0))
                s6, v3, e1 = xaf_gen_int_expr(s5, al_wrap((depth - 1)), vars, vid2, f1)
                s7, v4, e2 = xaf_gen_int_expr(s6, al_wrap((depth - 1)), vars, v3, f2)
                vars2 = cons(cons(n1, f1), cons(cons(n2, f2), vars))
                s8, v5, bd = xaf_gen_int_expr(s7, al_wrap((depth - 1)), vars2, v4, None)
                return (s8, v5, ("(let ((" + n1 + " " + e1 + ") (" + n2 + " " + e2 + ")) " + bd + ")"))
            else:
                n1 = ("v" + str(vid))
                vid1 = al_wrap((vid + 1))
                s4, sh_r = xaf_rng_range(s3, 3)
                s5, f1r = xaf_rng_range(s4, 2)
                s6, f2r = xaf_rng_range(s5, 2)
                f1 = al_bool(al_num_eq(f1r, 0))
                f2 = al_bool(al_num_eq(f2r, 0))
                shad = (al_bool(al_num_eq(sh_r, 0)) and al_bool((not (vars is None))))
                n2 = (head(head(vars)) if al_truthy(shad) else ("v" + str(vid1)))
                vid2 = (vid1 if al_truthy(shad) else al_wrap((vid1 + 1)))
                s7, v3, e1 = xaf_gen_int_expr(s6, al_wrap((depth - 1)), vars, vid2, f1)
                vars1 = cons(cons(n1, f1), vars)
                s8, v4, e2 = xaf_gen_int_expr(s7, al_wrap((depth - 1)), vars1, v3, f2)
                vars2 = cons(cons(n2, f2), vars1)
                s9, v5, bd = xaf_gen_int_expr(s8, al_wrap((depth - 1)), vars2, v4, None)
                return (s9, v5, ("(let* ((" + n1 + " " + e1 + ") (" + n2 + " " + e2 + ")) " + bd + ")"))

# Synthesize a full typed integer/fixnum fuzz program (f-rec + f-help + fuzz-main) compatible with Lean 4 and AIR-eval oracles.
def xaf_gen_int_prog(seed: int) -> tuple[int, str]:
    hvars = [cons("a", True), cons("b", True)]
    s1, rk = xaf_rng_pick_or(seed, ["1", "2", "3", "5", "7"], "1")
    s2, rn_raw = xaf_rng_range(s1, 8)
    s3, rinit_raw = xaf_rng_range(s2, 11)
    s4, v1, hbody = xaf_gen_int_expr(s3, 2, hvars, 0, None)
    s5, v2, arg1 = xaf_gen_int_expr(s4, 2, None, v1, True)
    s6, v3, arg2 = xaf_gen_int_expr(s5, 2, None, v2, True)
    s7, v4, mbody = xaf_gen_int_expr(s6, 3, None, v3, None)
    rn = al_wrap((rn_raw + 1))
    src = string_join(
        [
            "(def f-rec ((n i64) (acc i64)) -> i64",
            ("  (if (fx<= n 0) acc (f-rec (fx- n 1) (fx+ acc (fx* n " + rk + ")))))"),
            ("(def f-help ((a i64) (b i64)) " + hbody + ")"),
            ("(def fuzz-main () (+ (f-help " + arg1 + " " + arg2 + ") (+ (f-rec " + str(rn) + " " + str(rinit_raw) + ") " + mbody + ")))")
        ],
        "\n"
    )
    return (s7, src)

# Recursively synthesize a random FTree ADT literal up to the requested nesting depth.
def xaf_gen_ftree(seed: int, depth: int) -> tuple[int, str]:
    if (depth <= 0):
        s2, kind = xaf_rng_range(seed, 3)
        if al_num_eq(kind, 0):
            return (s2, "(FZero)")
        else:
            s3, c = xaf_rng_pick_or(s2, xaf_small_int_pool(), "0")
            return (s3, ("(FLeaf " + c + ")"))
    else:
        s2, kind = xaf_rng_range(seed, 4)
        if al_num_eq(kind, 0):
            return (s2, "(FZero)")
        elif al_num_eq(kind, 1):
            s3, c = xaf_rng_pick_or(s2, xaf_small_int_pool(), "0")
            return (s3, ("(FLeaf " + c + ")"))
        else:
            s3, l = xaf_gen_ftree(s2, al_wrap((depth - 1)))
            s4, r = xaf_gen_ftree(s3, al_wrap((depth - 1)))
            return (s4, ("(FNode " + l + " " + r + ")"))

# Synthesize an ADT/struct/nested-match fuzz program exercising FTree constructors, FPair updates, and wildcards.
def xaf_gen_adt_prog(seed: int) -> tuple[int, str]:
    s2, w1 = xaf_rng_pick_or(seed, xaf_small_int_pool(), "0")
    s3, w2 = xaf_rng_pick_or(s2, xaf_small_int_pool(), "0")
    s4, w3 = xaf_rng_pick_or(s3, xaf_small_int_pool(), "0")
    s5, w4 = xaf_rng_pick_or(s4, xaf_small_int_pool(), "0")
    s6, t1 = xaf_gen_ftree(s5, 3)
    s7, t2 = xaf_gen_ftree(s6, 2)
    s8, wild_kind = xaf_rng_range(s7, 2)
    s9, use_update = xaf_rng_range(s8, 2)
    wild_tok = ("_" if al_num_eq(wild_kind, 0) else "t")
    p_expr = (
        ("(make-fpair " + w1 + " " + w2 + ")")
        if al_num_eq(use_update, 0)
        else ("(fpair-with-a (make-fpair " + w1 + " " + w2 + ") " + w3 + ")")
    )
    src = string_join(
        [
            "(data FTree (FZero) (FLeaf (v i64)) (FNode (l FTree) (r FTree)))",
            "(struct FPair (a i64) (b i64))",
            "(def eval-ft ((tr FTree)) -> i64",
            "  (match tr",
            ("    ((FZero) " + w1 + ")"),
            "    ((FLeaf v) v)",
            ("    ((FNode (FLeaf x) (FLeaf y)) (+ " + w2 + " (+ x y)))"),
            ("    ((FNode (FLeaf x) _) (+ " + w3 + " x))"),
            "    ((FNode l r) (+ (eval-ft l) (eval-ft r)))))",
            "(def mix-fp ((p FPair) (k i64)) -> i64",
            "  (+ (fpair-a p) (+ (fpair-b p) k)))",
            "(def nested-chk ((tr FTree)) -> i64",
            "  (match tr",
            ("    ((FNode (FNode (FLeaf a) _) _) (+ a " + w4 + "))"),
            "    ((FNode _ (FLeaf b)) b)",
            "    ((FLeaf v) v)",
            ("    (" + wild_tok + " " + w1 + ")))"),
            "(def fuzz-main () -> i64",
            ("  (let* ((tr1 " + t1 + ")"),
            ("         (tr2 " + t2 + ")"),
            ("         (fp " + p_expr + "))"),
            "    (+ (eval-ft tr1) (+ (nested-chk tr2) (mix-fp fp (eval-ft tr2))))))"
        ],
        "\n"
    )
    return (s9, src)

# Synthesize a -O2 stress program covering lexical shadowing, closure capture, FBIP vector loops, aliasing, real XMM/GPR LICM hoisting, and LICM hygiene bailout.
# Avoids reserved __xa_licm_0 naming when generating programs destined for the JIT batch harness.
def xaf_gen_o2_stress_prog_ex(seed: int, for_jit: bool) -> tuple[int, str]:
    s2, n_raw = xaf_rng_range(seed, 20)
    s3, it_raw = xaf_rng_range(s2, 35)
    s4, k1 = xaf_rng_pick_or(s3, xaf_small_int_pool(), "0")
    s5, k2 = xaf_rng_pick_or(s4, xaf_small_int_pool(), "0")
    s6, k3 = xaf_rng_pick_or(s5, xaf_small_int_pool(), "0")
    s7, licm_n = xaf_rng_range(s6, 15)
    vlen = al_wrap((8 + n_raw))
    iters = al_wrap((12 + it_raw))
    ln = al_wrap((3 + licm_n))
    guard_var = ("licm-tmp" if al_truthy(for_jit) else "__xa_licm_0")
    src = string_join(
        [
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
            ("    (let ((" + guard_var + " (f64+ a (f64 1))))"),
            ("      (o2-licm-guard (f64+ (f64- (f64+ " + guard_var + " " + guard_var + ") a) (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1)))))"),
            "(def fuzz-main ()",
            ("  (let* ((sh (o2-let-shad " + k1 + " " + k2 + " " + k3 + " (lambda (u v) (+ u (* v 2)))))"),
            ("         (cl (o2-let-clo " + k1 + " " + k2 + "))"),
            ("         (iv0 (i64-vec-make " + str(vlen) + " 5))"),
            ("         (iv1 (o2-iv-loop 0 " + str(iters) + " iv0 " + str(vlen) + "))"),
            ("         (fv0 (f64-vec-from-list (o2-mk-f64-list " + str(vlen) + " nil)))"),
            ("         (fv1 (o2-fv-loop 0 " + str(iters) + " fv0 " + str(vlen) + "))"),
            "         (vv0 (vec 0 0 0 0 0 0 0 0))",
            ("         (vv1 (o2-vv-loop 0 " + str(iters) + " vv0 8))"),
            "         (al0 (i64-vec-make 4 7))",
            "         (al1 (o2-iv-loop 0 4 al0 4))",
            ("         (lh (o2-licm-hoist (f64 0) (f64 " + k1 + ") (f64 " + k2 + ") " + str(ln) + "))"),
            ("         (lg (o2-licm-gpr 0 " + str(ln) + " " + k3 + " iv1 0))"),
            ("         (lgr (o2-licm-guard (f64 0) (f64 " + k1 + ") (f64 " + k2 + ") " + str(ln) + ")))"),
            "    (list sh cl (i64-vec-sum iv1) (f64->int (f64-vec-sum fv1))",
            "          (o2-vec-sum vv1 0 8 0) (i64-vec-ref al0 0) (i64-vec-ref al1 0) lh lg lgr)))"
        ],
        "\n"
    )
    return (s7, src)

# Synthesize the default AOT -O2 stress program (including __xa_licm_0 collision testing).
def xaf_gen_o2_stress_prog(seed: int) -> tuple[int, str]:
    return xaf_gen_o2_stress_prog_ex(seed, None)

# Pool of out-of-bounds and fixnum-extreme indices for adversarial bounds-check fuzzing.
def xaf_adv_oob_pool() -> XafzStrList:
    return ["1000", "-1000", "99", "-99", "1152921504606846975", "-1152921504606846976"]

# Pool of ill-typed runtime values used to provoke dynamic type-tag errors under xa-try.
def xaf_adv_bad_pool() -> XafzStrList:
    return ["0", "nil", "t", "(vec 1 2)", "'(1 2)", "(f64 1)"]

# Synthesize one adversarial xa-try check probing OOB indexing or wrong-type string/vector operations.
def xaf_adv_pick_one(seed: int, idx: int) -> tuple[int, str]:
    s2, oob = xaf_rng_pick_or(seed, xaf_adv_oob_pool(), "1000")
    s3, bad = xaf_rng_pick_or(s2, xaf_adv_bad_pool(), "0")
    s4, kind = xaf_rng_range(s3, 14)
    expr = (lambda __xar_k: (("(adv-err-p (xa-try (lambda () (string-ref \"a\" " + oob + "))))") if al_equal(__xar_k, 0) else (("(adv-err-p (xa-try (lambda () (char-code-at \"abc\" " + oob + "))))") if al_equal(__xar_k, 1) else (("(adv-err-p (xa-try (lambda () (vec-ref (vec 1 2) " + oob + "))))") if al_equal(__xar_k, 2) else (("(adv-err-p (xa-try (lambda () (i64-vec-ref (i64-vec-make 2 7) " + oob + "))))") if al_equal(__xar_k, 3) else (("(adv-err-p (xa-try (lambda () (f64-vec-ref (f64-vec-from-list (list (f64 1) (f64 1))) " + oob + "))))") if al_equal(__xar_k, 4) else (("(stringp (substring \"abc\" " + oob + " 2))") if al_equal(__xar_k, 5) else (("(adv-err-p (xa-try (lambda () (string-ref (adv-dyn " + bad + ") 0))))") if al_equal(__xar_k, 6) else (("(adv-err-p (xa-try (lambda () (substring (adv-dyn " + bad + ") 0 1))))") if al_equal(__xar_k, 7) else (("(adv-err-p (xa-try (lambda () (string-length (adv-dyn " + bad + ")))))") if al_equal(__xar_k, 8) else (("(adv-err-p (xa-try (lambda () (char-code (adv-dyn " + bad + ")))))") if al_equal(__xar_k, 9) else (("(adv-err-p (xa-try (lambda () (string-downcase (adv-dyn " + bad + ")))))") if al_equal(__xar_k, 10) else (("(adv-err-p (xa-try (lambda () (string-append (adv-dyn " + bad + ") \"x\"))))") if al_equal(__xar_k, 11) else (("(adv-err-p (xa-try (lambda () (string-eq-at (adv-dyn " + bad + ") 0 \"a\"))))") if al_equal(__xar_k, 12) else ("(adv-err-p (xa-try (lambda () (string-find (adv-dyn " + bad + ") \"a\" 0))))")))))))))))))))(kind)
    return (s4, expr)

# Generate a list of k adversarial safety check expressions for a single fuzz program.
def xaf_adv_gen_list(seed: int, k: int, acc: XafzStrList) -> tuple[int, XafzStrList]:
    if (k <= 0):
        return (seed, reverse(acc))
    else:
        s2, e = xaf_adv_pick_one(seed, k)
        return xaf_adv_gen_list(s2, al_wrap((k - 1)), cons(e, acc))

# Synthesize a !try adversarial safety program pairing mandatory core probes with randomized OOB/type checks.
def xaf_gen_adv_prog(seed: int) -> tuple[int, str]:
    s2, checks = xaf_adv_gen_list(seed, 7, None)
    all_chks = cons(
        "(adv-err-p (xa-try (lambda () (string-length (adv-dyn 0)))))",
        cons(
            "(adv-err-p (xa-try (lambda () (char-code (adv-dyn 0)))))",
            cons(
                "(adv-err-p (xa-try (lambda () (symbol-to-string (adv-dyn 0)))))",
                cons("(adv-err-p (xa-try (lambda () (string-to-number (adv-dyn 0)))))", checks)
            )
        )
    )
    src = string_join(
        [
            "(def adv-dyn (x) x)",
            "(def adv-err-p (r) (and (vecp r) (eq (at r 0) 'err)))",
            "(def fuzz-main () !try",
            ("  (list " + string_join(all_chks, " ") + "))")
        ],
        "\n"
    )
    return (s2, src)

# Pool of large f64 factors whose product overflows fixnum into BigInt during f64->int conversion.
def xaf_big_f64_mul_pool() -> XafzStrList:
    return ["1500000000", "2000000000", "2500000000", "3000000000", "4000000000", "-2000000000", "-3000000000"]

# Pool of small prime multipliers for closure and multi-value stress expressions.
def xaf_small_coef_pool() -> XafzStrList:
    return ["2", "3", "5", "7", "11"]

# First disjoint pool of string keys for HAMT map put/get/del stress.
def xaf_str_key_pool_a() -> XafzStrList:
    return ["\"ka\"", "\"alpha\"", "\"k0\"", "\"red\""]

# Second disjoint pool of string keys for HAMT map put/get/del stress.
def xaf_str_key_pool_b() -> XafzStrList:
    return ["\"kb\"", "\"beta\"", "\"k1\"", "\"blue\""]

# Third disjoint pool of string keys for HAMT map put/get/del stress.
def xaf_str_key_pool_c() -> XafzStrList:
    return ["\"kc\"", "\"gamma\"", "\"k2\"", "\"green\""]

# First disjoint pool of integer keys for HAMT map put/get/del stress.
def xaf_int_key_pool_a() -> XafzStrList:
    return ["-7", "-3", "101", "505"]

# Second disjoint pool of integer keys for HAMT map put/get/del stress.
def xaf_int_key_pool_b() -> XafzStrList:
    return ["77", "202", "999", "-42"]

# Synthesize a comprehensive stress program targeting builtin shadowing, closures, multi-values, HAMT maps, f64->int BigInt, and GC64K TCO.
def xaf_gen_jit_stress_prog(seed: int) -> tuple[int, str]:
    s1, k1 = xaf_rng_pick_or(seed, xaf_small_int_pool(), "0")
    s2, k2 = xaf_rng_pick_or(s1, xaf_small_int_pool(), "0")
    s3, k3 = xaf_rng_pick_or(s2, xaf_small_int_pool(), "0")
    s4, c1 = xaf_rng_pick_or(s3, xaf_small_coef_pool(), "2")
    s5, c2 = xaf_rng_pick_or(s4, xaf_small_coef_pool(), "2")
    s6, c3 = xaf_rng_pick_or(s5, xaf_small_coef_pool(), "2")
    s7, sk1 = xaf_rng_pick_or(s6, xaf_str_key_pool_a(), "\"ka\"")
    s8, sk2 = xaf_rng_pick_or(s7, xaf_str_key_pool_b(), "\"kb\"")
    s9, sk3 = xaf_rng_pick_or(s8, xaf_str_key_pool_c(), "\"kc\"")
    s10, ik1 = xaf_rng_pick_or(s9, xaf_int_key_pool_a(), "-7")
    s11, ik2 = xaf_rng_pick_or(s10, xaf_int_key_pool_b(), "77")
    s12, big_mul = xaf_rng_pick_or(s11, xaf_big_f64_mul_pool(), "1500000000")
    s13, mv_raw = xaf_rng_range(s12, 12)
    s14, it_raw = xaf_rng_range(s13, 141)
    s15, top_sh_kind = xaf_rng_range(s14, 2)
    s16, bi_sh_kind = xaf_rng_range(s15, 2)
    mv_n = al_wrap((4 + mv_raw))
    tco_iters = al_wrap((120 + it_raw))
    top_sh_def = (
        "(def i64-vec-len (x) (cat \"sh:\" (str x)))"
        if al_num_eq(top_sh_kind, 0)
        else "(def i64-vec-len (x) (list \"sh\" x (+ x 1)))"
    )
    bi_clo = (
        ("(lambda (v) (cat \"v:\" (str (+ (* v " + c1 + ") " + c2 + "))))")
        if al_num_eq(bi_sh_kind, 0)
        else ("(lambda (v) (+ (* v " + c1 + ") " + c2 + "))")
    )
    src = string_join(
        [
            top_sh_def,
            ("(def error (x) (if (numberp x) (+ x " + k1 + ") 0))"),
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
            ("    (f-mv3 (fx- n 1) (+ s n) (+ p (fx* n " + c2 + ")))))"),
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
            ("  (bind (mv-a mv-b) (f-mv2 " + k1 + " " + k2 + ")"),
            ("    (bind (mv-s mv-p mv-t) (f-mv3 " + str(mv_n) + " mv-a mv-b)"),
            ("      (let* ((sh-top (f-id (i64-vec-len " + k2 + ")))"),
            ("             (sh-err (if nil \"dead\" (error " + k3 + ")))"),
            ("             (sh-bi (f-shad-bi " + bi_clo + " " + k1 + "))"),
            ("             (sh-fx (f-shad-fx (lambda (u v) (+ u (* v " + c3 + "))) " + k2 + " " + k3 + "))"),
            ("             (sh-fx2 (f-shad-fx2 (lambda (u s) s) (f-typed-id " + k2 + ")))"),
            ("             (clo (f-mk-clo " + k1 + " " + c2 + "))"),
            ("             (fc1 (funcall clo " + k2 + " " + k3 + "))"),
            ("             (fc2 (apply clo (list " + k3 + " " + k1 + ")))"),
            ("             (m0 (map " + sk1 + " " + k1 + " " + ik1 + " " + k2 + "))"),
            ("             (m1 (put (put m0 " + sk2 + " " + k3 + ") " + ik2 + " (+ " + k1 + " " + k2 + ")))"),
            ("             (m2 (del m1 " + sk1 + "))"),
            ("             (m3 (put (del m2 " + ik1 + ") " + sk3 + " (+ " + k2 + " " + k3 + ")))"),
            ("             (m-res (list (get m0 " + sk1 + ") (has m2 " + sk1 + ") (has m1 " + sk1 + ")"),
            ("                          (get m3 " + sk2 + ") (get m3 " + sk3 + ") (has m3 " + ik1 + ")"),
            ("                          (get m3 " + ik2 + ") (len m3)))"),
            ("             (fi-sm (f64->int (f64+ (f64 " + k1 + ") (f64* (f64 " + k2 + ") (f64 " + c3 + ")))))"),
            ("             (ii-sm (int (f64- (f64 " + k3 + ") (f64 " + k1 + "))))"),
            ("             (fb-big (f64* (f64 1000000000) (f64 " + big_mul + ")))"),
            "             (bi1 (f64->int fb-big))",
            "             (bi2 (int fb-big))",
            ("             (bi-res (list bi1 (+ bi1 " + k1 + ") bi2 (- bi2 " + k2 + ") (+ bi1 bi2)))"),
            ("             (tco-res (f-gc-tco 0 " + str(tco_iters) + " nil (vec 0 0 0 0) (map) 0)))"),
            "        (list sh-top sh-err sh-bi sh-fx sh-fx2",
            "              (list mv-a mv-b mv-s mv-p mv-t)",
            "              (list fc1 fc2) m-res",
            "              (list fi-sm ii-sm) bi-res tco-res)))))"
        ],
        "\n"
    )
    return (s16, src)

# Synthesize a randomized Wave-2 fuzz program covering module/import, generic data/struct, !unique, contracts, match :when/or, defmacro, packed vectors, f64 NaN/Inf, catch-return, and !actors.
def xaf_gen_wave2_prog(seed: int) -> tuple[int, str]:
    s1, k1_raw = xaf_rng_range(seed, 25)
    s2, k2_raw = xaf_rng_range(s1, 20)
    s3, bv_raw = xaf_rng_range(s2, 30)
    s4, th_raw = xaf_rng_range(s3, 20)
    s5, bkind = xaf_rng_range(s4, 3)
    s6, cr1_raw = xaf_rng_range(s5, 12)
    s7, cr2_raw = xaf_rng_range(s6, 12)
    s8, act_raw = xaf_rng_range(s7, 50)
    s9, u8_raw = xaf_rng_range(s8, 100)
    s10, i32_raw = xaf_rng_range(s9, 25)
    s11, f32_raw = xaf_rng_range(s10, 5)
    k1 = al_wrap((k1_raw + 1))
    k2 = al_wrap((k2_raw + 1))
    bv = al_wrap((bv_raw + 1))
    th = al_wrap((th_raw + 1))
    box_expr = (lambda __xar_k: ("(WEmpty)" if al_equal(__xar_k, 0) else (("(WFull " + str(bv) + ")") if al_equal(__xar_k, 1) else ("(WAlt " + str(bv) + ")"))))(bkind)
    act_v = al_wrap((act_raw + 1))
    i32_v = al_wrap((i32_raw - 10))
    f32_v = al_wrap((f32_raw + 1))
    src = string_join(
        [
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
            ("  (let* ((m1 (wm/add-k " + str(k1) + " " + str(k2) + "))"),
            ("         (m2 (car (wm/mk-pair " + str(k1) + ")))"),
            ("         (p (make-wpair " + str(k1) + " " + str(k2) + "))"),
            ("         (mg1 (w2-match-guard " + box_expr + " " + str(th) + "))"),
            ("         (mg2 (w2-match-guard (WAlt " + str(al_wrap((th + 5))) + ") " + str(th) + "))"),
            ("         (mc (w2-twice " + str(k2) + "))"),
            "         ((uv0 !i64-vec) (i64-vec-make 4 0))",
            "         ((uv !i64-vec) (w2-uniq-sum uv0 0 4))",
            ("         ((pv0 (!vec i64)) (vec " + str(k1) + " " + str(k2) + "))"),
            ("         ((pv1 (!vec i64)) (w2-uniq-bump pv0 " + str(k2) + "))"),
            ("         (fv (f32-vec-set (f32-vec-make 3 (f64 1)) 1 (f64 " + str(f32_v) + ")))"),
            ("         (iv32 (i32-vec-set (i32-vec-make 3 2) 2 " + str(i32_v) + "))"),
            ("         (uv8 (u8-vec-set (u8-vec-make 3 10) 0 " + str(u8_raw) + "))"),
            "         (inf (f64/ (f64 1) (f64 0)))",
            "         (ninf (f64/ (f64 -1) (f64 0)))",
            "         (nan (f64/ (f64 0) (f64 0)))",
            "         (fp-chk (list (f64> inf (f64 1000)) (f64< ninf (f64 -1000))",
            "                       (not (f64= nan nan)) (str inf) (str ninf) (str nan)))",
            ("         (cr (list (w2-catch " + str(cr1_raw) + ") (w2-catch " + str(cr2_raw) + ")))"),
            ("         (w (spawn w2-act-worker (list (self) " + str(act_v) + ")))"),
            "         (ar (recv)))",
            "    (list m1 m2 (wpair-fst p) (wpair-snd p) mg1 mg2 mc",
            "          (i64-vec-sum uv) (vec-ref pv1 0) (f64->int (f32-vec-dot fv fv))",
            "          (i32-vec-dot iv32 iv32) (u8-vec-sum uv8) fp-chk cr ar)))"
        ],
        "\n"
    )
    return (s11, src)

# Return curated regression cases 0-3 covering fixnum/BigInt boundaries, ADTs/structs, -O2 stress, and safety traps.
# local
def xaf_curated_cases_core() -> XafzCuratedList:
    return [
        [
            0,
            "curated-int-boundary",
            string_join(
                [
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
        [
            1,
            "curated-adt-struct",
            string_join(
                [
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
        [
            2,
            "curated-o2-stress",
            string_join(
                [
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
        [
            3,
            "curated-adv-safety",
            string_join(
                [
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

# Return curated regression case 4 covering closures, builtin shadowing, HAMT maps, multi-value returns, and GC64K TCO.
# local
def xaf_curated_cases_jit() -> XafzCuratedList:
    return [
        [
            4,
            "curated-jit-shadow-hamt-mv",
            string_join(
                [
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

# Return curated regression case 5 covering Wave-2 modules, generics, !unique, contracts, macros, packed vecs, and actors.
# local
def xaf_curated_cases_wave2() -> XafzCuratedList:
    return [
        [
            5,
            "curated-wave2",
            string_join(
                [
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

# Return the 6 deterministic curated regression programs run under --self-test across all generator families.
def xaf_curated_cases() -> XafzCuratedList:
    return append(xaf_curated_cases_core(), append(xaf_curated_cases_jit(), xaf_curated_cases_wave2()))

# Locate an executable Lean 4 binary from an explicit path (failing closed without fallback) or owner-verified host installs/PATH.
# !caps: (!fs-ro !exec !try)
def xaf_resolve_lean(explicit: str | None) -> str | None:
    if (not (explicit is None)):
        if al_truthy(xaf_executable_p(explicit)):
            return explicit
        else:
            return None
    else:
        sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac"
        ex = sys_exec(["/bin/sh", "-c", sh_cmd], "")
        found = (xaf_trim(nth(1, ex)) if al_num_eq(nth(0, ex), 0) else "")
        if ((al_len(found) > 0) and al_truthy(xaf_executable_p(found))):
            return found
        elif al_truthy(xaf_executable_p("/usr/local/bin/lean")):
            return "/usr/local/bin/lean"
        elif al_truthy(xaf_executable_p("/usr/bin/lean")):
            return "/usr/bin/lean"
        else:
            return None

# Execute a subprocess under a bounded wall timeout and classify exit codes into ok output, timeout, failure, or signal crash.
# !caps: !exec
def xaf_run_cmd(argv: XafzStrList, label: str) -> tuple[bool, str]:
    res = sys_exec(cons("timeout", cons("-k", cons("5", cons("120", argv)))), "")
    rc = nth(0, res)
    out = nth(1, res)
    err = nth(2, res)
    if al_num_eq(rc, 124):
        return (None, (label + " TIMEOUT (120s) out=" + xaf_trunc(out, 160) + " err=" + xaf_trunc(err, 160)))
    elif ((rc < 0) or (rc >= 128)):
        return (None, (label + " SIGNAL CRASH rc=" + str(rc) + " out=" + xaf_trunc(out, 160) + " err=" + xaf_trunc(err, 160)))
    elif (not al_num_eq(rc, 0)):
        return (None, (label + " failed rc=" + str(rc) + " out=" + xaf_trunc(out, 160) + " err=" + xaf_trunc(err, 160)))
    else:
        return (True, out)

# Parenthesize negative integer literals so they parse unambiguously in Lean 4 theorem statements.
def xaf_format_lean_int(s: str) -> str:
    if ((al_len(s) > 0) and al_num_eq(al_at(s, 0), 45)):
        return ("(" + s + ")")
    else:
        return s

# Scan to the next LF byte without calling a predicate for each byte; preserve the end-of-input sentinel.
def xaf_find_nl(s: str, i: int, n: int) -> int:
    hit = bytes_find_byte(s, i, 10)
    if ((hit < 0) or (hit >= n)):
        return n
    else:
        return hit

# Whitelist standard Lean 4 kernel axioms (propext, Classical.choice, Quot.sound) for oracle proofs.
def xaf_allowed_axiom_p(ax: str) -> bool:
    return (al_equal(ax, "propext") or (al_equal(ax, "Classical.choice") or al_equal(ax, "Quot.sound")))

# Validate every comma-separated axiom name reported by Lean's #print axioms against the whitelist.
def xaf_check_axioms_csv(s: str, i: int, n: int) -> XafzOkAny:
    if (i > n):
        return cons(True, None)
    else:
        comma = string_find(s, ",", i)
        end = (n if (comma < 0) else comma)
        item = xaf_trim(al_sub(s, i, end))
        nxt = (al_wrap((n + 1)) if (comma < 0) else al_wrap((comma + 1)))
        if al_num_eq(al_len(item), 0):
            return xaf_check_axioms_csv(s, nxt, n)
        elif al_truthy(xaf_allowed_axiom_p(item)):
            return xaf_check_axioms_csv(s, nxt, n)
        else:
            return cons(None, item)

# Scan Lean 4 output line by line to reject warnings/forbidden axioms and require an oracle_match axiom report.
def xaf_verify_oracle_axioms_loop(text: str, i: int, n: int, found_ok: bool) -> XafzOkAny:
    if (i >= n):
        if al_truthy(found_ok):
            return cons(True, None)
        else:
            return cons(None, "missing #print axioms oracle_match report")
    else:
        nl = xaf_find_nl(text, i, n)
        line = al_sub(text, i, nl)
        nxt = (al_wrap((nl + 1)) if (nl < n) else n)
        low = string_downcase(line)
        if al_truthy(xaf_contains(low, "warning:")):
            return cons(None, ("lean emitted warning: " + xaf_trunc(line, 160)))
        else:
            noax_p = xaf_contains(line, "'oracle_match' does not depend on any axioms")
            dep_pos = string_find(line, "' depends on axioms: [", 0)
            if al_truthy(noax_p):
                return xaf_verify_oracle_axioms_loop(text, nxt, n, True)
            elif (dep_pos >= 0):
                lb = al_wrap((dep_pos + 22))
                rb = string_find(line, "]", lb)
                if (rb < 0):
                    return cons(None, ("malformed axiom line: " + xaf_trunc(line, 160)))
                else:
                    chk = xaf_check_axioms_csv(al_sub(line, lb, rb), 0, al_wrap((rb - lb)))
                    if (head(chk) is None):
                        return cons(None, ("forbidden axiom in Lean oracle: " + tail(chk)))
                    else:
                        return xaf_verify_oracle_axioms_loop(text, nxt, n, (found_ok if al_truthy(found_ok) else xaf_contains(line, "'oracle_match' depends on axioms:")))
            else:
                return xaf_verify_oracle_axioms_loop(text, nxt, n, found_ok)

# Scan NUL-delimited KEY=VAL records in /proc/self/environ for an exact variable name match.
# local
def xaf_proc_env_find(buf: str, pos: int, n: int, name: str, nlen: int) -> str | None:
    if (pos >= n):
        return None
    else:
        nul = bytes_find_byte(buf, pos, 0)
        end = (n if (nul < 0) else nul)
        elen = al_wrap((end - pos))
        if ((elen > nlen) and
            al_num_eq(al_at(buf, al_wrap((pos + nlen))), 61) and
            al_truthy(string_eq_at(buf, pos, name))):
            return al_sub(buf, al_wrap((pos + al_wrap((nlen + 1)))), end)
        else:
            return xaf_proc_env_find(buf, al_wrap((end + 1)), n, name, nlen)

# Read /proc/self/environ without forking, returning (cons t buf) on success or (cons nil "") when procfs is unavailable.
# local
# !caps: (!fs-ro !try)
def xaf_proc_env_read() -> XafzOkStr:
    r = xa_try((lambda : read_file("/proc/self/environ")))
    if (vecp(r) and al_eq(al_at(r, 0), sym("ok"))):
        return cons(True, al_at(r, 1))
    else:
        return cons(None, "")

# Look up an environment variable directly from /proc/self/environ without forking, returning nil if absent or procfs unreadable.
# local
# !caps: (!fs-ro !try)
def xaf_getenv(name: str) -> str | None:
    pr = xaf_proc_env_read()
    if al_truthy(head(pr)):
        buf = tail(pr)
        return xaf_proc_env_find(buf, 0, al_len(buf), name, al_len(name))
    else:
        return None

# Return true iff td is safe as a single colon-delimited LEAN_PATH directory entry (no ':', NUL, LF, CR).
# local
def xaf_lean_path_dir_safe_p(td: str) -> bool:
    return (
        al_bool((al_len(td) > 0)) and
        (
            al_bool((bytes_find_byte(td, 0, 58) < 0)) and
            (
                al_bool((bytes_find_byte(td, 0, 0) < 0)) and
                (al_bool((bytes_find_byte(td, 0, 10) < 0)) and al_bool((bytes_find_byte(td, 0, 13) < 0)))
            )
        )
    )

# Construct LEAN_PATH=<td_dir>[:<existing>] env entry for importing the fresh per-run FuzzPrelude.olean.
# local
# !caps: (!fs-ro !try)
def xaf_lean_path_env(td: str) -> str:
    old = xaf_getenv("LEAN_PATH")
    if ((not (old is None)) and (al_len(old) > 0)):
        return ("LEAN_PATH=" + td + ":" + old)
    else:
        return ("LEAN_PATH=" + td)

# Extract the exact live alien-lean FuzzCheck prelude into td/FuzzPrelude.lean and return its exact prefix string, or nil.
# Disables prelude caching cleanly when td contains ':' (unsafe for LEAN_PATH), procfs is unavailable, or extraction produces no file.
# local
# !caps: (!fs !exec !try)
def xaf_prepare_lean_prelude(lean_tool: str, td: str) -> str | None:
    if ((not al_truthy(xaf_lean_path_dir_safe_p(td))) or (not al_truthy(head(xaf_proc_env_read())))):
        return None
    else:
        probe_aln = xaf_path_join(td, "_prelude_probe.aln")
        probe_lean = xaf_path_join(td, "_prelude_probe.lean")
        pre_lean = xaf_path_join(td, "FuzzPrelude.lean")
        w1 = xa_try((lambda : write_file(probe_aln, "(def fuzz-main () 0)\n")))
        if (not (vecp(w1) and al_eq(al_at(w1, 0), sym("ok")))):
            return None
        else:
            ok_ex, _msg_ex = xaf_run_cmd([lean_tool, "--file", probe_aln, "--module", "FuzzCheck", "--out", probe_lean], "lean prelude probe")
            if (ok_ex is None):
                return None
            else:
                st = sys_stat(probe_lean)
                if ((st is None) or al_truthy(nth(3, st)) or (nth(0, st) <= 0)):
                    return None
                else:
                    rr = xa_try((lambda : read_file(probe_lean)))
                    if (not (vecp(rr) and al_eq(al_at(rr, 0), sym("ok")))):
                        return None
                    else:
                        psrc = al_at(rr, 1)
                        pos = string_find(psrc, "\ndef fuzz_main : AVal :=", 0)
                        if (pos <= 0):
                            return None
                        else:
                            prefix = al_sub(psrc, 0, al_wrap((pos + 1)))
                            if al_truthy(xaf_contains(prefix, "sorry")):
                                return None
                            else:
                                w2 = xa_try((lambda : write_file(pre_lean, (prefix + "\nend FuzzCheck\n"))))
                                if (vecp(w2) and al_eq(al_at(w2, 0), sym("ok"))):
                                    return prefix
                                else:
                                    return None

# Compile td/FuzzPrelude.lean fresh via live Lean 4 into td/FuzzPrelude.olean, requiring rc=0, zero warnings, and non-empty output.
# local
# !caps: (!fs-ro !exec)
def xaf_compile_lean_prelude(lean_bin: str, td: str) -> bool:
    pre_lean = xaf_path_join(td, "FuzzPrelude.lean")
    olean = xaf_path_join(td, "FuzzPrelude.olean")
    res = sys_exec([lean_bin, "-R", td, "-j", "4", "-o", olean, pre_lean], "")
    rc = nth(0, res)
    out = xaf_trim(nth(1, res))
    err = xaf_trim(nth(2, res))
    if (al_num_eq(rc, 0) and al_num_eq(al_len(out), 0) and al_num_eq(al_len(err), 0)):
        st = sys_stat(olean)
        return (
            al_bool((not (st is None))) and
            (al_bool((not al_truthy(nth(3, st)))) and al_bool((nth(0, st) > 0)))
        )
    else:
        return None

# Extract one fuzz case to Lean 4 via alien-lean into td/<case-id>.lean, verifying a non-empty file was written.
# local
# !caps: (!fs !exec !try)
def xaf_lean_extract_case(lean_tool: str, td: str, case_id: str, lp: str) -> str | None:
    if (not al_truthy(xaf_executable_p(lean_tool))):
        return (case_id + " Lean oracle requested but alien-lean unavailable")
    else:
        lean_file = xaf_path_join(td, (case_id + ".lean"))
        ok_ex, msg_ex = xaf_run_cmd([lean_tool, "--file", lp, "--module", "FuzzCheck", "--out", lean_file], (case_id + " alien-lean"))
        if (ok_ex is None):
            return msg_ex
        else:
            st = sys_stat(lean_file)
            if ((not (st is None)) and (not al_truthy(nth(3, st))) and (nth(0, st) > 0)):
                return None
            else:
                return (case_id + " alien-lean produced no output file: " + lean_file)

# Build the oracle_match suffix appended after an extracted `end FuzzCheck`. Extracted model-dependent ops take an
# arbitrary AValModel, so the interpretation is always declared; non-recursive helpers are unfolded by `simp` before
# falling back to fully-unfolding `rfl` (avoiding exponential call-by-name `whnf` on nested `let __xg1` guards).
# local
def xaf_lean_oracle_thm(lsrc: str, native_out: str) -> str:
    lint = xaf_format_lean_int(native_out)
    has_typed = xaf_contains(lsrc, "def fuzz_main_typed")
    has_fuel = xaf_contains(lsrc, "def fuzz_main (fuel : Nat)")
    has_case = xaf_contains(lsrc, "aCaseHit")
    has_fhelp = xaf_contains(lsrc, "def f_help")
    has_nested = xaf_contains(lsrc, "def nested_chk")
    has_mixfp = xaf_contains(lsrc, "def mix_fp")
    case_lem = (
        ("-- A NaN or data-tag/int comparison against the key depends on the interpretation.\n" + "private theorem aCaseHit_int (sc : FuzzCheck.AVal) (y : Int) :\n" + "    FuzzCheck.aCaseHit sc [FuzzCheck.AVal.int y] =\n" + "      (if FuzzCheck.aHasNaN sc || FuzzCheck.aHasDataTagIntCmp sc (FuzzCheck.AVal.int y) then\n" + "         FuzzCheck.aUnmodelled \"case-opaque\" (FuzzCheck.AVal.pair sc (FuzzCheck.AVal.int y))\n" + "       else FuzzCheck.aBool (FuzzCheck.aValEq sc (FuzzCheck.AVal.int y))) := by\n" + "  simp [FuzzCheck.aCaseHit, FuzzCheck.aBool]\n")
        if al_truthy(has_case)
        else ""
    )
    simp_args = ("FuzzCheck.fuzz_main" + (", FuzzCheck.f_help" if al_truthy(has_fhelp) else "") + (", FuzzCheck.nested_chk" if al_truthy(has_nested) else "") + (", FuzzCheck.mix_fp" if al_truthy(has_mixfp) else "") + (", aCaseHit_int" if al_truthy(has_case) else ""))
    unfold_dec = "(apply of_decide_eq_true; with_unfolding_all rfl)"
    tactic = ("by\n  first\n  | decide\n  | decide +kernel\n" + "  | (simp [" + simp_args + "]; first | rfl | decide | " + unfold_dec + ")\n" + "  | (simp only [" + simp_args + "]; first | decide | " + unfold_dec + ")\n" + "  | " + unfold_dec)
    lhs = ("FuzzCheck.fuzz_main_typed" if al_truthy(has_typed) else ("FuzzCheck.fuzz_main 100" if al_truthy(has_fuel) else "FuzzCheck.fuzz_main"))
    rhs = (lint if al_truthy(has_typed) else (".int " + lint))
    return ("\n-- Extracted model-dependent ops take the interpretation; the oracle must hold for every one.\n" + "set_option linter.unusedSectionVars false\n" + "variable [FuzzCheck.AValModel]\n" + case_lem + "\n-- Differential fuzz oracle\n" + "set_option maxHeartbeats 1000000 in\n" + "set_option linter.unusedSimpArgs false in\n" + "theorem oracle_match : " + lhs + " = " + rhs + " := " + tactic + "\n" + "#print axioms oracle_match\n")

# Header reopening FuzzCheck over the imported FuzzPrelude.olean. Section variables do not cross module boundaries,
# so the extracted definitions re-declare the interpretation that the prelude's model-dependent ops require.
# local
def xaf_lean_fast_header() -> str:
    return ("import FuzzPrelude\nnamespace FuzzCheck\nset_option linter.unusedVariables false\n" + "set_option linter.unusedSectionVars false\nvariable [AValModel]\n")

# True when both markers occur in `s` and `a` comes first (ordering checks on generated Lean text).
# local
def xaf_before_p(s: str, a: str, b: str) -> bool:
    i = string_find(s, a, 0)
    j = string_find(s, b, 0)
    return (al_bool((i >= 0)) and al_bool((j > i)))

# Pin the oracle template: every extraction shape (no `case`, `case` + helper + fuel, ADT helpers, typed) declares the
# model before any statement that needs it, unfolds non-recursive helpers via `simp` before bare full-unfolding `rfl`
# (excluding fuel-recursive helpers), and the fast path re-declares the model.
# local
def xaf_lean_oracle_template_self_test() -> bool:
    var = "\nvariable [FuzzCheck.AValModel]\n"
    unfold_dec = "(apply of_decide_eq_true; with_unfolding_all rfl)"
    bare_unfold = ("\n  | " + unfold_dec + "\n")
    plain = xaf_lean_oracle_thm("def fuzz_main : AVal :=\n  (aVecRef (AVal.vec [AVal.int 1]) (AVal.int 0))\nend FuzzCheck\n", "1")
    cased = xaf_lean_oracle_thm(("def f_rec (fuel : Nat) (n : AVal) : AVal := n\n" + "def f_help (a : AVal) : AVal := a\n" + "def fuzz_main (fuel : Nat) : AVal :=\n" + "  (if aTruth (aCaseHit (AVal.int 1) [(AVal.int 1)]) then (AVal.int 2) else (AVal.int 3))\n"), "-5")
    adt = xaf_lean_oracle_thm(("def eval_ft (fuel : Nat) (tr : AVal) : AVal := tr\n" + "def mix_fp (p : AVal) (k : AVal) : AVal := k\n" + "def nested_chk (tr : AVal) : AVal := tr\n" + "def fuzz_main : AVal := (nested_chk (mix_fp (AVal.int 1) (AVal.int 2)))\n"), "189")
    typed = xaf_lean_oracle_thm("def fuzz_main_typed : Int := 3\n", "-3")
    fast = xaf_lean_fast_header()
    return (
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
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            xaf_before_p(fast, "import FuzzPrelude\n", "\nnamespace FuzzCheck\n")
                                                                            if al_truthy(xaf_before_p(fast, "\nnamespace FuzzCheck\n", "\nvariable [AValModel]\n"))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xaf_before_p(typed, var, "theorem oracle_match : FuzzCheck.fuzz_main_typed = (-3) := "))
                                                                        else None
                                                                    )
                                                                    if (not al_truthy(xaf_contains(adt, "eval_ft")))
                                                                    else None
                                                                )
                                                                if al_truthy(xaf_contains(adt, "simp only [FuzzCheck.fuzz_main, FuzzCheck.nested_chk, FuzzCheck.mix_fp]; "))
                                                                else None
                                                            )
                                                            if al_truthy(xaf_before_p(adt, "  | (simp [FuzzCheck.fuzz_main, FuzzCheck.nested_chk, FuzzCheck.mix_fp]; first | rfl | decide | ", bare_unfold))
                                                            else None
                                                        )
                                                        if al_truthy(xaf_before_p(adt, var, "theorem oracle_match : FuzzCheck.fuzz_main = .int 189 := "))
                                                        else None
                                                    )
                                                    if (not al_truthy(xaf_contains(cased, "of_decide_eq_true; rfl")))
                                                    else None
                                                )
                                                if (not al_truthy(xaf_contains(cased, "f_rec")))
                                                else None
                                            )
                                            if al_truthy(xaf_contains(cased, "simp only [FuzzCheck.fuzz_main, FuzzCheck.f_help, aCaseHit_int]; "))
                                            else None
                                        )
                                        if al_truthy(xaf_before_p(cased, "  | (simp [FuzzCheck.fuzz_main, FuzzCheck.f_help, aCaseHit_int]; first | rfl | decide | ", bare_unfold))
                                        else None
                                    )
                                    if al_truthy(xaf_before_p(cased, "private theorem aCaseHit_int", "theorem oracle_match : FuzzCheck.fuzz_main 100 = .int (-5) := "))
                                    else None
                                )
                                if al_truthy(xaf_before_p(cased, var, "private theorem aCaseHit_int"))
                                else None
                            )
                            if (not al_truthy(xaf_contains(plain, "of_decide_eq_true; rfl")))
                            else None
                        )
                        if (not al_truthy(xaf_contains(plain, "aCaseHit_int")))
                        else None
                    )
                    if al_truthy(xaf_contains(plain, "simp only [FuzzCheck.fuzz_main]; "))
                    else None
                )
                if al_truthy(xaf_before_p(plain, "  | (simp [FuzzCheck.fuzz_main]; first | rfl | decide | ", bare_unfold))
                else None
            )
            if al_truthy(xaf_contains(plain, unfold_dec))
            else None
        )
        if al_truthy(xaf_before_p(plain, var, "theorem oracle_match : FuzzCheck.fuzz_main = .int 1 := "))
        else None
    )

# Append oracle_match proof to extracted td/<case-id>.lean and kernel-check via live Lean 4 (importing fresh td/FuzzPrelude.olean when available).
# local
# !caps: (!fs !exec !try)
def xaf_lean_check_extracted(lean_bin: str, td: str, case_id: str, native_out: str, prelude_prefix: str | None, prelude_ok: bool, lean_path_env: str) -> str | None:
    lean_file = xaf_path_join(td, (case_id + ".lean"))
    rr = xa_try((lambda : read_file(lean_file)))
    if (not (vecp(rr) and al_eq(al_at(rr, 0), sym("ok")))):
        return (case_id + " failed to read extracted Lean file: " + lean_file)
    else:
        lsrc = al_at(rr, 1)
        thm = xaf_lean_oracle_thm(lsrc, native_out)
        if (al_truthy(xaf_contains(lsrc, "sorry")) or al_truthy(xaf_contains(thm, "sorry"))):
            return (case_id + " generated Lean file contains sorry")
        else:
            use_fast = (
                (
                    (string_eq_at(lsrc, 0, prelude_prefix) if al_truthy(xaf_lean_path_dir_safe_p(td)) else None)
                    if (not (prelude_prefix is None))
                    else None
                )
                if al_truthy(prelude_ok)
                else None
            )
            res = (
                (
                    lambda fast_file:
                        (
                            lambda rest:
                                (
                                    lambda fast_src:
                                        (write_file(fast_file, fast_src), sys_exec(["/usr/bin/env", lean_path_env, lean_bin, "-j", "2", fast_file], ""))[-1]
                                )((xaf_lean_fast_header() + rest + thm))
                        )(al_sub(lsrc, al_len(prelude_prefix), al_len(lsrc)))
                )(xaf_path_join(td, (case_id + "_fast.lean")))
                if al_truthy(use_fast)
                else (write_file(lean_file, (lsrc + thm)), sys_exec([lean_bin, lean_file], ""))[-1]
            )
            rc = nth(0, res)
            out = nth(1, res)
            err = nth(2, res)
            full_out = (out + "\n" + err)
            bt_sorry = ("uses " + bytes_byte(96) + "sorry" + bytes_byte(96))
            if ((rc < 0) or (rc >= 128)):
                return (case_id + " lean SIGNAL CRASH rc=" + str(rc))
            elif (not al_num_eq(rc, 0)):
                return (case_id + " lean oracle mismatch rc=" + str(rc) + " expected=" + native_out + " err=" + xaf_trunc(err, 240) + " out=" + xaf_trunc(out, 240))
            elif (al_truthy(xaf_contains(full_out, "sorryAx")) or
                al_truthy(xaf_contains(full_out, "uses 'sorry'")) or
                al_truthy(xaf_contains(full_out, bt_sorry))):
                return (case_id + " lean oracle used sorryAx/sorry")
            else:
                ax_chk = xaf_verify_oracle_axioms_loop(full_out, 0, al_len(full_out), None)
                if (head(ax_chk) is None):
                    return (case_id + " lean oracle axiom/warning check failed: " + tail(ax_chk))
                else:
                    return None

# Extract a fuzz case to Lean 4 via alien-lean, append an oracle_match proof, and kernel-check it with zero sorry/warnings.
# !caps: (!fs !exec !try)
def xaf_verify_lean_oracle(cfg: XafzCfg, td: str, case_id: str, lp: str, native_out: str) -> str | None:
    lean_tool = cfg.get("lean")
    lean_bin = cfg.get("lean-bin")
    if ((lean_bin is None) or (not al_truthy(xaf_executable_p(lean_tool)))):
        return (case_id + " Lean oracle requested but lean tool/binary unavailable")
    else:
        e_ex = xaf_lean_extract_case(lean_tool, td, case_id, lp)
        if (not (e_ex is None)):
            return e_ex
        else:
            return xaf_lean_check_extracted(lean_bin, td, case_id, native_out, al_map_get_or(cfg, "prelude-prefix", None), al_map_get_or(cfg, "prelude-ok", None), al_map_get_or(cfg, "lean-path-env", ""))

# Scan a numeric field in a live IR verification summary without copying a substring.
# local
def xaf_ir_summary_digits(out: str, pos: int, end: int) -> int:
    if (pos < end):
        c = al_at(out, pos)
        if ((c >= 48) and (c <= 57)):
            return xaf_ir_summary_digits(out, al_wrap((pos + 1)), end)
        else:
            return pos
    else:
        return pos

# Require one structured PASS line, not a mention inside other output or a mixed PASS/FAIL log.
# local
def xaf_ir_pass_summary_p(out: str, pos: int, n: int, seen: bool) -> bool:
    if (pos >= n):
        return seen
    else:
        end = xaf_find_nl(out, pos, n)
        if al_truthy(string_eq_at(out, pos, "IR-VERIFY FAIL")):
            return None
        elif al_truthy(string_eq_at(out, pos, "IR-VERIFY PASS (")):
            start = al_wrap((pos + 16))
            after = xaf_ir_summary_digits(out, start, end)
            return (
                (
                    (
                        (
                            xaf_ir_pass_summary_p(out, al_wrap((end + 1)), n, True)
                            if al_truthy(string_eq_at(out, after, " ms): "))
                            else None
                        )
                        if (al_wrap((after + 6)) < end)
                        else None
                    )
                    if (after > start)
                    else None
                )
                if (not al_truthy(seen))
                else None
            )
        else:
            return xaf_ir_pass_summary_p(out, al_wrap((end + 1)), n, seen)

# Return true when alien-ir-verify output contains a skipped-subcheck marker (e.g. elf_vs_gas=SKIPPED or [SKIP]).
# local
def xaf_ir_output_has_skip_p(out: str, err: str) -> bool:
    return al_or(
        xaf_contains(out, "SKIPPED"),
        lambda: al_or(xaf_contains(out, "[SKIP]"), lambda: xaf_contains(err, "[SKIP]"))
    )

# Check statement boundaries, duplicate summaries, malformed durations, and skip detection in the IR result parser.
# local
def xaf_ir_summary_self_test() -> bool:
    pass_ = "IR-VERIFY PASS (10 ms): verified"
    pass_skip = "IR-VERIFY PASS (10 ms): sizes=10 elf_vs_gas=SKIPPED(as not found)"
    mixed = (pass_ + "\nIR-VERIFY FAIL (12 ms): failed\n")
    duplicate = (pass_ + "\n" + pass_ + "\n")
    mention = ("warning: expected " + pass_)
    malformed = "IR-VERIFY PASS ( ms): verified"
    return (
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
                                                    lambda bok, _bm, _bt, _berr:
                                                        al_bool((bok is None))
                                                )(*(xaf_parse_batch_out_loop("BATCH_OK 9999999999999999999999999999 0\n", 0, 40, 1, 0, {}, None, 0)))
                                                if (xaf_parse_uint("9999999999999999999999999999") is None)
                                                else None
                                            )
                                            if (xaf_parse_uint("1152921504606846976") is None)
                                            else None
                                        )
                                        if al_equal(xaf_parse_uint("1152921504606846975"), 1152921504606846975)
                                        else None
                                    )
                                    if al_truthy(xaf_ir_output_has_skip_p("[SKIP] encoder: as not found\n", ""))
                                    else None
                                )
                                if al_truthy(xaf_ir_output_has_skip_p(pass_skip, ""))
                                else None
                            )
                            if (not al_truthy(xaf_ir_output_has_skip_p(pass_, "")))
                            else None
                        )
                        if (not al_truthy(xaf_ir_pass_summary_p(malformed, 0, al_len(malformed), None)))
                        else None
                    )
                    if (not al_truthy(xaf_ir_pass_summary_p(mention, 0, al_len(mention), None)))
                    else None
                )
                if (not al_truthy(xaf_ir_pass_summary_p(duplicate, 0, al_len(duplicate), None)))
                else None
            )
            if (not al_truthy(xaf_ir_pass_summary_p(mixed, 0, al_len(mixed), None)))
            else None
        )
        if al_truthy(xaf_ir_pass_summary_p(pass_, 0, al_len(pass_), None))
        else None
    )

# Run the live alien-ir-verify CFG verifier under a timeout, requiring an IR-VERIFY PASS marker and returning (values err ir-skip-count).
# local
# !caps: !exec
def xaf_verify_ir_case_ex(cfg: XafzCfg, case_id: str, lp: str) -> tuple[str | None, int]:
    if (not al_truthy(cfg.get("ir-verify"))):
        return (None, 0)
    else:
        ir_ver = cfg.get("ir-verifier")
        comp = cfg.get("compiler")
        res = sys_exec(["timeout", "-k", "5", "120", ir_ver, "--compiler", comp, "--file", lp], "")
        rc = nth(0, res)
        out = nth(1, res)
        err = nth(2, res)
        if al_num_eq(rc, 124):
            return ((case_id + " alien-ir-verify TIMEOUT (120s) out=" + xaf_trunc(out, 320) + " err=" + xaf_trunc(err, 320)), 0)
        elif ((rc < 0) or (rc >= 128)):
            return ((case_id + " alien-ir-verify SIGNAL CRASH rc=" + str(rc) + " out=" + xaf_trunc(out, 320) + " err=" + xaf_trunc(err, 320)), 0)
        elif (not al_num_eq(rc, 0)):
            return ((case_id + " alien-ir-verify FAILED rc=" + str(rc) + " out=" + xaf_trunc(out, 320) + " err=" + xaf_trunc(err, 320)), 0)
        elif (not al_truthy(xaf_ir_pass_summary_p(out, 0, al_len(out), None))):
            return ((case_id + " alien-ir-verify missing or invalid IR-VERIFY PASS summary" + " out=" + xaf_trunc(out, 320) + " err=" + xaf_trunc(err, 320)), 0)
        else:
            return (None, (1 if al_truthy(xaf_ir_output_has_skip_p(out, err)) else 0))

# Emit AIR-H via the compiler and cross-check fuzz-main execution under alien-air-eval --check-facts.
# !caps: (!fs !exec !try)
def xaf_verify_air_eval_case(cfg: XafzCfg, td: str, case_id: str, lp: str, expected: str) -> str | None:
    comp = cfg.get("compiler")
    air_bin = cfg.get("air-eval")
    air_lp = xaf_path_join(td, (case_id + ".air"))
    if (not al_truthy(xaf_executable_p(air_bin))):
        return (case_id + " alien-air-eval binary not executable: " + air_bin)
    else:
        ok_em, out_em = xaf_run_cmd([comp, "--call", "xa-emit-air-text", "--aln-file-arg", lp, "--args", "(\"all\" nil nil)", "--raw"], (case_id + " emit-air"))
        if (ok_em is None):
            return out_em
        else:
            write_file(air_lp, out_em)
            ok_ev, out_ev = xaf_run_cmd([air_bin, "--check-facts", "--file", air_lp, "--call", "fuzz-main"], (case_id + " alien-air-eval"))
            if (ok_ev is None):
                return out_ev
            elif al_equal(xaf_trim(out_ev), expected):
                return None
            else:
                return (case_id + " air-eval mismatch: O1=" + expected + " AIR=" + xaf_trim(out_ev))

# Tail-recursively build a list of k copies of "t" for exact adversarial expected-output construction.
def xaf_make_t_tokens(k: int, acc: XafzStrList) -> XafzStrList:
    if (k <= 0):
        return acc
    else:
        return xaf_make_t_tokens(al_wrap((k - 1)), cons("t", acc))

# Construct the exact expected formatted output string "(t t ... t)" for n adversarial checks.
def xaf_make_t_list_str(n: int) -> str:
    return ("(" + string_join(xaf_make_t_tokens(n, None), " ") + ")")

# Return the last element of a non-empty list tail-recursively.
def xaf_last_elem(xs: list[Any]) -> Any:
    if (tail(xs) is None):
        return head(xs)
    else:
        return xaf_last_elem(tail(xs))

# Locate the top-level (def fuzz-main ...) form inside parsed Alien source forms.
def xaf_find_fuzz_main(forms: list[Any]) -> Any:
    if (forms is None):
        return None
    elif (pairp(head(forms)) and
        al_eq(head(head(forms)), sym("def")) and
        pairp(tail(head(forms))) and
        al_eq(head(tail(head(forms))), sym("fuzz-main"))):
        return head(forms)
    else:
        return xaf_find_fuzz_main(tail(forms))

# Parse an adversarial case source to derive its exact expected "(t ... t)" output matching the fuzz-main check count.
def xaf_adv_expected_output(src: str) -> XafzOkStr:
    forms = parse_lisp(src)
    fdef = xaf_find_fuzz_main(forms)
    if ((fdef is None) or (not pairp(tail(fdef)))):
        return cons(None, "adv case missing (def fuzz-main ...)")
    else:
        body = xaf_last_elem(fdef)
        if (pairp(body) and al_eq(head(body), sym("list"))):
            n = xaf_list_len(tail(body))
            if (n > 0):
                return cons(True, xaf_make_t_list_str(n))
            else:
                return cons(None, "adv case fuzz-main check list is empty")
        else:
            return cons(None, "adv case fuzz-main body is not a (list ...) of checks")

# Compile a case at -O1 (C-O1) and -O2 (C-O2), then run -O1, -O2 and -O2 under GC64K, returning
# (values err-or-nil o1-out o2-out gc64k-out) with trimmed outputs; the first failing step's diagnostic wins.
# local
# !caps: !exec
def xaf_m_build_run3(cfg: XafzCfg, td: str, case_id: str, lp: str, c_o1: str, c_o2: str) -> tuple[str | None, str, str, str]:
    comp = cfg.get("compiler")
    bp1 = xaf_path_join(td, (case_id + "_o1"))
    bp2 = xaf_path_join(td, (case_id + "_o2"))
    ok_c1, m_c1 = xaf_run_cmd([comp, "--call", c_o1, "--aln-file-arg", lp, "--out-elf", bp1], (case_id + " compile -O1"))
    if (ok_c1 is None):
        return (m_c1, "", "", "")
    else:
        ok_c2, m_c2 = xaf_run_cmd([comp, "--call", c_o2, "--aln-file-arg", lp, "--out-elf", bp2], (case_id + " compile -O2"))
        if (ok_c2 is None):
            return (m_c2, "", "", "")
        else:
            ok1, out1 = xaf_run_cmd([bp1, "--call", "fuzz-main"], (case_id + " run -O1"))
            if (ok1 is None):
                return (out1, "", "", "")
            else:
                ok2, out2 = xaf_run_cmd([bp2, "--call", "fuzz-main"], (case_id + " run -O2"))
                if (ok2 is None):
                    return (out2, "", "", "")
                else:
                    okg, outg = xaf_run_cmd([bp2, "--gc-size", "65536", "--call", "fuzz-main"], (case_id + " run GC64K"))
                    if (okg is None):
                        return (outg, "", "", "")
                    else:
                        return (None, xaf_trim(out1), xaf_trim(out2), xaf_trim(outg))

# Cross-check a case against WANT through alien-opt + -O2 (C-O2) and then alien-eval, returning nil or the
# first diagnostic; OPT-PFX and EVAL-PFX label a mismatch (e.g. " OPT-O2 mismatch: O1=").
# local
# !caps: (!fs-ro !exec !try)
def xaf_m_opt_eval_check(cfg: XafzCfg, td: str, case_id: str, lp: str, c_o2: str, want: str, opt_pfx: str, eval_pfx: str) -> str | None:
    comp = cfg.get("compiler")
    eval_bin = cfg.get("eval")
    opt_bin = cfg.get("opt")
    lp_opt = xaf_path_join(td, (case_id + "_opt.aln"))
    bp_opt = xaf_path_join(td, (case_id + "_opt_o2"))
    e_opt = (
        (case_id + " alien-opt binary not executable: " + opt_bin)
        if (not al_truthy(xaf_executable_p(opt_bin)))
        else (
            lambda oko, mo:
                (
                    mo
                    if (oko is None)
                    else (
                        lambda okco, mco:
                            (
                                mco
                                if (okco is None)
                                else (
                                    lambda okro, outo:
                                        (outo if (okro is None) else (None if al_equal(xaf_trim(outo), want) else (case_id + opt_pfx + want + " OPT=" + xaf_trim(outo))))
                                )(*(xaf_run_cmd([bp_opt, "--call", "fuzz-main"], (case_id + " run opt-O2"))))
                            )
                    )(*(xaf_run_cmd([comp, "--call", c_o2, "--aln-file-arg", lp_opt, "--out-elf", bp_opt], (case_id + " compile opt-O2"))))
                )
        )(*(xaf_run_cmd([opt_bin, "--file", lp, "--out", lp_opt], (case_id + " alien-opt"))))
    )
    if (not (e_opt is None)):
        return e_opt
    elif (not al_truthy(xaf_executable_p(eval_bin))):
        return (case_id + " alien-eval binary not executable: " + eval_bin)
    else:
        okev, outev = xaf_run_cmd([eval_bin, "--eval-file", lp, "--call", "fuzz-main"], (case_id + " alien-eval"))
        if (okev is None):
            return outev
        elif al_equal(xaf_trim(outev), want):
            return None
        else:
            return (case_id + eval_pfx + want + " EVAL=" + xaf_trim(outev))

# Compile and execute an adversarial !try case across -O1, -O2, GC64K, alien-opt + -O2, alien-eval, and IR verify, returning (values err ir-skips).
# local
# !caps: (!fs !exec !try)
def xaf_verify_adv_case_ex(cfg: XafzCfg, td: str, case_id: str, lp: str, src: str) -> tuple[str | None, int]:
    exp_res = xaf_adv_expected_output(src)
    if (head(exp_res) is None):
        return ((case_id + " " + tail(exp_res)), 0)
    else:
        exp = tail(exp_res)
        c_o2 = "xa-compile-air-m4b-elf-o2"
        err, s1, s2, sg = xaf_m_build_run3(cfg, td, case_id, lp, "xa-compile-air-m4b-elf-packed", c_o2)
        if (not (err is None)):
            return (err, 0)
        elif (not al_equal(s1, exp)):
            return ((case_id + " adv -O1 oracle mismatch: expected=" + exp + " got=" + s1), 0)
        elif (not al_equal(s2, exp)):
            return ((case_id + " adv -O2 oracle mismatch: expected=" + exp + " got=" + s2), 0)
        elif (not al_equal(sg, exp)):
            return ((case_id + " adv GC64K oracle mismatch: expected=" + exp + " got=" + sg), 0)
        else:
            e_oe = xaf_m_opt_eval_check(cfg, td, case_id, lp, c_o2, exp, " adv OPT-O2 mismatch: expected=", " adv eval mismatch: expected=")
            if (not (e_oe is None)):
                return (e_oe, 0)
            else:
                return xaf_verify_ir_case_ex(cfg, case_id, lp)

# Run the full differential pipeline on a pure case, returning (values err-or-nil deferred-lean-out ir-skips).
# When defer-lean is set in cfg, runs alien-lean extraction now and returns s1 so live Lean 4 runs in Wave 2 against FuzzPrelude.olean.
# local
# !caps: (!fs !exec !try)
def xaf_verify_pure_case_ex(cfg: XafzCfg, td: str, case_id: str, mode: int, lp: str) -> tuple[str | None, str, int]:
    c_o1 = ("xa-compile-air-m4b-elf-contracts" if al_num_eq(mode, 5) else "xa-compile-air-m4b-elf-packed")
    c_o2 = ("xa-compile-air-m4b-elf-contracts-o2" if al_num_eq(mode, 5) else "xa-compile-air-m4b-elf-o2")
    err, s1, s2, sg = xaf_m_build_run3(cfg, td, case_id, lp, c_o1, c_o2)
    if (not (err is None)):
        return (err, "", 0)
    elif (not al_equal(s1, s2)):
        return ((case_id + " -O1 vs -O2 mismatch: O1=" + s1 + " O2=" + s2), "", 0)
    elif (not al_equal(s1, sg)):
        return ((case_id + " -O2 vs GC64K mismatch: O2=" + s2 + " GC=" + sg), "", 0)
    else:
        e_oe = xaf_m_opt_eval_check(cfg, td, case_id, lp, c_o2, s1, " OPT-O2 mismatch: O1=", " eval mismatch: O1=")
        if (not (e_oe is None)):
            return (e_oe, "", 0)
        else:
            e_air = (
                xaf_verify_air_eval_case(cfg, td, case_id, lp, s1)
                if (al_num_eq(mode, 0) or al_num_eq(mode, 1))
                else None
            )
            if (not (e_air is None)):
                return (e_air, "", 0)
            else:
                e_ir, ir_sk = xaf_verify_ir_case_ex(cfg, case_id, lp)
                if (not (e_ir is None)):
                    return (e_ir, "", ir_sk)
                elif (al_truthy(cfg.get("lean-oracle")) and (al_num_eq(mode, 0) or al_num_eq(mode, 1))):
                    if al_truthy(al_map_get_or(cfg, "defer-lean", None)):
                        e_ex = xaf_lean_extract_case(cfg.get("lean"), td, case_id, lp)
                        if (not (e_ex is None)):
                            return (e_ex, "", ir_sk)
                        else:
                            return (None, s1, ir_sk)
                    else:
                        return (xaf_verify_lean_oracle(cfg, td, case_id, lp, s1), "", ir_sk)
                else:
                    return (None, "", ir_sk)

# Run the full differential pipeline on a pure case: -O1, -O2, GC64K, alien-opt + -O2, alien-eval, AIR-eval (modes 0/1), IR verify, and Lean 4 oracle.
# !caps: (!fs !exec !try)
def xaf_verify_pure_case(cfg: XafzCfg, td: str, case_id: str, mode: int, lp: str) -> str | None:
    err, _lo, _sk = xaf_verify_pure_case_ex(cfg, td, case_id, mode, lp)
    return err

# Materialize a fuzz case source file and dispatch to adversarial or pure verification, returning (values err-or-nil deferred-lean-out ir-skips).
# local
# !caps: (!fs !exec !try)
def xaf_run_case_ex(cfg: XafzCfg, td: str, case_id: str, mode: int, src: str) -> tuple[str | None, str, int]:
    lp = xaf_path_join(td, (case_id + ".aln"))
    write_file(lp, src)
    if al_num_eq(mode, 3):
        err, ir_sk = xaf_verify_adv_case_ex(cfg, td, case_id, lp, src)
        return (err, "", ir_sk)
    else:
        return xaf_verify_pure_case_ex(cfg, td, case_id, mode, lp)

# Advance the (lean ir air) oracle tallies for one case: AIR-eval (and Lean when wanted) cover only the
# integer/ADT generator modes 0 and 1, IR verification covers every case when enabled.
# local
def xaf_m_bump_counts(want_lean, want_ir, mode: int, lean_cnt: int, ir_cnt: int, air_cnt: int) -> tuple[int, int, int]:
    heavy = (al_bool(al_num_eq(mode, 0)) or al_bool(al_num_eq(mode, 1)))
    return ((al_wrap((lean_cnt + 1)) if (al_truthy(want_lean) and al_truthy(heavy)) else lean_cnt), (al_wrap((ir_cnt + 1)) if al_truthy(want_ir) else ir_cnt), (al_wrap((air_cnt + 1)) if al_truthy(heavy) else air_cnt))

# Sequentially execute curated --self-test cases, stopping on the first mismatch while tallying Lean, IR, AIR-eval, and IR-skip counts.
# !caps: (!fs !exec !try)
def xaf_run_curated_loop(cfg: XafzCfg, td: str, cases: XafzCuratedList, lean_cnt: int, ir_cnt: int, air_cnt: int, ir_sk_cnt: int) -> tuple[str | None, int, int, int, int]:
    if (cases is None):
        return (None, lean_cnt, ir_cnt, air_cnt, ir_sk_cnt)
    else:
        c = head(cases)
        mode = al_at(c, 0)
        cname = al_at(c, 1)
        src = al_at(c, 2)
        err, _lo, ir_sk = xaf_run_case_ex(cfg, td, cname, mode, src)
        if (not (err is None)):
            return (err, lean_cnt, ir_cnt, air_cnt, al_wrap((ir_sk_cnt + ir_sk)))
        else:
            nlean, nir, nair = xaf_m_bump_counts(al_map_get_or(cfg, "lean-oracle", None), al_map_get_or(cfg, "ir-verify", None), mode, lean_cnt, ir_cnt, air_cnt)
            return xaf_run_curated_loop(cfg, td, tail(cases), nlean, nir, nair, al_wrap((ir_sk_cnt + ir_sk)))

# Dispatch a PRNG seed and generator mode (0..5 default, 6 opt-in t18a) to the corresponding fuzz program synthesizer.
def xaf_gen_by_mode(seed: int, mode: int) -> tuple[int, str]:
    __xar_case_k = mode
    if al_equal(__xar_case_k, 0):
        return xaf_gen_int_prog(seed)
    elif al_equal(__xar_case_k, 1):
        return xaf_gen_adt_prog(seed)
    elif al_equal(__xar_case_k, 2):
        return xaf_gen_o2_stress_prog(seed)
    elif al_equal(__xar_case_k, 3):
        return xaf_gen_adv_prog(seed)
    elif al_equal(__xar_case_k, 4):
        return xaf_gen_jit_stress_prog(seed)
    elif al_equal(__xar_case_k, 6):
        return xaf_gen_t18a_prog(seed)
    else:
        return xaf_gen_wave2_prog(seed)

# Sequentially synthesize and differentially verify random fuzz cases cycling across all 6 generator modes.
# !caps: (!fs !exec !try)
def xaf_run_fuzz_loop(cfg: XafzCfg, td: str, i: int, total: int, seed: int, lean_cnt: int, ir_cnt: int, air_cnt: int, ir_sk_cnt: int) -> tuple[str | None, int, int, int, int, int]:
    if (i >= total):
        return (None, lean_cnt, ir_cnt, air_cnt, seed, ir_sk_cnt)
    else:
        mode = (i % 6)
        cid = ("fuzz_" + str(i))
        s2, src = xaf_gen_by_mode(seed, mode)
        err, _lo, ir_sk = xaf_run_case_ex(cfg, td, cid, mode, src)
        if (not (err is None)):
            return (err, lean_cnt, ir_cnt, air_cnt, s2, al_wrap((ir_sk_cnt + ir_sk)))
        else:
            nlean, nir, nair = xaf_m_bump_counts(al_map_get_or(cfg, "lean-oracle", None), al_map_get_or(cfg, "ir-verify", None), mode, lean_cnt, ir_cnt, air_cnt)
            return xaf_run_fuzz_loop(cfg, td, al_wrap((i + 1)), total, s2, nlean, nir, nair, al_wrap((ir_sk_cnt + ir_sk)))

# Deterministic sampling predicate selecting 25% of JIT-batch cases evenly across all 4 generator modes for Tier-2 seccomp-bpf.
def xaf_jit_t2_sample_p(idx: int) -> bool:
    return al_bool(al_num_eq((idx % 4), ((idx >> 2) % 4)))

# Dispatch a JIT-batch generator mode (0,1,2,4) to a pure synthesizer safe for in-process JIT sandboxing.
def xaf_gen_jit_batch_by_mode(seed: int, mode: int) -> tuple[int, str]:
    __xar_case_k = mode
    if al_equal(__xar_case_k, 0):
        return xaf_gen_int_prog(seed)
    elif al_equal(__xar_case_k, 1):
        return xaf_gen_adt_prog(seed)
    elif al_equal(__xar_case_k, 2):
        return xaf_gen_o2_stress_prog_ex(seed, True)
    else:
        return xaf_gen_jit_stress_prog(seed)

# Synthesize all JIT-batch cases into one S-expression table while retaining every case for batched alien-eval and sampled cases for GC64K Tier-2 seccomp-bpf.
def xaf_gen_jit_batch_loop(i: int, n: int, seed: int, acc_lines: XafzStrList, eval_cases: XafzEvalCaseList, t2_cases: XafzEvalCaseList) -> tuple[int, str, XafzEvalCaseList, XafzEvalCaseList]:
    if (i >= n):
        return (seed, string_join(reverse(acc_lines), "\n"), reverse(eval_cases), reverse(t2_cases))
    else:
        mode = xaf_nth_list_or([0, 1, 2, 4], (i % 4), 0)
        s2, src = xaf_gen_jit_batch_by_mode(seed, mode)
        datum = ("(" + str(i) + " " + format_sexp(src) + " (" + src + "))")
        ent = cons(i, src)
        nevs = cons(ent, eval_cases)
        nt2s = (cons(ent, t2_cases) if al_truthy(xaf_jit_t2_sample_p(i)) else t2_cases)
        return xaf_gen_jit_batch_loop(al_wrap((i + 1)), n, s2, cons(datum, acc_lines), nevs, nt2s)

# Return the Alien driver source executed inside --jit-aln for Tier-1 + Tier-2 normal runs and GC64K Tier-1 runs.
def xaf_jit_batch_driver_src() -> str:
    return string_join(
        [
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

# Parse CASE, BATCH_OK, and BATCH_ERR lines from the JIT batch driver and verify exact case and Tier-2 counts.
def xaf_parse_batch_out_loop(text: str, i: int, n: int, exp_n: int, exp_t2: int, res_map: XafzStrMap, ok_p: bool, t2_cnt: int) -> tuple[bool, XafzStrMap, int, str | None]:
    if (i >= n):
        if (al_truthy(ok_p) and al_num_eq(al_len(res_map), exp_n)):
            return (True, res_map, t2_cnt, None)
        else:
            return (None, res_map, t2_cnt, ("jit-batch incomplete output: parsed=" + str(al_len(res_map)) + " expected=" + str(exp_n)))
    else:
        nl = xaf_find_nl(text, i, n)
        line = xaf_trim(al_sub(text, i, nl))
        ln = al_len(line)
        nxt = (al_wrap((nl + 1)) if (nl < n) else n)
        if ((ln >= 10) and al_equal(al_sub(line, 0, 10), "BATCH_ERR ")):
            return (None, res_map, t2_cnt, al_sub(line, 10, ln))
        elif ((ln >= 5) and al_equal(al_sub(line, 0, 5), "CASE ")):
            sp = string_find(line, " ", 5)
            if (sp <= 5):
                return (None, res_map, t2_cnt, ("malformed CASE line: " + xaf_trunc(line, 160)))
            else:
                cid_s = al_sub(line, 5, sp)
                val_s = xaf_trim(al_sub(line, al_wrap((sp + 1)), ln))
                return xaf_parse_batch_out_loop(text, nxt, n, exp_n, exp_t2, map_put(res_map, cid_s, val_s), ok_p, t2_cnt)
        elif ((ln >= 9) and al_equal(al_sub(line, 0, 9), "BATCH_OK ")):
            sp = string_find(line, " ", 9)
            if (sp <= 9):
                return (None, res_map, t2_cnt, ("malformed BATCH_OK line: " + xaf_trunc(line, 160)))
            else:
                cnt_n = xaf_parse_uint(al_sub(line, 9, sp))
                t2_n = xaf_parse_uint(xaf_trim(al_sub(line, al_wrap((sp + 1)), ln)))
                if ((cnt_n is None) or
                    (t2_n is None) or
                    (not (al_num_eq(cnt_n, exp_n) and al_num_eq(t2_n, exp_t2)))):
                    return (None, res_map, t2_cnt, ("unexpected BATCH_OK counts: " + xaf_trunc(line, 160)))
                else:
                    return xaf_parse_batch_out_loop(text, nxt, n, exp_n, exp_t2, res_map, True, t2_n)
        else:
            return xaf_parse_batch_out_loop(text, nxt, n, exp_n, exp_t2, res_map, ok_p, t2_cnt)

# Compare two JIT result maps for every case index 0..n-1, returning nil on exact parity or the first mismatch diagnostic.
def xaf_diff_res_maps(m1: XafzStrMap, m2: XafzStrMap, i: int, n: int, label: str) -> str | None:
    if (i >= n):
        return None
    else:
        k = str(i)
        v1 = al_map_get_or(m1, k, "")
        v2 = al_map_get_or(m2, k, "")
        if (not (k in m1)):
            return ("jit_batch_" + k + " missing from Run 1 map")
        elif (not (k in m2)):
            return ("jit_batch_" + k + " missing from " + label + " map")
        elif (not al_equal(v1, v2)):
            return ("jit_batch_" + k + " Run 1 vs " + label + " mismatch: NORM=" + v1 + " " + label + "=" + v2)
        else:
            return xaf_diff_res_maps(m1, m2, al_wrap((i + 1)), n, label)

# Emit bytes 0..I of N in little-endian order, consing from the most significant byte down.
# local
def xaf_m_wire_le(n: int, i: int, acc: XafzStrList) -> str:
    if (i < 0):
        return bytes_concat(acc)
    else:
        return xaf_m_wire_le(n, al_wrap((i - 1)), cons(bytes_byte(((n >> (al_wrap((i * 8)) & 63)) & 255)), acc))

# Encode a 32-bit unsigned little-endian integer into 4 wire bytes for --sandbox-worker IPC.
def xaf_wire_u32(n: int) -> str:
    return xaf_m_wire_le(n, 3, None)

# Encode a signed 64-bit little-endian fixnum value into 8 wire bytes for --sandbox-worker IPC.
def xaf_wire_i64(n: int) -> str:
    return xaf_m_wire_le(n, 7, None)

# Encode a string in rt_msg_encode wire format (tag 3 + u32 length + raw bytes).
def xaf_wire_str(s: str) -> str:
    return bytes_concat([bytes_byte(3), xaf_wire_u32(al_len(s)), s])

# Encode a fixnum in rt_msg_encode wire format (tag 1 + i64 LE).
def xaf_wire_fix(n: int) -> str:
    return bytes_concat([bytes_byte(1), xaf_wire_i64(n)])

# Decode a 32-bit unsigned little-endian integer from raw wire bytes at off.
def xaf_wire_dec_u32(s: str, off: int) -> int:
    return (al_at(s, off) | (al_wrap((al_at(s, al_wrap((off + 1))) << 8)) | (al_wrap((al_at(s, al_wrap((off + 2))) << 16)) | al_wrap((al_at(s, al_wrap((off + 3))) << 24)))))

# Build a length-prefixed --sandbox-worker request frame running (format-sexp (fuzz-main)) under seccomp-bpf.
def xaf_wire_sbw_req(src: str) -> str:
    src2 = (src + "\n(def __xaf-t2-str () (format-sexp (fuzz-main)))")
    payload = bytes_concat(
        [
            bytes_byte(6),
            xaf_wire_u32(5),
            xaf_wire_str(src2),
            xaf_wire_str("__xaf-t2-str"),
            bytes_byte(0),
            xaf_wire_fix(16777216),
            xaf_wire_fix(500000)
        ]
    )
    return bytes_concat([xaf_wire_u32(al_len(payload)), payload])

# Strictly decode a length-prefixed --sandbox-worker #(sym str) reply frame into (t . (sym-str . val-str)) or (nil . err).
def xaf_wire_dec_sbw_reply(raw: str) -> XafzOkAny:
    rlen = al_len(raw)
    if (rlen < 15):
        return cons(None, ("truncated sandbox-worker reply bytes=" + str(rlen)))
    else:
        plen = xaf_wire_dec_u32(raw, 0)
        if (not al_num_eq(rlen, al_wrap((4 + plen)))):
            return cons(
                None,
                ("sandbox-worker reply length mismatch header=" + str(plen) + " actual=" + str(al_wrap((rlen - 4))))
            )
        elif (not al_num_eq(al_at(raw, 4), 6)):
            return cons(None, ("sandbox-worker reply expected vec tag 6, got " + str(al_at(raw, 4))))
        elif (not al_num_eq(xaf_wire_dec_u32(raw, 5), 2)):
            return cons(None, ("sandbox-worker reply expected vec len 2, got " + str(xaf_wire_dec_u32(raw, 5))))
        elif (not al_num_eq(al_at(raw, 9), 4)):
            return cons(None, ("sandbox-worker reply expected sym tag 4, got " + str(al_at(raw, 9))))
        else:
            s0len = xaf_wire_dec_u32(raw, 10)
            p1 = al_wrap((14 + s0len))
            if ((s0len < 0) or (al_wrap((p1 + 5)) > rlen)):
                return cons(None, "sandbox-worker reply symbol length out of bounds")
            else:
                sym_s = al_sub(raw, 14, p1)
                if (not al_num_eq(al_at(raw, p1), 3)):
                    return cons(None, ("sandbox-worker reply expected str tag 3, got " + str(al_at(raw, p1))))
                else:
                    s1len = xaf_wire_dec_u32(raw, al_wrap((p1 + 1)))
                    p2 = al_wrap((p1 + 5))
                    if ((s1len < 0) or (not al_num_eq(al_wrap((p2 + s1len)), rlen))):
                        return cons(None, "sandbox-worker reply string length mismatch")
                    else:
                        return cons(True, cons(sym_s, al_sub(raw, p2, rlen)))

# Run every sampled Tier-2 case directly under comp --sandbox-worker --gc-size 65536 and assert exact parity with Run 1.
# !caps: !exec
def xaf_verify_jit_t2_gc64k_loop(comp: str, t2_cases: XafzEvalCaseList, res_map: XafzStrMap, checked: int) -> tuple[str | None, int]:
    if (t2_cases is None):
        return (None, checked)
    else:
        ent = head(t2_cases)
        cid_s = str(head(ent))
        src = tail(ent)
        frame = xaf_wire_sbw_req(src)
        res = sys_exec([comp, "--sandbox-worker", "--gc-size", "65536"], frame)
        rc = nth(0, res)
        out = nth(1, res)
        err = nth(2, res)
        if ((rc < 0) or (rc >= 128)):
            return (("jit_batch_" + cid_s + " Tier2 GC64K seccomp SIGNAL CRASH rc=" + str(rc) + " err=" + xaf_trunc(err, 160)), checked)
        elif (not al_num_eq(rc, 0)):
            return (("jit_batch_" + cid_s + " Tier2 GC64K seccomp failed rc=" + str(rc) + " err=" + xaf_trunc(err, 160)), checked)
        else:
            dec = xaf_wire_dec_sbw_reply(out)
            if (head(dec) is None):
                return (("jit_batch_" + cid_s + " Tier2 GC64K seccomp bad reply: " + tail(dec)), checked)
            else:
                sym_s = head(tail(dec))
                val_s = tail(tail(dec))
                exp = al_map_get_or(res_map, cid_s, "")
                if al_equal(sym_s, "err"):
                    return (("jit_batch_" + cid_s + " Tier2 GC64K seccomp error: " + val_s), checked)
                elif (not al_equal(sym_s, "ok")):
                    return (("jit_batch_" + cid_s + " Tier2 GC64K seccomp unexpected tag: " + sym_s), checked)
                elif (not al_equal(val_s, exp)):
                    return (("jit_batch_" + cid_s + " Tier1 vs Tier2 GC64K seccomp mismatch: T1=" + exp + " T2_GC64K=" + val_s), checked)
                else:
                    return xaf_verify_jit_t2_gc64k_loop(comp, tail(t2_cases), res_map, al_wrap((checked + 1)))

# Split up to k elements off the front of a JIT-batch case list for chunked alien-eval verification.
def xaf_take_chunk(xs: XafzEvalCaseList, k: int, acc: XafzEvalCaseList) -> tuple[XafzEvalCaseList, XafzEvalCaseList]:
    if ((xs is None) or (k <= 0)):
        return (reverse(acc), xs)
    else:
        return xaf_take_chunk(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))

# Build one module-isolated Alien source file evaluating a chunk of JIT-batch cases inside alien-eval without name/builtin collisions.
def xaf_build_eval_chunk_src(chunk: XafzEvalCaseList, mod_lines: XafzStrList, call_lines: XafzStrList, cnt: int) -> str:
    if (chunk is None):
        return string_join(
            [
                string_join(reverse(mod_lines), "\n"),
                "(def xaf-ev-batch-run () !io",
                "  (progn",
                string_join(reverse(call_lines), "\n"),
                ("    (print \"EVAL_OK " + str(cnt) + "\")"),
                "    0))"
            ],
            "\n"
        )
    else:
        ent = head(chunk)
        cid_s = str(head(ent))
        src = tail(ent)
        mname = ("c" + cid_s)
        mdef = ("(module " + mname + " (export fuzz-main)\n" + src + "\n)\n(import " + mname + " :as " + mname + ")")
        cline = ("    (print (cat \"CASE " + cid_s + " \" (format-sexp (" + mname + "/fuzz-main))))")
        return xaf_build_eval_chunk_src(tail(chunk), cons(mdef, mod_lines), cons(cline, call_lines), al_wrap((cnt + 1)))

# Parse batched alien-eval CASE/EVAL_OK lines, asserting every case in the chunk is unique across chunks and matches JIT Tier-1 exactly.
def xaf_parse_eval_chunk_out(text: str, i: int, n: int, exp_n: int, res_map: XafzStrMap, seen: XafzStrMap, got_n: int, ok_p: bool) -> tuple[str | None, XafzStrMap]:
    if (i >= n):
        if (al_truthy(ok_p) and al_num_eq(got_n, exp_n)):
            return (None, seen)
        else:
            return (("jit-batch alien-eval incomplete output: parsed=" + str(got_n) + " expected=" + str(exp_n)), seen)
    else:
        nl = xaf_find_nl(text, i, n)
        line = xaf_trim(al_sub(text, i, nl))
        ln = al_len(line)
        nxt = (al_wrap((nl + 1)) if (nl < n) else n)
        if ((ln >= 5) and al_equal(al_sub(line, 0, 5), "CASE ")):
            sp = string_find(line, " ", 5)
            if (sp <= 5):
                return (("jit-batch alien-eval malformed CASE line: " + xaf_trunc(line, 160)), seen)
            else:
                cid_s = al_sub(line, 5, sp)
                ev_s = xaf_trim(al_sub(line, al_wrap((sp + 1)), ln))
                if (not (cid_s in res_map)):
                    return (("jit_batch_" + cid_s + " missing JIT result for eval cross-check"), seen)
                elif (cid_s in seen):
                    return (("jit_batch_" + cid_s + " duplicate eval output"), seen)
                elif (not al_equal(ev_s, al_map_get_or(res_map, cid_s, ""))):
                    return (("jit_batch_" + cid_s + " JIT vs alien-eval mismatch: JIT=" + al_map_get_or(res_map, cid_s, "") + " EVAL=" + ev_s), seen)
                else:
                    return xaf_parse_eval_chunk_out(text, nxt, n, exp_n, res_map, map_put(seen, cid_s, "1"), al_wrap((got_n + 1)), ok_p)
        elif ((ln >= 8) and al_equal(al_sub(line, 0, 8), "EVAL_OK ")):
            cnt_n = xaf_parse_uint(xaf_trim(al_sub(line, 8, ln)))
            if ((cnt_n is None) or (not al_num_eq(cnt_n, exp_n))):
                return (("jit-batch alien-eval unexpected EVAL_OK count: " + xaf_trunc(line, 160)), seen)
            else:
                return xaf_parse_eval_chunk_out(text, nxt, n, exp_n, res_map, seen, got_n, True)
        else:
            return xaf_parse_eval_chunk_out(text, nxt, n, exp_n, res_map, seen, got_n, ok_p)

# Cross-check 100% of JIT-batch cases against standalone alien-eval in module-isolated chunks of 50 with a custom file prefix.
# local
# !caps: (!fs !exec)
def xaf_verify_jit_eval_batched_pfx(eval_bin: str, td: str, pfx: str, eval_cases: XafzEvalCaseList, res_map: XafzStrMap, seen: XafzStrMap, chunk_idx: int, checked: int) -> tuple[str | None, int]:
    if (eval_cases is None):
        return (None, checked)
    else:
        chunk, rem = xaf_take_chunk(eval_cases, 50, None)
        cn = xaf_list_len(chunk)
        lp = xaf_path_join(td, (pfx + str(chunk_idx) + ".aln"))
        csrc = xaf_build_eval_chunk_src(chunk, None, None, 0)
        write_file(lp, csrc)
        okev, outev = xaf_run_cmd([eval_bin, "--eval-file", lp, "--call", "xaf-ev-batch-run"], ("jit-batch alien-eval chunk " + str(chunk_idx)))
        if (okev is None):
            return (outev, checked)
        else:
            perr, seen2 = xaf_parse_eval_chunk_out(outev, 0, al_len(outev), cn, res_map, seen, 0, None)
            if (not (perr is None)):
                return (perr, checked)
            else:
                return xaf_verify_jit_eval_batched_pfx(eval_bin, td, pfx, rem, res_map, seen2, al_wrap((chunk_idx + 1)), al_wrap((checked + cn)))

# Execute one sharded slice [start-i .. end-i) of the JIT batch across Tier-1/Tier-2, GC64K Tier-1, GC64K Tier-2 seccomp-bpf, and alien-eval.
# local
# !caps: (!fs !exec)
def xaf_run_jit_shard(cfg: XafzCfg, td: str, drv_lp: str, shard_id: int, start_i: int, end_i: int, data_src: str, eval_cases: XafzEvalCaseList, t2_cases: XafzEvalCaseList) -> tuple[str | None, int, int]:
    comp = cfg.get("compiler")
    eval_bin = cfg.get("eval")
    shard_n = al_wrap((end_i - start_i))
    exp_t2 = xaf_list_len(t2_cases)
    data_lp = xaf_path_join(td, ("jit_batch_s" + str(shard_id) + ".aln"))
    write_file(data_lp, data_src)
    ok1, out1 = xaf_run_cmd([comp, "--jit-aln", drv_lp, "--call", "xaf-jit-batch-run", "--aln-file-arg", data_lp], "jit-batch Run 1 (Tier1 + Tier2 seccomp)")
    if (ok1 is None):
        return (out1, 0, 0)
    else:
        pok1, res_map, t2_cnt, perr1 = xaf_parse_batch_out_loop(out1, 0, al_len(out1), shard_n, exp_t2, {}, None, 0)
        if (pok1 is None):
            return (("jit-batch Run 1 failed: " + (perr1 if al_truthy(perr1) else "unknown")), 0, 0)
        else:
            ok2, out2 = xaf_run_cmd([
    comp,
    "--gc-size",
    "65536",
    "--jit-aln",
    drv_lp,
    "--call",
    "xaf-jit-batch-run-t1",
    "--aln-file-arg",
    data_lp
], "jit-batch Run 2 (GC64K Tier1)")
            if (ok2 is None):
                return (out2, 0, 0)
            else:
                pok2, res_map2, _t2_2, perr2 = xaf_parse_batch_out_loop(out2, 0, al_len(out2), shard_n, 0, {}, None, 0)
                if (pok2 is None):
                    return (("jit-batch Run 2 failed: " + (perr2 if al_truthy(perr2) else "unknown")), 0, 0)
                else:
                    derr = xaf_diff_res_maps(res_map, res_map2, start_i, end_i, "GC64K_T1")
                    if (not (derr is None)):
                        return (derr, 0, 0)
                    else:
                        et2, t2_gc_cnt = xaf_verify_jit_t2_gc64k_loop(comp, t2_cases, res_map, 0)
                        if (not (et2 is None)):
                            return (et2, 0, 0)
                        elif (not al_num_eq(t2_gc_cnt, t2_cnt)):
                            return (("jit-batch Tier2 GC64K count mismatch: expected=" + str(t2_cnt) + " got=" + str(t2_gc_cnt)), 0, 0)
                        else:
                            eev, je_cnt = xaf_verify_jit_eval_batched_pfx(eval_bin, td, ("jit_ev_s" + str(shard_id) + "_chunk_"), eval_cases, res_map, {}, 0, 0)
                            if (not (eev is None)):
                                return (eev, 0, 0)
                            else:
                                return (None, t2_cnt, je_cnt)

# Execute the fast JIT batch harness across normal Tier-1/Tier-2, GC64K Tier-1, real GC64K Tier-2 seccomp-bpf, and 100% batched alien-eval oracle.
# !caps: (!fs !exec)
def xaf_run_jit_batch(cfg: XafzCfg, td: str, jit_n: int, seed: int) -> tuple[str | None, int, int]:
    if (jit_n <= 0):
        return (None, 0, 0)
    else:
        drv_lp = xaf_path_join(td, "jit_batch_drv.aln")
        _s2, data_src, eval_cases, t2_cases = xaf_gen_jit_batch_loop(0, jit_n, (seed ^ 1659781337), None, None, None)
        write_file(drv_lp, xaf_jit_batch_driver_src())
        return xaf_run_jit_shard(cfg, td, drv_lp, 0, 0, jit_n, data_src, eval_cases, t2_cases)

# Return the smaller of two fixnum integers.
def xaf_min2(a: int, b: int) -> int:
    if (a < b):
        return a
    else:
        return b

# Pack the read-only worker tool paths, flags, and prelude/driver settings into a map for actor pool workers.
def xaf_worker_cfg(comp: str, opt_bin: str, eval_bin: str, air_eval_bin: str, ir_ver: str, ir_verify: bool, lean_tool: str, lean_bin: Any, lean_oracle: bool, defer_lean: bool, prelude_prefix: Any, prelude_ok: bool, lean_path_env: str, jit_drv: str) -> XafzCfg:
    m = {}
    m_2 = map_put(m, "compiler", comp)
    m_3 = map_put(m_2, "opt", opt_bin)
    m_4 = map_put(m_3, "eval", eval_bin)
    m_5 = map_put(m_4, "air-eval", air_eval_bin)
    m_6 = map_put(m_5, "ir-verifier", ir_ver)
    m_7 = map_put(m_6, "ir-verify", ir_verify)
    m_8 = map_put(m_7, "lean", lean_tool)
    m_9 = map_put(m_8, "lean-bin", lean_bin)
    m_10 = map_put(m_9, "lean-oracle", lean_oracle)
    m_11 = map_put(m_10, "defer-lean", defer_lean)
    m_12 = map_put(m_11, "prelude-prefix", prelude_prefix)
    m_13 = map_put(m_12, "prelude-ok", prelude_ok)
    m_14 = map_put(m_13, "lean-path-env", lean_path_env)
    m_15 = map_put(m_14, "jit-drv", jit_drv)
    return m_15

# Execute one queued pool job (case, JIT shard, Lean prelude compile, or deferred Lean oracle check) inside a worker actor.
# !caps: (!fs !exec !try)
def xaf_exec_pool_job(cfg: XafzCfg, td: str, job: list[Any]) -> XafzWorkerRes:
    kind = nth(0, job)
    idx = nth(1, job)
    if al_eq(kind, sym("case")):
        cid = nth(2, job)
        mode = nth(3, job)
        src = nth(4, job)
        err, lean_out, ir_sk = xaf_run_case_ex(cfg, td, cid, mode, src)
        return [idx, cid, err, ir_sk, 0, lean_out]
    elif al_eq(kind, sym("jit-shard")):
        sid = nth(2, job)
        s_start = nth(3, job)
        s_end = nth(4, job)
        dsrc = nth(5, job)
        evs = nth(6, job)
        t2s = nth(7, job)
        err, t2_n, je_n = xaf_run_jit_shard(cfg, td, cfg.get("jit-drv"), sid, s_start, s_end, dsrc, evs, t2s)
        return [idx, ("jit-shard-" + str(sid)), err, t2_n, je_n, ""]
    elif al_eq(kind, sym("lean-prelude")):
        ok = xaf_compile_lean_prelude(cfg.get("lean-bin"), td)
        return [idx, "lean-prelude", (None if al_truthy(ok) else "prelude-fallback"), 0, 0, ""]
    elif al_eq(kind, sym("lean-check")):
        cid = nth(2, job)
        native_out = nth(3, job)
        err = xaf_lean_check_extracted(cfg.get("lean-bin"), td, cid, native_out, al_map_get_or(cfg, "prelude-prefix", None), al_map_get_or(cfg, "prelude-ok", None), al_map_get_or(cfg, "lean-path-env", ""))
        return [idx, cid, err, 0, 0, ""]
    else:
        jit_n = nth(2, job)
        seed_after = nth(3, job)
        err, t2_n, je_n = xaf_run_jit_batch(cfg, td, jit_n, seed_after)
        return [idx, "jit-batch", err, t2_n, je_n, ""]

# Extract the job index and human-readable case id for active-worker tracking and crash attribution.
def xaf_job_meta(job: list[Any]) -> XafzJobMetaT:
    kind = nth(0, job)
    idx = nth(1, job)
    if (al_eq(kind, sym("case")) or al_eq(kind, sym("lean-check"))):
        return [idx, nth(2, job)]
    elif al_eq(kind, sym("lean-prelude")):
        return [idx, "lean-prelude"]
    elif al_eq(kind, sym("jit-shard")):
        return [idx, ("jit-shard-" + str(nth(2, job)))]
    else:
        return [idx, "jit-batch"]

# Receive fuzz jobs from the coordinator, run each under xa-try, and send tagged results back until nil shutdown.
# !caps: (!actors !fs !exec !try)
def xaf_pool_worker_loop(parent: Pid, cfg: XafzCfg, td: str) -> Any:
    cont = (
        lambda __xar_m:
            (
                None
                if (__xar_m is None)
                else (lambda job: (
                    lambda tr:
                        (
                            lambda res:
                                (send(parent, cons(self(), res)), True)[-1]
                        )((
                                al_vec_get_or(tr, 1, None)
                                if (vecp(tr) and al_eq(al_vec_get_or(tr, 0, None), sym("ok")))
                                else (
                                    lambda meta:
                                        (
                                            lambda idx:
                                                (
                                                    lambda cid:
                                                        [idx, cid, ("fuzz worker exception: " + str(al_vec_get_or(tr, 1, None))), 0, 0, ""]
                                                )(al_at(meta, 1))
                                        )(al_at(meta, 0))
                                )(xaf_job_meta(job))
                            ))
                )(xa_try((lambda : xaf_exec_pool_job(cfg, td, job)))))(__xar_m)
            )
    )(recv())
    if al_truthy(cont):
        return xaf_pool_worker_loop(parent, cfg, td)
    else:
        return None

# Actor entrypoint that reconstructs worker config from spawn arguments and enters the job loop.
# !caps: (!actors !fs !exec !try)
def xaf_pool_worker(parent: Pid, td: str, comp: str, opt_bin: str, eval_bin: str, air_eval_bin: str, ir_ver: str, ir_verify: bool, lean_tool: str, lean_bin: Any, lean_oracle: bool, defer_lean: bool, prelude_prefix: Any, prelude_ok: bool, lean_path_env: str, jit_drv: str) -> Any:
    cfg = xaf_worker_cfg(comp, opt_bin, eval_bin, air_eval_bin, ir_ver, ir_verify, lean_tool, lean_bin, lean_oracle, defer_lean, prelude_prefix, prelude_ok, lean_path_env, jit_drv)
    return xaf_pool_worker_loop(parent, cfg, td)

# Spawn and monitor n worker actors for bounded parallel fuzz execution.
# !caps: (!actors !fs !exec !try)
def xaf_spawn_pool_workers(parent: Pid, n: int, td: str, cfg: XafzCfg, acc: XafzPidList) -> XafzPidList:
    if (n <= 0):
        return acc
    else:
        pid = spawn(
            xaf_pool_worker,
            [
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
        )
        monitor(pid)
        return xaf_spawn_pool_workers(parent, al_wrap((n - 1)), td, cfg, cons(pid, acc))

# Build a PID-to-bool membership map tracking monitored pool workers for clean DOWN draining between waves.
# local
def xaf_init_live_pids(pids: XafzPidList, acc: dict[Pid, bool]) -> dict[Pid, bool]:
    if (pids is None):
        return acc
    else:
        return xaf_init_live_pids(tail(pids), map_put(acc, head(pids), True))

# Drain remaining worker monitor DOWN notices so none leak across Wave 1 and Wave 2.
# local
# !caps: !actors
def xaf_drain_worker_downs(live: dict[Pid, bool]) -> Any:
    if (al_len(live) <= 0):
        return None
    else:
        wpid = (
            lambda __xar_m:
                (
                    (lambda p: p)(head(tail(__xar_m)))
                    if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: (p in live))(head(tail(__xar_m))))
                    else None
                )
        )(recv())
        return xaf_drain_worker_downs(map_del(live, wpid))

# Prime each spawned worker actor with its first queued job (or nil if fewer jobs than workers).
# !caps: !actors
def xaf_dispatch_init(pids: XafzPidList, jobs: XafzJobList, pending: int, active: XafzActiveMap) -> tuple[XafzJobList, int, XafzActiveMap]:
    if (pids is None):
        return (jobs, pending, active)
    elif (jobs is None):
        send(head(pids), None)
        return xaf_dispatch_init(tail(pids), None, pending, active)
    else:
        wpid = head(pids)
        job = head(jobs)
        send(wpid, job)
        return xaf_dispatch_init(tail(pids), tail(jobs), al_wrap((pending + 1)), map_put(active, wpid, xaf_job_meta(job)))

# Mark all remaining undispatched jobs as failed when no live workers remain after worker crashes.
def xaf_fail_queued(rem_jobs: XafzJobList, reason: Any, res_map: XafzPoolResMap) -> XafzPoolResMap:
    if (rem_jobs is None):
        return res_map
    else:
        meta = xaf_job_meta(head(rem_jobs))
        idx = al_at(meta, 0)
        cid = al_at(meta, 1)
        msg = ("fuzz worker crashed on " + cid + ": " + str(reason))
        return xaf_fail_queued(tail(rem_jobs), reason, map_put(res_map, idx, [cid, msg, 0, 0, ""]))

# Coordinate worker completions, monitor 'down crash notices, and feed queued jobs until all results settle.
# !caps: !actors
def xaf_pool_loop(rem_jobs: XafzJobList, pending: int, res_map: XafzPoolResMap, active: XafzActiveMap, live: dict[Pid, bool]) -> tuple[XafzPoolResMap, dict[Pid, bool]]:
    if (pending <= 0):
        return (res_map, live)
    else:
        wrap = recv()
        if (pairp(wrap) and al_eq(head(wrap), sym("down"))):
            wpid = nth(1, wrap)
            reason = nth(2, wrap)
            live1 = (map_del(live, wpid) if (wpid in live) else live)
            if (not (wpid in active)):
                return xaf_pool_loop(rem_jobs, pending, res_map, active, live1)
            else:
                meta = active.get(wpid)
                idx = al_at(meta, 0)
                cid = al_at(meta, 1)
                msg = ("fuzz worker crashed on " + cid + ": " + str(reason))
                nactive = map_del(active, wpid)
                nrm = map_put(res_map, idx, [cid, msg, 0, 0, ""])
                npend = al_wrap((pending - 1))
                if ((npend <= 0) and pairp(rem_jobs)):
                    return (xaf_fail_queued(rem_jobs, reason, nrm), live1)
                else:
                    return xaf_pool_loop(rem_jobs, npend, nrm, nactive, live1)
        else:
            wpid = head(wrap)
            res = tail(wrap)
            idx = al_at(res, 0)
            nactive = (map_del(active, wpid) if (wpid in active) else active)
            nrm = map_put(res_map, idx, [al_at(res, 1), al_at(res, 2), al_at(res, 3), al_at(res, 4), al_at(res, 5)])
            if (rem_jobs is None):
                send(wpid, None)
                return xaf_pool_loop(None, al_wrap((pending - 1)), nrm, nactive, live)
            else:
                njob = head(rem_jobs)
                send(wpid, njob)
                return xaf_pool_loop(tail(rem_jobs), pending, nrm, map_put(nactive, wpid, xaf_job_meta(njob)), live)

# Run one wave of pool jobs across up to max-workers actors and drain worker DOWN notices before returning results.
# local
# !caps: (!actors !fs !exec !try)
def xaf_run_pool_wave(cfg: XafzCfg, td: str, jobs_list: XafzJobList, max_workers: int) -> XafzPoolResMap:
    tot = xaf_list_len(jobs_list)
    if (tot <= 0):
        return {}
    else:
        nw = xaf_min2(max_workers, tot)
        pids = xaf_spawn_pool_workers(self(), nw, td, cfg, None)
        live0 = xaf_init_live_pids(pids, {})
        rem, pend, active = xaf_dispatch_init(pids, jobs_list, 0, {})
        res_map, live_rem = xaf_pool_loop(rem, pend, {}, active, live0)
        xaf_drain_worker_downs(live_rem)
        return res_map

# Wrap curated --self-test cases into indexed actor pool jobs and pre-count expected Lean, IR, and AIR-eval checks.
def xaf_build_curated_jobs(cases: XafzCuratedList, idx: int, want_lean: bool, want_ir: bool, lean_cnt: int, ir_cnt: int, air_cnt: int, acc: XafzJobList) -> tuple[XafzJobList, int, int, int, int]:
    if (cases is None):
        return (reverse(acc), idx, lean_cnt, ir_cnt, air_cnt)
    else:
        c = head(cases)
        mode = al_at(c, 0)
        cname = al_at(c, 1)
        src = al_at(c, 2)
        job = [sym("case"), idx, cname, mode, src]
        nlean, nir, nair = xaf_m_bump_counts(want_lean, want_ir, mode, lean_cnt, ir_cnt, air_cnt)
        return xaf_build_curated_jobs(tail(cases), al_wrap((idx + 1)), want_lean, want_ir, nlean, nir, nair, cons(job, acc))

# Pre-generate deterministic random fuzz programs (6 modes) into indexed actor pool jobs so parallelism preserves seed order.
def xaf_build_fuzz_jobs(i: int, total: int, idx: int, seed: int, want_lean: bool, want_ir: bool, lean_cnt: int, ir_cnt: int, air_cnt: int, acc: XafzJobList) -> tuple[XafzJobList, int, int, int, int, int]:
    if (i >= total):
        return (reverse(acc), idx, seed, lean_cnt, ir_cnt, air_cnt)
    else:
        mode = (i % 6)
        cid = ("fuzz_" + str(i))
        s2, src = xaf_gen_by_mode(seed, mode)
        nlean, nir, nair = xaf_m_bump_counts(want_lean, want_ir, mode, lean_cnt, ir_cnt, air_cnt)
        return xaf_build_fuzz_jobs(al_wrap((i + 1)), total, al_wrap((idx + 1)), s2, want_lean, want_ir, nlean, nir, nair, cons([sym("case"), idx, cid, mode, src], acc))

# Partition jit-n deterministic JIT-batch cases into balanced shard jobs while preserving global case IDs and PRNG sequence.
# local
def xaf_build_jit_shard_jobs(i: int, jit_n: int, shard_sz: int, shard_id: int, job_idx: int, seed: int, acc: XafzJobList) -> tuple[XafzJobList, int]:
    if (i >= jit_n):
        return (reverse(acc), job_idx)
    else:
        end_i = xaf_min2(al_wrap((i + shard_sz)), jit_n)
        s2, data_src, eval_cases, t2_cases = xaf_gen_jit_batch_loop(i, end_i, seed, None, None, None)
        job = [sym("jit-shard"), job_idx, shard_id, i, end_i, data_src, eval_cases, t2_cases]
        return xaf_build_jit_shard_jobs(end_i, jit_n, shard_sz, al_wrap((shard_id + 1)), al_wrap((job_idx + 1)), s2, cons(job, acc))

# Scan settled pool results in deterministic index order [i .. total-1] and return the first missing or failing case error.
def xaf_check_pool_cases(res_map: XafzPoolResMap, i: int, total: int) -> str | None:
    if (i >= total):
        return None
    elif (not (i in res_map)):
        return ("missing pool result for case idx=" + str(i))
    else:
        ent = res_map.get(i)
        err = al_at(ent, 1)
        if (not (err is None)):
            return err
        else:
            return xaf_check_pool_cases(res_map, al_wrap((i + 1)), total)

# Verify all JIT-shard results [i .. end-idx-1] in deterministic order and sum Tier-2 and eval counts.
# local
def xaf_check_jit_shards(res_map: XafzPoolResMap, i: int, end_idx: int, t2_acc: int, je_acc: int) -> tuple[str | None, int, int]:
    if (i >= end_idx):
        return (None, t2_acc, je_acc)
    elif (not (i in res_map)):
        return (("missing pool result for jit-shard idx=" + str(i)), 0, 0)
    else:
        ent = res_map.get(i)
        err = al_at(ent, 1)
        if (not (err is None)):
            return (err, 0, 0)
        else:
            return xaf_check_jit_shards(res_map, al_wrap((i + 1)), end_idx, al_wrap((t2_acc + al_at(ent, 2))), al_wrap((je_acc + al_at(ent, 3))))

# Collect deferred Lean oracle check jobs from Wave 1 results in deterministic case index order [i .. idx2-1].
# local
def xaf_collect_deferred_lean_jobs(res_map: XafzPoolResMap, i: int, idx2: int, lidx: int, acc: XafzJobList) -> tuple[XafzJobList, int]:
    if (i >= idx2):
        return (reverse(acc), lidx)
    else:
        ent = res_map.get(i)
        cid = al_at(ent, 0)
        lout = al_at(ent, 4)
        if (al_len(lout) > 0):
            return xaf_collect_deferred_lean_jobs(res_map, al_wrap((i + 1)), idx2, al_wrap((lidx + 1)), cons([sym("lean-check"), lidx, cid, lout], acc))
        else:
            return xaf_collect_deferred_lean_jobs(res_map, al_wrap((i + 1)), idx2, lidx, acc)

# Sum IR-verifier skip counts recorded in slot 2 across settled pool case results [i .. total-1].
# local
def xaf_sum_pool_ir_skips(res_map: XafzPoolResMap, i: int, total: int, acc: int) -> int:
    if (i >= total):
        return acc
    else:
        sk = (al_at(res_map.get(i), 2) if (i in res_map) else 0)
        return xaf_sum_pool_ir_skips(res_map, al_wrap((i + 1)), total, al_wrap((acc + sk)))

# Run curated, random, and JIT-batch fuzz suites sequentially (--jobs 1), sharing a fresh per-run FuzzPrelude.olean when >= 2 Lean cases run.
# !caps: (!fs !exec !try)
def xaf_run_serial(cfg: XafzCfg, td: str, self_test: bool, count: int, jit_n: int) -> tuple[str | None, int, int, int, int, int, int]:
    want_lean = al_map_get_or(cfg, "lean-oracle", None)
    est_lean = (
        al_wrap(((2 if al_truthy(self_test) else 0) + al_wrap((al_div(count, 3) + (1 if ((count % 6) > 0) else 0)))))
        if al_truthy(want_lean)
        else 0
    )
    cfg_use = (
        (
            lambda ppfx:
                (
                    cfg
                    if (ppfx is None)
                    else (
                        lambda pok:
                            map_put(map_put(map_put(cfg, "prelude-prefix", ppfx), "prelude-ok", pok), "lean-path-env", xaf_lean_path_env(td))
                    )(xaf_compile_lean_prelude(cfg.get("lean-bin"), td))
                )
        )(xaf_prepare_lean_prelude(cfg.get("lean"), td))
        if (al_truthy(want_lean) and (est_lean >= 2))
        else cfg
    )
    e_cur, lean_c0, ir_c0, air_c0, ir_sk0 = (
    xaf_run_curated_loop(cfg_use, td, xaf_curated_cases(), 0, 0, 0, 0)
    if al_truthy(self_test)
    else (None, 0, 0, 0, 0)
)
    if (not (e_cur is None)):
        return (e_cur, lean_c0, ir_c0, air_c0, 0, 0, ir_sk0)
    else:
        e_rnd, lean_c1, ir_c1, air_c1, seed_after, ir_sk1 = xaf_run_fuzz_loop(cfg_use, td, 0, count, al_map_get_or(cfg_use, "seed", 1337), lean_c0, ir_c0, air_c0, ir_sk0)
        if (not (e_rnd is None)):
            return (e_rnd, lean_c1, ir_c1, air_c1, 0, 0, ir_sk1)
        else:
            e_jb, t2_n, je_n = xaf_run_jit_batch(cfg_use, td, jit_n, seed_after)
            if (not (e_jb is None)):
                return (e_jb, lean_c1, ir_c1, air_c1, 0, 0, ir_sk1)
            else:
                return (None, lean_c1, ir_c1, air_c1, t2_n, je_n, ir_sk1)

# Dispatch cases that also run AIR evaluation (and possibly Lean) ahead of cheaper cases.
# Case indices stay in seed order for result accounting; each group keeps its original order.
# local
def xaf_prioritize_cases(jobs: XafzJobList, heavy: XafzJobList, light: XafzJobList) -> XafzJobList:
    if (jobs is None):
        return append(reverse(heavy), reverse(light))
    else:
        job = head(jobs)
        mode = nth(3, job)
        if (al_num_eq(mode, 0) or al_num_eq(mode, 1)):
            return xaf_prioritize_cases(tail(jobs), cons(job, heavy), light)
        else:
            return xaf_prioritize_cases(tail(jobs), heavy, cons(job, light))

# Return the smallest index in [i .. total-1] with a missing result or non-nil error, or total if all succeeded.
# local
def xaf_first_pool_err_idx(res_map: XafzPoolResMap, i: int, total: int) -> int:
    if (i >= total):
        return total
    elif (not (i in res_map)):
        return i
    elif (not (al_at(res_map.get(i), 1) is None)):
        return i
    else:
        return xaf_first_pool_err_idx(res_map, al_wrap((i + 1)), total)

# Run curated, random, and sharded JIT-batch fuzz suites across a bounded !actors pool with overlapped fresh FuzzPrelude.olean compilation.
# Preserves exact deterministic first-failure ordering: deferred Lean checks for cases < err-idx run BEFORE reporting err-idx or JIT-batch errors.
# !caps: (!actors !fs !exec !try)
def xaf_run_parallel(cfg: XafzCfg, td: str, self_test: bool, count: int, jit_n: int, jobs: int) -> tuple[str | None, int, int, int, int, int, int]:
    want_lean = al_map_get_or(cfg, "lean-oracle", None)
    want_ir = al_map_get_or(cfg, "ir-verify", None)
    seed0 = al_map_get_or(cfg, "seed", 1337)
    cur_jobs, idx1, lean_c0, ir_c0, air_c0 = (
    xaf_build_curated_jobs(xaf_curated_cases(), 0, want_lean, want_ir, 0, 0, 0, None)
    if al_truthy(self_test)
    else (None, 0, 0, 0, 0)
)
    rnd_jobs, idx2, seed_after, lean_c1, ir_c1, air_c1 = xaf_build_fuzz_jobs(0, count, idx1, seed0, want_lean, want_ir, lean_c0, ir_c0, air_c0, None)
    drv_lp = (xaf_path_join(td, "jit_batch_drv.aln") if (jit_n > 0) else "")
    _wdrv = (write_file(drv_lp, xaf_jit_batch_driver_src()) if (jit_n > 0) else None)
    raw_ssz = (al_div(al_wrap((jit_n + al_wrap((jobs - 1)))), jobs) if (jit_n > 0) else 0)
    shard_sz = (2 if (raw_ssz < 2) else raw_ssz)
    jit_jobs, idx3 = (
    xaf_build_jit_shard_jobs(0, jit_n, shard_sz, 0, idx2, (seed_after ^ 1659781337), None)
    if (jit_n > 0)
    else (None, idx2)
)
    prelude_prefix = (
        xaf_prepare_lean_prelude(cfg.get("lean"), td)
        if (al_truthy(want_lean) and (lean_c1 >= 2))
        else None
    )
    use_defer = al_bool((not (prelude_prefix is None)))
    case_jobs = xaf_prioritize_cases(append(cur_jobs, rnd_jobs), None, None)
    work_jobs = append(jit_jobs, case_jobs)
    all_jobs = (cons([sym("lean-prelude"), idx3], work_jobs) if al_truthy(use_defer) else work_jobs)
    cfg_w1 = map_put(map_put(cfg, "defer-lean", use_defer), "jit-drv", drv_lp)
    if (all_jobs is None):
        return (None, lean_c1, ir_c1, air_c1, 0, 0, 0)
    else:
        res_map = xaf_run_pool_wave(cfg_w1, td, all_jobs, jobs)
        err_idx = xaf_first_pool_err_idx(res_map, 0, idx2)
        ir_sk = xaf_sum_pool_ir_skips(res_map, 0, idx2, 0)
        lean_err = (
            None
            if (not al_truthy(use_defer))
            else (
                lambda lean_jobs, ln:
                    (("deferred Lean oracle count mismatch: expected=" + str(lean_c1) + " got=" + str(ln)) if (al_num_eq(err_idx, idx2) and (not al_num_eq(ln, lean_c1))) else (None if (ln <= 0) else (
                        lambda prelude_ok:
                            (
                                lambda cfg_w2:
                                    (lambda lmap: xaf_check_pool_cases(lmap, 0, ln))(xaf_run_pool_wave(cfg_w2, td, lean_jobs, jobs))
                            )(map_put(map_put(map_put(cfg, "prelude-prefix", prelude_prefix), "prelude-ok", prelude_ok), "lean-path-env", xaf_lean_path_env(td)))
                    )((al_bool((idx3 in res_map)) and al_bool((al_at(res_map.get(idx3), 1) is None))))))
            )(*(xaf_collect_deferred_lean_jobs(res_map, 0, err_idx, 0, None)))
        )
        if (not (lean_err is None)):
            return (lean_err, lean_c1, ir_c1, air_c1, 0, 0, ir_sk)
        elif (err_idx < idx2):
            return (xaf_check_pool_cases(res_map, err_idx, idx2), lean_c1, ir_c1, air_c1, 0, 0, ir_sk)
        else:
            jit_err, t2_n, je_n = xaf_check_jit_shards(res_map, idx2, idx3, 0, 0)
            if (not (jit_err is None)):
                return (jit_err, lean_c1, ir_c1, air_c1, 0, 0, ir_sk)
            elif ((jit_n > 0) and (not al_num_eq(je_n, jit_n))):
                return (("jit-batch eval count mismatch: expected=" + str(jit_n) + " got=" + str(je_n)), lean_c1, ir_c1, air_c1, 0, 0, ir_sk)
            else:
                return (None, lean_c1, ir_c1, air_c1, t2_n, je_n, ir_sk)

# Print CLI usage, flags, and default sibling-binary paths for alien-fuzz.
# !caps: !io
def xaf_print_help() -> int:
    print("Alien Pure Differential Fuzzer + IR Verifier + AIR-Eval + Batch JIT + Lean 4 Oracle")
    print("")
    print("Usage: alien-fuzz [options]")
    print("  --seed <N>            PRNG seed (default: 1337)")
    print("  --family <name>       Opt-in generator family (t18a or t21c; t18a supports --parse-only)")
    print("  --count <K>           Full ELF/opt/eval/AIR/IR fuzz count (default: 15 self-test, 25 default)")
    print("  --jit-batch <N>       Fast batch JIT/GC64K/seccomp count (default: 40 self-test, 60 default; 0 disables)")
    print("  --jobs <N>            Parallel worker actors 1..16 (default: 6)")
    print("  --compiler <path>     Compiler binary (default: next to this executable: alien-compiler)")
    print("  --eval <path>         Evaluator binary (default: next to this executable: alien-eval)")
    print("  --air-eval <path>     AIR evaluator binary (default: next to this executable: alien-air-eval)")
    print("  --opt <path>          Optimizer binary (default: next to this executable: alien-opt)")
    print("  --ir-verifier <path>  Live IR CFG verifier binary (default: next to this executable: alien-ir-verify)")
    print("  --ir-verify           Require live IR CFG verification on every full fuzz case")
    print("  --no-ir-verify        Disable live IR CFG verification")
    print("  --lean <path>         Lean extractor binary (default: next to this executable: alien-lean)")
    print("  --lean-bin <path>     Lean 4 binary (fails closed if non-executable; auto-detects when omitted)")
    print("  --lean-oracle         Require Lean 4 differential oracle (fails closed if lean/alien-lean unavailable)")
    print("  --keep-workspace      Preserve temporary workspace directory on failure (also ALIEN_FUZZ_KEEP_WORK=1)")
    print("  --self-test           Run deterministic curated + random + batch JIT fuzz suite")
    print("  --help, -h            Show this help message")
    return 0

# Default helper binaries are siblings of this executable (kernel view via /proc, symlinks
# resolved), never CWD-relative: running a tool inside an untrusted checkout must not
# execute that checkout's build/ binaries.  Explicit --flag <path> overrides still win.
# Scan backward to find the last '/' separator in an absolute executable path.
def xaf_last_slash(s: str, i: int) -> int:
    if (i < 0):
        return -1
    elif al_num_eq(al_at(s, i), 47):
        return i
    else:
        return xaf_last_slash(s, al_wrap((i - 1)))

# Resolve the directory containing the running alien-fuzz binary via /proc/self/exe without forking (falling back to readlink).
# !caps: (!fs-ro !exec)
def xaf_self_dir() -> str | None:
    direct = sys_readlink("/proc/self/exe")
    if ((not (direct is None)) and (al_len(direct) > 1) and al_num_eq(al_at(direct, 0), 47)):
        i = xaf_last_slash(direct, al_wrap((al_len(direct) - 1)))
        if (i > 0):
            return al_sub(direct, 0, i)
        else:
            return "/"
    else:
        ex = sys_exec(["/bin/sh", "-c", "/bin/readlink -f \"/proc/$PPID/exe\" 2>/dev/null"], "")
        raw = nth(1, ex)
        n0 = al_len(raw)
        out = (
            al_sub(raw, 0, al_wrap((n0 - 1)))
            if ((n0 > 0) and al_num_eq(al_at(raw, al_wrap((n0 - 1))), 10))
            else raw
        )
        n = al_len(out)
        if (al_num_eq(nth(0, ex), 0) and (n > 1) and al_num_eq(al_at(out, 0), 47)):
            i = xaf_last_slash(out, al_wrap((n - 1)))
            if (i > 0):
                return al_sub(out, 0, i)
            else:
                return "/"
        else:
            return None

# Construct a sibling binary path under the resolved executable directory.
def xaf_default_path(dir: str | None, name: str) -> str:
    if (dir is None):
        return ""
    elif al_equal(dir, "/"):
        return ("/" + name)
    else:
        return (dir + "/" + name)

# Populate an unset tool-path config key with its default sibling executable path.
def xaf_fill_default(cfg: XafzCfg, key: str, name: str, dir: str | None) -> XafzCfg:
    if (al_map_get_or(cfg, key, None) is None):
        return map_put(cfg, key, xaf_default_path(dir, name))
    else:
        return cfg

# Resolve sibling default paths for compiler, eval, air-eval, opt, ir-verifier, and lean helper binaries.
# !caps: (!fs-ro !exec)
def xaf_fill_defaults(cfg: XafzCfg) -> XafzCfg:
    dir = xaf_self_dir()
    c1 = xaf_fill_default(cfg, "compiler", "alien-compiler", dir)
    c2 = xaf_fill_default(c1, "eval", "alien-eval", dir)
    c3 = xaf_fill_default(c2, "air-eval", "alien-air-eval", dir)
    c4 = xaf_fill_default(c3, "opt", "alien-opt", dir)
    c5 = xaf_fill_default(c4, "ir-verifier", "alien-ir-verify", dir)
    return xaf_fill_default(c5, "lean", "alien-lean", dir)

# Build the initial configuration map with default seed, concurrency, and unset tool overrides.
def xaf_default_cfg() -> XafzCfg:
    m = {}
    m_2 = map_put(m, "seed", 1337)
    m_3 = map_put(m_2, "count", None)
    m_4 = map_put(m_3, "jit-batch", None)
    m_5 = map_put(m_4, "jobs", 6)
    m_6 = map_put(m_5, "compiler", None)
    m_7 = map_put(m_6, "eval", None)
    m_8 = map_put(m_7, "air-eval", None)
    m_9 = map_put(m_8, "opt", None)
    m_10 = map_put(m_9, "ir-verifier", None)
    m_11 = map_put(m_10, "ir-verify-mode", sym("auto"))
    m_12 = map_put(m_11, "ir-verify", None)
    m_13 = map_put(m_12, "lean", None)
    m_14 = map_put(m_13, "lean-bin", None)
    m_15 = map_put(m_14, "lean-oracle", None)
    m_16 = map_put(m_15, "keep-workspace", None)
    m_17 = map_put(m_16, "self-test", None)
    m_18 = map_put(m_17, "help", None)
    return m_18

# Map a numeric flag to its (max-value . error-prefix) validation spec, or nil for any other argument;
# --jobs alone also rejects 0.
# local
def xaf_m_uint_flag_spec(a: str) -> Any:
    if al_equal(a, "--seed"):
        return cons(4294967295, "invalid integer for --seed (expected 0..4294967295): ")
    elif al_equal(a, "--count"):
        return cons(1000000, "invalid integer for --count (expected 0..1000000): ")
    elif al_equal(a, "--jit-batch"):
        return cons(1000000, "invalid integer for --jit-batch (expected 0..1000000): ")
    elif al_equal(a, "--jobs"):
        return cons(16, "invalid value for --jobs (expected 1..16): ")
    else:
        return None

# True for the flags that take one tool-path value stored under the flag name without its `--`.
# local
def xaf_m_path_flag_p(a: str) -> bool:
    return al_bool((not (member(a, ["--compiler", "--eval", "--air-eval", "--opt", "--ir-verifier", "--lean", "--lean-bin"]) is None)))

# Consume the value of a validated numeric flag described by SPEC and continue parsing.
# local
def xaf_m_take_uint(a: str, rem: XafzStrList, cfg: XafzCfg, spec: Any) -> XafzOkAny:
    if (rem is None):
        return cons(None, ("missing value for " + a))
    else:
        v = xaf_parse_uint(head(rem))
        if ((v is None) or (al_equal(a, "--jobs") and (v < 1)) or (v > head(spec))):
            return cons(None, (tail(spec) + head(rem)))
        else:
            return xaf_parse_args_loop(tail(rem), map_put(cfg, al_sub(a, 2, al_len(a)), v))

# Parse and validate alien-fuzz CLI flags into the configuration map.
def xaf_parse_args_loop(args: XafzStrList, cfg: XafzCfg) -> XafzOkAny:
    if (args is None):
        return cons(True, cfg)
    else:
        a = head(args)
        rem = tail(args)
        uspec = xaf_m_uint_flag_spec(a)
        if (al_equal(a, "--help") or al_equal(a, "-h")):
            return xaf_parse_args_loop(rem, map_put(cfg, "help", True))
        elif (not (uspec is None)):
            return xaf_m_take_uint(a, rem, cfg, uspec)
        elif al_truthy(xaf_m_path_flag_p(a)):
            if (rem is None):
                return cons(None, ("missing value for " + a))
            else:
                return xaf_parse_args_loop(tail(rem), map_put(cfg, al_sub(a, 2, al_len(a)), head(rem)))
        elif al_equal(a, "--ir-verify"):
            return xaf_parse_args_loop(rem, map_put(cfg, "ir-verify-mode", sym("on")))
        elif al_equal(a, "--no-ir-verify"):
            return xaf_parse_args_loop(rem, map_put(cfg, "ir-verify-mode", sym("off")))
        elif al_equal(a, "--lean-oracle"):
            return xaf_parse_args_loop(rem, map_put(cfg, "lean-oracle", True))
        elif al_equal(a, "--keep-workspace"):
            return xaf_parse_args_loop(rem, map_put(cfg, "keep-workspace", True))
        elif al_equal(a, "--self-test"):
            return xaf_parse_args_loop(rem, map_put(cfg, "self-test", True))
        else:
            return cons(None, ("unknown argument: " + a))

# Strip trailing LF/CR bytes up to end using the shared right-scan helper.
def xaf_rstrip_nl_loop(s: str, end: int) -> str:
    hi = xaf_scan_right_while(s, end, 0, xaf_is_nl)
    if (hi <= 0):
        return ""
    else:
        return al_sub(s, 0, hi)

# Strip trailing newline bytes from a string.
def xaf_rstrip_nl(s: str) -> str:
    return xaf_rstrip_nl_loop(s, al_len(s))

# Create a private mode-0700 temporary workspace directory for per-run fuzz artifacts.
# Uses a single mktemp exec when /proc/self/environ is readable, falling back to /bin/sh to honor $TMPDIR without procfs.
# !caps: (!fs-ro !exec !try)
def xaf_mktemp_dir() -> XafzOkStr:
    pr = xaf_proc_env_read()
    if (not al_truthy(head(pr))):
        ex = sys_exec(
            [
                "/bin/sh",
                "-c",
                "PATH=/usr/bin:/bin; umask 077; base=\"${TMPDIR:-/tmp}\"; case \"$base\" in /*) ;; *) base=/tmp ;; esac; d=$(mktemp -d -- \"$base/xa_fuzz.XXXXXXXX\") && chmod 00700 -- \"$d\" && printf '%s' \"$d\""
            ],
            ""
        )
        rc = nth(0, ex)
        td = xaf_rstrip_nl(nth(1, ex))
        if (al_num_eq(rc, 0) and (al_len(td) > 0) and al_num_eq(al_at(td, 0), 47)):
            return cons(True, td)
        else:
            return cons(None, "failed to create private temporary directory")
    else:
        buf = tail(pr)
        env_td = xaf_proc_env_find(buf, 0, al_len(buf), "TMPDIR", 6)
        base = (
            env_td
            if ((not (env_td is None)) and (al_len(env_td) > 0) and al_num_eq(al_at(env_td, 0), 47))
            else "/tmp"
        )
        template = xaf_path_join(base, "xa_fuzz.XXXXXXXX")
        ex = sys_exec(["mktemp", "-d", "--", template], "")
        rc = nth(0, ex)
        td = xaf_rstrip_nl(nth(1, ex))
        if (al_num_eq(rc, 0) and (al_len(td) > 0) and al_num_eq(al_at(td, 0), 47)):
            st = sys_lstat(td)
            if ((not (st is None)) and al_num_eq((nth(2, st) & 4095), 448)):
                return cons(True, td)
            else:
                ch = sys_exec(["chmod", "00700", "--", td], "")
                if al_num_eq(nth(0, ch), 0):
                    return cons(True, td)
                else:
                    sys_exec(["/bin/rm", "-rf", "--", td], "")
                    return cons(None, "failed to create private temporary directory")
        else:
            return cons(None, "failed to create private temporary directory")

# Remove the temporary fuzz workspace unless keep-work is set on failure, then print the final pass/fail banner.
# local
# !caps: (!io !exec)
def xaf_cleanup_and_exit_opt(td: str | None, t0: Any, ok_p: Any, msg: str, keep_work: bool) -> int:
    ms = xaf_ms_since(t0)
    preserve = (keep_work if (not al_truthy(ok_p)) else None)
    if ((not al_truthy(preserve)) and
        (not (td is None)) and
        (al_len(td) > 0) and
        al_num_eq(al_at(td, 0), 47)):
        sys_exec(["/bin/rm", "-rf", "--", td], "")
    if al_truthy(ok_p):
        if stringp(ok_p):
            print(("FUZZ PASSED WITH SKIPPED CHECKS (" + ok_p + ") (" + str(ms) + " ms): " + msg))
        else:
            print(("FUZZ PASS (" + str(ms) + " ms): " + msg))
        return 0
    else:
        print(("FUZZ FAIL (" + str(ms) + " ms): " + msg))
        if (al_truthy(preserve) and (not (td is None)) and (al_len(td) > 0)):
            print(("  reproducer workspace preserved at: " + td))
        return 1

# Default workspace cleanup/exit honoring ALIEN_FUZZ_KEEP_WORK=1 on failure (zero leak by default).
# !caps: (!io !fs-ro !exec !try)
def xaf_cleanup_and_exit(td: str | None, t0: Any, ok_p: Any, msg: str) -> int:
    return xaf_cleanup_and_exit_opt(td, t0, ok_p, msg, al_equal(xaf_getenv("ALIEN_FUZZ_KEEP_WORK"), "1"))

# Finalize a completed fuzz run: fail closed when explicit --lean-oracle executed 0 checks, surface IR skips, and print summary.
# local
# !caps: (!io !exec)
def xaf_finish_run(td: str, t0: Any, cfg: XafzCfg, self_test: bool, count: int, jit_n: int, exp_lean_oracle: bool, lean_skip: bool, lean_skip_why: str, ir_skip: bool, skip_banner: Any, keep_work: bool, rv: list[Any]) -> int:
    run_err = al_at(rv, 0)
    lean_c1 = al_at(rv, 1)
    ir_c1 = al_at(rv, 2)
    air_c1 = al_at(rv, 3)
    t2_n = al_at(rv, 4)
    je_n = al_at(rv, 5)
    ir_sk = al_at(rv, 6)
    seed_s = str(cfg.get("seed"))
    if (not (run_err is None)):
        return xaf_cleanup_and_exit_opt(td, t0, None, (run_err + " (seed=" + seed_s + ")"), keep_work)
    elif (al_truthy(exp_lean_oracle) and (lean_c1 <= 0)):
        return xaf_cleanup_and_exit_opt(td, t0, None, ("[FAIL] --lean-oracle requested but 0 Lean oracle comparisons executed (seed=" + seed_s + " count=" + str(count) + ")"), keep_work)
    else:
        cur_n = (xaf_list_len(xaf_curated_cases()) if al_truthy(self_test) else 0)
        tot = al_wrap((al_wrap((cur_n + count)) + jit_n))
        ir_sk_note = ("alien-ir-verify skipped " + str(ir_sk) + " sub-check(s)")
        banner = (
            ((skip_banner + "; " + ir_sk_note) if stringp(skip_banner) else ir_sk_note)
            if (ir_sk > 0)
            else skip_banner
        )
        return xaf_cleanup_and_exit_opt(td, t0, banner, ("cases=" + str(tot) + " curated=" + str(cur_n) + " random=" + str(count) + " seed=" + seed_s + " lean_oracles=" + str(lean_c1) + (("(SKIPPED: " + lean_skip_why + ")") if al_truthy(lean_skip) else "") + " air_eval=" + str(air_c1) + " ir_verified=" + str(ir_c1) + ("(SKIPPED: alien-ir-verify not found)" if al_truthy(ir_skip) else "") + " ir_skips=" + str(ir_sk) + " jit_batch=" + str(jit_n) + " tier2_seccomp=" + str(t2_n) + " jit_eval=" + str(je_n) + " mismatches=0 crashes=0"), keep_work)

# Standalone alien-fuzz entrypoint: parse flags, preflight tools (failing closed on explicit --lean-bin/--lean/--lean-oracle), run serial/parallel suites, and report results.
# !caps: (!io !fs !exec !actors !try)
def xa_cli_main() -> int:
    t0 = sys_time_ns()
    argv = tail(sys_argv())
    if al_truthy(xaf_t18_cli_intercept_p(argv)):
        return xaf_t18_cli_main(argv, t0)
    else:
        pres = xaf_parse_args_loop(argv, xaf_default_cfg())
        if (head(pres) is None):
            print(("alien-fuzz: error: " + tail(pres)))
            return 2
        else:
            raw_cfg = tail(pres)
            exp_lean_tool = raw_cfg.get("lean")
            exp_ir_ver = raw_cfg.get("ir-verifier")
            cfg0 = xaf_fill_defaults(raw_cfg)
            if al_truthy(cfg0.get("help")):
                return xaf_print_help()
            else:
                self_test = cfg0.get("self-test")
                raw_cnt = cfg0.get("count")
                count = ((15 if al_truthy(self_test) else 25) if (raw_cnt is None) else raw_cnt)
                raw_jb = cfg0.get("jit-batch")
                jit_n = ((40 if al_truthy(self_test) else 60) if (raw_jb is None) else raw_jb)
                exp_lean_bin = cfg0.get("lean-bin")
                exp_lean_oracle = cfg0.get("lean-oracle")
                lean_tool = cfg0.get("lean")
                lean_tool_ok = xaf_executable_p(lean_tool)
                exp_lean_bin_bad = (
                    al_bool((not (exp_lean_bin is None))) and
                    al_bool((not al_truthy(xaf_executable_p(exp_lean_bin))))
                )
                exp_lean_tool_bad = (
                    al_bool((not (exp_lean_tool is None))) and
                    al_bool((not al_truthy(xaf_executable_p(exp_lean_tool))))
                )
                exp_ir_ver_bad = (al_bool((not (exp_ir_ver is None))) and al_bool((not al_truthy(xaf_executable_p(exp_ir_ver)))))
                lean_bin = (
                    None
                    if (al_truthy(exp_lean_bin_bad) or
                        ((not al_truthy(self_test)) and (not al_truthy(exp_lean_oracle)) and (exp_lean_bin is None)))
                    else xaf_resolve_lean(exp_lean_bin)
                )
                ir_ver = cfg0.get("ir-verifier")
                ir_mode0 = cfg0.get("ir-verify-mode")
                ir_mode = (sym("on") if (al_truthy(self_test) and al_eq(ir_mode0, sym("auto"))) else ir_mode0)
                ir_avail = xaf_executable_p(ir_ver)
                want_ir = (True if al_eq(ir_mode, sym("on")) else (None if al_eq(ir_mode, sym("off")) else ir_avail))
                comp = cfg0.get("compiler")
                opt_bin = cfg0.get("opt")
                eval_bin = cfg0.get("eval")
                air_eval_bin = cfg0.get("air-eval")
                jobs = cfg0.get("jobs")
                if al_truthy(exp_lean_bin_bad):
                    print(("alien-fuzz: --lean-bin not executable: " + exp_lean_bin))
                    return 1
                elif al_truthy(exp_lean_tool_bad):
                    print(("alien-fuzz: --lean not executable: " + exp_lean_tool))
                    return 1
                elif al_truthy(exp_ir_ver_bad):
                    print(("alien-fuzz: --ir-verifier not executable: " + exp_ir_ver))
                    return 1
                elif (al_truthy(exp_lean_oracle) and (lean_bin is None)):
                    print("alien-fuzz: --lean-oracle requested but lean binary not found")
                    return 1
                elif (al_truthy(exp_lean_oracle) and (not al_truthy(lean_tool_ok))):
                    print(("alien-fuzz: --lean-oracle requested but alien-lean not executable: " + lean_tool))
                    return 1
                elif (not al_truthy(xaf_executable_p(comp))):
                    print(("alien-fuzz: compiler not executable: " + comp))
                    return 1
                elif (not al_truthy(xaf_executable_p(opt_bin))):
                    print(("alien-fuzz: optimizer not executable: " + opt_bin))
                    return 1
                elif (not al_truthy(xaf_executable_p(eval_bin))):
                    print(("alien-fuzz: evaluator not executable: " + eval_bin))
                    return 1
                elif (not al_truthy(xaf_executable_p(air_eval_bin))):
                    print(("alien-fuzz: AIR evaluator not executable: " + air_eval_bin))
                    return 1
                elif (al_eq(ir_mode, sym("on")) and (not al_truthy(ir_avail))):
                    print(("alien-fuzz: --ir-verify enabled but verifier not executable: " + ir_ver))
                    return 1
                elif (al_truthy(self_test) and (not al_truthy(xaf_ir_summary_self_test()))):
                    print("alien-fuzz: IR summary parser self-test failed")
                    return 1
                elif (al_truthy(self_test) and (not al_truthy(xaf_lean_oracle_template_self_test()))):
                    print("alien-fuzz: Lean oracle template self-test failed")
                    return 1
                else:
                    lean_skip = (
                        (
                            al_bool((not al_truthy(exp_lean_oracle))) and
                            (al_bool((lean_bin is None)) or al_bool((not al_truthy(lean_tool_ok))))
                        )
                        if al_truthy(self_test)
                        else None
                    )
                    lean_skip_why = ("lean not found" if (lean_bin is None) else "alien-lean not found")
                    ir_skip = (al_eq(ir_mode, sym("auto")) and al_bool((not al_truthy(ir_avail))))
                    _lsk = (
                        print(("[SKIP] Lean 4 differential oracle: " + lean_skip_why))
                        if al_truthy(lean_skip)
                        else None
                    )
                    _isk = (
                        print("[SKIP] Live IR CFG verifier: alien-ir-verify not found")
                        if al_truthy(ir_skip)
                        else None
                    )
                    skip_banner = ((lean_skip_why + "; alien-ir-verify not found") if (al_truthy(lean_skip) and al_truthy(ir_skip)) else ((lean_skip_why + "; Lean oracle NOT verified") if al_truthy(lean_skip) else ("alien-ir-verify not found; IR verification NOT run" if al_truthy(ir_skip) else True)))
                    want_lean = (
                        (
                            (exp_lean_oracle if al_truthy(exp_lean_oracle) else self_test)
                            if al_truthy(lean_tool_ok)
                            else None
                        )
                        if (not (lean_bin is None))
                        else None
                    )
                    cfg1 = map_put(cfg0, "lean-bin", lean_bin)
                    cfg2 = map_put(cfg1, "lean-oracle", want_lean)
                    cfg = map_put(cfg2, "ir-verify", want_ir)
                    keep_work = (
                        al_bool((not (cfg0.get("keep-workspace") is None))) or
                        al_equal(xaf_getenv("ALIEN_FUZZ_KEEP_WORK"), "1")
                    )
                    td_res = xaf_mktemp_dir()
                    if (head(td_res) is None):
                        print(("alien-fuzz: " + tail(td_res)))
                        return 1
                    else:
                        td = tail(td_res)
                        tr = xa_try(
                            (lambda : (
                                lambda run_err, lean_c1, ir_c1, air_c1, t2_n, je_n, ir_sk:
                                    [run_err, lean_c1, ir_c1, air_c1, t2_n, je_n, ir_sk]
                            )(*((
                                    xaf_run_serial(cfg, td, self_test, count, jit_n)
                                    if (jobs <= 1)
                                    else xaf_run_parallel(cfg, td, self_test, count, jit_n, jobs)
                                ))))
                        )
                        if (not (vecp(tr) and al_eq(al_at(tr, 0), sym("ok")))):
                            return xaf_cleanup_and_exit_opt(td, t0, None, ("fuzz runtime error: " + str(al_vec_get_or(tr, 1, None)) + " (seed=" + str(cfg.get("seed")) + ")"), keep_work)
                        else:
                            return xaf_finish_run(td, t0, cfg, self_test, count, jit_n, exp_lean_oracle, lean_skip, lean_skip_why, ir_skip, skip_banner, keep_work, al_at(tr, 1))

