# [Alien pure view (python) | 69 fns, 0 structs | 0 effectful]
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

# Return 4-space indentation for a Kotlin nesting level, fast-pathing depths 0..6.
def xar_kt_indent(lvl: int) -> str:
    return xar_indent(lvl)

# Format a byte as a Kotlin `\u00NN` escape for ASCII control bytes or invalid UTF-8 bytes.
# local
def xar_kt_u_byte(cc: int) -> str:
    return ("\\u00" + xar_hex_nibble(((cc >> 4) & 15)) + xar_hex_nibble((cc & 15)))

# Map ASCII control characters, quotes, backslashes, and `$` to canonical Kotlin string escapes.
# local
def xar_kt_esc_ascii(cc: int) -> str:
    __xar_case_k = cc
    if al_equal(__xar_case_k, 8):
        return "\\b"
    elif al_equal(__xar_case_k, 9):
        return "\\t"
    elif al_equal(__xar_case_k, 10):
        return "\\n"
    elif al_equal(__xar_case_k, 13):
        return "\\r"
    elif al_equal(__xar_case_k, 34):
        return "\\\""
    elif al_equal(__xar_case_k, 36):
        return "\\$"
    elif al_equal(__xar_case_k, 92):
        return "\\\\"
    else:
        return xar_kt_u_byte(cc)

# Tail-recursively build a Kotlin double-quoted string literal escaping `$` interpolation triggers and raw bytes.
# local
def xar_kt_escape_str_loop(s: str, i: int, n: int, seg: int, acc) -> str:
    if (i >= n):
        return bytes_concat(cons("\"", reverse(cons("\"", xar_cge_flush(s, seg, i, acc)))))
    else:
        cc = al_at(s, i)
        if (cc < 128):
            if (al_num_eq(cc, 34) or al_num_eq(cc, 36) or al_num_eq(cc, 92) or (cc < 32) or al_num_eq(cc, 127)):
                return xar_kt_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_kt_esc_ascii(cc), xar_cge_flush(s, seg, i, acc)))
            else:
                return xar_kt_escape_str_loop(s, al_wrap((i + 1)), n, seg, acc)
        else:
            k = xar_utf8_seq_len(s, i, n)
            if (k > 0):
                return xar_kt_escape_str_loop(s, al_wrap((i + k)), n, seg, acc)
            else:
                return xar_kt_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_kt_u_byte(cc), xar_cge_flush(s, seg, i, acc)))

# Wrap a byte string in a Kotlin double-quoted string literal safe against `$` interpolation and raw bytes.
def xar_kt_escape_str(s: str) -> str:
    return xar_kt_escape_str_loop(s, 0, al_len(s), 0, None)

# Return the set of Kotlin hard reserved keywords escaped with backticks when used as identifiers.
def xar_kt_kw_map() -> dict[Any, Any]:
    return xar_list_to_set(
        [
            "as",
            "break",
            "class",
            "continue",
            "do",
            "else",
            "false",
            "for",
            "fun",
            "if",
            "in",
            "interface",
            "is",
            "null",
            "object",
            "package",
            "return",
            "super",
            "this",
            "throw",
            "true",
            "try",
            "typealias",
            "typeof",
            "val",
            "var",
            "when",
            "while"
        ]
    )

# Ensure a Kotlin identifier is non-empty, not underscore-only, does not start with a digit, and backtick-escapes hard keywords.
# local
def xar_kt_fix_head(s: str, kw) -> str:
    s1 = ("v_" if (al_num_eq(al_len(s), 0) or al_truthy(xar_go_all_under_p(s, 0, al_len(s)))) else s)
    c0 = al_at(s1, 0)
    s2 = (("_" + s1) if ((c0 >= 48) and (c0 <= 57)) else s1)
    if (s2 in kw):
        return ("`" + s2 + "`")
    else:
        return s2

# Sanitize dot-separated module segments into a Kotlin PascalCase `object` namespace identifier.
# local
def xar_kt_mod_pascal_segs(segs, kw, acc) -> str:
    if (segs is None):
        return bytes_concat(reverse(acc))
    else:
        return xar_kt_mod_pascal_segs(tail(segs), kw, cons(xar_kt_pascal_ident(head(segs), kw), acc))

# Convert a dotted Alien module name into its Kotlin PascalCase `object` namespace name.
def xar_kt_mod_ns(mlow: str, kw) -> str:
    return xar_kt_mod_pascal_segs(xar_split_dot_loop(mlow, 0, al_len(mlow), 0, None), kw, None)

# Compute the base lowerCamelCase Kotlin identifier for a raw symbol, preserving qualified `mod/member` paths.
# local
def xar_kt_sanitize_ident_base(raw: str, kw) -> str:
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
            return (xar_kt_mod_ns(string_downcase(pfx), kw) + "." + xar_kt_sanitize_ident(mem, kw))
        else:
            return xar_kt_fix_head(xar_go_san_loop(raw, 0, n, None, None), kw)

# Look up the injective mangled Kotlin identifier via `scache`, `mg:` override, or base camelCase sanitization.
def xar_kt_sanitize_ident(raw: str, kw) -> str:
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
                return xar_kt_sanitize_ident_base(raw, kw)

# Convert a raw Alien name into a keyword-safe PascalCase Kotlin class, interface, or type-parameter name.
def xar_kt_pascal_ident(raw: str, kw) -> str:
    return xar_kt_fix_head(xar_pascal_loop(raw, 0, al_len(raw), True, None), kw)

# Convert a raw Alien field name into a keyword-safe lowerCamelCase Kotlin property name.
def xar_kt_field_ident(raw: str, kw) -> str:
    return xar_kt_fix_head(xar_go_san_loop(string_downcase(raw), 0, al_len(raw), None, None), kw)

# Strip surrounding backticks from a Kotlin identifier before appending a numeric disambiguation suffix.
# local
def xar_kt_unquote_ident(s: str) -> str:
    n = al_len(s)
    if ((n >= 2) and al_num_eq(al_at(s, 0), 96) and al_num_eq(al_at(s, al_wrap((n - 1))), 96)):
        return al_sub(s, 1, al_wrap((n - 1)))
    else:
        return s

# Precompute base Kotlin identifiers and a raw-to-base map in one pass for collision assignment.
# local
def xar_kt_mangle_bases(names, kw, bases, bmap):
    if (names is None):
        return (bases, bmap)
    else:
        raw = head(names)
        b = xar_kt_sanitize_ident_base(raw, kw)
        return xar_kt_mangle_bases(tail(names), kw, map_put(bases, b, True), map_put(bmap, raw, b))

# Assign unique Kotlin identifiers across all program symbols while populating the `scache` memo table.
# local
def xar_kt_mangle_assign(names, kw, bases, bmap, taken, ov, scache):
    if (names is None):
        return (taken, ov, scache)
    else:
        raw = head(names)
        b = bmap.get(raw)
        cacheable = al_bool((bytes_find_byte(raw, 0, 47) < 0))
        if (al_equal(raw, "_") or (not (b in taken))):
            return xar_kt_mangle_assign(tail(names), kw, bases, bmap, map_put(taken, b, raw), ov, (map_put(scache, raw, b) if al_truthy(cacheable) else scache))
        else:
            stem = xar_kt_unquote_ident(b)
            cand = xar_mangle_fresh(stem, 2, taken, bases)
            return xar_kt_mangle_assign(tail(names), kw, bases, bmap, map_put(taken, cand, raw), map_put(ov, ("mg: " + raw), cand), (map_put(scache, raw, cand) if al_truthy(cacheable) else scache))

# Build the per-program Kotlin keyword, `scache`, and injective mangling table.
def xar_kt_build_mangle(forms, stbl) -> dict[Any, Any]:
    kw00 = map_put(xar_kt_kw_map(), "qm-on", True)
    kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, {})))
    names = xar_collect_syms(forms, None, {}, None)
    taken0 = map_put({}, "_", True)
    bases, bmap = xar_kt_mangle_bases(names, kw0, {}, {})
    taken, ov, scache = xar_kt_mangle_assign(names, kw0, bases, bmap, taken0, {}, {})
    return map_put(xar_mangle_marks(map_keys(taken), xar_merge_map(kw0, ov)), sym("scache"), scache)

# Fetch the prebuilt Kotlin mangling/keyword table from `stbl`, falling back to the base keyword set.
def xar_kt_stbl_kw(stbl) -> dict[Any, Any]:
    k = (None if (stbl is None) else stbl.get("__kw_kotlin"))
    if (k is None):
        return xar_kt_kw_map()
    else:
        return k

# Create a fresh Kotlin lexical scope environment backed by the symbol table's mangling map.
def xar_kt_env_empty(stbl):
    return [{}, {}, xar_kt_stbl_kw(stbl), None, {}, {}]

# Allocate a collision-free Kotlin local variable name, appending numeric suffixes on shadowing collisions.
def xar_kt_env_alloc(raw_sym, env):
    raw = (str(raw_sym) if symbolp(raw_sym) else "_v")
    kw = xar_env_kw(env)
    base = xar_kt_sanitize_ident(raw, kw)
    rmap = xar_env_rmap(env)
    used = xar_env_used(env)
    chosen = (xar_env_fresh_loop(xar_kt_unquote_ident(base), 2, used, kw) if (base in used) else base)
    nrmap = map_put(rmap, raw, chosen)
    nused = map_put(used, chosen, True)
    return (chosen, [nrmap, nused, kw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)])

# Allocate a fresh Kotlin local name while keeping `_` intact for destructuring discards.
def xar_kt_env_alloc_wild(raw_sym, env):
    raw = (str(raw_sym) if symbolp(raw_sym) else "_")
    if al_equal(raw, "_"):
        return ("_", env)
    else:
        return xar_kt_env_alloc(raw_sym, env)

# Mark sanitized imported symbol names as used in the Kotlin scope environment.
# local
def xar_kt_add_used_idents(ks, kw, used):
    if (ks is None):
        return used
    else:
        return xar_kt_add_used_idents(tail(ks), kw, map_put(used, xar_kt_sanitize_ident(head(ks), kw), True))

# Update Kotlin scope aliases and unqualified imports from an `(import ...)` form.
def xar_kt_env_apply_import(env, f, stbl):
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
        u1 = xar_kt_add_used_idents(map_keys(uq1), kw, xar_env_used(env))
        return xar_env_with_mod(xar_env_with_used(env, u1), xar_env_curmod(env), al1, uq1)

# Seed top-level or module-local function names into the Kotlin rename map.
# local
def xar_kt_seed_def_names(forms, rmap, kw):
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
            return xar_kt_seed_def_names(tail(forms), map_put(rmap, raw, xar_kt_sanitize_ident(raw, kw)), kw)
        else:
            return xar_kt_seed_def_names(tail(forms), rmap, kw)

# Seed a Kotlin scope environment with definition names in the current top-level or module scope.
def xar_kt_env_seed_top_defs(forms, env, stbl):
    kw = xar_env_kw(env)
    rm = xar_kt_seed_def_names(forms, xar_env_rmap(env), kw)
    return [rm, xar_env_used(env), kw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)]

# Resolve a type or ADT name to its Kotlin PascalCase identifier, qualifying cross-module references with `ModNs.`.
def xar_kt_lookup_pascal(raw: str, env, stbl, kw) -> str:
    tmod, mem = xar_resolve_mod_sym(raw, True, env, stbl)
    if (not (tmod is None)):
        qlow = (tmod + "/" + string_downcase(mem))
        hit = (None if (stbl is None) else stbl.get(("__pascal_" + qlow)))
        mbase = xar_kt_fix_head((xar_pascal_loop(mem, 0, al_len(mem), True, None) if (hit is None) else hit), kw)
        cm = xar_env_curmod(env)
        if ((not (cm is None)) and al_equal(cm, tmod)):
            return mbase
        else:
            return (xar_kt_mod_ns(tmod, kw) + "." + mbase)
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
            mbase = xar_kt_fix_head((xar_pascal_loop(mem_2, 0, al_len(mem_2), True, None) if (hit is None) else hit), kw)
            return (xar_kt_mod_ns(string_downcase(pfx), kw) + "." + mbase)
        else:
            low = string_downcase(raw)
            hit = (None if (stbl is None) else stbl.get(("__pascal_" + low)))
            base = (xar_pascal_loop(raw, 0, al_len(raw), True, None) if (hit is None) else hit)
            return xar_kt_fix_head(base, kw)

# Resolve a value/function symbol reference in Kotlin, honoring locals, module qualifiers, and mangling.
def xar_kt_env_lookup(raw: str, env, stbl) -> str:
    hit = xar_env_rmap(env).get(raw)
    if al_truthy(hit):
        return hit
    else:
        kw = xar_env_kw(env)
        cm = xar_env_curmod(env)
        tmod, mem = xar_resolve_mod_sym(raw, None, env, stbl)
        if (not (tmod is None)):
            if ((not (cm is None)) and al_equal(cm, tmod)):
                return xar_kt_sanitize_ident(mem, kw)
            else:
                return (xar_kt_mod_ns(tmod, kw) + "." + xar_kt_sanitize_ident(mem, kw))
        else:
            return xar_kt_sanitize_ident(raw, kw)

# Map a packed Alien primitive vector head name to its native Kotlin primitive array type.
# local
def xar_kt_prim_vec_type(hn: str) -> str:
    if al_equal(hn, "f64-vec"):
        return "DoubleArray"
    elif al_equal(hn, "i64-vec"):
        return "LongArray"
    elif al_equal(hn, "f32-vec"):
        return "FloatArray"
    elif al_equal(hn, "i32-vec"):
        return "IntArray"
    elif al_equal(hn, "u8-vec"):
        return "ByteArray"
    else:
        return "List<Any?>"

# Translate a list of Alien type expressions into Kotlin type strings.
def xar_kt_render_type_list(tys, kw, env, stbl, tpset, acc):
    if (not pairp(tys)):
        return reverse(acc)
    else:
        return xar_kt_render_type_list(tail(tys), kw, env, stbl, tpset, cons(xar_kt_render_type_tp(head(tys), kw, env, stbl, tpset), acc))

# Translate an atomic Alien type symbol into its idiomatic Kotlin type spelling.
# local
def xar_kt_render_atom_type(ty, kw, env, stbl, eff_tp) -> str:
    isb, nm = xar_strip_bang(string_downcase(str(ty)))
    raw_sym = (al_sub(str(ty), 1, al_len(str(ty))) if al_truthy(isb) else str(ty))
    if ((not (eff_tp is None)) and (nm in eff_tp)):
        hit = eff_tp.get(nm)
        if stringp(hit):
            return hit
        else:
            return xar_kt_pascal_ident(nm, kw)
    elif (al_equal(nm, "i64") or al_equal(nm, "fixnum") or al_equal(nm, "int")):
        return "Long"
    elif al_truthy(xar_str_eq2(nm, "f64", "float")):
        return "Double"
    elif al_equal(nm, "f32"):
        return "Float"
    elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
        return "Boolean"
    elif (al_equal(nm, "str") or
        al_equal(nm, "string") or
        al_equal(nm, "slice") or
        al_equal(nm, "sym") or
        al_equal(nm, "symbol")):
        return "String"
    elif al_equal(nm, "f64-vec"):
        return "DoubleArray"
    elif al_equal(nm, "i64-vec"):
        return "LongArray"
    elif al_equal(nm, "f32-vec"):
        return "FloatArray"
    elif al_equal(nm, "i32-vec"):
        return "IntArray"
    elif al_equal(nm, "u8-vec"):
        return "ByteArray"
    elif (al_equal(nm, "any") or
        al_equal(nm, "val") or
        al_equal(nm, "t") or
        al_equal(nm, "num") or
        al_equal(nm, "number")):
        return "Any?"
    elif (al_equal(nm, "list") or
        al_equal(nm, "vec") or
        al_equal(nm, "vector") or
        al_equal(nm, "pvec") or
        al_equal(nm, "tuple")):
        return "List<Any?>"
    elif al_equal(nm, "map"):
        return "Map<Any?, Any?>"
    elif al_equal(nm, "pair"):
        return "Pair<Any?, Any?>"
    elif al_equal(nm, "pid"):
        return "Any? /* pid */"
    elif al_equal(nm, "future"):
        return "Any? /* future */"
    else:
        return xar_kt_lookup_pascal(raw_sym, env, stbl, kw)

# Render a Kotlin tuple/values type: `Pair<A, B>` for 2, `Triple<A, B, C>` for 3, and `List<Any?>` with comment for 4+.
# local
def xar_kt_render_tuple_type(ts) -> str:
    n = xar_proper_list_len(ts)
    if al_num_eq(n, 0):
        return "Unit"
    elif al_num_eq(n, 1):
        return head(ts)
    elif al_num_eq(n, 2):
        return ("Pair<" + head(ts) + ", " + head(tail(ts)) + ">")
    elif al_num_eq(n, 3):
        return ("Triple<" + head(ts) + ", " + head(tail(ts)) + ", " + nth(2, ts) + ">")
    else:
        return ("List<Any?> /* (" + xar_sk_sanitize_blk_cmt(string_join(xar_strip_blk_cmts_list(ts, None), ", ")) + ") */")

# Translate a compound Alien type form (nullable, List, Map, Pair/Triple, function, union, generic) into Kotlin.
# local
def xar_kt_render_compound_type(ty, kw, env, stbl, tpset, eff_tp) -> str:
    _isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
    args = xar_strip_eff_type_args(tail(ty), hn, stbl, xar_env_to_mod_ctx(env))
    if al_equal(hn, "?"):
        inner = (xar_kt_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "Any?")
        return xar_sk_make_optional(inner)
    elif (al_equal(hn, "list") or al_equal(hn, "vec") or al_equal(hn, "pvec")):
        elem = (xar_kt_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "Any?")
        vlen = (-1 if al_equal(hn, "list") else xar_vec_tail_len(args))
        slen = xar_t12_len_ident(
            ("" if al_equal(hn, "list") else xar_t12_vec_tail_len_sym(args, stbl, eff_tp)),
            kw
        )
        if (al_len(slen) > 0):
            return ("List<" + elem + ">" + xar_t12_len_cmt_s(slen))
        elif (vlen < 0):
            return ("List<" + elem + ">")
        else:
            return ("List<" + elem + ">" + xar_len_cmt(vlen))
    elif al_truthy(xar_prim_vec_head_p(hn)):
        vlen = xar_prim_vec_len(args)
        slen = xar_t12_len_ident(xar_t12_prim_vec_len_sym(args, stbl, eff_tp), kw)
        if (al_len(slen) > 0):
            return (xar_kt_prim_vec_type(hn) + xar_t12_len_cmt_s(slen))
        elif (vlen < 0):
            return xar_kt_prim_vec_type(hn)
        else:
            return (xar_kt_prim_vec_type(hn) + xar_len_cmt(vlen))
    elif al_equal(hn, "map"):
        kt = (xar_kt_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "Any?")
        vt = (
            xar_kt_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
            if (pairp(args) and pairp(tail(args)))
            else "Any?"
        )
        return ("Map<" + kt + ", " + vt + ">")
    elif al_equal(hn, "pair"):
        at = (xar_kt_render_type_tp(head(args), kw, env, stbl, tpset) if pairp(args) else "Any?")
        bt = (
            xar_kt_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
            if (pairp(args) and pairp(tail(args)))
            else "Any?"
        )
        return ("Pair<" + at + ", " + bt + ">")
    elif (al_equal(hn, "tuple") or al_equal(hn, "values")):
        return xar_kt_render_tuple_type(xar_kt_render_type_list(args, kw, env, stbl, tpset, None))
    elif al_truthy(xar_str_eq2(hn, "fn", "function")):
        ps = (
            xar_kt_render_type_list(head(args), kw, env, stbl, tpset, None)
            if (pairp(args) and al_truthy(xar_proper_list_p(head(args))))
            else None
        )
        rt = (
            xar_kt_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
            if (pairp(args) and pairp(tail(args)))
            else "Any?"
        )
        return ("(" + string_join(ps, ", ") + ") -> " + rt)
    elif al_equal(hn, "or"):
        sn = xar_t12_sym_union_names(xar_flatten_or_args(args))
        if (not (sn is None)):
            return ("String" + xar_sk_sym_cmt(sn))
        else:
            ts = xar_dedup_strs(
                xar_strip_blk_cmts_list(
                    xar_kt_render_type_list(xar_flatten_or_args(args), kw, env, stbl, tpset, None),
                    None
                )
            )
            if (ts is None):
                return "Any?"
            elif (tail(ts) is None):
                return head(ts)
            else:
                return ("Any? /* " + xar_sk_sanitize_blk_cmt(string_join(ts, " | ")) + " */")
    elif al_equal(hn, "struct"):
        if (pairp(args) and (tail(args) is None)):
            return xar_kt_render_type_tp(head(args), kw, env, stbl, tpset)
        else:
            return "Any?"
    elif al_truthy(xar_str_eq2(hn, "pid", "future")):
        if pairp(args):
            inner = xar_sk_sanitize_blk_cmt(xar_strip_blk_cmts(xar_kt_render_type_tp(head(args), kw, env, stbl, tpset)))
            return ("Any? /* " + hn + "<" + inner + "> */")
        else:
            return ("Any? /* " + hn + " */")
    else:
        cname = xar_kt_lookup_pascal(str(head(ty)), env, stbl, kw)
        ts = xar_kt_render_type_list(args, kw, env, stbl, eff_tp, None)
        if (ts is None):
            return cname
        else:
            return (cname + "<" + string_join(ts, ", ") + ">")

# Translate any Alien gradual type expression into Kotlin type syntax, preserving Wave-T12/T15 refinements, singletons, records, and projections.
def xar_kt_render_type_tp(ty0, kw, env, stbl, tpset) -> str:
    ty = xar_canon_or_nil_ty(ty0)
    eff_tp = xar_eff_tpset(tpset, stbl)
    if al_truthy(xar_t15_record_p(ty)):
        return xar_t15_render_record(ty, "kotlin", kw, env, stbl, eff_tp)
    elif al_truthy(xar_t18b_dyn_type_p(ty)):
        return xar_t18b_render_dyn_type(ty, "kotlin", kw, env, stbl, eff_tp)
    elif al_truthy(xar_t15_projection_trait(ty, stbl)):
        return xar_t15_kt_render_projection(ty, kw, env, stbl, eff_tp)
    elif al_truthy(xar_t12_sym_lit_p(ty)):
        return ("String" + xar_sk_sym_cmt([xar_t12_sym_lit_name(ty)]))
    elif al_truthy(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env))):
        return (xar_kt_render_type_tp(xar_t12_refine_base(ty), kw, env, stbl, tpset) + " /* " + xar_sk_sanitize_blk_cmt(xar_t12_refine_note(ty)) + " */")
    elif symbolp(ty):
        return xar_kt_render_atom_type(ty, kw, env, stbl, eff_tp)
    elif (pairp(ty) and symbolp(head(ty))):
        return xar_kt_render_compound_type(ty, kw, env, stbl, tpset, eff_tp)
    else:
        return "Any?"

# Translate an Alien type expression into Kotlin without active generic type parameters.
def xar_kt_render_type(ty, kw, env, stbl) -> str:
    return xar_kt_render_type_tp(ty, kw, env, stbl, None)

# Render a Kotlin 64-bit `Long` literal (`123L`), using `BigInteger("...")` when outside signed 64-bit range.
def xar_kt_int_lit(q) -> str:
    if ((q > 9223372036854775807) or (q < -9223372036854775808)):
        return ("java.math.BigInteger(\"" + str(q) + "\")")
    else:
        return (str(q) + "L")

# Render a Kotlin floating-point literal, mapping NaN and +/-Inf to standard Kotlin `Double` constants.
def xar_kt_f64_lit(x) -> str:
    t0 = str(x)
    if (not al_num_eq(x, x)):
        return "Double.NaN"
    elif al_equal(t0, "inf"):
        return "Double.POSITIVE_INFINITY"
    elif al_equal(t0, "-inf"):
        return "Double.NEGATIVE_INFINITY"
    else:
        return t0

# Fold reversed element expressions into nested Kotlin `Pair(...)` calls for dotted quoted lists.
# local
def xar_kt_fold_cons(ritems, tail_str) -> str:
    if (ritems is None):
        return tail_str
    else:
        return xar_kt_fold_cons(tail(ritems), ("Pair(" + head(ritems) + ", " + tail_str + ")"))

# Render a quoted list as a Kotlin `listOf(...)` / `emptyList()` call, falling back to nested `Pair` on dotted tails.
# local
def xar_kt_render_quote_list(xs, acc) -> str:
    if (xs is None):
        if (acc is None):
            return "emptyList()"
        else:
            return xar_fmt_delim_packed("listOf(", ")", reverse(acc), "    ", None, 96)
    elif (pairp(xs) and (not (symbolp(head(xs)) and al_eq(head(xs), sym("__xa_vec_lit"))))):
        return xar_kt_render_quote_list(tail(xs), cons(xar_kt_render_quote(head(xs)), acc))
    else:
        return xar_kt_fold_cons(acc, xar_kt_render_quote(xs))

# Render quoted Alien data into idiomatic Kotlin literals (`null`, `true`, numbers, strings, `listOf`).
def xar_kt_render_quote(q) -> str:
    if (q is None):
        return "null"
    elif al_eq(q, True):
        return "true"
    elif numberp(q):
        return xar_kt_int_lit(q)
    elif f64p(q):
        return xar_kt_f64_lit(q)
    elif stringp(q):
        return xar_kt_escape_str(q)
    elif symbolp(q):
        return xar_kt_escape_str(str(q))
    elif vecp(q):
        return xar_kt_render_quote_list(xar_vec_to_list(q), None)
    elif pairp(q):
        if (symbolp(head(q)) and al_eq(head(q), sym("__xa_vec_lit"))):
            return xar_kt_render_quote_list(tail(q), None)
        else:
            return xar_kt_render_quote_list(q, None)
    else:
        return xar_kt_escape_str(format_sexp(q))

# Parenthesize a Kotlin receiver expression when spaces or a leading unary minus could change precedence.
def xar_kt_wrap_recv(s: str) -> str:
    n = al_len(s)
    if al_num_eq(n, 0):
        return "null"
    else:
        c0 = al_at(s, 0)
        if (al_num_eq(c0, 45) or
            (al_truthy(xar_str_contains_p(s, " ")) and (not al_truthy(xar_balanced_wrap_p(s, 40, 41))))):
            return ("(" + s + ")")
        else:
            return s

# Render a list of expressions into Kotlin expression strings.
def xar_kt_render_expr_list(xs, env, stbl, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(xs):
        return xar_kt_render_expr_list(tail(xs), env, stbl, cons(xar_kt_render_expr(head(xs), env, stbl), acc))
    else:
        return reverse(cons(xar_kt_render_expr(xs, env, stbl), acc))

# Render each operand of a Kotlin boolean condition chain.
# local
def xar_kt_render_cond_list(xs, env, stbl, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xar_kt_render_cond_list(tail(xs), env, stbl, cons(xar_kt_render_cond(head(xs), env, stbl), acc))

# Check whether an expression statically produces a Kotlin `Boolean` (so conditions avoid bogus `!= null`).
def xar_kt_bool_expr_p(expr, env, stbl) -> bool:
    if al_truthy(xar_static_bool_p(expr, env)):
        return True
    elif symbolp(expr):
        return (
            (
                lambda bm:
                    (al_bool((not (bm is None))) and al_bool((xar_kt_env_lookup(str(expr), env, stbl) in bm)))
            )(stbl.get("__kt_lbools"))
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
            return (xar_kt_bool_expr_p(xar_list_last(args), env, stbl) if pairp(args) else None)
        elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
            pairp(args) and
            pairp(tail(args))):
            return xar_kt_bool_expr_p(xar_list_last(tail(args)), env, stbl)
        elif (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) and
            pairp(args) and
            pairp(tail(args)) and
            pairp(tail(tail(args)))):
            return xar_kt_bool_expr_p(xar_list_last(tail(tail(args))), env, stbl)
        elif (al_equal(hn, "if") and (xar_proper_list_len(args) >= 3)):
            return (
                xar_kt_bool_expr_p(head(tail(tail(args))), env, stbl)
                if al_truthy(xar_kt_bool_expr_p(head(tail(args)), env, stbl))
                else None
            )
        elif (al_num_eq(xar_proper_list_len(args), 1) and
            (not (xar_kt_prescan_lookup("__kt_preds", hn, env, stbl) is None))):
            return True
        elif (not (xar_kt_prescan_lookup("__kt_bfns", hn, env, stbl) is None)):
            return True
        else:
            return None
    else:
        return None

# Check whether a rendered Kotlin type spelling represents a `String` (including refined or nullable strings).
def xar_kt_is_string_ty_p(ty: str) -> bool:
    return (
        True
        if al_equal(ty, "String")
        else (
            al_or(string_eq_at(ty, 0, "String "), lambda: string_eq_at(ty, 0, "String?"))
            if (al_len(ty) >= 7)
            else None
        )
    )

# Check whether a built-in Alien operation always returns a `String` in Kotlin.
# local
def xar_kt_str_builtin_p(hn: str) -> bool:
    return (
        al_equal(hn, "cat") or
        (
            al_equal(hn, "string-append") or
            (
                al_equal(hn, "str-cat") or
                (
                    al_equal(hn, "str") or
                    (
                        al_equal(hn, "sub") or
                        (
                            al_equal(hn, "substring") or
                            (
                                al_equal(hn, "slice") or
                                (
                                    al_equal(hn, "string-downcase") or
                                    (
                                        al_equal(hn, "string-upcase") or
                                        (
                                            al_equal(hn, "int->str") or
                                            (
                                                al_equal(hn, "f64->str") or
                                                (
                                                    al_equal(hn, "sym->str") or
                                                    (
                                                        al_equal(hn, "number-to-string") or
                                                        (
                                                            al_equal(hn, "string-join") or
                                                            (
                                                                al_equal(hn, "bytes-concat") or
                                                                (
                                                                    al_equal(hn, "string-trim") or
                                                                    (
                                                                        al_equal(hn, "string-replace") or
                                                                        (
                                                                            al_equal(hn, "format-sexp") or
                                                                            (al_equal(hn, "char->str") or (al_equal(hn, "read-file") or al_equal(hn, "read-line")))
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Check whether an expression statically produces a Kotlin `String` (so `len` emits `.length` instead of `.size`).
def xar_kt_str_expr_p(expr, env, stbl) -> bool:
    if stringp(expr):
        return True
    elif symbolp(expr):
        return (
            (
                lambda sm:
                    (al_bool((not (sm is None))) and al_bool((xar_kt_env_lookup(str(expr), env, stbl) in sm)))
            )(stbl.get("__kt_lstrs"))
            if (not (stbl is None))
            else None
        )
    elif (pairp(expr) and symbolp(head(expr))):
        hn = str(head(expr))
        args = tail(expr)
        if (al_equal(hn, "__xar_t15_call") and pairp(args)):
            return xar_kt_alien_str_ty_p(nth(5, head(args)))
        elif ((al_equal(hn, "get") or
                al_equal(hn, "map-get") or
                al_equal(hn, "get-or") or
                al_equal(hn, "map-get-or")) and
            pairp(args) and
            pairp(tail(args))):
            fld = xar_t15_sk_record_field_for(head(args), head(tail(args)), env, stbl)
            return (xar_kt_alien_str_ty_p(xar_t15_record_field_type(fld)) if (not (fld is None)) else None)
        elif ((xar_env_rmap(env).get(hn) is None) and al_truthy(xar_kt_str_builtin_p(hn))):
            return True
        elif (al_equal(hn, "quote") and pairp(args)):
            return (stringp(head(args)) or symbolp(head(args)))
        elif (al_equal(hn, "progn") or al_equal(hn, "with-arena")):
            return (xar_kt_str_expr_p(xar_list_last(args), env, stbl) if pairp(args) else None)
        elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
            pairp(args) and
            pairp(tail(args))):
            return xar_kt_str_expr_p(xar_list_last(tail(args)), env, stbl)
        elif (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) and
            pairp(args) and
            pairp(tail(args)) and
            pairp(tail(tail(args)))):
            return xar_kt_str_expr_p(xar_list_last(tail(tail(args))), env, stbl)
        elif (al_equal(hn, "if") and (xar_proper_list_len(args) >= 3)):
            return (
                xar_kt_str_expr_p(head(tail(tail(args))), env, stbl)
                if al_truthy(xar_kt_str_expr_p(head(tail(args)), env, stbl))
                else None
            )
        elif (al_num_eq(xar_proper_list_len(args), 1) and
            (not (xar_kt_prescan_lookup("__kt_saccs", hn, env, stbl) is None))):
            return True
        elif (not (xar_kt_prescan_lookup("__kt_sfns", hn, env, stbl) is None)):
            return True
        else:
            return None
    else:
        return None

# Render an expression in Kotlin boolean context using native `!`, `&&`, `||`, and `!= null` only for non-booleans.
def xar_kt_render_cond(expr, env, stbl) -> str:
    hn = (str(head(expr)) if (pairp(expr) and symbolp(head(expr))) else "")
    local = al_bool((not (xar_env_rmap(env).get(hn) is None)))
    args = (tail(expr) if pairp(expr) else None)
    n = xar_proper_list_len(args)
    if al_truthy(xar_t18_predicate_p(expr)):
        return xar_t18_expr(expr, env, stbl, "kotlin")
    elif ((not al_truthy(local)) and al_equal(hn, "not") and al_num_eq(n, 1)):
        inner = head(args)
        if (pairp(inner) and
            symbolp(head(inner)) and
            al_equal(str(head(inner)), "null") and
            al_num_eq(xar_proper_list_len(tail(inner)), 1) and
            (xar_env_rmap(env).get("null") is None)):
            return (xar_kt_wrap_recv(xar_kt_render_expr(head(tail(inner)), env, stbl)) + " != null")
        else:
            return ("!" + xar_kt_wrap_recv(xar_kt_render_cond(inner, env, stbl)))
    elif ((not al_truthy(local)) and al_truthy(xar_str_eq2(hn, "and", "or")) and (n >= 2)):
        return xar_fmt_bin_chain(
            xar_kt_render_cond_list(args, env, stbl, None),
            ("&&" if al_equal(hn, "and") else "||"),
            "    ",
            96
        )
    else:
        s = xar_kt_render_expr(expr, env, stbl)
        if al_truthy(xar_kt_bool_expr_p(expr, env, stbl)):
            return s
        else:
            return (xar_kt_wrap_recv(s) + " != null")

# Map Alien arithmetic, bitwise, and comparison primitives to Kotlin infix operator tokens.
# local
def xar_kt_infix_op(hn: str):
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
        return "and"
    elif al_equal(hn, "fxor"):
        return "or"
    elif al_equal(hn, "fxxor"):
        return "xor"
    elif al_equal(hn, "fxshl"):
        return "shl"
    elif al_equal(hn, "fxshr"):
        return "shr"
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

# Check whether a Kotlin infix operator is a comparison requiring chained `&&` for 3+ operands.
# local
def xar_kt_cmp_op_p(op: str) -> bool:
    return (
        al_equal(op, "<") or
        (al_equal(op, "<=") or (al_equal(op, ">") or (al_equal(op, ">=") or al_equal(op, "=="))))
    )

# Expand variadic comparisons into pairwise Kotlin `&&` conjunctions.
# local
def xar_kt_render_cmp_chain(op: str, vals, acc) -> str:
    if ((vals is None) or (tail(vals) is None)):
        return string_join(reverse(acc), " && ")
    else:
        return xar_kt_render_cmp_chain(op, tail(vals), cons((head(vals) + " " + op + " " + head(tail(vals))), acc))

# Render an infix operand in Kotlin, parenthesizing nested binary or inline conditional subexpressions.
# local
def xar_kt_render_infix_arg(arg, env, stbl) -> str:
    s = xar_kt_render_expr(arg, env, stbl)
    if (pairp(arg) and
        symbolp(head(arg)) and
        (not ((al_len(s) >= 5) and al_truthy(string_eq_at(s, 0, "run {")))) and
        al_truthy((
            lambda h:
                (
                    True
                    if (not (xar_kt_infix_op(h) is None))
                    else al_or(xar_str_eq2(h, "and", "or"), lambda: (al_equal(h, "if") or al_equal(h, "null")))
                )
        )(str(head(arg))))):
        return ("(" + s + ")")
    else:
        return s

# Render a list of infix operands in Kotlin with precedence-safe parenthesization.
# local
def xar_kt_render_infix_args(xs, env, stbl, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xar_kt_render_infix_args(tail(xs), env, stbl, cons(xar_kt_render_infix_arg(head(xs), env, stbl), acc))

# Render an Alien infix call in Kotlin, handling 0-ary identities, unary negation, and comparison chains.
# local
def xar_kt_render_infix(hn: str, args, env, stbl) -> str:
    op = xar_kt_infix_op(hn)
    n = xar_proper_list_len(args)
    if al_num_eq(n, 0):
        if (al_equal(hn, "+") or al_equal(hn, "fx+") or al_equal(hn, "f64+")):
            return "0L"
        elif (al_equal(hn, "*") or al_equal(hn, "fx*") or al_equal(hn, "f64*")):
            return "1L"
        else:
            return (xar_kt_sanitize_ident(hn, xar_env_kw(env)) + "()")
    elif al_num_eq(n, 1):
        a0 = xar_kt_render_expr(head(args), env, stbl)
        if (al_equal(hn, "-") or al_equal(hn, "fx-") or al_equal(hn, "f64-")):
            return ("-" + xar_kt_wrap_recv(a0))
        elif (al_equal(hn, "+") or
            al_equal(hn, "fx+") or
            al_equal(hn, "f64+") or
            al_equal(hn, "*") or
            al_equal(hn, "fx*") or
            al_equal(hn, "f64*")):
            return a0
        else:
            return (xar_kt_sanitize_ident(hn, xar_env_kw(env)) + "(" + a0 + ")")
    elif (al_truthy(xar_kt_cmp_op_p(op)) and (n >= 3)):
        return xar_kt_render_cmp_chain(op, xar_kt_render_infix_args(args, env, stbl, None), None)
    else:
        vals = xar_kt_render_infix_args(args, env, stbl, None)
        return string_join(vals, (" " + op + " "))

# Pair alternating key/value expressions into Kotlin `k to v` map entries.
# local
def xar_kt_map_pairs(vals, acc):
    if (vals is None):
        return reverse(acc)
    else:
        k = head(vals)
        v = al_list_head_or(tail(vals), "null")
        rem = (tail(tail(vals)) if pairp(tail(vals)) else None)
        return xar_kt_map_pairs(rem, cons((k + " to " + v), acc))

# Render `(map k1 v1 ...)` as Kotlin `emptyMap()` or `mapOf(k1 to v1, ...)`.
# local
def xar_kt_render_map_expr(args, env, stbl) -> str:
    if (args is None):
        return "emptyMap()"
    else:
        return xar_fmt_delim(
            "mapOf(",
            ")",
            xar_kt_map_pairs(xar_kt_render_expr_list(args, env, stbl, None), None),
            "    ",
            None,
            96
        )

# Look up a prescanned Kotlin helper table entry using both module-resolved and bare lowercase keys.
def xar_kt_prescan_lookup(tbl: str, hn: str, env, stbl):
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

# Qualify a prescanned Kotlin type name with its `object` namespace when referenced from outside that module.
def xar_kt_qual_type(owner_mod: Any, tname: str, env, kw) -> str:
    cm = xar_env_curmod(env)
    if ((owner_mod is None) or ((not (cm is None)) and al_equal(cm, owner_mod))):
        return tname
    else:
        return (xar_kt_mod_ns(owner_mod, kw) + "." + tname)

# Try rendering a prescanned struct constructor, property accessor, `.copy(...)` updater, predicate, or ADT constructor in Kotlin.
# local
def xar_kt_try_struct_or_adt_call(hn: str, args, n: int, env, stbl):
    kw = xar_env_kw(env)
    ctor = xar_kt_prescan_lookup("__kt_ctors", hn, env, stbl)
    acc = (
        xar_kt_prescan_lookup("__kt_accs", hn, env, stbl)
        if ((ctor is None) and al_num_eq(n, 1))
        else None
    )
    upd = (
        xar_kt_prescan_lookup("__kt_upds", hn, env, stbl)
        if ((ctor is None) and (acc is None) and al_num_eq(n, 2))
        else None
    )
    pred = (
        xar_kt_prescan_lookup("__kt_preds", hn, env, stbl)
        if ((ctor is None) and (acc is None) and (upd is None) and al_num_eq(n, 1))
        else None
    )
    vinfo = (
        xar_kt_prescan_lookup("__kt_adts", hn, env, stbl)
        if ((ctor is None) and (acc is None) and (upd is None) and (pred is None))
        else None
    )
    if (not (ctor is None)):
        sname = xar_kt_qual_type(al_at(ctor, 0), al_at(ctor, 1), env, kw)
        vals = xar_kt_render_expr_list(args, env, stbl, None)
        return (sname + "(" + string_join(vals, ", ") + ")")
    elif (not (acc is None)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + "." + acc)
    elif (not (upd is None)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + ".copy(" + upd + " = " + xar_kt_render_expr(head(tail(args)), env, stbl) + ")")
    elif (not (pred is None)):
        return ("(" + xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + " is " + xar_kt_qual_type(al_at(pred, 0), al_at(pred, 1), env, kw) + ")")
    elif (not (vinfo is None)):
        owner = xar_kt_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw)
        vcls = al_at(vinfo, 2)
        is_obj = al_at(vinfo, 4)
        vals = xar_kt_render_expr_list(args, env, stbl, None)
        if ((vals is None) and al_truthy(is_obj)):
            return (owner + "." + vcls)
        else:
            return (owner + "." + vcls + "(" + string_join(vals, ", ") + ")")
    else:
        return None

# Wrap a statement-oriented Alien form in a Kotlin `run { ... }` expression block.
def xar_kt_render_iife(expr, env, stbl) -> str:
    bstr = xar_kt_render_stmts([expr], "expr", 1, env, stbl, None)
    return ("run {\n" + bstr + "}")

# Format Kotlin lambda parameters (`x: Long, y: String` or bare `x, y` when untyped).
# local
def xar_kt_fmt_lambda_params(pnames, ptypes, acc) -> str:
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(pnames)
        ty = head(ptypes)
        entry = (nm if al_equal(ty, "Any?") else (nm + ": " + ty))
        return xar_kt_fmt_lambda_params(tail(pnames), tail(ptypes), cons(entry, acc))

# Render a Kotlin lambda expression `{ x -> ... }`, keeping simple 1-expression lambdas inline.
# local
def xar_kt_render_lambda_expr(params, rest, env, stbl) -> str:
    _has_ret, _raw_ret, body = xar_split_defun_body(rest)
    pnames, ptypes, _hr, _preqs, _uniqs, env2 = xar_kt_bind_params(params, None, env, stbl)
    stbl2 = xar_kt_record_param_types(pnames, ptypes, stbl)
    pstr = xar_kt_fmt_lambda_params(pnames, ptypes, None)
    hdr = ("" if (pnames is None) else (pstr + " ->"))
    b1 = ([None] if (body is None) else body)
    if ((tail(b1) is None) and (not al_truthy(xar_go_compound_form_p(head(b1))))):
        es = xar_kt_render_expr(head(b1), env2, stbl2)
        if ((string_find(es, "\n", 0) < 0) and (al_wrap((al_len(hdr) + al_len(es))) <= 84)):
            if al_num_eq(al_len(hdr), 0):
                return ("{ " + es + " }")
            else:
                return ("{ " + hdr + " " + es + " }")
        else:
            return ("{" + ("" if al_num_eq(al_len(hdr), 0) else (" " + hdr)) + "\n" + xar_kt_render_stmts(b1, "expr", 1, env2, stbl2, None) + "}")
    else:
        return ("{" + ("" if al_num_eq(al_len(hdr), 0) else (" " + hdr)) + "\n" + xar_kt_render_stmts(b1, "expr", 1, env2, stbl2, None) + "}")

# Render a Kotlin multi-value constructor (`Pair`, `Triple`, or `listOf`).
def xar_kt_render_values_expr(vals) -> str:
    n = xar_proper_list_len(vals)
    if al_num_eq(n, 0):
        return "Unit"
    elif al_num_eq(n, 1):
        return head(vals)
    elif al_num_eq(n, 2):
        return ("Pair(" + head(vals) + ", " + head(tail(vals)) + ")")
    elif al_num_eq(n, 3):
        return ("Triple(" + head(vals) + ", " + head(tail(vals)) + ", " + nth(2, vals) + ")")
    else:
        return xar_fmt_delim_packed("listOf(", ")", vals, "    ", None, 96)

# Render a Kotlin array/list index expression as `Int` (`0` for literals, `idx.toInt()` for expressions).
# local
def xar_kt_render_idx_expr(e, env, stbl) -> str:
    if (numberp(e) and (e >= -2147483648) and (e <= 2147483647)):
        return str(e)
    else:
        return (xar_kt_wrap_recv(xar_kt_render_expr(e, env, stbl)) + ".toInt()")

# Render a typed-vector or generic `vec-make` call as an idiomatic Kotlin array/list constructor.
# local
def xar_kt_render_vec_make(hn: str, cnt, fill, env, stbl) -> str:
    nstr = xar_kt_render_idx_expr(cnt, env, stbl)
    if al_equal(hn, "i64-vec-make"):
        return ("LongArray(" + nstr + ") { " + xar_kt_render_expr(fill, env, stbl) + " }")
    elif al_equal(hn, "f64-vec-make"):
        return ("DoubleArray(" + nstr + ") { " + xar_kt_render_expr(fill, env, stbl) + " }")
    elif al_equal(hn, "i32-vec-make"):
        return ("IntArray(" + nstr + ") { " + xar_kt_render_idx_expr(fill, env, stbl) + " }")
    elif al_equal(hn, "f32-vec-make"):
        return ("FloatArray(" + nstr + ") { " + xar_kt_wrap_recv(xar_kt_render_expr(fill, env, stbl)) + ".toFloat() }")
    elif al_equal(hn, "u8-vec-make"):
        return ("ByteArray(" + nstr + ") { " + xar_kt_wrap_recv(xar_kt_render_expr(fill, env, stbl)) + ".toByte() }")
    else:
        return ("List(" + nstr + ") { " + xar_kt_render_expr(fill, env, stbl) + " }")

# Render a quasiquoted list into a Kotlin `listOf(...)` or `Pair` chain while threading quasiquote depth.
# local
def xar_kt_render_qq_list(xs, env, stbl, depth: int, acc) -> str:
    if (xs is None):
        if (acc is None):
            return "emptyList()"
        else:
            return xar_fmt_delim_packed("listOf(", ")", reverse(acc), "    ", None, 96)
    elif pairp(xs):
        return xar_kt_render_qq_list(tail(xs), env, stbl, depth, cons(xar_kt_render_qq(head(xs), env, stbl, depth), acc))
    else:
        return xar_kt_fold_cons(acc, xar_kt_render_qq(xs, env, stbl, depth))

# Render a quasiquoted template into Kotlin data expressions, evaluating `,x` / `,@x` only at depth 1.
def xar_kt_render_qq(q, env, stbl, depth: int) -> str:
    if (q is None):
        return "null"
    elif al_eq(q, True):
        return "true"
    elif numberp(q):
        return xar_kt_int_lit(q)
    elif f64p(q):
        return xar_kt_f64_lit(q)
    elif stringp(q):
        return xar_kt_escape_str(q)
    elif symbolp(q):
        return xar_kt_escape_str(str(q))
    elif vecp(q):
        return xar_kt_render_qq_list(xar_vec_to_list(q), env, stbl, depth, None)
    elif pairp(q):
        if (symbolp(head(q)) and al_eq(head(q), sym("unquote")) and pairp(tail(q))):
            if al_num_eq(depth, 1):
                return xar_kt_render_expr(head(tail(q)), env, stbl)
            else:
                return ("listOf(\"unquote\", " + xar_kt_render_qq(head(tail(q)), env, stbl, al_wrap((depth - 1))) + ")")
        elif (symbolp(head(q)) and al_eq(head(q), sym("unquote-splicing")) and pairp(tail(q))):
            if al_num_eq(depth, 1):
                return ("alUnquoteSplice(" + xar_kt_render_expr(head(tail(q)), env, stbl) + ")")
            else:
                return ("listOf(\"unquote-splicing\", " + xar_kt_render_qq(head(tail(q)), env, stbl, al_wrap((depth - 1))) + ")")
        elif (symbolp(head(q)) and al_eq(head(q), sym("quasiquote")) and pairp(tail(q))):
            return ("listOf(\"quasiquote\", " + xar_kt_render_qq(head(tail(q)), env, stbl, al_wrap((depth + 1))) + ")")
        elif (symbolp(head(q)) and al_eq(head(q), sym("__xa_vec_lit"))):
            return xar_kt_render_qq_list(tail(q), env, stbl, depth, None)
        else:
            return xar_kt_render_qq_list(q, env, stbl, depth, None)
    else:
        return xar_kt_escape_str(format_sexp(q))

# Render Kotlin collection, string, and conversion builtin expressions, returning nil if unhandled.
# local
def xar_kt_render_std_builtin(hn: str, args, n: int, env, stbl):
    if al_truthy(xar_str_eq2(hn, "and", "or")):
        if (not pairp(args)):
            if al_equal(hn, "and"):
                return "true"
            else:
                return "false"
        elif (al_num_eq(n, 1) or (not pairp(tail(args)))):
            return xar_kt_render_expr(head(args), env, stbl)
        else:
            return xar_fmt_bin_chain(
                xar_kt_render_cond_list(args, env, stbl, None),
                ("&&" if al_equal(hn, "and") else "||"),
                "    ",
                96
            )
    elif (al_equal(hn, "not") and al_num_eq(n, 1)):
        return xar_kt_render_cond(cons(sym("not"), args), env, stbl)
    elif (al_equal(hn, "null") and al_num_eq(n, 1)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + " == null")
    elif (al_equal(hn, "string-append") or al_equal(hn, "cat") or al_equal(hn, "str-cat")):
        if (not pairp(args)):
            return "\"\""
        elif (not pairp(tail(args))):
            return xar_kt_render_expr(head(args), env, stbl)
        else:
            return string_join(xar_kt_render_infix_args(args, env, stbl, None), " + ")
    elif ((al_equal(hn, "str") or al_equal(hn, "int->str") or al_equal(hn, "number-to-string")) and
        al_num_eq(n, 1)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + ".toString()")
    elif (al_equal(hn, "string-to-number") and al_num_eq(n, 1)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + ".toLong()")
    elif (al_equal(hn, "int") and al_num_eq(n, 1)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + ".toLong()")
    elif (al_equal(hn, "f64") and al_num_eq(n, 1)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + ".toDouble()")
    elif (al_equal(hn, "f64-floor") and al_num_eq(n, 1)):
        return ("kotlin.math.floor(" + xar_kt_render_expr(head(args), env, stbl) + ")")
    elif (al_equal(hn, "f64-ceil") and al_num_eq(n, 1)):
        return ("kotlin.math.ceil(" + xar_kt_render_expr(head(args), env, stbl) + ")")
    elif (al_equal(hn, "f64-trunc") and al_num_eq(n, 1)):
        return ("kotlin.math.truncate(" + xar_kt_render_expr(head(args), env, stbl) + ")")
    elif (al_equal(hn, "cons") and al_num_eq(n, 2)):
        return ("Pair(" + xar_kt_render_expr(head(args), env, stbl) + ", " + xar_kt_render_expr(head(tail(args)), env, stbl) + ")")
    elif (al_equal(hn, "car") and al_num_eq(n, 1)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + ".first")
    elif (al_equal(hn, "cdr") and al_num_eq(n, 1)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + ".second")
    elif ((al_equal(hn, "list") or al_equal(hn, "vec") or al_equal(hn, "__xa_vec_lit")) and
        al_num_eq(n, 0)):
        return "emptyList()"
    elif (al_equal(hn, "list") or al_equal(hn, "vec") or al_equal(hn, "__xa_vec_lit")):
        return xar_fmt_delim_packed(
            "listOf(",
            ")",
            xar_kt_render_expr_list(args, env, stbl, None),
            "    ",
            None,
            96
        )
    elif (al_equal(hn, "make-map") and al_num_eq(n, 0)):
        return "emptyMap()"
    elif al_equal(hn, "map"):
        return xar_kt_render_map_expr(args, env, stbl)
    elif ((al_equal(hn, "vec-make") or
            al_equal(hn, "i64-vec-make") or
            al_equal(hn, "f64-vec-make") or
            al_equal(hn, "i32-vec-make") or
            al_equal(hn, "f32-vec-make") or
            al_equal(hn, "u8-vec-make")) and
        al_num_eq(n, 2)):
        return xar_kt_render_vec_make(hn, head(args), head(tail(args)), env, stbl)
    elif ((al_equal(hn, "vec-ref") or
            al_equal(hn, "at") or
            al_equal(hn, "i64-vec-ref") or
            al_equal(hn, "f64-vec-ref") or
            al_equal(hn, "i32-vec-ref") or
            al_equal(hn, "f32-vec-ref") or
            al_equal(hn, "u8-vec-ref")) and
        al_num_eq(n, 2)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + "[" + xar_kt_render_idx_expr(head(tail(args)), env, stbl) + "]")
    elif ((al_equal(hn, "map-get") or al_equal(hn, "get")) and al_num_eq(n, 2)):
        return al_or(
            xar_t15_kt_record_get(head(args), head(tail(args)), env, stbl),
            lambda: (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + "[" + xar_kt_render_expr(head(tail(args)), env, stbl) + "]")
        )
    elif ((al_equal(hn, "map-get-or") or al_equal(hn, "get-or")) and al_num_eq(n, 3)):
        return al_or(
            xar_t15_kt_record_get_or(head(args), head(tail(args)), head(tail(tail(args))), env, stbl),
            lambda: (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + ".getOrDefault(" + xar_kt_render_expr(head(tail(args)), env, stbl) + ", " + xar_kt_render_expr(head(tail(tail(args))), env, stbl) + ")")
        )
    elif (al_truthy(xar_str_eq2(hn, "has", "map-has")) and al_num_eq(n, 2)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + ".containsKey(" + xar_kt_render_expr(head(tail(args)), env, stbl) + ")")
    elif (al_truthy(xar_str_eq2(hn, "put", "map-put")) and al_num_eq(n, 3)):
        return ("(" + xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + " + (" + xar_kt_render_expr(head(tail(args)), env, stbl) + " to " + xar_kt_render_expr(head(tail(tail(args))), env, stbl) + "))")
    elif (al_truthy(xar_str_eq2(hn, "del", "map-del")) and al_num_eq(n, 2)):
        return ("(" + xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + " - " + xar_kt_render_expr(head(tail(args)), env, stbl) + ")")
    elif (al_equal(hn, "map-fold") and al_num_eq(n, 3)):
        fn_nm, e1 = xar_kt_env_alloc(sym("mf_fn"), env)
        init_nm, e2 = xar_kt_env_alloc(sym("mf_init"), e1)
        map_nm, e3 = xar_kt_env_alloc(sym("mf_map"), e2)
        acc_nm, e4 = xar_kt_env_alloc(sym("mf_acc"), e3)
        kv_nm, _e5 = xar_kt_env_alloc(sym("mf_kv"), e4)
        return ("run { val " + fn_nm + " = " + xar_kt_render_expr(head(args), env, stbl) + "; val " + init_nm + " = " + xar_kt_render_expr(head(tail(args)), env, stbl) + "; val " + map_nm + " = " + xar_kt_render_expr(head(tail(tail(args))), env, stbl) + "; " + map_nm + ".entries.fold(" + init_nm + ") { " + acc_nm + ", " + kv_nm + " -> " + fn_nm + "(" + acc_nm + ", " + kv_nm + ".key, " + kv_nm + ".value) } }")
    elif (al_equal(hn, "string-length") and al_num_eq(n, 1)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + ".length")
    elif (al_equal(hn, "len") and al_num_eq(n, 1)):
        a0 = head(args)
        return (xar_kt_wrap_recv(xar_kt_render_expr(a0, env, stbl)) + (".length" if al_truthy(xar_kt_str_expr_p(a0, env, stbl)) else ".size"))
    elif ((al_equal(hn, "vec-len") or
            al_equal(hn, "map-len") or
            al_equal(hn, "length") or
            al_equal(hn, "i64-vec-len") or
            al_equal(hn, "f64-vec-len") or
            al_equal(hn, "i32-vec-len") or
            al_equal(hn, "f32-vec-len") or
            al_equal(hn, "u8-vec-len")) and
        al_num_eq(n, 1)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + ".size")
    elif (al_equal(hn, "print") and al_num_eq(n, 1)):
        return ("println(" + xar_kt_render_expr(head(args), env, stbl) + ")")
    elif (al_equal(hn, "print") and (n > 1)):
        return ("println(listOf(" + string_join(xar_kt_render_expr_list(args, env, stbl, None), ", ") + ").joinToString(\" \"))")
    else:
        return None

# Dispatch symbol-headed call expressions to Kotlin special forms, builtins, struct/ADT ops, or user calls.
# local
def xar_kt_render_builtin_expr(expr, env, stbl) -> str:
    hd = head(expr)
    args = tail(expr)
    hn = str(hd)
    n = xar_proper_list_len(args)
    if al_equal(hn, "__xar_t15_call"):
        return xar_t15_kt_render_call(args, env, stbl)
    elif al_equal(hn, "__xar_t15_generic"):
        return xar_t15_kt_render_generic_call(args, env, stbl)
    elif al_equal(hn, "__xar_t18b_dyn_pack"):
        return xar_t18b_kt_dyn_pack(args, env, stbl)
    elif al_equal(hn, "__xar_t18b_dyn_call"):
        return xar_t18b_kt_dyn_call(args, env, stbl)
    elif al_equal(hn, "__xar_t21_vecop"):
        return xar_t21_render_kotlin(args, env, stbl)
    elif ((not al_truthy(xar_go_special_head_p(hn))) and (not (xar_env_rmap(env).get(hn) is None))):
        return xar_fmt_delim_packed(
            (xar_kt_env_lookup(hn, env, stbl) + "("),
            ")",
            xar_kt_render_expr_list(args, env, stbl, None),
            "    ",
            None,
            96
        )
    elif al_equal(hn, "quote"):
        if pairp(args):
            return xar_kt_render_quote(head(args))
        else:
            return "null"
    elif al_equal(hn, "quasiquote"):
        if pairp(args):
            return xar_kt_render_qq(head(args), env, stbl, 1)
        else:
            return "null"
    elif (al_equal(hn, "unquote") and al_num_eq(n, 1)):
        return xar_kt_render_expr(head(args), env, stbl)
    elif (al_equal(hn, "unquote-splicing") and al_num_eq(n, 1)):
        return ("alUnquoteSplice(" + xar_kt_render_expr(head(args), env, stbl) + ")")
    elif al_equal(hn, "catch-return"):
        return ("alCatchReturn {\n" + xar_kt_render_stmts(([None] if (args is None) else args), "expr", 1, env, stbl, None) + "}")
    elif al_equal(hn, "return-val"):
        return ("alReturnVal(" + ("null" if (args is None) else xar_kt_render_expr(head(args), env, stbl)) + ")")
    elif al_equal(hn, "->>"):
        return xar_kt_render_expr(xar_desugar_thread(args, env), env, stbl)
    elif al_truthy(xar_kt_infix_op(hn)):
        return xar_kt_render_infix(hn, args, env, stbl)
    elif (al_equal(hn, "if") and (n >= 2)):
        c = xar_kt_strip_outer_parens(xar_kt_render_cond(head(args), env, stbl))
        th = xar_kt_render_expr(head(tail(args)), env, stbl)
        el = (xar_kt_render_expr(head(tail(tail(args))), env, stbl) if (n >= 3) else "null")
        if (al_truthy(xar_str_contains_p(c, "\n")) or
            al_truthy(xar_str_contains_p(th, "\n")) or
            al_truthy(xar_str_contains_p(el, "\n"))):
            return xar_kt_render_iife(expr, env, stbl)
        else:
            return ("if (" + c + ") " + th + " else " + el)
    elif (al_equal(hn, "funcall") and (n >= 1)):
        return (xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)) + "(" + string_join(xar_kt_render_expr_list(tail(args), env, stbl, None), ", ") + ")")
    elif al_equal(hn, "values"):
        return xar_kt_render_values_expr(xar_kt_render_expr_list(args, env, stbl, None))
    elif al_equal(hn, "lambda"):
        if pairp(args):
            return xar_kt_render_lambda_expr(head(args), tail(args), env, stbl)
        else:
            return xar_kt_render_lambda_expr(None, None, env, stbl)
    elif al_equal(hn, "error"):
        vals = xar_kt_render_expr_list(args, env, stbl, None)
        return ("error(" + al_list_head_or(vals, "\"error\"") + ")")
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
        return xar_kt_render_iife(expr, env, stbl)
    else:
        std = xar_kt_render_std_builtin(hn, args, n, env, stbl)
        if (not (std is None)):
            return std
        elif al_truthy(xar_t21a_call_p(hn, env, stbl)):
            return xar_t21a_kt_call(hn, args, env, stbl)
        else:
            sa = xar_kt_try_struct_or_adt_call(hn, args, n, env, stbl)
            if (not (sa is None)):
                return sa
            else:
                return xar_fmt_delim_packed(
                    (xar_kt_env_lookup(hn, env, stbl) + "("),
                    ")",
                    xar_kt_render_expr_list(args, env, stbl, None),
                    "    ",
                    None,
                    96
                )

# Render any Alien expression in value position to an idiomatic Kotlin expression string.
def xar_kt_render_expr(expr, env, stbl) -> str:
    if al_truthy(xar_t18_marker_p(expr)):
        return xar_t18_expr(expr, env, stbl, "kotlin")
    elif (expr is None):
        return "null"
    elif (al_eq(expr, True) and (xar_env_rmap(env).get("t") is None)):
        return "true"
    elif numberp(expr):
        return xar_kt_int_lit(expr)
    elif f64p(expr):
        return xar_kt_f64_lit(expr)
    elif stringp(expr):
        return xar_kt_escape_str(expr)
    elif symbolp(expr):
        raw = str(expr)
        if (xar_env_rmap(env).get(raw) is None):
            vinfo = xar_kt_prescan_lookup("__kt_adts", raw, env, stbl)
            if ((not (vinfo is None)) and al_truthy(al_at(vinfo, 3))):
                owner = xar_kt_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, xar_env_kw(env))
                vcls = al_at(vinfo, 2)
                if al_truthy(al_at(vinfo, 4)):
                    return (owner + "." + vcls)
                else:
                    return (owner + "." + vcls + "()")
            else:
                return xar_kt_env_lookup(raw, env, stbl)
        else:
            return xar_kt_env_lookup(raw, env, stbl)
    elif vecp(expr):
        vals = xar_kt_render_expr_list(xar_vec_to_list(expr), env, stbl, None)
        if (vals is None):
            return "emptyList()"
        else:
            return xar_fmt_delim_packed("listOf(", ")", vals, "    ", None, 96)
    elif pairp(expr):
        if symbolp(head(expr)):
            return xar_kt_render_builtin_expr(expr, env, stbl)
        else:
            return xar_fmt_delim_packed(
                (xar_kt_wrap_recv(xar_kt_render_expr(head(expr), env, stbl)) + "("),
                ")",
                xar_kt_render_expr_list(tail(expr), env, stbl, None),
                "    ",
                None,
                96
            )
    else:
        return "null"

