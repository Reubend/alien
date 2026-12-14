# [Alien pure view (python) | 84 fns, 0 structs | 0 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Scan string literal state across [i, end)
# Tail-recursive counter for leading ASCII spaces on a line.
# local
def xaf_count_lead_spaces_loop(s: str, i: int, n: int, acc: int) -> int:
    if (i >= n):
        return acc
    elif al_num_eq(al_at(s, i), 32):
        return xaf_count_lead_spaces_loop(s, al_wrap((i + 1)), n, al_wrap((acc + 1)))
    else:
        return acc

# Count leading ASCII space characters on a line to compute relative indentation shifts.
def xaf_count_lead_spaces(s, i, n):
    return xaf_count_lead_spaces_loop(s, i, n, 0)

# Shift indentation of subsequent lines in a verbatim span while leaving multi-line string/|symbol| bodies
# and blank/whitespace-only (including CRLF) lines untouched.
def xaf_reindent_lines(s, i, n, delta, instr, acc):
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        nl = bytes_find_byte(s, i, 10)
        lend = (n if (nl < 0) else nl)
        nxt = (n if (nl < 0) else al_wrap((nl + 1)))
        line = al_sub(s, i, lend)
        nl_s = ("" if (nl < 0) else "\n")
        instr2 = xaf_scan_mode(s, i, lend, instr, None)
        hws_end = xaf_skip_horiz_ws(s, i, lend)
        if (al_truthy(xaf_lit_p(instr)) or (hws_end >= lend)):
            return xaf_reindent_lines(s, nxt, n, delta, instr2, cons((line + nl_s), acc))
        else:
            lsp = xaf_count_lead_spaces(s, i, lend)
            nind = al_wrap((lsp + delta))
            cind = (0 if (nind < 0) else nind)
            rest = al_sub(s, al_wrap((i + lsp)), lend)
            return xaf_reindent_lines(s, nxt, n, delta, instr2, cons((xaf_spaces(cind) + rest + nl_s), acc))

# Emit an untouched source span verbatim, reindenting continuation lines only when its starting column changed.
def xaf_reindent_span(src, st, en, old_col, new_col):
    raw = al_sub(src, st, en)
    if (al_num_eq(old_col, new_col) or (not al_truthy(xaf_has_nl(raw)))):
        return raw
    else:
        nl = bytes_find_byte(raw, 0, 10)
        first = al_sub(raw, 0, al_wrap((nl + 1)))
        instr1 = xaf_scan_mode(raw, 0, nl, None, None)
        delta = al_wrap((new_col - old_col))
        return (first + xaf_reindent_lines(raw, al_wrap((nl + 1)), al_len(raw), delta, instr1, None))

# Push a non-empty fragment onto reversed output list `acc`.
# local
def xaf_push(s: str, acc: XafStrlist) -> XafStrlist:
    if (al_len(s) > 0):
        return cons(s, acc)
    else:
        return acc

# True when the last non-empty fragment in `acc` ends with a live `;` line comment (O(1) leaf check).
# local
def xaf_acc_ends_with_cmt_p(acc) -> bool:
    return (xaf_has_trailing_line_cmt(head(acc)) if (not (acc is None)) else None)

# Stream leading blank lines and `;` comments aligned to `col` directly onto reversed fragment list `acc`.
# local
def xaf_emit_triv_acc(triv, col, acc):
    if (triv is None):
        return acc
    else:
        t0 = head(triv)
        if al_eq(head(t0), sym("blank")):
            return xaf_emit_triv_acc(tail(triv), col, cons("\n", acc))
        else:
            return xaf_emit_triv_acc(tail(triv), col, cons("\n", cons(tail(t0), xaf_push(xaf_spaces(col), acc))))

# Render leading blank lines and `;` comments aligned to the target column.
def xaf_emit_triv(triv, col, acc):
    return bytes_concat(reverse(xaf_emit_triv_acc(triv, col, acc)))

# Close a streamed S-expression in `acc`, breaking onto a new indented line if trailing comments are present.
# local
def xaf_emit_close_acc(acc, trail, col):
    tr = xaf_strip_blank_triv(trail, None)
    need_nl = (True if (not (tr is None)) else xaf_acc_ends_with_cmt_p(acc))
    if al_truthy(need_nl):
        return cons(")", xaf_push(xaf_spaces(col), xaf_emit_triv_acc(tr, col, cons("\n", acc))))
    else:
        return cons(")", acc)

# Close a formatted S-expression, breaking onto a new indented line if trailing comments are present.
def xaf_emit_close(body_s, trail, col):
    return bytes_concat(reverse(xaf_emit_close_acc(xaf_push(body_s, None), trail, col)))

# Stream a CST item's node followed by any attached same-line EOL comment onto `acc`.
# local
def xaf_emit_item_body_acc(src, it, col, acc):
    acc1 = xaf_emit_node_acc(src, xaf_item_node(it), col, acc)
    eol = xaf_item_eol(it)
    if (al_len(eol) > 0):
        return cons(eol, cons(" ", acc1))
    else:
        return acc1

# Emit a CST item's node followed by any attached same-line EOL comment.
def xaf_emit_item_body(src, it, col):
    return bytes_concat(reverse(xaf_emit_item_body_acc(src, it, col, None)))

# Stream a sequence of CST items one per line aligned to `col` onto `acc` without quadratic string copying.
# local
def xaf_emit_lines_acc(src, items, col, acc):
    if (items is None):
        return acc
    else:
        it = head(items)
        acc1 = xaf_push(xaf_spaces(col), xaf_emit_triv_acc(xaf_item_triv(it), col, acc))
        acc2 = xaf_emit_item_body_acc(src, it, col, acc1)
        acc3 = (acc2 if (tail(items) is None) else cons("\n", acc2))
        return xaf_emit_lines_acc(src, tail(items), col, acc3)

# Render a sequence of CST items one per line aligned to a common column.
def xaf_emit_lines_loop(src, items, col, acc):
    return bytes_concat(reverse(xaf_emit_lines_acc(src, items, col, acc)))

# Stream `let`/`let*` binding pairs aligned under the opening binding paren onto `acc`, keeping comments intact.
# local
def xaf_emit_let_bnds_acc(src, bitems, bcol, acc, firstp):
    if (bitems is None):
        return acc
    else:
        it = head(bitems)
        tr = xaf_item_triv(it)
        acc1 = (
            acc
            if (al_truthy(firstp) and (tr is None))
            else xaf_push(xaf_spaces(bcol), xaf_emit_triv_acc(tr, bcol, (cons("\n", acc) if al_truthy(firstp) else acc)))
        )
        acc2 = xaf_emit_item_body_acc(src, it, bcol, acc1)
        acc3 = (acc2 if (tail(bitems) is None) else cons("\n", acc2))
        return xaf_emit_let_bnds_acc(src, tail(bitems), bcol, acc3, None)

# Return the tighter of two column caps, where a negative cap means unbounded.
# local
def xaf_min_end(a: int, b: int) -> int:
    if (a < 0):
        return b
    elif (b < 0):
        return a
    elif (a < b):
        return a
    else:
        return b

# Return true when `end-col` fits within optional column cap `max-end` (negative means unbounded).
# local
def xaf_fits_end_p(end_col: int, max_end: int) -> bool:
    return (al_bool((max_end < 0)) or al_bool((end_col <= max_end)))

# Render a single CST item onto one line within `max-end`, or nil if multiline, over budget, or disallowed EOL comment.
def xaf_try_emit_item_single(src, it, col: int, max_end: int, allow_eol: bool):
    eol = xaf_item_eol(it)
    el = al_len(eol)
    if ((not al_truthy(allow_eol)) and (el > 0)):
        return None
    else:
        nd_max = (max_end if ((max_end < 0) or al_num_eq(el, 0)) else al_wrap((max_end - al_wrap((el + 1)))))
        s = xaf_try_emit_single(src, xaf_item_node(it), col, nd_max)
        if (s is None):
            return None
        elif (el > 0):
            return (s + " " + eol)
        else:
            return s

# Render call arguments onto one line with bounded column budget `max-end`, returning nil in O(1) once exceeded.
def xaf_try_emit_inline_args(src, items, col: int, max_end: int, acc):
    if (items is None):
        return bytes_concat(reverse(acc))
    else:
        it = head(items)
        tr = xaf_item_triv(it)
        eol = xaf_item_eol(it)
        if ((not (tr is None)) or (al_len(eol) > 0) or ((max_end >= 0) and (col >= max_end))):
            return None
        else:
            item_max = (-1 if (max_end < 0) else al_wrap((max_end - 1)))
            s = xaf_try_emit_single(src, xaf_item_node(it), col, item_max)
            if (s is None):
                return None
            else:
                return xaf_try_emit_inline_args(src, tail(items), (col + 1 + al_len(s)), max_end, cons((" " + s), acc))

# True when a synthetic list node's special-form layout always emits at least one newline.
# local
def xaf_list_always_ml_p(hn, args) -> bool:
    if (hn is None):
        return None
    elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(al_at(xaf_item_node(head(args)), 0), sym("list"))):
        return True
    elif (al_equal(hn, "->>") and pairp(args) and pairp(tail(args))):
        return True
    elif (al_equal(hn, "cond") and pairp(args)):
        return True
    elif (al_equal(hn, "if") and (xaf_list_len(args) >= 2)):
        return True
    elif (al_truthy(xaf_defun_head_p(hn)) and
        (xaf_list_len(args) >= 3) and
        (not al_truthy(xaf_item_has_cmts_p(head(args)))) and
        (not al_truthy(xaf_item_has_cmts_p(head(tail(args)))))):
        return True
    elif ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and
        (xaf_list_len(args) >= 3) and
        (not al_truthy(xaf_item_has_cmts_p(head(args))))):
        return True
    elif (al_equal(hn, "lambda") and pairp(args) and (not al_truthy(xaf_item_has_cmts_p(head(args))))):
        _lhdr, lbody = xaf_skip_lambda_header(tail(args))
        return al_bool((not (lbody is None)))
    elif (pairp(args) and
        pairp(tail(args)) and
        (al_equal(hn, "case") or al_equal(hn, "match") or al_equal(hn, "module")) and
        (not al_truthy(xaf_item_has_cmts_p(head(args))))):
        return True
    elif (pairp(args) and
        al_truthy(xaf_trait_impl_head_p(hn)) and
        al_eq(al_at(xaf_item_node(head(args)), 0), sym("list"))):
        _hdr, members = xaf_split_trait_impl_hdr(hn, args)
        return al_bool((not (members is None)))
    elif (pairp(args) and
        (al_equal(hn, "progn") or al_equal(hn, "with-arena") or al_equal(hn, "recv-match"))):
        return True
    elif al_truthy((
        lambda bn:
            (
                pairp(args) and
                (
                    al_bool((xaf_list_len(args) >= 3)) and
                    (
                        al_equal(bn, "if-let") or
                        (al_equal(bn, "when") or (al_equal(bn, "unless") or al_equal(bn, "when-let")))
                    )
                )
            )
    )(xaf_base_sym_name(hn))):
        return True
    else:
        return None

# Emit a synthetic `(hd arg ...)` list onto one line within `lim`, or nil if it wraps or exceeds budget.
# local
def xaf_try_emit_list_inline(src, hd_nd, args, trail, col: int, lim: int):
    if ((lim >= 0) and (al_wrap((col + 2)) >= lim)):
        return None
    else:
        hd_max = (-1 if (lim < 0) else al_wrap((lim - (1 if (args is None) else 2))))
        hd_s = xaf_try_emit_single(src, hd_nd, al_wrap((col + 1)), hd_max)
        if (hd_s is None):
            return None
        elif (args is None):
            if ((not (xaf_strip_blank_triv(trail, None) is None)) or
                al_truthy(xaf_has_trailing_line_cmt(hd_s)) or
                (not al_truthy(xaf_fits_end_p((col + 2 + al_len(hd_s)), lim)))):
                return None
            else:
                return ("(" + hd_s + ")")
        elif (not (trail is None)):
            return None
        else:
            inl = xaf_try_emit_inline_args(src, args, (col + 1 + al_len(hd_s)), (-1 if (lim < 0) else al_wrap((lim - 1))), None)
            if ((not (inl is None)) and al_truthy(xaf_fits_end_p((col + 2 + al_len(hd_s) + al_len(inl)), lim))):
                return ("(" + hd_s + inl + ")")
            else:
                return None

# Emit a synthetic list CST node onto one line within `max-end`, returning nil in O(1) when multiline.
# local
def xaf_try_emit_list_single(src, nd, col: int, max_end: int):
    items = al_at(nd, 1)
    trail = al_at(nd, 2)
    if (items is None):
        if ((xaf_strip_blank_triv(trail, None) is None) and
            al_truthy(xaf_fits_end_p(al_wrap((col + 2)), max_end))):
            return "()"
        else:
            return None
    else:
        hd_it = head(items)
        hd_nd = xaf_item_node(hd_it)
        hn = xaf_sym_low(hd_nd)
        args = tail(items)
        tag = al_vec_get_or(nd, 6, None)
        if (al_truthy(xaf_item_has_cmts_p(hd_it)) or al_truthy(xaf_list_always_ml_p(hn, args))):
            return None
        elif (al_equal(hn, "->>") and pairp(args)):
            init_it = head(args)
            if ((not (xaf_strip_blank_triv(xaf_item_triv(init_it), None) is None)) or
                (not (xaf_strip_blank_triv(trail, None) is None))):
                return None
            else:
                is_ = xaf_try_emit_item_single(src, init_it, al_wrap((col + 5)), (-1 if (max_end < 0) else al_wrap((max_end - 1))), None)
                if ((not (is_ is None)) and
                    (not al_truthy(xaf_has_trailing_line_cmt(is_))) and
                    al_truthy(xaf_fits_end_p((col + 6 + al_len(is_)), max_end))):
                    return ("(->> " + is_ + ")")
                else:
                    return None
        elif (al_equal(hn, "cond") and (args is None)):
            if ((xaf_strip_blank_triv(trail, None) is None) and
                al_truthy(xaf_fits_end_p(al_wrap((col + 6)), max_end))):
                return "(cond)"
            else:
                return None
        elif ((al_equal(hn, "progn") or al_equal(hn, "with-arena") or al_equal(hn, "recv-match")) and
            (args is None)):
            return xaf_try_emit_list_inline(src, hd_nd, None, trail, col, max_end)
        elif (pairp(args) and
            (tail(args) is None) and
            (al_equal(hn, "case") or
                al_equal(hn, "match") or
                al_equal(hn, "module") or
                al_equal(hn, "lambda")) and
            (not al_truthy(xaf_item_has_cmts_p(head(args))))):
            if (not (xaf_strip_blank_triv(trail, None) is None)):
                return None
            else:
                hd_s = xaf_try_emit_single(src, hd_nd, al_wrap((col + 1)), (-1 if (max_end < 0) else al_wrap((max_end - 2))))
                a0_s = (
                    None
                    if (hd_s is None)
                    else xaf_try_emit_item_single(src, head(args), (col + al_len(hn) + 2), (-1 if (max_end < 0) else al_wrap((max_end - 1))), None)
                )
                if ((not (a0_s is None)) and
                    (not al_truthy(xaf_has_trailing_line_cmt(a0_s))) and
                    al_truthy(xaf_fits_end_p((col + 3 + al_len(hd_s) + al_len(a0_s)), max_end))):
                    return ("(" + hd_s + " " + a0_s + ")")
                else:
                    return None
        elif (pairp(args) and
            al_truthy(xaf_trait_impl_head_p(hn)) and
            al_eq(al_at(xaf_item_node(head(args)), 0), sym("list"))):
            return None
        elif al_eq(tag, sym("type-rec")):
            return xaf_try_emit_list_inline(src, hd_nd, args, trail, col, xaf_min_end(max_end, 88))
        elif al_eq(tag, sym("t15-where-hdr")):
            lim = xaf_min_end(max_end, 80)
            flat = xaf_t18b_flat_effect_header(src, nd, col)
            if ((not (flat is None)) and
                (not al_truthy(xaf_has_nl(flat))) and
                al_truthy(xaf_fits_end_p(al_wrap((col + al_len(flat))), lim))):
                return flat
            elif (not (trail is None)):
                return None
            else:
                inl = xaf_try_emit_inline_args(src, items, al_wrap((col + 1)), lim, None)
                if ((not (inl is None)) and al_truthy(xaf_fits_end_p((col + 1 + al_len(inl)), lim))):
                    return ("(" + al_sub(inl, 1, al_len(inl)) + ")")
                else:
                    return None
        elif al_eq(tag, sym("t18-ty-pat")):
            return xaf_try_emit_list_inline(src, hd_nd, args, trail, col, max_end)
        elif al_eq(tag, sym("t18-bind-form")):
            return xaf_try_emit_list_inline(src, hd_nd, args, trail, col, xaf_min_end(max_end, 80))
        elif al_eq(tag, sym("t21-len")):
            flat = xaf_t21_flat_len_node(src, nd, col)
            if (not (flat is None)):
                if ((not al_truthy(xaf_has_nl(flat))) and
                    al_truthy(xaf_fits_end_p(al_wrap((col + al_len(flat))), max_end))):
                    return flat
                else:
                    return None
            else:
                return xaf_try_emit_list_inline(src, hd_nd, args, trail, col, xaf_min_end(max_end, 80))
        elif al_eq(tag, sym("t21a-newtype")):
            lim = xaf_min_end(max_end, 88)
            n = xaf_list_len(args)
            if ((trail is None) and (al_num_eq(n, 2) or al_num_eq(n, 3))):
                return xaf_try_emit_list_inline(src, hd_nd, args, None, col, lim)
            else:
                return None
        else:
            budget = (88 if al_eq(tag, sym("type-or")) else 80)
            return xaf_try_emit_list_inline(src, hd_nd, args, trail, col, xaf_min_end(max_end, budget))

# Emit a synthetic dotted-pair CST node onto one line within `max-end`, or nil if multiline or over budget.
# local
def xaf_try_emit_dot_single(src, nd, col: int, max_end: int):
    items = al_at(nd, 1)
    tail_it = al_at(nd, 2)
    trail = al_at(nd, 3)
    if ((not (trail is None)) or
        (not (xaf_item_triv(tail_it) is None)) or
        (al_len(xaf_item_eol(tail_it)) > 0)):
        return None
    else:
        dot_lim = xaf_min_end((80 if (max_end < 0) else al_wrap((max_end + 1))), 80)
        inl_hd = xaf_try_emit_inline_args(src, items, al_wrap((col + 1)), al_wrap((dot_lim - 4)), None)
        if (inl_hd is None):
            return None
        else:
            t_col = (col + 4 + al_len(inl_hd))
            t_s = xaf_try_emit_single(src, xaf_item_node(tail_it), t_col, al_wrap((dot_lim - 1)))
            if ((not (t_s is None)) and
                ((col + 5 + al_len(inl_hd) + al_len(t_s)) <= 80) and
                al_truthy(xaf_fits_end_p((col + 4 + al_len(inl_hd) + al_len(t_s)), max_end))):
                return ("(" + al_sub(inl_hd, 1, al_len(inl_hd)) + " . " + t_s + ")")
            else:
                return None

# Emit a CST node onto a single line within optional column cap `max-end`, or return nil in O(<=88) steps.
def xaf_try_emit_single(src, nd, col: int, max_end: int):
    st = xaf_node_start(nd)
    if (st >= 0):
        en = xaf_node_end(nd)
        n = al_wrap((en - st))
        if ((not al_truthy(xaf_fits_end_p(al_wrap((col + n)), max_end))) or
            (bytes_find_byte_in(src, st, en, 10) >= 0)):
            return None
        else:
            return al_sub(src, st, en)
    else:
        k = al_at(nd, 0)
        if al_eq(k, sym("atom")):
            raw = al_at(nd, 1)
            if ((not al_truthy(xaf_fits_end_p(al_wrap((col + al_len(raw))), max_end))) or
                al_truthy(xaf_has_nl(raw))):
                return None
            else:
                return raw
        elif al_eq(k, sym("quote")):
            qi = al_at(nd, 2)
            qstr = al_at(nd, 1)
            qtr = xaf_strip_blank_triv(xaf_item_triv(qi), None)
            if (not (qtr is None)):
                return None
            else:
                s = xaf_try_emit_item_single(src, qi, al_wrap((col + al_len(qstr))), max_end, True)
                if (s is None):
                    return None
                else:
                    return (qstr + s)
        elif al_eq(k, sym("dot")):
            return xaf_try_emit_dot_single(src, nd, col, max_end)
        elif al_eq(k, sym("vec")):
            items = al_at(nd, 1)
            trail = al_at(nd, 2)
            if (items is None):
                if ((xaf_strip_blank_triv(trail, None) is None) and
                    al_truthy(xaf_fits_end_p(al_wrap((col + 3)), max_end))):
                    return "#()"
                else:
                    return None
            elif (not (trail is None)):
                return None
            else:
                lim = xaf_min_end(max_end, 78)
                inl = xaf_try_emit_inline_args(src, items, al_wrap((col + 2)), lim, None)
                if ((not (inl is None)) and al_truthy(xaf_fits_end_p((col + 2 + al_len(inl)), lim))):
                    return ("#(" + al_sub(inl, 1, al_len(inl)) + ")")
                else:
                    return None
        elif al_eq(k, sym("list")):
            return xaf_try_emit_list_single(src, nd, col, max_end)
        else:
            return None

# Stream one `cond` clause inline if short and comment-free, otherwise as a multi-line indented block onto `acc`.
# local
def xaf_emit_cond_clause_acc(src, ci, col, acc):
    cnd = xaf_item_node(ci)
    acc0 = xaf_push(xaf_spaces(col), xaf_emit_triv_acc(xaf_item_triv(ci), col, acc))
    eol = xaf_item_eol(ci)
    add_eol = (lambda a: (cons(eol, cons(" ", a)) if (al_len(eol) > 0) else a))
    if (not al_eq(al_at(cnd, 0), sym("list"))):
        return add_eol(xaf_emit_node_acc(src, cnd, col, acc0))
    else:
        citems = al_at(cnd, 1)
        if ((citems is None) or (xaf_node_start(cnd) >= 0)):
            return add_eol(xaf_emit_node_acc(src, cnd, col, acc0))
        elif al_num_eq(xaf_list_len(citems), 2):
            t_it = head(citems)
            b_it = head(tail(citems))
            t_tr = xaf_strip_blank_triv(xaf_item_triv(t_it), None)
            b_tr = xaf_item_triv(b_it)
            ts_inl = (
                xaf_try_emit_item_single(src, t_it, al_wrap((col + 1)), 77, None)
                if ((t_tr is None) and (b_tr is None) and (al_at(cnd, 2) is None))
                else None
            )
            bs_inline = (
                xaf_try_emit_item_single(src, b_it, (col + 2 + al_len(ts_inl)), 77, None)
                if ((not (ts_inl is None)) and (not al_truthy(xaf_has_trailing_line_cmt(ts_inl))))
                else None
            )
            if ((not (bs_inline is None)) and
                (not al_truthy(xaf_has_trailing_line_cmt(bs_inline))) and
                ((col + 3 + al_len(ts_inl) + al_len(bs_inline)) <= 78)):
                return add_eol(cons(")", cons(bs_inline, cons(" ", cons(ts_inl, cons("(", acc0))))))
            else:
                bcol = al_wrap((col + 1))
                acc1 = (
                    xaf_emit_item_body_acc(src, t_it, bcol, cons("(", acc0))
                    if (t_tr is None)
                    else xaf_emit_item_body_acc(src, t_it, bcol, xaf_push(xaf_spaces(bcol), xaf_emit_triv_acc(t_tr, bcol, cons("(\n", acc0))))
                )
                acc2 = xaf_push(xaf_spaces(bcol), xaf_emit_triv_acc(b_tr, bcol, cons("\n", acc1)))
                acc3 = xaf_emit_item_body_acc(src, b_it, bcol, acc2)
                return add_eol(xaf_emit_close_acc(acc3, al_at(cnd, 2), bcol))
        else:
            t_it = head(citems)
            t_tr = xaf_strip_blank_triv(xaf_item_triv(t_it), None)
            bcol = al_wrap((col + 1))
            acc1 = (
                xaf_emit_item_body_acc(src, t_it, bcol, cons("(", acc0))
                if (t_tr is None)
                else xaf_emit_item_body_acc(src, t_it, bcol, xaf_push(xaf_spaces(bcol), xaf_emit_triv_acc(t_tr, bcol, cons("(\n", acc0))))
            )
            acc2 = xaf_emit_lines_acc(src, tail(citems), bcol, cons("\n", acc1))
            return add_eol(xaf_emit_close_acc(acc2, al_at(cnd, 2), bcol))

# Stream all clauses of a `cond` form separated by newlines onto `acc`.
# local
def xaf_emit_cond_clauses_acc(src, cls, col, acc):
    if (cls is None):
        return acc
    else:
        acc1 = xaf_emit_cond_clause_acc(src, head(cls), col, acc)
        acc2 = (acc1 if (tail(cls) is None) else cons("\n", acc1))
        return xaf_emit_cond_clauses_acc(src, tail(cls), col, acc2)

# Scan backward for `/` to separate module prefixes from base symbol names.
def xaf_find_last_slash(s, i):
    if (i < 0):
        return -1
    elif al_num_eq(al_at(s, i), 47):
        return i
    else:
        return xaf_find_last_slash(s, al_wrap((i - 1)))

# Strip any `mod/` qualifier from a symbol to recognize aliased Tier 1 layout forms.
def xaf_base_sym_name(hn):
    if (hn is None):
        return None
    else:
        sl = xaf_find_last_slash(hn, al_wrap((al_len(hn) - 1)))
        if (sl < 0):
            return hn
        else:
            return al_sub(hn, al_wrap((sl + 1)), al_len(hn))

# Compute the ending column of the final line of a rendered string that starts at `start-col`.
# local
def xaf_last_line_col(s: str, start_col: int) -> int:
    nl = xaf_find_last_nl(s, al_wrap((al_len(s) - 1)))
    if (nl < 0):
        return al_wrap((start_col + al_len(s)))
    else:
        return al_wrap((al_wrap((al_len(s) - nl)) - 1))

# Stream a function definition's optional `-> RetType` and `!cap` annotations onto `acc`.
# local
def xaf_emit_defun_hdr_acc(src, hdr, col, hdr_col, acc):
    if (hdr is None):
        return acc
    else:
        lim = (88 if al_eq(al_vec_get_or(xaf_item_node(head(hdr)), 7, None), sym("t12-ret")) else -1)
        hs = xaf_try_emit_inline_args(src, hdr, hdr_col, lim, None)
        if ((not (hs is None)) and ((lim < 0) or (al_wrap((hdr_col + al_len(hs))) <= 88))):
            return xaf_push(hs, acc)
        else:
            hcol = al_wrap((col + 2))
            a_it = head(hdr)
            if (pairp(tail(hdr)) and
                al_equal(xaf_sym_low(xaf_item_node(a_it)), "->") and
                al_num_eq(al_len(xaf_item_eol(a_it)), 0) and
                (xaf_item_triv(head(tail(hdr))) is None)):
                acc1 = cons(
                    "-> ",
                    xaf_push(xaf_spaces(hcol), xaf_emit_triv_acc(xaf_item_triv(a_it), hcol, cons("\n", acc)))
                )
                acc2 = xaf_emit_item_body_acc(src, head(tail(hdr)), al_wrap((hcol + 3)), acc1)
                rest = tail(tail(hdr))
                if (rest is None):
                    return acc2
                else:
                    return xaf_emit_lines_acc(src, rest, hcol, cons("\n", acc2))
            else:
                return xaf_emit_lines_acc(src, hdr, hcol, cons("\n", acc))

# Render additional `trait` (`:super <arg>`) or parameterized `impl` (`<trait-app>`) header items
# on the opening line when comment-free, breaking to `col + 2` only for leading trivia or prior EOL comments.
# local
def xaf_emit_trait_hdr_rest(src: str, items: list[list[Any]], col: int, cur_col: int, acc: XafStrlist) -> str:
    if (items is None):
        return bytes_concat(reverse(acc))
    else:
        it = head(items)
        tr = xaf_item_triv(it)
        eol = xaf_item_eol(it)
        need_nl = (al_bool((cur_col < 0)) or al_bool((not (tr is None))))
        icol = (al_wrap((col + 2)) if al_truthy(need_nl) else al_wrap((cur_col + 1)))
        pfx = (("\n" + xaf_emit_triv(tr, icol, None) + xaf_spaces(icol)) if al_truthy(need_nl) else " ")
        bs = xaf_t18b_emit_trait_hdr_item(src, it, icol)
        next_col = (-1 if ((al_len(eol) > 0) or al_truthy(xaf_has_nl(bs))) else al_wrap((icol + al_len(bs))))
        return xaf_emit_trait_hdr_rest(src, tail(items), col, next_col, cons((pfx + bs), acc))

# Wave-T11 trait and impl arm of `xaf-emit-node-acc`: streams a `trait`/`impl` form's header and members onto `acc`.
# local
def xaf_emit_trait_impl_acc(src, hn, args, hd_s, trail, col, acc):
    hdr, members = xaf_split_trait_impl_hdr(hn, args)
    a0 = head(hdr)
    hdr_s = (
        (
            lambda a0_col:
                (
                    lambda a0_s:
                        (
                            lambda end_col:
                                (" " + a0_s + xaf_emit_trait_hdr_rest(src, tail(hdr), col, end_col, None))
                        )((
                                -1
                                if ((al_len(xaf_item_eol(a0)) > 0) or al_truthy(xaf_has_nl(a0_s)))
                                else al_wrap((a0_col + al_len(a0_s)))
                            ))
                )(xaf_t18b_emit_trait_hdr_item(src, a0, a0_col))
        )((col + al_len(hn) + 2))
        if (xaf_item_triv(a0) is None)
        else xaf_emit_trait_hdr_rest(src, hdr, col, -1, None)
    )
    acc1 = xaf_push(hdr_s, xaf_push(hd_s, cons("(", acc)))
    acc2 = (
        acc1
        if (members is None)
        else xaf_emit_lines_acc(src, members, al_wrap((col + 2)), cons("\n", acc1))
    )
    return xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))

# Stream a dotted-pair CST node inline when short and comment-free, else multi-line onto `acc`.
# local
def xaf_emit_dot_node_acc(src, nd, col, acc):
    inl = xaf_try_emit_dot_single(src, nd, col, 80)
    if (not (inl is None)):
        return cons(inl, acc)
    else:
        items = al_at(nd, 1)
        tail_it = al_at(nd, 2)
        trail = al_at(nd, 3)
        bcol = al_wrap((col + 2))
        acc1 = xaf_emit_lines_acc(src, items, bcol, cons("(\n", acc))
        acc2 = cons(
            ". ",
            xaf_push(xaf_spaces(bcol), xaf_emit_triv_acc(xaf_item_triv(tail_it), bcol, cons("\n", acc1)))
        )
        acc3 = xaf_emit_item_body_acc(src, tail_it, al_wrap((bcol + 2)), acc2)
        return xaf_emit_close_acc(acc3, trail, bcol)

# Stream a `let`/`let*`/`par-let` list node with aligned bindings and body lines onto `acc`.
# local
def xaf_emit_list_let_acc(src, hd_s, hn, args, trail, col, acc):
    bnds_it = head(args)
    bnds_nd = xaf_item_node(bnds_it)
    bitems = al_at(bnds_nd, 1)
    bnds_tr = xaf_strip_blank_triv(xaf_item_triv(bnds_it), None)
    bnds_eol = xaf_item_eol(bnds_it)
    bcol = ((col + al_len(hn) + 3) if (bnds_tr is None) else al_wrap((col + 3)))
    acc1 = (
        cons(" ", xaf_push(hd_s, cons("(", acc)))
        if (bnds_tr is None)
        else xaf_push(xaf_spaces(al_wrap((col + 2))), xaf_emit_triv_acc(bnds_tr, al_wrap((col + 2)), cons("\n", xaf_push(hd_s, cons("(", acc)))))
    )
    acc2 = (
        xaf_emit_close_acc(cons("(", acc1), al_at(bnds_nd, 2), bcol)
        if (bitems is None)
        else xaf_emit_close_acc(xaf_emit_let_bnds_acc(src, bitems, bcol, cons("(", acc1), True), al_at(bnds_nd, 2), bcol)
    )
    acc3 = (cons("\n", cons(bnds_eol, cons(" ", acc2))) if (al_len(bnds_eol) > 0) else cons("\n", acc2))
    acc4 = xaf_emit_lines_acc(src, tail(args), al_wrap((col + 2)), acc3)
    return xaf_emit_close_acc(acc4, trail, al_wrap((col + 2)))

# Stream a `(->> init step ...)` thread form with one step per indented line onto `acc`.
# local
def xaf_emit_list_thread_acc(src, args, trail, col, acc):
    init_it = head(args)
    steps = tail(args)
    init_tr = xaf_strip_blank_triv(xaf_item_triv(init_it), None)
    if (steps is None):
        acc1 = (
            xaf_emit_item_body_acc(src, init_it, al_wrap((col + 5)), cons("(->> ", acc))
            if (init_tr is None)
            else xaf_emit_item_body_acc(src, init_it, al_wrap((col + 2)), xaf_push(xaf_spaces(al_wrap((col + 2))), xaf_emit_triv_acc(init_tr, al_wrap((col + 2)), cons("(->>\n", acc))))
        )
        return xaf_emit_close_acc(acc1, trail, al_wrap((col + 2)))
    else:
        init_inl = (
            xaf_try_emit_item_single(src, init_it, al_wrap((col + 5)), -1, True)
            if (init_tr is None)
            else None
        )
        acc1 = (
            cons("\n", cons(init_inl, cons("(->> ", acc)))
            if (not (init_inl is None))
            else cons(
                "\n",
                xaf_emit_item_body_acc(src, init_it, al_wrap((col + 2)), xaf_push(xaf_spaces(al_wrap((col + 2))), xaf_emit_triv_acc(init_tr, al_wrap((col + 2)), cons("(->>\n", acc))))
            )
        )
        acc2 = xaf_emit_lines_acc(src, steps, al_wrap((col + 2)), acc1)
        return xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))

# Stream a `def`/`def-`/`defun`/`defun-local` form with its header, return type, and body onto `acc`.
# local
def xaf_emit_list_defun_acc(src, hd_s, hn, args, trail, col, acc):
    hdr, body = xaf_skip_defun_header(tail(tail(args)))
    nm_col = (col + al_len(hn) + 2)
    nm_s = xaf_emit_item_body(src, head(args), nm_col)
    nm_ml = xaf_has_nl(nm_s)
    ps_col = (al_wrap((col + 2)) if al_truthy(nm_ml) else al_wrap((al_wrap((nm_col + al_len(nm_s))) + 1)))
    ps_sep = (("\n" + xaf_spaces(ps_col)) if al_truthy(nm_ml) else " ")
    ps_s = xaf_emit_item_body(src, head(tail(args)), ps_col)
    hdr_col = al_wrap((xaf_last_line_col(ps_s, ps_col) + 1))
    acc1 = xaf_push(ps_s, xaf_push(ps_sep, xaf_push(nm_s, cons(" ", xaf_push(hd_s, cons("(", acc))))))
    acc2 = xaf_emit_defun_hdr_acc(src, hdr, col, hdr_col, acc1)
    acc3 = xaf_emit_lines_acc(src, body, al_wrap((col + 2)), cons("\n", acc2))
    return xaf_emit_close_acc(acc3, trail, al_wrap((col + 2)))

# Stream a `mv-let` or `bind` form onto `acc`, breaking the producer onto its own line when wide.
# local
def xaf_emit_list_mvlet_acc(src, hd_s, hn, args, trail, col, acc):
    vs_s = xaf_emit_item_body(src, head(args), (col + al_len(hn) + 2))
    pr_it = head(tail(args))
    pr_col = (col + al_len(hn) + 3 + al_len(vs_s))
    pr_inl = (
        xaf_try_emit_item_single(src, pr_it, pr_col, 83, True)
        if (xaf_item_triv(pr_it) is None)
        else None
    )
    acc0 = xaf_push(vs_s, cons(" ", xaf_push(hd_s, cons("(", acc))))
    acc1 = (
        cons("\n", cons(pr_inl, cons(" ", acc0)))
        if ((not (pr_inl is None)) and ((pr_col + 1 + al_len(pr_inl)) <= 84))
        else cons(
            "\n",
            xaf_emit_item_body_acc(src, pr_it, al_wrap((col + 2)), xaf_push(xaf_spaces(al_wrap((col + 2))), xaf_emit_triv_acc(xaf_item_triv(pr_it), al_wrap((col + 2)), cons("\n", acc0))))
        )
    )
    acc2 = xaf_emit_lines_acc(src, tail(tail(args)), al_wrap((col + 2)), acc1)
    return xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))

# Stream a general call list inline when within budget (88 cols for tagged type-position singleton unions, 80 otherwise),
# else one arg per line onto `acc`, streaming deep non-atom heads directly without materializing quadratic copies.
# local
def xaf_emit_list_default_acc(src, nd, hd_nd, args, trail, col, acc):
    budget = (88 if al_eq(al_vec_get_or(nd, 6, None), sym("type-or")) else 80)
    hd_inl = xaf_try_emit_single(src, hd_nd, al_wrap((col + 1)), al_wrap((budget - 1)))
    hd_s = (hd_inl if (not (hd_inl is None)) else (None if ((args is None) or (col >= 73)) else xaf_emit_node(src, hd_nd, al_wrap((col + 1)))))
    if (hd_s is None):
        acc1 = xaf_emit_node_acc(src, hd_nd, al_wrap((col + 1)), cons("(", acc))
        acc2 = (
            acc1
            if (args is None)
            else xaf_emit_lines_acc(src, args, al_wrap((col + 2)), cons("\n", acc1))
        )
        return xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))
    else:
        inl = (
            xaf_try_emit_inline_args(src, args, (col + 1 + al_len(hd_s)), al_wrap((budget - 1)), None)
            if ((trail is None) and (not al_truthy(xaf_has_nl(hd_s))))
            else None
        )
        if ((not (inl is None)) and ((col + 2 + al_len(hd_s) + al_len(inl)) <= budget)):
            return cons(")", xaf_push(inl, xaf_push(hd_s, cons("(", acc))))
        elif (args is None):
            return xaf_emit_close_acc(xaf_push(hd_s, cons("(", acc)), trail, al_wrap((col + 2)))
        else:
            a0_it = head(args)
            a0_col = (col + 2 + al_len(hd_s))
            a0_s = (
                xaf_try_emit_item_single(src, a0_it, a0_col, 75, True)
                if (xaf_item_triv(a0_it) is None)
                else None
            )
            if ((not (a0_s is None)) and ((col + 3 + al_len(hd_s) + al_len(a0_s)) <= 76)):
                acc1 = cons(a0_s, cons(" ", xaf_push(hd_s, cons("(", acc))))
                acc2 = (
                    acc1
                    if (tail(args) is None)
                    else xaf_emit_lines_acc(src, tail(args), al_wrap((col + 2)), cons("\n", acc1))
                )
                return xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))
            else:
                return xaf_emit_close_acc(xaf_emit_lines_acc(src, args, al_wrap((col + 2)), cons("\n", xaf_push(hd_s, cons("(", acc)))), trail, al_wrap((col + 2)))

# Render a general call list using the streaming accumulator emitter (compatibility wrapper for shard callers).
def xaf_emit_list_default(src, nd, hd_s, args, trail, col):
    hd_nd = [sym("atom"), hd_s, string_downcase(hd_s), -1, -1, -1, None]
    return bytes_concat(reverse(xaf_emit_list_default_acc(src, nd, hd_nd, args, trail, col, None)))

# Stream a tagged special-layout list node (`type-rec`, `t15-where-hdr`, `t18-*`, `t21*`) onto `acc`.
# local
def xaf_emit_list_tagged_acc(src, nd, hd_nd, hn, args, trail, col, acc):
    tag = al_vec_get_or(nd, 6, None)
    if al_eq(tag, sym("t15-where-hdr")):
        return xaf_push(xaf_t15_emit_where_hdr(src, nd, col), acc)
    elif al_eq(tag, sym("t21-len")):
        flat = xaf_t21_flat_len_node(src, nd, col)
        if (not (flat is None)):
            return xaf_push(flat, acc)
        else:
            return xaf_emit_list_default_acc(src, nd, hd_nd, args, trail, col, acc)
    elif (al_eq(tag, sym("type-rec")) or
        al_eq(tag, sym("t18-ty-pat")) or
        al_eq(tag, sym("t18-bind-form")) or
        al_eq(tag, sym("t21a-newtype"))):
        hd_s = xaf_emit_node(src, hd_nd, al_wrap((col + 1)))
        return xaf_push((xaf_t15_emit_record(src, nd, hd_s, args, trail, col) if al_eq(tag, sym("type-rec")) else (xaf_t18_emit_ty_pat(src, nd, hd_s, args, trail, col) if al_eq(tag, sym("t18-ty-pat")) else (xaf_t18_emit_bind_form(src, nd, hd_s, hn, args, trail, col) if al_eq(tag, sym("t18-bind-form")) else xaf_t21a_emit_newtype(src, nd, hd_s, args, trail, col)))), acc)
    else:
        return xaf_emit_list_default_acc(src, nd, hd_nd, args, trail, col, acc)

# Stream a list CST node onto `acc` by dispatching special forms and macro layouts to focused streaming emitters.
# local
def xaf_emit_list_node_acc(src, nd, col, acc):
    items = al_at(nd, 1)
    trail = al_at(nd, 2)
    if (items is None):
        return xaf_emit_close_acc(cons("(", acc), trail, al_wrap((col + 2)))
    else:
        hd_it = head(items)
        hd_nd = xaf_item_node(hd_it)
        hn = xaf_sym_low(hd_nd)
        args = tail(items)
        if al_truthy(xaf_item_has_cmts_p(hd_it)):
            hd_tr = xaf_strip_blank_triv(xaf_item_triv(hd_it), None)
            acc1 = (
                xaf_emit_item_body_acc(src, hd_it, al_wrap((col + 1)), cons("(", acc))
                if (hd_tr is None)
                else xaf_emit_item_body_acc(src, hd_it, al_wrap((col + 2)), xaf_push(xaf_spaces(al_wrap((col + 2))), xaf_emit_triv_acc(hd_tr, al_wrap((col + 2)), cons("(\n", acc))))
            )
            acc2 = (
                acc1
                if (args is None)
                else xaf_emit_lines_acc(src, args, al_wrap((col + 2)), cons("\n", acc1))
            )
            return xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))
        elif (hn is None):
            return xaf_emit_list_tagged_acc(src, nd, hd_nd, hn, args, trail, col, acc)
        elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(al_at(xaf_item_node(head(args)), 0), sym("list"))):
            return xaf_emit_list_let_acc(src, al_at(hd_nd, 1), hn, args, trail, col, acc)
        elif (al_equal(hn, "->>") and pairp(args)):
            return xaf_emit_list_thread_acc(src, args, trail, col, acc)
        elif al_equal(hn, "cond"):
            if (args is None):
                return xaf_emit_close_acc(cons("(cond", acc), trail, al_wrap((col + 2)))
            else:
                return xaf_emit_close_acc(xaf_emit_cond_clauses_acc(src, args, al_wrap((col + 2)), cons("(cond\n", acc)), trail, al_wrap((col + 2)))
        elif (al_equal(hn, "if") and (xaf_list_len(args) >= 2)):
            t_it = head(args)
            t_tr = xaf_strip_blank_triv(xaf_item_triv(t_it), None)
            acc1 = (
                cons("\n", xaf_emit_item_body_acc(src, t_it, al_wrap((col + 4)), cons("(if ", acc)))
                if (t_tr is None)
                else cons(
                    "\n",
                    xaf_emit_item_body_acc(src, t_it, al_wrap((col + 2)), xaf_push(xaf_spaces(al_wrap((col + 2))), xaf_emit_triv_acc(t_tr, al_wrap((col + 2)), cons("(if\n", acc))))
                )
            )
            acc2 = xaf_emit_lines_acc(src, tail(args), al_wrap((col + 2)), acc1)
            return xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))
        elif (al_truthy(xaf_defun_head_p(hn)) and
            (xaf_list_len(args) >= 3) and
            (not al_truthy(xaf_item_has_cmts_p(head(args)))) and
            (not al_truthy(xaf_item_has_cmts_p(head(tail(args)))))):
            return xaf_emit_list_defun_acc(src, al_at(hd_nd, 1), hn, args, trail, col, acc)
        elif ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and
            (xaf_list_len(args) >= 3) and
            (not al_truthy(xaf_item_has_cmts_p(head(args))))):
            return xaf_emit_list_mvlet_acc(src, al_at(hd_nd, 1), hn, args, trail, col, acc)
        elif (al_equal(hn, "lambda") and pairp(args) and (not al_truthy(xaf_item_has_cmts_p(head(args))))):
            lhdr, lbody = xaf_skip_lambda_header(tail(args))
            ps_col = (col + al_len(hn) + 2)
            ps_s = xaf_emit_item_body(src, head(args), ps_col)
            hdr_col = al_wrap((xaf_last_line_col(ps_s, ps_col) + 1))
            acc1 = xaf_push(ps_s, cons(" ", xaf_push(al_at(hd_nd, 1), cons("(", acc))))
            acc2 = xaf_emit_defun_hdr_acc(src, lhdr, col, hdr_col, acc1)
            acc3 = (
                acc2
                if (lbody is None)
                else xaf_emit_lines_acc(src, lbody, al_wrap((col + 2)), cons("\n", acc2))
            )
            return xaf_emit_close_acc(acc3, trail, al_wrap((col + 2)))
        elif (pairp(args) and
            (al_equal(hn, "case") or al_equal(hn, "match") or al_equal(hn, "module")) and
            (not al_truthy(xaf_item_has_cmts_p(head(args))))):
            acc1 = xaf_emit_item_body_acc(src, head(args), (col + al_len(hn) + 2), cons(" ", xaf_push(al_at(hd_nd, 1), cons("(", acc))))
            acc2 = (
                acc1
                if (tail(args) is None)
                else xaf_emit_lines_acc(src, tail(args), al_wrap((col + 2)), cons("\n", acc1))
            )
            return xaf_emit_close_acc(acc2, trail, al_wrap((col + 2)))
        elif (pairp(args) and
            al_truthy(xaf_trait_impl_head_p(hn)) and
            al_eq(al_at(xaf_item_node(head(args)), 0), sym("list"))):
            return xaf_emit_trait_impl_acc(src, hn, args, al_at(hd_nd, 1), trail, col, acc)
        elif (al_equal(hn, "progn") or al_equal(hn, "with-arena") or al_equal(hn, "recv-match")):
            if (args is None):
                return xaf_emit_close_acc(xaf_push(al_at(hd_nd, 1), cons("(", acc)), trail, al_wrap((col + 2)))
            else:
                return xaf_emit_close_acc(xaf_emit_lines_acc(src, args, al_wrap((col + 2)), cons("\n", xaf_push(al_at(hd_nd, 1), cons("(", acc)))), trail, al_wrap((col + 2)))
        elif al_truthy((
            lambda bn:
                (
                    pairp(args) and
                    (
                        al_bool((xaf_list_len(args) >= 3)) and
                        (
                            al_equal(bn, "if-let") or
                            (al_equal(bn, "when") or (al_equal(bn, "unless") or al_equal(bn, "when-let")))
                        )
                    )
                )
        )(xaf_base_sym_name(hn))):
            hd_s = al_at(hd_nd, 1)
            a0_it = head(args)
            a0_s = (
                xaf_try_emit_item_single(src, a0_it, (col + 2 + al_len(hd_s)), 75, True)
                if (xaf_item_triv(a0_it) is None)
                else None
            )
            if ((not (a0_s is None)) and ((col + 3 + al_len(hd_s) + al_len(a0_s)) <= 76)):
                return xaf_emit_close_acc(xaf_emit_lines_acc(src, tail(args), al_wrap((col + 2)), cons("\n", cons(a0_s, cons(" ", xaf_push(hd_s, cons("(", acc)))))), trail, al_wrap((col + 2)))
            else:
                return xaf_emit_close_acc(xaf_emit_lines_acc(src, args, al_wrap((col + 2)), cons("\n", xaf_push(hd_s, cons("(", acc)))), trail, al_wrap((col + 2)))
        else:
            return xaf_emit_list_tagged_acc(src, nd, hd_nd, hn, args, trail, col, acc)

# Stream a CST node onto `acc`: verbatim-reindent unmodified spans and lay out rewritten forms in O(output_size).
# local
def xaf_emit_node_acc(src, nd, col, acc):
    st = xaf_node_start(nd)
    if (st >= 0):
        return xaf_push(xaf_reindent_span(src, st, xaf_node_end(nd), xaf_node_col(nd), col), acc)
    else:
        k = al_at(nd, 0)
        if al_eq(k, sym("atom")):
            return xaf_push(al_at(nd, 1), acc)
        elif al_eq(k, sym("quote")):
            qi = al_at(nd, 2)
            qtr = xaf_strip_blank_triv(xaf_item_triv(qi), None)
            if (qtr is None):
                return xaf_emit_item_body_acc(src, qi, al_wrap((col + al_len(al_at(nd, 1)))), xaf_push(al_at(nd, 1), acc))
            else:
                return xaf_emit_item_body_acc(src, qi, col, xaf_push(xaf_spaces(col), xaf_emit_triv_acc(qtr, col, cons("\n", xaf_push(al_at(nd, 1), acc)))))
        elif al_eq(k, sym("dot")):
            return xaf_emit_dot_node_acc(src, nd, col, acc)
        elif al_eq(k, sym("vec")):
            items = al_at(nd, 1)
            trail = al_at(nd, 2)
            if (items is None):
                return xaf_emit_close_acc(cons("#(", acc), trail, al_wrap((col + 2)))
            else:
                inl = (
                    xaf_try_emit_inline_args(src, items, al_wrap((col + 2)), 78, None)
                    if (trail is None)
                    else None
                )
                if ((not (inl is None)) and ((col + 2 + al_len(inl)) <= 78)):
                    return cons(")", xaf_push(al_sub(inl, 1, al_len(inl)), cons("#(", acc)))
                else:
                    return xaf_emit_close_acc(xaf_emit_lines_acc(src, items, al_wrap((col + 2)), cons("#(\n", acc)), trail, al_wrap((col + 2)))
        elif al_eq(k, sym("list")):
            return xaf_emit_list_node_acc(src, nd, col, acc)
        else:
            return acc

# Pretty-print a CST node: verbatim-reindent unmodified spans and lay out rewritten forms cleanly.
def xaf_emit_node(src, nd, col):
    return bytes_concat(reverse(xaf_emit_node_acc(src, nd, col, None)))

# Render top-level CST items directly onto reversed fragment list `acc` for a single final `bytes-concat`.
def xaf_emit_top_loop(src, items, acc):
    if (items is None):
        return acc
    else:
        it = head(items)
        acc1 = xaf_emit_triv_acc(xaf_item_triv(it), 0, acc)
        acc2 = xaf_emit_item_body_acc(src, it, 0, acc1)
        return xaf_emit_top_loop(src, tail(items), cons("\n", acc2))

# Join formatted fragments once before checking the output against the compiler reader.
def xaf_emit_checked(src: str, sb_pfx: str, items, trail):
    gitems = xaf_guard_lead_shebang(sb_pfx, items)
    body = xaf_emit_top_loop(src, gitems, [sb_pfx])
    tail_s = xaf_emit_triv(trail, 0, None)
    return xaf_checked_out(sb_pfx, bytes_concat(reverse(cons(tail_s, body))))

# The compiler's own reader (pure builtin try-parse-lisp) is the oracle for what is valid source. Run it inside
# an arena and drop the parsed AST immediately on ok so large files never pin tens of MB on the GC heap.
def xaf_ref_parse(src: str) -> XafParseres:
    # with-arena
    r = try_parse_lisp(src)
    if al_eq(al_at(r, 0), sym("ok")):
        return cons(True, None)
    else:
        return cons(None, al_at(r, 1))

# Bar-quote a bare atom (escaping '|' and '\') so a leading `#!` symbol cannot become a byte-0 shebang.
def xaf_bar_escape_atom(s: str, i: int, n: int, acc: XafStrlist) -> str:
    if (i >= n):
        return bytes_concat(reverse(cons("|", acc)))
    else:
        c = al_at(s, i)
        if al_num_eq(c, 124):
            return xaf_bar_escape_atom(s, al_wrap((i + 1)), n, cons("\\|", acc))
        elif al_num_eq(c, 92):
            return xaf_bar_escape_atom(s, al_wrap((i + 1)), n, cons("\\\\", acc))
        else:
            return xaf_bar_escape_atom(s, al_wrap((i + 1)), n, cons(al_sub(s, i, al_wrap((i + 1))), acc))

# Guard the first top-level item against starting at byte offset 0 with `#!` when the input had no shebang.
def xaf_guard_lead_shebang(sb_pfx: str, items):
    if ((al_len(sb_pfx) > 0) or (items is None)):
        return items
    else:
        it = head(items)
        nd = xaf_item_node(it)
        if ((xaf_item_triv(it) is None) and
            al_eq(al_at(nd, 0), sym("atom")) and
            al_truthy((
                lambda raw:
                    (
                        al_bool((al_len(raw) >= 2)) and
                        (al_bool(al_num_eq(al_at(raw, 0), 35)) and al_bool(al_num_eq(al_at(raw, 1), 33)))
                    )
            )(al_at(nd, 1)))):
            raw = al_at(nd, 1)
            qraw = xaf_bar_escape_atom(raw, 0, al_len(raw), ["|"])
            nnd = [sym("atom"), qraw, al_at(nd, 2), -1, -1, 0, True]
            return cons(xaf_mk_item(None, nnd, xaf_item_eol(it)), tail(items))
        else:
            return items

# Advance past ASCII whitespace and `;`-to-newline comments during zero-CST raw prescanning.
# local
def xaf_raw_skip_ws(src: str, i: int, n: int) -> int:
    p = bytes_skip_ws(src, i)
    if (p >= n):
        return n
    elif al_num_eq(al_at(src, p), 59):
        nl = bytes_find_byte(src, al_wrap((p + 1)), 10)
        if (nl < 0):
            return n
        else:
            return xaf_raw_skip_ws(src, al_wrap((nl + 1)), n)
    else:
        return p

# Skip a balanced S-expression starting with `depth >= 1`, returning `(values 'fb p)` early if it passes `limit`.
# local
def xaf_raw_skip_balanced_lim(src: str, i: int, n: int, limit: int, depth: int):
    if (i >= n):
        return (None, n)
    else:
        c0 = al_at(src, i)
        p = (i if (al_num_eq(c0, 41) or al_num_eq(c0, 40)) else ((
            lambda j:
                (
                    j
                    if ((j < n) and
                        al_truthy((lambda c1: (al_bool((c1 > 32)) and al_bool((not al_num_eq(c1, 59)))))(al_at(src, j))))
                    else xaf_raw_skip_ws(src, j, n)
                )
        )(al_wrap((i + 1))) if al_num_eq(c0, 32) else (i if ((c0 > 32) and (not al_num_eq(c0, 59))) else xaf_raw_skip_ws(src, i, n))))
        if (p >= n):
            return (None, n)
        elif (p > limit):
            return (sym("fb"), p)
        else:
            c = al_at(src, p)
            if al_num_eq(c, 41):
                if (depth <= 1):
                    return (True, al_wrap((p + 1)))
                else:
                    return xaf_raw_skip_balanced_lim(src, al_wrap((p + 1)), n, limit, al_wrap((depth - 1)))
            elif al_num_eq(c, 40):
                return xaf_raw_skip_balanced_lim(src, al_wrap((p + 1)), n, limit, al_wrap((depth + 1)))
            elif (al_num_eq(c, 35) and (al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 40)):
                return xaf_raw_skip_balanced_lim(src, al_wrap((p + 2)), n, limit, al_wrap((depth + 1)))
            elif (al_num_eq(c, 34) or al_num_eq(c, 124)):
                ok, end_pos, _ls = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, c, -1)
                if (ok is None):
                    return (None, n)
                else:
                    return xaf_raw_skip_balanced_lim(src, end_pos, n, limit, depth)
            elif (al_num_eq(c, 39) or al_num_eq(c, 96)):
                return xaf_raw_skip_balanced_lim(src, al_wrap((p + 1)), n, limit, depth)
            elif al_num_eq(c, 44):
                step = (2 if ((al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 64)) else 1)
                return xaf_raw_skip_balanced_lim(src, al_wrap((p + step)), n, limit, depth)
            else:
                end = bytes_scan_atom(src, p)
                return xaf_raw_skip_balanced_lim(src, (al_wrap((p + 1)) if (end <= p) else end), n, limit, depth)

# Skip a balanced S-expression starting with `depth >= 1` after `(` or `#(`, returning `(values ok next-pos)` without CST allocation.
# local
def xaf_raw_skip_balanced(src: str, i: int, n: int, depth: int):
    if (i >= n):
        return (None, n)
    else:
        c0 = al_at(src, i)
        p = (i if (al_num_eq(c0, 41) or al_num_eq(c0, 40)) else ((
            lambda j:
                (
                    j
                    if ((j < n) and
                        al_truthy((lambda c1: (al_bool((c1 > 32)) and al_bool((not al_num_eq(c1, 59)))))(al_at(src, j))))
                    else xaf_raw_skip_ws(src, j, n)
                )
        )(al_wrap((i + 1))) if al_num_eq(c0, 32) else (i if ((c0 > 32) and (not al_num_eq(c0, 59))) else xaf_raw_skip_ws(src, i, n))))
        if (p >= n):
            return (None, n)
        else:
            c = al_at(src, p)
            if al_num_eq(c, 41):
                if (depth <= 1):
                    return (True, al_wrap((p + 1)))
                else:
                    return xaf_raw_skip_balanced(src, al_wrap((p + 1)), n, al_wrap((depth - 1)))
            elif al_num_eq(c, 40):
                return xaf_raw_skip_balanced(src, al_wrap((p + 1)), n, al_wrap((depth + 1)))
            elif (al_num_eq(c, 35) and (al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 40)):
                return xaf_raw_skip_balanced(src, al_wrap((p + 2)), n, al_wrap((depth + 1)))
            elif (al_num_eq(c, 34) or al_num_eq(c, 124)):
                ok, end_pos, _ls = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, c, -1)
                if (ok is None):
                    return (None, n)
                else:
                    return xaf_raw_skip_balanced(src, end_pos, n, depth)
            elif (al_num_eq(c, 39) or al_num_eq(c, 96)):
                return xaf_raw_skip_balanced(src, al_wrap((p + 1)), n, depth)
            elif al_num_eq(c, 44):
                step = (2 if ((al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 64)) else 1)
                return xaf_raw_skip_balanced(src, al_wrap((p + step)), n, depth)
            else:
                end = bytes_scan_atom(src, p)
                return xaf_raw_skip_balanced(src, (al_wrap((p + 1)) if (end <= p) else end), n, depth)

# Skip one single raw datum (used for quoted forms that `xaf-items-have-uq-or-imp-loop` does not descend into).
# local
def xaf_raw_skip_datum(src: str, i: int, n: int):
    p = xaf_raw_skip_ws(src, i, n)
    if (p >= n):
        return (None, n)
    else:
        c = al_at(src, p)
        if al_num_eq(c, 41):
            return (None, p)
        elif al_num_eq(c, 40):
            return xaf_raw_skip_balanced(src, al_wrap((p + 1)), n, 1)
        elif (al_num_eq(c, 35) and (al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 40)):
            return xaf_raw_skip_balanced(src, al_wrap((p + 2)), n, 1)
        elif (al_num_eq(c, 34) or al_num_eq(c, 124)):
            ok, end_pos, _ls = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, c, -1)
            if (ok is None):
                return (None, n)
            else:
                return (True, end_pos)
        elif (al_num_eq(c, 39) or al_num_eq(c, 96)):
            return xaf_raw_skip_datum(src, al_wrap((p + 1)), n)
        elif al_num_eq(c, 44):
            step = (2 if ((al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 64)) else 1)
            return xaf_raw_skip_datum(src, al_wrap((p + step)), n)
        else:
            end = bytes_scan_atom(src, p)
            return (True, (al_wrap((p + 1)) if (end <= p) else end))

# Scan a balanced list body (`depth >= 1`) without building CST nodes, tracking whether any unquoted `(import ...)` or non-cap `!Type` appears.
# local
def xaf_scan_uq_and_skip(src: str, i: int, n: int, depth: int, at_head: bool, has_uq: bool):
    p = xaf_raw_skip_ws(src, i, n)
    if (p >= n):
        return (None, n, has_uq)
    else:
        c = al_at(src, p)
        if al_num_eq(c, 41):
            if (depth <= 1):
                return (True, al_wrap((p + 1)), has_uq)
            else:
                return xaf_scan_uq_and_skip(src, al_wrap((p + 1)), n, al_wrap((depth - 1)), None, has_uq)
        elif al_num_eq(c, 40):
            if al_truthy(has_uq):
                ok, end = xaf_raw_skip_balanced(src, al_wrap((p + 1)), n, al_wrap((depth + 1)))
                return (ok, end, True)
            else:
                return xaf_scan_uq_and_skip(src, al_wrap((p + 1)), n, al_wrap((depth + 1)), True, None)
        elif (al_num_eq(c, 35) and (al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 40)):
            ok, end = xaf_raw_skip_balanced(src, al_wrap((p + 2)), n, 1)
            if (ok is None):
                return (None, n, has_uq)
            else:
                return xaf_scan_uq_and_skip(src, end, n, depth, None, has_uq)
        elif (al_num_eq(c, 39) or al_num_eq(c, 96) or al_num_eq(c, 44)):
            step = (
                2
                if (al_num_eq(c, 44) and (al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 64))
                else 1
            )
            ok, end = xaf_raw_skip_datum(src, al_wrap((p + step)), n)
            if (ok is None):
                return (None, n, has_uq)
            else:
                return xaf_scan_uq_and_skip(src, end, n, depth, None, has_uq)
        elif al_num_eq(c, 34):
            ok, end, _ls = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, 34, -1)
            if (ok is None):
                return (None, n, has_uq)
            else:
                return xaf_scan_uq_and_skip(src, end, n, depth, None, has_uq)
        elif al_num_eq(c, 124):
            ok, end, _ls = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, 124, -1)
            if (ok is None):
                return (None, n, has_uq)
            else:
                nuq = (
                    True
                    if al_truthy(has_uq)
                    else (
                        lambda low:
                            al_or(
                                (al_equal(low, "import") if al_truthy(at_head) else None),
                                lambda: (
                                    al_bool((al_len(low) > 1)) and
                                    (al_bool(al_num_eq(al_at(low, 0), 33)) and al_bool((not al_truthy(xaf_cap_sym_p(low)))))
                                )
                            )
                    )(xaf_bar_low(al_sub(src, p, end)))
                )
                if al_truthy(nuq):
                    ok2, end2 = xaf_raw_skip_balanced(src, end, n, depth)
                    return (ok2, end2, True)
                else:
                    return xaf_scan_uq_and_skip(src, end, n, depth, None, None)
        else:
            end = bytes_scan_atom(src, p)
            nuq = (True if al_truthy(has_uq) else (al_bool((not al_truthy(xaf_cap_sym_p(string_downcase(al_sub(src, p, end)))))) if (al_num_eq(c, 33) and (al_wrap((end - p)) > 1)) else (al_equal(string_downcase(al_sub(src, p, end)), "import") if (al_truthy(at_head) and
                al_num_eq(al_wrap((end - p)), 6) and
                (al_num_eq(c, 105) or al_num_eq(c, 73))) else None)))
            if al_truthy(nuq):
                ok2, end2 = xaf_raw_skip_balanced(src, end, n, depth)
                return (ok2, end2, True)
            else:
                return xaf_scan_uq_and_skip(src, end, n, depth, None, None)

# Extract the lowercased function name (second token or `(name ...)` head) from a raw `(def* ...)` header.
# local
def xaf_raw_peek_defun_name(src: str, i: int, n: int) -> Any:
    p0 = xaf_raw_skip_ws(src, i, n)
    if (p0 >= n):
        return None
    else:
        c0 = al_at(src, p0)
        p = (xaf_raw_skip_ws(src, al_wrap((p0 + 1)), n) if al_num_eq(c0, 40) else p0)
        if (p >= n):
            return None
        else:
            c = al_at(src, p)
            if (al_num_eq(c, 40) or
                al_num_eq(c, 41) or
                al_num_eq(c, 34) or
                al_num_eq(c, 39) or
                al_num_eq(c, 96) or
                al_num_eq(c, 44)):
                return None
            elif al_num_eq(c, 124):
                ok, end, _ls = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, 124, -1)
                if al_truthy(ok):
                    return xaf_bar_low(al_sub(src, p, end))
                else:
                    return None
            else:
                end = bytes_scan_atom(src, p)
                raw = al_sub(src, p, end)
                if ((c <= 57) and
                    ((c >= 48) or al_num_eq(c, 45) or al_num_eq(c, 43)) and
                    al_truthy(xaf_atom_is_num_p(raw))):
                    return None
                else:
                    return string_downcase(raw)

# Confirm a raw `has-uq` hit on one top-level form at offset `p` via exact CST `xaf-items-have-uq-or-imp-loop` inside an arena.
# local
def xaf_stream_confirm_uq(src: str, p: int, n: int) -> str:
    # with-arena
    st, it, _end, _ls = xaf_parse_one_loop(src, p, n, 0, None, None, None)
    if (not al_eq(st, sym("ok"))):
        return sym("err")
    elif al_truthy(xaf_items_have_uq_or_imp_loop([it], None)):
        return sym("yes")
    else:
        return sym("no")

# Preserve declarations for scope analysis instead of skipping them as raw data.
# local
def xaf_prescan_decl(src: str, pos: int, n: int, decls: list[list[Any]], ldefs: dict[Any, Any], has_uq: bool):
    st, item, end, _ls = xaf_parse_one_loop(src, pos, n, 0, None, None, None)
    if al_eq(st, sym("ok")):
        return xaf_stream_prescan(src, end, n, cons(item, decls), ldefs, has_uq)
    else:
        return (sym("err"), None, ldefs, has_uq)

# Skip a non-declaration list, confirming the first suspected unique type or import against exact CST syntax.
# local
def xaf_prescan_list_body(src: str, start: int, body: int, n: int, decls: list[list[Any]], ldefs: dict[Any, Any], has_uq: bool, scan_uq: bool):
    if al_truthy(scan_uq):
        ok, end = xaf_raw_skip_balanced(src, body, n, 1)
        if (ok is None):
            return (sym("err"), None, ldefs, has_uq)
        elif (not al_truthy(has_uq)):
            cf = xaf_stream_confirm_uq(src, start, n)
            if al_eq(cf, sym("err")):
                return (sym("err"), None, ldefs, has_uq)
            else:
                return xaf_stream_prescan(src, end, n, decls, ldefs, al_eq(cf, sym("yes")))
        else:
            return xaf_stream_prescan(src, end, n, decls, ldefs, True)
    else:
        ok, end, found_uq = xaf_scan_uq_and_skip(src, body, n, 1, None, None)
        if (ok is None):
            return (sym("err"), None, ldefs, has_uq)
        elif ((not al_truthy(has_uq)) and al_truthy(found_uq)):
            cf = xaf_stream_confirm_uq(src, start, n)
            if al_eq(cf, sym("err")):
                return (sym("err"), None, ldefs, has_uq)
            else:
                return xaf_stream_prescan(src, end, n, decls, ldefs, al_eq(cf, sym("yes")))
        else:
            return xaf_stream_prescan(src, end, n, decls, ldefs, has_uq)

# Pass 1 of streaming formatter: scan top-level forms collecting declaration CST items, local def names, and `!Type`/`import` presence.
# local
def xaf_stream_prescan(src: str, i: int, n: int, decls: list[list[Any]], ldefs: dict[Any, Any], has_uq: bool):
    p = xaf_raw_skip_ws(src, i, n)
    if (p >= n):
        return (sym("ok"), reverse(decls), ldefs, has_uq)
    else:
        c = al_at(src, p)
        if al_num_eq(c, 41):
            return (sym("err"), None, ldefs, has_uq)
        elif (al_num_eq(c, 39) or al_num_eq(c, 96) or al_num_eq(c, 44)):
            step = (
                2
                if (al_num_eq(c, 44) and (al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 64))
                else 1
            )
            ok, end = xaf_raw_skip_datum(src, al_wrap((p + step)), n)
            if (ok is None):
                return (sym("err"), None, ldefs, has_uq)
            else:
                return xaf_stream_prescan(src, end, n, decls, ldefs, has_uq)
        elif (al_num_eq(c, 35) and (al_wrap((p + 1)) < n) and al_num_eq(al_at(src, al_wrap((p + 1))), 40)):
            ok, end = xaf_raw_skip_balanced(src, al_wrap((p + 2)), n, 1)
            if (ok is None):
                return (sym("err"), None, ldefs, has_uq)
            else:
                return xaf_stream_prescan(src, end, n, decls, ldefs, has_uq)
        elif al_num_eq(c, 34):
            ok, end, _ls = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, 34, -1)
            if (ok is None):
                return (sym("err"), None, ldefs, has_uq)
            else:
                return xaf_stream_prescan(src, end, n, decls, ldefs, has_uq)
        elif al_num_eq(c, 124):
            ok, end, _ls = xaf_skip_lit_loop(src, al_wrap((p + 1)), n, 124, -1)
            if (ok is None):
                return (sym("err"), None, ldefs, has_uq)
            else:
                nuq = (
                    has_uq
                    if al_truthy(has_uq)
                    else (
                        lambda low:
                            (
                                al_bool((al_len(low) > 1)) and
                                (al_bool(al_num_eq(al_at(low, 0), 33)) and al_bool((not al_truthy(xaf_cap_sym_p(low)))))
                            )
                    )(xaf_bar_low(al_sub(src, p, end)))
                )
                return xaf_stream_prescan(src, end, n, decls, ldefs, nuq)
        elif al_num_eq(c, 40):
            hp = xaf_raw_skip_ws(src, al_wrap((p + 1)), n)
            if (hp >= n):
                return (sym("err"), None, ldefs, has_uq)
            else:
                hc = al_at(src, hp)
                if al_num_eq(hc, 41):
                    return xaf_stream_prescan(src, al_wrap((hp + 1)), n, decls, ldefs, has_uq)
                elif al_num_eq(hc, 124):
                    return xaf_prescan_decl(src, p, n, decls, ldefs, has_uq)
                elif (al_num_eq(hc, 40) or
                    al_num_eq(hc, 34) or
                    al_num_eq(hc, 39) or
                    al_num_eq(hc, 96) or
                    al_num_eq(hc, 44) or
                    (al_num_eq(hc, 35) and (al_wrap((hp + 1)) < n) and al_num_eq(al_at(src, al_wrap((hp + 1))), 40))):
                    return xaf_prescan_list_body(src, p, hp, n, decls, ldefs, has_uq, has_uq)
                else:
                    hend = bytes_scan_atom(src, hp)
                    hlen = al_wrap((hend - hp))
                    hn = string_downcase(al_sub(src, hp, hend))
                    if al_equal(hn, "module"):
                        ok, end = xaf_raw_skip_balanced_lim(src, hend, n, al_wrap((p + (n >> 2))), 1)
                        if (ok is None):
                            return (sym("err"), None, ldefs, has_uq)
                        elif (al_eq(ok, sym("fb")) or (al_wrap((al_wrap((end - p)) * 4)) > n)):
                            return (sym("fallback"), None, ldefs, has_uq)
                        else:
                            return xaf_prescan_decl(src, p, n, decls, ldefs, has_uq)
                    elif (al_equal(hn, "defmacro") or
                        al_equal(hn, "import") or
                        al_equal(hn, "type") or
                        al_equal(hn, "struct") or
                        al_equal(hn, "defstruct") or
                        al_equal(hn, "data") or
                        al_equal(hn, "newtype") or
                        al_equal(hn, "trait") or
                        al_equal(hn, "impl")):
                        return xaf_prescan_decl(src, p, n, decls, ldefs, has_uq)
                    elif al_truthy(xaf_defun_head_p(hn)):
                        hp2 = xaf_raw_skip_ws(src, hend, n)
                        poly_hdr = (al_bool((hp2 < n)) and al_bool(al_num_eq(al_at(src, hp2), 40)))
                        fn = xaf_raw_peek_defun_name(src, hend, n)
                        ldefs2 = (ldefs if (fn is None) else map_put(ldefs, fn, True))
                        if al_truthy(poly_hdr):
                            return xaf_prescan_decl(src, p, n, decls, ldefs2, has_uq)
                        else:
                            return xaf_prescan_list_body(src, p, hend, n, decls, ldefs2, has_uq, has_uq)
                    else:
                        nuq0 = (
                            has_uq
                            if al_truthy(has_uq)
                            else (
                                al_bool(al_num_eq(hc, 33)) and
                                (al_bool((hlen > 1)) and al_bool((not al_truthy(xaf_cap_sym_p(hn)))))
                            )
                        )
                        return xaf_prescan_list_body(src, p, hend, n, decls, ldefs, has_uq, nuq0)
        else:
            end = bytes_scan_atom(src, p)
            nuq = (
                has_uq
                if al_truthy(has_uq)
                else (
                    al_bool(al_num_eq(c, 33)) and
                    (
                        al_bool((al_wrap((end - p)) > 1)) and
                        al_bool((not al_truthy(xaf_cap_sym_p(string_downcase(al_sub(src, p, end))))))
                    )
                )
            )
            return xaf_stream_prescan(src, end, n, decls, ldefs, nuq)

# Pass 2 of streaming formatter: parse, check structural indentation (when `chk-ind`), and check flattening one top-level form at a time inside its own arena.
# local
def xaf_stream_check_loop(src: str, pos: int, n: int, ls: int, b0: dict[Any, Any], flags: list[Any], chk_ind: bool) -> str:
    step = (
        lambda st, it, next_pos, next_ls:
            ((
                [sym("changed"), next_pos, next_ls]
                if (al_truthy(chk_ind) and (not (xaf_ind_gap_edits(src, pos, n, 0, 0, None) is None)))
                else [sym("eof"), next_pos, next_ls]
            ) if al_eq(st, sym("eof")) else ([sym("err"), 0, 0] if al_eq(st, sym("err")) else (
                lambda nd:
                    ([sym("changed"), next_pos, next_ls] if (al_truthy(chk_ind) and
                        ((not (xaf_ind_gap_edits(src, pos, xaf_node_start(nd), 0, 0, None) is None)) or
                            (not (xaf_ind_top_edits(src, nd) is None)))) else ([sym("ok"), next_pos, next_ls] if al_truthy(xaf_node_depth_gt_p(nd, 2048)) else ((
                        lambda chg, _nd2:
                            [(sym("changed") if al_truthy(chg) else sym("ok")), next_pos, next_ls]
                    )(*(xaf_xform_type_decl_node(nd, b0, flags))) if al_equal(xaf_list_head_low(nd), "type") else (
                        lambda chg, _nd2:
                            [(sym("changed") if al_truthy(chg) else sym("ok")), next_pos, next_ls]
                    )(*(xaf_xform_node(nd, b0, flags))))))
            )(xaf_item_node(it))))
    )(*(xaf_parse_one_loop(src, pos, n, ls, None, None, None)))
    st = al_at(step, 0)
    if al_eq(st, sym("ok")):
        return xaf_stream_check_loop(src, al_at(step, 1), n, al_at(step, 2), b0, flags, chk_ind)
    elif al_eq(st, sym("eof")):
        return sym("clean")
    elif al_eq(st, sym("changed")):
        return sym("changed")
    else:
        return sym("err")

# Format already-parsed CST items (building scope tables, transforming, emitting, and checking rewritten output).
# local
def xaf_format_parsed(src: str, flags: list[Any], items, trail):
    sb_pfx = al_sub(src, 0, xaf_shebang_end(src))
    has_uq = xaf_items_have_uq_or_imp_loop(items, None)
    init_b0 = map_put({}, "__xaf_src__", src)
    init_b = (map_put(init_b0, "__xaf_uq_file__", True) if al_truthy(has_uq) else init_b0)
    b0, mmods, mexports = xaf_collect_macros_with_mods(items, init_b)
    if al_truthy(al_vec_get_or(flags, 4, None)):
        fctx0 = xaf_build_fold_ctx_init(items, None, None)
        aconf = xaf_collect_alias_conflicts(items, mmods, {})
        tim = xaf_collect_trait_impl_defs(items, {})
        b0t = (b0 if al_num_eq(al_len(tim), 0) else map_put(b0, "__xaf_tim_defs__", tim))
        b1 = map_put(map_put(map_put(map_put(b0t, "__xaf_mmods__", mmods), "__xaf_mexports__", mexports), "__xaf_file_topdefs__", al_at(fctx0, 2)), "__xaf_fold_ctx__", fctx0)
        chg, items2 = xaf_xform_scope_items(items, b1, flags, mmods, mexports, aconf, None, None)
        if (not al_truthy(chg)):
            return (True, None, src)
        else:
            return xaf_emit_checked(src, sb_pfx, items2, trail)
    else:
        chg, items2 = xaf_xform_decl_items(items, b0, flags, None, None)
        if (not al_truthy(chg)):
            return (True, None, src)
        else:
            return xaf_emit_checked(src, sb_pfx, items2, trail)

# Re-run formatting up to `rem` times on rewritten output so any Wave-T12 type shifted past 88 cols
# by an outer rewrite (such as `let` -> `let*`) wraps in the same call and guarantees fixed-point idempotence.
# local
def xaf_stabilize_out(orig: str, cur: str, flags: list[Any], rem: int):
    if ((rem <= 0) or al_truthy(al_vec_get_or(flags, 5, None))):
        return (True, al_bool((not al_equal(orig, cur))), cur)
    else:
        res = (
            lambda ok, items, trail:
                (
                    [sym("err"), items, None]
                    if (ok is None)
                    else (lambda fok, chg, out: [fok, chg, out])(*(xaf_format_parsed(cur, flags, items, trail)))
                )
        )(*(xaf_parse_cst(cur)))
        if (al_eq(al_at(res, 0), sym("err")) or (al_at(res, 0) is None)):
            return (None, al_at(res, 1), None)
        elif (al_at(res, 1) is None):
            return (True, al_bool((not al_equal(orig, cur))), cur)
        else:
            return xaf_stabilize_out(orig, al_at(res, 2), flags, al_wrap((rem - 1)))

# Run full-file CST formatting inside an arena, deferring `xaf-ref-parse` to syntax-error fallback and rewritten-output validation.
# local
def xaf_format_full(src: str, flags: list[Any]):
    res = (
        lambda ok, items, trail:
            (
                [sym("parse-err"), items, None]
                if (ok is None)
                else (lambda fok, chg, out: [fok, chg, out])(*(xaf_format_parsed(src, flags, items, trail)))
            )
    )(*(xaf_parse_cst(src)))
    if al_eq(al_at(res, 0), sym("parse-err")):
        ref = xaf_ref_parse(src)
        if al_truthy(head(ref)):
            return (None, ("internal reader disagreement (parse-lisp accepts this source): " + al_at(res, 1)), None)
        else:
            return (None, tail(ref), None)
    elif (al_truthy(al_at(res, 0)) and al_truthy(al_at(res, 1))):
        return xaf_stabilize_out(src, al_at(res, 2), flags, 3)
    else:
        return (al_at(res, 0), al_at(res, 1), al_at(res, 2))

# Verify rewritten output still parses and preserves the exact byte-0 shebang prefix (fail closed).
def xaf_checked_out(sb_pfx: str, out: str):
    chk = xaf_ref_parse(out)
    out_sb = al_sub(out, 0, xaf_shebang_end(out))
    if (head(chk) is None):
        return (None, ("internal error: rewritten output does not parse: " + tail(chk)), None)
    elif (not al_equal(out_sb, sb_pfx)):
        return (None, "internal error: rewritten output altered byte-0 shebang prefix", None)
    else:
        return (True, True, out)

# Leading horizontal whitespace bytes (space, tab, CR) that indentation replaces.
# local
def xaf_ind_hws_p(c: int) -> bool:
    return (al_bool(al_num_eq(c, 32)) or (al_bool(al_num_eq(c, 9)) or al_bool(al_num_eq(c, 13))))

# True when only horizontal whitespace separates offset `pos` from the start of its line.
# local
def xaf_ind_lead_p(src: str, pos: int) -> bool:
    if (pos <= 0):
        return True
    elif al_num_eq(al_at(src, al_wrap((pos - 1))), 10):
        return True
    elif al_truthy(xaf_ind_hws_p(al_at(src, al_wrap((pos - 1))))):
        return xaf_ind_lead_p(src, al_wrap((pos - 1)))
    else:
        return None

# First offset in [i, end) that is not horizontal whitespace, or `end`.
# local
def xaf_ind_skip_hws(src: str, i: int, end: int) -> int:
    if ((i < end) and al_truthy(xaf_ind_hws_p(al_at(src, i)))):
        return xaf_ind_skip_hws(src, al_wrap((i + 1)), end)
    else:
        return i

# Return column of `pos` when only horizontal whitespace precedes it on its line, or -1 otherwise.
# local
def xaf_ind_lead_col_loop(src: str, i: int, pos: int) -> int:
    if (i <= 0):
        return pos
    elif al_num_eq(al_at(src, al_wrap((i - 1))), 10):
        return al_wrap((pos - i))
    elif al_truthy(xaf_ind_hws_p(al_at(src, al_wrap((i - 1))))):
        return xaf_ind_lead_col_loop(src, al_wrap((i - 1)), pos)
    else:
        return -1

# Shift spans for the line-leading `;` comments in the gap [i, end) between items: each moves to `target` unless the
# shift `pd` of the enclosing span already puts it there. Uses bounded SIMD scan to skip comment-free gaps immediately.
# local
def xaf_ind_gap_edits(src: str, i: int, end: int, target: int, pd: int, acc: list[list[Any]]) -> list[list[Any]]:
    p = bytes_find_byte_in(src, i, end, 59)
    if (p < 0):
        if (acc is None):
            return None
        else:
            return reverse(acc)
    else:
        nl = bytes_find_byte_in(src, p, end, 10)
        eol = (end if (nl < 0) else nl)
        col = xaf_ind_lead_col_loop(src, p, p)
        delta = al_wrap((target - col))
        rec = (al_bool((col >= 0)) and al_bool((not al_num_eq(delta, pd))))
        return xaf_ind_gap_edits(src, eol, end, target, pd, (cons([p, eol, delta], acc) if al_truthy(rec) else acc))

# Shift spans for the body items of a module (`mod-p`) or definition and the comments around them, in source order:
# each line-leading item goes to `target` unless the enclosing shift `pd` already puts it there, and a module's
# definitions recurse with their own shift. `prev` ends the preceding item; `close` is the closing paren.
# local
def xaf_ind_items_loop(src: str, items, prev: int, close: int, target: int, pd: int, mod_p: bool, acc: list[list[Any]]) -> list[list[Any]]:
    if (items is None):
        return xaf_rev_append(acc, xaf_ind_gap_edits(src, prev, close, target, pd, None))
    else:
        nd = xaf_item_node(head(items))
        st = xaf_node_start(nd)
        cm = xaf_ind_gap_edits(src, prev, st, target, pd, None)
        lead = xaf_ind_lead_p(src, st)
        delta = al_wrap((target - xaf_node_col(nd)))
        own = ([[st, xaf_node_end(nd), delta]] if (al_truthy(lead) and (not al_num_eq(delta, pd))) else None)
        inner = (
            xaf_ind_body_edits(src, nd, target, delta, None)
            if (al_truthy(lead) and al_truthy(mod_p))
            else None
        )
        return xaf_ind_items_loop(src, tail(items), xaf_node_end(nd), close, target, pd, mod_p, xaf_rev_append(xaf_append(own, inner), xaf_rev_append(cm, acc)))

# Shift spans for the body of a definition, or of a `(module ...)` when `top-p`, whose head now starts at column
# `ncol` after its own lines moved by `pd`; any other form yields none.
# local
def xaf_ind_body_edits(src: str, nd: list[Any], ncol: int, pd: int, top_p: bool) -> list[list[Any]]:
    hn = xaf_list_head_low(nd)
    items = (None if (hn is None) else al_at(nd, 1))
    close = al_wrap((xaf_node_end(nd) - 1))
    if ((items is None) or (tail(items) is None) or (tail(tail(items)) is None)):
        return None
    elif al_equal(hn, "module"):
        if al_truthy(top_p):
            return xaf_ind_items_loop(src, tail(tail(items)), xaf_node_end(xaf_item_node(head(tail(items)))), close, al_wrap((ncol + 2)), pd, True, None)
        else:
            return None
    elif (al_truthy(xaf_defun_head_p(hn)) or al_equal(hn, "defmacro")):
        params = head(tail(tail(items)))
        rest = tail(tail(tail(items)))
        hdr, body = ((None, rest) if al_equal(hn, "defmacro") else xaf_skip_defun_header(rest))
        last_hdr = (params if (hdr is None) else head(reverse(hdr)))
        return xaf_ind_items_loop(src, body, xaf_node_end(xaf_item_node(last_hdr)), close, al_wrap((ncol + 2)), pd, None, None)
    else:
        return None

# Shift spans for one top-level item that starts its line: the item moves to column 0, then its body is checked. An
# atom on the first line that starts with `#!` stays put, since at byte 0 it would become a shebang.
# local
def xaf_ind_top_edits(src: str, nd: list[Any]) -> list[list[Any]]:
    st = xaf_node_start(nd)
    col = xaf_node_col(nd)
    if ((not al_truthy(xaf_ind_lead_p(src, st))) or
        (al_num_eq(st, col) and
            (al_wrap((st + 1)) < al_len(src)) and
            al_num_eq(al_at(src, st), 35) and
            al_num_eq(al_at(src, al_wrap((st + 1))), 33))):
        return None
    else:
        return xaf_append(
            (None if al_num_eq(col, 0) else [[st, xaf_node_end(nd), al_wrap((0 - col))]]),
            xaf_ind_body_edits(src, nd, 0, al_wrap((0 - col)), True)
        )

# Record `delta` for every line that starts in [ls, end).
# local
def xaf_ind_mark_lines(src: str, ls: int, end: int, delta: int, m: dict[int, int]) -> dict[int, int]:
    if (ls >= end):
        return m
    else:
        nl = bytes_find_byte(src, ls, 10)
        if (nl < 0):
            return map_put(m, ls, delta)
        else:
            return xaf_ind_mark_lines(src, al_wrap((nl + 1)), end, delta, map_put(m, ls, delta))

# Fold shift spans (outer before inner, so a nested span wins) into a map from line start offset to delta.
# local
def xaf_ind_line_map(src: str, spans: list[list[Any]], m: dict[int, int]) -> dict[int, int]:
    if (spans is None):
        return m
    else:
        sp = head(spans)
        return xaf_ind_line_map(src, tail(spans), xaf_ind_mark_lines(src, al_wrap((xaf_find_last_nl(src, al_wrap((al_at(sp, 0) - 1))) + 1)), al_at(sp, 1), al_at(sp, 2), m))

# Collect the line deltas of every top-level form and comment, parsing one form at a time inside its own arena so
# large files never hold a whole CST; the symbol err on a reader error.
# local
def xaf_ind_scan_loop(src: str, pos: int, n: int, ls: int, m: dict[int, int]) -> Any:
    step = (
        lambda st, it, next_pos, next_ls:
            ([sym("eof"), xaf_ind_gap_edits(src, pos, n, 0, 0, None), 0, 0] if al_eq(st, sym("eof")) else ([sym("err"), None, 0, 0] if al_eq(st, sym("err")) else (
                lambda nd:
                    [
                        sym("ok"),
                        xaf_append(xaf_ind_gap_edits(src, pos, xaf_node_start(nd), 0, 0, None), xaf_ind_top_edits(src, nd)),
                        next_pos,
                        next_ls
                    ]
            )(xaf_item_node(it))))
    )(*(xaf_parse_one_loop(src, pos, n, ls, None, None, None)))
    if al_eq(al_at(step, 0), sym("err")):
        return sym("err")
    elif al_eq(al_at(step, 0), sym("eof")):
        return xaf_ind_line_map(src, al_at(step, 1), m)
    else:
        return xaf_ind_scan_loop(src, al_at(step, 2), n, al_at(step, 3), xaf_ind_line_map(src, al_at(step, 1), m))

# Rewrite the leading whitespace of each line in `m` by its delta (clamped at column 0). Lines that start inside a
# multi-line string or |symbol| literal and whitespace-only lines stay byte-identical.
# local
def xaf_ind_apply_loop(src: str, i: int, n: int, m: dict[int, int], instr, acc: XafStrlist) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        nl = bytes_find_byte(src, i, 10)
        lend = (n if (nl < 0) else nl)
        nxt = (n if (nl < 0) else al_wrap((nl + 1)))
        instr2 = xaf_scan_mode(src, i, lend, instr, None)
        d = (0 if al_truthy(xaf_lit_p(instr)) else al_map_get_or(m, i, 0))
        p = (lend if al_num_eq(d, 0) else xaf_ind_skip_hws(src, i, lend))
        if (p >= lend):
            return xaf_ind_apply_loop(src, nxt, n, m, instr2, cons(al_sub(src, i, nxt), acc))
        else:
            w = al_wrap((al_wrap((p - i)) + d))
            return xaf_ind_apply_loop(src, nxt, n, m, instr2, cons((xaf_spaces((0 if (w < 0) else w)) + al_sub(src, p, nxt)), acc))

# Push element pairs of equal-length vectors `a` and `b` onto explicit structural-equality worklist `stk`.
# local
def xaf_ast_eq_push_vec(a, b, i: int, n: int, stk):
    if (i >= n):
        return stk
    else:
        return xaf_ast_eq_push_vec(a, b, al_wrap((i + 1)), n, cons(cons(al_at(a, i), al_at(b, i)), stk))

# Explicit-stack O(1)-call-stack structural equality over reader ASTs (pairs, vectors, atoms) so deep nesting never traps.
# local
def xaf_ast_eq_loop(stk) -> bool:
    if (stk is None):
        return True
    else:
        pr = head(stk)
        a = head(pr)
        b = tail(pr)
        rem = tail(stk)
        if al_eq(a, b):
            return xaf_ast_eq_loop(rem)
        elif (pairp(a) and pairp(b)):
            return xaf_ast_eq_loop(cons(cons(head(a), head(b)), cons(cons(tail(a), tail(b)), rem)))
        elif (vecp(a) and vecp(b)):
            na = al_len(a)
            if (not al_num_eq(na, al_len(b))):
                return None
            else:
                return xaf_ast_eq_loop(xaf_ast_eq_push_vec(a, b, 0, na, rem))
        elif (pairp(a) or pairp(b) or vecp(a) or vecp(b)):
            return None
        else:
            if al_equal(a, b):
                return xaf_ast_eq_loop(rem)
            else:
                return None

# One-Reader backstop for Section 5c: true when the re-indented text reads to exactly the forms of the source under the
# builtin reader (both parse, same AST), so a scanner/reader disagreement can never silently change a literal.
def xaf_ind_same_forms_p(a: str, b: str) -> bool:
    # with-arena
    ra = try_parse_lisp(a)
    rb = try_parse_lisp(b)
    return (
        (
            xaf_ast_eq_loop([cons(al_at(ra, 1), al_at(rb, 1))])
            if al_eq(al_at(rb, 0), sym("ok"))
            else None
        )
        if al_eq(al_at(ra, 0), sym("ok"))
        else None
    )

# Canonicalize structural indentation: nil when `src` already conforms (no byte would change), the symbol err when it
# does not parse, the symbol drift when re-indenting would change what the reader sees (fail closed), else the
# re-indented text (identical tokens, comments and literals; only line-leading whitespace changes).
def xaf_indent_normalize(src: str) -> Any:
    n = al_len(src)
    sb_end = xaf_shebang_end(src)
    start = (
        al_wrap((sb_end - 1))
        if ((sb_end > 0) and al_num_eq(al_at(src, al_wrap((sb_end - 1))), 10))
        else sb_end
    )
    m = xaf_ind_scan_loop(src, start, n, sb_end, {})
    if al_eq(m, sym("err")):
        return sym("err")
    elif al_num_eq(al_len(m), 0):
        return None
    else:
        out = xaf_ind_apply_loop(src, sb_end, n, m, None, [al_sub(src, 0, sb_end)])
        if al_equal(out, src):
            return None
        elif al_truthy(xaf_ind_same_forms_p(src, out)):
            return out
        else:
            return sym("drift")

# Check whether every top-level item and comment gap in already-parsed `items` already conforms to structural indentation.
# local
def xaf_ind_items_clean_p(src: str, pos: int, n: int, items: list[list[Any]]) -> bool:
    if (items is None):
        return al_bool((xaf_ind_gap_edits(src, pos, n, 0, 0, None) is None))
    else:
        nd = xaf_item_node(head(items))
        if ((not (xaf_ind_gap_edits(src, pos, xaf_node_start(nd), 0, 0, None) is None)) or
            (not (xaf_ind_top_edits(src, nd) is None))):
            return None
        else:
            return xaf_ind_items_clean_p(src, xaf_node_end(nd), n, tail(items))

# Full two-phase fallback: canonicalize structural indentation, then flatten the normalized text.
# local
def xaf_format_source_slow(src: str, flags: list[Any]):
    norm = xaf_indent_normalize(src)
    if al_eq(norm, sym("drift")):
        return (None, "internal error: indentation normalization would change the program (scanner/reader disagreement)", None)
    elif ((norm is None) or al_eq(norm, sym("err"))):
        return xaf_format_flatten(src, flags)
    else:
        ok, chg, out = xaf_format_flatten(norm, flags)
        if (ok is None):
            return (ok, chg, out)
        else:
            return (True, al_bool((not al_equal(src, out))), out)

# Single-parse fast path for small or `--fold-macros` inputs: check indentation on the parsed CST before formatting.
# local
def xaf_format_source_small(src: str, flags: list[Any]):
    n = al_len(src)
    sb_end = xaf_shebang_end(src)
    start = (
        al_wrap((sb_end - 1))
        if ((sb_end > 0) and al_num_eq(al_at(src, al_wrap((sb_end - 1))), 10))
        else sb_end
    )
    res = (
        lambda ok, items, trail:
            ([sym("parse-err"), items, None] if (ok is None) else ([sym("ind-dirty"), None, None] if (not al_truthy(xaf_ind_items_clean_p(src, start, n, items))) else (lambda fok, chg, out: [fok, chg, out])(*(xaf_format_parsed(src, flags, items, trail)))))
    )(*(xaf_parse_cst(src)))
    if al_eq(al_at(res, 0), sym("ind-dirty")):
        return xaf_format_source_slow(src, flags)
    elif al_eq(al_at(res, 0), sym("parse-err")):
        ref = xaf_ref_parse(src)
        if al_truthy(head(ref)):
            return (None, ("internal reader disagreement (parse-lisp accepts this source): " + al_at(res, 1)), None)
        else:
            return (None, tail(ref), None)
    elif (al_truthy(al_at(res, 0)) and al_truthy(al_at(res, 1))):
        return xaf_stabilize_out(src, al_at(res, 2), flags, 3)
    else:
        return (al_at(res, 0), al_at(res, 1), al_at(res, 2))

# Public formatting pipeline: fuse structural indentation checks with the single streaming/full CST pass on clean inputs,
# falling back to full two-phase indent normalization + flattening whenever any indentation or flattening edit triggers.
def xaf_format_source(src: str, flags: list[Any]):
    n = al_len(src)
    if (al_truthy(al_vec_get_or(flags, 4, None)) or (n <= 4096)):
        return xaf_format_source_small(src, flags)
    else:
        sb_end = xaf_shebang_end(src)
        start = (
            al_wrap((sb_end - 1))
            if ((sb_end > 0) and al_num_eq(al_at(src, al_wrap((sb_end - 1))), 10))
            else sb_end
        )
        pst, decls, ldefs, has_uq0 = xaf_stream_prescan(src, sb_end, n, None, {}, None)
        if al_eq(pst, sym("fallback")):
            return xaf_format_source_small(src, flags)
        elif al_eq(pst, sym("err")):
            return xaf_format_source_slow(src, flags)
        else:
            has_uq = (has_uq0 if al_truthy(has_uq0) else xaf_items_have_uq_or_imp_loop(decls, None))
            init_b00 = map_put({}, "__xaf_src__", src)
            init_b0 = (map_put(init_b00, "__xaf_uq_file__", True) if al_truthy(has_uq) else init_b00)
            init_b = (map_put(init_b0, "__xaf_ldef_set__", ldefs) if (al_len(ldefs) > 0) else init_b0)
            b0, _mm, _me = xaf_collect_macros_with_mods(decls, init_b)
            res = xaf_stream_check_loop(src, start, n, sb_end, b0, flags, True)
            if al_eq(res, sym("clean")):
                return (True, None, src)
            else:
                return xaf_format_source_slow(src, flags)

# Flattening pipeline: use per-form arena streaming on large standard-mode inputs, falling back to full-file CST emit on edits or `try-parse-lisp` on parse errors.
# local
def xaf_format_flatten(src: str, flags: list[Any]):
    n = al_len(src)
    if (al_truthy(al_vec_get_or(flags, 4, None)) or (n <= 4096)):
        return xaf_format_full(src, flags)
    else:
        sb_end = xaf_shebang_end(src)
        start = (
            al_wrap((sb_end - 1))
            if ((sb_end > 0) and al_num_eq(al_at(src, al_wrap((sb_end - 1))), 10))
            else sb_end
        )
        pst, decls, ldefs, has_uq0 = xaf_stream_prescan(src, sb_end, n, None, {}, None)
        if al_eq(pst, sym("err")):
            return xaf_format_full(src, flags)
        elif al_eq(pst, sym("fallback")):
            return xaf_format_full(src, flags)
        else:
            has_uq = (has_uq0 if al_truthy(has_uq0) else xaf_items_have_uq_or_imp_loop(decls, None))
            init_b00 = map_put({}, "__xaf_src__", src)
            init_b0 = (map_put(init_b00, "__xaf_uq_file__", True) if al_truthy(has_uq) else init_b00)
            init_b = (map_put(init_b0, "__xaf_ldef_set__", ldefs) if (al_len(ldefs) > 0) else init_b0)
            b0, _mm, _me = xaf_collect_macros_with_mods(decls, init_b)
            res = xaf_stream_check_loop(src, start, n, sb_end, b0, flags, None)
            if al_eq(res, sym("clean")):
                return (True, None, src)
            else:
                return xaf_format_full(src, flags)

