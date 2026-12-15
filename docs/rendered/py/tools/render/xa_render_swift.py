# [Alien pure view (python) | 77 fns, 0 structs | 0 effectful]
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

# Return 4-space indentation for a Swift nesting level, fast-pathing depths 0..6.
def xar_sw_indent(lvl: int) -> str:
    return xar_indent(lvl)

# Format a byte as a Swift `\u{NN}` scalar escape for ASCII control bytes or invalid UTF-8 bytes.
# local
def xar_sw_u_byte(cc: int) -> str:
    return ("\\u{" + xar_hex_nibble(((cc >> 4) & 15)) + xar_hex_nibble((cc & 15)) + "}")

# Map ASCII control characters, quotes, and backslashes to canonical Swift string escapes.
# local
def xar_sw_esc_ascii(cc: int) -> str:
    __xar_case_k = cc
    if al_equal(__xar_case_k, 0):
        return "\\0"
    elif al_equal(__xar_case_k, 9):
        return "\\t"
    elif al_equal(__xar_case_k, 10):
        return "\\n"
    elif al_equal(__xar_case_k, 13):
        return "\\r"
    elif al_equal(__xar_case_k, 34):
        return "\\\""
    elif al_equal(__xar_case_k, 92):
        return "\\\\"
    else:
        return xar_sw_u_byte(cc)

# Tail-recursively build a Swift double-quoted string literal preserving valid UTF-8 and escaping control/raw bytes.
# local
def xar_sw_escape_str_loop(s: str, i: int, n: int, seg: int, acc) -> str:
    if (i >= n):
        return bytes_concat(cons("\"", reverse(cons("\"", xar_cge_flush(s, seg, i, acc)))))
    else:
        cc = al_at(s, i)
        if (cc < 128):
            if (al_num_eq(cc, 34) or al_num_eq(cc, 92) or (cc < 32) or al_num_eq(cc, 127)):
                return xar_sw_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_sw_esc_ascii(cc), xar_cge_flush(s, seg, i, acc)))
            else:
                return xar_sw_escape_str_loop(s, al_wrap((i + 1)), n, seg, acc)
        else:
            k = xar_utf8_seq_len(s, i, n)
            if (k > 0):
                return xar_sw_escape_str_loop(s, al_wrap((i + k)), n, seg, acc)
            else:
                return xar_sw_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_sw_u_byte(cc), xar_cge_flush(s, seg, i, acc)))

# Wrap a byte string in a Swift double-quoted string literal safe against interpolation and raw bytes.
def xar_sw_escape_str(s: str) -> str:
    return xar_sw_escape_str_loop(s, 0, al_len(s), 0, None)

# Neutralize both `*/` and `/*` (plus NUL/newlines/bad UTF-8) inside nested Swift/Kotlin block comments.
# local
def xar_sk_sanitize_blk_loop(s: str, i: int, n: int, seg: int, acc) -> str:
    if (i >= n):
        if ((acc is None) and al_num_eq(seg, 0)):
            return s
        else:
            return bytes_concat(reverse(xar_cge_flush(s, seg, i, acc)))
    else:
        cc = al_at(s, i)
        if (al_num_eq(cc, 0) or al_num_eq(cc, 10) or al_num_eq(cc, 13)):
            return xar_sk_sanitize_blk_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(" ", xar_cge_flush(s, seg, i, acc)))
        elif ((al_wrap((i + 1)) < n) and
            al_truthy((
                lambda d:
                    (
                        (al_bool(al_num_eq(cc, 42)) and al_bool(al_num_eq(d, 47))) or
                        (al_bool(al_num_eq(cc, 47)) and al_bool(al_num_eq(d, 42)))
                    )
            )(al_at(s, al_wrap((i + 1)))))):
            return xar_sk_sanitize_blk_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(" ", xar_cge_flush(s, seg, al_wrap((i + 1)), acc)))
        elif al_truthy(xar_core_m_ls_ps_p(s, i, n, cc)):
            return xar_sk_sanitize_blk_loop(s, al_wrap((i + 3)), n, al_wrap((i + 3)), cons(" ", xar_cge_flush(s, seg, i, acc)))
        elif (cc >= 128):
            bk = xar_cpp_bidi_len(s, i, n)
            if (bk > 0):
                return xar_sk_sanitize_blk_loop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), cons("?", xar_cge_flush(s, seg, i, acc)))
            else:
                k = xar_utf8_seq_len(s, i, n)
                if (k > 0):
                    return xar_sk_sanitize_blk_loop(s, al_wrap((i + k)), n, seg, acc)
                else:
                    return xar_sk_sanitize_blk_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("?", xar_cge_flush(s, seg, i, acc)))
        else:
            return xar_sk_sanitize_blk_loop(s, al_wrap((i + 1)), n, seg, acc)

# Make text safe inside a Swift or Kotlin block comment (where `/*` nests).
def xar_sk_sanitize_blk_cmt(s: str) -> str:
    return xar_sk_sanitize_blk_loop(s, 0, al_len(s), 0, None)

# Skip a Swift/Kotlin nested `/* ... */` block comment starting right after its opening `/*`.
# local
def xar_sk_skip_blk_cmt(s: str, i: int, n: int, cdepth: int) -> int:
    if ((cdepth <= 0) or (i >= n)):
        return i
    elif ((al_wrap((i + 2)) <= n) and al_truthy(string_eq_at(s, i, "/*"))):
        return xar_sk_skip_blk_cmt(s, al_wrap((i + 2)), n, al_wrap((cdepth + 1)))
    elif ((al_wrap((i + 2)) <= n) and al_truthy(string_eq_at(s, i, "*/"))):
        return xar_sk_skip_blk_cmt(s, al_wrap((i + 2)), n, al_wrap((cdepth - 1)))
    else:
        return xar_sk_skip_blk_cmt(s, al_wrap((i + 1)), n, cdepth)

# Index of the first top-level ` /* ` trailing comment outside every `[...]`, `<...>`, and `(...)`
# of rendered Swift/Kotlin type `s` (ignoring `->` and nested `/* ... */`), or -1.
# local
def xar_sk_top_cmt(s: str, i: int, n: int, depth: int) -> int:
    if (i >= n):
        return -1
    elif (al_num_eq(depth, 0) and (al_wrap((i + 4)) <= n) and al_truthy(string_eq_at(s, i, " /* "))):
        return i
    elif ((al_wrap((i + 2)) <= n) and al_truthy(string_eq_at(s, i, "/*"))):
        return xar_sk_top_cmt(s, xar_sk_skip_blk_cmt(s, al_wrap((i + 2)), n, 1), n, depth)
    elif ((al_wrap((i + 2)) <= n) and al_truthy(string_eq_at(s, i, "->"))):
        return xar_sk_top_cmt(s, al_wrap((i + 2)), n, depth)
    elif al_truthy((
        lambda c:
            (al_bool(al_num_eq(c, 91)) or (al_bool(al_num_eq(c, 60)) or al_bool(al_num_eq(c, 40))))
    )(al_at(s, i))):
        return xar_sk_top_cmt(s, al_wrap((i + 1)), n, al_wrap((depth + 1)))
    elif al_truthy((
        lambda c:
            (al_bool(al_num_eq(c, 93)) or (al_bool(al_num_eq(c, 62)) or al_bool(al_num_eq(c, 41))))
    )(al_at(s, i))):
        return xar_sk_top_cmt(s, al_wrap((i + 1)), n, (al_wrap((depth - 1)) if (depth > 0) else 0))
    else:
        return xar_sk_top_cmt(s, al_wrap((i + 1)), n, depth)

# True when `->` appears at top level (outside `[...]`, `<...>`, `(...)`, and `/* ... */`) in Swift/Kotlin type `s`.
# local
def xar_sk_top_arrow_p(s: str, i: int, n: int, depth: int) -> bool:
    if (i >= n):
        return None
    elif ((al_wrap((i + 2)) <= n) and al_truthy(string_eq_at(s, i, "/*"))):
        return xar_sk_top_arrow_p(s, xar_sk_skip_blk_cmt(s, al_wrap((i + 2)), n, 1), n, depth)
    elif ((al_wrap((i + 2)) <= n) and al_truthy(string_eq_at(s, i, "->"))):
        if al_num_eq(depth, 0):
            return True
        else:
            return xar_sk_top_arrow_p(s, al_wrap((i + 2)), n, depth)
    elif al_truthy((
        lambda c:
            (al_bool(al_num_eq(c, 91)) or (al_bool(al_num_eq(c, 60)) or al_bool(al_num_eq(c, 40))))
    )(al_at(s, i))):
        return xar_sk_top_arrow_p(s, al_wrap((i + 1)), n, al_wrap((depth + 1)))
    elif al_truthy((
        lambda c:
            (al_bool(al_num_eq(c, 93)) or (al_bool(al_num_eq(c, 62)) or al_bool(al_num_eq(c, 41))))
    )(al_at(s, i))):
        return xar_sk_top_arrow_p(s, al_wrap((i + 1)), n, (al_wrap((depth - 1)) if (depth > 0) else 0))
    else:
        return xar_sk_top_arrow_p(s, al_wrap((i + 1)), n, depth)

# Insert `?` on a rendered Swift/Kotlin type before any top-level trailing ` /* ... */` comment, avoiding `??`.
def xar_sk_make_optional(inner: str) -> str:
    n = al_len(inner)
    cp = xar_sk_top_cmt(inner, 0, n, 0)
    base = (al_sub(inner, 0, cp) if (cp >= 0) else inner)
    tail_2 = (al_sub(inner, cp, n) if (cp >= 0) else "")
    blen = al_len(base)
    opt = (("(" + base + ")?") if al_truthy(xar_sk_top_arrow_p(base, 0, blen, 0)) else (base if ((blen > 0) and al_num_eq(al_at(base, al_wrap((blen - 1))), 63)) else (base + "?")))
    return (opt + tail_2)

# Format a Swift/Kotlin `/* 'a | 'b */` singleton symbol comment with nested `/*` and `*/` neutralized.
def xar_sk_sym_cmt(names) -> str:
    joined = string_join(xar_map_list(names, (lambda n: ("'" + n))), " | ")
    return (" /* " + xar_sk_sanitize_blk_cmt(joined) + " */")

# Pre-scan an AST form list to collect every `(setq sym ...)` target symbol string into a map for mutability checks.
def xar_sk_collect_muts(forms, acc) -> dict[Any, Any]:
    if (not pairp(forms)):
        return acc
    else:
        a = head(forms)
        if symbolp(a):
            if al_eq(a, sym("quote")):
                return acc
            elif (al_eq(a, sym("setq")) and pairp(tail(forms)) and symbolp(head(tail(forms)))):
                s = str(head(tail(forms)))
                acc1 = (acc if (s in acc) else map_put(acc, s, True))
                return xar_sk_collect_muts(tail(tail(forms)), acc1)
            else:
                return xar_sk_collect_muts(tail(forms), acc)
        elif pairp(a):
            return xar_sk_collect_muts(tail(forms), xar_sk_collect_muts(a, acc))
        else:
            return xar_sk_collect_muts(tail(forms), acc)

# Check whether a local symbol is mutated by `setq` in `scope-forms`, using `stbl[key]` as an O(1) fast-path filter.
def xar_sk_sym_mut_p(sym_2, scope_forms, key: str, stbl) -> bool:
    if (not symbolp(sym_2)):
        return None
    else:
        m = (None if (stbl is None) else stbl.get(key))
        if (m is None):
            return al_bool((str(sym_2) in xar_sk_collect_muts(scope_forms, {})))
        else:
            return (al_bool((str(sym_2) in m)) and al_bool((str(sym_2) in xar_sk_collect_muts(scope_forms, {}))))

# Return the set of Swift reserved keywords escaped with backticks when used as identifiers.
def xar_sw_kw_map() -> dict[Any, Any]:
    return xar_list_to_set(
        [
            "associatedtype",
            "await",
            "class",
            "deinit",
            "enum",
            "extension",
            "fileprivate",
            "func",
            "import",
            "init",
            "inout",
            "internal",
            "let",
            "open",
            "operator",
            "private",
            "precedencegroup",
            "protocol",
            "public",
            "rethrows",
            "static",
            "struct",
            "subscript",
            "typealias",
            "var",
            "break",
            "case",
            "catch",
            "continue",
            "default",
            "defer",
            "do",
            "else",
            "fallthrough",
            "for",
            "guard",
            "if",
            "in",
            "repeat",
            "return",
            "throw",
            "switch",
            "where",
            "while",
            "Any",
            "as",
            "false",
            "is",
            "nil",
            "self",
            "Self",
            "super",
            "throws",
            "true",
            "try"
        ]
    )

# Ensure a Swift identifier is non-empty, not underscore-only, does not start with a digit, and backtick-escapes keywords.
# local
def xar_sw_fix_head(s: str, kw) -> str:
    s1 = ("v_" if (al_num_eq(al_len(s), 0) or al_truthy(xar_go_all_under_p(s, 0, al_len(s)))) else s)
    c0 = al_at(s1, 0)
    s2 = (("_" + s1) if ((c0 >= 48) and (c0 <= 57)) else s1)
    if (s2 in kw):
        return ("`" + s2 + "`")
    else:
        return s2

# Sanitize each dot-separated segment of a module path into Swift PascalCase namespace segments.
# local
def xar_sw_mod_pascal_segs(segs, kw, acc) -> str:
    if (segs is None):
        return bytes_concat(reverse(acc))
    else:
        return xar_sw_mod_pascal_segs(tail(segs), kw, cons(xar_sw_pascal_ident(head(segs), kw), acc))

# Convert a dotted Alien module name into its Swift PascalCase enum namespace identifier.
def xar_sw_mod_ns(mlow: str, kw) -> str:
    return xar_sw_mod_pascal_segs(xar_split_dot_loop(mlow, 0, al_len(mlow), 0, None), kw, None)

# Compute the base lowerCamelCase Swift identifier for a raw symbol, preserving qualified `mod/member` paths.
# local
def xar_sw_sanitize_ident_base(raw: str, kw) -> str:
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
            return (xar_sw_mod_ns(string_downcase(pfx), kw) + "." + xar_sw_sanitize_ident(mem, kw))
        else:
            return xar_sw_fix_head(xar_go_san_loop(raw, 0, n, None, None), kw)

# Look up the injective mangled Swift identifier via `scache`, `mg:` override, or base camelCase sanitization.
def xar_sw_sanitize_ident(raw: str, kw) -> str:
    if al_equal(raw, "_"):
        return "_"
    else:
        sc = kw.get(sym("scache"))
        hit = (None if (sc is None) else sc.get(raw))
        if (not (hit is None)):
            return hit
        else:
            mg = kw.get(("mg: " + raw))
            if (not (mg is None)):
                return mg
            else:
                return xar_sw_sanitize_ident_base(raw, kw)

# Convert a raw Alien name into a keyword-safe PascalCase Swift type or generic parameter name.
def xar_sw_pascal_ident(raw: str, kw) -> str:
    return xar_sw_fix_head(xar_pascal_loop(raw, 0, al_len(raw), True, None), kw)

# Convert a raw Alien identifier into a clean lowerCamelCase Swift enum case or field name.
def xar_sw_member_ident(raw: str, kw) -> str:
    s = xar_go_san_loop(string_downcase(raw), 0, al_len(raw), None, None)
    return xar_sw_fix_head(s, kw)

# Strip surrounding backticks from a Swift identifier before appending a numeric disambiguation suffix.
# local
def xar_sw_unquote_ident(s: str) -> str:
    n = al_len(s)
    if ((n >= 2) and al_num_eq(al_at(s, 0), 96) and al_num_eq(al_at(s, al_wrap((n - 1))), 96)):
        return al_sub(s, 1, al_wrap((n - 1)))
    else:
        return s

# Precompute base Swift identifiers and a raw-to-base map in one pass for collision assignment.
# local
def xar_sw_mangle_bases(names, kw, bases, bmap):
    if (names is None):
        return (bases, bmap)
    else:
        raw = head(names)
        b = xar_sw_sanitize_ident_base(raw, kw)
        return xar_sw_mangle_bases(tail(names), kw, map_put(bases, b, True), map_put(bmap, raw, b))

# Assign unique Swift identifiers across all program symbols while populating the `scache` memo table.
# local
def xar_sw_mangle_assign(names, kw, bases, bmap, taken, ov, scache):
    if (names is None):
        return (taken, ov, scache)
    else:
        raw = head(names)
        b = bmap.get(raw)
        cacheable = al_bool((bytes_find_byte(raw, 0, 47) < 0))
        if (al_equal(raw, "_") or (not (b in taken))):
            return xar_sw_mangle_assign(tail(names), kw, bases, bmap, map_put(taken, b, raw), ov, (map_put(scache, raw, b) if al_truthy(cacheable) else scache))
        else:
            stem = xar_sw_unquote_ident(b)
            cand = xar_mangle_fresh(stem, 2, taken, bases)
            return xar_sw_mangle_assign(tail(names), kw, bases, bmap, map_put(taken, cand, raw), map_put(ov, ("mg: " + raw), cand), (map_put(scache, raw, cand) if al_truthy(cacheable) else scache))

# Build the per-program Swift keyword, `scache`, and injective mangling table.
def xar_sw_build_mangle(forms, stbl) -> dict[Any, Any]:
    kw00 = map_put(xar_sw_kw_map(), "qm-on", True)
    kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, {})))
    names = xar_collect_syms(forms, None, {}, None)
    taken0 = map_put({}, "_", True)
    bases, bmap = xar_sw_mangle_bases(names, kw0, {}, {})
    taken, ov, scache = xar_sw_mangle_assign(names, kw0, bases, bmap, taken0, {}, {})
    return map_put(xar_mangle_marks(map_keys(taken), xar_merge_map(kw0, ov)), sym("scache"), scache)

# Fetch the prebuilt Swift mangling/keyword table from `stbl`, falling back to the base keyword set.
def xar_sw_stbl_kw(stbl) -> dict[Any, Any]:
    k = (None if (stbl is None) else stbl.get("__kw_swift"))
    if (k is None):
        return xar_sw_kw_map()
    else:
        return k

# Create a fresh Swift lexical scope environment backed by the symbol table's mangling map.
def xar_sw_env_empty(stbl):
    return [{}, {}, xar_sw_stbl_kw(stbl), None, {}, {}]

# Allocate a collision-free Swift local variable name, appending numeric suffixes on shadowing collisions.
def xar_sw_env_alloc(raw_sym, env):
    raw = (str(raw_sym) if symbolp(raw_sym) else "_v")
    kw = xar_env_kw(env)
    base = xar_sw_sanitize_ident(raw, kw)
    rmap = xar_env_rmap(env)
    used = xar_env_used(env)
    chosen = (xar_env_fresh_loop(xar_sw_unquote_ident(base), 2, used, kw) if (base in used) else base)
    nrmap = map_put(rmap, raw, chosen)
    nused = map_put(used, chosen, True)
    return (chosen, [nrmap, nused, kw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)])

# Allocate a fresh Swift local name while preserving `_` as the discard wildcard.
def xar_sw_env_alloc_wild(raw_sym, env):
    raw = (str(raw_sym) if symbolp(raw_sym) else "_")
    if al_equal(raw, "_"):
        return ("_", env)
    else:
        return xar_sw_env_alloc(raw_sym, env)

# Mark sanitized imported symbol names as used in the Swift scope environment.
# local
def xar_sw_add_used_idents(ks, kw, used):
    if (ks is None):
        return used
    else:
        return xar_sw_add_used_idents(tail(ks), kw, map_put(used, xar_sw_sanitize_ident(head(ks), kw), True))

# Update Swift scope aliases and unqualified imports from an `(import ...)` form.
def xar_sw_env_apply_import(env, f, stbl):
    if (not (pairp(tail(f)) and symbolp(head(tail(f))))):
        return env
    else:
        tm = string_downcase(str(head(tail(f))))
        has_al, alias, has_on, onlys = xar_parse_import_opts(tail(tail(f)), None, None, None, None)
        apfx = (string_downcase(str(alias)) if al_truthy(has_al) else tm)
        al0 = xar_env_aliases(env)
        al1 = map_put(({} if (al0 is None) else al0), apfx, tm)
        uq0 = (lambda m: ({} if (m is None) else m))(xar_env_unqual(env))
        uq1 = (xar_env_add_only(uq0, tm, onlys) if (al_truthy(has_on) and al_truthy(xar_proper_list_p(onlys))) else (uq0 if al_truthy(has_al) else (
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
        )((None if (stbl is None) else stbl.get(("__mod_exp_all_" + tm))))))
        kw = xar_env_kw(env)
        u1 = xar_sw_add_used_idents(map_keys(uq1), kw, xar_env_used(env))
        return xar_env_with_mod(xar_env_with_used(env, u1), xar_env_curmod(env), al1, uq1)

# Seed top-level or module-local function names into the Swift rename map so calls resolve cleanly.
# local
def xar_sw_seed_def_names(forms, rmap, kw):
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
            return xar_sw_seed_def_names(tail(forms), map_put(rmap, raw, xar_sw_sanitize_ident(raw, kw)), kw)
        else:
            return xar_sw_seed_def_names(tail(forms), rmap, kw)

# Seed a Swift scope environment with definition names in the current top-level or module scope.
def xar_sw_env_seed_top_defs(forms, env, stbl):
    kw = xar_env_kw(env)
    rm = xar_sw_seed_def_names(forms, xar_env_rmap(env), kw)
    return [rm, xar_env_used(env), kw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)]

# Resolve a type or ADT name to its Swift PascalCase identifier, qualifying cross-module references with `ModNs.`.
def xar_sw_lookup_pascal(raw: str, env, stbl, kw) -> str:
    tmod, mem = xar_resolve_mod_sym(raw, True, env, stbl)
    if (not (tmod is None)):
        qlow = (tmod + "/" + string_downcase(mem))
        hit = (None if (stbl is None) else stbl.get(("__pascal_" + qlow)))
        mbase = xar_sw_fix_head((xar_pascal_loop(mem, 0, al_len(mem), True, None) if (hit is None) else hit), kw)
        cm = xar_env_curmod(env)
        if ((not (cm is None)) and al_equal(cm, tmod)):
            return mbase
        else:
            return (xar_sw_mod_ns(tmod, kw) + "." + mbase)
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
            hit = (None if (stbl is None) else stbl.get(("__pascal_" + string_downcase(raw))))
            mbase = xar_sw_fix_head((xar_pascal_loop(mem_2, 0, al_len(mem_2), True, None) if (hit is None) else hit), kw)
            return (xar_sw_mod_ns(string_downcase(pfx), kw) + "." + mbase)
        else:
            low = string_downcase(raw)
            hit = (None if (stbl is None) else stbl.get(("__pascal_" + low)))
            base = (xar_pascal_loop(raw, 0, al_len(raw), True, None) if (hit is None) else hit)
            return xar_sw_fix_head(base, kw)

# Resolve a value/function symbol reference in Swift, honoring locals, module qualifiers, and mangling.
def xar_sw_env_lookup(raw: str, env, stbl) -> str:
    hit = xar_env_rmap(env).get(raw)
    if al_truthy(hit):
        return hit
    else:
        kw = xar_env_kw(env)
        cm = xar_env_curmod(env)
        tmod, mem = xar_resolve_mod_sym(raw, None, env, stbl)
        if (not (tmod is None)):
            if ((not (cm is None)) and al_equal(cm, tmod)):
                return xar_sw_sanitize_ident(mem, kw)
            else:
                return (xar_sw_mod_ns(tmod, kw) + "." + xar_sw_sanitize_ident(mem, kw))
        else:
            return xar_sw_sanitize_ident(raw, kw)

# Map a packed Alien primitive vector head name to its Swift element type.
# local
def xar_sw_prim_vec_elem(hn: str) -> str:
    if al_equal(hn, "f64-vec"):
        return "Double"
    elif al_equal(hn, "i64-vec"):
        return "Int64"
    elif al_equal(hn, "f32-vec"):
        return "Float"
    elif al_equal(hn, "i32-vec"):
        return "Int32"
    elif al_equal(hn, "u8-vec"):
        return "UInt8"
    else:
        return "Any"

# Translate a list of Alien type expressions into Swift type strings.
def xar_sw_render_type_list(tys, kw, env, stbl, tpset, acc):
    if (not pairp(tys)):
        return reverse(acc)
    else:
        return xar_sw_render_type_list(tail(tys), kw, env, stbl, tpset, cons(xar_sw_render_type_tp(head(tys), kw, env, stbl, tpset), acc))

# Translate an atomic Alien type symbol into its idiomatic Swift type spelling.
# local
def xar_sw_render_atom_type(ty, kw, env, stbl, eff_tp) -> str:
    isb, nm = xar_strip_bang(string_downcase(str(ty)))
    raw_sym = (al_sub(str(ty), 1, al_len(str(ty))) if al_truthy(isb) else str(ty))
    if ((not (eff_tp is None)) and (nm in eff_tp)):
        hit = eff_tp.get(nm)
        if stringp(hit):
            return hit
        else:
            return xar_sw_pascal_ident(nm, kw)
    elif al_truthy(xar_str_eq2(nm, "i64", "fixnum")):
        return "Int64"
    elif al_equal(nm, "int"):
        return "Int"
    elif al_truthy(xar_str_eq2(nm, "f64", "float")):
        return "Double"
    elif al_equal(nm, "f32"):
        return "Float"
    elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
        return "Bool"
    elif (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
        return "String"
    elif al_truthy(xar_str_eq2(nm, "sym", "symbol")):
        return "String"
    elif al_equal(nm, "f64-vec"):
        return "[Double]"
    elif al_equal(nm, "i64-vec"):
        return "[Int64]"
    elif al_equal(nm, "f32-vec"):
        return "[Float]"
    elif al_equal(nm, "i32-vec"):
        return "[Int32]"
    elif al_equal(nm, "u8-vec"):
        return "[UInt8]"
    elif (al_equal(nm, "any") or
        al_equal(nm, "val") or
        al_equal(nm, "t") or
        al_equal(nm, "num") or
        al_equal(nm, "number")):
        return "Any"
    elif (al_equal(nm, "list") or
        al_equal(nm, "vec") or
        al_equal(nm, "vector") or
        al_equal(nm, "pvec") or
        al_equal(nm, "tuple")):
        return "[Any]"
    elif al_equal(nm, "map"):
        return "[AnyHashable: Any]"
    elif al_equal(nm, "pair"):
        return "(Any, Any)"
    elif al_equal(nm, "pid"):
        return "Any /* pid */"
    elif al_equal(nm, "future"):
        return "Any /* future */"
    else:
        return xar_sw_lookup_pascal(raw_sym, env, stbl, kw)

# Return true when any rendered Swift union arm is optional (ends with `?`).
# local
def xar_sw_any_opt_p(ts: XarStrlist) -> bool:
    if (ts is None):
        return None
    elif al_truthy((
        lambda s:
            (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, al_wrap((al_len(s) - 1))), 63)))
    )(head(ts))):
        return True
    else:
        return xar_sw_any_opt_p(tail(ts))

# Translate a compound Alien type form (optional, array, dictionary, tuple, function, union, generic) into Swift.
# local
def xar_sw_render_compound_type(ty, kw, env, stbl, tpset, eff_tp) -> str:
    _isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
    args = xar_strip_eff_type_args(tail(ty), hn, stbl, xar_env_to_mod_ctx(env))
    if al_equal(hn, "?"):
        inner = (xar_sw_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "Any?")
        return xar_sk_make_optional(inner)
    elif (al_equal(hn, "list") or al_equal(hn, "vec") or al_equal(hn, "pvec")):
        elem = (xar_sw_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "Any")
        vlen = (-1 if al_equal(hn, "list") else xar_vec_tail_len(args))
        slen = xar_t12_len_ident(
            ("" if al_equal(hn, "list") else xar_t12_vec_tail_len_sym(args, stbl, eff_tp)),
            kw
        )
        if (al_len(slen) > 0):
            return ("[" + elem + "]" + xar_t12_len_cmt_s(slen))
        elif (vlen < 0):
            return ("[" + elem + "]")
        else:
            return ("[" + elem + "]" + xar_len_cmt(vlen))
    elif al_truthy(xar_prim_vec_head_p(hn)):
        vlen = xar_prim_vec_len(args)
        slen = xar_t12_len_ident(xar_t12_prim_vec_len_sym(args, stbl, eff_tp), kw)
        if (al_len(slen) > 0):
            return ("[" + xar_sw_prim_vec_elem(hn) + "]" + xar_t12_len_cmt_s(slen))
        elif (vlen < 0):
            return ("[" + xar_sw_prim_vec_elem(hn) + "]")
        else:
            return ("[" + xar_sw_prim_vec_elem(hn) + "]" + xar_len_cmt(vlen))
    elif al_equal(hn, "map"):
        kt = (xar_sw_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "AnyHashable")
        vt = (
            xar_sw_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
            if (pairp(args) and pairp(tail(args)))
            else "Any"
        )
        return ("[" + kt + ": " + vt + "]")
    elif al_equal(hn, "pair"):
        at = (xar_sw_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "Any")
        bt = (
            xar_sw_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
            if (pairp(args) and pairp(tail(args)))
            else "Any"
        )
        return ("(" + at + ", " + bt + ")")
    elif (al_equal(hn, "tuple") or al_equal(hn, "values")):
        ts = xar_sw_render_type_list(args, kw, env, stbl, tpset, None)
        if (ts is None):
            return "Void"
        elif (tail(ts) is None):
            return head(ts)
        else:
            return ("(" + string_join(ts, ", ") + ")")
    elif al_truthy(xar_str_eq2(hn, "fn", "function")):
        ps = (
            xar_sw_render_type_list(head(args), kw, env, stbl, tpset, None)
            if (pairp(args) and al_truthy(xar_proper_list_p(head(args))))
            else None
        )
        rt = (
            xar_sw_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
            if (pairp(args) and pairp(tail(args)))
            else "Any"
        )
        return ("(" + string_join(ps, ", ") + ") -> " + rt)
    elif al_equal(hn, "or"):
        sn = xar_t12_sym_union_names(xar_flatten_or_args(args))
        if (not (sn is None)):
            return ("String" + xar_sk_sym_cmt(sn))
        else:
            ts = xar_dedup_strs(
                xar_strip_blk_cmts_list(
                    xar_sw_render_type_list(xar_flatten_or_args(args), kw, env, stbl, tpset, None),
                    None
                )
            )
            if (ts is None):
                return "Any?"
            elif (tail(ts) is None):
                return head(ts)
            else:
                return (("Any? /* " if al_truthy(xar_sw_any_opt_p(ts)) else "Any /* ") + xar_sk_sanitize_blk_cmt(string_join(ts, " | ")) + " */")
    elif al_equal(hn, "struct"):
        if (pairp(args) and (tail(args) is None)):
            return xar_sw_render_type_tp(head(args), kw, env, stbl, tpset)
        else:
            return "Any?"
    elif al_truthy(xar_str_eq2(hn, "pid", "future")):
        if pairp(args):
            inner = xar_sk_sanitize_blk_cmt(xar_strip_blk_cmts(xar_sw_render_type_tp(head(args), kw, env, stbl, tpset)))
            return ("Any /* " + hn + "<" + inner + "> */")
        else:
            return ("Any /* " + hn + " */")
    else:
        cname = xar_sw_lookup_pascal(str(head(ty)), env, stbl, kw)
        ts = xar_sw_render_type_list(args, kw, env, stbl, eff_tp, None)
        if (ts is None):
            return cname
        else:
            return (cname + "<" + string_join(ts, ", ") + ">")

# Translate any Alien gradual type expression into Swift type syntax, preserving Wave-T12/T15 refinements, singletons, records, and projections.
def xar_sw_render_type_tp(ty0, kw, env, stbl, tpset) -> str:
    ty = xar_canon_or_nil_ty(ty0)
    eff_tp = xar_eff_tpset(tpset, stbl)
    if al_truthy(xar_t15_record_p(ty)):
        return xar_t15_render_record(ty, "swift", kw, env, stbl, eff_tp)
    elif al_truthy(xar_t18b_dyn_type_p(ty)):
        return xar_t18b_render_dyn_type(ty, "swift", kw, env, stbl, eff_tp)
    elif al_truthy(xar_t15_projection_trait(ty, stbl)):
        return xar_t15_sw_render_projection(ty, kw, env, stbl, eff_tp)
    elif al_truthy(xar_t12_sym_lit_p(ty)):
        return ("String" + xar_sk_sym_cmt([xar_t12_sym_lit_name(ty)]))
    elif al_truthy(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env))):
        return (xar_sw_render_type_tp(xar_t12_refine_base(ty), kw, env, stbl, tpset) + " /* " + xar_sk_sanitize_blk_cmt(xar_t12_refine_note(ty)) + " */")
    elif symbolp(ty):
        return xar_sw_render_atom_type(ty, kw, env, stbl, eff_tp)
    elif (pairp(ty) and symbolp(head(ty))):
        return xar_sw_render_compound_type(ty, kw, env, stbl, tpset, eff_tp)
    else:
        return "Any?"

# Translate an Alien type expression into Swift without active generic type parameters.
def xar_sw_render_type(ty, kw, env, stbl) -> str:
    return xar_sw_render_type_tp(ty, kw, env, stbl, None)

# Render a Swift integer literal, preserving large values with a comment when outside 64-bit signed range.
def xar_sw_int_lit(q) -> str:
    if ((q > 9223372036854775807) or (q < -9223372036854775808)):
        return ("\"" + str(q) + "\" /* BigInt */")
    else:
        return str(q)

# Render a Swift floating-point literal, mapping NaN and +/-Inf to standard Swift `Double` properties.
def xar_sw_f64_lit(x) -> str:
    t0 = str(x)
    if (not al_num_eq(x, x)):
        return "Double.nan"
    elif al_equal(t0, "inf"):
        return "Double.infinity"
    elif al_equal(t0, "-inf"):
        return "-Double.infinity"
    else:
        return t0

# Fold reversed element expressions into nested Swift 2-tuples for dotted quoted lists.
# local
def xar_sw_fold_cons(ritems, tail_str) -> str:
    if (ritems is None):
        return tail_str
    else:
        return xar_sw_fold_cons(tail(ritems), ("(" + head(ritems) + ", " + tail_str + ")"))

# Render a quoted list as a Swift array literal `[...]`, falling back to nested tuples on dotted tails.
# local
def xar_sw_render_quote_list(xs, acc) -> str:
    if (xs is None):
        return xar_fmt_delim("[", "]", reverse(acc), "    ", None, 96)
    elif (pairp(xs) and (not (symbolp(head(xs)) and al_eq(head(xs), sym("__xa_vec_lit"))))):
        return xar_sw_render_quote_list(tail(xs), cons(xar_sw_render_quote(head(xs)), acc))
    else:
        return xar_sw_fold_cons(acc, xar_sw_render_quote(xs))

# Render a scalar quoted Alien datum into Swift syntax.
# local
def xar_sw_render_quote_atom(q) -> str:
    if (q is None):
        return "nil"
    elif al_eq(q, True):
        return "true"
    elif numberp(q):
        return xar_sw_int_lit(q)
    elif f64p(q):
        return xar_sw_f64_lit(q)
    elif stringp(q):
        return xar_sw_escape_str(q)
    elif symbolp(q):
        return xar_sw_escape_str(str(q))
    else:
        return xar_sw_escape_str(format_sexp(q))

# Render quoted Alien data into idiomatic Swift literals iteratively without stack overflow or O(D^3) blowup.
def xar_sw_render_quote(q) -> str:
    cfg = ["[", "]", "[", "]", "[]", sym("cons"), "(", ", ", ")"]
    return xar_render_quote_iter(
        q,
        xar_sw_render_quote_atom,
        (lambda items, _is_vec: xar_fmt_delim("[", "]", items, "    ", None, 96)),
        cfg
    )

# Parenthesize a Swift subexpression when spaces or a leading unary minus could change operator precedence.
def xar_sw_wrap_recv(s: str) -> str:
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

# Render a list of expressions into Swift expression strings.
def xar_sw_render_expr_list(xs, env, stbl, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(xs):
        return xar_sw_render_expr_list(tail(xs), env, stbl, cons(xar_sw_render_expr(head(xs), env, stbl), acc))
    else:
        return reverse(cons(xar_sw_render_expr(xs, env, stbl), acc))

# Render each operand of a Swift boolean condition chain.
# local
def xar_sw_render_cond_list(xs, env, stbl, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xar_sw_render_cond_list(tail(xs), env, stbl, cons(xar_sw_render_cond(head(xs), env, stbl), acc))

# Check whether an expression statically produces a Swift `Bool` (so conditions avoid bogus `!= nil`).
def xar_sw_bool_expr_p(expr, env, stbl) -> bool:
    if al_truthy(xar_static_bool_p(expr, env)):
        return True
    elif symbolp(expr):
        return (
            (
                lambda bm:
                    (al_bool((not (bm is None))) and al_bool((xar_sw_env_lookup(str(expr), env, stbl) in bm)))
            )(stbl.get("__sw_lbools"))
            if (not (stbl is None))
            else None
        )
    elif (pairp(expr) and symbolp(head(expr))):
        hn = str(head(expr))
        args = tail(expr)
        if (al_equal(hn, "__xar_t15_call") and pairp(args)):
            rt = nth(5, head(args))
            return (xar_str_eq2(string_downcase(str(rt)), "bool", "boolean") if symbolp(rt) else None)
        elif (al_truthy(xar_str_eq2(hn, "has", "map-has")) and al_num_eq(xar_proper_list_len(args), 2)):
            return True
        elif (al_equal(hn, "progn") or al_equal(hn, "with-arena")):
            return (xar_sw_bool_expr_p(xar_list_last(args), env, stbl) if pairp(args) else None)
        elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
            pairp(args) and
            pairp(tail(args))):
            return xar_sw_bool_expr_p(xar_list_last(tail(args)), env, stbl)
        elif (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) and
            pairp(args) and
            pairp(tail(args)) and
            pairp(tail(tail(args)))):
            return xar_sw_bool_expr_p(xar_list_last(tail(tail(args))), env, stbl)
        elif (al_equal(hn, "if") and (xar_proper_list_len(args) >= 3)):
            return (
                xar_sw_bool_expr_p(head(tail(tail(args))), env, stbl)
                if al_truthy(xar_sw_bool_expr_p(head(tail(args)), env, stbl))
                else None
            )
        elif (al_num_eq(xar_proper_list_len(args), 1) and
            (not (xar_sw_prescan_lookup("__sw_preds", hn, env, stbl) is None))):
            return True
        elif (not (xar_sw_prescan_lookup("__sw_bfns", hn, env, stbl) is None)):
            return True
        else:
            return None
    else:
        return None

# Render an expression in Swift boolean context using native `!`, `&&`, `||`, and `!= nil` only for non-booleans.
def xar_sw_render_cond(expr, env, stbl) -> str:
    hn = (str(head(expr)) if (pairp(expr) and symbolp(head(expr))) else "")
    local = al_bool((not (xar_env_rmap(env).get(hn) is None)))
    args = (tail(expr) if pairp(expr) else None)
    n = xar_proper_list_len(args)
    if al_truthy(xar_t18_predicate_p(expr)):
        return xar_t18_expr(expr, env, stbl, "swift")
    elif ((not al_truthy(local)) and al_equal(hn, "not") and al_num_eq(n, 1)):
        inner = head(args)
        if (pairp(inner) and
            symbolp(head(inner)) and
            al_equal(str(head(inner)), "null") and
            al_num_eq(xar_proper_list_len(tail(inner)), 1) and
            (xar_env_rmap(env).get("null") is None)):
            return (xar_sw_wrap_recv(xar_sw_render_expr(head(tail(inner)), env, stbl)) + " != nil")
        else:
            return ("!" + xar_sw_wrap_recv(xar_sw_render_cond(inner, env, stbl)))
    elif ((not al_truthy(local)) and al_truthy(xar_str_eq2(hn, "and", "or")) and (n >= 2)):
        return xar_fmt_bin_chain(
            xar_sw_render_cond_list(xar_flatten_andor_args(hn, args, env), env, stbl, None),
            ("&&" if al_equal(hn, "and") else "||"),
            "    ",
            96
        )
    else:
        s = xar_sw_render_expr(expr, env, stbl)
        if al_truthy(xar_sw_bool_expr_p(expr, env, stbl)):
            return s
        else:
            return (xar_sw_wrap_recv(s) + " != nil")

# Map Alien arithmetic, bitwise, and comparison primitives to Swift infix operators.
# local
def xar_sw_infix_op(hn: str):
    if (al_equal(hn, "+") or al_equal(hn, "fx+") or al_equal(hn, "f64+")):
        return "+"
    elif (al_equal(hn, "-") or al_equal(hn, "fx-") or al_equal(hn, "f64-")):
        return "-"
    elif (al_equal(hn, "*") or al_equal(hn, "fx*") or al_equal(hn, "f64*")):
        return "*"
    elif (al_equal(hn, "/") or al_equal(hn, "fx/") or al_equal(hn, "f64/")):
        return "/"
    elif (al_equal(hn, "mod") or al_equal(hn, "fxmod")):
        return "%"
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
    elif (al_equal(hn, "=") or
        al_equal(hn, "fx=") or
        al_equal(hn, "f64=") or
        al_equal(hn, "eq") or
        al_equal(hn, "equal")):
        return "=="
    else:
        return None

# Check whether a Swift infix operator is a comparison requiring chained `&&` for 3+ operands.
# local
def xar_sw_cmp_op_p(op: str) -> bool:
    return (
        al_equal(op, "<") or
        (al_equal(op, "<=") or (al_equal(op, ">") or (al_equal(op, ">=") or al_equal(op, "=="))))
    )

# Expand variadic comparisons into pairwise Swift `&&` conjunctions.
# local
def xar_sw_render_cmp_chain(op: str, vals, acc) -> str:
    if ((vals is None) or (tail(vals) is None)):
        return string_join(reverse(acc), " && ")
    else:
        return xar_sw_render_cmp_chain(op, tail(vals), cons((head(vals) + " " + op + " " + head(tail(vals))), acc))

# Render an infix operand in Swift, parenthesizing nested binary or ternary subexpressions for safe precedence.
# local
def xar_sw_render_infix_arg(arg, env, stbl) -> str:
    s = xar_sw_render_expr(arg, env, stbl)
    if (pairp(arg) and
        symbolp(head(arg)) and
        al_truthy((
            lambda h:
                (
                    True
                    if (not (xar_sw_infix_op(h) is None))
                    else al_or(xar_str_eq2(h, "and", "or"), lambda: (al_equal(h, "if") or al_equal(h, "null")))
                )
        )(str(head(arg))))):
        return ("(" + s + ")")
    else:
        return s

# Render a list of infix operands in Swift with precedence-safe parenthesization.
# local
def xar_sw_render_infix_args(xs, env, stbl, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xar_sw_render_infix_args(tail(xs), env, stbl, cons(xar_sw_render_infix_arg(head(xs), env, stbl), acc))

# Render an Alien infix call in Swift, handling 0-ary identities, unary negation, and comparison chains.
# local
def xar_sw_render_infix(hn: str, args, env, stbl) -> str:
    op = xar_sw_infix_op(hn)
    n = xar_proper_list_len(args)
    if al_num_eq(n, 0):
        if (al_equal(hn, "+") or al_equal(hn, "fx+") or al_equal(hn, "f64+")):
            return "0"
        elif (al_equal(hn, "*") or al_equal(hn, "fx*") or al_equal(hn, "f64*")):
            return "1"
        else:
            return (xar_sw_sanitize_ident(hn, xar_env_kw(env)) + "()")
    elif al_num_eq(n, 1):
        a0 = xar_sw_render_expr(head(args), env, stbl)
        if (al_equal(hn, "-") or al_equal(hn, "fx-") or al_equal(hn, "f64-")):
            return ("-" + xar_sw_wrap_recv(a0))
        elif (al_equal(hn, "+") or
            al_equal(hn, "fx+") or
            al_equal(hn, "f64+") or
            al_equal(hn, "*") or
            al_equal(hn, "fx*") or
            al_equal(hn, "f64*")):
            return a0
        else:
            return (xar_sw_sanitize_ident(hn, xar_env_kw(env)) + "(" + a0 + ")")
    elif (al_truthy(xar_sw_cmp_op_p(op)) and (n >= 3)):
        return xar_sw_render_cmp_chain(op, xar_sw_render_infix_args(args, env, stbl, None), None)
    else:
        vals = xar_sw_render_infix_args(args, env, stbl, None)
        return string_join(vals, (" " + op + " "))

# Pair alternating key/value expressions into Swift `k: v` dictionary literal entries, boxing `nil` for `[AnyHashable: Any]`.
# local
def xar_sw_map_pairs(vals, acc):
    if (vals is None):
        return reverse(acc)
    else:
        k = head(vals)
        v0 = al_list_head_or(tail(vals), "nil")
        v = ("Optional<Any>.none as Any" if al_equal(v0, "nil") else v0)
        rem = (tail(tail(vals)) if pairp(tail(vals)) else None)
        return xar_sw_map_pairs(rem, cons((k + ": " + v), acc))

# Render `(map k1 v1 ...)` as a Swift dictionary literal `[:]` or `[k1: v1, ...]`.
# local
def xar_sw_render_map_expr(args, env, stbl) -> str:
    if (args is None):
        return "[:]"
    else:
        return xar_fmt_delim(
            "[",
            "]",
            xar_sw_map_pairs(xar_sw_render_expr_list(args, env, stbl, None), None),
            "    ",
            None,
            96
        )

# Format labeled Swift memberwise struct initializer arguments (`field: value`).
# local
def xar_sw_labeled_args(fnames, vals, acc) -> str:
    if ((fnames is None) or (vals is None)):
        return string_join(reverse(acc), ", ")
    else:
        return xar_sw_labeled_args(tail(fnames), tail(vals), cons((head(fnames) + ": " + head(vals)), acc))

# Build a Swift struct constructor call replacing a single field for `S-with-field` pure updates.
# local
def xar_sw_updater_args(fnames, recv: str, target: str, new_val: str, acc) -> str:
    if (fnames is None):
        return string_join(reverse(acc), ", ")
    else:
        fn = head(fnames)
        v = (new_val if al_equal(fn, target) else (recv + "." + fn))
        return xar_sw_updater_args(tail(fnames), recv, target, new_val, cons((fn + ": " + v), acc))

# Look up a prescanned Swift helper table entry using both module-resolved and bare lowercase keys.
def xar_sw_prescan_lookup(tbl: str, hn: str, env, stbl):
    if (stbl is None):
        return None
    else:
        m = stbl.get(tbl)
        if (m is None):
            return None
        else:
            tmod, mem = xar_resolve_mod_sym(hn, None, env, stbl)
            k1 = (string_downcase(hn) if (tmod is None) else (tmod + "/" + string_downcase(mem)))
            h1 = m.get(k1)
            if (not (h1 is None)):
                return h1
            else:
                cm = xar_env_curmod(env)
                h2 = (None if (cm is None) else m.get((cm + "/" + string_downcase(hn))))
                if (not (h2 is None)):
                    return h2
                else:
                    return m.get(string_downcase(hn))

# Qualify a prescanned Swift type name with its module enum prefix when referenced from outside that module.
def xar_sw_qual_type(owner_mod: Any, tname: str, env, kw) -> str:
    cm = xar_env_curmod(env)
    if ((owner_mod is None) or ((not (cm is None)) and al_equal(cm, owner_mod))):
        return tname
    else:
        return (xar_sw_mod_ns(owner_mod, kw) + "." + tname)

# Try rendering a prescanned struct constructor, field accessor, updater, predicate, or ADT constructor in Swift.
# local
def xar_sw_try_struct_or_adt_call(hn: str, args, n: int, env, stbl):
    kw = xar_env_kw(env)
    ctor = xar_sw_prescan_lookup("__sw_ctors", hn, env, stbl)
    acc = (
        xar_sw_prescan_lookup("__sw_accs", hn, env, stbl)
        if ((ctor is None) and al_num_eq(n, 1))
        else None
    )
    upd = (
        xar_sw_prescan_lookup("__sw_upds", hn, env, stbl)
        if ((ctor is None) and (acc is None) and al_num_eq(n, 2))
        else None
    )
    pred = (
        xar_sw_prescan_lookup("__sw_preds", hn, env, stbl)
        if ((ctor is None) and (acc is None) and (upd is None) and al_num_eq(n, 1))
        else None
    )
    vinfo = (
        xar_sw_prescan_lookup("__sw_adts", hn, env, stbl)
        if ((ctor is None) and (acc is None) and (upd is None) and (pred is None))
        else None
    )
    if (not (ctor is None)):
        sname = xar_sw_qual_type(al_at(ctor, 0), al_at(ctor, 1), env, kw)
        fnames = al_at(ctor, 2)
        vals = xar_sw_render_expr_list(args, env, stbl, None)
        if al_num_eq(xar_proper_list_len(vals), xar_proper_list_len(fnames)):
            return (sname + "(" + xar_sw_labeled_args(fnames, vals, None) + ")")
        else:
            return (sname + "(" + string_join(vals, ", ") + ")")
    elif (not (acc is None)):
        return (xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + "." + acc)
    elif (not (upd is None)):
        sname = xar_sw_qual_type(al_at(upd, 0), al_at(upd, 1), env, kw)
        fnames = al_at(upd, 2)
        target = al_at(upd, 3)
        recv = xar_sw_render_expr(head(args), env, stbl)
        nval = xar_sw_render_expr(head(tail(args)), env, stbl)
        if (symbolp(head(args)) and (xar_proper_list_len(fnames) <= 4)):
            return (sname + "(" + xar_sw_updater_args(fnames, xar_sw_wrap_recv(recv), target, nval, None) + ")")
        else:
            return (xar_sw_env_lookup(hn, env, stbl) + "(" + recv + ", " + nval + ")")
    elif (not (pred is None)):
        return ("(" + xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + " is " + xar_sw_qual_type(al_at(pred, 0), al_at(pred, 1), env, kw) + ")")
    elif (not (vinfo is None)):
        owner = xar_sw_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw)
        cname = al_at(vinfo, 2)
        vals = xar_sw_render_expr_list(args, env, stbl, None)
        if (vals is None):
            return (owner + "." + cname)
        else:
            return (owner + "." + cname + "(" + string_join(vals, ", ") + ")")
    else:
        return None

# Render a quasiquoted list into a Swift array literal or tuple chain while threading quasiquote depth.
# local
def xar_sw_render_qq_list(xs, env, stbl, depth: int, acc) -> str:
    if (xs is None):
        return xar_fmt_delim("[", "]", reverse(acc), "    ", None, 96)
    elif pairp(xs):
        return xar_sw_render_qq_list(tail(xs), env, stbl, depth, cons(xar_sw_render_qq(head(xs), env, stbl, depth), acc))
    else:
        return xar_sw_fold_cons(acc, xar_sw_render_qq(xs, env, stbl, depth))

# Render a quasiquoted template into Swift data expressions, evaluating `,x` / `,@x` only at depth 1.
def xar_sw_render_qq(q, env, stbl, depth: int) -> str:
    if (q is None):
        return "nil"
    elif al_eq(q, True):
        return "true"
    elif numberp(q):
        return xar_sw_int_lit(q)
    elif f64p(q):
        return xar_sw_f64_lit(q)
    elif stringp(q):
        return xar_sw_escape_str(q)
    elif symbolp(q):
        return xar_sw_escape_str(str(q))
    elif vecp(q):
        return xar_sw_render_qq_list(xar_vec_to_list(q), env, stbl, depth, None)
    elif pairp(q):
        if (symbolp(head(q)) and al_eq(head(q), sym("unquote")) and pairp(tail(q))):
            if al_num_eq(depth, 1):
                return xar_sw_render_expr(head(tail(q)), env, stbl)
            else:
                return ("[\"unquote\", " + xar_sw_render_qq(head(tail(q)), env, stbl, al_wrap((depth - 1))) + "]")
        elif (symbolp(head(q)) and al_eq(head(q), sym("unquote-splicing")) and pairp(tail(q))):
            if al_num_eq(depth, 1):
                return ("alUnquoteSplice(" + xar_sw_render_expr(head(tail(q)), env, stbl) + ")")
            else:
                return ("[\"unquote-splicing\", " + xar_sw_render_qq(head(tail(q)), env, stbl, al_wrap((depth - 1))) + "]")
        elif (symbolp(head(q)) and al_eq(head(q), sym("quasiquote")) and pairp(tail(q))):
            return ("[\"quasiquote\", " + xar_sw_render_qq(head(tail(q)), env, stbl, al_wrap((depth + 1))) + "]")
        elif (symbolp(head(q)) and al_eq(head(q), sym("__xa_vec_lit"))):
            return xar_sw_render_qq_list(tail(q), env, stbl, depth, None)
        else:
            return xar_sw_render_qq_list(q, env, stbl, depth, None)
    else:
        return xar_sw_escape_str(format_sexp(q))

# Wrap a statement-oriented Alien form in a parenthesized Swift immediately invoked closure `({ ... }())`.
def xar_sw_render_iife(expr, env, stbl) -> str:
    bstr = xar_sw_render_stmts([expr], "ret", 1, env, stbl, None)
    return ("({\n" + bstr + "}())")

# Render a Swift closure expression `{ (params) -> Ret in ... }`, keeping simple 1-expression lambdas inline.
# local
def xar_sw_render_lambda_expr(params, rest, env, stbl) -> str:
    has_ret, raw_ret, body = xar_split_defun_body(rest)
    pnames, ptypes, _hr, _preqs, _uniqs, env2 = xar_sw_bind_params(params, None, env, stbl)
    ret_ty_expr, _hrp, _rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl, xar_eff_tpset(None, stbl), xar_env_to_mod_ctx(env))
    if al_truthy(has_ret)
    else (None, None, None)
)
    kw = xar_env_kw(env)
    pstr = xar_sw_fmt_closure_params(pnames, ptypes, None)
    ret_s = ((" -> " + xar_sw_render_type(ret_ty_expr, kw, env2, stbl)) if al_truthy(has_ret) else "")
    hdr = (
        ""
        if ((pnames is None) and al_num_eq(al_len(ret_s), 0))
        else ("(" + pstr + ")" + ret_s + " in")
    )
    b1 = ([None] if (body is None) else body)
    if ((tail(b1) is None) and (not al_truthy(xar_go_compound_form_p(head(b1))))):
        es = xar_sw_render_expr(head(b1), env2, stbl)
        if ((string_find(es, "\n", 0) < 0) and (al_wrap((al_len(hdr) + al_len(es))) <= 84)):
            if al_num_eq(al_len(hdr), 0):
                return ("{ " + es + " }")
            else:
                return ("{ " + hdr + " " + es + " }")
        else:
            return ("{" + ("" if al_num_eq(al_len(hdr), 0) else (" " + hdr)) + "\n" + "    return " + xar_indent_cont(es, "    ") + "\n}")
    else:
        return ("{" + ("" if al_num_eq(al_len(hdr), 0) else (" " + hdr)) + "\n" + xar_sw_render_stmts(b1, "ret", 1, env2, stbl, None) + "}")

# Format closure parameter signatures for Swift (`x: Int64, y: String` or bare `x, y` when all untyped).
# local
def xar_sw_fmt_closure_params(pnames, ptypes, acc) -> str:
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(pnames)
        ty = head(ptypes)
        entry = (nm if (al_equal(ty, "Any") or al_equal(ty, "Any?")) else (nm + ": " + ty))
        return xar_sw_fmt_closure_params(tail(pnames), tail(ptypes), cons(entry, acc))

# Render a Swift array index expression as `Int` (bare integer literal or `Int(expr)`).
# local
def xar_sw_render_idx_expr(e, env, stbl) -> str:
    if numberp(e):
        return str(e)
    else:
        return ("Int(" + xar_sw_render_expr(e, env, stbl) + ")")

# Render a typed-vector or generic `vec-make` call as an idiomatic Swift repeating array initializer.
# local
def xar_sw_render_vec_make(hn: str, cnt, fill, env, stbl) -> str:
    nstr = xar_sw_render_idx_expr(cnt, env, stbl)
    fstr = xar_sw_render_expr(fill, env, stbl)
    if al_equal(hn, "i64-vec-make"):
        return ("[Int64](repeating: " + fstr + ", count: " + nstr + ")")
    elif al_equal(hn, "f64-vec-make"):
        return ("[Double](repeating: " + fstr + ", count: " + nstr + ")")
    elif al_equal(hn, "i32-vec-make"):
        return ("[Int32](repeating: " + (fstr if numberp(fill) else ("Int32(" + fstr + ")")) + ", count: " + nstr + ")")
    elif al_equal(hn, "f32-vec-make"):
        return ("[Float](repeating: " + (fstr if f64p(fill) else ("Float(" + fstr + ")")) + ", count: " + nstr + ")")
    elif al_equal(hn, "u8-vec-make"):
        return ("[UInt8](repeating: " + (fstr if numberp(fill) else ("UInt8(" + fstr + ")")) + ", count: " + nstr + ")")
    else:
        return ("Array(repeating: " + fstr + ", count: " + nstr + ")")

# Render Swift collection, string, and conversion builtin expressions, returning nil if unhandled.
# local
def xar_sw_render_std_builtin(hn: str, args, n: int, env, stbl):
    if al_truthy(xar_str_eq2(hn, "and", "or")):
        fargs = xar_flatten_andor_args(hn, args, env)
        if (not pairp(fargs)):
            if al_equal(hn, "and"):
                return "true"
            else:
                return "false"
        elif (not pairp(tail(fargs))):
            return xar_sw_render_expr(head(fargs), env, stbl)
        else:
            return xar_fmt_bin_chain(
                xar_sw_render_cond_list(fargs, env, stbl, None),
                ("&&" if al_equal(hn, "and") else "||"),
                "    ",
                96
            )
    elif (al_equal(hn, "not") and al_num_eq(n, 1)):
        return xar_sw_render_cond(cons(sym("not"), args), env, stbl)
    elif (al_equal(hn, "null") and al_num_eq(n, 1)):
        return (xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + " == nil")
    elif (al_equal(hn, "string-append") or al_equal(hn, "cat") or al_equal(hn, "str-cat")):
        if (not pairp(args)):
            return "\"\""
        elif (not pairp(tail(args))):
            return xar_sw_render_expr(head(args), env, stbl)
        else:
            return string_join(xar_sw_render_infix_args(args, env, stbl, None), " + ")
    elif ((al_equal(hn, "str") or al_equal(hn, "int->str") or al_equal(hn, "number-to-string")) and
        al_num_eq(n, 1)):
        return ("String(" + xar_sw_render_expr(head(args), env, stbl) + ")")
    elif (al_equal(hn, "string-to-number") and al_num_eq(n, 1)):
        return ("(Int64(" + xar_sw_render_expr(head(args), env, stbl) + ") ?? 0)")
    elif (al_equal(hn, "int") and al_num_eq(n, 1)):
        return ("Int64(" + xar_sw_render_expr(head(args), env, stbl) + ")")
    elif (al_equal(hn, "f64") and al_num_eq(n, 1)):
        return ("Double(" + xar_sw_render_expr(head(args), env, stbl) + ")")
    elif (al_equal(hn, "f64-floor") and al_num_eq(n, 1)):
        return (xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + ".rounded(.down)")
    elif (al_equal(hn, "f64-ceil") and al_num_eq(n, 1)):
        return (xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + ".rounded(.up)")
    elif (al_equal(hn, "f64-trunc") and al_num_eq(n, 1)):
        return (xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + ".rounded(.towardZero)")
    elif (al_equal(hn, "cons") and al_num_eq(n, 2)):
        cnt, hs, tail_2 = xar_peel_cons_chain(cons(sym("cons"), args), env, None, 0)
        if (cnt >= 16):
            return xar_wrap_cons_chain(
                "(",
                ", ",
                ")",
                xar_sw_render_expr_list(hs, env, stbl, None),
                xar_sw_render_expr(tail_2, env, stbl)
            )
        else:
            return ("(" + xar_sw_render_expr(head(args), env, stbl) + ", " + xar_sw_render_expr(head(tail(args)), env, stbl) + ")")
    elif (al_equal(hn, "car") and al_num_eq(n, 1)):
        return (xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + ".0")
    elif (al_equal(hn, "cdr") and al_num_eq(n, 1)):
        return (xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + ".1")
    elif (al_equal(hn, "list") and al_num_eq(n, 0)):
        return "[]"
    elif al_equal(hn, "__xa_vec_lit"):
        cnt, inner = xar_peel_singleton_vec(cons(sym("__xa_vec_lit"), args), 0)
        if (cnt >= 2):
            return xar_repeat_wrap("[", "]", cnt, xar_sw_render_expr(inner, env, stbl))
        else:
            return xar_fmt_delim("[", "]", xar_sw_render_expr_list(args, env, stbl, None), "    ", None, 96)
    elif (al_equal(hn, "list") or al_equal(hn, "vec")):
        return xar_fmt_delim("[", "]", xar_sw_render_expr_list(args, env, stbl, None), "    ", None, 96)
    elif (al_equal(hn, "make-map") and al_num_eq(n, 0)):
        return "[:]"
    elif al_equal(hn, "map"):
        return xar_sw_render_map_expr(args, env, stbl)
    elif ((al_equal(hn, "vec-make") or
            al_equal(hn, "i64-vec-make") or
            al_equal(hn, "f64-vec-make") or
            al_equal(hn, "i32-vec-make") or
            al_equal(hn, "f32-vec-make") or
            al_equal(hn, "u8-vec-make")) and
        al_num_eq(n, 2)):
        return xar_sw_render_vec_make(hn, head(args), head(tail(args)), env, stbl)
    elif ((al_equal(hn, "vec-ref") or
            al_equal(hn, "at") or
            al_equal(hn, "i64-vec-ref") or
            al_equal(hn, "f64-vec-ref") or
            al_equal(hn, "i32-vec-ref") or
            al_equal(hn, "f32-vec-ref") or
            al_equal(hn, "u8-vec-ref")) and
        al_num_eq(n, 2)):
        return (xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + "[" + xar_sw_render_idx_expr(head(tail(args)), env, stbl) + "]")
    elif ((al_equal(hn, "map-get") or al_equal(hn, "get")) and al_num_eq(n, 2)):
        return al_or(
            xar_t15_sw_record_get(head(args), head(tail(args)), env, stbl),
            lambda: (xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + "[" + xar_sw_render_expr(head(tail(args)), env, stbl) + "]")
        )
    elif ((al_equal(hn, "map-get-or") or al_equal(hn, "get-or")) and al_num_eq(n, 3)):
        return al_or(
            xar_t15_sw_record_get_or(head(args), head(tail(args)), head(tail(tail(args))), env, stbl),
            lambda: (xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + "[" + xar_sw_render_expr(head(tail(args)), env, stbl) + ", default: " + xar_sw_render_expr(head(tail(tail(args))), env, stbl) + "]")
        )
    elif (al_truthy(xar_str_eq2(hn, "has", "map-has")) and al_num_eq(n, 2)):
        return ("(" + xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + ".index(forKey: " + xar_sw_render_expr(head(tail(args)), env, stbl) + ") != nil)")
    elif (al_truthy(xar_str_eq2(hn, "put", "map-put")) and al_num_eq(n, 3)):
        v0 = xar_sw_render_expr(head(tail(tail(args))), env, stbl)
        v = ("Optional<Any>.none as Any" if al_equal(v0, "nil") else v0)
        return (xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + ".merging([" + xar_sw_render_expr(head(tail(args)), env, stbl) + ": " + v + "]) { _, new in new }")
    elif (al_truthy(xar_str_eq2(hn, "del", "map-del")) and al_num_eq(n, 2)):
        return (xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + ".filter { $0.key != " + xar_sw_render_expr(head(tail(args)), env, stbl) + " }")
    elif (al_equal(hn, "map-fold") and al_num_eq(n, 3)):
        fn_nm, e1 = xar_sw_env_alloc(sym("mf_fn"), env)
        init_nm, e2 = xar_sw_env_alloc(sym("mf_init"), e1)
        map_nm, e3 = xar_sw_env_alloc(sym("mf_map"), e2)
        acc_nm, e4 = xar_sw_env_alloc(sym("mf_acc"), e3)
        kv_nm, _e5 = xar_sw_env_alloc(sym("mf_kv"), e4)
        return ("({ let " + fn_nm + " = " + xar_sw_render_expr(head(args), env, stbl) + "; let " + init_nm + " = " + xar_sw_render_expr(head(tail(args)), env, stbl) + "; let " + map_nm + " = " + xar_sw_render_expr(head(tail(tail(args))), env, stbl) + "; return " + map_nm + ".reduce(" + init_nm + ") { " + acc_nm + ", " + kv_nm + " in " + fn_nm + "(" + acc_nm + ", " + kv_nm + ".key, " + kv_nm + ".value) } }())")
    elif ((al_equal(hn, "string-length") or
            al_equal(hn, "vec-len") or
            al_equal(hn, "map-len") or
            al_equal(hn, "length") or
            al_equal(hn, "i64-vec-len") or
            al_equal(hn, "f64-vec-len") or
            al_equal(hn, "i32-vec-len") or
            al_equal(hn, "f32-vec-len") or
            al_equal(hn, "u8-vec-len") or
            al_equal(hn, "len")) and
        al_num_eq(n, 1)):
        return ("Int64(" + xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + ".count)")
    elif (al_equal(hn, "print") and (n >= 1)):
        return ("print(" + string_join(xar_sw_render_expr_list(args, env, stbl, None), ", ") + ")")
    else:
        return None

# Dispatch symbol-headed call expressions to Swift special forms, builtins, struct/ADT ops, or user calls.
# local
def xar_sw_render_builtin_expr(expr, env, stbl) -> str:
    hd = head(expr)
    args = tail(expr)
    hn = str(hd)
    n = xar_proper_list_len(args)
    if al_equal(hn, "__xar_t15_call"):
        return xar_t15_sw_render_call(args, env, stbl)
    elif al_equal(hn, "__xar_t15_generic"):
        return xar_t15_sw_render_generic_call(args, env, stbl)
    elif al_equal(hn, "__xar_t18b_dyn_pack"):
        return xar_t18b_sw_dyn_pack(args, env, stbl)
    elif al_equal(hn, "__xar_t18b_dyn_call"):
        return xar_t18b_sw_dyn_call(args, env, stbl)
    elif al_equal(hn, "__xar_t21_vecop"):
        return xar_t21_render_swift(args, env, stbl)
    elif ((not al_truthy(xar_go_special_head_p(hn))) and (not (xar_env_rmap(env).get(hn) is None))):
        return xar_fmt_delim(
            (xar_sw_env_lookup(hn, env, stbl) + "("),
            ")",
            xar_sw_render_expr_list(args, env, stbl, None),
            "    ",
            None,
            96
        )
    elif al_equal(hn, "quote"):
        if pairp(args):
            return xar_sw_render_quote(head(args))
        else:
            return "nil"
    elif al_equal(hn, "quasiquote"):
        if pairp(args):
            return xar_sw_render_qq(head(args), env, stbl, 1)
        else:
            return "nil"
    elif (al_equal(hn, "unquote") and al_num_eq(n, 1)):
        return xar_sw_render_expr(head(args), env, stbl)
    elif (al_equal(hn, "unquote-splicing") and al_num_eq(n, 1)):
        return ("alUnquoteSplice(" + xar_sw_render_expr(head(args), env, stbl) + ")")
    elif al_equal(hn, "catch-return"):
        return ("alCatchReturn({\n" + xar_sw_render_stmts(([None] if (args is None) else args), "ret", 1, env, stbl, None) + "})")
    elif al_equal(hn, "return-val"):
        return ("alReturnVal(" + ("nil" if (args is None) else xar_sw_render_expr(head(args), env, stbl)) + ")")
    elif al_equal(hn, "->>"):
        return xar_sw_render_expr(xar_desugar_thread(args, env), env, stbl)
    elif al_truthy(xar_sw_infix_op(hn)):
        return xar_sw_render_infix(hn, args, env, stbl)
    elif (al_equal(hn, "if") and (n >= 2)):
        c = xar_sw_render_cond(head(args), env, stbl)
        th = xar_sw_render_expr(head(tail(args)), env, stbl)
        el = (xar_sw_render_expr(head(tail(tail(args))), env, stbl) if (n >= 3) else "nil")
        if (al_truthy(xar_str_contains_p(c, "\n")) or
            al_truthy(xar_str_contains_p(th, "\n")) or
            al_truthy(xar_str_contains_p(el, "\n"))):
            return xar_sw_render_iife(expr, env, stbl)
        else:
            return ("(" + c + " ? " + th + " : " + el + ")")
    elif (al_equal(hn, "funcall") and (n >= 1)):
        return (xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)) + "(" + string_join(xar_sw_render_expr_list(tail(args), env, stbl, None), ", ") + ")")
    elif al_equal(hn, "values"):
        vals = xar_sw_render_expr_list(args, env, stbl, None)
        if (vals is None):
            return "()"
        elif (tail(vals) is None):
            return head(vals)
        else:
            return ("(" + string_join(vals, ", ") + ")")
    elif al_equal(hn, "lambda"):
        if pairp(args):
            return xar_sw_render_lambda_expr(head(args), tail(args), env, stbl)
        else:
            return xar_sw_render_lambda_expr(None, None, env, stbl)
    elif al_equal(hn, "error"):
        vals = xar_sw_render_expr_list(args, env, stbl, None)
        return ("fatalError(" + al_list_head_or(vals, "\"error\"") + ")")
    elif (al_equal(hn, "let") or
        al_equal(hn, "par-let") or
        al_equal(hn, "let*") or
        al_equal(hn, "mv-let") or
        al_equal(hn, "bind") or
        al_equal(hn, "progn") or
        al_equal(hn, "with-arena") or
        al_equal(hn, "cond") or
        al_equal(hn, "case") or
        al_equal(hn, "match") or
        al_equal(hn, "recv-match") or
        al_equal(hn, "setq") or
        al_equal(hn, "while")):
        return xar_sw_render_iife(expr, env, stbl)
    else:
        std = xar_sw_render_std_builtin(hn, args, n, env, stbl)
        if (not (std is None)):
            return std
        elif al_truthy(xar_t21a_call_p(hn, env, stbl)):
            return xar_t21a_sw_call(hn, args, env, stbl)
        else:
            sa = xar_sw_try_struct_or_adt_call(hn, args, n, env, stbl)
            if (not (sa is None)):
                return sa
            else:
                return xar_fmt_delim(
                    (xar_sw_env_lookup(hn, env, stbl) + "("),
                    ")",
                    xar_sw_render_expr_list(args, env, stbl, None),
                    "    ",
                    None,
                    96
                )

# Render any Alien expression in value position to an idiomatic Swift expression string.
def xar_sw_render_expr(expr, env, stbl) -> str:
    if al_truthy(xar_t18_marker_p(expr)):
        return xar_t18_expr(expr, env, stbl, "swift")
    elif (expr is None):
        return "nil"
    elif (al_eq(expr, True) and (xar_env_rmap(env).get("t") is None)):
        return "true"
    elif numberp(expr):
        return xar_sw_int_lit(expr)
    elif f64p(expr):
        return xar_sw_f64_lit(expr)
    elif stringp(expr):
        return xar_sw_escape_str(expr)
    elif symbolp(expr):
        raw = str(expr)
        if (xar_env_rmap(env).get(raw) is None):
            vinfo = xar_sw_prescan_lookup("__sw_adts", raw, env, stbl)
            if ((not (vinfo is None)) and al_truthy(al_at(vinfo, 3))):
                return (xar_sw_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, xar_env_kw(env)) + "." + al_at(vinfo, 2))
            else:
                return xar_sw_env_lookup(raw, env, stbl)
        else:
            return xar_sw_env_lookup(raw, env, stbl)
    elif vecp(expr):
        cnt, inner = xar_peel_singleton_vec(expr, 0)
        if (cnt >= 2):
            return xar_repeat_wrap("[", "]", cnt, xar_sw_render_expr(inner, env, stbl))
        else:
            return xar_fmt_delim(
                "[",
                "]",
                xar_sw_render_expr_list(xar_vec_to_list(expr), env, stbl, None),
                "    ",
                None,
                96
            )
    elif pairp(expr):
        if symbolp(head(expr)):
            return xar_sw_render_builtin_expr(expr, env, stbl)
        else:
            return xar_fmt_delim(
                (xar_sw_wrap_recv(xar_sw_render_expr(head(expr), env, stbl)) + "("),
                ")",
                xar_sw_render_expr_list(tail(expr), env, stbl, None),
                "    ",
                None,
                96
            )
    else:
        return "nil"

