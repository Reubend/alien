# [Alien pure view (python) | 81 fns, 0 structs | 3 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when byte `c` is a Lisp delimiter matching `xa-std-is-delim` in `src/xa_stdlib.aln`.
# local
def xac_wu_delim_p(c: int) -> bool:
    return (
        al_bool(al_num_eq(c, 9)) or
        (
            al_bool(al_num_eq(c, 10)) or
            (
                al_bool(al_num_eq(c, 13)) or
                (
                    al_bool(al_num_eq(c, 32)) or
                    (
                        al_bool(al_num_eq(c, 34)) or
                        (
                            al_bool(al_num_eq(c, 39)) or
                            (
                                al_bool(al_num_eq(c, 40)) or
                                (
                                    al_bool(al_num_eq(c, 41)) or
                                    (al_bool(al_num_eq(c, 44)) or (al_bool(al_num_eq(c, 59)) or al_bool(al_num_eq(c, 96))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Advance to the end of a bare atom starting at `i` in `s`, matching `xa-std-scan-atom`.
# local
def xac_wu_tok_end(s: str, i: int, n: int) -> int:
    if ((i < n) and (not al_truthy(xac_wu_delim_p(al_at(s, i))))):
        return xac_wu_tok_end(s, al_wrap((i + 1)), n)
    else:
        return i

# Skip a double-quoted string literal starting right after `"`, returning `(vec next-i next-ln next-ls)` or nil on EOF.
# local
def xac_wu_skip_str(s: str, i: int, n: int, ln: int, ls: int) -> Any:
    if (i >= n):
        return None
    elif al_num_eq(al_at(s, i), 92):
        if (al_wrap((i + 1)) >= n):
            return None
        else:
            nc = al_at(s, al_wrap((i + 1)))
            return xac_wu_skip_str(s, al_wrap((i + 2)), n, (al_wrap((ln + 1)) if al_num_eq(nc, 10) else ln), (al_wrap((i + 2)) if al_num_eq(nc, 10) else ls))
    elif al_num_eq(al_at(s, i), 34):
        return [al_wrap((i + 1)), ln, ls]
    elif al_num_eq(al_at(s, i), 10):
        return xac_wu_skip_str(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)))
    else:
        return xac_wu_skip_str(s, al_wrap((i + 1)), n, ln, ls)

# Decode a single backslash escape character inside a `|...|` bar-quoted symbol, matching `xa-std-unesc`.
# local
def xac_wu_unesc(c: int) -> str:
    if al_num_eq(c, 110):
        return "\n"
    elif al_num_eq(c, 116):
        return "\t"
    elif al_num_eq(c, 114):
        return "\r"
    elif al_num_eq(c, 34):
        return "\""
    elif al_num_eq(c, 92):
        return "\\"
    else:
        return bytes_byte(c)

# Scan a `|...|` bar-quoted symbol starting right after `|`, returning `(vec next-i next-ln next-ls text)` or nil on EOF.
# local
def xac_wu_read_bar(s: str, i: int, n: int, ln: int, ls: int, acc: XacStrlist) -> Any:
    if (i >= n):
        return None
    else:
        c = al_at(s, i)
        if al_num_eq(c, 92):
            if (al_wrap((i + 1)) >= n):
                return None
            else:
                nc = al_at(s, al_wrap((i + 1)))
                nln = (al_wrap((ln + 1)) if al_num_eq(nc, 10) else ln)
                nls = (al_wrap((i + 2)) if al_num_eq(nc, 10) else ls)
                return xac_wu_read_bar(s, al_wrap((i + 2)), n, nln, nls, cons(xac_wu_unesc(nc), acc))
        elif al_num_eq(c, 124):
            return [al_wrap((i + 1)), ln, ls, bytes_concat(reverse(acc))]
        elif al_num_eq(c, 10):
            return xac_wu_read_bar(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)), cons("\n", acc))
        else:
            return xac_wu_read_bar(s, al_wrap((i + 1)), n, ln, ls, cons(bytes_byte(c), acc))

# Advance past contiguous ASCII decimal digits in `s` starting at `i`.
# local
def xac_wu_scan_digits(s: str, i: int, n: int) -> int:
    if ((i < n) and (al_at(s, i) >= 48) and (al_at(s, i) <= 57)):
        return xac_wu_scan_digits(s, al_wrap((i + 1)), n)
    else:
        return i

# True when bare token `tok` matches Alien's base-10 integer or f64 literal grammar (`xa-std-parse-atom`).
# local
def xac_wu_num_tok_p(tok: str) -> bool:
    n = al_len(tok)
    if al_num_eq(n, 0):
        return None
    else:
        c0 = al_at(tok, 0)
        signed = (al_bool(al_num_eq(c0, 45)) or al_bool(al_num_eq(c0, 43)))
        i1 = (1 if al_truthy(signed) else 0)
        e1 = xac_wu_scan_digits(tok, i1, n)
        if al_num_eq(e1, i1):
            return None
        elif al_num_eq(e1, n):
            return al_bool((not al_num_eq(c0, 43)))
        else:
            dot = (al_bool((e1 < n)) and al_bool(al_num_eq(al_at(tok, e1), 46)))
            e2 = (xac_wu_scan_digits(tok, al_wrap((e1 + 1)), n) if al_truthy(dot) else e1)
            if (al_truthy(dot) and al_num_eq(e2, al_wrap((e1 + 1)))):
                return None
            else:
                e3 = (
                    (
                        lambda j:
                            (lambda k: (-1 if al_num_eq(k, j) else k))(xac_wu_scan_digits(tok, j, n))
                    )((
                            al_wrap((e2 + 2))
                            if ((al_wrap((e2 + 1)) < n) and
                                (al_num_eq(al_at(tok, al_wrap((e2 + 1))), 45) or al_num_eq(al_at(tok, al_wrap((e2 + 1))), 43)))
                            else al_wrap((e2 + 1))
                        ))
                    if ((e2 < n) and (al_num_eq(al_at(tok, e2), 101) or al_num_eq(al_at(tok, e2), 69)))
                    else e2
                )
                return ((dot if al_truthy(dot) else al_bool((e3 > e2))) if al_num_eq(e3, n) else None)

# Convert any stray `'dot` marker node back to an ordinary `'sym` `"."` node.
# local
def xac_wu_undot(nd: list[Any]) -> list[Any]:
    if al_eq(al_at(nd, 0), sym("dot")):
        return [sym("sym"), ".", al_at(nd, 2), al_at(nd, 3), al_at(nd, 4), al_at(nd, 5)]
    else:
        return nd

# Reverse accumulated frame elements while normalizing any stray `'dot` markers to `'sym` `"."`.
# local
def xac_wu_fix_dots(rxs: list[list[Any]], acc: list[list[Any]]) -> list[list[Any]]:
    if (rxs is None):
        return acc
    else:
        return xac_wu_fix_dots(tail(rxs), cons(xac_wu_undot(head(rxs)), acc))

# True when reversed frame elements `rxs` have a bare `'dot` marker in penultimate position.
# local
def xac_wu_dot_penult_p(rxs: list[list[Any]]) -> bool:
    return (
        pairp(rxs) and
        (pairp(tail(rxs)) and (pairp(tail(tail(rxs))) and al_eq(al_at(nth(1, rxs), 0), sym("dot"))))
    )

# Attach finished spanned node `nd` onto pending prefix frames and the enclosing list/vector or top-level list.
# local
def xac_wu_attach(nd: list[Any], open: list[list[Any]], tops: list[list[Any]]) -> tuple[list[list[Any]], list[list[Any]]]:
    if (open is None):
        return cons(None, cons(nd, tops))
    elif al_eq(al_at(head(open), 0), sym("pfx")):
        pf = head(open)
        return xac_wu_attach([al_at(pf, 1), nd, al_at(pf, 2), al_at(pf, 3), al_at(pf, 4), al_at(nd, 5)], tail(open), tops)
    else:
        fr = head(open)
        return cons(
            cons([al_at(fr, 0), cons(nd, al_at(fr, 1)), al_at(fr, 2), al_at(fr, 3), al_at(fr, 4)], tail(open)),
            tops
        )

# Close the active `'list` or `'vec` frame on `)` at byte `i`, returning `(cons open tops)` or nil on syntax error.
# local
def xac_wu_close_paren(i: int, open: list[list[Any]], tops: list[list[Any]]) -> Any:
    if ((open is None) or al_eq(al_at(head(open), 0), sym("pfx"))):
        return None
    else:
        fr = head(open)
        fkind = al_at(fr, 0)
        ritems = al_at(fr, 1)
        ln = al_at(fr, 2)
        col = al_at(fr, 3)
        s0 = al_at(fr, 4)
        if al_eq(fkind, sym("vec")):
            if al_truthy(xac_wu_dot_penult_p(ritems)):
                return None
            else:
                return xac_wu_attach([sym("vec"), xac_wu_fix_dots(ritems, None), ln, col, s0, al_wrap((i + 1))], tail(open), tops)
        elif al_truthy(xac_wu_dot_penult_p(ritems)):
            nd = [
                sym("dlist"),
                cons(xac_wu_fix_dots(tail(tail(ritems)), None), xac_wu_undot(head(ritems))),
                ln,
                col,
                s0,
                al_wrap((i + 1))
            ]
            return xac_wu_attach(nd, tail(open), tops)
        else:
            return xac_wu_attach([sym("list"), xac_wu_fix_dots(ritems, None), ln, col, s0, al_wrap((i + 1))], tail(open), tops)

# Explicit-stack spanned S-expression reader matching `xa-std-parse-lisp` (shebang, `#(...)`, `|...|`, dotted pairs).
# local
def xac_wu_parse_loop(s: str, i: int, n: int, ln: int, ls: int, open: list[list[Any]], tops: list[list[Any]]) -> list[list[Any]]:
    if (i >= n):
        if (open is None):
            return xac_wu_fix_dots(tops, None)
        else:
            return None
    else:
        c = al_at(s, i)
        if (al_num_eq(i, 0) and al_num_eq(c, 35) and (1 < n) and al_num_eq(al_at(s, 1), 33)):
            nl = string_find(s, "\n", 0)
            if (nl < 0):
                return None
            else:
                return xac_wu_parse_loop(s, al_wrap((nl + 1)), n, 2, al_wrap((nl + 1)), open, tops)
        elif al_num_eq(c, 10):
            return xac_wu_parse_loop(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)), open, tops)
        elif (al_num_eq(c, 32) or al_num_eq(c, 9) or al_num_eq(c, 13)):
            return xac_wu_parse_loop(s, al_wrap((i + 1)), n, ln, ls, open, tops)
        elif al_num_eq(c, 59):
            nl = string_find(s, "\n", i)
            if (nl < 0):
                if (open is None):
                    return xac_wu_fix_dots(tops, None)
                else:
                    return None
            else:
                return xac_wu_parse_loop(s, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)), open, tops)
        elif al_num_eq(c, 40):
            return xac_wu_parse_loop(s, al_wrap((i + 1)), n, ln, ls, cons([sym("list"), None, ln, al_wrap((al_wrap((i - ls)) + 1)), i], open), tops)
        elif (al_num_eq(c, 35) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 40)):
            return xac_wu_parse_loop(s, al_wrap((i + 2)), n, ln, ls, cons([sym("vec"), None, ln, al_wrap((al_wrap((i - ls)) + 1)), i], open), tops)
        elif al_num_eq(c, 41):
            at_r = xac_wu_close_paren(i, open, tops)
            if (at_r is None):
                return None
            else:
                return xac_wu_parse_loop(s, al_wrap((i + 1)), n, ln, ls, head(at_r), tail(at_r))
        elif al_num_eq(c, 39):
            return xac_wu_parse_loop(s, al_wrap((i + 1)), n, ln, ls, cons([sym("pfx"), sym("quote"), ln, al_wrap((al_wrap((i - ls)) + 1)), i], open), tops)
        elif al_num_eq(c, 96):
            return xac_wu_parse_loop(s, al_wrap((i + 1)), n, ln, ls, cons([sym("pfx"), sym("qq"), ln, al_wrap((al_wrap((i - ls)) + 1)), i], open), tops)
        elif al_num_eq(c, 44):
            sp = (al_bool((al_wrap((i + 1)) < n)) and al_bool(al_num_eq(al_at(s, al_wrap((i + 1))), 64)))
            return xac_wu_parse_loop(s, al_wrap((i + (2 if al_truthy(sp) else 1))), n, ln, ls, cons(
                [
                    sym("pfx"),
                    (sym("unqs") if al_truthy(sp) else sym("unq")),
                    ln,
                    al_wrap((al_wrap((i - ls)) + 1)),
                    i
                ],
                open
            ), tops)
        elif al_num_eq(c, 34):
            r = xac_wu_skip_str(s, al_wrap((i + 1)), n, ln, ls)
            if (r is None):
                return None
            else:
                at_r = xac_wu_attach([sym("str"), "", ln, al_wrap((al_wrap((i - ls)) + 1)), i, al_at(r, 0)], open, tops)
                return xac_wu_parse_loop(s, al_at(r, 0), n, al_at(r, 1), al_at(r, 2), head(at_r), tail(at_r))
        elif al_num_eq(c, 124):
            r = xac_wu_read_bar(s, al_wrap((i + 1)), n, ln, ls, None)
            if (r is None):
                return None
            else:
                at_r = xac_wu_attach([sym("bsym"), al_at(r, 3), ln, al_wrap((al_wrap((i - ls)) + 1)), i, al_at(r, 0)], open, tops)
                return xac_wu_parse_loop(s, al_at(r, 0), n, al_at(r, 1), al_at(r, 2), head(at_r), tail(at_r))
        else:
            e = xac_wu_tok_end(s, al_wrap((i + 1)), n)
            tok = al_sub(s, i, e)
            pfx_p = (pairp(open) and al_eq(al_at(head(open), 0), sym("pfx")))
            kind = (sym("dot") if ((not al_truthy(pfx_p)) and al_equal(tok, ".")) else (sym("num") if al_truthy(xac_wu_num_tok_p(tok)) else sym("sym")))
            at_r = xac_wu_attach([kind, tok, ln, al_wrap((al_wrap((i - ls)) + 1)), i, e], open, tops)
            return xac_wu_parse_loop(s, e, n, ln, ls, head(at_r), tail(at_r))

# Push paired `(cons span-elem real-elem)` entries for a proper list, returning updated worklist or nil on mismatch.
# local
def xac_wu_pair_list(ses: list[list[Any]], r: Any, stk: list[Any]) -> Any:
    if (ses is None):
        if (r is None):
            return cons(True, stk)
        else:
            return None
    elif (not pairp(r)):
        return None
    else:
        return xac_wu_pair_list(tail(ses), tail(r), cons(cons(head(ses), head(r)), stk))

# Push paired `(cons span-elem real-elem)` entries for a dotted list, returning `(cons t stk)` or nil on mismatch.
# local
def xac_wu_pair_dlist(ses: list[list[Any]], tl: list[Any], r: Any, stk: list[Any]) -> Any:
    if (ses is None):
        return cons(True, cons(cons(tl, r), stk))
    elif (not pairp(r)):
        return None
    else:
        return xac_wu_pair_dlist(tail(ses), tl, tail(r), cons(cons(head(ses), head(r)), stk))

# Push paired `(cons span-elem real-elem)` entries for a vector literal, returning `(cons t stk)` or nil on mismatch.
# local
def xac_wu_pair_vec(ses: list[list[Any]], rv: Any, idx: int, stk: list[Any]) -> Any:
    if (ses is None):
        return cons(True, stk)
    else:
        return xac_wu_pair_vec(tail(ses), rv, al_wrap((idx + 1)), cons(cons(head(ses), al_vec_ref(rv, idx)), stk))

# Iterative fail-closed structural parity check verifying a spanned AST matches `xa-std-parse-lisp` output exactly.
# local
def xac_wu_parity_stk(stk: list[Any]) -> bool:
    if (stk is None):
        return True
    else:
        it = head(stk)
        nd = head(it)
        r = tail(it)
        rest = tail(stk)
        k = al_at(nd, 0)
        if al_eq(k, sym("sym")):
            low = string_downcase(al_at(nd, 1))
            if al_equal(low, "nil"):
                return (xac_wu_parity_stk(rest) if (r is None) else None)
            else:
                return (
                    (
                        (xac_wu_parity_stk(rest) if al_equal(symbol_to_string(r), low) else None)
                        if (not (r is None))
                        else None
                    )
                    if symbolp(r)
                    else None
                )
        elif al_eq(k, sym("bsym")):
            low = string_downcase(al_at(nd, 1))
            return (
                (
                    (xac_wu_parity_stk(rest) if al_equal(symbol_to_string(r), low) else None)
                    if (not (r is None))
                    else None
                )
                if symbolp(r)
                else None
            )
        elif al_eq(k, sym("str")):
            return (xac_wu_parity_stk(rest) if stringp(r) else None)
        elif al_eq(k, sym("num")):
            return (xac_wu_parity_stk(rest) if (numberp(r) or f64p(r)) else None)
        elif (al_eq(k, sym("quote")) or al_eq(k, sym("qq")) or al_eq(k, sym("unq")) or al_eq(k, sym("unqs"))):
            qsym = (sym("quote") if al_eq(k, sym("quote")) else (sym("quasiquote") if al_eq(k, sym("qq")) else (sym("unquote") if al_eq(k, sym("unq")) else sym("unquote-splicing"))))
            return (
                (
                    (
                        (
                            xac_wu_parity_stk(cons(cons(al_at(nd, 1), nth(1, r)), rest))
                            if (tail(tail(r)) is None)
                            else None
                        )
                        if pairp(tail(r))
                        else None
                    )
                    if al_eq(head(r), qsym)
                    else None
                )
                if pairp(r)
                else None
            )
        elif al_eq(k, sym("vec")):
            return (
                (
                    (
                        lambda pr:
                            (xac_wu_parity_stk(tail(pr)) if (not (pr is None)) else None)
                    )(xac_wu_pair_vec(al_at(nd, 1), r, 0, rest))
                    if al_num_eq(al_len(al_at(nd, 1)), al_len(r))
                    else None
                )
                if vecp(r)
                else None
            )
        elif al_eq(k, sym("list")):
            pr = xac_wu_pair_list(al_at(nd, 1), r, rest)
            return (xac_wu_parity_stk(tail(pr)) if (not (pr is None)) else None)
        elif al_eq(k, sym("dlist")):
            pr = xac_wu_pair_dlist(head(al_at(nd, 1)), tail(al_at(nd, 1)), r, rest)
            return (xac_wu_parity_stk(tail(pr)) if (not (pr is None)) else None)
        else:
            return None

# Keep only top-level spanned forms whose structure agrees 100% with the corresponding `xa-std-parse-lisp` form.
# local
def xac_wu_filter_parity(sfs: list[list[Any]], rfs: list[Any], acc: list[list[Any]]) -> list[list[Any]]:
    if ((sfs is None) and (rfs is None)):
        return reverse(acc)
    elif ((sfs is None) or (rfs is None)):
        return None
    elif al_truthy(xac_wu_parity_stk([cons(head(sfs), head(rfs))])):
        return xac_wu_filter_parity(tail(sfs), tail(rfs), cons(head(sfs), acc))
    else:
        return xac_wu_filter_parity(tail(sfs), tail(rfs), acc)

# Back up byte index `e` past any UTF-8 continuation bytes (`0x80..0xBF`) so truncation never splits a character.
# local
def xac_wu_trim_utf8(src: str, s0: int, e: int) -> int:
    if ((e > s0) and (al_at(src, e) >= 128) and (al_at(src, e) < 192)):
        return xac_wu_trim_utf8(src, s0, al_wrap((e - 1)))
    else:
        return e

# Extract a UTF-8-safe single-line source snippet (at most 64 bytes) for spanned node `nd`.
# local
def xac_wu_snippet(src: str, nd: list[Any]) -> str:
    s0 = al_at(nd, 4)
    e0 = al_at(nd, 5)
    nl = string_find(src, "\n", s0)
    e1 = (nl if ((nl >= 0) and (nl < e0)) else e0)
    e2 = (al_wrap((e1 - 1)) if ((e1 > s0) and al_num_eq(al_at(src, al_wrap((e1 - 1))), 13)) else e1)
    e3 = (xac_wu_trim_utf8(src, s0, al_wrap((s0 + 64))) if (al_wrap((e2 - s0)) > 64) else e2)
    if (e3 > s0):
        return al_sub(src, s0, e3)
    else:
        return ""

# Lowercased symbol name of spanned node `nd`, or "" if not a `'sym` or `'bsym` node.
# local
def xac_wu_sym_low(nd: list[Any]) -> str:
    if (al_eq(al_at(nd, 0), sym("sym")) or al_eq(al_at(nd, 0), sym("bsym"))):
        return string_downcase(al_at(nd, 1))
    else:
        return ""

# Lowercased head symbol of spanned `'list` node `nd`, or "".
# local
def xac_wu_head(nd: list[Any]) -> str:
    if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
        return xac_wu_sym_low(head(al_at(nd, 1)))
    else:
        return ""

# Extract lowercased binder name from a spanned parameter or let-binding LHS node.
# local
def xac_wu_binder_name(nd: list[Any]) -> str:
    if (al_eq(al_at(nd, 0), sym("sym")) or al_eq(al_at(nd, 0), sym("bsym"))):
        return string_downcase(al_at(nd, 1))
    elif (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
        return xac_wu_sym_low(head(al_at(nd, 1)))
    else:
        return ""

# Bind all parameter names of a spanned parameter list node into `env`.
# local
def xac_wu_bind_params(ps: Any, env: XacStrset) -> XacStrset:
    if (not pairp(ps)):
        return env
    else:
        nm = xac_wu_binder_name(head(ps))
        return xac_wu_bind_params(tail(ps), (env if (al_equal(nm, "") or al_equal(nm, "_")) else map_put(env, nm, True)))

# Skip optional `-> Type` and effect tag clauses at the start of a spanned body list.
# local
def xac_wu_skip_ret_eff(body: list[list[Any]]) -> list[list[Any]]:
    b1 = (
        tail(tail(body))
        if (pairp(body) and al_equal(xac_wu_sym_low(head(body)), "->") and pairp(tail(body)))
        else body
    )
    h = (head(b1) if pairp(b1) else None)
    hs = (xac_wu_sym_low(h) if al_truthy(h) else "")
    hcs = (xac_wu_head(h) if al_truthy(h) else "")
    if (pairp(b1) and
        pairp(tail(b1)) and
        (al_truthy(xac_starts_with_p(hs, "!")) or al_truthy(xac_starts_with_p(hcs, "!")))):
        return tail(b1)
    else:
        return b1

# Insert variant constructor names from one `(data ...)` variant list into `acc`.
# local
def xac_wu_add_data_variants(vs: list[list[Any]], acc: XacStrset) -> XacStrset:
    if (vs is None):
        return acc
    else:
        v = head(vs)
        nm = (string_downcase(al_at(v, 1)) if (al_eq(al_at(v, 0), sym("sym")) or al_eq(al_at(v, 0), sym("bsym"))) else (xac_wu_sym_low(head(al_at(v, 1))) if (al_eq(al_at(v, 0), sym("list")) and pairp(al_at(v, 1))) else ""))
        return xac_wu_add_data_variants(tail(vs), (acc if al_equal(nm, "") else map_put(acc, nm, True)))

# Insert symbol names from an `(import mod :only (...))` list into `acc`.
# local
def xac_wu_add_only_syms(xs: list[list[Any]], acc: XacStrset) -> XacStrset:
    if (xs is None):
        return acc
    else:
        nm = xac_wu_sym_low(head(xs))
        return xac_wu_add_only_syms(tail(xs), (acc if al_equal(nm, "") else map_put(acc, nm, True)))

# Scan `(import mod opts...)` clauses, adding `:only` names to `dvars` and flagging unqualified imports.
# local
def xac_wu_scan_import_opts(opts: list[list[Any]], dvars: XacStrset, has_as: bool, has_only: bool) -> tuple[XacStrset, bool]:
    if (opts is None):
        return cons(dvars, al_bool((not (al_truthy(has_as) or al_truthy(has_only)))))
    else:
        kw = xac_wu_sym_low(head(opts))
        if (al_equal(kw, ":as") and pairp(tail(opts))):
            return xac_wu_scan_import_opts(tail(tail(opts)), dvars, True, has_only)
        elif (al_equal(kw, ":only") and pairp(tail(opts)) and al_eq(al_at(nth(1, opts), 0), sym("list"))):
            return xac_wu_scan_import_opts(tail(tail(opts)), xac_wu_add_only_syms(al_at(nth(1, opts), 1), dvars), has_as, True)
        else:
            return cons(dvars, True)

# Collect `(vec dvars has-unqual-imp macs)` across top-level and `(module ...)` forms.
# local
def xac_wu_collect_top_info(forms: list[list[Any]], dvars: XacStrset, unqual: bool, macs: XacStrset) -> list[Any]:
    if (forms is None):
        return [dvars, unqual, macs]
    else:
        f = head(forms)
        h = xac_wu_head(f)
        if (al_equal(h, "module") and pairp(al_at(f, 1)) and pairp(tail(al_at(f, 1)))):
            return xac_wu_collect_top_info(append(tail(tail(al_at(f, 1))), tail(forms)), dvars, unqual, macs)
        elif (al_equal(h, "data") and pairp(al_at(f, 1)) and pairp(tail(al_at(f, 1)))):
            return xac_wu_collect_top_info(tail(forms), xac_wu_add_data_variants(tail(tail(al_at(f, 1))), dvars), unqual, macs)
        elif (al_equal(h, "import") and pairp(al_at(f, 1)) and pairp(tail(al_at(f, 1)))):
            ir = xac_wu_scan_import_opts(tail(tail(al_at(f, 1))), dvars, None, None)
            return xac_wu_collect_top_info(tail(forms), head(ir), (unqual if al_truthy(unqual) else tail(ir)), macs)
        elif (al_equal(h, "defmacro") and pairp(al_at(f, 1)) and pairp(tail(al_at(f, 1)))):
            mn = xac_wu_sym_low(nth(1, al_at(f, 1)))
            return xac_wu_collect_top_info(tail(forms), dvars, unqual, (macs if al_equal(mn, "") else map_put(macs, mn, True)))
        else:
            return xac_wu_collect_top_info(tail(forms), dvars, unqual, macs)

# Bind pattern variables from a spanned `match` pattern (list, dotted pair, or vector) into `env`.
# local
def xac_wu_bind_pat_stk(stk: list[list[Any]], env: XacStrset) -> XacStrset:
    if (stk is None):
        return env
    else:
        p = head(stk)
        rest = tail(stk)
        if (al_eq(al_at(p, 0), sym("sym")) or al_eq(al_at(p, 0), sym("bsym"))):
            nm = string_downcase(al_at(p, 1))
            return xac_wu_bind_pat_stk(rest, (
                env
                if (al_equal(nm, "_") or
                    al_equal(nm, "nil") or
                    al_equal(nm, "t") or
                    al_equal(nm, ".") or
                    al_truthy(xac_starts_with_p(nm, ":")))
                else map_put(env, nm, True)
            ))
        elif al_eq(al_at(p, 0), sym("list")):
            h = xac_wu_head(p)
            if (al_equal(h, "quote") or al_equal(h, "quasiquote")):
                return xac_wu_bind_pat_stk(rest, env)
            else:
                return xac_wu_bind_pat_stk((append(tail(al_at(p, 1)), rest) if pairp(al_at(p, 1)) else rest), env)
        elif al_eq(al_at(p, 0), sym("dlist")):
            return xac_wu_bind_pat_stk(append(head(al_at(p, 1)), cons(tail(al_at(p, 1)), rest)), env)
        elif al_eq(al_at(p, 0), sym("vec")):
            return xac_wu_bind_pat_stk(append(al_at(p, 1), rest), env)
        else:
            return xac_wu_bind_pat_stk(rest, env)

# True when spanned `cond` test node `tst` is an unshadowed unconditional catch-all (`t`, `else`, or `otherwise`).
# local
def xac_wu_cond_catchall_p(tst: list[Any], env: XacStrset) -> bool:
    if (not (al_eq(al_at(tst, 0), sym("sym")) or al_eq(al_at(tst, 0), sym("bsym")))):
        return None
    else:
        nm = string_downcase(al_at(tst, 1))
        return (
            (al_equal(nm, "t") or (al_equal(nm, "else") or al_equal(nm, "otherwise"))) and
            al_bool((not (nm in env)))
        )

# True when any pattern in worklist `ps` (expanding `(or ...)` iteratively) is an unconditional catch-all.
# local
def xac_wu_any_catchall_p(ps: list[list[Any]], dvars: XacStrset, unqual: bool) -> bool:
    if (ps is None):
        return None
    else:
        pat = head(ps)
        rest = tail(ps)
        pk = al_at(pat, 0)
        if (al_eq(pk, sym("sym")) or al_eq(pk, sym("bsym"))):
            raw = al_at(pat, 1)
            low = string_downcase(raw)
            c0 = (al_at(raw, 0) if (al_len(raw) > 0) else 0)
            if (al_equal(low, "_") or al_equal(low, "else")):
                return True
            elif (al_equal(low, "nil") or al_equal(low, "t") or al_equal(low, ".")):
                return xac_wu_any_catchall_p(rest, dvars, unqual)
            elif (al_truthy(xac_starts_with_p(low, ":")) or (string_find(raw, "/", 0) >= 0)):
                return xac_wu_any_catchall_p(rest, dvars, unqual)
            elif (low in dvars):
                return xac_wu_any_catchall_p(rest, dvars, unqual)
            elif ((c0 >= 65) and (c0 <= 90)):
                return xac_wu_any_catchall_p(rest, dvars, unqual)
            elif al_truthy(unqual):
                return xac_wu_any_catchall_p(rest, dvars, unqual)
            else:
                return True
        elif (al_eq(pk, sym("list")) and al_equal(xac_wu_head(pat), "or")):
            return xac_wu_any_catchall_p(append(tail(al_at(pat, 1)), rest), dvars, unqual)
        else:
            return xac_wu_any_catchall_p(rest, dvars, unqual)

# True when a spanned `match` pattern is an unconditional catch-all (`_`, `else`, safe bare variable, or `or` with one).
# local
def xac_wu_match_catchall_p(pat: list[Any], dvars: XacStrset, unqual: bool) -> bool:
    return xac_wu_any_catchall_p([pat], dvars, unqual)

# Push `(vec node env qq)` frames for reversed spanned nodes `rxs` onto `stk`.
# local
def xac_wu_push_nodes_rev(rxs: list[list[Any]], env: XacStrset, qq: int, stk: list[list[Any]]) -> list[list[Any]]:
    if (rxs is None):
        return stk
    else:
        return xac_wu_push_nodes_rev(tail(rxs), env, qq, cons([head(rxs), env, qq], stk))

# Push `(vec node env qq)` frames for spanned nodes `xs` onto `stk` preserving source order.
# local
def xac_wu_push_nodes(xs: list[list[Any]], env: XacStrset, qq: int, stk: list[list[Any]]) -> list[list[Any]]:
    return xac_wu_push_nodes_rev(reverse(xs), env, qq, stk)

# Check `cond` clauses for arms after an unconditional catch-all, pushing reachable arms onto `stk`.
# local
def xac_wu_check_cond(cls: list[list[Any]], seen: bool, src: str, env: XacStrset, stk: list[list[Any]], ws: list[list[Any]]) -> list[Any]:
    if (cls is None):
        return [stk, ws]
    else:
        cl = head(cls)
        if al_truthy(seen):
            w = [
                "unreachable",
                xac_wu_snippet(src, cl),
                "unreachable cond arm after unconditional catch-all",
                al_at(cl, 2),
                al_at(cl, 3)
            ]
            return xac_wu_check_cond(tail(cls), True, src, env, stk, cons(w, ws))
        elif (al_eq(al_at(cl, 0), sym("list")) and pairp(al_at(cl, 1))):
            elems = al_at(cl, 1)
            tst = head(elems)
            ca = xac_wu_cond_catchall_p(tst, env)
            stk2 = xac_wu_push_nodes(elems, env, 0, stk)
            return xac_wu_check_cond(tail(cls), ca, src, env, stk2, ws)
        else:
            return xac_wu_check_cond(tail(cls), None, src, env, stk, ws)

# Check `match` clauses for arms after an unguarded catch-all, pushing reachable guards/bodies onto `stk`.
# local
def xac_wu_check_match(cls: list[list[Any]], seen: bool, src: str, env: XacStrset, dvars: XacStrset, unqual: bool, stk: list[list[Any]], ws: list[list[Any]]) -> list[Any]:
    if (cls is None):
        return [stk, ws]
    else:
        cl = head(cls)
        if al_truthy(seen):
            w = [
                "unreachable",
                xac_wu_snippet(src, cl),
                "unreachable match arm after unguarded catch-all pattern",
                al_at(cl, 2),
                al_at(cl, 3)
            ]
            return xac_wu_check_match(tail(cls), True, src, env, dvars, unqual, stk, cons(w, ws))
        elif (al_eq(al_at(cl, 0), sym("list")) and pairp(al_at(cl, 1))):
            elems = al_at(cl, 1)
            pat = head(elems)
            crest = tail(elems)
            guarded = (pairp(crest) and al_equal(xac_wu_sym_low(head(crest)), ":when"))
            env2 = (env if al_equal(xac_wu_sym_low(pat), "else") else xac_wu_bind_pat_stk([pat], env))
            body_nodes = (tail(crest) if al_truthy(guarded) else crest)
            stk2 = xac_wu_push_nodes(body_nodes, env2, 0, stk)
            ca = (xac_wu_match_catchall_p(pat, dvars, unqual) if (not al_truthy(guarded)) else None)
            return xac_wu_check_match(tail(cls), ca, src, env, dvars, unqual, stk2, ws)
        else:
            return xac_wu_check_match(tail(cls), None, src, env, dvars, unqual, stk, ws)

# Check `(if test then [else])` for constant `nil`/`t` conditions with dead branches.
# local
def xac_wu_check_if(args: list[list[Any]], src: str, env: XacStrset, stk: list[list[Any]], ws: list[list[Any]]) -> list[Any]:
    if ((args is None) or (tail(args) is None)):
        return [xac_wu_push_nodes(args, env, 0, stk), ws]
    else:
        tst = head(args)
        thn = nth(1, args)
        has_els = pairp(tail(tail(args)))
        els = (nth(2, args) if al_truthy(has_els) else None)
        tlow = xac_wu_sym_low(tst)
        if (al_eq(al_at(tst, 0), sym("sym")) and al_equal(tlow, "nil") and (not ("nil" in env))):
            w = [
                "unreachable",
                xac_wu_snippet(src, thn),
                "dead then-branch in constant (if nil ...)",
                al_at(thn, 2),
                al_at(thn, 3)
            ]
            return [(cons([els, env, 0], stk) if al_truthy(has_els) else stk), cons(w, ws)]
        elif ((al_eq(al_at(tst, 0), sym("sym")) or al_eq(al_at(tst, 0), sym("bsym"))) and
            al_equal(tlow, "t") and
            (not ("t" in env))):
            stk2 = cons([thn, env, 0], stk)
            if al_truthy(has_els):
                return [
                    stk2,
                    cons(
                        [
                            "unreachable",
                            xac_wu_snippet(src, els),
                            "dead else-branch in constant (if t ...)",
                            al_at(els, 2),
                            al_at(els, 3)
                        ],
                        ws
                    )
                ]
            else:
                return [stk2, ws]
        else:
            return [xac_wu_push_nodes(args, env, 0, stk), ws]

# Push `let` binding init expressions and body onto `stk` with bound names added to `benv`.
# local
def xac_wu_push_let(bnds: list[list[Any]], body: list[list[Any]], env: XacStrset, benv: XacStrset, stk: list[list[Any]]) -> list[list[Any]]:
    if (bnds is None):
        return xac_wu_push_nodes(body, benv, 0, stk)
    else:
        b = head(bnds)
        if (al_eq(al_at(b, 0), sym("list")) and pairp(al_at(b, 1)) and pairp(tail(al_at(b, 1)))):
            nm = xac_wu_binder_name(head(al_at(b, 1)))
            benv2 = (benv if (al_equal(nm, "") or al_equal(nm, "_")) else map_put(benv, nm, True))
            return xac_wu_push_let(tail(bnds), body, env, benv2, cons([nth(1, al_at(b, 1)), env, 0], stk))
        else:
            return xac_wu_push_let(tail(bnds), body, env, benv, stk)

# Push `let*` (or `let-some`/`let-result`) binding init expressions sequentially and body onto `stk`.
# local
def xac_wu_push_letstar(bnds: list[list[Any]], body: list[list[Any]], env: XacStrset, stk: list[list[Any]]) -> list[list[Any]]:
    if (bnds is None):
        return xac_wu_push_nodes(body, env, 0, stk)
    else:
        b = head(bnds)
        if (al_eq(al_at(b, 0), sym("list")) and pairp(al_at(b, 1)) and pairp(tail(al_at(b, 1)))):
            nm = xac_wu_binder_name(head(al_at(b, 1)))
            env2 = (env if (al_equal(nm, "") or al_equal(nm, "_")) else map_put(env, nm, True))
            return xac_wu_push_letstar(tail(bnds), body, env2, cons([nth(1, al_at(b, 1)), env, 0], stk))
        else:
            return xac_wu_push_letstar(tail(bnds), body, env, stk)

# Push executable bodies of `(case scrut ((d1 ...) body...) (else body...))` without walking datum lists.
# local
def xac_wu_push_case(cls: list[list[Any]], env: XacStrset, stk: list[list[Any]]) -> list[list[Any]]:
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        if (al_eq(al_at(cl, 0), sym("list")) and pairp(al_at(cl, 1))):
            return xac_wu_push_case(tail(cls), env, xac_wu_push_nodes(tail(al_at(cl, 1)), env, 0, stk))
        else:
            return xac_wu_push_case(tail(cls), env, stk)

# Dispatch one live (`qq == 0`) spanned `'list` node for unreachable-branch analysis.
# local
def xac_wu_step_list(nd: list[Any], src: str, env: XacStrset, info: list[Any], rest: list[list[Any]], ws: list[list[Any]]) -> list[Any]:
    elems = al_at(nd, 1)
    h = (xac_wu_sym_low(head(elems)) if pairp(elems) else "")
    args = (tail(elems) if pairp(elems) else None)
    dvars = al_at(info, 0)
    unqual = al_at(info, 1)
    macs = al_at(info, 2)
    if (al_equal(h, "quote") or
        al_equal(h, "type") or
        al_equal(h, "struct") or
        al_equal(h, "defstruct") or
        al_equal(h, "data") or
        al_equal(h, "newtype") or
        al_equal(h, "import") or
        al_equal(h, "export") or
        al_equal(h, "trait") or
        al_equal(h, "extern-c") or
        al_equal(h, "export-c") or
        (h in macs)):
        return [rest, ws]
    elif al_equal(h, "quasiquote"):
        return [xac_wu_push_nodes(args, env, 1, rest), ws]
    elif (al_equal(h, "case") and pairp(args)):
        return [xac_wu_push_case(tail(args), env, cons([head(args), env, 0], rest)), ws]
    elif al_equal(h, "cond"):
        return xac_wu_check_cond(args, None, src, env, rest, ws)
    elif (al_equal(h, "match") and pairp(args)):
        return xac_wu_check_match(tail(args), None, src, env, dvars, unqual, cons([head(args), env, 0], rest), ws)
    elif al_equal(h, "if"):
        return xac_wu_check_if(args, src, env, rest, ws)
    elif (al_equal(h, "module") and pairp(args)):
        return [xac_wu_push_nodes(tail(args), env, 0, rest), ws]
    elif (al_equal(h, "impl") and pairp(args)):
        return [xac_wu_push_nodes(tail(args), env, 0, rest), ws]
    elif ((al_equal(h, "def") or
            al_equal(h, "def-") or
            al_equal(h, "defun") or
            al_equal(h, "defun-local") or
            al_equal(h, "defmacro")) and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(al_at(nth(1, args), 0), sym("list"))):
        env2 = xac_wu_bind_params(al_at(nth(1, args), 1), {})
        body = xac_wu_skip_ret_eff(tail(tail(args)))
        return [xac_wu_push_nodes(body, env2, 0, rest), ws]
    elif (al_equal(h, "lambda") and pairp(args) and al_eq(al_at(head(args), 0), sym("list"))):
        env2 = xac_wu_bind_params(al_at(head(args), 1), env)
        body = xac_wu_skip_ret_eff(tail(args))
        return [xac_wu_push_nodes(body, env2, 0, rest), ws]
    elif (al_equal(h, "let") and pairp(args)):
        named = (
            (al_eq(al_at(head(args), 0), sym("sym")) or al_eq(al_at(head(args), 0), sym("bsym"))) and
            (pairp(tail(args)) and al_eq(al_at(nth(1, args), 0), sym("list")))
        )
        bnds_nd = (nth(1, args) if al_truthy(named) else head(args))
        body = (tail(tail(args)) if al_truthy(named) else tail(args))
        benv0 = (map_put(env, xac_wu_sym_low(head(args)), True) if al_truthy(named) else env)
        if al_eq(al_at(bnds_nd, 0), sym("list")):
            return [xac_wu_push_let(al_at(bnds_nd, 1), body, env, benv0, rest), ws]
        else:
            return [xac_wu_push_nodes(args, env, 0, rest), ws]
    elif ((al_equal(h, "let*") or al_equal(h, "and-let*")) and
        pairp(args) and
        al_eq(al_at(head(args), 0), sym("list"))):
        return [xac_wu_push_letstar(al_at(head(args), 1), tail(args), env, rest), ws]
    elif ((al_equal(h, "let-some") or al_equal(h, "let-result")) and
        pairp(args) and
        al_eq(al_at(head(args), 0), sym("list"))):
        a0 = al_at(head(args), 1)
        has_ctors = (
            pairp(a0) and
            (
                al_bool((not al_eq(al_at(head(a0), 0), sym("list")))) and
                (pairp(tail(args)) and al_eq(al_at(nth(1, args), 0), sym("list")))
            )
        )
        bnds = (al_at(nth(1, args), 1) if al_truthy(has_ctors) else a0)
        body = (tail(tail(args)) if al_truthy(has_ctors) else tail(args))
        return [xac_wu_push_letstar(bnds, body, env, rest), ws]
    elif ((al_equal(h, "if-some") or al_equal(h, "if-let") or al_equal(h, "when-let")) and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(al_at(head(args), 0), sym("list")) and
        pairp(al_at(head(args), 1)) and
        pairp(tail(al_at(head(args), 1)))):
        spec = al_at(head(args), 1)
        nm = xac_wu_binder_name(head(spec))
        env2 = (env if (al_equal(nm, "") or al_equal(nm, "_")) else map_put(env, nm, True))
        s1 = (cons([nth(2, args), env, 0], rest) if pairp(tail(tail(args))) else rest)
        return [cons([nth(1, spec), env, 0], cons([nth(1, args), env2, 0], s1)), ws]
    elif ((al_equal(h, "dolist") or al_equal(h, "dotimes")) and
        pairp(args) and
        al_eq(al_at(head(args), 0), sym("list")) and
        pairp(al_at(head(args), 1)) and
        pairp(tail(al_at(head(args), 1)))):
        spec = al_at(head(args), 1)
        nm = xac_wu_binder_name(head(spec))
        env2 = (env if (al_equal(nm, "") or al_equal(nm, "_")) else map_put(env, nm, True))
        return [cons([nth(1, spec), env, 0], xac_wu_push_nodes(tail(args), env2, 0, rest)), ws]
    elif ((al_equal(h, "bind") or al_equal(h, "mv-let")) and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(al_at(head(args), 0), sym("list"))):
        env2 = xac_wu_bind_params(al_at(head(args), 1), env)
        return [cons([nth(1, args), env, 0], xac_wu_push_nodes(tail(tail(args)), env2, 0, rest)), ws]
    else:
        return [xac_wu_push_nodes(elems, env, 0, rest), ws]

# Explicit-stack walker collecting located unreachable warnings across spanned AST nodes.
# local
def xac_wu_walk(stk: list[list[Any]], src: str, info: list[Any], ws: list[list[Any]]) -> list[list[Any]]:
    if (stk is None):
        return reverse(ws)
    else:
        fr = head(stk)
        nd = al_at(fr, 0)
        env = al_at(fr, 1)
        qq = al_at(fr, 2)
        rest = tail(stk)
        k = al_at(nd, 0)
        if (al_eq(k, sym("sym")) or
            al_eq(k, sym("bsym")) or
            al_eq(k, sym("str")) or
            al_eq(k, sym("num")) or
            al_eq(k, sym("quote"))):
            return xac_wu_walk(rest, src, info, ws)
        elif al_eq(k, sym("vec")):
            if (qq > 0):
                return xac_wu_walk(xac_wu_push_nodes(al_at(nd, 1), env, qq, rest), src, info, ws)
            else:
                return xac_wu_walk(rest, src, info, ws)
        elif al_eq(k, sym("dlist")):
            if (qq > 0):
                return xac_wu_walk(xac_wu_push_nodes(head(al_at(nd, 1)), env, qq, cons([tail(al_at(nd, 1)), env, qq], rest)), src, info, ws)
            else:
                return xac_wu_walk(rest, src, info, ws)
        elif al_eq(k, sym("qq")):
            return xac_wu_walk(cons([al_at(nd, 1), env, al_wrap((qq + 1))], rest), src, info, ws)
        elif (al_eq(k, sym("unq")) or al_eq(k, sym("unqs"))):
            if (qq > 0):
                return xac_wu_walk(cons([al_at(nd, 1), env, al_wrap((qq - 1))], rest), src, info, ws)
            else:
                return xac_wu_walk(rest, src, info, ws)
        elif (qq > 0):
            h = xac_wu_head(nd)
            if al_equal(h, "quasiquote"):
                return xac_wu_walk(xac_wu_push_nodes(tail(al_at(nd, 1)), env, al_wrap((qq + 1)), rest), src, info, ws)
            elif (al_equal(h, "unquote") or al_equal(h, "unquote-splicing")):
                return xac_wu_walk(xac_wu_push_nodes(tail(al_at(nd, 1)), env, al_wrap((qq - 1)), rest), src, info, ws)
            else:
                return xac_wu_walk(xac_wu_push_nodes(al_at(nd, 1), env, qq, rest), src, info, ws)
        else:
            r = xac_wu_step_list(nd, src, env, info, rest, ws)
            return xac_wu_walk(al_at(r, 0), src, info, al_at(r, 1))

# Run `--warn=unreachable` analysis directly on user source `src` with fail-closed `xa-std-parse-lisp` parity checking.
# !caps: !try
def xac_warn_analyze_unreachable(src: str) -> list[list[Any]]:
    pr = xa_try((lambda : xa_std_parse_lisp(src)))
    if (not al_eq(al_at(pr, 0), sym("ok"))):
        return None
    else:
        rtops = al_at(pr, 1)
        stops = xac_wu_parse_loop(src, 0, al_len(src), 1, 0, None, None)
        verified = (
            None
            if ((stops is None) or (not al_num_eq(al_len(stops), al_len(rtops))))
            else xac_wu_filter_parity(stops, rtops, None)
        )
        if (verified is None):
            return None
        else:
            info = xac_wu_collect_top_info(stops, {}, None, {})
            return xac_wu_walk(xac_wu_push_nodes(verified, {}, 0, None), src, info, None)

# Extract declared lowercased field type names (`""` when untyped or non-atomic) from variant field specs `fs`.
# local
def xac_wne_field_types(fs: list[list[Any]], acc: list[str]) -> list[str]:
    if (fs is None):
        return reverse(acc)
    else:
        f = head(fs)
        ft = (
            xac_wu_sym_low(nth(1, al_at(f, 1)))
            if (al_eq(al_at(f, 0), sym("list")) and pairp(al_at(f, 1)) and pairp(tail(al_at(f, 1))))
            else ""
        )
        return xac_wne_field_types(tail(fs), cons(ft, acc))

# Extract constructor descriptors `(vec low-name orig-name arity ftypes)` from `(data TypeName (Ctor ...) ...)`,
# skipping `:keyword` option pairs (e.g. `:derive (...)`).
# local
def xac_wne_data_ctors(vs: list[list[Any]], acc: list[list[Any]]) -> list[list[Any]]:
    if (vs is None):
        return reverse(acc)
    else:
        v = head(vs)
        k = al_at(v, 0)
        if ((al_eq(k, sym("sym")) or al_eq(k, sym("bsym"))) and
            (al_len(al_at(v, 1)) > 0) and
            al_num_eq(al_at(al_at(v, 1), 0), 58)):
            return xac_wne_data_ctors((tail(tail(vs)) if pairp(tail(vs)) else None), acc)
        elif (al_eq(k, sym("list")) and
            pairp(al_at(v, 1)) and
            (al_eq(al_at(head(al_at(v, 1)), 0), sym("sym")) or
                al_eq(al_at(head(al_at(v, 1)), 0), sym("bsym"))) and
            (al_len(al_at(head(al_at(v, 1)), 1)) > 0) and
            al_num_eq(al_at(al_at(head(al_at(v, 1)), 1), 0), 58)):
            return xac_wne_data_ctors(tail(vs), acc)
        elif (al_eq(k, sym("sym")) or al_eq(k, sym("bsym"))):
            orig = al_at(v, 1)
            return xac_wne_data_ctors(tail(vs), (cons([string_downcase(orig), orig, 0, None], acc) if (al_len(orig) > 0) else acc))
        elif (al_eq(k, sym("list")) and
            pairp(al_at(v, 1)) and
            (al_eq(al_at(head(al_at(v, 1)), 0), sym("sym")) or
                al_eq(al_at(head(al_at(v, 1)), 0), sym("bsym")))):
            elems = al_at(v, 1)
            orig = al_at(head(elems), 1)
            ar = al_len(tail(elems))
            fts = xac_wne_field_types(tail(elems), None)
            return xac_wne_data_ctors(tail(vs), (cons([string_downcase(orig), orig, ar, fts], acc) if (al_len(orig) > 0) else acc))
        else:
            return xac_wne_data_ctors(tail(vs), acc)

# Register lowercased constructor names from `ctors` for `tlow` into `ctor-adt` (marking collisions as `""`).
# local
def xac_wne_reg_ctors(ctors: list[list[Any]], tlow: str, m: dict[Any, Any]) -> dict[Any, Any]:
    if (ctors is None):
        return m
    else:
        c = al_at(head(ctors), 0)
        prev = m.get(c)
        val = (tlow if (prev is None) else (tlow if al_equal(prev, tlow) else ""))
        return xac_wne_reg_ctors(tail(ctors), tlow, map_put(m, c, val))

# Explicit-stack collector over top-level and `(module ...)` forms building `(cons adt-m c2a)` in O(1) call stack.
# local
def xac_wne_collect_adts_stk(forms: list[list[Any]], stk: list[list[list[Any]]], adt_m: dict[Any, Any], c2a: dict[Any, Any]) -> tuple[dict[Any, Any], dict[Any, Any]]:
    if (forms is None):
        if (stk is None):
            return cons(adt_m, c2a)
        else:
            return xac_wne_collect_adts_stk(head(stk), tail(stk), adt_m, c2a)
    else:
        nd = head(forms)
        rem = tail(forms)
        h = xac_wu_head(nd)
        if (al_equal(h, "module") and al_eq(al_at(nd, 0), sym("list")) and pairp(tail(al_at(nd, 1)))):
            return xac_wne_collect_adts_stk(tail(tail(al_at(nd, 1))), (stk if (rem is None) else cons(rem, stk)), adt_m, c2a)
        elif (al_equal(h, "data") and
            al_eq(al_at(nd, 0), sym("list")) and
            pairp(tail(al_at(nd, 1))) and
            pairp(tail(tail(al_at(nd, 1))))):
            tn_nd = nth(1, al_at(nd, 1))
            orig = (al_at(tn_nd, 1) if (al_eq(al_at(tn_nd, 0), sym("sym")) or al_eq(al_at(tn_nd, 0), sym("bsym"))) else (al_at(head(al_at(tn_nd, 1)), 1) if (al_eq(al_at(tn_nd, 0), sym("list")) and
                pairp(al_at(tn_nd, 1)) and
                (al_eq(al_at(head(al_at(tn_nd, 1)), 0), sym("sym")) or
                    al_eq(al_at(head(al_at(tn_nd, 1)), 0), sym("bsym")))) else ""))
            tlow = string_downcase(orig)
            ctors = xac_wne_data_ctors(tail(tail(al_at(nd, 1))), None)
            if ((al_len(tlow) > 0) and pairp(ctors)):
                dup = al_bool((tlow in adt_m))
                return xac_wne_collect_adts_stk(rem, stk, map_put(adt_m, tlow, (None if al_truthy(dup) else [orig, ctors])), xac_wne_reg_ctors(ctors, ("" if al_truthy(dup) else tlow), c2a))
            else:
                return xac_wne_collect_adts_stk(rem, stk, adt_m, c2a)
        else:
            return xac_wne_collect_adts_stk(rem, stk, adt_m, c2a)

# Collect `(cons adt-m c2a)` from top-level `(data ...)` forms (descending into `(module ...)` bodies);
# `adt-m` maps lowercased type name -> `(vec orig-tname ctors)` (or `nil` on cross-module duplicate).
# local
def xac_wne_collect_adts(forms: list[list[Any]], adt_m: dict[Any, Any], c2a: dict[Any, Any]) -> tuple[dict[Any, Any], dict[Any, Any]]:
    return xac_wne_collect_adts_stk(forms, None, adt_m, c2a)

# True when match arm `elems` carries a `:when` guard keyword (case-insensitive) at position 1.
# local
def xac_wne_guarded_p(elems: list[list[Any]]) -> bool:
    return (pairp(tail(elems)) and al_equal(xac_wu_sym_low(nth(1, elems)), ":when"))

# True when spanned pattern `pat` is an irrefutable wildcard or variable binder (not a literal, keyword, bool, or ADT ctor).
# local
def xac_wne_irrefut_p(pat: list[Any], c2a: dict[Any, Any]) -> bool:
    pk = al_at(pat, 0)
    if (not (al_eq(pk, sym("sym")) or al_eq(pk, sym("bsym")))):
        return None
    else:
        nm = string_downcase(al_at(pat, 1))
        if (al_equal(nm, "_") or al_equal(nm, "else") or al_equal(nm, "otherwise")):
            return True
        elif (not (c2a.get(nm) is None)):
            return None
        elif (al_equal(nm, "nil") or
            al_equal(nm, "t") or
            al_equal(nm, "true") or
            al_equal(nm, "false") or
            ((al_len(nm) > 0) and al_num_eq(al_at(nm, 0), 58))):
            return None
        else:
            return True

# True when every subpattern in `ps` is irrefutable.
# local
def xac_wne_all_irrefut_p(ps: list[list[Any]], c2a: dict[Any, Any]) -> bool:
    if (ps is None):
        return True
    elif al_truthy(xac_wne_irrefut_p(head(ps), c2a)):
        return xac_wne_all_irrefut_p(tail(ps), c2a)
    else:
        return None

# Prepend a field-pattern row `row` onto constructor `cn`'s row list in `rows-m`.
# local
def xac_wne_add_row(rows_m: dict[Any, Any], cn: str, row: list[list[Any]]) -> dict[Any, Any]:
    return map_put(rows_m, cn, cons(row, al_map_get_or(rows_m, cn, None)))

# Fold pattern worklist `pats` (expanding `(or ...)` case-insensitively) into `(vec wild refs seen rows-m)`.
# When `guarded` is true, only `refs` is updated so guarded arms identify the ADT without claiming coverage.
# local
def xac_wne_scan_pats(pats: list[list[Any]], c2a: dict[Any, Any], guarded: bool, wild: bool, refs: dict[Any, Any], seen: dict[Any, Any], rows_m: dict[Any, Any]) -> list[Any]:
    if ((pats is None) or ((not al_truthy(guarded)) and al_truthy(wild))):
        return [wild, refs, seen, rows_m]
    else:
        pat = head(pats)
        pk = al_at(pat, 0)
        if (al_eq(pk, sym("sym")) or al_eq(pk, sym("bsym"))):
            nm = string_downcase(al_at(pat, 1))
            if (al_equal(nm, "_") or al_equal(nm, "else") or al_equal(nm, "otherwise")):
                return xac_wne_scan_pats(tail(pats), c2a, guarded, (wild if al_truthy(guarded) else True), refs, seen, rows_m)
            elif (not (c2a.get(nm) is None)):
                return xac_wne_scan_pats(tail(pats), c2a, guarded, wild, map_put(refs, nm, True), (seen if al_truthy(guarded) else map_put(seen, nm, True)), rows_m)
            elif (al_equal(nm, "nil") or
                al_equal(nm, "t") or
                al_equal(nm, "true") or
                al_equal(nm, "false") or
                ((al_len(nm) > 0) and al_num_eq(al_at(nm, 0), 58))):
                return xac_wne_scan_pats(tail(pats), c2a, guarded, wild, refs, seen, rows_m)
            else:
                return xac_wne_scan_pats(tail(pats), c2a, guarded, (wild if al_truthy(guarded) else True), refs, seen, rows_m)
        elif (al_eq(pk, sym("list")) and
            pairp(al_at(pat, 1)) and
            (al_eq(al_at(head(al_at(pat, 1)), 0), sym("sym")) or
                al_eq(al_at(head(al_at(pat, 1)), 0), sym("bsym")))):
            elems = al_at(pat, 1)
            cn = string_downcase(al_at(head(elems), 1))
            fargs = tail(elems)
            if al_equal(cn, "or"):
                return xac_wne_scan_pats(append(fargs, tail(pats)), c2a, guarded, wild, refs, seen, rows_m)
            elif (not (c2a.get(cn) is None)):
                refs1 = map_put(refs, cn, True)
                irref = (xac_wne_all_irrefut_p(fargs, c2a) if (not al_truthy(guarded)) else None)
                seen1 = (map_put(seen, cn, True) if al_truthy(irref) else seen)
                rows1 = (rows_m if (al_truthy(guarded) or al_truthy(irref)) else xac_wne_add_row(rows_m, cn, fargs))
                return xac_wne_scan_pats(tail(pats), c2a, guarded, wild, refs1, seen1, rows1)
            else:
                return xac_wne_scan_pats(tail(pats), c2a, guarded, wild, refs, seen, rows_m)
        else:
            return xac_wne_scan_pats(tail(pats), c2a, guarded, wild, refs, seen, rows_m)

# True when spanned top-level arm pattern `pat` is bare `t` (an ADT match catch-all wildcard in Alien).
# local
def xac_wne_top_t_p(pat: list[Any]) -> bool:
    return (
        (al_eq(al_at(pat, 0), sym("sym")) or al_eq(al_at(pat, 0), sym("bsym"))) and
        al_equal(string_downcase(al_at(pat, 1)), "t")
    )

# Scan match arms `(pat [:when g] body...)` returning `(vec has-catchall refs seen rows-m)`.
# local
def xac_wne_scan_arms(arms: list[list[Any]], c2a: dict[Any, Any], wild: bool, refs: dict[Any, Any], seen: dict[Any, Any], rows_m: dict[Any, Any]) -> list[Any]:
    if ((arms is None) or al_truthy(wild)):
        return [wild, refs, seen, rows_m]
    else:
        arm = head(arms)
        if ((not al_eq(al_at(arm, 0), sym("list"))) or (al_at(arm, 1) is None)):
            return xac_wne_scan_arms(tail(arms), c2a, wild, refs, seen, rows_m)
        else:
            elems = al_at(arm, 1)
            guarded = xac_wne_guarded_p(elems)
            pat0 = head(elems)
            if ((not al_truthy(guarded)) and al_truthy(xac_wne_top_t_p(pat0))):
                return [True, refs, seen, rows_m]
            else:
                st = xac_wne_scan_pats([pat0], c2a, guarded, wild, refs, seen, rows_m)
                return xac_wne_scan_arms(tail(arms), c2a, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3))

# Return element at 0-based index `idx` of pattern row `row`, or nil.
# local
def xac_wne_row_at(row: list[list[Any]], idx: int) -> Any:
    if (row is None):
        return None
    elif al_num_eq(idx, 0):
        return head(row)
    else:
        return xac_wne_row_at(tail(row), al_wrap((idx - 1)))

# Find the first column index in `row` holding a refutable pattern, or -1 if all irrefutable.
# local
def xac_wne_row_refut_col(row: list[list[Any]], c2a: dict[Any, Any], idx: int) -> int:
    if (row is None):
        return -1
    elif (not al_truthy(xac_wne_irrefut_p(head(row), c2a))):
        return idx
    else:
        return xac_wne_row_refut_col(tail(row), c2a, al_wrap((idx + 1)))

# True when any row in `rows` has all irrefutable patterns.
# local
def xac_wne_any_wild_row_p(rows: list[list[list[Any]]], c2a: dict[Any, Any]) -> bool:
    if (rows is None):
        return None
    elif al_truthy(xac_wne_all_irrefut_p(head(rows), c2a)):
        return True
    else:
        return xac_wne_any_wild_row_p(tail(rows), c2a)

# Find the smallest column index across `rows` holding a refutable pattern, or -1.
# local
def xac_wne_first_refut_col(rows: list[list[list[Any]]], c2a: dict[Any, Any], best: int) -> int:
    if (rows is None):
        return best
    else:
        c = xac_wne_row_refut_col(head(rows), c2a, 0)
        return xac_wne_first_refut_col(tail(rows), c2a, (c if ((c >= 0) and ((best < 0) or (c < best))) else best))

# Inspect pattern `p` (expanding `(or ...)`) to update `(vec adt-name has-bool has-other)` for column classification.
# local
def xac_wne_pat_col_info(ps: list[list[Any]], c2a: dict[Any, Any], adt: str, hbool: bool, hoth: bool) -> list[Any]:
    if ((ps is None) or al_truthy(hoth)):
        return [adt, hbool, hoth]
    else:
        p = head(ps)
        pk = al_at(p, 0)
        if al_truthy(xac_wne_irrefut_p(p, c2a)):
            return xac_wne_pat_col_info(tail(ps), c2a, adt, hbool, hoth)
        elif (al_eq(pk, sym("sym")) or al_eq(pk, sym("bsym"))):
            nm = string_downcase(al_at(p, 1))
            if (al_equal(nm, "t") or al_equal(nm, "true") or al_equal(nm, "nil") or al_equal(nm, "false")):
                return xac_wne_pat_col_info(tail(ps), c2a, adt, True, hoth)
            elif (not (c2a.get(nm) is None)):
                tn = al_map_get_or(c2a, nm, "")
                if (al_equal(tn, "") or ((not al_equal(adt, "")) and (not al_equal(adt, tn)))):
                    return ["", hbool, True]
                else:
                    return xac_wne_pat_col_info(tail(ps), c2a, tn, hbool, hoth)
            else:
                return ["", hbool, True]
        elif (al_eq(pk, sym("list")) and
            pairp(al_at(p, 1)) and
            (al_eq(al_at(head(al_at(p, 1)), 0), sym("sym")) or
                al_eq(al_at(head(al_at(p, 1)), 0), sym("bsym")))):
            cn = string_downcase(al_at(head(al_at(p, 1)), 1))
            if al_equal(cn, "or"):
                return xac_wne_pat_col_info(append(tail(al_at(p, 1)), tail(ps)), c2a, adt, hbool, hoth)
            elif (not (c2a.get(cn) is None)):
                tn = al_map_get_or(c2a, cn, "")
                if (al_equal(tn, "") or ((not al_equal(adt, "")) and (not al_equal(adt, tn)))):
                    return ["", hbool, True]
                else:
                    return xac_wne_pat_col_info(tail(ps), c2a, tn, hbool, hoth)
            else:
                return ["", hbool, True]
        else:
            return ["", hbool, True]

# Classify column `col` across all `rows` as `(vec adt-name has-bool has-other)`.
# local
def xac_wne_col_info(rows: list[list[list[Any]]], col: int, c2a: dict[Any, Any], adt: str, hbool: bool, hoth: bool) -> list[Any]:
    if ((rows is None) or al_truthy(hoth)):
        return [adt, hbool, hoth]
    else:
        p = xac_wne_row_at(head(rows), col)
        if (p is None):
            return xac_wne_col_info(tail(rows), col, c2a, adt, hbool, hoth)
        else:
            st = xac_wne_pat_col_info([p], c2a, adt, hbool, hoth)
            return xac_wne_col_info(tail(rows), col, c2a, al_at(st, 0), al_at(st, 1), al_at(st, 2))

# Build `n` synthetic wildcard pattern nodes.
# local
def xac_wne_wild_n(n: int, acc: list[list[Any]]) -> list[list[Any]]:
    if (n <= 0):
        return acc
    else:
        return xac_wne_wild_n(al_wrap((n - 1)), cons([sym("sym"), "_", 0, 0, 0, 0], acc))

# Replace column `col` in `row` with replacement pattern list `rep`.
# local
def xac_wne_splice_col(row: list[list[Any]], col: int, rep: list[list[Any]], acc: list[list[Any]]) -> list[list[Any]]:
    if (row is None):
        return reverse(acc)
    elif al_num_eq(col, 0):
        return append(reverse(acc), append(rep, tail(row)))
    else:
        return xac_wne_splice_col(tail(row), al_wrap((col - 1)), rep, cons(head(row), acc))

# Collect subpattern lists matching constructor `(clow, arity)` from pattern worklist `ps` (expanding `(or ...)`),
# deduplicating 0-arity matches and returning `'overflow` if expansion exceeds `cap` to prevent exponential DoS.
# local
def xac_wne_match_ctor_pats(ps: list[list[Any]], clow: str, arity: int, c2a: dict[Any, Any], cap: int, cnt: int, acc: list[list[list[Any]]]) -> Any:
    if (cnt > cap):
        return sym("overflow")
    elif (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        pk = al_at(p, 0)
        if al_truthy(xac_wne_irrefut_p(p, c2a)):
            if (al_num_eq(arity, 0) and pairp(acc)):
                return xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, cnt, acc)
            else:
                return xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, al_wrap((cnt + 1)), cons(xac_wne_wild_n(arity, None), acc))
        elif (al_eq(pk, sym("sym")) or al_eq(pk, sym("bsym"))):
            nm = string_downcase(al_at(p, 1))
            if (al_equal(nm, clow) and al_num_eq(arity, 0)):
                if pairp(acc):
                    return xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, cnt, acc)
                else:
                    return xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, al_wrap((cnt + 1)), cons(None, acc))
            else:
                return xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, cnt, acc)
        elif (al_eq(pk, sym("list")) and
            pairp(al_at(p, 1)) and
            (al_eq(al_at(head(al_at(p, 1)), 0), sym("sym")) or
                al_eq(al_at(head(al_at(p, 1)), 0), sym("bsym")))):
            elems = al_at(p, 1)
            cn = string_downcase(al_at(head(elems), 1))
            fargs = tail(elems)
            if al_equal(cn, "or"):
                return xac_wne_match_ctor_pats(append(fargs, tail(ps)), clow, arity, c2a, cap, cnt, acc)
            elif (al_equal(cn, clow) and al_num_eq(al_len(fargs), arity)):
                if (al_num_eq(arity, 0) and pairp(acc)):
                    return xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, cnt, acc)
                else:
                    return xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, al_wrap((cnt + 1)), cons(fargs, acc))
            else:
                return xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, cnt, acc)
        else:
            return xac_wne_match_ctor_pats(tail(ps), clow, arity, c2a, cap, cnt, acc)

# Append spliced rows for each replacement subpattern list in `reps`, tracking row count against `cap`.
# local
def xac_wne_push_spliced(row: list[list[Any]], col: int, reps: list[list[list[Any]]], cap: int, cnt: int, acc: list[list[list[Any]]]) -> Any:
    if (cnt > cap):
        return sym("overflow")
    elif (reps is None):
        return cons(cnt, acc)
    else:
        return xac_wne_push_spliced(row, col, tail(reps), cap, al_wrap((cnt + 1)), cons(xac_wne_splice_col(row, col, head(reps), None), acc))

# Specialize pattern matrix `rows` on column `col` for ADT constructor `(clow, arity)`, returning `'overflow` past `cap` rows.
# local
def xac_wne_spec_ctor(rows: list[list[list[Any]]], col: int, clow: str, arity: int, c2a: dict[Any, Any], cap: int, cnt: int, acc: list[list[list[Any]]]) -> Any:
    if (cnt > cap):
        return sym("overflow")
    elif (rows is None):
        return reverse(acc)
    else:
        row = head(rows)
        p = xac_wne_row_at(row, col)
        reps = (None if (p is None) else xac_wne_match_ctor_pats([p], clow, arity, c2a, cap, 0, None))
        if al_eq(reps, sym("overflow")):
            return sym("overflow")
        else:
            pr = xac_wne_push_spliced(row, col, reps, cap, cnt, acc)
            if al_eq(pr, sym("overflow")):
                return sym("overflow")
            else:
                return xac_wne_spec_ctor(tail(rows), col, clow, arity, c2a, cap, head(pr), tail(pr))

# True when pattern worklist `ps` (expanding `(or ...)`) matches boolean value `want-t`.
# local
def xac_wne_match_bool_p(ps: list[list[Any]], want_t: bool, c2a: dict[Any, Any]) -> bool:
    if (ps is None):
        return None
    else:
        p = head(ps)
        pk = al_at(p, 0)
        if al_truthy(xac_wne_irrefut_p(p, c2a)):
            return True
        elif (al_eq(pk, sym("sym")) or al_eq(pk, sym("bsym"))):
            nm = string_downcase(al_at(p, 1))
            if al_truthy((
                (al_equal(nm, "t") or al_equal(nm, "true"))
                if al_truthy(want_t)
                else (al_equal(nm, "nil") or al_equal(nm, "false"))
            )):
                return True
            else:
                return xac_wne_match_bool_p(tail(ps), want_t, c2a)
        elif (al_eq(pk, sym("list")) and
            pairp(al_at(p, 1)) and
            al_equal(xac_wu_sym_low(head(al_at(p, 1))), "or")):
            return xac_wne_match_bool_p(append(tail(al_at(p, 1)), tail(ps)), want_t, c2a)
        else:
            return xac_wne_match_bool_p(tail(ps), want_t, c2a)

# Specialize pattern matrix `rows` on column `col` for boolean `want-t`, returning `'overflow` past `cap` rows.
# local
def xac_wne_spec_bool(rows: list[list[list[Any]]], col: int, want_t: bool, c2a: dict[Any, Any], cap: int, cnt: int, acc: list[list[list[Any]]]) -> Any:
    if (cnt > cap):
        return sym("overflow")
    elif (rows is None):
        return reverse(acc)
    else:
        row = head(rows)
        p = xac_wne_row_at(row, col)
        if ((not (p is None)) and al_truthy(xac_wne_match_bool_p([p], want_t, c2a))):
            return xac_wne_spec_bool(tail(rows), col, want_t, c2a, cap, al_wrap((cnt + 1)), cons(xac_wne_splice_col(row, col, None, None), acc))
        else:
            return xac_wne_spec_bool(tail(rows), col, want_t, c2a, cap, cnt, acc)

# Return string element at 0-based index `idx` of `xs`, or "".
# local
def xac_wne_str_at(xs: list[str], idx: int) -> str:
    if (xs is None):
        return ""
    elif al_num_eq(idx, 0):
        return head(xs)
    else:
        return xac_wne_str_at(tail(xs), al_wrap((idx - 1)))

# Replace column `col` in field-type list `fts` with replacement type list `rep`.
# local
def xac_wne_splice_fts(fts: list[str], col: int, rep: list[str], acc: list[str]) -> list[str]:
    if (fts is None):
        return reverse(acc)
    elif al_num_eq(col, 0):
        return append(reverse(acc), append(rep, tail(fts)))
    else:
        return xac_wne_splice_fts(tail(fts), al_wrap((col - 1)), rep, cons(head(fts), acc))

# Check whether all ADT constructors `ctors` are exhausted by `rows` at column `col`, threading work `fuel`.
# local
def xac_wne_ctors_exhaust_p(ctors: list[list[Any]], rows: list[list[list[Any]]], fts: list[str], col: int, adt_m: dict[Any, Any], c2a: dict[Any, Any], depth: int, fuel: int) -> tuple[bool, int]:
    if (ctors is None):
        return cons(True, fuel)
    elif (fuel <= 0):
        return cons(None, 0)
    else:
        cd = head(ctors)
        spec = xac_wne_spec_ctor(rows, col, al_at(cd, 0), al_at(cd, 2), c2a, 256, 0, None)
        if (al_eq(spec, sym("overflow")) or (not pairp(spec))):
            return cons(None, al_wrap((fuel - 1)))
        else:
            fts1 = xac_wne_splice_fts(fts, col, al_at(cd, 3), None)
            r1 = xac_wne_rows_exhaust_p(spec, fts1, adt_m, c2a, al_wrap((depth - 1)), al_wrap((fuel - 1)))
            if (not al_truthy(head(r1))):
                return r1
            else:
                return xac_wne_ctors_exhaust_p(tail(ctors), rows, fts, col, adt_m, c2a, depth, tail(r1))

# Bounded Maranget matrix exhaustiveness check over unguarded refutable field-pattern rows for one variant,
# returning `(cons exhausted-p rem-fuel)` capped at 256 rows/step and bounded total work `fuel`.
# local
def xac_wne_rows_exhaust_p(rows: list[list[list[Any]]], fts: list[str], adt_m: dict[Any, Any], c2a: dict[Any, Any], depth: int, fuel: int) -> tuple[bool, int]:
    if (rows is None):
        return cons(None, fuel)
    elif al_truthy(xac_wne_any_wild_row_p(rows, c2a)):
        return cons(True, fuel)
    elif ((depth <= 0) or (fuel <= 0)):
        return cons(None, 0)
    else:
        col = xac_wne_first_refut_col(rows, c2a, -1)
        if (col < 0):
            return cons(True, fuel)
        else:
            ci = xac_wne_col_info(rows, col, c2a, "", None, None)
            adt = al_at(ci, 0)
            hbool = al_at(ci, 1)
            hoth = al_at(ci, 2)
            ft = xac_wne_str_at(fts, col)
            if al_truthy(hoth):
                return cons(None, al_wrap((fuel - 1)))
            elif ((not al_equal(adt, "")) and (not al_truthy(hbool)) and al_equal(ft, adt)):
                rec = al_map_get_or(adt_m, adt, None)
                if (rec is None):
                    return cons(None, al_wrap((fuel - 1)))
                else:
                    return xac_wne_ctors_exhaust_p(al_at(rec, 1), rows, fts, col, adt_m, c2a, depth, al_wrap((fuel - 1)))
            elif (al_truthy(hbool) and al_equal(adt, "") and al_equal(ft, "bool")):
                fts1 = xac_wne_splice_fts(fts, col, None, None)
                st = xac_wne_spec_bool(rows, col, True, c2a, 256, 0, None)
                if al_eq(st, sym("overflow")):
                    return cons(None, 0)
                else:
                    r1 = xac_wne_rows_exhaust_p(st, fts1, adt_m, c2a, al_wrap((depth - 1)), al_wrap((fuel - 1)))
                    if (not al_truthy(head(r1))):
                        return r1
                    else:
                        sf = xac_wne_spec_bool(rows, col, None, c2a, 256, 0, None)
                        if al_eq(sf, sym("overflow")):
                            return cons(None, 0)
                        else:
                            return xac_wne_rows_exhaust_p(sf, fts1, adt_m, c2a, al_wrap((depth - 1)), tail(r1))
            else:
                return cons(None, al_wrap((fuel - 1)))

# Resolve referenced constructor keys to a single unambiguous lowercased ADT type name, or "".
# local
def xac_wne_match_adt(ks: list[str], c2a: dict[Any, Any], cur: str) -> str:
    if (ks is None):
        return cur
    else:
        tn = al_map_get_or(c2a, head(ks), "")
        if al_equal(tn, ""):
            return ""
        elif al_equal(cur, ""):
            return xac_wne_match_adt(tail(ks), c2a, tn)
        elif al_equal(cur, tn):
            return xac_wne_match_adt(tail(ks), c2a, cur)
        else:
            return ""

# Filter ADT constructor descriptors `ctors` keeping original names of variants not exhausted by `seen` or `rows-m`.
# local
def xac_wne_missing(ctors: list[list[Any]], seen: dict[Any, Any], rows_m: dict[Any, Any], adt_m: dict[Any, Any], c2a: dict[Any, Any], acc: list[str]) -> list[str]:
    if (ctors is None):
        return reverse(acc)
    else:
        cd = head(ctors)
        clow = al_at(cd, 0)
        orig = al_at(cd, 1)
        cov = (
            True
            if (not (seen.get(clow) is None))
            else (
                lambda rs:
                    (head(xac_wne_rows_exhaust_p(rs, al_at(cd, 3), adt_m, c2a, 8, 1024)) if pairp(rs) else None)
            )(al_map_get_or(rows_m, clow, None))
        )
        return xac_wne_missing(tail(ctors), seen, rows_m, adt_m, c2a, (acc if al_truthy(cov) else cons(orig, acc)))

# Push executable bodies of `(case scrut ((d1 ...) body...) ...)` onto the non-exhaustive walk stack without datum lists.
# local
def xac_wne_push_case(cls: list[list[Any]], stk: list[list[Any]]) -> list[list[Any]]:
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        if (al_eq(al_at(cl, 0), sym("list")) and pairp(al_at(cl, 1))):
            return xac_wne_push_case(tail(cls), append(tail(al_at(cl, 1)), stk))
        else:
            return xac_wne_push_case(tail(cls), stk)

# Walk spanned AST stack checking `(match ...)` forms for non-exhaustive ADT coverage (skipping quoted/decl/case datum bodies).
# local
def xac_wne_walk(stk: list[list[Any]], adt_m: dict[Any, Any], c2a: dict[Any, Any], ws: list[list[Any]]) -> list[list[Any]]:
    if (stk is None):
        return reverse(ws)
    else:
        nd = head(stk)
        rest = tail(stk)
        k = al_at(nd, 0)
        if (not al_eq(k, sym("list"))):
            return xac_wne_walk(rest, adt_m, c2a, ws)
        else:
            elems = al_at(nd, 1)
            h = xac_wu_head(nd)
            if (al_equal(h, "quote") or
                al_equal(h, "quasiquote") or
                al_equal(h, "defmacro") or
                al_equal(h, "type") or
                al_equal(h, "struct") or
                al_equal(h, "defstruct") or
                al_equal(h, "data") or
                al_equal(h, "newtype") or
                al_equal(h, "trait") or
                al_equal(h, "import") or
                al_equal(h, "export") or
                al_equal(h, "extern-c") or
                al_equal(h, "export-c")):
                return xac_wne_walk(rest, adt_m, c2a, ws)
            elif (al_equal(h, "case") and pairp(tail(elems))):
                return xac_wne_walk(cons(head(tail(elems)), xac_wne_push_case(tail(tail(elems)), rest)), adt_m, c2a, ws)
            else:
                ws1 = (
                    (
                        lambda sr:
                            (
                                lambda tlow:
                                    (
                                        lambda rec:
                                            (
                                                lambda miss:
                                                    (
                                                        cons(
                                                            [
                                                                "non-exhaustive",
                                                                al_at(rec, 0),
                                                                ("non-exhaustive match on " + al_at(rec, 0) + ": missing " + string_join(miss, ", ")),
                                                                al_at(nd, 2),
                                                                al_at(nd, 3)
                                                            ],
                                                            ws
                                                        )
                                                        if pairp(miss)
                                                        else ws
                                                    )
                                            )((
                                                    None
                                                    if (rec is None)
                                                    else xac_wne_missing(al_at(rec, 1), al_at(sr, 2), al_at(sr, 3), adt_m, c2a, None)
                                                ))
                                    )((None if al_equal(tlow, "") else al_map_get_or(adt_m, tlow, None)))
                            )(("" if al_truthy(al_at(sr, 0)) else xac_wne_match_adt(map_keys(al_at(sr, 1)), c2a, "")))
                    )(xac_wne_scan_arms(tail(tail(elems)), c2a, None, {}, {}, {}))
                    if (al_equal(h, "match") and pairp(tail(elems)) and pairp(tail(tail(elems))))
                    else ws
                )
                return xac_wne_walk(append(elems, rest), adt_m, c2a, ws1)

# Run `--warn=non-exhaustive` static ADT match exhaustiveness check on user source `src`.
# !caps: !try
def xac_warn_analyze_non_exhaustive(src: str) -> list[list[Any]]:
    pr = xa_try((lambda : xa_std_parse_lisp(src)))
    if (not al_eq(al_at(pr, 0), sym("ok"))):
        return None
    else:
        rtops = al_at(pr, 1)
        stops = xac_wu_parse_loop(src, 0, al_len(src), 1, 0, None, None)
        verified = (
            None
            if ((stops is None) or (not al_num_eq(al_len(stops), al_len(rtops))))
            else xac_wu_filter_parity(stops, rtops, None)
        )
        if (verified is None):
            return None
        else:
            adts = xac_wne_collect_adts(verified, {}, {})
            if al_num_eq(al_len(head(adts)), 0):
                return None
            else:
                return xac_wne_walk(verified, head(adts), tail(adts), None)

# Check parameter list `ps` of function `fname` for untyped or explicit `any` parameters (case-insensitive).
# local
def xac_wia_params(ps: list[list[Any]], fname: str, ws: list[list[Any]]) -> list[list[Any]]:
    if (ps is None):
        return ws
    else:
        p = head(ps)
        pk = al_at(p, 0)
        if (al_eq(pk, sym("sym")) or al_eq(pk, sym("bsym"))):
            nm = al_at(p, 1)
            low = string_downcase(nm)
            if (al_equal(low, "&rest") or
                al_equal(low, "&optional") or
                al_equal(low, "&key") or
                al_equal(low, "&body") or
                ((al_len(nm) > 0) and al_num_eq(al_at(nm, 0), 95))):
                return xac_wia_params(tail(ps), fname, ws)
            else:
                return xac_wia_params(tail(ps), fname, cons(
                    [
                        "implicit-any",
                        nm,
                        ("parameter '" + nm + "' in '" + fname + "' has implicit any type"),
                        al_at(p, 2),
                        al_at(p, 3)
                    ],
                    ws
                ))
        elif (al_eq(pk, sym("list")) and
            pairp(al_at(p, 1)) and
            pairp(tail(al_at(p, 1))) and
            (al_eq(al_at(head(al_at(p, 1)), 0), sym("sym")) or
                al_eq(al_at(head(al_at(p, 1)), 0), sym("bsym")))):
            nm = al_at(head(al_at(p, 1)), 1)
            ty = nth(1, al_at(p, 1))
            is_any = al_equal(xac_wu_sym_low(ty), "any")
            return xac_wia_params(tail(ps), fname, (
                cons(
                    [
                        "implicit-any",
                        nm,
                        ("parameter '" + nm + "' in '" + fname + "' has explicit any type"),
                        al_at(ty, 2),
                        al_at(ty, 3)
                    ],
                    ws
                )
                if al_truthy(is_any)
                else ws
            ))
        else:
            return xac_wia_params(tail(ps), fname, ws)

# Check top-level `def`/`def-` forms (descending into `(module ...)` bodies) for implicit/explicit `any` signatures.
# local
def xac_wia_walk(forms: list[list[Any]], ws: list[list[Any]]) -> list[list[Any]]:
    if (forms is None):
        return reverse(ws)
    else:
        nd = head(forms)
        h = xac_wu_head(nd)
        if (al_equal(h, "module") and al_eq(al_at(nd, 0), sym("list")) and pairp(tail(al_at(nd, 1)))):
            return xac_wia_walk(append(tail(tail(al_at(nd, 1))), tail(forms)), ws)
        elif ((al_equal(h, "def") or al_equal(h, "def-")) and
            al_eq(al_at(nd, 0), sym("list")) and
            pairp(tail(al_at(nd, 1))) and
            pairp(tail(tail(al_at(nd, 1)))) and
            pairp(tail(tail(tail(al_at(nd, 1)))))):
            elems = al_at(nd, 1)
            nm_nd = nth(1, elems)
            fname = (al_at(nm_nd, 1) if (al_eq(al_at(nm_nd, 0), sym("sym")) or al_eq(al_at(nm_nd, 0), sym("bsym"))) else (al_at(head(al_at(nm_nd, 1)), 1) if (al_eq(al_at(nm_nd, 0), sym("list")) and
                pairp(al_at(nm_nd, 1)) and
                (al_eq(al_at(head(al_at(nm_nd, 1)), 0), sym("sym")) or
                    al_eq(al_at(head(al_at(nm_nd, 1)), 0), sym("bsym")))) else ""))
            p_nd = nth(2, elems)
            after = tail(tail(tail(elems)))
            if (al_equal(fname, "") or
                al_num_eq(al_at(fname, 0), 95) or
                (not al_eq(al_at(p_nd, 0), sym("list")))):
                return xac_wia_walk(tail(forms), ws)
            else:
                ws1 = xac_wia_params(al_at(p_nd, 1), fname, ws)
                has_arrow = (pairp(after) and (pairp(tail(after)) and al_equal(xac_wu_sym_low(head(after)), "->")))
                ret_any = (al_equal(xac_wu_sym_low(nth(1, after)), "any") if al_truthy(has_arrow) else None)
                ws2 = (cons(
                    [
                        "implicit-any",
                        fname,
                        ("function '" + fname + "' omits return type annotation (implicit any)"),
                        al_at(nd, 2),
                        al_at(nd, 3)
                    ],
                    ws1
                ) if (not al_truthy(has_arrow)) else (cons(
                    [
                        "implicit-any",
                        fname,
                        ("function '" + fname + "' returns explicit any"),
                        al_at(nth(1, after), 2),
                        al_at(nth(1, after), 3)
                    ],
                    ws1
                ) if al_truthy(ret_any) else ws1))
                return xac_wia_walk(tail(forms), ws2)
        else:
            return xac_wia_walk(tail(forms), ws)

# Run `--warn=implicit-any` static check on user source `src` with fail-closed `xa-std-parse-lisp` parity checking.
# !caps: !try
def xac_warn_analyze_implicit_any(src: str) -> list[list[Any]]:
    pr = xa_try((lambda : xa_std_parse_lisp(src)))
    if (not al_eq(al_at(pr, 0), sym("ok"))):
        return None
    else:
        rtops = al_at(pr, 1)
        stops = xac_wu_parse_loop(src, 0, al_len(src), 1, 0, None, None)
        verified = (
            None
            if ((stops is None) or (not al_num_eq(al_len(stops), al_len(rtops))))
            else xac_wu_filter_parity(stops, rtops, None)
        )
        if (verified is None):
            return None
        else:
            return xac_wia_walk(verified, None)

