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
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Builtin dispatch `cond` shared by the Go, Erlang and C++20 shards: a row `(helper arity name...)` becomes
# `((and <hn names> <n arity>) (call-fn pre suf call-args...))`, any other clause passes through unchanged.
# macro
def xar_cge_m_cond(hn, n, call, *clauses):
    row_p = (lambda c: (stringp(head(c)) or (pairp(head(c)) and stringp(head(head(c))))))
    eqs = (lambda self, ns, acc: (
        reverse(acc)
        if (ns is None)
        else self(self, tail(ns), cons([sym("equal"), hn, head(ns)], acc))
    ))
    expand = (lambda c: (
        c
        if (not al_truthy(row_p(c)))
        else (
            lambda h:
                (
                    lambda k:
                        (
                            lambda ts:
                                (
                                    lambda nt:
                                        (
                                            lambda ar:
                                                (
                                                    lambda pre:
                                                        (
                                                            lambda suf:
                                                                [[sym("and"), nt, ar], cons(head(call), cons(pre, cons(suf, tail(call))))]
                                                        )((")" if stringp(h) else head(tail(h))))
                                                )(((h + "(") if stringp(h) else head(h)))
                                        )(([sym("fx="), n, k] if numberp(k) else [sym("fx>="), n, head(tail(k))]))
                                )((head(ts) if (tail(ts) is None) else cons(sym("or"), ts)))
                        )(eqs(eqs, tail(tail(c)), None))
                )(head(tail(c)))
        )(head(c))
    ))
    walk = (lambda self, cs, acc: (reverse(acc) if (cs is None) else self(self, tail(cs), cons(expand(head(cs)), acc))))
    return cons(sym("cond"), walk(walk, clauses, None))

# Define each wrapped form twice, once per Go and C++20 backend: `xar-L-` symbols become `xar-go-` / `xar-cpp-`
# and `(xar-L-pick go-form cpp-form)` keeps only the backend's own form, so identical helpers live once.
# macro
def xar_cge_m_twin(*forms):
    walk = (lambda self, x, lang, idx: ((
        lambda s:
            (
                string_to_symbol(("xar-" + lang + "-" + al_sub(s, 6, al_len(s))))
                if ((al_len(s) > 6) and al_truthy(string_eq_at(string_downcase(s), 0, "xar-l-")))
                else x
            )
    )(str(x)) if (symbolp(x) and (not (x is None))) else ((
        self(self, (head(tail(x)) if al_num_eq(idx, 0) else head(tail(tail(x)))), lang, idx)
        if al_eq(head(x), sym("xar-l-pick"))
        else cons(self(self, head(x), lang, idx), self(self, tail(x), lang, idx))
    ) if pairp(x) else x)))
    each = (lambda self, fs, acc: (
        reverse(acc)
        if (fs is None)
        else self(self, tail(fs), cons(walk(walk, head(fs), "cpp", 1), cons(walk(walk, head(fs), "go", 0), acc)))
    ))
    return cons(sym("progn"), each(each, forms, None))

# Selective prelude builder shared by the Go, Erlang and C++20 shards: each `(keys snippet...)` entry emits its
# concatenated snippet only when the `used` set has one of `keys` (a string or a list of strings).
# macro
def xar_cge_m_prelude(used, *entries):
    has_any = (lambda self, ks, acc: (
        reverse(acc)
        if (ks is None)
        else self(self, tail(ks), cons([sym("has"), used, head(ks)], acc))
    ))
    entry = (lambda e: (
        lambda ks:
            (
                lambda ts:
                    (
                        lambda test:
                            (
                                lambda body:
                                    [sym("if"), test, body, ""]
                            )((head(tail(e)) if (tail(tail(e)) is None) else cons(sym("cat"), tail(e))))
                    )((head(ts) if (tail(ts) is None) else cons(sym("or"), ts)))
            )(has_any(has_any, ks, None))
    )(([head(e)] if stringp(head(e)) else head(e))))
    walk = (lambda self, es, acc: (reverse(acc) if (es is None) else self(self, tail(es), cons(entry(head(es)), acc))))
    return cons(sym("cat"), walk(walk, entries, None))

# Flush the pending unescaped run `s[seg..i)` onto the reversed escape-loop accumulator (shared by Go, Erlang and C++20).
# local
def xar_cge_flush(s, seg, i, acc):
    if (i > seg):
        return cons(al_sub(s, seg, i), acc)
    else:
        return acc

# Build tab indentation strings in 4-tab chunks for Go nesting depths beyond the fast-path cache.
def xar_go_tabs_loop(n, acc):
    if (n <= 0):
        return bytes_concat(acc)
    elif (n >= 4):
        return xar_go_tabs_loop(al_wrap((n - 4)), cons("\t\t\t\t", acc))
    else:
        return xar_go_tabs_loop(al_wrap((n - 1)), cons("\t", acc))

# Return gofmt-style tab indentation for a Go nesting level, fast-pathing depths 0..6 and capping at 256 tabs.
def xar_go_indent(lvl):
    clvl = (256 if (lvl > 256) else lvl)
    __xar_case_k = clvl
    if al_equal(__xar_case_k, 0):
        return ""
    elif al_equal(__xar_case_k, 1):
        return "\t"
    elif al_equal(__xar_case_k, 2):
        return "\t\t"
    elif al_equal(__xar_case_k, 3):
        return "\t\t\t"
    elif al_equal(__xar_case_k, 4):
        return "\t\t\t\t"
    elif al_equal(__xar_case_k, 5):
        return "\t\t\t\t\t"
    elif al_equal(__xar_case_k, 6):
        return "\t\t\t\t\t\t"
    else:
        return xar_go_tabs_loop(clvl, None)

# Format a byte as a two-digit Go `\xNN` escape for ASCII control bytes or invalid UTF-8 sequences.
def xar_go_hex_byte(cc):
    return ("\\x" + xar_hex_nibble(((cc >> 4) & 15)) + xar_hex_nibble((cc & 15)))

xar_cge_m_twin(def__2(
    xar_l_esc_ascii,
    cc(),
    (lambda __xar_k: ("\\n" if al_equal(__xar_k, 10) else ("\\r" if al_equal(__xar_k, 13) else ("\\t" if al_equal(__xar_k, 9) else ("\\\"" if al_equal(__xar_k, 34) else ("\\\\" if al_equal(__xar_k, 92) else (xar_l_pick(xar_l_hex_byte, xar_l_oct_byte))(cc)))))))(cc)
))

# Go double-quoted string literal: valid UTF-8 passes verbatim, ASCII ctrl/quote/backslash
# and any non-UTF-8 raw byte are escaped as \n/\r/\t/\"/\\/\xNN (100% lossless in Go).
def xar_go_escape_str_loop(s, i, n, seg, acc):
    if (i >= n):
        return bytes_concat(cons("\"", reverse(cons("\"", xar_cge_flush(s, seg, i, acc)))))
    else:
        cc = al_at(s, i)
        if (cc < 128):
            if (al_num_eq(cc, 34) or al_num_eq(cc, 92) or (cc < 32) or al_num_eq(cc, 127)):
                return xar_go_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_go_esc_ascii(cc), xar_cge_flush(s, seg, i, acc)))
            else:
                return xar_go_escape_str_loop(s, al_wrap((i + 1)), n, seg, acc)
        else:
            k = xar_utf8_seq_len(s, i, n)
            if (k > 0):
                return xar_go_escape_str_loop(s, al_wrap((i + k)), n, seg, acc)
            else:
                return xar_go_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_go_hex_byte(cc), xar_cge_flush(s, seg, i, acc)))

# Wrap a byte string in a lossless Go double-quoted literal, preserving valid UTF-8 and escaping raw bytes.
def xar_go_escape_str(s):
    return xar_go_escape_str_loop(s, 0, al_len(s), 0, None)

# Ensure final Go source has zero raw NUL bytes and zero invalid UTF-8 bytes anywhere
# (including comments/docblocks/annotations).
def xar_go_fix_utf8_loop(s, i, n, seg, acc):
    if (i >= n):
        return bytes_concat(reverse((cons(al_sub(s, seg, n), acc) if (n > seg) else acc)))
    else:
        cc = al_at(s, i)
        if al_num_eq(cc, 0):
            return xar_go_fix_utf8_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("?", xar_cge_flush(s, seg, i, acc)))
        elif (cc < 128):
            return xar_go_fix_utf8_loop(s, al_wrap((i + 1)), n, seg, acc)
        else:
            k = xar_utf8_seq_len(s, i, n)
            if (k > 0):
                return xar_go_fix_utf8_loop(s, al_wrap((i + k)), n, seg, acc)
            else:
                return xar_go_fix_utf8_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("?", xar_cge_flush(s, seg, i, acc)))

# Replace NUL and invalid UTF-8 bytes in rendered Go output with `?` so `gofmt` accepts comments and annotations.
def xar_go_fix_utf8(s):
    return xar_go_fix_utf8_loop(s, 0, al_len(s), 0, None)

# Return the set of Go reserved keywords that mangled identifiers must avoid colliding with.
def xar_go_kw_map() -> dict[Any, Any]:
    return xar_list_to_set(
        [
            "break",
            "case",
            "chan",
            "const",
            "continue",
            "default",
            "defer",
            "else",
            "fallthrough",
            "for",
            "func",
            "go",
            "goto",
            "if",
            "import",
            "interface",
            "map",
            "package",
            "range",
            "return",
            "select",
            "struct",
            "switch",
            "type",
            "var"
        ]
    )

# List all `al*` runtime helper functions that the selective Go prelude can emit on demand.
def xar_go_helper_names() -> XarStrlist:
    return [
        "alSym",
        "alTruthy",
        "alAnd",
        "alOr",
        "alEq",
        "alEqual",
        "alDiv",
        "alMod",
        "alWrap",
        "alShl",
        "alShr",
        "alAt",
        "alVecRef",
        "alVecGetOr",
        "alVecFromList",
        "alVecSum",
        "alLen",
        "alSub",
        "alInt",
        "alStr",
        "alCat",
        "alCons",
        "alHead",
        "alListHeadOr",
        "alTail",
        "alIsPair",
        "alIsVec",
        "alList",
        "alGet",
        "alMapGetOr",
        "alMapFold",
        "alPut",
        "alHas",
        "alDel",
        "alNarrow",
        "alSliceHeadOpt",
        "alApply",
        "alAssert",
        "alBigInt",
        "alNaN",
        "alInf",
        "alNegZero",
        "alCatchReturn",
        "alReturnVal",
        "alF64Fma",
        "alF32Fma",
        "alF64Floor",
        "alF64Ceil",
        "alF64Trunc",
        "alF16Widen",
        "alF16Narrow",
        "alFuture",
        "alForce",
        "alRecv",
        "alRecvTimeout",
        "alQuasiquote",
        "alUnquote",
        "alUnquoteSplice",
        "alValues"
    ]

# Return Go predeclared types, constants, builtins, and renderer helpers that user definitions must not shadow.
def xar_go_internal_names() -> XarStrset:
    return xar_list_to_set(
        xar_append_fast(
            [
                "AlSym",
                "AlPid",
                "AlPair",
                "alMath",
                "any",
                "bool",
                "byte",
                "comparable",
                "complex64",
                "complex128",
                "error",
                "float32",
                "float64",
                "int",
                "int8",
                "int16",
                "int32",
                "int64",
                "rune",
                "string",
                "uint",
                "uint8",
                "uint16",
                "uint32",
                "uint64",
                "uintptr",
                "true",
                "false",
                "iota",
                "nil",
                "append",
                "cap",
                "clear",
                "close",
                "complex",
                "copy",
                "delete",
                "imag",
                "len",
                "make",
                "max",
                "min",
                "new",
                "panic",
                "print",
                "println",
                "real",
                "recover"
            ],
            xar_go_helper_names()
        )
    )

# Map Lisp punctuation (`?`, `!`, `+`, `/`, etc.) to readable camelCase tokens for Go identifiers.
def xar_go_san_special(cc):
    __xar_case_k = cc
    if al_equal(__xar_case_k, 63):
        return "P"
    elif al_equal(__xar_case_k, 33):
        return "Bang"
    elif al_equal(__xar_case_k, 35):
        return "Hash"
    elif al_equal(__xar_case_k, 43):
        return "Plus"
    elif al_equal(__xar_case_k, 42):
        return "Star"
    elif al_equal(__xar_case_k, 47):
        return "Div"
    elif al_equal(__xar_case_k, 60):
        return "Lt"
    elif al_equal(__xar_case_k, 62):
        return "Gt"
    elif al_equal(__xar_case_k, 61):
        return "Eq"
    elif al_equal(__xar_case_k, 46):
        return "Dot"
    elif al_equal(__xar_case_k, 58):
        return "_"
    else:
        return "_"

# Convert raw Alien symbol bytes into lowerCamelCase Go identifier chunks, translating `->` to `to`/`To`.
def xar_go_san_loop(s, i, n, cap_next, acc):
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        cc = al_at(s, i)
        if (al_num_eq(cc, 45) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 62)):
            tok = ("to" if (acc is None) else "To")
            return xar_go_san_loop(s, al_wrap((i + 2)), n, True, cons(tok, acc))
        elif al_num_eq(cc, 45):
            return xar_go_san_loop(s, al_wrap((i + 1)), n, al_bool((not (acc is None))), (cons("_", acc) if (acc is None) else acc))
        elif al_truthy(xar_is_alnum_or_under(cc)):
            ch = (xar_cap_cc(cc) if (al_truthy(cap_next) and (cc >= 97) and (cc <= 122)) else bytes_byte(cc))
            return xar_go_san_loop(s, al_wrap((i + 1)), n, None, cons(ch, acc))
        else:
            return xar_go_san_loop(s, al_wrap((i + 1)), n, None, cons(xar_go_san_special(cc), acc))

xar_cge_m_twin(def__2(
    xar_l_all_under_p,
    s(i, n),
    (True if (i >= n) else (xar_l_all_under_p(s, al_wrap((i + 1)), n) if al_num_eq(al_at(s, i), 95) else None))
))

# Ensure a Go identifier is non-empty, not underscore-only, does not start with a digit, and appends `_` on keyword collisions.
def xar_go_fix_head(s, kw):
    s1 = ("v_" if (al_num_eq(al_len(s), 0) or al_truthy(xar_go_all_under_p(s, 0, al_len(s)))) else s)
    c0 = al_at(s1, 0)
    s2 = (("_" + s1) if ((c0 >= 48) and (c0 <= 57)) else s1)
    if (s2 in kw):
        return (s2 + "_")
    else:
        return s2

xar_cge_m_twin(def__2(
    xar_l_fmt_mod_segs,
    segs(kw, acc),
    (
        reverse(acc)
        if (segs is None)
        else xar_l_fmt_mod_segs(tail(segs), kw, cons(xar_l_sanitize_ident(head(segs), kw), acc))
    )
))

xar_cge_m_twin(def__2(
    xar_l_fmt_mod_path,
    modraw(kw),
    (
        lambda segs:
            (lambda fsegs: string_join(fsegs, xar_l_pick(".", "::")))(xar_l_fmt_mod_segs(segs, kw, None))
    )(xar_split_dot_loop(modraw, 0, al_len(modraw), 0, None))
))

# Compute the base lowerCamelCase Go identifier for a raw symbol, preserving qualified `mod/member` paths when valid.
def xar_go_sanitize_ident_base(raw, kw):
    if al_equal(raw, "_"):
        return "_"
    else:
        n = al_len(raw)
        sl = (
            -1
            if (al_equal(raw, "/") or
                al_equal(raw, "fx/") or
                al_equal(raw, "f64/") or
                (bytes_find_byte(raw, 0, 47) < 0))
            else xar_last_slash_loop(raw, 0, n, -1)
        )
        if ((sl > 0) and
            (al_wrap((sl + 1)) < n) and
            al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, 0, sl), kw))):
            pfx = al_sub(raw, 0, sl)
            mem = al_sub(raw, al_wrap((sl + 1)), n)
            return (xar_go_fmt_mod_path(pfx, kw) + "." + xar_go_sanitize_ident(mem, kw))
        else:
            return xar_go_fix_head(xar_go_san_loop(raw, 0, n, None, None), kw)

xar_cge_m_twin(def__2(
    xar_l_sanitize_ident,
    raw(kw),
    (
        "_"
        if al_equal(raw, "_")
        else (
            lambda sc:
                (
                    lambda hit:
                        (
                            hit
                            if (not (hit is None))
                            else (
                                lambda mg:
                                    (mg if (not (mg is None)) else xar_l_sanitize_ident_base(raw, kw))
                            )(kw.get(("mg: " + raw)))
                        )
                )((None if (sc is None) else sc.get(raw)))
        )(kw.get(sym("scache")))
    )
), def__2(
    xar_l_pascal_ident,
    raw(kw),
    (lambda base: xar_l_fix_head(base, kw))(xar_pascal_loop(raw, 0, al_len(raw), True, None))
))

# Uppercase an ASCII leading lowercase letter so Go struct fields are exported.
def xar_go_ucfirst(s):
    if al_num_eq(al_len(s), 0):
        return "_"
    else:
        c0 = al_at(s, 0)
        if ((c0 >= 97) and (c0 <= 122)):
            return (bytes_byte(al_wrap((c0 - 32))) + al_sub(s, 1, al_len(s)))
        else:
            return s

# Format an Alien struct or ADT variant field name as an exported PascalCase Go field identifier.
def xar_go_field_name(raw, kw):
    base = xar_go_sanitize_ident(raw, kw)
    if al_equal(base, "_"):
        return "_"
    else:
        return xar_go_fix_head(xar_go_ucfirst(base), kw)

xar_cge_m_twin(def__2(
    xar_l_mangle_bases_and_map,
    names(kw, bases, bmap),
    (
        (bases, bmap)
        if (names is None)
        else (
            lambda raw:
                (
                    lambda b:
                        xar_l_mangle_bases_and_map(tail(names), kw, map_put(bases, b, True), map_put(bmap, raw, b))
                )(xar_l_sanitize_ident_base(raw, kw))
        )(head(names))
    )
), def__2(
    xar_l_mangle_assign2,
    names(kw, bases, bmap, taken, ov, scache, udefs),
    (
        (taken, ov, scache)
        if (names is None)
        else (
            lambda raw:
                (
                    lambda b:
                        (
                            lambda owner_ok:
                                (
                                    lambda cacheable:
                                        (
                                            xar_l_mangle_assign2(
                                                tail(names),
                                                kw,
                                                bases,
                                                bmap,
                                                map_put(taken, b, raw),
                                                ov,
                                                (map_put(scache, raw, b) if al_truthy(cacheable) else scache),
                                                udefs
                                            )
                                            if (al_equal(raw, "_") or (not (b in taken)) or al_truthy(owner_ok))
                                            else (
                                                lambda cand:
                                                    xar_l_mangle_assign2(
                                                        tail(names),
                                                        kw,
                                                        bases,
                                                        bmap,
                                                        map_put(taken, cand, raw),
                                                        map_put(ov, ("mg: " + raw), cand),
                                                        (map_put(scache, raw, cand) if al_truthy(cacheable) else scache),
                                                        udefs
                                                    )
                                            )(xar_mangle_fresh(b, 2, taken, bases))
                                        )
                                )(al_bool((bytes_find_byte(raw, 0, 47) < 0)))
                        )((al_equal(taken.get(b), sym("internal")) and al_bool((udefs.get(raw) is None))))
                )(bmap.get(raw))
        )(head(names))
    )
))

# Build the per-program Go keyword, `scache`, and injective mangling map preventing symbol, builtin, and helper collisions.
def xar_go_build_mangle(forms, stbl):
    kw00 = map_put(xar_go_kw_map(), "qm-on", True)
    kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, {})))
    names = xar_collect_syms(forms, None, {}, None)
    udefs = xar_user_defs_loop(forms, {})
    inames = xar_go_internal_names()
    res0 = map_put(xar_list_to_set(xar_go_helper_names()), "_", True)
    taken0 = xar_mark_internal(map_keys(inames), res0)
    kw1 = xar_mangle_marks_pfx(map_keys(inames), "int: ", kw0)
    bases, bmap = xar_go_mangle_bases_and_map(names, kw0, {}, {})
    taken, ov, scache = xar_go_mangle_assign2(names, kw0, bases, bmap, taken0, {}, {}, udefs)
    return map_put(xar_mangle_marks(map_keys(taken), xar_merge_map(kw1, ov)), sym("scache"), scache)

xar_cge_m_twin(def__2(
    xar_l_stbl_kw,
    stbl(),
    (
        lambda k:
            (xar_l_kw_map() if (k is None) else k)
    )((None if (stbl is None) else stbl.get(xar_l_pick("__kw_go", "__kw_cpp"))))
))

# Detect when a file consists of a single top-level `(module ...)` form so its name can drive the Go `package` clause.
def xar_go_detect_sole_mod(forms):
    if (pairp(forms) and
        (tail(forms) is None) and
        pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_equal(str(head(head(forms))), "module") and
        pairp(tail(head(forms))) and
        symbolp(head(tail(head(forms))))):
        return string_downcase(str(head(tail(head(forms)))))
    else:
        return None

# Return the final segment of a dot-split module name list.
def xar_go_last_dot_seg(segs):
    if (tail(segs) is None):
        return head(segs)
    else:
        return xar_go_last_dot_seg(tail(segs))

# Filter a module segment down to lowercase ASCII letters, digits, and underscores for a valid Go package name.
def xar_go_pkg_clean_loop(s, i, n, acc):
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        cc = al_at(s, i)
        if ((cc >= 97) and (cc <= 122)):
            return xar_go_pkg_clean_loop(s, al_wrap((i + 1)), n, cons(bytes_byte(cc), acc))
        elif ((cc >= 65) and (cc <= 90)):
            return xar_go_pkg_clean_loop(s, al_wrap((i + 1)), n, cons(bytes_byte(al_wrap((cc + 32))), acc))
        elif ((cc >= 48) and (cc <= 57)):
            return xar_go_pkg_clean_loop(s, al_wrap((i + 1)), n, cons(bytes_byte(cc), acc))
        elif (al_num_eq(cc, 95) or al_num_eq(cc, 45)):
            return xar_go_pkg_clean_loop(s, al_wrap((i + 1)), n, cons("_", acc))
        else:
            return xar_go_pkg_clean_loop(s, al_wrap((i + 1)), n, acc)

# Derive a valid Go `package` identifier from a sole top-level module, defaulting to `alien` when absent or invalid.
def xar_go_pkg_name(sole_mod, kw):
    if (sole_mod is None):
        return "alien"
    else:
        segs = xar_split_dot_loop(sole_mod, 0, al_len(sole_mod), 0, None)
        last = xar_go_last_dot_seg(segs)
        clean = xar_go_pkg_clean_loop(last, 0, al_len(last), None)
        if (al_num_eq(al_len(clean), 0) or
            al_equal(clean, "_") or
            ((al_at(clean, 0) >= 48) and (al_at(clean, 0) <= 57)) or
            (clean in kw)):
            return "alien"
        else:
            return clean

# Check whether a module name is the file's sole top-level module so its declarations omit redundant prefixes.
def xar_go_sole_mod_p(mlow, stbl):
    return (
        al_bool((not (mlow is None))) and
        (al_bool((not (stbl is None))) and al_equal(mlow, stbl.get("__go_sole_mod")))
    )

# Join sanitized dot-separated module segments with `_` for flattened multi-module Go function prefixes.
def xar_go_mod_flat_segs(segs, kw, acc):
    if (segs is None):
        return string_join(reverse(acc), "_")
    else:
        return xar_go_mod_flat_segs(tail(segs), kw, cons(xar_go_sanitize_ident(head(segs), kw), acc))

# Compute the flattened lowercase module prefix placed before `__` for Go functions outside a sole module.
def xar_go_mod_flat_pfx(mlow, kw):
    return xar_go_mod_flat_segs(xar_split_dot_loop(mlow, 0, al_len(mlow), 0, None), kw, None)

# Concatenate PascalCase segments of a module path for flattened Go type prefixes.
def xar_go_mod_pascal_segs(segs, kw, acc):
    if (segs is None):
        return bytes_concat(reverse(acc))
    else:
        return xar_go_mod_pascal_segs(tail(segs), kw, cons(xar_go_pascal_ident(head(segs), kw), acc))

# Compute the flattened PascalCase module prefix placed before `__` for Go structs and ADTs outside a sole module.
def xar_go_mod_pascal_pfx(mlow, kw):
    return xar_go_mod_pascal_segs(xar_split_dot_loop(mlow, 0, al_len(mlow), 0, None), kw, None)

xar_cge_m_twin(def__2(xar_l_env_empty, stbl(), [{}, {}, xar_l_stbl_kw(stbl), None, {}, {}]))

xar_cge_m_twin(def__2(
    xar_l_env_alloc,
    raw_sym(env),
    (
        lambda raw:
            (
                lambda kw:
                    (
                        lambda base:
                            (
                                lambda rmap:
                                    (
                                        lambda used:
                                            (
                                                lambda need_fresh:
                                                    (
                                                        lambda chosen:
                                                            (
                                                                lambda nrmap:
                                                                    (
                                                                        lambda nused:
                                                                            (chosen, [nrmap, nused, kw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)])
                                                                    )(map_put(used, chosen, True))
                                                            )(map_put(rmap, raw, chosen))
                                                    )((xar_env_fresh_loop(base, 2, used, kw) if al_truthy(need_fresh) else base))
                                            )((al_bool((base in used)) or al_bool((("int: " + base) in kw))))
                                    )(xar_env_used(env))
                            )(xar_env_rmap(env))
                    )(xar_l_sanitize_ident(raw, kw))
            )(xar_env_kw(env))
    )((str(raw_sym) if symbolp(raw_sym) else xar_l_pick("_v", "v_")))
))

xar_cge_m_twin(def__2(
    xar_l_env_alloc_wild,
    raw_sym(env),
    (
        lambda raw:
            (("_", env) if al_equal(raw, "_") else xar_l_env_alloc(raw_sym, env))
    )((str(raw_sym) if symbolp(raw_sym) else "_"))
))

# Resolve a type or ADT variant name to its Go PascalCase identifier, applying module prefixes and scanned source casing.
def xar_go_lookup_pascal(raw, env, stbl, kw):
    tmod, mem = xar_resolve_mod_sym(raw, True, env, stbl)
    if (not (tmod is None)):
        qlow = (tmod + "/" + string_downcase(mem))
        hit = (None if (stbl is None) else stbl.get(("__pascal_" + qlow)))
        mbase = (xar_pascal_loop(mem, 0, al_len(mem), True, None) if (hit is None) else hit)
        if al_truthy(xar_go_sole_mod_p(tmod, stbl)):
            return xar_go_fix_head(mbase, kw)
        else:
            return xar_go_fix_head((xar_go_mod_pascal_pfx(tmod, kw) + "__" + mbase), kw)
    else:
        n = al_len(raw)
        sl = (
            -1
            if (al_equal(raw, "/") or al_equal(raw, "fx/") or al_equal(raw, "f64/"))
            else xar_last_slash_loop(raw, 0, n, -1)
        )
        if ((sl > 0) and
            (al_wrap((sl + 1)) < n) and
            al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, 0, sl), kw)) and
            (not al_truthy(xar_top_type_p(raw, stbl)))):
            pfx = al_sub(raw, 0, sl)
            mem_2 = al_sub(raw, al_wrap((sl + 1)), n)
            low = string_downcase(raw)
            hit = (None if (stbl is None) else stbl.get(("__pascal_" + low)))
            mbase = (xar_pascal_loop(mem_2, 0, al_len(mem_2), True, None) if (hit is None) else hit)
            return (xar_go_fmt_mod_path(pfx, kw) + "." + xar_go_fix_head(mbase, kw))
        else:
            low = string_downcase(raw)
            hit = (None if (stbl is None) else stbl.get(("__pascal_" + low)))
            base = (xar_pascal_loop(raw, 0, al_len(raw), True, None) if (hit is None) else hit)
            return xar_go_fix_head(base, kw)

# Resolve a symbol reference in Go by checking local bindings, module-qualified targets, and injective mangling in order.
def xar_go_env_lookup(raw, env, stbl):
    hit = xar_env_rmap(env).get(raw)
    if al_truthy(hit):
        return hit
    else:
        kw = xar_env_kw(env)
        tmod, mem = xar_resolve_mod_sym(raw, None, env, stbl)
        if (not (tmod is None)):
            if al_truthy(xar_go_sole_mod_p(tmod, stbl)):
                return xar_go_sanitize_ident(mem, kw)
            else:
                return xar_go_fix_head((xar_go_mod_flat_pfx(tmod, kw) + "__" + xar_go_sanitize_ident(mem, kw)), kw)
        else:
            return xar_go_sanitize_ident(raw, kw)

xar_cge_m_twin(def__2(
    xar_l_add_used_idents,
    ks(kw, used),
    (
        used
        if (ks is None)
        else xar_l_add_used_idents(tail(ks), kw, map_put(used, xar_l_sanitize_ident(head(ks), kw), True))
    )
), def__2(
    xar_l_env_apply_import,
    env(f, stbl),
    (
        env
        if (not (pairp(tail(f)) and symbolp(head(tail(f)))))
        else (
            lambda tm:
                (
                    lambda has_al, alias, has_on, onlys:
                        (
                            lambda apfx:
                                (
                                    lambda al0:
                                        (
                                            lambda al1:
                                                (
                                                    lambda uq0:
                                                        (
                                                            lambda uq1:
                                                                (
                                                                    lambda kw:
                                                                        (
                                                                            lambda u1:
                                                                                (
                                                                                    lambda u2:
                                                                                        xar_env_with_mod(xar_env_with_used(env, u2), xar_env_curmod(env), al1, uq1)
                                                                                )(map_put(u1, xar_l_sanitize_ident(apfx, kw), True))
                                                                        )(xar_l_add_used_idents(map_keys(uq1), kw, xar_env_used(env)))
                                                                )(xar_env_kw(env))
                                                        )((xar_env_add_only(uq0, tm, onlys) if (al_truthy(has_on) and al_truthy(xar_proper_list_p(onlys))) else (uq0 if al_truthy(has_al) else (
                                                                lambda exp_all:
                                                                    (
                                                                        lambda exps:
                                                                            (
                                                                                xar_env_add_keys(uq0, tm, map_keys(exps))
                                                                                if ((not al_truthy(exp_all)) and (not (exps is None)))
                                                                                else (
                                                                                    lambda defs:
                                                                                        (uq0 if (defs is None) else xar_env_add_keys(uq0, tm, map_keys(defs)))
                                                                                )((None if (stbl is None) else stbl.get(("__mod_defs_" + tm))))
                                                                            )
                                                                    )((None if (stbl is None) else stbl.get(("__mod_exps_" + tm))))
                                                            )((None if (stbl is None) else stbl.get(("__mod_exp_all_" + tm)))))))
                                                )((lambda m: ({} if (m is None) else m))(xar_env_unqual(env)))
                                        )(map_put(({} if (al0 is None) else al0), apfx, tm))
                                )(xar_env_aliases(env))
                        )((string_downcase(str(alias)) if al_truthy(has_al) else tm))
                )(*(xar_parse_import_opts(tail(tail(f)), None, None, None, None)))
        )(string_downcase(str(head(tail(f)))))
    )
))

# Record flattened Go function names inside a `(module ...)` body as used identifiers so locals never shadow them.
def xar_go_collect_mod_flat_defs(forms, kw, mlow, stbl, used):
    if (forms is None):
        return used
    else:
        f = head(forms)
        rem = tail(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            (xar_proper_list_len(f) >= 3) and
            (((al_eq(head(f), sym("defun")) or
                        al_eq(head(f), sym("defun-local")) or
                        al_eq(head(f), sym("def")) or
                        al_eq(head(f), sym("def-"))) and
                    al_truthy(xar_fn_hdr_p(head(tail(f))))) or
                (al_eq(head(f), sym("defmacro")) and symbolp(head(tail(f)))))):
            _fsym, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
            base_fn = xar_go_sanitize_ident(fraw, kw)
            flat_fn = (
                base_fn
                if al_truthy(xar_go_sole_mod_p(mlow, stbl))
                else xar_go_fix_head((xar_go_mod_flat_pfx(mlow, kw) + "__" + base_fn), kw)
            )
            return xar_go_collect_mod_flat_defs(rem, kw, mlow, stbl, map_put(used, flat_fn, True))
        else:
            return xar_go_collect_mod_flat_defs(rem, kw, mlow, stbl, used)

# Pre-register top-level and nested module function names in the Go used-identifier set before rendering bodies.
def xar_go_collect_top_defs(forms, kw, curmod, stbl, used):
    if (forms is None):
        return used
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_go_collect_top_defs(rem, kw, curmod, stbl, used)
        else:
            hn = str(head(f))
            flen = xar_proper_list_len(f)
            if ((flen >= 3) and
                (((al_equal(hn, "defun") or
                            al_equal(hn, "defun-local") or
                            al_equal(hn, "def") or
                            al_equal(hn, "def-")) and
                        al_truthy(xar_fn_hdr_p(head(tail(f))))) or
                    (al_equal(hn, "defmacro") and symbolp(head(tail(f)))))):
                _fsym, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
                base_fn = xar_go_sanitize_ident(fraw, kw)
                u1 = map_put(used, base_fn, True)
                u2 = (
                    map_put(u1, xar_go_fix_head((xar_go_mod_flat_pfx(curmod, kw) + "__" + base_fn), kw), True)
                    if ((not (curmod is None)) and (not al_truthy(xar_go_sole_mod_p(curmod, stbl))))
                    else u1
                )
                return xar_go_collect_top_defs(rem, kw, curmod, stbl, u2)
            elif (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
                mlow = string_downcase(str(head(tail(f))))
                u1 = xar_go_collect_mod_flat_defs(tail(tail(f)), kw, mlow, stbl, used)
                return xar_go_collect_top_defs(rem, kw, curmod, stbl, u1)
            else:
                return xar_go_collect_top_defs(rem, kw, curmod, stbl, used)

# Populate the Go lexical rename map with top-level function and macro bindings for calls within the current scope.
def xar_go_seed_def_names(forms, rmap, kw, curmod, stbl):
    if (forms is None):
        return rmap
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            (xar_proper_list_len(f) >= 3) and
            (((al_eq(head(f), sym("def")) or
                        al_eq(head(f), sym("defun")) or
                        al_eq(head(f), sym("def-")) or
                        al_eq(head(f), sym("defun-local"))) and
                    al_truthy(xar_fn_hdr_p(head(tail(f))))) or
                (al_eq(head(f), sym("defmacro")) and symbolp(head(tail(f)))))):
            _fsym, raw, _tps = xar_split_fn_hdr(head(tail(f)))
            base = xar_go_sanitize_ident(raw, kw)
            nm = (
                xar_go_fix_head((xar_go_mod_flat_pfx(curmod, kw) + "__" + base), kw)
                if ((not (curmod is None)) and (not al_truthy(xar_go_sole_mod_p(curmod, stbl))))
                else base
            )
            return xar_go_seed_def_names(tail(forms), map_put(rmap, raw, nm), kw, curmod, stbl)
        else:
            return xar_go_seed_def_names(tail(forms), rmap, kw, curmod, stbl)

# Seed a Go scope environment with top-level definition names and used-identifier reservations before rendering.
def xar_go_env_seed_top_defs(forms0, env, stbl):
    forms = xar_expand_impl_forms_in(forms0, env, stbl, None)
    kw = xar_env_kw(env)
    cm = xar_env_curmod(env)
    u1 = xar_go_collect_top_defs(forms, kw, cm, stbl, xar_env_used(env))
    rm = xar_go_seed_def_names(forms, xar_env_rmap(env), kw, cm, stbl)
    return [rm, u1, kw, cm, xar_env_aliases(env), xar_env_unqual(env)]

xar_cge_m_twin(def__2(
    xar_l_render_type_list,
    tys(kw, env, stbl, tpset, acc),
    (
        reverse(acc)
        if (not pairp(tys))
        else xar_l_render_type_list(
            tail(tys),
            kw,
            env,
            stbl,
            tpset,
            cons(xar_l_render_type_tp(head(tys), kw, env, stbl, tpset), acc)
        )
    )
))

# Translate an Alien gradual type (primitives, slices, maps, pairs, closed unions, typed actor
# handles, funcs, generic ADTs) into Go type syntax.
def xar_go_render_type_tp(ty0, kw, env, stbl, tpset):
    ty = xar_canon_or_nil_ty(ty0)
    eff_tp = xar_eff_tpset(tpset, stbl)
    if al_truthy(xar_t12_sym_lit_p(ty)):
        return xar_t12_sym_union_alsym([xar_t12_sym_lit_name(ty)])
    elif al_truthy(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env))):
        return xar_t12_refine_decorate(
            xar_go_render_type_tp(xar_t12_refine_base(ty), kw, env, stbl, tpset),
            xar_t12_refine_note(ty),
            "go"
        )
    elif al_truthy(xar_t15_record_p(ty)):
        return xar_t15_render_record(ty, "go", kw, env, stbl, eff_tp)
    elif al_truthy(xar_t18b_dyn_type_p(ty)):
        return xar_t18b_render_dyn_type(ty, "go", kw, env, stbl, eff_tp)
    elif al_truthy(xar_t15_projection_trait(ty, stbl)):
        return xar_t15_go_proj_type(ty, kw, env, stbl, eff_tp)
    elif symbolp(ty):
        isb, nm = xar_strip_bang(string_downcase(str(ty)))
        raw_sym = (al_sub(str(ty), 1, al_len(str(ty))) if al_truthy(isb) else str(ty))
        if ((not (eff_tp is None)) and (nm in eff_tp)):
            hit = eff_tp.get(nm)
            if stringp(hit):
                return hit
            else:
                return xar_go_pascal_ident(nm, kw)
        elif al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
            return "int64"
        elif al_equal(nm, "int"):
            return xar_t11_int_name(stbl, "go")
        elif al_truthy(xar_str_eq2(nm, "num", "number")):
            return "any"
        elif al_truthy(xar_str_eq2(nm, "f64", "float")):
            return "float64"
        elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
            return "bool"
        elif (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
            return "string"
        elif al_truthy(xar_str_eq2(nm, "sym", "symbol")):
            return "AlSym"
        elif al_equal(nm, "f64-vec"):
            return "[]float64"
        elif al_equal(nm, "i64-vec"):
            return "[]int64"
        elif al_equal(nm, "f32-vec"):
            return "[]float32"
        elif al_equal(nm, "i32-vec"):
            return "[]int32"
        elif al_equal(nm, "u8-vec"):
            return "[]uint8"
        elif al_equal(nm, "pid"):
            return "AlPid[any]"
        elif (al_equal(nm, "any") or al_equal(nm, "val") or al_equal(nm, "t")):
            return "any"
        elif (al_equal(nm, "list") or al_equal(nm, "vec") or al_equal(nm, "vector") or al_equal(nm, "pvec")):
            return "[]any"
        elif al_equal(nm, "map"):
            return "map[any]any"
        elif al_equal(nm, "pair"):
            return "AlPair"
        elif al_equal(nm, "tuple"):
            return "[]any"
        elif al_equal(nm, "future"):
            return "any"
        else:
            return xar_go_lookup_pascal(raw_sym, env, stbl, kw)
    elif (pairp(ty) and symbolp(head(ty))):
        _isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
        args = xar_strip_eff_type_args(tail(ty), hn, stbl, xar_env_to_mod_ctx(env))
        if al_equal(hn, "?"):
            inner = (xar_go_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "any")
            if (al_equal(inner, "any") or
                ((al_len(inner) >= 4) and al_equal(al_sub(inner, 0, 4), "any ")) or
                ((al_len(inner) > 0) and al_num_eq(al_at(inner, 0), 42))):
                return inner
            else:
                return ("*" + inner)
        elif al_equal(hn, "tuple"):
            return "[]any"
        elif al_equal(hn, "future"):
            return "any"
        elif (al_equal(hn, "list") or al_equal(hn, "vec") or al_equal(hn, "pvec")):
            elem = (xar_go_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "any")
            vlen = (-1 if al_equal(hn, "list") else xar_vec_tail_len(args))
            slen = xar_t12_len_ident(
                ("" if al_equal(hn, "list") else xar_t12_vec_tail_len_sym(args, stbl, eff_tp)),
                kw
            )
            if (al_len(slen) > 0):
                return ("[]" + elem + xar_t12_len_cmt_s(slen))
            elif (vlen < 0):
                return ("[]" + elem)
            elif al_truthy(xar_str_contains_p(elem, "/* len=")):
                return ("[]" + xar_len_cmt(vlen) + " " + elem)
            else:
                return ("[]" + elem + xar_len_cmt(vlen))
        elif al_truthy(xar_prim_vec_head_p(hn)):
            vlen = xar_prim_vec_len(args)
            slen = xar_t12_len_ident(xar_t12_prim_vec_len_sym(args, stbl, eff_tp), kw)
            if (al_len(slen) > 0):
                return ("[]" + xar_go_prim_vec_elem(hn) + xar_t12_len_cmt_s(slen))
            elif (vlen < 0):
                return xar_go_render_type_tp(head(ty), kw, env, stbl, tpset)
            else:
                return ("[]" + xar_go_prim_vec_elem(hn) + xar_len_cmt(vlen))
        elif al_equal(hn, "map"):
            kt = (xar_go_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "any")
            vt = (
                xar_go_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
                if (pairp(args) and pairp(tail(args)))
                else "any"
            )
            return ("map[" + kt + "]" + vt)
        elif al_equal(hn, "pair"):
            at = (xar_go_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "any")
            bt = (
                xar_go_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
                if (pairp(args) and pairp(tail(args)))
                else "any"
            )
            return ("struct{ Head " + at + "; Tail " + bt + " }")
        elif al_equal(hn, "values"):
            if (pairp(args) and (tail(args) is None)):
                return xar_go_render_type_tp(head(args), kw, env, stbl, tpset)
            else:
                return "[]any"
        elif al_truthy(xar_str_eq2(hn, "fn", "function")):
            ps = (
                xar_go_render_type_list(head(args), kw, env, stbl, tpset, None)
                if (pairp(args) and al_truthy(xar_proper_list_p(head(args))))
                else None
            )
            rt = (
                xar_go_render_ret_type_tp(head(tail(args)), kw, env, stbl, tpset)
                if (pairp(args) and pairp(tail(args)))
                else "any"
            )
            if al_num_eq(al_len(rt), 0):
                return ("func(" + string_join(ps, ", ") + ")")
            else:
                return ("func(" + string_join(ps, ", ") + ") " + rt)
        elif al_equal(hn, "struct"):
            if (pairp(args) and (tail(args) is None)):
                return xar_go_render_type_tp(head(args), kw, env, stbl, tpset)
            else:
                return "any"
        elif al_equal(hn, "or"):
            sn = xar_t12_sym_union_names(xar_flatten_or_args(args))
            if (not (sn is None)):
                return xar_t12_sym_union_alsym(sn)
            else:
                ts = xar_dedup_strs(
                    xar_strip_blk_cmts_list(
                        xar_go_render_type_list(xar_flatten_or_args(args), kw, env, stbl, tpset, None),
                        None
                    )
                )
                if (ts is None):
                    return "any"
                elif (tail(ts) is None):
                    return head(ts)
                else:
                    return ("any /* " + string_join(ts, " | ") + " */")
        elif al_equal(hn, "pid"):
            if pairp(args):
                return ("AlPid[" + xar_go_render_type_tp(head(args), kw, env, stbl, tpset) + "]")
            else:
                return "AlPid[any]"
        else:
            cname = xar_go_lookup_pascal(str(head(ty)), env, stbl, kw)
            ts = xar_go_render_type_list(args, kw, env, stbl, eff_tp, None)
            if (ts is None):
                return cname
            else:
                return (cname + "[" + string_join(ts, ", ") + "]")
    else:
        return "any"

xar_cge_m_twin(def__2(xar_l_render_type, ty(kw, env, stbl), xar_l_render_type_tp(ty, kw, env, stbl, None)))

# Format a Go function return type, mapping `(values ...)` annotations to native Go multi-return tuple syntax.
def xar_go_render_ret_type_tp(ty, kw, env, stbl, tpset):
    if (pairp(ty) and symbolp(head(ty)) and al_equal(string_downcase(str(head(ty))), "values")):
        ts = xar_go_render_type_list(tail(ty), kw, env, stbl, tpset, None)
        n = xar_proper_list_len(ts)
        if al_num_eq(n, 0):
            return "any"
        elif al_num_eq(n, 1):
            return head(ts)
        else:
            return ("(" + string_join(ts, ", ") + ")")
    else:
        return xar_go_render_type_tp(ty, kw, env, stbl, tpset)

xar_cge_m_twin(def__2(xar_l_render_ret_type, ty(kw, env, stbl), xar_l_render_ret_type_tp(ty, kw, env, stbl, None)), def__2(
    xar_l_multi_ret_ty_p,
    ty(),
    (
        pairp(ty) and
        (
            symbolp(head(ty)) and
            (
                al_equal(string_downcase(str(head(ty))), "values") and
                al_bool((xar_proper_list_len(tail(ty)) >= 2))
            )
        )
    )
))

# Build a parenthesized Go multi-return tuple type of `any` slots for unannotated multi-value functions.
def xar_go_any_tuple(n, acc):
    if (n <= 0):
        return ("(" + string_join(acc, ", ") + ")")
    else:
        return xar_go_any_tuple(al_wrap((n - 1)), cons("any", acc))

# Detect tail (values e1 e2 ...) arity for unannotated functions so Go emits multi-return.
def xar_go_expr_values_arity(e):
    if (not (pairp(e) and symbolp(head(e)))):
        return 0
    else:
        hn = str(head(e))
        args = tail(e)
        if al_equal(hn, "values"):
            k = xar_proper_list_len(args)
            if (k >= 2):
                return k
            else:
                return 0
        elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
            if (pairp(args) and pairp(tail(args))):
                return xar_go_body_values_arity(tail(args))
            else:
                return 0
        elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
            if (pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))):
                return xar_go_body_values_arity(tail(tail(args)))
            else:
                return 0
        elif (al_equal(hn, "progn") or al_equal(hn, "with-arena")):
            return xar_go_body_values_arity(args)
        elif (al_equal(hn, "if") and (xar_proper_list_len(args) >= 2)):
            a1 = xar_go_expr_values_arity(head(tail(args)))
            if (a1 >= 2):
                return a1
            elif pairp(tail(tail(args))):
                return xar_go_expr_values_arity(head(tail(tail(args))))
            else:
                return 0
        else:
            return 0

xar_cge_m_twin(def__2(
    xar_l_body_values_arity,
    body(),
    (0 if (not pairp(body)) else (xar_l_expr_values_arity(head(body)) if (not pairp(tail(body))) else xar_l_body_values_arity(tail(body))))
))

# Render an integer literal for Go, wrapping values outside signed 64-bit range in `alBigInt("...")`.
def xar_go_int_lit(q):
    if ((q > 9223372036854775807) or (q < -9223372036854775808)):
        return ("alBigInt(\"" + str(q) + "\")")
    else:
        return str(q)

xar_cge_m_twin(def__2(
    xar_l_f64_lit,
    x(),
    (
        lambda t0:
            (xar_l_pick("alNaN()", "al_nan()") if (not al_num_eq(x, x)) else (xar_l_pick("alInf(1)", "al_inf(1.0)") if al_equal(t0, "inf") else (xar_l_pick("alInf(-1)", "al_inf(-1.0)") if al_equal(t0, "-inf") else (xar_l_pick("alNegZero()", t0) if al_equal(t0, "-0.0") else t0))))
    )(str(x))
))

xar_cge_m_twin(def__2(
    xar_l_fold_cons,
    ritems(tail_str),
    (
        tail_str
        if (ritems is None)
        else xar_l_fold_cons(
            tail(ritems),
            (xar_l_pick("alCons(", "al_cons(") + head(ritems) + ", " + tail_str + ")")
        )
    )
))

# Render a quoted list as a Go `[]any{...}` slice literal, falling back to `alCons` chains for dotted tails.
def xar_go_render_quote_list(xs, acc):
    if (xs is None):
        return xar_fmt_delim("[]any{", "}", reverse(acc), "\t", True, 96)
    elif (pairp(xs) and (not (symbolp(head(xs)) and al_eq(head(xs), sym("__xa_vec_lit"))))):
        return xar_go_render_quote_list(tail(xs), cons(xar_go_render_quote(head(xs)), acc))
    else:
        return xar_go_fold_cons(acc, xar_go_render_quote(xs))

xar_cge_m_twin(def_(
    xar_l_render_quote_atom,
    q(),
    _to_,
    str,
    (xar_l_pick("nil", "nullptr") if (q is None) else ("true" if al_eq(q, True) else (xar_l_int_lit(q) if numberp(q) else (xar_l_f64_lit(q) if f64p(q) else (xar_l_escape_str(q) if stringp(q) else ((xar_l_pick("alSym(", "al_sym(") + xar_l_escape_str(str(q)) + ")") if symbolp(q) else xar_l_escape_str(format_sexp(q))))))))
))

xar_cge_m_twin(def__2(
    xar_l_render_quote,
    q(),
    (
        lambda opn:
            (
                lambda cls:
                    (
                        lambda u:
                            (
                                lambda tr:
                                    (
                                        lambda lim:
                                            (
                                                lambda cfg:
                                                    xar_render_quote_iter(
                                                        q,
                                                        xar_l_render_quote_atom,
                                                        (lambda items, _is_vec: xar_fmt_delim(opn, cls, items, u, tr, lim)),
                                                        cfg
                                                    )
                                            )([opn, cls, opn, cls, (opn + cls), sym("cons"), xar_l_pick("alCons(", "al_cons("), ", ", ")"])
                                    )(xar_l_pick(96, 88))
                            )(xar_l_pick(True, None))
                    )(xar_l_pick("\t", "  "))
            )(xar_l_pick("}", ")"))
    )(xar_l_pick("[]any{", "sexp("))
))

# Render a quasiquoted list via `alList(...)` or `alCons` chains while threading quasiquote nesting depth.
def xar_go_render_qq_list(xs, env, stbl, depth, acc):
    if (xs is None):
        return ("alList(" + string_join(reverse(acc), ", ") + ")")
    elif pairp(xs):
        return xar_go_render_qq_list(tail(xs), env, stbl, depth, cons(xar_go_render_qq(head(xs), env, stbl, depth), acc))
    else:
        return xar_go_fold_cons(acc, xar_go_render_qq(xs, env, stbl, depth))

xar_cge_m_twin(def__2(
    xar_l_render_qq,
    q(env, stbl, depth),
    (xar_l_pick("nil", "nullptr") if (q is None) else ("true" if al_eq(q, True) else (xar_l_int_lit(q) if numberp(q) else (xar_l_f64_lit(q) if f64p(q) else (xar_l_escape_str(q) if stringp(q) else ((xar_l_pick("alSym(", "al_sym(") + xar_l_escape_str(str(q)) + ")") if symbolp(q) else (xar_l_render_qq_list(xar_vec_to_list(q), env, stbl, depth, None) if vecp(q) else (((
        (xar_l_pick("alUnquote(", "al_unquote(") + xar_l_render_expr(head(tail(q)), env, stbl) + ")")
        if al_num_eq(depth, 1)
        else (xar_l_pick("alList(alSym(\"unquote\"), ", "sexp(al_sym(\"unquote\"), ") + xar_l_render_qq(head(tail(q)), env, stbl, al_wrap((depth - 1))) + ")")
    ) if (symbolp(head(q)) and al_eq(head(q), sym("unquote")) and pairp(tail(q))) else ((
        (xar_l_pick("alUnquoteSplice(", "al_unquote_splice(") + xar_l_render_expr(head(tail(q)), env, stbl) + ")")
        if al_num_eq(depth, 1)
        else (xar_l_pick("alList(alSym(\"unquote-splicing\"), ", "sexp(al_sym(\"unquote-splicing\"), ") + xar_l_render_qq(head(tail(q)), env, stbl, al_wrap((depth - 1))) + ")")
    ) if (symbolp(head(q)) and al_eq(head(q), sym("unquote-splicing")) and pairp(tail(q))) else ((xar_l_pick("alList(alSym(\"quasiquote\"), ", "sexp(al_sym(\"quasiquote\"), ") + xar_l_render_qq(head(tail(q)), env, stbl, al_wrap((depth + 1))) + ")") if (symbolp(head(q)) and al_eq(head(q), sym("quasiquote")) and pairp(tail(q))) else (xar_l_render_qq_list(tail(q), env, stbl, depth, None) if (symbolp(head(q)) and al_eq(head(q), sym("__xa_vec_lit"))) else xar_l_render_qq_list(q, env, stbl, depth, None))))) if pairp(q) else xar_l_escape_str(format_sexp(q))))))))))
))

# Parenthesize a Go subexpression when needed so unary operators or calls bind safely.
def xar_go_wrap_recv(s):
    n = al_len(s)
    if al_num_eq(n, 0):
        return "nil"
    else:
        c0 = al_at(s, 0)
        if (al_num_eq(c0, 45) or
            (al_truthy(xar_str_contains_p(s, " ")) and
                (not al_truthy(xar_balanced_wrap_p(s, 40, 41))) and
                (not al_truthy(xar_balanced_wrap_p(s, 91, 93))))):
            return ("(" + s + ")")
        else:
            return s

xar_cge_m_twin(def__2(
    xar_l_render_cond_list,
    xs(env, stbl, acc),
    (
        reverse(acc)
        if (xs is None)
        else xar_l_render_cond_list(tail(xs), env, stbl, cons(xar_l_render_cond(head(xs), env, stbl), acc))
    )
))

# Render an expression in Go boolean context using native `!`/`&&`/`||` and wrapping non-booleans in `alTruthy(...)`.
def xar_go_render_cond(expr, env, stbl):
    hn = (str(head(expr)) if (pairp(expr) and symbolp(head(expr))) else "")
    local = al_bool((not (xar_env_rmap(env).get(hn) is None)))
    args = (tail(expr) if pairp(expr) else None)
    n = xar_proper_list_len(args)
    if al_truthy(xar_t18_predicate_p(expr)):
        return xar_t18_expr(expr, env, stbl, "go")
    elif ((not al_truthy(local)) and al_equal(hn, "not") and al_num_eq(n, 1)):
        return ("(!" + xar_go_wrap_recv(xar_go_render_cond(head(args), env, stbl)) + ")")
    elif ((not al_truthy(local)) and al_truthy(xar_str_eq2(hn, "and", "or")) and (n >= 2)):
        return xar_fmt_bin_chain(
            xar_go_render_cond_list(args, env, stbl, None),
            ("&&" if al_equal(hn, "and") else "||"),
            "\t",
            96
        )
    else:
        s = xar_go_render_expr(expr, env, stbl)
        if al_truthy(xar_static_bool_p(expr, env)):
            return s
        else:
            return ("alTruthy(" + s + ")")

# Return capped Go tab indentation (<= 200 tabs) for chained `alAnd`/`alOr` assembly.
# local
def xar_go_andor_pad(depth: int) -> str:
    return xar_go_indent((200 if (depth > 200) else depth))

# Assemble outer multiline Go `alAnd`/`alOr` frames in O(N) with a single `bytes-concat`.
# local
def xar_go_andor_ml(fn: str, frames, acc: str, depth: int, rev_pfxs: XarStrlist, sfxs: XarStrlist) -> str:
    if (frames is None):
        mid = xar_indent_cont(acc, xar_go_andor_pad(depth))
        return bytes_concat(xar_chain_rev_append(rev_pfxs, cons(mid, sfxs)))
    else:
        first_s = head(frames)
        p0 = xar_go_andor_pad(depth)
        p1 = xar_go_andor_pad(al_wrap((depth + 1)))
        p2 = xar_go_andor_pad(al_wrap((depth + 2)))
        pfx = (fn + "(\n" + p1 + xar_indent_cont(first_s, p1) + ",\n" + p1 + "func() any {\n" + p2 + "return ")
        sfx = ("\n" + p1 + "},\n" + p0 + ")")
        return xar_go_andor_ml(fn, tail(frames), acc, al_wrap((depth + 2)), cons(pfx, rev_pfxs), cons(sfx, sfxs))

# Fold inner Go `alAnd`/`alOr` frames inline while <= 96 chars with no newline, then assemble in O(N).
# local
def xar_go_andor_fold(fn: str, frames, acc: str) -> str:
    if (frames is None):
        return acc
    else:
        first_s = head(frames)
        can_in = (al_bool((al_len(acc) <= 96)) and al_bool((string_find(acc, "\n", 0) < 0)))
        inline = ((fn + "(" + first_s + ", func() any { return " + acc + " })") if al_truthy(can_in) else "")
        if (al_truthy(can_in) and (al_len(inline) <= 96) and (string_find(inline, "\n", 0) < 0)):
            return xar_go_andor_fold(fn, tail(frames), inline)
        else:
            return xar_go_andor_ml(fn, reverse(frames), acc, 0, None, None)

# Tail-recursively collect Go `alAnd`/`alOr` operand frames left-to-right up to any static-bool suffix.
# local
def xar_go_andor_collect(hn, fn: str, args, env, stbl, idx: int, bt_start: int, frames) -> str:
    if (not pairp(tail(args))):
        return xar_go_andor_fold(fn, frames, xar_go_render_expr(head(args), env, stbl))
    elif (idx >= bt_start):
        vals = xar_go_render_expr_list(args, env, stbl, None)
        tail_s = xar_fmt_bin_chain(vals, ("&&" if al_equal(hn, "and") else "||"), "\t", 96)
        return xar_go_andor_fold(fn, frames, tail_s)
    else:
        first_s = xar_go_render_expr(head(args), env, stbl)
        return xar_go_andor_collect(hn, fn, tail(args), env, stbl, al_wrap((idx + 1)), bt_start, cons(first_s, frames))

# Render value-producing `and`/`or` in Go, using native `&&`/`||` when statically boolean and lazy `alAnd`/`alOr` thunks otherwise.
def xar_go_render_andor(hn, args, env, stbl):
    fargs = xar_flatten_andor_args(hn, args, env)
    if (not pairp(fargs)):
        if al_equal(hn, "and"):
            return "true"
        else:
            return "nil"
    elif (not pairp(tail(fargs))):
        return xar_go_render_expr(head(fargs), env, stbl)
    else:
        return xar_go_andor_collect(hn, ("alAnd" if al_equal(hn, "and") else "alOr"), fargs, env, stbl, 0, xar_andor_bool_tail_start(fargs, env, 0, -1), None)

# Map Alien arithmetic, bitwise, and comparison primitives to their corresponding Go infix operator tokens.
def xar_go_infix_op(hn):
    if (al_equal(hn, "+") or al_equal(hn, "fx+") or al_equal(hn, "f64+")):
        return "+"
    elif (al_equal(hn, "-") or al_equal(hn, "fx-") or al_equal(hn, "f64-")):
        return "-"
    elif (al_equal(hn, "*") or al_equal(hn, "fx*") or al_equal(hn, "f64*")):
        return "*"
    elif al_equal(hn, "f64/"):
        return "/"
    elif al_equal(hn, "fxand"):
        return "&"
    elif al_equal(hn, "fxor"):
        return "|"
    elif al_equal(hn, "fxxor"):
        return "^"
    elif al_equal(hn, "fxshl"):
        return "<<"
    elif al_equal(hn, "fxshr"):
        return ">>"
    elif (al_equal(hn, "<") or al_equal(hn, "fx<") or al_equal(hn, "f64<")):
        return "<"
    elif (al_equal(hn, "<=") or al_equal(hn, "fx<=") or al_equal(hn, "f64<=")):
        return "<="
    elif (al_equal(hn, ">") or al_equal(hn, "fx>") or al_equal(hn, "f64>")):
        return ">"
    elif (al_equal(hn, ">=") or al_equal(hn, "fx>=") or al_equal(hn, "f64>=")):
        return ">="
    elif (al_equal(hn, "=") or al_equal(hn, "fx=") or al_equal(hn, "f64=")):
        return "=="
    else:
        return None

# Check whether a Go infix operator is a comparison requiring chained `&&` expansion for 3+ operands.
def xar_go_cmp_op_p(op):
    return (
        al_equal(op, "<") or
        (al_equal(op, "<=") or (al_equal(op, ">") or (al_equal(op, ">=") or al_equal(op, "=="))))
    )

xar_cge_m_twin(def__2(
    xar_l_render_cmp_chain,
    op(vals, acc),
    (
        ("(" + string_join(reverse(acc), " && ") + ")")
        if ((vals is None) or (tail(vals) is None))
        else xar_l_render_cmp_chain(
            op,
            tail(vals),
            cons(("(" + head(vals) + " " + op + " " + head(tail(vals)) + ")"), acc)
        )
    )
))

# Render an Alien infix call in Go, handling 0-ary identities, unary negation, and variadic comparison chains.
def xar_go_render_infix_raw(hn, args, env, stbl):
    op = xar_go_infix_op(hn)
    n = xar_proper_list_len(args)
    if al_num_eq(n, 0):
        if (al_equal(hn, "+") or al_equal(hn, "fx+") or al_equal(hn, "f64+")):
            return "0"
        elif (al_equal(hn, "*") or al_equal(hn, "fx*") or al_equal(hn, "f64*")):
            return "1"
        else:
            return (xar_go_sanitize_ident(hn, xar_env_kw(env)) + "()")
    elif al_num_eq(n, 1):
        a0 = xar_go_render_expr(head(args), env, stbl)
        if (al_equal(hn, "-") or al_equal(hn, "fx-") or al_equal(hn, "f64-")):
            return ("(-" + xar_go_wrap_recv(a0) + ")")
        elif (al_equal(hn, "+") or
            al_equal(hn, "fx+") or
            al_equal(hn, "f64+") or
            al_equal(hn, "*") or
            al_equal(hn, "fx*") or
            al_equal(hn, "f64*")):
            return a0
        else:
            return (xar_go_sanitize_ident(hn, xar_env_kw(env)) + "(" + a0 + ")")
    elif (al_truthy(xar_go_cmp_op_p(op)) and (n >= 3)):
        return xar_go_render_cmp_chain(op, xar_go_render_expr_list(args, env, stbl, None), None)
    elif (al_truthy(xar_str_eq2(hn, "fxshl", "fxshr")) and al_num_eq(n, 2)):
        a0 = xar_go_render_expr(head(args), env, stbl)
        a1 = xar_go_render_expr(head(tail(args)), env, stbl)
        fn = ("alShl" if al_equal(hn, "fxshl") else "alShr")
        return (fn + "(" + a0 + ", " + a1 + ")")
    else:
        vals = xar_go_render_expr_list(args, env, stbl, None)
        return ("(" + string_join(vals, (" " + op + " ")) + ")")

# Render a Go infix expression, wrapping fixnum arithmetic ops in `alWrap(...)` to preserve 61-bit wrap semantics.
def xar_go_render_infix(hn, args, env, stbl):
    s = xar_go_render_infix_raw(hn, args, env, stbl)
    if (al_truthy(xar_fx_wrap_op_p(hn)) and (xar_proper_list_len(args) >= 1)):
        return ("alWrap(" + s + ")")
    else:
        return s

xar_cge_m_twin(def__2(
    xar_l_render_expr_list,
    xs(env, stbl, acc),
    (reverse(acc) if (xs is None) else (xar_l_render_expr_list(tail(xs), env, stbl, cons(xar_l_render_expr(head(xs), env, stbl), acc)) if pairp(xs) else reverse(cons(xar_l_render_expr(xs, env, stbl), acc))))
))

# Pair alternating key/value Go expressions into `k: v` entries for a Go map literal.
def xar_go_render_map_pairs(vals: XarStrlist, acc: XarStrlist) -> XarStrlist:
    if (vals is None):
        return reverse(acc)
    else:
        k = head(vals)
        v = al_list_head_or(tail(vals), "nil")
        rem = (tail(tail(vals)) if pairp(tail(vals)) else None)
        return xar_go_render_map_pairs(rem, cons((k + ": " + v), acc))

# Render `(map k1 v1 ...)` as a Go `map[any]any{...}` composite literal.
def xar_go_render_map_expr(args, env, stbl):
    if (args is None):
        return "map[any]any{}"
    else:
        vals = xar_go_render_expr_list(args, env, stbl, None)
        pairs = xar_go_render_map_pairs(vals, None)
        return xar_fmt_delim("map[any]any{", "}", pairs, "\t", True, 96)

# Format struct or ADT variant constructor arguments as exported `Field: val` Go composite-literal entries.
def xar_go_struct_lit_fields(fnames, vals, kw, acc):
    if ((fnames is None) or (vals is None)):
        return string_join(reverse(acc), ", ")
    else:
        fnm = xar_go_field_name(str(head(fnames)), kw)
        return xar_go_struct_lit_fields(tail(fnames), tail(vals), kw, cons((fnm + ": " + head(vals)), acc))

xar_cge_m_twin(def__2(
    xar_l_adt_vname,
    hn(env, stbl, kw),
    (
        lambda ak, _bk, _m, _tm:
            (
                lambda ren:
                    (ren if stringp(ren) else xar_l_lookup_pascal(hn, env, stbl, kw))
            )((
                    stbl.get((xar_l_pick("__go_vrename_", "__cpp_vrename_") + ak))
                    if ((not (ak is None)) and (not (stbl is None)))
                    else None
                ))
    )(*(xar_resolve_adt_var(hn, env, stbl)))
), def__2(
    xar_l_extract_targs,
    ty_str(adt_name),
    (
        al_sub(ty_str, al_len(adt_name), al_len(ty_str))
        if (stringp(ty_str) and
            stringp(adt_name) and
            (al_len(ty_str) > al_len(adt_name)) and
            al_truthy(string_eq_at(ty_str, 0, (adt_name + xar_l_pick("[", "<")))))
        else ""
    )
))

# Render an ADT variant constructor call as a Go composite struct literal, applying any multi-variant
# rename and expected generic type-argument instantiation (e.g. `GBoxVariant[int64]`).
def xar_go_render_adt_lit_ty(hn, args, env, stbl, exp_ty):
    ak, bk, _m, _tm = xar_resolve_adt_var(hn, env, stbl)
    kw = xar_env_kw(env)
    vname0 = xar_go_adt_vname(hn, env, stbl, kw)
    adt_tname = (stbl.get(("__go_vgeneric_" + ak)) if ((not (ak is None)) and (not (stbl is None))) else None)
    targs = (
        xar_go_extract_targs(exp_ty, adt_tname)
        if (not (adt_tname is None))
        else xar_go_extract_targs(exp_ty, vname0)
    )
    vname = (vname0 + targs)
    fnames = (None if (bk is None) else stbl.get(bk))
    vals = xar_go_render_expr_list(args, env, stbl, None)
    vn = xar_proper_list_len(vals)
    fn = xar_proper_list_len(fnames)
    if al_num_eq(vn, 0):
        return (vname + "{}")
    elif al_num_eq(vn, fn):
        return (vname + "{" + xar_go_struct_lit_fields(fnames, vals, kw, None) + "}")
    else:
        return (vname + "{" + string_join(vals, ", ") + "}")

xar_cge_m_twin(def__2(
    xar_l_render_adt_lit,
    hn(args, env, stbl),
    xar_l_render_adt_lit_ty(hn, args, env, stbl, None)
))

# Render function call arguments in Go while passing expected parameter types to direct generic ADT
# constructor calls and bare zero-field ADT constructors so Go structs receive their type instantiation.
def xar_go_render_call_args(xs, ptys, env, stbl, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(xs):
        a = head(xs)
        et = (head(ptys) if pairp(ptys) else None)
        rem_pt = (tail(ptys) if (pairp(ptys) and pairp(tail(ptys))) else ptys)
        s = (xar_go_render_adt_lit_ty(str(head(a)), tail(a), env, stbl, xar_go_render_type(et, xar_env_kw(env), env, stbl)) if ((not (et is None)) and
            pairp(a) and
            symbolp(head(a)) and
            al_truthy(xar_adt_ctor_head_p(str(head(a)), env, stbl))) else (xar_go_render_adt_lit_ty(str(a), None, env, stbl, xar_go_render_type(et, xar_env_kw(env), env, stbl)) if ((not (et is None)) and
            symbolp(a) and
            (xar_env_rmap(env).get(str(a)) is None) and
            al_truthy(xar_adt_zero_field_in_p(a, env, stbl))) else xar_go_render_expr(a, env, stbl)))
        return xar_go_render_call_args(tail(xs), rem_pt, env, stbl, cons(s, acc))
    else:
        return reverse(cons(xar_go_render_expr(xs, env, stbl), acc))

xar_cge_m_twin(def__2(
    xar_l_special_head_p,
    hn(),
    al_or(
        xar_special_head_p(hn),
        lambda: (
            al_equal(hn, "quasiquote") or
            (
                al_equal(hn, "unquote") or
                (
                    al_equal(hn, "unquote-splicing") or
                    (al_equal(hn, "catch-return") or (al_equal(hn, "return-val") or al_equal(hn, "values")))
                )
            )
        )
    )
), def__2(
    xar_l_compound_form_p,
    e(),
    (
        (
            (
                lambda hn:
                    (
                        al_equal(hn, "let") or
                        (
                            al_equal(hn, "par-let") or
                            (
                                al_equal(hn, "let*") or
                                (
                                    al_equal(hn, "mv-let") or
                                    (
                                        al_equal(hn, "bind") or
                                        (
                                            al_equal(hn, "progn") or
                                            (
                                                al_equal(hn, "with-arena") or
                                                (
                                                    al_equal(hn, "if") or
                                                    (
                                                        al_equal(hn, "cond") or
                                                        (
                                                            al_equal(hn, "case") or
                                                            (
                                                                al_equal(hn, "match") or
                                                                (
                                                                    al_equal(hn, "recv-match") or
                                                                    (
                                                                        al_equal(hn, "error") or
                                                                        (
                                                                            al_equal(hn, "catch-return") or
                                                                            (
                                                                                al_equal(hn, "return-val") or
                                                                                (al_equal(hn, "setq") or (al_equal(hn, "while") or al_equal(hn, "->>")))
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
            )(str(head(e)))
            if symbolp(head(e))
            else None
        )
        if pairp(e)
        else None
    )
))

# Wrap a statement-oriented Alien form in an immediately invoked Go `func() any { ... }()` expression,
# clearing any enclosing concrete return type so nested ADT literals are not mis-instantiated.
def xar_go_render_iife(expr, env, stbl):
    stbl_any = (None if (stbl is None) else map_put(stbl, "__go_cur_ret_ty", None))
    bstr = xar_go_render_stmts([expr], "ret", 1, env, stbl_any, None, None)
    return ("func() any {\n" + bstr + "}()")

# Render a `(lambda ((x T) y) [-> RetType] body...)` form as a Go anonymous `func(...) RetType { ... }` literal.
def xar_go_render_lambda_expr(params, rest, env, stbl):
    has_ret, raw_ret, body = xar_split_defun_body(rest)
    pnames, ptypes, has_rest, _preqs, _uniqs, env2 = xar_go_bind_params(params, None, env, stbl)
    ret_ty_expr, _hrp, _rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl, xar_eff_tpset(None, stbl), xar_env_to_mod_ctx(env))
    if al_truthy(has_ret)
    else (None, None, None)
)
    kw = xar_env_kw(env)
    pstr = xar_go_fmt_params(pnames, ptypes, has_rest, None)
    multi_ret = (xar_go_multi_ret_ty_p(ret_ty_expr) if al_truthy(has_ret) else None)
    ret_ann = (xar_go_render_ret_type_tp(ret_ty_expr, kw, env2, stbl, None) if al_truthy(has_ret) else "any")
    ret_mode = ("ret" if (al_equal(ret_ann, "any") or al_num_eq(al_len(ret_ann), 0)) else "ret-typed")
    stbl_body = (None if (stbl is None) else (map_put(stbl, "__go_cur_ret_ty", ret_ann) if (al_equal(ret_mode, "ret-typed") and (not al_truthy(multi_ret))) else map_put(stbl, "__go_cur_ret_ty", None)))
    ret_sp = ("" if al_num_eq(al_len(ret_ann), 0) else (" " + ret_ann))
    b1 = ([None] if (body is None) else body)
    bstr = xar_go_render_stmts(b1, ret_mode, 1, env2, stbl_body, multi_ret, None)
    return ("func(" + pstr + ")" + ret_sp + " {\n" + bstr + "}")

# Render a Go expression in tail return position, propagating the enclosing function's concrete
# return type into direct and zero-field generic ADT constructors when present, and rendering a
# value-position `and`/`or` in boolean context when the function returns `bool` (the lazy
# `alAnd`/`alOr` thunks yield `any`, which Go will not return as a `bool`).
def xar_go_render_ret_expr(expr, env, stbl):
    rty = (None if (stbl is None) else stbl.get("__go_cur_ret_ty"))
    if (stringp(rty) and
        (al_len(rty) > 0) and
        pairp(expr) and
        symbolp(head(expr)) and
        al_truthy(xar_adt_ctor_head_p(str(head(expr)), env, stbl))):
        return xar_go_render_adt_lit_ty(str(head(expr)), tail(expr), env, stbl, rty)
    elif (stringp(rty) and
        (al_len(rty) > 0) and
        symbolp(expr) and
        (xar_env_rmap(env).get(str(expr)) is None) and
        al_truthy(xar_adt_zero_field_in_p(expr, env, stbl))):
        return xar_go_render_adt_lit_ty(str(expr), None, env, stbl, rty)
    elif (al_equal(rty, "bool") and
        pairp(expr) and
        symbolp(head(expr)) and
        al_truthy(xar_str_eq2(str(head(expr)), "and", "or")) and
        (xar_env_rmap(env).get(str(head(expr))) is None) and
        al_truthy(xar_proper_list_p(tail(expr))) and
        (xar_proper_list_len(tail(expr)) >= 2) and
        (not al_truthy(xar_all_static_bool_p(tail(expr), env)))):
        return xar_go_render_cond(expr, env, stbl)
    elif (stringp(rty) and (al_len(rty) > 0)):
        t15_hit = xar_t15_go_render_ret_hook(expr, rty, env, stbl)
        if (not (t15_hit is None)):
            return t15_hit
        else:
            return xar_go_render_expr(expr, env, stbl)
    else:
        return xar_go_render_expr(expr, env, stbl)

# Render a user function call in Go, passing any prescanned parameter types so direct generic ADT
# constructor arguments receive their expected Go type instantiation.
def xar_go_render_user_call(hn, args, env, stbl):
    fn = xar_go_env_lookup(hn, env, stbl)
    cm = xar_env_curmod(env)
    low = string_downcase(hn)
    ptys = (
        None
        if (stbl is None)
        else (
            lambda h1:
                (h1 if (not (h1 is None)) else stbl.get(("__go_fn_ptys_" + low)))
        )((None if (cm is None) else stbl.get(("__go_fn_ptys_" + cm + "/" + low))))
    )
    vals = (
        xar_go_render_expr_list(args, env, stbl, None)
        if (ptys is None)
        else xar_go_render_call_args(args, ptys, env, stbl, None)
    )
    return xar_fmt_delim((fn + "("), ")", vals, "\t", True, 96)

xar_cge_m_twin(def_(
    xar_l_m_call,
    pre(suf, args, env, stbl),
    (pre + string_join(xar_l_render_expr_list(args, env, stbl, None), ", ") + suf)
))

# Dispatch symbol-headed call expressions to Go special forms, runtime helpers, ADT constructors, or ordinary function calls.
def xar_go_render_builtin_expr(expr, env, stbl):
    hd = head(expr)
    args = tail(expr)
    hn = str(hd)
    n = xar_proper_list_len(args)
    return xar_cge_m_cond(hn, n, xar_go_m_call(args, env, stbl), (al_equal(hn, "__xar_t15_call"))(xar_t15_go_render_call(args, env, stbl)), (al_equal(hn, "__xar_t15_generic"))(xar_t15_go_render_generic(args, env, stbl)), (al_equal(hn, "__xar_t18b_dyn_pack"))(xar_t18b_go_dyn_pack(args, env, stbl)), (al_equal(hn, "__xar_t18b_dyn_call"))(xar_t18b_go_dyn_call(args, env, stbl)), (al_equal(hn, "__xar_t21_vecop"))(xar_t21_render_go(args, env, stbl)), (
        al_bool((not al_truthy(xar_go_special_head_p(hn)))) and
        al_bool((not (xar_env_rmap(env).get(hn) is None)))
    )(xar_go_render_user_call(hn, args, env, stbl)), xar_fpx_builtin_p(hn)(xar_go_m_call((xar_fpx_helper(hn, n, "go") + "("), ")", args, env, stbl)), (al_equal(hn, "quote"))((xar_go_render_quote(head(args)) if pairp(args) else "nil")), (al_equal(hn, "quasiquote"))((("alQuasiquote(" + xar_go_render_qq(head(args), env, stbl, 1) + ")") if pairp(args) else "nil")), "alUnquote"(1, "unquote"), "alUnquoteSplice"(1, "unquote-splicing"), (al_equal(hn, "->>"))(xar_go_render_expr(xar_desugar_thread(args, env), env, stbl)), (al_equal(hn, "__xa_vec_lit"))(
        (
            lambda cnt, inner:
                (
                    xar_repeat_wrap("[]any{", "}", cnt, xar_go_render_expr(inner, env, stbl))
                    if (cnt >= 2)
                    else xar_fmt_delim("[]any{", "}", xar_go_render_expr_list(args, env, stbl, None), "\t", True, 96)
                )
        )(*(xar_peel_singleton_vec(expr, 0)))
    ), (xar_str_eq2(hn, "and", "or"))(xar_go_render_andor(hn, args, env, stbl)), "alEq"(2, "eq"), "alEqual"(2, "equal"), (al_bool((n >= 2)) if al_truthy(xar_str_eq2(hn, "/", "fx/")) else None)(
        (
            lambda vals:
                (
                    lambda folded:
                        (("alWrap(" + folded + ")") if al_equal(hn, "fx/") else folded)
                )(xar_render_helper_fold("alDiv", tail(vals), head(vals)))
        )(xar_go_render_expr_list(args, env, stbl, None))
    ), (al_bool((n >= 2)) if al_truthy(xar_str_eq2(hn, "mod", "fxmod")) else None)(
        (
            lambda vals:
                xar_render_helper_fold("alMod", tail(vals), head(vals))
        )(xar_go_render_expr_list(args, env, stbl, None))
    ), xar_go_infix_op(hn)(xar_go_render_infix(hn, args, env, stbl)), (al_equal(hn, "not") and al_bool(al_num_eq(n, 1)))(xar_go_render_cond(expr, env, stbl)), ("("(" == nil)"))(1, "null"), (al_equal(hn, "if") and al_bool((n >= 2)))(
        (
            lambda c, th, el:
                (
                    xar_go_render_iife(expr, env, stbl)
                    if (al_truthy(xar_str_contains_p(c, "\n")) or
                        al_truthy(xar_str_contains_p(th, "\n")) or
                        al_truthy(xar_str_contains_p(el, "\n")))
                    else ("func() any { if " + c + " { return " + th + " }; return " + el + " }()")
                )
        )(xar_go_render_cond(head(args), env, stbl), xar_go_render_expr(head(tail(args)), env, stbl), (xar_go_render_expr(head(tail(tail(args))), env, stbl) if (n >= 3) else "nil"))
    ), "alAt"(2, "at", "char-code-at", "byte"), "alVecRef"(2, "vec-ref", "i64-vec-ref", "f64-vec-ref", "f32-vec-ref", "i32-vec-ref", "u8-vec-ref"), "alVecFromList"(
        1,
        "i64-vec-from-list",
        "f64-vec-from-list",
        "f32-vec-from-list",
        "i32-vec-from-list",
        "u8-vec-from-list"
    ), "alVecSum"(1, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"), (al_bool(al_num_eq(n, 2)) if al_truthy(xar_str_eq2(hn, "map-get", "get")) else None)(xar_t15_go_render_map_read(hn, args, env, stbl)), (al_bool(al_num_eq(n, 3)) if al_truthy(xar_str_eq2(hn, "map-get-or", "get-or")) else None)(xar_t15_go_render_map_read(hn, args, env, stbl)), "alVecGetOr"(3, "vec-get-or", "pvec-get-or"), "alListHeadOr"(2, "list-head-or"), "alHas"(2, "map-has", "has"), "alMapFold"(3, "map-fold"), "alPut"(3, "map-put", "put"), "alDel"(2, "map-del", "del"), "alSub"(3, "slice", "substring", "sub"), "alLen"(
        1,
        "string-length",
        "vec-len",
        "map-len",
        "length",
        "slice-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len",
        "len"
    ), (xar_str_eq2(hn, "string-append", "cat"))(
        (
            lambda vals:
                ("\"\"" if (vals is None) else (head(vals) if (tail(vals) is None) else ("alCat(" + string_join(vals, ", ") + ")")))
        )(xar_go_render_expr_list(args, env, stbl, None))
    ), "alStr"(1, "str", "number-to-string", "symbol-to-string", "f64->str"), "alSym"(1, "string-to-symbol", "sym"), "alInt"(1, "int", "string-to-number", "f64->int"), (al_equal(hn, "cons") and al_bool(al_num_eq(n, 2)))(
        (
            lambda cnt, hs, tail_2:
                (
                    xar_wrap_cons_chain(
                        "alCons(",
                        ", ",
                        ")",
                        xar_go_render_expr_list(hs, env, stbl, None),
                        xar_go_render_expr(tail_2, env, stbl)
                    )
                    if (cnt >= 16)
                    else xar_go_m_call("alCons(", ")", args, env, stbl)
                )
        )(*(xar_peel_cons_chain(expr, env, None, 0)))
    ), (al_equal(hn, "car") and al_bool(al_num_eq(n, 1)))(
        (
            lambda pacc:
                (
                    pacc
                    if (not (pacc is None))
                    else ("alHead(" + xar_go_render_expr(head(args), env, stbl) + ")")
                )
        )(xar_t15_go_pair_field_access(hn, head(args), env, stbl))
    ), (al_equal(hn, "cdr") and al_bool(al_num_eq(n, 1)))(
        (
            lambda pacc:
                (
                    pacc
                    if (not (pacc is None))
                    else ("alTail(" + xar_go_render_expr(head(args), env, stbl) + ")")
                )
        )(xar_t15_go_pair_field_access(hn, head(args), env, stbl))
    ), "alHead(alTail("("))")(1, "cadr"), "alTail(alTail("("))")(1, "cddr"), (al_equal(hn, "list") and al_bool(al_num_eq(n, 0)))("nil"), (xar_str_eq2(hn, "list", "vec"))(
        (
            lambda de:
                xar_fmt_delim(
                    ("[]" + ("any" if (de is None) else de) + "{"),
                    "}",
                    xar_go_render_expr_list(args, env, stbl, None),
                    "\t",
                    True,
                    96
                )
        )(xar_t18b_go_dyn_list_elem(args, env, stbl))
    ), (al_equal(hn, "make-map") and al_bool(al_num_eq(n, 0)))("map[any]any{}"), (al_equal(hn, "map"))(xar_go_render_map_expr(args, env, stbl)), (al_equal(hn, "funcall") and al_bool((n >= 1)))(
        (
            lambda f, rest_vals:
                (f + "(" + string_join(rest_vals, ", ") + ")")
        )(xar_go_wrap_recv(xar_go_render_expr(head(args), env, stbl)), xar_go_render_expr_list(tail(args), env, stbl, None))
    ), "alApply"(2, "apply"), (al_equal(hn, "future") and al_bool((n >= 1)))(
        (
            lambda bstr:
                ("alFuture(func() any {\n" + bstr + "})")
        )(xar_go_render_stmts(args, "ret", 1, env, stbl, None, None))
    ), "alForce"(1, "force"), (al_equal(hn, "values"))(
        (
            lambda vals:
                ("nil" if (vals is None) else (head(vals) if (tail(vals) is None) else ("alValues(" + string_join(vals, ", ") + ")")))
        )(xar_go_render_expr_list(args, env, stbl, None))
    ), (al_equal(hn, "lambda"))(
        (
            xar_go_render_lambda_expr(head(args), tail(args), env, stbl)
            if pairp(args)
            else xar_go_render_lambda_expr(None, None, env, stbl)
        )
    ), (al_equal(hn, "catch-return"))(
        (
            lambda bstr:
                ("alCatchReturn(func() any {\n" + bstr + "})")
        )(xar_go_render_stmts(([None] if (args is None) else args), "ret", 1, env, stbl, None, None))
    ), (al_equal(hn, "return-val"))(("alReturnVal(" + ("nil" if (args is None) else xar_go_render_expr(head(args), env, stbl)) + ")")), (al_equal(hn, "error"))(
        (
            lambda vals:
                ("func() any { panic(" + al_list_head_or(vals, "\"error\"") + ") }()")
        )(xar_go_render_expr_list(args, env, stbl, None))
    ), (
        al_equal(hn, "let") or
        (
            al_equal(hn, "par-let") or
            (
                al_equal(hn, "let*") or
                (
                    al_equal(hn, "mv-let") or
                    (
                        al_equal(hn, "bind") or
                        (
                            al_equal(hn, "progn") or
                            (
                                al_equal(hn, "with-arena") or
                                (
                                    al_equal(hn, "cond") or
                                    (
                                        al_equal(hn, "case") or
                                        (
                                            al_equal(hn, "match") or
                                            (al_equal(hn, "recv-match") or (al_equal(hn, "setq") or al_equal(hn, "while")))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )(
        ("nil" if (al_equal(hn, "setq") and
            (not (al_num_eq(xar_proper_list_len(args), 2) and symbolp(head(args))))) else ("nil" if (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) and (not (pairp(args) and pairp(tail(args))))) else ("nil" if ((al_equal(hn, "let") or
                al_equal(hn, "par-let") or
                al_equal(hn, "let*") or
                al_equal(hn, "case") or
                al_equal(hn, "match") or
                al_equal(hn, "recv-match") or
                al_equal(hn, "while")) and
            (not pairp(args))) else xar_go_render_iife(expr, env, stbl))))
    ), (xar_adt_ctor_head_p(hn, env, stbl))(xar_go_render_adt_lit(hn, args, env, stbl)), (xar_t21a_call_p(hn, env, stbl))(xar_t21a_go_call(hn, args, env, stbl)), t(xar_go_render_user_call(hn, args, env, stbl)))

# Render any Alien expression in value position to a Go expression string, handling atoms, zero-field ADTs, vectors, and calls.
def xar_go_render_expr(expr, env, stbl):
    if al_truthy(xar_t18_marker_p(expr)):
        return xar_t18_expr(expr, env, stbl, "go")
    elif (expr is None):
        return "nil"
    elif (al_eq(expr, True) and (xar_env_rmap(env).get("t") is None)):
        return "true"
    elif numberp(expr):
        return xar_go_int_lit(expr)
    elif f64p(expr):
        return xar_go_f64_lit(expr)
    elif stringp(expr):
        return xar_go_escape_str(expr)
    elif symbolp(expr):
        if ((xar_env_rmap(env).get(str(expr)) is None) and
            al_truthy(xar_adt_zero_field_in_p(expr, env, stbl))):
            return (xar_go_adt_vname(str(expr), env, stbl, xar_env_kw(env)) + "{}")
        else:
            return xar_go_env_lookup(str(expr), env, stbl)
    elif vecp(expr):
        cnt, inner = xar_peel_singleton_vec(expr, 0)
        if (cnt >= 2):
            return xar_repeat_wrap("[]any{", "}", cnt, xar_go_render_expr(inner, env, stbl))
        else:
            return xar_fmt_delim(
                "[]any{",
                "}",
                xar_go_render_expr_list(xar_vec_to_list(expr), env, stbl, None),
                "\t",
                True,
                96
            )
    elif pairp(expr):
        hd = head(expr)
        if symbolp(hd):
            return xar_go_render_builtin_expr(expr, env, stbl)
        else:
            fn = xar_go_wrap_recv(xar_go_render_expr(hd, env, stbl))
            vals = xar_go_render_expr_list(tail(expr), env, stbl, None)
            return xar_fmt_delim((fn + "("), ")", vals, "\t", True, 96)
    else:
        return "nil"

xar_cge_m_twin(def__2(
    xar_l_pat_or,
    pats(scrut, env, stbl, acc),
    (
        ("false" if (acc is None) else ("(" + string_join(reverse(acc), " || ") + ")"))
        if (not pairp(pats))
        else xar_l_pat_or(tail(pats), scrut, env, stbl, cons(xar_l_pat_cond(head(pats), scrut, env, stbl), acc))
    )
))

# Compile a fixed-length `(list ...)` match pattern into nested Go `alIsPair`/`alHead`/`alTail` checks ending in `== nil`.
def xar_go_pat_list(pats, scrut, env, stbl):
    if (not pairp(pats)):
        return ("(" + scrut + " == nil)")
    else:
        c0 = xar_go_pat_cond(head(pats), ("alHead(" + scrut + ")"), env, stbl)
        c1 = xar_go_pat_list(tail(pats), ("alTail(" + scrut + ")"), env, stbl)
        parts = (
            [("alIsPair(" + scrut + ")"), c1]
            if al_equal(c0, "true")
            else [("alIsPair(" + scrut + ")"), c0, c1]
        )
        return xar_fmt_bin_chain(parts, "&&", "\t", 96)

# Compile a `(vec ...)` match pattern into a Go `alIsVec` + length check conjoined with indexed element predicates.
def xar_go_pat_vec(pats, idx, n, scrut, env, stbl, acc):
    if (not pairp(pats)):
        hdr = ("alIsVec(" + scrut + ") && (alLen(" + scrut + ") == " + str(n) + ")")
        return ("(" + string_join(cons(hdr, reverse(acc)), " && ") + ")")
    else:
        return xar_go_pat_vec(tail(pats), al_wrap((idx + 1)), n, scrut, env, stbl, cons(xar_go_pat_cond(head(pats), ("alAt(" + scrut + ", " + str(idx) + ")"), env, stbl), acc))

xar_cge_m_twin(def__2(
    xar_l_scrut_is_struct_p,
    scrut(sname, stbl),
    (
        None
        if (stbl is None)
        else (
            lambda lt:
                (
                    (
                        True
                        if al_equal(lt, sname)
                        else (string_eq_at(lt, 0, (sname + xar_l_pick("[", "<"))) if (al_len(lt) > al_len(sname)) else None)
                    )
                    if stringp(lt)
                    else None
                )
        )(stbl.get((xar_l_pick("__go_ltype_", "__cpp_ltype_") + scrut)))
    )
), def__2(
    xar_l_single_adt_p,
    hn(env, stbl),
    (
        lambda ak, _bk, _m, _tm:
            (
                al_bool((not (ak is None))) and
                (
                    al_bool((not (stbl is None))) and
                    al_bool(((xar_l_pick("__go_single_", "__cpp_single_") + ak) in stbl))
                )
            )
    )(*(xar_resolve_adt_var(hn, env, stbl)))
))

# Compile struct or ADT pattern sub-patterns into Go field predicates, using direct field selection
# when the scrutinee already has the concrete struct type and type assertions otherwise.
def xar_go_pat_struct_fields(sname, direct, wrap_any, fields, args, scrut, env, stbl, acc):
    if ((not pairp(fields)) or (not pairp(args))):
        return reverse(acc)
    else:
        f = xar_go_field_name(str(head(fields)), xar_go_stbl_kw(stbl))
        facc = ((scrut + "." + f) if al_truthy(direct) else (("any(" + scrut + ").(" + sname + ")." + f) if al_truthy(wrap_any) else (scrut + ".(" + sname + ")." + f)))
        sub = xar_go_pat_cond(head(args), facc, env, stbl)
        return xar_go_pat_struct_fields(sname, direct, wrap_any, tail(fields), tail(args), scrut, env, stbl, (acc if al_equal(sub, "true") else cons(sub, acc)))

xar_cge_m_twin(def__2(
    xar_l_pat_struct_name,
    hn(scrut, env, stbl, kw),
    (
        lambda vname0:
            (
                lambda ak, _bk, _m, _tm:
                    (
                        lambda adt_tname:
                            (
                                lambda lt:
                                    (
                                        lambda targs:
                                            (vname0 + targs)
                                    )((
                                            (xar_l_pick(xar_l_extract_targs, xar_l_extract_targs_any))(lt, adt_tname)
                                            if ((not (adt_tname is None)) and stringp(lt))
                                            else ""
                                        ))
                            )((None if (stbl is None) else stbl.get((xar_l_pick("__go_ltype_", "__cpp_ltype_") + scrut))))
                    )((
                            stbl.get((xar_l_pick("__go_vgeneric_", "__cpp_vgeneric_") + ak))
                            if ((not (ak is None)) and (not (stbl is None)))
                            else None
                        ))
            )(*(xar_resolve_adt_var(hn, env, stbl)))
    )(xar_l_adt_vname(hn, env, stbl, kw))
))

# Compile a struct or ADT variant pattern into a zero-import Go type-assertion check (or direct match
# when the scrutinee already holds a 1-variant concrete struct) conjoined with field predicates.
def xar_go_pat_struct(hn, fields, args, scrut, env, stbl):
    kw = xar_go_stbl_kw(stbl)
    sname = xar_go_pat_struct_name(hn, scrut, env, stbl, kw)
    is_single = xar_go_single_adt_p(hn, env, stbl)
    direct = (xar_go_scrut_is_struct_p(scrut, sname, stbl) if al_truthy(is_single) else None)
    hdr = ("true" if al_truthy(direct) else (("func() bool { _, ok := any(" + scrut + ").(" + sname + "); return ok }()") if al_truthy(is_single) else ("func() bool { _, ok := " + scrut + ".(" + sname + "); return ok }()")))
    subs = xar_go_pat_struct_fields(sname, direct, is_single, fields, args, scrut, env, stbl, None)
    if (subs is None):
        return hdr
    elif al_truthy(direct):
        if (tail(subs) is None):
            return head(subs)
        else:
            return ("(" + string_join(subs, " && ") + ")")
    else:
        return ("(" + string_join(cons(hdr, subs), " && ") + ")")

# Compile a quoted literal pattern into a Go `==` test for scalars/symbols or `alEqual` for compound values.
def xar_go_pat_quote_eq(q, scrut):
    if (q is None):
        return ("(" + scrut + " == nil)")
    elif al_eq(q, True):
        return ("(" + scrut + " == true)")
    elif (numberp(q) or al_truthy(xar_finite_f64_p(q)) or stringp(q) or symbolp(q)):
        return ("(" + scrut + " == " + xar_go_render_quote(q) + ")")
    else:
        return ("alEqual(" + scrut + ", " + xar_go_render_quote(q) + ")")

# Compile a single Alien `match` pattern into a Go boolean predicate expression over the scrutinee.
def xar_go_pat_cond(pat, scrut, env, stbl):
    if (pat is None):
        return ("(" + scrut + " == nil)")
    elif al_eq(pat, True):
        return ("(" + scrut + " == true)")
    elif numberp(pat):
        return ("(" + scrut + " == " + xar_go_int_lit(pat) + ")")
    elif f64p(pat):
        if al_truthy(xar_finite_f64_p(pat)):
            return ("(" + scrut + " == " + xar_go_f64_lit(pat) + ")")
        else:
            return ("alEqual(" + scrut + ", " + xar_go_f64_lit(pat) + ")")
    elif stringp(pat):
        return ("(" + scrut + " == " + xar_go_escape_str(pat) + ")")
    elif symbolp(pat):
        nm = str(pat)
        if al_equal(nm, "nil"):
            return ("(" + scrut + " == nil)")
        elif al_equal(nm, "t"):
            return ("(" + scrut + " == true)")
        elif al_truthy(xar_adt_zero_field_in_p(pat, env, stbl)):
            return xar_go_pat_struct(nm, None, None, scrut, env, stbl)
        else:
            return "true"
    elif (not pairp(pat)):
        return "true"
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        return xar_go_pat_quote_eq(head(tail(pat)), scrut)
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("__xa_vec_lit"))):
        return ("alEqual(" + scrut + ", " + xar_go_render_quote(pat) + ")")
    elif symbolp(head(pat)):
        hn = str(head(pat))
        args = tail(pat)
        if al_equal(hn, "or"):
            return xar_go_pat_or(args, scrut, env, stbl, None)
        elif al_equal(hn, "cons"):
            if al_num_eq(xar_proper_list_len(args), 2):
                return ("(alIsPair(" + scrut + ") && " + xar_go_pat_cond(head(args), ("alHead(" + scrut + ")"), env, stbl) + " && " + xar_go_pat_cond(head(tail(args)), ("alTail(" + scrut + ")"), env, stbl) + ")")
            else:
                return "false"
        elif al_equal(hn, "list"):
            return xar_go_pat_list(args, scrut, env, stbl)
        elif al_equal(hn, "vec"):
            return xar_go_pat_vec(args, 0, xar_proper_list_len(args), scrut, env, stbl, None)
        elif al_truthy(xar_stbl_has_in_p(hn, env, stbl)):
            return xar_go_pat_struct(hn, xar_stbl_get_fields_in(hn, env, stbl), args, scrut, env, stbl)
        else:
            return "false"
    else:
        return "false"

xar_cge_m_twin(def__2(
    xar_l_pat_collect_list_binds,
    pats(access, env, stbl, acc),
    (
        acc
        if (not pairp(pats))
        else xar_l_pat_collect_list_binds(
            tail(pats),
            (xar_l_pick("alTail(", "al_tail(") + access + ")"),
            env,
            stbl,
            xar_l_pat_collect_binds(
                head(pats),
                (xar_l_pick("alHead(", "al_head(") + access + ")"),
                env,
                stbl,
                acc
            )
        )
    )
))

# Collect pattern variable bindings from a `(vec ...)` pattern using indexed `alAt(scrut, i)` accessors.
def xar_go_pat_collect_vec_binds(pats, idx, access, env, stbl, acc):
    if (not pairp(pats)):
        return acc
    else:
        return xar_go_pat_collect_vec_binds(tail(pats), al_wrap((idx + 1)), access, env, stbl, xar_go_pat_collect_binds(head(pats), ("alAt(" + access + ", " + str(idx) + ")"), env, stbl, acc))

# Collect pattern variable bindings from struct or ADT pattern fields via Go field selectors.
def xar_go_pat_collect_struct_binds(sname, direct, wrap_any, fields, args, access, env, stbl, acc):
    if ((not pairp(fields)) or (not pairp(args))):
        return acc
    else:
        f = xar_go_field_name(str(head(fields)), xar_go_stbl_kw(stbl))
        facc = ((access + "." + f) if al_truthy(direct) else (("any(" + access + ").(" + sname + ")." + f) if al_truthy(wrap_any) else (access + ".(" + sname + ")." + f)))
        return xar_go_pat_collect_struct_binds(sname, direct, wrap_any, tail(fields), tail(args), access, env, stbl, xar_go_pat_collect_binds(head(args), facc, env, stbl, acc))

# Walk a `match` pattern and accumulate `(var . access-expr)` pairs for every non-wildcard pattern variable.
def xar_go_pat_collect_binds(pat, access, env, stbl, acc):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or f64p(pat) or stringp(pat)):
        return acc
    elif symbolp(pat):
        nm = str(pat)
        if (al_equal(nm, "_") or
            al_equal(nm, "nil") or
            al_equal(nm, "t") or
            al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))):
            return acc
        else:
            return cons(cons(pat, access), acc)
    elif (not pairp(pat)):
        return acc
    elif (symbolp(head(pat)) and
        (al_eq(head(pat), sym("quote")) or
            al_eq(head(pat), sym("__xa_vec_lit")) or
            al_eq(head(pat), sym("or")))):
        return acc
    elif symbolp(head(pat)):
        hn = str(head(pat))
        args = tail(pat)
        if (al_equal(hn, "cons") and al_num_eq(xar_proper_list_len(args), 2)):
            return xar_go_pat_collect_binds(head(tail(args)), ("alTail(" + access + ")"), env, stbl, xar_go_pat_collect_binds(head(args), ("alHead(" + access + ")"), env, stbl, acc))
        elif al_equal(hn, "list"):
            return xar_go_pat_collect_list_binds(args, access, env, stbl, acc)
        elif al_equal(hn, "vec"):
            return xar_go_pat_collect_vec_binds(args, 0, access, env, stbl, acc)
        elif al_truthy(xar_stbl_has_in_p(hn, env, stbl)):
            sname = xar_go_pat_struct_name(hn, access, env, stbl, xar_go_stbl_kw(stbl))
            is_single = xar_go_single_adt_p(hn, env, stbl)
            direct = (xar_go_scrut_is_struct_p(access, sname, stbl) if al_truthy(is_single) else None)
            return xar_go_pat_collect_struct_binds(sname, direct, is_single, xar_stbl_get_fields_in(hn, env, stbl), args, access, env, stbl, acc)
        else:
            return acc
    else:
        return acc

# Collect struct sub-field predicates directly from a bound typed variable SV instead of repeating type assertions.
def xar_go_pat_struct_fields_direct(fields, args, sv, env, stbl, acc):
    if ((not pairp(fields)) or (not pairp(args))):
        return reverse(acc)
    else:
        f = xar_go_field_name(str(head(fields)), xar_go_stbl_kw(stbl))
        sub = xar_go_pat_cond(head(args), (sv + "." + f), env, stbl)
        return xar_go_pat_struct_fields_direct(tail(fields), tail(args), sv, env, stbl, (acc if al_equal(sub, "true") else cons(sub, acc)))

# Collect pattern variable bindings directly from a bound typed variable SV instead of repeating type assertions.
def xar_go_pat_collect_struct_binds_direct(fields, args, sv, env, stbl, acc):
    if ((not pairp(fields)) or (not pairp(args))):
        return acc
    else:
        f = xar_go_field_name(str(head(fields)), xar_go_stbl_kw(stbl))
        facc = (sv + "." + f)
        return xar_go_pat_collect_struct_binds_direct(tail(fields), tail(args), sv, env, stbl, xar_go_pat_collect_binds(head(args), facc, env, stbl, acc))

# Detect whether PAT is a direct struct or ADT variant pattern, returning
# `(values t sname fields pargs is-single direct)` with generic/multi-variant resolution.
def xar_go_match_struct_pat_info(pat, scrut, env, stbl):
    kw = xar_go_stbl_kw(stbl)
    if (symbolp(pat) and al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))):
        hn = str(pat)
        sname = xar_go_pat_struct_name(hn, scrut, env, stbl, kw)
        is_single = xar_go_single_adt_p(hn, env, stbl)
        direct = (xar_go_scrut_is_struct_p(scrut, sname, stbl) if al_truthy(is_single) else None)
        return (True, sname, None, None, is_single, direct)
    elif (pairp(pat) and symbolp(head(pat)) and al_truthy(xar_stbl_has_in_p(str(head(pat)), env, stbl))):
        hn = str(head(pat))
        sname = xar_go_pat_struct_name(hn, scrut, env, stbl, kw)
        is_single = xar_go_single_adt_p(hn, env, stbl)
        direct = (xar_go_scrut_is_struct_p(scrut, sname, stbl) if al_truthy(is_single) else None)
        return (True, sname, xar_stbl_get_fields_in(hn, env, stbl), tail(pat), is_single, direct)
    else:
        return (None, None, None, None, None, None)

# Emit Go `:=` (or `_ =`) binding statements for collected pattern variables (with `_ = nm` so unused
# pattern binders never fail `go vet`) and return the extended lexical scope.
def xar_go_emit_pat_binds(bnds, lvl, env, acc):
    if (bnds is None):
        return (env, bytes_concat(reverse(acc)))
    else:
        sym_2 = head(head(bnds))
        aexpr = tail(head(bnds))
        pad = xar_go_indent(lvl)
        a2 = xar_indent_cont(aexpr, pad)
        nm, env2 = xar_go_env_alloc_wild(sym_2, env)
        line = (
            (pad + "_ = " + a2 + "\n")
            if al_equal(nm, "_")
            else (pad + nm + " := " + a2 + "\n" + pad + "_ = " + nm + "\n")
        )
        return xar_go_emit_pat_binds(tail(bnds), lvl, env2, cons(line, acc))

# Build typed local `:=` binding statements (with `_ = nm` guards against unused-var errors) for
# a zero-arg Go `:when` guard IIFE so bound pattern fields keep their static Go types.
def xar_go_guard_bind_stmts(bnds, env2, acc):
    if (bnds is None):
        return string_join(reverse(acc), "; ")
    else:
        b = head(bnds)
        nm = xar_go_env_lookup(str(head(b)), env2, None)
        ax = tail(b)
        stmt = (("_ = " + ax) if al_equal(nm, "_") else (nm + " := " + ax + "; _ = " + nm))
        return xar_go_guard_bind_stmts(tail(bnds), env2, cons(stmt, acc))

# Render a `:when` match guard in Go, wrapping it in a zero-arg `func() bool { ... }()` IIFE when
# pattern variables are in scope so Go preserves concrete inferred field types.
def xar_go_render_guard_with_binds(guard, bnds, env2, stbl):
    gstr = xar_go_render_cond(guard, env2, stbl)
    if (bnds is None):
        return gstr
    else:
        return ("func() bool { " + xar_go_guard_bind_stmts(bnds, env2, None) + "; return " + gstr + " }()")

# Emit a fallback return statement for empty/non-exhaustive Go value paths (`return nil` for `any`,
# `panic("non-exhaustive")` for concrete typed functions where `nil` is not assignable).
def xar_go_emit_nil_fallback(mode, lvl, multi_ret):
    if al_equal(mode, "void"):
        return ""
    elif al_equal(mode, "ret-typed"):
        return (xar_go_indent(lvl) + "panic(\"non-exhaustive\")\n")
    else:
        return xar_go_emit_ret_str("nil", mode, lvl, multi_ret)

# Render a Go match-arm body at depth `blvl` after the `pre` bindings, nesting it under `if <guard>`
# when the clause carries a `:when` guard.
# local
def xar_go_guarded_body(pre, has_g, guard, body, mode, blvl, env, stbl, multi_ret):
    if al_truthy(has_g):
        padk = xar_go_indent(blvl)
        gstr = xar_indent_cont(xar_go_render_cond(guard, env, stbl), padk)
        bstr = xar_go_render_stmts(body, mode, al_wrap((blvl + 1)), env, stbl, multi_ret, None)
        return (pre + padk + "if " + gstr + " {\n" + bstr + padk + "}\n")
    else:
        return (pre + xar_go_render_stmts(body, mode, blvl, env, stbl, multi_ret, None))

# Emit Go `if`/`else if` arms for expanded alternatives of a guarded `(or ...)` pattern in return
# mode, negating prior alternative predicates before falling through to remaining clauses.
def xar_go_render_ret_match_or_guarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, first, is_adt, multi_ret, prev_conds, acc):
    if (alts is None):
        acc2 = (acc if al_truthy(first) else cons((xar_go_indent(lvl) + "}\n"), acc))
        return xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, acc2)
    else:
        pat = head(alts)
        is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
        cond_base = ("true" if al_truthy(is_wild) else xar_go_pat_cond(pat, scrut, env, stbl))
        base_true = al_equal(cond_base, "true")
        pad = xar_go_indent(lvl)
        bnds = (None if al_truthy(is_wild) else reverse(xar_go_pat_collect_binds(pat, scrut, env, stbl, None)))
        env2, bnd_s = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None)
        gstr = xar_go_render_guard_with_binds(guard, bnds, env2, stbl)
        c1 = (gstr if al_truthy(base_true) else (cond_base + " && " + gstr))
        cond_s = xar_indent_cont(xar_prepend_prev_negs(prev_conds, c1, "go"), pad)
        bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, multi_ret, None)
        hdr = (pad + ("if " if al_truthy(first) else "} else if ") + cond_s + " {\n")
        return xar_go_render_ret_match_or_guarded(scrut, tail(alts), guard, body, rem, mode, lvl, env, stbl, None, is_adt, multi_ret, cons(cond_base, prev_conds), cons(bstr, cons(bnd_s, cons(hdr, acc))))

# Emit sequential return-mode Go `if` blocks for Alien `match` clauses using native `if v, ok := scrut.(T); ok`
# checks, concrete 1-variant direct struct access, and `(or ...)` binding expansion.
def xar_go_render_ret_match_clauses(scrut, clauses, mode, lvl, env, stbl, is_adt, multi_ret, acc):
    if (not pairp(clauses)):
        return bytes_concat(reverse(cons(xar_go_emit_nil_fallback(mode, lvl, multi_ret), acc)))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, acc)
        else:
            pat, has_g, guard, raw_body = xar_split_match_clause(cl)
            body = ([None] if (raw_body is None) else raw_body)
            if al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl)):
                alts = xar_pat_expand_ors_in(pat, env, stbl)
                if al_truthy(has_g):
                    return xar_go_render_ret_match_or_guarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, True, is_adt, multi_ret, None, acc)
                else:
                    return xar_go_render_ret_match_clauses(scrut, xar_or_plain_clauses(alts, body, rem), mode, lvl, env, stbl, is_adt, multi_ret, acc)
            else:
                is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
                pad = xar_go_indent(lvl)
                pad1 = xar_go_indent(al_wrap((lvl + 1)))
                is_sp, sname, fields, pargs, is_single, direct = (
    (None, None, None, None, None, None)
    if al_truthy(is_wild)
    else xar_go_match_struct_pat_info(pat, scrut, env, stbl)
)
                if al_truthy(is_sp):
                    if al_truthy(direct):
                        sub_conds = xar_go_pat_struct_fields_direct(fields, pargs, scrut, env, stbl, None)
                        bnds = reverse(xar_go_pat_collect_struct_binds_direct(fields, pargs, scrut, env, stbl, None))
                        if ((sub_conds is None) and (not al_truthy(has_g))):
                            env2, bs0 = xar_go_emit_pat_binds(bnds, lvl, env, None)
                            b0 = xar_go_render_stmts(body, mode, lvl, env2, stbl, multi_ret, None)
                            return bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                        elif (sub_conds is None):
                            env2, bnd_s = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None)
                            gstr = xar_indent_cont(xar_go_render_cond(guard, env2, stbl), pad1)
                            bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 2)), env2, stbl, multi_ret, None)
                            blk = (pad + "{\n" + bnd_s + pad1 + "if " + gstr + " {\n" + bstr + pad1 + "}\n" + pad + "}\n")
                            return xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                        else:
                            sub_c = (head(sub_conds) if (tail(sub_conds) is None) else xar_fmt_bin_chain(sub_conds, "&&", "\t", 92))
                            env2, bnd_s = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None)
                            inner = xar_go_guarded_body(bnd_s, has_g, guard, body, mode, al_wrap((lvl + 1)), env2, stbl, multi_ret)
                            blk = (pad + "if " + xar_indent_cont(sub_c, pad) + " {\n" + inner + pad + "}\n")
                            return xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                    else:
                        assert_expr = (
                            ("any(" + scrut + ").(" + sname + ")")
                            if al_truthy(is_single)
                            else (scrut + ".(" + sname + ")")
                        )
                        sv, env_s = xar_go_env_alloc(sym("__xar_v"), env)
                        sub_conds = xar_go_pat_struct_fields_direct(fields, pargs, sv, env, stbl, None)
                        bnds = reverse(xar_go_pat_collect_struct_binds_direct(fields, pargs, sv, env, stbl, None))
                        if ((sub_conds is None) and (bnds is None)):
                            inner = xar_go_guarded_body("", has_g, guard, body, mode, al_wrap((lvl + 1)), env, stbl, multi_ret)
                            blk = (pad + "if _, ok := " + assert_expr + "; ok {\n" + inner + pad + "}\n")
                            return xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                        elif (sub_conds is None):
                            env2, bnd_s = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env_s, None)
                            inner = xar_go_guarded_body(bnd_s, has_g, guard, body, mode, al_wrap((lvl + 1)), env2, stbl, multi_ret)
                            blk = (pad + "if " + sv + ", ok := " + assert_expr + "; ok {\n" + inner + pad + "}\n")
                            return xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                        else:
                            sub_c = (head(sub_conds) if (tail(sub_conds) is None) else xar_fmt_bin_chain(sub_conds, "&&", "\t", 92))
                            sv_used = (True if (not (bnds is None)) else xar_str_contains_p(sub_c, sv))
                            sv_lhs = (sv if al_truthy(sv_used) else "_")
                            pad2 = xar_go_indent(al_wrap((lvl + 2)))
                            env2, bnd_s = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 2)), env_s, None)
                            inner2 = xar_go_guarded_body(bnd_s, has_g, guard, body, mode, al_wrap((lvl + 2)), env2, stbl, multi_ret)
                            blk = (pad + "if " + sv_lhs + ", ok := " + assert_expr + "; ok {\n" + pad1 + "if " + xar_indent_cont(sub_c, pad1) + " {\n" + inner2 + pad1 + "}\n" + pad + "}\n")
                            return xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                else:
                    cond_base = ("true" if al_truthy(is_wild) else xar_go_pat_cond(pat, scrut, env, stbl))
                    base_true = al_equal(cond_base, "true")
                    is_else = (base_true if (not al_truthy(has_g)) else None)
                    bnds = (None if al_truthy(is_wild) else reverse(xar_go_pat_collect_binds(pat, scrut, env, stbl, None)))
                    if al_truthy(is_else):
                        env2, bs0 = xar_go_emit_pat_binds(bnds, lvl, env, None)
                        b0 = xar_go_render_stmts(body, mode, lvl, env2, stbl, multi_ret, None)
                        return bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                    elif (al_truthy(base_true) and al_truthy(has_g)):
                        if (bnds is None):
                            gstr = xar_indent_cont(xar_go_render_cond(guard, env, stbl), pad)
                            bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, multi_ret, None)
                            blk = (pad + "if " + gstr + " {\n" + bstr + pad + "}\n")
                            return xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                        else:
                            env2, bnd_s = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None)
                            gstr = xar_indent_cont(xar_go_render_cond(guard, env2, stbl), pad1)
                            bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 2)), env2, stbl, multi_ret, None)
                            blk = (pad + "{\n" + bnd_s + pad1 + "if " + gstr + " {\n" + bstr + pad1 + "}\n" + pad + "}\n")
                            return xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                    else:
                        env2, bnd_s = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None)
                        inner = xar_go_guarded_body(bnd_s, has_g, guard, body, mode, al_wrap((lvl + 1)), env2, stbl, multi_ret)
                        blk = (pad + "if " + xar_indent_cont(cond_base, pad) + " {\n" + inner + pad + "}\n")
                        return xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))

# Emit Go `if`/`else if` arms for expanded alternatives of a guarded `(or ...)` pattern that binds
# variables in void/if-chain mode, negating prior alternative predicates so the first match owns the guard.
def xar_go_render_match_or_guarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, first, is_adt, multi_ret, prev_conds, acc):
    if (alts is None):
        return xar_go_render_match_clauses(scrut, rem, mode, lvl, env, stbl, first, is_adt, multi_ret, acc)
    else:
        pat = head(alts)
        is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
        cond_base = ("true" if al_truthy(is_wild) else xar_go_pat_cond(pat, scrut, env, stbl))
        base_true = al_equal(cond_base, "true")
        pad = xar_go_indent(lvl)
        bnds = (None if al_truthy(is_wild) else reverse(xar_go_pat_collect_binds(pat, scrut, env, stbl, None)))
        env2, bnd_s = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None)
        gstr = xar_go_render_guard_with_binds(guard, bnds, env2, stbl)
        c1 = (gstr if al_truthy(base_true) else (cond_base + " && " + gstr))
        cond_s = xar_indent_cont(xar_prepend_prev_negs(prev_conds, c1, "go"), pad)
        bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, multi_ret, None)
        hdr = (pad + ("if " if al_truthy(first) else "} else if ") + cond_s + " {\n")
        return xar_go_render_match_or_guarded(scrut, tail(alts), guard, body, rem, mode, lvl, env, stbl, None, is_adt, multi_ret, cons(cond_base, prev_conds), cons(bstr, cons(bnd_s, cons(hdr, acc))))

# Emit an `if` / `else if` / `else` chain (or sequential `if` blocks in return mode) for Alien `match`
# clauses with pattern predicates, bindings, `(or ...)` binding expansion, and `:when` guards.
def xar_go_render_match_clauses(scrut, clauses, mode, lvl, env, stbl, first, is_adt, multi_ret, acc):
    if (al_truthy(first) and (acc is None) and (not al_equal(mode, "void"))):
        return xar_go_render_ret_match_clauses(scrut, clauses, mode, lvl, env, stbl, is_adt, multi_ret, None)
    elif (not pairp(clauses)):
        if (not al_equal(mode, "void")):
            pad = xar_go_indent(lvl)
            ret_nil = (
                xar_go_emit_nil_fallback(mode, lvl, multi_ret)
                if al_truthy(first)
                else (pad + "} else {\n" + xar_go_emit_nil_fallback(mode, al_wrap((lvl + 1)), multi_ret) + pad + "}\n")
            )
            return bytes_concat(reverse(cons(ret_nil, acc)))
        else:
            cls = (cons((xar_go_indent(lvl) + "}\n"), acc) if (not al_truthy(first)) else acc)
            return bytes_concat(reverse(cls))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_go_render_match_clauses(scrut, rem, mode, lvl, env, stbl, first, is_adt, multi_ret, acc)
        else:
            pat, has_g, guard, raw_body = xar_split_match_clause(cl)
            body = ([None] if (raw_body is None) else raw_body)
            if al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl)):
                alts = xar_pat_expand_ors_in(pat, env, stbl)
                if al_truthy(has_g):
                    return xar_go_render_match_or_guarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, first, is_adt, multi_ret, None, acc)
                else:
                    return xar_go_render_match_clauses(scrut, xar_or_plain_clauses(alts, body, rem), mode, lvl, env, stbl, first, is_adt, multi_ret, acc)
            else:
                is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
                cond_base = ("true" if al_truthy(is_wild) else xar_go_pat_cond(pat, scrut, env, stbl))
                base_true = al_equal(cond_base, "true")
                is_else = (base_true if (not al_truthy(has_g)) else None)
                pad = xar_go_indent(lvl)
                bnds = (None if al_truthy(is_wild) else reverse(xar_go_pat_collect_binds(pat, scrut, env, stbl, None)))
                env2, bnd_s = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None)
                gstr = (xar_go_render_guard_with_binds(guard, bnds, env2, stbl) if al_truthy(has_g) else None)
                cond_s = (cond_base if (not al_truthy(has_g)) else (gstr if al_truthy(base_true) else xar_fmt_bin_chain([cond_base, gstr], "&&", "\t", 92)))
                cond_i = xar_indent_cont(cond_s, pad)
                bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, multi_ret, None)
                if (al_truthy(first) and al_truthy(is_else)):
                    _e, bs0 = xar_go_emit_pat_binds(bnds, lvl, env, None)
                    b0 = xar_go_render_stmts(body, mode, lvl, env2, stbl, multi_ret, None)
                    return bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                else:
                    hdr = ((pad + "if " + cond_i + " {\n") if al_truthy(first) else ((pad + "} else {\n") if al_truthy(is_else) else (pad + "} else if " + cond_i + " {\n")))
                    if al_truthy(is_else):
                        return bytes_concat(reverse(cons((pad + "}\n"), cons(bstr, cons(bnd_s, cons(hdr, acc))))))
                    else:
                        return xar_go_render_match_clauses(scrut, rem, mode, lvl, env, stbl, None, is_adt, multi_ret, cons(bstr, cons(bnd_s, cons(hdr, acc))))

# True when S is a simple call expression safe as a bare void Go statement (no leading parens/ops).
def xar_go_call_stmt_p(s):
    n = al_len(s)
    return (
        (
            (
                (
                    lambda p:
                        (al_bool((p > 0)) and al_bool((not al_truthy(xar_str_contains_p(al_sub(s, 0, p), " ")))))
                )(string_find(s, "(", 0))
                if al_truthy((
                    lambda c0:
                        (
                            (al_bool((c0 >= 97)) and al_bool((c0 <= 122))) or
                            ((al_bool((c0 >= 65)) and al_bool((c0 <= 90))) or al_bool(al_num_eq(c0, 95)))
                        )
                )(al_at(s, 0)))
                else None
            )
            if al_num_eq(al_at(s, al_wrap((n - 1))), 41)
            else None
        )
        if (n >= 3)
        else None
    )

