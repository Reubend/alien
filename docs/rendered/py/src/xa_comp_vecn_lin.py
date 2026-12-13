# [Alien pure view (python) | 120 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Identifies the compound slot; atomic counts and type parameter terms are unchanged.
def xa_vlin_p(x):
    return (pairp(x) and al_equal(head(x), "lin"))

# Gives every variable an identity independent of its diagnostic spelling.
def xa_vlin_key(v):
    if al_truthy(xa_vecn_len_var_p(v)):
        k = xa_gtyp_uv_key(nth(1, v))
        return (("un:" if numberp(k) else "us:") + str(k))
    elif al_truthy(xa_vecn_len_rigid_p(v)):
        return ("r:" + xa_std_format_sexp(nth(1, v)))
    else:
        return ("s:" + v)

# Expands a valid slot into its constant and coefficient list for bounded arithmetic.
def xa_vlin_parts(x):
    if al_truthy(xa_vlin_p(x)):
        return tail(x)
    elif al_truthy(xa_vecn_int_lit_p(x)):
        return [x, None]
    elif (stringp(x) or al_truthy(xa_vecn_len_var_p(x)) or al_truthy(xa_vecn_len_rigid_p(x))):
        return [0, [cons(x, 1)]]
    else:
        return None

# Checks signed bounds without negating an arbitrary input first.
def xa_vlin_in_bound_p(x, lim):
    return (
        (al_bool((x >= (0 - lim))) and al_bool((x <= lim)))
        if al_truthy(xa_vecn_int_lit_p(x))
        else None
    )

# Adds signed coefficients by identity and drops zero terms immediately; `vk` is `v`'s identity key, computed once
# per insertion by the caller rather than on every step of the sorted walk.
def xa_vlin_insert(v, vk, c, ts, acc):
    if al_equal(c, 0):
        return cons(True, xa_append_fast(reverse(acc), ts))
    elif (ts is None):
        return cons(True, reverse(cons(cons(v, c), acc)))
    else:
        e = head(ts)
        ek = xa_vlin_key(head(e))
        if al_truthy(xa_rec_str_lt(vk, ek)):
            return cons(True, xa_append_fast(reverse(cons(cons(v, c), acc)), ts))
        elif al_truthy(xa_rec_str_lt(ek, vk)):
            return xa_vlin_insert(v, vk, c, tail(ts), cons(e, acc))
        else:
            n = (c + tail(e))
            if (xa_vlin_in_bound_p(n, 1073741824) is None):
                return None
            elif al_equal(n, 0):
                return cons(True, xa_append_fast(reverse(acc), tail(ts)))
            else:
                return cons(True, xa_append_fast(reverse(cons(cons(v, n), acc)), tail(ts)))

# Merges a bounded list of terms; a tagged result distinguishes cancellation from overflow.
def xa_vlin_insert_all(xs, ts):
    if (xs is None):
        return cons(True, ts)
    else:
        v = head(head(xs))
        c = tail(head(xs))
        r = (
            xa_vlin_insert(v, xa_vlin_key(v), c, ts, None)
            if al_truthy(xa_vlin_in_bound_p(c, 1073741824))
            else None
        )
        if (r is None):
            return None
        else:
            return xa_vlin_insert_all(tail(xs), tail(r))

# Checks the canonical coefficient budget after cancellations have been folded.
def xa_vlin_coeffs_in_bound_p(ts, lim):
    if (ts is None):
        return True
    elif al_truthy(xa_vlin_in_bound_p(tail(head(ts)), lim)):
        return xa_vlin_coeffs_in_bound_p(tail(ts), lim)
    else:
        return None

# Collapses a canonical coefficient list to an atomic slot whenever possible.
def xa_vlin_collapse(c, ts):
    if (ts is None):
        return c
    elif (al_equal(c, 0) and (tail(ts) is None) and al_equal(tail(head(ts)), 1)):
        return head(head(ts))
    else:
        return ["lin", c, ts]

# Canonicalizes a sum, widening rather than returning an over-budget inferred slot.
def xa_vlin_pack(c, terms):
    if (al_truthy(xa_vlin_in_bound_p(c, 1048576)) and (xa_list_len(terms) <= 16)):
        r = xa_vlin_insert_all(terms, None)
        if (al_truthy(r) and al_truthy(xa_vlin_coeffs_in_bound_p(tail(r), 1048576))):
            return xa_vlin_collapse(c, tail(r))
        else:
            return None
    else:
        return None

# Scales already bounded work terms; no unchecked wide multiplication can reach the compiler.
def xa_vlin_scale_terms(ts, k, acc):
    if (ts is None):
        return cons(True, reverse(acc))
    else:
        n = (k * tail(head(ts)))
        if al_truthy(xa_vlin_in_bound_p(n, 1073741824)):
            return xa_vlin_scale_terms(tail(ts), k, (acc if al_equal(n, 0) else cons(cons(head(head(ts)), n), acc)))
        else:
            return None

# Combines work forms before imposing the final canonical scale limit.
def xa_vlin_work_add(a, b):
    if (al_truthy(a) and al_truthy(b)):
        c = (head(a) + head(b))
        r = xa_vlin_insert_all(nth(1, b), nth(1, a))
        if (al_truthy(r) and al_truthy(xa_vlin_in_bound_p(c, 1073741824)) and (xa_list_len(tail(r)) <= 16)):
            return [c, tail(r)]
        else:
            return None
    else:
        return None

# Scales a work form within the intermediate limit, not the final declaration limit.
def xa_vlin_work_scale(a, k):
    if (al_truthy(a) and al_truthy(xa_vlin_in_bound_p(k, 1073741824))):
        c = (head(a) * k)
        r = xa_vlin_scale_terms(nth(1, a), k, None)
        if (al_truthy(r) and al_truthy(xa_vlin_in_bound_p(c, 1073741824))):
            return [c, tail(r)]
        else:
            return None
    else:
        return None

# Reifies a work result only when it is small enough to remain a static slot.
def xa_vlin_work_slot(w):
    if (al_truthy(w) and
        al_truthy(xa_vlin_in_bound_p(head(w), 1048576)) and
        al_truthy(xa_vlin_coeffs_in_bound_p(nth(1, w), 1048576))):
        return xa_vlin_collapse(head(w), nth(1, w))
    else:
        return None

# Computes a bounded affine sum for length inference.
def xa_vlin_add(a, b):
    return xa_vlin_work_slot(xa_vlin_work_add(xa_vlin_parts(a), xa_vlin_parts(b)))

# Computes a bounded affine difference for inference and entailment.
def xa_vlin_sub(a, b):
    return xa_vlin_work_slot(xa_vlin_work_add(xa_vlin_parts(a), xa_vlin_work_scale(xa_vlin_parts(b), -1)))

# Computes a bounded affine multiple for length inference.
def xa_vlin_scale(a, k):
    return xa_vlin_work_slot(xa_vlin_work_scale(xa_vlin_parts(a), k))

# C7 keeps budget failures identical across the parser and canonicalizer.
def xa_vlin_budget_error(expr):
    raise RuntimeError(("Type error: length " + (xa_std_format_sexp(expr) + " exceeds the length budget")))

# Names a negative literal or folded constant in a C1 diagnostic.
def xa_vlin_negative_error(n):
    raise RuntimeError(("Type error: length " + (str(n) + " is negative")))

# Scans operand nodes and source variable names, even variables that later cancel.
def xa_vlin_scan(pending, count, names, expr, signed):
    if (pending is None):
        ks = xa_avl_keys_stk([names], None)
        if (xa_list_len(ks) > 8):
            return xa_vlin_budget_error(expr)
        else:
            return ks
    elif ((count >= 32) or (tail(head(pending)) > 8)):
        return xa_vlin_budget_error(expr)
    else:
        node = head(head(pending))
        depth = tail(head(pending))
        r = tail(pending)
        nm = xa_vecn_len_sym_name(node)
        if (pairp(node) and al_truthy(xa_proper_list_p(node))):
            return xa_vlin_scan(xa_vlin_push_nodes(tail(node), (depth + 1), r), (count + 1), names, expr, signed)
        elif (al_truthy(xa_vecn_int_lit_p(node)) and (not al_truthy(signed)) and (node < 0)):
            return xa_vlin_negative_error(node)
        else:
            return xa_vlin_scan(r, (count + 1), (xa_avl_put(nm, True, names) if al_truthy(nm) else names), expr, signed)

# Adds the operands of one application to the bounded parser worklist.
def xa_vlin_push_nodes(xs, depth, acc):
    if (xs is None):
        return acc
    else:
        return xa_vlin_push_nodes(tail(xs), depth, cons(cons(head(xs), depth), acc))

# Normalizes a subexpression while preserving the larger intermediate limit.
def xa_vlin_parse_work(x, expr, signed):
    nm = xa_vecn_len_sym_name(x)
    if al_truthy(xa_vlin_in_bound_p(x, 1048576)):
        return [x, None]
    elif al_truthy(xa_vecn_int_lit_p(x)):
        return xa_vlin_budget_error(expr)
    elif al_truthy(nm):
        return [0, [cons(nm, 1)]]
    elif (pairp(x) and al_truthy(xa_proper_list_p(x))):
        return xa_vlin_parse_op(x, expr, signed)
    else:
        raise RuntimeError(("Type error: " + (xa_std_format_sexp(x) + " is not a length operator; lengths use +, - and * by an integer literal")))

# Reduces a variadic sum after syntactic arity has been checked.
def xa_vlin_parse_sum(xs, w, expr, signed):
    if ((xs is None) or (w is None)):
        return w
    else:
        return xa_vlin_parse_sum(tail(xs), xa_vlin_work_add(w, xa_vlin_parse_work(head(xs), expr, signed)), expr, signed)

# Enforces the only three operations permitted in a vector length expression.
def xa_vlin_parse_op(x, expr, signed):
    op = str(head(x))
    xs = tail(x)
    n = xa_list_len(xs)
    if al_equal(op, "+"):
        if ((n >= 2) and (n <= 8)):
            return xa_vlin_parse_sum(xs, [0, None], expr, signed)
        else:
            return xa_vlin_budget_error(expr)
    elif al_equal(op, "-"):
        if al_equal(n, 2):
            return xa_vlin_work_add(xa_vlin_parse_work(head(xs), expr, signed), xa_vlin_work_scale(xa_vlin_parse_work(nth(1, xs), expr, signed), -1))
        else:
            return xa_vlin_budget_error(expr)
    elif al_equal(op, "*"):
        if (not al_equal(n, 2)):
            return xa_vlin_budget_error(expr)
        elif al_truthy(xa_vlin_in_bound_p(head(xs), 1048576)):
            return xa_vlin_work_scale(xa_vlin_parse_work(nth(1, xs), expr, signed), head(xs))
        elif al_truthy(xa_vlin_in_bound_p(nth(1, xs), 1048576)):
            return xa_vlin_work_scale(xa_vlin_parse_work(head(xs), expr, signed), nth(1, xs))
        elif (al_truthy(xa_vecn_int_lit_p(head(xs))) or al_truthy(xa_vecn_int_lit_p(nth(1, xs)))):
            return xa_vlin_budget_error(expr)
        else:
            raise RuntimeError(("Type error: nonlinear length " + (xa_std_format_sexp(x) + ": a length may multiply a variable only by a non-negative integer literal")))
    else:
        raise RuntimeError(("Type error: " + (op + " is not a length operator; lengths use +, - and * by an integer literal")))

# Parses a declaration and retains its original variables for declaration and role checks.
def xa_vlin_parse_data(expr, signed):
    names = xa_vlin_scan([cons(expr, 1)], 0, None, expr, signed)
    slot = xa_vlin_work_slot(xa_vlin_parse_work(expr, expr, signed))
    if (slot is None):
        return xa_vlin_budget_error(expr)
    elif ((not al_truthy(signed)) and numberp(slot) and (slot < 0)):
        return xa_vlin_negative_error(slot)
    else:
        return [slot, names]

# Normalizes a surface length with the declaration grammar and work budget.
def xa_vlin_parse(expr):
    return head(xa_vlin_parse_data(expr, None))

# Prints the stable name of a term; flexible ids without a source name stay anonymous.
def xa_vlin_name(v):
    if stringp(v):
        return v
    elif (al_truthy(xa_vecn_len_rigid_p(v)) and stringp(nth(1, v))):
        return nth(1, v)
    else:
        return "_"

# Builds a sum of at most eight operands per node via right-associated chunks of seven.
def xa_vlin_sum_tail(xs, n, acc):
    if (xs is None):
        return reverse(acc)
    elif al_equal(n, 0):
        return reverse(cons(xa_vlin_sum_tree(xs), acc))
    else:
        return xa_vlin_sum_tail(tail(xs), (n - 1), cons(head(xs), acc))

# Gives zero and singleton sums their atomic spelling.
def xa_vlin_sum_tree(xs):
    if (xs is None):
        return 0
    elif (tail(xs) is None):
        return head(xs)
    elif (xa_list_len(xs) <= 8):
        return cons(sym("+"), xs)
    else:
        return cons(sym("+"), xa_vlin_sum_tail(xs, 7, None))

# Generates one of the signed, positive or negated-negative term lists.
def xa_vlin_print_terms(ts, sign, acc):
    if (ts is None):
        return reverse(acc)
    else:
        it = head(ts)
        c = tail(it)
        v = string_to_symbol(xa_vlin_name(head(it)))
        k = ((0 - c) if al_equal(sign, -1) else c)
        return xa_vlin_print_terms(tail(ts), sign, (
            cons((v if al_equal(k, 1) else [sym("*"), k, v]), acc)
            if (al_equal(sign, 0) or (k > 0))
            else acc
        ))

# Separates negative terms so all surface literals and multipliers stay non-negative.
def xa_vlin_user_tree(x):
    w = xa_vlin_parts(x)
    c = head(w)
    ts = nth(1, w)
    ps = xa_vlin_print_terms(ts, 1, ([c] if (c > 0) else None))
    ns = xa_vlin_print_terms(ts, -1, ([(0 - c)] if (c < 0) else None))
    if (ns is None):
        return xa_vlin_sum_tree(ps)
    else:
        return [sym("-"), xa_vlin_sum_tree(ps), xa_vlin_sum_tree(ns)]

# Produces parser-valid diagnostic and XIF text without exposing the descriptor format.
def xa_vlin_fmt_user(x):
    return xa_std_format_sexp(xa_vlin_user_tree(x))

# Encodes a canonical slot using the uppercase prefix unreachable by lowercase names.
def xa_vlin_desc_suffix(x):
    c = nth(1, x)
    ts = nth(2, x)
    xs = xa_vlin_print_terms(ts, 0, (None if al_equal(c, 0) else [c]))
    return ("#L:" + xa_std_format_sexp(xa_vlin_sum_tree(xs)))

# Detects the compound encoding without confusing it with a bar-quoted length name.
def xa_vlin_desc_suffix_p(s):
    return ((string_eq_at(s, 0, "#L:") if (al_len(s) >= 3) else None) if stringp(s) else None)

# Reads only a compound descriptor's suffix, never source text supplied by a user.
def xa_vlin_desc_parse(s):
    if al_truthy(xa_vlin_desc_suffix_p(s)):
        return head(xa_vlin_parse_data(head(xa_std_parse_lisp(al_sub(s, 3, al_len(s)))), True))
    else:
        return None

# Recognizes a sum whose constant and every coefficient are non-negative.
def xa_vlin_work_nonneg_p(w):
    return ((xa_vlin_terms_nonneg_p(nth(1, w)) if (head(w) >= 0) else None) if al_truthy(w) else None)

# Tests positivity over length variables, all of which denote non-negative integers.
def xa_vlin_terms_nonneg_p(ts):
    if (ts is None):
        return True
    elif (tail(head(ts)) > 0):
        return xa_vlin_terms_nonneg_p(tail(ts))
    else:
        return None

# Tests a length for non-negativity without any other signature hypothesis.
def xa_vlin_nonneg_syn_p(x):
    return xa_vlin_work_nonneg_p(xa_vlin_parts(x))

# Uses one signature fact at a time, avoiding optimistic combinations of inequalities.
def xa_vlin_nonneg_facts(w, fs):
    if (fs is None):
        return None
    elif al_truthy(xa_vlin_work_nonneg_p(xa_vlin_work_add(w, xa_vlin_work_scale(xa_vlin_parts(head(fs)), -1)))):
        return True
    else:
        return xa_vlin_nonneg_facts(w, tail(fs))

# Entails non-negativity from the orthant or one already established signature fact.
def xa_vlin_nonneg_p(x, facts):
    w = xa_vlin_parts(x)
    return al_or(xa_vlin_work_nonneg_p(w), lambda: xa_vlin_nonneg_facts(w, facts))

# Rejects a compound length anywhere inside a record field before record metadata is normalized.
def xa_vlin_check_record_fields(pending):
    if (pending is None):
        return True
    else:
        x = head(pending)
        r = tail(pending)
        p = xa_vecn_parse(x)
        if (al_truthy(p) and pairp(nth(2, p))):
            raise RuntimeError(("Type error: record field length " + (xa_std_format_sexp(nth(2, p)) + " must be a length variable or a literal")))
        elif pairp(x):
            return xa_vlin_check_record_fields(cons(head(x), cons(tail(x), r)))
        else:
            return xa_vlin_check_record_fields(r)

# Validates every source variable, including one cancelled by canonicalization.
def xa_vlin_check_names(ns, typ, stbl, isstypes, tpset, allow_alltp):
    if (ns is None):
        return True
    elif al_truthy(xa_vecn_len_declared_p(head(ns), stbl, isstypes, tpset, allow_alltp)):
        return xa_vlin_check_names(tail(ns), typ, stbl, isstypes, tpset, allow_alltp)
    else:
        raise RuntimeError(("Type error: undeclared length parameter " + (head(ns) + (" in " + xa_std_format_sexp(typ)))))

# Encodes the normalized surface length with the old encodings for atomic results.
def xa_vlin_norm_len(expr, typ, stbl, isstypes, tpset, allow_alltp):
    parsed = xa_vlin_parse_data(expr, None)
    x = head(parsed)
    _ = xa_vlin_check_names(nth(1, parsed), typ, stbl, isstypes, tpset, allow_alltp)
    if al_truthy(xa_vlin_p(x)):
        return xa_vlin_desc_suffix(x)
    elif stringp(x):
        return xa_vecn_sym_suffix(x)
    else:
        return x

# Pushes all names of a compound length into the existing type-parameter role scan.
def xa_vlin_role_items(names, rem):
    if (names is None):
        return rem
    else:
        return xa_vlin_role_items(tail(names), cons(cons(string_to_symbol(head(names)), True), rem))

# Converts a canonical surface name to the enclosing unifier's rigid or flexible identity.
def xa_vlin_raw_name(nm, rawt, tmap, st0):
    hit = xa_gtyp_lr_get(nm, tmap)
    if al_truthy(hit):
        return tail(hit)
    elif al_truthy(xa_sb_has_p(nm, xa_sb_get_val(" ?all_tparams", st0))):
        return ["tp", nm]
    else:
        raise RuntimeError(("Type error: undeclared length parameter " + (nm + (" in " + xa_std_format_sexp(rawt)))))

# Maps each declared coefficient onto a unifier term before sorting by identity again.
def xa_vlin_raw_terms(ts, rawt, tmap, st0, acc):
    if (ts is None):
        return acc
    else:
        it = head(ts)
        return xa_vlin_raw_terms(tail(ts), rawt, tmap, st0, cons(cons(xa_vlin_raw_name(head(it), rawt, tmap, st0), tail(it)), acc))

# Normalizes a raw length in the generic checker and looks up all its source names.
def xa_vlin_raw_len(expr, rawt, tmap, st0):
    parsed = xa_vlin_parse_data(expr, None)
    x = head(parsed)
    if al_truthy(xa_vlin_p(x)):
        return xa_vlin_pack(nth(1, x), xa_vlin_raw_terms(nth(2, x), rawt, tmap, st0, None))
    elif stringp(x):
        return xa_vlin_raw_name(x, rawt, tmap, st0)
    else:
        return x

# Recovers a compound slot from a normalized vector kind, looking through nullability.
def xa_vlin_ptype_lin(pt):
    return xa_vlin_desc_parse(xa_vecn_desc_suffix((al_sub(pt, 4, al_len(pt)) if al_truthy(xa_vecn_ptype_opt_p(pt)) else pt)))

# Recognizes normalized unions, including nullable unions represented as a pair.
def xa_vlin_ptype_union_p(pt):
    return al_or(xa_air_l_ty_or_p(pt), lambda: xa_air_l_ty_opt_p(pt))

# Collects normalized compound members from a type with runtime union dispatch.
def xa_vlin_union_slots(members, acc):
    if (members is None):
        return reverse(acc)
    else:
        x = xa_vlin_ptype_lin(head(members))
        return xa_vlin_union_slots(tail(members), (cons(x, acc) if al_truthy(x) else acc))

# Lists all vector lengths directly guarded by a normalized parameter or return type.
def xa_vlin_ptype_slots(pt):
    x = xa_vlin_ptype_lin(pt)
    if al_truthy(x):
        return [x]
    elif al_truthy(xa_vlin_ptype_union_p(pt)):
        return xa_vlin_union_slots(tail(xa_air_l_ty_flatten(pt)), None)
    else:
        return None

# Marks union occurrences as conditional so they cannot anchor an unrelated comparison.
def xa_vlin_union_occs(slots, p, acc):
    if (slots is None):
        return acc
    else:
        return xa_vlin_union_occs(tail(slots), p, cons([p, head(slots), True, sym("union")], acc))

# Validates all variables before dead function elimination, with the declared type in diagnostics.
def xa_vlin_chk_anchored(slots, tbl, raw):
    if (slots is None):
        return True
    else:
        _ = xa_vlin_chk_anchor_names(nth(2, head(slots)), tbl, raw)
        return xa_vlin_chk_anchored(tail(slots), tbl, raw)

# Verifies each variable in one signature length has a guaranteed-present anchor.
def xa_vlin_chk_anchor_names(terms, tbl, raw):
    if (terms is None):
        return True
    else:
        v = head(head(terms))
        if al_truthy(xa_avl_get(v, tbl)):
            return xa_vlin_chk_anchor_names(tail(terms), tbl, raw)
        else:
            raise RuntimeError(("Type error: length parameter " + (v + (" in " + (xa_std_format_sexp(raw) + (" has no guaranteed-present anchor; give some non-nullable parameter the length " + v))))))

# Walks the parameter list with raw syntax for any missing-anchor diagnostic.
def xa_vlin_chk_param_anchors(pts, rawpts, tbl):
    if (pts is None):
        return True
    else:
        _ = xa_vlin_chk_anchored(xa_vlin_ptype_slots(head(pts)), tbl, (head(rawpts) if al_truthy(rawpts) else head(pts)))
        return xa_vlin_chk_param_anchors(tail(pts), (tail(rawpts) if al_truthy(rawpts) else None), tbl)

# Checks the complete declared signature even if a private function is never called.
def xa_vlin_check_signature(params, pts, rtype, rawpts, rawret):
    rl = xa_vlin_ptype_slots(rtype)
    if (al_truthy(rl) or al_truthy(xa_vlin_params_p(pts))):
        rp = xa_air_l_cmod_rev_param_types(params, pts, None, None)
        tbl = xa_vlin_anchor_map(params, pts, xa_vecn_prefix_occs(head(rp), tail(rp), None))
        _ = xa_vlin_chk_param_anchors(pts, rawpts, tbl)
        rn = xa_vecn_ptype_sym(rtype)
        if al_truthy(rn):
            return xa_vlin_chk_anchor_names([cons(rn, 1)], tbl, rawret)
        else:
            return xa_vlin_chk_anchored(rl, tbl, rawret)
    else:
        return True

# Distinguishes direct record fields from nested reads that cannot introduce an anchor.
def xa_vlin_direct_p(exp, param):
    return (
        al_equal(exp, param) or
        (pairp(exp) and (al_eq(head(exp), sym("__xa_b_map-get")) and al_equal(nth(1, exp), param)))
    )

# Collects the leftmost guaranteed atomic anchor for each name.
def xa_vlin_atomic_anchors(occs, p, tbl):
    if (occs is None):
        return tbl
    else:
        o = head(occs)
        v = nth(1, o)
        e = nth(0, o)
        return xa_vlin_atomic_anchors(tail(occs), p, (
            xa_avl_put(v, [[sym("__xa_b_len"), e], None, None], tbl)
            if (stringp(v) and
                (nth(2, o) is None) and
                al_truthy(xa_vlin_direct_p(e, p)) and
                (xa_avl_get(v, tbl) is None))
            else tbl
        ))

# Counts occurrences in the other parameters, excluding the potential self-anchor.
def xa_vlin_mentioned_p(v, occs):
    if (occs is None):
        return None
    else:
        x = nth(1, head(occs))
        return (
            True
            if al_equal(v, x)
            else al_or(
                (assoc(v, nth(2, x)) if al_truthy(xa_vlin_p(x)) else None),
                lambda: xa_vlin_mentioned_p(v, tail(occs))
            )
        )

# Installs a self-anchor only for a sole positive multiple of a single name.
def xa_vlin_self_anchor(o, os, tbl):
    x = nth(1, o)
    ts = (nth(2, x) if al_truthy(xa_vlin_p(x)) else None)
    if (pairp(ts) and
        (tail(ts) is None) and
        (nth(2, o) is None) and
        (tail(head(ts)) > 0) and
        (xa_avl_get(head(head(ts)), tbl) is None) and
        (xa_vlin_mentioned_p(head(head(ts)), os) is None)):
        v = head(head(ts))
        k = tail(head(ts))
        c = nth(1, x)
        p = nth(0, o)
        n = [sym("__xa_b_len"), p]
        d = [sym("__xa_b_fx-"), n, c]
        g = [sym("__xa_b_fx>="), n, c]
        test = (g if al_equal(k, 1) else [sym("and"), g, [sym("__xa_b_fx="), [sym("__xa_b_fxmod"), d, k], 0]])
        value = (d if al_equal(k, 1) else [sym("__xa_b_fx/"), d, k])
        return xa_avl_put(v, [value, p, test], tbl)
    else:
        return tbl

# Scans the full signature for required atomic anchors before considering self-anchors.
def xa_vlin_anchor_atoms(params, pts, tbl):
    if ((params is None) or (pts is None)):
        return tbl
    else:
        return xa_vlin_anchor_atoms(tail(params), tail(pts), xa_vlin_atomic_anchors(xa_vecn_occs_of(head(params), head(pts)), head(params), tbl))

# Looks for self-anchors in source order and excludes every other signature occurrence.
def xa_vlin_anchor_selves(os, before, tbl):
    if (os is None):
        return tbl
    else:
        o = head(os)
        tbl1 = (
            xa_vlin_self_anchor(o, xa_append_fast(before, tail(os)), tbl)
            if al_truthy(xa_vlin_p(nth(1, o)))
            else tbl
        )
        return xa_vlin_anchor_selves(tail(os), cons(o, before), tbl1)

# Maps each established length name to (value, self-anchor parameter, prerequisite guard).
def xa_vlin_anchor_map(params, pts, os):
    return xa_vlin_anchor_selves(os, None, xa_vlin_anchor_atoms(params, pts, None))

# Reports C3 rather than letting any nullable or missing parameter fabricate a length.
def xa_vlin_anchor_value(v, tbl, x):
    entry = xa_avl_get(v, tbl)
    if al_truthy(entry):
        return nth(1, entry)
    else:
        raise RuntimeError(("Type error: length parameter " + (v + (" in " + (xa_vlin_fmt_user(x) + (" has no guaranteed-present anchor; give some non-nullable parameter the length " + v))))))

# Expands each product with exact integer arithmetic, never wrapping fixnum multiplication.
def xa_vlin_guard_terms(ts, tbl, x, acc):
    if (ts is None):
        return reverse(acc)
    else:
        it = head(ts)
        v = xa_vlin_anchor_value(head(it), tbl, x)
        k = tail(it)
        return xa_vlin_guard_terms(tail(ts), tbl, x, cons((v if al_equal(k, 1) else [sym("__xa_b_*"), k, v]), acc))

# Builds binary exact addition so the lowering can recognize every runtime relation.
def xa_vlin_guard_sum(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_vlin_guard_sum(tail(xs), (head(xs) if al_equal(acc, 0) else [sym("__xa_b_+"), acc, head(xs)]))

# Substitutes the established anchors into a canonical runtime length relation.
def xa_vlin_guard_expr(x, tbl):
    w = xa_vlin_parts(x)
    return xa_vlin_guard_sum(xa_vlin_guard_terms(nth(1, w), tbl, x, None), head(w))

# Finds the prerequisite of a self-anchor, if this occurrence introduced one.
def xa_vlin_self_guard(o, tbl):
    x = nth(1, o)
    ts = (nth(2, x) if al_truthy(xa_vlin_p(x)) else None)
    ent = (xa_avl_get(head(head(ts)), tbl) if (al_truthy(ts) and (tail(ts) is None)) else None)
    if (al_truthy(ent) and al_equal(nth(2, ent), nth(0, o))):
        return nth(3, ent)
    else:
        return None

# Keeps bounds comparisons behind their vector kind and any nullable presence check.
def xa_vlin_param_relation(o, tbl):
    p = nth(0, o)
    x = nth(1, o)
    e = xa_vlin_guard_expr(x, tbl)
    eqg = [sym("__xa_b_="), [sym("__xa_b_len"), p], e]
    g = ([sym("or"), [sym("__xa_b_null"), p], eqg] if al_truthy(nth(2, o)) else eqg)
    if al_truthy(xa_vlin_nonneg_syn_p(x)):
        return g
    else:
        return [sym("and"), [sym("__xa_b_>="), e, 0], g]

# Adds return-only non-negativity after validating that all its variables are anchored.
def xa_vlin_return_pre(x, tbl):
    if (x is None):
        return None
    else:
        e = xa_vlin_guard_expr(x, tbl)
        if al_truthy(xa_vlin_nonneg_syn_p(x)):
            return None
        else:
            return [sym("__xa_b_>="), e, 0]

# Accumulates the two phases separately so source parameter order cannot affect anchors.
def xa_vlin_param_guards(os, tbl, as_, rs):
    if (os is None):
        return cons(reverse(as_), reverse(rs))
    else:
        o = head(os)
        x = nth(1, o)
        s = xa_vlin_self_guard(o, tbl)
        if al_truthy(s):
            return xa_vlin_param_guards(tail(os), tbl, cons(s, as_), rs)
        elif al_eq(xa_nth_safe(3, o), sym("union")):
            return xa_vlin_param_guards(tail(os), tbl, as_, rs)
        elif al_truthy(xa_vlin_p(x)):
            return xa_vlin_param_guards(tail(os), tbl, as_, cons(xa_vlin_param_relation(o, tbl), rs))
        else:
            return xa_vlin_param_guards(tail(os), tbl, as_, rs)

# Wraps a phase's checks around the body without evaluating it on failure.
def xa_vlin_wrap_check(gs, body):
    g = xa_vecn_conj_list(gs)
    if (g is None):
        return body
    else:
        return [[sym("if"), g, xa_air_l_cmod_body_expr(body), [sym("__xa_b_error"), "Runtime type error\n"]]]

# Tests whether any normalized parameter type carries a compound length.
def xa_vlin_params_p(pts):
    return (
        al_or(xa_vlin_ptype_slots(head(pts)), lambda: xa_vlin_params_p(tail(pts)))
        if al_truthy(pts)
        else None
    )

# Guards a union alternative's kind before reading a vector length for that alternative.
def xa_vlin_union_guards(p, ms, tbl, captures, cmod, acc):
    if (ms is None):
        return reverse(acc)
    else:
        m = head(ms)
        x = xa_vlin_ptype_lin(m)
        g = xa_air_l_cmod_member_guard_expr(p, m, cmod)
        if (g is None):
            return [True]
        else:
            e = (None if (x is None) else (tail(xa_avl_get(xa_vlin_desc_suffix(x), captures)) if al_truthy(captures) else xa_vlin_guard_expr(x, tbl)))
            h = (g if (e is None) else [sym("and"), g, [sym("__xa_b_="), [sym("__xa_b_len"), p], e]])
            return xa_vlin_union_guards(p, tail(ms), tbl, captures, cmod, cons(h, acc))

# Retains nullable short-circuiting and the normal union member order.
def xa_vlin_union_guard(p, pt, tbl, captures, cmod):
    fl = xa_air_l_ty_flatten(pt)
    gs = xa_vlin_union_guards(p, tail(fl), tbl, captures, cmod, None)
    return cons(sym("or"), (cons([sym("__xa_b_null"), p], gs) if al_truthy(head(fl)) else gs))

# Builds the entry checks for compound lengths nested in guarded union alternatives.
def xa_vlin_union_param_guards(ps, pts, tbl, cmod, acc):
    if ((ps is None) or (pts is None)):
        return reverse(acc)
    else:
        pt = head(pts)
        xs = (xa_vlin_ptype_slots(pt) if al_truthy(xa_vlin_ptype_union_p(pt)) else None)
        return xa_vlin_union_param_guards(tail(ps), tail(pts), tbl, cmod, (
            cons(
                xa_vlin_union_guard(head(ps), pt, tbl, None, cmod),
                xa_append_fast(reverse(xa_vlin_return_pres(xs, tbl, None)), acc)
            )
            if al_truthy(xs)
            else acc
        ))

# Builds a non-negative precondition for each required return length.
def xa_vlin_return_pres(xs, tbl, acc):
    if (xs is None):
        return reverse(acc)
    else:
        g = xa_vlin_return_pre(head(xs), tbl)
        return xa_vlin_return_pres(tail(xs), tbl, (cons(g, acc) if al_truthy(g) else acc))

# Wraps a whole mixed signature in kind, anchor and relational checks, in that order.
def xa_vlin_wrap_param_guards(rparams, rptypes, body, cmod, rtype):
    rl = xa_vlin_ptype_slots(rtype)
    if (not (al_truthy(rl) or al_truthy(xa_vlin_params_p(rptypes)))):
        return xa_air_l_cmod_wrap_param_guards_rev(rparams, rptypes, body, cmod)
    else:
        ps = reverse(rparams)
        pts = reverse(rptypes)
        os = xa_vecn_prefix_occs(rparams, rptypes, None)
        tbl = xa_vlin_anchor_map(ps, pts, os)
        phases = xa_vlin_param_guards(os, tbl, None, None)
        unions = xa_vlin_union_param_guards(ps, pts, tbl, cmod, None)
        relations = xa_append_fast(tail(phases), xa_append_fast(unions, xa_vlin_return_pres(rl, tbl, None)))
        return xa_air_l_cmod_wrap_param_guards_rev(
            rparams,
            rptypes,
            xa_vlin_wrap_check(head(phases), xa_vlin_wrap_check(relations, body)),
            cmod
        )

# Snapshots the expected lengths once before any union-returning body can rebind its arguments.
def xa_vlin_union_captures(xs, tbl, gid, bindings, captures):
    if (xs is None):
        return cons(reverse(bindings), captures)
    else:
        x = head(xs)
        key = xa_vlin_desc_suffix(x)
        sym_2 = string_to_symbol(("__xa_vlin_expected_" + str(gid)))
        return xa_vlin_union_captures(tail(xs), tbl, (gid + 1), cons([sym_2, xa_vlin_guard_expr(x, tbl)], bindings), xa_avl_put(key, sym_2, captures))

# Enforces a compound length on the chosen return alternative, keeping the value single-evaluated.
def xa_vlin_wrap_ret_union(body, rtype, params, pts, cmod):
    xs = (xa_vlin_ptype_slots(rtype) if al_truthy(xa_vlin_ptype_union_p(rtype)) else None)
    if (xs is None):
        return body
    else:
        rp = xa_air_l_cmod_rev_param_types(params, pts, None, None)
        tbl = xa_vlin_anchor_map(params, pts, xa_vecn_prefix_occs(head(rp), tail(rp), None))
        lns = xa_vlin_union_captures(xs, tbl, 0, None, None)
        guard = xa_vlin_union_guard(sym("__air_ret"), rtype, tbl, tail(lns), cmod)
        return [
            [
                sym("let"),
                head(lns),
                [
                    sym("let"),
                    [[sym("__air_ret"), xa_air_l_cmod_body_expr(body)]],
                    [sym("if"), guard, sym("__air_ret"), [sym("__xa_b_error"), "Runtime type error\n"]]
                ]
            ]
        ]

# Finds the expected return length even when its atomic name was introduced by a self-anchor.
def xa_vlin_ret_expected(rtype, params, pts):
    rl = xa_vlin_ptype_lin(rtype)
    rn = xa_vecn_ptype_sym(rtype)
    if (al_truthy(rl) or (al_truthy(rn) and al_truthy(xa_vlin_params_p(pts)))):
        rp = xa_air_l_cmod_rev_param_types(params, pts, None, None)
        tbl = xa_vlin_anchor_map(params, pts, xa_vecn_prefix_occs(head(rp), tail(rp), None))
        ent = (xa_avl_get(rn, tbl) if al_truthy(rn) else None)
        if al_truthy(rl):
            return xa_vlin_guard_expr(rl, tbl)
        elif al_truthy(ent):
            return nth(1, ent)
        else:
            return None
    else:
        return None

# Captures the expected return length before the body could rebind an input parameter.
def xa_vlin_wrap_ret_expected(body, rtype, expected):
    pt = (al_sub(rtype, 4, al_len(rtype)) if al_truthy(xa_vecn_ptype_opt_p(rtype)) else rtype)
    kind = xa_typ_vecn_kind(pt)
    kguard = (
        [sym("__xa_plain_vec_p"), sym("__air_ret")]
        if al_equal(kind, "vec")
        else [string_to_symbol(("__xa_b_" + (kind + "p"))), sym("__air_ret")]
    )
    g0 = [
        sym("and"),
        kguard,
        [sym("__xa_b_="), [sym("__xa_b_len"), sym("__air_ret")], sym("__xa_vlin_expected")]
    ]
    g = (
        [sym("or"), [sym("__xa_b_null"), sym("__air_ret")], g0]
        if al_truthy(xa_vecn_ptype_opt_p(rtype))
        else g0
    )
    return [
        [
            sym("let"),
            [[sym("__xa_vlin_expected"), expected]],
            [
                sym("let"),
                [[sym("__air_ret"), xa_air_l_cmod_body_expr(body)]],
                [sym("if"), g, sym("__air_ret"), [sym("__xa_b_error"), "Runtime type error\n"]]
            ]
        ]
    ]

# Maps a vector family name to its heap header subtag, or nil for non-vector kinds.
def xa_vlin_sv_kind_subtag(k):
    if al_equal(k, "f64-vec"):
        return 56
    elif al_equal(k, "i64-vec"):
        return 136
    elif al_equal(k, "f32-vec"):
        return 88
    elif al_equal(k, "i32-vec"):
        return 184
    elif al_equal(k, "u8-vec"):
        return 248
    elif al_equal(k, "vec"):
        return 104
    else:
        return None

# Maps a vector family header subtag back to its AIR kind name, or nil.
def xa_vlin_sv_subtag_kind(sub):
    if al_num_eq(sub, 56):
        return "f64-vec"
    elif al_num_eq(sub, 136):
        return "i64-vec"
    elif al_num_eq(sub, 88):
        return "f32-vec"
    elif al_num_eq(sub, 184):
        return "i32-vec"
    elif al_num_eq(sub, 248):
        return "u8-vec"
    elif al_num_eq(sub, 104):
        return "vec"
    else:
        return None

# Returns the byte stride per lane for a vector family header subtag.
def xa_vlin_sv_subtag_stride(sub):
    if (al_num_eq(sub, 56) or al_num_eq(sub, 136) or al_num_eq(sub, 104)):
        return 8
    elif (al_num_eq(sub, 88) or al_num_eq(sub, 184)):
        return 4
    else:
        return 1

# Returns the runtime maximum element count enforced by vec-append/vec-sub for subtag `sub`.
def xa_vlin_sv_max_len(sub):
    if (al_num_eq(sub, 56) or al_num_eq(sub, 136) or al_num_eq(sub, 104)):
        return 33554432
    elif (al_num_eq(sub, 88) or al_num_eq(sub, 184)):
        return 134217724
    else:
        return 268435456

# Maps a `rt_b_*_vec_make` constructor routine to its vector family subtag, or nil.
def xa_vlin_sv_make_subtag(rtn):
    if al_equal(rtn, "rt_b_f64_vec_make"):
        return 56
    elif al_equal(rtn, "rt_b_i64_vec_make"):
        return 136
    elif al_equal(rtn, "rt_b_f32_vec_make"):
        return 88
    elif al_equal(rtn, "rt_b_i32_vec_make"):
        return 184
    elif al_equal(rtn, "rt_b_u8_vec_make"):
        return 248
    elif al_equal(rtn, "rt_b_vec_make"):
        return 104
    else:
        return None

# Maps a `rt_{b,fbip}_*_vec_set` updater routine to its vector family subtag, or nil.
def xa_vlin_sv_set_subtag(rtn):
    if (al_equal(rtn, "rt_b_f64_vec_set") or al_equal(rtn, "rt_fbip_f64_vec_set")):
        return 56
    elif (al_equal(rtn, "rt_b_i64_vec_set") or
        al_equal(rtn, "rt_fbip_i64_vec_set") or
        al_equal(rtn, "rt_b_i64_vec_jpeg_fdct8x8") or
        al_equal(rtn, "rt_fbip_i64_vec_jpeg_fdct8x8")):
        return 136
    elif (al_equal(rtn, "rt_b_f32_vec_set") or al_equal(rtn, "rt_fbip_f32_vec_set")):
        return 88
    elif (al_equal(rtn, "rt_b_i32_vec_set") or
        al_equal(rtn, "rt_fbip_i32_vec_set") or
        al_equal(rtn, "rt_b_u8_vec_resample_h") or
        al_equal(rtn, "rt_fbip_u8_vec_resample_h") or
        al_equal(rtn, "rt_b_i32_vec_argon2_fill_block") or
        al_equal(rtn, "rt_fbip_i32_vec_argon2_fill_block") or
        al_equal(rtn, "rt_b_i32_vec_vp8l_xform") or
        al_equal(rtn, "rt_fbip_i32_vec_vp8l_xform") or
        al_equal(rtn, "rt_b_i32_vec_jpeg_idct8x8") or
        al_equal(rtn, "rt_fbip_i32_vec_jpeg_idct8x8")):
        return 184
    elif (al_equal(rtn, "rt_b_u8_vec_set") or
        al_equal(rtn, "rt_fbip_u8_vec_set") or
        al_equal(rtn, "rt_b_u8_vec_set_u16") or
        al_equal(rtn, "rt_fbip_u8_vec_set_u16") or
        al_equal(rtn, "rt_b_u8_vec_set_u32") or
        al_equal(rtn, "rt_fbip_u8_vec_set_u32") or
        al_equal(rtn, "rt_b_u8_vec_set_u56") or
        al_equal(rtn, "rt_fbip_u8_vec_set_u56") or
        al_equal(rtn, "rt_b_u8_vec_copy") or
        al_equal(rtn, "rt_fbip_u8_vec_copy") or
        al_equal(rtn, "rt_b_u8_vec_fill") or
        al_equal(rtn, "rt_fbip_u8_vec_fill") or
        al_equal(rtn, "rt_b_secret_slot_aead_seal_into") or
        al_equal(rtn, "rt_fbip_secret_slot_aead_seal_into") or
        al_equal(rtn, "rt_b_u8_vec_lut256") or
        al_equal(rtn, "rt_fbip_u8_vec_lut256") or
        al_equal(rtn, "rt_b_u8_vec_swizzle4") or
        al_equal(rtn, "rt_fbip_u8_vec_swizzle4") or
        al_equal(rtn, "rt_b_u8_vec_deinterleave") or
        al_equal(rtn, "rt_fbip_u8_vec_deinterleave") or
        al_equal(rtn, "rt_b_u8_vec_interleave") or
        al_equal(rtn, "rt_fbip_u8_vec_interleave") or
        al_equal(rtn, "rt_b_u8_vec_macc_u8") or
        al_equal(rtn, "rt_fbip_u8_vec_macc_u8") or
        al_equal(rtn, "rt_b_u8_vec_resample_v16") or
        al_equal(rtn, "rt_fbip_u8_vec_resample_v16") or
        al_equal(rtn, "rt_b_u8_vec_png_unfilter_row") or
        al_equal(rtn, "rt_fbip_u8_vec_png_unfilter_row") or
        (stringp(rtn) and
            (al_truthy(string_eq_at(rtn, 0, "rt_b_r5_")) or al_truthy(string_eq_at(rtn, 0, "rt_fbip_r5_")))) or
        al_equal(rtn, "rt_b_u8_vec_vp8_lpf") or
        al_equal(rtn, "rt_fbip_u8_vec_vp8_lpf")):
        return 248
    elif (al_equal(rtn, "rt_b_vec_set") or al_equal(rtn, "rt_fbip_vec_set")):
        return 104
    else:
        return None

# Returns the lowering state's known-shape map (FBIP slot 2), or nil when absent.
def xa_vlin_sv_km(st):
    return xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 2)

# True when lowering runs under `--no-typecheck`, disabling the small-vector fast path completely.
def xa_vlin_sv_notc_p(st):
    km = xa_vlin_sv_km(st)
    return (xa_sb_has_p(" ?notc", km) if (not (km is None)) else None)

# Builds the known-shape map key storing an SSA value's proven `(subtag . len)` pair.
def xa_vlin_sv_vs_key(v):
    return (v + " vs")

# Builds the known-shape map key storing an SSA value's proven constant fixnum value.
def xa_vlin_sv_ci_key(v):
    return (v + " ci")

# Stores a key-value entry into the lowering state's known-shape map (FBIP slot 2).
def xa_vlin_sv_put_km(k, val, st):
    km = xa_vlin_sv_km(st)
    return xa_air_l_st_set_fbip_at(st, 2, xa_sb_put(k, val, ({} if (km is None) else km)))

# Looks up the first dominating `(subtag . len)` proof of SSA value `v` in `ps`, returning `(pair-or-nil . st)`.
def xa_vlin_sv_find_vs_loop(ps, st):
    if (not pairp(ps)):
        return cons(None, st)
    else:
        p = head(ps)
        dom = nth(2, p)
        if (dom is None):
            return cons(cons(nth(0, p), nth(1, p)), st)
        else:
            dr = xa_air_opt_kb_sp_dom_p(None, dom, st)
            if al_truthy(head(dr)):
                return cons(cons(nth(0, p), nth(1, p)), tail(dr))
            else:
                return xa_vlin_sv_find_vs_loop(tail(ps), tail(dr))

# Looks up the proven `(subtag . len)` pair of SSA value `v`, or nil under `--no-typecheck` or when unproven.
def xa_vlin_sv_get_vs(v, st):
    if ((not stringp(v)) or al_truthy(xa_vlin_sv_notc_p(st))):
        return None
    else:
        km = xa_vlin_sv_km(st)
        hit = (None if (km is None) else xa_sb_get_val(xa_vlin_sv_vs_key(v), km))
        if (not pairp(hit)):
            return None
        elif numberp(head(hit)):
            if numberp(tail(hit)):
                return hit
            else:
                return None
        else:
            return head(xa_vlin_sv_find_vs_loop(hit, st))

# Records a proven `(subtag . len)` pair for SSA value `v` (globally when `dom` is nil, else dominated by block `dom`).
def xa_vlin_sv_put_vs_dom(v, sub, n, dom, st):
    if ((not stringp(v)) or
        (not numberp(sub)) or
        (not numberp(n)) or
        f64p(n) or
        (n < 0) or
        (n > xa_vlin_sv_max_len(sub)) or
        al_truthy(xa_vlin_sv_notc_p(st))):
        return st
    elif (dom is None):
        return xa_vlin_sv_put_km(xa_vlin_sv_vs_key(v), cons(sub, n), st)
    else:
        km = xa_vlin_sv_km(st)
        k = xa_vlin_sv_vs_key(v)
        old = (None if (km is None) else xa_sb_get_val(k, km))
        ent = [sub, n, dom]
        if (pairp(old) and numberp(head(old))):
            return st
        else:
            return xa_vlin_sv_put_km(k, cons(ent, xa_air_opt_kb_sp_take(old, 7, None)), st)

# Records a globally proven `(subtag . len)` pair for SSA value `v` when typechecking is active.
def xa_vlin_sv_put_vs(v, sub, n, st):
    return xa_vlin_sv_put_vs_dom(v, sub, n, None, st)

# Records a constant fixnum value for SSA value `v` when typechecking is active.
def xa_vlin_sv_put_ci(v, n, st):
    if ((not stringp(v)) or (not numberp(n)) or f64p(n) or al_truthy(xa_vlin_sv_notc_p(st))):
        return st
    else:
        return xa_vlin_sv_put_km(xa_vlin_sv_ci_key(v), n, st)

# Looks up the constant fixnum value recorded for SSA value `v`, or nil when unknown or under `--no-typecheck`.
def xa_vlin_sv_get_ci(v, st):
    if ((not stringp(v)) or al_truthy(xa_vlin_sv_notc_p(st))):
        return None
    else:
        km = xa_vlin_sv_km(st)
        hit = (None if (km is None) else xa_sb_get_val(xa_vlin_sv_ci_key(v), km))
        if (numberp(hit) and (not f64p(hit))):
            return hit
        else:
            return None

# Copies any globally proven `(sub . N)` vector-shape fact from SSA value `v` to its refinement `nv`.
def xa_vlin_sv_copy_vs(v, nv, st):
    km = xa_vlin_sv_km(st)
    if ((km is None) or (not stringp(v)) or (not stringp(nv))):
        return st
    else:
        vs = xa_sb_get_val(xa_vlin_sv_vs_key(v), km)
        if (pairp(vs) and numberp(head(vs))):
            return xa_air_l_st_set_fbip_at(st, 2, xa_sb_put(xa_vlin_sv_vs_key(nv), vs, km))
        else:
            return st

# Marks every definition in `defs` with a `'notc` kst sentinel so `--no-typecheck` propagates into every worker.
def xa_vlin_sv_mark_notc_defs(defs, acc):
    if (defs is None):
        return reverse(acc)
    else:
        d = head(defs)
        d12 = xa_air_l_cw_first_n(d, 12, None)
        nd = xa_append_fast(
            xa_air_l_cw_first_n(d12, 10, None),
            xa_air_l_cw_append_kst(xa_air_l_def_tail(d12, 10), [[" ?notc", sym("notc"), True]])
        )
        return xa_vlin_sv_mark_notc_defs(tail(defs), cons(xa_dws_def_keep(d, nd), acc))

# Strips closed-world metadata from `defs` and attaches the `'notc` sentinel when `--no-typecheck` is set.
def xa_vlin_sv_strip_defs(defs, cmod):
    ds = xa_air_l_cw_strip_defs(defs, None)
    if al_truthy(xa_cmod_no_typecheck_p(cmod)):
        return xa_vlin_sv_mark_notc_defs(ds, None)
    else:
        return ds

# Adds a `'vs` kst entry for a CW-dropped length-indexed typed vector parameter `(S tvec kind N)`.
def xa_vlin_sv_cw_dropped_vs(pn, g, ok, acc):
    if (al_truthy(ok) and
        stringp(pn) and
        al_truthy(xa_air_l_cw_st_p(g)) and
        al_eq(head(g), sym("s")) and
        al_eq(nth(1, g), sym("tvec")) and
        numberp(nth(3, g))):
        sub = xa_vlin_sv_kind_subtag(nth(2, g))
        if numberp(sub):
            return cons([pn, sym("vs"), cons(sub, nth(3, g))], acc)
        else:
            return acc
    else:
        return acc

# Resolves a predicate head symbol to the exact vector subtag it enforces (never `vecp`, which accepts raw structs).
def xa_vlin_sv_pred_head_subtag(hd, env, fn_sigs):
    if (not symbolp(hd)):
        return None
    else:
        raw = symbol_to_string(hd)
        is_alias = xa_bi_alias_p(raw)
        bn = (xa_bi_name(raw) if al_truthy(is_alias) else raw)
        if al_equal(raw, "__xa_plain_vec_p"):
            return 104
        elif ((not al_truthy(is_alias)) and (not al_truthy(xa_air_l_kw_free_p(raw, env, fn_sigs)))):
            return None
        elif al_equal(bn, "f64-vecp"):
            return 56
        elif al_equal(bn, "i64-vecp"):
            return 136
        elif al_equal(bn, "f32-vecp"):
            return 88
        elif al_equal(bn, "i32-vecp"):
            return 184
        elif al_equal(bn, "u8-vecp"):
            return 248
        else:
            return None

# True when `e` is a call reading the exact element count of symbol `p` for vector family `sub`.
def xa_vlin_sv_len_call_p(e, p, sub, env, fn_sigs):
    return (
        (
            (
                (
                    (
                        (
                            lambda raw:
                                (
                                    lambda is_alias:
                                        (
                                            lambda bn:
                                                (
                                                    lambda ks:
                                                        (
                                                            (al_equal(bn, "len") or (stringp(ks) and al_equal(bn, (ks + "-len"))))
                                                            if al_truthy((is_alias if al_truthy(is_alias) else xa_air_l_kw_free_p(raw, env, fn_sigs)))
                                                            else None
                                                        )
                                                )(xa_vlin_sv_subtag_kind(sub))
                                        )((xa_bi_name(raw) if al_truthy(is_alias) else raw))
                                )(xa_bi_alias_p(raw))
                        )(symbol_to_string(head(e)))
                        if al_eq(nth(1, e), p)
                        else None
                    )
                    if symbolp(head(e))
                    else None
                )
                if al_num_eq(xa_list_len(e), 2)
                else None
            )
            if al_truthy(xa_air_proper_list_p(e))
            else None
        )
        if pairp(e)
        else None
    )

# Extracts constant non-negative length `N` from `(fx= (len p) N)` or `(= (len p) N)` (either operand order).
def xa_vlin_sv_len_eq_n(e, p, sub, env, fn_sigs):
    if (not (pairp(e) and
        al_truthy(xa_air_proper_list_p(e)) and
        al_num_eq(xa_list_len(e), 3) and
        symbolp(head(e)))):
        return None
    else:
        raw = symbol_to_string(head(e))
        is_alias = xa_bi_alias_p(raw)
        bn = (xa_bi_name(raw) if al_truthy(is_alias) else raw)
        a1 = nth(1, e)
        a2 = nth(2, e)
        if ((al_truthy(is_alias) or al_truthy(xa_air_l_kw_free_p(raw, env, fn_sigs))) and
            (al_equal(bn, "fx=") or al_equal(bn, "="))):
            if (al_truthy(xa_vlin_sv_len_call_p(a1, p, sub, env, fn_sigs)) and
                numberp(a2) and
                (not f64p(a2)) and
                (a2 >= 0) and
                (a2 <= xa_vlin_sv_max_len(sub))):
                return a2
            elif (al_truthy(xa_vlin_sv_len_call_p(a2, p, sub, env, fn_sigs)) and
                numberp(a1) and
                (not f64p(a1)) and
                (a1 >= 0) and
                (a1 <= xa_vlin_sv_max_len(sub))):
                return a1
            else:
                return None
        else:
            return None

# Recognizes an `if` test `(and (PRED p) (fx= (len p) N))` on an immutable local `p`, returning `(pname sub N)` or nil.
def xa_vlin_sv_if_guard(tst, env, fn_sigs, st):
    if (al_truthy(xa_vlin_sv_notc_p(st)) or
        (not (pairp(tst) and
            al_truthy(xa_air_proper_list_p(tst)) and
            al_num_eq(xa_list_len(tst), 3) and
            symbolp(head(tst)) and
            al_equal(symbol_to_string(head(tst)), "and") and
            al_truthy(xa_air_l_kw_free_p("and", env, fn_sigs))))):
        return None
    else:
        g1 = nth(1, tst)
        g2 = nth(2, tst)
        if (not (pairp(g1) and
            al_truthy(xa_air_proper_list_p(g1)) and
            al_num_eq(xa_list_len(g1), 2) and
            symbolp(nth(1, g1)) and
            (not (nth(1, g1) is None)) and
            (not al_eq(nth(1, g1), True)))):
            return None
        else:
            p = nth(1, g1)
            pn = symbol_to_string(p)
            vh = xa_sb_get_val(pn, env)
            sub = (xa_vlin_sv_pred_head_subtag(head(g1), env, fn_sigs) if stringp(vh) else None)
            n = (xa_vlin_sv_len_eq_n(g2, p, sub, env, fn_sigs) if numberp(sub) else None)
            if numberp(n):
                return [pn, sub, n]
            else:
                return None

# Installs a block-dominated `(sub . N)` proof at the entry of an `if` true branch without emitting extra IR.
def xa_vlin_sv_apply_if_guard(vg, env, st):
    b = xa_air_l_st_bname(st)
    if ((vg is None) or (not stringp(b)) or al_truthy(xa_vlin_sv_notc_p(st))):
        return cons(env, st)
    else:
        cur_v = xa_sb_get_val(nth(0, vg), env)
        if (not stringp(cur_v)):
            return cons(env, st)
        else:
            return cons(env, xa_vlin_sv_put_vs_dom(cur_v, nth(1, vg), nth(2, vg), b, st))

# Notes a proven vector shape from a direct callee's single return-guard descriptor `(tvec kind N)` or `(tup N)`.
def xa_vlin_sv_note_retguard(v, rg0, st):
    if ((not stringp(v)) or (not pairp(rg0)) or al_truthy(xa_vlin_sv_notc_p(st))):
        return st
    elif (al_eq(head(rg0), sym("tvec")) and numberp(nth(2, rg0))):
        return xa_vlin_sv_put_vs(v, xa_vlin_sv_kind_subtag(nth(1, rg0)), nth(2, rg0), st)
    elif (al_eq(head(rg0), sym("tup")) and numberp(nth(1, rg0))):
        return xa_vlin_sv_put_vs(v, 104, nth(1, rg0), st)
    else:
        return st

# Notes proven vector shapes produced by `rt_b_*_vec_make` (constant length) and `rt_{b,fbip}_*_vec_set` (preserved).
def xa_vlin_sv_note_rt_res(rt_name, vnames, res_v, st):
    rlen = (al_len(rt_name) if stringp(rt_name) else 0)
    if ((rlen < 12) or
        (not stringp(res_v)) or
        al_truthy(xa_vlin_sv_notc_p(st)) or
        (vnames is None) or
        (not (al_truthy(string_eq_at(rt_name, al_wrap((rlen - 9)), "_vec_make")) or
            al_truthy(string_eq_at(rt_name, al_wrap((rlen - 8)), "_vec_set"))))):
        return st
    else:
        msub = xa_vlin_sv_make_subtag(rt_name)
        if numberp(msub):
            n = xa_vlin_sv_get_ci(head(vnames), st)
            if (numberp(n) and (n >= 0) and (n <= xa_vlin_sv_max_len(msub))):
                return xa_vlin_sv_put_vs(res_v, msub, n, st)
            else:
                return st
        else:
            ssub = xa_vlin_sv_set_subtag(rt_name)
            if numberp(ssub):
                sv = xa_vlin_sv_get_vs(head(vnames), st)
                if (pairp(sv) and al_num_eq(head(sv), ssub)):
                    return xa_vlin_sv_put_vs(res_v, ssub, tail(sv), st)
                else:
                    return st
            else:
                return st

# Loads boxed `val` elements `[idx, end)` from plain vector SSA `src`, prepending them in reverse onto `acc`.
def xa_vlin_sv_load_val_elems(src, idx, end, acc, st):
    if (idx >= end):
        return cons(acc, st)
    else:
        r = xa_air_l_emit1(
            "ve",
            "val",
            "l.load",
            [[sym("imm-type"), "val"], [sym("var"), src], [sym("imm-i"), al_wrap((11 + al_wrap((8 * idx))))]],
            st
        )
        return xa_vlin_sv_load_val_elems(src, al_wrap((idx + 1)), end, cons([sym("var"), head(r)], acc), tail(r))

# Loads boxed `val` elements across `(src lo hi)` segments and constructs a fresh plain vector via `h.vec.new`.
def xa_vlin_sv_emit_boxed_segs(out, segs, acc, st):
    if (segs is None):
        r = xa_air_l_emit1("vn", "val", "h.vec.new", reverse(acc), st)
        return cons(head(r), xa_vlin_sv_put_vs(head(r), 104, out, tail(r)))
    else:
        seg = head(segs)
        lr = xa_vlin_sv_load_val_elems(nth(0, seg), nth(1, seg), nth(2, seg), acc, st)
        return xa_vlin_sv_emit_boxed_segs(out, tail(segs), head(lr), tail(lr))

# Copies `nbytes` from tagged vector `src` at `src-off` to untagged alloc `p` at `dst-off` using 8/4/1-byte moves.
def xa_vlin_sv_copy_bytes(p, dst_off, src, src_off, nbytes, st):
    if (nbytes <= 0):
        return st
    elif (nbytes >= 8):
        lr = xa_air_l_emit1(
            "vw",
            "i64",
            "l.load",
            [[sym("imm-type"), "i64"], [sym("var"), src], [sym("imm-i"), src_off]],
            st
        )
        st1 = xa_air_l_emit_0(
            "l.store",
            [[sym("imm-type"), "i64"], [sym("var"), p], [sym("imm-i"), dst_off], [sym("var"), head(lr)]],
            tail(lr)
        )
        return xa_vlin_sv_copy_bytes(p, al_wrap((dst_off + 8)), src, al_wrap((src_off + 8)), al_wrap((nbytes - 8)), st1)
    elif (nbytes >= 4):
        lr = xa_air_l_emit1(
            "vd",
            "i32",
            "l.load",
            [[sym("imm-type"), "i32"], [sym("var"), src], [sym("imm-i"), src_off]],
            st
        )
        st1 = xa_air_l_emit_0(
            "l.store",
            [[sym("imm-type"), "i32"], [sym("var"), p], [sym("imm-i"), dst_off], [sym("var"), head(lr)]],
            tail(lr)
        )
        return xa_vlin_sv_copy_bytes(p, al_wrap((dst_off + 4)), src, al_wrap((src_off + 4)), al_wrap((nbytes - 4)), st1)
    else:
        lr = xa_air_l_emit1(
            "vb",
            "i8",
            "l.load",
            [[sym("imm-type"), "i8"], [sym("var"), src], [sym("imm-i"), src_off]],
            st
        )
        st1 = xa_air_l_emit_0(
            "l.store",
            [[sym("imm-type"), "i8"], [sym("var"), p], [sym("imm-i"), dst_off], [sym("var"), head(lr)]],
            tail(lr)
        )
        return xa_vlin_sv_copy_bytes(p, al_wrap((dst_off + 1)), src, al_wrap((src_off + 1)), al_wrap((nbytes - 1)), st1)

# Copies packed `(src byte-off nbytes)` segments sequentially into untagged alloc `p` starting at `dst-off`.
def xa_vlin_sv_copy_segs(p, dst_off, segs, st):
    if (segs is None):
        return st
    else:
        seg = head(segs)
        nb = nth(2, seg)
        st1 = xa_vlin_sv_copy_bytes(p, dst_off, nth(0, seg), nth(1, seg), nb, st)
        return xa_vlin_sv_copy_segs(p, al_wrap((dst_off + nb)), tail(segs), st1)

# Allocates a packed vector of `(sub . out)`, zeros any trailing padding word, copies `segs`, and tags with `(kind K)`.
def xa_vlin_sv_emit_packed_segs(sub, out, segs, st):
    stride = xa_vlin_sv_subtag_stride(sub)
    kind_str = xa_vlin_sv_subtag_kind(sub)
    rawb = al_wrap((16 + al_wrap((out * stride))))
    totb = (al_wrap((rawb + 7)) & -8)
    hdr = al_wrap((al_wrap((totb * 256)) + sub))
    pr = xa_air_l_emit1("vp", "ptr", "l.alloc", [[sym("imm-i"), totb], [sym("imm-i"), hdr]], st)
    p = head(pr)
    st1 = xa_air_l_emit_0(
        "l.store",
        [[sym("imm-type"), "i64"], [sym("var"), p], [sym("imm-i"), 8], [sym("imm-i"), out]],
        tail(pr)
    )
    st2 = (
        xa_air_l_emit_0(
            "l.store",
            [[sym("imm-type"), "i64"], [sym("var"), p], [sym("imm-i"), al_wrap((totb - 8))], [sym("imm-i"), 0]],
            st1
        )
        if (rawb < totb)
        else st1
    )
    st3 = xa_vlin_sv_copy_segs(p, 16, segs, st2)
    tr = xa_air_l_emit1_facts(
        "vr",
        "val",
        "l.tag",
        [[sym("var"), p], [sym("imm-i"), 5]],
        [["kind", kind_str]],
        st3
    )
    return cons(head(tr), xa_vlin_sv_put_vs(head(tr), sub, out, tail(tr)))

# Emits a small constant-length slice `[lo, hi)` of proven vector `(v, sub, n)` when within the inline cap, else nil.
def xa_vlin_sv_try_slice(v, sub, n, lo, hi, st):
    out = ((hi - lo) if (numberp(lo) and numberp(hi)) else -1)
    cap = (12 if al_num_eq(sub, 104) else 16)
    if (numberp(lo) and
        numberp(hi) and
        (lo >= 0) and
        (lo <= hi) and
        (hi <= n) and
        (out >= 0) and
        (out <= cap)):
        if al_num_eq(sub, 104):
            return xa_vlin_sv_emit_boxed_segs(out, [[v, lo, hi]], None, st)
        else:
            stride = xa_vlin_sv_subtag_stride(sub)
            return xa_vlin_sv_emit_packed_segs(sub, out, [[v, al_wrap((11 + al_wrap((lo * stride)))), al_wrap((out * stride))]], st)
    else:
        return None

# Attempts inline AIR-H lowering for small constant-length `vec-append`, `vec-sub`, `vec-take`, `vec-drop`, `vec-tail`.
def xa_vlin_sv_try_call_rt(rt_name, vnames, st):
    if (al_truthy(xa_vlin_sv_notc_p(st)) or (vnames is None)):
        return None
    elif (al_equal(rt_name, "rt_b_vecx_append") and al_num_eq(xa_list_len(vnames), 2)):
        va = nth(0, vnames)
        vb = nth(1, vnames)
        sa = xa_vlin_sv_get_vs(va, st)
        sb = xa_vlin_sv_get_vs(vb, st)
        if (pairp(sa) and
            pairp(sb) and
            al_num_eq(head(sa), head(sb)) and
            (al_wrap((tail(sa) + tail(sb))) <= 12)):
            sub = head(sa)
            m = tail(sa)
            n = tail(sb)
            out = al_wrap((m + n))
            if al_num_eq(sub, 104):
                return xa_vlin_sv_emit_boxed_segs(out, [[va, 0, m], [vb, 0, n]], None, st)
            else:
                stride = xa_vlin_sv_subtag_stride(sub)
                return xa_vlin_sv_emit_packed_segs(sub, out, [[va, 11, al_wrap((m * stride))], [vb, 11, al_wrap((n * stride))]], st)
        else:
            return None
    elif (al_equal(rt_name, "rt_b_vecx_sub") and al_num_eq(xa_list_len(vnames), 3)):
        sv = xa_vlin_sv_get_vs(nth(0, vnames), st)
        if pairp(sv):
            return xa_vlin_sv_try_slice(nth(0, vnames), head(sv), tail(sv), xa_vlin_sv_get_ci(nth(1, vnames), st), xa_vlin_sv_get_ci(nth(2, vnames), st), st)
        else:
            return None
    elif (al_equal(rt_name, "rt_b_vecx_take") and al_num_eq(xa_list_len(vnames), 2)):
        sv = xa_vlin_sv_get_vs(nth(0, vnames), st)
        if pairp(sv):
            return xa_vlin_sv_try_slice(nth(0, vnames), head(sv), tail(sv), 0, xa_vlin_sv_get_ci(nth(1, vnames), st), st)
        else:
            return None
    elif (al_equal(rt_name, "rt_b_vecx_drop") and al_num_eq(xa_list_len(vnames), 2)):
        sv = xa_vlin_sv_get_vs(nth(0, vnames), st)
        if pairp(sv):
            return xa_vlin_sv_try_slice(nth(0, vnames), head(sv), tail(sv), xa_vlin_sv_get_ci(nth(1, vnames), st), tail(sv), st)
        else:
            return None
    elif (al_equal(rt_name, "rt_b_vecx_tail") and al_num_eq(xa_list_len(vnames), 1)):
        sv = xa_vlin_sv_get_vs(nth(0, vnames), st)
        if pairp(sv):
            return xa_vlin_sv_try_slice(nth(0, vnames), head(sv), tail(sv), 1, tail(sv), st)
        else:
            return None
    else:
        return None

# Builds a closed-world frame `'vop` for constant-length vector append/slice builtins, or nil for other builtins.
def xa_vlin_sv_cw_frame(bn, args, argc):
    if (al_equal(bn, "vec-append") and al_num_eq(argc, 2)):
        return [sym("vop"), sym("append"), 0, 0, 2]
    elif (al_equal(bn, "vec-tail") and al_num_eq(argc, 1)):
        return [sym("vop"), sym("tail"), 1, 0, 1]
    elif (al_equal(bn, "vec-sub") and
        al_num_eq(argc, 3) and
        numberp(nth(1, args)) and
        (not f64p(nth(1, args))) and
        numberp(nth(2, args)) and
        (not f64p(nth(2, args)))):
        return [sym("vop"), sym("sub"), nth(1, args), nth(2, args), 3]
    elif (al_equal(bn, "vec-take") and
        al_num_eq(argc, 2) and
        numberp(nth(1, args)) and
        (not f64p(nth(1, args)))):
        return [sym("vop"), sym("take"), 0, nth(1, args), 2]
    elif (al_equal(bn, "vec-drop") and
        al_num_eq(argc, 2) and
        numberp(nth(1, args)) and
        (not f64p(nth(1, args)))):
        return [sym("vop"), sym("drop"), nth(1, args), 0, 2]
    else:
        return None

# Extracts `(air-kind . N)` from a closed-world fixed-length vector kind `(S tvec k N)` or plain-vec kind, else nil.
def xa_vlin_sv_cw_vec_shape(k):
    if (al_truthy(xa_air_l_cw_st_p(k)) and
        al_eq(head(k), sym("s")) and
        al_eq(nth(1, k), sym("tvec")) and
        numberp(nth(3, k))):
        return cons(nth(2, k), nth(3, k))
    else:
        pl = xa_air_l_cw_st_plain_len(k)
        if numberp(pl):
            return cons("vec", pl)
        else:
            return None

# Builds a closed-world fixed-length vector kind `(S tvec k N)` or `(S tup N)` for valid length `n`, else `'none`.
def xa_vlin_sv_cw_mk_kind(k, n):
    sub = xa_vlin_sv_kind_subtag(k)
    if ((sub is None) or (n < 0) or (n > xa_vlin_sv_max_len(sub))):
        return sym("none")
    elif al_equal(k, "vec"):
        return [sym("s"), sym("tup"), n]
    else:
        return [sym("s"), sym("tvec"), k, n]

# Evaluates a `'vop` closed-world frame over kind stack `vs`, preserving exact `(S tvec k N)`/`(S tup N)` shapes.
def xa_vlin_sv_cw_step(fr, vs, ctx):
    op = nth(1, fr)
    a = nth(2, fr)
    b = nth(3, fr)
    pr = xa_air_l_cw_take(vs, nth(4, fr), None)
    ks = xa_air_l_cw_k1_all(head(pr), None)
    k0 = head(ks)
    s0 = xa_vlin_sv_cw_vec_shape(k0)
    res = (sym("bot") if al_eq(k0, sym("bot")) else (sym("none") if (s0 is None) else ((
        lambda s1:
            (
                xa_vlin_sv_cw_mk_kind(head(s0), (tail(s0) + tail(s1)))
                if (pairp(s1) and al_equal(head(s0), head(s1)))
                else sym("none")
            )
    )(xa_vlin_sv_cw_vec_shape(nth(1, ks))) if al_eq(op, sym("append")) else ((
        xa_vlin_sv_cw_mk_kind(head(s0), (b - a))
        if ((a >= 0) and (a <= b) and (b <= tail(s0)))
        else sym("none")
    ) if al_eq(op, sym("sub")) else ((xa_vlin_sv_cw_mk_kind(head(s0), b) if ((b >= 0) and (b <= tail(s0))) else sym("none")) if al_eq(op, sym("take")) else ((
        xa_vlin_sv_cw_mk_kind(head(s0), (tail(s0) - a))
        if ((a >= 0) and (a <= tail(s0)))
        else sym("none")
    ) if (al_eq(op, sym("drop")) or al_eq(op, sym("tail"))) else sym("none")))))))
    return cons(cons(res, tail(pr)), ctx)

