# [Alien pure view (python) | 280 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Lowercased head name of a record type form (`"record"`, `"!record"` or the Wave-T18 borrow `"&record"`), else nil, so callers can test a raw
# annotation without parsing it.
def xa_rec_head_name(typ):
    if (pairp(typ) and symbolp(head(typ)) and (not (head(typ) is None))):
        s = string_downcase(str(head(typ)))
        if (al_equal(s, "record") or al_equal(s, "!record") or al_equal(s, "&record")):
            return s
        else:
            return None
    else:
        return None

# True when a raw type annotation is a `(record ...)`, `(!record ...)` or `(&record ...)` form.
def xa_rec_type_p(typ):
    return al_bool((not (xa_rec_head_name(typ) is None)))

# True when a raw type annotation is the unique (FBIP) record form `(!record ...)`.
def xa_rec_unique_p(typ):
    return al_equal(xa_rec_head_name(typ), "!record")

# True for every byte a record key may carry: printable, and none of the reader's delimiters, so a key always
# survives the canonical `format-sexp` round trip unchanged.
def xa_rec_key_byte_ok_p(c):
    return (
        al_bool((c > 32)) and
        (
            al_bool((c < 127)) and
            (
                al_bool((not al_equal(c, 40))) and
                (
                    al_bool((not al_equal(c, 41))) and
                    (
                        al_bool((not al_equal(c, 124))) and
                        (
                            al_bool((not al_equal(c, 34))) and
                            (
                                al_bool((not al_equal(c, 39))) and
                                (
                                    al_bool((not al_equal(c, 59))) and
                                    (al_bool((not al_equal(c, 96))) and al_bool((not al_equal(c, 92))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Scans the bytes of a key name from index `i`, failing on the first byte `xa-rec-key-byte-ok-p` rejects.
def xa_rec_key_chars_ok_p(s, i):
    if (i >= al_len(s)):
        return True
    elif al_truthy(xa_rec_key_byte_ok_p(al_at(s, i))):
        return xa_rec_key_chars_ok_p(s, (i + 1))
    else:
        return None

# Print name of a keyword symbol usable as a record key (`:host`), else nil. The reader already folded the
# case, so the name is the exact runtime key.
def xa_rec_kw_name(x):
    if (symbolp(x) and (not (x is None)) and (not al_eq(x, True))):
        s = str(x)
        if ((al_len(s) >= 2) and al_equal(al_at(s, 0), 58) and al_truthy(xa_rec_key_chars_ok_p(s, 1))):
            return s
        else:
            return None
    else:
        return None

# True when symbol `x` is spelled `nm` (case-insensitively), used for the `&open` and `:opt` markers.
def xa_rec_sym_is_p(x, nm):
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), nm)))

# Byte-wise lexicographic `<` on strings, the canonical field order (no string comparison builtin exists in
# Stage-0).
def xa_rec_str_lt(a, b):
    return xa_rec_str_lt_at(a, b, 0)

# Worker of `xa-rec-str-lt` comparing from byte `i`.
def xa_rec_str_lt_at(a, b, i):
    if (i >= al_len(b)):
        return None
    elif (i >= al_len(a)):
        return True
    elif (al_at(a, i) < al_at(b, i)):
        return True
    elif (al_at(a, i) > al_at(b, i)):
        return None
    else:
        return xa_rec_str_lt_at(a, b, (i + 1))

# Inserts field `f` (`(key req rawT)`) into the key-sorted field list `xs`, rebuilding the prefix in `pre`.
def xa_rec_insert_field(f, xs, pre):
    if (xs is None):
        return xa_rev_prepend(pre, [f])
    elif al_truthy(xa_rec_str_lt(head(f), head(head(xs)))):
        return xa_rev_prepend(pre, cons(f, xs))
    else:
        return xa_rec_insert_field(f, tail(xs), cons(head(xs), pre))

# Raises the malformed-field diagnostic of Section 4.8 for record field item `it`.
def xa_rec_malformed(it):
    raise RuntimeError(("Type error: malformed record field " + (format_sexp(it) + ", expected (:key T) or (:key :opt T)")))

# Parses one field item into `(key req rawT)`, rejecting malformed shapes and non-keyword keys.
def xa_rec_parse_field(it):
    if ((pairp(it) is None) or (xa_proper_list_p(it) is None)):
        return xa_rec_malformed(it)
    else:
        n = xa_list_len(it)
        k = head(it)
        if ((not al_equal(n, 2)) and
            (not (al_equal(n, 3) and al_truthy(xa_rec_sym_is_p(nth(1, it), ":opt"))))):
            return xa_rec_malformed(it)
        elif (xa_rec_kw_name(k) is None):
            raise RuntimeError(("Type error: record key must be a keyword symbol, got " + format_sexp(k)))
        elif al_equal(n, 2):
            return [xa_rec_kw_name(k), True, nth(1, it)]
        else:
            return [xa_rec_kw_name(k), None, nth(2, it)]

# Validates the tail after `&open`: nothing, or one plain row-variable symbol, and nothing after it.
def xa_rec_parse_open_tail(rest):
    if (rest is None):
        return None
    elif ((tail(rest) is None) and
        symbolp(head(rest)) and
        (not (head(rest) is None)) and
        (not al_eq(head(rest), True)) and
        (xa_rec_kw_name(head(rest)) is None) and
        (al_len(str(head(rest))) > 0) and
        (not al_equal(al_at(str(head(rest)), 0), 38)) and
        (not al_equal(al_at(str(head(rest)), 0), 33))):
        return string_downcase(str(head(rest)))
    else:
        raise RuntimeError("Type error: &open must end a record type")

# Adds field `f` to the key-descending field list `rfs`: one `cons` when its key follows every key so far (the
# canonical, already sorted order every record code is printed in), else an insertion at its place.
def xa_rec_push_field(f, rfs):
    if ((rfs is None) or al_truthy(xa_rec_str_lt(head(head(rfs)), head(f)))):
        return cons(f, rfs)
    else:
        return reverse(xa_rec_insert_field(f, reverse(rfs), None))

# Walks the items of a record form into sorted fields, rejecting duplicate keys and a misplaced `&open`;
# returns `(fields open-p rowvar)`. `rfs` holds the fields in descending key order, so a canonical record code
# parses in one pass instead of an insertion per field.
def xa_rec_parse_items(items, rfs, seen):
    if (items is None):
        return [reverse(rfs), None, None]
    elif (pairp(items) is None):
        raise RuntimeError("Type error: malformed record type")
    elif al_truthy(xa_rec_sym_is_p(head(items), "&open")):
        return [reverse(rfs), True, xa_rec_parse_open_tail(tail(items))]
    else:
        f = xa_rec_parse_field(head(items))
        k = head(f)
        if (not (xa_sb_has_p(k, seen) is None)):
            raise RuntimeError(("Type error: duplicate record key " + k))
        else:
            return xa_rec_parse_items(tail(items), xa_rec_push_field(f, rfs), xa_avl_put(k, True, seen))

# Parses a record type form into `(fields open-p rowvar unique-p)`; `fields` is sorted by key and each field is
# `(key required-p raw-type)`.
def xa_rec_parse(typ):
    r = xa_rec_parse_items(tail(typ), None, None)
    return [nth(0, r), nth(1, r), nth(2, r), xa_rec_unique_p(typ)]

# Field list of a parsed record.
def xa_rec_p_fields(pr):
    return nth(0, pr)

# Open flag of a parsed record.
def xa_rec_p_open(pr):
    return nth(1, pr)

# Row variable name (lowercase) of a parsed record, or nil.
def xa_rec_p_row(pr):
    return nth(2, pr)

# Maximum record nesting depth (Section 4.1).
def xa_rec_depth_lim():
    return 16

# Raises the nesting-depth diagnostic once `depth` exceeds the limit.
def xa_rec_chk_depth(depth):
    if (depth > xa_rec_depth_lim()):
        raise RuntimeError("Type error: record type nests deeper than 16 levels")
    else:
        return True

# Key names of a field list, in order.
def xa_rec_field_keys(fields, acc):
    if (fields is None):
        return reverse(acc)
    else:
        return xa_rec_field_keys(tail(fields), cons(head(head(fields)), acc))

# Joins key names with `", "` for diagnostics (`:host, :port`).
def xa_rec_join_keys(ks, acc):
    if (ks is None):
        return acc
    elif al_equal(acc, ""):
        return xa_rec_join_keys(tail(ks), head(ks))
    else:
        return xa_rec_join_keys(tail(ks), (acc + (", " + head(ks))))

# Lowercased symbol of `x` (nil and `t` kept), the spelling every declaration table is keyed by.
def xa_rec_low_sym(x):
    if (x is None):
        return None
    elif al_eq(x, True):
        return True
    else:
        return string_to_symbol(string_downcase(str(x)))

# True when a lowercase type name is a type parameter in the normalization context `tpctx`
# (`(stbl isstypes tpset allow_alltp)`), so the canonical form erases it to `any`.
def xa_rec_tparam_p(low, tpctx):
    return (
        (
            True
            if ((not (nth(2, tpctx) is None)) and (not (xa_sb_has_p(low, nth(2, tpctx)) is None)))
            else (xa_all_tparams_type_p(low, nth(0, tpctx), nth(1, tpctx)) if al_truthy(nth(3, tpctx)) else None)
        )
        if (not (tpctx is None))
        else None
    )

# Canonical form of a type symbol: lowercased, a type parameter erased to `any`.
def xa_rec_canon_sym(x, tpctx):
    if ((x is None) or al_eq(x, True)):
        return x
    else:
        low = string_downcase(str(x))
        if al_truthy(xa_rec_tparam_p(low, tpctx)):
            return sym("any")
        else:
            return string_to_symbol(low)

# Canonical form of any type expression: records canonicalized (sorted fields, row erased to `&open`),
# symbols lowercased, `(struct X)` unwrapped, quoted singletons kept, other applications mapped.
def xa_rec_canon(typ, tpctx, depth):
    if al_truthy(xa_rec_type_p(typ)):
        return xa_rec_canon_rec(typ, tpctx, (depth + 1))
    elif symbolp(typ):
        return xa_rec_canon_sym(typ, tpctx)
    elif (pairp(typ) and
        symbolp(head(typ)) and
        al_truthy(xa_rec_sym_is_p(head(typ), "quote")) and
        pairp(tail(typ))):
        return [sym("quote"), xa_rec_low_sym(nth(1, typ))]
    elif (pairp(typ) and
        al_truthy(xa_rec_sym_is_p(head(typ), "struct")) and
        pairp(tail(typ)) and
        symbolp(nth(1, typ))):
        return xa_rec_canon_sym(nth(1, typ), tpctx)
    elif (not (xa_vecn_parse(typ) is None)):
        pr = xa_vecn_parse(typ)
        if al_equal(nth(0, pr), "vec"):
            return [
                xa_rec_low_sym(head(typ)),
                head(xa_rec_canon_list([nth(1, pr)], tpctx, depth, None)),
                xa_rec_low_sym_or(nth(2, pr))
            ]
        else:
            return [xa_rec_low_sym(head(typ)), xa_rec_low_sym_or(nth(2, pr))]
    elif (pairp(typ) and al_truthy(xa_proper_list_p(typ))):
        return xa_rec_canon_list(typ, tpctx, depth, None)
    else:
        return typ

# A length argument kept verbatim (lowercased when it is a symbolic length parameter, never erased: the shared
# length guard needs its name).
def xa_rec_low_sym_or(x):
    if symbolp(x):
        return xa_rec_low_sym(x)
    else:
        return x

# Maps `xa-rec-canon` over the elements of a type application.
def xa_rec_canon_list(xs, tpctx, depth, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_rec_canon_list(tail(xs), tpctx, depth, cons(xa_rec_canon(head(xs), tpctx, depth), acc))

# Canonical field entries `(:k T)` / `(:k :opt T)` of a sorted field list.
def xa_rec_canon_fields(fields, tpctx, depth, acc):
    if (fields is None):
        return reverse(acc)
    else:
        f = head(fields)
        k = string_to_symbol(head(f))
        ct = xa_rec_canon(nth(2, f), tpctx, depth)
        return xa_rec_canon_fields(tail(fields), tpctx, depth, cons(([k, ct] if al_truthy(nth(1, f)) else [k, sym(":opt"), ct]), acc))

# Canonical form of one record type at nesting `depth`: `(record <sorted fields> [&open])`, uniqueness dropped
# (ownership is tracked separately) and the row variable erased.
def xa_rec_canon_rec(typ, tpctx, depth):
    _d = xa_rec_chk_depth(depth)
    pr = xa_rec_parse(typ)
    fs = xa_rec_canon_fields(xa_rec_p_fields(pr), tpctx, depth, None)
    return cons(sym("record"), (xa_append_fast(fs, [sym("&open")]) if al_truthy(xa_rec_p_open(pr)) else fs))

# Mono code `"rec:<canon>"` of a record type under normalization context `tpctx`.
def xa_rec_code(typ, tpctx):
    return ("rec:" + format_sexp(xa_rec_canon_rec(typ, tpctx, 1)))

# True for a mono code naming a record (`"rec:<canon>"`).
def xa_typ_rec_code_p(c):
    return ((string_eq_at(c, 0, "rec:") if (al_len(c) >= 4) else None) if stringp(c) else None)

# True for mono codes every map operation accepts: plain `"map"` and any record code (records are maps).
def xa_typ_map_like_p(c):
    return (True if al_equal(c, "map") else xa_typ_rec_code_p(c))

# Canonical text of a record code (the part after `"rec:"`).
def xa_rec_code_canon(c):
    return al_sub(c, 4, al_len(c))

# True for a byte that ends a canonical token.
def xa_rec_rd_delim_p(c):
    return (
        al_equal(c, 32) or
        (al_equal(c, 40) or (al_equal(c, 41) or (al_equal(c, 10) or al_equal(c, 9))))
    )

# Index just past the token starting at `i` (a `|...|` token runs to its closing bar).
def xa_rec_rd_tok_end(s, i, n):
    if (i >= n):
        return n
    elif al_truthy(xa_rec_rd_delim_p(al_at(s, i))):
        return i
    else:
        return xa_rec_rd_tok_end(s, (i + 1), n)

# Index just past the closing `|` of a barred symbol whose opening bar is at `i - 1`.
def xa_rec_rd_bar_end(s, i, n):
    if (i >= n):
        return n
    elif al_equal(al_at(s, i), 124):
        return (i + 1)
    else:
        return xa_rec_rd_bar_end(s, (i + 1), n)

# True when token text is an optionally signed decimal integer.
def xa_rec_rd_int_p(tk, i):
    if (i >= al_len(tk)):
        return al_bool((i > (1 if al_equal(al_at(tk, 0), 45) else 0)))
    elif (al_equal(i, 0) and al_equal(al_at(tk, 0), 45)):
        return xa_rec_rd_int_p(tk, 1)
    elif ((al_at(tk, i) >= 48) and (al_at(tk, i) <= 57)):
        return xa_rec_rd_int_p(tk, (i + 1))
    else:
        return None

# Datum of one canonical token: an integer, `nil`, `t`, or a symbol.
def xa_rec_rd_atom(tk):
    if al_equal(tk, "nil"):
        return None
    elif al_equal(tk, "t"):
        return True
    elif al_truthy(xa_rec_rd_int_p(tk, 0)):
        if al_equal(al_at(tk, 0), 45):
            return (0 - xa_parse_uint_str(al_sub(tk, 1, al_len(tk)), 0, 0))
        else:
            return xa_parse_uint_str(tk, 0, 0)
    else:
        return string_to_symbol(tk)

# Reads the token at `i` into `(datum . next-index)`, handling `|...|` symbols.
def xa_rec_rd_token(s, i, n):
    if al_equal(al_at(s, i), 124):
        e = xa_rec_rd_bar_end(s, (i + 1), n)
        return cons(string_to_symbol(al_sub(s, (i + 1), (e - 1))), e)
    else:
        e = xa_rec_rd_tok_end(s, i, n)
        return cons(xa_rec_rd_atom(al_sub(s, i, e)), e)

# Explicit-stack reader of a canonical type string printed by `format-sexp` (lists, symbols, integers and
# `'sym` singletons): `cur` is the reversed current list and `stk` the enclosing ones.
def xa_rec_rd_loop(s, i, n, cur, stk):
    if (i >= n):
        return head(cur)
    elif al_truthy(xa_rec_rd_delim_p(al_at(s, i))):
        if al_equal(al_at(s, i), 40):
            return xa_rec_rd_loop(s, (i + 1), n, None, cons(cur, stk))
        elif al_equal(al_at(s, i), 41):
            return xa_rec_rd_loop(s, (i + 1), n, cons(reverse(cur), head(stk)), tail(stk))
        else:
            return xa_rec_rd_loop(s, (i + 1), n, cur, stk)
    elif al_equal(al_at(s, i), 39):
        tr = xa_rec_rd_token(s, (i + 1), n)
        return xa_rec_rd_loop(s, tail(tr), n, cons([sym("quote"), head(tr)], cur), stk)
    else:
        tr = xa_rec_rd_token(s, i, n)
        return xa_rec_rd_loop(s, tail(tr), n, cons(head(tr), cur), stk)

# Canonical record tree `(record ...)` of a record mono code.
def xa_rec_code_tree(c):
    s = xa_rec_code_canon(c)
    return xa_rec_rd_loop(s, 0, al_len(s), None, None)

# Mono code of a canonical field type: records become their own `"rec:"` code, everything else normalizes
# through `xa-norm-type-in` without a declaration table (canonical types carry no aliases or parameters).
def xa_rec_field_code(ct):
    return xa_norm_type_in(ct, None, None, xa_rec_len_names([ct], None), None)

# Set of the symbolic length names a canonical type mentions (every length slot of a length-indexed vector),
# declared for `xa-norm-type-in` so a field's `(f64-vec n)` keeps its shared-length descriptor.
def xa_rec_len_names(stk, acc):
    if (stk is None):
        return acc
    elif (pairp(head(stk)) is None):
        return xa_rec_len_names(tail(stk), acc)
    else:
        x = head(stk)
        pr = xa_vecn_parse(x)
        nm = (None if (pr is None) else xa_vecn_len_sym_name(nth(2, pr)))
        return xa_rec_len_names(xa_rev_prepend_safe(x, tail(stk)), (acc if (nm is None) else xa_avl_put(nm, True, acc)))

# FNV-1a 32-bit hash of string `s` from byte `i`, in pure fixnum arithmetic (no runtime hash builtin is
# involved, so cold bootstrap is unaffected).
def xa_rec_fnv32_loop(s, i, h):
    if (i >= al_len(s)):
        return h
    else:
        return xa_rec_fnv32_loop(s, (i + 1), (((h ^ al_at(s, i)) * 16777619) & 4294967295))

# FNV-1a 32 of `s`.
def xa_rec_fnv32(s):
    return xa_rec_fnv32_loop(s, 0, 2166136261)

# Lowercase hex digit of nibble `d`.
def xa_rec_hex_digit(d):
    if (d < 10):
        return str(d)
    else:
        return al_sub("abcdef", (d - 10), (d - 9))

# Eight lowercase hex digits of a 32-bit value.
def xa_rec_hex8(h, i, acc):
    if (i >= 8):
        return acc
    else:
        return xa_rec_hex8((h >> 4), (i + 1), (xa_rec_hex_digit((h & 15)) + acc))

# Default unit-local predicate name `__xa_recg_<8 hex FNV-1a of canon>` of a record code.
def xa_rec_default_pred_name(c):
    return ("__xa_recg_" + xa_rec_hex8(xa_rec_fnv32(xa_rec_code_canon(c)), 0, ""))

# Predicate name of record code `c` in this unit: the collision-resolved name `xa-rec-cmod-add-preds` recorded in
# the struct-type table, else the default name.
def xa_rec_pred_name(c, cmod):
    tt = (None if (cmod is None) else xa_cmod_typtbl(cmod))
    st = (None if (tt is None) else head(tail(tt)))
    hit = (None if (st is None) else xa_sb_get_val((" ?recg:" + c), st))
    if stringp(hit):
        return hit
    else:
        return xa_rec_default_pred_name(c)

# Guard of one field value bound to `__air_rv`, or nil when the field type carries no runtime check. Mode
# `'inline` (lambda guards, built before module lowering) expands nested records inline; mode `'cmod` calls the
# unit's predicates for nested records.
def xa_rec_field_guard(fc, mode, ctx):
    if (al_equal(fc, 0) or (fc is None) or al_equal(fc, "bool")):
        return None
    elif al_eq(mode, sym("inline")):
        return xa_inline_type_guard_core(sym("__air_rv"), fc, ctx)
    else:
        return al_or(
            xa_air_l_cmod_struct_guard_expr(sym("__air_rv"), fc, ctx),
            lambda: xa_air_l_cmod_member_guard_expr(sym("__air_rv"), fc, ctx)
        )

# `(let ((__air_rv (__xa_b_map-get v 'k))) g)`: reads field `k` once for its value guard.
def xa_rec_field_read(v, qk, g):
    return [sym("let"), [[sym("__air_rv"), [sym("__xa_b_map-get"), v, qk]]], g]

# Builds the conjuncts of a record guard over `v` for the sorted canonical fields, then the closed-record
# exactness test; `nreq` counts required keys and `opts` collects optional quoted keys.
def xa_rec_guard_fields(fields, v, mode, ctx, acc, nreq, opts, open_p):
    if (fields is None):
        return reverse((acc if al_truthy(open_p) else cons(xa_rec_exact_guard(v, nreq, opts), acc)))
    else:
        f = head(fields)
        qk = [sym("quote"), string_to_symbol(head(f))]
        req = nth(1, f)
        fc = xa_rec_field_code(nth(2, f))
        g = xa_rec_field_guard(fc, mode, ctx)
        if al_truthy(req):
            return xa_rec_guard_fields(tail(fields), v, mode, ctx, (cons([sym("__xa_b_map-has"), v, qk], acc) if (g is None) else (cons(xa_rec_field_read(v, qk, g), acc) if al_truthy(xa_rec_nonnil_code_p(fc)) else cons(xa_rec_field_read(v, qk, g), cons([sym("__xa_b_map-has"), v, qk], acc)))), (nreq + 1), opts, open_p)
        else:
            return xa_rec_guard_fields(tail(fields), v, mode, ctx, (
                acc
                if (g is None)
                else cons([sym("if"), [sym("__xa_b_map-has"), v, qk], xa_rec_field_read(v, qk, g), True], acc)
            ), nreq, cons(qk, opts), open_p)

# True for a field type code whose runtime guard rejects `nil` (so a missing key, which `map-get` reads as `nil`, fails
# it): the non-nullable primitive kinds, records, and the plain-vector shapes (structs, tuples, `pvec`, length-indexed
# vectors), each of whose checks starts with a kind test `nil` never passes. `sym`, `list`, `bool`, `any`, symbol
# literals, `opt:` codes and unions may accept `nil` and keep their separate `map-has` presence test.
def xa_rec_nonnil_code_p(fc):
    if al_equal(fc, 1):
        return True
    elif (not stringp(fc)):
        return None
    elif al_truthy(xa_typ_rec_code_p(fc)):
        return True
    elif (((al_len(fc) >= 7) and al_truthy(string_eq_at(fc, 0, "struct:"))) or
        ((al_len(fc) >= 4) and al_truthy(string_eq_at(fc, 0, "tup:"))) or
        al_equal(fc, "pvec")):
        return True
    elif (not (xa_air_l_vn_spec(fc) is None)):
        return True
    else:
        return xa_air_l_cmod_in_str_list_p(
            fc,
            [
                "i64",
                "int",
                "integer",
                "num",
                "number",
                "f64",
                "str",
                "pair",
                "fn",
                "vec",
                "map",
                "slice",
                "strbuf",
                "ext-bytes",
                "mut-bytes",
                "pid",
                "future",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec"
            ]
        )

# Exactness conjunct of a closed record: the map holds exactly the required keys plus the present optional ones.
def xa_rec_exact_guard(v, nreq, opts):
    return [sym("__xa_b_fx="), [sym("__xa_b_map-len"), v], xa_rec_exact_count(v, nreq, opts)]

# Expected `map-len` expression: `nreq` plus one for every present optional key.
def xa_rec_exact_count(v, acc, opts):
    if (opts is None):
        return acc
    else:
        return xa_rec_exact_count(v, [sym("__xa_b_fx+"), acc, [sym("if"), [sym("__xa_b_map-has"), v, head(opts)], 1, 0]], tail(opts))

# Mono-pass type of `(get r ':k)` on a record-coded `r`: the field's code when it is a required singleton symbol
# or closed symbol union (what Wave-T12 exhaustive `case` reads), else `0`. Other field codes are not trusted
# here, since `-O2` reads mono types and an unguarded binder could hold an unvalidated map under
# `--no-typecheck`; symbol types enable no unchecked operation.
def xa_rec_mono_get(c, k):
    if (xa_typ_rec_code_p(c) is None):
        return 0
    else:
        f = xa_rec_field_of(xa_rec_code_fields(c), k)
        if ((f is None) or (nth(1, f) is None)):
            return 0
        else:
            fc = xa_rec_field_code(nth(2, f))
            if (xa_sym_members_mono(fc) is None):
                return 0
            else:
                return fc

# Field of key `k` in a parsed field list, or nil.
def xa_rec_field_of(fields, k):
    if (fields is None):
        return None
    elif al_equal(head(head(fields)), k):
        return head(fields)
    else:
        return xa_rec_field_of(tail(fields), k)

# Parsed record `(fields open-p rowvar unique-p)` of a record code: one canonical read and one in-order field pass
# (xa-rec-push-field), shared by the field, open-flag and guard readers below.
def xa_rec_code_parse(c):
    return xa_rec_parse(xa_rec_code_tree(c))

# Parsed field list `((key req canonT) ...)` of a record code (already sorted canonically).
def xa_rec_code_fields(c):
    return xa_rec_p_fields(xa_rec_code_parse(c))

# Open flag of a record code.
def xa_rec_code_open_p(c):
    return xa_rec_p_open(xa_rec_code_parse(c))

# Runtime guard AST of record code `c` over variable `v` (Section 4.6): `mapp`, each required key present with
# a valid value, each present optional key valid, and exactness for closed records. Only shadow-proof
# `__xa_b_*` aliases and the reserved `__air_rv` temporary are referenced.
def xa_rec_guard_ast(v, c, mode, ctx):
    pr = xa_rec_code_parse(c)
    return cons(
        sym("and"),
        cons(
            [sym("__xa_b_mapp"), v],
            xa_rec_guard_fields(xa_rec_p_fields(pr), v, mode, ctx, None, 0, None, xa_rec_p_open(pr))
        )
    )

# Parameter or field guard of record code `c` in a lowered unit: one call to the unit's predicate.
def xa_rec_pred_call(v, c, cmod):
    return [string_to_symbol(xa_rec_pred_name(c, cmod)), v]

# Pushes every record code reachable inside a mono code (`"rec:"`, `"opt:rec:"`, unions, nullable descriptors)
# onto worklist `stk`.
def xa_rec_codes_push(c, stk):
    if al_truthy(xa_typ_rec_code_p(c)):
        return cons(c, stk)
    elif (stringp(c) and (al_len(c) >= 8) and al_truthy(string_eq_at(c, 0, "opt:rec:"))):
        return cons(al_sub(c, 4, al_len(c)), stk)
    elif (pairp(c) and (al_eq(head(c), sym("or")) or al_eq(head(c), sym("or-inf")))):
        if al_truthy(xa_proper_list_p(tail(c))):
            return xa_rec_codes_push_list(tail(c), stk)
        else:
            return stk
    elif (pairp(c) and al_eq(head(c), sym("opt"))):
        d = tail(c)
        if (pairp(d) and (tail(d) is None) and (not symbolp(head(d)))):
            return xa_rec_codes_push(head(d), stk)
        else:
            return xa_rec_codes_push(d, stk)
    else:
        return stk

# `xa-rec-codes-push` over a list of mono codes.
def xa_rec_codes_push_list(cs, stk):
    if (cs is None):
        return stk
    else:
        return xa_rec_codes_push_list(tail(cs), xa_rec_codes_push(head(cs), stk))

# Pushes the record codes of every field type of record code `c`.
def xa_rec_codes_push_fields(fields, stk):
    if (fields is None):
        return stk
    else:
        return xa_rec_codes_push_fields(tail(fields), xa_rec_codes_push(xa_rec_field_code(nth(2, head(fields))), stk))

# Closes a worklist of record codes under nested field records, returning the distinct codes in a set.
def xa_rec_codes_close(stk, seen):
    if (stk is None):
        return seen
    elif (not (xa_sb_has_p(head(stk), seen) is None)):
        return xa_rec_codes_close(tail(stk), seen)
    else:
        return xa_rec_codes_close(xa_rec_codes_push_fields(xa_rec_code_fields(head(stk)), tail(stk)), xa_avl_put(head(stk), True, seen))

# Pushes the record codes of every signature `(ptypes . rtype)` of the named functions.
def xa_rec_sig_codes(names, ft, stk):
    if (names is None):
        return stk
    else:
        hit = xa_sb_get_val(head(names), ft)
        return xa_rec_sig_codes(tail(names), ft, (
            xa_rec_codes_push(tail(hit), (xa_rec_codes_push_list(head(hit), stk) if al_truthy(xa_proper_list_p(head(hit))) else stk))
            if pairp(hit)
            else stk
        ))

# Inserts string `s` into sorted list `xs`.
def xa_rec_insert_str(s, xs, pre):
    if (xs is None):
        return xa_rev_prepend(pre, [s])
    elif al_truthy(xa_rec_str_lt(s, head(xs))):
        return xa_rev_prepend(pre, cons(s, xs))
    else:
        return xa_rec_insert_str(s, tail(xs), cons(head(xs), pre))

# Sorts a list of strings.
def xa_rec_sort_strs(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_rec_sort_strs(tail(xs), xa_rec_insert_str(head(xs), acc, None))

# Assigns unit-local predicate names to sorted codes: the default FNV name, with a `_2`, `_3` ... suffix when an
# earlier code (in sorted order) already took it. Returns `(name-table . names-in-order)`.
def xa_rec_assign_names(codes, used, st, acc):
    if (codes is None):
        return cons(st, reverse(acc))
    else:
        base = xa_rec_default_pred_name(head(codes))
        nm = xa_rec_unique_name(base, used, 2)
        return xa_rec_assign_names(tail(codes), xa_avl_put(nm, True, used), xa_sb_put((" ?recg:" + head(codes)), nm, st), cons(nm, acc))

# First of `base`, `base_2`, `base_3` ... not yet in `used`.
def xa_rec_unique_name(base, used, i):
    nm = (base if al_equal(i, 2) else (base + ("_" + str((i - 1)))))
    if (xa_sb_has_p(nm, used) is None):
        return nm
    else:
        return xa_rec_unique_name(base, used, (i + 1))

# Builds the predicate function records `(id arity (v) (guard))` of the codes, keyed by name into `funs`.
def xa_rec_pred_frecs(codes, names, cmod, funs, locs):
    if (codes is None):
        return cons(funs, locs)
    else:
        frec = [0, 1, [sym("v")], [xa_rec_guard_ast(sym("v"), head(codes), sym("cmod"), cmod)]]
        return xa_rec_pred_frecs(tail(codes), tail(names), cmod, xa_sb_put(head(names), frec, funs), xa_sb_put(head(names), True, locs))

# Adds one pure, unit-local predicate definition `__xa_recg_<h>` per distinct record code reachable from the
# unit's function signatures (struct constructors included), so record parameter, return and nested field
# guards are single calls. Predicates take one untyped parameter, carry no capability and are never exported.
def xa_rec_cmod_add_preds(cmod):
    tt = xa_cmod_typtbl(cmod)
    ft = (None if (tt is None) else head(tt))
    names = xa_cmod_xcmfunord(cmod)
    stk = (None if (ft is None) else xa_rec_sig_codes(names, ft, None))
    if (stk is None):
        return cmod
    else:
        set_2 = xa_rec_codes_close(stk, None)
        codes = xa_rec_sort_strs(map_keys(set_2), None)
        st0 = ({} if (tt is None) else head(tail(tt)))
        an = xa_rec_assign_names(codes, None, ({} if (st0 is None) else st0), None)
        cmod1 = xa_cmod_set_typtbl(cmod, [ft, head(an)])
        fr = xa_rec_pred_frecs(codes, tail(an), cmod1, xa_cmod_xcmfuns(cmod1), xa_cmod_xcmlocals(cmod1))
        v = tail(tail(tail(cmod1)))
        return xa_cmod_with_v(
            cmod1,
            map_put(map_put(map_put(v, 0, head(fr)), 1, xa_append_fast(names, tail(an))), 15, tail(fr))
        )

# Symbolic-length occurrences `(expr name nullable)` of the fields of record code `pt` read from `base` (Wave-T12
# shared lengths across parameters and record fields). Nested records are walked with an explicit worklist; a
# field below an optional key or a nullable record is read nil-tolerantly and is itself nullable.
def xa_rec_len_occs(base, pt):
    if al_truthy(xa_typ_rec_code_p(pt)):
        return xa_rec_len_occs_loop([[xa_rec_code_fields(pt), base, None]], None)
    elif (stringp(pt) and (al_len(pt) >= 8) and al_truthy(string_eq_at(pt, 0, "opt:rec:"))):
        return xa_rec_len_occs_loop([[xa_rec_code_fields(al_sub(pt, 4, al_len(pt))), base, True]], None)
    else:
        return None

# Worker of `xa-rec-len-occs` over `(fields base ancestor-optional)` items.
def xa_rec_len_occs_loop(stk, acc):
    if (stk is None):
        return reverse(acc)
    elif (nth(0, head(stk)) is None):
        return xa_rec_len_occs_loop(tail(stk), acc)
    else:
        it = head(stk)
        f = head(nth(0, it))
        base = nth(1, it)
        anc = nth(2, it)
        qk = [sym("quote"), string_to_symbol(head(f))]
        rd = (
            [sym("if"), [sym("__xa_b_null"), base], None, [sym("__xa_b_map-get"), base, qk]]
            if al_truthy(anc)
            else [sym("__xa_b_map-get"), base, qk]
        )
        fc = xa_rec_field_code(nth(2, f))
        opt = (
            anc
            if al_truthy(anc)
            else (
                True
                if (nth(1, f) is None)
                else ((string_eq_at(fc, 0, "opt:") if (al_len(fc) >= 4) else None) if stringp(fc) else None)
            )
        )
        rest = cons([tail(nth(0, it)), base, anc], tail(stk))
        nm = xa_vecn_ptype_sym(fc)
        if (not (nm is None)):
            return xa_rec_len_occs_loop(rest, cons([rd, nm, opt], acc))
        elif al_truthy(xa_typ_rec_code_p(fc)):
            return xa_rec_len_occs_loop(cons([xa_rec_code_fields(fc), rd, opt], rest), acc)
        elif (stringp(fc) and (al_len(fc) >= 8) and al_truthy(string_eq_at(fc, 0, "opt:rec:"))):
            return xa_rec_len_occs_loop(cons([xa_rec_code_fields(al_sub(fc, 4, al_len(fc))), rd, True], rest), acc)
        else:
            return xa_rec_len_occs_loop(rest, acc)

# Pushes a record form's items onto the vecn role-scan worklist: field types as value types, the row variable after
# `&open` tagged `'row`, so one signature cannot use a header name both as a row variable and as a type.
def xa_rec_roles_push(items, rem):
    if (pairp(items) is None):
        return rem
    elif (symbolp(head(items)) and
        (not (head(items) is None)) and
        al_equal(string_downcase(str(head(items))), "&open")):
        if (pairp(tail(items)) and symbolp(head(tail(items)))):
            return cons(cons(head(tail(items)), sym("row")), rem)
        else:
            return rem
    elif (pairp(head(items)) and al_truthy(xa_proper_list_p(head(items))) and pairp(tail(head(items)))):
        return xa_rec_roles_push(tail(items), cons(cons(xa_rec_list_last(head(items)), None), rem))
    else:
        return xa_rec_roles_push(tail(items), rem)

# Last element of a non-empty proper list.
def xa_rec_list_last(xs):
    if (tail(xs) is None):
        return head(xs)
    else:
        return xa_rec_list_last(tail(xs))

# Raises when a header name is used both as a row variable (`" row:<n>"` entries of the role scan) and as a value
# type or a vector length in one signature.
def xa_rec_chk_row_roles(keys, lens, vals, fname):
    if (keys is None):
        return True
    elif ((al_len(head(keys)) >= 5) and al_truthy(string_eq_at(head(keys), 0, " row:"))):
        nm = al_sub(head(keys), 5, al_len(head(keys)))
        if (al_truthy(xa_sb_has_p(nm, vals)) or al_truthy(xa_sb_has_p(nm, lens))):
            raise RuntimeError(("Type error in " + (str(fname) + (": " + (nm + " cannot be both a row variable and a type")))))
        else:
            return xa_rec_chk_row_roles(tail(keys), lens, vals, fname)
    else:
        return xa_rec_chk_row_roles(tail(keys), lens, vals, fname)

# Bounded scan for a `record` / `!record` head anywhere in the forms, the fast-path gate of the record hooks
# (like `xa-ta-has-alias-p` for aliases); past the node budget it answers t, which only costs speed.
def xa_rec_forms_use_p(forms):
    return xa_rec_forms_use_loop([forms], 0)

# Worker of `xa-rec-forms-use-p`.
def xa_rec_forms_use_loop(stk, n):
    if (stk is None):
        return None
    elif (n > 2000000):
        return True
    else:
        x = head(stk)
        if (symbolp(x) and (not (x is None))):
            if al_truthy(xa_str_in(string_downcase(str(x)), "record", "!record", "&record")):
                return True
            else:
                return xa_rec_forms_use_loop(tail(stk), (n + 1))
        elif pairp(x):
            return xa_rec_forms_use_loop(cons(head(x), cons(tail(x), tail(stk))), (n + 1))
        else:
            return xa_rec_forms_use_loop(tail(stk), (n + 1))

# True for a quoted keyword literal `':k`, the only key spelling record literal inference accepts.
def xa_rec_kw_lit_p(x):
    return (
        (
            (
                pairp(tail(x)) and
                (al_bool((tail(tail(x)) is None)) and al_bool((not (xa_rec_kw_name(nth(1, x)) is None))))
            )
            if al_truthy(xa_rec_sym_is_p(head(x), "quote"))
            else None
        )
        if pairp(x)
        else None
    )

# True for an expanded keyword-key map literal step `(map-put m ':k v)` (the reader expands `(map ':k v ...)` into
# a `map-put` chain), so the pre-scans route the unit through the generic checker that infers literal records.
def xa_rec_kw_put_p(hn, args):
    return (
        ((xa_rec_kw_lit_p(nth(1, args)) if pairp(tail(args)) else None) if pairp(args) else None)
        if al_equal(hn, "map-put")
        else None
    )

# Rejects a declared type name that starts with a space: `|...|` symbols can spell one, and names starting with
# `" rec"` are reserved for the checker's record encoding.
def xa_rec_chk_decl_name(nm):
    if (stringp(nm) and (al_len(nm) > 0) and al_equal(al_at(nm, 0), 32)):
        raise RuntimeError(("Type error: type name |" + (nm + "| is reserved: names may not start with a space")))
    else:
        return True

# Raw field types of a record form, in canonical order (used by the surface walkers).
def xa_rec_raw_field_types(typ):
    return xa_rec_raw_field_types_loop(xa_rec_p_fields(xa_rec_parse(typ)), None)

# Worker of `xa-rec-raw-field-types`.
def xa_rec_raw_field_types_loop(fields, acc):
    if (fields is None):
        return reverse(acc)
    else:
        return xa_rec_raw_field_types_loop(tail(fields), cons(nth(2, head(fields)), acc))

# Interface spelling of a raw type: every record form inside it gets its fields sorted by key (row variable and
# field spellings kept), so reordering a record's fields in the source leaves the export interface text unchanged.
def xa_rec_sort_raw(typ):
    if al_truthy(xa_rec_type_p(typ)):
        pr = xa_rec_parse(typ)
        return cons(
            head(typ),
            xa_append_fast(
                xa_rec_sort_raw_fields(xa_rec_p_fields(pr), None),
                ([sym("&open"), string_to_symbol(xa_rec_p_row(pr))] if (not (xa_rec_p_row(pr) is None)) else ([sym("&open")] if al_truthy(xa_rec_p_open(pr)) else None))
            )
        )
    elif (pairp(typ) and
        al_truthy(xa_proper_list_p(typ)) and
        (not al_truthy(xa_rec_sym_is_p(head(typ), "quote")))):
        return xa_rec_sort_raw_list(typ, None)
    else:
        return typ

# Maps `xa-rec-sort-raw` over a type application.
def xa_rec_sort_raw_list(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_rec_sort_raw_list(tail(xs), cons(xa_rec_sort_raw(head(xs)), acc))

# Sorted raw field entries of a parsed record.
def xa_rec_sort_raw_fields(fields, acc):
    if (fields is None):
        return reverse(acc)
    else:
        f = head(fields)
        k = string_to_symbol(head(f))
        rt = xa_rec_sort_raw(nth(2, f))
        return xa_rec_sort_raw_fields(tail(fields), cons(([k, rt] if al_truthy(nth(1, f)) else [k, sym(":opt"), rt]), acc))

# Interface parameter list with record types in sorted spelling (`xa-rec-sort-raw`); markers kept verbatim.
def xa_rec_sort_raw_params(ps, acc):
    if (ps is None):
        return reverse(acc)
    elif (pairp(ps) is None):
        return xa_rev_prepend(acc, ps)
    elif (pairp(head(ps)) and pairp(tail(head(ps)))):
        return xa_rec_sort_raw_params(tail(ps), cons(cons(head(head(ps)), cons(xa_rec_sort_raw(nth(1, head(ps))), tail(tail(head(ps))))), acc))
    else:
        return xa_rec_sort_raw_params(tail(ps), cons(head(ps), acc))

# Collects the unit's record-valued aliases `(type Name (record ...))` (and plain aliases of them) into a table
# name -> record form, so the refinement desugar can read a parameter typed `Config` as its record. A
# parameterized alias `(type (Cfg a) T)` records `(" ?palias" params T)`, instantiated at each `(Cfg X)` use.
def xa_rec_collect_aliases(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "type") and
            al_truthy(xa_proper_list_p(f)) and
            al_equal(xa_list_len(f), 3)):
            return xa_rec_collect_aliases(tail(forms), xa_rec_alias_entry(nth(1, f), nth(2, f), acc))
        else:
            return xa_rec_collect_aliases(tail(forms), acc)

# Adds one `type` declaration (header `hdr`, target `tgt`) to the record alias table when it can denote a
# record: a plain alias of a record form or a name, or a parameterized alias of a record form, name or application.
def xa_rec_alias_entry(hdr, tgt, acc):
    if (symbolp(hdr) and
        (not (hdr is None)) and
        (al_truthy(xa_rec_type_p(tgt)) or (symbolp(tgt) and (not (tgt is None))))):
        return xa_avl_put(string_downcase(str(hdr)), tgt, acc)
    elif (pairp(hdr) and
        al_truthy(xa_proper_list_p(hdr)) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)) and
        pairp(tail(hdr)) and
        (al_truthy(xa_rec_type_p(tgt)) or
            (symbolp(tgt) and (not (tgt is None))) or
            (pairp(tgt) and al_truthy(xa_proper_list_p(tgt))))):
        return xa_avl_put(
            string_downcase(str(head(hdr))),
            [" ?palias", xa_rec_hdr_params(tail(hdr), None), tgt],
            acc
        )
    else:
        return acc

# Lowercased parameter names of a parameterized alias header (a constrained `(a Trait)` parameter by its name).
def xa_rec_hdr_params(ps, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    elif (pairp(head(ps)) and symbolp(head(head(ps)))):
        return xa_rec_hdr_params(tail(ps), cons(string_downcase(str(head(head(ps)))), acc))
    elif symbolp(head(ps)):
        return xa_rec_hdr_params(tail(ps), cons(string_downcase(str(head(ps))), acc))
    else:
        return xa_rec_hdr_params(tail(ps), cons("", acc))

# Record form a raw annotation denotes for refinement purposes: the form itself, or the target of a
# record-valued alias; nil otherwise.
def xa_rec_refine_target(rawt, ratab):
    return xa_rec_refine_target_loop(rawt, ratab, 0)

# Follows plain alias chains (`(type Cfg2 Cfg1)`) and parameterized alias applications (`(Cfg str)`, its
# parameters substituted) up to 16 hops to the record form they name, else nil.
def xa_rec_refine_target_loop(x, ratab, n):
    if al_truthy(xa_rec_type_p(x)):
        return x
    elif ((ratab is None) or (n >= 16)):
        return None
    elif (symbolp(x) and (not (x is None))):
        e = xa_sb_get_val(string_downcase(str(x)), ratab)
        if al_truthy(xa_rec_palias_p(e)):
            return None
        else:
            return xa_rec_refine_target_loop(e, ratab, (n + 1))
    elif (pairp(x) and al_truthy(xa_proper_list_p(x)) and symbolp(head(x)) and (not (head(x) is None))):
        return xa_rec_refine_target_loop(xa_rec_palias_app(xa_sb_get_val(string_downcase(str(head(x))), ratab), tail(x)), ratab, (n + 1))
    else:
        return None

# True for a parameterized alias entry of the record alias table.
def xa_rec_palias_p(e):
    return (pairp(e) and al_equal(head(e), " ?palias"))

# Body of parameterized alias entry `e` instantiated with type arguments `args`, or nil when `e` is no such
# entry or the arity differs.
def xa_rec_palias_app(e, args):
    if (al_truthy(xa_rec_palias_p(e)) and al_equal(xa_list_len(nth(1, e)), xa_list_len(args))):
        return xa_rec_psubst(nth(2, e), xa_rec_zip_env(nth(1, e), args, None))
    else:
        return None

# Lookup table parameter name -> type argument.
def xa_rec_zip_env(ps, args, acc):
    if ((ps is None) or (args is None)):
        return acc
    else:
        return xa_rec_zip_env(tail(ps), tail(args), xa_avl_put(head(ps), head(args), acc))

# Raw type `x` with every parameter symbol bound in `env` replaced by its argument (a row name after `&open`
# stays verbatim, so the record form always parses).
def xa_rec_psubst(x, env):
    if (symbolp(x) and
        (not (x is None)) and
        (not al_eq(x, True)) and
        (not (xa_sb_has_p(string_downcase(str(x)), env) is None))):
        return xa_sb_get_val(string_downcase(str(x)), env)
    elif (pairp(x) and al_truthy(xa_proper_list_p(x))):
        return xa_rec_psubst_list(x, env, None)
    else:
        return x

# Maps `xa-rec-psubst` over the elements of a raw type application.
def xa_rec_psubst_list(xs, env, acc):
    if (xs is None):
        return reverse(acc)
    elif al_truthy(xa_rec_sym_is_p(head(xs), "&open")):
        return xa_rev_prepend(acc, xs)
    else:
        return xa_rec_psubst_list(tail(xs), env, cons(xa_rec_psubst(head(xs), env), acc))

# Base spelling of a raw type for the record refinement lowering: an inline refinement `(i64 p (> p 0))` on a
# record field (at any record depth, also under `(? ...)`) is replaced by its base, its predicate going to the
# synthesized contract; every other type is kept verbatim.
def xa_rec_strip_ref(typ, tnames, tpset):
    uw = xa_ref_unwrap_opt(typ, 0)
    if al_equal(tail(uw), 0):
        return xa_rec_strip_ref_core(typ, tnames, tpset)
    else:
        return xa_ref_rewrap_opt(xa_rec_strip_ref_core(head(uw), tnames, tpset), tail(uw))

# `xa-rec-strip-ref` of a type with its `(? ...)` wrappers already peeled.
def xa_rec_strip_ref_core(typ, tnames, tpset):
    if al_truthy(xa_rec_type_p(typ)):
        return cons(head(typ), xa_rec_strip_ref_items(tail(typ), tnames, tpset, None))
    elif (not (xa_ref_ctr_parts(typ, tnames) is None)):
        return xa_ref_ctr_strip(typ, tnames, tpset)
    elif al_equal(xa_ref_spec_kind(typ, tnames, tpset), 2):
        return head(typ)
    else:
        return typ

# Strips the field types of a record form's items (`(:k T)`, `(:k :opt T)`), keeping `&open` and its row.
def xa_rec_strip_ref_items(items, tnames, tpset, acc):
    if (pairp(items) is None):
        return xa_rev_prepend(acc, items)
    elif al_truthy(xa_rec_sym_is_p(head(items), "&open")):
        return xa_rev_prepend(acc, items)
    elif (pairp(head(items)) and
        al_truthy(xa_proper_list_p(head(items))) and
        al_equal(xa_list_len(head(items)), 2)):
        return xa_rec_strip_ref_items(tail(items), tnames, tpset, cons([head(head(items)), xa_rec_strip_ref(nth(1, head(items)), tnames, tpset)], acc))
    elif (pairp(head(items)) and
        al_truthy(xa_proper_list_p(head(items))) and
        al_equal(xa_list_len(head(items)), 3)):
        return xa_rec_strip_ref_items(tail(items), tnames, tpset, cons(
            [head(head(items)), nth(1, head(items)), xa_rec_strip_ref(nth(2, head(items)), tnames, tpset)],
            acc
        ))
    else:
        return xa_rec_strip_ref_items(tail(items), tnames, tpset, cons(head(items), acc))

# Fresh local naming a field read below value `to`: distinct from every enclosing one (it extends `to`'s own
# name), so a nested `null` / `has` test narrows a variable, never a `map-get` expression.
def xa_rec_rf_var(to):
    if (symbolp(to) and (not (to is None)) and al_truthy(xa_ref_prefix_p(str(to), "__xa_rf"))):
        return string_to_symbol((str(to) + "_"))
    else:
        return string_to_symbol("__xa_rf")

# Conjoins the field predicates of a record over local `to`. Each field is read with the shadow-proof
# `__xa_b_map-get` into a fresh `let` local the field predicate tests; an optional field only checks when its
# key is present (`(or (not (__xa_b_map-has to ...)) pred)`, which narrows `to`), so an absent field never traps.
def xa_rec_refine_fields(fields, to, rtab, tnames, tpset, ctx, ratab, depth, acc):
    if (fields is None):
        return acc
    else:
        f = head(fields)
        qk = [sym("quote"), string_to_symbol(head(f))]
        v = xa_rec_rf_var(to)
        p0 = xa_rec_refine_one(nth(2, f), v, rtab, tnames, tpset, ctx, ratab, depth)
        p = (None if (p0 is None) else [sym("let"), [[v, [sym("__xa_b_map-get"), to, qk]]], p0])
        gp = (None if (p is None) else (p if al_truthy(nth(1, f)) else [sym("or"), [sym("__xa_b_not"), [sym("__xa_b_map-has"), to, qk]], p]))
        return xa_rec_refine_fields(tail(fields), to, rtab, tnames, tpset, ctx, ratab, depth, xa_ref_conj(acc, gp))

# Predicate a field type contributes over `to`: a nested record recurses (bounded by the depth limit), any
# other type goes through the ordinary refinement split `xa-ref-type-pred`.
def xa_rec_refine_one(ftype, to, rtab, tnames, tpset, ctx, ratab, depth):
    rt = xa_rec_refine_target(ftype, ratab)
    if (not (rt is None)):
        _d = xa_rec_chk_depth((depth + 1))
        return xa_rec_refine_fields(xa_rec_p_fields(xa_rec_parse(rt)), to, rtab, tnames, tpset, ctx, ratab, (depth + 1), None)
    else:
        r = xa_ref_type_pred(ftype, to, rtab, tnames, tpset, ctx)
        if (r is None):
            return None
        else:
            return tail(r)

# Binder contract of a record-typed parameter or return (`(base . pred)`), or nil when no field is refined (or the
# name is a generic type parameter of `tpset`, which shadows a record alias of the same spelling);
# the base type keeps its spelling with inline field refinements stripped (`xa-rec-strip-ref`), and alias
# expansion reduces refined field aliases to their base later.
def xa_rec_refine_pred(rawt, to, rtab, tnames, tpset, ctx, ratab):
    rt = xa_ref_recal_tgt(rawt, ratab, tpset)
    if (rt is None):
        return None
    else:
        p = xa_rec_refine_fields(xa_rec_p_fields(xa_rec_parse(rt)), to, rtab, tnames, tpset, ctx, ratab, 1, None)
        if (p is None):
            return None
        else:
            return cons(xa_rec_strip_ref(rawt, tnames, tpset), p)

# True when a record type (directly, under `(? ...)`, or nested in a field) has a field type that may be an
# inline refinement spec (a list of 3+ items), so the refinement desugar's shallow scan runs on its unit.
def xa_rec_ref_scan_p(typ):
    return xa_rec_ref_scan_loop([typ], 0)

# Worklist worker of `xa-rec-ref-scan-p`, bounded by a node budget.
def xa_rec_ref_scan_loop(stk, n):
    if ((stk is None) or (n > 4096)):
        return None
    else:
        x = head(stk)
        if al_truthy(xa_rec_type_p(x)):
            return xa_rec_ref_scan_loop(xa_rec_ref_scan_items(tail(x), tail(stk)), (n + 1))
        elif (pairp(x) and
            al_truthy(xa_proper_list_p(x)) and
            al_equal(xa_list_len(x), 2) and
            al_truthy(xa_rec_sym_is_p(head(x), "?"))):
            return xa_rec_ref_scan_loop(cons(nth(1, x), tail(stk)), (n + 1))
        elif ((n > 0) and al_truthy(xa_ref_spec_maybe_p(x))):
            return True
        else:
            return xa_rec_ref_scan_loop(tail(stk), (n + 1))

# Pushes the field type of every `(:k T)` / `(:k :opt T)` item of a record form onto `stk`.
def xa_rec_ref_scan_items(items, stk):
    if (pairp(items) is None):
        return stk
    elif (pairp(head(items)) and
        al_truthy(xa_proper_list_p(head(items))) and
        (xa_list_len(head(items)) >= 2)):
        return xa_rec_ref_scan_items(tail(items), cons(head(reverse(head(items))), stk))
    else:
        return xa_rec_ref_scan_items(tail(items), stk)

# Body-wrapping guard `g` of record-typed parameter `p` prefixed by an inline `mapp` test: the predicate call proves
# nothing to AIR lowering, while the `mapp` conjunct refines `p` to kind `map` for the whole guarded body, so every
# `get`/`put` on the parameter takes the inline HAMT path. Any other guard is returned unchanged.
def xa_rec_param_guard_refine(p, pt, g):
    if ((not (g is None)) and al_truthy(xa_typ_rec_code_p(pt))):
        return [sym("and"), [sym("__xa_b_mapp"), p], g]
    else:
        return g

# True for a closed-world record kind (see `xa-air-l-cw-*`): `(M "<canon>")` for a value that passed, or provably
# satisfies, the record predicate of canonical text `canon`, or `(L (key . kind) ...)` for a map built by a literal
# `(map)` / keyword `map-put` chain holding exactly those distinct keys. Both are maps; a guard is never `L`.
def xa_rec_cw_k_p(k):
    return (pairp(k) and (al_eq(head(k), sym("m")) or al_eq(head(k), sym("l"))))

# Closed-world kind every value passing the record field guard of field type code `fc` has (mirroring
# `xa-rec-field-guard`): `'any` when the field has no guard, the AIR kind of a primitive guard, `(M canon)` for a
# nested record, `(O . k)` for a nullable one, and `'none` (never provable) for every other code. `num`/`number` stay
# `'none`: a user `Num`/`Number` struct, ADT or alias may shadow them, and the field guard then checks that type.
def xa_rec_cw_fkind(fc):
    if (stringp(fc) and (al_len(fc) >= 5) and al_truthy(string_eq_at(fc, 0, "opt:"))):
        ik = xa_rec_cw_fkind_nonopt(xa_air_l_strip_opt_pfx(fc))
        if (al_eq(ik, sym("any")) or al_eq(ik, sym("none")) or al_equal(ik, "list")):
            return ik
        else:
            return cons(sym("o"), ik)
    else:
        return xa_rec_cw_fkind_nonopt(fc)

# `xa-rec-cw-fkind` of a code without an `opt:` prefix.
def xa_rec_cw_fkind_nonopt(fc):
    if (al_equal(fc, 0) or (fc is None) or al_equal(fc, "bool")):
        return sym("any")
    elif al_equal(fc, 1):
        return "fix"
    elif al_truthy(xa_typ_rec_code_p(fc)):
        return [sym("m"), xa_rec_code_canon(fc)]
    elif (not stringp(fc)):
        return sym("none")
    elif al_truthy(xa_air_l_cmod_in_str_list_p(
        fc,
        [
            "i64",
            "int",
            "integer",
            "f64",
            "str",
            "sym",
            "pair",
            "list",
            "map",
            "fn",
            "i64-vec",
            "f64-vec",
            "f32-vec",
            "i32-vec",
            "u8-vec"
        ]
    )):
        return xa_air_l_guard_kind_sym(fc)
    else:
        return sym("none")

# Closed-world field table `(open-p (key required-p fkind) ...)` of a record's canonical text.
def xa_rec_cw_fields(canon):
    pr = xa_rec_code_parse(("rec:" + canon))
    return cons(xa_rec_p_open(pr), xa_rec_cw_fields_loop(xa_rec_p_fields(pr), None))

# Worker of `xa-rec-cw-fields` over parsed `(key req canonT)` fields.
def xa_rec_cw_fields_loop(fs, acc):
    if (fs is None):
        return reverse(acc)
    else:
        f = head(fs)
        return xa_rec_cw_fields_loop(tail(fs), cons([head(f), nth(1, f), xa_rec_cw_fkind(xa_rec_field_code(nth(2, f)))], acc))

# True when a value of kind `vk` passes a field guard of closed-world kind `fk`.
def xa_rec_cw_val_ok_p(vk, fk):
    if al_eq(fk, sym("any")):
        return True
    elif al_eq(fk, sym("none")):
        return None
    else:
        return xa_air_l_cw_sat_p(vk, fk)

# Entry `(key . kind)` of key `k` in a literal kind's entry list, else nil.
def xa_rec_cw_ent(k, ents):
    if (ents is None):
        return None
    elif al_equal(head(head(ents)), k):
        return head(ents)
    else:
        return xa_rec_cw_ent(k, tail(ents))

# Field `(key req fkind)` of key `k` in a closed-world field list, else nil.
def xa_rec_cw_field(k, fs):
    if (fs is None):
        return None
    elif al_equal(head(head(fs)), k):
        return head(fs)
    else:
        return xa_rec_cw_field(k, tail(fs))

# True when the literal entries `ents` satisfy every field of `fs`: a required field present, and each present field's
# value kind passing its guard.
def xa_rec_cw_lit_fields_ok_p(fs, ents):
    if (fs is None):
        return True
    else:
        f = head(fs)
        hit = xa_rec_cw_ent(head(f), ents)
        if (hit is None):
            if al_truthy(nth(1, f)):
                return None
            else:
                return xa_rec_cw_lit_fields_ok_p(tail(fs), ents)
        elif al_truthy(xa_rec_cw_val_ok_p(tail(hit), nth(2, f))):
            return xa_rec_cw_lit_fields_ok_p(tail(fs), ents)
        else:
            return None

# True when every literal key is a declared field (the exactness a closed record's predicate checks).
def xa_rec_cw_lit_keys_in_p(ents, fs):
    if (ents is None):
        return True
    elif (xa_rec_cw_field(head(head(ents)), fs) is None):
        return None
    else:
        return xa_rec_cw_lit_keys_in_p(tail(ents), fs)

# True when every map of literal kind `lk` passes the record predicate of `canon`.
def xa_rec_cw_lit_sat_p(lk, canon):
    tb = xa_rec_cw_fields(canon)
    return (
        al_or(head(tb), lambda: xa_rec_cw_lit_keys_in_p(tail(lk), tail(tb)))
        if al_truthy(xa_rec_cw_lit_fields_ok_p(tail(tb), tail(lk)))
        else None
    )

# True when every value of kind `k` passes record guard kind `g` (`(M canon)`): the same canonical record, or a literal
# satisfying it. Distinct canonical texts are never related, so any other shape keeps its guard.
def xa_rec_cw_sat_p(k, g):
    if al_equal(k, g):
        return True
    elif (not al_eq(head(g), sym("m"))):
        return None
    elif (pairp(k) and al_eq(head(k), sym("l"))):
        return xa_rec_cw_lit_sat_p(k, nth(1, g))
    else:
        return None

# Upper bound of two closed-world kinds at least one of which is a record kind: a literal joins the record it
# satisfies, and every other mix widens to plain `map` (joined on with the other side).
def xa_rec_cw_join_any(a, b):
    if (not al_truthy(xa_rec_cw_k_p(b))):
        return xa_air_l_cw_join_nonopt("map", b)
    elif (not al_truthy(xa_rec_cw_k_p(a))):
        return xa_air_l_cw_join_nonopt(a, "map")
    elif al_equal(a, b):
        return a
    elif (al_eq(head(a), sym("m")) and
        al_eq(head(b), sym("l")) and
        al_truthy(xa_rec_cw_lit_sat_p(b, nth(1, a)))):
        return a
    elif (al_eq(head(b), sym("m")) and
        al_eq(head(a), sym("l")) and
        al_truthy(xa_rec_cw_lit_sat_p(a, nth(1, b)))):
        return b
    else:
        return "map"

# Keyword name of a quoted keyword literal argument AST (`':k` -> `":k"`), else nil.
def xa_rec_cw_qkey(x):
    if al_truthy(xa_rec_kw_lit_p(x)):
        return xa_rec_kw_name(nth(1, x))
    else:
        return None

# Closed-world frame of a builtin call: `(rput key bn)` for `put`/`map-put` with a quoted keyword key, `(rget key bn)`
# for a 2-argument `get`/`map-get` with one, `(rlit keys)` for a keyword-keyed `map` literal (or the empty
# `(make-map)` its sugar expands from), else `(bi bn argc)`.
def xa_rec_cw_bi_frame(bn, args, argc):
    if (al_equal(argc, 3) and
        (al_equal(bn, "put") or al_equal(bn, "map-put")) and
        (not (xa_rec_cw_qkey(nth(1, args)) is None))):
        return [sym("rput"), xa_rec_cw_qkey(nth(1, args)), bn]
    elif (al_equal(argc, 2) and
        (al_equal(bn, "get") or al_equal(bn, "map-get")) and
        (not (xa_rec_cw_qkey(nth(1, args)) is None))):
        return [sym("rget"), xa_rec_cw_qkey(nth(1, args)), bn]
    elif (al_equal(argc, 0) and al_equal(bn, "make-map")):
        return [sym("rlit"), None]
    elif (al_equal(bn, "map") and (not al_eq(xa_rec_cw_lit_keys(args, None), sym("bad")))):
        return [sym("rlit"), xa_rec_cw_lit_keys(args, None)]
    else:
        vf = xa_vlin_sv_cw_frame(bn, args, argc)
        if (vf is None):
            return [sym("bi"), bn, argc]
        else:
            return vf

# Keys of a `(map ':k1 v1 ...)` literal's argument ASTs in order, or `'bad` unless every key is a quoted keyword and
# the arguments pair up.
def xa_rec_cw_lit_keys(args, acc):
    if (args is None):
        return reverse(acc)
    elif ((not pairp(args)) or (not pairp(tail(args))) or (xa_rec_cw_qkey(head(args)) is None)):
        return sym("bad")
    else:
        return xa_rec_cw_lit_keys(tail(tail(args)), cons(xa_rec_cw_qkey(head(args)), acc))

# Literal kind of the entries `keys` with value kinds at the odd positions of `kinds` (push order), inserted in order
# like the `map-put` chain the literal lowers to, so a repeated key keeps its last value.
def xa_rec_cw_lit_kind(keys, kinds, ents):
    if ((keys is None) or (not pairp(kinds)) or (not pairp(tail(kinds)))):
        return cons(sym("l"), ents)
    else:
        return xa_rec_cw_lit_kind(tail(keys), tail(tail(kinds)), xa_append_fast(
            xa_rec_cw_drop_ent(head(keys), ents, None),
            [cons(head(keys), xa_air_l_cw_k1(nth(1, kinds)))]
        ))

# Kind of a keyword `put` of a value of kind `kv` under key `k` into a map of kind `k0`: a record stays itself when the
# value passes the field's guard (or the key is an extra key of an open record), a literal records the entry, and
# anything else takes the builtin's own result kind.
def xa_rec_cw_put_kind(k, bn, ks, ctx):
    k0 = head(ks)
    kv = nth(2, ks)
    if al_eq(k0, sym("bot")):
        return sym("bot")
    elif (pairp(k0) and al_eq(head(k0), sym("m"))):
        tb = xa_rec_cw_fields_memo(nth(1, k0), ctx)
        f = xa_rec_cw_field(k, tail(tb))
        if (f is None):
            if al_truthy(head(tb)):
                return k0
            else:
                return "map"
        elif al_truthy(xa_rec_cw_val_ok_p(kv, nth(2, f))):
            return k0
        else:
            return "map"
    elif (pairp(k0) and al_eq(head(k0), sym("l"))):
        return cons(sym("l"), xa_append_fast(xa_rec_cw_drop_ent(k, tail(k0), None), [cons(k, kv)]))
    else:
        return xa_air_l_cw_bi_kind(bn, 3, ks)

# Literal entries without key `k`.
def xa_rec_cw_drop_ent(k, ents, acc):
    if (ents is None):
        return reverse(acc)
    elif al_equal(head(head(ents)), k):
        return xa_rec_cw_drop_ent(k, tail(ents), acc)
    else:
        return xa_rec_cw_drop_ent(k, tail(ents), cons(head(ents), acc))

# Kind of a keyword `get` of key `k` from a map of kind `k0`: a required record field's guard kind (nullable for an
# optional field), a literal entry's kind (`nil` when absent), else the builtin's own result kind.
def xa_rec_cw_get_kind(k, bn, ks, ctx):
    k0 = head(ks)
    if al_eq(k0, sym("bot")):
        return sym("bot")
    elif (pairp(k0) and al_eq(head(k0), sym("m"))):
        f = xa_rec_cw_field(k, tail(xa_rec_cw_fields_memo(nth(1, k0), ctx)))
        if ((f is None) or al_eq(nth(2, f), sym("any")) or al_eq(nth(2, f), sym("none"))):
            return sym("none")
        elif al_truthy(nth(1, f)):
            return nth(2, f)
        else:
            return xa_air_l_cw_join("nil", nth(2, f))
    elif (pairp(k0) and al_eq(head(k0), sym("l"))):
        e = xa_rec_cw_ent(k, tail(k0))
        if (e is None):
            return "nil"
        else:
            return tail(e)
    else:
        return xa_air_l_cw_bi_kind(bn, 2, ks)

# Run one closed-world record frame (`rput`, `rget`, `rlit`) over kind stack `vs`, returning `(new-stack . ctx)` (the
# context's field-table memo slot 9 is filled for the record a `put`/`get` reads).
def xa_rec_cw_step(fr, vs, ctx):
    if al_eq(head(fr), sym("vop")):
        return xa_vlin_sv_cw_step(fr, vs, ctx)
    elif al_eq(head(fr), sym("rlit")):
        pr = xa_air_l_cw_take(vs, al_wrap((2 * xa_list_len(nth(1, fr)))), None)
        return cons(cons(xa_rec_cw_lit_kind(nth(1, fr), head(pr), None), tail(pr)), ctx)
    else:
        put_p = al_eq(head(fr), sym("rput"))
        pr = xa_air_l_cw_take(vs, (3 if al_truthy(put_p) else 2), None)
        ks = xa_air_l_cw_k1_all(head(pr), None)
        k0 = head(ks)
        ctx1 = (xa_rec_cw_memo_fill(nth(1, k0), ctx) if (pairp(k0) and al_eq(head(k0), sym("m"))) else ctx)
        return cons(
            cons(
                (
                    xa_rec_cw_put_kind(nth(1, fr), nth(2, fr), ks, ctx1)
                    if al_truthy(put_p)
                    else xa_rec_cw_get_kind(nth(1, fr), nth(2, fr), ks, ctx1)
                ),
                tail(pr)
            ),
            ctx1
        )

# Closed-world field table of `canon` from the context memo (slot 9), parsing it when absent.
def xa_rec_cw_fields_memo(canon, ctx):
    hit = xa_sb_get_val(canon, ctx[9])
    if (hit is None):
        return xa_rec_cw_fields(canon)
    else:
        return hit

# Context with `canon`'s closed-world field table memoized in slot 9 (field tables are never nil).
def xa_rec_cw_memo_fill(canon, ctx):
    if al_truthy(xa_sb_has_p(canon, ctx[9])):
        return ctx
    else:
        return xa_air_l_cw_ctx_set(ctx, 9, xa_sb_put(canon, xa_rec_cw_fields(canon), ctx[9]))

# Struct kind of a raw struct constructor `(__xa_raw_{f64,i64}_struct 'tag f1 ... fn)`: its `n` fields and tag are
# exactly what the struct guard checks (the plain raw kind when the tag is not a symbol).
def xa_air_l_cw_raw_ctor_kind(f64_p, args, argc):
    tg = (xa_air_l_unwrap_tag_sym(head(args)) if pairp(args) else None)
    if (symbolp(tg) and (not (tg is None)) and (argc >= 2)):
        return [
            sym("s"),
            (sym("raw-f64-struct") if al_truthy(f64_p) else sym("raw-i64-struct")),
            al_wrap((argc - 1)),
            symbol_to_string(tg)
        ]
    elif al_truthy(f64_p):
        return "raw-f64-struct"
    else:
        return "raw-i64-struct"

# Struct/tuple kind of a builtin `(vec x0 ...)` call: boxed struct when `x0` is a quoted non-nil symbol, ADT tag range
# with exact length when `x0` is a fixnum literal, else plain tuple `(S tup argc)`.
def xa_air_l_cw_vec_lit_kind(args, argc):
    a0 = (head(args) if pairp(args) else None)
    if (argc < 1):
        return [sym("s"), sym("tup"), 0]
    elif (pairp(a0) and
        al_truthy(xa_air_proper_list_p(a0)) and
        al_num_eq(xa_list_len(a0), 2) and
        al_truthy(xa_air_l_sym_eq(head(a0), "quote")) and
        symbolp(nth(1, a0)) and
        (not (nth(1, a0) is None))):
        return [sym("s"), sym("struct"), al_wrap((argc - 1)), symbol_to_string(nth(1, a0))]
    elif (numberp(a0) and (not f64p(a0)) and al_truthy(xa_air_l_fixnum_fits(a0))):
        return [sym("r"), a0, a0, argc]
    else:
        return [sym("s"), sym("tup"), argc]

# The kind a verified plain-vector hypothesis assumes: a plain boxed vector of unknown length.
def xa_cwh_plain_kind():
    return [sym("s"), sym("tup"), None]

# True when every value of closed-world kind `k` is a plain tag-5 boxed vector (subtag 104): a plain vector or tuple,
# a boxed struct, a `pvec` root, or an ADT value (`(R lo hi ...)`, which also types a vector literal whose first
# element is a fixnum).
def xa_cwh_plain_k_p(k):
    return (
        pairp(k) and
        (
            pairp(tail(k)) and
            (
                al_eq(head(k), sym("r")) or
                (
                    al_eq(head(k), sym("s")) and
                    (
                        al_eq(nth(1, k), sym("tup")) or
                        (al_eq(nth(1, k), sym("struct")) or al_eq(nth(1, k), sym("pvec")))
                    )
                )
            )
        )
    )

# True when an argument of kind `k` satisfies hypothesis `h` (`'bot`, a value that never arrives, satisfies all).
def xa_cwh_sat_p(k, h):
    if al_eq(k, sym("bot")):
        return True
    elif al_truthy(xa_cwh_plain_k_p(h)):
        return xa_cwh_plain_k_p(k)
    else:
        return xa_air_l_cw_sat_p(k, h)

# Hypothesis-eligible helpers: non-entry `def-` definitions that are neither hook names nor explicitly exported,
# mapped to their def records (a name defined twice maps to `'dup` and is never eligible). A unit record predicate
# `__xa_recg_*` never is: synthesized guards call it before their parameter's guard kind holds, which the walk (binding
# each parameter to its guard kind throughout the body) would otherwise count as a proof.
def xa_cwh_elig(defs, locals, exports, tfn, acc):
    if (defs is None):
        return acc
    else:
        d = head(defs)
        nm = nth(0, d)
        return xa_cwh_elig(tail(defs), locals, exports, tfn, (acc if (not (stringp(nm) and al_truthy(xa_sb_get_val(nm, locals)))) else (xa_sb_put(nm, sym("dup"), acc) if al_truthy(xa_sb_has_p(nm, acc)) else (acc if ((not (nth(5, d) is None)) or
            al_equal(nm, tfn) or
            al_truthy(xa_air_l_cw_hook_name_p(nm)) or
            al_truthy(xa_sb_has_p(nm, exports)) or
            al_truthy(string_eq_at(nm, 0, "__xa_recg_"))) else xa_sb_put(nm, d, acc)))))

# True when `nm` is a hypothesis-eligible helper of the closed-world context `ctx`.
def xa_cwh_elig_p(nm, ctx):
    eh = ctx[10]
    return (pairp(eh) and pairp(xa_sb_get_val(nm, head(eh))))

# Guard kinds of `nm`'s parameters with each hypothesis of `nm` in force taking its slot's place.
def xa_cwh_guards(nm, gs, ctx):
    eh = ctx[10]
    hs = (xa_sb_get_val(nm, tail(eh)) if pairp(eh) else None)
    if (hs is None):
        return gs
    else:
        return xa_cwh_zip_guards(hs, gs, None)

# Worker of `xa-cwh-guards`: a hypothesis wins over the guard kind of its slot.
def xa_cwh_zip_guards(hs, gs, acc):
    if ((not pairp(hs)) and (not pairp(gs))):
        return reverse(acc)
    else:
        return xa_cwh_zip_guards((tail(hs) if pairp(hs) else None), (tail(gs) if pairp(gs) else None), cons(
            (head(hs) if (pairp(hs) and (not (head(hs) is None))) else (head(gs) if pairp(gs) else None)),
            acc
        ))

# Track one direct call of eligible helper `nm` with argument kinds `kinds` in context slot 11.
def xa_cwh_note(nm, kinds, ctx):
    eh = ctx[10]
    if ((not pairp(eh)) or (not pairp(xa_sb_get_val(nm, head(eh))))):
        return ctx
    else:
        tr = ctx[11]
        old = xa_sb_get_val(nm, tr)
        n = xa_list_len(nth(1, xa_sb_get_val(nm, head(eh))))
        return xa_air_l_cw_ctx_set(
            ctx,
            11,
            xa_sb_put(
                nm,
                xa_cwh_merge(xa_air_l_nth_or_nil(old, 0), xa_air_l_nth_or_nil(old, 1), xa_air_l_nth_or_nil(old, 2), al_bool((old is None)), kinds, xa_sb_get_val(nm, tail(eh)), n, None, None, None),
                tr
            )
        )

# Per-parameter call tracking `(recs plains oks)`: the record kind every call passing one passed (`'mix` for two
# different ones), whether some call passed a plain vector, and whether every call satisfied the slot's hypothesis.
def xa_cwh_merge(rs, ps, oks, fresh, ks, hs, n, racc, pacc, oacc):
    if (n <= 0):
        return [reverse(racc), reverse(pacc), reverse(oacc)]
    else:
        k = (xa_air_l_cw_k1(head(ks)) if pairp(ks) else sym("none"))
        r0 = (head(rs) if pairp(rs) else None)
        h = (head(hs) if pairp(hs) else None)
        r1 = (r0 if (not al_truthy(xa_rec_cw_k_p(k))) else (k if ((r0 is None) or al_equal(r0, k)) else sym("mix")))
        p1 = (True if ((pairp(ps) and al_truthy(head(ps))) or al_truthy(xa_cwh_plain_k_p(k))) else None)
        o1 = (
            True
            if ((al_truthy(fresh) or (pairp(oks) and al_truthy(head(oks)))) and
                ((h is None) or al_truthy(xa_cwh_sat_p(k, h))))
            else None
        )
        return xa_cwh_merge((tail(rs) if pairp(rs) else None), (tail(ps) if pairp(ps) else None), (tail(oks) if pairp(oks) else None), fresh, (tail(ks) if pairp(ks) else None), (tail(hs) if pairp(hs) else None), al_wrap((n - 1)), cons(r1, racc), cons(p1, pacc), cons(o1, oacc))

# One closed-world walk under hypotheses `hyps`, returning `(list sr ctx1 logs)` so `xa-cwh-solve` can reuse the base
# pass's converged return kinds, caller graph, and logs for incremental hypothesis iterations.
# local
def xa_cwh_pass_raw(defs, sqs, ir, cands, fn_sigs, elig, hyps):
    names = tail(ir)
    bottoms = xa_air_l_cw_bot_kinds(names, {})
    eh = cons(elig, hyps)
    ctx0 = [cands, fn_sigs, {}, {}, bottoms, {}, None, None, {}, {}, eh, {}, {}]
    fx = xa_air_l_cw_fix(
        names,
        bottoms,
        head(ir),
        ctx0,
        al_wrap((al_wrap((8 * xa_list_len(names))) + 64)),
        {}
    )
    ctx1 = head(fx)
    sctx = [
        cands,
        fn_sigs,
        xa_air_l_cw_init_proofs(map_keys(cands), cands, {}),
        {},
        ctx1[4],
        {},
        None,
        None,
        ctx1[8],
        ctx1[9],
        eh,
        {},
        {}
    ]
    sr = (
        xa_air_l_cw_scan_defs(defs, sqs, sctx, {})
        if (tail(fx) is None)
        else xa_air_l_cw_scan_logged(defs, sqs, head(ir), tail(fx), sctx, {})
    )
    return [sr, ctx1, tail(fx)]

# One closed-world walk under hypotheses `hyps` (the return-kind fixpoint, then the final scan), returning its
# `(ctx . body-kinds)`; `ir` is xa-air-l-cw-infer-defs of `defs`.
def xa_cwh_pass(defs, sqs, ir, cands, fn_sigs, elig, hyps):
    return nth(0, xa_cwh_pass_raw(defs, sqs, ir, cands, fn_sigs, elig, hyps))

# Seeds the backward BFS queue and seen set with every hypothesis target in `dm`, then runs `xa-cwh-aff-bfs`.
# local
# !unique: seen: !map
def xa_cwh_aff_seed(ks, callers, dm, wl, seen: dict[Any, Any]):
    if (ks is None):
        return xa_cwh_aff_bfs(wl, None, callers, dm, seen, wl)
    else:
        nm = head(ks)
        if (al_truthy(xa_sb_has_p(nm, dm)) and (not (nm in seen))):
            return xa_cwh_aff_seed(tail(ks), callers, dm, cons(nm, wl), map_put(seen, nm, True))
        else:
            return xa_cwh_aff_seed(tail(ks), callers, dm, wl, seen)

# Backward BFS over caller graph `callers`: collects every inferred def in `dm` that is in `hyps` or transitively calls
# one, returning `(aff-list . aff-set)`.
# local
# !unique: seen: !map
def xa_cwh_aff_bfs(wl, cs_rem, callers, dm, seen: dict[Any, Any], acc):
    if pairp(cs_rem):
        c = head(cs_rem)
        if (al_truthy(xa_sb_has_p(c, dm)) and (not (c in seen))):
            return xa_cwh_aff_bfs(cons(c, wl), tail(cs_rem), callers, dm, map_put(seen, c, True), cons(c, acc))
        else:
            return xa_cwh_aff_bfs(wl, tail(cs_rem), callers, dm, seen, acc)
    elif (wl is None):
        return cons(acc, seen)
    else:
        nm = head(wl)
        cs = xa_sb_get_val(nm, callers)
        return xa_cwh_aff_bfs(tail(wl), (None if (cs is None) else map_keys(cs)), callers, dm, seen, acc)

# Resets return kinds of affected defs `xs` to `'bot` while leaving all unaffected entries of `rk` intact.
# local
def xa_cwh_reset_rk(xs, rk):
    if (xs is None):
        return rk
    else:
        return xa_cwh_reset_rk(tail(xs), xa_sb_put(head(xs), sym("bot"), rk))

# Incremental closed-world walk under `hyps`: re-runs `xa-air-l-cw-fix` only on the backward-reachable affected subset
# from `hyps` (reusing `base`'s converged return kinds, caller graph, memo caches, and logs for all unaffected defs).
# local
def xa_cwh_pass_inc(defs, sqs, ir, cands, fn_sigs, elig, hyps, base):
    logs0 = nth(2, base)
    if (logs0 is None):
        return xa_cwh_pass(defs, sqs, ir, cands, fn_sigs, elig, hyps)
    else:
        dm = head(ir)
        names = tail(ir)
        ctx_b = nth(1, base)
        rk0 = ctx_b[4]
        callers0 = ctx_b[5]
        bcache0 = ctx_b[8]
        rcache0 = ctx_b[9]
        aff = xa_cwh_aff_seed(map_keys(hyps), callers0, dm, None, {})
        aff_list = head(aff)
        aff_set = tail(aff)
        eh = cons(elig, hyps)
        if (aff_list is None):
            sctx = [
                cands,
                fn_sigs,
                xa_air_l_cw_init_proofs(map_keys(cands), cands, {}),
                {},
                rk0,
                {},
                None,
                None,
                bcache0,
                rcache0,
                eh,
                {},
                {}
            ]
            return xa_air_l_cw_scan_logged(defs, sqs, dm, logs0, sctx, {})
        else:
            rk_seed = xa_cwh_reset_rk(aff_list, rk0)
            ctx0 = [cands, fn_sigs, {}, {}, rk_seed, callers0, None, None, bcache0, rcache0, eh, {}, {}]
            fx = xa_air_l_cw_fix(
                aff_list,
                aff_set,
                dm,
                ctx0,
                al_wrap((al_wrap((8 * xa_list_len(names))) + 64)),
                logs0
            )
            ctx1 = head(fx)
            sctx = [
                cands,
                fn_sigs,
                xa_air_l_cw_init_proofs(map_keys(cands), cands, {}),
                {},
                ctx1[4],
                {},
                None,
                None,
                ctx1[8],
                ctx1[9],
                eh,
                {},
                {}
            ]
            if (tail(fx) is None):
                return xa_air_l_cw_scan_defs(defs, sqs, sctx, {})
            else:
                return xa_air_l_cw_scan_logged(defs, sqs, dm, tail(fx), sctx, {})

# Closed-world analysis with verified parameter kind hypotheses: the walk without hypotheses when no helper seeds one,
# else the first walk under which every remaining hypothesis holds (at most 5 rounds, then none).
def xa_cwh_solve(defs, sqs, cands, fn_sigs, elig):
    ir = xa_air_l_cw_infer_defs(defs, sqs, {}, None)
    b0 = xa_cwh_pass_raw(defs, sqs, ir, cands, fn_sigs, elig, {})
    sr0 = nth(0, b0)
    seeds = xa_cwh_seeds(defs, sqs, elig, head(sr0), {})
    if al_num_eq(al_len(seeds), 0):
        return sr0
    else:
        return xa_cwh_iter_inc(defs, sqs, ir, cands, fn_sigs, elig, seeds, sr0, b0, 0)

# Incremental re-walk under `hyps` until no hypothesis fails; `sr0`/`b0` hold the base walk without hypotheses.
# local
def xa_cwh_iter_inc(defs, sqs, ir, cands, fn_sigs, elig, hyps, sr0, b0, round):
    sr = xa_cwh_pass_inc(defs, sqs, ir, cands, fn_sigs, elig, hyps, b0)
    pr = xa_cwh_prune(map_keys(hyps), hyps, head(sr)[11], head(sr)[3], None)
    if (not al_truthy(tail(pr))):
        return sr
    elif ((round >= 4) or al_num_eq(al_len(head(pr)), 0)):
        return sr0
    else:
        return xa_cwh_iter_inc(defs, sqs, ir, cands, fn_sigs, elig, head(pr), sr0, b0, al_wrap((round + 1)))

# Hypotheses without the ones a call failed (all of a helper that escaped or was never called); `(hyps . changed)`.
def xa_cwh_prune(names, hyps, tr, esc, changed):
    if (names is None):
        return cons(hyps, changed)
    else:
        nm = head(names)
        te = xa_sb_get_val(nm, tr)
        hs = xa_sb_get_val(nm, hyps)
        nhs = (
            None
            if ((te is None) or al_truthy(xa_sb_has_p(nm, esc)))
            else xa_cwh_keep(hs, nth(2, te), None)
        )
        if al_equal(nhs, hs):
            return xa_cwh_prune(tail(names), hyps, tr, esc, changed)
        elif al_truthy(xa_air_l_has_nonnil_p(nhs)):
            return xa_cwh_prune(tail(names), xa_sb_put(nm, nhs, hyps), tr, esc, True)
        else:
            return xa_cwh_prune(tail(names), map_del(hyps, nm), tr, esc, True)

# Hypotheses `hs` with each slot every call did not satisfy (`oks`) cleared.
def xa_cwh_keep(hs, oks, acc):
    if (not pairp(hs)):
        return reverse(acc)
    else:
        return xa_cwh_keep(tail(hs), (tail(oks) if pairp(oks) else None), cons(
            (head(hs) if ((not (head(hs) is None)) and pairp(oks) and al_truthy(head(oks))) else None),
            acc
        ))

# Seed hypotheses from the tracking of a walk without them: per eligible, non-escaped helper, its parameters' seeds. A
# plain-vector seed needs a single-form, setq-free, self-tail loop body: the shape whose entry guards the self-tail
# bypass (xa-air-l-s1-plan) skips on every iteration.
def xa_cwh_seeds(defs, sqs, elig, ctx, acc):
    if (defs is None):
        return acc
    else:
        d = head(defs)
        nm = nth(0, d)
        te = (
            xa_sb_get_val(nm, ctx[11])
            if (stringp(nm) and al_eq(xa_sb_get_val(nm, elig), d) and (not al_truthy(xa_sb_has_p(nm, ctx[3]))))
            else None
        )
        body = nth(4, d)
        sq = head(sqs)
        loop_p = (
            (
                (
                    (
                        (
                            xa_air_l_s1_mentions_p([head(body)], string_to_symbol(nm))
                            if al_truthy(xa_air_l_cw_tail_self_p(nm, body))
                            else None
                        )
                        if ((sq is None) or al_num_eq(al_len(sq), 0))
                        else None
                    )
                    if (tail(body) is None)
                    else None
                )
                if pairp(body)
                else None
            )
            if pairp(te)
            else None
        )
        hs = (
            None
            if (te is None)
            else xa_cwh_seed_params(nth(9, d), xa_air_l_cw_guards(d), nth(0, te), nth(1, te), sq, loop_p, None)
        )
        return xa_cwh_seeds(tail(defs), tail(sqs), elig, ctx, (xa_sb_put(nm, hs, acc) if al_truthy(xa_air_l_has_nonnil_p(hs)) else acc))

# Per-parameter seeds: the record kind every record-passing call agreed on, for an unguarded or `map`-guarded
# parameter, or the plain-vector kind for an unguarded or `vec`-guarded loop parameter some call passes one; never a
# parameter the body reassigns (`sq`).
def xa_cwh_seed_params(rnames, gs, rs, ps, sq, loop_p, acc):
    if (not pairp(rnames)):
        return reverse(acc)
    else:
        pn = head(rnames)
        g = (head(gs) if pairp(gs) else None)
        r = (head(rs) if pairp(rs) else None)
        h = (None if ((not stringp(pn)) or ((not (sq is None)) and al_truthy(xa_sb_has_p(pn, sq)))) else (r if (((g is None) or al_equal(g, "map")) and al_truthy(xa_rec_cw_k_p(r))) else ("plist" if al_equal(g, "list") else (xa_cwh_plain_kind() if (al_truthy(loop_p) and
            pairp(ps) and
            al_truthy(head(ps)) and
            ((g is None) or al_equal(g, "vec"))) else None))))
        return xa_cwh_seed_params(tail(rnames), (tail(gs) if pairp(gs) else None), (tail(rs) if pairp(rs) else None), (tail(ps) if pairp(ps) else None), sq, loop_p, cons(h, acc))

# Apply verified hypotheses (`eh`, context slot 10) to the rewritten definitions: a `(kind map)` fact on each record
# parameter, and a never-failing `__xa_plain_vec_p` guard around the body for each plain-vector one.
def xa_cwh_apply_defs(defs, sqs, eh, acc):
    if (defs is None):
        return reverse(acc)
    else:
        d = head(defs)
        hs = (xa_sb_get_val(nth(0, d), tail(eh)) if (pairp(eh) and stringp(nth(0, d))) else None)
        return xa_cwh_apply_defs(tail(defs), tail(sqs), eh, cons(
            (
                d
                if (hs is None)
                else xa_dws_def_keep(
                    d,
                    cons(
                        nth(0, d),
                        cons(
                            xa_cwh_map_facts(nth(1, d), hs, None),
                            cons(
                                nth(2, d),
                                cons(nth(3, d), cons(xa_cwh_wrap_plain(nth(4, d), nth(9, d), hs), xa_air_l_def_tail(d, 5)))
                            )
                        )
                    )
                )
            ),
            acc
        ))

# Parameter specs with `(kind map)` / `(kind list)` added for verified record / proper-list hypotheses.
def xa_cwh_map_facts(ps, hs, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        f0 = (nth(2, p) if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p)))) else None)
        h = (head(hs) if pairp(hs) else None)
        nf = (["kind", "map"] if al_truthy(xa_rec_cw_k_p(h)) else (["kind", "list"] if al_equal(h, "plist") else None))
        add_p = (
            al_bool((not (nf is None))) and
            (pairp(p) and (pairp(tail(p)) and al_bool((not al_truthy(xa_air_h2l_bce_mem_fact_p(nf, f0))))))
        )
        return xa_cwh_map_facts(tail(ps), (tail(hs) if pairp(hs) else None), cons(([nth(0, p), nth(1, p), cons(nf, f0)] if al_truthy(add_p) else p), acc))

# Single-form body wrapped in one `(if (__xa_plain_vec_p p) ... (__xa_b_error ...))` guard per plain-vector parameter,
# the synthesized guard shape xa-air-l-s1-plan peels.
def xa_cwh_wrap_plain(body, rnames, hs):
    if ((not pairp(body)) or (not (tail(body) is None))):
        return body
    else:
        return [xa_cwh_wrap_plain_loop(head(body), rnames, hs)]

# Worker of `xa-cwh-wrap-plain`.
def xa_cwh_wrap_plain_loop(core, rnames, hs):
    if ((not pairp(rnames)) or (not pairp(hs))):
        return core
    else:
        return xa_cwh_wrap_plain_loop((
            [
                sym("if"),
                [sym("__xa_plain_vec_p"), string_to_symbol(head(rnames))],
                core,
                [sym("__xa_b_error"), "Runtime type error\n"]
            ]
            if (al_truthy(xa_cwh_plain_k_p(head(hs))) and stringp(head(rnames)))
            else core
        ), tail(rnames), tail(hs))

# local
def xa_air_opt_gvn_val_el_store_p(op, args, valtbl):
    if (al_equal(op, "l.storex") and
        pairp(args) and
        pairp(tail(args)) and
        pairp(tail(tail(args))) and
        pairp(tail(tail(tail(args)))) and
        pairp(tail(tail(tail(tail(args)))))):
        base = nth(1, args)
        idx = nth(2, args)
        off = nth(4, args)
        return (
            (
                (
                    al_eq(xa_air_v_op_tag(off), sym("imm-i")) and
                    (
                        numberp(xa_air_v_op_arg1(off)) and
                        (
                            al_bool((xa_air_v_op_arg1(off) >= 11)) and
                            al_bool((not (al_eq(xa_air_v_op_tag(idx), sym("imm-i")) and
                                numberp(xa_air_v_op_arg1(idx)) and
                                (xa_air_v_op_arg1(idx) < 0))))
                        )
                    )
                )
                if al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(base), valtbl), "val"))
                else None
            )
            if al_eq(xa_air_v_op_tag(base), sym("var"))
            else None
        )
    elif (al_equal(op, "l.store") and pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))):
        base = nth(1, args)
        off = nth(2, args)
        return (
            (
                (
                    al_eq(xa_air_v_op_tag(off), sym("imm-i")) and
                    (numberp(xa_air_v_op_arg1(off)) and al_bool((xa_air_v_op_arg1(off) >= 11)))
                )
                if al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(base), valtbl), "val"))
                else None
            )
            if al_eq(xa_air_v_op_tag(base), sym("var"))
            else None
        )
    else:
        return None

# local
def xa_air_opt_gvn_store_keep_key_p(k, val_el_p, valtbl):
    if (not al_truthy(xa_air_opt_gvn_key_mem_p(k))):
        return True
    elif (not al_truthy(val_el_p)):
        return None
    elif al_equal(k, "l.tc.load:sandbox"):
        return True
    elif al_truthy(string_eq_at(k, 0, "l.load.imm:")):
        return True
    elif al_truthy(string_eq_at(k, 0, "l.load:var:-5:i64:")):
        return True
    elif (al_truthy(string_eq_at(k, 0, "l.load:var:3:i64:")) and (al_len(k) > 17)):
        return xa_air_opt_licm_pvec_kind_p(xa_air_v_val_facts(al_sub(k, 17, al_len(k)), valtbl))
    else:
        return None

# Filter GVN state across a plain store via O(1) safe-pm check + unordered `map-fold` (zero `map-keys` sort).
def xa_air_opt_gvn_filter_store(av, op, args, valtbl):
    m = av[0]
    spm = xa_air_opt_gvn_av_safe(av)
    if (al_num_eq(al_len(m), 0) or al_eq(spm[0], m)):
        return av
    else:
        val_el_p = xa_air_opt_gvn_val_el_store_p(op, args, valtbl)
        pm = al_map_fold((lambda acc, k, ent: (
            xa_air_opt_pmap_add(acc, k, ent)
            if ((not (ent is None)) and al_truthy(xa_air_opt_gvn_store_keep_key_p(k, val_el_p, valtbl)))
            else acc
        )), xa_air_opt_pmap_empty(), m)
        if al_num_eq(pm[2], al_len(m)):
            return av
        else:
            return [pm[0], pm[1], pm[2], spm]

# local
def xa_air_ptw_kind_ok_p(k):
    return (
        al_eq(k, sym("i64")) or
        (
            al_eq(k, sym("f64")) or
            (al_eq(k, sym("i32")) or (al_eq(k, sym("f32")) or al_eq(k, sym("u8"))))
        )
    )

# local
def xa_air_ptw_kind_str(k):
    if al_eq(k, sym("i64")):
        return "i64-vec"
    elif al_eq(k, sym("f64")):
        return "f64-vec"
    elif al_eq(k, sym("i32")):
        return "i32-vec"
    elif al_eq(k, sym("f32")):
        return "f32-vec"
    elif al_eq(k, sym("u8")):
        return "u8-vec"
    else:
        return None

# local
def xa_air_ptw_trap_rt_p(rtn):
    return (
        (
            al_or(
                string_eq_at(rtn, 0, "rt_err_"),
                lambda: al_or(
                    string_eq_at(rtn, 0, "rt_prim_oob"),
                    lambda: al_or(string_eq_at(rtn, 0, "rt_w1d_err_"), lambda: al_equal(rtn, "rt_sb_stack_err"))
                )
            )
            if (not al_equal(rtn, "rt_err_i64_msg"))
            else None
        )
        if stringp(rtn)
        else None
    )

# Pure read-only zero-alloc-on-return runtime callees safe inside `<fn>__pwf` twins (cannot allocate or trigger GC on
# any returning path, so the entry `rt_w1d_vec_writable` proof holds; `rt_b_vec_ref` is excluded because raw-f64
# structs box via `rt_f64_box`; `rt_b_u8_vec_eq_range` never charges sandbox fuel since twin entry proves `sandbox != 2`).
# local
def xa_air_ptw_ro_rt_p(rtn):
    return (
        stringp(rtn) and
        (
            al_equal(rtn, "rt_b_u8_vec_ref") or
            (
                al_equal(rtn, "rt_b_i32_vec_ref") or
                (
                    al_equal(rtn, "rt_b_u8_vec_u16_at") or
                    (
                        al_equal(rtn, "rt_b_u8_vec_u32_at") or
                        (
                            al_equal(rtn, "rt_b_u8_vec_u56_at") or
                            (
                                al_equal(rtn, "rt_b_char_code_at") or
                                (
                                    al_equal(rtn, "rt_b_u8_vec_eq_range") or
                                    (al_equal(rtn, "rt_b_car") or al_equal(rtn, "rt_b_cdr"))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# local
def xa_air_ptw_fbip_rt_p(rtn):
    k = xa_air_pwf_rt_kind(rtn)
    return (xa_air_ptw_kind_ok_p(k) if (not (k is None)) else None)

# local
def xa_air_ptw_sites_kind_ok_p(sites):
    if (sites is None):
        return True
    elif (not al_truthy(xa_air_ptw_kind_ok_p(nth(5, head(sites))))):
        return None
    else:
        return xa_air_ptw_sites_kind_ok_p(tail(sites))

# local
def xa_air_ptw_has_pfx_p(ks):
    if (ks is None):
        return None
    elif (stringp(head(ks)) and al_truthy(string_eq_at(head(ks), 0, "ptw_"))):
        return True
    else:
        return xa_air_ptw_has_pfx_p(tail(ks))

# local
def xa_air_ptw_in_ints_p(x, xs):
    if (xs is None):
        return None
    elif al_num_eq(x, head(xs)):
        return True
    else:
        return xa_air_ptw_in_ints_p(x, tail(xs))

# True when every predecessor edge of block `f` originates inside `guards` (making `f` 100% dead in `<fn>__pwf`).
# local
def xa_air_ptw_fpreds_all_guards_p(es, guards):
    if (es is None):
        return True
    elif (not al_truthy(xa_air_ptw_in_ints_p(nth(0, head(es)), guards))):
        return None
    else:
        return xa_air_ptw_fpreds_all_guards_p(tail(es), guards)

# Collect fail blocks of `sites` whose every predecessor is in `guards` (dead after PTW skips `guards`).
# local
def xa_air_ptw_collect_deadf(sites, preds, acc):
    if (sites is None):
        return acc
    else:
        s = head(sites)
        f = nth(3, s)
        es = preds.get(f)
        return xa_air_ptw_collect_deadf(tail(sites), preds, (
            map_put(acc, f, True)
            if (pairp(es) and al_truthy(xa_air_ptw_fpreds_all_guards_p(es, nth(6, s))))
            else acc
        ))

# Collect cold 4-inst fbox fail blocks belonging strictly to recognized sites whose vector & kind match.
# local
def xa_air_ptw_collect_fbox(sites, blocks, acc):
    if (sites is None):
        return acc
    else:
        s = head(sites)
        f = nth(3, s)
        m = xa_air_ptw_match_fbox_cold(al_vec_ref(blocks, f))
        return xa_air_ptw_collect_fbox(tail(sites), blocks, (
            map_put(acc, f, True)
            if ((not (m is None)) and
                al_eq(nth(0, m), nth(5, s)) and
                al_equal(xa_air_pwf_var(nth(1, m)), nth(4, s)))
            else acc
        ))

# local
def xa_air_ptw_ovf_alu_p(op):
    return (al_equal(op, "l.add.ovf") or (al_equal(op, "l.sub.ovf") or al_equal(op, "l.mul.ovf")))

# local
def xa_air_ptw_match_fbox_cold(blk):
    insts = xa_air_blk_insts(blk)
    term = xa_air_blk_term(blk)
    targs = (None if (term is None) else xa_air_term_args(term))
    if (not (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")) and
        (xa_air_blk_params(blk) is None) and
        al_num_eq(xa_air_v_ninsts(insts), 4) and
        (not (term is None)) and
        al_equal(str(xa_air_term_op(term)), "jump") and
        pairp(targs) and
        (tail(targs) is None) and
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")))):
        return None
    else:
        i0 = xa_air_v_inst_at(insts, 0)
        i1 = xa_air_v_inst_at(insts, 1)
        i2 = xa_air_v_inst_at(insts, 2)
        i3 = xa_air_v_inst_at(insts, 3)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        a2 = xa_air_inst_args(i2)
        a3 = xa_air_inst_args(i3)
        p0 = xa_air_pwf_dst(i0)
        bx = xa_air_pwf_dst(i2)
        dst = xa_air_pwf_dst(i3)
        rtn = (
            xa_air_v_callee_name(a3)
            if (al_equal(xa_air_pwf_op(i3), "call.rt") and
                al_num_eq(xa_list_len(a3), 4) and
                (not (dst is None)))
            else None
        )
        kind = (sym("f64") if al_equal(rtn, "rt_fbip_f64_vec_set") else (sym("f32") if al_equal(rtn, "rt_fbip_f32_vec_set") else None))
        if ((not (kind is None)) and
            (not (p0 is None)) and
            (not (bx is None)) and
            (xa_air_inst_attrs(i0) is None) and
            (xa_air_inst_attrs(i1) is None) and
            (xa_air_inst_attrs(i2) is None) and
            (xa_air_inst_attrs(i3) is None) and
            al_equal(xa_air_pwf_op(i0), "l.alloc") and
            al_equal(a0, [[sym("imm-i"), 16], [sym("imm-i"), 4312]]) and
            al_equal(xa_air_pwf_op(i1), "l.store") and
            al_num_eq(xa_list_len(a1), 4) and
            al_equal(nth(0, a1), [sym("imm-type"), "f64"]) and
            al_equal(xa_air_pwf_var(nth(1, a1)), p0) and
            al_equal(nth(2, a1), [sym("imm-i"), 8]) and
            al_equal(xa_air_pwf_op(i2), "l.tag") and
            al_num_eq(xa_list_len(a2), 2) and
            al_equal(xa_air_pwf_var(nth(0, a2)), p0) and
            al_equal(nth(1, a2), [sym("imm-i"), 5]) and
            al_equal(xa_air_pwf_var(nth(3, a3)), bx)):
            return [
                kind,
                nth(1, a3),
                nth(2, a3),
                nth(3, a1),
                dst,
                xa_air_v_op_arg1(head(targs)),
                xa_air_v_op_arg2(head(targs)),
                p0,
                bx
            ]
        else:
            return None

# Scan instructions of one block for strict no-alloc/no-GC/no-sandbox eligibility; returns (ok . callees).
# Direct calls are tagged `'call`; tailcalls are tagged `'tc` in `xa-air-ptw-scan-blks`.
# local
def xa_air_ptw_scan_insts(insts, i, n, callees):
    if (i >= n):
        return cons(True, callees)
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        if (al_truthy(xa_air_pwf_safe_inst_p(ins)) or al_truthy(xa_air_ptw_ovf_alu_p(op))):
            return xa_air_ptw_scan_insts(insts, al_wrap((i + 1)), n, callees)
        elif al_equal(op, "call.rt"):
            rtn = xa_air_v_callee_name(args)
            if (al_truthy(xa_air_ptw_trap_rt_p(rtn)) or
                al_truthy(xa_air_ptw_fbip_rt_p(rtn)) or
                al_truthy(xa_air_ptw_ro_rt_p(rtn))):
                return xa_air_ptw_scan_insts(insts, al_wrap((i + 1)), n, callees)
            else:
                return cons(None, None)
        elif (al_equal(op, "call") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "wproof")))):
            return xa_air_ptw_scan_insts(insts, al_wrap((i + 1)), n, cons(cons(sym("call"), cons(str(xa_air_v_op_arg1(head(args))), tail(args))), callees))
        else:
            return cons(None, None)

# Scan all blocks of fn for no-alloc/no-GC eligibility (`deadf` & cold fbox blocks are replaced in `<fn>__pwf`).
# local
def xa_air_ptw_scan_blks(blocks, b, nb, deadf, fboxm, callees):
    if (b >= nb):
        return cons(True, callees)
    elif ((b in deadf) or (b in fboxm)):
        return xa_air_ptw_scan_blks(blocks, al_wrap((b + 1)), nb, deadf, fboxm, callees)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        targs = (None if (term is None) else xa_air_term_args(term))
        if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")):
            return cons(None, None)
        else:
            ir = xa_air_ptw_scan_insts(insts, 0, xa_air_v_ninsts(insts), callees)
            if (not al_truthy(head(ir))):
                return cons(None, None)
            elif (al_equal(top, "jump") or
                al_equal(top, "br") or
                al_equal(top, "switch") or
                al_equal(top, "ret") or
                al_equal(top, "trap") or
                al_equal(top, "unreachable")):
                return xa_air_ptw_scan_blks(blocks, al_wrap((b + 1)), nb, deadf, fboxm, tail(ir))
            elif (al_equal(top, "tailcall") and
                pairp(targs) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_term_attrs(term), "wproof")))):
                return xa_air_ptw_scan_blks(blocks, al_wrap((b + 1)), nb, deadf, fboxm, cons(cons(sym("tc"), cons(str(xa_air_v_op_arg1(head(targs))), tail(targs))), tail(ir)))
            else:
                return cons(None, None)

# local
def xa_air_ptw_has_loop_p(blocks, b, nb):
    if (b >= nb):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header")):
        return True
    else:
        return xa_air_ptw_has_loop_p(blocks, al_wrap((b + 1)), nb)

# local
def xa_air_ptw_sites_kind(sites, k):
    if (sites is None):
        return k
    else:
        sk = nth(5, head(sites))
        if (k is None):
            return xa_air_ptw_sites_kind(tail(sites), sk)
        elif al_eq(k, sk):
            return xa_air_ptw_sites_kind(tail(sites), k)
        else:
            return sym("mix")

# local
def xa_air_ptw_all_names(fns, acc):
    if (fns is None):
        return acc
    else:
        return xa_air_ptw_all_names(tail(fns), map_put(acc, xa_air_fn_name(head(fns)), True))

# Analyze one function into `#(fn plist avail-ps kind sites callees blkidx rr preds deadf)` or nil.
# local
def xa_air_ptw_analyze_fn(fn, all_names):
    fname = xa_air_fn_name(fn)
    flen = al_len(fname)
    attrs = xa_air_fn_attrs(fn)
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    elig = (
        (
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "entry")))) and
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "acr-preempt")))) and
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "wproof-calls")))) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))) and
                            (
                                al_bool((not ((flen >= 5) and al_truthy(string_eq_at(fname, al_wrap((flen - 5)), "__pwf"))))) and
                                (
                                    al_bool((not ((fname + "__pwf") in all_names))) and
                                    (
                                        al_bool((not al_truthy(xa_air_ptw_has_pfx_p(map_keys(xa_air_fn_blkidx(fn)))))) and
                                        al_bool((not al_truthy(xa_air_ptw_has_pfx_p(map_keys(xa_air_fn_valtbl(fn))))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if al_truthy(xa_air_v_has_attr_p(attrs, "loop-opt"))
            else None
        )
        if (nb >= 2)
        else None
    )
    if (not al_truthy(elig)):
        return None
    else:
        vps = xa_air_ptw_pick_params(xa_air_blk_params(blocks[0]), 0, 2, None)
        if (vps is None):
            return None
        else:
            blkidx = xa_air_fn_blkidx(fn)
            cfg = xa_air_pwf_cfg(blocks, 0, nb, blkidx, {}, {})
            preds = head(cfg)
            defs = xa_air_pwf_defs(blocks, 0, nb, None, 0, {})
            uses = xa_air_pwf_uses(blocks, 0, nb, {})
            sites = xa_air_pwf_sites(blocks, 0, nb, preds, defs, uses, blkidx, None)
            if (not al_truthy(xa_air_ptw_sites_kind_ok_p(sites))):
                return None
            else:
                sk = xa_air_ptw_sites_kind(sites, None)
                if al_eq(sk, sym("mix")):
                    return None
                else:
                    deadf = xa_air_ptw_collect_deadf(sites, preds, {})
                    fboxm = xa_air_ptw_collect_fbox(sites, blocks, {})
                    sr = xa_air_ptw_scan_blks(blocks, 0, nb, deadf, fboxm, None)
                    if (not al_truthy(head(sr))):
                        return None
                    else:
                        rr = xa_air_opt_blks_rpo(blocks, blkidx)
                        p1 = [head(vps)]
                        p2 = ([head(tail(vps))] if pairp(tail(vps)) else None)
                        plist = (p1 if ((sites is None) or (p2 is None)) else (p1 if al_truthy(xa_air_ptw_local_sites_ok_p(head(rr), blocks, preds, deadf, sites, p1, sk)) else (p2 if al_truthy(xa_air_ptw_local_sites_ok_p(head(rr), blocks, preds, deadf, sites, p2, sk)) else vps)))
                        return [fn, plist, vps, sk, sites, tail(sr), blkidx, rr, preds, deadf]

# local
def xa_air_ptw_collect(fns, all_names, acc):
    if (fns is None):
        return acc
    else:
        r = xa_air_ptw_analyze_fn(head(fns), all_names)
        return xa_air_ptw_collect(tail(fns), all_names, (acc if (r is None) else map_put(acc, xa_air_fn_name(head(fns)), r)))

# local
def xa_air_ptw_prop_kind_callees(cs, cands, k, maxnp):
    if (cs is None):
        return cons(k, maxnp)
    else:
        cn = head(tail(head(cs)))
        cr = cands.get(cn)
        ck = (None if (cr is None) else cr[3])
        cnp = (1 if (cr is None) else xa_list_len(cr[1]))
        nnp = (cnp if (cnp > maxnp) else maxnp)
        if (ck is None):
            return xa_air_ptw_prop_kind_callees(tail(cs), cands, k, nnp)
        elif (k is None):
            return xa_air_ptw_prop_kind_callees(tail(cs), cands, ck, nnp)
        elif al_eq(k, ck):
            return xa_air_ptw_prop_kind_callees(tail(cs), cands, k, nnp)
        else:
            return cons(sym("mix"), nnp)

# local
def xa_air_ptw_prop_kinds_step(ks, cands, chg):
    if (ks is None):
        return cons(cands, chg)
    else:
        nm = head(ks)
        r = cands.get(nm)
        k0 = r[3]
        pl0 = r[1]
        vps = r[2]
        pr = xa_air_ptw_prop_kind_callees(r[5], cands, k0, xa_list_len(pl0))
        nk = head(pr)
        nnp = tail(pr)
        new_k = (nk if ((k0 is None) and (not (nk is None)) and (not al_eq(nk, sym("mix")))) else k0)
        new_pl = xa_air_ptw_infer_caller_pl(r[5], cands, vps, pl0, r[4], nnp)
        if ((not al_eq(new_k, k0)) or (not al_equal(new_pl, pl0))):
            return xa_air_ptw_prop_kinds_step(tail(ks), map_put(cands, nm, [r[0], new_pl, vps, new_k, r[4], r[5], r[6], r[7], r[8], r[9]]), True)
        else:
            return xa_air_ptw_prop_kinds_step(tail(ks), cands, chg)

# local
def xa_air_ptw_prop_kinds(cands, rounds):
    if (rounds <= 0):
        return cands
    else:
        pr = xa_air_ptw_prop_kinds_step(map_keys(cands), cands, None)
        if al_truthy(tail(pr)):
            return xa_air_ptw_prop_kinds(head(pr), al_wrap((rounds - 1)))
        else:
            return head(pr)

# Direct `call` callees must be in `cands` without external tailcall exits, or in `ro-fns`; `tailcall` may exit anywhere.
# local
def xa_air_ptw_callees_in_p(cs, cands, ro_fns, ext_tc):
    if (cs is None):
        return True
    else:
        c = head(cs)
        tag = head(c)
        cn = head(tail(c))
        if al_eq(tag, sym("tc")):
            return xa_air_ptw_callees_in_p(tail(cs), cands, ro_fns, ext_tc)
        elif (((cn in cands) and (not (cn in ext_tc))) or (cn in ro_fns)):
            return xa_air_ptw_callees_in_p(tail(cs), cands, ro_fns, ext_tc)
        else:
            return None

# local
def xa_air_ptw_prune_callees(ks, cands, ro_fns, ext_tc, chg):
    if (ks is None):
        return cons(cands, chg)
    else:
        nm = head(ks)
        r = cands.get(nm)
        if ((not (r[3] is None)) and al_truthy(xa_air_ptw_callees_in_p(r[5], cands, ro_fns, ext_tc))):
            return xa_air_ptw_prune_callees(tail(ks), cands, ro_fns, ext_tc, chg)
        else:
            return xa_air_ptw_prune_callees(tail(ks), map_del(cands, nm), ro_fns, ext_tc, True)

# True when every required writable param `(idx . _)` in `plist` has its call-site arg proven of kind `sk` in `st`.
# For multi-param twins (`multi-p`), requires every writable arg to carry a non-nil, pairwise-distinct object provenance
# root (so `v` and `v2 = l.copy v`, or unknown-origin call returns, cannot bypass disjointness on twin-to-twin calls).
# local
def xa_air_ptw_call_args_ok_loop(plist, cargs, st, sk, multi_p, seen):
    if (plist is None):
        return True
    else:
        ca = nth(head(head(plist)), cargs)
        cv = (None if (ca is None) else xa_air_pwf_var(ca))
        ve = (None if (cv is None) else st.get(cv))
        vr = xa_air_ptw_vroot(ve)
        if ((not (cv is None)) and
            al_eq(xa_air_ptw_vk(ve), sk) and
            ((not al_truthy(multi_p)) or ((not (vr is None)) and (not (vr in seen))))):
            return xa_air_ptw_call_args_ok_loop(tail(plist), cargs, st, sk, multi_p, (map_put(seen, vr, True) if al_truthy(multi_p) else seen))
        else:
            return None

def xa_air_ptw_call_args_ok_p(plist, cargs, st, sk):
    return xa_air_ptw_call_args_ok_loop(plist, cargs, st, sk, (pairp(plist) and pairp(tail(plist))), {})

# local
def xa_air_ptw_xfer_insts(insts, i, n, st, cands, ro_fns, retp):
    if (i >= n):
        return cons(True, st)
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        dst = xa_air_pwf_dst(ins)
        if (al_equal(op, "l.copy") or al_equal(op, "h.refine")):
            v = (xa_air_pwf_var(head(args)) if pairp(args) else None)
            vk = (None if (v is None) else st.get(v))
            st1 = (st if (dst is None) else (xa_air_pwf_kill(st, dst) if (vk is None) else map_put(st, dst, vk)))
            return xa_air_ptw_xfer_insts(insts, al_wrap((i + 1)), n, st1, cands, ro_fns, retp)
        elif al_equal(op, "call"):
            cn = str(xa_air_v_op_arg1(head(args)))
            cr = cands.get(cn)
            if (not (cr is None)):
                if (not al_truthy(xa_air_ptw_call_args_ok_p(cr[1], tail(args), st, cr[3]))):
                    return cons(None, st)
                else:
                    rk = retp.get(cn)
                    st1 = (st if (dst is None) else (xa_air_pwf_kill(st, dst) if (rk is None) else map_put(st, dst, cons(rk, None))))
                    return xa_air_ptw_xfer_insts(insts, al_wrap((i + 1)), n, st1, cands, ro_fns, retp)
            elif (cn in ro_fns):
                return xa_air_ptw_xfer_insts(insts, al_wrap((i + 1)), n, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st), cands, ro_fns, retp)
            else:
                return cons(None, st)
        elif (al_equal(op, "call.rt") and al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args)))):
            fk = xa_air_pwf_rt_kind(xa_air_v_callee_name(args))
            v = (xa_air_pwf_var(nth(1, args)) if (pairp(args) and pairp(tail(args))) else None)
            ve = (None if (v is None) else st.get(v))
            ok = (al_bool((not (v is None))) and al_eq(xa_air_ptw_vk(ve), fk))
            if (not al_truthy(ok)):
                return cons(None, st)
            else:
                st1 = (st if (dst is None) else map_put(st, dst, ve))
                return xa_air_ptw_xfer_insts(insts, al_wrap((i + 1)), n, st1, cands, ro_fns, retp)
        else:
            return xa_air_ptw_xfer_insts(insts, al_wrap((i + 1)), n, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st), cands, ro_fns, retp)

# local
def xa_air_ptw_kill_dsts(ds, st):
    if (ds is None):
        return st
    else:
        return xa_air_ptw_kill_dsts(tail(ds), xa_air_pwf_kill(st, xa_air_v_dst_name(head(ds))))

# local
def xa_air_ptw_meet_two(ks, m1, m2, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        mv = xa_air_ptw_meet_val(m1.get(k), m2.get(k))
        return xa_air_ptw_meet_two(tail(ks), m1, m2, (acc if (mv is None) else map_put(acc, k, mv)))

# local
def xa_air_ptw_join_edges(es, exits, params, pacc, st_acc, first_p, strict_p, deadf):
    if (es is None):
        return cons(st_acc, pacc)
    else:
        e = head(es)
        pr = nth(0, e)
        if (pr in deadf):
            return xa_air_ptw_join_edges(tail(es), exits, params, pacc, st_acc, first_p, strict_p, deadf)
        else:
            pst0 = exits.get(pr)
            if ((pst0 is None) and (not al_truthy(strict_p))):
                return xa_air_ptw_join_edges(tail(es), exits, params, pacc, st_acc, first_p, strict_p, deadf)
            else:
                pst = ({} if (pst0 is None) else pst0)
                nst = (pst if al_truthy(first_p) else xa_air_ptw_meet_two(map_keys(st_acc), st_acc, pst, {}))
                eargs = nth(2, e)
                np = xa_air_ptw_join_pargs(params, eargs, pst, pacc, first_p, 0)
                return xa_air_ptw_join_edges(tail(es), exits, params, np, nst, None, strict_p, deadf)

# local
def xa_air_ptw_join_pargs(params, eargs, pst, pacc, first_p, idx):
    if ((params is None) or (eargs is None)):
        return pacc
    else:
        pn = xa_air_v_param_name(head(params))
        av = xa_air_pwf_var(head(eargs))
        ak = (None if (av is None) else pst.get(av))
        mv = (ak if al_truthy(first_p) else xa_air_ptw_meet_val(pacc.get(pn), ak))
        np = (xa_air_pwf_kill(pacc, pn) if (mv is None) else map_put(pacc, pn, mv))
        return xa_air_ptw_join_pargs(tail(params), tail(eargs), pst, np, first_p, al_wrap((idx + 1)))

# Remove every block parameter name from `st` before merging incoming edge-argument provenance.
# local
def xa_air_ptw_kill_params(params, st):
    if (params is None):
        return st
    else:
        return xa_air_ptw_kill_params(tail(params), xa_air_pwf_kill(st, xa_air_v_param_name(head(params))))

# local
def xa_air_ptw_merge_params(ks, pm, st):
    if (ks is None):
        return st
    else:
        return xa_air_ptw_merge_params(tail(ks), pm, map_put(st, head(ks), pm.get(head(ks))))

# local
def xa_air_ptw_walk_pass(rpo, blocks, preds, deadf, cands, ro_fns, retp, exits, entry_st, strict_p, ok_p, ret_k, ret_seen):
    if ((rpo is None) or (not al_truthy(ok_p))):
        return [ok_p, exits, ret_k, ret_seen]
    else:
        b = head(rpo)
        if (b in deadf):
            return xa_air_ptw_walk_pass(tail(rpo), blocks, preds, deadf, cands, ro_fns, retp, exits, entry_st, strict_p, ok_p, ret_k, ret_seen)
        else:
            blk = al_vec_ref(blocks, b)
            es = preds.get(b)
            bps = xa_air_blk_params(blk)
            st0 = (entry_st if (al_num_eq(b, 0) and (es is None)) else (tail(xa_air_ptw_join_edges(es, exits, bps, entry_st, {}, None, strict_p, deadf)) if al_num_eq(b, 0) else (
                lambda jr:
                    xa_air_ptw_merge_params(map_keys(tail(jr)), tail(jr), xa_air_ptw_kill_params(bps, head(jr)))
            )(xa_air_ptw_join_edges(es, exits, bps, {}, {}, True, strict_p, deadf))))
            insts = xa_air_blk_insts(blk)
            xr = xa_air_ptw_xfer_insts(insts, 0, xa_air_v_ninsts(insts), st0, cands, ro_fns, retp)
            if (not al_truthy(head(xr))):
                return [None, exits, None, None]
            else:
                st1 = tail(xr)
                term = xa_air_blk_term(blk)
                top = ("" if (term is None) else str(xa_air_term_op(term)))
                targs = (None if (term is None) else xa_air_term_args(term))
                if al_equal(top, "tailcall"):
                    cn = str(xa_air_v_op_arg1(head(targs)))
                    cr = cands.get(cn)
                    tok = (True if (cr is None) else xa_air_ptw_call_args_ok_p(cr[1], tail(targs), st1, cr[3]))
                    rk = (retp.get(cn) if ((not (cr is None)) and al_truthy(tok)) else None)
                    nrk = (rk if (not al_truthy(ret_seen)) else (ret_k if al_eq(ret_k, rk) else None))
                    return xa_air_ptw_walk_pass(tail(rpo), blocks, preds, deadf, cands, ro_fns, retp, map_put(exits, b, st1), entry_st, strict_p, tok, nrk, True)
                elif al_equal(top, "ret"):
                    rv = (xa_air_pwf_var(head(targs)) if (pairp(targs) and (tail(targs) is None)) else None)
                    rk = (None if (rv is None) else xa_air_ptw_vk(st1.get(rv)))
                    nrk = (rk if (not al_truthy(ret_seen)) else (ret_k if al_eq(ret_k, rk) else None))
                    return xa_air_ptw_walk_pass(tail(rpo), blocks, preds, deadf, cands, ro_fns, retp, map_put(exits, b, st1), entry_st, strict_p, True, nrk, True)
                else:
                    return xa_air_ptw_walk_pass(tail(rpo), blocks, preds, deadf, cands, ro_fns, retp, map_put(exits, b, st1), entry_st, strict_p, True, ret_k, ret_seen)

# local
def xa_air_ptw_sites_ok_p(sites, exits):
    if (sites is None):
        return True
    else:
        s = head(sites)
        st = exits.get(nth(0, s))
        if ((not (st is None)) and al_eq(xa_air_ptw_vk(st.get(nth(4, s))), nth(5, s))):
            return xa_air_ptw_sites_ok_p(tail(sites), exits)
        else:
            return None

# local
def xa_air_ptw_verify_fp(rpo, blocks, preds, deadf, sites, cands, ro_fns, retp, est, exits, prev_exits, rounds):
    if (rounds <= 0):
        return cons(None, None)
    else:
        pr = xa_air_ptw_walk_pass(rpo, blocks, preds, deadf, cands, ro_fns, retp, exits, est, al_bool((not (prev_exits is None))), True, None, None)
        if (not al_truthy(nth(0, pr))):
            return cons(None, None)
        else:
            nex = nth(1, pr)
            if ((not (prev_exits is None)) and al_equal(nex, prev_exits)):
                if al_truthy(xa_air_ptw_sites_ok_p(sites, nex)):
                    return [True, nth(2, pr), nex]
                else:
                    return cons(None, None)
            else:
                return xa_air_ptw_verify_fp(rpo, blocks, preds, deadf, sites, cands, ro_fns, retp, est, nex, nex, al_wrap((rounds - 1)))

# local
def xa_air_ptw_verify_rec(rec, cands, ro_fns, retp):
    fn = rec[0]
    blocks = xa_air_fn_blocks(fn)
    rpo = head(rec[7])
    preds = rec[8]
    deadf = rec[9]
    sites = rec[4]
    est = xa_air_ptw_seed_est(rec[1], rec[3], {})
    return xa_air_ptw_verify_fp(rpo, blocks, preds, deadf, sites, cands, ro_fns, retp, est, {}, None, 16)

# local
def xa_air_ptw_gfp_step(ks, cands, ro_fns, retp, ncands, nretp, chg):
    if (ks is None):
        return [ncands, nretp, chg]
    else:
        nm = head(ks)
        r = cands.get(nm)
        vr = xa_air_ptw_verify_rec(r, cands, ro_fns, retp)
        if (not al_truthy(head(vr))):
            return xa_air_ptw_gfp_step(tail(ks), cands, ro_fns, retp, map_del(ncands, nm), xa_air_pwf_kill(nretp, nm), True)
        else:
            old_rk = retp.get(nm)
            new_rk = nth(1, vr)
            rk_chg = al_bool((not al_eq(old_rk, new_rk)))
            nr2 = (xa_air_pwf_kill(nretp, nm) if (new_rk is None) else map_put(nretp, nm, new_rk))
            return xa_air_ptw_gfp_step(tail(ks), cands, ro_fns, retp, ncands, nr2, (chg if al_truthy(chg) else rk_chg))

# local
def xa_air_ptw_init_retp(ks, cands, acc):
    if (ks is None):
        return acc
    else:
        nm = head(ks)
        r = cands.get(nm)
        rets = xa_air_fn_rets(r[0])
        return xa_air_ptw_init_retp(tail(ks), cands, (
            map_put(acc, nm, r[3])
            if (pairp(rets) and (tail(rets) is None) and al_equal(str(head(rets)), "val"))
            else acc
        ))

# local
def xa_air_ptw_gfp_pair(cands, ro_fns, retp, rounds):
    if al_num_eq(al_len(cands), 0):
        return cons(cands, retp)
    elif (rounds <= 0):
        return cons({}, {})
    else:
        ext_tc = xa_air_ptw_ext_tc_set(cands, ro_fns, {}, 16)
        p0 = xa_air_ptw_prune_callees(map_keys(cands), cands, ro_fns, ext_tc, None)
        c1 = head(p0)
        st = xa_air_ptw_gfp_step(map_keys(c1), c1, ro_fns, retp, c1, retp, tail(p0))
        if al_truthy(nth(2, st)):
            return xa_air_ptw_gfp_pair(nth(0, st), ro_fns, nth(1, st), al_wrap((rounds - 1)))
        else:
            return cons(nth(0, st), nth(1, st))

# local
def xa_air_ptw_called_set(ks, cands, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_ptw_called_set(tail(ks), cands, xa_air_ptw_add_cs(cands.get(head(ks))[5], acc))

# local
def xa_air_ptw_add_cs(cs, acc):
    if (cs is None):
        return acc
    else:
        return xa_air_ptw_add_cs(tail(cs), map_put(acc, head(tail(head(cs))), True))

# local
def xa_air_ptw_select_twins(ks, cands, called, acc):
    if (ks is None):
        return acc
    else:
        nm = head(ks)
        r = cands.get(nm)
        fn = r[0]
        blks = xa_air_fn_blocks(fn)
        worth = (
            True
            if (nm in called)
            else (True if pairp(r[5]) else xa_air_ptw_has_loop_p(blks, 0, al_len(blks)))
        )
        return xa_air_ptw_select_twins(tail(ks), cands, called, (map_put(acc, nm, r) if al_truthy(worth) else acc))

# Inline a cold 1-inst `rt_fbip_{i32,u8}_vec_set` fallback block inside `<fn>__pwf` into zero-alloc `nogc` AIR-L
# matching `rt_fbip_i32_vec_set` (lines 1640-1658) and `rt_fbip_u8_vec_set` (lines 2021-2038) bit-for-bit.
# local
def xa_air_ptw_nm(s, fs):
    return ("ptw_" + (s + ("_" + fs)))

# Count occurrences of `(var vnm)` inside flat operand list `ops`.
# local
def xa_air_ptw_count_var_ops(ops, vnm, n):
    if (ops is None):
        return n
    else:
        return xa_air_ptw_count_var_ops(tail(ops), vnm, (al_wrap((n + 1)) if al_equal(xa_air_pwf_var(head(ops)), vnm) else n))

# Return the integer use count of SSA name `vnm` in `uses`, or 0 when absent.
# local
def xa_air_ptw_use_cnt(uses, vnm):
    c = uses.get(vnm)
    if (c is None):
        return 0
    else:
        return c

# local
def xa_air_ptw_expand_cold_fbip(blk, b, sk, b_st, uses):
    insts = xa_air_blk_insts(blk)
    term = xa_air_blk_term(blk)
    targs = (None if (term is None) else xa_air_term_args(term))
    if (not (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")) and
        (xa_air_blk_params(blk) is None) and
        al_num_eq(xa_air_v_ninsts(insts), 1) and
        (not (term is None)) and
        al_equal(str(xa_air_term_op(term)), "jump") and
        pairp(targs) and
        (tail(targs) is None) and
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")))):
        return None
    else:
        ins = xa_air_v_inst_at(insts, 0)
        args = xa_air_inst_args(ins)
        dst = xa_air_pwf_dst(ins)
        rtn = (
            xa_air_v_callee_name(args)
            if (al_equal(xa_air_pwf_op(ins), "call.rt") and
                (xa_air_inst_attrs(ins) is None) and
                al_num_eq(xa_list_len(args), 4) and
                (not (dst is None)))
            else None
        )
        is_i32 = (al_eq(sk, sym("i32")) and al_equal(rtn, "rt_fbip_i32_vec_set"))
        is_u8 = (al_eq(sk, sym("u8")) and al_equal(rtn, "rt_fbip_u8_vec_set"))
        vnm = (xa_air_pwf_var(nth(1, args)) if (al_truthy(is_i32) or al_truthy(is_u8)) else None)
        jops = xa_air_v_op_arg2(head(targs))
        if (not ((al_truthy(is_i32) or al_truthy(is_u8)) and
            (not (vnm is None)) and
            (not (b_st is None)) and
            al_eq(xa_air_ptw_vk(b_st.get(vnm)), sk) and
            al_num_eq(xa_air_ptw_use_cnt(uses, dst), xa_air_ptw_count_var_ops(jops, dst, 0)))):
            return None
        else:
            v_op = nth(1, args)
            idx_op = nth(2, args)
            val_op = nth(3, args)
            jbn = xa_air_v_op_arg1(head(targs))
            jargs = xa_air_opt_subst_ops(jops, map_put({}, dst, v_op), None)
            fs = str(b)
            b_idx = xa_air_ptw_nm("idx", fs)
            b_neg = xa_air_ptw_nm("neg", fs)
            b_cv = xa_air_ptw_nm("cv", fs)
            b_nv = xa_air_ptw_nm("nv", fs)
            b_rg = xa_air_ptw_nm("rg", fs)
            b_st_2 = xa_air_ptw_nm("st", fs)
            b_oob = xa_air_ptw_nm("oob", fs)
            b_ti = xa_air_ptw_nm("ti", fs)
            b_rng = xa_air_ptw_nm("rng", fs)
            v_wi = xa_air_ptw_nm("wi", fs)
            v_itg = xa_air_ptw_nm("itg", fs)
            v_iok = xa_air_ptw_nm("iok", fs)
            v_i = xa_air_ptw_nm("i", fs)
            v_n = xa_air_ptw_nm("n", fs)
            v_ic = xa_air_ptw_nm("ic", fs)
            v_i2 = xa_air_ptw_nm("i2", fs)
            v_lt0 = xa_air_ptw_nm("lt0", fs)
            v_u2 = xa_air_ptw_nm("u2", fs)
            v_ok2 = xa_air_ptw_nm("ok2", fs)
            v_bi = xa_air_ptw_nm("bi", fs)
            v_wv = xa_air_ptw_nm("wv", fs)
            v_vtg = xa_air_ptw_nm("vtg", fs)
            v_vok = xa_air_ptw_nm("vok", fs)
            v_big = xa_air_ptw_nm("big", fs)
            v_iv = xa_air_ptw_nm("iv", fs)
            v_tr = xa_air_ptw_nm("tr", fs)
            v_sx = xa_air_ptw_nm("sx", fs)
            v_rok = xa_air_ptw_nm("rok", fs)
            b0 = xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                None,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[v_wi, "i64"]], "l.val.bits", [idx_op], None, None, None),
                        xa_air_mk_inst([[v_itg, "i64"]], "l.and", [[sym("var"), v_wi], [sym("imm-i"), 7]], None, None, None),
                        xa_air_mk_inst([[v_iok, "b1"]], "l.eq", [[sym("var"), v_itg], [sym("imm-i"), 0]], None, None, None)
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    [[sym("var"), v_iok], [sym("blk-ref"), b_idx, None], [sym("blk-ref"), b_oob, None]],
                    None,
                    None
                ),
                ["cold"]
            )
            b1 = xa_air_mk_blk(
                0,
                b_idx,
                None,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[v_i, "i64"]], "l.sar", [[sym("var"), v_wi], [sym("imm-i"), 3]], None, None, None),
                        xa_air_mk_inst(
                            [[v_n, "i64"]],
                            "l.load",
                            [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), 3]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst([[v_ic, "b1"]], "l.ult", [[sym("var"), v_i], [sym("var"), v_n]], None, None, None)
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    [[sym("var"), v_ic], [sym("blk-ref"), b_cv, [[sym("var"), v_i]]], [sym("blk-ref"), b_neg, None]],
                    None,
                    None
                ),
                ["cold"]
            )
            b2 = xa_air_mk_blk(
                0,
                b_neg,
                None,
                xa_air_list_to_vec([xa_air_mk_inst([[v_lt0, "b1"]], "l.lt", [[sym("var"), v_i], [sym("imm-i"), 0]], None, None, None)]),
                xa_air_mk_term(
                    "br",
                    [
                        [sym("var"), v_lt0],
                        [sym("blk-ref"), xa_air_ptw_nm("ng2", fs), None],
                        [sym("blk-ref"), b_oob, None]
                    ],
                    None,
                    None
                ),
                ["cold"]
            )
            b2b = xa_air_mk_blk(
                0,
                xa_air_ptw_nm("ng2", fs),
                None,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[v_i2, "i64"]], "l.add", [[sym("var"), v_i], [sym("var"), v_n]], None, None, None),
                        xa_air_mk_inst([[v_u2, "b1"]], "l.ult", [[sym("var"), v_i2], [sym("var"), v_n]], None, None, None)
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    [[sym("var"), v_u2], [sym("blk-ref"), b_cv, [[sym("var"), v_i2]]], [sym("blk-ref"), b_oob, None]],
                    None,
                    None
                ),
                ["cold"]
            )
            b3 = xa_air_mk_blk(
                0,
                b_cv,
                [[v_bi, "i64", None]],
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[v_wv, "i64"]], "l.val.bits", [val_op], None, None, None),
                        xa_air_mk_inst([[v_vtg, "i64"]], "l.and", [[sym("var"), v_wv], [sym("imm-i"), 7]], None, None, None),
                        xa_air_mk_inst([[v_vok, "b1"]], "l.eq", [[sym("var"), v_vtg], [sym("imm-i"), 0]], None, None, None)
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    [[sym("var"), v_vok], [sym("blk-ref"), b_rg, None], [sym("blk-ref"), b_nv, None]],
                    None,
                    None
                ),
                ["cold"]
            )
            b4 = xa_air_mk_blk(
                0,
                b_nv,
                None,
                xa_air_list_to_vec([xa_air_mk_inst([[v_big, "b1"]], "l.eq", [[sym("var"), v_vtg], [sym("imm-i"), 6]], None, None, None)]),
                xa_air_mk_term(
                    "br",
                    [[sym("var"), v_big], [sym("blk-ref"), b_rng, None], [sym("blk-ref"), b_ti, None]],
                    None,
                    None
                ),
                ["cold"]
            )
            b5 = xa_air_mk_blk(
                0,
                b_rg,
                None,
                xa_air_list_to_vec(
                    (
                        [
                            xa_air_mk_inst([[v_iv, "i64"]], "l.sar", [[sym("var"), v_wv], [sym("imm-i"), 3]], None, None, None),
                            xa_air_mk_inst(
                                [[v_tr, "i32"]],
                                "l.trunc",
                                [[sym("imm-type"), "i32"], [sym("var"), v_iv]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                [[v_sx, "i64"]],
                                "l.sext",
                                [[sym("imm-type"), "i64"], [sym("var"), v_tr]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst([[v_rok, "b1"]], "l.eq", [[sym("var"), v_sx], [sym("var"), v_iv]], None, None, None)
                        ]
                        if al_truthy(is_i32)
                        else [
                            xa_air_mk_inst([[v_iv, "i64"]], "l.sar", [[sym("var"), v_wv], [sym("imm-i"), 3]], None, None, None),
                            xa_air_mk_inst(
                                [[v_rok, "b1"]],
                                "l.ule",
                                [[sym("var"), v_iv], [sym("imm-i"), 255]],
                                None,
                                None,
                                None
                            )
                        ]
                    )
                ),
                xa_air_mk_term(
                    "br",
                    [[sym("var"), v_rok], [sym("blk-ref"), b_st_2, None], [sym("blk-ref"), b_rng, None]],
                    None,
                    None
                ),
                ["cold"]
            )
            b6 = xa_air_mk_blk(
                0,
                b_st_2,
                None,
                xa_air_list_to_vec(
                    (
                        [
                            xa_air_mk_inst(
                                None,
                                "l.storex",
                                [
                                    [sym("imm-type"), "i32"],
                                    v_op,
                                    [sym("var"), v_bi],
                                    [sym("imm-i"), 4],
                                    [sym("imm-i"), 11],
                                    [sym("var"), v_tr]
                                ],
                                None,
                                None,
                                None
                            )
                        ]
                        if al_truthy(is_i32)
                        else [
                            xa_air_mk_inst(
                                [[v_tr, "i8"]],
                                "l.trunc",
                                [[sym("imm-type"), "i8"], [sym("var"), v_iv]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                None,
                                "l.storex",
                                [
                                    [sym("imm-type"), "i8"],
                                    v_op,
                                    [sym("var"), v_bi],
                                    [sym("imm-i"), 1],
                                    [sym("imm-i"), 11],
                                    [sym("var"), v_tr]
                                ],
                                None,
                                None,
                                None
                            )
                        ]
                    )
                ),
                xa_air_mk_term("jump", [[sym("blk-ref"), jbn, jargs]], None, None),
                ["cold"]
            )
            b7 = xa_air_mk_blk(
                0,
                b_oob,
                None,
                xa_air_list_to_vec(None),
                xa_air_mk_term("trap", [[sym("imm-sym"), "bounds"]], None, None),
                ["cold"]
            )
            b8 = xa_air_mk_blk(
                0,
                b_ti,
                None,
                xa_air_list_to_vec(None),
                xa_air_mk_term("trap", [[sym("imm-sym"), "int"]], None, None),
                ["cold"]
            )
            b9 = xa_air_mk_blk(
                0,
                b_rng,
                None,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst(
                            None,
                            "call.rt",
                            [[sym("imm-sym"), ("rt_err_i32_rng" if al_truthy(is_i32) else "rt_err_u8_rng")]],
                            None,
                            None,
                            None
                        )
                    ]
                ),
                xa_air_mk_term("unreachable", None, None, None),
                ["cold"]
            )
            return cons(b0, [b1, b2, b2b, b3, b4, b5, b6, b7, b8, b9])

# local
def xa_air_ptw_expand_cold_fbox(blk, b, sk, b_st, uses):
    m = xa_air_ptw_match_fbox_cold(blk)
    vnm = (None if (m is None) else xa_air_pwf_var(nth(1, m)))
    if ((m is None) or
        (not al_eq(nth(0, m), sk)) or
        (vnm is None) or
        (b_st is None) or
        (not al_eq(xa_air_ptw_vk(b_st.get(vnm)), sk)) or
        (not al_num_eq(xa_air_ptw_use_cnt(uses, nth(7, m)), 2)) or
        (not al_num_eq(xa_air_ptw_use_cnt(uses, nth(8, m)), 1)) or
        (not al_num_eq(xa_air_ptw_use_cnt(uses, nth(4, m)), xa_air_ptw_count_var_ops(nth(6, m), nth(4, m), 0)))):
        return None
    else:
        is_f64 = al_eq(nth(0, m), sym("f64"))
        v_op = nth(1, m)
        idx_op = nth(2, m)
        fv_op = nth(3, m)
        dst = nth(4, m)
        jbn = nth(5, m)
        jargs = xa_air_opt_subst_ops(nth(6, m), map_put({}, dst, v_op), None)
        fs = str(b)
        b_idx = xa_air_ptw_nm("fidx", fs)
        b_neg = xa_air_ptw_nm("fneg", fs)
        b_ng2 = xa_air_ptw_nm("fng2", fs)
        b_st_2 = xa_air_ptw_nm("fst", fs)
        b_oob = xa_air_ptw_nm("foob", fs)
        v_wi = xa_air_ptw_nm("fwi", fs)
        v_itg = xa_air_ptw_nm("fitg", fs)
        v_iok = xa_air_ptw_nm("fiok", fs)
        v_i = xa_air_ptw_nm("fi", fs)
        v_n = xa_air_ptw_nm("fn", fs)
        v_ic = xa_air_ptw_nm("fic", fs)
        v_lt0 = xa_air_ptw_nm("flt0", fs)
        v_i2 = xa_air_ptw_nm("fi2", fs)
        v_u2 = xa_air_ptw_nm("fu2", fs)
        v_bi = xa_air_ptw_nm("fbi", fs)
        v_f32 = xa_air_ptw_nm("ff32", fs)
        b0 = xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            None,
            xa_air_list_to_vec(
                [
                    xa_air_mk_inst([[v_wi, "i64"]], "l.val.bits", [idx_op], None, None, None),
                    xa_air_mk_inst([[v_itg, "i64"]], "l.and", [[sym("var"), v_wi], [sym("imm-i"), 7]], None, None, None),
                    xa_air_mk_inst([[v_iok, "b1"]], "l.eq", [[sym("var"), v_itg], [sym("imm-i"), 0]], None, None, None)
                ]
            ),
            xa_air_mk_term(
                "br",
                [[sym("var"), v_iok], [sym("blk-ref"), b_idx, None], [sym("blk-ref"), b_oob, None]],
                None,
                None
            ),
            ["cold"]
        )
        b1 = xa_air_mk_blk(
            0,
            b_idx,
            None,
            xa_air_list_to_vec(
                [
                    xa_air_mk_inst([[v_i, "i64"]], "l.sar", [[sym("var"), v_wi], [sym("imm-i"), 3]], None, None, None),
                    xa_air_mk_inst(
                        [[v_n, "i64"]],
                        "l.load",
                        [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), 3]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst([[v_ic, "b1"]], "l.ult", [[sym("var"), v_i], [sym("var"), v_n]], None, None, None)
                ]
            ),
            xa_air_mk_term(
                "br",
                [[sym("var"), v_ic], [sym("blk-ref"), b_st_2, [[sym("var"), v_i]]], [sym("blk-ref"), b_neg, None]],
                None,
                None
            ),
            ["cold"]
        )
        b2 = xa_air_mk_blk(
            0,
            b_neg,
            None,
            xa_air_list_to_vec([xa_air_mk_inst([[v_lt0, "b1"]], "l.lt", [[sym("var"), v_i], [sym("imm-i"), 0]], None, None, None)]),
            xa_air_mk_term(
                "br",
                [[sym("var"), v_lt0], [sym("blk-ref"), b_ng2, None], [sym("blk-ref"), b_oob, None]],
                None,
                None
            ),
            ["cold"]
        )
        b2b = xa_air_mk_blk(
            0,
            b_ng2,
            None,
            xa_air_list_to_vec(
                [
                    xa_air_mk_inst([[v_i2, "i64"]], "l.add", [[sym("var"), v_i], [sym("var"), v_n]], None, None, None),
                    xa_air_mk_inst([[v_u2, "b1"]], "l.ult", [[sym("var"), v_i2], [sym("var"), v_n]], None, None, None)
                ]
            ),
            xa_air_mk_term(
                "br",
                [[sym("var"), v_u2], [sym("blk-ref"), b_st_2, [[sym("var"), v_i2]]], [sym("blk-ref"), b_oob, None]],
                None,
                None
            ),
            ["cold"]
        )
        b3 = xa_air_mk_blk(
            0,
            b_st_2,
            [[v_bi, "i64", None]],
            xa_air_list_to_vec(
                (
                    [
                        xa_air_mk_inst(
                            None,
                            "l.storex",
                            [[sym("imm-type"), "f64"], v_op, [sym("var"), v_bi], [sym("imm-i"), 8], [sym("imm-i"), 11], fv_op],
                            None,
                            None,
                            None
                        )
                    ]
                    if al_truthy(is_f64)
                    else [
                        xa_air_mk_inst([[v_f32, "f32"]], "l.cvt.f32.f64", [fv_op], None, None, None),
                        xa_air_mk_inst(
                            None,
                            "l.storex",
                            [
                                [sym("imm-type"), "f32"],
                                v_op,
                                [sym("var"), v_bi],
                                [sym("imm-i"), 4],
                                [sym("imm-i"), 11],
                                [sym("var"), v_f32]
                            ],
                            None,
                            None,
                            None
                        )
                    ]
                )
            ),
            xa_air_mk_term("jump", [[sym("blk-ref"), jbn, jargs]], None, None),
            ["cold"]
        )
        b4 = xa_air_mk_blk(
            0,
            b_oob,
            None,
            xa_air_list_to_vec(None),
            xa_air_mk_term("trap", [[sym("imm-sym"), "bounds"]], None, None),
            ["cold"]
        )
        return cons(b0, [b1, b2, b2b, b3, b4])

# Inline a cold 1-inst `rt_fbip_u8_vec_set_u{16,32,56}` fallback block inside `<fn>__pwf` into zero-alloc `nogc`
# AIR-L matching `rt_w1f_u8_set_word` bit-for-bit (unsigned bounds -> `bounds` trap, non-fixnum val -> `int` trap).
# local
def xa_air_ptw_u8w_store_insts(width, v_op, v_bi, v_iv, fs):
    v_t1 = xa_air_ptw_nm("wt1", fs)
    v_s1 = xa_air_ptw_nm("ws1", fs)
    v_t2 = xa_air_ptw_nm("wt2", fs)
    v_s2 = xa_air_ptw_nm("ws2", fs)
    v_t3 = xa_air_ptw_nm("wt3", fs)
    if al_num_eq(width, 2):
        return [
            xa_air_mk_inst(
                [[v_t1, "i16"]],
                "l.trunc",
                [[sym("imm-type"), "i16"], [sym("var"), v_iv]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i16"],
                    v_op,
                    [sym("var"), v_bi],
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 11],
                    [sym("var"), v_t1]
                ],
                None,
                None,
                None
            )
        ]
    elif al_num_eq(width, 4):
        return [
            xa_air_mk_inst(
                [[v_t1, "i32"]],
                "l.trunc",
                [[sym("imm-type"), "i32"], [sym("var"), v_iv]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i32"],
                    v_op,
                    [sym("var"), v_bi],
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 11],
                    [sym("var"), v_t1]
                ],
                None,
                None,
                None
            )
        ]
    else:
        return [
            xa_air_mk_inst(
                [[v_t1, "i32"]],
                "l.trunc",
                [[sym("imm-type"), "i32"], [sym("var"), v_iv]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i32"],
                    v_op,
                    [sym("var"), v_bi],
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 11],
                    [sym("var"), v_t1]
                ],
                None,
                None,
                None
            ),
            xa_air_mk_inst([[v_s1, "i64"]], "l.shr", [[sym("var"), v_iv], [sym("imm-i"), 32]], None, None, None),
            xa_air_mk_inst(
                [[v_t2, "i16"]],
                "l.trunc",
                [[sym("imm-type"), "i16"], [sym("var"), v_s1]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i16"],
                    v_op,
                    [sym("var"), v_bi],
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 15],
                    [sym("var"), v_t2]
                ],
                None,
                None,
                None
            ),
            xa_air_mk_inst([[v_s2, "i64"]], "l.shr", [[sym("var"), v_iv], [sym("imm-i"), 48]], None, None, None),
            xa_air_mk_inst(
                [[v_t3, "i8"]],
                "l.trunc",
                [[sym("imm-type"), "i8"], [sym("var"), v_s2]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                [
                    [sym("imm-type"), "i8"],
                    v_op,
                    [sym("var"), v_bi],
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 17],
                    [sym("var"), v_t3]
                ],
                None,
                None,
                None
            )
        ]

# Inline a cold 1-inst `rt_fbip_u8_vec_set_u{16,32,56}` fallback block inside `<fn>__pwf` into zero-alloc `nogc`
# AIR-L matching `rt_w1f_u8_set_word` error kinds/order (`bounds` on non-fix/OOB `off`, `int` on non-fix `val`).
# local
def xa_air_ptw_expand_cold_u8w(blk, b, sk, b_st, uses):
    insts = xa_air_blk_insts(blk)
    term = xa_air_blk_term(blk)
    targs = (None if (term is None) else xa_air_term_args(term))
    if (not (al_eq(sk, sym("u8")) and
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")) and
        (xa_air_blk_params(blk) is None) and
        al_num_eq(xa_air_v_ninsts(insts), 1) and
        (not (term is None)) and
        al_equal(str(xa_air_term_op(term)), "jump") and
        pairp(targs) and
        (tail(targs) is None) and
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")))):
        return None
    else:
        ins = xa_air_v_inst_at(insts, 0)
        args = xa_air_inst_args(ins)
        dst = xa_air_pwf_dst(ins)
        rtn = (
            xa_air_v_callee_name(args)
            if (al_equal(xa_air_pwf_op(ins), "call.rt") and
                (xa_air_inst_attrs(ins) is None) and
                al_num_eq(xa_list_len(args), 4) and
                (not (dst is None)))
            else None
        )
        w = (2 if al_equal(rtn, "rt_fbip_u8_vec_set_u16") else (4 if al_equal(rtn, "rt_fbip_u8_vec_set_u32") else (7 if al_equal(rtn, "rt_fbip_u8_vec_set_u56") else 0)))
        vnm = (xa_air_pwf_var(nth(1, args)) if (w > 0) else None)
        jops = xa_air_v_op_arg2(head(targs))
        if (not ((w > 0) and
            (not (vnm is None)) and
            (not (b_st is None)) and
            al_eq(xa_air_ptw_vk(b_st.get(vnm)), sym("u8")) and
            al_num_eq(xa_air_ptw_use_cnt(uses, dst), xa_air_ptw_count_var_ops(jops, dst, 0)))):
            return None
        else:
            v_op = nth(1, args)
            idx_op = nth(2, args)
            val_op = nth(3, args)
            jbn = xa_air_v_op_arg1(head(targs))
            jargs = xa_air_opt_subst_ops(jops, map_put({}, dst, v_op), None)
            fs = str(b)
            b_i1 = xa_air_ptw_nm("wi1", fs)
            b_i2 = xa_air_ptw_nm("wi2", fs)
            b_cv = xa_air_ptw_nm("wcv", fs)
            b_st_n = xa_air_ptw_nm("wst", fs)
            b_oob = xa_air_ptw_nm("woob", fs)
            b_ti = xa_air_ptw_nm("wti", fs)
            v_wi = xa_air_ptw_nm("wwi", fs)
            v_itg = xa_air_ptw_nm("wit", fs)
            v_iok = xa_air_ptw_nm("wik", fs)
            v_i = xa_air_ptw_nm("wi", fs)
            v_n = xa_air_ptw_nm("wn", fs)
            v_okn = xa_air_ptw_nm("won", fs)
            v_lim = xa_air_ptw_nm("wlm", fs)
            v_ic = xa_air_ptw_nm("wic", fs)
            v_wv = xa_air_ptw_nm("wwv", fs)
            v_vtg = xa_air_ptw_nm("wvt", fs)
            v_vok = xa_air_ptw_nm("wvk", fs)
            v_iv = xa_air_ptw_nm("wiv", fs)
            b0 = xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                None,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[v_wi, "i64"]], "l.val.bits", [idx_op], None, None, None),
                        xa_air_mk_inst([[v_itg, "i64"]], "l.and", [[sym("var"), v_wi], [sym("imm-i"), 7]], None, None, None),
                        xa_air_mk_inst([[v_iok, "b1"]], "l.eq", [[sym("var"), v_itg], [sym("imm-i"), 0]], None, None, None)
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    [[sym("var"), v_iok], [sym("blk-ref"), b_i1, None], [sym("blk-ref"), b_oob, None]],
                    None,
                    None
                ),
                ["cold"]
            )
            b1 = xa_air_mk_blk(
                0,
                b_i1,
                None,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[v_i, "i64"]], "l.sar", [[sym("var"), v_wi], [sym("imm-i"), 3]], None, None, None),
                        xa_air_mk_inst(
                            [[v_n, "i64"]],
                            "l.load",
                            [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), 3]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            [[v_okn, "b1"]],
                            "l.ule",
                            [[sym("imm-i"), al_wrap((w - 1))], [sym("var"), v_n]],
                            None,
                            None,
                            None
                        )
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    [[sym("var"), v_okn], [sym("blk-ref"), b_i2, None], [sym("blk-ref"), b_oob, None]],
                    None,
                    None
                ),
                ["cold"]
            )
            b2 = xa_air_mk_blk(
                0,
                b_i2,
                None,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst(
                            [[v_lim, "i64"]],
                            "l.sub",
                            [[sym("var"), v_n], [sym("imm-i"), al_wrap((w - 1))]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst([[v_ic, "b1"]], "l.ult", [[sym("var"), v_i], [sym("var"), v_lim]], None, None, None)
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    [[sym("var"), v_ic], [sym("blk-ref"), b_cv, None], [sym("blk-ref"), b_oob, None]],
                    None,
                    None
                ),
                ["cold"]
            )
            b3 = xa_air_mk_blk(
                0,
                b_cv,
                None,
                xa_air_list_to_vec(
                    [
                        xa_air_mk_inst([[v_wv, "i64"]], "l.val.bits", [val_op], None, None, None),
                        xa_air_mk_inst([[v_vtg, "i64"]], "l.and", [[sym("var"), v_wv], [sym("imm-i"), 7]], None, None, None),
                        xa_air_mk_inst([[v_vok, "b1"]], "l.eq", [[sym("var"), v_vtg], [sym("imm-i"), 0]], None, None, None)
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    [[sym("var"), v_vok], [sym("blk-ref"), b_st_n, None], [sym("blk-ref"), b_ti, None]],
                    None,
                    None
                ),
                ["cold"]
            )
            b4 = xa_air_mk_blk(
                0,
                b_st_n,
                None,
                xa_air_list_to_vec(
                    cons(
                        xa_air_mk_inst([[v_iv, "i64"]], "l.sar", [[sym("var"), v_wv], [sym("imm-i"), 3]], None, None, None),
                        xa_air_ptw_u8w_store_insts(w, v_op, v_i, v_iv, fs)
                    )
                ),
                xa_air_mk_term("jump", [[sym("blk-ref"), jbn, jargs]], None, None),
                ["cold"]
            )
            b5 = xa_air_mk_blk(
                0,
                b_oob,
                None,
                xa_air_list_to_vec(None),
                xa_air_mk_term("trap", [[sym("imm-sym"), "bounds"]], None, None),
                ["cold"]
            )
            b6 = xa_air_mk_blk(
                0,
                b_ti,
                None,
                xa_air_list_to_vec(None),
                xa_air_mk_term("trap", [[sym("imm-sym"), "int"]], None, None),
                ["cold"]
            )
            return cons(b0, [b1, b2, b3, b4, b5, b6])

# local
def xa_air_ptw_inline_cold_blks(blocks, b, nb, sk, name_st, uses, acc, extra):
    if (b >= nb):
        return xa_air_list_to_vec(xa_append_fast(reverse(acc), extra))
    else:
        blk = al_vec_ref(blocks, b)
        b_st = name_st.get(xa_air_blk_name(blk))
        er0 = xa_air_ptw_expand_cold_fbip(blk, b, sk, b_st, uses)
        er1 = (xa_air_ptw_expand_cold_u8w(blk, b, sk, b_st, uses) if (er0 is None) else er0)
        er = (xa_air_ptw_expand_cold_fbox(blk, b, sk, b_st, uses) if (er1 is None) else er1)
        if (er is None):
            return xa_air_ptw_inline_cold_blks(blocks, al_wrap((b + 1)), nb, sk, name_st, uses, cons(blk, acc), extra)
        else:
            return xa_air_ptw_inline_cold_blks(blocks, al_wrap((b + 1)), nb, sk, name_st, uses, cons(head(er), acc), xa_append_fast(extra, tail(er)))

# Compute converged block-name -> proven-writable-vars map for `rec` on final `twins` (strictly fail-closed).
# local
def xa_air_ptw_name_exits(blocks, i, nb, exits, acc):
    if (i >= nb):
        return acc
    else:
        st = exits.get(i)
        return xa_air_ptw_name_exits(blocks, al_wrap((i + 1)), nb, exits, (acc if (st is None) else map_put(acc, xa_air_blk_name(al_vec_ref(blocks, i)), st)))

# local
def xa_air_ptw_retarget_insts(insts, i, n, twins, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        nins = (
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "call",
                cons([sym("imm-sym"), (str(xa_air_v_op_arg1(head(args))) + "__pwf")], tail(args)),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            if (al_equal(op, "call") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
                (str(xa_air_v_op_arg1(head(args))) in twins))
            else ins
        )
        return xa_air_ptw_retarget_insts(insts, al_wrap((i + 1)), n, twins, cons(nins, acc))

# local
def xa_air_ptw_retarget_blks(blocks, b, nb, twins, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ninsts = xa_air_ptw_retarget_insts(insts, 0, xa_air_v_ninsts(insts), twins, None)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        targs = (None if (term is None) else xa_air_term_args(term))
        nterm = (
            xa_air_mk_term(
                "tailcall",
                cons([sym("imm-sym"), (str(xa_air_v_op_arg1(head(targs))) + "__pwf")], tail(targs)),
                xa_air_term_src(term),
                xa_air_term_attrs(term)
            )
            if (al_equal(top, "tailcall") and
                pairp(targs) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) and
                (str(xa_air_v_op_arg1(head(targs))) in twins))
            else term
        )
        return xa_air_ptw_retarget_blks(blocks, al_wrap((b + 1)), nb, twins, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), ninsts, nterm, xa_air_blk_attrs(blk)),
            acc
        ))

# local
def xa_air_ptw_all_decs(sites, acc):
    if (sites is None):
        return acc
    else:
        return xa_air_ptw_all_decs(tail(sites), cons(cons(head(sites), True), acc))

# local
def xa_air_ptw_has_kind_fact_p(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and al_equal(str(head(head(fs))), "kind")):
        return True
    else:
        return xa_air_ptw_has_kind_fact_p(tail(fs))

# local
def xa_air_ptw_tag_param(ps, idx, pidx, kstr, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        return xa_air_ptw_tag_param(tail(ps), al_wrap((idx + 1)), pidx, kstr, cons(
            (
                [xa_air_v_param_name(p), xa_air_v_param_type(p), cons(["kind", kstr], xa_air_v_param_facts(p))]
                if (al_num_eq(idx, pidx) and
                    (not (kstr is None)) and
                    (not al_truthy(xa_air_ptw_has_kind_fact_p(xa_air_v_param_facts(p)))))
                else p
            ),
            acc
        ))

# local
def xa_air_ptw_tag_b0(blocks, pidx, kstr):
    b0 = blocks[0]
    nb0 = xa_air_mk_blk(
        0,
        xa_air_blk_name(b0),
        xa_air_ptw_tag_param(xa_air_blk_params(b0), 0, pidx, kstr, None),
        xa_air_blk_insts(b0),
        xa_air_blk_term(b0),
        xa_air_blk_attrs(b0)
    )
    return xa_air_ptw_replace_b0(blocks, 0, al_len(blocks), nb0, None)

# local
def xa_air_ptw_replace_b0(blocks, i, nb, nb0, acc):
    if (i >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_ptw_replace_b0(blocks, al_wrap((i + 1)), nb, nb0, cons((nb0 if al_num_eq(i, 0) else al_vec_ref(blocks, i)), acc))

# local
def xa_air_ptw_twin_attrs(attrs, acc):
    if (attrs is None):
        res = reverse(acc)
        if al_truthy(xa_air_v_has_attr_p(res, "mod-local")):
            return res
        else:
            return cons("mod-local", res)
    else:
        a = head(attrs)
        if (al_equal(a, "entry") or al_equal(a, "ffi-export")):
            return xa_air_ptw_twin_attrs(tail(attrs), acc)
        else:
            return xa_air_ptw_twin_attrs(tail(attrs), cons(a, acc))

# True when twin entry parameter `pname` holds proven kind `sk` on entry and every non-dead back-edge into `b0`.
# local
def xa_air_ptw_b0_kind_ok_p(rec, pname, exits):
    es = rec[8].get(0)
    sk = rec[3]
    if (es is None):
        return True
    else:
        b0 = xa_air_fn_blocks(rec[0])[0]
        est = xa_air_ptw_seed_est(rec[1], sk, {})
        pm = tail(xa_air_ptw_join_edges(es, exits, xa_air_blk_params(b0), est, {}, None, True, rec[9]))
        return al_eq(xa_air_ptw_vk(pm.get(pname)), sk)

# Inside a `<fn>__pwf` twin's `lv-wdisp` loop-versioning dispatch block, fold `l.tc.load sandbox` to `0` and
# `(call.rt rt_w1d_vec_writable (l.sub (l.val.bits V) 5))` to `1` when `V` is proven writable at block entry (`b-st`).
# local
def xa_air_ptw_elide_wdisp_insts(insts, i, n, b_st, bits_m, ob_m, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        dst = xa_air_pwf_dst(ins)
        bits_m1 = (
            map_put(bits_m, dst, xa_air_pwf_var(head(args)))
            if (al_equal(op, "l.val.bits") and
                pairp(args) and
                (not (dst is None)) and
                (not (xa_air_pwf_var(head(args)) is None)))
            else bits_m
        )
        ob_m1 = (
            map_put(ob_m, dst, bits_m1.get(xa_air_pwf_var(head(args))))
            if (al_equal(op, "l.sub") and
                al_num_eq(xa_list_len(args), 2) and
                (not (dst is None)) and
                al_equal(nth(1, args), [sym("imm-i"), 5]) and
                (not (xa_air_pwf_var(head(args)) is None)) and
                (xa_air_pwf_var(head(args)) in bits_m1))
            else ob_m
        )
        nins = (xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "l.add",
            [[sym("imm-i"), 0], [sym("imm-i"), 0]],
            None,
            None,
            None
        ) if (al_equal(op, "l.tc.load") and
            al_num_eq(xa_list_len(args), 2) and
            al_equal(nth(1, args), [sym("imm-sym"), "sandbox"]) and
            (not (dst is None))) else (xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "l.add",
            [[sym("imm-i"), 1], [sym("imm-i"), 0]],
            None,
            None,
            None
        ) if (al_equal(op, "call.rt") and
            al_num_eq(xa_list_len(args), 2) and
            al_equal(xa_air_v_callee_name(args), "rt_w1d_vec_writable") and
            (not (dst is None)) and
            (not (xa_air_pwf_var(nth(1, args)) is None)) and
            al_truthy((
                lambda vn:
                    (al_bool((not (vn is None))) and al_bool((vn in b_st)))
            )(ob_m1.get(xa_air_pwf_var(nth(1, args)))))) else ins))
        return xa_air_ptw_elide_wdisp_insts(insts, al_wrap((i + 1)), n, b_st, bits_m1, ob_m1, cons(nins, acc))

# Apply `xa-air-ptw-elide-wdisp-insts` to every `lv-wdisp` block of a `<fn>__pwf` twin.
# local
def xa_air_ptw_elide_lv_wdisp(blocks, i, nb, nst, acc):
    if (i >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, i)
        b_st = (
            nst.get(xa_air_blk_name(blk))
            if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "lv-wdisp"))
            else None
        )
        nblk = (
            blk
            if (b_st is None)
            else (
                lambda insts:
                    xa_air_mk_blk(
                        xa_air_blk_id(blk),
                        xa_air_blk_name(blk),
                        xa_air_blk_params(blk),
                        xa_air_ptw_elide_wdisp_insts(insts, 0, xa_air_v_ninsts(insts), b_st, {}, {}, None),
                        xa_air_blk_term(blk),
                        xa_air_blk_attrs(blk)
                    )
            )(xa_air_blk_insts(blk))
        )
        return xa_air_ptw_elide_lv_wdisp(blocks, al_wrap((i + 1)), nb, nst, cons(nblk, acc))

# local
def xa_air_ptw_tag_plist(plist, rec, exits, kstr, bv, nparams):
    if ((plist is None) or (kstr is None)):
        return cons(bv, nparams)
    else:
        p = head(plist)
        pidx = head(p)
        pnm = tail(p)
        if al_truthy(xa_air_ptw_b0_kind_ok_p(rec, pnm, exits)):
            return xa_air_ptw_tag_plist(tail(plist), rec, exits, kstr, xa_air_ptw_tag_b0(bv, pidx, kstr), xa_air_ptw_tag_param(nparams, 0, pidx, kstr, None))
        else:
            return xa_air_ptw_tag_plist(tail(plist), rec, exits, kstr, bv, nparams)

# local
def xa_air_ptw_build_twin(rec, twins, conv, ro_fns, retp):
    fn = rec[0]
    vr = xa_air_ptw_verify_rec(rec, conv, ro_fns, retp)
    kstr = (xa_air_ptw_kind_str(rec[3]) if al_truthy(head(vr)) else None)
    blocks0 = xa_air_fn_blocks(fn)
    nb = al_len(blocks0)
    sites = rec[4]
    uses = xa_air_pwf_uses(blocks0, 0, nb, {})
    bv1 = (
        blocks0
        if (sites is None)
        else (
            lambda decs:
                (
                    lambda sr:
                        xa_air_pwf_assemble(blocks0, 0, nb, nth(1, sr), nth(2, sr), None)
                )(xa_air_pwf_rw_sites(
                        decs,
                        blocks0,
                        uses,
                        [0, None, xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn), {}],
                        {},
                        None,
                        nb
                    ))
        )(xa_air_ptw_all_decs(sites, None))
    )
    bv2 = xa_air_ptw_retarget_blks(bv1, 0, al_len(bv1), twins, None)
    tr = (
        cons(bv2, xa_air_fn_params(fn))
        if (kstr is None)
        else xa_air_ptw_tag_plist(rec[1], rec, nth(2, vr), kstr, bv2, xa_air_fn_params(fn))
    )
    bv3 = head(tr)
    nparams = tail(tr)
    tfn0 = xa_air_mk_fn(
        (xa_air_fn_name(fn) + "__pwf"),
        nparams,
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        bv3,
        {},
        None,
        {},
        xa_air_ptw_twin_attrs(xa_air_fn_attrs(fn), None)
    )
    tfn1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(tfn0, bv3))
    nst = (xa_air_ptw_name_exits(blocks0, 0, nb, nth(2, vr), {}) if al_truthy(head(vr)) else {})
    b1 = xa_air_fn_blocks(tfn1)
    b1b = xa_air_ptw_elide_lv_wdisp(b1, 0, al_len(b1), nst, None)
    uses1 = xa_air_pwf_uses(b1b, 0, al_len(b1b), {})
    b2 = xa_air_ptw_inline_cold_blks(b1b, 0, al_len(b1b), rec[3], nst, uses1, None, None)
    tfn2 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(tfn1, b2))
    return xa_air_opt_l_cfg_dce(xa_air_opt_bw_fn(xa_air_opt_licm_fn(xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(tfn2)))))

# local
def xa_air_ptw_fresh_params(ps, idx, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        return xa_air_ptw_fresh_params(tail(ps), al_wrap((idx + 1)), cons([("ptw_p" + str(idx)), xa_air_v_param_type(p), xa_air_v_param_facts(p)], acc))

# local
def xa_air_ptw_param_vars(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_air_ptw_param_vars(tail(ps), cons([sym("var"), xa_air_v_param_name(head(ps))], acc))

# local
def xa_air_ptw_shift_blks(blocks, i, nb, off, acc):
    if (i >= nb):
        return reverse(acc)
    else:
        b = al_vec_ref(blocks, i)
        return xa_air_ptw_shift_blks(blocks, al_wrap((i + 1)), nb, off, cons(
            xa_air_mk_blk(
                al_wrap((i + off)),
                xa_air_blk_name(b),
                xa_air_blk_params(b),
                xa_air_blk_insts(b),
                xa_air_blk_term(b),
                xa_air_blk_attrs(b)
            ),
            acc
        ))

# local
def xa_air_ptw_wrap_orig(rec):
    fn = rec[0]
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    b0 = blocks[0]
    b0n = xa_air_blk_name(b0)
    wps = xa_air_ptw_fresh_params(xa_air_blk_params(b0), 0, None)
    wvs = xa_air_ptw_param_vars(wps, None)
    plist = rec[1]
    sub = xa_air_pwf_subtag(rec[3])
    fbref = [sym("blk-ref"), b0n, wvs]
    b_sb = xa_air_mk_blk(
        0,
        "ptw_sb",
        wps,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst(
                    [["ptw_sbv", "i64"]],
                    "l.tc.load",
                    [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    [["ptw_sbc", "b1"]],
                    "l.ne",
                    [[sym("var"), "ptw_sbv"], [sym("imm-i"), 2]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term("br", [[sym("var"), "ptw_sbc"], [sym("blk-ref"), "ptw_tg", None], fbref], None, None),
        None
    )
    chks = xa_air_ptw_wrap_checks(plist, 0, 1, wvs, sub, fbref, None)
    go_id = al_wrap((1 + al_wrap((3 * xa_list_len(plist)))))
    b_go = xa_air_mk_blk(
        go_id,
        "ptw_go",
        None,
        xa_air_list_to_vec(None),
        xa_air_mk_term("tailcall", cons([sym("imm-sym"), (xa_air_fn_name(fn) + "__pwf")], wvs), None, None),
        None
    )
    hdr = cons(b_sb, xa_append_fast(chks, [b_go]))
    nblks = xa_air_list_to_vec(xa_append_fast(hdr, xa_air_ptw_shift_blks(blocks, 0, nb, al_wrap((go_id + 1)), None)))
    fn1 = xa_air_mk_fn(
        xa_air_fn_name(fn),
        wps,
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        nblks,
        {},
        None,
        {},
        cons("ptw-wrap", xa_air_fn_attrs(fn))
    )
    return xa_air_opt_rebuild_fn(fn1, nblks)

# Parallel-safe per-function PTW rewrite returning `(orig . twin-or-nil)`.
# local
def xa_air_ptw_apply_one(t0):
    fn = nth(0, t0)
    twins = nth(1, t0)
    r = twins.get(xa_air_fn_name(fn))
    if (r is None):
        return cons(fn, None)
    else:
        return cons(xa_air_ptw_wrap_orig(r), xa_air_ptw_build_twin(r, twins, nth(2, t0), nth(3, t0), nth(4, t0)))

# local
def xa_air_ptw_mk_tasks(fns, twins, conv, ro_fns, retp, acc):
    if (fns is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_ptw_mk_tasks(tail(fns), twins, conv, ro_fns, retp, cons([head(fns), twins, conv, ro_fns, retp], acc))

# local
def xa_air_ptw_unp(v: list[Any], i: int, n: int, acc, extra):
    if (i >= n):
        return xa_append_fast(reverse(acc), reverse(extra))
    else:
        p = al_vec_ref(v, i)
        return xa_air_ptw_unp(v, al_wrap((i + 1)), n, cons(head(p), acc), (extra if (tail(p) is None) else cons(tail(p), extra)))

# local
def xa_air_ptw_apply_fns(fns, twins, conv, ro_fns, retp, acc, extra):
    if ((acc is None) and (al_len(twins) >= 2)):
        rv = pmap_vec(xa_air_ptw_apply_one, xa_air_ptw_mk_tasks(fns, twins, conv, ro_fns, retp, None))
        return xa_air_ptw_unp(rv, 0, al_len(rv), None, None)
    elif (fns is None):
        return xa_append_fast(reverse(acc), reverse(extra))
    else:
        fn = head(fns)
        r = twins.get(xa_air_fn_name(fn))
        if (r is None):
            return xa_air_ptw_apply_fns(tail(fns), twins, conv, ro_fns, retp, cons(fn, acc), extra)
        else:
            return xa_air_ptw_apply_fns(tail(fns), twins, conv, ro_fns, retp, cons(xa_air_ptw_wrap_orig(r), acc), cons(xa_air_ptw_build_twin(r, twins, conv, ro_fns, retp), extra))

# True when `fn` is a large (>= 120 blks) PTW fallback wrapper whose `ptw_go` block still tail-calls `<fn>__pwf`.
def xa_air_ptw_cold_wrap_p(fn) -> bool:
    return (
        (
            lambda blks:
                (
                    (
                        (
                            lambda gid:
                                (
                                    (
                                        (
                                            (
                                                lambda tm:
                                                    (
                                                        lambda as_:
                                                            (
                                                                al_bool((not (tm is None))) and
                                                                (
                                                                    al_equal(str(xa_air_term_op(tm)), "tailcall") and
                                                                    (
                                                                        pairp(as_) and
                                                                        (
                                                                            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                                                                            al_equal(str(xa_air_v_op_arg1(head(as_))), (str(xa_air_fn_name(fn)) + "__pwf"))
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                    )((None if (tm is None) else xa_air_term_args(tm)))
                                            )(xa_air_blk_term(al_vec_ref(blks, gid)))
                                            if (gid < al_len(blks))
                                            else None
                                        )
                                        if (gid >= 0)
                                        else None
                                    )
                                    if numberp(gid)
                                    else None
                                )
                        )(xa_air_fn_blkidx(fn).get("ptw_go"))
                        if (al_len(blks) >= 120)
                        else None
                    )
                    if vecp(blks)
                    else None
                )
        )(xa_air_fn_blocks(fn))
        if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "ptw-wrap"))
        else None
    )

# Stamp `"pwf-reopt-done"` so repeated `xa-air-opt-l-fn-post-ro` calls skip re-running heavy `l-pwf-reopt` on >= 120-blk fns.
# local
def xa_air_mark_pwf_reopt_done(fn):
    at = xa_air_fn_attrs(fn)
    if al_truthy(xa_air_v_has_attr_p(at, "pwf-reopt-done")):
        return fn
    else:
        return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            xa_air_fn_blocks(fn),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            cons("pwf-reopt-done", at)
        )

# local
def xa_air_opt_l_pwf_reopt(fn):
    at = xa_air_fn_attrs(fn)
    nm = xa_air_fn_name(fn)
    nl = al_len(nm)
    blks = xa_air_fn_blocks(fn)
    if (al_truthy(xa_air_ptw_cold_wrap_p(fn)) or
        (al_truthy(xa_air_v_has_attr_p(at, "pwf-reopt-done")) and vecp(blks) and (al_len(blks) >= 120))):
        return fn
    elif ((nl > 5) and
        al_equal(al_sub(nm, al_wrap((nl - 5)), nl), "__pwf") and
        al_truthy(xa_air_opt_loop_enabled_p(fn))):
        f0 = xa_air_opt_l_fn_core(xa_air_opt_br_select_fn(fn))
        f1 = xa_air_opt_licm_fn(f0)
        f1b = (f1 if al_eq(f1, f0) else xa_air_opt_licm_fn(xa_air_opt_l_fn_core(f1)))
        f2 = xa_air_opt_bw_fn(xa_air_opt_loop_fn(f1b))
        f3 = xa_air_opt_br_select_fn(f2)
        f4a = (f3 if (al_eq(f2, f1b) and al_eq(f3, f2)) else xa_air_opt_l_fn_core(f3))
        f4 = (f3 if al_eq(f4a, f3) else xa_air_opt_licm_fn(xa_air_opt_l_fn_core(f4a)))
        return xa_air_mark_pwf_reopt_done(xa_air_opt_l_o2_post(f4))
    elif al_truthy(xa_air_opt_loop_enabled_p(fn)):
        r = xa_air_opt_l_shl_factor_fn(fn)
        return xa_air_mark_pwf_reopt_done((
            fn
            if al_eq(r, fn)
            else xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(r)))
        ))
    else:
        return fn

# True when a dominator of block `b` (up to `n` steps) proves `k <=u len(vr)` via `(br (l.ule (i k2) N) ...)` with `k2 >= k`.
def xa_air_opt_bw_ule_dom_p(vr, k: int, b: int, cx, n: int):
    p = cx[5].get(b)
    tm = (None if ((p is None) or al_num_eq(p, b)) else xa_air_blk_term(xa_air_opt_bw_blk(p, cx)))
    as_ = (None if (tm is None) else xa_air_term_args(tm))
    if ((tm is None) or (n <= 0)):
        return None
    elif (al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br") and
        al_num_eq(xa_list_len(as_), 3) and
        al_equal(xa_air_opt_bw_rid(nth(1, as_), cx), b) and
        (not al_equal(xa_air_opt_bw_rid(nth(2, as_), cx), b)) and
        al_equal(cx[3].get(b), [p]) and
        al_equal(xa_air_opt_loop_def_op(nth(0, as_), cx), "l.ule") and
        al_truthy((
            lambda ca:
                (
                    lambda k2:
                        (
                            (
                                (
                                    al_equal(xa_air_opt_bw_count(nth(1, ca), p, cx), vr)
                                    if al_truthy(xa_air_opt_licm_var_p(nth(1, ca)))
                                    else None
                                )
                                if (k2 >= k)
                                else None
                            )
                            if numberp(k2)
                            else None
                        )
                )((xa_air_opt_loop_imm(nth(0, ca)) if al_num_eq(xa_list_len(ca), 2) else None))
        )(xa_air_opt_loop_def_args(nth(0, as_), cx)))):
        return True
    else:
        return xa_air_opt_bw_ule_dom_p(vr, k, p, cx, al_wrap((n - 1)))

def xa_air_any_o2_non_size_p(fns):
    if (fns is None):
        return None
    elif al_truthy((
        lambda at:
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "opt-size"))))
                if al_truthy(xa_air_v_has_attr_p(at, "loop-opt"))
                else None
            )
    )(xa_air_fn_attrs(head(fns)))):
        return True
    else:
        return xa_air_any_o2_non_size_p(tail(fns))

# local
def xa_air_fns_x64_tgt_p(fns):
    if (fns is None):
        return None
    else:
        at = xa_air_fn_attrs(head(fns))
        return (
            al_bool((not al_truthy(xa_air_v_has_attr_p(at, "tgt-a64")))) and
            al_bool((not al_truthy(xa_air_v_has_attr_p(at, "tgt-wasm"))))
        )

def xa_air_opt_l_fn_post_ro(fn, ro_fns):
    f0 = xa_air_opt_br_select_fn(xa_air_opt_sb_batch_fn(xa_air_opt_lv_id_tramp_fn(xa_air_opt_l_pwf_reopt(xa_air_opt_pwf_fn_ro(fn, ro_fns)))))
    if ((not al_truthy(xa_air_opt_loop_enabled_p(f0))) or al_truthy(xa_air_ptw_cold_wrap_p(f0))):
        return xa_air_wproof_l_check(f0)
    else:
        f1 = xa_air_opt_r1_sar3_fn(xa_air_opt_r1_dedup_phi_fn(f0))
        f2 = xa_air_opt_r1_ult_add_fn(xa_air_opt_r1_unbox_lh_fn(f1))
        f2b = (f2 if al_eq(f2, f1) else xa_air_opt_r1_sar3_fn(f2))
        f3 = xa_air_opt_r1_untag_use_fn(xa_air_opt_r1_bce_win_fn(f2b))
        f3b = (f3 if al_eq(f3, f2b) else xa_air_opt_r1_sar3_fn(f3))
        f4 = xa_air_opt_r1_sink_br_fn(xa_air_opt_r2_post_dom_fn(f3b))
        f5 = xa_air_opt_r1_load2_win_fn(f4)
        f6 = (f5 if al_eq(f5, f4) else xa_air_opt_r1_sink_br_fn(f5))
        return xa_air_wproof_l_check(xa_air_opt_r1_sink_cold_fn(f6))

def xa_air_opt_l_fn_post(fn):
    return xa_air_opt_l_fn_post_ro(fn, None)

def xa_air_opt_l_fns_pre_loop(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_l_fns_pre_loop(tail(fns), cons(xa_air_opt_l_fn_pre(head(fns)), acc))

# local
def xa_air_wproof_l_check_pre_ipa(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        return xa_air_wproof_l_check_pre_ipa(tail(fns), cons((fn if (xa_air_wproof_calls_of(fn) is None) else xa_air_wproof_l_check(fn)), acc))

def xa_air_ptw_post_fns_data(fns, mod_data):
    fns0 = xa_air_wproof_l_check_pre_ipa(fns, None)
    o2_p = xa_air_any_o2_non_size_p(fns0)
    fns1 = xa_air_opt_l_inline_ro_loop_fns(xa_air_ipa_len_range_l_mod(fns0, mod_data))
    fns2 = (
        xa_air_ipa_svnm_promote_x64(fns1)
        if (al_truthy(o2_p) and al_truthy(xa_air_fns_x64_tgt_p(fns1)))
        else fns1
    )
    p1 = xa_air_opt_l_inline_straight_mod(xa_air_ptw_post_fns_ro(fns2, xa_air_pwf_ro_fns(fns2, {}), None))
    return xa_air_wproof_l_check_pre_ipa((xa_air_opt_r2_post_mod_data(p1, mod_data) if al_truthy(o2_p) else p1), None)

# local
def xa_air_ptw_post_par_task(t0):
    return xa_air_opt_l_fn_post_ro(head(t0), tail(t0))

# local
def xa_air_ptw_post_mk_tasks(fns, ro_fns, acc):
    if (fns is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_ptw_post_mk_tasks(tail(fns), ro_fns, cons(cons(head(fns), ro_fns), acc))

def xa_air_ptw_post_fns_ro(fns, ro_fns, acc):
    if ((acc is None) and (xa_list_len(fns) >= 8)):
        return xa_be_x64_vec_to_list(pmap_vec(xa_air_ptw_post_par_task, xa_air_ptw_post_mk_tasks(fns, ro_fns, None)))
    elif (fns is None):
        return reverse(acc)
    else:
        return xa_air_ptw_post_fns_ro(tail(fns), ro_fns, cons(xa_air_opt_l_fn_post_ro(head(fns), ro_fns), acc))

def xa_air_ptw_post_fns(fns, acc):
    return xa_air_ptw_post_fns_ro(fns, None, acc)

# Exact floor arithmetic right shift of signed 64-bit `w` by `k` in `0..63` (safe for negative BigInts).
def xa_air_dp_sar_exact(w, k: int):
    if al_num_eq(k, 0):
        return w
    elif (w >= 0):
        return al_div(w, xa_air_opt_kb_pow2(k))
    else:
        p2 = xa_air_opt_kb_pow2(k)
        return (0 - al_div(((0 - w) + (p2 - 1)), p2))

# Extract signed lower bound from a `(range lo hi)` fact list, or nil.
# local
def xa_air_opt_loop_range_lo(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "range") and
        pairp(tail(head(fs))) and
        numberp(nth(1, head(fs))) and
        (not f64p(nth(1, head(fs))))):
        return nth(1, head(fs))
    else:
        return xa_air_opt_loop_range_lo(tail(fs))

# True when constant loop limit `lim` minus known IV lower bound is statically `< mt * c` (versioned loop is dead).
def xa_air_opt_loop_short_trip_p(lim, iv, fx, c: int, mt: int):
    lv = xa_air_opt_loop_imm(lim)
    if (lv is None):
        return None
    else:
        pnm = iv[1]
        pval = iv[2]
        lo0 = xa_air_opt_loop_range_lo(xa_air_v_val_facts(pnm, fx[2]))
        lo = (None if (lo0 is None) else ((lo0 * 8) if al_truthy(pval) else lo0))
        return (al_bool((not (lo is None))) and al_bool(((lv - lo) < al_wrap((mt * c)))))

# Module-wide Proven-Writable Fast Twin pass on finalized AIR-L functions.
def xa_air_ptw_mod_pass(fns, mod_data):
    all_names = xa_air_ptw_all_names(fns, {})
    ro_fns = xa_air_ptw_collect_leafs(fns, xa_air_pwf_ro_fns(fns, {}))
    c0 = xa_air_ptw_collect(fns, all_names, {})
    if al_num_eq(al_len(c0), 0):
        return fns
    else:
        c1 = xa_air_ptw_prop_kinds(c0, 6)
        retp0 = xa_air_ptw_init_retp(map_keys(c1), c1, {})
        gp = xa_air_ptw_gfp_pair(c1, ro_fns, retp0, 12)
        conv = head(gp)
        retp = tail(gp)
        called = xa_air_ptw_called_set(map_keys(conv), conv, {})
        twins = xa_air_ptw_select_twins(map_keys(conv), conv, called, {})
        if al_num_eq(al_len(twins), 0):
            return fns
        else:
            return xa_air_ptw_apply_fns(fns, twins, conv, ro_fns, retp, None, None)

# local
def xa_be_x64_sw_ft_pro_pure_p(xs):
    if (xs is None):
        return True
    else:
        ins = head(xs)
        op = head(ins)
        if (al_equal(ins, [18, 5]) or
            al_equal(ins, [1, 5, 4]) or
            (al_num_eq(op, 20) and numberp(nth(1, ins))) or
            (al_num_eq(op, 18) and al_truthy(xa_be_x64_sw_cs_reg_p(nth(1, ins)))) or
            (al_num_eq(op, 12) and al_num_eq(nth(1, ins), 4)) or
            (al_num_eq(op, 3) and
                al_num_eq(nth(1, ins), 5) and
                (nth(2, ins) < -8) and
                al_truthy(xa_be_x64_sw_cs_reg_p(nth(3, ins)))) or
            (al_num_eq(op, 142) and
                al_num_eq(nth(1, ins), 5) and
                (nth(2, ins) < -8) and
                al_equal(nth(3, ins), 7))):
            return xa_be_x64_sw_ft_pro_pure_p(tail(xs))
        else:
            return None

# local
def xa_be_x64_sw_ft_inst_ok_p(ins):
    op = head(ins)
    if ((al_num_eq(op, 3) or al_num_eq(op, 136)) and al_num_eq(xa_list_len(ins), 4)):
        b = nth(1, ins)
        d = nth(2, ins)
        src = nth(3, ins)
        return (
            numberp(b) and
            (
                numberp(d) and
                (
                    numberp(src) and
                    (
                        al_bool((not al_num_eq(b, 4))) and
                        (
                            al_bool((not al_num_eq(b, 5))) and
                            (
                                al_bool((not al_truthy(xa_be_x64_sw_cs_reg_p(b)))) and
                                (
                                    al_bool((not al_num_eq(src, 4))) and
                                    (al_bool((not al_num_eq(src, 5))) and al_bool((not al_truthy(xa_be_x64_sw_cs_reg_p(src)))))
                                )
                            )
                        )
                    )
                )
            )
        )
    else:
        pi = xa_be_x64_sw_pure_info(ins, None)
        return (
            al_bool((not (pi is None))) and
            (al_bool(al_num_eq((head(pi) & 61496), 0)) and al_bool(al_num_eq((tail(pi) & 61496), 0)))
        )

# local
def xa_be_x64_sw_ft_flags_dead_p(xs, tails, depth):
    if ((xs is None) or (depth <= 0)):
        return None
    elif al_truthy(xa_be_x64_peep_flags_dead_next_p(xs, None, 16)):
        return True
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 0) or al_num_eq(op, 50) or al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_be_x64_sw_ft_flags_dead_p(tail(xs), tails, depth)
        elif (al_num_eq(op, 7) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins)))):
            t2 = tails.get(nth(1, ins))
            if (t2 is None):
                return None
            else:
                return xa_be_x64_peep_flags_dead_next_p(t2, None, 16)
        elif ((not (xa_be_x64_sw_pure_info(ins, None) is None)) and
            (not al_num_eq(op, 76)) and
            (not al_num_eq(op, 140))):
            return xa_be_x64_sw_ft_flags_dead_p(tail(xs), tails, al_wrap((depth - 1)))
        else:
            return None

# True when no branch, jump, RIP-relative label reference, or indirect switch jump in `xs` can reach `lbls`.
# local
def xa_be_x64_sw_ft_no_ref_p(xs, lbls):
    if ((xs is None) or al_num_eq(al_len(lbls), 0)):
        return True
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 60):
            return None
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6) or al_num_eq(op, 15) or al_num_eq(op, 16)) and
            (nth(2, ins) in lbls)):
            return None
        elif ((al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 17)) and (nth(1, ins) in lbls)):
            return None
        else:
            return xa_be_x64_sw_ft_no_ref_p(tail(xs), lbls)

# local
def xa_be_x64_sw_ft_skip_epi(xs, nrest):
    if (xs is None):
        return None
    elif ((nrest < 5) and
        al_num_eq(head(head(xs)), 2) and
        al_num_eq(nth(2, head(xs)), 5) and
        (nth(3, head(xs)) < 0) and
        al_truthy(xa_be_x64_sw_cs_reg_p(nth(1, head(xs))))):
        return xa_be_x64_sw_ft_skip_epi(tail(xs), al_wrap((nrest + 1)))
    elif (al_equal(head(xs), [1, 4, 5]) and
        pairp(tail(xs)) and
        al_equal(nth(1, xs), [19, 5]) and
        pairp(tail(tail(xs))) and
        al_equal(nth(2, xs), [21])):
        return tail(tail(tail(xs)))
    else:
        return None

# True when neither `lslow` nor any `ft-br` target in `xs` points to a label inside `pfx-lbls`.
# local
def xa_be_x64_sw_ft_brs_outside_p(xs, lslow, pfx_lbls):
    if (lslow in pfx_lbls):
        return None
    elif (xs is None):
        return True
    elif (al_eq(head(head(xs)), sym("ft-br")) and (nth(2, head(xs)) in pfx_lbls)):
        return None
    else:
        return xa_be_x64_sw_ft_brs_outside_p(tail(xs), lslow, pfx_lbls)

# local
def xa_be_x64_sw_ft_scan(xs, k, tails, pfx_acc, pfx_lbls):
    if ((xs is None) or (k >= 32)):
        return None
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        if (al_num_eq(op, 0) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins)))):
            return xa_be_x64_sw_ft_scan(r1, k, tails, cons(ins, pfx_acc), map_put(pfx_lbls, nth(1, ins), True))
        elif (al_num_eq(op, 5) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins)))):
            tgt = nth(2, ins)
            has_lbl = (pairp(r1) and al_bool(al_num_eq(head(head(r1)), 0)))
            e0 = (tail(r1) if al_truthy(has_lbl) else r1)
            has_mv = (pairp(e0) and al_equal(head(e0), [150, 224, 0]))
            epi_in = (tail(e0) if al_truthy(has_mv) else e0)
            rem_after_epi = xa_be_x64_sw_ft_skip_epi(epi_in, 0)
            ttail = tails.get(tgt)
            if ((not (rem_after_epi is None)) and
                (not (ttail is None)) and
                al_truthy(xa_be_x64_sw_ft_flags_dead_p(ttail, tails, 4)) and
                al_truthy(xa_be_x64_sw_ft_no_ref_p((r1 if al_truthy(has_lbl) else rem_after_epi), pfx_lbls)) and
                al_truthy(xa_be_x64_sw_ft_brs_outside_p(pfx_acc, tgt, pfx_lbls))):
                return [reverse(pfx_acc), nth(1, ins), tgt, (r1 if al_truthy(has_lbl) else rem_after_epi), has_mv]
            elif ((not (ttail is None)) and al_truthy(xa_be_x64_sw_ft_flags_dead_p(ttail, tails, 4))):
                return xa_be_x64_sw_ft_scan(r1, al_wrap((k + 1)), tails, cons([sym("ft-br"), nth(1, ins), tgt], pfx_acc), pfx_lbls)
            else:
                return None
        elif al_truthy(xa_be_x64_sw_ft_inst_ok_p(ins)):
            return xa_be_x64_sw_ft_scan(r1, al_wrap((k + 1)), tails, cons(ins, pfx_acc), pfx_lbls)
        else:
            return None

# local
def xa_be_x64_sw_ft_emit(xs, pro, cmod, pfx_acc, stubs_acc):
    if (xs is None):
        return [reverse(pfx_acc), stubs_acc, cmod]
    else:
        ins = head(xs)
        if al_eq(head(ins), sym("ft-br")):
            lp = xa_cmod_label(".Lswf_", cmod)
            slbl = head(lp)
            st1 = cons([7, nth(2, ins)], xa_rev_prepend(pro, cons([0, slbl], stubs_acc)))
            return xa_be_x64_sw_ft_emit(tail(xs), pro, tail(lp), cons([5, nth(1, ins), slbl], pfx_acc), st1)
        else:
            return xa_be_x64_sw_ft_emit(tail(xs), pro, cmod, cons(ins, pfx_acc), stubs_acc)

def xa_be_x64_sw_fallthrough_ret(ir, pre_pro, pro, rest, fr, spill_m, cmod):
    if (al_truthy(xa_be_x64_fr_counted_p(fr)) or
        (not al_num_eq(spill_m, 0)) or
        (xa_list_len(pro) > 16) or
        (not al_truthy(xa_be_x64_sw_ft_pro_pure_p(pro)))):
        return cons(ir, cmod)
    else:
        tails = xa_be_x64_sw_local_tails(rest, {})
        sc = xa_be_x64_sw_ft_scan(rest, 0, tails, None, {})
        if (sc is None):
            return cons(ir, cmod)
        else:
            em = xa_be_x64_sw_ft_emit(nth(0, sc), pro, cmod, None, None)
            pfx = nth(0, em)
            stubs = reverse(nth(1, em))
            cmod1 = nth(2, em)
            win64_p = (xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)) if (not (cmod is None)) else None)
            if (al_truthy(win64_p) and (not (stubs is None))):
                return cons(ir, cmod)
            else:
                cc = nth(1, sc)
                lslow = nth(2, sc)
                rem = nth(3, sc)
                has_mv = nth(4, sc)
                lp = xa_cmod_label(".Lswp_", cmod1)
                plbl = head(lp)
                cmod2 = tail(lp)
                fall_ok = (pairp(rem) and al_equal(head(rem), [0, lslow]))
                slow_hdr = (
                    cons([0, plbl], pro)
                    if al_truthy(fall_ok)
                    else xa_append_fast(cons([0, plbl], pro), [[7, lslow]])
                )
                ret_seq = ([[5, cc, plbl], [150, 224, 0], [21]] if al_truthy(has_mv) else [[5, cc, plbl], [21]])
                tail1 = (rem if (stubs is None) else xa_append_fast(rem, stubs))
                ir1 = xa_append_fast(
                    pre_pro,
                    xa_append_fast(pfx, xa_append_fast(ret_seq, xa_append_fast(slow_hdr, tail1)))
                )
                return cons(ir1, cmod2)

# Match `(l.add (l.shl x 3) 8*k)` where `x` is a narrow `l.sext`/`l.zext` to `i64` (source width <= 32, so |x| <= 2^32)
# and |8*k| <= 2^40, so `(x << 3) + 8*k` cannot wrap signed 64-bit and `(l.sar ... 3)` folds cleanly to `(l.add x k)`.
def xa_air_opt_l_match_sar3_add(a0, def_m, valtbl, blocks):
    if (not al_eq(xa_air_v_op_tag(a0), sym("var"))):
        return None
    else:
        da = def_m.get(xa_air_v_op_arg1(a0))
        if (not (pairp(da) and
            al_eq(head(da), sym("add-imm")) and
            al_eq(xa_air_v_op_tag(nth(1, da)), sym("var")))):
            return None
        else:
            k8 = nth(2, da)
            ds = def_m.get(xa_air_v_op_arg1(nth(1, da)))
            if (numberp(k8) and
                (not f64p(k8)) and
                al_num_eq((k8 % 8), 0) and
                (k8 >= -1099511627776) and
                (k8 <= 1099511627775) and
                pairp(ds) and
                al_eq(head(ds), sym("shl")) and
                al_num_eq(nth(2, ds), 3) and
                al_eq(xa_air_v_op_tag(nth(1, ds)), sym("var"))):
                xnm = xa_air_v_op_arg1(nth(1, ds))
                ent = valtbl.get(xnm)
                dty = (str(nth(1, ent)) if (pairp(ent) and (not (nth(1, ent) is None))) else "")
                dop = (str(nth(5, ent)) if (pairp(ent) and (not (nth(5, ent) is None))) else "")
                site = (
                    xa_air_opt_licm_site(xnm, valtbl, blocks)
                    if (al_equal(dty, "i64") and (al_equal(dop, "l.sext") or al_equal(dop, "l.zext")))
                    else None
                )
                sargs = (
                    xa_air_inst_args(nth(1, site))
                    if ((not (site is None)) and (not (nth(1, site) is None)))
                    else None
                )
                src_op = (nth(1, sargs) if (pairp(sargs) and al_eq(xa_air_v_op_tag(head(sargs)), sym("imm-type")) and pairp(tail(sargs))) else (head(sargs) if pairp(sargs) else None))
                sw = (0 if (src_op is None) else xa_air_opt_kb_width(xa_air_v_op_type(src_op, valtbl)))
                if ((sw > 0) and (sw <= 32)):
                    return cons(nth(1, ds), al_div(k8, 8))
                else:
                    return None
            else:
                return None

# True when `a` is defined by `(l.add x y)` where one operand equals `b` and `srng` proves both `x, y >= 0`
# with `hi(x) + hi(y) <= 2^63 - 1` (no unsigned 64-bit wrap), so `(l.ult a b)` is statically `'false`.
def xa_air_dp_ult_nonneg_add_p(a, b, srng, blocks, valtbl):
    if (not (al_eq(xa_air_v_op_tag(a), sym("var")) and al_eq(xa_air_v_op_tag(b), sym("var")))):
        return None
    else:
        site = xa_air_opt_licm_site(xa_air_v_op_arg1(a), valtbl, blocks)
        if ((site is None) or (nth(1, site) is None)):
            return None
        else:
            ins = nth(1, site)
            args = xa_air_inst_args(ins)
            if (not (al_equal(str(xa_air_inst_op(ins)), "l.add") and pairp(args) and pairp(tail(args)))):
                return None
            else:
                x = nth(0, args)
                y = nth(1, args)
                other = (y if al_equal(x, b) else (x if al_equal(y, b) else None))
                if (other is None):
                    return None
                else:
                    ro = xa_air_opt_l_dp_op_srng(other, srng)
                    rb = xa_air_opt_l_dp_op_srng(b, srng)
                    return (
                        pairp(ro) and
                        (
                            pairp(rb) and
                            (
                                al_bool((not (head(ro) is None))) and
                                (
                                    al_bool((head(ro) >= 0)) and
                                    (
                                        al_bool((not (tail(ro) is None))) and
                                        (
                                            al_bool((not (head(rb) is None))) and
                                            (
                                                al_bool((head(rb) >= 0)) and
                                                (al_bool((not (tail(rb) is None))) and al_bool(((tail(ro) + tail(rb)) <= 9223372036854775807)))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )

# Shared R2 fresh suffix allocator and memory-forwarding table helpers (placed here to keep `xa_air_fmt` < 3000 LOC).
def xa_air_r2_sfx_free_p(keys, sfx, tbl):
    if (keys is None):
        return True
    elif ((head(keys) + sfx) in tbl):
        return None
    else:
        return xa_air_r2_sfx_free_p(tail(keys), sfx, tbl)

def xa_air_r2_pick_sfx(pfx, vkeys, bkeys, vt, bi, k: int):
    sfx = (pfx + (number_to_string(k) + "_"))
    if (al_truthy(xa_air_r2_sfx_free_p(vkeys, sfx, vt)) and
        al_truthy(xa_air_r2_sfx_free_p(bkeys, sfx, bi))):
        return sfx
    else:
        return xa_air_r2_pick_sfx(pfx, vkeys, bkeys, vt, bi, al_wrap((k + 1)))

def xa_air_r2m_ty_sz(ty) -> int:
    if (pairp(ty) and
        al_equal(head(ty), sym("vec")) and
        al_equal(nth(1, ty), "f64") and
        al_equal(nth(2, ty), 2)):
        return 16
    elif (al_equal(ty, "f64") or al_equal(ty, "i64") or al_equal(ty, "val")):
        return 8
    elif (al_equal(ty, "i32") or al_equal(ty, "f32")):
        return 4
    elif al_equal(ty, "i16"):
        return 2
    elif al_equal(ty, "i8"):
        return 1
    else:
        return 0

def xa_air_r2m_ty_key(ty) -> str:
    if pairp(ty):
        return ("v:" + (str(nth(1, ty)) + (":" + number_to_string(nth(2, ty)))))
    else:
        return str(ty)

# Keep ONLY entries on the EXACT SAME base SSA name whose byte range `[ed, ed+es)` is strictly disjoint from `[d, d+sz)`.
# Every entry on any different base SSA name (may alias!) and every overlapping entry on the same base is DROPPED.
def xa_air_r2m_kill(ent_list, base, d: int, sz: int, acc):
    if (ent_list is None):
        return acc
    else:
        e = head(ent_list)
        eb = nth(0, e)
        ed = nth(2, e)
        es = nth(3, e)
        keep = (
            al_equal(eb, base) and
            (al_bool((ed >= al_wrap((d + sz)))) or al_bool((d >= al_wrap((ed + es)))))
        )
        return xa_air_r2m_kill(tail(ent_list), base, d, sz, (cons(e, acc) if al_truthy(keep) else acc))

# Transitively chase `sub-m` with cycle detection (fail-closed -> nil).
# local
def xa_air_r2m_chase(op, sm, seen, fuel: int):
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return op
    elif (fuel <= 0):
        return None
    else:
        vn = xa_air_v_op_arg1(op)
        if (vn in seen):
            return None
        else:
            nx = sm.get(vn)
            if (nx is None):
                return op
            else:
                return xa_air_r2m_chase(nx, sm, map_put(seen, vn, True), al_wrap((fuel - 1)))

def xa_air_r2m_flatten(ks, sm, lim: int, acc):
    if (ks is None):
        return acc
    else:
        v = xa_air_r2m_chase(sm.get(head(ks)), sm, map_put({}, head(ks), True), lim)
        if (v is None):
            return None
        else:
            return xa_air_r2m_flatten(tail(ks), sm, lim, map_put(acc, head(ks), v))

def xa_air_r2m_find(ent_list, base, ty, d: int):
    if (ent_list is None):
        return None
    elif (al_equal(nth(0, head(ent_list)), base) and
        al_equal(nth(1, head(ent_list)), ty) and
        al_num_eq(nth(2, head(ent_list)), d)):
        return head(ent_list)
    else:
        return xa_air_r2m_find(tail(ent_list), base, ty, d)

# True when `attrs` contains only harmless fixnum-kind hints (`k0`/`k1`) or is nil.
def xa_air_r2jt_attrs_ok_p(attrs):
    if (attrs is None):
        return True
    elif (pairp(head(attrs)) and
        (al_equal(str(head(head(attrs))), "k0") or al_equal(str(head(head(attrs))), "k1"))):
        return xa_air_r2jt_attrs_ok_p(tail(attrs))
    else:
        return None

def xa_air_r2v_def_pos(insts: list[Any], i: int, n: int, def_m, pos_m):
    if (i >= n):
        return cons(def_m, pos_m)
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and (tail(ds) is None)):
            dn = xa_air_v_dst_name(head(ds))
            return xa_air_r2v_def_pos(insts, al_wrap((i + 1)), n, map_put(def_m, dn, ins), map_put(pos_m, dn, i))
        else:
            return xa_air_r2v_def_pos(insts, al_wrap((i + 1)), n, def_m, pos_m)

def xa_air_r2v_ro_pure_p(op):
    return (
        al_equal(op, "l.fadd") or
        (
            al_equal(op, "l.fsub") or
            (
                al_equal(op, "l.fmul") or
                (
                    al_equal(op, "l.fdiv") or
                    (
                        al_equal(op, "l.fsqrt") or
                        (
                            al_equal(op, "l.ffloor") or
                            (
                                al_equal(op, "l.fceil") or
                                (
                                    al_equal(op, "l.ftrunc") or
                                    (
                                        al_equal(op, "l.add") or
                                        (
                                            al_equal(op, "l.sub") or
                                            (
                                                al_equal(op, "l.mul") or
                                                (
                                                    al_equal(op, "l.bitcast") or
                                                    (
                                                        al_equal(op, "l.val.bits") or
                                                        (
                                                            al_equal(op, "l.fix.word") or
                                                            (
                                                                al_equal(op, "h.const") or
                                                                (
                                                                    al_equal(op, "v.add") or
                                                                    (
                                                                        al_equal(op, "v.sub") or
                                                                        (
                                                                            al_equal(op, "v.mul") or
                                                                            (
                                                                                al_equal(op, "v.broadcast") or
                                                                                (al_equal(op, "v.pack") or (al_equal(op, "v.packh") or al_equal(op, "v.extract")))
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

