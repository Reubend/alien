# [Alien pure view (python) | 108 fns, 0 structs | 11 effectful]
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
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Hygienic Result short-circuiting binders for (cons t val) / (cons nil err).
# macro
def xao_let_ok(bnds, *body):
    if (bnds is None):
        if (body is None):
            return None
        elif (tail(body) is None):
            return head(body)
        else:
            return [sym("progn"), *body]
    else:
        b = head(bnds)
        return [sym("let"), [[sym("res#"), nth(1, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], sym("res#"), [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xao-let-ok"), tail(bnds), *body]]]]

# Hygienic Result short-circuiting binder that invokes a custom error handler on failure.
# macro
def xao_let_ok_or(err_fn, bnds, *body):
    if (bnds is None):
        if (body is None):
            return None
        elif (tail(body) is None):
            return head(body)
        else:
            return [sym("progn"), *body]
    else:
        b = head(bnds)
        return [sym("let"), [[sym("res#"), nth(1, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], [err_fn, [sym("cdr"), sym("res#")]], [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xao-let-ok-or"), err_fn, tail(bnds), *body]]]]

# Checked fixnum binary constant-folding helper (single-eval, zero capture).
# macro
def xao_fold_fx_bin(op, a, b):
    return [sym("let"), [[sym("a#"), a], [sym("b#"), b]], [sym("if"), [sym("and"), [sym("xao-fixnum-fits"), sym("a#")], [sym("xao-fixnum-fits"), sym("b#")]], [sym("xao-fold-fixnum-result"), [op, sym("a#"), sym("b#")]], [sym("cons"), None, None]]]

# Concise law builder: quotes name, vars, lhs, rhs, fwd-pure, bwd-pure.
# macro
def xao_def_law(name, is_bidi, vars, lhs, rhs, *opts):
    fp = al_list_head_or(opts, None)
    bp = (head(tail(opts)) if (pairp(opts) and pairp(tail(opts))) else None)
    fr = (nth(2, opts) if (pairp(opts) and pairp(tail(opts)) and pairp(tail(tail(opts)))) else None)
    br = (
        nth(3, opts)
        if (pairp(opts) and
            pairp(tail(opts)) and
            pairp(tail(tail(opts))) and
            pairp(tail(tail(tail(opts)))))
        else None
    )
    return [sym("xao-make-law-ex"), [sym("quote"), name], is_bidi, [sym("quote"), vars], [sym("quote"), lhs], [sym("quote"), rhs], [sym("quote"), fp], [sym("quote"), bp], fr, br]

# Eager self-test runner (runs every form without short-circuiting) + kept check.
# macro
def xao_all_pass(*forms):
    if (forms is None):
        return [sym("not"), None]
    elif (tail(forms) is None):
        return head(forms)
    else:
        return [sym("let"), [[sym("ok#"), head(forms)], [sym("rest#"), [sym("xao-all-pass"), *tail(forms)]]], [sym("and"), sym("ok#"), sym("rest#")]]

# Self-test helper asserting that an expression survives optimization unchanged.
# macro
def xao_st_kept(name, expr, laws):
    return [sym("let"), [[sym("e#"), expr]], [sym("xao-st-check-opt"), name, sym("e#"), sym("e#"), laws]]

# Discovered pure macro (via alien-fmt --discover-macros)
# Check that a form is a proper list of an exact length.
# macro
def xao_list_len_eq(xs, n):
    return [sym("fx="), [sym("xao-proper-list-len"), xs], n]

# List of strings.
type XaoStrList = list[str]

# List of symbols.
type XaoSymList = list[str]

# List of integer e-node / e-class IDs.
type XaoIntList = list[int]

# List of rewrite guard requirements ((var . kind) pairs).
type XaoReqList = list[tuple[str, str]]

# Set of string keys (type parameter scopes, seen theorem/binder names, visited module paths).
type XaoStrSet = dict[str, bool]

# Unique linear builder for string sets.
type XaoUniqStrSet = dict[str, bool]

# Set of symbol keys (built-in law names, relevant ops, impure functions, macro names).
type XaoSymSet = dict[str, bool]

# Unique linear builder for symbol sets.
type XaoUniqSymSet = dict[str, bool]

# Lexical/top-level shadow set: key present means the name is not the builtin; value `t` marks a genuine value
# binding, `'type` a struct/ADT type name that names no runtime value (referencing it traps).
type XaoShadowSet = dict[Any, Any]

# Unique linear builder for lexical/top-level shadow sets (same `t` vs `'type` value convention).
type XaoUniqShadowSet = dict[Any, Any]

# Set of integer node/class IDs (reduced markers, visited extraction classes).
type XaoIntSet = dict[int, bool]

# Unique linear builder for integer ID sets.
type XaoUniqIntSet = dict[int, bool]

# Union-find parent table mapping e-node/e-class IDs to parent IDs.
type XaoIntMap = dict[int, int]

# Unique linear builder for union-find parent tables.
type XaoUniqIntMap = dict[int, int]

# Substitution environment mapping pattern variable symbols to e-class/e-node IDs.
type XaoSymIntMap = dict[str, int]

# Unique linear builder for pattern-variable-to-ID environments.
type XaoUniqSymIntMap = dict[str, int]

# Symbol-keyed map to strings (Lean 4 certificate variable-to-term environment).
type XaoSymStrMap = dict[str, str]

# Symbol-keyed map to arbitrary values (known int/fix/list var info, sexp substitution envs, pred envs).
type XaoSymAnyMap = dict[str, Any]

# Name-indexed map of compiled rewrite law vectors.
type XaoLawMap = dict[str, list[Any]]

# Unique linear builder for name-indexed law maps.
type XaoUniqLawMap = dict[str, list[Any]]

# E-graph raw node table mapping e-node IDs to node-data vectors.
type XaoRawTable = dict[int, list[Any]]

# E-graph hash-cons table mapping canonical e-nodes to canonical e-node IDs.
type XaoHconsMap = dict[Any, int]

# Unique linear builder for e-graph hash-cons tables.
type XaoUniqHconsMap = dict[Any, int]

# E-graph class membership table mapping root class IDs to member node ID lists.
type XaoClassMap = dict[int, XaoIntList]

# Unique linear builder for e-graph class membership tables.
type XaoUniqClassMap = dict[int, XaoIntList]

# Operator index mapping operator symbols to lists of canonical e-node IDs.
type XaoOpnidsMap = dict[str, XaoIntList]

# Unique linear builder for operator-to-node-ID indices.
type XaoUniqOpnidsMap = dict[str, XaoIntList]

# Operator index mapping operator symbols to lists of directed rewrite rule vectors.
type XaoOpRulesMap = dict[str, list[list[Any]]]

# Sparse extraction costs for graphs too large for the packed table.
type XaoSparseCosts = dict[int, tuple[int, int]]

# Unique builder preserves the same cost and node tie-breaks beyond the packed capacity.
type XaoUniqSparseCosts = dict[int, tuple[int, int]]

# Proof-graph adjacency table mapping e-node IDs to incident edge records.
type XaoAdjMap = dict[int, list[list[Any]]]

# Unique linear builder for proof-graph adjacency tables.
type XaoUniqAdjMap = dict[int, list[list[Any]]]

# BFS parent table mapping visited e-node IDs to (parent-nid . (fwd-p . edge)) records.
type XaoBfsParMap = dict[int, tuple[int, tuple[bool, list[Any]]]]

# Unique linear builder for BFS parent tables.
type XaoUniqBfsParMap = dict[int, tuple[int, tuple[bool, list[Any]]]]

# Module export table mapping lowercased module names to exported shadow symbol sets.
type XaoModExports = dict[str, XaoShadowSet]

# CLI options map keyed by option name strings.
type XaoOptsMap = dict[str, Any]

# Write text to stdout without duplicating a trailing newline.
# !caps: !io
def xao_write_stdout(s: str):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif al_num_eq(al_at(s, -1), 10):
        return print(al_sub(s, 0, al_wrap((n - 1))))
    else:
        return print(s)

# Write text to stderr, falling back to stdout if /dev/stderr is absent.
# !caps: (!io !fs)
def xao_write_stderr(s: str):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif (not (sys_stat("/dev/stderr") is None)):
        if al_num_eq(al_at(s, -1), 10):
            return print_err(al_sub(s, 0, al_wrap((n - 1))))
        else:
            return print_err(s)
    else:
        return xao_write_stdout(s)

# Report a fatal xa_opt CLI error to stderr and return exit code 1.
# !caps: (!io !fs)
def xao_err(msg: str) -> int:
    xao_write_stderr(("xa_opt: error: " + msg + "\n"))
    return 1

# Tail-recursively prepend reversed list elements onto a tail (proper list or dotted atom) without stack growth.
def xao_rev_append(rxs, tail_2):
    if (rxs is None):
        return tail_2
    else:
        return xao_rev_append(tail(rxs), cons(head(rxs), tail_2))

# Concatenate two proper lists in O(n) via tail-recursive reverse-append.
def xao_append_fast[A](xs: list[A], ys: list[A]) -> list[A]:
    return xao_rev_append(reverse(xs), ys)

# Check that a value is a proper list whose every element satisfies a checked predicate.
def xao_proper_list_all_p(xs, pred: Callable[[Any], bool]) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and al_truthy(pred(head(xs)))):
        return xao_proper_list_all_p(tail(xs), pred)
    else:
        return None

# Tail-recursive proper-list length counter returning -1 on dotted lists.
def xao_proper_list_len_loop(xs, acc: int) -> int:
    if (xs is None):
        return acc
    elif pairp(xs):
        return xao_proper_list_len_loop(tail(xs), al_wrap((acc + 1)))
    else:
        return -1

# Return the length of a proper list, or -1 if the value is improper/dotted.
def xao_proper_list_len(xs) -> int:
    return xao_proper_list_len_loop(xs, 0)

# Return true if a value is a non-nil symbol.
def xao_non_nil_sym_p(x) -> bool:
    return (symbolp(x) and al_bool((not (x is None))))

# Verify that every element of a proper list is a symbol (used for law variable lists).
def xao_all_symbols_p(xs) -> bool:
    return xao_proper_list_all_p(xs, symbolp)

# Return true if a symbol is a valid effect parameter (!e, not a builtin cap, !pure, unique base, or containing '/').
def xao_eparam_sym_p(x) -> bool:
    return (
        (
            lambda raw:
                (
                    (
                        (
                            (
                                lambda low:
                                    (
                                        al_bool((not al_truthy(xao_cap_name_valid_p(low)))) and
                                        (al_bool((not al_equal(low, "pure"))) and al_bool((not al_truthy(xao_type_fbip_base_p(low)))))
                                    )
                            )(string_downcase(al_sub(raw, 1, al_len(raw))))
                            if (not al_truthy(xao_str_has_slash(raw)))
                            else None
                        )
                        if al_num_eq(al_at(raw, 0), 33)
                        else None
                    )
                    if (al_len(raw) > 1)
                    else None
                )
        )(str(x))
        if al_truthy(xao_non_nil_sym_p(x))
        else None
    )

# Trait names name a Wave-T9C trait, never a builtin type, effect sigil or module-qualified symbol, so a constraint
# naming one of those is malformed and must fail closed rather than silently type-check.
def xao_trait_name_p(x) -> bool:
    return (
        (
            lambda low:
                (
                    al_bool((al_len(low) > 0)) and
                    (
                        al_bool((not al_num_eq(al_at(low, 0), 33))) and
                        (
                            al_bool((not al_truthy(xao_str_has_slash(low)))) and
                            al_bool((not al_truthy(xao_reserved_type_alias_name_p(low))))
                        )
                    )
                )
        )(string_downcase(str(x)))
        if al_truthy(xao_non_nil_sym_p(x))
        else None
    )

# Validate every trait name in a constrained generic binder `(tyvar Trait1 Trait2 ...)`, rejecting
# non-trait names and duplicate trait bounds on the same type variable.
# local
def xao_trait_names_valid_loop(xs, seen) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif (not al_truthy(xao_trait_name_p(head(xs)))):
        return None
    else:
        low = string_downcase(str(head(xs)))
        if (low in seen):
            return None
        else:
            return xao_trait_names_valid_loop(tail(xs), map_put(seen, low, True))

# Recognize a Wave-T9C constrained generic binder `(tyvar Trait1 ...)` in a def header tail; empty or
# 1-element lists, non-symbol members, builtin types in trait position, or duplicate trait bounds are rejected.
def xao_fn_hdr_constraint_p(x) -> bool:
    return (
        (
            (
                (xao_trait_names_valid_loop(tail(x), {}) if al_truthy(xao_non_nil_sym_p(head(x))) else None)
                if pairp(tail(x))
                else None
            )
            if al_truthy(xao_proper_list_p(x))
            else None
        )
        if pairp(x)
        else None
    )

# Reduce a header-tail entry to the binder it introduces: the tyvar of a `(tyvar TraitName)` constraint, else itself.
def xao_fn_hdr_param_binder(p):
    if pairp(p):
        return head(p)
    else:
        return p

# Validate generic type, constrained `(tyvar TraitName)`, and effect parameter symbols in a function header,
# rejecting empty, duplicate, and invalid ! names.
def xao_fn_hdr_params_valid_loop(xs, seen) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    else:
        p0 = head(xs)
        cstr = pairp(p0)
        p = xao_fn_hdr_param_binder(p0)
        if ((al_truthy(cstr) and (not al_truthy(xao_fn_hdr_constraint_p(p0)))) or
            (not al_truthy(xao_non_nil_sym_p(p)))):
            return None
        else:
            low = string_downcase(str(p))
            if al_num_eq(al_len(low), 0):
                return None
            elif al_num_eq(al_at(low, 0), 58):
                return None
            elif al_truthy(xao_str_has_slash(low)):
                return None
            elif (low in seen):
                return None
            elif al_num_eq(al_at(low, 0), 33):
                if ((not al_truthy(cstr)) and al_truthy(xao_eparam_sym_p(p))):
                    return xao_fn_hdr_params_valid_loop(tail(xs), map_put(seen, low, True))
                else:
                    return None
            elif al_truthy(xao_reserved_type_alias_name_p(low)):
                return None
            else:
                return xao_fn_hdr_params_valid_loop(tail(xs), map_put(seen, low, True))

# Tail-recursively extract either value type params (want-eff=nil) or effect params (want-eff=t) from a header tail,
# reporting a constrained `(tyvar TraitName)` binder as the plain value type param `tyvar`.
def xao_fn_hdr_filter_params_loop(xs, want_eff: bool, acc):
    if (xs is None):
        return reverse(acc)
    else:
        p0 = head(xs)
        is_eff = (xao_sym_bang_p(p0) if (not pairp(p0)) else None)
        return xao_fn_hdr_filter_params_loop(tail(xs), want_eff, (cons(xao_fn_hdr_param_binder(p0), acc) if al_eq(is_eff, want_eff) else acc))

# Validate a def/def-/defun/defun-local header: a non-empty symbol or (name p1 ...) of unique type, constrained
# `(tyvar TraitName)`, and effect params, optionally followed by a non-empty Wave-T15 `:where` constraint tail.
def xao_fn_hdr_valid_p(hdr):
    if (al_truthy(xao_non_nil_sym_p(hdr)) and (al_len(str(hdr)) > 0)):
        return True
    elif (pairp(hdr) and
        al_truthy(xao_proper_list_p(hdr)) and
        al_truthy(xao_non_nil_sym_p(head(hdr))) and
        (al_len(str(head(hdr))) > 0) and
        pairp(tail(hdr)) and
        pairp(xao_t15_hdr_pre(tail(hdr))) and
        al_truthy(xao_fn_hdr_params_valid_loop(xao_t15_hdr_pre(tail(hdr)), {})) and
        al_truthy(xao_t15_hdr_where_ok_p(tail(hdr)))):
        return True
    else:
        return None

# Extract the function name symbol from a plain or parameterized (name p1 ...) function header, or nil if invalid.
def xao_fn_hdr_name(hdr):
    if al_truthy(xao_fn_hdr_valid_p(hdr)):
        if pairp(hdr):
            return head(hdr)
        else:
            return hdr
    else:
        return None

# Extract value type parameters (excluding !e effect params, constrained binders reduced to their tyvar) from a
# parameterized function header, or nil.
def xao_fn_hdr_tparams(hdr):
    if (pairp(hdr) and al_truthy(xao_fn_hdr_valid_p(hdr))):
        return xao_fn_hdr_filter_params_loop(xao_t15_hdr_pre(tail(hdr)), None, None)
    else:
        return None

# Extract !e effect parameters from a parameterized function header, or nil.
def xao_fn_hdr_eparams(hdr):
    if (pairp(hdr) and al_truthy(xao_fn_hdr_valid_p(hdr))):
        return xao_fn_hdr_filter_params_loop(xao_t15_hdr_pre(tail(hdr)), True, None)
    else:
        return None

# Prepend an element onto a list only if not already present (preserving membership uniqueness).
def xao_add_uniq_elem[A](x: A, xs: list[A]) -> list[A]:
    if al_truthy(member(x, xs)):
        return xs
    else:
        return cons(x, xs)

# Prepend a symbol onto a list only if not already present.
def xao_add_uniq_sym(s: str, xs: XaoSymList) -> XaoSymList:
    return xao_add_uniq_elem(s, xs)

# Check whether an integer falls within Alien's signed 61-bit tagged fixnum range.
def xao_fixnum_fits(n):
    return (numberp(n) and (al_bool((n >= -1152921504606846976)) and al_bool((n <= 1152921504606846975))))

# Compute clamped non-negative elapsed milliseconds since a sys-time-ns timestamp.
# !caps: !io
def xao_ms_since(t0):
    dt = (sys_time_ns() - t0)
    if (dt < 0):
        return 0
    else:
        return al_div(dt, 1000000)

# Format a nanosecond duration as milliseconds with one decimal place.
def xao_format_ms(dt_ns):
    safe_dt = (0 if (dt_ns < 0) else dt_ns)
    tenths = al_div((safe_dt + 50000), 100000)
    whole = al_div(tenths, 10)
    frac = (tenths % 10)
    return (str(whole) + "." + str(frac))

# Accumulate an unsigned decimal integer in signed 61-bit fixnum range, returning nil on invalid bytes or overflow.
def xao_parse_uint_loop(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            d = al_wrap((c - 48))
            if ((acc > 115292150460684697) or (al_num_eq(acc, 115292150460684697) and (d > 5))):
                return None
            else:
                return xao_parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
        else:
            return None

# Parse a non-empty unsigned decimal string for CLI integer flags (--iters, --node-cap).
def xao_parse_uint(s):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    else:
        return xao_parse_uint_loop(s, 0, n, 0)

# Find the index of the final '/' byte in a path string, or -1 if none.
def xao_last_slash(s, i):
    if (i < 0):
        return -1
    elif al_num_eq(al_at(s, i), 47):
        return i
    else:
        return xao_last_slash(s, al_wrap((i - 1)))

# Return the parent directory of a file path (used to locate sibling imported modules).
def xao_dirname(path):
    n = al_len(path)
    idx = xao_last_slash(path, al_wrap((n - 1)))
    if (idx < 0):
        return "."
    elif al_num_eq(idx, 0):
        return "/"
    else:
        return al_sub(path, 0, idx)

# Join a directory path and filename with a single slash separator.
def xao_path_join(dir, name):
    n = al_len(dir)
    if al_num_eq(n, 0):
        return name
    elif al_num_eq(al_at(dir, -1), 47):
        return (dir + name)
    else:
        return (dir + "/" + name)

# Return true if path exists and is not a directory according to sys-stat.
# !caps: !fs-ro
def xao_regular_file_p(path):
    st = sys_stat(path)
    return (al_bool((not (st is None))) and al_bool((not al_truthy(nth(3, st)))))

# Stat a path safely under xa-try, returning #(ok stat) on success or #(err msg) on I/O errors (EACCES/ELOOP).
# !caps: (!fs-ro !try)
def xao_try_stat(path: str):
    return xa_try((lambda : sys_stat(path)))

# Probe whether path is an existing regular file, returning t, nil, or 'err on a stat I/O failure.
# !caps: (!fs-ro !try)
def xao_mod_file_probe(path: str):
    r = xao_try_stat(path)
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return sym("err")
    else:
        st = al_at(r, 1)
        return (al_bool((not (st is None))) and al_bool(al_num_eq((nth(2, st) & 61440), 32768)))

# Return true if path exists and is a regular file (S_IFREG) according to sys-stat.
# !caps: (!fs-ro !try)
def xao_mod_file_p(path: str) -> bool:
    return al_eq(xao_mod_file_probe(path), True)

# Return true if path exists and is a directory according to sys-stat, failing closed on stat I/O errors.
# !caps: (!fs-ro !try)
def xao_dir_p(path: str) -> bool:
    r = xao_try_stat(path)
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return None
    else:
        st = al_at(r, 1)
        return (al_bool((not (st is None))) and al_bool((not (nth(3, st) is None))))

# Byte-scan loop checking for ASCII control bytes (< 32 or 127) in CLI paths.
def xao_has_bad_path_ctrl_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return None
    else:
        c = al_at(s, i)
        if ((c < 32) or al_num_eq(c, 127)):
            return True
        else:
            return xao_has_bad_path_ctrl_loop(s, al_wrap((i + 1)), n)

# Return true if a CLI path contains ASCII control bytes.
def xao_has_bad_path_ctrl_p(s: str) -> bool:
    return xao_has_bad_path_ctrl_loop(s, 0, al_len(s))

# Validate every --lib-dir entry is non-empty, control-char-free, and an existing directory; return nil or an error message.
# !caps: (!fs-ro !try)
def xao_validate_lib_dirs(dirs: XaoStrList) -> Any:
    if (dirs is None):
        return None
    else:
        ld = head(dirs)
        if (al_num_eq(al_len(ld), 0) or al_truthy(xao_has_bad_path_ctrl_p(ld))):
            return ("--lib-dir is invalid: " + ld)
        elif (not al_truthy(xao_dir_p(ld))):
            return ("--lib-dir is not an existing directory: " + ld)
        else:
            return xao_validate_lib_dirs(tail(dirs))

# Return true if path is a regular file with at least one execute permission bit set.
# !caps: !fs-ro
def xao_executable_p(path):
    st = sys_stat(path)
    return (
        al_bool((not (st is None))) and
        (al_bool((not al_truthy(nth(3, st)))) and al_bool((not al_num_eq((nth(2, st) & 73), 0))))
    )

# Push vector elements in reverse index order onto an explicit traversal stack.
def xao_push_vec_elems[A](v: list[A], idx: int, stk: list[A]) -> list[A]:
    if (idx < 0):
        return stk
    else:
        return xao_push_vec_elems(v, al_wrap((idx - 1)), cons(al_at(v, idx), stk))

# Count atom children directly and queue only nested lists, treating a dotted tail as another atom.
def xao_ast_size_spine(xs, stk, acc: int) -> int:
    if (xs is None):
        return xao_ast_size_loop(stk, acc)
    elif (not pairp(xs)):
        return xao_ast_size_loop(stk, al_wrap((acc + 1)))
    else:
        e = head(xs)
        if (pairp(e) and (not al_eq(head(e), sym("quote")))):
            return xao_ast_size_spine(tail(xs), cons(e, stk), acc)
        else:
            return xao_ast_size_spine(tail(xs), stk, al_wrap((acc + 1)))

# Count queued, unquoted lists without allocating worklist cells for their atoms.
def xao_ast_size_loop(stk, acc: int) -> int:
    if (stk is None):
        return acc
    else:
        return xao_ast_size_spine(head(stk), tail(stk), acc)

# Compute the AST node count of a single expression for cost and stats reporting.
def xao_ast_size(expr) -> int:
    if (pairp(expr) and (not al_eq(head(expr), sym("quote")))):
        return xao_ast_size_spine(expr, None, 0)
    else:
        return 1

# Sum AST node counts across a list of top-level forms.
def xao_prog_ast_size_loop(forms, acc):
    if (forms is None):
        return acc
    else:
        return xao_prog_ast_size_loop(tail(forms), al_wrap((acc + xao_ast_size(head(forms)))))

# Compute total AST node count across an entire program for --stats.
def xao_prog_ast_size(forms):
    return xao_prog_ast_size_loop(forms, 0)

# f64 literals. The e-graph hash-conses leaves with `equal`, which identifies 0.0 with -0.0 (and never matches NaN), so
# a raw f64 atom would let two different literals share one e-class. Literals are therefore carried through the
# optimizer as the pure private call (%f64 "<canonical text>") -- distinct text, distinct leaf -- and turned back into
# f64 atoms by xao-fl-dec before anything is printed. No built-in law rewrites an f64 expression: every arithmetic law
# demands a proven fixnum/integer operand, and the folder only folds integer literals.
def xao_fl_enc(s):
    return [sym("%f64"), f64_to_str(f64(s))]

# Recognize the internal (%f64 "<text>") wrapper used to keep float leaves distinct in the e-graph.
def xao_fl_form_p(x):
    return (
        pairp(x) and
        (
            al_eq(head(x), sym("%f64")) and
            (pairp(tail(x)) and (stringp(head(tail(x))) and al_bool((tail(tail(x)) is None))))
        )
    )

# The encoding must be unforgeable: user symbols whose name starts with "%f64" are escaped by inserting a "~" after that
# prefix ("%f64" -> "%f64~", "%f64~" -> "%f64~~", "%f64x" -> "%f64~x"), so the bare symbol %f64 (and the print-time
# sentinels %f64pinf / %f64ninf) can only ever come from the encoder itself. Escaping is injective and undone on decode.
def xao_f64_pfx_p(n, k):
    return (
        stringp(n) and
        (
            al_bool((al_len(n) >= k)) and
            (
                al_bool(al_num_eq(al_at(n, 0), 37)) and
                (
                    al_bool(al_num_eq(al_at(n, 1), 102)) and
                    (
                        al_bool(al_num_eq(al_at(n, 2), 54)) and
                        (
                            al_bool(al_num_eq(al_at(n, 3), 52)) and
                            (al_bool(al_num_eq(k, 4)) or al_bool(al_num_eq(al_at(n, 4), 126)))
                        )
                    )
                )
            )
        )
    )

# Fast byte-scan helper looking for any `%f64` substring starting at `i` via `bytes-find-byte` on `'%'`.
def xao_str_has_f64_pfx_loop(s, i, n):
    if (al_wrap((i + 4)) > n):
        return None
    else:
        hit = bytes_find_byte(s, i, 37)
        if ((hit < 0) or (al_wrap((hit + 4)) > n)):
            return None
        elif (al_num_eq(al_at(s, al_wrap((hit + 1))), 102) and
            al_num_eq(al_at(s, al_wrap((hit + 2))), 54) and
            al_num_eq(al_at(s, al_wrap((hit + 3))), 52)):
            return True
        else:
            return xao_str_has_f64_pfx_loop(s, al_wrap((hit + 1)), n)

# Quick pre-check for whether serialized text contains `%f64` so the print-mode float fixup pass can be skipped when absent.
def xao_str_has_f64_pfx_p(s):
    return xao_str_has_f64_pfx_loop(s, 0, al_len(s))

# Escape user symbols starting with "%f64" by inserting '~' so the internal float wrapper is unforgeable.
def xao_esc_sym(x):
    n = str(x)
    if al_truthy(xao_f64_pfx_p(n, 4)):
        return string_to_symbol(("%f64~" + al_sub(n, 4, al_len(n))))
    else:
        return x

# Undo the "%f64~" escape on user symbols when decoding ASTs back to external form.
def xao_unesc_sym(x):
    n = str(x)
    if al_truthy(xao_f64_pfx_p(n, 5)):
        return string_to_symbol(("%f64" + al_sub(n, 5, al_len(n))))
    else:
        return x

# Decoders. mode 1 ("compare"): real f64 atoms (inf included), symbols unescaped -- equals the compiler reader's output.
# mode 0 ("print"): +-inf become the symbols %f64pinf / %f64ninf and escaped symbols stay escaped; xao-format-out then
# prints and rewrites those tokens to the literals 1e999 / -1e999 (format-program would print a bare, unreadable inf).
def xao_fl_lit(text, mode):
    if (al_num_eq(mode, 0) and al_equal(text, "inf")):
        return sym("%f64pinf")
    elif (al_num_eq(mode, 0) and al_equal(text, "-inf")):
        return sym("%f64ninf")
    else:
        return f64(text)

# Check whether any element of a vector AST node requires float-wrapper decoding or `%f64~` symbol unescaping.
def xao_needs_dec_vec_p(v, i, mode):
    if (i < 0):
        return None
    elif al_truthy(xao_needs_dec_loop([al_at(v, i)], mode)):
        return True
    else:
        return xao_needs_dec_vec_p(v, al_wrap((i - 1)), mode)

# Worklist scan checking whether an AST contains any `%f64` float wrapper (or escaped `%f64~` symbol in compare mode) so unchanged trees avoid rebuilding.
def xao_needs_dec_loop(stk, mode):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if al_truthy(xao_fl_form_p(x)):
            return True
        elif pairp(x):
            return xao_needs_dec_loop(cons(head(x), cons(tail(x), rem)), mode)
        elif vecp(x):
            if al_truthy(xao_needs_dec_vec_p(x, al_wrap((al_len(x) - 1)), mode)):
                return True
            else:
                return xao_needs_dec_loop(rem, mode)
        elif (al_num_eq(mode, 1) and symbolp(x) and al_truthy(xao_f64_pfx_p(str(x), 5))):
            return True
        else:
            return xao_needs_dec_loop(rem, mode)

# Self-tail-recursive O(1)-stack float-wrapper decoder over explicit list/vector continuation frames.
# Frame kinds: 0 list spine #(0 tail rev-acc), 1 dotted tail #(1 rev-acc), 2 vector #(2 vec idx rev-acc).
# local
def xao_fl_dec_work(ret_p: bool, val, stk: list[list[Any]], mode: int):
    if al_truthy(ret_p):
        if (stk is None):
            return val
        else:
            fr = head(stk)
            rest = tail(stk)
            k = al_at(fr, 0)
            if al_num_eq(k, 0):
                tail_2 = al_at(fr, 1)
                acc = cons(val, al_at(fr, 2))
                if al_truthy(xao_fl_form_p(tail_2)):
                    return xao_fl_dec_work(True, xao_rev_append(acc, xao_fl_lit(head(tail(tail_2)), mode)), rest, mode)
                elif pairp(tail_2):
                    return xao_fl_dec_work(None, head(tail_2), cons([0, tail(tail_2), acc], rest), mode)
                elif (tail_2 is None):
                    return xao_fl_dec_work(True, reverse(acc), rest, mode)
                else:
                    return xao_fl_dec_work(None, tail_2, cons([1, acc], rest), mode)
            elif al_num_eq(k, 1):
                return xao_fl_dec_work(True, xao_rev_append(al_at(fr, 1), val), rest, mode)
            else:
                v = al_at(fr, 1)
                i = al_at(fr, 2)
                acc = cons(val, al_at(fr, 3))
                if (i < 0):
                    return xao_fl_dec_work(True, vec(*acc), rest, mode)
                else:
                    return xao_fl_dec_work(None, al_at(v, i), cons([2, v, al_wrap((i - 1)), acc], rest), mode)
    elif al_truthy(xao_fl_form_p(val)):
        return xao_fl_dec_work(True, xao_fl_lit(head(tail(val)), mode), stk, mode)
    elif pairp(val):
        return xao_fl_dec_work(None, head(val), cons([0, tail(val), None], stk), mode)
    elif vecp(val):
        n = al_len(val)
        if al_num_eq(n, 0):
            return xao_fl_dec_work(True, val, stk, mode)
        else:
            return xao_fl_dec_work(None, al_at(val, al_wrap((n - 1))), cons([2, val, al_wrap((n - 2)), None], stk), mode)
    elif (al_num_eq(mode, 1) and symbolp(val)):
        return xao_fl_dec_work(True, xao_unesc_sym(val), stk, mode)
    else:
        return xao_fl_dec_work(True, val, stk, mode)

# Decode `(%f64 <text>)` wrappers back into `f64` literals (or print sentinels) and unescape `%f64~` symbols in O(1) stack.
def xao_fl_dec_m_core(x, mode):
    return xao_fl_dec_work(None, x, None, mode)

# Recursively decode internal float wrappers and symbol escapes in compare (1) or print (0) mode.
def xao_fl_dec_m(x, mode):
    if al_truthy(xao_needs_dec_loop([x], mode)):
        return xao_fl_dec_m_core(x, mode)
    else:
        return x

# Decode an optimizer AST back into compiler-equivalent S-expressions with real f64 atoms.
def xao_fl_dec(x):
    return xao_fl_dec_m(x, 1)

# ---- print-back: format-program on the print-mode tree, then a string/|sym|-aware token rewrite ----
# Return true if a byte delimits S-expression atoms during print-back token fixup.
def xao_tok_delim_p(c):
    return (
        al_bool(al_num_eq(c, 32)) or
        (
            al_bool(al_num_eq(c, 9)) or
            (
                al_bool(al_num_eq(c, 10)) or
                (
                    al_bool(al_num_eq(c, 13)) or
                    (
                        al_bool(al_num_eq(c, 40)) or
                        (
                            al_bool(al_num_eq(c, 41)) or
                            (
                                al_bool(al_num_eq(c, 59)) or
                                (
                                    al_bool(al_num_eq(c, 34)) or
                                    (al_bool(al_num_eq(c, 39)) or (al_bool(al_num_eq(c, 44)) or al_bool(al_num_eq(c, 96))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Advance past a line comment up to the terminating newline or end of text.
def xao_skip_comment(s: str, i: int, n: int) -> int:
    if (i >= n):
        return n
    elif al_num_eq(al_at(s, i), 10):
        return i
    else:
        return xao_skip_comment(s, al_wrap((i + 1)), n)

# Scan forward to the next delimiter byte to isolate one printed atom token.
def xao_tok_end(s, i, n):
    if ((i < n) and (not al_truthy(xao_tok_delim_p(al_at(s, i))))):
        return xao_tok_end(s, al_wrap((i + 1)), n)
    else:
        return i

# Scan past a double-quoted string literal (honoring backslash escapes) during print-back fixup.
def xao_str_end(s, i, n):
    if (i >= n):
        return n
    elif al_num_eq(al_at(s, i), 92):
        return xao_str_end(s, al_wrap((i + 2)), n)
    elif al_num_eq(al_at(s, i), 34):
        return al_wrap((i + 1))
    else:
        return xao_str_end(s, al_wrap((i + 1)), n)

# Scan past a |...| bar-quoted symbol (honoring backslash escapes), returning -1 if unterminated.
def xao_bar_end(s, i, n):
    if (i >= n):
        return -1
    elif al_num_eq(al_at(s, i), 92):
        return xao_bar_end(s, al_wrap((i + 2)), n)
    elif al_num_eq(al_at(s, i), 124):
        return al_wrap((i + 1))
    else:
        return xao_bar_end(s, al_wrap((i + 1)), n)

# Rewrite print-mode inf sentinels to readable 1e999/-1e999 literals and unescape %f64~ atoms.
def xao_rewrite_atom(tok):
    if al_equal(tok, "%f64pinf"):
        return "1e999"
    elif al_equal(tok, "%f64ninf"):
        return "-1e999"
    elif al_truthy(xao_f64_pfx_p(tok, 5)):
        return ("%f64" + al_sub(tok, 5, al_len(tok)))
    else:
        return tok

# Append the pending unmodified source slice followed by a rewritten token into the string-builder accumulator.
def xao_fixup_flush(s, start, end, repl, acc):
    acc1 = (cons(al_sub(s, start, end), acc) if (end > start) else acc)
    return cons(repl, acc1)

# String- and |sym|-aware post-pass rewriting print-mode float sentinels without altering literal text.
def xao_fixup_loop(s, i, n, start, acc):
    if (i >= n):
        if ((acc is None) and al_num_eq(start, 0)):
            return s
        else:
            acc1 = (cons(al_sub(s, start, n), acc) if (start < n) else acc)
            return bytes_concat(reverse(acc1))
    else:
        c = al_at(s, i)
        if al_num_eq(c, 34):
            return xao_fixup_loop(s, xao_str_end(s, al_wrap((i + 1)), n), n, start, acc)
        elif al_num_eq(c, 59):
            return xao_fixup_loop(s, xao_skip_comment(s, al_wrap((i + 1)), n), n, start, acc)
        elif al_num_eq(c, 124):
            e = xao_bar_end(s, al_wrap((i + 1)), n)
            if (e < 0):
                return xao_fixup_loop(s, n, n, start, acc)
            elif ((al_wrap((e - i)) >= 7) and
                al_num_eq(al_at(s, al_wrap((i + 1))), 37) and
                al_num_eq(al_at(s, al_wrap((i + 2))), 102) and
                al_num_eq(al_at(s, al_wrap((i + 3))), 54) and
                al_num_eq(al_at(s, al_wrap((i + 4))), 52) and
                al_num_eq(al_at(s, al_wrap((i + 5))), 126)):
                repl = ("|%f64" + al_sub(s, al_wrap((i + 6)), al_wrap((e - 1))) + "|")
                return xao_fixup_loop(s, e, n, e, xao_fixup_flush(s, start, i, repl, acc))
            else:
                return xao_fixup_loop(s, e, n, start, acc)
        elif al_truthy(xao_tok_delim_p(c)):
            return xao_fixup_loop(s, al_wrap((i + 1)), n, start, acc)
        elif al_num_eq(c, 37):
            e = xao_tok_end(s, i, n)
            tok = al_sub(s, i, e)
            rtok = xao_rewrite_atom(tok)
            if al_eq(rtok, tok):
                return xao_fixup_loop(s, e, n, start, acc)
            else:
                return xao_fixup_loop(s, e, n, e, xao_fixup_flush(s, start, i, rtok, acc))
        else:
            return xao_fixup_loop(s, xao_tok_end(s, i, n), n, start, acc)

# Render optimized AST forms to readable Alien source with exact f64 and escaped-symbol round-tripping.
def xao_format_out(forms):
    txt = format_program(xao_fl_dec_m(forms, 0))
    if al_truthy(xao_str_has_f64_pfx_p(txt)):
        return xao_fixup_loop(txt, 0, al_len(txt), 0, None)
    else:
        return txt

# Reader: the compiler's own builtin parse-lisp (authoritative: |...| symbols, strings, comments, #( ), quotes, dots and
# f64 literals all tokenize exactly as the compiler does). f64 atoms are then carried as (%f64 "text") leaves (see above).
def xao_needs_enc_vec_p(v, i, check_sym):
    if (i < 0):
        return None
    elif al_truthy(xao_needs_enc_loop([al_at(v, i)], check_sym)):
        return True
    else:
        return xao_needs_enc_vec_p(v, al_wrap((i - 1)), check_sym)

# Worklist scan checking whether an AST contains any `f64` value (or `%f64`-prefixed symbol when `check-sym` is set) so float-free trees skip encoding.
def xao_needs_enc_loop(stk, check_sym):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if pairp(x):
            return xao_needs_enc_loop(cons(head(x), cons(tail(x), rem)), check_sym)
        elif f64p(x):
            return True
        elif (al_truthy(check_sym) and symbolp(x)):
            if al_truthy(xao_f64_pfx_p(str(x), 4)):
                return True
            else:
                return xao_needs_enc_loop(rem, check_sym)
        elif vecp(x):
            if al_truthy(xao_needs_enc_vec_p(x, al_wrap((al_len(x) - 1)), check_sym)):
                return True
            else:
                return xao_needs_enc_loop(rem, check_sym)
        else:
            return xao_needs_enc_loop(rem, check_sym)

# Self-tail-recursive O(1)-stack float-wrapper encoder over explicit list/vector continuation frames.
# Frame kinds: 0 list spine #(0 tail rev-acc), 1 dotted tail #(1 rev-acc), 2 vector #(2 vec idx rev-acc).
# local
def xao_enc_work(ret_p: bool, val, stk: list[list[Any]]):
    if al_truthy(ret_p):
        if (stk is None):
            return val
        else:
            fr = head(stk)
            rest = tail(stk)
            k = al_at(fr, 0)
            if al_num_eq(k, 0):
                tail_2 = al_at(fr, 1)
                acc = cons(val, al_at(fr, 2))
                if pairp(tail_2):
                    return xao_enc_work(None, head(tail_2), cons([0, tail(tail_2), acc], rest))
                elif (tail_2 is None):
                    return xao_enc_work(True, reverse(acc), rest)
                elif f64p(tail_2):
                    return xao_enc_work(True, xao_rev_append(acc, xao_fl_enc(tail_2)), rest)
                else:
                    return xao_enc_work(None, tail_2, cons([1, acc], rest))
            elif al_num_eq(k, 1):
                return xao_enc_work(True, xao_rev_append(al_at(fr, 1), val), rest)
            else:
                v = al_at(fr, 1)
                i = al_at(fr, 2)
                acc = cons(val, al_at(fr, 3))
                if (i < 0):
                    return xao_enc_work(True, vec(*acc), rest)
                else:
                    return xao_enc_work(None, al_at(v, i), cons([2, v, al_wrap((i - 1)), acc], rest))
    elif pairp(val):
        return xao_enc_work(None, head(val), cons([0, tail(val), None], stk))
    elif vecp(val):
        n = al_len(val)
        if al_num_eq(n, 0):
            return xao_enc_work(True, val, stk)
        else:
            return xao_enc_work(None, al_at(val, al_wrap((n - 1))), cons([2, val, al_wrap((n - 2)), None], stk))
    elif f64p(val):
        return xao_enc_work(True, [sym("%f64"), f64_to_str(val)], stk)
    elif symbolp(val):
        return xao_enc_work(True, xao_esc_sym(val), stk)
    else:
        return xao_enc_work(True, val, stk)

# Wrap `f64` literals as `(%f64 <text>)` and escape `%f64`-prefixed user symbols in O(1) call stack.
def xao_enc_core(x):
    return xao_enc_work(None, x, None)

# Encode an AST for e-graph rewriting only when a fast pre-scan finds floats or (if `check-sym`) `%f64`-prefixed symbols.
def xao_enc_with_hint(x, check_sym):
    if al_truthy(xao_needs_enc_loop([x], check_sym)):
        return xao_enc_core(x)
    else:
        return x

# Unquoted dotted code (a . b) is not a program the optimizer can walk: return the first offending form, else nil.
def xao_proper_list_p(l):
    if (l is None):
        return True
    elif pairp(l):
        return xao_proper_list_p(tail(l))
    else:
        return None

# Push the elements of a list onto the improper-check worklist as (form . qq-depth) items.
def xao_improper_push(xs, d: int, stk):
    if pairp(xs):
        return xao_improper_push(tail(xs), d, cons(cons(head(xs), d), stk))
    else:
        return stk

# Push the elements of a vector (quasiquote templates evaluate unquotes inside #(...)) at qq depth d.
def xao_improper_push_vec(v, i: int, d: int, stk):
    if (i < 0):
        return stk
    else:
        return xao_improper_push_vec(v, al_wrap((i - 1)), d, cons(cons(al_at(v, i), d), stk))

# True when a code list spine is proper and does not end in an encoded dotted float tail (the reader's (a . 1.5)).
def xao_code_spine_ok_p(l) -> bool:
    if (l is None):
        return True
    elif (not pairp(l)):
        return None
    elif al_truthy(xao_fl_form_p(l)):
        return None
    else:
        return xao_code_spine_ok_p(tail(l))

# Accept a defmacro parameter list that is proper or ends in a dotted rest symbol `(a . rest)`, as the compiler does
# (an encoded dotted float tail `(a . 1.5)` is not a rest symbol).
def xao_macro_params_ok_p(ps):
    if (ps is None):
        return True
    elif al_truthy(xao_fl_form_p(ps)):
        return None
    elif pairp(ps):
        return xao_macro_params_ok_p(tail(ps))
    else:
        return (symbolp(ps) and al_bool((not al_eq(ps, True))))

# Push case/match/recv-match clauses as code while skipping their data slots (case keys, match patterns); a
# recv-match `((:after ms) ...)` head is code. Returns the new worklist, or (nil . clause) for a malformed clause.
def xao_improper_push_clauses(cls, kind: str, stk):
    if (not pairp(cls)):
        return cons(True, stk)
    elif (not pairp(head(cls))):
        return xao_improper_push_clauses(tail(cls), kind, stk)
    else:
        cl = head(cls)
        after_p = (
            al_eq(kind, sym("recv-match")) and
            (
                pairp(head(cl)) and
                (symbolp(head(head(cl))) and al_equal(string_downcase(str(head(head(cl)))), ":after"))
            )
        )
        if (not al_truthy(xao_code_spine_ok_p(cl))):
            return cons(None, cl)
        else:
            s0 = (
                xao_t18_improper_push_pat(head(cl), stk)
                if (al_eq(kind, sym("match")) or (al_eq(kind, sym("recv-match")) and (not al_truthy(after_p))))
                else stk
            )
            return xao_improper_push_clauses(tail(cls), kind, xao_improper_push((cl if al_truthy(after_p) else tail(cl)), 0, s0))

# Check one quasiquote template node at depth d >= 1: dotted data is fine, (unquote x) at depth 1 is code again.
def xao_improper_qq(x, d: int, rest, macros: Any):
    hd = head(x)
    if al_eq(hd, sym("quasiquote")):
        if al_truthy(xao_code_spine_ok_p(tail(x))):
            return xao_improper_loop(xao_improper_push(tail(x), al_wrap((d + 1)), rest), macros)
        else:
            return x
    elif (al_eq(hd, sym("unquote")) or al_eq(hd, sym("unquote-splicing"))):
        if al_truthy(xao_code_spine_ok_p(tail(x))):
            return xao_improper_loop(xao_improper_push(tail(x), al_wrap((d - 1)), rest), macros)
        else:
            return x
    else:
        return xao_improper_loop(cons(cons(head(x), d), cons(cons(tail(x), d), rest)), macros)

# Iterative worklist of (form . qq-depth) items: depth 0 is code where dotted lists are rejected, depth > 0 is
# quasiquote template data (dotted allowed). Data slots are skipped: quote, case keys, match patterns, defmacro rest
# params and the arguments of calls headed by a name in `macros`.
def xao_improper_loop(stack, macros: Any):
    if (stack is None):
        return None
    else:
        it = head(stack)
        x = head(it)
        d = tail(it)
        rest = tail(stack)
        if vecp(x):
            return xao_improper_loop((xao_improper_push_vec(x, al_wrap((al_len(x) - 1)), d, rest) if (d > 0) else rest), macros)
        elif (not pairp(x)):
            return xao_improper_loop(rest, macros)
        elif al_truthy(xao_fl_form_p(x)):
            return xao_improper_loop(rest, macros)
        elif (d > 0):
            return xao_improper_qq(x, d, rest, macros)
        elif al_eq(head(x), sym("quote")):
            if al_truthy(xao_code_spine_ok_p(tail(x))):
                return xao_improper_loop(rest, macros)
            else:
                return x
        elif al_eq(head(x), sym("quasiquote")):
            return xao_improper_qq(x, 0, rest, macros)
        elif (al_eq(head(x), sym("defmacro")) and
            al_truthy(xao_code_spine_ok_p(x)) and
            pairp(tail(x)) and
            pairp(tail(tail(x)))):
            if al_truthy(xao_macro_params_ok_p(nth(2, x))):
                return xao_improper_loop(xao_improper_push(tail(tail(tail(x))), 0, rest), macros)
            else:
                return nth(2, x)
        elif (al_eq(head(x), sym("case")) or
            al_eq(head(x), sym("match")) or
            al_eq(head(x), sym("recv-match"))):
            if (not al_truthy(xao_code_spine_ok_p(x))):
                return x
            else:
                recv = al_eq(head(x), sym("recv-match"))
                stk1 = (cons(cons(head(tail(x)), 0), rest) if ((not al_truthy(recv)) and pairp(tail(x))) else rest)
                pc = xao_improper_push_clauses((tail(x) if al_truthy(recv) else (tail(tail(x)) if pairp(tail(x)) else None)), head(x), stk1)
                if al_truthy(head(pc)):
                    return xao_improper_loop(tail(pc), macros)
                else:
                    return tail(pc)
        elif (al_eq(head(x), sym("if-match")) or al_eq(head(x), sym("when-match"))):
            if (not al_truthy(xao_code_spine_ok_p(x))):
                return x
            else:
                s1 = (
                    xao_t18_improper_push_pat(head(tail(x)), xao_improper_push(tail(tail(x)), 0, rest))
                    if pairp(tail(x))
                    else rest
                )
                return xao_improper_loop(s1, macros)
        elif (symbolp(head(x)) and al_truthy(xao_reader_macro_p(head(x), macros))):
            if al_truthy(xao_code_spine_ok_p(x)):
                return xao_improper_loop(rest, macros)
            else:
                return x
        else:
            return xao_improper_walk(x, rest, x, macros)

# Traverse one code list spine looking for a non-nil dotted tail outside quote.
def xao_improper_walk(l, rest, whole, macros: Any):
    if pairp(l):
        if al_truthy(xao_fl_form_p(l)):
            return whole
        else:
            return xao_improper_walk(tail(l), cons(cons(head(l), 0), rest), whole, macros)
    elif (l is None):
        return xao_improper_loop(rest, macros)
    else:
        return whole

# Return the first improper (dotted) code form in a program treating calls to `macros` as data, or nil if none.
def xao_improper_code_m(forms: list[Any], macros: Any):
    return xao_improper_loop(xao_improper_push(forms, 0, None), macros)

# Return the first unquoted improper (dotted) code form in a program (no macro knowledge), or nil if none.
def xao_improper_code(forms):
    return xao_improper_code_m(forms, {})

# the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
def xao_lc_first(msg):
    if (stringp(msg) and (al_len(msg) > 0)):
        return (string_downcase(al_sub(msg, 0, 1)) + al_sub(msg, 1, al_len(msg)))
    else:
        return msg

# Parse Alien source via pure builtin try-parse-lisp and encode f64 leaves for the e-graph.
def xao_parse_lisp(src: str) -> tuple[bool, Any]:
    r = try_parse_lisp(src)
    if al_eq(al_at(r, 0), sym("ok")):
        return cons(True, xao_enc_with_hint(al_at(r, 1), al_bool((bytes_find_byte(src, 0, 37) >= 0))))
    else:
        return cons(None, xao_lc_first(al_at(r, 1)))

# Thread-last (->>) step heads the compiler's xa-mac-thread-bad-head-p rejects (One Reader parity; a bound `t` is a
# valid step, only `nil` is refused separately).
def xao_thread_bad_head_p(hn: str) -> bool:
    return (
        al_equal(hn, "quote") or
        (
            al_equal(hn, "__xa_vec_lit") or
            (
                al_equal(hn, "if") or
                (
                    al_equal(hn, "cond") or
                    (
                        al_equal(hn, "pack-dyn") or
                        (
                            al_equal(hn, "case") or
                            (
                                al_equal(hn, "match") or
                                (
                                    al_equal(hn, "recv-match") or
                                    (
                                        al_equal(hn, "if-some") or
                                        (
                                            al_equal(hn, "when-some") or
                                            (
                                                al_equal(hn, "if-match") or
                                                (
                                                    al_equal(hn, "when-match") or
                                                    (
                                                        al_equal(hn, "let") or
                                                        (
                                                            al_equal(hn, "let*") or
                                                            (
                                                                al_equal(hn, "par-let") or
                                                                (
                                                                    al_equal(hn, "mv-let") or
                                                                    (
                                                                        al_equal(hn, "bind") or
                                                                        (
                                                                            al_equal(hn, "lambda") or
                                                                            (
                                                                                al_equal(hn, "progn") or
                                                                                (
                                                                                    al_equal(hn, "and") or
                                                                                    (
                                                                                        al_equal(hn, "or") or
                                                                                        (
                                                                                            al_equal(hn, "def") or
                                                                                            (
                                                                                                al_equal(hn, "defun") or
                                                                                                (
                                                                                                    al_equal(hn, "def-") or
                                                                                                    (
                                                                                                        al_equal(hn, "defun-local") or
                                                                                                        (
                                                                                                            al_equal(hn, "struct") or
                                                                                                            (
                                                                                                                al_equal(hn, "defstruct") or
                                                                                                                (
                                                                                                                    al_equal(hn, "data") or
                                                                                                                    (
                                                                                                                        al_equal(hn, "newtype") or
                                                                                                                        (
                                                                                                                            al_equal(hn, "module") or
                                                                                                                            (
                                                                                                                                al_equal(hn, "import") or
                                                                                                                                (
                                                                                                                                    al_equal(hn, "export") or
                                                                                                                                    (
                                                                                                                                        al_equal(hn, "setq") or
                                                                                                                                        (
                                                                                                                                            al_equal(hn, "defvar") or
                                                                                                                                            (
                                                                                                                                                al_equal(hn, "while") or
                                                                                                                                                (
                                                                                                                                                    al_equal(hn, "with-arena") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(hn, "catch-return") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(hn, "return-val") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(hn, "values") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(hn, "future") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(hn, "map") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(hn, "->>") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(hn, "quasiquote") or
                                                                                                                                                                                (al_equal(hn, "unquote") or (al_equal(hn, "unquote-splicing") or al_equal(hn, "defmacro")))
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
        )
    )

# Validate ->> steps across a list of expressions, returning the first error string or nil.
def xao_check_thread_list(xs, macros: Any):
    if (xs is None):
        return None
    else:
        err = xao_check_thread_expr(head(xs), macros)
        if (err is None):
            return xao_check_thread_list(tail(xs), macros)
        else:
            return err

# Validate ->> steps inside unquoted expressions nested within a quasiquoted vector literal.
def xao_check_thread_qq_vec(v, i: int, n: int, depth: int, macros: Any):
    if (i >= n):
        return None
    else:
        err = xao_check_thread_qq(al_at(v, i), depth, macros)
        if (err is None):
            return xao_check_thread_qq_vec(v, al_wrap((i + 1)), n, depth, macros)
        else:
            return err

# Validate ->> steps inside unquoted expressions nested within a quasiquoted list.
def xao_check_thread_qq_list(xs, depth: int, macros: Any):
    if (xs is None):
        return None
    else:
        err = xao_check_thread_qq(head(xs), depth, macros)
        if (err is None):
            return xao_check_thread_qq_list(tail(xs), depth, macros)
        else:
            return err

# Track quasiquote nesting depth and validate ->> forms only when unquoted back to depth 0.
def xao_check_thread_qq(e, depth: int, macros: Any):
    if vecp(e):
        return xao_check_thread_qq_vec(e, 0, al_len(e), depth, macros)
    elif (not pairp(e)):
        return None
    elif al_truthy(xao_fl_form_p(e)):
        return None
    elif (symbolp(head(e)) and al_eq(head(e), sym("quasiquote"))):
        if al_truthy(xao_proper_list_p(tail(e))):
            return xao_check_thread_qq_list(tail(e), al_wrap((depth + 1)), macros)
        else:
            return None
    elif (symbolp(head(e)) and
        (al_eq(head(e), sym("unquote")) or al_eq(head(e), sym("unquote-splicing")))):
        if al_truthy(xao_proper_list_p(tail(e))):
            if (depth <= 1):
                return xao_check_thread_list(tail(e), macros)
            else:
                return xao_check_thread_qq_list(tail(e), al_wrap((depth - 1)), macros)
        else:
            return None
    else:
        err = xao_check_thread_qq(head(e), depth, macros)
        if (err is None):
            return xao_check_thread_qq(tail(e), depth, macros)
        else:
            return err

# Validate every pipeline step of a ->> form against forbidden heads and malformed step shapes. The compiler never
# macro-expands a step head, so step arguments are code even when the head names a macro.
def xao_check_thread_steps(steps, macros: Any):
    if (steps is None):
        return None
    else:
        st = head(steps)
        if symbolp(st):
            if ((st is None) or al_truthy(xao_thread_bad_head_p(string_downcase(str(st))))):
                return ("Invalid ->> step: " + format_sexp(xao_fl_dec(st)))
            else:
                return xao_check_thread_steps(tail(steps), macros)
        elif (pairp(st) and (not al_truthy(xao_fl_form_p(st))) and al_truthy(xao_proper_list_p(st))):
            shd = head(st)
            if ((pairp(shd) and (not al_truthy(xao_fl_form_p(shd)))) or
                (symbolp(shd) and
                    (not (shd is None)) and
                    (not al_truthy(xao_thread_bad_head_p(string_downcase(str(shd))))))):
                err = xao_check_thread_list(st, macros)
                if (err is None):
                    return xao_check_thread_steps(tail(steps), macros)
                else:
                    return err
            else:
                return ("Invalid ->> step: " + format_sexp(xao_fl_dec(st)))
        else:
            return ("Invalid ->> step: " + format_sexp(xao_fl_dec(st)))

# Validate ->> steps in the RHS expressions of let/let*/par-let bindings.
def xao_check_thread_bnds(bnds, macros: Any):
    if (bnds is None):
        return None
    else:
        b = head(bnds)
        if (pairp(b) and al_truthy(xao_proper_list_p(b)) and al_num_eq(xao_proper_list_len(b), 2)):
            err = xao_check_thread_expr(head(tail(b)), macros)
            if (err is None):
                return xao_check_thread_bnds(tail(bnds), macros)
            else:
                return err
        else:
            return xao_check_thread_bnds(tail(bnds), macros)

# Validate ->> steps across all clauses of a cond form.
def xao_check_thread_cond(cls, macros: Any):
    if (cls is None):
        return None
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xao_proper_list_p(cl))):
            err = xao_check_thread_list(cl, macros)
            if (err is None):
                return xao_check_thread_cond(tail(cls), macros)
            else:
                return err
        else:
            return xao_check_thread_cond(tail(cls), macros)

# Validate ->> steps across case branch bodies while skipping match key lists.
def xao_check_thread_case(cls, macros: Any):
    if (cls is None):
        return None
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xao_proper_list_p(cl))):
            err = xao_check_thread_list(tail(cl), macros)
            if (err is None):
                return xao_check_thread_case(tail(cls), macros)
            else:
                return err
        else:
            return xao_check_thread_case(tail(cls), macros)

# Validate ->> steps across match :when guards and clause bodies while skipping patterns.
def xao_check_thread_match(cls, macros: Any):
    if (cls is None):
        return None
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xao_proper_list_p(cl)) and pairp(tail(cl))):
            de = xao_t18_check_thread_pat(head(cl), macros)
            if (not (de is None)):
                return de
            else:
                rest = tail(cl)
                if (symbolp(head(rest)) and
                    al_equal(string_downcase(str(head(rest))), ":when") and
                    pairp(tail(rest)) and
                    pairp(tail(tail(rest)))):
                    err = xao_check_thread_expr(head(tail(rest)), macros)
                    if (err is None):
                        err2 = xao_check_thread_list(tail(tail(rest)), macros)
                        if (err2 is None):
                            return xao_check_thread_match(tail(cls), macros)
                        else:
                            return err2
                    else:
                        return err
                else:
                    err = xao_check_thread_list(rest, macros)
                    if (err is None):
                        return xao_check_thread_match(tail(cls), macros)
                    else:
                        return err
        else:
            return xao_check_thread_match(tail(cls), macros)

# Validate ->> steps across recv-match timeout expressions, :when guards, and branch bodies.
def xao_check_thread_recv(cls, macros: Any):
    if (cls is None):
        return None
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xao_proper_list_p(cl)))):
            return xao_check_thread_recv(tail(cls), macros)
        elif (pairp(head(cl)) and
            symbolp(head(head(cl))) and
            al_truthy((
                lambda kw:
                    (al_equal(kw, ":after") or al_equal(kw, ":timeout"))
            )(string_downcase(str(head(head(cl))))))):
            err = (xao_check_thread_expr(head(tail(head(cl))), macros) if pairp(tail(head(cl))) else None)
            if (err is None):
                err2 = xao_check_thread_list(tail(cl), macros)
                if (err2 is None):
                    return xao_check_thread_recv(tail(cls), macros)
                else:
                    return err2
            else:
                return err
        else:
            err = xao_check_thread_match([cl], macros)
            if (err is None):
                return xao_check_thread_recv(tail(cls), macros)
            else:
                return err

# Validate ->> forms recursively within an expression, respecting quoting and special binding forms; the
# arguments of a known macro call are unevaluated syntax handed to the macro, so they are never checked.
def xao_check_thread_expr(expr, macros: Any):
    if (not pairp(expr)):
        return None
    elif al_truthy(xao_fl_form_p(expr)):
        return None
    elif (not al_truthy(xao_proper_list_p(expr))):
        return None
    else:
        hd = head(expr)
        args = tail(expr)
        if (not symbolp(hd)):
            return xao_check_thread_list(expr, macros)
        elif al_truthy(xao_reader_macro_p(hd, macros)):
            return None
        else:
            hn = string_downcase(str(hd))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return None
            elif al_equal(hn, "quasiquote"):
                if pairp(args):
                    return xao_check_thread_qq(head(args), 1, macros)
                else:
                    return None
            elif al_equal(hn, "->>"):
                if (args is None):
                    return "Syntax error: ->> requires at least 1 argument"
                else:
                    err = xao_check_thread_expr(head(args), macros)
                    if (err is None):
                        return xao_check_thread_steps(tail(args), macros)
                    else:
                        return err
            elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
                pairp(args) and
                al_truthy(xao_proper_list_p(head(args)))):
                err = xao_check_thread_bnds(head(args), macros)
                if (err is None):
                    return xao_check_thread_list(tail(args), macros)
                else:
                    return err
            elif ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and pairp(args) and pairp(tail(args))):
                err = xao_check_thread_expr(head(tail(args)), macros)
                if (err is None):
                    return xao_check_thread_list(tail(tail(args)), macros)
                else:
                    return err
            elif (al_equal(hn, "lambda") and pairp(args)):
                rest = tail(args)
                if (pairp(rest) and
                    symbolp(head(rest)) and
                    al_equal(string_downcase(str(head(rest))), "->") and
                    pairp(tail(rest)) and
                    pairp(tail(tail(rest)))):
                    return xao_check_thread_list(tail(tail(rest)), macros)
                else:
                    return xao_check_thread_list(rest, macros)
            elif al_equal(hn, "cond"):
                return xao_check_thread_cond(args, macros)
            elif (al_equal(hn, "case") and pairp(args)):
                err = xao_check_thread_expr(head(args), macros)
                if (err is None):
                    return xao_check_thread_case(tail(args), macros)
                else:
                    return err
            elif (al_equal(hn, "pack-dyn") and al_truthy(xao_list_len_eq_fast(args, 2))):
                return xao_check_thread_expr(head(tail(args)), macros)
            elif (al_equal(hn, "match") and pairp(args)):
                err = xao_check_thread_expr(head(args), macros)
                if (err is None):
                    return xao_check_thread_match(tail(args), macros)
                else:
                    return err
            elif al_equal(hn, "recv-match"):
                return xao_check_thread_recv(args, macros)
            elif (al_equal(hn, "if-some") or al_equal(hn, "when-some")):
                return xao_t18_check_thread_some(args, macros)
            elif (al_equal(hn, "if-match") or al_equal(hn, "when-match")):
                return xao_t18_check_thread_ifmatch(args, macros)
            else:
                return xao_check_thread_list(args, macros)

# Validate ->> steps inside inline parameter refinement predicates.
def xao_check_thread_params(ps, macros: Any):
    if (ps is None):
        return None
    else:
        p = head(ps)
        if (pairp(p) and al_truthy(xao_proper_list_p(p)) and al_num_eq(xao_proper_list_len(p), 3)):
            err = xao_check_thread_expr(nth(2, p), macros)
            if (err is None):
                return xao_check_thread_params(tail(ps), macros)
            else:
                return err
        else:
            return xao_check_thread_params(tail(ps), macros)

# Validate ->> steps in a defun tail with in-scope type/effect params: at most one `-> ret` (its refinement predicate
# checked) and one capability slot are skipped exactly like xao-split-def-parts, then the whole remaining tail is code.
def xao_check_thread_def_rest_with_eff(rest, tpset, epset, macros: Any):
    has_ret = (
        pairp(rest) and
        (
            symbolp(head(rest)) and
            (
                al_equal(string_downcase(str(head(rest))), "->") and
                (pairp(tail(rest)) and pairp(tail(tail(rest))))
            )
        )
    )
    pred = (
        tail(xao_split_ret_refinement_with_eff(head(tail(rest)), tpset, epset))
        if al_truthy(has_ret)
        else None
    )
    err0 = (None if (pred is None) else xao_check_thread_expr(pred, macros))
    rem0 = (tail(tail(rest)) if al_truthy(has_ret) else rest)
    rem1 = (
        tail(rem0)
        if (pairp(rem0) and pairp(tail(rem0)) and al_truthy(xao_cap_slot_p(head(rem0))))
        else rem0
    )
    if (err0 is None):
        return xao_check_thread_list(rem1, macros)
    else:
        return err0

# Validate ->> steps across all top-level and module forms, skipping type/struct/data/import/export declarations
# and the unevaluated arguments of calls to the known macros in `macros`.
def xao_check_thread_top(forms, macros: Any):
    if (forms is None):
        return None
    else:
        f = head(forms)
        err = (xao_check_thread_expr(f, macros) if ((not pairp(f)) or (not al_truthy(xao_proper_list_p(f))) or (not symbolp(head(f)))) else (
            lambda hn:
                (None if (al_equal(hn, "struct") or
                    al_equal(hn, "defstruct") or
                    al_equal(hn, "data") or
                    al_equal(hn, "newtype") or
                    al_equal(hn, "type") or
                    al_equal(hn, "import") or
                    al_equal(hn, "export")) else (xao_check_thread_top(tail(tail(f)), macros) if (al_equal(hn, "module") and pairp(tail(f))) else ((
                    lambda tpset:
                        (
                            lambda epset:
                                (
                                    lambda pe:
                                        (
                                            xao_check_thread_def_rest_with_eff(tail(tail(tail(f))), tpset, epset, macros)
                                            if (pe is None)
                                            else pe
                                        )
                                )(xao_check_thread_params(nth(2, f), macros))
                        )(xao_eparams_set(xao_fn_hdr_eparams(head(tail(f))), {}))
                )(xao_tparams_set(xao_fn_hdr_tparams(head(tail(f))), {})) if ((al_equal(hn, "def") or
                        al_equal(hn, "defun") or
                        al_equal(hn, "def-") or
                        al_equal(hn, "defun-local")) and
                    (xao_proper_list_len(f) >= 4) and
                    al_truthy(xao_fn_hdr_valid_p(head(tail(f)))) and
                    al_truthy(xao_proper_list_p(nth(2, f)))) else (xao_check_thread_list(tail(tail(tail(f))), macros) if (al_equal(hn, "defmacro") and (xao_proper_list_len(f) >= 4)) else (xao_check_thread_list(tail(tail(tail(f))), macros) if ((al_equal(hn, "law") or al_equal(hn, "bidi-law") or al_equal(hn, "verify-theorem")) and
                    (xao_proper_list_len(f) >= 5)) else (xao_check_thread_expr(nth(2, f), macros) if (al_equal(hn, "defvar") and al_num_eq(xao_proper_list_len(f), 3)) else xao_check_thread_expr(f, macros)))))))
        )(string_downcase(str(head(f)))))
        if (err is None):
            return xao_check_thread_top(tail(forms), macros)
        else:
            return err

# Clean error message for the first improper (dotted) code form found by xao-improper-code-m.
def xao_improper_msg(bad) -> str:
    if (pairp(bad) and al_eq(head(bad), sym("quote"))):
        return "malformed quote: improper argument list"
    else:
        return ("improper (dotted) list outside quote: " + format_sexp(xao_fl_dec(bad)))

# The lenient reader treats every non-reserved symbol in the input as a possible macro head.
# Check that case on demand rather than collecting, sorting and filtering the whole symbol set.
def xao_reader_macro_p(hd, macros: Any) -> bool:
    if (macros is None):
        return (al_bool((not (hd is None))) and al_bool((not al_truthy(xao_macro_reserved_p(hd)))))
    else:
        return al_bool((hd in macros))

# Reader core: builtin parse plus a first, lenient dotted-code check (any non-reserved head may be a macro, so only
# special-form structure is checked), enough for import resolution to walk the forms safely.
def xao_parse_program_raw(src: str) -> tuple[bool, Any]:
    r = xao_parse_lisp(src)
    if (head(r) is None):
        return r
    else:
        bad = xao_improper_code_m(tail(r), None)
        if (bad is None):
            return r
        else:
            return cons(None, xao_improper_msg(bad))

# Names the compiler refuses as defmacro names (xa-umac-reserved-p), so a call headed by one is never a macro call.
def xao_macro_reserved_p(s) -> bool:
    hn = string_downcase(str(s))
    n = al_len(hn)
    return (
        al_equal(hn, "nil") or
        (
            al_equal(hn, "t") or
            (
                al_equal(hn, "quote") or
                (
                    al_equal(hn, "quasiquote") or
                    (
                        al_equal(hn, "unquote") or
                        (
                            al_equal(hn, "unquote-splicing") or
                            (
                                al_equal(hn, "if") or
                                (
                                    al_equal(hn, "cond") or
                                    (
                                        al_equal(hn, "pack-dyn") or
                                        (
                                            al_equal(hn, "case") or
                                            (
                                                al_equal(hn, "match") or
                                                (
                                                    al_equal(hn, "recv-match") or
                                                    (
                                                        al_equal(hn, "if-some") or
                                                        (
                                                            al_equal(hn, "when-some") or
                                                            (
                                                                al_equal(hn, "if-match") or
                                                                (
                                                                    al_equal(hn, "when-match") or
                                                                    (
                                                                        al_equal(hn, "let") or
                                                                        (
                                                                            al_equal(hn, "let*") or
                                                                            (
                                                                                al_equal(hn, "par-let") or
                                                                                (
                                                                                    al_equal(hn, "mv-let") or
                                                                                    (
                                                                                        al_equal(hn, "bind") or
                                                                                        (
                                                                                            al_equal(hn, "lambda") or
                                                                                            (
                                                                                                al_equal(hn, "progn") or
                                                                                                (
                                                                                                    al_equal(hn, "and") or
                                                                                                    (
                                                                                                        al_equal(hn, "or") or
                                                                                                        (
                                                                                                            al_equal(hn, "def") or
                                                                                                            (
                                                                                                                al_equal(hn, "defun") or
                                                                                                                (
                                                                                                                    al_equal(hn, "def-") or
                                                                                                                    (
                                                                                                                        al_equal(hn, "defun-local") or
                                                                                                                        (
                                                                                                                            al_equal(hn, "defmacro") or
                                                                                                                            (
                                                                                                                                al_equal(hn, "struct") or
                                                                                                                                (
                                                                                                                                    al_equal(hn, "defstruct") or
                                                                                                                                    (
                                                                                                                                        al_equal(hn, "data") or
                                                                                                                                        (
                                                                                                                                            al_equal(hn, "newtype") or
                                                                                                                                            (
                                                                                                                                                al_equal(hn, "module") or
                                                                                                                                                (
                                                                                                                                                    al_equal(hn, "import") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(hn, "export") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(hn, "law") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(hn, "bidi-law") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(hn, "verify-theorem") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(hn, "requires") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(hn, "ensures") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(hn, "decreases") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(hn, "setq") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(hn, "defvar") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(hn, "while") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(hn, "with-arena") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(hn, "catch-return") or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(hn, "return-val") or
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_equal(hn, "values") or
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_equal(hn, "future") or
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_equal(hn, "map") or
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_equal(hn, "->>") or
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (al_bool((n >= 5)) and al_equal(al_sub(hn, 0, 5), "__xa_")) or
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (al_bool((n >= 6)) and al_equal(al_sub(hn, 0, 6), "__xam_")) or
                                                                                                                                                                                                                                (al_bool((n >= 7)) and al_equal(al_sub(hn, 0, 7), "xa-std-"))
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

# Post-resolution source checks (dotted code, then ->> shapes) outside macro-call arguments; returns an error or nil.
# When the guard keeps the program verbatim (unresolved import, external or local strict mode) any non-reserved head
# may be an unseen macro, so only special-form structure is checked.
def xao_check_res(forms: list[Any], src: str, res: list[Any]) -> Any:
    sc = xao_mg_scan_toplevel(forms, None, al_at(res, 0))
    fc = al_or(al_at(res, 1), lambda: al_or(al_at(res, 4), lambda: head(sc)))
    macros = (None if al_truthy(fc) else tail(sc))
    bad = (None if al_truthy(fc) else xao_improper_code_m(forms, macros))
    if (not (bad is None)):
        return xao_improper_msg(bad)
    elif (not (al_truthy(xao_str_contains_p(src, ">>")) or al_truthy(xao_str_contains_p(src, "|")))):
        return None
    else:
        return xao_check_thread_top(forms, macros)

# Program reader: like xao-parse-lisp, but unquoted dotted code and malformed ->> are clean errors. File-system
# free: in-file macros are known and any import counts as unresolved (the CLI uses xao-parse-program-file).
def xao_parse_program(src: str) -> tuple[bool, Any]:
    r = xao_parse_program_raw(src)
    if (head(r) is None):
        return r
    else:
        forms = tail(r)
        res = [
            xao_mg_collect(forms, None, None, {}),
            al_bool((not (xao_mg_imports(forms, None) is None))),
            None,
            None,
            None
        ]
        err = xao_check_res(forms, src, res)
        if (err is None):
            return r
        else:
            return cons(None, err)

