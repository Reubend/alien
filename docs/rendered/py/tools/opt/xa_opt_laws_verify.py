# [Alien pure view (python) | 190 fns, 0 structs | 2 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Recursively compile each argument pattern of an operator application pattern.
def xao_compile_pat_args(args, vars, acc):
    if (args is None):
        return reverse(acc)
    else:
        return xao_compile_pat_args(tail(args), vars, cons(xao_compile_pat(head(args), vars), acc))

# Compile an S-expression rewrite pattern into tagged pvar, plit, and papp nodes.
def xao_compile_pat(sexp, vars):
    if (symbolp(sexp) and al_truthy(member(sexp, vars))):
        return cons(sym("pvar"), sexp)
    elif (not pairp(sexp)):
        return cons(sym("plit"), sexp)
    elif (symbolp(head(sexp)) and al_eq(head(sexp), sym("quote"))):
        return cons(sym("plit"), sexp)
    elif (symbolp(head(sexp)) and al_truthy(xao_proper_list_p(sexp))):
        return [sym("papp"), head(sexp), xao_compile_pat_args(tail(sexp), vars, None)]
    else:
        return cons(sym("plit"), sexp)

# Collect pattern variables in left-to-right pre-order to detect reordering, duplication, or drops.
def xao_pat_var_seq_loop(stk, acc):
    if (stk is None):
        return reverse(acc)
    else:
        p = head(stk)
        rem = tail(stk)
        tag = head(p)
        if al_eq(tag, sym("pvar")):
            return xao_pat_var_seq_loop(rem, cons(tail(p), acc))
        elif al_eq(tag, sym("papp")):
            return xao_pat_var_seq_loop(xao_append_fast(nth(2, p), rem), acc)
        else:
            return xao_pat_var_seq_loop(rem, acc)

# Return the ordered sequence of pattern variable occurrences in a compiled pattern.
def xao_pat_var_seq(pat):
    return xao_pat_var_seq_loop([pat], None)

# Count total nodes in a compiled pattern using an explicit stack.
def xao_pat_size_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        p = head(stk)
        rem = tail(stk)
        if al_eq(head(p), sym("papp")):
            return xao_pat_size_loop(xao_append_fast(nth(2, p), rem), al_wrap((acc + 1)))
        else:
            return xao_pat_size_loop(rem, al_wrap((acc + 1)))

# Return the AST node size of a compiled pattern for tiered rewrite scheduling.
def xao_pat_size(pat):
    return xao_pat_size_loop([pat], 0)

# Deduplicate a list of symbols while preserving first-occurrence order.
def xao_uniq_syms_loop(xs: XaoSymList, acc: XaoSymList) -> XaoSymList:
    if (xs is None):
        return reverse(acc)
    else:
        return xao_uniq_syms_loop(tail(xs), xao_add_uniq_sym(head(xs), acc))

# Check that every required element appears in a list of available elements.
def xao_all_in_list_p[A](need: list[A], have: list[A]) -> bool:
    if (need is None):
        return True
    elif al_truthy(member(head(need), have)):
        return xao_all_in_list_p(tail(need), have)
    else:
        return None

# Construct a compiled 11-slot rewrite law vector with explicit purity and type/totality guards.
def xao_make_law_ex(name: str, is_bidi: bool, vars: XaoSymList, lhs_sexp, rhs_sexp, fpure: XaoSymList, bpure: XaoSymList, fwd_reqs: XaoReqList, bwd_reqs: XaoReqList) -> list[Any]:
    plhs = xao_compile_pat(lhs_sexp, vars)
    prhs = xao_compile_pat(rhs_sexp, vars)
    lseq = xao_pat_var_seq(plhs)
    rseq = xao_pat_var_seq(prhs)
    luniq = xao_uniq_syms_loop(lseq, None)
    runiq = xao_uniq_syms_loop(rseq, None)
    allv = xao_uniq_syms_loop(xao_append_fast(luniq, runiq), None)
    lsz = xao_pat_size(plhs)
    rsz = xao_pat_size(prhs)
    return [name, is_bidi, allv, plhs, prhs, fpure, bpure, lsz, rsz, fwd_reqs, bwd_reqs]

# Build (var . total) guard requirements for every variable in `vars`.
def xao_total_reqs_for_vars(vars: XaoSymList, acc: XaoReqList) -> XaoReqList:
    if (vars is None):
        return reverse(acc)
    else:
        return xao_total_reqs_for_vars(tail(vars), cons(cons(head(vars), sym("total")), acc))

# Construct a custom rewrite law vector, requiring purity and totality for any variable reordered, dropped, or duplicated.
def xao_make_law(name: str, is_bidi: bool, vars: XaoSymList, lhs_sexp, rhs_sexp) -> list[Any]:
    plhs = xao_compile_pat(lhs_sexp, vars)
    prhs = xao_compile_pat(rhs_sexp, vars)
    lseq = xao_pat_var_seq(plhs)
    rseq = xao_pat_var_seq(prhs)
    luniq = xao_uniq_syms_loop(lseq, None)
    runiq = xao_uniq_syms_loop(rseq, None)
    allv = xao_uniq_syms_loop(xao_append_fast(luniq, runiq), None)
    same_seq = al_equal(lseq, rseq)
    fpure = (None if al_truthy(same_seq) else allv)
    bpure = (None if al_truthy(same_seq) else allv)
    treqs = (None if al_truthy(same_seq) else xao_total_reqs_for_vars(allv, None))
    lsz = xao_pat_size(plhs)
    rsz = xao_pat_size(prhs)
    return [name, is_bidi, allv, plhs, prhs, fpure, bpure, lsz, rsz, treqs, treqs]

# Return the symbol name of a compiled rewrite law.
def xao_law_name(law: list[Any]) -> str:
    return al_at(law, 0)

# Return true if a compiled rewrite law is bidirectional.
def xao_law_bidi(law: list[Any]) -> bool:
    return al_at(law, 1)

# Return the deduplicated pattern variable list of a compiled law.
def xao_law_vars(law: list[Any]) -> XaoSymList:
    return al_at(law, 2)

# Return the compiled LHS pattern of a rewrite law.
def xao_law_lhs(law: list[Any]):
    return al_at(law, 3)

# Return the compiled RHS pattern of a rewrite law.
def xao_law_rhs(law: list[Any]):
    return al_at(law, 4)

# Return the list of pattern variables that must be pure for forward (LHS->RHS) application.
def xao_law_fwd_pure(law: list[Any]) -> XaoSymList:
    return al_at(law, 5)

# Return the list of pattern variables that must be pure for backward (RHS->LHS) application.
def xao_law_bwd_pure(law: list[Any]) -> XaoSymList:
    return al_at(law, 6)

# Return the compiled LHS pattern node size.
def xao_law_lhs_sz(law: list[Any]) -> int:
    return al_at(law, 7)

# Return the compiled RHS pattern node size.
def xao_law_rhs_sz(law: list[Any]) -> int:
    return al_at(law, 8)

# Return type/totality guard requirements for forward (LHS->RHS) law application.
def xao_law_fwd_reqs(law: list[Any]) -> XaoReqList:
    if (al_len(law) >= 11):
        return al_at(law, 9)
    else:
        return None

# Return type/totality guard requirements for backward (RHS->LHS) law application.
def xao_law_bwd_reqs(law: list[Any]) -> XaoReqList:
    return al_vec_get_or(law, 10, None)

# Reject unsafe rewrite directions with bare-variable LHS or unbound RHS variables.
def xao_dir_safe_p(pat, repl) -> bool:
    if al_eq(head(pat), sym("pvar")):
        return None
    else:
        lv = xao_pat_var_seq(pat)
        rv = xao_pat_var_seq(repl)
        return xao_all_in_list_p(rv, lv)

# Insert compiled laws into a linear HAMT map keyed by law name.
def xao_build_law_map_loop(laws: list[list[Any]], m: XaoUniqLawMap) -> XaoUniqLawMap:
    if (laws is None):
        return m
    else:
        law = head(laws)
        return xao_build_law_map_loop(tail(laws), map_put(m, xao_law_name(law), law))

# Build a name-indexed lookup map of compiled rewrite laws for the proof verifier and cert emitter.
def xao_build_law_map(laws: list[list[Any]]) -> XaoLawMap:
    return xao_build_law_map_loop(laws, {})

# Parse and structurally validate one custom (law ...) or (bidi-law ...) S-expression.
def xao_parse_law_form(form):
    if (not (pairp(form) and al_truthy(xao_list_len_eq(form, 5)))):
        return cons(None, ("invalid law form (expected 5 elements): " + format_sexp(form)))
    else:
        hd = nth(0, form)
        name = nth(1, form)
        vars = nth(2, form)
        lhs = nth(3, form)
        rhs = nth(4, form)
        if (not (al_eq(hd, sym("law")) or al_eq(hd, sym("bidi-law")))):
            return cons(None, ("expected law or bidi-law, got: " + format_sexp(hd)))
        elif (not symbolp(name)):
            return cons(None, ("law name must be symbol: " + format_sexp(name)))
        elif (not (al_truthy(xao_proper_list_p(vars)) and al_truthy(xao_all_symbols_p(vars)))):
            return cons(None, ("law vars must be symbol list: " + format_sexp(vars)))
        else:
            is_bidi = al_eq(hd, sym("bidi-law"))
            law = xao_make_law(name, is_bidi, vars, lhs, rhs)
            if (not al_truthy(xao_dir_safe_p(xao_law_lhs(law), xao_law_rhs(law)))):
                return cons(None, ("unsafe law LHS->RHS (bare var or unbound RHS var): " + str(name)))
            elif (al_truthy(is_bidi) and (not al_truthy(xao_dir_safe_p(xao_law_rhs(law), xao_law_lhs(law))))):
                return cons(None, ("unsafe bidi-law RHS->LHS: " + str(name)))
            else:
                return cons(True, law)

# Randomised differential sanity check for USER-SUPPLIED laws.  Both sides are evaluated
# with the runtime's integer semantics: + - * are unbounded integers, fx+ fx- fx* wrap to the signed 61-bit
# fixnum range exactly like the native fx ops, fxand/fxor/fxxor act on 61-bit values.  Variables are sampled
# from 0, +-1, small values, powers of two up to 2^62 (and +-1 around them), values around the fixnum limits and
# pseudo-random 61-bit integers.  A law whose sides are evaluable and ever differ is rejected.  Laws using any
# operator or literal we cannot evaluate here are not checked (trusted; a per-law note is printed on stderr).
# This is a sanity filter, NOT a proof.
# Compute 2^k as an exact integer for 61-bit fixnum wraparound and differential law sampling.
def xao_ls_pow2(k):
    if (k <= 0):
        return 1
    elif (k < 60):
        return al_wrap((1 << (k & 63)))
    elif al_num_eq(k, 60):
        return 1152921504606846976
    elif al_num_eq(k, 61):
        return 2305843009213693952
    elif al_num_eq(k, 62):
        return 4611686018427387904
    else:
        return (2 * xao_ls_pow2(al_wrap((k - 1))))

# Wrap an unbounded integer into Alien's signed 61-bit fixnum range for differential law testing.
def xao_ls_fix_wrap(v):
    return (((v + 1152921504606846976) % 2305843009213693952) - 1152921504606846976)

# Return true if an operator is a 61-bit wrapping/bitwise fixnum op handled by the law sanity checker.
def xao_ls_fix_op_p(op):
    return (
        al_eq(op, sym("fx+")) or
        (
            al_eq(op, sym("fx-")) or
            (
                al_eq(op, sym("fx*")) or
                (al_eq(op, sym("fxand")) or (al_eq(op, sym("fxor")) or al_eq(op, sym("fxxor"))))
            )
        )
    )

# Evaluate all argument patterns under a sampled integer environment, short-circuiting if unevaluable.
def xao_ls_eval_args(args, env, acc):
    if (args is None):
        return reverse(acc)
    else:
        r = xao_ls_eval(head(args), env)
        if (r is None):
            return None
        else:
            return xao_ls_eval_args(tail(args), env, cons(tail(r), acc))

# Fold variadic unbounded +, -, or * across evaluated integer arguments in the law sanity checker.
def xao_ls_fold(op, xs, acc):
    if (xs is None):
        return acc
    elif al_eq(op, sym("+")):
        return xao_ls_fold(op, tail(xs), (acc + head(xs)))
    elif al_eq(op, sym("-")):
        return xao_ls_fold(op, tail(xs), (acc - head(xs)))
    elif al_eq(op, sym("*")):
        return xao_ls_fold(op, tail(xs), (acc * head(xs)))
    else:
        return acc

# Apply exact integer or 61-bit wrapping fixnum semantics during differential custom-law testing.
def xao_ls_apply(op, vs):
    if (vs is None):
        return None
    elif ((al_eq(op, sym("+")) or al_eq(op, sym("-")) or al_eq(op, sym("*"))) and (tail(vs) is None)):
        if al_eq(op, sym("-")):
            return cons(True, (0 - head(vs)))
        else:
            return cons(True, head(vs))
    elif (al_eq(op, sym("+")) or al_eq(op, sym("-")) or al_eq(op, sym("*"))):
        return cons(True, xao_ls_fold(op, tail(vs), head(vs)))
    elif al_truthy(xao_ls_fix_op_p(op)):
        if (pairp(tail(vs)) and (tail(tail(vs)) is None)):
            a = xao_ls_fix_wrap(head(vs))
            b = xao_ls_fix_wrap(head(tail(vs)))
            return cons(
                True,
                (xao_ls_fix_wrap((a + b)) if al_eq(op, sym("fx+")) else (xao_ls_fix_wrap((a - b)) if al_eq(op, sym("fx-")) else (xao_ls_fix_wrap((a * b)) if al_eq(op, sym("fx*")) else ((a & b) if al_eq(op, sym("fxand")) else ((a | b) if al_eq(op, sym("fxor")) else (a ^ b))))))
            )
        else:
            return None
    else:
        return None

# pat: compiled pattern; returns (cons t int) or nil when not evaluable
def xao_ls_eval(pat, env):
    tag = head(pat)
    if al_eq(tag, sym("pvar")):
        v = env.get(tail(pat))
        if (v is None):
            return None
        else:
            return cons(True, head(v))
    elif al_eq(tag, sym("plit")):
        if al_truthy(xao_int_lit_p(tail(pat))):
            return cons(True, tail(pat))
        else:
            return None
    elif al_eq(tag, sym("papp")):
        vs = xao_ls_eval_args(nth(2, pat), env, None)
        if ((vs is None) and (not (nth(2, pat) is None))):
            return None
        else:
            return xao_ls_apply(nth(1, pat), vs)
    else:
        return None

# first thing in pat the evaluator cannot handle (operator name / literal text), or nil
def xao_ls_unsupported_args(args):
    if (args is None):
        return None
    else:
        r = xao_ls_unsupported(head(args))
        if al_truthy(r):
            return r
        else:
            return xao_ls_unsupported_args(tail(args))

# Return the first operator or non-integer literal in a pattern that the differential law checker cannot evaluate.
def xao_ls_unsupported(pat):
    tag = head(pat)
    if al_eq(tag, sym("pvar")):
        return None
    elif al_eq(tag, sym("plit")):
        if al_truthy(xao_int_lit_p(tail(pat))):
            return None
        else:
            return format_sexp(tail(pat))
    elif al_eq(tag, sym("papp")):
        op = nth(1, pat)
        if (al_eq(op, sym("+")) or
            al_eq(op, sym("-")) or
            al_eq(op, sym("*")) or
            al_truthy(xao_ls_fix_op_p(op))):
            return xao_ls_unsupported_args(nth(2, pat))
        else:
            return str(op)
    else:
        return "?"

# value pool for sampling: index -> integer
def xao_ls_special(k):
    m = (k % 12)
    if al_num_eq(m, 0):
        return 0
    elif al_num_eq(m, 1):
        return 1
    elif al_num_eq(m, 2):
        return -1
    elif al_num_eq(m, 3):
        return 1152921504606846975
    elif al_num_eq(m, 4):
        return -1152921504606846976
    elif al_num_eq(m, 5):
        return 1152921504606846974
    elif al_num_eq(m, 6):
        return -1152921504606846975
    elif al_num_eq(m, 7):
        return 2305843009213693952
    elif al_num_eq(m, 8):
        return 4611686018427387904
    elif al_num_eq(m, 9):
        return 2
    elif al_num_eq(m, 10):
        return -2
    else:
        return 1073741824

# Sample a single integer test value spanning small ints, fixnum boundaries, powers of two, and random 61-bit values.
def xao_ls_sample(s2, s3):
    kind = (al_div(s2, 16) % 5)
    sel = (al_div(s2, 4096) % 4096)
    if al_num_eq(kind, 0):
        return ((sel % 41) - 20)
    elif al_num_eq(kind, 1):
        return xao_ls_special(sel)
    elif al_num_eq(kind, 2):
        p = xao_ls_pow2((sel % 63))
        d = ((al_div(sel, 64) % 3) - 1)
        v = (p + d)
        if al_num_eq((al_div(sel, 256) % 2), 0):
            return v
        else:
            return (0 - v)
    elif al_num_eq(kind, 3):
        return xao_ls_fix_wrap(((s3 * 1073741824) + s2))
    else:
        return ((sel % 9) - 4)

# Generate a deterministic pseudo-random integer assignment for all pattern variables of a custom law.
def xao_ls_assign(vars, seed, env):
    if (vars is None):
        return env
    else:
        s2 = (((seed * 1103515245) + 12345) % 2147483648)
        s3 = (((s2 * 1103515245) + 12345) % 2147483648)
        v = xao_ls_sample(s2, s3)
        return xao_ls_assign(tail(vars), s3, map_put(env, head(vars), [v]))

# Run one differential trial comparing LHS and RHS values of a custom law (1=eq, -1=differ, 0=unevaluable).
def xao_ls_trial(law, i):
    env = xao_ls_assign(xao_law_vars(law), (977 + (i * 7919)), {})
    l = xao_ls_eval(xao_law_lhs(law), env)
    r = xao_ls_eval(xao_law_rhs(law), env)
    if ((l is None) or (r is None)):
        return 0
    elif al_num_eq(tail(l), tail(r)):
        return 1
    else:
        return -1

# returns nil when ok / not checkable, else an error string
def xao_law_sanity_loop(law, i, n):
    if (i >= n):
        return None
    else:
        r = xao_ls_trial(law, i)
        if al_num_eq(r, -1):
            return ("custom law " + str(xao_law_name(law)) + " rejected: its two sides differ on an integer assignment (randomised differential check)")
        elif al_num_eq(r, 0):
            return None
        else:
            return xao_law_sanity_loop(law, al_wrap((i + 1)), n)

# Run 512 randomized differential integer trials to reject blatantly unsound custom rewrite laws.
def xao_law_sanity(law):
    return xao_law_sanity_loop(law, 0, 512)

# stderr note for a law the check cannot evaluate (it stays trusted)
# !caps: (!io !fs)
def xao_law_unchecked_note(law):
    u = (
        lambda a:
            (a if al_truthy(a) else xao_ls_unsupported(xao_law_rhs(law)))
    )(xao_ls_unsupported(xao_law_lhs(law)))
    if (u is None):
        return None
    else:
        return xao_write_stderr(("custom law " + str(xao_law_name(law)) + ": not checked (uses unsupported operator " + u + "); trusted\n"))

# Parse custom law forms, rejecting built-in name collisions, reserved space-led names (the Wave-T15 literal-get
# sentinel) and laws failing the differential sanity check.
def xao_parse_law_forms_loop(forms: list[Any], bmap: XaoSymSet, acc: list[list[Any]]) -> tuple[bool, Any]:
    if (forms is None):
        return cons(True, reverse(acc))
    else:
        return xao_let_ok(
            law(xao_parse_law_form(head(forms)))(),
            (
                lambda lname:
                    (
                        cons(None, ("custom law name collides with built-in law: " + str(lname)))
                        if (al_eq(lname, sym("const-fold")) or
                            (lname in bmap) or
                            al_truthy(xao_t15_space_name_p(str(lname))))
                        else (
                            lambda bad:
                                (
                                    xao_parse_law_forms_loop(tail(forms), bmap, cons(law, acc))
                                    if (bad is None)
                                    else cons(None, bad)
                                )
                        )(xao_law_sanity(law))
                    )
            )(xao_law_name(law))
        )

# Parse and sanity-check a list of custom law forms against the built-in law name table, rejecting improper/dotted lists.
def xao_parse_law_forms(forms: list[Any]) -> tuple[bool, Any]:
    bad = xao_improper_code(forms)
    if (not (bad is None)):
        return cons(None, ("invalid law form (improper/dotted list not allowed): " + format_sexp(bad)))
    else:
        return xao_parse_law_forms_loop(forms, xao_builtin_law_names_map(), None)

# Read, parse, and sanity-check a custom --laws file.
# !caps: (!fs-ro !try)
def xao_load_laws_file(path: str) -> tuple[bool, Any]:
    if (not al_truthy(xao_mod_file_p(path))):
        return cons(None, ("laws file not found: " + path))
    else:
        rd = xa_try((lambda : read_file(path)))
        if (not al_eq(al_at(rd, 0), sym("ok"))):
            return cons(None, ("cannot read file: " + path))
        else:
            pres = xao_parse_lisp(al_at(rd, 1))
            if (head(pres) is None):
                return cons(None, ("failed to parse laws file " + path + ": " + tail(pres)))
            else:
                return xao_parse_law_forms(tail(pres))

# Emit the name-only view from the same declarations without expanding the law forms.
# macro
def xao_law_suite_names(*laws):
    if (laws is None):
        return None
    else:
        return [sym("cons"), [sym("quote"), head(tail(head(laws)))], [sym("xao-law-suite-names"), *tail(laws)]]

# Preserve the original law construction while deriving the name list from the same declarations.
# macro
def xao_builtin_law_suite(bindings, *laws):
    return [sym("progn"), [sym("def"), sym("xao-builtin-law-names"), None, [sym("xao-law-suite-names"), *laws]], [sym("def"), sym("xao-builtin-laws"), None, [sym("let"), bindings, [sym("list"), *laws]]]]

xao_builtin_law_suite((rx_fix([cons(sym("x"), sym("fix"))]))(
    rx_tint([cons(sym("x"), sym("total-int"))]),
    rx_tfix([cons(sym("x"), sym("total-fix"))]),
    rxy_fix_int([cons(sym("x"), sym("fix")), cons(sym("y"), sym("total-int"))]),
    rxy_tint([cons(sym("x"), sym("total-int")), cons(sym("y"), sym("total-int"))]),
    rxy_fix([cons(sym("x"), sym("fix")), cons(sym("y"), sym("total-fix"))]),
    rxy_tfix([cons(sym("x"), sym("total-fix")), cons(sym("y"), sym("total-fix"))]),
    rxyz_tint(
        [
            cons(sym("x"), sym("total-int")),
            cons(sym("y"), sym("total-int")),
            cons(sym("z"), sym("total-int"))
        ]
    ),
    rxyz_tfix(
        [
            cons(sym("x"), sym("total-fix")),
            cons(sym("y"), sym("total-fix")),
            cons(sym("z"), sym("total-fix"))
        ]
    ),
    rc_total([cons(sym("c"), sym("total"))]),
    rxs_total([cons(sym("xs"), sym("total"))]),
    rab_total([cons(sym("a"), sym("total")), cons(sym("b"), sym("total"))])
), xao_def_law(add_zero_r, None, x(), (x + 0), x, None, None, rx_fix), xao_def_law(add_zero_l, None, x(), (0 + x), x, None, None, rx_fix), xao_def_law(sub_zero_r, None, x(), (x - 0), x, None, None, rx_fix), xao_def_law(sub_self, None, x(), (x - x), 0, x(), None, rx_tint), xao_def_law(mul_one_r, None, x(), (x * 1), x, None, None, rx_fix), xao_def_law(mul_one_l, None, x(), (1 * x), x, None, None, rx_fix), xao_def_law(mul_zero_r, None, x(), (x * 0), 0, x(), None, rx_tint), xao_def_law(mul_zero_l, None, x(), (0 * x), 0, x(), None, rx_tint), xao_def_law(add_sub_cancel, None, x(y), ((x - y) + y), x, y(), None, rxy_fix_int), xao_def_law(sub_add_cancel, None, x(y), ((x + y) - y), x, y(), None, rxy_fix_int), xao_def_law(fxadd_zero_r, None, x(), al_wrap((x + 0)), x, None, None, rx_fix), xao_def_law(fxadd_zero_l, None, x(), al_wrap((0 + x)), x, None, None, rx_fix), xao_def_law(fxsub_zero_r, None, x(), al_wrap((x - 0)), x, None, None, rx_fix), xao_def_law(fxsub_self, None, x(), al_wrap((x - x)), 0, x(), None, rx_tfix), xao_def_law(fxadd_sub_cancel, None, x(y), al_wrap((al_wrap((x - y)) + y)), x, y(), None, rxy_fix), xao_def_law(fxsub_add_cancel, None, x(y), al_wrap((al_wrap((x + y)) - y)), x, y(), None, rxy_fix), xao_def_law(fxmul_one_r, None, x(), al_wrap((x * 1)), x, None, None, rx_fix), xao_def_law(fxmul_one_l, None, x(), al_wrap((1 * x)), x, None, None, rx_fix), xao_def_law(fxmul_zero_r, None, x(), al_wrap((x * 0)), 0, x(), None, rx_tfix), xao_def_law(fxmul_zero_l, None, x(), al_wrap((0 * x)), 0, x(), None, rx_tfix), xao_def_law(fxmul_2_r, None, x(), al_wrap((x * 2)), al_wrap((x << 1))), xao_def_law(fxmul_4_r, None, x(), al_wrap((x * 4)), al_wrap((x << 2))), xao_def_law(fxmul_8_r, None, x(), al_wrap((x * 8)), al_wrap((x << 3))), xao_def_law(fxmul_2_l, None, x(), al_wrap((2 * x)), al_wrap((x << 1))), xao_def_law(fxmul_4_l, None, x(), al_wrap((4 * x)), al_wrap((x << 2))), xao_def_law(fxmul_8_l, None, x(), al_wrap((8 * x)), al_wrap((x << 3))), xao_def_law(fxand_zero_r, None, x(), (x & 0), 0, x(), None, rx_tfix), xao_def_law(fxand_zero_l, None, x(), (0 & x), 0, x(), None, rx_tfix), xao_def_law(fxor_zero_r, None, x(), (x | 0), x, None, None, rx_fix), xao_def_law(fxor_zero_l, None, x(), (0 | x), x, None, None, rx_fix), xao_def_law(fxxor_zero_r, None, x(), (x ^ 0), x, None, None, rx_fix), xao_def_law(fxxor_zero_l, None, x(), (0 ^ x), x, None, None, rx_fix), xao_def_law(fxxor_self, None, x(), (x ^ x), 0, x(), None, rx_tfix), xao_def_law(fxshl_zero, None, x(), al_wrap((x << 0)), x, None, None, rx_fix), xao_def_law(fxshr_zero, None, x(), (x >> 0), x, None, None, rx_fix), xao_def_law(add_comm, True, x(y), (x + y), (y + x), x(y), x(y), rxy_tint, rxy_tint), xao_def_law(
    add_assoc,
    True,
    x(y, z),
    ((x + y) + z),
    (x + (y + z)),
    x(y, z),
    x(y, z),
    rxyz_tint,
    rxyz_tint
), xao_def_law(mul_comm, True, x(y), (x * y), (y * x), x(y), x(y), rxy_tint, rxy_tint), xao_def_law(
    mul_distrib,
    True,
    x(y, z),
    (x * (y + z)),
    ((x * y) + (x * z)),
    x(y, z),
    x(y, z),
    rxyz_tint,
    rxyz_tint
), xao_def_law(
    fxadd_comm,
    True,
    x(y),
    al_wrap((x + y)),
    al_wrap((y + x)),
    x(y),
    x(y),
    rxy_tfix,
    rxy_tfix
), xao_def_law(
    fxadd_assoc,
    True,
    x(y, z),
    al_wrap((al_wrap((x + y)) + z)),
    al_wrap((x + al_wrap((y + z)))),
    x(y, z),
    x(y, z),
    rxyz_tfix,
    rxyz_tfix
), xao_def_law(
    fxmul_comm,
    True,
    x(y),
    al_wrap((x * y)),
    al_wrap((y * x)),
    x(y),
    x(y),
    rxy_tfix,
    rxy_tfix
), xao_def_law(
    fxmul_distrib,
    True,
    x(y, z),
    al_wrap((x * al_wrap((y + z)))),
    al_wrap((al_wrap((x * y)) + al_wrap((x * z)))),
    x(y, z),
    x(y, z),
    rxyz_tfix,
    rxyz_tfix
), xao_def_law(if_true, None, a(b), (a if True else b), a), xao_def_law(if_false, None, a(b), (a if al_truthy(None) else b), b), xao_def_law(if_same, None, c(a), (a if al_truthy(c) else a), a, c(a), None, rc_total), xao_def_law(and_true, None, x(), (x if True else None), x), xao_def_law(and_false, None, x(), (x if al_truthy(None) else None), None), xao_def_law(or_false, None, x(), (None if al_truthy(None) else x), x), xao_def_law(or_true, None, x(), (True if True else x), True), xao_def_law(append_nil_l, None, xs(), append(None, xs), xs, None, None, rxs_total), xao_def_law(car_cons, None, a(b), head(cons(a, b)), a, b(), None, rab_total), xao_def_law(cdr_cons, None, a(b), tail(cons(a, b)), b, a(), None, rab_total))

# Return true if an operator supports constant folding in the e-graph and proof verifier: fixnum ops only, since the
# compiler types generic + - * results as `any` and a folded i64 literal could expose a static type error.
def xao_const_fold_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("fx+")):
        return True
    elif al_equal(__xar_case_k, sym("fx-")):
        return True
    elif al_equal(__xar_case_k, sym("fx*")):
        return True
    else:
        return None

# Folding to a boxed literal can change identity through constant pooling.
def xao_fold_fixnum_result(r):
    if al_truthy(xao_fixnum_fits(r)):
        return cons(True, r)
    else:
        return cons(None, None)

# Evaluate a binary fixnum-op constant fold when both operands are integers and the result fits in a tagged fixnum
# (generic + - * never fold: see xao-const-fold-op-p).
def xao_eval_const_fold(op, a, b):
    if (not (al_truthy(xao_int_lit_p(a)) and al_truthy(xao_int_lit_p(b)))):
        return cons(None, None)
    else:
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("fx+")):
            return xao_fold_fx_bin(_plus_, a, b)
        elif al_equal(__xar_case_k, sym("fx-")):
            return xao_fold_fx_bin(_, a, b)
        elif al_equal(__xar_case_k, sym("fx*")):
            return xao_fold_fx_bin(_star_, a, b)
        else:
            return cons(None, None)

# Generic + - * fold for the root exception and proof emission only (the compiler types generic arithmetic as `any`,
# so a folded fixnum literal is safe only where the declared return type is i64).
def xao_eval_generic_fold(op, a, b):
    if (not (al_truthy(xao_int_lit_p(a)) and al_truthy(xao_int_lit_p(b)))):
        return cons(None, None)
    else:
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("+")):
            return xao_fold_fixnum_result((a + b))
        elif al_equal(__xar_case_k, sym("-")):
            return xao_fold_fixnum_result((a - b))
        elif al_equal(__xar_case_k, sym("*")):
            return xao_fold_fixnum_result((a * b))
        else:
            return cons(None, None)

# Match a list of compiled patterns pointwise against a list of S-expression arguments.
def xao_match_sexp_list(pats, exprs, env):
    if ((pats is None) and (exprs is None)):
        return cons(True, env)
    elif ((pats is None) or (exprs is None)):
        return None
    else:
        r1 = xao_match_sexp(head(pats), head(exprs), env)
        if (r1 is None):
            return None
        else:
            return xao_match_sexp_list(tail(pats), tail(exprs), tail(r1))

# Match a compiled law pattern against a concrete S-expression for zero-trust proof step verification.
def xao_match_sexp(pat, expr, env):
    tag = head(pat)
    if al_eq(tag, sym("pvar")):
        v = tail(pat)
        if (v in env):
            if al_equal(env.get(v), expr):
                return cons(True, env)
            else:
                return None
        else:
            return cons(True, map_put(env, v, expr))
    elif al_eq(tag, sym("plit")):
        if al_equal(tail(pat), expr):
            return cons(True, env)
        else:
            return None
    elif al_eq(tag, sym("papp")):
        if (pairp(expr) and
            symbolp(head(expr)) and
            al_eq(head(expr), nth(1, pat)) and
            al_truthy(xao_proper_list_p(tail(expr)))):
            return xao_match_sexp_list(nth(2, pat), tail(expr), env)
        else:
            return None
    else:
        return None

# Instantiate a list of compiled argument patterns under a matched substitution environment.
def xao_subst_sexp_list(pats, env, acc):
    if (pats is None):
        return cons(True, reverse(acc))
    else:
        return xao_let_ok(
            (v(xao_subst_sexp(head(pats), env)))(),
            xao_subst_sexp_list(tail(pats), env, cons(v, acc))
        )

# Instantiate a compiled RHS pattern under a matched substitution environment to check a proof step.
def xao_subst_sexp(pat, env):
    tag = head(pat)
    if al_eq(tag, sym("pvar")):
        v = tail(pat)
        if (v in env):
            return cons(True, env.get(v))
        else:
            return cons(None, None)
    elif al_eq(tag, sym("plit")):
        return cons(True, tail(pat))
    elif al_eq(tag, sym("papp")):
        return xao_let_ok(
            (args(xao_subst_sexp_list(nth(2, pat), env, None)))(),
            cons(True, cons(nth(1, pat), args))
        )
    else:
        return cons(None, None)

# Return true if an expression is an exact integer literal (excluding f64 floats).
def xao_int_lit_p(expr):
    return (numberp(expr) and al_bool((not f64p(expr))))

# Return true if a variable is statically known to hold a 61-bit fixnum.
def xao_var_is_fix_p(s: str, int_vars: XaoSymAnyMap) -> bool:
    k = al_map_get_or(int_vars, s, None)
    return (al_eq(k, sym("fix")) or al_eq(k, True))

# Return true if a variable is statically known to hold an exact integer (fixnum, BigInt, or a declared `int`).
def xao_var_is_int_p(s: str, int_vars: XaoSymAnyMap) -> bool:
    k = al_map_get_or(int_vars, s, None)
    return (
        al_eq(k, sym("int")) or
        (al_eq(k, sym("fix")) or (al_eq(k, sym("exact-int")) or al_eq(k, True)))
    )

# Return true if a symbol carries a fail-closed `int`/`num` fact: a binder of declared static type `int` or `num`,
# or the name of a callee or field accessor whose declared result type is one of them. An exact integer carries no
# fix61 range and a `num` may be a float, so no fixnum-only rewrite may observe either.
def xao_var_is_nonfix_typed_p(s: str, int_vars: XaoSymAnyMap) -> bool:
    k = al_map_get_or(int_vars, s, None)
    return (
        al_eq(k, sym("exact-int")) or
        (al_eq(k, sym("num")) or (al_eq(k, sym("ret-exact-int")) or al_eq(k, sym("ret-num"))))
    )

# Return true if a symbol carries a `num` fact, as a binder of declared type `num` or as the name of a callee or
# field accessor whose declared result type is `num`.
def xao_var_is_num_typed_p(s: str, int_vars: XaoSymAnyMap) -> bool:
    k = al_map_get_or(int_vars, s, None)
    return (al_eq(k, sym("num")) or al_eq(k, sym("ret-num")))

# Return true if a variable is statically known to hold a proper list.
def xao_var_is_list_p(s: str, int_vars: XaoSymAnyMap) -> bool:
    return xao_ivk_list_p(al_map_get_or(int_vars, s, None))

# Return the final element of a non-empty proper list.
def xao_last_elem[A](xs: list[A]) -> A:
    if (tail(xs) is None):
        return head(xs)
    else:
        return xao_last_elem(tail(xs))

# Return true if an operator is one of the 61-bit fixnum arithmetic or bitwise ops.
def xao_fix_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("fx+")):
        return True
    elif al_equal(__xar_case_k, sym("fx-")):
        return True
    elif al_equal(__xar_case_k, sym("fx*")):
        return True
    elif al_equal(__xar_case_k, sym("fxand")):
        return True
    elif al_equal(__xar_case_k, sym("fxor")):
        return True
    elif al_equal(__xar_case_k, sym("fxxor")):
        return True
    elif al_equal(__xar_case_k, sym("fxshl")):
        return True
    elif al_equal(__xar_case_k, sym("fxshr")):
        return True
    else:
        return None

# Return true if a unary operator always returns an integer when it does not trap.
def xao_int_ret1_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("len")):
        return True
    elif al_equal(__xar_case_k, sym("length")):
        return True
    elif al_equal(__xar_case_k, sym("string-length")):
        return True
    elif al_equal(__xar_case_k, sym("vec-len")):
        return True
    elif al_equal(__xar_case_k, sym("map-len")):
        return True
    elif al_equal(__xar_case_k, sym("char-code")):
        return True
    else:
        return None

# Verify that every argument expression produces an exact integer result.
def xao_int_expr_list_p(args, shadow, int_vars):
    if (args is None):
        return True
    elif al_truthy(xao_int_result_p(head(args), shadow, int_vars)):
        return xao_int_expr_list_p(tail(args), shadow, int_vars)
    else:
        return None

# Conservatively prove that an expression evaluates to an exact integer whenever it does not trap.
def xao_int_result_p(expr, shadow, int_vars):
    if al_truthy(xao_int_lit_p(expr)):
        return True
    elif symbolp(expr):
        return xao_var_is_int_p(expr, int_vars)
    elif (pairp(expr) and symbolp(head(expr)) and al_truthy(xao_proper_list_p(expr))):
        op = head(expr)
        alen = xao_proper_list_len(tail(expr))
        if (op in shadow):
            return None
        elif al_truthy(xao_fix_op_p(op)):
            return (al_bool(al_num_eq(alen, 2)) or (al_eq(op, sym("fx-")) and al_bool(al_num_eq(alen, 1))))
        elif al_truthy(xao_int_ret1_op_p(op)):
            return al_bool(al_num_eq(alen, 1))
        elif (al_eq(op, sym("+")) or al_eq(op, sym("-")) or al_eq(op, sym("*"))):
            return (
                xao_int_expr_list_p(tail(expr), shadow, int_vars)
                if (al_num_eq(alen, 2) or (al_eq(op, sym("-")) and al_num_eq(alen, 1)))
                else None
            )
        else:
            return None
    else:
        return None

# Conservatively prove that an expression evaluates to a 61-bit fixnum (safe for eq identity preservation).
def xao_fix_result_p(expr, shadow, int_vars):
    if al_truthy(xao_int_lit_p(expr)):
        return xao_fixnum_fits(expr)
    elif symbolp(expr):
        return xao_var_is_fix_p(expr, int_vars)
    elif (pairp(expr) and symbolp(head(expr)) and al_truthy(xao_proper_list_p(expr))):
        op = head(expr)
        alen = xao_proper_list_len(tail(expr))
        return (
            (
                (al_bool(al_num_eq(alen, 2)) or (al_eq(op, sym("fx-")) and al_bool(al_num_eq(alen, 1))))
                if al_truthy(xao_fix_op_p(op))
                else None
            )
            if (not (op in shadow))
            else None
        )
    else:
        return None

# Verify that every expression in a list is both total (trap-free) and produces a 61-bit fixnum.
def xao_total_fix_list_p(args, shadow, int_vars):
    if (args is None):
        return True
    elif al_truthy(xao_total_fix_p(head(args), shadow, int_vars)):
        return xao_total_fix_list_p(tail(args), shadow, int_vars)
    else:
        return None

# Prove that an expression evaluates without trapping to a 61-bit fixnum.
def xao_total_fix_p(expr, shadow, int_vars):
    if al_truthy(xao_int_lit_p(expr)):
        return xao_fixnum_fits(expr)
    elif symbolp(expr):
        return xao_var_is_fix_p(expr, int_vars)
    elif (pairp(expr) and symbolp(head(expr)) and al_truthy(xao_proper_list_p(expr))):
        op = head(expr)
        args = tail(expr)
        if ((op in shadow) or (not al_truthy(xao_fix_op_p(op)))):
            return None
        else:
            alen = xao_proper_list_len(args)
            return (
                xao_total_fix_list_p(args, shadow, int_vars)
                if (al_num_eq(alen, 2) or (al_eq(op, sym("fx-")) and al_num_eq(alen, 1)))
                else None
            )
    else:
        return None

# Verify that every expression in a list is both total (trap-free) and produces an exact integer.
def xao_total_int_list_p(args, shadow, int_vars):
    if (args is None):
        return True
    elif al_truthy(xao_total_int_p(head(args), shadow, int_vars)):
        return xao_total_int_list_p(tail(args), shadow, int_vars)
    else:
        return None

# Prove that an expression evaluates without trapping to an exact integer.
def xao_total_int_p(expr, shadow, int_vars):
    if al_truthy(xao_int_lit_p(expr)):
        return True
    elif symbolp(expr):
        return xao_var_is_int_p(expr, int_vars)
    elif (pairp(expr) and symbolp(head(expr)) and al_truthy(xao_proper_list_p(expr))):
        op = head(expr)
        args = tail(expr)
        if (op in shadow):
            return None
        elif (al_eq(op, sym("+")) or al_eq(op, sym("-")) or al_eq(op, sym("*"))):
            alen = xao_proper_list_len(args)
            return (
                xao_total_int_list_p(args, shadow, int_vars)
                if (al_num_eq(alen, 2) or (al_eq(op, sym("-")) and al_num_eq(alen, 1)))
                else None
            )
        elif al_truthy(xao_fix_op_p(op)):
            alen = xao_proper_list_len(args)
            return (
                xao_total_fix_list_p(args, shadow, int_vars)
                if (al_num_eq(alen, 2) or (al_eq(op, sym("fx-")) and al_num_eq(alen, 1)))
                else None
            )
        else:
            return None
    else:
        return None

# Conservatively prove that an expression produces a proper list whenever it does not trap.
def xao_list_result_p(expr, shadow, int_vars):
    if (expr is None):
        return al_bool((not (sym("__xa_nil_sym") in shadow)))
    elif symbolp(expr):
        return xao_var_is_list_p(expr, int_vars)
    elif (pairp(expr) and symbolp(head(expr)) and al_truthy(xao_proper_list_p(expr))):
        op = head(expr)
        if al_eq(op, sym("quote")):
            return (xao_proper_list_p(head(tail(expr))) if al_truthy(xao_list_len_eq(expr, 2)) else None)
        elif (op in shadow):
            return None
        elif al_eq(op, sym("list")):
            return True
        elif al_eq(op, sym("reverse")):
            return xao_list_len_eq(tail(expr), 1)
        elif al_eq(op, sym("cons")):
            return (
                xao_list_result_p(nth(2, expr), shadow, int_vars)
                if al_truthy(xao_list_len_eq(tail(expr), 2))
                else None
            )
        elif al_eq(op, sym("append")):
            args = tail(expr)
            if (args is None):
                return True
            else:
                return xao_list_result_p(xao_last_elem(args), shadow, int_vars)
        else:
            return None
    else:
        return None

# Return true if a unary type/boolean predicate never traps on any Alien value.
def xao_total_pred1_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("not")):
        return True
    elif al_equal(__xar_case_k, sym("null")):
        return True
    elif al_equal(__xar_case_k, sym("pairp")):
        return True
    elif al_equal(__xar_case_k, sym("numberp")):
        return True
    elif al_equal(__xar_case_k, sym("stringp")):
        return True
    elif al_equal(__xar_case_k, sym("symbolp")):
        return True
    elif al_equal(__xar_case_k, sym("vecp")):
        return True
    elif al_equal(__xar_case_k, sym("mapp")):
        return True
    elif al_equal(__xar_case_k, sym("pidp")):
        return True
    elif al_equal(__xar_case_k, sym("f64p")):
        return True
    elif al_equal(__xar_case_k, sym("f32-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("f64-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("i32-vecp")):
        return True
    elif al_equal(__xar_case_k, sym("u8-vecp")):
        return True
    else:
        return None

# Return true if an operator is a binary exact-integer comparison (<, >, <=, >=, =).
def xao_total_cmp_int_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("<")):
        return True
    elif al_equal(__xar_case_k, sym(">")):
        return True
    elif al_equal(__xar_case_k, sym("<=")):
        return True
    elif al_equal(__xar_case_k, sym(">=")):
        return True
    elif al_equal(__xar_case_k, sym("=")):
        return True
    else:
        return None

# Return true if an operator is a binary fixnum comparison (fx<, fx>, fx<=, fx>=, fx=).
def xao_total_cmp_fix_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("fx<")):
        return True
    elif al_equal(__xar_case_k, sym("fx>")):
        return True
    elif al_equal(__xar_case_k, sym("fx<=")):
        return True
    elif al_equal(__xar_case_k, sym("fx>=")):
        return True
    elif al_equal(__xar_case_k, sym("fx=")):
        return True
    else:
        return None

# Verify that every expression in a list is guaranteed not to trap under type/effect context `tctx`.
def xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx):
    if (args is None):
        return True
    elif al_truthy(xao_total_expr_ctx_p(head(args), shadow, int_vars, tctx)):
        return xao_total_expr_list_ctx_p(tail(args), shadow, int_vars, tctx)
    else:
        return None

# Conservatively prove that an expression terminates without trapping and references only in-scope variables under `tctx`.
def xao_total_expr_ctx_p(expr, shadow, int_vars, tctx):
    if (not pairp(expr)):
        if (symbolp(expr) and (not al_eq(expr, True)) and (not (expr is None))):
            ivk = al_map_get_or(int_vars, expr, None)
            return (
                al_eq(al_map_get_or(shadow, expr, None), True) or
                (al_bool((not (ivk is None))) and al_bool((not al_truthy(xao_ivk_non_int_p(ivk)))))
            )
        else:
            return True
    elif (not (symbolp(head(expr)) and al_truthy(xao_proper_list_p(expr)))):
        return None
    else:
        op = head(expr)
        args = tail(expr)
        if al_eq(op, sym("quote")):
            return xao_list_len_eq(args, 1)
        elif al_eq(op, sym("if")):
            alen = xao_proper_list_len(args)
            return (
                xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx)
                if (al_num_eq(alen, 2) or al_num_eq(alen, 3))
                else None
            )
        elif (al_eq(op, sym("and")) or al_eq(op, sym("or")) or al_eq(op, sym("progn"))):
            return xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx)
        elif (op in shadow):
            return None
        else:
            alen = xao_proper_list_len(args)
            if al_truthy(xao_total_pred1_op_p(op)):
                return (xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx) if al_num_eq(alen, 1) else None)
            elif (al_eq(op, sym("eq")) or al_eq(op, sym("cons")) or al_eq(op, sym("append"))):
                return (xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx) if al_num_eq(alen, 2) else None)
            elif al_eq(op, sym("reverse")):
                return (xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx) if al_num_eq(alen, 1) else None)
            elif (al_eq(op, sym("list")) or al_eq(op, sym("vec"))):
                return xao_total_expr_list_ctx_p(args, shadow, int_vars, tctx)
            elif (al_eq(op, sym("+")) or al_eq(op, sym("-")) or al_eq(op, sym("*"))):
                return (
                    xao_total_int_list_p(args, shadow, int_vars)
                    if (al_num_eq(alen, 2) or (al_eq(op, sym("-")) and al_num_eq(alen, 1)))
                    else None
                )
            elif al_truthy(xao_total_cmp_int_op_p(op)):
                return (xao_total_int_list_p(args, shadow, int_vars) if al_num_eq(alen, 2) else None)
            elif al_truthy(xao_fix_op_p(op)):
                return (
                    xao_total_fix_list_p(args, shadow, int_vars)
                    if (al_num_eq(alen, 2) or (al_eq(op, sym("fx-")) and al_num_eq(alen, 1)))
                    else None
                )
            elif al_truthy(xao_total_cmp_fix_op_p(op)):
                return (xao_total_fix_list_p(args, shadow, int_vars) if al_num_eq(alen, 2) else None)
            else:
                return None

# Conservatively prove that an expression terminates without trapping and references only in-scope variables (default empty type context).
def xao_total_expr_p(expr, shadow, int_vars):
    return xao_total_expr_ctx_p(expr, shadow, int_vars, None)

# Dispatch a law's type/totality guard kind under type/effect context `tctx`.
def xao_expr_satisfies_req_ctx_p(e, kind, shadow, int_vars, tctx):
    if al_eq(kind, sym("int")):
        return xao_int_result_p(e, shadow, int_vars)
    elif al_eq(kind, sym("fix")):
        return xao_fix_result_p(e, shadow, int_vars)
    elif al_eq(kind, sym("total-int")):
        return xao_total_int_p(e, shadow, int_vars)
    elif al_eq(kind, sym("total-fix")):
        return xao_total_fix_p(e, shadow, int_vars)
    elif al_eq(kind, sym("list")):
        return xao_list_result_p(e, shadow, int_vars)
    elif al_eq(kind, sym("total")):
        return xao_total_expr_ctx_p(e, shadow, int_vars, tctx)
    else:
        return None

# Dispatch a law's type/totality guard kind (int, fix, total-int, total-fix, list, total) on an expression.
def xao_expr_satisfies_req_p(e, kind, shadow, int_vars):
    return xao_expr_satisfies_req_ctx_p(e, kind, shadow, int_vars, None)

# Return true if any pattern in a list references a lexically shadowed operator or literal symbol.
def xao_pat_uses_shadow_list_p(pats, shadow):
    if (pats is None):
        return None
    elif al_truthy(xao_pat_uses_shadow_p(head(pats), shadow)):
        return True
    else:
        return xao_pat_uses_shadow_list_p(tail(pats), shadow)

# Check whether a compiled law pattern mentions any shadowed operator, t, or nil binding.
def xao_pat_uses_shadow_p(pat, shadow):
    if ((shadow is None) or al_num_eq(al_len(shadow), 0)):
        return None
    else:
        tag = head(pat)
        if al_eq(tag, sym("papp")):
            return (True if (nth(1, pat) in shadow) else xao_pat_uses_shadow_list_p(nth(2, pat), shadow))
        elif al_eq(tag, sym("plit")):
            v = tail(pat)
            if (v is None):
                return al_bool((sym("__xa_nil_sym") in shadow))
            elif symbolp(v):
                return al_bool((v in shadow))
            else:
                return None
        else:
            return None

# Verify that every matched variable requiring purity bound a pure expression under type/effect context `tctx`.
def xao_check_env_pure_ctx(pvars, env, impure_fns, shadow, tctx):
    if (pvars is None):
        return True
    else:
        v = head(pvars)
        if (not (v in env)):
            return None
        elif al_truthy(xao_pure_expr_sh_ctx_p(env.get(v), shadow, impure_fns, tctx)):
            return xao_check_env_pure_ctx(tail(pvars), env, impure_fns, shadow, tctx)
        else:
            return None

# Verify that every matched variable requiring purity bound a pure expression.
def xao_check_env_pure(pvars, env, impure_fns, shadow):
    return xao_check_env_pure_ctx(pvars, env, impure_fns, shadow, None)

# Verify that every matched variable satisfies its law's type and totality guard requirements under `tctx`.
def xao_check_env_reqs_ctx(reqs, env, shadow, int_vars, tctx):
    if (reqs is None):
        return True
    else:
        rq = head(reqs)
        v = head(rq)
        kind = tail(rq)
        if (not (v in env)):
            return None
        elif al_truthy(xao_expr_satisfies_req_ctx_p(env.get(v), kind, shadow, int_vars, tctx)):
            return xao_check_env_reqs_ctx(tail(reqs), env, shadow, int_vars, tctx)
        else:
            return None

# Verify that every matched variable satisfies its law's type and totality guard requirements.
def xao_check_env_reqs(reqs, env, shadow, int_vars):
    return xao_check_env_reqs_ctx(reqs, env, shadow, int_vars, None)

# Built-in laws whose result is statically narrower than the redex: the compiler types and/or forms, car/cdr of a
# cons, (append nil x) and generic + - * results as `any`, while the result is a typed variable or literal, so the
# rewrite could expose a static type error in typed or dead code.
def xao_type_narrowing_law_p(rname) -> bool:
    return (
        al_eq(rname, sym("and-true")) or
        (
            al_eq(rname, sym("and-false")) or
            (
                al_eq(rname, sym("or-false")) or
                (
                    al_eq(rname, sym("or-true")) or
                    (
                        al_eq(rname, sym("append-nil-l")) or
                        (
                            al_eq(rname, sym("car-cons")) or
                            (
                                al_eq(rname, sym("cdr-cons")) or
                                (
                                    al_eq(rname, sym("add-zero-r")) or
                                    (
                                        al_eq(rname, sym("add-zero-l")) or
                                        (
                                            al_eq(rname, sym("sub-zero-r")) or
                                            (
                                                al_eq(rname, sym("sub-self")) or
                                                (
                                                    al_eq(rname, sym("mul-one-r")) or
                                                    (
                                                        al_eq(rname, sym("mul-one-l")) or
                                                        (
                                                            al_eq(rname, sym("mul-zero-r")) or
                                                            (
                                                                al_eq(rname, sym("mul-zero-l")) or
                                                                (al_eq(rname, sym("add-sub-cancel")) or al_eq(rname, sym("sub-add-cancel")))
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

# Static class the compiler certainly gives an if branch: fixnum literals, fixnum-kind variables (i64/int/fixnum
# parameters, fixnum lets) and fixnum/length ops are i64, other literals have their own class; nil means unknown.
def xao_branch_class(e, shadow, int_vars: XaoSymAnyMap):
    if al_truthy(xao_int_lit_p(e)):
        if al_truthy(xao_fixnum_fits(e)):
            return sym("i64")
        else:
            return sym("bigint")
    elif symbolp(e):
        if al_eq(al_map_get_or(int_vars, e, None), sym("fix")):
            return sym("i64")
        else:
            return None
    elif numberp(e):
        return sym("f64")
    elif stringp(e):
        return sym("str")
    elif al_truthy(xao_fl_form_p(e)):
        return sym("f64")
    elif (not (pairp(e) and symbolp(head(e)) and al_truthy(xao_proper_list_p(e)))):
        return None
    elif al_eq(head(e), sym("quote")):
        if (al_truthy(xao_list_len_eq(e, 2)) and symbolp(head(tail(e))) and (not (head(tail(e)) is None))):
            return sym("sym")
        else:
            return None
    elif (head(e) in shadow):
        return None
    elif al_truthy(xao_fix_op_p(head(e))):
        if (al_truthy(xao_list_len_eq(e, 3)) or
            (al_eq(head(e), sym("fx-")) and al_truthy(xao_list_len_eq(e, 2)))):
            return sym("i64")
        else:
            return None
    elif al_truthy(xao_int_ret1_op_p(head(e))):
        if al_truthy(xao_list_len_eq(e, 2)):
            return sym("i64")
        else:
            return None
    else:
        return None

# An if-true/if-false rewrite keeps the static type only when both branches are equal or share a certain class
# (the compiler types (if t a b) as the join of both branches, `any` when they differ).
def xao_if_branches_same_class_p(a, b, shadow, int_vars: XaoSymAnyMap) -> bool:
    return (
        True
        if al_equal(a, b)
        else (
            lambda ca:
                (al_bool((not (ca is None))) and al_eq(ca, xao_branch_class(b, shadow, int_vars)))
        )(xao_branch_class(a, shadow, int_vars))
    )

# Literal, quoted symbol or fixnum variable: statically valid and bound, so dropping it never hides an unbound name
# or a bad call that made the original fail to compile.
def xao_trivial_term_p(e, shadow, int_vars: XaoSymAnyMap) -> bool:
    return (
        (True if (not pairp(e)) else al_or(xao_fl_form_p(e), lambda: al_eq(head(e), sym("quote"))))
        if (not (xao_branch_class(e, shadow, int_vars) is None))
        else None
    )

# if-true/if-false: the kept and dropped branches must share a certain class (the compiler joins them) and the dropped
# branch must be trivial, or both branches equal.
def xao_if_drop_ok_p(kept, dropped, shadow, int_vars: XaoSymAnyMap) -> bool:
    return (
        True
        if al_equal(kept, dropped)
        else (
            xao_if_branches_same_class_p(kept, dropped, shadow, int_vars)
            if al_truthy(xao_trivial_term_p(dropped, shadow, int_vars))
            else None
        )
    )

# Root exception: at the root of a def body declaring a plain return type of class k, a narrowing rewrite whose result
# certainly has class k passes the return check, and callers only see the declaration; car/cdr-cons drop trivially.
def xao_root_narrow_ok_p(rname, env, res, shadow, int_vars: XaoSymAnyMap, k) -> bool:
    return (
        (
            ((xao_trivial_term_p(env.get(sym("b")), shadow, int_vars) if (sym("b") in env) else None) if al_eq(rname, sym("car-cons")) else ((xao_trivial_term_p(env.get(sym("a")), shadow, int_vars) if (sym("a") in env) else None) if al_eq(rname, sym("cdr-cons")) else True))
            if al_eq(xao_branch_class(res, shadow, int_vars), k)
            else None
        )
        if (not (k is None))
        else None
    )

# Return true if a built-in rewrite law is an i64/integer-specific algebraic rule.
def xao_i64_law_p(rname) -> bool:
    return (
        al_eq(rname, sym("fxmul-2-r")) or
        (
            al_eq(rname, sym("fxmul-4-r")) or
            (
                al_eq(rname, sym("fxmul-8-r")) or
                (
                    al_eq(rname, sym("fxmul-2-l")) or
                    (
                        al_eq(rname, sym("fxmul-4-l")) or
                        (
                            al_eq(rname, sym("fxmul-8-l")) or
                            (
                                al_eq(rname, sym("fxadd-zero-r")) or
                                (
                                    al_eq(rname, sym("fxadd-zero-l")) or
                                    (
                                        al_eq(rname, sym("fxsub-zero-r")) or
                                        (
                                            al_eq(rname, sym("fxsub-self")) or
                                            (
                                                al_eq(rname, sym("fxadd-sub-cancel")) or
                                                (
                                                    al_eq(rname, sym("fxsub-add-cancel")) or
                                                    (
                                                        al_eq(rname, sym("fxmul-one-r")) or
                                                        (
                                                            al_eq(rname, sym("fxmul-one-l")) or
                                                            (
                                                                al_eq(rname, sym("fxmul-zero-r")) or
                                                                (
                                                                    al_eq(rname, sym("fxmul-zero-l")) or
                                                                    (
                                                                        al_eq(rname, sym("fxand-zero-r")) or
                                                                        (
                                                                            al_eq(rname, sym("fxand-zero-l")) or
                                                                            (
                                                                                al_eq(rname, sym("fxor-zero-r")) or
                                                                                (
                                                                                    al_eq(rname, sym("fxor-zero-l")) or
                                                                                    (
                                                                                        al_eq(rname, sym("fxxor-zero-r")) or
                                                                                        (
                                                                                            al_eq(rname, sym("fxxor-zero-l")) or
                                                                                            (
                                                                                                al_eq(rname, sym("fxxor-self")) or
                                                                                                (
                                                                                                    al_eq(rname, sym("fxshl-zero")) or
                                                                                                    (
                                                                                                        al_eq(rname, sym("fxshr-zero")) or
                                                                                                        (
                                                                                                            al_eq(rname, sym("fxadd-comm")) or
                                                                                                            (
                                                                                                                al_eq(rname, sym("fxadd-assoc")) or
                                                                                                                (
                                                                                                                    al_eq(rname, sym("fxmul-comm")) or
                                                                                                                    (
                                                                                                                        al_eq(rname, sym("fxmul-distrib")) or
                                                                                                                        (
                                                                                                                            al_eq(rname, sym("add-zero-r")) or
                                                                                                                            (
                                                                                                                                al_eq(rname, sym("add-zero-l")) or
                                                                                                                                (
                                                                                                                                    al_eq(rname, sym("sub-zero-r")) or
                                                                                                                                    (
                                                                                                                                        al_eq(rname, sym("sub-self")) or
                                                                                                                                        (
                                                                                                                                            al_eq(rname, sym("mul-one-r")) or
                                                                                                                                            (
                                                                                                                                                al_eq(rname, sym("mul-one-l")) or
                                                                                                                                                (
                                                                                                                                                    al_eq(rname, sym("mul-zero-r")) or
                                                                                                                                                    (
                                                                                                                                                        al_eq(rname, sym("mul-zero-l")) or
                                                                                                                                                        (
                                                                                                                                                            al_eq(rname, sym("add-sub-cancel")) or
                                                                                                                                                            (
                                                                                                                                                                al_eq(rname, sym("sub-add-cancel")) or
                                                                                                                                                                (
                                                                                                                                                                    al_eq(rname, sym("add-comm")) or
                                                                                                                                                                    (
                                                                                                                                                                        al_eq(rname, sym("add-assoc")) or
                                                                                                                                                                        (al_eq(rname, sym("mul-comm")) or al_eq(rname, sym("mul-distrib")))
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

# Built-in laws that stay sound on a value whose declared static type is exact `int`: the exact ring rewrites over
# Z and the structural, type-agnostic ones. Every other rewrite, the fixnum-only `fx` family and all custom laws
# included, fails closed on an `int` or `num` operand instead of assuming 61-bit wrap-or-trap semantics.
def xao_exact_int_safe_law_p(rname) -> bool:
    return (
        al_eq(rname, sym("add-comm")) or
        (
            al_eq(rname, sym("add-assoc")) or
            (
                al_eq(rname, sym("mul-comm")) or
                (
                    al_eq(rname, sym("mul-distrib")) or
                    (
                        al_eq(rname, sym("add-zero-r")) or
                        (
                            al_eq(rname, sym("add-zero-l")) or
                            (
                                al_eq(rname, sym("sub-zero-r")) or
                                (
                                    al_eq(rname, sym("sub-self")) or
                                    (
                                        al_eq(rname, sym("mul-one-r")) or
                                        (
                                            al_eq(rname, sym("mul-one-l")) or
                                            (
                                                al_eq(rname, sym("mul-zero-r")) or
                                                (
                                                    al_eq(rname, sym("mul-zero-l")) or
                                                    (
                                                        al_eq(rname, sym("add-sub-cancel")) or
                                                        (
                                                            al_eq(rname, sym("sub-add-cancel")) or
                                                            (
                                                                al_eq(rname, sym("if-true")) or
                                                                (
                                                                    al_eq(rname, sym("if-false")) or
                                                                    (
                                                                        al_eq(rname, sym("if-same")) or
                                                                        (
                                                                            al_eq(rname, sym("and-true")) or
                                                                            (
                                                                                al_eq(rname, sym("and-false")) or
                                                                                (
                                                                                    al_eq(rname, sym("or-false")) or
                                                                                    (
                                                                                        al_eq(rname, sym("or-true")) or
                                                                                        (
                                                                                            al_eq(rname, sym("append-nil-l")) or
                                                                                            (al_eq(rname, sym("car-cons")) or al_eq(rname, sym("cdr-cons")))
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
                            )
                        )
                    )
                )
            )
        )
    )

# Unwrap nested `#(ty-in inner-ty inner-al)` scope wrappers so a substituted type argument resolves in its defining alias map.
# local
def xao_unwrap_ty_env(ty, al):
    if (vecp(ty) and al_num_eq(al_len(ty), 3) and al_eq(al_at(ty, 0), sym("ty-in"))):
        return xao_unwrap_ty_env(al_at(ty, 1), al_at(ty, 2))
    else:
        return (ty, al)

# Bind every type parameter of a generic ADT/struct declaration to an opaque `#(ty-unknown)` sentinel so
# declaration type parameters shadow same-named aliases and never trust unchecked generic type arguments.
# local
def xao_bind_ty_unknown(tparams, acc):
    if (tparams is None):
        return acc
    else:
        return xao_bind_ty_unknown(tail(tparams), map_put(acc, head(tparams), [sym("ty-unknown")]))

# Bind generic type parameter names to `(vec 'ty-in arg-ty arg-al)` entries for positional instantiation.
# local
def xao_bind_ty_subst(tparams, args, arg_al, acc):
    if ((tparams is None) or (args is None)):
        return acc
    else:
        return xao_bind_ty_subst(tail(tparams), tail(args), arg_al, map_put(acc, head(tparams), [sym("ty-in"), head(args), arg_al]))

# Map `xao-subst-ty-vars` over a list of type argument expressions.
# local
def xao_subst_ty_list(xs, subst, depth: int, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xao_subst_ty_list(tail(xs), subst, depth, cons(xao_subst_ty_vars(head(xs), subst, depth), acc))

# Substitute generic type parameters in a field or alias body type expression, preserving each argument's defining alias scope.
# local
def xao_subst_ty_vars(ty, subst, depth: int):
    if ((subst is None) or (depth >= 24)):
        return ty
    elif (vecp(ty) and
        (al_len(ty) >= 1) and
        (al_eq(al_at(ty, 0), sym("ty-in")) or al_eq(al_at(ty, 0), sym("ty-unknown")))):
        return ty
    else:
        base = xao_decl_type_base(ty, 0)
        if al_truthy(xao_non_nil_sym_p(base)):
            s = string_downcase(str(base))
            if (s in subst):
                return subst.get(s)
            else:
                return base
        elif (pairp(base) and al_truthy(xao_proper_list_p(base))):
            if al_eq(head(base), sym("quote")):
                return base
            else:
                return cons(head(base), xao_subst_ty_list(tail(base), subst, al_wrap((depth + 1)), None))
        else:
            return base

# Resolve a type expression through `#(ty-in ...)` wrappers, Wave-T12 refinements, and `(type ...)` aliases (plain and generic)
# until reaching a non-alias head, returning `(values resolved-ty resolved-al)` or `(values nil al)` on cycle/overflow.
# local
def xao_resolve_type_head(ty, al, visiting, depth: int):
    ty1, al1 = xao_unwrap_ty_env(ty, al)
    base = xao_decl_type_base(ty1, 0)
    if (depth >= 24):
        return (None, al1)
    elif al_truthy(xao_non_nil_sym_p(base)):
        s = string_downcase(str(base))
        if ((not (al1 is None)) and (not (s in visiting)) and (s in al1)):
            entry = al1.get(s)
            if (vecp(entry) and al_eq(al_at(entry, 0), sym("alias")) and (al_at(entry, 1) is None)):
                eal = (al_at(entry, 3) if ((al_len(entry) > 3) and (not (al_at(entry, 3) is None))) else al1)
                return xao_resolve_type_head(al_at(entry, 2), eal, map_put(visiting, s, True), al_wrap((depth + 1)))
            else:
                return (base, al1)
        else:
            return (base, al1)
    elif (pairp(base) and
        al_truthy(xao_proper_list_p(base)) and
        al_truthy(xao_non_nil_sym_p(head(base)))):
        hs = string_downcase(str(head(base)))
        args = tail(base)
        if ((not (al1 is None)) and (not (hs in visiting)) and (hs in al1)):
            entry = al1.get(hs)
            if (vecp(entry) and
                al_eq(al_at(entry, 0), sym("alias")) and
                (not (al_at(entry, 1) is None)) and
                al_num_eq(xao_proper_list_len(args), xao_proper_list_len(al_at(entry, 1)))):
                subst = xao_bind_ty_subst(al_at(entry, 1), args, al1, {})
                eal = (al_at(entry, 3) if ((al_len(entry) > 3) and (not (al_at(entry, 3) is None))) else al1)
                inst = xao_subst_ty_vars(al_at(entry, 2), subst, 0)
                return xao_resolve_type_head(inst, eal, map_put(visiting, hs, True), al_wrap((depth + 1)))
            else:
                return (base, al1)
        else:
            return (base, al1)
    else:
        return (base, al1)

# Return true if `ty` resolves through refinements and `(type ...)` aliases to the fixnum type `i64`/`fixnum`.
# local
def xao_type_is_i64_p(ty, al) -> bool:
    rty, _ral = xao_resolve_type_head(ty, al, {}, 0)
    return xao_i64_type_p(rty)

# True when 1..6 field types all resolve to `i64`: the compiler stores such a monomorphic struct's fields as raw 64-bit
# integers, so a field read may exceed the fix61 range and must be treated as an exact `int`.
def xao_raw_i64_ftys_p(ftys: list[Any], al) -> bool:
    n = xao_proper_list_len(ftys)
    return ((xao_all_i64_tys_p(ftys, al) if (n <= 6) else None) if (n >= 1) else None)

# True when every type in the list resolves to `i64`.
# local
def xao_all_i64_tys_p(ftys: list[Any], al) -> bool:
    if (ftys is None):
        return True
    elif al_truthy(xao_type_is_i64_p(head(ftys), al)):
        return xao_all_i64_tys_p(tail(ftys), al)
    else:
        return None

# One `int` type per field, the binder typing of a raw all-`i64` struct.
# local
def xao_int_ftys(ftys: list[Any], acc) -> list[Any]:
    if (ftys is None):
        return acc
    else:
        return xao_int_ftys(tail(ftys), cons(sym("int"), acc))

# Recognize built-in non-exact-int, non-num primitive and container type names that cannot hold a BigInt directly.
# local
def xao_known_non_num_prim_p(s: str) -> bool:
    return (
        True
        if al_equal(s, "str")
        else (
            True
            if al_equal(s, "string")
            else (
                True
                if al_equal(s, "bool")
                else (
                    True
                    if al_equal(s, "boolean")
                    else (
                        True
                        if al_equal(s, "sym")
                        else (
                            True
                            if al_equal(s, "symbol")
                            else (
                                True
                                if al_equal(s, "f64")
                                else (
                                    True
                                    if al_equal(s, "float")
                                    else (
                                        True
                                        if al_equal(s, "pid")
                                        else (
                                            True
                                            if al_equal(s, "slice")
                                            else (
                                                True
                                                if al_equal(s, "nil")
                                                else (
                                                    True
                                                    if al_equal(s, "fn")
                                                    else (
                                                        True
                                                        if al_equal(s, "function")
                                                        else (
                                                            True
                                                            if al_equal(s, "vec")
                                                            else (
                                                                True
                                                                if al_equal(s, "!vec")
                                                                else (
                                                                    True
                                                                    if al_equal(s, "list")
                                                                    else (
                                                                        True
                                                                        if al_equal(s, "pvec")
                                                                        else (
                                                                            True
                                                                            if al_equal(s, "map")
                                                                            else (
                                                                                True
                                                                                if al_equal(s, "!map")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(s, "pair")
                                                                                    else (
                                                                                        True
                                                                                        if al_equal(s, "tuple")
                                                                                        else (
                                                                                            True
                                                                                            if al_equal(s, "future")
                                                                                            else al_or(xao_typed_vec_ctor_p(s), lambda: xao_uniq_typed_vec_ctor_p(s))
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
                            )
                        )
                    )
                )
            )
        )
    )

# Scan members of an `(or ...)` union type for `int`/`num`/unknown taint, returning `'num`, `'exact-int`, or nil.
# local
def xao_union_taint_loop(ms, al, visiting, depth: int, has_exact: bool, has_other: bool):
    if (ms is None):
        if (not al_truthy(has_exact)):
            return None
        elif al_truthy(has_other):
            return sym("num")
        else:
            return sym("exact-int")
    else:
        m = head(ms)
        tk = xao_type_taint_kind(m, al, visiting, depth)
        if al_eq(tk, sym("num")):
            return sym("num")
        elif al_eq(tk, sym("exact-int")):
            return xao_union_taint_loop(tail(ms), al, visiting, depth, True, has_other)
        else:
            return xao_union_taint_loop(tail(ms), al, visiting, depth, has_exact, (has_other if al_truthy(has_other) else al_bool((not al_truthy(xao_type_is_i64_p(m, al))))))

# Classify a type expression for fail-closed match-binder taint: `'exact-int` for `int`/`integer`, `'num` for `num`/`number`,
# `any`, uninstantiated type params, or unknown/cyclic types, and nil only for proven fixnum or non-numeric types.
# local
def xao_type_taint_kind(ty, al, visiting, depth: int):
    ty1, al1 = xao_unwrap_ty_env(ty, al)
    base = xao_decl_type_base(ty1, 0)
    if (base is None):
        return None
    elif (depth >= 24):
        return sym("num")
    elif al_truthy(xao_non_nil_sym_p(base)):
        s = string_downcase(str(base))
        if al_truthy(xao_exact_int_type_p(base)):
            return sym("exact-int")
        elif al_truthy(xao_num_type_p(base)):
            return sym("num")
        elif al_truthy(xao_i64_type_p(base)):
            return None
        elif (al_equal(s, "any") or al_equal(s, "val")):
            return sym("num")
        elif al_truthy(xao_known_non_num_prim_p(s)):
            return None
        elif ((not (al1 is None)) and (s in al1)):
            if (s in visiting):
                return sym("num")
            else:
                entry = al1.get(s)
                if (vecp(entry) and al_eq(al_at(entry, 0), sym("alias")) and (al_at(entry, 1) is None)):
                    eal = (al_at(entry, 3) if ((al_len(entry) > 3) and (not (al_at(entry, 3) is None))) else al1)
                    return xao_type_taint_kind(al_at(entry, 2), eal, map_put(visiting, s, True), al_wrap((depth + 1)))
                elif (vecp(entry) and al_eq(al_at(entry, 0), sym("nominal"))):
                    return None
                else:
                    return sym("num")
        else:
            return sym("num")
    elif (pairp(base) and
        al_truthy(xao_proper_list_p(base)) and
        al_truthy(xao_non_nil_sym_p(head(base)))):
        hs = string_downcase(str(head(base)))
        args = tail(base)
        if al_equal(hs, "quote"):
            return None
        elif al_equal(hs, "?"):
            if (al_truthy(xao_list_len_eq(args, 1)) and
                (xao_type_taint_kind(head(args), al1, visiting, al_wrap((depth + 1))) is None)):
                return None
            else:
                return sym("num")
        elif al_equal(hs, "or"):
            if (args is None):
                return sym("num")
            else:
                return xao_union_taint_loop(args, al1, visiting, al_wrap((depth + 1)), None, None)
        elif al_truthy(xao_known_non_num_prim_p(hs)):
            return None
        elif ((not (al1 is None)) and (hs in al1)):
            if (hs in visiting):
                return sym("num")
            else:
                entry = al1.get(hs)
                if (vecp(entry) and
                    al_eq(al_at(entry, 0), sym("alias")) and
                    (not (al_at(entry, 1) is None)) and
                    al_num_eq(xao_proper_list_len(args), xao_proper_list_len(al_at(entry, 1)))):
                    subst = xao_bind_ty_subst(al_at(entry, 1), args, al1, {})
                    eal = (al_at(entry, 3) if ((al_len(entry) > 3) and (not (al_at(entry, 3) is None))) else al1)
                    inst = xao_subst_ty_vars(al_at(entry, 2), subst, 0)
                    return xao_type_taint_kind(inst, eal, map_put(visiting, hs, True), al_wrap((depth + 1)))
                elif (vecp(entry) and al_eq(al_at(entry, 0), sym("nominal"))):
                    return None
                else:
                    return sym("num")
        else:
            return sym("num")
    else:
        return sym("num")

# Infer the declared static type and its alias scope for a match scrutinee expression when known, else `(values nil aliases)`.
# local
def xao_expr_static_type(e, shadow, iv: XaoSymAnyMap, aliases):
    if al_truthy(xao_int_lit_p(e)):
        return ((sym("i64") if al_truthy(xao_fixnum_fits(e)) else sym("int")), aliases)
    elif symbolp(e):
        k = al_map_get_or(iv, e, None)
        if (al_eq(k, sym("fix")) or al_eq(k, True)):
            return (sym("i64"), aliases)
        elif al_eq(k, sym("exact-int")):
            return (sym("int"), aliases)
        elif al_eq(k, sym("num")):
            return (sym("num"), aliases)
        else:
            te = xao_ivk_type_env(k)
            if (not (te is None)):
                return (head(te), tail(te))
            else:
                return (None, aliases)
    elif (al_truthy(xao_fix_result_p(e, shadow, iv)) and
        (not al_truthy(xao_expr_has_nonfix_typed_p(e, iv)))):
        return (sym("i64"), aliases)
    else:
        return (None, aliases)

# Join two match-binder type-env entries for the same variable (across `or`-pattern alternatives or repeated binders),
# always preferring the stricter fail-closed taint.
# local
def xao_pat_join_iv_entry(old, new):
    if (old is None):
        return new
    elif (al_eq(old, sym("num")) or al_eq(new, sym("num"))):
        return sym("num")
    elif (al_eq(old, sym("exact-int")) or al_eq(new, sym("exact-int"))):
        if ((al_eq(old, sym("exact-int")) and (al_eq(new, sym("exact-int")) or al_eq(new, sym("clear")))) or
            (al_eq(new, sym("exact-int")) and (al_eq(old, sym("exact-int")) or al_eq(old, sym("clear"))))):
            return sym("exact-int")
        else:
            return sym("num")
    elif al_equal(old, new):
        return old
    else:
        return sym("non-int")

# Record a joined type-env entry for a pattern variable symbol in `acc`.
# local
def xao_pat_acc_put(acc, v: str, ent):
    return map_put(acc, v, xao_pat_join_iv_entry(al_map_get_or(acc, v, None), ent))

# Fail-closed helper marking every variable bound inside `pat` as `'num`.
# local
def xao_pat_taint_vars_loop(vs, acc):
    if (vs is None):
        return acc
    else:
        v = head(vs)
        return xao_pat_taint_vars_loop(tail(vs), (xao_pat_acc_put(acc, v, sym("num")) if symbolp(v) else acc))

# Mark every variable occurring in a subpattern as `'num` when constructor or arity resolution fails.
# local
def xao_pat_taint_all_vars(pat, acc):
    return xao_pat_taint_vars_loop(xao_collect_match_subpat_vars(pat, None), acc)

# Mark every variable occurring in a list of subpatterns as `'num`.
# local
def xao_pat_taint_all_list(pats, acc):
    if (pats is None):
        return acc
    else:
        return xao_pat_taint_all_list(tail(pats), xao_pat_taint_all_vars(head(pats), acc))

# Compute the type-env entry for a bare pattern variable `v` given its expected type, top-level flag, and scrutinee kind.
# local
def xao_pat_var_entry(exp_ty, exp_al, is_top: bool, scrut_k):
    if al_truthy(is_top):
        if (al_eq(scrut_k, sym("num")) or al_eq(scrut_k, sym("exact-int"))):
            if (exp_ty is None):
                return scrut_k
            else:
                tk = xao_type_taint_kind(exp_ty, exp_al, {}, 0)
                if al_eq(tk, sym("num")):
                    return sym("num")
                else:
                    return scrut_k
        elif (not (exp_ty is None)):
            tk = xao_type_taint_kind(exp_ty, exp_al, {}, 0)
            if (not (tk is None)):
                return tk
            elif al_truthy(xao_type_is_i64_p(exp_ty, exp_al)):
                if (scrut_k is None):
                    return sym("clear")
                else:
                    return sym("non-int")
            else:
                return xao_mk_non_int_iv(exp_ty, exp_al)
        else:
            if (scrut_k is None):
                return sym("clear")
            else:
                return scrut_k
    elif (exp_ty is None):
        return sym("num")
    else:
        tk = xao_type_taint_kind(exp_ty, exp_al, {}, 0)
        if (not (tk is None)):
            return tk
        elif al_truthy(xao_type_is_i64_p(exp_ty, exp_al)):
            return sym("non-int")
        else:
            return xao_mk_non_int_iv(exp_ty, exp_al)

# Walk every alternative of an `or`-pattern under the same expected type and join variable entries across branches.
# local
def xao_pat_walk_or(alts, exp_ty, exp_al, is_top: bool, scrut_k, ctors, aliases, acc):
    if (alts is None):
        return acc
    else:
        return xao_pat_walk_or(tail(alts), exp_ty, exp_al, is_top, scrut_k, ctors, aliases, xao_pat_walk(head(alts), exp_ty, exp_al, is_top, scrut_k, ctors, aliases, acc))

# Walk a list of subpatterns that all share one expected element type (for `list` and homogeneous `vec` patterns).
# local
def xao_pat_walk_homog(pats, elem_ty, elem_al, ctors, aliases, acc):
    if (pats is None):
        return acc
    else:
        return xao_pat_walk_homog(tail(pats), elem_ty, elem_al, ctors, aliases, xao_pat_walk(head(pats), elem_ty, elem_al, None, None, ctors, aliases, acc))

# Walk positional subpatterns against parallel field/tuple type expressions under `subst` and `field-al`.
# local
def xao_pat_walk_fields(pats, ftys, subst, field_al, ctors, aliases, acc):
    if (pats is None):
        return acc
    else:
        fty = (head(ftys) if (subst is None) else xao_subst_ty_vars(head(ftys), subst, 0))
        return xao_pat_walk_fields(tail(pats), tail(ftys), subst, field_al, ctors, aliases, xao_pat_walk(head(pats), fty, field_al, None, None, ctors, aliases, acc))

# Walk a struct or ADT variant constructor pattern `(Ctor p1 ... pn)`: only concrete field types checked by the
# constructor at runtime can be fixnum-safe; declaration type parameters shadow aliases and map to `#(ty-unknown)`,
# and a raw all-`i64` struct binds every field as an exact `int` (its 64-bit slots exceed fix61).
# local
def xao_pat_walk_ctor(hn: str, args, ctors, aliases, acc):
    ci = (None if (ctors is None) else al_map_get_or(ctors, hn, None))
    if ((ci is None) or
        al_eq(ci, sym("ambiguous")) or
        (not vecp(ci)) or
        (not al_num_eq(xao_proper_list_len(args), xao_proper_list_len(al_at(ci, 2))))):
        return xao_pat_taint_all_list(args, acc)
    else:
        tparams = al_at(ci, 1)
        def_al = al_at(ci, 3)
        ftys0 = al_at(ci, 2)
        ftys = (
            xao_int_ftys(ftys0, None)
            if (al_eq(al_at(ci, 4), True) and
                (tparams is None) and
                al_truthy(xao_raw_i64_ftys_p(ftys0, def_al)))
            else ftys0
        )
        subst = (None if (tparams is None) else xao_bind_ty_unknown(tparams, {}))
        return xao_pat_walk_fields(args, ftys, subst, def_al, ctors, aliases, acc)

# Walk a `match` or `recv-match` pattern propagating runtime-checked field types top-down and collecting per-binder entries.
# List/pair/vec elements are not range-checked at runtime, so `cons`/`list`/`vec` subpatterns walk with unknown element type.
# local
def xao_pat_walk(pat, exp_ty, exp_al, is_top: bool, scrut_k, ctors, aliases, acc):
    if ((pat is None) or
        al_eq(pat, True) or
        numberp(pat) or
        stringp(pat) or
        al_truthy(xao_fl_form_p(pat))):
        return acc
    elif symbolp(pat):
        low = string_downcase(str(pat))
        if (al_equal(low, "_") or (al_truthy(is_top) and al_equal(low, "else"))):
            return acc
        elif ((not (ctors is None)) and
            (low in ctors) and
            al_truthy((
                lambda ci:
                    (vecp(ci) and (al_bool((al_at(ci, 4) is None)) and al_bool((al_at(ci, 2) is None))))
            )(ctors.get(low)))):
            return acc
        else:
            return xao_pat_acc_put(acc, pat, xao_pat_var_entry(exp_ty, exp_al, is_top, scrut_k))
    elif (not (pairp(pat) and al_truthy(xao_proper_list_p(pat)) and symbolp(head(pat)))):
        return xao_pat_taint_all_vars(pat, acc)
    else:
        hn = string_downcase(str(head(pat)))
        args = tail(pat)
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return acc
        elif al_equal(hn, ":"):
            return xao_t18_pat_walk_ty(args, ctors, aliases, acc)
        elif al_equal(hn, "record"):
            return xao_t18_pat_walk_rec(args, ctors, aliases, acc)
        elif al_equal(hn, "or"):
            return xao_pat_walk_or(args, exp_ty, exp_al, is_top, scrut_k, ctors, aliases, acc)
        elif al_equal(hn, "cons"):
            if (not al_truthy(xao_list_len_eq(args, 2))):
                return xao_pat_taint_all_list(args, acc)
            else:
                return xao_pat_walk_homog(args, None, None, ctors, aliases, acc)
        elif (al_equal(hn, "list") or al_equal(hn, "vec")):
            return xao_pat_walk_homog(args, None, None, ctors, aliases, acc)
        else:
            return xao_pat_walk_ctor(hn, args, ctors, aliases, acc)

# Apply per-variable match-binder entries from `acc` onto `iv` (`'clear` drops any outer fact).
# local
def xao_apply_pat_entries(ks: list[Any], acc, iv: XaoSymAnyMap) -> XaoSymAnyMap:
    if (ks is None):
        return iv
    else:
        v = head(ks)
        ent = acc.get(v)
        return xao_apply_pat_entries(tail(ks), acc, (map_del(iv, v) if al_eq(ent, sym("clear")) else map_put(iv, v, ent)))

# Update `iv` for one `match` or `recv-match` clause pattern using declared ADT/struct field types and fail-closed taint.
def xao_match_clause_iv(pat, scrut, scrut_k, shadow, iv: XaoSymAnyMap, tctx) -> XaoSymAnyMap:
    aliases = xao_tctx_caller_aliases(tctx)
    ctors = xao_tctx_ctors(tctx)
    scrut_ty, scrut_al = ((None, aliases) if (scrut is None) else xao_expr_static_type(scrut, shadow, iv, aliases))
    acc = xao_pat_walk(pat, scrut_ty, scrut_al, True, scrut_k, ctors, aliases, {})
    return xao_apply_pat_entries(map_keys(acc), acc, iv)

# Push a list of expressions paired with a shared type environment `iv` onto the context-aware taint worklist.
# local
def xao_taint_push_list(xs, iv, stk):
    if (xs is None):
        return stk
    else:
        return xao_taint_push_list(tail(xs), iv, cons(cons(head(xs), iv), stk))

# Push vector elements paired with `iv` onto the context-aware taint worklist.
# local
def xao_taint_push_vec(v, idx: int, iv, stk):
    if (idx < 0):
        return stk
    else:
        return xao_taint_push_vec(v, al_wrap((idx - 1)), iv, cons(cons(al_at(v, idx), iv), stk))

# Push `let`/`par-let` binding RHSes paired with outer `iv` onto the context-aware taint worklist.
# local
def xao_taint_push_bind_rhses(bnds, iv, stk):
    if (bnds is None):
        return stk
    else:
        b = head(bnds)
        return xao_taint_push_bind_rhses(tail(bnds), iv, (cons(cons(head(tail(b)), iv), stk) if (pairp(b) and pairp(tail(b))) else stk))

# Push `match` or `recv-match` clause guards and bodies with each clause's pattern-bound `civ` onto the taint worklist.
# local
def xao_taint_push_match_clauses(clauses, scrut, scrut_k, recv: bool, shadow, iv0, tctx, stk):
    if (clauses is None):
        return stk
    else:
        cl = head(clauses)
        if (not (pairp(cl) and al_truthy(xao_proper_list_p(cl)) and pairp(tail(cl)))):
            return xao_taint_push_match_clauses(tail(clauses), scrut, scrut_k, recv, shadow, iv0, tctx, cons(cons(cl, iv0), stk))
        elif (al_truthy(recv) and
            pairp(head(cl)) and
            symbolp(head(head(cl))) and
            al_equal(string_downcase(str(head(head(cl)))), ":after")):
            a0 = head(cl)
            s1 = xao_taint_push_list(tail(cl), iv0, stk)
            s2 = (cons(cons(head(tail(a0)), iv0), s1) if pairp(tail(a0)) else s1)
            return xao_taint_push_match_clauses(tail(clauses), scrut, scrut_k, recv, shadow, iv0, tctx, s2)
        else:
            pat, has_g, guard, body, _wkw = xao_split_match_clause(cl)
            civ = xao_match_clause_iv(pat, scrut, scrut_k, shadow, iv0, tctx)
            civ1 = (xao_intvars_del_mut_syms(xao_collect_setq_vars(guard, None), civ) if al_truthy(has_g) else civ)
            s0 = xao_t18_taint_push_pat_dflts(pat, iv0, stk)
            s1 = xao_taint_push_list(body, civ1, s0)
            s2 = (cons(cons(guard, civ), s1) if al_truthy(has_g) else s1)
            return xao_taint_push_match_clauses(tail(clauses), scrut, scrut_k, recv, shadow, iv0, tctx, s2)

# Step `let*` bindings sequentially for the context-aware taint scan, pushing each RHS under its prefix `iv` and body under the final `iv`.
# local
def xao_taint_push_letstar(bnds, body, sh, iv, muts, tctx, stk):
    if (bnds is None):
        return xao_taint_push_list(body, iv, stk)
    else:
        b = head(bnds)
        vs = xao_bind_var_sym(b)
        sh1 = (sh if (vs is None) else map_put(sh, vs, True))
        s1 = (cons(cons(head(tail(b)), iv), stk) if (pairp(b) and pairp(tail(b))) else stk)
        iv0 = (
            xao_intvars_del_mut_syms(xao_collect_setq_vars(head(tail(b)), None), iv)
            if (pairp(b) and pairp(tail(b)))
            else iv
        )
        iv1 = xao_intvars_del_mut_syms(muts, xao_bind_update_intvars_ctx(b, sh, iv0, tctx))
        return xao_taint_push_letstar(tail(bnds), body, sh1, iv1, muts, tctx, s1)

# Context- and scope-aware scan for any `int` or `num` value inside an expression, tracking match pattern binders and
# inner `let`/`let*` rebindings so `(fx* (match b ((Wrap v) v)) 8)` fails closed while shadowed fixnum lets stay untainted.
# local
def xao_expr_has_kind_ctx_loop(stk: list[Any], shadow, tctx, num_only: bool) -> bool:
    if (stk is None):
        return None
    else:
        it = head(stk)
        e = head(it)
        iv = tail(it)
        rem = tail(stk)
        if (pairp(e) and al_truthy(xao_proper_list_p(e)) and symbolp(head(e))):
            hd = head(e)
            if (al_eq(hd, sym("match")) and
                (xao_proper_list_len(e) >= 2) and
                al_truthy(xao_valid_match_clauses_p(tail(tail(e))))):
                scrut = head(tail(e))
                scrut_k = xao_scrutinee_pvar_kind_ctx(scrut, xao_expr_may_be_non_int_ctx_p(scrut, shadow, iv, tctx), shadow, iv, tctx)
                iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(scrut, None), iv)
                s1 = xao_taint_push_match_clauses(tail(tail(e)), scrut, scrut_k, None, shadow, iv0, tctx, rem)
                return xao_expr_has_kind_ctx_loop(cons(cons(scrut, iv), s1), shadow, tctx, num_only)
            elif (al_eq(hd, sym("recv-match")) and (xao_proper_list_len(e) >= 1)):
                return xao_expr_has_kind_ctx_loop(xao_taint_push_match_clauses(tail(e), None, sym("num"), True, shadow, iv, tctx, rem), shadow, tctx, num_only)
            elif (al_eq(hd, sym("if-some")) or al_eq(hd, sym("when-some"))):
                return xao_expr_has_kind_ctx_loop(xao_t18_taint_push_some(e, shadow, iv, tctx, rem), shadow, tctx, num_only)
            elif (al_eq(hd, sym("if-match")) or al_eq(hd, sym("when-match"))):
                return xao_expr_has_kind_ctx_loop(xao_t18_taint_push_ifmatch(e, shadow, iv, tctx, rem), shadow, tctx, num_only)
            elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let"))) and
                (xao_proper_list_len(e) >= 3) and
                al_truthy(xao_proper_list_p(head(tail(e)))) and
                al_truthy(xao_valid_let_binds_with_p(head(tail(e)), None, tctx))):
                bnds = head(tail(e))
                body = tail(tail(e))
                muts = xao_collect_setq_vars_list(body, xao_binds_rhs_setq_syms(bnds, None))
                iv0 = xao_intvars_del_mut_syms(muts, iv)
                _bsh, biv0 = xao_let_update_envs_ctx(bnds, shadow, iv0, shadow, iv0, tctx)
                biv = xao_intvars_del_mut_syms(muts, biv0)
                s1 = xao_taint_push_list(body, biv, rem)
                s2 = xao_taint_push_bind_rhses(bnds, iv0, s1)
                return xao_expr_has_kind_ctx_loop(s2, shadow, tctx, num_only)
            elif (al_eq(hd, sym("let*")) and
                (xao_proper_list_len(e) >= 3) and
                al_truthy(xao_proper_list_p(head(tail(e)))) and
                al_truthy(xao_valid_let_binds_with_p(head(tail(e)), None, tctx))):
                bnds = head(tail(e))
                body = tail(tail(e))
                muts = xao_collect_setq_vars_list(body, xao_binds_rhs_setq_syms(bnds, None))
                iv0 = xao_intvars_del_mut_syms(muts, iv)
                return xao_expr_has_kind_ctx_loop(xao_taint_push_letstar(bnds, body, shadow, iv0, muts, tctx, rem), shadow, tctx, num_only)
            else:
                return xao_expr_has_kind_ctx_loop(cons(cons(head(e), iv), cons(cons(tail(e), iv), rem)), shadow, tctx, num_only)
        elif pairp(e):
            return xao_expr_has_kind_ctx_loop(cons(cons(head(e), iv), cons(cons(tail(e), iv), rem)), shadow, tctx, num_only)
        elif vecp(e):
            return xao_expr_has_kind_ctx_loop(xao_taint_push_vec(e, al_wrap((al_len(e) - 1)), iv, rem), shadow, tctx, num_only)
        elif (symbolp(e) and
            (not (e is None)) and
            al_truthy((xao_var_is_num_typed_p(e, iv) if al_truthy(num_only) else xao_var_is_nonfix_typed_p(e, iv)))):
            return True
        else:
            return xao_expr_has_kind_ctx_loop(rem, shadow, tctx, num_only)

# Return true if an expression mentions any `int`/`num` value (including through nested match binders) under `shadow` and `tctx`.
def xao_expr_has_nonfix_typed_ctx_p(e, shadow, int_vars: XaoSymAnyMap, tctx) -> bool:
    return xao_expr_has_kind_ctx_loop([cons(e, int_vars)], shadow, tctx, None)

# Return true if an expression mentions any `num` value (including through nested match binders) under `shadow` and `tctx`.
def xao_expr_has_num_typed_ctx_p(e, shadow, int_vars: XaoSymAnyMap, tctx) -> bool:
    return xao_expr_has_kind_ctx_loop([cons(e, int_vars)], shadow, tctx, True)

# Return true if an expression mentions any value of declared static type `int`/`integer` or `num`/`number`.
def xao_expr_has_nonfix_typed_p(e, int_vars: XaoSymAnyMap) -> bool:
    return xao_expr_has_nonfix_typed_ctx_p(e, {}, int_vars, None)

# Return true if an expression mentions any value of declared static type `num`/`number`.
def xao_expr_has_num_typed_p(e, int_vars: XaoSymAnyMap) -> bool:
    return xao_expr_has_num_typed_ctx_p(e, {}, int_vars, None)

# Context-aware taint kind an expression forces on a binder capturing its value, including nested match expressions.
def xao_expr_taint_kind_ctx(e, shadow, int_vars: XaoSymAnyMap, tctx):
    if (not al_truthy(xao_expr_has_nonfix_typed_ctx_p(e, shadow, int_vars, tctx))):
        return None
    elif ((not al_truthy(xao_expr_has_num_typed_ctx_p(e, shadow, int_vars, tctx))) and
        al_truthy(xao_int_result_p(e, shadow, int_vars))):
        return sym("exact-int")
    else:
        return sym("num")

# Strictest fail-closed kind an expression forces on a binder that captures its value, so the `int`/`num` facts
# of the operands survive every binding form instead of decaying into a plain integer or non-int fact: nil when no
# `int` or `num` value is involved, `'exact-int` when no `num` value is involved and the expression provably
# produces an exact integer, and `'num` otherwise.
def xao_expr_taint_kind(e, shadow, int_vars: XaoSymAnyMap):
    return xao_expr_taint_kind_ctx(e, shadow, int_vars, None)

# Context-aware scrutinee kind forcing `int`/`num` taint (including from nested match expressions) before `'non-int`.
def xao_scrutinee_pvar_kind_ctx(e, may_be_non_int: bool, shadow, int_vars: XaoSymAnyMap, tctx):
    tk = xao_expr_taint_kind_ctx(e, shadow, int_vars, tctx)
    if (not (tk is None)):
        return tk
    elif al_truthy(may_be_non_int):
        return sym("non-int")
    else:
        return None

# Kind a scrutinee forces on every variable its match patterns bind: its `int`/`num` taint first (the strictest
# fact), then `'non-int` when the scrutinee may be a non-integer, else no fact at all.
def xao_scrutinee_pvar_kind(e, may_be_non_int: bool, shadow, int_vars: XaoSymAnyMap):
    return xao_scrutinee_pvar_kind_ctx(e, may_be_non_int, shadow, int_vars, None)

# Record one type-environment kind for a list of binder symbols.
def xao_intvars_put_syms(syms: list[Any], k, iv: XaoSymAnyMap) -> XaoSymAnyMap:
    if (syms is None):
        return iv
    else:
        s = head(syms)
        if symbolp(s):
            return xao_intvars_put_syms(tail(syms), k, map_put(iv, s, k))
        else:
            return xao_intvars_put_syms(tail(syms), k, iv)

# Bind match pattern variables with the kind their scrutinee forces: no fact, `'non-int`, or the scrutinee's
# fail-closed `int`/`num` taint, which a pattern variable must inherit so a fixnum rewrite cannot observe it.
def xao_intvars_bind_pat_vars(pvars: list[Any], k, iv: XaoSymAnyMap) -> XaoSymAnyMap:
    if (k is None):
        return xao_intvars_del_syms(pvars, iv)
    elif al_eq(k, sym("non-int")):
        return xao_intvars_mark_non_int_syms(pvars, iv)
    else:
        return xao_intvars_put_syms(pvars, k, iv)

# Return true if any law-matched substitution entry mentions an `int`- or `num`-typed value under `shadow` and `tctx`.
def xao_env_has_nonfix_typed_ctx_p(ks, env, shadow, int_vars: XaoSymAnyMap, tctx) -> bool:
    if (ks is None):
        return None
    elif al_truthy(xao_expr_has_nonfix_typed_ctx_p(env.get(head(ks)), shadow, int_vars, tctx)):
        return True
    else:
        return xao_env_has_nonfix_typed_ctx_p(tail(ks), env, shadow, int_vars, tctx)

# Return true if any law-matched substitution entry mentions an `int`- or `num`-typed value.
def xao_env_has_nonfix_typed_p(ks, env, int_vars: XaoSymAnyMap) -> bool:
    return xao_env_has_nonfix_typed_ctx_p(ks, env, {}, int_vars, None)

# Context-aware T11 guard blocking non-exact-int-safe laws when any matched operand mentions an `int` or `num` value.
def xao_law_exact_int_blocked_ctx_p(rname, ks, env, shadow, int_vars: XaoSymAnyMap, tctx) -> bool:
    return (
        xao_env_has_nonfix_typed_ctx_p(ks, env, shadow, int_vars, tctx)
        if (not al_truthy(xao_exact_int_safe_law_p(rname)))
        else None
    )

# Fail-closed T11 guard: a rewrite that is not certified sound over exact integers may not fire when any matched
# operand mentions an `int` or `num` value, since neither carries the fix61 range those rewrites reason with.
def xao_law_exact_int_blocked_p(rname, ks, env, int_vars: XaoSymAnyMap) -> bool:
    return xao_law_exact_int_blocked_ctx_p(rname, ks, env, {}, int_vars, None)

# Push a list of expressions paired with a shared `(sh, iv)` environment onto the non-int analysis worklist.
def xao_push_ni_exprs(xs, sh, iv, stk):
    if (xs is None):
        return stk
    else:
        return xao_push_ni_exprs(tail(xs), sh, iv, cons([head(xs), sh, iv], stk))

# Push result-position cond clause tails onto the non-int worklist and report whether a catch-all clause was seen.
def xao_push_ni_cond(clauses, sh, iv, stk, has_ca):
    if (clauses is None):
        return cons(has_ca, stk)
    else:
        cl = head(clauses)
        if (not (pairp(cl) and al_truthy(xao_proper_list_p(cl)))):
            return cons(None, None)
        else:
            tst = head(cl)
            ca = (
                has_ca
                if al_truthy(has_ca)
                else ((xao_cond_marker_p(tst) if (not (tst in sh)) else None) if symbolp(tst) else None)
            )
            return xao_push_ni_cond(tail(clauses), sh, iv, cons([xao_last_elem(cl), sh, iv], stk), ca)

# Push result-position case clause tails onto the non-int worklist and report whether an else/t catch-all clause was seen.
def xao_push_ni_case(clauses, sh, iv, stk, has_ca):
    if (clauses is None):
        return cons(has_ca, stk)
    else:
        cl = head(clauses)
        if (not (pairp(cl) and al_truthy(xao_proper_list_p(cl)) and pairp(tail(cl)))):
            return cons(None, None)
        else:
            ca = (has_ca if al_truthy(has_ca) else (al_eq(head(cl), sym("else")) or al_eq(head(cl), True)))
            return xao_push_ni_case(tail(clauses), sh, iv, cons([xao_last_elem(tail(cl)), sh, iv], stk), ca)

# Push result-position match clause tails onto the non-int worklist, binding pattern vars with field-aware taint and types.
def xao_push_ni_match(clauses, scrut, sh, iv, scrut_k, tctx, stk):
    if (clauses is None):
        return cons(True, stk)
    else:
        cl = head(clauses)
        if (not (pairp(cl) and al_truthy(xao_proper_list_p(cl)) and pairp(tail(cl)))):
            return cons(None, None)
        else:
            pat, _hg, _g, body, _wkw = xao_split_match_clause(cl)
            if (body is None):
                return cons(None, None)
            else:
                pvars = xao_collect_match_pat_vars(pat, None)
                csh = xao_shadow_add_syms(pvars, sh)
                civ = xao_match_clause_iv(pat, scrut, scrut_k, sh, iv, tctx)
                return xao_push_ni_match(tail(clauses), scrut, sh, iv, scrut_k, tctx, cons([xao_last_elem(body), csh, civ], stk))

# Propagate positional `'non-int` facts from `(values e1 ...)` into `bind`/`mv-let` binders, with declared `int`
# and `num` binders taking their fail-closed kind and untyped binders inheriting their value's `int`/`num` taint.
def xao_bind_mv_values_loop(vars, vals, shadow, eval_iv, target_iv, tctx):
    if (vars is None):
        return target_iv
    else:
        v = head(vars)
        ps = xao_param_sym(v)
        pt = xao_param_type(v)
        al = xao_tctx_caller_aliases(tctx)
        dk = xao_declared_type_kind_al(pt, al)
        has_val = pairp(vals)
        tk = (xao_expr_taint_kind_ctx(head(vals), shadow, eval_iv, tctx) if al_truthy(has_val) else None)
        nvals = (tail(vals) if al_truthy(has_val) else None)
        if (ps is None):
            return xao_bind_mv_values_loop(tail(vars), nvals, shadow, eval_iv, target_iv, tctx)
        else:
            iv1 = (map_put(target_iv, ps, dk) if (not (dk is None)) else (map_put(target_iv, ps, tk) if (not (tk is None)) else (map_put(target_iv, ps, xao_mk_non_int_iv(pt, al)) if al_truthy(xao_non_int_type_p(pt)) else (map_put(target_iv, ps, sym("non-int")) if (not al_truthy(has_val)) else (map_put(target_iv, ps, eval_iv.get(head(vals))) if (symbolp(head(vals)) and al_truthy(xao_ivk_non_int_p(al_map_get_or(eval_iv, head(vals), None)))) else (map_put(target_iv, ps, sym("non-int")) if al_truthy(xao_expr_may_be_non_int_ctx_p(head(vals), shadow, eval_iv, tctx)) else map_del(target_iv, ps)))))))
            return xao_bind_mv_values_loop(tail(vars), nvals, shadow, eval_iv, iv1, tctx)

# Propagate non-int status and the `int`/`num` taint of a single-expression `bind`/`mv-let` RHS into its binders,
# with declared `int` and `num` binders keeping their own fail-closed kind.
def xao_bind_mv_single_loop(vars, rhs_ni: bool, rhs_tk, target_iv, aliases):
    if (vars is None):
        return target_iv
    else:
        v = head(vars)
        ps = xao_param_sym(v)
        pt = xao_param_type(v)
        dk = xao_declared_type_kind_al(pt, aliases)
        if (ps is None):
            return xao_bind_mv_single_loop(tail(vars), rhs_ni, rhs_tk, target_iv, aliases)
        else:
            iv1 = (map_put(target_iv, ps, dk) if (not (dk is None)) else (map_put(target_iv, ps, rhs_tk) if (not (rhs_tk is None)) else (map_put(target_iv, ps, xao_mk_non_int_iv(pt, aliases)) if al_truthy(xao_non_int_type_p(pt)) else (map_put(target_iv, ps, sym("non-int")) if al_truthy(rhs_ni) else map_del(target_iv, ps)))))
            return xao_bind_mv_single_loop(tail(vars), rhs_ni, rhs_tk, iv1, aliases)

# Update `target-iv` for `bind`/`mv-let` binders, propagating union/pid/non-int status precisely from `(values ...)` or single-expr RHS.
def xao_bind_update_mv_intvars(vars, rhs, shadow, eval_iv, target_iv, tctx):
    if (pairp(rhs) and
        al_truthy(xao_proper_list_p(rhs)) and
        al_eq(head(rhs), sym("values")) and
        (not (sym("values") in shadow))):
        return xao_bind_mv_values_loop(vars, tail(rhs), shadow, eval_iv, target_iv, tctx)
    else:
        return xao_bind_mv_single_loop(vars, xao_expr_may_be_non_int_ctx_p(rhs, shadow, eval_iv, tctx), xao_expr_taint_kind_ctx(rhs, shadow, eval_iv, tctx), target_iv, xao_tctx_caller_aliases(tctx))

# Conservative tail-recursive worklist checking whether an expression may evaluate to a non-integer value under type/effect context `tctx`.
def xao_expr_may_be_non_int_loop_ctx(stk, tctx) -> bool:
    if (stk is None):
        return None
    else:
        item = head(stk)
        e = al_at(item, 0)
        sh = al_at(item, 1)
        iv = al_at(item, 2)
        rem = tail(stk)
        if al_truthy(xao_int_lit_p(e)):
            return xao_expr_may_be_non_int_loop_ctx(rem, tctx)
        elif ((e is None) or al_eq(e, True) or stringp(e) or f64p(e) or al_truthy(xao_fl_form_p(e))):
            return True
        elif symbolp(e):
            k = al_map_get_or(iv, e, None)
            if (al_truthy(xao_ivk_non_int_p(k)) or al_truthy(xao_ivk_list_p(k)) or al_eq(k, sym("num"))):
                return True
            else:
                return xao_expr_may_be_non_int_loop_ctx(rem, tctx)
        elif (not (pairp(e) and al_truthy(xao_proper_list_p(e)) and symbolp(head(e)))):
            return True
        else:
            hd = head(e)
            args = tail(e)
            if al_truthy(xao_int_result_p(e, sh, iv)):
                return xao_expr_may_be_non_int_loop_ctx(rem, tctx)
            elif (hd in sh):
                return True
            elif al_eq(hd, sym("if")):
                if al_truthy(xao_list_len_eq(args, 3)):
                    return xao_expr_may_be_non_int_loop_ctx(cons([head(tail(args)), sh, iv], cons([nth(2, args), sh, iv], rem)), tctx)
                else:
                    return True
            elif (al_eq(hd, sym("progn")) or al_eq(hd, sym("with-arena")) or al_eq(hd, sym("catch-return"))):
                if pairp(args):
                    return xao_expr_may_be_non_int_loop_ctx(cons([xao_last_elem(args), sh, iv], rem), tctx)
                else:
                    return True
            elif al_eq(hd, sym("or")):
                if pairp(args):
                    return xao_expr_may_be_non_int_loop_ctx(xao_push_ni_exprs(args, sh, iv, rem), tctx)
                else:
                    return True
            elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let"))) and
                (xao_proper_list_len(e) >= 3) and
                al_truthy(xao_proper_list_p(head(tail(e)))) and
                al_truthy(xao_valid_let_binds_with_p(head(tail(e)), None, tctx))):
                bnds = head(tail(e))
                body = tail(tail(e))
                muts = xao_collect_setq_vars_list(body, xao_binds_rhs_setq_syms(bnds, None))
                iv0 = xao_intvars_del_mut_syms(muts, iv)
                bsh, biv0 = xao_let_update_envs_ctx(bnds, sh, iv0, sh, iv0, tctx)
                biv = xao_intvars_del_mut_syms(muts, biv0)
                return xao_expr_may_be_non_int_loop_ctx(cons([xao_last_elem(body), bsh, biv], rem), tctx)
            elif (al_eq(hd, sym("let*")) and
                (xao_proper_list_len(e) >= 3) and
                al_truthy(xao_proper_list_p(head(tail(e)))) and
                al_truthy(xao_valid_let_binds_with_p(head(tail(e)), None, tctx))):
                bnds = head(tail(e))
                body = tail(tail(e))
                muts = xao_collect_setq_vars_list(body, xao_binds_rhs_setq_syms(bnds, None))
                iv0 = xao_intvars_del_mut_syms(muts, iv)
                bsh, biv = xao_letstar_final_envs_ctx(bnds, sh, iv0, muts, tctx)
                return xao_expr_may_be_non_int_loop_ctx(cons([xao_last_elem(body), bsh, biv], rem), tctx)
            elif ((al_eq(hd, sym("bind")) or al_eq(hd, sym("mv-let"))) and
                (xao_proper_list_len(e) >= 4) and
                al_truthy(xao_proper_list_p(head(tail(e)))) and
                al_truthy(xao_valid_typed_binders_with_p(head(tail(e)), tctx))):
                vars = head(tail(e))
                rhs = nth(2, e)
                body = tail(tail(tail(e)))
                bsh = xao_shadow_add_params(vars, sh)
                iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(rhs, None), iv)
                biv = xao_bind_update_mv_intvars(vars, rhs, sh, iv, iv0, tctx)
                return xao_expr_may_be_non_int_loop_ctx(cons([xao_last_elem(body), bsh, biv], rem), tctx)
            elif al_eq(hd, sym("cond")):
                r = xao_push_ni_cond(args, sh, iv, rem, None)
                if al_truthy(head(r)):
                    return xao_expr_may_be_non_int_loop_ctx(tail(r), tctx)
                else:
                    return True
            elif (al_eq(hd, sym("case")) and pairp(args)):
                iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(head(args), None), iv)
                r = xao_push_ni_case(tail(args), sh, iv0, rem, None)
                if al_truthy(head(r)):
                    return xao_expr_may_be_non_int_loop_ctx(tail(r), tctx)
                else:
                    return True
            elif (al_eq(hd, sym("match")) and pairp(args) and pairp(tail(args))):
                scrut = head(args)
                scrut_k = xao_scrutinee_pvar_kind_ctx(scrut, xao_expr_may_be_non_int_ctx_p(scrut, sh, iv, tctx), sh, iv, tctx)
                iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(scrut, None), iv)
                r = xao_push_ni_match(tail(args), scrut, sh, iv0, scrut_k, tctx, rem)
                if al_truthy(head(r)):
                    return xao_expr_may_be_non_int_loop_ctx(tail(r), tctx)
                else:
                    return True
            elif (al_eq(hd, sym("if-some")) or al_eq(hd, sym("when-some"))):
                r = xao_t18_ni_push_some(e, sh, iv, tctx, rem)
                if al_truthy(head(r)):
                    return xao_expr_may_be_non_int_loop_ctx(tail(r), tctx)
                else:
                    return True
            elif (al_eq(hd, sym("if-match")) or al_eq(hd, sym("when-match"))):
                r = xao_t18_ni_push_ifmatch(e, sh, iv, tctx, rem)
                if al_truthy(head(r)):
                    return xao_expr_may_be_non_int_loop_ctx(tail(r), tctx)
                else:
                    return True
            else:
                return True

# Return true if an expression may evaluate to a non-i64 value under type/effect context `tctx`.
def xao_expr_may_be_non_int_ctx_p(e, shadow, int_vars: XaoSymAnyMap, tctx) -> bool:
    return xao_expr_may_be_non_int_loop_ctx([[e, shadow, int_vars]], tctx)

# Return true if an expression may evaluate to a non-i64 value (default empty type context).
def xao_expr_may_be_non_int_p(e, shadow, int_vars: XaoSymAnyMap) -> bool:
    return xao_expr_may_be_non_int_loop_ctx([[e, shadow, int_vars]], None)

# Return true if any law-matched substitution entry maps to a potentially non-i64 expression under `shadow`, `int-vars`, and `tctx`.
def xao_env_has_non_int_ctx_p(ks, env, shadow, int_vars: XaoSymAnyMap, tctx) -> bool:
    if (ks is None):
        return None
    elif al_truthy(xao_expr_may_be_non_int_ctx_p(env.get(head(ks)), shadow, int_vars, tctx)):
        return True
    else:
        return xao_env_has_non_int_ctx_p(tail(ks), env, shadow, int_vars, tctx)

# Return true if any law-matched substitution entry maps to a potentially non-i64 expression under `shadow` and `int-vars`.
def xao_env_has_non_int_p(ks, env, shadow, int_vars: XaoSymAnyMap) -> bool:
    return xao_env_has_non_int_ctx_p(ks, env, shadow, int_vars, None)

# Static-type guard for one law instance under type/effect context `tctx`. The T11 exact-int gate runs first: an
# `int` or `num` operand carries no fix61 range, so every rewrite outside the exact-integer-safe set fails closed.
def xao_law_type_ok_k_ctx_p(rname, env, res, shadow, int_vars: XaoSymAnyMap, k, tctx) -> bool:
    if al_truthy(xao_law_exact_int_blocked_ctx_p(rname, map_keys(env), env, shadow, int_vars, tctx)):
        return None
    elif (al_truthy(xao_i64_law_p(rname)) and
        al_truthy(xao_env_has_non_int_ctx_p(map_keys(env), env, shadow, int_vars, tctx))):
        return None
    elif al_eq(k, sym("untyped")):
        return True
    elif al_truthy(xao_type_narrowing_law_p(rname)):
        return xao_root_narrow_ok_p(rname, env, res, shadow, int_vars, k)
    elif al_eq(rname, sym("if-true")):
        return (
            (
                xao_if_drop_ok_p(env.get(sym("a")), env.get(sym("b")), shadow, int_vars)
                if (sym("b") in env)
                else None
            )
            if (sym("a") in env)
            else None
        )
    elif al_eq(rname, sym("if-false")):
        return (
            (
                xao_if_drop_ok_p(env.get(sym("b")), env.get(sym("a")), shadow, int_vars)
                if (sym("b") in env)
                else None
            )
            if (sym("a") in env)
            else None
        )
    else:
        return True

# Static-type guard for one law instance (default empty type context).
def xao_law_type_ok_k_p(rname, env, res, shadow, int_vars: XaoSymAnyMap, k) -> bool:
    return xao_law_type_ok_k_ctx_p(rname, env, res, shadow, int_vars, k, None)

# Independently verify a single root-level rewrite step (const-fold or forward/backward law) with full guards.
def xao_verify_root_step(sub_from, sub_to, rule_name, dir, law_map, impure_fns, shadow, int_vars):
    return xao_verify_root_step_k_ctx(sub_from, sub_to, rule_name, dir, law_map, impure_fns, shadow, int_vars, None, None)

# Root step verifier under type mode `k` and effect/alias context `tctx`.
def xao_verify_root_step_k_ctx(sub_from, sub_to, rule_name, dir, law_map, impure_fns, shadow, int_vars, k, tctx):
    if al_eq(rule_name, sym("const-fold")):
        if (al_eq(dir, sym("fwd")) and
            pairp(sub_from) and
            al_truthy(xao_list_len_eq(sub_from, 3)) and
            symbolp(head(sub_from)) and
            (not (head(sub_from) in shadow))):
            ev0 = xao_eval_const_fold(nth(0, sub_from), nth(1, sub_from), nth(2, sub_from))
            ev = (
                ev0
                if (al_truthy(head(ev0)) or (not (al_eq(k, sym("i64")) or al_eq(k, sym("untyped")))))
                else xao_eval_generic_fold(nth(0, sub_from), nth(1, sub_from), nth(2, sub_from))
            )
            return ((numberp(sub_to) and al_equal(tail(ev), sub_to)) if al_truthy(head(ev)) else None)
        else:
            return None
    elif (not (rule_name in law_map)):
        return None
    else:
        law = law_map.get(rule_name)
        if (al_truthy(xao_pat_uses_shadow_p(xao_law_lhs(law), shadow)) or
            al_truthy(xao_pat_uses_shadow_p(xao_law_rhs(law), shadow))):
            return None
        elif al_eq(dir, sym("fwd")):
            m = xao_match_sexp(xao_law_lhs(law), sub_from, {})
            if (m is None):
                return None
            else:
                env = tail(m)
                if (not (al_truthy(xao_check_env_pure_ctx(xao_law_fwd_pure(law), env, impure_fns, shadow, tctx)) and
                    al_truthy(xao_check_env_reqs_ctx(xao_law_fwd_reqs(law), env, shadow, int_vars, tctx)) and
                    al_truthy(xao_law_type_ok_k_ctx_p(rule_name, env, sub_to, shadow, int_vars, k, tctx)))):
                    return None
                else:
                    inst = xao_subst_sexp(xao_law_rhs(law), env)
                    return (al_equal(tail(inst), sub_to) if al_truthy(head(inst)) else None)
        elif (al_eq(dir, sym("bwd")) and al_truthy(xao_law_bidi(law))):
            m = xao_match_sexp(xao_law_rhs(law), sub_from, {})
            if (m is None):
                return None
            else:
                env = tail(m)
                if (not (al_truthy(xao_check_env_pure_ctx(xao_law_bwd_pure(law), env, impure_fns, shadow, tctx)) and
                    al_truthy(xao_check_env_reqs_ctx(xao_law_bwd_reqs(law), env, shadow, int_vars, tctx)) and
                    al_truthy(xao_law_type_ok_k_ctx_p(rule_name, env, sub_to, shadow, int_vars, k, tctx)))):
                    return None
                else:
                    inst = xao_subst_sexp(xao_law_lhs(law), env)
                    return (al_equal(tail(inst), sub_to) if al_truthy(head(inst)) else None)
        else:
            return None

# Root step verifier under type mode k (see xao-law-type-ok-k-p) without extra effect/alias context.
def xao_verify_root_step_k(sub_from, sub_to, rule_name, dir, law_map, impure_fns, shadow, int_vars, k):
    return xao_verify_root_step_k_ctx(sub_from, sub_to, rule_name, dir, law_map, impure_fns, shadow, int_vars, k, None)

# Find exact single differing pair in two equal-length lists; returns (nil) if 0 or >1 diffs,
# or (cons t (cons a b)) if exactly 1 diff.
def xao_find_single_diff_loop(xs, ys, found):
    if ((xs is None) and (ys is None)):
        if (found is None):
            return None
        else:
            return cons(True, found)
    elif ((not pairp(xs)) or (not pairp(ys))):
        return None
    elif al_equal(head(xs), head(ys)):
        return xao_find_single_diff_loop(tail(xs), tail(ys), found)
    elif (not (found is None)):
        return None
    else:
        return xao_find_single_diff_loop(tail(xs), tail(ys), cons(head(xs), head(ys)))

# Find the unique differing binding RHS between two structurally identical let binding lists.
def xao_find_single_bind_diff(b1, b2, found):
    if ((b1 is None) and (b2 is None)):
        if (found is None):
            return None
        else:
            return cons(True, found)
    elif ((not pairp(b1)) or (not pairp(b2))):
        return None
    else:
        p1 = head(b1)
        p2 = head(b2)
        if (not (pairp(p1) and
            pairp(p2) and
            al_truthy(xao_list_len_eq(p1, 2)) and
            al_truthy(xao_list_len_eq(p2, 2)) and
            al_equal(head(p1), head(p2)))):
            return None
        elif al_equal(head(tail(p1)), head(tail(p2))):
            return xao_find_single_bind_diff(tail(b1), tail(b2), found)
        elif (not (found is None)):
            return None
        else:
            return xao_find_single_bind_diff(tail(b1), tail(b2), cons(head(tail(p1)), head(tail(p2))))

# Infer fix/int/list/non-int type knowledge for a binding under `tctx`, respecting declared non-int annotations and RHS non-int propagation.
# A declared `int` or `num` binder keeps its fail-closed kind, and an untyped binder inherits the `int`/`num` taint
# of its RHS, so neither can be refined into a fixnum fact by the shape of the right-hand side.
def xao_bind_update_intvars_into_ctx(b, shadow, eval_iv, target_iv, tctx):
    vs = xao_bind_var_sym(b)
    if (vs is None):
        return target_iv
    else:
        has_rhs = (xao_list_len_eq(b, 2) if pairp(b) else None)
        bt = xao_bind_var_type(b)
        al = xao_tctx_caller_aliases(tctx)
        dk = xao_declared_type_kind_al(bt, al)
        tk = (xao_expr_taint_kind_ctx(head(tail(b)), shadow, eval_iv, tctx) if al_truthy(has_rhs) else None)
        if (not (dk is None)):
            return map_put(target_iv, vs, dk)
        elif al_truthy(xao_non_int_type_p(bt)):
            if (al_truthy(has_rhs) and
                al_truthy(xao_list_type_p(bt)) and
                al_truthy(xao_list_result_p(head(tail(b)), shadow, eval_iv))):
                return map_put(target_iv, vs, xao_mk_list_iv(bt, al))
            else:
                return map_put(target_iv, vs, xao_mk_non_int_iv(bt, al))
        elif (not (tk is None)):
            return map_put(target_iv, vs, tk)
        elif (al_truthy(has_rhs) and al_truthy(xao_fix_result_p(head(tail(b)), shadow, eval_iv))):
            return map_put(target_iv, vs, sym("fix"))
        elif (al_truthy(has_rhs) and al_truthy(xao_int_result_p(head(tail(b)), shadow, eval_iv))):
            return map_put(target_iv, vs, sym("int"))
        elif (al_truthy(has_rhs) and al_truthy(xao_list_result_p(head(tail(b)), shadow, eval_iv))):
            if (symbolp(head(tail(b))) and
                al_truthy(xao_ivk_list_p(al_map_get_or(eval_iv, head(tail(b)), None)))):
                return map_put(target_iv, vs, eval_iv.get(head(tail(b))))
            else:
                return map_put(target_iv, vs, sym("list"))
        elif (al_truthy(has_rhs) and
            symbolp(head(tail(b))) and
            al_truthy(xao_ivk_non_int_p(al_map_get_or(eval_iv, head(tail(b)), None)))):
            return map_put(target_iv, vs, eval_iv.get(head(tail(b))))
        elif (al_truthy(has_rhs) and
            al_truthy(xao_expr_may_be_non_int_ctx_p(head(tail(b)), shadow, eval_iv, tctx))):
            return map_put(target_iv, vs, sym("non-int"))
        else:
            return map_del(target_iv, vs)

# Infer fix/int/list/non-int type knowledge for a binding without extra effect/alias context.
def xao_bind_update_intvars_into(b, shadow, eval_iv, target_iv):
    return xao_bind_update_intvars_into_ctx(b, shadow, eval_iv, target_iv, None)

# Update an integer/list type environment in place from one let* binding under `tctx`.
def xao_bind_update_intvars_ctx(b, shadow, iv, tctx):
    return xao_bind_update_intvars_into_ctx(b, shadow, iv, iv, tctx)

# Update an integer/list type environment in place from one let* binding.
def xao_bind_update_intvars(b, shadow, iv):
    return xao_bind_update_intvars_into_ctx(b, shadow, iv, iv, None)

# Extend shadow and type environments for a parallel let/par-let body under `tctx`.
def xao_let_update_envs_ctx(binds, shadow, iv, bsh, biv, tctx):
    if (binds is None):
        return (bsh, biv)
    else:
        b = head(binds)
        vs = xao_bind_var_sym(b)
        if (vs is None):
            return xao_let_update_envs_ctx(tail(binds), shadow, iv, bsh, biv, tctx)
        else:
            return xao_let_update_envs_ctx(tail(binds), shadow, iv, map_put(bsh, vs, True), xao_bind_update_intvars_into_ctx(b, shadow, iv, biv, tctx), tctx)

# Extend shadow and type environments for a parallel let/par-let body using the outer evaluation scope.
def xao_let_update_envs(binds, shadow, iv, bsh, biv):
    return xao_let_update_envs_ctx(binds, shadow, iv, bsh, biv, None)

# Advance shadow and type environments through sequential let* bindings up to a target binding.
def xao_letstar_step_envs(binds, target_b, shadow, iv):
    if (binds is None):
        return (shadow, iv)
    else:
        b = head(binds)
        vs = xao_bind_var_sym(b)
        if al_equal(b, target_b):
            return (shadow, iv)
        else:
            sh1 = (shadow if (vs is None) else map_put(shadow, vs, True))
            iv1 = xao_bind_update_intvars(b, shadow, iv)
            return xao_letstar_step_envs(tail(binds), target_b, sh1, iv1)

# Find the single differing expression in two lists while invalidating type facts for preceding setq mutations.
def xao_find_single_diff_prefix(xs, ys, iv, found):
    if ((xs is None) and (ys is None)):
        if (found is None):
            return None
        else:
            return cons(True, found)
    elif ((not pairp(xs)) or (not pairp(ys))):
        return None
    elif al_equal(head(xs), head(ys)):
        iv1 = (xao_intvars_del_mut_syms(xao_collect_setq_vars(head(xs), None), iv) if (found is None) else iv)
        return xao_find_single_diff_prefix(tail(xs), tail(ys), iv1, found)
    elif (not (found is None)):
        return None
    else:
        return xao_find_single_diff_prefix(tail(xs), tail(ys), iv, [head(xs), head(ys), iv])

# Find the single differing binding RHS while invalidating type facts for earlier binding setqs.
def xao_find_single_bind_diff_iv(b1, b2, iv, found):
    if ((b1 is None) and (b2 is None)):
        if (found is None):
            return None
        else:
            return cons(True, found)
    elif ((not pairp(b1)) or (not pairp(b2))):
        return None
    else:
        p1 = head(b1)
        p2 = head(b2)
        if (not (pairp(p1) and
            pairp(p2) and
            al_truthy(xao_list_len_eq(p1, 2)) and
            al_truthy(xao_list_len_eq(p2, 2)) and
            al_equal(head(p1), head(p2)))):
            return None
        elif al_equal(head(tail(p1)), head(tail(p2))):
            iv1 = (
                xao_intvars_del_mut_syms(xao_collect_setq_vars(head(tail(p1)), None), iv)
                if (found is None)
                else iv
            )
            return xao_find_single_bind_diff_iv(tail(b1), tail(b2), iv1, found)
        elif (not (found is None)):
            return None
        else:
            return xao_find_single_bind_diff_iv(tail(b1), tail(b2), iv, [head(tail(p1)), head(tail(p2)), iv])

# Find the single differing let* binding RHS while tracking sequential shadowing, setq invalidation, and `tctx`.
def xao_find_letstar_bind_diff_ctx(b1, b2, shadow, iv, muts, found, tctx):
    if ((b1 is None) and (b2 is None)):
        if (found is None):
            return None
        else:
            return cons(True, found)
    elif ((not pairp(b1)) or (not pairp(b2))):
        return None
    else:
        p1 = head(b1)
        p2 = head(b2)
        if (not (pairp(p1) and
            pairp(p2) and
            al_truthy(xao_list_len_eq(p1, 2)) and
            al_truthy(xao_list_len_eq(p2, 2)) and
            al_equal(head(p1), head(p2)))):
            return None
        elif al_equal(head(tail(p1)), head(tail(p2))):
            vs = xao_bind_var_sym(p1)
            sh1 = (shadow if (vs is None) else map_put(shadow, vs, True))
            iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(head(tail(p1)), None), iv)
            iv1 = xao_intvars_del_mut_syms(muts, xao_bind_update_intvars_ctx(p1, shadow, iv0, tctx))
            return xao_find_letstar_bind_diff_ctx(tail(b1), tail(b2), sh1, iv1, muts, found, tctx)
        elif (not (found is None)):
            return None
        else:
            rec = [head(tail(p1)), head(tail(p2)), shadow, iv]
            return xao_find_letstar_bind_diff_ctx(tail(b1), tail(b2), shadow, iv, muts, rec, tctx)

# Find the single differing let* binding RHS without extra effect/alias context.
def xao_find_letstar_bind_diff(b1, b2, shadow, iv, muts, found):
    return xao_find_letstar_bind_diff_ctx(b1, b2, shadow, iv, muts, found, None)

# Compute the shadow and type environments active in a let* body after all sequential bindings under `tctx`.
def xao_letstar_final_envs_ctx(binds, shadow, iv, muts, tctx):
    if (binds is None):
        return (shadow, iv)
    else:
        b = head(binds)
        vs = xao_bind_var_sym(b)
        sh1 = (shadow if (vs is None) else map_put(shadow, vs, True))
        iv0 = (
            xao_intvars_del_mut_syms(xao_collect_setq_vars(head(tail(b)), None), iv)
            if (pairp(b) and pairp(tail(b)))
            else iv
        )
        iv1 = xao_intvars_del_mut_syms(muts, xao_bind_update_intvars_ctx(b, shadow, iv0, tctx))
        return xao_letstar_final_envs_ctx(tail(binds), sh1, iv1, muts, tctx)

# Compute the shadow and type environments active in a let* body after all sequential bindings.
def xao_letstar_final_envs(binds, shadow, iv, muts):
    return xao_letstar_final_envs_ctx(binds, shadow, iv, muts, None)

# Collect all variables mutated by setq inside the RHS expressions of a binding list.
def xao_binds_rhs_setq_syms(binds, acc):
    if (binds is None):
        return acc
    else:
        b = head(binds)
        if (pairp(b) and pairp(tail(b))):
            return xao_binds_rhs_setq_syms(tail(binds), xao_collect_setq_vars(head(tail(b)), acc))
        else:
            return xao_binds_rhs_setq_syms(tail(binds), acc)

# Congruence step under let/par-let: either the bindings are unchanged and one body form differs (verified
# under the parallel-binding envs) or the body is unchanged and exactly one binding RHS differs.
def xao_vstep_let(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx):
    b1 = head(tail(from_))
    b2 = head(tail(to))
    body1 = tail(tail(from_))
    body2 = tail(tail(to))
    if al_equal(b1, b2):
        if (not (al_truthy(xao_proper_list_p(b1)) and al_truthy(xao_valid_let_binds_with_p(b1, None, tctx)))):
            return None
        else:
            muts = xao_collect_setq_vars_list(body1, xao_binds_rhs_setq_syms(b1, None))
            iv0 = xao_intvars_del_mut_syms(muts, int_vars)
            bsh, biv0 = xao_let_update_envs_ctx(b1, shadow, iv0, shadow, iv0, tctx)
            biv = xao_intvars_del_mut_syms(muts, biv0)
            d = xao_find_single_diff_prefix(body1, body2, biv, None)
            return (
                (
                    lambda rec:
                        xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, bsh, al_at(rec, 2), tctx)
                )(tail(d))
                if (not (d is None))
                else None
            )
    elif al_equal(body1, body2):
        if (not (al_truthy(xao_proper_list_p(b1)) and al_truthy(xao_valid_let_binds_with_p(b1, None, tctx)))):
            return None
        else:
            muts = xao_collect_setq_vars_list(body1, xao_binds_rhs_setq_syms(b1, None))
            iv0 = xao_intvars_del_mut_syms(muts, int_vars)
            d = xao_find_single_bind_diff_iv(b1, b2, iv0, None)
            return (
                (
                    lambda rec:
                        xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, shadow, al_at(rec, 2), tctx)
                )(tail(d))
                if (not (d is None))
                else None
            )
    else:
        return None

# Congruence step under let*: one body form differs under the final sequential envs, or exactly one
# binding RHS differs under the envs of the bindings before it.
def xao_vstep_letstar(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx):
    b1 = head(tail(from_))
    b2 = head(tail(to))
    body1 = tail(tail(from_))
    body2 = tail(tail(to))
    if al_equal(b1, b2):
        if (not (al_truthy(xao_proper_list_p(b1)) and al_truthy(xao_valid_let_binds_with_p(b1, None, tctx)))):
            return None
        else:
            muts = xao_collect_setq_vars_list(body1, xao_binds_rhs_setq_syms(b1, None))
            iv0 = xao_intvars_del_mut_syms(muts, int_vars)
            bsh, biv = xao_letstar_final_envs_ctx(b1, shadow, iv0, muts, tctx)
            d = xao_find_single_diff_prefix(body1, body2, biv, None)
            return (
                (
                    lambda rec:
                        xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, bsh, al_at(rec, 2), tctx)
                )(tail(d))
                if (not (d is None))
                else None
            )
    elif al_equal(body1, body2):
        if (not (al_truthy(xao_proper_list_p(b1)) and al_truthy(xao_valid_let_binds_with_p(b1, None, tctx)))):
            return None
        else:
            muts = xao_collect_setq_vars_list(body1, xao_binds_rhs_setq_syms(b1, None))
            iv0 = xao_intvars_del_mut_syms(muts, int_vars)
            d = xao_find_letstar_bind_diff_ctx(b1, b2, shadow, iv0, muts, None, tctx)
            return (
                (
                    lambda rec:
                        xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, al_at(rec, 2), al_at(rec, 3), tctx)
                )(tail(d))
                if (not (d is None))
                else None
            )
    else:
        return None

# Congruence step under lambda: params and return prefix must match, and one body form differs under the
# param-shadowed envs.
def xao_vstep_lambda(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx):
    if (not ((xao_proper_list_len(from_) >= 3) and
        al_truthy(xao_list_len_eq(from_, xao_proper_list_len(to))))):
        return None
    else:
        ok1, ps1, rpre1, body1 = xao_split_lambda_parts_with(from_, tctx)
        ok2, ps2, rpre2, body2 = xao_split_lambda_parts_with(to, tctx)
        if (not (al_truthy(ok1) and al_truthy(ok2) and al_equal(ps1, ps2) and al_equal(rpre1, rpre2))):
            return None
        else:
            psh = xao_shadow_add_params(ps1, shadow)
            muts = xao_collect_setq_vars_list(body1, None)
            piv = xao_intvars_del_mut_syms(
                muts,
                xao_intvars_update_binder_params_al(ps1, int_vars, xao_tctx_caller_aliases(tctx))
            )
            d = xao_find_single_diff_prefix(body1, body2, piv, None)
            return (
                (
                    lambda rec:
                        xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, psh, al_at(rec, 2), tctx)
                )(tail(d))
                if (not (d is None))
                else None
            )

# Congruence step under mv-let/bind: identical valid binders, then either the RHS differs or one body form
# differs under the binder-shadowed envs.
def xao_vstep_mv_bind(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx):
    if (not ((xao_proper_list_len(from_) >= 4) and
        al_truthy(xao_list_len_eq(from_, xao_proper_list_len(to))) and
        al_equal(head(tail(from_)), head(tail(to))) and
        al_truthy(xao_proper_list_p(head(tail(from_)))) and
        al_truthy(xao_valid_typed_binders_with_p(head(tail(from_)), tctx)))):
        return None
    else:
        rhs1 = nth(2, from_)
        rhs2 = nth(2, to)
        body1 = tail(tail(tail(from_)))
        body2 = tail(tail(tail(to)))
        if al_equal(body1, body2):
            return xao_verify_one_step_ctx_eff(rhs1, rhs2, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif al_equal(rhs1, rhs2):
            bsh = xao_shadow_add_params(head(tail(from_)), shadow)
            iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(rhs1, None), int_vars)
            biv = xao_bind_update_mv_intvars(head(tail(from_)), rhs1, shadow, int_vars, iv0, tctx)
            d = xao_find_single_diff_prefix(body1, body2, biv, None)
            return (
                (
                    lambda rec:
                        xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, bsh, al_at(rec, 2), tctx)
                )(tail(d))
                if (not (d is None))
                else None
            )
        else:
            return None

# Congruence step under case: either the scrutinee differs, or one clause with the same keys differs in
# exactly one body form.
def xao_vstep_case(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx):
    s1 = head(tail(from_))
    s2 = head(tail(to))
    cs1 = tail(tail(from_))
    cs2 = tail(tail(to))
    if al_equal(cs1, cs2):
        return xao_verify_one_step_ctx_eff(s1, s2, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
    elif al_equal(s1, s2):
        d = xao_find_single_diff_loop(cs1, cs2, None)
        if (d is None):
            return None
        else:
            c1 = head(tail(d))
            c2 = tail(tail(d))
            if (not (pairp(c1) and
                pairp(c2) and
                al_truthy(xao_proper_list_p(c1)) and
                al_truthy(xao_proper_list_p(c2)) and
                pairp(tail(c1)) and
                pairp(tail(c2)) and
                al_equal(head(c1), head(c2)))):
                return None
            else:
                iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(s1, None), int_vars)
                db = xao_find_single_diff_prefix(tail(c1), tail(c2), iv0, None)
                return (
                    (
                        lambda rec:
                            xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, shadow, al_at(rec, 2), tctx)
                    )(tail(db))
                    if (not (db is None))
                    else None
                )
    else:
        return None

# Congruence step under match/recv-match: the scrutinee differs, an :after clause differs in its timeout or
# body, or one same-pattern clause body differs under its pattern-bound envs (a :when guard never changes).
def xao_vstep_match(hd, from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx):
    is_m = al_eq(hd, sym("match"))
    s1 = (head(tail(from_)) if al_truthy(is_m) else None)
    s2 = (head(tail(to)) if al_truthy(is_m) else None)
    cs1 = (tail(tail(from_)) if al_truthy(is_m) else tail(from_))
    cs2 = (tail(tail(to)) if al_truthy(is_m) else tail(to))
    if (al_truthy(is_m) and al_equal(cs1, cs2)):
        return xao_verify_one_step_ctx_eff(s1, s2, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
    elif ((not al_truthy(is_m)) or al_equal(s1, s2)):
        d = xao_find_single_diff_loop(cs1, cs2, None)
        if (d is None):
            return None
        else:
            c1 = head(tail(d))
            c2 = tail(tail(d))
            if (not (pairp(c1) and
                pairp(c2) and
                al_truthy(xao_proper_list_p(c1)) and
                al_truthy(xao_proper_list_p(c2)) and
                pairp(tail(c1)) and
                pairp(tail(c2)))):
                return None
            elif ((not al_truthy(is_m)) and
                pairp(head(c1)) and
                pairp(head(c2)) and
                symbolp(head(head(c1))) and
                al_equal(string_downcase(str(head(head(c1)))), ":after") and
                al_equal(head(head(c1)), head(head(c2)))):
                a1 = head(c1)
                a2 = head(c2)
                if (al_equal(tail(c1), tail(c2)) and
                    pairp(tail(a1)) and
                    pairp(tail(a2)) and
                    al_equal(tail(tail(a1)), tail(tail(a2)))):
                    return xao_verify_one_step_ctx_eff(head(tail(a1)), head(tail(a2)), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
                elif al_equal(a1, a2):
                    iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars_list(tail(a1), None), int_vars)
                    db = xao_find_single_diff_prefix(tail(c1), tail(c2), iv0, None)
                    return (
                        (
                            lambda rec:
                                xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, shadow, al_at(rec, 2), tctx)
                        )(tail(db))
                        if (not (db is None))
                        else None
                    )
                else:
                    return None
            elif (not al_equal(head(c1), head(c2))):
                return (
                    (
                        lambda iv0:
                            xao_t18_vstep_pat(head(c1), head(c2), rule_name, dir, law_map, impure_fns, shadow, iv0, tctx)
                    )((
                            xao_intvars_del_mut_syms(xao_collect_setq_vars(s1, None), int_vars)
                            if al_truthy(is_m)
                            else int_vars
                        ))
                    if al_equal(tail(c1), tail(c2))
                    else None
                )
            else:
                pvars = xao_collect_match_pat_vars(head(c1), None)
                csh = xao_shadow_add_syms(pvars, shadow)
                scrut_ni = (True if (not al_truthy(is_m)) else xao_expr_may_be_non_int_ctx_p(s1, shadow, int_vars, tctx))
                iv0 = (
                    xao_intvars_del_mut_syms(xao_collect_setq_vars(s1, None), int_vars)
                    if al_truthy(is_m)
                    else int_vars
                )
                scrut_k = (
                    xao_scrutinee_pvar_kind_ctx(s1, scrut_ni, shadow, int_vars, tctx)
                    if al_truthy(is_m)
                    else sym("num")
                )
                civ = xao_match_clause_iv(head(c1), (s1 if al_truthy(is_m) else None), scrut_k, shadow, iv0, tctx)
                db = xao_find_single_diff_prefix(tail(c1), tail(c2), civ, None)
                return (
                    (
                        (
                            lambda rec:
                                xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, csh, al_at(rec, 2), tctx)
                        )(tail(db))
                        if (not (pairp(al_at(tail(db), 0)) and
                            symbolp(head(al_at(tail(db), 0))) and
                            al_equal(string_downcase(str(head(al_at(tail(db), 0)))), ":when")))
                        else None
                    )
                    if (not (db is None))
                    else None
                )
    else:
        return None

# Congruence step under cond: exactly one same-length clause differs in one position, never in an else/t
# test.
def xao_vstep_cond(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx):
    d = xao_find_single_diff_prefix(tail(from_), tail(to), int_vars, None)
    if (d is None):
        return None
    else:
        drec = tail(d)
        c1 = al_at(drec, 0)
        c2 = al_at(drec, 1)
        iv0 = al_at(drec, 2)
        if (not (pairp(c1) and
            pairp(c2) and
            al_truthy(xao_proper_list_p(c1)) and
            al_truthy(xao_proper_list_p(c2)) and
            al_truthy(xao_list_len_eq(c1, xao_proper_list_len(c2))))):
            return None
        else:
            dc = xao_find_single_diff_prefix(c1, c2, iv0, None)
            if (dc is None):
                return None
            else:
                crec = tail(dc)
                if (al_equal(al_at(crec, 0), head(c1)) and (al_eq(head(c1), sym("else")) or al_eq(head(c1), True))):
                    return None
                else:
                    return xao_verify_one_step_ctx_eff(al_at(crec, 0), al_at(crec, 1), rule_name, dir, law_map, impure_fns, shadow, al_at(crec, 2), tctx)

# Zero-trust congruence step verifier locating the single rewritten subterm across scoping, control forms, and effect/alias context `tctx`.
def xao_verify_one_step_ctx_eff(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx):
    if al_equal(from_, to):
        return None
    elif al_truthy(xao_verify_root_step_k_ctx(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, None, tctx)):
        return True
    elif (not (pairp(from_) and
        pairp(to) and
        al_truthy(xao_proper_list_p(from_)) and
        al_truthy(xao_proper_list_p(to)) and
        symbolp(head(from_)) and
        al_eq(head(from_), head(to)))):
        return None
    else:
        hd = head(from_)
        if al_eq(hd, sym("quote")):
            return None
        elif al_eq(hd, sym("defvar")):
            return None
        elif al_eq(hd, sym("->>")):
            return None
        elif (al_eq(hd, sym("future")) and
            al_truthy(xao_list_len_eq(from_, 2)) and
            al_truthy(xao_list_len_eq(to, 2))):
            return xao_verify_one_step_ctx_eff(head(tail(from_)), head(tail(to)), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let"))) and
            (xao_proper_list_len(from_) >= 3) and
            al_truthy(xao_list_len_eq(from_, xao_proper_list_len(to)))):
            return xao_vstep_let(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif (al_eq(hd, sym("let*")) and
            (xao_proper_list_len(from_) >= 3) and
            al_truthy(xao_list_len_eq(from_, xao_proper_list_len(to)))):
            return xao_vstep_letstar(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif al_eq(hd, sym("lambda")):
            return xao_vstep_lambda(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif (al_eq(hd, sym("mv-let")) or al_eq(hd, sym("bind"))):
            return xao_vstep_mv_bind(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif (al_eq(hd, sym("case")) and
            (xao_proper_list_len(from_) >= 2) and
            al_truthy(xao_list_len_eq(from_, xao_proper_list_len(to)))):
            return xao_vstep_case(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif ((al_eq(hd, sym("match")) or al_eq(hd, sym("recv-match"))) and
            (xao_proper_list_len(from_) >= (2 if al_eq(hd, sym("match")) else 1)) and
            al_truthy(xao_list_len_eq(from_, xao_proper_list_len(to)))):
            return xao_vstep_match(hd, from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif (al_eq(hd, sym("if-some")) or al_eq(hd, sym("when-some"))):
            return xao_t18_vstep_some(hd, from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif (al_eq(hd, sym("if-match")) or al_eq(hd, sym("when-match"))):
            return xao_t18_vstep_ifmatch(hd, from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif (al_eq(hd, sym("cond")) and al_truthy(xao_list_len_eq(from_, xao_proper_list_len(to)))):
            return xao_vstep_cond(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        elif al_eq(hd, sym("while")):
            iv_w = xao_intvars_del_mut_syms(xao_collect_setq_vars_list(tail(from_), None), int_vars)
            d = xao_find_single_diff_loop(tail(from_), tail(to), None)
            return (
                xao_verify_one_step_ctx_eff(head(tail(d)), tail(tail(d)), rule_name, dir, law_map, impure_fns, shadow, iv_w, tctx)
                if (not (d is None))
                else None
            )
        elif (al_eq(hd, sym("setq")) and
            al_truthy(xao_list_len_eq(from_, 3)) and
            al_truthy(xao_list_len_eq(to, 3)) and
            al_equal(head(tail(from_)), head(tail(to)))):
            return xao_verify_one_step_ctx_eff(nth(2, from_), nth(2, to), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        else:
            d = xao_find_single_diff_prefix(tail(from_), tail(to), int_vars, None)
            return (
                (
                    lambda rec:
                        xao_verify_one_step_ctx_eff(al_at(rec, 0), al_at(rec, 1), rule_name, dir, law_map, impure_fns, shadow, al_at(rec, 2), tctx)
                )(tail(d))
                if (not (d is None))
                else None
            )

# Zero-trust congruence step verifier without extra effect/alias context.
def xao_verify_one_step_ctx(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars):
    return xao_verify_one_step_ctx_eff(from_, to, rule_name, dir, law_map, impure_fns, shadow, int_vars, None)

# Verify a single equational rewrite step under empty lexical shadow and type environments.
def xao_verify_one_step(from_, to, rule_name, dir, law_map, impure_fns):
    return xao_verify_one_step_ctx_eff(from_, to, rule_name, dir, law_map, impure_fns, {}, {}, None)

# Replay and verify a sequential chain of proof steps from source expression to target expression.
def xao_verify_chain_loop(cur, target, steps, law_map, impure_fns, shadow, int_vars):
    return xao_verify_chain_loop_k_ctx(cur, target, steps, law_map, impure_fns, shadow, int_vars, None, None)

# Chain verifier for a def body root of declared class `k` under effect/alias context `tctx`.
def xao_verify_chain_loop_k_ctx(cur, target, steps, law_map, impure_fns, shadow, int_vars, k, tctx):
    if (steps is None):
        return al_equal(cur, target)
    else:
        st = head(steps)
        sfrom = nth(0, st)
        sto = nth(1, st)
        srule = nth(2, st)
        sdir = nth(3, st)
        if (not al_equal(cur, sfrom)):
            return None
        elif (not (al_truthy(xao_verify_one_step_ctx_eff(sfrom, sto, srule, sdir, law_map, impure_fns, shadow, int_vars, tctx)) or
            ((not (k is None)) and
                al_truthy(xao_verify_root_step_k_ctx(sfrom, sto, srule, sdir, law_map, impure_fns, shadow, int_vars, k, tctx))))):
            return None
        else:
            return xao_verify_chain_loop_k_ctx(sto, target, tail(steps), law_map, impure_fns, shadow, int_vars, k, tctx)

# Chain verifier for a def body root of declared class k without extra effect/alias context.
def xao_verify_chain_loop_k(cur, target, steps, law_map, impure_fns, shadow, int_vars, k):
    return xao_verify_chain_loop_k_ctx(cur, target, steps, law_map, impure_fns, shadow, int_vars, k, None)

# Independently verify an entire e-graph proof certificate under a lexical shadow and type context.
def xao_verify_rewrite_ctx(orig_expr, opt_expr, proof_steps, laws, impure_fns, shadow, int_vars):
    if (proof_steps is None):
        return al_equal(orig_expr, opt_expr)
    else:
        law_map = xao_build_law_map(laws)
        return xao_verify_chain_loop(orig_expr, opt_expr, proof_steps, law_map, impure_fns, shadow, int_vars)

# Independently verify an equational proof certificate with an interprocedural impure-function map.
def xao_verify_rewrite_with(orig_expr, opt_expr, proof_steps, laws, impure_fns):
    return xao_verify_rewrite_ctx(orig_expr, opt_expr, proof_steps, laws, impure_fns, {}, {})

# Independently verify an equational proof certificate under default empty environments.
def xao_verify_rewrite(orig_expr, opt_expr, proof_steps, laws):
    return xao_verify_rewrite_ctx(orig_expr, opt_expr, proof_steps, laws, None, {}, {})

# Independently re-check a literal-get rewrite of one expression (`o` rewritten to `n`) by a parallel walk: equal
# subtrees pass, a node the law fires on must map to the rewrite of its selected value, opaque forms must be
# untouched, and every other node must keep its head and arity with each subform re-checked under the binders it
# sees. Any mismatch rejects the whole rewrite of the def.
def xao_litget_verify(o, n, shadow, int_vars, impure_fns) -> bool:
    if al_equal(o, n):
        return True
    elif (not (pairp(o) and al_truthy(xao_proper_list_p(o)))):
        return None
    elif al_truthy(xao_t15_lg_opaque_head_p(head(o))):
        return None
    else:
        v = (xao_t15_litget_step(o, shadow, int_vars, impure_fns) if symbolp(head(o)) else sym("none"))
        if (not al_eq(v, sym("none"))):
            return xao_litget_verify(v, n, shadow, int_vars, impure_fns)
        else:
            return (
                (
                    (
                        (
                            xao_litget_verify_list(tail(o), tail(n), xao_t15_form_shadow(o, shadow), xao_t15_form_iv(o, int_vars), impure_fns)
                            if al_num_eq(xao_proper_list_len(o), xao_proper_list_len(n))
                            else None
                        )
                        if al_equal(head(o), head(n))
                        else None
                    )
                    if al_truthy(xao_proper_list_p(n))
                    else None
                )
                if pairp(n)
                else None
            )

# Pairwise xao-litget-verify over two equal-length lists of forms.
def xao_litget_verify_list(os, ns, shadow, int_vars, impure_fns) -> bool:
    if ((os is None) and (ns is None)):
        return True
    elif (not (pairp(os) and pairp(ns))):
        return None
    elif al_truthy(xao_litget_verify(head(os), head(ns), shadow, int_vars, impure_fns)):
        return xao_litget_verify_list(tail(os), tail(ns), shadow, int_vars, impure_fns)
    else:
        return None

