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

# Erlang reserved keywords (OTP 27+, including maybe/else)
def xar_erl_kw() -> dict[Any, Any]:
    return xar_list_to_set(
        [
            "after",
            "and",
            "andalso",
            "band",
            "begin",
            "bnot",
            "bor",
            "bsl",
            "bsr",
            "bxor",
            "case",
            "catch",
            "cond",
            "div",
            "end",
            "fun",
            "if",
            "let",
            "not",
            "of",
            "or",
            "orelse",
            "receive",
            "rem",
            "try",
            "when",
            "xor",
            "maybe",
            "else"
        ]
    )

# Auto-imported Erlang BIFs that user-defined top-level functions must not shadow
def xar_erl_bifs():
    return xar_list_to_set(
        [
            "abs",
            "apply",
            "atom_to_binary",
            "atom_to_list",
            "binary_part",
            "binary_to_atom",
            "binary_to_existing_atom",
            "binary_to_float",
            "binary_to_integer",
            "binary_to_list",
            "binary_to_term",
            "bit_size",
            "bitstring_to_list",
            "byte_size",
            "ceil",
            "date",
            "demonitor",
            "element",
            "erase",
            "error",
            "exit",
            "float",
            "float_to_binary",
            "float_to_list",
            "floor",
            "garbage_collect",
            "get",
            "get_keys",
            "group_leader",
            "halt",
            "hd",
            "integer_to_binary",
            "integer_to_list",
            "iolist_size",
            "iolist_to_binary",
            "is_alive",
            "is_atom",
            "is_binary",
            "is_bitstring",
            "is_boolean",
            "is_float",
            "is_function",
            "is_integer",
            "is_list",
            "is_map",
            "is_map_key",
            "is_number",
            "is_pid",
            "is_port",
            "is_process_alive",
            "is_record",
            "is_reference",
            "is_tuple",
            "length",
            "link",
            "list_to_atom",
            "list_to_binary",
            "list_to_bitstring",
            "list_to_existing_atom",
            "list_to_float",
            "list_to_integer",
            "list_to_pid",
            "list_to_port",
            "list_to_ref",
            "list_to_tuple",
            "make_ref",
            "map_get",
            "map_size",
            "max",
            "min",
            "monitor",
            "monitor_node",
            "node",
            "nodes",
            "now",
            "open_port",
            "pid_to_list",
            "port_close",
            "port_command",
            "port_connect",
            "port_control",
            "pre_loaded",
            "process_flag",
            "process_info",
            "processes",
            "purge_module",
            "put",
            "register",
            "registered",
            "round",
            "self",
            "setelement",
            "size",
            "spawn",
            "spawn_link",
            "spawn_monitor",
            "spawn_opt",
            "split_binary",
            "statistics",
            "term_to_binary",
            "throw",
            "time",
            "tl",
            "trunc",
            "tuple_size",
            "tuple_to_list",
            "unlink",
            "unregister",
            "whereis"
        ]
    )

# Reserved helper names emitted by this renderer
def xar_erl_helper_names():
    return [
        "al_truthy",
        "al_assert",
        "al_div",
        "al_mod",
        "al_wrap",
        "al_equal",
        "al_eq",
        "al_vec",
        "al_at",
        "al_map_get_or",
        "al_map_fold",
        "al_vec_get_or",
        "al_list_head_or",
        "al_try_parse_lisp",
        "al_put",
        "al_len",
        "al_sub",
        "al_nth",
        "al_cons",
        "al_car",
        "al_cdr",
        "al_str",
        "al_int",
        "al_f64",
        "al_f64_trunc",
        "al_sym",
        "al_vec_sum",
        "al_apply",
        "al_future",
        "al_force",
        "al_try",
        "al_while",
        "al_pairp",
        "al_null",
        "al_vecp",
        "al_futurep",
        "al_toplevel"
    ]

# Check whether an ASCII byte is a lowercase letter `a`..`z` for Erlang atom/variable classification.
def xar_erl_is_lower(cc):
    return (al_bool((cc >= 97)) and al_bool((cc <= 122)))

# Check whether an ASCII byte is an uppercase letter `A`..`Z` for Erlang variable classification.
def xar_erl_is_upper(cc):
    return (al_bool((cc >= 65)) and al_bool((cc <= 90)))

# Check whether an ASCII byte is an ASCII digit `0`..`9`.
def xar_erl_is_digit(cc):
    return (al_bool((cc >= 48)) and al_bool((cc <= 57)))

# Lowercase an ASCII uppercase byte and return it as a 1-byte string for Erlang atom sanitization.
def xar_erl_low_cc(cc):
    if al_truthy(xar_erl_is_upper(cc)):
        return bytes_byte(al_wrap((cc + 32)))
    else:
        return bytes_byte(cc)

# Format a byte as an Erlang `\x{NN}` escape for control characters or non-UTF-8 raw bytes.
def xar_erl_hex_esc(cc):
    return ("\\x{" + xar_hex_nibble(((cc >> 4) & 15)) + xar_hex_nibble((cc & 15)) + "}")

# Valid Erlang string / single-quoted atom escaper (handles UTF-8 and raw bytes)
def xar_erl_escape_quoted_loop(s, i, n, qcc, seg, acc):
    if (i >= n):
        acc2 = xar_cge_flush(s, seg, i, acc)
        qstr = bytes_byte(qcc)
        return bytes_concat(cons(qstr, reverse(cons(qstr, acc2))))
    else:
        cc = al_at(s, i)
        if (al_num_eq(cc, qcc) or al_num_eq(cc, 92) or (cc < 32) or al_num_eq(cc, 127)):
            acc2 = xar_cge_flush(s, seg, i, acc)
            rep = ("\\n" if al_num_eq(cc, 10) else ("\\r" if al_num_eq(cc, 13) else ("\\t" if al_num_eq(cc, 9) else ("\\\\" if al_num_eq(cc, 92) else ("\\\"" if al_num_eq(cc, 34) else ("\\'" if al_num_eq(cc, 39) else xar_erl_hex_esc(cc)))))))
            return xar_erl_escape_quoted_loop(s, al_wrap((i + 1)), n, qcc, al_wrap((i + 1)), cons(rep, acc2))
        elif (cc >= 128):
            k = xar_utf8_seq_len(s, i, n)
            if (k > 0):
                return xar_erl_escape_quoted_loop(s, al_wrap((i + k)), n, qcc, seg, acc)
            else:
                return xar_erl_escape_quoted_loop(s, al_wrap((i + 1)), n, qcc, al_wrap((i + 1)), cons(xar_erl_hex_esc(cc), xar_cge_flush(s, seg, i, acc)))
        else:
            return xar_erl_escape_quoted_loop(s, al_wrap((i + 1)), n, qcc, seg, acc)

# Wrap a byte string as a double-quoted Erlang string literal with lossless UTF-8 and raw-byte escaping.
def xar_erl_escape_str(s):
    return xar_erl_escape_quoted_loop(s, 0, al_len(s), 34, 0, None)

# Wrap a raw symbol string as a single-quoted Erlang atom literal with lossless escaping.
def xar_erl_escape_atom_q(s):
    return xar_erl_escape_quoted_loop(s, 0, al_len(s), 39, 0, None)

# Check if raw string is a valid bare unquoted Erlang atom
def xar_erl_bare_atom_chars_p(s, i, n):
    if (i >= n):
        return True
    else:
        cc = al_at(s, i)
        if (al_truthy(xar_erl_is_lower(cc)) or al_truthy(xar_erl_is_digit(cc)) or al_num_eq(cc, 95)):
            return xar_erl_bare_atom_chars_p(s, al_wrap((i + 1)), n)
        else:
            return None

# Check whether a raw string is a valid unquoted Erlang atom that does not collide with Erlang keywords.
def xar_erl_bare_atom_p(s, kw):
    n = al_len(s)
    return (
        (
            (al_bool((not (s in kw))) if al_truthy(xar_erl_bare_atom_chars_p(s, 1, n)) else None)
            if al_truthy(xar_erl_is_lower(al_at(s, 0)))
            else None
        )
        if (n > 0)
        else None
    )

# Compute a deterministic 32-bit FNV-1a hash of byte string `s` using 61-bit fixnum arithmetic.
def xar_fnv1a_loop(s, i, n, h):
    if (i >= n):
        return h
    else:
        return xar_fnv1a_loop(s, al_wrap((i + 1)), n, (al_wrap(((h ^ al_at(s, i)) * 16777619)) & 4294967295))

# Format a 32-bit FNV-1a hash as 8 lowercase hexadecimal digits for deterministic long-atom suffixes.
def xar_hash_hex8(s):
    h = xar_fnv1a_loop(s, 0, al_len(s), 2166136261)
    return (xar_hex_nibble(((h >> 28) & 15)) + xar_hex_nibble(((h >> 24) & 15)) + xar_hex_nibble(((h >> 20) & 15)) + xar_hex_nibble(((h >> 16) & 15)) + xar_hex_nibble(((h >> 12) & 15)) + xar_hex_nibble(((h >> 8) & 15)) + xar_hex_nibble(((h >> 4) & 15)) + xar_hex_nibble((h & 15)))

# Measure the BEAM UTF-8 byte length of an escaped Erlang atom (valid UTF-8 sequences keep their
# byte length; ill-formed bytes `>= 128` escape to `\x{XX}` which occupies 2 UTF-8 bytes in BEAM).
def xar_erl_atom_utf8_len(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        cc = al_at(s, i)
        if (cc < 128):
            return xar_erl_atom_utf8_len(s, al_wrap((i + 1)), n, al_wrap((acc + 1)))
        else:
            k = xar_utf8_seq_len(s, i, n)
            if (k > 0):
                return xar_erl_atom_utf8_len(s, al_wrap((i + k)), n, al_wrap((acc + k)))
            else:
                return xar_erl_atom_utf8_len(s, al_wrap((i + 1)), n, al_wrap((acc + 2)))

# Find the largest raw byte prefix offset of `s` whose BEAM UTF-8 atom length does not exceed `lim`,
# never splitting a valid multi-byte UTF-8 sequence.
def xar_erl_atom_utf8_cut(s, i, n, lim, acc):
    if (i >= n):
        return i
    else:
        cc = al_at(s, i)
        if (cc < 128):
            if (al_wrap((acc + 1)) > lim):
                return i
            else:
                return xar_erl_atom_utf8_cut(s, al_wrap((i + 1)), n, lim, al_wrap((acc + 1)))
        else:
            k = xar_utf8_seq_len(s, i, n)
            if (k > 0):
                if (al_wrap((acc + k)) > lim):
                    return i
                else:
                    return xar_erl_atom_utf8_cut(s, al_wrap((i + k)), n, lim, al_wrap((acc + k)))
            elif (al_wrap((acc + 2)) > lim):
                return i
            else:
                return xar_erl_atom_utf8_cut(s, al_wrap((i + 1)), n, lim, al_wrap((acc + 2)))

# Cap an Erlang atom or identifier string to `max-len` BEAM UTF-8 bytes (below BEAM's 255-byte hard
# limit) by keeping a sequence-safe prefix plus a deterministic `_h<8hex>` suffix.
def xar_erl_cap_atom(s, max_len):
    n = al_len(s)
    if (xar_erl_atom_utf8_len(s, 0, n, 0) <= max_len):
        return s
    else:
        cut = xar_erl_atom_utf8_cut(s, 0, n, al_wrap((max_len - 10)), 0)
        return (al_sub(s, 0, cut) + "_h" + xar_hash_hex8(s))

# Render an Alien symbol as a bare Erlang atom when valid, or a single-quoted Erlang atom otherwise,
# capping BEAM UTF-8 atom length safely below BEAM's 255-byte limit.
def xar_erl_atom_lit(raw, kw):
    r = xar_erl_cap_atom(xar_t18_erl_symbol_spelling(raw), 240)
    if al_truthy(xar_erl_bare_atom_p(r, kw)):
        return r
    else:
        return xar_erl_escape_atom_q(r)

# Sanitize raw Alien identifier to lowercase unquoted Erlang atom base
def xar_erl_san_atom_loop(s, i, n, acc):
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        cc = al_at(s, i)
        if (al_num_eq(cc, 45) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 62)):
            return xar_erl_san_atom_loop(s, al_wrap((i + 2)), n, cons("_to_", acc))
        elif al_num_eq(cc, 45):
            return xar_erl_san_atom_loop(s, al_wrap((i + 1)), n, cons("_", acc))
        elif (al_truthy(xar_erl_is_lower(cc)) or al_truthy(xar_erl_is_digit(cc)) or al_num_eq(cc, 95)):
            return xar_erl_san_atom_loop(s, al_wrap((i + 1)), n, cons(bytes_byte(cc), acc))
        elif al_truthy(xar_erl_is_upper(cc)):
            return xar_erl_san_atom_loop(s, al_wrap((i + 1)), n, cons(xar_erl_low_cc(cc), acc))
        else:
            tok = xar_san_special(cc, None, al_bool((not (acc is None))))
            return xar_erl_san_atom_loop(s, al_wrap((i + 1)), n, cons(tok, acc))

# Ensure a sanitized Erlang atom starts with a lowercase letter (prefixing `a_`), stays safely below
# BEAM's 255-char atom cap, and avoids Erlang keywords by appending `_`.
def xar_erl_fix_atom_head(s, kw):
    s1 = ("a_sym" if al_num_eq(al_len(s), 0) else s)
    c0 = al_at(s1, 0)
    s2 = (s1 if al_truthy(xar_erl_is_lower(c0)) else ("a_" + s1))
    s3 = xar_erl_cap_atom(s2, 220)
    if (s3 in kw):
        return (s3 + "_")
    else:
        return s3

# Compute the base lowercase unquoted Erlang atom name for an Alien identifier, mapping `_` to `a_wild`.
def xar_erl_san_atom_base(raw, kw):
    if al_equal(raw, "_"):
        return "a_wild"
    else:
        return xar_erl_fix_atom_head(xar_erl_san_atom_loop(raw, 0, al_len(raw), None), kw)

# Sanitize and `_`-join dot-separated module path segments into a single lowercase Erlang atom.
def xar_erl_mod_segs_loop(segs, kw, acc):
    if (segs is None):
        return xar_erl_fix_atom_head(string_join(reverse(acc), "_"), kw)
    else:
        return xar_erl_mod_segs_loop(tail(segs), kw, cons(xar_erl_san_atom_base(head(segs), kw), acc))

# Convert a dotted Alien module name into a valid unquoted Erlang module atom.
def xar_erl_mod_atom(mraw, kw):
    segs = xar_split_dot_loop(mraw, 0, al_len(mraw), 0, None)
    return xar_erl_mod_segs_loop(segs, kw, None)

# Precompute base Erlang atom identifiers and a raw-to-base map in one pass so collision assignment avoids re-sanitizing symbols.
def xar_erl_mangle_bases_and_map(names, kw, bases, bmap):
    if (names is None):
        return (bases, bmap)
    else:
        raw = head(names)
        b = xar_erl_san_atom_base(raw, kw)
        return xar_erl_mangle_bases_and_map(tail(names), kw, map_put(bases, b, True), map_put(bmap, raw, b))

# Assign unique Erlang atom identifiers across all symbols while populating the `scache` memo table.
def xar_erl_mangle_assign2(names, kw, bases, bmap, taken, ov, scache, udefs):
    if (names is None):
        return (taken, ov, scache)
    else:
        raw = head(names)
        b = bmap.get(raw)
        hit = taken.get(b)
        bif_ok = (al_equal(hit, sym("bif")) and al_bool((udefs.get(raw) is None)))
        if (al_equal(raw, "_") or (hit is None) or al_truthy(bif_ok)):
            return xar_erl_mangle_assign2(tail(names), kw, bases, bmap, map_put(taken, b, raw), ov, map_put(scache, raw, b), udefs)
        else:
            cand = xar_mangle_fresh(b, 2, taken, bases)
            return xar_erl_mangle_assign2(tail(names), kw, bases, bmap, map_put(taken, cand, raw), map_put(ov, ("mg: " + raw), cand), map_put(scache, raw, cand), udefs)

# Seed the Erlang mangling table with auto-imported BIF names marked `'bif` so only user-defined functions of the same name get suffixed.
def xar_erl_mark_bifs(ks, taken):
    if (ks is None):
        return taken
    else:
        return xar_erl_mark_bifs(tail(ks), map_put(taken, head(ks), sym("bif")))

# Collect user-defined function, macro, and `defvar` names across top-level and module forms to protect Erlang BIFs and helpers.
def xar_erl_collect_all_udefs(stk, acc):
    if (stk is None):
        return acc
    else:
        f = head(stk)
        rest = tail(stk)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_erl_collect_all_udefs(rest, acc)
        elif ((al_eq(head(f), sym("def")) or
                al_eq(head(f), sym("defun")) or
                al_eq(head(f), sym("def-")) or
                al_eq(head(f), sym("defun-local"))) and
            pairp(tail(f)) and
            al_truthy(xar_fn_hdr_p(head(tail(f))))):
            _fsym, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
            return xar_erl_collect_all_udefs(rest, map_put(acc, fraw, True))
        elif ((al_eq(head(f), sym("defmacro")) or al_eq(head(f), sym("defvar"))) and
            pairp(tail(f)) and
            symbolp(head(tail(f)))):
            return xar_erl_collect_all_udefs(rest, map_put(acc, str(head(tail(f))), True))
        elif (al_eq(head(f), sym("module")) and pairp(tail(f))):
            return xar_erl_collect_all_udefs(xar_append_fast(tail(tail(f)), rest), acc)
        else:
            return xar_erl_collect_all_udefs(rest, acc)

# Build the per-program Erlang keyword, `scache`, and injective atom mangling map preventing symbol, BIF, and `al_*` helper collisions.
def xar_erl_build_mangle(forms, stbl):
    kw00 = map_put(xar_erl_kw(), "qm-on", True)
    kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, {})))
    names = xar_collect_syms(forms, None, {}, None)
    udefs = xar_erl_collect_all_udefs(forms, {})
    bifs = xar_erl_bifs()
    taken0 = xar_erl_mark_bifs(map_keys(bifs), xar_list_to_set(xar_erl_helper_names()))
    bases, bmap = xar_erl_mangle_bases_and_map(names, kw0, {}, {})
    taken, ov, scache = xar_erl_mangle_assign2(names, kw0, bases, bmap, taken0, {}, {}, udefs)
    return map_put(xar_mangle_marks(map_keys(taken), xar_merge_map(kw0, ov)), sym("scache"), scache)

# Look up the injective mangled Erlang atom via `scache` fast path, `mg:` override, or base atom sanitization.
def xar_erl_atom_ident(raw, kw):
    sc = kw.get(sym("scache"))
    shit = (None if (sc is None) else sc.get(raw))
    if (not (shit is None)):
        return shit
    else:
        hit = kw.get(("mg: " + raw))
        if (not (hit is None)):
            return hit
        else:
            return xar_erl_san_atom_base(raw, kw)

# Sanitize Alien variable name to valid Erlang variable ([A-Z_][A-Za-z0-9_]*)
def xar_erl_var_loop(s, i, n, cap_next, acc):
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        cc = al_at(s, i)
        if (al_num_eq(cc, 45) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 62)):
            return xar_erl_var_loop(s, al_wrap((i + 2)), n, True, cons("To", acc))
        elif (al_num_eq(cc, 45) or al_num_eq(cc, 95)):
            return xar_erl_var_loop(s, al_wrap((i + 1)), n, True, acc)
        elif (al_truthy(xar_erl_is_lower(cc)) or
            al_truthy(xar_erl_is_upper(cc)) or
            al_truthy(xar_erl_is_digit(cc))):
            ch = (
                xar_cap_cc(cc)
                if (al_truthy(cap_next) and al_truthy(xar_erl_is_lower(cc)))
                else bytes_byte(cc)
            )
            return xar_erl_var_loop(s, al_wrap((i + 1)), n, None, cons(ch, acc))
        else:
            tok = xar_san_special(cc, True, al_bool((not (acc is None))))
            return xar_erl_var_loop(s, al_wrap((i + 1)), n, True, cons(tok, acc))

# Convert an Alien variable name into a valid Erlang variable base matching `[A-Z_][A-Za-z0-9_]*`,
# capping length safely below BEAM's 255-char limit.
def xar_erl_var_base(raw):
    res = ("_" if al_equal(raw, "_") else ("V" if al_num_eq(al_len(raw), 0) else ((
        lambda rest:
            ("_V" if al_num_eq(al_len(rest), 0) else ("_" + rest))
    )(xar_erl_var_loop(raw, 1, al_len(raw), True, None)) if al_num_eq(al_at(raw, 0), 95) else (
        lambda b:
            ("V" if al_num_eq(al_len(b), 0) else (b if al_truthy(xar_erl_is_upper(al_at(b, 0))) else ((xar_cap_cc(al_at(b, 0)) + al_sub(b, 1, al_len(b))) if al_truthy(xar_erl_is_lower(al_at(b, 0))) else ("V" + b))))
    )(xar_erl_var_loop(raw, 0, al_len(raw), True, None)))))
    if (al_len(res) > 220):
        return xar_erl_cap_atom(res, 220)
    else:
        return res

# Erlang env: (vec rmap used kw curmod aliases unqual funs vars)
def xar_erl_env_make(rmap, used, kw, curmod, aliases, unqual, funs, vars):
    return [rmap, used, kw, curmod, aliases, unqual, funs, vars]

# Read the local variable rename map slot from an Erlang renderer environment vector.
def xar_erl_env_rmap(e):
    return al_at(e, 0)

# Read the set of already-allocated Erlang variable names from an Erlang environment vector.
def xar_erl_env_used(e):
    return al_at(e, 1)

# Read the keyword and injective mangling map slot from an Erlang environment vector.
def xar_erl_env_kw(e):
    return al_at(e, 2)

# Read the enclosing lowercase module name (or nil at top level) from an Erlang environment vector.
def xar_erl_env_curmod(e):
    return al_at(e, 3)

# Read the imported module alias map slot from an Erlang environment vector.
def xar_erl_env_aliases(e):
    return al_at(e, 4)

# Read the unqualified-import lookup map slot from an Erlang environment vector.
def xar_erl_env_unqual(e):
    return al_at(e, 5)

# Read the prescanned function name/arity table slot from an Erlang environment vector.
def xar_erl_env_funs(e):
    return al_at(e, 6)

# Read the prescanned zero-arity `defvar` thunk table slot from an Erlang environment vector.
def xar_erl_env_vars(e):
    return al_at(e, 7)

# Return a copy of an Erlang environment with an updated set of allocated variable names, reusing `e` when unchanged.
def xar_erl_env_with_used(e, used):
    if al_eq(xar_erl_env_used(e), used):
        return e
    else:
        return xar_erl_env_make(xar_erl_env_rmap(e), used, xar_erl_env_kw(e), xar_erl_env_curmod(e), xar_erl_env_aliases(e), xar_erl_env_unqual(e), xar_erl_env_funs(e), xar_erl_env_vars(e))

# Return a copy of an Erlang environment with updated current module, import aliases, and unqualified imports.
def xar_erl_env_with_mod(e, curmod, aliases, unqual):
    return xar_erl_env_make(xar_erl_env_rmap(e), xar_erl_env_used(e), xar_erl_env_kw(e), curmod, aliases, unqual, xar_erl_env_funs(e), xar_erl_env_vars(e))

# Allocate a fresh single-assignment Erlang variable for a binding (keeping `_` blank) and record it in the scope.
def xar_erl_alloc_var(raw_sym, env):
    raw = (str(raw_sym) if symbolp(raw_sym) else "_v")
    if al_equal(raw, "_"):
        return ("_", env)
    else:
        base = xar_erl_var_base(raw)
        used = xar_erl_env_used(env)
        chosen = (xar_ts_fresh_imp_id(base, 1, used) if (base in used) else base)
        nrmap = map_put(xar_erl_env_rmap(env), raw, chosen)
        nused = map_put(used, chosen, True)
        return (chosen, xar_erl_env_make(nrmap, nused, xar_erl_env_kw(env), xar_erl_env_curmod(env), xar_erl_env_aliases(env), xar_erl_env_unqual(env), xar_erl_env_funs(env), xar_erl_env_vars(env)))

# Allocate a fresh synthetic Erlang temporary variable (e.g. `AlCond_1`, `Result_1`) and mark it used.
def xar_erl_fresh_tmp(pfx, env):
    used = xar_erl_env_used(env)
    chosen = xar_ts_fresh_imp_id(pfx, 1, used)
    return (chosen, xar_erl_env_with_used(env, map_put(used, chosen, True)))

# Float literal normalizer (Erlang requires digits on both sides of '.', no NaN/Inf literals)
def xar_erl_find_char_loop(s, i, n, cc):
    if (i >= n):
        return -1
    elif al_num_eq(al_at(s, i), cc):
        return i
    else:
        return xar_erl_find_char_loop(s, al_wrap((i + 1)), n, cc)

# Normalize numeric string syntax to satisfy Erlang's strict float grammar requiring digits on both sides of `.`.
def xar_erl_fix_float_str(s):
    n = al_len(s)
    dot = xar_erl_find_char_loop(s, 0, n, 46)
    el = xar_erl_find_char_loop(s, 0, n, 101)
    eu = xar_erl_find_char_loop(s, 0, n, 69)
    epos = (el if (el >= 0) else eu)
    if ((dot < 0) and (epos >= 0)):
        return (al_sub(s, 0, epos) + ".0" + al_sub(s, epos, n))
    elif (dot < 0):
        return (s + ".0")
    elif al_num_eq(dot, 0):
        return ("0" + s)
    elif (al_num_eq(dot, 1) and al_num_eq(al_at(s, 0), 45)):
        return ("-0" + al_sub(s, 1, n))
    elif al_num_eq(al_wrap((dot + 1)), n):
        return (s + "0")
    elif ((epos >= 0) and al_num_eq(al_wrap((dot + 1)), epos)):
        return (al_sub(s, 0, al_wrap((dot + 1))) + "0" + al_sub(s, epos, n))
    else:
        return s

# Render an f64 literal for Erlang, mapping NaN and +/-Inf to atoms (`al_nan`, `al_inf`, `al_neg_inf`) since BEAM rejects non-finite floats.
def xar_erl_f64_lit(x):
    t0 = str(x)
    if (not al_num_eq(x, x)):
        return "al_nan"
    elif al_equal(t0, "inf"):
        return "al_inf"
    elif al_equal(t0, "-inf"):
        return "al_neg_inf"
    else:
        return xar_erl_fix_float_str(t0)

# Render a compacted single-line `% Alien: (...)` source annotation comment for `--annotate` mode.
def xar_erl_annotate_line(form):
    if al_truthy(xar_t11_synth_def_p(form)):
        return ""
    else:
        raw = format_sexp(xar_t11_src_view(form))
        cmp = xar_compact_str_loop(raw, 0, al_len(raw), 0, None, None)
        return ("% Alien: " + cmp + "\n")

# Verify whether a file contains exactly one top-level `(module ...)` form and no sibling top-level forms.
def xar_erl_detect_single_mod_loop(forms, found):
    if (forms is None):
        return found
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_eq(head(f), sym("module")) and
            pairp(tail(f)) and
            symbolp(head(tail(f))) and
            (found is None)):
            return xar_erl_detect_single_mod_loop(tail(forms), string_downcase(str(head(tail(f)))))
        else:
            return None

# Return the lowercased name of the sole top-level `(module ...)` form, or nil if the file has multiple/other top-level forms.
def xar_erl_single_mod(forms):
    return xar_erl_detect_single_mod_loop(forms, None)

# Check whether a module name is the file's sole top-level module so its definitions omit redundant `mod__` prefixes.
def xar_erl_is_single_mod_p(mlow, stbl):
    return (
        al_bool((not (mlow is None))) and
        (al_bool((not (stbl is None))) and al_equal(stbl.get("__erl_single_mod"), mlow))
    )

# Compute a function or record's Erlang atom name, prefixing `mod__` when multiple modules share one Erlang module.
def xar_erl_flat_fn_name(raw, curmod, kw, stbl):
    base = xar_erl_atom_ident(raw, kw)
    if ((curmod is None) or al_truthy(xar_erl_is_single_mod_p(curmod, stbl))):
        return base
    else:
        return xar_erl_fix_atom_head((xar_erl_mod_atom(curmod, kw) + "__" + base), kw)

# Compute a function's Erlang arity from its parameter list, skipping the `&rest` marker itself so a
# variadic tail counts as the single list argument callers pack it into.
def xar_erl_count_params_loop(ps, is_macro, acc):
    if (ps is None):
        return acc
    elif pairp(ps):
        if (symbolp(head(ps)) and al_equal(string_downcase(str(head(ps))), "&rest")):
            return xar_erl_count_params_loop(tail(ps), is_macro, acc)
        else:
            return xar_erl_count_params_loop(tail(ps), is_macro, al_wrap((acc + 1)))
    elif symbolp(ps):
        return al_wrap((acc + 1))
    else:
        return acc

# Return the number of fixed leading parameters of a variadic function or `defmacro`, or -1 when the
# parameter list is fixed-arity. A dotted tail `(a . xs)` counts as variadic only for `defmacro`, so
# ordinary dotted-tail functions keep the same shape Python, JS, TS, Rust, and Go give them.
def xar_fn_fixed_arity(ps, allow_dot, acc):
    if (ps is None):
        return -1
    elif pairp(ps):
        if (symbolp(head(ps)) and al_equal(string_downcase(str(head(ps))), "&rest")):
            if pairp(tail(ps)):
                return acc
            else:
                return -1
        else:
            return xar_fn_fixed_arity(tail(ps), allow_dot, al_wrap((acc + 1)))
    elif symbolp(ps):
        if al_truthy(allow_dot):
            return acc
        else:
            return -1
    else:
        return -1

# Bind function or lambda parameters to fresh Erlang variables while collecting `-spec` types,
# refinement predicates, and `!unique` notes (skipping the `&rest` marker itself).
def xar_erl_bind_params_ex(ps, is_macro, env, stbl, acc_n, acc_t, acc_p, acc_u):
    if (ps is None):
        return (reverse(acc_n), reverse(acc_t), reverse(acc_p), reverse(acc_u), env)
    elif pairp(ps):
        if (symbolp(head(ps)) and al_equal(string_downcase(str(head(ps))), "&rest")):
            return xar_erl_bind_params_ex(tail(ps), is_macro, env, stbl, acc_n, acc_t, acc_p, acc_u)
        else:
            sym_2, has_ty, ty, has_pred, pred = xar_split_typed_param(head(ps))
            nm, env2 = xar_erl_alloc_var(sym_2, env)
            tys = (xar_erl_render_type(xar_t21_bor_erase(ty), env, stbl, None) if al_truthy(has_ty) else None)
            nacc_p = (cons(pred, acc_p) if al_truthy(has_pred) else acc_p)
            nacc_u = (
                cons((nm + ": " + str(ty)), acc_u)
                if (al_truthy(has_ty) and al_truthy(xar_ty_is_unique_p(ty)))
                else acc_u
            )
            return xar_erl_bind_params_ex(tail(ps), is_macro, env2, stbl, cons(nm, acc_n), cons(tys, acc_t), nacc_p, nacc_u)
    elif symbolp(ps):
        nm, env2 = xar_erl_alloc_var(ps, env)
        return (reverse(cons(nm, acc_n)), reverse(cons(None, acc_t)), reverse(acc_p), reverse(acc_u), env2)
    else:
        return (reverse(acc_n), reverse(acc_t), reverse(acc_p), reverse(acc_u), env)

# Render a list of Alien type expressions into Erlang `-type`/`-spec` syntax strings.
def xar_erl_render_type_list(tys, env, stbl, tpset, acc):
    if (not pairp(tys)):
        return reverse(acc)
    else:
        return xar_erl_render_type_list(tail(tys), env, stbl, tpset, cons(xar_erl_render_type(head(tys), env, stbl, tpset), acc))

# Resolve a user type reference in Erlang across module-qualified, module-local, and imported scopes,
# returning `(values rendered-name is-remote)`.
def xar_erl_resolve_type_atom(raw, env, stbl):
    kw = ({} if (env is None) else xar_erl_env_kw(env))
    low = string_downcase(raw)
    cm = (None if (env is None) else xar_erl_env_curmod(env))
    if ((not (cm is None)) and al_truthy(xar_mod_has_type_p(cm, low, stbl))):
        return (xar_erl_flat_fn_name(raw, cm, kw, stbl), None)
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
            pfx = string_downcase(al_sub(raw, 0, sl))
            mem = al_sub(raw, al_wrap((sl + 1)), n)
            al = xar_erl_env_aliases(env)
            tm = (pfx if (al is None) else al_map_get_or(al, pfx, pfx))
            if al_truthy(xar_inline_mod_p(tm, stbl)):
                return (xar_erl_flat_fn_name(mem, tm, kw, stbl), None)
            else:
                return ((xar_erl_mod_atom(tm, kw) + ":" + xar_erl_atom_ident(mem, kw)), True)
        elif al_truthy((
            lambda uq:
                (
                    lambda tm:
                        (
                            (xar_mod_has_type_p(tm, low, stbl) if al_truthy(xar_inline_mod_p(tm, stbl)) else None)
                            if (not (tm is None))
                            else None
                        )
                )((None if (uq is None) else uq.get(low)))
        )(xar_erl_env_unqual(env))):
            return (xar_erl_flat_fn_name(raw, xar_erl_env_unqual(env).get(low), kw, stbl), None)
        else:
            return (xar_erl_atom_ident(low, kw), None)

# Convert a type parameter name to a valid Erlang type variable, mapping bare `_` to `_V` so `erlc` never rejects `-type t(_)`.
def xar_erl_tvar_name(tp):
    v = xar_erl_var_base(tp)
    if al_equal(v, "_"):
        return "_V"
    else:
        return v

# Translate an Alien gradual type expression into idiomatic Erlang Dialyzer type syntax (`integer()`, `list(...)`, `fun(...)`, etc.).
def xar_erl_render_type(ty0, env, stbl, tpset):
    ty = xar_canon_or_nil_ty(ty0)
    eff_tp = xar_eff_tpset(tpset, stbl)
    kw = ({} if (env is None) else xar_erl_env_kw(env))
    if al_truthy(xar_t12_sym_lit_p(ty)):
        return xar_t12_sym_union_erl([xar_t12_sym_lit_name(ty)], kw, None)
    elif al_truthy(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env))):
        return xar_erl_render_type(xar_t12_refine_base(ty), env, stbl, tpset)
    elif al_truthy(xar_t15_record_p(ty)):
        return xar_t15_render_record(ty, "erl", kw, env, stbl, eff_tp)
    elif al_truthy(xar_t18b_dyn_type_p(ty)):
        return xar_t18b_render_dyn_type(ty, "erl", kw, env, stbl, eff_tp)
    elif al_truthy(xar_t15_projection_trait(ty, stbl)):
        return "term()"
    elif symbolp(ty):
        isb, nm = xar_strip_bang(string_downcase(str(ty)))
        raw_sym = (al_sub(str(ty), 1, al_len(str(ty))) if al_truthy(isb) else str(ty))
        if ((not (eff_tp is None)) and (nm in eff_tp)):
            return xar_erl_tvar_name(nm)
        elif (al_equal(nm, "i64") or al_equal(nm, "int") or al_equal(nm, "fixnum")):
            return "integer()"
        elif al_truthy(xar_str_eq2(nm, "num", "number")):
            return "number()"
        elif al_truthy(xar_str_eq2(nm, "f64", "float")):
            return "float()"
        elif al_truthy(xar_str_eq2(nm, "bool", "boolean")):
            return "boolean()"
        elif (al_equal(nm, "str") or al_equal(nm, "string") or al_equal(nm, "slice")):
            return "string()"
        elif al_truthy(xar_str_eq2(nm, "sym", "symbol")):
            return "atom()"
        elif al_equal(nm, "pid"):
            return "pid()"
        elif (al_equal(nm, "any") or al_equal(nm, "val") or al_equal(nm, "t")):
            return "any()"
        elif (al_equal(nm, "f64-vec") or al_equal(nm, "f32-vec")):
            return "list(float())"
        elif (al_equal(nm, "i64-vec") or al_equal(nm, "i32-vec") or al_equal(nm, "u8-vec")):
            return "list(integer())"
        elif (al_equal(nm, "list") or al_equal(nm, "vec") or al_equal(nm, "vector") or al_equal(nm, "pvec")):
            return "list()"
        elif al_equal(nm, "map"):
            return "map()"
        elif al_equal(nm, "pair"):
            return "{any(), any()}"
        elif al_equal(nm, "tuple"):
            return "tuple()"
        elif al_equal(nm, "future"):
            return "any()"
        else:
            tatom, _rem = xar_erl_resolve_type_atom(raw_sym, env, stbl)
            return (tatom + "()")
    elif (pairp(ty) and symbolp(head(ty))):
        isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
        args = xar_strip_eff_type_args(tail(ty), hn, stbl, xar_env_to_mod_ctx(env))
        raw_hd = (al_sub(str(head(ty)), 1, al_len(str(head(ty)))) if al_truthy(isb) else str(head(ty)))
        if al_equal(hn, "?"):
            el = (xar_erl_render_type(head(args), env, stbl, eff_tp) if pairp(args) else "any()")
            return (el + " | nil")
        elif al_equal(hn, "tuple"):
            ts = xar_erl_render_type_list(args, env, stbl, eff_tp, None)
            return ("{" + string_join(ts, ", ") + "}")
        elif al_equal(hn, "future"):
            return "any()"
        elif (al_equal(hn, "list") or al_equal(hn, "vec") or al_equal(hn, "pvec")):
            el = (xar_erl_render_type(head(args), env, stbl, eff_tp) if pairp(args) else "any()")
            return ("list(" + el + ")")
        elif al_truthy(xar_prim_vec_head_p(hn)):
            if (xar_prim_vec_len(args) < 0):
                return xar_erl_render_type(head(ty), env, stbl, eff_tp)
            else:
                return ("list(" + xar_erl_prim_vec_elem(hn) + ")")
        elif al_equal(hn, "map"):
            kt = (xar_erl_render_type(head(args), env, stbl, eff_tp) if pairp(args) else "any()")
            vt = (
                xar_erl_render_type(head(tail(args)), env, stbl, eff_tp)
                if (pairp(args) and pairp(tail(args)))
                else "any()"
            )
            return ("#{" + kt + " => " + vt + "}")
        elif al_equal(hn, "pair"):
            at = (xar_erl_render_type(head(args), env, stbl, eff_tp) if pairp(args) else "any()")
            bt = (
                xar_erl_render_type(head(tail(args)), env, stbl, eff_tp)
                if (pairp(args) and pairp(tail(args)))
                else "any()"
            )
            return ("{" + at + ", " + bt + "}")
        elif al_equal(hn, "values"):
            ts = xar_erl_render_type_list(args, env, stbl, eff_tp, None)
            if (ts is None):
                return "{}"
            elif (tail(ts) is None):
                return head(ts)
            else:
                return ("{" + string_join(ts, ", ") + "}")
        elif al_truthy(xar_str_eq2(hn, "fn", "function")):
            ps = (
                xar_erl_render_type_list(head(args), env, stbl, eff_tp, None)
                if (pairp(args) and al_truthy(xar_proper_list_p(head(args))))
                else None
            )
            rt = (
                xar_erl_render_type(head(tail(args)), env, stbl, eff_tp)
                if (pairp(args) and pairp(tail(args)))
                else "any()"
            )
            return ("fun((" + string_join(ps, ", ") + ") -> " + rt + ")")
        elif al_equal(hn, "struct"):
            if (pairp(args) and (tail(args) is None)):
                return xar_erl_render_type(head(args), env, stbl, eff_tp)
            else:
                return "any()"
        elif al_equal(hn, "or"):
            sn = xar_t12_sym_union_names(xar_flatten_or_args(args))
            if (not (sn is None)):
                return xar_t12_sym_union_erl(sn, kw, None)
            else:
                ts = xar_dedup_strs(xar_erl_render_type_list(xar_flatten_or_args(args), env, stbl, eff_tp, None))
                if (ts is None):
                    return "any()"
                else:
                    return string_join(ts, " | ")
        elif al_equal(hn, "pid"):
            return "pid()"
        else:
            tatom, _rem = xar_erl_resolve_type_atom(raw_hd, env, stbl)
            ts = xar_erl_render_type_list(args, env, stbl, eff_tp, None)
            return (tatom + "(" + string_join(ts, ", ") + ")")
    else:
        return "any()"

# Prescan all top-level and module declarations to build function arity tables, `defvar` thunk tables, and the deduplicated `-export([...])` list.
def xar_erl_collect_funs_loop(forms, curmod, mod_ctx, kw, stbl, funs, vars, exps, exp_seen):
    if (forms is None):
        return (funs, vars, reverse(exps))
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, funs, vars, exps, exp_seen)
        else:
            hn = str(head(f))
            flen = xar_proper_list_len(f)
            if al_equal(hn, "import"):
                return xar_erl_collect_funs_loop(rem, curmod, xar_mod_ctx_apply_import(mod_ctx, f, stbl), kw, stbl, funs, vars, exps, exp_seen)
            elif (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
                mlow = string_downcase(str(head(tail(f))))
                f1, v1, e1 = xar_erl_collect_funs_loop(tail(tail(f)), mlow, xar_mod_ctx_empty(mlow), kw, stbl, funs, vars, None, exp_seen)
                exps2 = xar_rev_append(e1, exps)
                seen2 = xar_erl_add_seen_list(e1, exp_seen)
                return xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, f1, v1, exps2, seen2)
            elif al_truthy(xar_impl_form_p(f)):
                traw, _ty = xar_impl_hdr(f)
                tkey = xar_resolve_trait_key_ctx(traw, mod_ctx, stbl)
                tmod = xar_trait_key_mod(tkey, stbl)
                mems, fwds = (
    xar_t15_erl_collect_impl_funs(f, tkey, curmod, kw, stbl)
    if al_truthy(xar_t15_impl_p(f, None, stbl))
    else xar_impl_expansion_parts_in(f, tkey, curmod, stbl)
)
                f1, v1, e1 = xar_erl_collect_funs_loop(mems, curmod, mod_ctx, kw, stbl, funs, vars, None, exp_seen)
                exps1 = xar_rev_append(e1, exps)
                seen1 = xar_erl_add_seen_list(e1, exp_seen)
                if (fwds is None):
                    return xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, f1, v1, exps1, seen1)
                else:
                    f2, v2, e2 = xar_erl_collect_funs_loop(fwds, tmod, xar_mod_ctx_empty(tmod), kw, stbl, f1, v1, None, seen1)
                    return xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, f2, v2, xar_rev_append(e2, exps1), xar_erl_add_seen_list(e2, seen1))
            elif ((flen >= 3) and
                (((al_equal(hn, "def") or
                            al_equal(hn, "defun") or
                            al_equal(hn, "def-") or
                            al_equal(hn, "defun-local")) and
                        al_truthy(xar_fn_hdr_p(head(tail(f))))) or
                    (al_equal(hn, "defmacro") and symbolp(head(tail(f)))))):
                _fsym, raw, _tps = xar_split_fn_hdr(head(tail(f)))
                low = string_downcase(raw)
                is_mac = al_equal(hn, "defmacro")
                plist = head(tail(tail(f)))
                dar = (0 if al_truthy(is_mac) else xar_t15_erl_where_arity(head(tail(f))))
                arity = al_wrap((dar + xar_erl_count_params_loop(plist, is_mac, 0)))
                fix_k0 = xar_fn_fixed_arity(plist, is_mac, 0)
                fix_k = (al_wrap((dar + fix_k0)) if (fix_k0 >= 0) else fix_k0)
                ename = xar_erl_flat_fn_name(raw, curmod, kw, stbl)
                key = (low if (curmod is None) else (curmod + "/" + low))
                ea_key = (ename + "/" + str(arity))
                funs0 = map_put(map_put(funs, key, cons(ename, arity)), ("__def_" + ea_key), True)
                funs1 = (map_put(funs0, ("__var_macro_" + key), fix_k) if (fix_k >= 0) else funs0)
                is_pub = xar_str_eq2(hn, "def", "defun")
                add_exp = (al_bool((not (ea_key in exp_seen))) if al_truthy(is_pub) else None)
                return xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, funs1, vars, (cons(ea_key, exps) if al_truthy(add_exp) else exps), (map_put(exp_seen, ea_key, True) if al_truthy(add_exp) else exp_seen))
            elif (al_equal(hn, "defvar") and (flen >= 2) and symbolp(head(tail(f)))):
                raw = str(head(tail(f)))
                low = string_downcase(raw)
                ename = xar_erl_flat_fn_name(raw, curmod, kw, stbl)
                key = (low if (curmod is None) else (curmod + "/" + low))
                ea_key = (ename + "/0")
                funs1 = map_put(funs, ("__def_" + ea_key), True)
                vars1 = map_put(vars, key, ename)
                return xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, funs1, vars1, exps, exp_seen)
            else:
                return xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, funs, vars, exps, exp_seen)

# Insert a list of exported `name/arity` keys into the export deduplication map.
def xar_erl_add_seen_list(xs, m):
    if (xs is None):
        return m
    else:
        return xar_erl_add_seen_list(tail(xs), map_put(m, head(xs), True))

# Resolve a symbol call target to an Erlang local function, flattened inline-module function, or remote `mod:fn` call.
def xar_erl_resolve_call_target(raw, env, stbl):
    kw = xar_erl_env_kw(env)
    n = al_len(raw)
    sl = (
        -1
        if (al_equal(raw, "/") or al_equal(raw, "fx/") or al_equal(raw, "f64/"))
        else xar_last_slash_loop(raw, 0, n, -1)
    )
    if ((sl > 0) and
        (al_wrap((sl + 1)) < n) and
        al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, 0, sl), kw))):
        pfx = string_downcase(al_sub(raw, 0, sl))
        mem = al_sub(raw, al_wrap((sl + 1)), n)
        al = xar_erl_env_aliases(env)
        tm = (pfx if (al is None) else al_map_get_or(al, pfx, pfx))
        if al_truthy(xar_inline_mod_p(tm, stbl)):
            return xar_erl_flat_fn_name(mem, tm, kw, stbl)
        else:
            return (xar_erl_mod_atom(tm, kw) + ":" + xar_erl_atom_ident(mem, kw))
    else:
        low = string_downcase(raw)
        cm = xar_erl_env_curmod(env)
        if ((not (cm is None)) and
            (al_truthy(xar_mod_has_def_p(cm, low, stbl)) or ((cm + "/" + low) in xar_erl_env_funs(env)))):
            return xar_erl_flat_fn_name(raw, cm, kw, stbl)
        elif al_truthy((
            lambda uq:
                (
                    (xar_inline_mod_p(uq.get(low), stbl) if (not (uq.get(low) is None)) else None)
                    if (not (uq is None))
                    else None
                )
        )(xar_erl_env_unqual(env))):
            return xar_erl_flat_fn_name(raw, xar_erl_env_unqual(env).get(low), kw, stbl)
        else:
            return xar_erl_atom_ident(raw, kw)

# Look up a function's prescanned `(erlang-name . arity)` pair so bare function-value references emit `fun name/arity`.
def xar_erl_lookup_fun_entry(raw, env, stbl):
    funs = xar_erl_env_funs(env)
    kw = xar_erl_env_kw(env)
    n = al_len(raw)
    sl = (
        -1
        if (al_equal(raw, "/") or al_equal(raw, "fx/") or al_equal(raw, "f64/"))
        else xar_last_slash_loop(raw, 0, n, -1)
    )
    if ((sl > 0) and
        (al_wrap((sl + 1)) < n) and
        al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, 0, sl), kw))):
        pfx = string_downcase(al_sub(raw, 0, sl))
        meml = string_downcase(al_sub(raw, al_wrap((sl + 1)), n))
        al = xar_erl_env_aliases(env)
        tm = (pfx if (al is None) else al_map_get_or(al, pfx, pfx))
        return funs.get((tm + "/" + meml))
    else:
        low = string_downcase(raw)
        cm = xar_erl_env_curmod(env)
        hit_cm = (None if (cm is None) else funs.get((cm + "/" + low)))
        if (not (hit_cm is None)):
            return hit_cm
        else:
            uq = xar_erl_env_unqual(env)
            tm = (None if (uq is None) else uq.get(low))
            hit_uq = (None if (tm is None) else funs.get((tm + "/" + low)))
            if (not (hit_uq is None)):
                return hit_uq
            else:
                return funs.get(low)

# Look up the fixed leading parameter count of a variadic function or `defmacro` (`&rest` or dotted
# tail) in scope, returning nil for fixed-arity callees.
def xar_erl_lookup_var_macro(raw, env, stbl):
    funs = xar_erl_env_funs(env)
    kw = xar_erl_env_kw(env)
    n = al_len(raw)
    sl = (
        -1
        if (al_equal(raw, "/") or al_equal(raw, "fx/") or al_equal(raw, "f64/"))
        else xar_last_slash_loop(raw, 0, n, -1)
    )
    if ((sl > 0) and
        (al_wrap((sl + 1)) < n) and
        al_truthy(xar_qual_prefix_ok(raw, al_sub(raw, 0, sl), kw))):
        pfx = string_downcase(al_sub(raw, 0, sl))
        meml = string_downcase(al_sub(raw, al_wrap((sl + 1)), n))
        al = xar_erl_env_aliases(env)
        tm = (pfx if (al is None) else al_map_get_or(al, pfx, pfx))
        return funs.get(("__var_macro_" + tm + "/" + meml))
    else:
        low = string_downcase(raw)
        cm = xar_erl_env_curmod(env)
        hit_cm = (None if (cm is None) else funs.get(("__var_macro_" + cm + "/" + low)))
        if (not (hit_cm is None)):
            return hit_cm
        else:
            uq = xar_erl_env_unqual(env)
            tm = (None if (uq is None) else uq.get(low))
            hit_uq = (None if (tm is None) else funs.get(("__var_macro_" + tm + "/" + low)))
            if (not (hit_uq is None)):
                return hit_uq
            else:
                return funs.get(("__var_macro_" + low))

# Split rendered call arguments into `k` fixed leading arguments (padding with `nil` if short) plus
# one Erlang list packing all remaining variadic arguments for a `&rest` macro call.
def xar_erl_pack_var_args(avals, k, acc):
    if (k <= 0):
        return reverse(cons(("[" + string_join(avals, ", ") + "]"), acc))
    elif (avals is None):
        return xar_erl_pack_var_args(None, al_wrap((k - 1)), cons("nil", acc))
    else:
        return xar_erl_pack_var_args(tail(avals), al_wrap((k - 1)), cons(head(avals), acc))

# Pack an Erlang call's trailing arguments into one list after `k` fixed leading arguments, leaving
# a fixed-arity callee and an under-applied call untouched.
def xar_erl_pack_rest_args(avals, k):
    if ((k < 0) or (xar_proper_list_len(avals) < k)):
        return avals
    else:
        return xar_erl_pack_var_args(avals, k, None)

# Look up a `defvar` binding in scope so value references emit a zero-arity thunk call `var()`.
def xar_erl_lookup_var_def(raw, env):
    vars = xar_erl_env_vars(env)
    low = string_downcase(raw)
    cm = xar_erl_env_curmod(env)
    hit_cm = (None if (cm is None) else vars.get((cm + "/" + low)))
    if (not (hit_cm is None)):
        return hit_cm
    else:
        return vars.get(low)

# Resolve ADT variant tag atom (clean idiomatic lowercase atom: None -> none, WorkResult -> work_result)
def xar_erl_adt_tag(vmem, kw):
    return xar_erl_atom_ident(vmem, kw)

# Resolve struct record name atom, keeping a top-level name whose own text contains a slash
# (`|S/a|` -> `s_div_a`) intact instead of reading it as a `module/member` record.
def xar_erl_struct_rec_name(raw, env, stbl):
    kw = xar_erl_env_kw(env)
    key = xar_stbl_resolve_key(raw, env, stbl)
    if (key is None):
        return xar_erl_atom_ident(raw, kw)
    else:
        sl = xar_last_slash_loop(key, 0, al_len(key), -1)
        if ((sl > 0) and
            (al_wrap((sl + 1)) < al_len(key)) and
            al_truthy(xar_mod_has_type_p(al_sub(key, 0, sl), al_sub(key, al_wrap((sl + 1)), al_len(key)), stbl))):
            tm = al_sub(key, 0, sl)
            mem = al_sub(key, al_wrap((sl + 1)), al_len(key))
            return xar_erl_flat_fn_name(mem, tm, kw, stbl)
        else:
            return xar_erl_atom_ident((raw if al_equal(string_downcase(raw), key) else key), kw)

# Render a quoted list as an Erlang `[...]` list literal, using `[... | Tail]` syntax on improper/dotted tails.
def xar_erl_quote_list(xs, kw, acc):
    if (xs is None):
        return xar_fmt_delim("[", "]", reverse(acc), "    ", None, 100)
    elif (pairp(xs) and (not (symbolp(head(xs)) and al_eq(head(xs), sym("__xa_vec_lit"))))):
        return xar_erl_quote_list(tail(xs), kw, cons(xar_erl_render_quote(head(xs), kw), acc))
    else:
        tail_s = xar_erl_render_quote(xs, kw)
        return ("[" + string_join(reverse(acc), ", ") + " | " + tail_s + "]")

# Render a scalar quoted Alien datum into Erlang syntax.
# local
def xar_erl_render_quote_atom(q, kw) -> str:
    if (q is None):
        return "nil"
    elif al_eq(q, True):
        return "true"
    elif numberp(q):
        return str(q)
    elif f64p(q):
        return xar_erl_f64_lit(q)
    elif stringp(q):
        return xar_erl_escape_str(q)
    elif symbolp(q):
        return xar_erl_atom_lit(str(q), kw)
    else:
        return xar_erl_escape_str(format_sexp(q))

# Render quoted Alien data into Erlang literals iteratively without stack overflow or O(D^3) indentation blowup.
def xar_erl_render_quote(q, kw):
    cfg = ["[", "]", "{al_vec, [", "]}", "[]", sym("erl-bar"), "[", " | ", "]"]
    return xar_render_quote_iter(
        q,
        (lambda a: xar_erl_render_quote_atom(a, kw)),
        (lambda items, is_vec: (
            lambda s:
                (("{al_vec, " + s + "}") if al_truthy(is_vec) else s)
        )(xar_fmt_delim("[", "]", items, "    ", None, 100))),
        cfg
    )

# Quasiquote renderer: tracks nesting depth so (unquote x) and (unquote-splicing xs) evaluate only at depth 1.
def xar_erl_qq_list_has_splice_p(xs):
    if (not pairp(xs)):
        return None
    elif (pairp(head(xs)) and symbolp(head(head(xs))) and al_eq(head(head(xs)), sym("unquote-splicing"))):
        return True
    else:
        return xar_erl_qq_list_has_splice_p(tail(xs))

# Render a splice-free quasiquoted list as an Erlang `[...]` (or `[... | Tail]`) list expression while
# threading quasiquote nesting depth.
def xar_erl_qq_plain_list(xs, env, stbl, depth, acc):
    if (xs is None):
        return (("[" + string_join(reverse(acc), ", ") + "]"), xar_erl_env_used(env))
    elif pairp(xs):
        s, u1 = xar_erl_render_qq_depth(head(xs), env, stbl, depth)
        return xar_erl_qq_plain_list(tail(xs), xar_erl_env_with_used(env, u1), stbl, depth, cons(s, acc))
    else:
        ts, u1 = xar_erl_render_qq_depth(xs, env, stbl, depth)
        return (("[" + string_join(reverse(acc), ", ") + " | " + ts + "]"), u1)

# Render a depth-1 quasiquoted list containing `unquote-splicing` by concatenating singleton lists and
# spliced subexpressions with `++`.
def xar_erl_qq_splice_parts(xs, env, stbl, depth, acc):
    if (xs is None):
        return (("(" + string_join(reverse(acc), " ++ ") + ")"), xar_erl_env_used(env))
    elif pairp(xs):
        it = head(xs)
        if (al_num_eq(depth, 1) and
            pairp(it) and
            symbolp(head(it)) and
            al_eq(head(it), sym("unquote-splicing")) and
            pairp(tail(it))):
            s, u1 = xar_erl_expr(head(tail(it)), env, stbl, None, 0)
            return xar_erl_qq_splice_parts(tail(xs), xar_erl_env_with_used(env, u1), stbl, depth, cons(s, acc))
        else:
            s, u1 = xar_erl_render_qq_depth(it, env, stbl, depth)
            return xar_erl_qq_splice_parts(tail(xs), xar_erl_env_with_used(env, u1), stbl, depth, cons(("[" + s + "]"), acc))
    else:
        ts, u1 = xar_erl_render_qq_depth(xs, env, stbl, depth)
        return (("(" + string_join(reverse(cons(ts, acc)), " ++ ") + ")"), u1)

# Render a quasiquoted template into Erlang expressions while tracking nesting depth so nested
# quasiquotes emit `[quasiquote, ...]` / `[unquote, ...]` data rather than undefined calls.
def xar_erl_render_qq_depth(q, env, stbl, depth):
    kw = xar_erl_env_kw(env)
    u = xar_erl_env_used(env)
    if (q is None):
        return ("nil", u)
    elif al_eq(q, True):
        return ("true", u)
    elif numberp(q):
        return (str(q), u)
    elif f64p(q):
        return (xar_erl_f64_lit(q), u)
    elif stringp(q):
        return (xar_erl_escape_str(q), u)
    elif symbolp(q):
        return (xar_erl_atom_lit(str(q), kw), u)
    elif vecp(q):
        ls, u1 = xar_erl_qq_plain_list(xar_vec_to_list(q), env, stbl, depth, None)
        return (("al_vec(" + ls + ")"), u1)
    elif pairp(q):
        if (symbolp(head(q)) and al_eq(head(q), sym("unquote")) and pairp(tail(q))):
            if al_num_eq(depth, 1):
                return xar_erl_expr(head(tail(q)), env, stbl, None, 0)
            else:
                inner, u1 = xar_erl_render_qq_depth(head(tail(q)), env, stbl, al_wrap((depth - 1)))
                return (("[unquote, " + inner + "]"), u1)
        elif (symbolp(head(q)) and al_eq(head(q), sym("unquote-splicing")) and pairp(tail(q))):
            if al_num_eq(depth, 1):
                return xar_erl_expr(head(tail(q)), env, stbl, None, 0)
            else:
                inner, u1 = xar_erl_render_qq_depth(head(tail(q)), env, stbl, al_wrap((depth - 1)))
                return (("['unquote-splicing', " + inner + "]"), u1)
        elif (symbolp(head(q)) and al_eq(head(q), sym("quasiquote")) and pairp(tail(q))):
            inner, u1 = xar_erl_render_qq_depth(head(tail(q)), env, stbl, al_wrap((depth + 1)))
            return (("[quasiquote, " + inner + "]"), u1)
        elif (symbolp(head(q)) and al_eq(head(q), sym("__xa_vec_lit"))):
            ls, u1 = xar_erl_qq_plain_list(tail(q), env, stbl, depth, None)
            return (("al_vec(" + ls + ")"), u1)
        elif (al_num_eq(depth, 1) and al_truthy(xar_erl_qq_list_has_splice_p(q))):
            return xar_erl_qq_splice_parts(q, env, stbl, depth, None)
        else:
            return xar_erl_qq_plain_list(q, env, stbl, depth, None)
    else:
        return (xar_erl_escape_str(format_sexp(q)), u)

# Render a top-level quasiquoted template (starting at nesting depth 1) into Erlang expressions.
def xar_erl_render_qq(q, env, stbl):
    return xar_erl_render_qq_depth(q, env, stbl, 1)

# Zero-allocation check whether an Alien head name is guaranteed to evaluate to an Erlang boolean.
# local
def xar_erl_bool_head_p(hn: str) -> bool:
    if al_num_eq(al_len(hn), 0):
        return None
    else:
        __xar_case_k = al_at(hn, 0)
        if al_equal(__xar_case_k, 60):
            return (al_equal(hn, "<") or al_equal(hn, "<="))
        elif al_equal(__xar_case_k, 62):
            return (al_equal(hn, ">") or al_equal(hn, ">="))
        elif al_equal(__xar_case_k, 61):
            return al_equal(hn, "=")
        elif al_equal(__xar_case_k, 102):
            return (
                al_equal(hn, "fx<") or
                (
                    al_equal(hn, "fx<=") or
                    (
                        al_equal(hn, "fx>") or
                        (
                            al_equal(hn, "fx>=") or
                            (
                                al_equal(hn, "fx=") or
                                (
                                    al_equal(hn, "f64<") or
                                    (
                                        al_equal(hn, "f64>") or
                                        (
                                            al_equal(hn, "f64<=") or
                                            (
                                                al_equal(hn, "f64>=") or
                                                (
                                                    al_equal(hn, "f64=") or
                                                    (
                                                        al_equal(hn, "f64p") or
                                                        (al_equal(hn, "futurep") or (al_equal(hn, "f64-vecp") or al_equal(hn, "f32-vecp")))
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 101):
            return (al_equal(hn, "eq") or al_equal(hn, "equal"))
        elif al_equal(__xar_case_k, 110):
            return (al_equal(hn, "null") or (al_equal(hn, "not") or al_equal(hn, "numberp")))
        elif al_equal(__xar_case_k, 112):
            return (al_equal(hn, "pairp") or al_equal(hn, "pidp"))
        elif al_equal(__xar_case_k, 115):
            return (al_equal(hn, "symbolp") or al_equal(hn, "stringp"))
        elif al_equal(__xar_case_k, 118):
            return al_equal(hn, "vecp")
        elif al_equal(__xar_case_k, 109):
            return (al_equal(hn, "mapp") or al_equal(hn, "map-has"))
        elif al_equal(__xar_case_k, 104):
            return al_equal(hn, "has")
        elif al_equal(__xar_case_k, 105):
            return (al_equal(hn, "i64-vecp") or al_equal(hn, "i32-vecp"))
        elif al_equal(__xar_case_k, 117):
            return al_equal(hn, "u8-vecp")
        else:
            return None

# Determine whether an expression statically produces an Erlang boolean so `al_truthy(...)` wrapping can be omitted.
def xar_erl_static_bool_p(expr, env):
    if al_eq(expr, True):
        return al_bool((xar_erl_env_rmap(env).get("t") is None))
    elif (not pairp(expr)):
        return None
    elif (not symbolp(head(expr))):
        return None
    else:
        hn = str(head(expr))
        if (not (xar_erl_env_rmap(env).get(hn) is None)):
            return None
        elif al_truthy(xar_str_eq2(hn, "and", "or")):
            return (
                xar_erl_all_static_bool_p(tail(expr), env)
                if al_truthy(xar_proper_list_p(tail(expr)))
                else None
            )
        else:
            return xar_erl_bool_head_p(hn)

# Check that every operand in an `and`/`or` argument list is statically boolean so Erlang `andalso`/`orelse` suffices.
def xar_erl_all_static_bool_p(xs, env):
    if (xs is None):
        return True
    elif al_truthy(xar_erl_static_bool_p(head(xs), env)):
        return xar_erl_all_static_bool_p(tail(xs), env)
    else:
        return None

# Zero-allocation check whether an Alien operator lowers to a legal Erlang `when` guard expression in value position.
# local
def xar_erl_guard_op_p(hn: str) -> bool:
    if al_num_eq(al_len(hn), 0):
        return None
    else:
        __xar_case_k = al_at(hn, 0)
        if al_equal(__xar_case_k, 60):
            return (al_equal(hn, "<") or al_equal(hn, "<="))
        elif al_equal(__xar_case_k, 62):
            return (al_equal(hn, ">") or al_equal(hn, ">="))
        elif al_equal(__xar_case_k, 61):
            return al_equal(hn, "=")
        elif al_equal(__xar_case_k, 43):
            return al_equal(hn, "+")
        elif al_equal(__xar_case_k, 45):
            return al_equal(hn, "-")
        elif al_equal(__xar_case_k, 42):
            return al_equal(hn, "*")
        elif al_equal(__xar_case_k, 101):
            return (al_equal(hn, "eq") or al_equal(hn, "equal"))
        elif al_equal(__xar_case_k, 102):
            return (
                al_equal(hn, "fx<") or
                (
                    al_equal(hn, "fx<=") or
                    (
                        al_equal(hn, "fx>") or
                        (
                            al_equal(hn, "fx>=") or
                            (
                                al_equal(hn, "fx=") or
                                (
                                    al_equal(hn, "f64<") or
                                    (
                                        al_equal(hn, "f64>") or
                                        (
                                            al_equal(hn, "f64<=") or
                                            (
                                                al_equal(hn, "f64>=") or
                                                (
                                                    al_equal(hn, "f64=") or
                                                    (al_equal(hn, "f64+") or (al_equal(hn, "f64-") or al_equal(hn, "f64*")))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        else:
            return None

# Zero-allocation check whether a unary predicate head maps directly to a 1-arg Erlang guard BIF.
# local
def xar_erl_guard_unary_pred_p(hn: str) -> bool:
    return (
        al_equal(hn, "numberp") or
        (
            al_equal(hn, "f64p") or
            (
                al_equal(hn, "symbolp") or
                (al_equal(hn, "mapp") or (al_equal(hn, "pidp") or al_equal(hn, "stringp")))
            )
        )
    )

# Recursively verify that every argument to a candidate Erlang guard operation is itself guard-safe
# under the requested boolean-vs-value guard context.
def xar_erl_guard_args_safe_in_p(xs, env, bool_ctx):
    if (xs is None):
        return True
    elif pairp(xs):
        return (
            xar_erl_guard_args_safe_in_p(tail(xs), env, bool_ctx)
            if al_truthy(xar_erl_guard_safe_in_p(head(xs), env, bool_ctx))
            else None
        )
    else:
        return None

# Check whether an expression is safe in an Erlang `when` guard under `bool-ctx` (`t` for top-level
# boolean guard position where `not`/`and`/`or` lower directly; `nil` for value position).
def xar_erl_guard_safe_in_p(expr, env, bool_ctx):
    if ((expr is None) or al_eq(expr, True) or numberp(expr) or f64p(expr) or stringp(expr)):
        return True
    elif symbolp(expr):
        return al_bool((not (xar_erl_env_rmap(env).get(str(expr)) is None)))
    elif (pairp(expr) and symbolp(head(expr))):
        hn = str(head(expr))
        args = tail(expr)
        if al_equal(hn, "quote"):
            return True
        elif (not (xar_erl_env_rmap(env).get(hn) is None)):
            return None
        elif al_equal(hn, "not"):
            return (
                (
                    xar_erl_guard_safe_in_p(head(args), env, True)
                    if al_num_eq(xar_proper_list_len(args), 1)
                    else None
                )
                if al_truthy(bool_ctx)
                else None
            )
        elif al_truthy(xar_str_eq2(hn, "and", "or")):
            return (
                (xar_erl_guard_args_safe_in_p(args, env, True) if al_truthy(xar_proper_list_p(args)) else None)
                if al_truthy(bool_ctx)
                else None
            )
        elif (al_equal(hn, "null") or al_equal(hn, "pairp") or al_equal(hn, "vecp")):
            return (
                (
                    xar_erl_guard_safe_in_p(head(args), env, None)
                    if al_truthy(xar_atom_expr_p(head(args)))
                    else None
                )
                if al_num_eq(xar_proper_list_len(args), 1)
                else None
            )
        elif al_truthy(xar_erl_guard_unary_pred_p(hn)):
            return (
                xar_erl_guard_safe_in_p(head(args), env, None)
                if al_num_eq(xar_proper_list_len(args), 1)
                else None
            )
        elif (al_truthy(xar_erl_guard_op_p(hn)) and al_truthy(xar_proper_list_p(args))):
            return xar_erl_guard_args_safe_in_p(args, env, None)
        else:
            return None
    else:
        return None

# Check whether a `:when` guard expression can be emitted directly in an Erlang `when` clause without
# violating BEAM guard restrictions.
def xar_erl_guard_safe_p(expr, env):
    return xar_erl_guard_safe_in_p(expr, env, True)

# Render a boolean condition expression (always evaluates to true/false)
def xar_erl_cond_list(xs, env, stbl, acc):
    if (xs is None):
        return (reverse(acc), xar_erl_env_used(env))
    else:
        s, u1 = xar_erl_cond(head(xs), env, stbl)
        return xar_erl_cond_list(tail(xs), xar_erl_env_with_used(env, u1), stbl, cons(s, acc))

# Render an expression in Erlang boolean context using `not`/`andalso`/`orelse` and wrapping non-booleans in `al_truthy(...)`.
def xar_erl_cond(expr, env, stbl):
    hn = (str(head(expr)) if (pairp(expr) and symbolp(head(expr))) else "")
    local = al_bool((not (xar_erl_env_rmap(env).get(hn) is None)))
    args = (tail(expr) if pairp(expr) else None)
    n = xar_proper_list_len(args)
    if al_truthy(xar_t18_predicate_p(expr)):
        return xar_erl_expr(expr, env, stbl, None, 0)
    elif ((not al_truthy(local)) and al_equal(hn, "not") and al_num_eq(n, 1)):
        s, u1 = xar_erl_cond(head(args), env, stbl)
        return (("(not " + s + ")"), u1)
    elif ((not al_truthy(local)) and al_truthy(xar_str_eq2(hn, "and", "or")) and (n >= 2)):
        parts, u1 = xar_erl_cond_list(args, env, stbl, None)
        op = ("andalso" if al_equal(hn, "and") else "orelse")
        return (xar_fmt_bin_chain(parts, op, "    ", 96), u1)
    else:
        s, u1 = xar_erl_expr(expr, env, stbl, None, 0)
        if al_truthy(xar_erl_static_bool_p(expr, env)):
            return (s, u1)
        else:
            return (("al_truthy(" + s + ")"), u1)

# Render each operand of an `and`/`or` guard list in BEAM-legal Erlang `when` guard context.
def xar_erl_guard_expr_list(xs, env, stbl, acc):
    if (xs is None):
        return (reverse(acc), xar_erl_env_used(env))
    else:
        s, u1 = xar_erl_guard_expr(head(xs), env, stbl)
        return xar_erl_guard_expr_list(tail(xs), xar_erl_env_with_used(env, u1), stbl, cons(s, acc))

# Render a guard-safe expression in Erlang `when` context without ever calling local `al_truthy(...)`,
# using inline `((X =/= nil) andalso (X =/= false))` for non-statically-boolean subexpressions.
def xar_erl_guard_expr(expr, env, stbl):
    hn = (str(head(expr)) if (pairp(expr) and symbolp(head(expr))) else "")
    local = al_bool((not (xar_erl_env_rmap(env).get(hn) is None)))
    args = (tail(expr) if pairp(expr) else None)
    n = xar_proper_list_len(args)
    if ((not al_truthy(local)) and al_equal(hn, "not") and al_num_eq(n, 1)):
        s, u1 = xar_erl_guard_expr(head(args), env, stbl)
        return (("(not " + s + ")"), u1)
    elif ((not al_truthy(local)) and al_equal(hn, "and") and al_num_eq(n, 0)):
        return ("true", xar_erl_env_used(env))
    elif ((not al_truthy(local)) and al_equal(hn, "or") and al_num_eq(n, 0)):
        return ("false", xar_erl_env_used(env))
    elif ((not al_truthy(local)) and al_truthy(xar_str_eq2(hn, "and", "or")) and al_num_eq(n, 1)):
        return xar_erl_guard_expr(head(args), env, stbl)
    elif ((not al_truthy(local)) and al_truthy(xar_str_eq2(hn, "and", "or")) and (n >= 2)):
        parts, u1 = xar_erl_guard_expr_list(args, env, stbl, None)
        op = (" andalso " if al_equal(hn, "and") else " orelse ")
        return (("(" + string_join(parts, op) + ")"), u1)
    else:
        s, u1 = xar_erl_expr(expr, env, stbl, None, 0)
        if al_truthy(xar_erl_static_bool_p(expr, env)):
            return (s, u1)
        else:
            return (("((" + s + " =/= nil) andalso (" + s + " =/= false))"), u1)

# Compute the Cartesian expansion of a pattern argument list so nested `(or ...)` patterns flatten into separate Erlang clauses.
def xar_erl_pat_expand_list(pats, acc):
    if (not pairp(pats)):
        return [reverse(acc)]
    else:
        alts = xar_erl_expand_or_pat(head(pats))
        return xar_erl_pat_expand_list_alts(alts, tail(pats), acc, None)

# Helper folding each alternative of a head sub-pattern across the expanded tails of the remaining pattern arguments.
def xar_erl_pat_expand_list_alts(alts, rem, acc, out):
    if (alts is None):
        return out
    else:
        sub = xar_erl_pat_expand_list(rem, cons(head(alts), acc))
        return xar_erl_pat_expand_list_alts(tail(alts), rem, acc, xar_append_fast(out, sub))

# Flatten all branches of an `(or p1 p2 ...)` pattern into a single list of expanded alternative patterns.
def xar_erl_expand_or_list(xs, acc):
    if (xs is None):
        return acc
    else:
        return xar_erl_expand_or_list(tail(xs), xar_append_fast(acc, xar_erl_expand_or_pat(head(xs))))

# Expand any `(or ...)` sub-patterns inside an Alien pattern into a list of concrete patterns Erlang `case`/`receive` accepts.
def xar_erl_expand_or_pat(pat):
    if (not pairp(pat)):
        return [pat]
    elif (symbolp(head(pat)) and
        (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit")))):
        return [pat]
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("or")) and al_truthy(xar_proper_list_p(tail(pat)))):
        if (tail(pat) is None):
            return [sym("_")]
        else:
            return xar_erl_expand_or_list(tail(pat), None)
    elif (symbolp(head(pat)) and al_truthy(xar_proper_list_p(tail(pat)))):
        arg_lists = xar_erl_pat_expand_list(tail(pat), None)
        return xar_erl_prepend_head(head(pat), arg_lists, None)
    else:
        return [pat]

# Re-attach a constructor head symbol to each expanded argument tuple produced by `(or ...)` pattern expansion.
def xar_erl_prepend_head(hd, arg_lists, acc):
    if (arg_lists is None):
        return reverse(acc)
    else:
        return xar_erl_prepend_head(hd, tail(arg_lists), cons(cons(hd, head(arg_lists)), acc))

# Render a sequence of sub-patterns into Erlang patterns while threading pattern-local variable bindings for non-linear checks.
def xar_erl_pat_list(pats, env, stbl, is_adt, pvars, acc):
    if (not pairp(pats)):
        return (reverse(acc), env, pvars)
    else:
        ps, env1, pv1 = xar_erl_render_pat(head(pats), env, stbl, is_adt, pvars)
        return xar_erl_pat_list(tail(pats), env1, stbl, is_adt, pv1, cons(ps, acc))

# Render struct pattern fields as Erlang `#rec{field = Pat}` matches, omitting wildcard `_` slots.
def xar_erl_pat_struct_fields(fields, args, env, stbl, is_adt, pvars, kw, acc):
    if ((not pairp(fields)) or (not pairp(args))):
        return (reverse(acc), env, pvars)
    else:
        fname = xar_erl_atom_ident(str(head(fields)), kw)
        apat = head(args)
        if (symbolp(apat) and al_equal(str(apat), "_")):
            return xar_erl_pat_struct_fields(tail(fields), tail(args), env, stbl, is_adt, pvars, kw, acc)
        else:
            ps, env1, pv1 = xar_erl_render_pat(apat, env, stbl, is_adt, pvars)
            return xar_erl_pat_struct_fields(tail(fields), tail(args), env1, stbl, is_adt, pv1, kw, cons((fname + " = " + ps), acc))

# Render an Alien pattern (literals, variables, cons/list/vec, ADT tagged tuples, or `#record{}`) into native Erlang pattern syntax.
def xar_erl_render_pat(pat, env, stbl, is_adt, pvars):
    kw = xar_erl_env_kw(env)
    if (pat is None):
        return ("nil", env, pvars)
    elif al_eq(pat, True):
        return (("_" if al_truthy(is_adt) else "true"), env, pvars)
    elif numberp(pat):
        return (str(pat), env, pvars)
    elif f64p(pat):
        return (xar_erl_f64_lit(pat), env, pvars)
    elif stringp(pat):
        return (xar_erl_escape_str(pat), env, pvars)
    elif symbolp(pat):
        nm = str(pat)
        if al_equal(nm, "_"):
            return ("_", env, pvars)
        elif al_equal(nm, "nil"):
            return ("nil", env, pvars)
        elif al_equal(nm, "t"):
            return (("_" if al_truthy(is_adt) else "true"), env, pvars)
        elif al_truthy(xar_adt_zero_field_in_p(pat, env, stbl)):
            _ak, _bk, vmem, _tm = xar_resolve_adt_var(nm, env, stbl)
            return (("{" + xar_erl_adt_tag(vmem, kw) + "}"), env, pvars)
        elif (not (pvars.get(nm) is None)):
            return (pvars.get(nm), env, pvars)
        else:
            vnm, env1 = xar_erl_alloc_var(pat, env)
            return (vnm, env1, map_put(pvars, nm, vnm))
    elif (not pairp(pat)):
        return ("_", env, pvars)
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        return (xar_erl_render_quote((head(tail(pat)) if pairp(tail(pat)) else None), kw), env, pvars)
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("__xa_vec_lit"))):
        els, env1, pv1 = xar_erl_pat_list(tail(pat), env, stbl, is_adt, pvars, None)
        return (("{al_vec, [" + string_join(els, ", ") + "]}"), env1, pv1)
    elif symbolp(head(pat)):
        hn = str(head(pat))
        args = tail(pat)
        if (al_equal(hn, "cons") and al_num_eq(xar_proper_list_len(args), 2)):
            hs, env1, pv1 = xar_erl_render_pat(head(args), env, stbl, is_adt, pvars)
            ts, env2, pv2 = xar_erl_render_pat(head(tail(args)), env1, stbl, is_adt, pv1)
            return (("[" + hs + " | " + ts + "]"), env2, pv2)
        elif al_equal(hn, "list"):
            els, env1, pv1 = xar_erl_pat_list(args, env, stbl, is_adt, pvars, None)
            return (("[" + string_join(els, ", ") + "]"), env1, pv1)
        elif al_equal(hn, "vec"):
            els, env1, pv1 = xar_erl_pat_list(args, env, stbl, is_adt, pvars, None)
            return (("{al_vec, [" + string_join(els, ", ") + "]}"), env1, pv1)
        elif al_truthy(xar_adt_ctor_head_p(hn, env, stbl)):
            _ak, _bk, vmem, _tm = xar_resolve_adt_var(hn, env, stbl)
            els, env1, pv1 = xar_erl_pat_list(args, env, stbl, is_adt, pvars, None)
            tag = xar_erl_adt_tag(vmem, kw)
            if (els is None):
                return (("{" + tag + "}"), env1, pv1)
            else:
                return (("{" + tag + ", " + string_join(els, ", ") + "}"), env1, pv1)
        elif al_truthy(xar_stbl_has_in_p(hn, env, stbl)):
            rname = xar_erl_struct_rec_name(hn, env, stbl)
            fields = xar_stbl_get_fields_in(hn, env, stbl)
            fls, env1, pv1 = xar_erl_pat_struct_fields(fields, args, env, stbl, is_adt, pvars, kw, None)
            return (("#" + rname + "{" + string_join(fls, ", ") + "}"), env1, pv1)
        else:
            return ("_", env, pvars)
    else:
        return ("_", env, pvars)

# Render a list of argument expressions into Erlang expression strings while threading the used-variable set.
def xar_erl_expr_list(xs, env, stbl, acc):
    if (xs is None):
        return (reverse(acc), xar_erl_env_used(env))
    elif pairp(xs):
        s, u1 = xar_erl_expr(head(xs), env, stbl, None, 0)
        return xar_erl_expr_list(tail(xs), xar_erl_env_with_used(env, u1), stbl, cons(s, acc))
    else:
        s, u1 = xar_erl_expr(xs, env, stbl, None, 0)
        return (reverse(cons(s, acc)), u1)

# Left-fold rendered operands with an Erlang binary infix operator, parenthesizing each step to preserve Lisp precedence.
def xar_erl_fold_bin(op, vals, acc):
    if (vals is None):
        return acc
    else:
        return xar_erl_fold_bin(op, tail(vals), ("(" + acc + " " + op + " " + head(vals) + ")"))

# Expand 2+ comparison operands into pairwise Erlang `andalso`-chained comparisons.
def xar_erl_fold_cmp(op, vals, acc):
    if ((vals is None) or (tail(vals) is None)):
        if (acc is None):
            return "true"
        elif (tail(acc) is None):
            return head(acc)
        else:
            return ("(" + string_join(reverse(acc), " andalso ") + ")")
    else:
        return xar_erl_fold_cmp(op, tail(vals), cons(("(" + head(vals) + " " + op + " " + head(tail(vals)) + ")"), acc))

# Map Alien arithmetic and bitwise primitives to Erlang infix operators (`+`, `-`, `*`, `/`, `band`, `bor`, `bxor`, `bsl`, `bsr`).
def xar_erl_infix_op(hn):
    if (al_equal(hn, "+") or al_equal(hn, "fx+") or al_equal(hn, "f64+")):
        return "+"
    elif (al_equal(hn, "-") or al_equal(hn, "fx-") or al_equal(hn, "f64-")):
        return "-"
    elif (al_equal(hn, "*") or al_equal(hn, "fx*") or al_equal(hn, "f64*")):
        return "*"
    elif al_equal(hn, "f64/"):
        return "/"
    elif al_equal(hn, "fxand"):
        return "band"
    elif al_equal(hn, "fxor"):
        return "bor"
    elif al_equal(hn, "fxxor"):
        return "bxor"
    elif al_equal(hn, "fxshl"):
        return "bsl"
    elif al_equal(hn, "fxshr"):
        return "bsr"
    else:
        return None

# Map Alien ordering and equality primitives to Erlang comparison operators (`<`, `=<`, `>`, `>=`, `==`, `=:=`).
def xar_erl_cmp_op(hn):
    if (al_equal(hn, "<") or al_equal(hn, "fx<") or al_equal(hn, "f64<")):
        return "<"
    elif (al_equal(hn, "<=") or al_equal(hn, "fx<=") or al_equal(hn, "f64<=")):
        return "=<"
    elif (al_equal(hn, ">") or al_equal(hn, "fx>") or al_equal(hn, "f64>")):
        return ">"
    elif (al_equal(hn, ">=") or al_equal(hn, "fx>=") or al_equal(hn, "f64>=")):
        return ">="
    elif (al_equal(hn, "=") or al_equal(hn, "f64=")):
        return "=="
    elif (al_equal(hn, "fx=") or al_equal(hn, "eq") or al_equal(hn, "equal")):
        return "=:="
    else:
        return None

# Render sequence of expressions (progn / body). If in-seq is nil and >1 expr, wrap in begin..end.
def xar_erl_render_seq_items(exprs, env, stbl, lvl, acc):
    if (not pairp(exprs)):
        return (reverse(acc), xar_erl_env_used(env))
    else:
        is_last = al_bool((not pairp(tail(exprs))))
        s, u1 = xar_erl_expr(head(exprs), env, stbl, is_last, lvl)
        return xar_erl_render_seq_items(tail(exprs), xar_erl_env_with_used(env, u1), stbl, lvl, cons(s, acc))

# Render a sequence of expressions as comma-separated Erlang statements, wrapping multi-expression bodies in `begin ... end` when needed.
def xar_erl_render_body(exprs, env, stbl, in_seq, lvl):
    pad = xar_indent(lvl)
    if (not pairp(exprs)):
        return ("nil", xar_erl_env_used(env))
    elif (not pairp(tail(exprs))):
        return xar_erl_expr(head(exprs), env, stbl, in_seq, lvl)
    else:
        items, u1 = xar_erl_render_seq_items(exprs, env, stbl, (lvl if al_truthy(in_seq) else al_wrap((lvl + 1))), None)
        sep = (",\n" + xar_indent((lvl if al_truthy(in_seq) else al_wrap((lvl + 1)))))
        if al_truthy(in_seq):
            return (string_join(items, sep), u1)
        else:
            return (("begin\n" + xar_indent(al_wrap((lvl + 1))) + string_join(items, sep) + "\n" + pad + "end"), u1)

# let / par-let (parallel RHS evaluation in outer-env, fresh LHS vars)
def xar_erl_let_prep(bnds, outer_env, bind_env, stbl, lvl, acc):
    if (bnds is None):
        return (reverse(acc), bind_env)
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        rstr, u1 = xar_erl_expr(rhs, xar_erl_env_with_used(outer_env, xar_erl_env_used(bind_env)), stbl, None, lvl)
        benv1 = xar_erl_env_with_used(bind_env, u1)
        sym_2, _ht, _ty = xar_split_let_lhs(lhs)
        nm, benv2 = xar_erl_alloc_var(sym_2, benv1)
        return xar_erl_let_prep(tail(bnds), outer_env, benv2, stbl, lvl, cons((nm + " = " + rstr), acc))

# Render `(let ...)` / `(par-let ...)` in Erlang by evaluating RHS forms in the outer scope before binding fresh LHS variables.
def xar_erl_render_let(bnds, body, is_par, env, stbl, in_seq, lvl):
    if ((bnds is None) or (not al_truthy(xar_proper_list_p(bnds)))):
        return xar_erl_render_body(body, env, stbl, in_seq, lvl)
    else:
        ilvl = (lvl if al_truthy(in_seq) else al_wrap((lvl + 1)))
        assigns, env2 = xar_erl_let_prep(bnds, env, env, stbl, ilvl, None)
        bstr, u2 = xar_erl_render_body(body, env2, stbl, True, ilvl)
        pad = xar_indent(ilvl)
        sep = (",\n" + pad)
        cmt = (("% par-let\n" + pad) if al_truthy(is_par) else "")
        seq = (cmt + string_join(assigns, sep) + sep + bstr)
        if al_truthy(in_seq):
            return (seq, u2)
        else:
            return (("begin\n" + pad + seq + "\n" + xar_indent(lvl) + "end"), u2)

# let* (sequential bindings)
def xar_erl_letstar_loop(bnds, env, stbl, lvl, acc):
    if (bnds is None):
        return (reverse(acc), env)
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        rstr, u1 = xar_erl_expr(rhs, env, stbl, None, lvl)
        env1 = xar_erl_env_with_used(env, u1)
        sym_2, _ht, _ty = xar_split_let_lhs(lhs)
        nm, env2 = xar_erl_alloc_var(sym_2, env1)
        return xar_erl_letstar_loop(tail(bnds), env2, stbl, lvl, cons((nm + " = " + rstr), acc))

# Render sequential `(let* ...)` bindings in Erlang, wrapping in `begin ... end` when outside a statement sequence.
def xar_erl_render_letstar(bnds, body, env, stbl, in_seq, lvl):
    if ((bnds is None) or (not al_truthy(xar_proper_list_p(bnds)))):
        return xar_erl_render_body(body, env, stbl, in_seq, lvl)
    else:
        ilvl = (lvl if al_truthy(in_seq) else al_wrap((lvl + 1)))
        assigns, env2 = xar_erl_letstar_loop(bnds, env, stbl, ilvl, None)
        bstr, u2 = xar_erl_render_body(body, env2, stbl, True, ilvl)
        pad = xar_indent(ilvl)
        sep = (",\n" + pad)
        seq = (string_join(assigns, sep) + sep + bstr)
        if al_truthy(in_seq):
            return (seq, u2)
        else:
            return (("begin\n" + pad + seq + "\n" + xar_indent(lvl) + "end"), u2)

# bind / mv-let (multiple values via {values, A, B, ...})
def xar_erl_bind_vars_loop(vars, env, acc):
    if (vars is None):
        return (reverse(acc), env)
    else:
        sym_2, _ht, _ty = xar_split_let_lhs(head(vars))
        nm, env1 = xar_erl_alloc_var(sym_2, env)
        return xar_erl_bind_vars_loop(tail(vars), env1, cons(nm, acc))

# Render `(mv-let ...)` / `(bind ...)` in Erlang by pattern-matching single results or `{values, ...}` tuples.
def xar_erl_render_mvlet(vars, prod, body, env, stbl, in_seq, lvl):
    ilvl = (lvl if al_truthy(in_seq) else al_wrap((lvl + 1)))
    pstr, u1 = xar_erl_expr(prod, env, stbl, None, ilvl)
    env1 = xar_erl_env_with_used(env, u1)
    if ((vars is None) or (not al_truthy(xar_proper_list_p(vars)))):
        bstr, u2 = xar_erl_render_body(body, env1, stbl, True, ilvl)
        pad = xar_indent(ilvl)
        seq = ("_ = " + pstr + ",\n" + pad + bstr)
        if al_truthy(in_seq):
            return (seq, u2)
        else:
            return (("begin\n" + pad + seq + "\n" + xar_indent(lvl) + "end"), u2)
    else:
        vnames, env2 = xar_erl_bind_vars_loop(vars, env1, None)
        bstr, u2 = xar_erl_render_body(body, env2, stbl, True, ilvl)
        pad = xar_indent(ilvl)
        lhs = (head(vnames) if (tail(vnames) is None) else ("{values, " + string_join(vnames, ", ") + "}"))
        seq = (lhs + " = " + pstr + ",\n" + pad + bstr)
        if al_truthy(in_seq):
            return (seq, u2)
        else:
            return (("begin\n" + pad + seq + "\n" + xar_indent(lvl) + "end"), u2)

# if / cond (using case ... of true -> ...; false -> ... end so ANY expression is valid!)
# Cap Erlang nested-case indentation at 200 levels (800 spaces, above all real files) to prevent O(N^2) space DoS.
# local
def xar_erl_indent(lvl: int) -> str:
    return xar_indent((200 if (lvl > 200) else lvl))

# Tail-recursively prepend elements of REVS in reverse order onto TAIL.
# local
def xar_erl_rev_append(revs: XarStrlist, tail_2: XarStrlist) -> XarStrlist:
    if (revs is None):
        return tail_2
    else:
        return xar_erl_rev_append(tail(revs), cons(head(revs), tail_2))

def xar_erl_fmt_branch(cpad, head_2, bstr, blvl):
    if al_truthy(xar_str_contains_p(bstr, "\n")):
        return (cpad + head_2 + " ->\n" + xar_erl_indent(blvl) + bstr)
    else:
        return (cpad + head_2 + " -> " + bstr)

# True when `(cond . cls)` is guaranteed to emit a multi-line `case ... of\n...\nend` expression.
# local
def xar_erl_cond_multiline_p(cls, env) -> bool:
    if (not pairp(cls)):
        return None
    elif (not pairp(head(cls))):
        return xar_erl_cond_multiline_p(tail(cls), env)
    else:
        tst = head(head(cls))
        return al_bool((not ((al_eq(tst, True) and (xar_erl_env_rmap(env).get("t") is None)) or
            (al_eq(tst, sym("else")) and (xar_erl_env_rmap(env).get("else") is None)) or
            (pairp(tst) and al_eq(head(tst), sym("quote")) and al_eq(head(tail(tst)), True)))))

# Push an Erlang `if` branch (`true`/`false`), unpacking nested `if`/multiline `cond` in O(1) stack.
# local
def xar_erl_push_if_branch(cpad: str, head_2: str, expr, blvl: int, env, rest):
    ip = xar_if_parts(expr)
    if (not (ip is None)):
        return cons(
            [sym("raw"), (cpad + head_2 + " ->\n" + xar_erl_indent(blvl))],
            cons([sym("if-node"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), blvl], rest)
        )
    elif (pairp(expr) and
        symbolp(head(expr)) and
        al_eq(head(expr), sym("cond")) and
        al_truthy(xar_erl_cond_multiline_p(tail(expr), env))):
        return cons(
            [sym("raw"), (cpad + head_2 + " ->\n" + xar_erl_indent(blvl))],
            cons([sym("cond-node"), tail(expr), blvl], rest)
        )
    else:
        return cons([sym("branch"), cpad, head_2, expr, blvl], rest)

# Tail-recursively render arbitrarily deep nested Erlang `if`/`cond` expressions in O(1) stack and O(N) time.
# local
def xar_erl_ifcond_loop(work, env, stbl, acc):
    if (work is None):
        return (bytes_concat(reverse(acc)), xar_erl_env_used(env))
    else:
        fr = head(work)
        rem = tail(work)
        tag = al_at(fr, 0)
        if al_eq(tag, sym("raw")):
            return xar_erl_ifcond_loop(rem, env, stbl, cons(al_at(fr, 1), acc))
        elif al_eq(tag, sym("branch")):
            bstr, u1 = xar_erl_expr(al_at(fr, 3), env, stbl, True, al_at(fr, 4))
            return xar_erl_ifcond_loop(rem, xar_erl_env_with_used(env, u1), stbl, cons(xar_erl_fmt_branch(al_at(fr, 1), al_at(fr, 2), bstr, al_at(fr, 4)), acc))
        elif al_eq(tag, sym("body")):
            es = al_at(fr, 1)
            lvl = al_at(fr, 2)
            if (pairp(es) and (tail(es) is None)):
                e = head(es)
                ip = xar_if_parts(e)
                if (not (ip is None)):
                    return xar_erl_ifcond_loop(cons([sym("if-node"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), lvl], rem), env, stbl, acc)
                elif (pairp(e) and symbolp(head(e)) and al_eq(head(e), sym("cond"))):
                    return xar_erl_ifcond_loop(cons([sym("cond-node"), tail(e), lvl], rem), env, stbl, acc)
                else:
                    bstr, u1 = xar_erl_render_body(es, env, stbl, True, lvl)
                    return xar_erl_ifcond_loop(rem, xar_erl_env_with_used(env, u1), stbl, cons(bstr, acc))
            else:
                bstr, u1 = xar_erl_render_body(es, env, stbl, True, lvl)
                return xar_erl_ifcond_loop(rem, xar_erl_env_with_used(env, u1), stbl, cons(bstr, acc))
        elif al_eq(tag, sym("if-node")):
            tst = al_at(fr, 1)
            thn = al_at(fr, 2)
            els = al_at(fr, 3)
            lvl = al_at(fr, 4)
            cstr, u1 = xar_erl_cond(tst, env, stbl)
            env1 = xar_erl_env_with_used(env, u1)
            blvl = al_wrap((lvl + 2))
            pad = xar_erl_indent(lvl)
            cpad = xar_erl_indent(al_wrap((lvl + 1)))
            w1 = xar_erl_push_if_branch(cpad, "false", els, blvl, env1, cons([sym("raw"), ("\n" + pad + "end")], rem))
            w2 = xar_erl_push_if_branch(cpad, "true", thn, blvl, env1, cons([sym("raw"), ";\n"], w1))
            return xar_erl_ifcond_loop(w2, env1, stbl, cons(("case " + xar_indent_cont(cstr, pad) + " of\n"), acc))
        else:
            clauses = al_at(fr, 1)
            lvl = al_at(fr, 2)
            if (not pairp(clauses)):
                return xar_erl_ifcond_loop(rem, env, stbl, cons("nil", acc))
            else:
                cl = head(clauses)
                crem = tail(clauses)
                if (not pairp(cl)):
                    return xar_erl_ifcond_loop(cons([sym("cond-node"), crem, lvl], rem), env, stbl, acc)
                else:
                    test = head(cl)
                    body = tail(cl)
                    if ((al_eq(test, True) and (xar_erl_env_rmap(env).get("t") is None)) or
                        (al_eq(test, sym("else")) and (xar_erl_env_rmap(env).get("else") is None)) or
                        (pairp(test) and al_eq(head(test), sym("quote")) and al_eq(head(tail(test)), True))):
                        if (body is None):
                            return xar_erl_ifcond_loop(rem, env, stbl, cons("true", acc))
                        else:
                            return xar_erl_ifcond_loop(cons([sym("body"), body, lvl], rem), env, stbl, acc)
                    elif (body is None):
                        ts, u1 = xar_erl_expr(test, env, stbl, None, 0)
                        vnm, env1 = xar_erl_fresh_tmp("AlCond", xar_erl_env_with_used(env, u1))
                        pad = xar_erl_indent(lvl)
                        cpad = xar_erl_indent(al_wrap((lvl + 1)))
                        return xar_erl_ifcond_loop(cons([sym("cond-node"), crem, al_wrap((lvl + 1))], cons([sym("raw"), ("\n" + pad + "end")], rem)), env1, stbl, cons(
                            ("case " + ts + " of\n" + cpad + vnm + " when " + vnm + " =/= nil, " + vnm + " =/= false -> " + vnm + ";\n" + cpad + "_ -> "),
                            acc
                        ))
                    else:
                        cstr, u1 = xar_erl_cond(test, env, stbl)
                        env1 = xar_erl_env_with_used(env, u1)
                        clvl = al_wrap((lvl + 1))
                        pad = xar_erl_indent(lvl)
                        cpad = xar_erl_indent(al_wrap((lvl + 1)))
                        return xar_erl_ifcond_loop(cons(
                            [sym("body"), body, clvl],
                            cons(
                                [sym("raw"), (";\n" + cpad + "false -> ")],
                                cons([sym("cond-node"), crem, clvl], cons([sym("raw"), ("\n" + pad + "end")], rem))
                            )
                        ), env1, stbl, cons(("case " + xar_indent_cont(cstr, pad) + " of\n" + cpad + "true -> "), acc))

# Render `(if ...)` as an Erlang `case <cond> of true -> ...; false -> ... end` in O(1) stack and O(N) time.
def xar_erl_render_if(tst, thn, els, env, stbl, lvl):
    return xar_erl_ifcond_loop([[sym("if-node"), tst, thn, els, lvl]], env, stbl, None)

# Render `(cond ...)` clauses as nested Erlang `case` expressions in O(1) stack and O(N) time.
def xar_erl_render_cond_loop(clauses, env, stbl, lvl):
    return xar_erl_ifcond_loop([[sym("cond-node"), clauses, lvl]], env, stbl, None)

# Format an Erlang delimited list or argument list (never emitting a trailing comma) aligned to indent LVL.
def xar_erl_fmt_delim(open: str, close: str, items: XarStrlist, lvl: int, limit: int) -> str:
    return xar_indent_cont(xar_fmt_delim(open, close, items, "    ", None, limit), xar_erl_indent(lvl))

# Find the index right after the last non-static-bool operand in an `and`/`or` list (O(N), tail-recursive).
# local
def xar_erl_bool_tail_start(xs, env, idx: int, last_nb: int) -> int:
    if (not pairp(xs)):
        return al_wrap((last_nb + 1))
    else:
        nxt = (last_nb if al_truthy(xar_erl_static_bool_p(head(xs), env)) else idx)
        return xar_erl_bool_tail_start(tail(xs), env, al_wrap((idx + 1)), nxt)

# Assemble outer multiline `and`/`or` frames in O(N) using prefix/reversed-suffix lists and one bytes-concat.
# local
def xar_erl_andor_ml_fold(frames, mid: str, pfxs: XarStrlist, rev_sfxs: XarStrlist) -> str:
    if (frames is None):
        return bytes_concat(append(pfxs, cons(mid, reverse(rev_sfxs))))
    else:
        fr = head(frames)
        kind = fr[0]
        a = fr[1]
        b = fr[2]
        pad = fr[3]
        cpad = fr[4]
        bpad = fr[5]
        if al_eq(kind, sym("and")):
            return xar_erl_andor_ml_fold(tail(frames), mid, cons(("case " + xar_indent_cont(a, pad) + " of\n" + cpad + "true ->\n" + bpad), pfxs), cons((";\n" + cpad + "false -> nil\n" + pad + "end"), rev_sfxs))
        else:
            return xar_erl_andor_ml_fold(tail(frames), mid, cons(
                ("case " + a + " of\n" + cpad + b + " when " + b + " =/= nil, " + b + " =/= false -> " + b + ";\n" + cpad + "_ ->\n" + bpad),
                pfxs
            ), cons(("\n" + pad + "end"), rev_sfxs))

# Tail-recursively fold inner `and`/`or` frames inline while <= 96 chars with no newline, then switch to O(N) multiline assembly.
# local
def xar_erl_andor_fold(frames, acc: str) -> str:
    if (frames is None):
        return acc
    else:
        fr = head(frames)
        kind = fr[0]
        a = fr[1]
        b = fr[2]
        pad = fr[3]
        cpad = fr[4]
        bpad = fr[5]
        can_inline = (al_bool((al_len(acc) <= 96)) and al_bool((string_find(acc, "\n", 0) < 0)))
        inline = (
            (
                ("case " + a + " of true -> " + acc + "; false -> nil end")
                if al_eq(kind, sym("and"))
                else ("case " + a + " of " + b + " when " + b + " =/= nil, " + b + " =/= false -> " + b + "; _ -> " + acc + " end")
            )
            if al_truthy(can_inline)
            else ""
        )
        if (al_truthy(can_inline) and (al_len(inline) <= 96) and (string_find(inline, "\n", 0) < 0)):
            return xar_erl_andor_fold(tail(frames), inline)
        else:
            pfx = (
                ("case " + xar_indent_cont(a, pad) + " of\n" + cpad + "true ->\n" + bpad)
                if al_eq(kind, sym("and"))
                else ("case " + a + " of\n" + cpad + b + " when " + b + " =/= nil, " + b + " =/= false -> " + b + ";\n" + cpad + "_ ->\n" + bpad)
            )
            sfx = (
                (";\n" + cpad + "false -> nil\n" + pad + "end")
                if al_eq(kind, sym("and"))
                else ("\n" + pad + "end")
            )
            return xar_erl_andor_ml_fold(tail(frames), acc, [pfx], [sfx])

# Tail-recursively evaluate `and`/`or` operands left-to-right and collect wrapper frames.
# local
def xar_erl_andor_fwd(hn: str, args, env, stbl, lvl: int, idx: int, bt_start: int, frames):
    pad = xar_erl_indent(lvl)
    cpad = xar_erl_indent(al_wrap((lvl + 1)))
    bpad = xar_erl_indent(al_wrap((lvl + 2)))
    if (not pairp(args)):
        return (xar_erl_andor_fold(frames, ("true" if al_equal(hn, "and") else "nil")), xar_erl_env_used(env))
    elif (not pairp(tail(args))):
        s, u1 = xar_erl_expr(head(args), env, stbl, None, lvl)
        return (xar_erl_andor_fold(frames, s), u1)
    elif (idx >= bt_start):
        parts, u1 = xar_erl_expr_list(args, env, stbl, None)
        op = ("andalso" if al_equal(hn, "and") else "orelse")
        s = xar_indent_cont(xar_fmt_bin_chain(parts, op, "    ", 96), pad)
        return (xar_erl_andor_fold(frames, s), u1)
    elif al_equal(hn, "and"):
        cstr, u1 = xar_erl_cond(head(args), env, stbl)
        return xar_erl_andor_fwd(hn, tail(args), xar_erl_env_with_used(env, u1), stbl, al_wrap((lvl + 2)), al_wrap((idx + 1)), bt_start, cons([sym("and"), cstr, "", pad, cpad, bpad], frames))
    else:
        fstr, u1 = xar_erl_expr(head(args), env, stbl, None, lvl)
        vnm, env1 = xar_erl_fresh_tmp("AlOr", xar_erl_env_with_used(env, u1))
        return xar_erl_andor_fwd(hn, tail(args), env1, stbl, al_wrap((lvl + 2)), al_wrap((idx + 1)), bt_start, cons([sym("or"), fstr, vnm, pad, cpad, bpad], frames))

# and / or in value position (preserves Alien deciding-operand semantics)
def xar_erl_render_andor(hn, args, env, stbl, lvl):
    fargs = xar_flatten_andor_args(hn, args, env)
    bt_start = xar_erl_bool_tail_start(fargs, env, 0, -1)
    return xar_erl_andor_fwd(hn, fargs, env, stbl, lvl, 0, bt_start, None)

# case (Alien multi-key equality dispatch)
def xar_erl_case_guard_list(vnm, keys, kw, acc):
    if (not pairp(keys)):
        return string_join(reverse(acc), "; ")
    else:
        return xar_erl_case_guard_list(vnm, tail(keys), kw, cons((vnm + " =:= " + xar_erl_render_quote(head(keys), kw)), acc))

# Render `(case ...)` datum arms into Erlang `case` clauses, using `when V =:= ...` guards for multi-key clauses and stopping at defaults.
def xar_erl_render_case_clauses(clauses, env, stbl, lvl, has_def, acc):
    if ((not pairp(clauses)) or al_truthy(has_def)):
        cpad = xar_indent(al_wrap((lvl + 1)))
        final_acc = (acc if al_truthy(has_def) else cons((cpad + "_ -> nil"), acc))
        return (reverse(final_acc), xar_erl_env_used(env))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_erl_render_case_clauses(rem, env, stbl, lvl, has_def, acc)
        else:
            kpat = head(cl)
            body = ([None] if (tail(cl) is None) else tail(cl))
            cpad = xar_indent(al_wrap((lvl + 1)))
            kw = xar_erl_env_kw(env)
            if al_truthy(xar_case_default_p(kpat)):
                bstr, u1 = xar_erl_render_body(body, env, stbl, True, al_wrap((lvl + 1)))
                return xar_erl_render_case_clauses(None, xar_erl_env_with_used(env, u1), stbl, lvl, True, cons((cpad + "_ -> " + bstr), acc))
            elif (xar_case_keys(kpat) is None):
                return xar_erl_render_case_clauses(rem, env, stbl, lvl, None, acc)
            else:
                keys = xar_case_keys(kpat)
                if (tail(keys) is None):
                    klit = xar_erl_render_quote(head(keys), kw)
                    bstr, u1 = xar_erl_render_body(body, env, stbl, True, al_wrap((lvl + 1)))
                    return xar_erl_render_case_clauses(rem, xar_erl_env_with_used(env, u1), stbl, lvl, None, cons((cpad + klit + " -> " + bstr), acc))
                else:
                    vnm, env1 = xar_erl_fresh_tmp("AlCase", env)
                    grd = xar_erl_case_guard_list(vnm, keys, kw, None)
                    bstr, u1 = xar_erl_render_body(body, env1, stbl, True, al_wrap((lvl + 1)))
                    return xar_erl_render_case_clauses(rem, xar_erl_env_with_used(env1, u1), stbl, lvl, None, cons((cpad + vnm + " when " + grd + " -> " + bstr), acc))

# Render `(case ...)` as an Erlang `case <scrut> of ... end` expression, falling back to `nil` when clauses are empty.
def xar_erl_render_case(scrut, clauses, env, stbl, lvl):
    sstr, u1 = xar_erl_expr(scrut, env, stbl, None, 0)
    env1 = xar_erl_env_with_used(env, u1)
    pad = xar_indent(lvl)
    if (clauses is None):
        return (("begin _ = " + sstr + ", nil end"), u1)
    else:
        cls, u2 = xar_erl_render_case_clauses(clauses, env1, stbl, lvl, None, None)
        return (("case " + sstr + " of\n" + string_join(cls, ";\n") + "\n" + pad + "end"), u2)

# match (Alien structural/ADT pattern matching with :when guards and or-patterns)
def xar_erl_pat_is_wild_p(pat, env, stbl, is_adt):
    if al_eq(pat, sym("_")):
        return True
    elif al_eq(pat, sym("else")):
        return True
    elif (al_truthy(is_adt) and al_eq(pat, True)):
        return True
    elif symbolp(pat):
        nm = str(pat)
        return (
            al_bool((not al_equal(nm, "nil"))) and
            (
                al_bool((not al_equal(nm, "t"))) and
                al_bool((not al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))))
            )
        )
    else:
        return None

# Emit Erlang `case` clauses for each expanded pattern alternative, placing guard-safe `:when` tests in `when` and user-call guards in body fallbacks.
def xar_erl_render_match_alts(alts, has_g, guard, body, rem_clauses, env, stbl, is_adt, lvl, acc):
    if (alts is None):
        return (acc, xar_erl_env_used(env))
    else:
        pat = head(alts)
        cpad = xar_indent(al_wrap((lvl + 1)))
        pstr, env1, _pv = xar_erl_render_pat(pat, env, stbl, is_adt, {})
        if (not al_truthy(has_g)):
            bstr, u2 = xar_erl_render_body(body, env1, stbl, True, al_wrap((lvl + 1)))
            return xar_erl_render_match_alts(tail(alts), has_g, guard, body, rem_clauses, xar_erl_env_with_used(env, u2), stbl, is_adt, lvl, cons((cpad + pstr + " -> " + bstr), acc))
        elif al_truthy(xar_erl_guard_safe_p(guard, env1)):
            gstr, u2 = xar_erl_guard_expr(guard, env1, stbl)
            bstr, u3 = xar_erl_render_body(body, xar_erl_env_with_used(env1, u2), stbl, True, al_wrap((lvl + 1)))
            return xar_erl_render_match_alts(tail(alts), has_g, guard, body, rem_clauses, xar_erl_env_with_used(env, u3), stbl, is_adt, lvl, cons((cpad + pstr + " when " + gstr + " -> " + bstr), acc))
        else:
            gstr, u2 = xar_erl_cond(guard, env1, stbl)
            env2 = xar_erl_env_with_used(env1, u2)
            bstr, u3 = xar_erl_render_body(body, env2, stbl, True, al_wrap((lvl + 2)))
            vnm, env3 = xar_erl_fresh_tmp("AlVal", xar_erl_env_with_used(env, u3))
            fstr, u4 = (
    ("nil", xar_erl_env_used(env3))
    if (rem_clauses is None)
    else xar_erl_render_match_on_var(vnm, rem_clauses, env3, stbl, is_adt, al_wrap((lvl + 2)))
)
            pbind = (vnm if al_equal(pstr, "_") else (pstr + " = " + vnm))
            bpad = xar_indent(al_wrap((lvl + 2)))
            cl_s = (cpad + pbind + " ->\n" + bpad + "case " + gstr + " of\n" + bpad + "    true -> " + bstr + ";\n" + bpad + "    false -> " + fstr + "\n" + bpad + "end")
            return xar_erl_render_match_alts(tail(alts), has_g, guard, body, rem_clauses, xar_erl_env_with_used(env, u4), stbl, is_adt, lvl, cons(cl_s, acc))

# Walk `(match ...)` clauses expanding `(or ...)` patterns, stopping after an unguarded wildcard, and appending `_ -> nil` if non-exhaustive.
def xar_erl_render_match_clauses(clauses, env, stbl, is_adt, lvl, has_wild, acc):
    if ((not pairp(clauses)) or al_truthy(has_wild)):
        cpad = xar_indent(al_wrap((lvl + 1)))
        final_acc = (acc if al_truthy(has_wild) else cons((cpad + "_ -> nil"), acc))
        return (reverse(final_acc), xar_erl_env_used(env))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_erl_render_match_clauses(rem, env, stbl, is_adt, lvl, has_wild, acc)
        else:
            pat, has_g, guard, raw_body = xar_split_match_clause(cl)
            body = ([None] if (raw_body is None) else raw_body)
            alts = xar_erl_expand_or_pat(pat)
            wild_now = (xar_erl_pat_is_wild_p(pat, env, stbl, is_adt) if (not al_truthy(has_g)) else None)
            acc1, u1 = xar_erl_render_match_alts(alts, has_g, guard, body, rem, env, stbl, is_adt, lvl, acc)
            return xar_erl_render_match_clauses((None if al_truthy(wild_now) else rem), xar_erl_env_with_used(env, u1), stbl, is_adt, lvl, wild_now, acc1)

# Emit a fallback `case Var of ... end` over remaining match clauses when a non-guard-safe `:when` predicate evaluates false.
def xar_erl_render_match_on_var(vnm, clauses, env, stbl, is_adt, lvl):
    pad = xar_indent(lvl)
    cls, u1 = xar_erl_render_match_clauses(clauses, env, stbl, is_adt, lvl, None, None)
    return (("case " + vnm + " of\n" + string_join(cls, ";\n") + "\n" + pad + "end"), u1)

# Render `(match ...)` as a native Erlang `case` expression with ADT-aware pattern matching and `:when` guards.
def xar_erl_render_match(scrut, clauses, env, stbl, lvl):
    sstr, u1 = xar_erl_expr(scrut, env, stbl, None, 0)
    env1 = xar_erl_env_with_used(env, u1)
    pad = xar_indent(lvl)
    if (clauses is None):
        return (("begin _ = " + sstr + ", nil end"), u1)
    else:
        is_adt = xar_match_adt_in_p(clauses, env1, stbl)
        cls, u2 = xar_erl_render_match_clauses(clauses, env1, stbl, is_adt, lvl, None, None)
        return (("case " + sstr + " of\n" + string_join(cls, ";\n") + "\n" + pad + "end"), u2)

# recv-match -> native Erlang `receive ... after ... end`!
def xar_erl_find_wild_clause(clauses, env, stbl, is_adt):
    if (not pairp(clauses)):
        return None
    else:
        cl = head(clauses)
        if pairp(cl):
            pat, has_g, _g, raw_body = xar_split_match_clause(cl)
            if ((not al_truthy(has_g)) and al_truthy(xar_erl_pat_is_wild_p(pat, env, stbl, is_adt))):
                if (raw_body is None):
                    return [None]
                else:
                    return raw_body
            else:
                return xar_erl_find_wild_clause(tail(clauses), env, stbl, is_adt)
        else:
            return xar_erl_find_wild_clause(tail(clauses), env, stbl, is_adt)

# Emit Erlang `receive` clauses for expanded `recv-match` patterns, falling back to a body check when a `:when` guard calls user functions.
def xar_erl_render_recv_alts(alts, has_g, guard, body, wild_body, env, stbl, is_adt, lvl, acc):
    if (alts is None):
        return (acc, xar_erl_env_used(env))
    else:
        pat = head(alts)
        cpad = xar_indent(al_wrap((lvl + 1)))
        pstr, env1, _pv = xar_erl_render_pat(pat, env, stbl, is_adt, {})
        if (not al_truthy(has_g)):
            bstr, u2 = xar_erl_render_body(body, env1, stbl, True, al_wrap((lvl + 1)))
            return xar_erl_render_recv_alts(tail(alts), has_g, guard, body, wild_body, xar_erl_env_with_used(env, u2), stbl, is_adt, lvl, cons((cpad + pstr + " -> " + bstr), acc))
        elif al_truthy(xar_erl_guard_safe_p(guard, env1)):
            gstr, u2 = xar_erl_guard_expr(guard, env1, stbl)
            bstr, u3 = xar_erl_render_body(body, xar_erl_env_with_used(env1, u2), stbl, True, al_wrap((lvl + 1)))
            return xar_erl_render_recv_alts(tail(alts), has_g, guard, body, wild_body, xar_erl_env_with_used(env, u3), stbl, is_adt, lvl, cons((cpad + pstr + " when " + gstr + " -> " + bstr), acc))
        else:
            gstr, u2 = xar_erl_cond(guard, env1, stbl)
            env2 = xar_erl_env_with_used(env1, u2)
            bstr, u3 = xar_erl_render_body(body, env2, stbl, True, al_wrap((lvl + 2)))
            fstr, u4 = (
    xar_erl_render_body(wild_body, xar_erl_env_with_used(env, u3), stbl, True, al_wrap((lvl + 2)))
    if (not (wild_body is None))
    else ("error(invalid_message)", u3)
)
            bpad = xar_indent(al_wrap((lvl + 2)))
            cl_s = (cpad + pstr + " ->\n" + bpad + "case " + gstr + " of\n" + bpad + "    true -> " + bstr + ";\n" + bpad + "    false -> " + fstr + "\n" + bpad + "end")
            return xar_erl_render_recv_alts(tail(alts), has_g, guard, body, wild_body, xar_erl_env_with_used(env, u4), stbl, is_adt, lvl, cons(cl_s, acc))

# Walk `recv-match` pattern clauses, expanding `(or ...)` patterns and rendering each into Erlang `receive` arms.
def xar_erl_render_recv_clauses(clauses, wild_body, env, stbl, is_adt, lvl, acc):
    if (not pairp(clauses)):
        return (reverse(acc), xar_erl_env_used(env))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_erl_render_recv_clauses(rem, wild_body, env, stbl, is_adt, lvl, acc)
        else:
            pat, has_g, guard, raw_body = xar_split_match_clause(cl)
            body = ([None] if (raw_body is None) else raw_body)
            alts = xar_erl_expand_or_pat(pat)
            acc1, u1 = xar_erl_render_recv_alts(alts, has_g, guard, body, wild_body, env, stbl, is_adt, lvl, acc)
            return xar_erl_render_recv_clauses(rem, wild_body, xar_erl_env_with_used(env, u1), stbl, is_adt, lvl, acc1)

# Render `(recv-match ...)` as a native Erlang `receive ... [after Timeout -> ...] end` block.
def xar_erl_render_recv_match(args, env, stbl, lvl):
    pcls, has_after, to_e, abody = xar_split_recv_clauses(args, None)
    if ((pcls is None) and (not al_truthy(has_after))):
        return ("nil", xar_erl_env_used(env))
    else:
        is_adt = xar_match_adt_in_p(pcls, env, stbl)
        wild_body = xar_erl_find_wild_clause(pcls, env, stbl, is_adt)
        pad = xar_indent(lvl)
        cpad = xar_indent(al_wrap((lvl + 1)))
        cls, u1 = xar_erl_render_recv_clauses(pcls, wild_body, env, stbl, is_adt, lvl, None)
        env1 = xar_erl_env_with_used(env, u1)
        pstr = ("" if (cls is None) else ("\n" + string_join(cls, ";\n")))
        if (not al_truthy(has_after)):
            return (("receive" + pstr + "\n" + pad + "end"), u1)
        else:
            tstr, u2 = xar_erl_expr(to_e, env1, stbl, None, 0)
            astr, u3 = xar_erl_render_body(abody, xar_erl_env_with_used(env1, u2), stbl, True, al_wrap((lvl + 1)))
            return (("receive" + pstr + "\n" + pad + "after " + tstr + " ->\n" + cpad + astr + "\n" + pad + "end"), u3)

# Pair alternating key/value expressions into `K => V` entries for an Erlang `#{...}` map literal.
def xar_erl_map_pairs(vals: XarStrlist, acc: XarStrlist) -> XarStrlist:
    if (vals is None):
        return reverse(acc)
    else:
        k = head(vals)
        v = al_list_head_or(tail(vals), "nil")
        rem = (tail(tail(vals)) if pairp(tail(vals)) else None)
        return xar_erl_map_pairs(rem, cons((k + " => " + v), acc))

# Render `(spawn fn [args])` as an Erlang `spawn(fun() -> ... end)` expression, unboxing literal `(list ...)` arg lists directly.
def xar_erl_render_spawn(args, env, stbl):
    n = xar_proper_list_len(args)
    if al_num_eq(n, 0):
        return ("spawn(fun() -> nil end)", xar_erl_env_used(env))
    elif al_num_eq(n, 1):
        fn_e = head(args)
        if (symbolp(fn_e) and (xar_erl_env_rmap(env).get(str(fn_e)) is None)):
            return (("spawn(fun() -> " + xar_erl_resolve_call_target(str(fn_e), env, stbl) + "() end)"), xar_erl_env_used(env))
        else:
            fs, u1 = xar_erl_expr(fn_e, env, stbl, None, 0)
            return (("spawn(fun() -> (" + fs + ")() end)"), u1)
    else:
        fn_e = head(args)
        alst = head(tail(args))
        if (pairp(alst) and
            symbolp(head(alst)) and
            al_eq(head(alst), sym("list")) and
            al_truthy(xar_proper_list_p(tail(alst)))):
            avals, u1 = xar_erl_expr_list(tail(alst), env, stbl, None)
            if (symbolp(fn_e) and (xar_erl_env_rmap(env).get(str(fn_e)) is None)):
                return (("spawn(fun() -> " + xar_erl_resolve_call_target(str(fn_e), env, stbl) + "(" + string_join(avals, ", ") + ") end)"), u1)
            else:
                fs, u2 = xar_erl_expr(fn_e, xar_erl_env_with_used(env, u1), stbl, None, 0)
                return (("spawn(fun() -> (" + fs + ")(" + string_join(avals, ", ") + ") end)"), u2)
        else:
            fs, u1 = xar_erl_expr(fn_e, env, stbl, None, 0)
            as_, u2 = xar_erl_expr(alst, xar_erl_env_with_used(env, u1), stbl, None, 0)
            return (("spawn(fun() -> al_apply(" + fs + ", " + as_ + ") end)"), u2)

# Render any Alien expression to Erlang syntax (atoms, vars, zero-field ADTs, `defvar` thunks, `fun f/n` refs, higher-order calls) threading used vars.
def xar_erl_expr(expr, env, stbl, in_seq, lvl):
    kw = xar_erl_env_kw(env)
    u = xar_erl_env_used(env)
    if al_truthy(xar_t18_marker_p(expr)):
        return (xar_t18_expr(expr, env, stbl, "erl"), u)
    elif (expr is None):
        return ("nil", u)
    elif (al_eq(expr, True) and (xar_erl_env_rmap(env).get("t") is None)):
        return ("true", u)
    elif numberp(expr):
        return (str(expr), u)
    elif f64p(expr):
        return (xar_erl_f64_lit(expr), u)
    elif stringp(expr):
        return (xar_erl_escape_str(expr), u)
    elif symbolp(expr):
        raw = str(expr)
        lhit = xar_erl_env_rmap(env).get(raw)
        if (not (lhit is None)):
            return (lhit, u)
        elif al_equal(raw, "nil"):
            return ("nil", u)
        elif al_equal(raw, "t"):
            return ("true", u)
        elif al_truthy(xar_adt_zero_field_in_p(expr, env, stbl)):
            _ak, _bk, vmem, _tm = xar_resolve_adt_var(raw, env, stbl)
            return (("{" + xar_erl_adt_tag(vmem, kw) + "}"), u)
        elif (not (xar_erl_lookup_var_def(raw, env) is None)):
            return ((xar_erl_lookup_var_def(raw, env) + "()"), u)
        elif (not (xar_erl_lookup_fun_entry(raw, env, stbl) is None)):
            fe = xar_erl_lookup_fun_entry(raw, env, stbl)
            return (("fun " + head(fe) + "/" + str(tail(fe))), u)
        else:
            return (xar_erl_atom_lit(raw, kw), u)
    elif (not pairp(expr)):
        return (xar_erl_escape_str(format_sexp(expr)), u)
    elif (not symbolp(head(expr))):
        fs, u1 = xar_erl_expr(head(expr), env, stbl, None, 0)
        avals, u2 = xar_erl_expr_list(tail(expr), xar_erl_env_with_used(env, u1), stbl, None)
        return (("(" + fs + ")(" + string_join(avals, ", ") + ")"), u2)
    else:
        return xar_erl_call_expr(expr, env, stbl, in_seq, lvl)

# Render one `xar-cge-m-cond` dispatch row as `pre` + comma-joined Erlang arguments + `suf`, threading used vars.
# local
def xar_erl_m_call(pre, suf, args, env, stbl):
    avals, u1 = xar_erl_expr_list(args, env, stbl, None)
    return ((pre + string_join(avals, ", ") + suf), u1)

# Render actor, higher-order and control calls while threading used variables.
# local
def xar_erl_render_control_call(hn: str, args, n: int, env, stbl, lvl: int, kw, u):
    return xar_cge_m_cond(
        hn,
        n,
        xar_erl_m_call(args, env, stbl),
        "self"(0, "self"),
        (al_equal(hn, "spawn"))(xar_erl_render_spawn(args, env, stbl)),
        (("erlang:monitor(process, ")(")"))(1, "monitor"),
        "erlang:demonitor"(1, "demonitor"),
        (al_equal(hn, "send") and al_bool(al_num_eq(n, 2)))(
            (
                lambda p, u1:
                    (
                        lambda m, u2:
                            (("(" + p + " ! " + m + ")"), u2)
                    )(*(xar_erl_expr(head(tail(args)), xar_erl_env_with_used(env, u1), stbl, None, 0)))
            )(*(xar_erl_expr(head(args), env, stbl, None, 0)))
        ),
        (al_equal(hn, "recv") and al_bool(al_num_eq(n, 0)))(
            (
                lambda mv, env1:
                    (("receive " + mv + " -> " + mv + " end"), xar_erl_env_used(env1))
            )(*(xar_erl_fresh_tmp("AlMsg", env)))
        ),
        (al_equal(hn, "recv-timeout") and al_bool(al_num_eq(n, 1)))(
            (
                lambda ms, u1:
                    (
                        lambda mv, env1:
                            (("receive " + mv + " -> " + mv + " after " + ms + " -> nil end"), xar_erl_env_used(env1))
                    )(*(xar_erl_fresh_tmp("AlMsg", xar_erl_env_with_used(env, u1))))
            )(*(xar_erl_expr(head(args), env, stbl, None, 0)))
        ),
        (al_equal(hn, "recv-match"))(xar_erl_render_recv_match(args, env, stbl, lvl)),
        (al_equal(hn, "lambda"))(
            (
                lambda params, rest:
                    (
                        lambda _has_ret, _ret_ty, body:
                            (
                                lambda pnames, _pt, _pr, _pu, env1:
                                    (
                                        lambda bstr, u1:
                                            (("fun(" + string_join(pnames, ", ") + ") -> " + bstr + " end"), u1)
                                    )(*(xar_erl_render_body(body, env1, stbl, True, al_wrap((lvl + 1)))))
                            )(*(xar_erl_bind_params_ex(params, None, env, stbl, None, None, None, None)))
                    )(*(xar_split_defun_body(rest)))
            )((head(args) if pairp(args) else None), (tail(args) if (pairp(args) and pairp(tail(args))) else [None]))
        ),
        (al_equal(hn, "funcall") and al_bool((n >= 1)))(
            (
                lambda fs, u1:
                    (
                        lambda avals0, u2:
                            (
                                lambda fcall, avals:
                                    ((fcall + "(" + string_join(avals, ", ") + ")"), u2)
                            )((
                                    fs
                                    if (symbolp(head(args)) and (not (xar_erl_env_rmap(env).get(str(head(args))) is None)))
                                    else ("(" + fs + ")")
                                ), xar_erl_pack_rest_args(avals0, xar_lamvar_call_k(head(args), stbl)))
                    )(*(xar_erl_expr_list(tail(args), xar_erl_env_with_used(env, u1), stbl, None)))
            )(*(xar_erl_expr(head(args), env, stbl, None, 0)))
        ),
        "al_apply"(2, "apply"),
        (al_equal(hn, "values"))(
            (
                lambda avals, u1:
                    (("{values}", u1) if (avals is None) else ((head(avals), u1) if (tail(avals) is None) else (("{values, " + string_join(avals, ", ") + "}"), u1)))
            )(*(xar_erl_expr_list(args, env, stbl, None)))
        ),
        (al_equal(hn, "error"))(
            (
                lambda avals, u1:
                    (("error(alien_error)", u1) if (avals is None) else ((("error(" + head(avals) + ")"), u1) if (tail(avals) is None) else (("error({" + string_join(avals, ", ") + "})"), u1)))
            )(*(xar_erl_expr_list(args, env, stbl, None)))
        ),
        (al_equal(hn, "catch-return"))(
            (
                lambda cbody:
                    (
                        lambda bstr, u1:
                            (
                                lambda rv, env1:
                                    (
                                        lambda pad, cpad:
                                            (("try\n" + cpad + bstr + "\n" + pad + "catch\n" + cpad + "throw:{al_return, " + rv + "} -> " + rv + "\n" + pad + "end"), xar_erl_env_used(env1))
                                    )(xar_indent(lvl), xar_indent(al_wrap((lvl + 1))))
                            )(*(xar_erl_fresh_tmp("AlRv", xar_erl_env_with_used(env, u1))))
                    )(*(xar_erl_render_body(cbody, env, stbl, True, al_wrap((lvl + 1)))))
            )(([None] if (args is None) else args))
        ),
        (al_equal(hn, "return-val"))(
            (
                lambda vstr, u1:
                    (("throw({al_return, " + vstr + "})"), u1)
            )(*((("nil", u) if (args is None) else xar_erl_expr(head(args), env, stbl, None, 0))))
        ),
        (al_equal(hn, "future") and al_bool((n >= 1)))(
            (
                lambda bstr, u1:
                    (("al_future(fun() -> " + bstr + " end)"), u1)
            )(*(xar_erl_render_body(args, env, stbl, True, al_wrap((lvl + 1)))))
        ),
        "al_force"(1, "force"),
        (al_equal(hn, "futurep") and al_bool(al_num_eq(n, 1)))(
            (
                lambda xs, u1:
                    (
                        (("(is_tuple(" + xs + ") andalso element(1, " + xs + ") =:= al_future)"), u1)
                        if al_truthy(xar_atom_expr_p(head(args)))
                        else (("al_futurep(" + xs + ")"), u1)
                    )
            )(*(xar_erl_expr(head(args), env, stbl, None, 0)))
        ),
        "al_try"(1, "xa-try"),
        (al_equal(hn, "setq") and (al_bool(al_num_eq(n, 2)) and symbolp(head(args))))(
            (
                lambda katom:
                    (
                        lambda vs, u1:
                            (
                                lambda tv, env1:
                                    (("begin " + tv + " = " + vs + ", _ = put(" + katom + ", " + tv + "), " + tv + " end"), xar_erl_env_used(env1))
                            )(*(xar_erl_fresh_tmp("AlSet", xar_erl_env_with_used(env, u1))))
                    )(*(xar_erl_expr(head(tail(args)), env, stbl, None, 0)))
            )(xar_erl_atom_lit(str(head(args)), kw))
        ),
        (al_equal(hn, "while") and al_bool((n >= 1)))(
            (
                lambda cs, u1:
                    (
                        lambda bs, u2:
                            (("al_while(fun() -> " + cs + " end, fun() -> " + bs + " end)"), u2)
                    )(*(xar_erl_render_body(([None] if (tail(args) is None) else tail(args)), xar_erl_env_with_used(env, u1), stbl, True, al_wrap((lvl + 1)))))
            )(*(xar_erl_cond(head(args), env, stbl)))
        ),
        t(xar_erl_render_numeric_call(hn, args, n, env, stbl, lvl, kw, u))
    )

# Render arithmetic and predicates before considering collections and user calls.
# local
def xar_erl_render_numeric_call(hn: str, args, n: int, env, stbl, lvl: int, kw, u):
    return xar_cge_m_cond(
        hn,
        n,
        xar_erl_m_call(args, env, stbl),
        (al_bool((n >= 2)) if al_truthy(xar_str_eq2(hn, "/", "fx/")) else None)(
            (
                lambda avals, u1:
                    (
                        lambda res:
                            ((("al_wrap(" + res + ")") if al_equal(hn, "fx/") else res), u1)
                    )(xar_render_helper_fold("al_div", tail(avals), head(avals)))
            )(*(xar_erl_expr_list(args, env, stbl, None)))
        ),
        (al_bool((n >= 2)) if al_truthy(xar_str_eq2(hn, "mod", "fxmod")) else None)(
            (
                lambda avals, u1:
                    (xar_render_helper_fold("al_mod", tail(avals), head(avals)), u1)
            )(*(xar_erl_expr_list(args, env, stbl, None)))
        ),
        (al_bool((not (xar_erl_infix_op(hn) is None))))(
            (
                lambda op, wrap:
                    ((("0", u) if (al_equal(hn, "+") or al_equal(hn, "fx+") or al_equal(hn, "f64+")) else (("1", u) if (al_equal(hn, "*") or al_equal(hn, "fx*") or al_equal(hn, "f64*")) else ("0", u))) if al_num_eq(n, 0) else ((
                        lambda a0, u1:
                            ((
                                lambda r:
                                    ((("al_wrap(" + r + ")") if al_truthy(wrap) else r), u1)
                            )(("(-" + xar_wrap_recv(a0) + ")")) if (al_equal(hn, "-") or al_equal(hn, "fx-") or al_equal(hn, "f64-")) else (a0, u1))
                    )(*(xar_erl_expr(head(args), env, stbl, None, 0))) if al_num_eq(n, 1) else ((
                        lambda a0, u1:
                            (
                                lambda a1_ast:
                                    (
                                        lambda a1, u2:
                                            (
                                                lambda rhs:
                                                    (
                                                        lambda r:
                                                            ((("al_wrap(" + r + ")") if al_truthy(wrap) else r), u2)
                                                    )(("(" + a0 + " " + op + " " + rhs + ")"))
                                            )((a1 if (numberp(a1_ast) and (a1_ast >= 0) and (a1_ast <= 63)) else ("(" + a1 + " band 63)")))
                                    )(*(xar_erl_expr(a1_ast, xar_erl_env_with_used(env, u1), stbl, None, 0)))
                            )(head(tail(args)))
                    )(*(xar_erl_expr(head(args), env, stbl, None, 0))) if (al_truthy(xar_str_eq2(hn, "fxshl", "fxshr")) and al_num_eq(n, 2)) else (
                        lambda avals, u1:
                            (
                                lambda r:
                                    ((("al_wrap(" + r + ")") if al_truthy(wrap) else r), u1)
                            )(xar_erl_fold_bin(op, tail(avals), head(avals)))
                    )(*(xar_erl_expr_list(args, env, stbl, None))))))
            )(xar_erl_infix_op(hn), xar_fx_wrap_op_p(hn))
        ),
        (al_bool((not (xar_erl_cmp_op(hn) is None))))(
            (
                lambda op:
                    (
                        ("true", u)
                        if (n < 2)
                        else (
                            lambda avals, u1:
                                (xar_erl_fold_cmp(op, avals, None), u1)
                        )(*(xar_erl_expr_list(args, env, stbl, None)))
                    )
            )(xar_erl_cmp_op(hn))
        ),
        (al_equal(hn, "null") and al_bool(al_num_eq(n, 1)))(
            (
                lambda a0, u1:
                    (
                        (("(" + a0 + " =:= nil orelse " + a0 + " =:= [])"), u1)
                        if al_truthy(xar_atom_expr_p(head(args)))
                        else (("al_null(" + a0 + ")"), u1)
                    )
            )(*(xar_erl_expr(head(args), env, stbl, None, 0)))
        ),
        (al_equal(hn, "pairp") and al_bool(al_num_eq(n, 1)))(
            (
                lambda a0, u1:
                    (
                        (("(is_list(" + a0 + ") andalso " + a0 + " =/= [])"), u1)
                        if al_truthy(xar_atom_expr_p(head(args)))
                        else (("al_pairp(" + a0 + ")"), u1)
                    )
            )(*(xar_erl_expr(head(args), env, stbl, None, 0)))
        ),
        "is_number"(1, "numberp"),
        "is_float"(1, "f64p"),
        "is_atom"(1, "symbolp"),
        "is_list"(1, "stringp"),
        "is_map"(1, "mapp"),
        "is_pid"(1, "pidp"),
        "al_vecp"(1, "pvecp"),
        (
            (
                al_equal(hn, "vecp") or
                (
                    al_equal(hn, "i64-vecp") or
                    (
                        al_equal(hn, "f64-vecp") or
                        (al_equal(hn, "f32-vecp") or (al_equal(hn, "i32-vecp") or al_equal(hn, "u8-vecp")))
                    )
                )
            ) and
            al_bool(al_num_eq(n, 1))
        )(
            (
                lambda a0, u1:
                    (
                        (("(is_tuple(" + a0 + ") andalso element(1, " + a0 + ") =:= al_vec)"), u1)
                        if al_truthy(xar_atom_expr_p(head(args)))
                        else (("al_vecp(" + a0 + ")"), u1)
                    )
            )(*(xar_erl_expr(head(args), env, stbl, None, 0)))
        ),
        t(xar_erl_render_collection_call(hn, args, n, env, stbl, lvl, kw, u))
    )

# Render collections, conversions, ADT constructors and the final scoped call fallback.
# local
def xar_erl_render_collection_call(hn: str, args, n: int, env, stbl, lvl: int, kw, u):
    return xar_cge_m_cond(
        hn,
        n,
        xar_erl_m_call(args, env, stbl),
        (al_equal(hn, "cons") and al_bool(al_num_eq(n, 2)))(
            (
                lambda cnt, hs, tail_2:
                    (
                        (
                            lambda hstrs, u1:
                                (
                                    (("[" + string_join(hstrs, ", ") + "]"), u1)
                                    if ((tail_2 is None) or
                                        (pairp(tail_2) and
                                            symbolp(head(tail_2)) and
                                            al_eq(head(tail_2), sym("quote")) and
                                            (head(tail(tail_2)) is None)))
                                    else (
                                        lambda tl, u2:
                                            (xar_wrap_cons_chain("al_cons(", ", ", ")", hstrs, tl), u2)
                                    )(*(xar_erl_expr(tail_2, xar_erl_env_with_used(env, u1), stbl, None, 0)))
                                )
                        )(*(xar_erl_expr_list(hs, env, stbl, None)))
                        if (cnt >= 16)
                        else (
                            lambda h, u1:
                                (
                                    lambda tl_ast:
                                        ((("[" + h + "]"), u1) if ((tl_ast is None) or
                                            (pairp(tl_ast) and
                                                symbolp(head(tl_ast)) and
                                                al_eq(head(tl_ast), sym("quote")) and
                                                (head(tail(tl_ast)) is None))) else ((
                                            lambda tl, u2:
                                                (("[" + h + " | " + tl + "]"), u2)
                                        )(*(xar_erl_expr(tl_ast, xar_erl_env_with_used(env, u1), stbl, None, 0))) if (pairp(tl_ast) and
                                            symbolp(head(tl_ast)) and
                                            al_truthy(xar_str_eq2(str(head(tl_ast)), "list", "cons"))) else (
                                            lambda tl, u2:
                                                (("al_cons(" + h + ", " + tl + ")"), u2)
                                        )(*(xar_erl_expr(tl_ast, xar_erl_env_with_used(env, u1), stbl, None, 0)))))
                                )(head(tail(args)))
                        )(*(xar_erl_expr(head(args), env, stbl, None, 0)))
                    )
            )(*(xar_peel_cons_chain(cons(sym("cons"), args), env, None, 0)))
        ),
        "al_car"(1, "car"),
        "al_cdr"(1, "cdr"),
        "al_car(al_cdr("("))")(1, "cadr"),
        "al_cdr(al_cdr("("))")(1, "cddr"),
        (al_equal(hn, "list"))(
            (
                lambda avals, u1:
                    (xar_erl_fmt_delim("[", "]", avals, lvl, 100), u1)
            )(*(xar_erl_expr_list(args, env, stbl, None)))
        ),
        (al_equal(hn, "vec"))(
            (
                lambda avals, u1:
                    (xar_erl_fmt_delim("al_vec([", "])", avals, lvl, 100), u1)
            )(*(xar_erl_expr_list(args, env, stbl, None)))
        ),
        "al_nth"(2, "nth"),
        "lists:reverse"(1, "reverse"),
        (al_equal(hn, "append") and al_bool(al_num_eq(n, 2)))(
            (
                lambda a, u1:
                    (
                        lambda b, u2:
                            (("(" + a + " ++ " + b + ")"), u2)
                    )(*(xar_erl_expr(head(tail(args)), xar_erl_env_with_used(env, u1), stbl, None, 0)))
            )(*(xar_erl_expr(head(args), env, stbl, None, 0)))
        ),
        (al_equal(hn, "make-map") and al_bool(al_num_eq(n, 0)))(("#{}", u)),
        (al_equal(hn, "map"))(
            (
                ("#{}", u)
                if (args is None)
                else (
                    lambda avals, u1:
                        (("#{" + string_join(xar_erl_map_pairs(avals, None), ", ") + "}"), u1)
                )(*(xar_erl_expr_list(args, env, stbl, None)))
            )
        ),
        (al_bool(al_num_eq(n, 2)) if al_truthy(xar_str_eq2(hn, "map-get", "get")) else None)(
            (
                lambda m, u1:
                    (
                        lambda k, u2:
                            (("maps:get(" + k + ", " + m + ", nil)"), u2)
                    )(*(xar_erl_expr(head(tail(args)), xar_erl_env_with_used(env, u1), stbl, None, 0)))
            )(*(xar_erl_expr(head(args), env, stbl, None, 0)))
        ),
        "al_map_get_or"(3, "map-get-or", "get-or"),
        "al_map_fold"(3, "map-fold"),
        "al_vec_get_or"(3, "vec-get-or", "pvec-get-or"),
        "al_list_head_or"(2, "list-head-or"),
        "al_try_parse_lisp"(1, "try-parse-lisp"),
        (al_bool(al_num_eq(n, 2)) if al_truthy(xar_str_eq2(hn, "map-has", "has")) else None)(
            (
                lambda m, u1:
                    (
                        lambda k, u2:
                            (("maps:is_key(" + k + ", " + m + ")"), u2)
                    )(*(xar_erl_expr(head(tail(args)), xar_erl_env_with_used(env, u1), stbl, None, 0)))
            )(*(xar_erl_expr(head(args), env, stbl, None, 0)))
        ),
        (al_equal(hn, "map-put") and al_bool(al_num_eq(n, 3)))(
            (
                lambda avals, u1:
                    (("maps:put(" + head(tail(avals)) + ", " + head(tail(tail(avals))) + ", " + head(avals) + ")"), u1)
            )(*(xar_erl_expr_list(args, env, stbl, None)))
        ),
        "al_put"(3, "put"),
        (al_bool(al_num_eq(n, 2)) if al_truthy(xar_str_eq2(hn, "map-del", "del")) else None)(
            (
                lambda m, u1:
                    (
                        lambda k, u2:
                            (("maps:remove(" + k + ", " + m + ")"), u2)
                    )(*(xar_erl_expr(head(tail(args)), xar_erl_env_with_used(env, u1), stbl, None, 0)))
            )(*(xar_erl_expr(head(args), env, stbl, None, 0)))
        ),
        "maps:keys"(1, "map-keys"),
        (xar_str_eq2(hn, "string-append", "cat"))(
            (
                lambda avals, u1:
                    (("\"\"", u1) if (avals is None) else ((head(avals), u1) if (tail(avals) is None) else (("(" + string_join(avals, " ++ ") + ")"), u1)))
            )(*(xar_erl_expr_list(args, env, stbl, None)))
        ),
        "al_str"(1, "str", "number-to-string", "symbol-to-string"),
        "al_int"(1, "int", "string-to-number"),
        (al_equal(hn, "f64") and al_bool(al_num_eq(n, 1)))(
            (
                lambda a0_ast:
                    (
                        ((str(a0_ast) + ".0"), u)
                        if (numberp(a0_ast) and (a0_ast >= -9223372036854775808) and (a0_ast <= 9223372036854775807))
                        else (lambda a0, u1: (("al_f64(" + a0 + ")"), u1))(*(xar_erl_expr(a0_ast, env, stbl, None, 0)))
                    )
            )(head(args))
        ),
        "trunc"(1, "f64->int"),
        "math:floor"(1, "f64-floor"),
        "math:ceil"(1, "f64-ceil"),
        "al_f64_trunc"(1, "f64-trunc"),
        "al_str"(1, "f64->str"),
        "al_sym"(1, "string-to-symbol", "sym"),
        "string:lowercase"(1, "string-downcase"),
        "al_len"(
            1,
            "string-length",
            "vec-len",
            "pvec-len",
            "map-len",
            "length",
            "slice-len",
            "i64-vec-len",
            "f64-vec-len",
            "f32-vec-len",
            "i32-vec-len",
            "u8-vec-len",
            "len"
        ),
        "al_at"(
            2,
            "at",
            "vec-ref",
            "pvec-ref",
            "char-code-at",
            "byte",
            "i64-vec-ref",
            "f64-vec-ref",
            "f32-vec-ref",
            "i32-vec-ref",
            "u8-vec-ref"
        ),
        "al_sub"(3, "sub", "slice", "substring"),
        "al_vec"(
            1,
            "i64-vec-from-list",
            "f64-vec-from-list",
            "f32-vec-from-list",
            "i32-vec-from-list",
            "u8-vec-from-list"
        ),
        "al_vec(lists:duplicate("("))")(
            2,
            "vec-make",
            "i64-vec-make",
            "f64-vec-make",
            "f32-vec-make",
            "i32-vec-make",
            "u8-vec-make"
        ),
        "al_vec_sum"(1, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"),
        (xar_t21a_erl_call_p(hn, env, stbl))(xar_t21a_erl_call(hn, args, env, stbl)),
        (xar_adt_ctor_head_p(hn, env, stbl))(
            (
                lambda _ak, _bk, vmem, _tm:
                    (
                        lambda avals, u1:
                            (
                                lambda tag:
                                    (
                                        (("{" + tag + "}"), u1)
                                        if (avals is None)
                                        else (("{" + tag + ", " + string_join(avals, ", ") + "}"), u1)
                                    )
                            )(xar_erl_adt_tag(vmem, kw))
                    )(*(xar_erl_expr_list(args, env, stbl, None)))
            )(*(xar_resolve_adt_var(hn, env, stbl)))
        ),
        t(
            (
                lambda target, vk:
                    (
                        lambda avals, u1:
                            (
                                lambda fvals:
                                    (xar_erl_fmt_delim((target + "("), ")", fvals, lvl, 100), u1)
                            )((avals if (vk is None) else xar_erl_pack_var_args(avals, vk, None)))
                    )(*(xar_erl_expr_list(args, env, stbl, None)))
            )(xar_erl_resolve_call_target(hn, env, stbl), xar_erl_lookup_var_macro(hn, env, stbl))
        )
    )

# Resolve Erlang local call shadowing and syntactic forms before runtime calls.
def xar_erl_call_expr(expr, env, stbl, in_seq, lvl):
    hd = head(expr)
    args = tail(expr)
    hn = str(hd)
    n = xar_proper_list_len(args)
    kw = xar_erl_env_kw(env)
    u = xar_erl_env_used(env)
    lhit = xar_erl_env_rmap(env).get(hn)
    return xar_cge_m_cond(
        hn,
        n,
        xar_erl_m_call(args, env, stbl),
        (al_equal(hn, "__xar_t15_call"))(xar_t15_erl_render_call(args, env, stbl, lvl)),
        (al_equal(hn, "__xar_t15_generic"))(xar_t15_erl_render_generic(args, env, stbl, lvl)),
        (al_equal(hn, "__xar_t18b_dyn_pack"))(xar_t18b_erl_dyn_pack(args, env, stbl)),
        (al_equal(hn, "__xar_t18b_dyn_call"))(xar_t18b_erl_dyn_call(args, env, stbl)),
        (al_equal(hn, "__xar_t21_vecop"))(xar_t21_render_erl(args, env, stbl)),
        (al_bool((not al_truthy(xar_special_head_p(hn)))) and al_bool((not (lhit is None))))(
            (
                lambda avals0, u1:
                    (
                        lambda avals:
                            ((lhit + "(" + string_join(avals, ", ") + ")"), u1)
                    )(xar_erl_pack_rest_args(avals0, xar_lamvar_call_k(hd, stbl)))
            )(*(xar_erl_expr_list(args, env, stbl, None)))
        ),
        (al_equal(hn, "quote"))(
            ((
                xar_indent_cont(xar_erl_render_quote(head(args), kw), xar_indent(lvl))
                if pairp(args)
                else "nil"
            ), u)
        ),
        (al_equal(hn, "quasiquote"))((xar_erl_render_qq(head(args), env, stbl) if pairp(args) else ("nil", u))),
        (al_equal(hn, "__xa_vec_lit"))(
            (
                lambda cnt, inner:
                    (
                        (
                            lambda is_, u1:
                                (xar_repeat_wrap("al_vec([", "])", cnt, is_), u1)
                        )(*(xar_erl_expr(inner, env, stbl, None, 0)))
                        if (cnt >= 2)
                        else (
                            lambda avals, u1:
                                (xar_erl_fmt_delim("al_vec([", "])", avals, lvl, 100), u1)
                        )(*(xar_erl_expr_list(args, env, stbl, None)))
                    )
            )(*(xar_peel_singleton_vec(expr, 0)))
        ),
        (al_equal(hn, "->>"))(xar_erl_expr(xar_desugar_thread(args, env), env, stbl, in_seq, lvl)),
        (al_equal(hn, "if"))(
            (
                ("nil", u)
                if (n < 2)
                else xar_erl_render_if(head(args), head(tail(args)), (head(tail(tail(args))) if (n >= 3) else None), env, stbl, lvl)
            )
        ),
        (al_equal(hn, "cond"))(xar_erl_render_cond_loop(args, env, stbl, lvl)),
        (xar_str_eq2(hn, "and", "or"))(xar_erl_render_andor(hn, args, env, stbl, lvl)),
        (al_equal(hn, "not") and al_bool(al_num_eq(n, 1)))((lambda s, u1: (("(not " + s + ")"), u1))(*(xar_erl_cond(head(args), env, stbl)))),
        (xar_str_eq2(hn, "let", "par-let"))(
            (
                ("nil", u)
                if (not pairp(args))
                else xar_erl_render_let(head(args), ([None] if (tail(args) is None) else tail(args)), al_equal(hn, "par-let"), env, stbl, in_seq, lvl)
            )
        ),
        (al_equal(hn, "let*"))(
            (
                ("nil", u)
                if (not pairp(args))
                else xar_erl_render_letstar(head(args), ([None] if (tail(args) is None) else tail(args)), env, stbl, in_seq, lvl)
            )
        ),
        (xar_str_eq2(hn, "bind", "mv-let"))(
            (
                ("nil", u)
                if (n < 2)
                else xar_erl_render_mvlet(head(args), head(tail(args)), ([None] if (tail(tail(args)) is None) else tail(tail(args))), env, stbl, in_seq, lvl)
            )
        ),
        (al_equal(hn, "progn"))(xar_erl_render_body(args, env, stbl, in_seq, lvl)),
        (al_equal(hn, "with-arena"))(
            (
                lambda ilvl:
                    (
                        lambda bstr, u1:
                            (
                                (("% with-arena\n" + xar_indent(ilvl) + bstr), u1)
                                if al_truthy(in_seq)
                                else (("begin\n" + xar_indent(ilvl) + "% with-arena\n" + xar_indent(ilvl) + bstr + "\n" + xar_indent(lvl) + "end"), u1)
                            )
                    )(*(xar_erl_render_body(args, env, stbl, True, ilvl)))
            )((lvl if al_truthy(in_seq) else al_wrap((lvl + 1))))
        ),
        (al_equal(hn, "case"))(
            (
                ("nil", u)
                if (not pairp(args))
                else xar_erl_render_case(head(args), tail(args), env, stbl, lvl)
            )
        ),
        (al_equal(hn, "match"))(
            (
                ("nil", u)
                if (not pairp(args))
                else xar_erl_render_match(head(args), tail(args), env, stbl, lvl)
            )
        ),
        t(xar_erl_render_control_call(hn, args, n, env, stbl, lvl, kw, u))
    )

# Render `requires` or `ensures` contract predicates as indented `al_assert(..., kind)` Erlang expressions.
def xar_erl_render_asserts(exprs, kind, env, stbl, acc):
    if (exprs is None):
        return (reverse(acc), xar_erl_env_used(env))
    else:
        cs, u1 = xar_erl_cond(head(exprs), env, stbl)
        return xar_erl_render_asserts(tail(exprs), kind, xar_erl_env_with_used(env, u1), stbl, cons(("    al_assert(" + cs + ", \"" + kind + "\")"), acc))

