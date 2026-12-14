# [Alien pure view (python) | 146 fns, 0 structs | 0 effectful]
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
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Rebuild CST item replacing its node while preserving lead-triv & eol-cmt (single-eval).
# macro
def xaf_item_with_node(it, nd):
    return [sym("let"), [[sym("it#"), it]], [sym("xaf-mk-item"), [sym("xaf-item-triv"), sym("it#")], nd, [sym("xaf-item-eol"), sym("it#")]]]

# Return (values t (xaf-mk-list-node items trail)) if chg, else (values nil orig).
# macro
def xaf_ret_list_if(chg, items, trail, orig):
    return [sym("if"), chg, [sym("values"), [sym("not"), None], [sym("xaf-mk-list-node"), items, trail]], [sym("values"), None, orig]]

# Eager self-test runner (runs every form without short-circuiting) + unchanged helper.
# macro
def xaf_all_pass(*forms):
    if (forms is None):
        return [sym("not"), None]
    elif (tail(forms) is None):
        return head(forms)
    else:
        return [sym("let"), [[sym("ok#"), head(forms)], [sym("rest#"), [sym("xaf-all-pass"), *tail(forms)]]], [sym("and"), sym("ok#"), sym("rest#")]]

# Self-test helper asserting that formatting leaves a source snippet byte-identical.
# macro
def xaf_st_unchanged(name, src, flags):
    return [sym("let"), [[sym("s#"), src]], [sym("xaf-st-case"), name, sym("s#"), sym("s#"), flags]]

# Shared type aliases for common formatter containers and pure higher-order callbacks.
type XafStrList = list[str]

type XafStrSet = dict[str, bool]

type XafStrMap = dict[str, str]

type XafParseRes = tuple[bool, Any]

type XafPred[A] = Callable[[A], bool]

type XafCmp[A] = Callable[[A, A], bool]

# Classify ASCII whitespace bytes (space, tab, LF, CR) for tokenization.
def xaf_ws_p(cc: int) -> bool:
    return (
        al_bool(al_num_eq(cc, 32)) or
        (al_bool(al_num_eq(cc, 9)) or (al_bool(al_num_eq(cc, 10)) or al_bool(al_num_eq(cc, 13))))
    )

# Identify delimiter bytes that terminate plain atoms in the Alien reader grammar.
def xaf_delim_p(cc: int) -> bool:
    return al_or(
        xaf_ws_p(cc),
        lambda: (
            al_bool(al_num_eq(cc, 40)) or
            (
                al_bool(al_num_eq(cc, 41)) or
                (
                    al_bool(al_num_eq(cc, 59)) or
                    (
                        al_bool(al_num_eq(cc, 34)) or
                        (al_bool(al_num_eq(cc, 39)) or (al_bool(al_num_eq(cc, 44)) or al_bool(al_num_eq(cc, 96))))
                    )
                )
            )
        )
    )

# Tail-recursive accumulator measuring list length without stack growth.
def xaf_list_len_loop[A](xs: list[A], n: int) -> int:
    if (xs is None):
        return n
    else:
        return xaf_list_len_loop(tail(xs), al_wrap((n + 1)))

# Compute proper list length for AST/CST arity and bounds checks.
def xaf_list_len[A](xs: list[A]) -> int:
    return xaf_list_len_loop(xs, 0)

# Prepend reversed elements onto a tail list in linear time.
def xaf_rev_append[A](rxs: list[A], tail_2: list[A]) -> list[A]:
    if (rxs is None):
        return tail_2
    else:
        return xaf_rev_append(tail(rxs), cons(head(rxs), tail_2))

# Non-destructively concatenate two lists for trivia and AST item splicing.
def xaf_append[A](xs: list[A], ys: list[A]) -> list[A]:
    return xaf_rev_append(reverse(xs), ys)

# Check whether a pure predicate holds for at least one element of a list.
def xaf_any_p[A](xs: list[A], pred: XafPred[A]) -> bool:
    if (xs is None):
        return None
    elif al_truthy(pred(head(xs))):
        return True
    else:
        return xaf_any_p(tail(xs), pred)

# Check whether a pure predicate holds for every element of a list.
def xaf_all_p[A](xs: list[A], pred: XafPred[A]) -> bool:
    if (xs is None):
        return True
    elif al_truthy(pred(head(xs))):
        return xaf_all_p(tail(xs), pred)
    else:
        return None

# Build an indentation string using 16-, 4-, and 1-space chunks to cut allocations.
def xaf_spaces_loop(n: int, acc: XafStrList) -> str:
    if (n <= 0):
        return bytes_concat(acc)
    elif (n >= 16):
        return xaf_spaces_loop(al_wrap((n - 16)), cons("                ", acc))
    elif (n >= 4):
        return xaf_spaces_loop(al_wrap((n - 4)), cons("    ", acc))
    else:
        return xaf_spaces_loop(al_wrap((n - 1)), cons(" ", acc))

# Produce an indentation prefix of ASCII spaces for emitted lines.
def xaf_spaces(n: int) -> str:
    if (n <= 0):
        return ""
    else:
        return xaf_spaces_loop(n, None)

# Scan backward from a byte offset to the preceding newline to find its column.
def xaf_line_col_loop(src: str, pos: int, i: int) -> int:
    if (i < 0):
        return pos
    elif al_num_eq(al_at(src, i), 10):
        return al_wrap((pos - al_wrap((i + 1))))
    else:
        return xaf_line_col_loop(src, pos, al_wrap((i - 1)))

# Compute the 0-based source column of a token for span-preserving reindentation.
def xaf_line_col(src: str, pos: int) -> int:
    return xaf_line_col_loop(src, pos, al_wrap((pos - 1)))

# Check whether a rendered fragment spans multiple lines to decide inline vs. block layout.
def xaf_has_nl(s: str) -> bool:
    return al_bool((bytes_find_byte(s, 0, 10) >= 0))

# Strip trailing horizontal whitespace and CR bytes from the end of a comment slice.
def xaf_trim_right_loop(s: str, i: int) -> str:
    if (i <= 0):
        return ""
    else:
        c = al_at(s, al_wrap((i - 1)))
        if (al_num_eq(c, 32) or al_num_eq(c, 9) or al_num_eq(c, 13)):
            return xaf_trim_right_loop(s, al_wrap((i - 1)))
        else:
            return al_sub(s, 0, i)

# Normalize captured comment text by removing trailing spaces, tabs, and CR.
def xaf_trim_right(s: str) -> str:
    return xaf_trim_right_loop(s, al_len(s))

# Locate the first newline byte in a string, or -1 if single-line.
def xaf_first_nl_pos(s: str) -> int:
    return bytes_find_byte(s, 0, 10)

# Scanner state shared by every raw-text scanner below; it mirrors the builtin reader's tokenizer (parse-lisp) exactly.
# Mode: nil = at a token start (after whitespace, a delimiter or a closed literal), 1 = inside a plain atom (a `|` there is an
# ordinary byte), 34 = inside "string", 124 = inside |symbol|. Inside a literal a backslash escapes the next byte and only the
# matching unescaped terminator closes it (`;` `(` `"` ... are ordinary bytes there). `esc` = previous byte was an escaping
# backslash.
# Check whether the raw-text scanner is currently inside a string or |symbol| literal.
def xaf_lit_p(m):
    return ((al_bool(al_num_eq(m, 34)) or al_bool(al_num_eq(m, 124))) if al_truthy(m) else None)

# Advance the raw-text scanner mode on one non-literal, non-comment byte.
def xaf_step_mode(c):
    if al_num_eq(c, 34):
        return 34
    elif al_num_eq(c, 124):
        return 124
    elif al_truthy(xaf_delim_p(c)):
        return None
    else:
        return 1

# True when s[i] starts the two-byte `,@` reader token before `end`. Like parse-lisp, the scanners consume it whole and
# stay at a token start, so `,@|a b|` opens a |symbol| literal (a lone `@` would instead begin a plain atom).
def xaf_splice_at_p(s: str, i: int, end: int) -> bool:
    return (
        al_bool(al_num_eq(al_at(s, i), 44)) and
        (al_bool((al_wrap((i + 1)) < end)) and al_bool(al_num_eq(al_at(s, al_wrap((i + 1))), 64)))
    )

# True when a `|` at offset `lit` in `s[i..end)` starts a `|symbol|` literal rather than sitting mid-atom.
# local
def xaf_bar_opens_lit_p(s: str, i: int, lit: int, m: Any) -> bool:
    if al_num_eq(lit, i):
        return al_bool((not al_eq(m, 1)))
    else:
        return al_or(
            xaf_delim_p(al_at(s, al_wrap((lit - 1)))),
            lambda: (
                al_bool((al_wrap((lit - 2)) >= i)) and
                (
                    al_bool(al_num_eq(al_at(s, al_wrap((lit - 2))), 44)) and
                    al_bool(al_num_eq(al_at(s, al_wrap((lit - 1))), 64))
                )
            )
        )

# SIMD-accelerated mode after consuming s[i,end). A `;` outside a literal skips to `\n`; mode 1 never survives `end`.
def xaf_scan_mode(s, i, end, m, esc):
    if (i >= end):
        if al_eq(m, 1):
            return None
        else:
            return m
    elif al_truthy(xaf_lit_p(m)):
        start = (al_wrap((i + 1)) if al_truthy(esc) else i)
        if (start >= end):
            return m
        else:
            ok, nxt, _ls = xaf_skip_lit_loop_q(s, start, end, m, -1, -1)
            if al_truthy(ok):
                return xaf_scan_mode(s, nxt, end, None, None)
            else:
                return m
    else:
        q = bytes_find_byte_in(s, i, end, 34)
        b = bytes_find_byte_in(s, i, end, 124)
        if ((q < 0) and (b < 0)):
            return None
        else:
            lit = (b if (q < 0) else (q if (b < 0) else (q if (q < b) else b)))
            sc = bytes_find_byte_in(s, i, lit, 59)
            if (sc >= 0):
                nl = bytes_find_byte_in(s, sc, end, 10)
                if (nl < 0):
                    return None
                else:
                    return xaf_scan_mode(s, al_wrap((nl + 1)), end, None, None)
            elif al_num_eq(lit, q):
                ok, nxt, _ls = xaf_skip_lit_loop_q(s, al_wrap((lit + 1)), end, 34, -1, -1)
                if al_truthy(ok):
                    return xaf_scan_mode(s, nxt, end, None, None)
                else:
                    return 34
            elif al_truthy(xaf_bar_opens_lit_p(s, i, lit, m)):
                ok, nxt, _ls = xaf_skip_lit_loop_q(s, al_wrap((lit + 1)), end, 124, -1, -1)
                if al_truthy(ok):
                    return xaf_scan_mode(s, nxt, end, None, None)
                else:
                    return 124
            else:
                return xaf_scan_mode(s, al_wrap((lit + 1)), end, 1, None)

# Does s[i,n) (one line, starting in mode m) contain a `;` comment outside any literal?
def xaf_line_has_cmt_loop(s, i, n, m, esc):
    if (i >= n):
        return None
    else:
        c = al_at(s, i)
        if al_truthy(xaf_lit_p(m)):
            if al_truthy(esc):
                return xaf_line_has_cmt_loop(s, al_wrap((i + 1)), n, m, None)
            elif al_num_eq(c, 92):
                return xaf_line_has_cmt_loop(s, al_wrap((i + 1)), n, m, True)
            elif al_num_eq(c, m):
                return xaf_line_has_cmt_loop(s, al_wrap((i + 1)), n, None, None)
            else:
                return xaf_line_has_cmt_loop(s, al_wrap((i + 1)), n, m, None)
        elif al_num_eq(c, 59):
            return True
        elif al_truthy(xaf_splice_at_p(s, i, n)):
            return xaf_line_has_cmt_loop(s, al_wrap((i + 2)), n, None, None)
        elif (al_eq(m, 1) and al_num_eq(c, 124)):
            return xaf_line_has_cmt_loop(s, al_wrap((i + 1)), n, 1, None)
        else:
            return xaf_line_has_cmt_loop(s, al_wrap((i + 1)), n, xaf_step_mode(c), None)

# Detect a live `;` comment on a rendered block's final line so closing parens break safely.
# Checks the final line for `;` first so deeply nested forms with earlier `;` bytes stay O(1).
def xaf_has_trailing_line_cmt(s):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    else:
        ls = xaf_find_last_nl(s, al_wrap((n - 1)))
        st = al_wrap((ls + 1))
        if ((st >= n) or (bytes_find_byte(s, st, 59) < 0)):
            return None
        else:
            m0 = xaf_scan_mode(s, 0, st, None, None)
            return xaf_line_has_cmt_loop(s, st, n, m0, None)

# Scan backward for the final newline byte to isolate a string's last line.
def xaf_find_last_nl(s: str, i: int) -> int:
    if (i < 0):
        return -1
    elif al_num_eq(al_at(s, i), 10):
        return i
    else:
        return xaf_find_last_nl(s, al_wrap((i - 1)))

# Construct a CST item pairing a node with its leading trivia and end-of-line comment.
# macro
def xaf_mk_item(triv, node, eol):
    return [sym("vec"), [sym("quote"), sym("item")], triv, node, eol]

# Access the leading comments and blank-line markers attached to a CST item.
# macro
def xaf_item_triv(it):
    return [sym("at"), it, 1]

# Access the underlying CST node wrapped by an item.
# macro
def xaf_item_node(it):
    return [sym("at"), it, 2]

# Access the trailing same-line comment string attached to a CST item.
# macro
def xaf_item_eol(it):
    return [sym("at"), it, 3]

# Read the structural tag ('atom, 'quote, 'list, 'vec, or 'dot) of a CST node.
# macro
def xaf_node_kind(nd):
    return [sym("at"), nd, 0]

# Read a CST node's original source start offset (-1 for rewritten synthetic nodes).
def xaf_node_start(nd: list[Any]) -> int:
    if al_eq(al_at(nd, 0), sym("dot")):
        return al_at(nd, 4)
    else:
        return al_at(nd, 3)

# Read a CST node's original source end offset for verbatim span emission.
def xaf_node_end(nd: list[Any]) -> int:
    if al_eq(al_at(nd, 0), sym("dot")):
        return al_at(nd, 5)
    else:
        return al_at(nd, 4)

# Read a CST node's original starting column to compute reindentation deltas.
def xaf_node_col(nd: list[Any]) -> int:
    if al_eq(al_at(nd, 0), sym("dot")):
        return al_at(nd, 6)
    else:
        return al_at(nd, 5)

# Distinguish symbol atoms (including |...| escapes) from strings and numeric literals.
# macro
def xaf_is_sym_node(nd):
    return [sym("let"), [[sym("nd#"), nd]], [sym("and"), [sym("eq"), [sym("at"), sym("nd#"), 0], [sym("quote"), sym("atom")]], [sym("at"), sym("nd#"), 6]]]

# Exactly parse-lisp's number grammar (xa-std-is-int-str / xa-std-fl-lit-p): an integer is -?DIGITS; an f64 literal is
# [+-]?DIGITS(.DIGITS)?([eE][+-]?DIGITS)? with a fraction or an exponent and nothing left over. Everything else (`+5`, `1.`,
# `.5`, `1e`, `1abc`, `0x1f`, `-`) is a symbol.
# Scan past a contiguous ASCII digit run for reader-exact number classification.
def xaf_digits_end(s: str, i: int, n: int) -> int:
    if (i >= n):
        return i
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            return xaf_digits_end(s, al_wrap((i + 1)), n)
        else:
            return i

# Validate and advance past an optional float exponent (`e`/`E` with sign and digits).
def xaf_exp_end(s: str, i: int, n: int) -> int:
    if ((i < n) and
        al_truthy((lambda c: (al_bool(al_num_eq(c, 101)) or al_bool(al_num_eq(c, 69))))(al_at(s, i)))):
        j = (
            al_wrap((i + 2))
            if ((al_wrap((i + 1)) < n) and
                al_truthy((
                    lambda c1:
                        (al_bool(al_num_eq(c1, 45)) or al_bool(al_num_eq(c1, 43)))
                )(al_at(s, al_wrap((i + 1))))))
            else al_wrap((i + 1))
        )
        k = xaf_digits_end(s, j, n)
        if al_num_eq(k, j):
            return -1
        else:
            return k
    else:
        return i

# Classify whether an unquoted atom token parses as an integer or f64 literal in parse-lisp.
def xaf_atom_is_num_p(raw: str) -> bool:
    n = al_len(raw)
    if al_num_eq(n, 0):
        return None
    else:
        c0 = al_at(raw, 0)
        if ((c0 > 57) or (not ((c0 >= 48) or al_num_eq(c0, 45) or al_num_eq(c0, 43)))):
            return None
        else:
            i1 = (1 if (al_num_eq(c0, 45) or al_num_eq(c0, 43)) else 0)
            e1 = xaf_digits_end(raw, i1, n)
            if al_num_eq(e1, i1):
                return None
            else:
                dot = (al_bool((e1 < n)) and al_bool(al_num_eq(al_at(raw, e1), 46)))
                e2 = (xaf_digits_end(raw, al_wrap((e1 + 1)), n) if al_truthy(dot) else e1)
                if (al_truthy(dot) and al_num_eq(e2, al_wrap((e1 + 1)))):
                    return None
                elif ((not al_truthy(dot)) and al_num_eq(e1, n)):
                    return al_bool((not al_num_eq(c0, 43)))
                else:
                    e3 = xaf_exp_end(raw, e2, n)
                    return ((dot if al_truthy(dot) else al_bool((e3 > e2))) if al_num_eq(e3, n) else None)

# Name of a |...| symbol token: the bytes between the bars with `\n` `\t` `\r` unescaped and any other `\x` read as x.
def xaf_bar_name_loop(raw, i, n, acc):
    if (i >= al_wrap((n - 1))):
        return bytes_concat(reverse(acc))
    elif al_num_eq(al_at(raw, i), 92):
        e = al_at(raw, al_wrap((i + 1)))
        return xaf_bar_name_loop(raw, al_wrap((i + 2)), n, cons(
            ("\n" if al_num_eq(e, 110) else ("\t" if al_num_eq(e, 116) else ("\r" if al_num_eq(e, 114) else al_sub(raw, al_wrap((i + 1)), al_wrap((i + 2)))))),
            acc
        ))
    else:
        return xaf_bar_name_loop(raw, al_wrap((i + 1)), n, cons(al_sub(raw, i, al_wrap((i + 1))), acc))

# Matching key of a symbol token. A plain atom is its lower-cased text; |name| is the SAME symbol as the plain atom `name`
# (so it keys like it, including |t| / |T| -> "t"), except that names the reader would not read back as a symbol (nil,
# numbers, `.`, `"`-leading names, the empty name) or names already starting with "|" get a "|" prefix so the map is
# bijective and no plain atom, string literal, or distinct bar symbol can ever alias another.
def xaf_bar_low(raw):
    name = xaf_bar_name_loop(raw, 1, al_len(raw), None)
    low = string_downcase(name)
    if (al_equal(low, "nil") or
        al_equal(name, ".") or
        al_num_eq(al_len(name), 0) or
        al_num_eq(al_at(low, 0), 124) or
        al_num_eq(al_at(low, 0), 34) or
        al_truthy(xaf_atom_is_num_p(name))):
        return ("|" + low)
    else:
        return low

# Return the canonical lowercased matching key of a symbol node, or nil for non-symbols.
# macro
def xaf_sym_low(nd):
    return [sym("let"), [[sym("nd#"), nd]], [sym("if"), [sym("and"), [sym("eq"), [sym("at"), sym("nd#"), 0], [sym("quote"), sym("atom")]], [sym("at"), sym("nd#"), 6]], [sym("at"), sym("nd#"), 2], None]]

# Extract the lowercased head symbol name of a non-empty list node for form dispatch.
def xaf_list_head_low(nd: list[Any]):
    if al_eq(al_at(nd, 0), sym("list")):
        hd = al_list_head_or(al_at(nd, 1), None)
        if (hd is None):
            return None
        else:
            return xaf_sym_low(xaf_item_node(hd))
    else:
        return None

# Advance line-start offset `ls` to the byte immediately after the last `\n` in `[i, end)` using SIMD byte search.
# local
def xaf_last_nl_in(src: str, i: int, end: int, ls: int) -> int:
    nl = bytes_find_byte_in(src, i, end, 10)
    if (nl < 0):
        return ls
    else:
        return xaf_last_nl_in(src, al_wrap((nl + 1)), end, al_wrap((nl + 1)))

# Scan an escaped string or |symbol| using SIMD delimiter/escape search, caching the closing delimiter `q0` across
# non-delimiter escapes so escape-heavy literals stay O(n) instead of O(n^2).
# local
def xaf_skip_lit_loop_q(src: str, i: int, n: int, term: int, ls: int, q0: int):
    if (i >= n):
        return (None, ("Unterminated string literal" if al_num_eq(term, 34) else "Unterminated |symbol|"), ls)
    else:
        q = (bytes_find_byte_in(src, i, n, term) if (q0 < i) else q0)
        if (q < 0):
            return (None, ("Unterminated string literal" if al_num_eq(term, 34) else "Unterminated |symbol|"), ls)
        else:
            bs = bytes_find_byte_in(src, i, q, 92)
            if (bs < 0):
                return (True, al_wrap((q + 1)), (ls if (ls < 0) else xaf_last_nl_in(src, i, q, ls)))
            else:
                after = al_wrap((bs + 2))
                if (after >= n):
                    return (None, ("Unterminated string literal" if al_num_eq(term, 34) else "Unterminated |symbol|"), ls)
                else:
                    return xaf_skip_lit_loop_q(src, after, n, term, (ls if (ls < 0) else xaf_last_nl_in(src, i, after, ls)), q)

# Scan an escaped string or |symbol| using SIMD delimiter/escape search, carrying the last line start (skip when `ls < 0`).
def xaf_skip_lit_loop(src: str, i: int, n: int, term: int, ls: int):
    return xaf_skip_lit_loop_q(src, i, n, term, ls, -1)

# Return `s` lowercased via the runtime SWAR zero-alloc fast path (returns `s` directly when already lowercase).
# macro
def xaf_fast_downcase(s):
    return [sym("string-downcase"), s]

# Advance past contiguous horizontal ASCII whitespace (` `, `\t`, `\r`) in a tight loop.
# local
def xaf_skip_horiz_ws(src: str, i: int, n: int) -> int:
    if (i >= n):
        return n
    else:
        c = al_at(src, i)
        if (al_num_eq(c, 32) or al_num_eq(c, 9) or al_num_eq(c, 13)):
            return xaf_skip_horiz_ws(src, al_wrap((i + 1)), n)
        else:
            return i

# Consume horizontal whitespace and an optional trailing `;` comment on the same line.
def xaf_scan_eol_cmt(src: str, i: int, n: int):
    p = xaf_skip_horiz_ws(src, i, n)
    if ((p < n) and al_num_eq(al_at(src, p), 59)):
        nl = bytes_find_byte(src, p, 10)
        end = (n if (nl < 0) else nl)
        txt = xaf_trim_right(al_sub(src, p, end))
        return (txt, end)
    else:
        return ("", p)

# Advance past leading trivia, also tracking current line-start offset ls in O(1) via SIMD newline checks.
# Collect leading comments and blank-line separators preceding the next token.
def xaf_scan_trivia_loop(src: str, i: int, n: int, nls: int, ls: int, acc):
    if (i >= n):
        return ((None if (acc is None) else reverse(acc)), i, ls)
    else:
        c = al_at(src, i)
        if (al_num_eq(c, 32) or al_num_eq(c, 9) or al_num_eq(c, 13)):
            return xaf_scan_trivia_loop(src, xaf_skip_horiz_ws(src, al_wrap((i + 1)), n), n, nls, ls, acc)
        elif al_num_eq(c, 10):
            i1 = al_wrap((i + 1))
            next = bytes_skip_ws(src, i1)
            nl2 = bytes_find_byte_in(src, i1, next, 10)
            if (nl2 < 0):
                if (al_num_eq(nls, 0) and (acc is None) and (next < n) and (not al_num_eq(al_at(src, next), 59))):
                    return (None, next, i1)
                else:
                    blank = al_bool((nls > 0))
                    return xaf_scan_trivia_loop(src, next, n, (2 if al_truthy(blank) else 1), i1, (cons(cons(sym("blank"), 1), acc) if (al_truthy(blank) and (nls < 2)) else acc))
            else:
                ls2 = xaf_last_nl_in(src, al_wrap((nl2 + 1)), next, al_wrap((nl2 + 1)))
                return xaf_scan_trivia_loop(src, next, n, 2, ls2, (cons(cons(sym("blank"), 1), acc) if (nls < 2) else acc))
        elif al_num_eq(c, 59):
            nl = bytes_find_byte(src, i, 10)
            end = (n if (nl < 0) else nl)
            txt = xaf_trim_right(al_sub(src, i, end))
            nxt = (n if (nl < 0) else al_wrap((nl + 1)))
            ls2 = (ls if (nl < 0) else al_wrap((nl + 1)))
            return xaf_scan_trivia_loop(src, nxt, n, 1, ls2, cons(cons(sym("cmt"), txt), acc))
        else:
            return ((None if (acc is None) else reverse(acc)), i, ls)

# Wrap pending quote prefixes inside-out, scanning for trailing comments only on the complete item.
# local
def xaf_attach_node(src: str, node: list[Any], end_pos: int, quotes: list[list[Any]], triv: list[tuple[Any, Any]]):
    if (quotes is None):
        eol, nxt = xaf_scan_eol_cmt(src, end_pos, al_len(src))
        return (nxt, xaf_mk_item(triv, node, eol))
    else:
        q = head(quotes)
        inner = xaf_mk_item(triv, node, "")
        wrapped = [sym("quote"), al_at(q, 0), inner, al_at(q, 1), end_pos, al_at(q, 2)]
        return xaf_attach_node(src, wrapped, end_pos, tail(quotes), al_at(q, 3))

# Dotted pairs follow parse-lisp exactly: a bare unquoted `.` token is a normal item until its list closes; it is the
# dotted-pair marker only when it is the PENULTIMATE item and at least one item precedes it (so `(. a)`, `(a . b c)` and
# `#(. 1)` keep `.` as an ordinary symbol, while `(a . b)` is dotted and `#(a . b)` is rejected). A quoted dot (`'.`) or
# the symbol |.| is never a marker (those are quote / bar nodes, not the bare atom ".").
# Recognize a bare unquoted `.` atom that may serve as a dotted-pair separator on list close.
def xaf_bare_dot_item_p(it):
    nd = xaf_item_node(it)
    return (al_eq(al_at(nd, 0), sym("atom")) and al_equal(al_at(nd, 1), "."))

# Check whether a reversed list's penultimate item is a bare `.` with at least one head element.
def xaf_dot_penult_p(ritems):
    return (
        (
            (xaf_bare_dot_item_p(head(tail(ritems))) if pairp(tail(tail(ritems))) else None)
            if pairp(tail(ritems))
            else None
        )
        if pairp(ritems)
        else None
    )

# Fold any leading/EOL comments on the `.` separator into the dotted tail item so none are lost.
def xaf_merge_dot_tail(dot_it, tail_it):
    eol = xaf_item_eol(dot_it)
    extra = ([cons(sym("cmt"), eol)] if (al_len(eol) > 0) else None)
    return xaf_mk_item(xaf_append(xaf_item_triv(dot_it), xaf_append(extra, xaf_item_triv(tail_it))), xaf_item_node(tail_it), xaf_item_eol(tail_it))

# Constant 94-entry printable ASCII 1-byte string table (bytes 33..126) stored in read-only data so 1-char atoms avoid `sub` and allocation.
# local
def xaf_ascii33() -> list[Any]:
    return [
        "!",
        "\"",
        "#",
        "$",
        "%",
        "&",
        "'",
        "(",
        ")",
        "*",
        "+",
        ",",
        "-",
        ".",
        "/",
        "0",
        "1",
        "2",
        "3",
        "4",
        "5",
        "6",
        "7",
        "8",
        "9",
        ":",
        ";",
        "<",
        "=",
        ">",
        "?",
        "@",
        "A",
        "B",
        "C",
        "D",
        "E",
        "F",
        "G",
        "H",
        "I",
        "J",
        "K",
        "L",
        "M",
        "N",
        "O",
        "P",
        "Q",
        "R",
        "S",
        "T",
        "U",
        "V",
        "W",
        "X",
        "Y",
        "Z",
        "[",
        "\\",
        "]",
        "^",
        "_",
        "`",
        "a",
        "b",
        "c",
        "d",
        "e",
        "f",
        "g",
        "h",
        "i",
        "j",
        "k",
        "l",
        "m",
        "n",
        "o",
        "p",
        "q",
        "r",
        "s",
        "t",
        "u",
        "v",
        "w",
        "x",
        "y",
        "z",
        "{",
        "|",
        "}",
        "~"
    ]

# Finish one streaming item at top level; otherwise tail-call the specialized reader.
# macro
def xaf_parse_next(single, loop, src, pos, n, ls, frames, item, ritems):
    resume = [loop, src, pos, n, ls, frames, None, [sym("cons"), item, ritems]]
    if al_truthy(single):
        return [sym("if"), [sym("null"), frames], [sym("values"), [sym("quote"), sym("ok")], item, pos, ls], resume]
    else:
        return resume

# Preserve the two reader result protocols without branching on mode at runtime.
# macro
def xaf_parse_error(single, msg, pos, ls):
    if al_truthy(single):
        return [sym("values"), [sym("quote"), sym("err")], msg, pos, ls]
    else:
        return [sym("values"), None, msg, None]

# Generate the shared EOL fast path, with the appropriate top-level continuation.
# macro
def xaf_define_parse_add(single, name, loop):
    return [sym("def-"), name, [[sym("src"), sym("str")], [sym("end-pos"), sym("i64")], [sym("n"), sym("i64")], [sym("ls"), sym("i64")], [sym("frames"), [sym("list"), sym("vec")]], [sym("quotes"), [sym("list"), sym("vec")]], [sym("triv"), [sym("list"), sym("pair")]], [sym("ritems"), [sym("list"), sym("vec")]], [sym("node"), sym("vec")]], [sym("cond"), [[sym("not"), [sym("null"), sym("quotes")]], [sym("bind"), [sym("next"), sym("item")], [sym("xaf-attach-node"), sym("src"), sym("node"), sym("end-pos"), sym("quotes"), sym("triv")], [sym("xaf-parse-next"), single, loop, sym("src"), sym("next"), sym("n"), sym("ls"), sym("frames"), sym("item"), sym("ritems")]]], [[sym("fx>="), sym("end-pos"), sym("n")], [sym("xaf-parse-next"), single, loop, sym("src"), sym("n"), sym("n"), sym("ls"), sym("frames"), [sym("vec"), [sym("quote"), sym("item")], sym("triv"), sym("node"), ""], sym("ritems")]], [True, [sym("let"), [[sym("c1"), [sym("byte"), sym("src"), sym("end-pos")]]], [sym("cond"), [[sym("or"), [sym("fx="), sym("c1"), 41], [sym("fx="), sym("c1"), 10]], [sym("xaf-parse-next"), single, loop, sym("src"), sym("end-pos"), sym("n"), sym("ls"), sym("frames"), [sym("vec"), [sym("quote"), sym("item")], sym("triv"), sym("node"), ""], sym("ritems")]], [[sym("and"), [sym("fx="), sym("c1"), 32], [sym("fx<"), [sym("fx+"), sym("end-pos"), 1], sym("n")], [sym("let"), [[sym("c2"), [sym("byte"), sym("src"), [sym("fx+"), sym("end-pos"), 1]]]], [sym("and"), [sym("fx>"), sym("c2"), 32], [sym("not"), [sym("fx="), sym("c2"), 59]]]]], [sym("xaf-parse-next"), single, loop, sym("src"), [sym("fx+"), sym("end-pos"), 1], sym("n"), sym("ls"), sym("frames"), [sym("vec"), [sym("quote"), sym("item")], sym("triv"), sym("node"), ""], sym("ritems")]], [True, [sym("bind"), [sym("eol"), sym("next")], [sym("xaf-scan-eol-cmt"), sym("src"), sym("end-pos"), sym("n")], [sym("xaf-parse-next"), single, loop, sym("src"), sym("next"), sym("n"), sym("ls"), sym("frames"), [sym("vec"), [sym("quote"), sym("item")], sym("triv"), sym("node"), sym("eol")], sym("ritems")]]]]]]]]

# Inline common-case attach when `quotes` is nil and next byte is `)` or ` ` + non-comment token, skipping the call to `attach`.
# macro
def xaf_parse_attach_fast(single, loop, attach, src, end_pos, n, ls, frames, quotes, triv, ritems, node):
    return [sym("let"), [[sym("ep#"), end_pos], [sym("nd#"), node]], [sym("if"), [sym("and"), [sym("null"), quotes], [sym("fx<"), sym("ep#"), n]], [sym("let"), [[sym("c1#"), [sym("byte"), src, sym("ep#")]]], [sym("cond"), [[sym("or"), [sym("fx="), sym("c1#"), 41], [sym("fx="), sym("c1#"), 10]], [sym("xaf-parse-next"), single, loop, src, sym("ep#"), n, ls, frames, [sym("vec"), [sym("quote"), sym("item")], triv, sym("nd#"), ""], ritems]], [[sym("and"), [sym("fx="), sym("c1#"), 32], [sym("fx<"), [sym("fx+"), sym("ep#"), 1], n], [sym("let"), [[sym("c2#"), [sym("byte"), src, [sym("fx+"), sym("ep#"), 1]]]], [sym("and"), [sym("fx>"), sym("c2#"), 32], [sym("not"), [sym("fx="), sym("c2#"), 59]]]]], [sym("xaf-parse-next"), single, loop, src, [sym("fx+"), sym("ep#"), 1], n, ls, frames, [sym("vec"), [sym("quote"), sym("item")], triv, sym("nd#"), ""], ritems]], [True, [attach, src, sym("ep#"), n, ls, frames, quotes, triv, ritems, sym("nd#")]]]], [attach, src, sym("ep#"), n, ls, frames, quotes, triv, ritems, sym("nd#")]]]

# Generate both readers from one scanner so full and streaming mode recognize identical tokens.
# macro
def xaf_define_parse_loop(single, loop, attach):
    return [sym("def-"), loop, [[sym("src"), sym("str")], [sym("i"), sym("i64")], [sym("n"), sym("i64")], [sym("ls"), sym("i64")], [sym("frames"), [sym("list"), sym("vec")]], [sym("quotes"), [sym("list"), sym("vec")]], [sym("ritems"), [sym("list"), sym("vec")]]], [sym("bind"), [sym("triv"), sym("p"), sym("ls1")], [sym("if"), [sym("and"), [sym("fx<"), sym("i"), sym("n")], [sym("let"), [[sym("c0"), [sym("byte"), sym("src"), sym("i")]]], [sym("and"), [sym("fx>"), sym("c0"), 32], [sym("not"), [sym("fx="), sym("c0"), 59]]]]], [sym("values"), None, sym("i"), sym("ls")], [sym("xaf-scan-trivia-loop"), sym("src"), sym("i"), sym("n"), 0, sym("ls"), None]], [sym("if"), [sym("fx>="), sym("p"), sym("n")], [sym("if"), [sym("or"), [sym("pairp"), sym("frames")], [sym("pairp"), sym("quotes")]], [sym("xaf-parse-error"), single, "Unclosed '(' or '#(' or dangling quote", sym("n"), sym("ls1")], (
        [sym("values"), [sym("quote"), sym("eof")], None, sym("n"), sym("ls1")]
        if al_truthy(single)
        else [
            sym("values"),
            True,
            [
                sym("if"),
                [sym("or"), [sym("null"), sym("ritems")], [sym("null"), [sym("cdr"), sym("ritems")]]],
                sym("ritems"),
                [sym("reverse"), sym("ritems")]
            ],
            sym("triv")
        ]
    )], [sym("let"), [[sym("c"), [sym("byte"), sym("src"), sym("p")]]], [sym("cond"), [[sym("or"), [sym("fx="), sym("c"), 39], [sym("fx="), sym("c"), 96], [sym("fx="), sym("c"), 44]], [sym("let*"), [[sym("splice"), [sym("and"), [sym("fx="), sym("c"), 44], [sym("fx<"), [sym("fx+"), sym("p"), 1], sym("n")], [sym("fx="), [sym("byte"), sym("src"), [sym("fx+"), sym("p"), 1]], 64]]], [sym("qstr"), [sym("cond"), [[sym("fx="), sym("c"), 39], "'"], [[sym("fx="), sym("c"), 96], "`"], [sym("splice"), ",@"], [True, ","]]], [sym("next"), [sym("fx+"), sym("p"), [sym("if"), sym("splice"), 2, 1]]]], [loop, sym("src"), sym("next"), sym("n"), sym("ls1"), sym("frames"), [sym("cons"), [sym("vec"), sym("qstr"), sym("p"), [sym("fx-"), sym("p"), sym("ls1")], sym("triv")], sym("quotes")], sym("ritems")]]], [[sym("or"), [sym("fx="), sym("c"), 40], [sym("and"), [sym("fx="), sym("c"), 35], [sym("fx<"), [sym("fx+"), sym("p"), 1], sym("n")], [sym("fx="), [sym("byte"), sym("src"), [sym("fx+"), sym("p"), 1]], 40]]], [sym("let"), [[sym("fr"), [sym("vec"), [sym("if"), [sym("fx="), sym("c"), 40], [sym("quote"), sym("list")], [sym("quote"), sym("vec")]], sym("p"), [sym("fx-"), sym("p"), sym("ls1")], sym("ritems"), sym("quotes"), sym("triv")]]], [loop, sym("src"), [sym("fx+"), sym("p"), [sym("if"), [sym("fx="), sym("c"), 40], 1, 2]], sym("n"), sym("ls1"), [sym("cons"), sym("fr"), sym("frames")], None, None]]], [[sym("fx="), sym("c"), 41], [sym("if"), [sym("or"), [sym("null"), sym("frames")], [sym("pairp"), sym("quotes")]], [sym("xaf-parse-error"), single, "Unexpected ')'", sym("p"), sym("ls1")], [sym("let*"), [[sym("fr"), [sym("car"), sym("frames")]], [sym("kind"), [sym("at"), sym("fr"), 0]], [sym("start"), [sym("at"), sym("fr"), 1]], [sym("col"), [sym("at"), sym("fr"), 2]], [sym("end-pos"), [sym("fx+"), sym("p"), 1]], [sym("dotted"), [sym("and"), [sym("pairp"), sym("ritems")], [sym("pairp"), [sym("cdr"), sym("ritems")]], [sym("pairp"), [sym("cddr"), sym("ritems")]], [sym("let"), [[sym("dnd"), [sym("at"), [sym("cadr"), sym("ritems")], 2]]], [sym("and"), [sym("eq"), [sym("at"), sym("dnd"), 0], [sym("quote"), sym("atom")]], [sym("let"), [[sym("draw"), [sym("at"), sym("dnd"), 1]]], [sym("and"), [sym("fx="), [sym("len"), sym("draw")], 1], [sym("fx="), [sym("byte"), sym("draw"), 0], 46]]]]]]]], [sym("if"), [sym("and"), sym("dotted"), [sym("eq"), sym("kind"), [sym("quote"), sym("vec")]]], [sym("xaf-parse-error"), single, "Dotted pair syntax not allowed inside vector literal", sym("p"), sym("ls1")], [sym("let"), [[sym("node"), [sym("if"), sym("dotted"), [sym("vec"), [sym("quote"), sym("dot")], [sym("reverse"), [sym("cddr"), sym("ritems")]], [sym("xaf-merge-dot-tail"), [sym("cadr"), sym("ritems")], [sym("car"), sym("ritems")]], sym("triv"), sym("start"), sym("end-pos"), sym("col")], [sym("vec"), sym("kind"), [sym("if"), [sym("or"), [sym("null"), sym("ritems")], [sym("null"), [sym("cdr"), sym("ritems")]]], sym("ritems"), [sym("reverse"), sym("ritems")]], sym("triv"), sym("start"), sym("end-pos"), sym("col")]]]], [sym("xaf-parse-attach-fast"), single, loop, attach, sym("src"), sym("end-pos"), sym("n"), sym("ls1"), [sym("cdr"), sym("frames")], [sym("at"), sym("fr"), 4], [sym("at"), sym("fr"), 5], [sym("at"), sym("fr"), 3], sym("node")]]]]]], [[sym("or"), [sym("fx="), sym("c"), 34], [sym("fx="), sym("c"), 124]], [sym("bind"), [sym("ok"), sym("end-pos"), sym("ls2")], [sym("xaf-skip-lit-loop"), sym("src"), [sym("fx+"), sym("p"), 1], sym("n"), sym("c"), sym("ls1")], [sym("if"), [sym("null"), sym("ok")], [sym("xaf-parse-error"), single, sym("end-pos"), sym("p"), sym("ls1")], [sym("let*"), [[sym("raw"), [sym("sub"), sym("src"), sym("p"), sym("end-pos")]], [sym("node"), [sym("vec"), [sym("quote"), sym("atom")], sym("raw"), [sym("if"), [sym("fx="), sym("c"), 34], sym("raw"), [sym("xaf-bar-low"), sym("raw")]], sym("p"), sym("end-pos"), [sym("fx-"), sym("p"), sym("ls1")], [sym("not"), [sym("fx="), sym("c"), 34]]]]], [attach, sym("src"), sym("end-pos"), sym("n"), sym("ls2"), sym("frames"), sym("quotes"), sym("triv"), sym("ritems"), sym("node")]]]]], [True, [sym("let"), [[sym("end-pos"), [sym("bytes-scan-atom"), sym("src"), sym("p")]]], [sym("if"), [sym("and"), [sym("fx="), [sym("fx-"), sym("end-pos"), sym("p")], 1], [sym("fx>="), sym("c"), 33], [sym("fx<="), sym("c"), 126]], [sym("let*"), [[sym("tbl"), [sym("xaf-ascii33")]], [sym("raw"), [sym("at"), sym("tbl"), [sym("fx-"), sym("c"), 33]]], [sym("low"), [sym("if"), [sym("and"), [sym("fx>="), sym("c"), 65], [sym("fx<="), sym("c"), 90]], [sym("at"), sym("tbl"), [sym("fx-"), sym("c"), 1]], sym("raw")]], [sym("symp"), [sym("not"), [sym("and"), [sym("fx>="), sym("c"), 48], [sym("fx<="), sym("c"), 57]]]], [sym("node"), [sym("vec"), [sym("quote"), sym("atom")], sym("raw"), sym("low"), sym("p"), sym("end-pos"), [sym("fx-"), sym("p"), sym("ls1")], sym("symp")]]], [sym("xaf-parse-attach-fast"), single, loop, attach, sym("src"), sym("end-pos"), sym("n"), sym("ls1"), sym("frames"), sym("quotes"), sym("triv"), sym("ritems"), sym("node")]], [sym("let*"), [[sym("raw"), [sym("sub"), sym("src"), sym("p"), sym("end-pos")]], [sym("numeric"), [sym("and"), [sym("fx<="), sym("c"), 57], [sym("or"), [sym("fx>="), sym("c"), 48], [sym("fx="), sym("c"), 45], [sym("fx="), sym("c"), 43]], [sym("xaf-atom-is-num-p"), sym("raw")]]], [sym("node"), [sym("vec"), [sym("quote"), sym("atom")], sym("raw"), [sym("string-downcase"), sym("raw")], sym("p"), sym("end-pos"), [sym("fx-"), sym("p"), sym("ls1")], [sym("not"), sym("numeric")]]]], [sym("xaf-parse-attach-fast"), single, loop, attach, sym("src"), sym("end-pos"), sym("n"), sym("ls1"), sym("frames"), sym("quotes"), sym("triv"), sym("ritems"), sym("node")]]]]]]]]]]

xaf_define_parse_add(None, xaf_parse_add_fast, xaf_parse_loop)

xaf_define_parse_loop(None, xaf_parse_loop, xaf_parse_add_fast)

xaf_define_parse_add(True, xaf_parse_one_add, xaf_parse_one_loop)

xaf_define_parse_loop(True, xaf_parse_one_loop, xaf_parse_one_add)

# Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
def xaf_shebang_end(src: str) -> int:
    n = al_len(src)
    if ((n >= 2) and al_num_eq(al_at(src, 0), 35) and al_num_eq(al_at(src, 1), 33)):
        nl = bytes_find_byte(src, 2, 10)
        if (nl < 0):
            return n
        else:
            return al_wrap((nl + 1))
    else:
        return 0

# Parse Alien source text into top-level CST items plus trailing end-of-file trivia.
def xaf_parse_cst(src):
    n = al_len(src)
    sb_end = xaf_shebang_end(src)
    start = (
        al_wrap((sb_end - 1))
        if ((sb_end > 0) and al_num_eq(al_at(src, al_wrap((sb_end - 1))), 10))
        else sb_end
    )
    return xaf_parse_loop(src, start, n, sb_end, None, None, None)

# Reject special forms and control constructs that cannot be safely rewritten into `->>` steps.
def xaf_thread_bad_head_p(hn):
    return (
        al_equal(hn, "quote") or
        (
            al_equal(hn, "quasiquote") or
            (
                al_equal(hn, "unquote") or
                (
                    al_equal(hn, "unquote-splicing") or
                    (
                        al_equal(hn, "defmacro") or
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
                                                                                                                                                al_equal(hn, "trait") or
                                                                                                                                                (
                                                                                                                                                    al_equal(hn, "impl") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(hn, "import") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(hn, "export") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(hn, "extern-c") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(hn, "export-c") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(hn, "ffi-callback") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(hn, "c-fn") or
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
                                                                                                                                                                                                        (al_equal(hn, "future") or (al_equal(hn, "map") or al_equal(hn, "->>")))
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

# Check whether a node is a colon-prefixed keyword symbol (e.g., `:field`).
def xaf_is_kw_sym_p(nd):
    return (
        (lambda s: (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 58))))(al_at(nd, 2))
        if al_truthy(xaf_is_sym_node(nd))
        else None
    )

# Detect keyword arguments in a call so keyword-macro invocations are never threaded.
def xaf_has_kw_arg_p(items: list[list[Any]]) -> bool:
    return xaf_any_p(items, (lambda it: xaf_is_kw_sym_p(xaf_item_node(it))))

# Test whether `name` is registered in `bound`'s macro set without allocating a prefixed lookup key.
# local
def xaf_has_mac_p(name: str, bound: dict[Any, Any]) -> bool:
    ms = al_map_get_or(bound, sym("__xaf_mac_set__"), None)
    return (al_bool((not (ms is None))) and al_bool((name in ms)))

# Record one macro name into `bound`'s `'__xaf_mac_set__` sub-map.
# local
def xaf_put_mac(bmap: dict[Any, Any], name: str) -> dict[Any, Any]:
    ms = al_map_get_or(bmap, sym("__xaf_mac_set__"), None)
    return map_put(bmap, sym("__xaf_mac_set__"), map_put(({} if (ms is None) else ms), name, True))

# Record one local top-level def name into `bound`'s `"__xaf_ldef_set__"` sub-map.
# local
def xaf_put_ldef(bmap: dict[Any, Any], name: str) -> dict[Any, Any]:
    ls = bmap.get("__xaf_ldef_set__")
    return map_put(bmap, "__xaf_ldef_set__", map_put(({} if (ls is None) else ls), name, True))

# Identify calls to user-defined, compiler-internal, or opaque imported macros to block unsafe rewrites.
def xaf_is_user_mac_p(hn, bound):
    return (
        (
            True
            if ((al_len(hn) > 2) and
                al_num_eq(al_at(hn, 0), 120) and
                (al_equal(hn, "xa-asm") or
                    al_equal(hn, "xa-emit") or
                    al_equal(hn, "xa-cmod-upd") or
                    al_equal(hn, "xa-fnctx-upd")))
            else al_or(
                xaf_has_mac_p(hn, bound),
                lambda: (
                    (
                        (
                            al_bool((not al_truthy(xaf_thread_bad_head_p(hn)))) and
                            al_bool((not al_truthy(xaf_is_core_fn_p(hn))))
                        )
                        if al_truthy((lambda ls: (al_bool((ls is None)) or al_bool((not (hn in ls)))))(bound.get("__xaf_ldef_set__")))
                        else None
                    )
                    if (not (al_map_get_or(bound, sym("__xaf_ext_imp__"), None) is None))
                    else None
                )
            )
        )
        if (not (hn is None))
        else None
    )

# Whitelist built-in core functions known not to be macros even when opaque imports are present.
def xaf_is_core_fn_p(hn):
    return (
        al_equal(hn, "+") or
        (
            al_equal(hn, "-") or
            (
                al_equal(hn, "*") or
                (
                    al_equal(hn, "/") or
                    (
                        al_equal(hn, "mod") or
                        (
                            al_equal(hn, "=") or
                            (
                                al_equal(hn, "<") or
                                (
                                    al_equal(hn, ">") or
                                    (
                                        al_equal(hn, "<=") or
                                        (
                                            al_equal(hn, ">=") or
                                            (
                                                al_equal(hn, "fx+") or
                                                (
                                                    al_equal(hn, "fx-") or
                                                    (
                                                        al_equal(hn, "fx*") or
                                                        (
                                                            al_equal(hn, "fx/") or
                                                            (
                                                                al_equal(hn, "fxmod") or
                                                                (
                                                                    al_equal(hn, "fx=") or
                                                                    (
                                                                        al_equal(hn, "fx<") or
                                                                        (
                                                                            al_equal(hn, "fx>") or
                                                                            (
                                                                                al_equal(hn, "fx<=") or
                                                                                (
                                                                                    al_equal(hn, "fx>=") or
                                                                                    (
                                                                                        al_equal(hn, "cons") or
                                                                                        (
                                                                                            al_equal(hn, "car") or
                                                                                            (
                                                                                                al_equal(hn, "cdr") or
                                                                                                (
                                                                                                    al_equal(hn, "cadr") or
                                                                                                    (
                                                                                                        al_equal(hn, "cddr") or
                                                                                                        (
                                                                                                            al_equal(hn, "list") or
                                                                                                            (
                                                                                                                al_equal(hn, "null") or
                                                                                                                (
                                                                                                                    al_equal(hn, "not") or
                                                                                                                    (
                                                                                                                        al_equal(hn, "eq") or
                                                                                                                        (
                                                                                                                            al_equal(hn, "equal") or
                                                                                                                            (
                                                                                                                                al_equal(hn, "pairp") or
                                                                                                                                (
                                                                                                                                    al_equal(hn, "symbolp") or
                                                                                                                                    (
                                                                                                                                        al_equal(hn, "stringp") or
                                                                                                                                        (
                                                                                                                                            al_equal(hn, "numberp") or
                                                                                                                                            (
                                                                                                                                                al_equal(hn, "append") or
                                                                                                                                                (
                                                                                                                                                    al_equal(hn, "reverse") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(hn, "nth") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(hn, "len") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(hn, "at") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(hn, "put") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(hn, "get") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(hn, "has") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(hn, "del") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(hn, "cat") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(hn, "sub") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(hn, "str") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(hn, "sym") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(hn, "int") or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(hn, "vec") or
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_equal(hn, "map-get-or") or
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_equal(hn, "get-or") or
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_equal(hn, "vec-get-or") or
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_equal(hn, "pvec-get-or") or
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            al_equal(hn, "list-head-or") or
                                                                                                                                                                                                                            (al_equal(hn, "try-parse-lisp") or (al_equal(hn, "print") or al_equal(hn, "error")))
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

# Register macro names (bare or module-prefixed) into the lexical bound/macro tracking map.
def xaf_add_mac_names(pfx, mns, acc):
    if (mns is None):
        return acc
    else:
        return xaf_add_mac_names(pfx, tail(mns), xaf_put_mac(acc, (head(mns) if (pfx is None) else (pfx + "/" + head(mns)))))

# Gather `defmacro` names declared directly inside a `(module ...)` body.
def xaf_collect_mod_macs(items, acc):
    if (items is None):
        return acc
    else:
        nd = xaf_item_node(head(items))
        if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
            xs = al_at(nd, 1)
            hn = xaf_sym_low(xaf_item_node(head(xs)))
            if (al_equal(hn, "defmacro") and pairp(tail(xs))):
                mn = xaf_sym_low(xaf_item_node(head(tail(xs))))
                return xaf_collect_mod_macs(tail(items), (acc if (mn is None) else cons(mn, acc)))
            else:
                return xaf_collect_mod_macs(tail(items), acc)
        else:
            return xaf_collect_mod_macs(tail(items), acc)

# Collect exported symbol names listed inside an `(export ...)` clause.
def xaf_collect_export_syms(items, acc):
    if (items is None):
        return acc
    else:
        s = xaf_sym_low(xaf_item_node(head(items)))
        return xaf_collect_export_syms(tail(items), (acc if (s is None) else cons(s, acc)))

# Aggregate all symbols exported by a `(module ...)` body for import resolution.
def xaf_collect_mod_exports(items, acc):
    if (items is None):
        return acc
    else:
        nd = xaf_item_node(head(items))
        if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
            xs = al_at(nd, 1)
            hn = xaf_sym_low(xaf_item_node(head(xs)))
            if al_equal(hn, "export"):
                return xaf_collect_mod_exports(tail(items), xaf_collect_export_syms(tail(xs), acc))
            else:
                return xaf_collect_mod_exports(tail(items), acc)
        else:
            return xaf_collect_mod_exports(tail(items), acc)

# First-pass scope scan indexing top-level macros, local defs, and in-file module definitions.
def xaf_collect_top_pass1(items, bmap, mmods, mexports):
    if (items is None):
        return (bmap, mmods, mexports)
    else:
        nd = xaf_item_node(head(items))
        if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
            xs = al_at(nd, 1)
            hn = xaf_sym_low(xaf_item_node(head(xs)))
            if (al_equal(hn, "defmacro") and pairp(tail(xs))):
                mn = xaf_sym_low(xaf_item_node(head(tail(xs))))
                return xaf_collect_top_pass1(tail(items), (bmap if (mn is None) else xaf_put_mac(bmap, mn)), mmods, mexports)
            elif (al_truthy(xaf_defun_head_p(hn)) and pairp(tail(xs))):
                fn = xaf_type_hdr_name(xaf_item_node(head(tail(xs))))
                return xaf_collect_top_pass1(tail(items), (bmap if (fn is None) else xaf_put_ldef(bmap, fn)), mmods, mexports)
            elif (al_equal(hn, "module") and pairp(tail(xs))):
                modn = xaf_sym_low(xaf_item_node(head(tail(xs))))
                if (modn is None):
                    return xaf_collect_top_pass1(tail(items), bmap, mmods, mexports)
                else:
                    mmacs = xaf_collect_mod_macs(tail(tail(xs)), None)
                    mexps = xaf_collect_mod_exports(tail(tail(xs)), None)
                    b2 = xaf_add_mac_names(modn, mmacs, bmap)
                    return xaf_collect_top_pass1(tail(items), b2, map_put(mmods, modn, mmacs), map_put(mexports, modn, mexps))
            else:
                return xaf_collect_top_pass1(tail(items), bmap, mmods, mexports)
        else:
            return xaf_collect_top_pass1(tail(items), bmap, mmods, mexports)

# Second-pass scan resolving `(import ...)` forms to propagate module macro visibility and external-import flags.
# local
def xaf_collect_imports_pass2_in(items, mmods, bmap, in_mod: bool):
    if (items is None):
        return bmap
    else:
        nd = xaf_item_node(head(items))
        if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
            xs = al_at(nd, 1)
            hn = xaf_sym_low(xaf_item_node(head(xs)))
            if (al_equal(hn, "import") and pairp(tail(xs))):
                modn = xaf_sym_low(xaf_item_node(head(tail(xs))))
                if (modn is None):
                    return xaf_collect_imports_pass2_in(tail(items), mmods, bmap, in_mod)
                elif (not (modn in mmods)):
                    return xaf_collect_imports_pass2_in(tail(items), mmods, map_put(bmap, sym("__xaf_ext_imp__"), True), in_mod)
                else:
                    mmacs = al_map_get_or(mmods, modn, None)
                    rest = tail(tail(xs))
                    r0 = al_list_head_or(rest, None)
                    kw = (None if (r0 is None) else xaf_sym_low(xaf_item_node(r0)))
                    b2 = ((
                        lambda al:
                            (bmap if (al is None) else xaf_add_mac_names(al, mmacs, bmap))
                    )(xaf_sym_low(xaf_item_node(head(tail(rest))))) if (al_equal(kw, ":as") and pairp(tail(rest))) else xaf_add_mac_names(None, mmacs, bmap))
                    return xaf_collect_imports_pass2_in(tail(items), mmods, b2, in_mod)
            elif ((not al_truthy(in_mod)) and
                al_equal(hn, "module") and
                pairp(tail(xs)) and
                pairp(tail(tail(xs)))):
                return xaf_collect_imports_pass2_in(tail(items), mmods, xaf_collect_imports_pass2_in(tail(tail(xs)), mmods, bmap, True), None)
            else:
                return xaf_collect_imports_pass2_in(tail(items), mmods, bmap, in_mod)
        else:
            return xaf_collect_imports_pass2_in(tail(items), mmods, bmap, in_mod)

# Second-pass scan resolving top-level and direct module `(import ...)` forms without unbounded nested-module recursion.
def xaf_collect_imports_pass2(items, mmods, bmap):
    return xaf_collect_imports_pass2_in(items, mmods, bmap, None)

# Collect direct `(type ...)` alias definitions and nominal `struct`/`data` declarations in one scope.
def xaf_collect_scope_types(items, owner, acc):
    if (items is None):
        return acc
    else:
        nd = xaf_item_node(head(items))
        if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
            xs = al_at(nd, 1)
            hn = xaf_sym_low(xaf_item_node(head(xs)))
            if (al_equal(hn, "type") and al_num_eq(xaf_list_len(xs), 3)):
                hdr_nd = xaf_item_node(head(tail(xs)))
                tname = xaf_type_hdr_name(hdr_nd)
                return xaf_collect_scope_types(tail(items), owner, (
                    acc
                    if (tname is None)
                    else map_put(acc, tname, [xaf_type_hdr_tparams(hdr_nd), xaf_item_node(nth(2, xs)), owner, tname])
                ))
            elif ((al_equal(hn, "struct") or
                    al_equal(hn, "defstruct") or
                    al_equal(hn, "data") or
                    al_equal(hn, "newtype")) and
                pairp(tail(xs))):
                hdr_nd = xaf_item_node(head(tail(xs)))
                sname = xaf_type_hdr_name(hdr_nd)
                tag = (
                    sym("nominal-param")
                    if (al_eq(al_at(hdr_nd, 0), sym("list")) and
                        pairp(al_at(hdr_nd, 1)) and
                        pairp(tail(al_at(hdr_nd, 1))))
                    else sym("nominal")
                )
                return xaf_collect_scope_types(tail(items), owner, (acc if ((sname is None) or (sname in acc)) else map_put(acc, sname, tag)))
            else:
                return xaf_collect_scope_types(tail(items), owner, acc)
        else:
            return xaf_collect_scope_types(tail(items), owner, acc)

# Collect raw local type and struct/data tables for every top-level `(module ...)` body in the file.
def xaf_collect_mod_raw_types(items, acc):
    if (items is None):
        return acc
    else:
        nd = xaf_item_node(head(items))
        if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
            xs = al_at(nd, 1)
            hn = xaf_sym_low(xaf_item_node(head(xs)))
            if (al_equal(hn, "module") and pairp(tail(xs))):
                modn = xaf_sym_low(xaf_item_node(head(tail(xs))))
                if (modn is None):
                    return xaf_collect_mod_raw_types(tail(items), acc)
                else:
                    mt = xaf_collect_scope_types(tail(tail(xs)), modn, {})
                    return xaf_collect_mod_raw_types(tail(items), (map_put(acc, modn, mt) if (al_len(mt) > 0) else acc))
            else:
                return xaf_collect_mod_raw_types(tail(items), acc)
        else:
            return xaf_collect_mod_raw_types(tail(items), acc)

# Overlay all key-value entries from one scope map onto another.
def xaf_merge_map_keys(ks, src, dst):
    if (ks is None):
        return dst
    else:
        k = head(ks)
        return xaf_merge_map_keys(tail(ks), src, map_put(dst, k, src.get(k)))

# Bind exported module type aliases and nominal types into an importing scope map respecting `:as` and `:only`.
def xaf_bind_imp_types_loop(exps, mt, pfx, alias, onlymap, has_only, tmap):
    if (exps is None):
        return tmap
    else:
        tn = head(exps)
        if (not (tn in mt)):
            return xaf_bind_imp_types_loop(tail(exps), mt, pfx, alias, onlymap, has_only, tmap)
        else:
            ent = mt.get(tn)
            in_only = (al_bool((not al_truthy(has_only))) or al_bool((tn in onlymap)))
            t1 = (map_put(tmap, (pfx + "/" + tn), ent) if ((alias is None) or al_truthy(in_only)) else tmap)
            t2 = (map_put(t1, tn, ent) if ((alias is None) and al_truthy(in_only)) else t1)
            return xaf_bind_imp_types_loop(tail(exps), mt, pfx, alias, onlymap, has_only, t2)

# Apply in-file `(import ...)` clauses in one scope to bring exported module type aliases into view.
def xaf_apply_type_imports(items, raw_mtypes, mexports, tmap):
    if (items is None):
        return tmap
    else:
        nd = xaf_item_node(head(items))
        if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
            xs = al_at(nd, 1)
            hn = xaf_sym_low(xaf_item_node(head(xs)))
            if (al_equal(hn, "import") and pairp(tail(xs))):
                modn = xaf_sym_low(xaf_item_node(head(tail(xs))))
                if ((modn is None) or (not (modn in raw_mtypes))):
                    return xaf_apply_type_imports(tail(items), raw_mtypes, mexports, tmap)
                else:
                    ok, alias, onlymap, onlykeys, has_only = xaf_parse_macros_imp_opts(tail(tail(xs)), None, {}, None, None)
                    if (ok is None):
                        return xaf_apply_type_imports(tail(items), raw_mtypes, mexports, tmap)
                    else:
                        pfx = (modn if (alias is None) else alias)
                        exps = al_map_get_or(mexports, modn, None)
                        mt = raw_mtypes.get(modn)
                        return xaf_apply_type_imports(tail(items), raw_mtypes, mexports, xaf_bind_imp_types_loop(exps, mt, pfx, alias, onlymap, has_only, tmap))
            else:
                return xaf_apply_type_imports(tail(items), raw_mtypes, mexports, tmap)
        else:
            return xaf_apply_type_imports(tail(items), raw_mtypes, mexports, tmap)

# Build per-module effective type maps combining top-level types, module imports, and local overrides.
def xaf_build_mod_type_maps(items, top_raw, raw_mtypes, mexports, acc):
    if (items is None):
        return acc
    else:
        nd = xaf_item_node(head(items))
        if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
            xs = al_at(nd, 1)
            hn = xaf_sym_low(xaf_item_node(head(xs)))
            if (al_equal(hn, "module") and pairp(tail(xs))):
                modn = xaf_sym_low(xaf_item_node(head(tail(xs))))
                if (modn is None):
                    return xaf_build_mod_type_maps(tail(items), top_raw, raw_mtypes, mexports, acc)
                else:
                    m_raw = al_map_get_or(raw_mtypes, modn, {})
                    m_imp = xaf_apply_type_imports(tail(tail(xs)), raw_mtypes, mexports, top_raw)
                    m_tmap = xaf_merge_map_keys(map_keys(m_raw), m_raw, m_imp)
                    return xaf_build_mod_type_maps(tail(items), top_raw, raw_mtypes, mexports, map_put(acc, modn, m_tmap))
            else:
                return xaf_build_mod_type_maps(tail(items), top_raw, raw_mtypes, mexports, acc)
        else:
            return xaf_build_mod_type_maps(tail(items), top_raw, raw_mtypes, mexports, acc)

# Collect the `!`-prefixed effect-variable names of one parameterized header `(Name !e ...)`.
def xaf_collect_hdr_evars(pitems, acc):
    if (pitems is None):
        return acc
    else:
        pn = xaf_item_node(head(pitems))
        if (al_truthy(xaf_is_sym_node(pn)) and
            al_truthy((lambda s: (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 33))))(al_at(pn, 2)))):
            return xaf_collect_hdr_evars(tail(pitems), map_put(acc, al_at(pn, 2), True))
        else:
            return xaf_collect_hdr_evars(tail(pitems), acc)

# Scan a scope's `type`/`struct`/`data`/`def` headers (descending into inline modules) for declared
# effect variables, so `!e` in a type argument is never mistaken for a unique `!Type` marker.
def xaf_collect_evars_items(items, acc):
    if (items is None):
        return acc
    else:
        nd = xaf_item_node(head(items))
        if (not (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1)))):
            return xaf_collect_evars_items(tail(items), acc)
        else:
            xs = al_at(nd, 1)
            hn = xaf_sym_low(xaf_item_node(head(xs)))
            if (al_equal(hn, "module") and pairp(tail(xs))):
                return xaf_collect_evars_items(tail(items), xaf_collect_evars_items(tail(tail(xs)), acc))
            elif (al_truthy(xaf_trait_impl_head_p(hn)) and pairp(tail(xs))):
                hdr, members = xaf_split_trait_impl_hdr(hn, tail(xs))
                h0 = xaf_item_node(head(hdr))
                acc1 = (xaf_collect_hdr_evars(tail(al_at(h0, 1)), acc) if (al_equal(hn, "trait") and al_eq(al_at(h0, 0), sym("list")) and pairp(al_at(h0, 1))) else (xaf_collect_hdr_evars(al_at(h0, 1), acc) if (al_equal(hn, "impl") and
                    pairp(tail(hdr)) and
                    al_eq(al_at(h0, 0), sym("list")) and
                    pairp(al_at(h0, 1))) else acc))
                return xaf_collect_evars_items(tail(items), xaf_collect_evars_items(members, acc1))
            elif ((al_equal(hn, "type") or
                    al_equal(hn, "struct") or
                    al_equal(hn, "defstruct") or
                    al_equal(hn, "data") or
                    al_equal(hn, "newtype") or
                    al_equal(hn, "def") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "defun-local")) and
                pairp(tail(xs))):
                hdr = xaf_item_node(head(tail(xs)))
                return xaf_collect_evars_items(tail(items), (
                    xaf_collect_hdr_evars(tail(al_at(hdr, 1)), acc)
                    if (al_eq(al_at(hdr, 0), sym("list")) and pairp(al_at(hdr, 1)))
                    else acc
                ))
            else:
                return xaf_collect_evars_items(tail(items), acc)

# Attach top-level and per-module type-alias maps onto the scope map when any type declarations exist.
def xaf_attach_type_maps(items, mexports, bmap):
    top_raw = xaf_collect_scope_types(items, "", {})
    raw_mtypes = xaf_collect_mod_raw_types(items, {})
    if (al_num_eq(al_len(top_raw), 0) and al_num_eq(al_len(raw_mtypes), 0)):
        return bmap
    else:
        top_tmap = xaf_apply_type_imports(items, raw_mtypes, mexports, top_raw)
        all_tmaps = xaf_build_mod_type_maps(items, top_raw, raw_mtypes, mexports, map_put({}, "", top_tmap))
        return map_put(map_put(bmap, "__xaf_types__", top_tmap), "__xaf_mtypes__", all_tmaps)

# Run both collection passes to build the macro/def/type-alias map alongside per-module macro and export tables.
def xaf_collect_macros_with_mods(items, acc):
    b1, mmods, mexports = xaf_collect_top_pass1(items, acc, {}, {})
    b2 = xaf_collect_imports_pass2(items, mmods, b1)
    evars = xaf_collect_evars_items(items, {})
    b2e = (b2 if al_num_eq(al_len(evars), 0) else map_put(b2, "__xaf_evars__", evars))
    b3 = xaf_attach_type_maps(items, mexports, b2e)
    return (b3, mmods, mexports)

# Convenience wrapper returning the collected macro map and per-module macro table.
def xaf_collect_macros_with_mmods(items, acc):
    b2, mmods, mexports = xaf_collect_macros_with_mods(items, acc)
    return (b2, mmods)

# Convenience wrapper returning only the collected macro/def visibility map.
def xaf_collect_macros_loop(items, acc):
    b2, mmods, mexports = xaf_collect_macros_with_mods(items, acc)
    return b2

# Push the CST nodes of an item list onto an explicit traversal stack.
def xaf_push_item_nodes(items, stk):
    if (items is None):
        return stk
    else:
        return xaf_push_item_nodes(tail(items), cons(xaf_item_node(head(items)), stk))

# Push CST nodes paired with their current quasiquote nesting depth onto a traversal stack.
def xaf_push_item_nodes_qq(items, qq, stk):
    if (items is None):
        return stk
    else:
        return xaf_push_item_nodes_qq(tail(items), qq, cons(cons(xaf_item_node(head(items)), qq), stk))

# Expand a compound CST node onto the mention-search stack while updating quasiquote depth accurately.
def xaf_mentions_push_children(nd, qq, rem):
    k = al_at(nd, 0)
    if al_eq(k, sym("quote")):
        qstr = al_at(nd, 1)
        inner = xaf_item_node(al_at(nd, 2))
        if al_equal(qstr, "'"):
            if al_num_eq(qq, 0):
                return rem
            else:
                return cons(cons(inner, qq), rem)
        elif al_equal(qstr, "`"):
            return cons(cons(inner, al_wrap((qq + 1))), rem)
        elif (al_equal(qstr, ",") or al_equal(qstr, ",@")):
            return cons(cons(inner, (al_wrap((qq - 1)) if (qq > 0) else 0)), rem)
        else:
            return cons(cons(inner, qq), rem)
    elif al_eq(k, sym("vec")):
        return xaf_push_item_nodes_qq(al_at(nd, 1), qq, rem)
    elif al_eq(k, sym("dot")):
        return cons(cons(xaf_item_node(al_at(nd, 2)), qq), xaf_push_item_nodes_qq(al_at(nd, 1), qq, rem))
    elif al_eq(k, sym("list")):
        items = al_at(nd, 1)
        if (items is None):
            return rem
        else:
            hn = xaf_sym_low(xaf_item_node(head(items)))
            if al_equal(hn, "quote"):
                if al_num_eq(qq, 0):
                    return rem
                else:
                    return xaf_push_item_nodes_qq(tail(items), qq, rem)
            elif al_equal(hn, "quasiquote"):
                return xaf_push_item_nodes_qq(tail(items), al_wrap((qq + 1)), rem)
            elif (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing")):
                return xaf_push_item_nodes_qq(tail(items), (al_wrap((qq - 1)) if (qq > 0) else 0), rem)
            else:
                return xaf_push_item_nodes_qq(items, qq, rem)
    else:
        return rem

# Explicit-stack search checking whether a target symbol appears evaluated (qq=0) in a subtree.
def xaf_mentions_sym_loop(stk, target):
    if (stk is None):
        return None
    else:
        ent = head(stk)
        nd = head(ent)
        qq = tail(ent)
        rem = tail(stk)
        if al_eq(al_at(nd, 0), sym("atom")):
            if (al_num_eq(qq, 0) and al_truthy(xaf_is_sym_node(nd)) and al_equal(al_at(nd, 2), target)):
                return True
            else:
                return xaf_mentions_sym_loop(rem, target)
        else:
            return xaf_mentions_sym_loop(xaf_mentions_push_children(nd, qq, rem), target)

# Determine if a CST subtree references a symbol in evaluated position (guarding against capture).
def xaf_mentions_sym(nd, target):
    return xaf_mentions_sym_loop([cons(nd, 0)], target)

# Explicit-stack search checking if any symbol from a map appears evaluated in a subtree.
def xaf_mentions_any_loop(stk, tmap):
    if (stk is None):
        return None
    else:
        ent = head(stk)
        nd = head(ent)
        qq = tail(ent)
        rem = tail(stk)
        if al_eq(al_at(nd, 0), sym("atom")):
            if (al_num_eq(qq, 0) and al_truthy(xaf_is_sym_node(nd)) and (al_at(nd, 2) in tmap)):
                return True
            else:
                return xaf_mentions_any_loop(rem, tmap)
        else:
            return xaf_mentions_any_loop(xaf_mentions_push_children(nd, qq, rem), tmap)

# Determine if a CST subtree references any symbol in a set (used for parallel-let safety).
def xaf_mentions_any(nd, tmap):
    if al_num_eq(al_len(tmap), 0):
        return None
    else:
        return xaf_mentions_any_loop([cons(nd, 0)], tmap)

# t if nd contains (at quasiquote depth 0, outside quotes) a call whose head is a user/opaque macro.
# Such calls may expand to arbitrary symbols, so textual capture checks are unsound.
def xaf_has_user_mac_call_loop(stk, bound):
    if (stk is None):
        return None
    else:
        ent = head(stk)
        nd = head(ent)
        qq = tail(ent)
        rem = tail(stk)
        k = al_at(nd, 0)
        if (al_eq(k, sym("list")) and al_num_eq(qq, 0)):
            items = al_at(nd, 1)
            hn = (xaf_sym_low(xaf_item_node(head(items))) if pairp(items) else None)
            if al_equal(hn, "quote"):
                return xaf_has_user_mac_call_loop(rem, bound)
            elif al_truthy(xaf_is_user_mac_p(hn, bound)):
                return True
            else:
                return xaf_has_user_mac_call_loop(xaf_mentions_push_children(nd, qq, rem), bound)
        elif (al_eq(k, sym("quote")) or
            al_eq(k, sym("vec")) or
            al_eq(k, sym("dot")) or
            al_eq(k, sym("list"))):
            return xaf_has_user_mac_call_loop(xaf_mentions_push_children(nd, qq, rem), bound)
        else:
            return xaf_has_user_mac_call_loop(rem, bound)

# Check whether an expression contains an unquoted user/opaque macro call whose expansion could capture variables.
def xaf_has_user_mac_call_p(nd, bound):
    return xaf_has_user_mac_call_loop([cons(nd, 0)], bound)

# Check whether any item in a list contains an unquoted user or opaque macro call.
def xaf_items_have_user_mac_call_p(items, bound):
    if (items is None):
        return None
    elif al_truthy(xaf_has_user_mac_call_p(xaf_item_node(head(items)), bound)):
        return True
    else:
        return xaf_items_have_user_mac_call_p(tail(items), bound)

# t if nd contains (anywhere, including inside quotes) a compiler-internal __xa*/__xam* symbol.
def xaf_has_internal_sym_loop(stk):
    if (stk is None):
        return None
    else:
        nd = head(stk)
        rem = tail(stk)
        k = al_at(nd, 0)
        if al_eq(k, sym("atom")):
            low = al_at(nd, 2)
            if (al_truthy(xaf_is_sym_node(nd)) and
                (al_len(low) >= 4) and
                al_truthy(string_eq_at(low, 0, "__xa"))):
                return True
            else:
                return xaf_has_internal_sym_loop(rem)
        elif al_eq(k, sym("quote")):
            return xaf_has_internal_sym_loop(cons(xaf_item_node(al_at(nd, 2)), rem))
        elif (al_eq(k, sym("list")) or al_eq(k, sym("vec"))):
            return xaf_has_internal_sym_loop(xaf_push_item_nodes(al_at(nd, 1), rem))
        elif al_eq(k, sym("dot")):
            return xaf_has_internal_sym_loop(cons(xaf_item_node(al_at(nd, 2)), xaf_push_item_nodes(al_at(nd, 1), rem)))
        else:
            return xaf_has_internal_sym_loop(rem)

# Check whether any item in a list references compiler-internal `__xa*` symbols.
def xaf_items_have_internal_sym_p(items):
    return xaf_has_internal_sym_loop(xaf_push_item_nodes(items, None))

# Test whether any item in a list references a given symbol in evaluated position.
def xaf_items_mention_sym(items, target):
    if (items is None):
        return None
    elif al_truthy(xaf_mentions_sym(xaf_item_node(head(items)), target)):
        return True
    else:
        return xaf_items_mention_sym(tail(items), target)

# Check whether a node is an atom or simple quote that cannot have evaluation side effects.
def xaf_pure_atom_p(nd):
    k = al_at(nd, 0)
    if al_eq(k, sym("atom")):
        return True
    elif al_eq(k, sym("quote")):
        return al_equal(al_at(nd, 1), "'")
    elif (al_eq(k, sym("list")) and al_equal(xaf_list_head_low(nd), "quote")):
        return True
    else:
        return None

# Verify that all intermediate arguments in a nested call are pure atoms so unwrapping preserves evaluation order.
def xaf_all_pure_atoms_p(items: list[list[Any]]) -> bool:
    return xaf_all_p(items, (lambda it: xaf_pure_atom_p(xaf_item_node(it))))

# Recognize pure constant literals (nil, t, numbers, strings, quoted atoms) safe to deduplicate in guards.
def xaf_pure_literal_p(nd):
    k = al_at(nd, 0)
    if al_eq(k, sym("atom")):
        raw = al_at(nd, 1)
        low = al_at(nd, 2)
        return (
            True
            if al_equal(low, "nil")
            else (
                True
                if al_equal(low, "t")
                else (True if ((al_len(raw) > 0) and al_num_eq(al_at(raw, 0), 34)) else xaf_atom_is_num_p(raw))
            )
        )
    elif al_eq(k, sym("quote")):
        return (al_equal(al_at(nd, 1), "'") and al_eq(al_at(xaf_item_node(al_at(nd, 2)), 0), sym("atom")))
    elif (al_eq(k, sym("list")) and
        al_equal(xaf_list_head_low(nd), "quote") and
        al_num_eq(xaf_list_len(al_at(nd, 1)), 2)):
        return al_eq(al_at(xaf_item_node(head(tail(al_at(nd, 1)))), 0), sym("atom"))
    else:
        return None

# Recursively compare two item lists for structural AST equality ignoring comments and spans.
def xaf_node_struct_eq_list(xs, ys):
    if ((xs is None) and (ys is None)):
        return True
    elif ((xs is None) or (ys is None)):
        return None
    elif al_truthy(xaf_node_struct_eq(xaf_item_node(head(xs)), xaf_item_node(head(ys)))):
        return xaf_node_struct_eq_list(tail(xs), tail(ys))
    else:
        return None

# Compare two CST nodes for canonical structural equality (using lowercased symbol keys and atom-kind parity).
def xaf_node_struct_eq(a, b):
    ka = al_at(a, 0)
    kb = al_at(b, 0)
    if (not al_eq(ka, kb)):
        return None
    elif al_eq(ka, sym("atom")):
        return (al_eq(xaf_is_sym_node(a), xaf_is_sym_node(b)) and al_equal(al_at(a, 2), al_at(b, 2)))
    elif al_eq(ka, sym("quote")):
        return (
            xaf_node_struct_eq(xaf_item_node(al_at(a, 2)), xaf_item_node(al_at(b, 2)))
            if al_equal(al_at(a, 1), al_at(b, 1))
            else None
        )
    elif (al_eq(ka, sym("list")) or al_eq(ka, sym("vec"))):
        return xaf_node_struct_eq_list(al_at(a, 1), al_at(b, 1))
    elif al_eq(ka, sym("dot")):
        return (
            xaf_node_struct_eq(xaf_item_node(al_at(a, 2)), xaf_item_node(al_at(b, 2)))
            if al_truthy(xaf_node_struct_eq_list(al_at(a, 1), al_at(b, 1)))
            else None
        )
    else:
        return None

# Extract the bound variable name from either a plain `x` or typed `(x Type)` binding LHS.
def xaf_bnd_lhs_sym(bnd_nd):
    if (al_eq(al_at(bnd_nd, 0), sym("list")) and al_num_eq(xaf_list_len(al_at(bnd_nd, 1)), 2)):
        lhs = xaf_item_node(head(al_at(bnd_nd, 1)))
        if al_truthy(xaf_is_sym_node(lhs)):
            return al_at(lhs, 2)
        elif (al_eq(al_at(lhs, 0), sym("list")) and
            pairp(al_at(lhs, 1)) and
            al_truthy(xaf_is_sym_node(xaf_item_node(head(al_at(lhs, 1)))))):
            return al_at(xaf_item_node(head(al_at(lhs, 1))), 2)
        else:
            return None
    else:
        return None

# Extract the bound variable name only when the binding LHS is an untyped plain symbol.
def xaf_bnd_plain_sym(bnd_nd):
    if (al_eq(al_at(bnd_nd, 0), sym("list")) and al_num_eq(xaf_list_len(al_at(bnd_nd, 1)), 2)):
        lhs = xaf_item_node(head(al_at(bnd_nd, 1)))
        if al_truthy(xaf_is_sym_node(lhs)):
            return al_at(lhs, 2)
        else:
            return None
    else:
        return None

# Return the RHS expression item of a two-element `(lhs rhs)` let-binding node.
def xaf_bnd_rhs_item(bnd_nd):
    return head(tail(al_at(bnd_nd, 1)))

# Verify that a let-binding node is a well-formed 2-element list with a recognizable LHS symbol.
def xaf_bnd_valid_p(bnd_nd):
    return (
        al_eq(al_at(bnd_nd, 0), sym("list")) and
        (
            al_bool(al_num_eq(xaf_list_len(al_at(bnd_nd, 1)), 2)) and
            al_bool((not (xaf_bnd_lhs_sym(bnd_nd) is None)))
        )
    )

# Ensure every binding in a let/let* header is well-formed before attempting flattening.
def xaf_all_bnds_valid_p(bitems: list[list[Any]]) -> bool:
    return xaf_all_p(bitems, (lambda it: xaf_bnd_valid_p(xaf_item_node(it))))

# Walk parallel `let` bindings checking that no RHS or typed-binder annotation mentions an earlier binder in the same header.
def xaf_par_let_seq_safe_loop(bitems, seen, bound):
    if (bitems is None):
        return True
    else:
        bnd = xaf_item_node(head(bitems))
        nm = xaf_bnd_lhs_sym(bnd)
        lhs = xaf_item_node(head(al_at(bnd, 1)))
        lhs_tys = (tail(al_at(lhs, 1)) if (al_eq(al_at(lhs, 0), sym("list")) and pairp(al_at(lhs, 1))) else None)
        rhs = xaf_item_node(xaf_bnd_rhs_item(bnd))
        if (al_truthy(xaf_mentions_any(rhs, seen)) or
            al_truthy(xaf_any_p(lhs_tys, (lambda it: xaf_mentions_any(xaf_item_node(it), seen)))) or
            ((al_len(seen) > 0) and
                (al_truthy(xaf_has_user_mac_call_p(rhs, bound)) or
                    al_truthy(xaf_items_have_user_mac_call_p(lhs_tys, bound))))):
            return None
        else:
            return xaf_par_let_seq_safe_loop(tail(bitems), (seen if (nm is None) else map_put(seen, nm, True)), bound)

# Decide whether a parallel `let` can be safely converted to sequential `let*` without changing scoping.
def xaf_par_let_seq_safe_p(bitems, bound):
    if ((bitems is None) or (tail(bitems) is None)):
        return True
    else:
        return xaf_par_let_seq_safe_loop(bitems, {}, bound)

# Distinguish effect capability markers (`!io`, `!fs`, `!ffi`, etc.) from linear/unique `!Type` annotations.
def xaf_cap_sym_p(s):
    return (
        al_equal(s, "!io") or
        (
            al_equal(s, "!fs") or
            (
                al_equal(s, "!fs-ro") or
                (
                    al_equal(s, "!fs-rw") or
                    (
                        al_equal(s, "!net") or
                        (
                            al_equal(s, "!exec") or
                            (
                                al_equal(s, "!actors") or
                                (
                                    al_equal(s, "!jit") or
                                    (al_equal(s, "!try") or (al_equal(s, "!dyn") or (al_equal(s, "!ffi") or al_equal(s, "!pure"))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Recognize built-in Alien type names and keywords so unresolved external types can be distinguished.
def xaf_is_builtin_type_name_p(s):
    return (
        al_equal(s, "any") or
        (
            al_equal(s, "t") or
            (
                al_equal(s, "nil") or
                (
                    al_equal(s, "_") or
                    (
                        al_equal(s, "i64") or
                        (
                            al_equal(s, "int") or
                            (
                                al_equal(s, "fixnum") or
                                (
                                    al_equal(s, "num") or
                                    (
                                        al_equal(s, "number") or
                                        (
                                            al_equal(s, "f64") or
                                            (
                                                al_equal(s, "float") or
                                                (
                                                    al_equal(s, "bool") or
                                                    (
                                                        al_equal(s, "boolean") or
                                                        (
                                                            al_equal(s, "str") or
                                                            (
                                                                al_equal(s, "string") or
                                                                (
                                                                    al_equal(s, "sym") or
                                                                    (
                                                                        al_equal(s, "symbol") or
                                                                        (
                                                                            al_equal(s, "slice") or
                                                                            (
                                                                                al_equal(s, "bytes") or
                                                                                (
                                                                                    al_equal(s, "chan") or
                                                                                    (
                                                                                        al_equal(s, "f64-vec") or
                                                                                        (
                                                                                            al_equal(s, "i64-vec") or
                                                                                            (
                                                                                                al_equal(s, "f32-vec") or
                                                                                                (
                                                                                                    al_equal(s, "i32-vec") or
                                                                                                    (
                                                                                                        al_equal(s, "u8-vec") or
                                                                                                        (
                                                                                                            al_equal(s, "vec") or
                                                                                                            (
                                                                                                                al_equal(s, "vector") or
                                                                                                                (
                                                                                                                    al_equal(s, "pvec") or
                                                                                                                    (
                                                                                                                        al_equal(s, "map") or
                                                                                                                        (
                                                                                                                            al_equal(s, "record") or
                                                                                                                            (
                                                                                                                                al_equal(s, "pid") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "pair") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "list") or
                                                                                                                                        (
                                                                                                                                            al_equal(s, "?") or
                                                                                                                                            (
                                                                                                                                                al_equal(s, "or") or
                                                                                                                                                (
                                                                                                                                                    al_equal(s, "tuple") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(s, "future") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(s, "fn") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(s, "function") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(s, "values") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(s, "struct") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(s, "data") or
                                                                                                                                                                            (al_equal(s, "type") or (al_equal(s, "module") or al_equal(s, "import")))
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

# Test whether a symbol string is a non-capability linear/unique `!Type` marker.
def xaf_bang_type_sym_p(s):
    return (
        al_bool((al_len(s) > 1)) and
        (al_bool(al_num_eq(al_at(s, 0), 33)) and al_bool((not al_truthy(xaf_cap_sym_p(s)))))
    )

# Push type-argument CST nodes onto the uniqueness-resolution worklist under the caller's scope.
def xaf_push_type_items(items, tmap, tps, top_p, stk):
    if (items is None):
        return stk
    else:
        return xaf_push_type_items(tail(items), tmap, tps, top_p, cons([xaf_item_node(head(items)), tmap, tps, top_p], stk))

# Recognize nominal `struct`/`data` entries (0-arity or parameterized) in a scope type table.
def xaf_nominal_entry_p(ent):
    return (al_eq(ent, sym("nominal")) or al_eq(ent, sym("nominal-param")))

# Recognize a singleton symbol literal type (`'ok` or `(quote ok)`).
def xaf_is_singleton_type_p(nd):
    k = al_at(nd, 0)
    if al_eq(k, sym("quote")):
        return (xaf_is_sym_node(xaf_item_node(al_at(nd, 2))) if al_equal(al_at(nd, 1), "'") else None)
    elif al_eq(k, sym("list")):
        items = al_at(nd, 1)
        return (
            (
                (
                    (
                        xaf_is_sym_node(xaf_item_node(head(tail(items))))
                        if al_equal(xaf_sym_low(xaf_item_node(head(items))), "quote")
                        else None
                    )
                    if (tail(tail(items)) is None)
                    else None
                )
                if pairp(tail(items))
                else None
            )
            if pairp(items)
            else None
        )
    else:
        return None

# Check whether any item in a union type arm list is a singleton symbol literal type.
def xaf_items_have_singleton_type_p(items: list[list[Any]]) -> bool:
    return xaf_any_p(items, (lambda it: xaf_is_singleton_type_p(xaf_item_node(it))))

# Recognize built-in non-parameterized atomic base types valid as refinement bases.
def xaf_is_atomic_base_type_p(s):
    return (
        al_equal(s, "i64") or
        (
            al_equal(s, "int") or
            (
                al_equal(s, "fixnum") or
                (
                    al_equal(s, "f64") or
                    (
                        al_equal(s, "float") or
                        (
                            al_equal(s, "num") or
                            (
                                al_equal(s, "number") or
                                (
                                    al_equal(s, "str") or
                                    (
                                        al_equal(s, "string") or
                                        (
                                            al_equal(s, "bool") or
                                            (
                                                al_equal(s, "boolean") or
                                                (
                                                    al_equal(s, "sym") or
                                                    (
                                                        al_equal(s, "symbol") or
                                                        (al_equal(s, "bytes") or (al_equal(s, "slice") or al_equal(s, "any")))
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

# Recognize built-in parameterized type constructor heads (used to reject non-predicate type arguments).
def xaf_is_type_ctor_head_p(s):
    return (
        al_equal(s, "?") or
        (
            al_equal(s, "list") or
            (
                al_equal(s, "vec") or
                (
                    al_equal(s, "vector") or
                    (
                        al_equal(s, "pvec") or
                        (
                            al_equal(s, "map") or
                            (
                                al_equal(s, "record") or
                                (
                                    al_equal(s, "!record") or
                                    (
                                        al_equal(s, "pair") or
                                        (
                                            al_equal(s, "tuple") or
                                            (
                                                al_equal(s, "future") or
                                                (
                                                    al_equal(s, "fn") or
                                                    (
                                                        al_equal(s, "function") or
                                                        (
                                                            al_equal(s, "values") or
                                                            (
                                                                al_equal(s, "pid") or
                                                                (
                                                                    al_equal(s, "chan") or
                                                                    (
                                                                        al_equal(s, "f64-vec") or
                                                                        (
                                                                            al_equal(s, "i64-vec") or
                                                                            (al_equal(s, "f32-vec") or (al_equal(s, "i32-vec") or al_equal(s, "u8-vec")))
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

# Reject parameterized type constructors, keywords, and parameterized user types as refinement bases.
def xaf_is_refinement_base_sym_p(s, tmap):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    lambda ent:
                                        (True if al_eq(ent, sym("nominal")) else (None if al_eq(ent, sym("nominal-param")) else al_bool(al_num_eq(al_len(al_at(ent, 0)), 0))))
                                )(tmap.get(s))
                                if ((not (tmap is None)) and (s in tmap))
                                else True
                            )
                            if (not (al_equal(s, "or") or
                                al_equal(s, "+") or
                                al_equal(s, "-") or
                                al_equal(s, "*") or
                                al_truthy(xaf_is_type_ctor_head_p(s)) or
                                al_equal(s, "quote") or
                                al_equal(s, "quasiquote") or
                                al_equal(s, "unquote") or
                                al_equal(s, "unquote-splicing") or
                                al_equal(s, "struct") or
                                al_equal(s, "defstruct") or
                                al_equal(s, "data") or
                                al_equal(s, "type") or
                                al_equal(s, "module") or
                                al_equal(s, "import") or
                                al_equal(s, "trait") or
                                al_equal(s, "impl") or
                                al_equal(s, "->") or
                                al_equal(s, "nil") or
                                al_equal(s, "t") or
                                al_equal(s, "_")))
                            else None
                        )
                        if (not al_num_eq(al_at(s, 0), 38))
                        else None
                    )
                    if (not al_num_eq(al_at(s, 0), 33))
                    else None
                )
                if (not al_num_eq(al_at(s, 0), 58))
                else None
            )
            if (al_len(s) > 0)
            else None
        )
        if (not (s is None))
        else None
    )

# Disambiguate a Wave-T12 refinement type `(Base b p1 p2 ...)`: length >= 3, allowed base symbol,
# non-nil symbol binder, and all predicate elements are non-empty pair expressions; unknown imported
# heads additionally require the binder to occur in the predicates and reject type-constructor arms.
def xaf_is_refinement_type_p(nd, tmap):
    return (
        (
            lambda items:
                (
                    (
                        (
                            (
                                lambda base, binder, preds:
                                    (
                                        (
                                            lambda bs:
                                                (
                                                    (
                                                        (
                                                            lambda bnm:
                                                                (
                                                                    (
                                                                        (
                                                                            al_or(
                                                                                xaf_is_atomic_base_type_p(bs),
                                                                                lambda: (
                                                                                    True
                                                                                    if ((not (tmap is None)) and (bs in tmap))
                                                                                    else (
                                                                                        xaf_all_p(preds, (lambda it: (
                                                                                            lambda ph:
                                                                                                (al_bool((ph is None)) or al_bool((not al_truthy(xaf_is_type_ctor_head_p(ph)))))
                                                                                        )(xaf_list_head_low(xaf_item_node(it)))))
                                                                                        if al_truthy(xaf_items_mention_sym(preds, bnm))
                                                                                        else None
                                                                                    )
                                                                                )
                                                                            )
                                                                            if al_truthy(xaf_all_p(preds, (lambda it: (lambda pnd: (al_eq(al_at(pnd, 0), sym("list")) and pairp(al_at(pnd, 1))))(xaf_item_node(it)))))
                                                                            else None
                                                                        )
                                                                        if (not al_truthy(xaf_is_kw_sym_p(binder)))
                                                                        else None
                                                                    )
                                                                    if (not al_equal(bnm, "nil"))
                                                                    else None
                                                                )
                                                        )(al_at(binder, 2))
                                                        if al_truthy(xaf_is_sym_node(binder))
                                                        else None
                                                    )
                                                    if al_truthy(xaf_is_refinement_base_sym_p(bs, tmap))
                                                    else None
                                                )
                                        )(al_at(base, 2))
                                        if al_truthy(xaf_is_sym_node(base))
                                        else None
                                    )
                            )(xaf_item_node(head(items)), xaf_item_node(head(tail(items))), tail(tail(items)))
                            if pairp(tail(tail(items)))
                            else None
                        )
                        if pairp(tail(items))
                        else None
                    )
                    if pairp(items)
                    else None
                )
        )(al_at(nd, 1))
        if al_eq(al_at(nd, 0), sym("list"))
        else None
    )

# Check whether an untouched single-line CST node extends past the given column budget.
def xaf_node_over_col_p(nd, src, limit):
    st = xaf_node_start(nd)
    return (
        (
            (
                lambda en:
                    (
                        lambda col:
                            (
                                lambda nl:
                                    (
                                        (al_bool((nl < 0)) or al_bool((nl >= en))) and
                                        al_bool((al_wrap((col + al_wrap((en - st)))) > limit))
                                    )
                            )(bytes_find_byte(src, st, 10))
                    )(xaf_node_col(nd))
            )(xaf_node_end(nd))
            if (not (src is None))
            else None
        )
        if (st >= 0)
        else None
    )

# Return true when a parameterized type alias body can expose a type argument at top-level position.
def xaf_type_alias_arg_top_p(ebody, etps, ntmap):
    if al_truthy(xaf_is_sym_node(ebody)):
        return al_bool((al_at(ebody, 2) in etps))
    elif (al_eq(al_at(ebody, 0), sym("list")) and pairp(al_at(ebody, 1))):
        hd = xaf_item_node(head(al_at(ebody, 1)))
        if (not al_truthy(xaf_is_sym_node(hd))):
            return None
        else:
            hs = al_at(hd, 2)
            return (
                al_equal(hs, "or") or
                (
                    al_bool((not al_truthy(xaf_is_builtin_type_name_p(hs)))) and
                    al_bool((not ((not (ntmap is None)) and al_truthy(xaf_nominal_entry_p(ntmap.get(hs))))))
                )
            )
    else:
        return None

# True when a `!`-prefixed type argument names an effect variable declared by a header in this file
# (`(struct (Router !e) ...)`) rather than a linear/unique `!Type` ownership marker.
def xaf_evar_sym_p(s, evars) -> bool:
    return (al_bool((not (evars is None))) and al_bool((s in evars)))

# Search a type annotation AST (resolving local and module-scoped `(type ...)` aliases safely
# with cycle/DAG memoization) for any linear/unique `!Type` ownership marker.
def xaf_node_has_bang_type_loop(stk, all_tmaps, has_ext_imp, evars, seen):
    if (stk is None):
        return None
    else:
        fr = head(stk)
        rem = tail(stk)
        nd = al_at(fr, 0)
        tmap = al_at(fr, 1)
        tps = al_at(fr, 2)
        top_p = al_at(fr, 3)
        k = al_at(nd, 0)
        if al_truthy(xaf_is_sym_node(nd)):
            s = al_at(nd, 2)
            if al_truthy(xaf_bang_type_sym_p(s)):
                if al_truthy(xaf_evar_sym_p(s, evars)):
                    return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
                else:
                    return True
            elif ((not (tps is None)) and (s in tps)):
                return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
            elif ((not (tmap is None)) and (s in tmap)):
                ent = tmap.get(s)
                if (al_truthy(xaf_nominal_entry_p(ent)) or (al_len(al_at(ent, 0)) > 0)):
                    return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
                else:
                    eowner = al_at(ent, 2)
                    ckey = (str(al_len(eowner)) + ":" + eowner + ":" + al_at(ent, 3))
                    if (ckey in seen):
                        return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
                    else:
                        ntmap = (tmap if (all_tmaps is None) else al_map_get_or(all_tmaps, eowner, tmap))
                        return xaf_node_has_bang_type_loop(cons([al_at(ent, 1), ntmap, al_at(ent, 0), top_p], rem), all_tmaps, has_ext_imp, evars, map_put(seen, ckey, True))
            elif (al_truthy(top_p) and al_truthy(has_ext_imp) and (not al_truthy(xaf_is_builtin_type_name_p(s)))):
                return True
            else:
                return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
        elif al_eq(k, sym("list")):
            items = al_at(nd, 1)
            if (items is None):
                return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
            else:
                hd_nd = xaf_item_node(head(items))
                args = tail(items)
                if (not al_truthy(xaf_is_sym_node(hd_nd))):
                    return xaf_node_has_bang_type_loop(xaf_push_type_items(items, tmap, tps, None, rem), all_tmaps, has_ext_imp, evars, seen)
                else:
                    hs = al_at(hd_nd, 2)
                    if al_truthy(xaf_bang_type_sym_p(hs)):
                        return True
                    elif (al_equal(hs, "struct") or
                        al_equal(hs, "fn") or
                        al_equal(hs, "function") or
                        al_equal(hs, "quote")):
                        return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
                    elif al_truthy(xaf_is_refinement_type_p(nd, tmap)):
                        return xaf_node_has_bang_type_loop(cons([hd_nd, tmap, tps, top_p], rem), all_tmaps, has_ext_imp, evars, seen)
                    elif ((not ((not (tps is None)) and (hs in tps))) and (not (tmap is None)) and (hs in tmap)):
                        ent = tmap.get(hs)
                        if al_truthy(xaf_nominal_entry_p(ent)):
                            return xaf_node_has_bang_type_loop(xaf_push_type_items(args, tmap, tps, None, rem), all_tmaps, has_ext_imp, evars, seen)
                        else:
                            etps = al_at(ent, 0)
                            ebody = al_at(ent, 1)
                            eowner = al_at(ent, 2)
                            ntmap = (tmap if (all_tmaps is None) else al_map_get_or(all_tmaps, eowner, tmap))
                            arg_top = (xaf_type_alias_arg_top_p(ebody, etps, ntmap) if al_truthy(top_p) else None)
                            rem1 = xaf_push_type_items(args, tmap, tps, arg_top, rem)
                            ckey = (str(al_len(eowner)) + ":" + eowner + ":" + al_at(ent, 3))
                            if (ckey in seen):
                                return xaf_node_has_bang_type_loop(rem1, all_tmaps, has_ext_imp, evars, seen)
                            else:
                                return xaf_node_has_bang_type_loop(cons([ebody, ntmap, etps, top_p], rem1), all_tmaps, has_ext_imp, evars, map_put(seen, ckey, True))
                    elif (al_truthy(top_p) and
                        al_truthy(has_ext_imp) and
                        (not ((not (tps is None)) and (hs in tps))) and
                        (not al_truthy(xaf_is_builtin_type_name_p(hs)))):
                        return True
                    else:
                        return xaf_node_has_bang_type_loop(xaf_push_type_items(args, tmap, tps, (top_p if al_equal(hs, "or") else None), rem), all_tmaps, has_ext_imp, evars, seen)
        else:
            return xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)

# Walk the CST list spines to find uniqueness annotations or imports without a work cell per token.
# local
def xaf_items_have_uq_or_imp_loop(items: list[list[Any]], stack: list[list[list[Any]]]) -> bool:
    if (items is None):
        return (xaf_items_have_uq_or_imp_loop(head(stack), tail(stack)) if pairp(stack) else None)
    else:
        nd = xaf_item_node(head(items))
        rest = tail(items)
        kind = al_at(nd, 0)
        if al_eq(kind, sym("list")):
            children = al_at(nd, 1)
            if (children is None):
                return xaf_items_have_uq_or_imp_loop(rest, stack)
            elif al_equal(xaf_sym_low(xaf_item_node(head(children))), "import"):
                return True
            else:
                return xaf_items_have_uq_or_imp_loop(children, (stack if (rest is None) else cons(rest, stack)))
        elif (al_eq(kind, sym("atom")) and
            al_truthy(al_at(nd, 6)) and
            al_truthy((
                lambda name:
                    (
                        al_bool((al_len(name) > 1)) and
                        (al_bool(al_num_eq(al_at(name, 0), 33)) and al_bool((not al_truthy(xaf_cap_sym_p(name)))))
                    )
            )(al_at(nd, 2)))):
            return True
        else:
            return xaf_items_have_uq_or_imp_loop(rest, stack)

# Check whether a typed binding or parameter carries (directly or via `(type ...)` aliases) a unique `!Type` annotation.
def xaf_lhs_is_uniq_p(lhs_nd, bmap):
    return (
        (
            (
                (
                    lambda tmap, all_tmaps, fn_tps, evars, has_ext:
                        xaf_node_has_bang_type_loop([[xaf_item_node(head(tail(al_at(lhs_nd, 1)))), tmap, fn_tps, True]], all_tmaps, has_ext, evars, {})
                )((None if (bmap is None) else bmap.get("__xaf_types__")), (None if (bmap is None) else bmap.get("__xaf_mtypes__")), (None if (bmap is None) else bmap.get("__xaf_fn_tparams__")), (None if (bmap is None) else bmap.get("__xaf_evars__")), (
                        al_bool((not (bmap is None))) and
                        al_bool((not (al_map_get_or(bmap, sym("__xaf_ext_imp__"), None) is None)))
                    ))
                if pairp(tail(al_at(lhs_nd, 1)))
                else None
            )
            if pairp(al_at(lhs_nd, 1))
            else None
        )
        if al_eq(al_at(lhs_nd, 0), sym("list"))
        else None
    )

# Record function/lambda/bind parameter names (tagging unique `!Type` and Wave-T18 `&` borrow params like unique ones,
# so no `->>` fold threads through them, and skipping `&rest`) in the lexical scope map.
def xaf_bind_params_map(pitems, bmap):
    if (pitems is None):
        return bmap
    else:
        pn = xaf_item_node(head(pitems))
        if al_truthy(xaf_is_sym_node(pn)):
            s = al_at(pn, 2)
            return xaf_bind_params_map(tail(pitems), (bmap if al_equal(s, "&rest") else map_put(bmap, s, True)))
        elif (al_eq(al_at(pn, 0), sym("list")) and
            pairp(al_at(pn, 1)) and
            al_truthy(xaf_is_sym_node(xaf_item_node(head(al_at(pn, 1)))))):
            nm = al_at(xaf_item_node(head(al_at(pn, 1))), 2)
            if al_equal(nm, "&rest"):
                return xaf_bind_params_map(tail(pitems), bmap)
            else:
                tag = (
                    sym("uniq")
                    if (al_truthy(xaf_lhs_is_uniq_p(pn, bmap)) or al_truthy(xaf_t18c_bor_param_p(pn)))
                    else True
                )
                return xaf_bind_params_map(tail(pitems), map_put(bmap, nm, tag))
        else:
            return xaf_bind_params_map(tail(pitems), bmap)

# Record let-binding LHS names (tagging unique `!Type` bindings) in the lexical scope map.
def xaf_bind_let_bnds_map(bitems, bmap):
    if (bitems is None):
        return bmap
    else:
        bnd = xaf_item_node(head(bitems))
        nm = xaf_bnd_lhs_sym(bnd)
        if (nm is None):
            return xaf_bind_let_bnds_map(tail(bitems), bmap)
        else:
            lhs_nd = xaf_item_node(head(al_at(bnd, 1)))
            tag = (sym("uniq") if al_truthy(xaf_lhs_is_uniq_p(lhs_nd, bmap)) else True)
            return xaf_bind_let_bnds_map(tail(bitems), map_put(bmap, nm, tag))

# Record let-binding LHS names as shadowed in the lexical scope map.
def xaf_bind_bnds_map(bitems, bmap):
    if (bitems is None):
        return bmap
    else:
        nm = xaf_bnd_lhs_sym(xaf_item_node(head(bitems)))
        return xaf_bind_bnds_map(tail(bitems), (bmap if (nm is None) else map_put(bmap, nm, True)))

# Filter blank-line entries out of trivia lists, retaining only actual comment entries.
def xaf_strip_blank_triv(triv, acc):
    if (triv is None):
        return reverse(acc)
    elif al_eq(head(head(triv)), sym("cmt")):
        return xaf_strip_blank_triv(tail(triv), cons(head(triv), acc))
    else:
        return xaf_strip_blank_triv(tail(triv), acc)

# Attach relocated comments to the front of a CST item's leading trivia so comments survive rewrites.
def xaf_prepend_triv_to_item(extra, it):
    if (extra is None):
        return it
    else:
        return xaf_mk_item(xaf_append(extra, xaf_item_triv(it)), xaf_item_node(it), xaf_item_eol(it))

# Collect both leading and EOL comments from an absorbed wrapper item for lossless relocation.
def xaf_item_extra_cmts(it):
    lead = xaf_strip_blank_triv(xaf_item_triv(it), None)
    eol = xaf_item_eol(it)
    if (al_len(eol) > 0):
        return xaf_append(lead, [cons(sym("cmt"), eol)])
    else:
        return lead

# Create a synthetic symbol CST item with no trivia for newly synthesized form heads.
def xaf_mk_sym_item(name):
    return xaf_mk_item(None, [sym("atom"), name, string_downcase(name), -1, -1, -1, True], "")

# Create a synthetic list CST node (start=-1) that will be formatted by the emitter.
def xaf_mk_list_node(items, trail):
    return [sym("list"), items, trail, -1, -1, -1]

# Create a synthetic type-position singleton `(or ...)` list node tagged for 88-column layout.
def xaf_mk_type_or_node(items, trail):
    return [sym("list"), items, trail, -1, -1, -1, sym("type-or")]

# Split a non-empty list into its leading prefix elements and its final element.
def xaf_split_last_loop[A](xs: list[A], acc: list[A]):
    if (tail(xs) is None):
        return (reverse(acc), head(xs))
    else:
        return xaf_split_last_loop(tail(xs), cons(head(xs), acc))

# Check whether a CST item carries any leading or end-of-line comments.
def xaf_item_has_cmts_p(it: list[Any]) -> bool:
    return (
        al_bool((not (xaf_strip_blank_triv(xaf_item_triv(it), None) is None))) or
        al_bool((al_len(xaf_item_eol(it)) > 0))
    )

# Check whether any item in a list carries comments that would be lost or reordered by a rewrite.
def xaf_items_have_cmts_p(items: list[list[Any]]) -> bool:
    return xaf_any_p(items, xaf_item_has_cmts_p)

# Match call (fn a1 ... ak target) or nested pure-arg (fn1 a... (fn2 b... target))
# where target does not occur in intermediate args and comments will not be dropped/reordered.
# Returns (values t step-pairs-list) in execution order, or (values nil nil).
def xaf_match_thread_step(nd, target, allow_unwrap, bound):
    if ((not al_eq(al_at(nd, 0), sym("list"))) or
        (not (xaf_strip_blank_triv(al_at(nd, 2), None) is None))):
        return (None, None)
    else:
        items = al_at(nd, 1)
        if ((items is None) or (tail(items) is None)):
            return (None, None)
        else:
            hd_it = head(items)
            hd_nd = xaf_item_node(hd_it)
            hn = xaf_sym_low(hd_nd)
            if ((hn is None) or
                al_equal(hn, target) or
                al_truthy(xaf_thread_bad_head_p(hn)) or
                al_truthy(xaf_is_user_mac_p(hn, bound)) or
                al_truthy(xaf_has_kw_arg_p(tail(items))) or
                al_truthy(xaf_item_has_cmts_p(hd_it))):
                return (None, None)
            else:
                mid, last_it = xaf_split_last_loop(tail(items), None)
                last_nd = xaf_item_node(last_it)
                if (al_truthy(xaf_items_mention_sym(mid, target)) or
                    al_truthy(xaf_items_have_user_mac_call_p(mid, bound)) or
                    al_truthy(xaf_item_has_cmts_p(last_it))):
                    return (None, None)
                elif (al_truthy(xaf_is_sym_node(last_nd)) and al_equal(al_at(last_nd, 2), target)):
                    step_nd = (hd_nd if (mid is None) else xaf_mk_list_node(cons(xaf_mk_item(None, hd_nd, ""), mid), None))
                    return (True, [cons(None, step_nd)])
                elif (al_truthy(allow_unwrap) and
                    (not al_equal(hn, "f64-vec-axpy")) and
                    al_eq(al_at(last_nd, 0), sym("list")) and
                    al_truthy(xaf_all_pure_atoms_p(mid)) and
                    (not al_truthy(xaf_items_have_cmts_p(mid)))):
                    ok, inner_pairs = xaf_match_thread_step(last_nd, target, allow_unwrap, bound)
                    if (ok is None):
                        return (None, None)
                    else:
                        step_nd = (hd_nd if (mid is None) else xaf_mk_list_node(cons(xaf_mk_item(None, hd_nd, ""), mid), None))
                        return (True, xaf_append(inner_pairs, [cons(None, step_nd)]))
                else:
                    return (None, None)

# Convert matched thread-step nodes into CST items, attaching absorbed leading and EOL comments.
def xaf_pairs_to_step_items(pairs, lead_cmts, tail_eol, firstp, acc):
    if (pairs is None):
        return reverse(acc)
    else:
        p = head(pairs)
        extra = head(p)
        nd = tail(p)
        triv = (xaf_append(lead_cmts, extra) if al_truthy(firstp) else extra)
        eol = (tail_eol if (tail(pairs) is None) else "")
        it = xaf_mk_item(triv, nd, eol)
        return xaf_pairs_to_step_items(tail(pairs), lead_cmts, tail_eol, None, cons(it, acc))

# Walk bindings backwards from body to find longest sound thread-last suffix.
# rbitems: reversed list of binding items (b_N, b_{N-1}, ...)
# cur-step-items: accumulated step items (in forward order)
# absorbed: number of bindings absorbed so far
# Returns (values prefix-bitems-rev init-item steps-items absorbed-cnt)
def xaf_thread_suffix_loop(rbitems, cur_var, cur_step_items, absorbed, allow_unwrap, bound):
    if (rbitems is None):
        return (None, None, cur_step_items, absorbed)
    else:
        bi = head(rbitems)
        bnd = xaf_item_node(bi)
        vnm = xaf_bnd_plain_sym(bnd)
        if ((vnm is None) or (not al_equal(vnm, cur_var))):
            return (rbitems, None, cur_step_items, absorbed)
        else:
            lhs_it = head(al_at(bnd, 1))
            rhs_it = xaf_bnd_rhs_item(bnd)
            rhs_nd = xaf_item_node(rhs_it)
            rem_rb = tail(rbitems)
            b_pre = xaf_append(xaf_strip_blank_triv(xaf_item_triv(bi), None), xaf_item_extra_cmts(lhs_it))
            b_post = xaf_append(xaf_strip_blank_triv(al_at(bnd, 2), None), ([cons(sym("cmt"), xaf_item_eol(bi))] if (al_len(xaf_item_eol(bi)) > 0) else None))
            steps_post = (
                cons(xaf_prepend_triv_to_item(b_post, head(cur_step_items)), tail(cur_step_items))
                if (pairp(cur_step_items) and (not (b_post is None)))
                else cur_step_items
            )
            if (rem_rb is None):
                return (None, xaf_prepend_triv_to_item(b_pre, rhs_it), steps_post, al_wrap((absorbed + 1)))
            else:
                prev_bnd = xaf_item_node(head(rem_rb))
                prev_var = xaf_bnd_plain_sym(prev_bnd)
                if (prev_var is None):
                    return (rem_rb, xaf_prepend_triv_to_item(b_pre, rhs_it), steps_post, al_wrap((absorbed + 1)))
                else:
                    ok, st_pairs = xaf_match_thread_step(rhs_nd, prev_var, allow_unwrap, bound)
                    if ((ok is None) or
                        ((not al_equal(prev_var, cur_var)) and
                            (al_truthy(xaf_items_mention_sym(steps_post, prev_var)) or
                                al_truthy(xaf_items_have_user_mac_call_p(steps_post, bound))))):
                        return (rem_rb, xaf_prepend_triv_to_item(b_pre, rhs_it), steps_post, al_wrap((absorbed + 1)))
                    else:
                        lead = xaf_append(b_pre, xaf_strip_blank_triv(xaf_item_triv(rhs_it), None))
                        new_its = xaf_pairs_to_step_items(st_pairs, lead, xaf_item_eol(rhs_it), True, None)
                        return xaf_thread_suffix_loop(rem_rb, prev_var, xaf_append(new_its, steps_post), al_wrap((absorbed + 1)), allow_unwrap, bound)

# Return the peelable leaf symbol key if an initial call peels safely to a non-unique symbol
# without reordering side effects, borrows, or comments; otherwise nil.
def xaf_peel_leaf_safe_sym(nd, bound):
    if al_truthy(xaf_is_sym_node(nd)):
        s = al_at(nd, 2)
        if al_eq(bound.get(s), sym("uniq")):
            return None
        else:
            return s
    elif (al_eq(al_at(nd, 0), sym("list")) and
        (xaf_strip_blank_triv(al_at(nd, 2), None) is None) and
        pairp(al_at(nd, 1)) and
        pairp(tail(al_at(nd, 1)))):
        items = al_at(nd, 1)
        hd_it = head(items)
        hn = xaf_sym_low(xaf_item_node(hd_it))
        if ((hn is None) or
            al_equal(hn, "f64-vec-axpy") or
            al_truthy(xaf_thread_bad_head_p(hn)) or
            al_truthy(xaf_is_user_mac_p(hn, bound)) or
            al_truthy(xaf_has_kw_arg_p(tail(items))) or
            al_truthy(xaf_item_has_cmts_p(hd_it))):
            return None
        else:
            mid, last_it = xaf_split_last_loop(tail(items), None)
            if (al_truthy(xaf_all_pure_atoms_p(mid)) and
                (not al_truthy(xaf_items_have_cmts_p(mid))) and
                (not al_truthy(xaf_item_has_cmts_p(last_it)))):
                leaf = xaf_peel_leaf_safe_sym(xaf_item_node(last_it), bound)
                if ((not (leaf is None)) and (not al_truthy(xaf_items_mention_sym(mid, leaf)))):
                    return leaf
                else:
                    return None
            else:
                return None
    else:
        return None

# Optionally peel init-item = (fn a1 ... ak init0) -> init0 + (fn a1 ... ak)
# recursively while evaluation order, borrow/consume order, comment order, and !T uniqueness are preserved.
def xaf_maybe_peel_init(init_it, steps, bound, allow_nested):
    nd = xaf_item_node(init_it)
    if ((not al_eq(al_at(nd, 0), sym("list"))) or
        (not (xaf_strip_blank_triv(al_at(nd, 2), None) is None))):
        return (init_it, steps)
    else:
        items = al_at(nd, 1)
        if ((items is None) or (tail(items) is None)):
            return (init_it, steps)
        else:
            hd_it = head(items)
            hd_nd = xaf_item_node(hd_it)
            hn = xaf_sym_low(hd_nd)
            if ((hn is None) or
                al_equal(hn, "f64-vec-axpy") or
                al_truthy(xaf_thread_bad_head_p(hn)) or
                al_truthy(xaf_is_user_mac_p(hn, bound)) or
                al_truthy(xaf_has_kw_arg_p(tail(items))) or
                al_truthy(xaf_item_has_cmts_p(hd_it))):
                return (init_it, steps)
            else:
                mid, last_it = xaf_split_last_loop(tail(items), None)
                last_nd = xaf_item_node(last_it)
                ok_sym = (
                    (
                        al_bool((not al_eq(bound.get(al_at(last_nd, 2)), sym("uniq")))) and
                        (
                            al_bool((not al_truthy(xaf_items_mention_sym(mid, al_at(last_nd, 2))))) and
                            al_bool((not al_truthy(xaf_items_have_user_mac_call_p(mid, bound))))
                        )
                    )
                    if al_truthy(xaf_is_sym_node(last_nd))
                    else None
                )
                nest_leaf = (
                    xaf_peel_leaf_safe_sym(last_nd, bound)
                    if (al_truthy(allow_nested) and
                        al_eq(al_at(last_nd, 0), sym("list")) and
                        al_truthy(xaf_all_pure_atoms_p(mid)))
                    else None
                )
                ok_nest = (
                    al_bool((not (nest_leaf is None))) and
                    al_bool((not al_truthy(xaf_items_mention_sym(mid, nest_leaf))))
                )
                if ((al_truthy(ok_sym) or al_truthy(ok_nest)) and
                    (not al_truthy(xaf_item_has_cmts_p(last_it))) and
                    (not al_truthy(xaf_items_have_cmts_p(mid)))):
                    init_cmts = xaf_strip_blank_triv(xaf_item_triv(init_it), None)
                    st_nd = (hd_nd if (mid is None) else xaf_mk_list_node(cons(xaf_mk_item(None, hd_nd, ""), mid), None))
                    st_it = xaf_mk_item(None, st_nd, xaf_item_eol(init_it))
                    new_init = xaf_mk_item(init_cmts, last_nd, "")
                    return xaf_maybe_peel_init(new_init, cons(st_it, steps), bound, allow_nested)
                else:
                    return (init_it, steps)

# Match body against last-var: either a normal call (fn ... last-var) OR an existing (->> init s1 ...)
# where init is last-var (or matches last-var) and last-var does not occur in s1...
def xaf_match_thread_body(body_it, last_var, allow_unwrap, bound):
    bnd = xaf_item_node(body_it)
    if (al_equal(xaf_list_head_low(bnd), "->>") and
        pairp(tail(al_at(bnd, 1))) and
        (not al_truthy(xaf_item_has_cmts_p(head(al_at(bnd, 1)))))):
        args = tail(al_at(bnd, 1))
        init_it = head(args)
        init_nd = xaf_item_node(init_it)
        steps = tail(args)
        blead = xaf_strip_blank_triv(xaf_item_triv(body_it), None)
        beol = ([cons(sym("cmt"), xaf_item_eol(body_it))] if (al_len(xaf_item_eol(body_it)) > 0) else None)
        btr = xaf_append(xaf_strip_blank_triv(al_at(bnd, 2), None), beol)
        if (al_truthy(xaf_items_mention_sym(steps, last_var)) or
            al_truthy(xaf_items_have_user_mac_call_p(steps, bound))):
            return (None, None, None)
        elif (al_truthy(xaf_is_sym_node(init_nd)) and al_equal(al_at(init_nd, 2), last_var) and pairp(steps)):
            icmts = xaf_append(blead, xaf_item_extra_cmts(init_it))
            steps2 = cons(xaf_prepend_triv_to_item(icmts, head(steps)), tail(steps))
            return (True, steps2, btr)
        else:
            ok, bpairs = xaf_match_thread_step(init_nd, last_var, allow_unwrap, bound)
            if (ok is None):
                return (None, None, None)
            else:
                ilead = xaf_append(blead, xaf_strip_blank_triv(xaf_item_triv(init_it), None))
                psteps = xaf_pairs_to_step_items(bpairs, ilead, xaf_item_eol(init_it), True, None)
                return (True, xaf_append(psteps, steps), btr)
    else:
        ok, bpairs = xaf_match_thread_step(bnd, last_var, allow_unwrap, bound)
        if (ok is None):
            return (None, None, None)
        else:
            blead = xaf_strip_blank_triv(xaf_item_triv(body_it), None)
            first_steps = xaf_pairs_to_step_items(bpairs, blead, xaf_item_eol(body_it), True, None)
            return (True, first_steps, None)

# Try turning suffix of (let* bnds-it body-it) into (->> ...)
# Requires >= 2 chained bindings (i.e. >= 3 expressions) so trivial 1-let stays readable.
def xaf_try_thread_letstar(hd_it, bnds_it, body_it, trail, bound):
    if ("->>" in bound):
        return (None, None)
    else:
        bnds_nd = xaf_item_node(bnds_it)
        bitems = al_at(bnds_nd, 1)
        allow_unwrap = al_bool((bound.get("__xaf_uq_file__") is None))
        if ((bitems is None) or (tail(bitems) is None)):
            return (None, None)
        else:
            rbitems = reverse(bitems)
            last_bnd = xaf_item_node(head(rbitems))
            last_var = xaf_bnd_plain_sym(last_bnd)
            if (last_var is None):
                return (None, None)
            else:
                ok, first_steps0, btrail = xaf_match_thread_body(body_it, last_var, allow_unwrap, bound)
                if (ok is None):
                    return (None, None)
                else:
                    b_after = xaf_append(xaf_strip_blank_triv(al_at(bnds_nd, 2), None), ([cons(sym("cmt"), xaf_item_eol(bnds_it))] if (al_len(xaf_item_eol(bnds_it)) > 0) else None))
                    first_steps = (
                        cons(xaf_prepend_triv_to_item(b_after, head(first_steps0)), tail(first_steps0))
                        if (pairp(first_steps0) and (not (b_after is None)))
                        else first_steps0
                    )
                    rem_rb, init_it, steps, absorbed = xaf_thread_suffix_loop(rbitems, last_var, first_steps, 0, allow_unwrap, bound)
                    if (absorbed < 2):
                        return (None, None)
                    else:
                        hd_cmts = xaf_append(xaf_item_extra_cmts(hd_it), xaf_strip_blank_triv(xaf_item_triv(bnds_it), None))
                        pfx = reverse(rem_rb)
                        init_bound = xaf_bind_let_bnds_map(pfx, bound)
                        if (("->>" in init_bound) or
                            ((not (pfx is None)) and (not (tail(pfx) is None)) and ("let*" in bound))):
                            return (None, None)
                        else:
                            init2, steps2 = xaf_maybe_peel_init(init_it, steps, init_bound, allow_unwrap)
                            init3 = (
                                xaf_prepend_triv_to_item(hd_cmts, init2)
                                if ((pfx is None) and (not (hd_cmts is None)))
                                else init2
                            )
                            th_nd = xaf_mk_list_node(cons(xaf_mk_sym_item("->>"), cons(init3, steps2)), xaf_append(btrail, trail))
                            if (pfx is None):
                                return (True, th_nd)
                            else:
                                hd_sym = ("let" if (tail(pfx) is None) else "let*")
                                pfx2 = (pfx if (hd_cmts is None) else cons(xaf_prepend_triv_to_item(hd_cmts, head(pfx)), tail(pfx)))
                                return (True, xaf_mk_list_node([
                                    xaf_mk_sym_item(hd_sym),
                                    xaf_mk_item(None, xaf_mk_list_node(pfx2, None), ""),
                                    xaf_mk_item(None, th_nd, "")
                                ], None))

# Push CST item child nodes at `depth` onto the explicit depth-check worklist.
# local
def xaf_depth_push_items(items: list[list[Any]], depth: int, stk: list[tuple[Any, Any]]) -> list[tuple[Any, Any]]:
    if (items is None):
        return stk
    else:
        return xaf_depth_push_items(tail(items), depth, cons(cons(xaf_item_node(head(items)), depth), stk))

# Explicit-stack O(1)-call-stack check returning true when any CST list, vec, dot, or quote nests deeper than `limit`.
# local
def xaf_depth_gt_loop(stk: list[tuple[Any, Any]], limit: int) -> bool:
    if (stk is None):
        return None
    else:
        fr = head(stk)
        nd = head(fr)
        d = tail(fr)
        rem = tail(stk)
        k = al_at(nd, 0)
        if (d > limit):
            return True
        elif (al_eq(k, sym("list")) or al_eq(k, sym("vec"))):
            return xaf_depth_gt_loop(xaf_depth_push_items(al_at(nd, 1), al_wrap((d + 1)), rem), limit)
        elif al_eq(k, sym("dot")):
            return xaf_depth_gt_loop(cons(
                cons(xaf_item_node(al_at(nd, 2)), al_wrap((d + 1))),
                xaf_depth_push_items(al_at(nd, 1), al_wrap((d + 1)), rem)
            ), limit)
        elif al_eq(k, sym("quote")):
            return xaf_depth_gt_loop(cons(cons(xaf_item_node(al_at(nd, 2)), al_wrap((d + 1))), rem), limit)
        else:
            return xaf_depth_gt_loop(rem, limit)

# Return true when CST node `nd` exceeds safe recursive transform depth `limit` without using call-stack frames.
def xaf_node_depth_gt_p(nd: list[Any], limit: int) -> bool:
    return xaf_depth_gt_loop([cons(nd, 0)], limit)

# Transform A: Flatten nested (let ...) / (let* ...) into a single (let* ...) in O(N) time.
# Accumulates merged bindings in reverse (`racc-bnds`) and preserves every comment in exact source order.
def xaf_flatten_let_loop(cur_nd, racc_bnds, acc_trail, any_merged, bound):
    items = al_at(cur_nd, 1)
    body = tail(tail(items))
    if ((any_merged is None) and
        ((body is None) or
            (not (tail(body) is None)) or
            al_truthy((
                lambda b0_hn:
                    al_bool((not (al_equal(b0_hn, "let") or al_equal(b0_hn, "let*"))))
            )(xaf_list_head_low(xaf_item_node(head(body))))))):
        return (None, cur_nd)
    else:
        hd_it = head(items)
        hn = xaf_sym_low(xaf_item_node(hd_it))
        bnds_it = head(tail(items))
        bnds_nd = xaf_item_node(bnds_it)
        cur_trail = xaf_strip_blank_triv(al_at(cur_nd, 2), None)
        if ((not al_eq(al_at(bnds_nd, 0), sym("list"))) or
            (body is None) or
            (not al_truthy(xaf_all_bnds_valid_p(al_at(bnds_nd, 1))))):
            return (None, cur_nd)
        else:
            bitems = al_at(bnds_nd, 1)
            is_let = al_equal(hn, "let")
            seq_ok = (xaf_par_let_seq_safe_p(bitems, bound) if al_truthy(is_let) else True)
            if ((any_merged is None) and (not al_truthy(seq_ok))):
                return (None, cur_nd)
            else:
                pre_bnds = xaf_append(xaf_item_extra_cmts(hd_it), xaf_strip_blank_triv(xaf_item_triv(bnds_it), None))
                bitems2 = (
                    cons(xaf_prepend_triv_to_item(pre_bnds, head(bitems)), tail(bitems))
                    if (pairp(bitems) and (not (pre_bnds is None)))
                    else bitems
                )
                nacc = xaf_rev_append(bitems2, racc_bnds)
                after_bnds0 = xaf_append((pre_bnds if (bitems is None) else None), xaf_strip_blank_triv(al_at(bnds_nd, 2), None))
                after_bnds = (
                    xaf_append(after_bnds0, [cons(sym("cmt"), xaf_item_eol(bnds_it))])
                    if (al_len(xaf_item_eol(bnds_it)) > 0)
                    else after_bnds0
                )
                ntrail = xaf_append(cur_trail, acc_trail)
                if (tail(body) is None):
                    b0_it = head(body)
                    b0_nd = xaf_item_node(b0_it)
                    b0_hn = xaf_list_head_low(b0_nd)
                    if ((al_equal(b0_hn, "let") or al_equal(b0_hn, "let*")) and
                        (xaf_list_len(al_at(b0_nd, 1)) >= 3) and
                        al_truthy((
                            lambda ib:
                                (
                                    (
                                        (True if al_equal(b0_hn, "let*") else xaf_par_let_seq_safe_p(al_at(ib, 1), bound))
                                        if al_truthy(xaf_all_bnds_valid_p(al_at(ib, 1)))
                                        else None
                                    )
                                    if al_eq(al_at(ib, 0), sym("list"))
                                    else None
                                )
                        )(xaf_item_node(head(tail(al_at(b0_nd, 1))))))):
                        b0_lead = xaf_append(after_bnds, xaf_strip_blank_triv(xaf_item_triv(b0_it), None))
                        b0_eol = ([cons(sym("cmt"), xaf_item_eol(b0_it))] if (al_len(xaf_item_eol(b0_it)) > 0) else None)
                        iitems = al_at(b0_nd, 1)
                        ihd_it = xaf_prepend_triv_to_item(b0_lead, head(iitems))
                        next_nd = xaf_mk_list_node(cons(ihd_it, tail(iitems)), al_at(b0_nd, 2))
                        return xaf_flatten_let_loop(next_nd, nacc, xaf_append(b0_eol, ntrail), True, bound)
                    elif al_truthy(any_merged):
                        body2 = (
                            body
                            if (after_bnds is None)
                            else cons(xaf_prepend_triv_to_item(after_bnds, head(body)), tail(body))
                        )
                        return (True, xaf_mk_list_node(cons(
                            xaf_mk_sym_item("let*"),
                            cons(xaf_mk_item(None, xaf_mk_list_node(reverse(nacc), None), ""), body2)
                        ), ntrail))
                    else:
                        return (None, cur_nd)
                elif al_truthy(any_merged):
                    body2 = (
                        body
                        if (after_bnds is None)
                        else cons(xaf_prepend_triv_to_item(after_bnds, head(body)), tail(body))
                    )
                    return (True, xaf_mk_list_node(cons(
                        xaf_mk_sym_item("let*"),
                        cons(xaf_mk_item(None, xaf_mk_list_node(reverse(nacc), None), ""), body2)
                    ), ntrail))
                else:
                    return (None, cur_nd)

# Transform C: Nested else-if chains -> (cond ...)
# Reject `t`/`else`/`otherwise` as `if` tests when building `cond` so default clauses aren't misread.
def xaf_cond_test_safe_p(tst_nd):
    low = xaf_sym_low(tst_nd)
    return al_bool((not (al_equal(low, "t") or al_equal(low, "else") or al_equal(low, "otherwise"))))

# Flatten a right-nested chain of 3-arg `if` forms (and trailing `cond`) into `cond` clauses while preserving comments.
def xaf_collect_elseif_loop(cur_nd, acc_cls, acc_trail):
    hn = xaf_list_head_low(cur_nd)
    if (al_equal(hn, "if") and al_num_eq(xaf_list_len(al_at(cur_nd, 1)), 4)):
        items = al_at(cur_nd, 1)
        hd_it = head(items)
        tst_it = head(tail(items))
        thn_it = nth(2, items)
        els_it = nth(3, items)
        if (not al_truthy(xaf_cond_test_safe_p(xaf_item_node(tst_it)))):
            return (reverse(acc_cls), xaf_mk_item(None, cur_nd, ""), acc_trail)
        else:
            cl_lead = xaf_append(xaf_item_extra_cmts(hd_it), xaf_strip_blank_triv(xaf_item_triv(tst_it), None))
            cl_nd = xaf_mk_list_node([xaf_mk_item(None, xaf_item_node(tst_it), xaf_item_eol(tst_it)), thn_it], None)
            cl_it = xaf_mk_item(cl_lead, cl_nd, "")
            els_cmts = xaf_strip_blank_triv(xaf_item_triv(els_it), None)
            els_eol = ([cons(sym("cmt"), xaf_item_eol(els_it))] if (al_len(xaf_item_eol(els_it)) > 0) else None)
            els_nd = xaf_item_node(els_it)
            cur_tr = xaf_strip_blank_triv(al_at(cur_nd, 2), None)
            ntrail = xaf_append(cur_tr, acc_trail)
            if (al_equal(xaf_list_head_low(els_nd), "if") and
                al_num_eq(xaf_list_len(al_at(els_nd, 1)), 4) and
                al_truthy(xaf_cond_test_safe_p(xaf_item_node(head(tail(al_at(els_nd, 1))))))):
                eitems = al_at(els_nd, 1)
                ehd = xaf_prepend_triv_to_item(els_cmts, head(eitems))
                nxt = xaf_mk_list_node(cons(ehd, tail(eitems)), al_at(els_nd, 2))
                return xaf_collect_elseif_loop(nxt, cons(cl_it, acc_cls), xaf_append(els_eol, ntrail))
            elif (al_equal(xaf_list_head_low(els_nd), "cond") and pairp(tail(al_at(els_nd, 1)))):
                icls = tail(al_at(els_nd, 1))
                ihd_cmts = xaf_append(els_cmts, xaf_item_extra_cmts(head(al_at(els_nd, 1))))
                icls2 = (
                    icls
                    if (ihd_cmts is None)
                    else cons(xaf_prepend_triv_to_item(ihd_cmts, head(icls)), tail(icls))
                )
                all_cls = xaf_append(reverse(cons(cl_it, acc_cls)), icls2)
                inner_tr = xaf_strip_blank_triv(al_at(els_nd, 2), None)
                return (all_cls, None, xaf_append(inner_tr, xaf_append(els_eol, ntrail)))
            else:
                return (reverse(cons(cl_it, acc_cls)), els_it, ntrail)
    else:
        return (reverse(acc_cls), xaf_mk_item(None, cur_nd, ""), acc_trail)

# Transform C: rewrite nested else-if chains into `(cond ...)` when `t` and `cond` are unshadowed.
def xaf_try_elseif_to_cond(nd, bound):
    if (("t" in bound) or ("cond" in bound)):
        return (None, nd)
    else:
        items = al_at(nd, 1)
        if (not al_num_eq(xaf_list_len(items), 4)):
            return (None, nd)
        else:
            els_nd = xaf_item_node(nth(3, items))
            ehn = xaf_list_head_low(els_nd)
            if ((al_equal(ehn, "if") and al_num_eq(xaf_list_len(al_at(els_nd, 1)), 4)) or
                (al_equal(ehn, "cond") and pairp(tail(al_at(els_nd, 1))))):
                cls, last_els, trail = xaf_collect_elseif_loop(nd, None, None)
                if ((cls is None) or ((not (last_els is None)) and (tail(cls) is None))):
                    return (None, nd)
                else:
                    all_cls = (
                        cls
                        if (last_els is None)
                        else (
                            lambda t_cl:
                                xaf_append(cls, [t_cl])
                        )(xaf_mk_item(xaf_strip_blank_triv(xaf_item_triv(last_els), None), xaf_mk_list_node([xaf_mk_sym_item("t"), xaf_mk_item(None, xaf_item_node(last_els), xaf_item_eol(last_els))], None), ""))
                    )
                    return (True, xaf_mk_list_node(cons(xaf_mk_sym_item("cond"), all_cls), trail))
            else:
                return (None, nd)

# Transform D: (if c1 (if c2 body alt) alt) -> (if (and c1 c2) body alt)
# Check that an existing `(and ...)` test has no inner wrapper comments blocking argument splicing.
def xaf_and_splice_ok_p(nd):
    if (al_equal(xaf_list_head_low(nd), "and") and pairp(tail(al_at(nd, 1)))):
        return (
            al_bool((not al_truthy(xaf_item_has_cmts_p(head(al_at(nd, 1)))))) and
            al_bool((xaf_strip_blank_triv(al_at(nd, 2), None) is None))
        )
    else:
        return True

# Extract the operand list of an `(and ...)` node, or wrap a non-`and` test as a singleton list.
def xaf_and_parts(nd):
    if (al_equal(xaf_list_head_low(nd), "and") and pairp(tail(al_at(nd, 1)))):
        return tail(al_at(nd, 1))
    else:
        return [xaf_mk_item(None, nd, "")]

# Transform D: collapse `(if c1 (if c2 body alt) alt)` with identical pure-literal `alt` into `(if (and c1 c2) body alt)`.
def xaf_try_then_guard(nd, bound):
    if ("and" in bound):
        return (None, nd)
    else:
        items = al_at(nd, 1)
        if (not al_num_eq(xaf_list_len(items), 4)):
            return (None, nd)
        else:
            hd1_it = head(items)
            tst1_it = head(tail(items))
            thn1_it = nth(2, items)
            els1_it = nth(3, items)
            thn1_nd = xaf_item_node(thn1_it)
            els1_nd = xaf_item_node(els1_it)
            if (al_equal(xaf_list_head_low(thn1_nd), "if") and
                al_num_eq(xaf_list_len(al_at(thn1_nd, 1)), 4) and
                al_truthy(xaf_pure_literal_p(els1_nd)) and
                al_truthy(xaf_node_struct_eq(els1_nd, xaf_item_node(nth(3, al_at(thn1_nd, 1)))))):
                titems = al_at(thn1_nd, 1)
                hd2_it = head(titems)
                tst2_it = head(tail(titems))
                body_it = nth(2, titems)
                els2_it = nth(3, titems)
                if (al_truthy(xaf_item_has_cmts_p(hd1_it)) or
                    al_truthy(xaf_item_has_cmts_p(hd2_it)) or
                    (al_len(xaf_item_eol(tst1_it)) > 0) or
                    (al_len(xaf_item_eol(tst2_it)) > 0) or
                    (al_len(xaf_item_eol(thn1_it)) > 0) or
                    al_truthy(xaf_item_has_cmts_p(els2_it)) or
                    (not (xaf_strip_blank_triv(al_at(thn1_nd, 2), None) is None)) or
                    (not al_truthy(xaf_and_splice_ok_p(xaf_item_node(tst1_it)))) or
                    (not al_truthy(xaf_and_splice_ok_p(xaf_item_node(tst2_it))))):
                    return (None, nd)
                else:
                    p1 = xaf_and_parts(xaf_item_node(tst1_it))
                    p2 = xaf_and_parts(xaf_item_node(tst2_it))
                    and_nd = xaf_mk_list_node(cons(xaf_mk_sym_item("and"), xaf_append(p1, p2)), None)
                    cmts = xaf_append(xaf_strip_blank_triv(xaf_item_triv(tst1_it), None), xaf_append(xaf_strip_blank_triv(xaf_item_triv(thn1_it), None), xaf_strip_blank_triv(xaf_item_triv(tst2_it), None)))
                    return (True, xaf_mk_list_node([xaf_mk_sym_item("if"), xaf_mk_item(cmts, and_nd, ""), body_it, els1_it], al_at(nd, 2)))
            else:
                return (None, nd)

# True for an exact Wave-T18 borrow head name, never a prefix (`&rest` is not a borrow).
def xaf_t18c_bor_name_p(s) -> bool:
    return (
        (
            lambda l:
                (
                    al_equal(l, "&vec") or
                    (
                        al_equal(l, "&map") or
                        (
                            al_equal(l, "&record") or
                            (
                                al_equal(l, "&strbuf") or
                                (
                                    al_equal(l, "&i64-vec") or
                                    (
                                        al_equal(l, "&f64-vec") or
                                        (al_equal(l, "&f32-vec") or (al_equal(l, "&i32-vec") or al_equal(l, "&u8-vec")))
                                    )
                                )
                            )
                        )
                    )
                )
        )(string_downcase(s))
        if stringp(s)
        else None
    )

# True when a `(name Type ...)` parameter node's type is a borrow type (`&strbuf` or `(&vec T)`).
def xaf_t18c_bor_param_p(pn) -> bool:
    return (
        (
            (
                (
                    lambda tn:
                        (xaf_t18c_bor_name_p(al_at(tn, 2)) if al_truthy(xaf_is_sym_node(tn)) else (xaf_t18c_bor_name_p(al_at(xaf_item_node(head(al_at(tn, 1))), 2)) if (al_eq(al_at(tn, 0), sym("list")) and
                            pairp(al_at(tn, 1)) and
                            al_truthy(xaf_is_sym_node(xaf_item_node(head(al_at(tn, 1)))))) else None))
                )(xaf_item_node(head(tail(al_at(pn, 1)))))
                if pairp(tail(al_at(pn, 1)))
                else None
            )
            if pairp(al_at(pn, 1))
            else None
        )
        if al_eq(al_at(pn, 0), sym("list"))
        else None
    )

