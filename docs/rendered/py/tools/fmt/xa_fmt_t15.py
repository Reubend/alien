# [Alien pure view (python) | 24 fns, 0 structs | 4 effectful]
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when `hn` names a structural record type head (`record` or `!record`).
def xaf_t15_record_head_p(hn) -> bool:
    return (al_equal(hn, "record") or al_equal(hn, "!record"))

# True when `s` is a keyword symbol name (`:foo`, length >= 2).
def xaf_t15_kw_sym_p(s) -> bool:
    return (stringp(s) and (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 58))))

# True when `nd` is an associated type entry `(:type Name ...)` inside a `trait` or `impl`.
def xaf_t15_assoc_entry_p(nd) -> bool:
    return (
        al_eq(al_at(nd, 0), sym("list")) and
        (pairp(al_at(nd, 1)) and al_equal(xaf_sym_low(xaf_item_node(head(al_at(nd, 1)))), ":type"))
    )

# Lowercase associated type member name declared by `(:type Name ...)`, or nil.
def xaf_t15_assoc_member_name(nd):
    if (al_truthy(xaf_t15_assoc_entry_p(nd)) and pairp(tail(al_at(nd, 1)))):
        return xaf_sym_low(xaf_item_node(head(tail(al_at(nd, 1)))))
    else:
        return None

# Collect bare lowercase type variable names from a list of symbol items into a map.
# local
def xaf_t15_bare_tyvar_set(items, acc):
    if (items is None):
        return acc
    elif al_truthy(xaf_impl_tyvar_sym_p(xaf_item_node(head(items)))):
        return xaf_t15_bare_tyvar_set(tail(items), map_put(acc, xaf_sym_low(xaf_item_node(head(items))), True))
    else:
        return None

# True when any CST node under `nd` mentions a symbol present in `vset`.
# local
def xaf_t15_node_uses_var_p(nd, vset) -> bool:
    if al_truthy(xaf_is_sym_node(nd)):
        return al_bool((al_at(nd, 2) in vset))
    elif al_eq(al_at(nd, 0), sym("list")):
        return xaf_any_p(al_at(nd, 1), (lambda it: xaf_t15_node_uses_var_p(xaf_item_node(it), vset)))
    else:
        return None

# Shared parameterized-impl header predicate (Section 2.2): `a1` must be a list whose head is neither a
# defun head nor a keyword (`:type`), and `a0` must be a constraint list `((a T) ...)` / `(a)` or bare
# tyvar list `(a b ...)` whose variables appear in an N-ary trait target `a1`.
def xaf_t15_pimpl_hdr_p(a0: list[Any], a1: list[Any]) -> bool:
    return (
        (
            (
                (
                    lambda h1:
                        (
                            (
                                (
                                    al_or(
                                        xaf_t18b_impl_prefix_p(a0),
                                        lambda: al_or(
                                            xaf_impl_cons_shape_p(a0),
                                            lambda: (
                                                (
                                                    (
                                                        (
                                                            lambda vset:
                                                                (
                                                                    xaf_any_p(tail(al_at(a1, 1)), (lambda it: xaf_t15_node_uses_var_p(xaf_item_node(it), vset)))
                                                                    if (not (vset is None))
                                                                    else None
                                                                )
                                                        )(xaf_t15_bare_tyvar_set(al_at(a0, 1), {}))
                                                        if pairp(tail(al_at(a0, 1)))
                                                        else None
                                                    )
                                                    if pairp(al_at(a0, 1))
                                                    else None
                                                )
                                                if al_eq(al_at(a0, 0), sym("list"))
                                                else None
                                            )
                                        )
                                    )
                                    if (not al_truthy(xaf_t15_kw_sym_p(h1)))
                                    else None
                                )
                                if (not al_truthy(xaf_defun_head_p(h1)))
                                else None
                            )
                            if (not (h1 is None))
                            else None
                        )
                )(xaf_sym_low(xaf_item_node(head(al_at(a1, 1)))))
                if pairp(tail(al_at(a1, 1)))
                else None
            )
            if pairp(al_at(a1, 1))
            else None
        )
        if al_eq(al_at(a1, 0), sym("list"))
        else None
    )

# True when a trait or impl form is N-ary (>= 2 type arguments) or carries `:type` associated-type entries,
# preventing macro folding inside its members while preserving Wave-T11 unary folding behavior.
def xaf_t15_no_fold_trait_impl_p(hn: str, hdr: list[list[Any]], members: list[list[Any]]) -> bool:
    return al_or(
        xaf_any_p(members, (lambda it: xaf_t15_assoc_entry_p(xaf_item_node(it)))),
        lambda: (
            lambda app_it:
                (
                    lambda app_nd:
                        (al_eq(al_at(app_nd, 0), sym("list")) and al_bool((xaf_list_len(al_at(app_nd, 1)) >= 3)))
                )(xaf_item_node(app_it))
        )((head(tail(hdr)) if (al_equal(hn, "impl") and pairp(tail(hdr))) else head(hdr)))
    )

# Return a copy of `flags` with macro folding (slots 4 and 5) disabled for protected Wave-T15 trait/impl bodies.
def xaf_t15_flags_no_fold(flags: list[Any]) -> list[Any]:
    return [al_at(flags, 0), al_at(flags, 1), al_at(flags, 2), al_at(flags, 3), None, None]

# Construct a rebuilt record type CST list node tagged `'type-rec` so the emitter formats it with record layout.
# local
def xaf_t15_mk_rec_node(items, trail):
    return [sym("list"), items, trail, -1, -1, -1, sym("type-rec")]

# Construct a rebuilt generic header CST list node tagged `'t15-where-hdr` so the emitter wraps `:where` clauses.
# local
def xaf_t15_mk_where_hdr_node(items, trail):
    return [sym("list"), items, trail, -1, -1, -1, sym("t15-where-hdr")]

# Transform one field entry `(:k T)` or `(:k :opt T)` inside a `(record ...)` type node.
# local
def xaf_t15_xform_rec_field(it, bound, flags):
    nd = xaf_item_node(it)
    if (not al_eq(al_at(nd, 0), sym("list"))):
        return (None, it)
    else:
        xs = al_at(nd, 1)
        if (al_num_eq(xaf_list_len(xs), 2) and
            al_truthy(xaf_t15_kw_sym_p(xaf_sym_low(xaf_item_node(head(xs)))))):
            chg, ty2 = xaf_xform_type_node(xaf_item_node(head(tail(xs))), bound, flags)
            if al_truthy(chg):
                return (True, xaf_item_with_node(
                    it,
                    xaf_mk_list_node([head(xs), xaf_item_with_node(head(tail(xs)), ty2)], al_at(nd, 2))
                ))
            else:
                return (None, it)
        elif (al_num_eq(xaf_list_len(xs), 3) and
            al_truthy(xaf_t15_kw_sym_p(xaf_sym_low(xaf_item_node(head(xs))))) and
            al_equal(xaf_sym_low(xaf_item_node(head(tail(xs)))), ":opt")):
            chg, ty2 = xaf_xform_type_node(xaf_item_node(nth(2, xs)), bound, flags)
            if al_truthy(chg):
                return (True, xaf_item_with_node(
                    it,
                    xaf_mk_list_node([head(xs), head(tail(xs)), xaf_item_with_node(nth(2, xs), ty2)], al_at(nd, 2))
                ))
            else:
                return (None, it)
        else:
            return (None, it)

# Transform every field entry of a `(record ...)` or `(!record ...)` argument list.
# local
def xaf_t15_xform_rec_args(args, bound, flags, acc, any_chg):
    if (args is None):
        return (any_chg, reverse(acc))
    else:
        chg, it2 = xaf_t15_xform_rec_field(head(args), bound, flags)
        return xaf_t15_xform_rec_args(tail(args), bound, flags, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))

# Transform a `(record ...)` or `(!record ...)` type node, wrapping multi-field forms that exceed 88 columns.
def xaf_t15_xform_record_type(nd, items, bound, flags, src):
    hd_it = head(items)
    args = tail(items)
    chg, args2 = xaf_t15_xform_rec_args(args, bound, flags, None, None)
    new_args = (args2 if al_truthy(chg) else args)
    wrap_p = (
        ((xaf_node_over_col_p(nd, src, 88) if pairp(tail(args)) else None) if pairp(args) else None)
        if (not al_truthy(chg))
        else None
    )
    if (al_truthy(chg) or al_truthy(wrap_p)):
        return (True, xaf_t15_mk_rec_node(cons(hd_it, new_args), al_at(nd, 2)))
    else:
        return (None, nd)

# Split a generic header item list at `:where`, returning `(values before where-it constraints)`.
def xaf_t15_split_where(items, acc):
    if (items is None):
        return (reverse(acc), None, None)
    elif al_equal(xaf_sym_low(xaf_item_node(head(items))), ":where"):
        return (reverse(acc), head(items), tail(items))
    else:
        return xaf_t15_split_where(tail(items), cons(head(items), acc))

# Tag a generic `def` header containing `:where` when its single-line span exceeds 80 columns so `:where` wraps.
def xaf_t15_xform_where_hdr(hdr_nd, bound):
    if (not (al_eq(al_at(hdr_nd, 0), sym("list")) and pairp(al_at(hdr_nd, 1)))):
        return (None, hdr_nd)
    else:
        pre, w_it, ctrs = xaf_t15_split_where(al_at(hdr_nd, 1), None)
        if (pairp(pre) and
            (not (w_it is None)) and
            pairp(ctrs) and
            (al_truthy(xaf_node_over_col_p(hdr_nd, bound.get("__xaf_src__"), 80)) or
                al_truthy(xaf_t18b_trait_hdr_change_p(ctrs, bound)))):
            return (True, xaf_t15_mk_where_hdr_node(al_at(hdr_nd, 1), al_at(hdr_nd, 2)))
        else:
            return (None, hdr_nd)

# Emit record field lines at `fcol`, keeping `&open` and an optional row variable `r` together on the final line.
# local
def xaf_t15_emit_rec_lines(src, args, fcol, acc):
    if (args is None):
        return string_join(reverse(acc), "\n")
    else:
        it = head(args)
        rem = tail(args)
        hn = xaf_sym_low(xaf_item_node(it))
        if (al_equal(hn, "&open") and
            pairp(rem) and
            (tail(rem) is None) and
            al_num_eq(al_len(xaf_item_eol(it)), 0) and
            (xaf_item_triv(head(rem)) is None)):
            tr = xaf_emit_triv(xaf_item_triv(it), fcol, None)
            a_s = xaf_emit_item_body(src, it, fcol)
            r_s = xaf_emit_item_body(src, head(rem), al_wrap((fcol + al_wrap((al_len(a_s) + 1)))))
            return xaf_t15_emit_rec_lines(src, None, fcol, cons((tr + xaf_spaces(fcol) + a_s + " " + r_s), acc))
        else:
            tr = xaf_emit_triv(xaf_item_triv(it), fcol, None)
            bs = xaf_emit_item_body(src, it, fcol)
            return xaf_t15_emit_rec_lines(src, rem, fcol, cons((tr + xaf_spaces(fcol) + bs), acc))

# Pretty-print a `(record ...)` or `(!record ...)` node inline when <= 88 columns, else one field per line.
def xaf_t15_emit_record(src, nd, hd_s, args, trail, col):
    inl = (
        xaf_try_emit_inline_args(src, args, (col + 1 + al_len(hd_s)), 87, None)
        if ((trail is None) and (not al_truthy(xaf_has_nl(hd_s))))
        else None
    )
    if ((not (inl is None)) and ((col + 2 + al_len(hd_s) + al_len(inl)) <= 88)):
        return ("(" + hd_s + inl + ")")
    elif (args is None):
        return xaf_emit_close(("(" + hd_s), trail, al_wrap((col + 2)))
    else:
        return xaf_emit_close(
            ("(" + hd_s + "\n" + xaf_t15_emit_rec_lines(src, args, al_wrap((col + 2)), None)),
            trail,
            al_wrap((col + 2))
        )

# Emit `:where` constraints one per line aligned at `ccol`.
# local
def xaf_t15_emit_where_ctrs(src, ctrs, ccol, acc):
    if (ctrs is None):
        return bytes_concat(reverse(acc))
    else:
        it = head(ctrs)
        tr = xaf_emit_triv(xaf_item_triv(it), ccol, None)
        bs = xaf_t18b_emit_trait_hdr_item(src, it, ccol)
        return xaf_t15_emit_where_ctrs(src, tail(ctrs), ccol, cons(("\n" + tr + xaf_spaces(ccol) + bs), acc))

# Pretty-print a generic `def` header `(name tp ... :where c1 c2 ...)` inline when <= 80 cols, else one
# constraint per line aligned under the first constraint.
def xaf_t15_emit_where_hdr(src, nd, col):
    items = al_at(nd, 1)
    trail = al_at(nd, 2)
    flat = xaf_t18b_flat_effect_header(src, nd, col)
    inl = (
        xaf_try_emit_inline_args(src, items, al_wrap((col + 1)), 80, None)
        if (trail is None)
        else None
    )
    if ((not (flat is None)) and (al_wrap((col + al_len(flat))) <= 80)):
        return flat
    elif ((not (inl is None)) and ((col + 1 + al_len(inl)) <= 80)):
        return ("(" + al_sub(inl, 1, al_len(inl)) + ")")
    else:
        pre, w_it, ctrs = xaf_t15_split_where(items, None)
        pre_inl = (None if (pre is None) else xaf_try_emit_inline_args(src, pre, al_wrap((col + 1)), -1, None))
        pre_s = ("" if (pre is None) else (al_sub(pre_inl, 1, al_len(pre_inl)) if ((not (pre_inl is None)) and (al_len(pre_inl) > 0)) else xaf_emit_lines_loop(src, pre, al_wrap((col + 2)), None)))
        w_s = xaf_emit_item_body(src, w_it, al_wrap((col + 2)))
        c0 = head(ctrs)
        on_same_col = (col + 3 + al_len(pre_s) + al_len(w_s))
        c0_same = (
            xaf_t18b_emit_trait_hdr_item(src, c0, on_same_col)
            if ((not (pre_inl is None)) and
                (xaf_item_triv(w_it) is None) and
                (xaf_item_triv(c0) is None) and
                al_num_eq(al_len(xaf_item_eol(w_it)), 0))
            else None
        )
        same_ok = (
            al_bool((not (c0_same is None))) and
            (
                al_bool((not al_truthy(xaf_has_nl(c0_same)))) and
                al_bool((al_wrap((on_same_col + al_len(c0_same))) <= 80))
            )
        )
        if al_truthy(same_ok):
            rest_s = xaf_t15_emit_where_ctrs(src, tail(ctrs), on_same_col, None)
            return xaf_emit_close(("(" + pre_s + " " + w_s + " " + c0_same + rest_s), trail, on_same_col)
        else:
            wcol = al_wrap((col + 2))
            open_p = ("(\n" if ((pre_inl is None) and (not (pre is None))) else "(")
            wtr = xaf_emit_triv(xaf_item_triv(w_it), wcol, None)
            if ((al_len(xaf_item_eol(w_it)) > 0) or (not (xaf_item_triv(c0) is None))):
                ccol = al_wrap((wcol + 2))
                all_s = xaf_t15_emit_where_ctrs(src, ctrs, ccol, None)
                return xaf_emit_close((open_p + pre_s + "\n" + wtr + xaf_spaces(wcol) + w_s + all_s), trail, ccol)
            else:
                ccol = al_wrap((wcol + al_wrap((al_len(w_s) + 1))))
                c0_s = xaf_t18b_emit_trait_hdr_item(src, c0, ccol)
                rest_s = xaf_t15_emit_where_ctrs(src, tail(ctrs), ccol, None)
                return xaf_emit_close(
                    (open_p + pre_s + "\n" + wtr + xaf_spaces(wcol) + w_s + " " + c0_s + rest_s),
                    trail,
                    ccol
                )

# Self-test part 1: multi-parameter traits, N-ary concrete and parameterized impls, `(def- ...)` concrete impl,
# and `:where` constraints (both short inline and long wrapped) stay clean and idempotent.
# local
# !caps: (!io !fs !exec)
def xaf_st_t15_traits():
    all = [True, True, True, True, None, None]
    all_fold = [True, True, True, True, True, None]
    return xaf_all_pass(
        xaf_st_unchanged(
            "t15-mp-trait-impl-where-inline",
            ("(trait (Convert a b)\n" + "  (convert ((x a)) -> b))\n" + "(impl (Convert i64 str)\n" + "  (def convert ((x i64)) -> str (number-to-string x)))\n" + "(impl ((a Show) (b Show)) (Convert (pair a b) str)\n" + "  (def convert ((x (pair a b))) -> str (cat (shw (car x)) (shw (cdr x)))))\n" + "(impl (a b) (Convert (pair a b) i64)\n" + "  (def convert ((x (pair a b))) -> i64 0))\n" + "(impl (a b) (Show (pair a b))\n" + "  (def show ((x (pair a b))) -> str \"p\"))\n" + "(trait (Bijection a b) :super ((Convert a b) (Convert b a))\n" + "  (def consistent-p ((x a) (y b)) -> bool\n" + "    (and (equal (convert x) y) (equal (convert y) x))))\n" + "(def (to-pair a b :where (Convert a b)) ((x a)) -> (pair a b)\n" + "  (cons x (convert x)))\n"),
            all
        ),
        xaf_st_case(
            "t15-impl-defminus-is-concrete",
            ("(impl (Show i64)\n" + "  (def- helper ((x i64)) -> str (let ((s (number-to-string x))) (let ((t2 (cat s \"!\"))) t2)))\n" + "  (def show ((x i64)) -> str (helper x)))\n"),
            ("(impl (Show i64)\n" + "  (def- helper ((x i64)) -> str\n" + "    (let* ((s (number-to-string x))\n" + "           (t2 (cat s \"!\")))\n" + "      t2))\n" + "  (def show ((x i64)) -> str (helper x)))\n"),
            all
        ),
        xaf_st_case(
            "t15-where-long-wraps-under-first",
            ("(def (transform-seq-values a b c :where (Convert a b) (Convert b c) (Show a) (Show c)) ((x a)) -> c\n" + "  (convert (convert x)))\n"),
            ("(def (transform-seq-values a b c :where (Convert a b)\n" + "                                        (Convert b c)\n" + "                                        (Show a)\n" + "                                        (Show c))\n" + "  ((x a)) -> c\n" + "  (convert (convert x)))\n"),
            all
        ),
        xaf_st_unchanged(
            "t15-where-empty-prefix-malformed-no-corrupt",
            "(def (:where (Show a) (Eq b) (Ord c) (Convert a b) (Convert b c) (Show d) (Show e) (Show f)) ((x a)) -> a x)\n",
            all
        ),
        xaf_st_unchanged(
            "t15-nary-impl-no-fold",
            ("(defmacro inc1 (x) `(+ (* ,x 2) 1))\n" + "(impl (Convert i64 i64)\n" + "  (def convert ((x i64)) -> i64 (+ (* x 2) 1)))\n" + "(impl ((a Show) (b Show)) (Convert (pair a b) i64)\n" + "  (def convert ((x (pair a b))) -> i64 (+ (* 3 2) 1)))\n"),
            all_fold
        )
    )

# Self-test part 2: associated types `(:type Elem)`, bounds, bindings, `(Elem c)` projections,
# equality constraints, member shadowing, and no false discovery.
# local
# !caps: (!io !fs !exec)
def xaf_st_t15_assoc():
    all = [True, True, True, True, None, None]
    all_fold = [True, True, True, True, True, None]
    dcfg_low = [True, "auto-mac-", 1, 15, None]
    dcfg_ho = [True, "auto-mac-", 1, 15, True]
    return xaf_all_pass(
        xaf_st_unchanged(
            "t15-assoc-types-and-eq-constraints",
            ("(trait (Seq c)\n" + "  (:type Elem Show)\n" + "  (seq-head ((xs c)) -> (? Elem))\n" + "  (seq-len ((xs c)) -> i64))\n" + "(impl (a) (Seq (list a))\n" + "  (:type Elem a)\n" + "  (def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs)))\n" + "  (def seq-len ((xs (list a))) -> i64 (len xs)))\n" + "(impl (Seq str)\n" + "  (:type Elem i64)\n" + "  (def seq-head ((xs str)) -> (? i64) (if (fx= (len xs) 0) nil (byte xs 0)))\n" + "  (def seq-len ((xs str)) -> i64 (len xs)))\n" + "(def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c)\n" + "  (let ((h (seq-head xs))) (if (null h) d h)))\n" + "(def (sum-seq c :where (Seq c) (= (Elem c) i64)) ((xs c)) -> i64\n" + "  (seq-len xs))\n"),
            all
        ),
        xaf_st_unchanged(
            "t15-assoc-no-fold-and-member-shadow",
            ("(defmacro inc1 (x) `(+ (* ,x 2) 1))\n" + "(defmacro elem (x) `(+ ,x 10))\n" + "(trait (Seq c)\n" + "  (:type Elem)\n" + "  (seq-len ((xs c)) -> i64))\n" + "(impl (Seq str)\n" + "  (:type Elem i64)\n" + "  (def seq-len ((xs str)) -> i64 (+ (* (len xs) 2) 1)))\n" + "(def use-it ((x i64)) -> i64 (+ x 10))\n"),
            all_fold
        ),
        xaf_st_no_type_candidates(
            "t15-assoc-no-false-discover",
            "t15-assoc.aln",
            ("(trait (Seq c)\n" + "  (:type Elem Show)\n" + "  (seq-head ((xs c)) -> (? Elem)))\n" + "(impl (Seq str)\n" + "  (:type Elem i64)\n" + "  (def seq-head ((xs str)) -> (? i64) nil))\n"),
            dcfg_low,
            dcfg_ho
        )
    )

# Self-test part 3: typed structural records `(record ...)` and `(!record ...)`, optional keys, `&open r`,
# wrapping when over 88 cols, uniqueness threading safety, comment preservation, and stream-mode parity.
# local
# !caps: (!io !fs !exec)
def xaf_st_t15_records():
    all = [True, True, True, True, None, None]
    s_rec_inline = ("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n" + "(type Config (record (:host str) (:port Port) (:tls (? bool)) (:timeout :opt i64)))\n" + "(def (get-host r) ((cfg (record (:host str) &open r))) -> str (get cfg ':host))\n" + "(def (with-host r) ((cfg (record (:host str) &open r)) (h str))\n" + "  -> (record (:host str) &open r)\n" + "  (put cfg ':host h))\n" + "(def bump ((c (!record (:host str) (:port i64)))) -> (!record (:host str) (:port i64))\n" + "  (put c ':port 443))\n")
    s_rec_long = "(type BigCfg (record (:host str) (:port i64) (:tls (? bool)) (:timeout :opt i64) (:retries :opt i64) &open r))\n"
    s_rec_long_out = ("(type BigCfg\n" + "  (record\n" + "    (:host str)\n" + "    (:port i64)\n" + "    (:tls (? bool))\n" + "    (:timeout :opt i64)\n" + "    (:retries :opt i64)\n" + "    &open r))\n")
    return xaf_all_pass(
        xaf_st_unchanged("t15-records-inline-and-open-row", s_rec_inline, all),
        xaf_st_case("t15-records-long-wraps-with-open-last", s_rec_long, s_rec_long_out, all),
        xaf_st_thread_typing(
            "t15-record-uniq-threading-safety",
            all,
            "(import ext)\n",
            ("(def f-rec ((c (record (:k str)))) -> (record (:k str))")("c", "a", "b", None),
            ("(def f-urec ((c (!record (:k str)))) -> (!record (:k str))")("c", "a", "b", True)
        ),
        xaf_st_cmt_ok(
            "t15-records-and-where-comments-preserved",
            (";; Config record\n" + "(type Cfg (record (:host str) ; hostname\n" + "                  (:timeout :opt i64) ; ms\n" + "                  &open r))\n" + "(def (f a b :where (Convert a b)) ((x a)) -> b ; return-only\n" + "  (let ((y (convert x))) (let ((z y)) z)))\n"),
            all
        ),
        xaf_st_cmt_ok(
            "t15-where-eol-and-c0-leading-comments-preserved",
            ("(def (load-a s :where ; where eol\n" + "  (Store s\n" + "    (!io !fs))\n" + "  (Show s)) ((x s)) -> str\n" + "  (store-get x))\n" + "(def (load-b s :where\n" + "  ; c0 leading\n" + "  (Show s)\n" + "  (Store s\n" + "    (!io !fs))) ((x s)) -> str\n" + "  (store-get x))\n"),
            all
        ),
        xaf_st_case(
            "t15-where-pre-comment-breaks-after-open-paren",
            ("(def (load-a s ; cmt\n" + "  :where (Store s\n" + "    (!io !fs))) ((x s)) -> str\n" + "  (store-get x))\n"),
            ("(def (\n" + "       load-a\n" + "       s ; cmt\n" + "       :where (Store s (!io !fs)))\n" + "  ((x s)) -> str\n" + "  (store-get x))\n"),
            all
        ),
        (
            lambda pad:
                (
                    lambda big_src:
                        (
                            lambda ok1, chg1, out1:
                                (
                                    lambda ok2, chg2, out2:
                                        (
                                            (print("  [PASS] t15-stream-mode-parity-and-idempotence"), True)[-1]
                                            if (al_truthy(ok1) and
                                                al_truthy(chg1) and
                                                al_equal(out1, (pad + s_rec_long_out)) and
                                                al_truthy(ok2) and
                                                (not al_truthy(chg2)) and
                                                al_equal(out2, out1))
                                            else (print(("[FAIL] t15-stream-mode-parity-and-idempotence:\n" + out1)), None)[-1]
                                        )
                                )(*(xaf_format_source(out1, all)))
                        )(*(xaf_format_source(big_src, all)))
                )((pad + s_rec_long))
        )(xaf_st_repeat(
                60,
                ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n",
                None
            ))
    )

# Run all Wave-T15 formatting self-test groups.
# !caps: (!io !fs !exec)
def xaf_run_wave_t15_self_tests():
    return xaf_all_pass(xaf_st_t15_traits(), xaf_st_t15_assoc(), xaf_st_t15_records())

