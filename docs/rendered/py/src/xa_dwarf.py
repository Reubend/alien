# [Alien pure view (python) | 191 fns, 0 structs | 7 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# One-byte string.
def xa_dw_u8(v):
    return bytes_byte((v & 255))

# Little-endian 16-bit string.
def xa_dw_u16(v):
    return al_sub((bytes_u32((v & 65535))), 0, 2)

# Little-endian 32-bit string.
def xa_dw_u32(v):
    return bytes_u32((v & 4294967295))

# Little-endian 64-bit string of a non-negative fixnum.
def xa_dw_u64(v):
    return bytes_u64(v)

# NUL-terminated copy of a string.
def xa_dw_cstr(s):
    return (s + bytes_byte(0))

# ULEB128 encoding of a non-negative integer.
def xa_dw_uleb(v):
    return xa_dwc_bytes(xa_dwc_uleb(v, None))

# Push the SLEB128 encoding of an integer onto a reversed byte list.
def xa_dw_sleb_rev(v, acc):
    lo = (v & 127)
    hi = (v >> 7)
    done = (
        (al_bool(al_num_eq(hi, 0)) and al_bool(al_num_eq((lo & 64), 0))) or
        (al_bool(al_num_eq(hi, -1)) and al_bool((not al_num_eq((lo & 64), 0))))
    )
    if al_truthy(done):
        return cons(lo, acc)
    else:
        return xa_dw_sleb_rev(hi, cons((lo | 128), acc))

# SLEB128 encoding of an integer.
def xa_dw_sleb(v):
    return xa_dwc_bytes(xa_dw_sleb_rev(v, None))

# Concatenate a list of strings (the empty string for an empty list).
def xa_dw_join(xs):
    if (xs is None):
        return ""
    else:
        return bytes_concat(xs)

# Zero bytes that pad `n` up to a multiple of `a`.
def xa_dw_pad(n, a):
    r = (n % a)
    if al_num_eq(r, 0):
        return ""
    else:
        return xa_dw_zeros(al_wrap((a - r)))

# String of `n` zero bytes.
def xa_dw_zeros(n):
    if (n <= 0):
        return ""
    else:
        return xa_dw_zeros_loop(n, bytes_u64(0))

# Grow a zero string geometrically until it covers `n` bytes.
def xa_dw_zeros_loop(n, z):
    if (al_len(z) >= n):
        return al_sub(z, 0, n)
    else:
        return xa_dw_zeros_loop(n, (z + z))

# True when `s` starts with `p`.
def xa_dw_prefix_p(s, p):
    return (string_eq_at(s, 0, p) if (al_len(s) >= al_len(p)) else None)

# Parse the decimal digits of `s` from `i` to the end (nil when any byte is not a digit or there are none).
def xa_dw_digits(s, i):
    n = al_len(s)
    if (i >= n):
        return None
    else:
        return xa_dw_digits_loop(s, i, n, 0)

# Accumulate decimal digits of `s[i..n)` into `acc`.
def xa_dw_digits_loop(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        d = al_wrap((al_at(s, i) - 48))
        if ((d >= 0) and (d <= 9)):
            return xa_dw_digits_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
        else:
            return None

# Skip whitespace and `;` comments from `i`.
def xa_dw_skip_ws(s, i, n):
    j = xa_std_skip_ws(s, i, n)
    if ((j < n) and al_num_eq(al_at(s, j), 59)):
        return xa_dw_skip_ws(s, xa_std_skip_comment(s, al_wrap((j + 1)), n), n)
    else:
        return j

# Index just past the terminator `term` of a string or bar symbol whose body starts at `i` (escapes skip a byte).
def xa_dw_skip_delim(s, i, n, term):
    if (i >= n):
        return n
    elif al_num_eq(al_at(s, i), 92):
        return xa_dw_skip_delim(s, al_wrap((i + 2)), n, term)
    elif al_num_eq(al_at(s, i), term):
        return al_wrap((i + 1))
    else:
        return xa_dw_skip_delim(s, al_wrap((i + 1)), n, term)

# Index just past the complete datum that starts at or after `i` (`depth` open lists so far); n at end of text.
def xa_dw_skip_datum(s, i, n, depth):
    j = xa_dw_skip_ws(s, i, n)
    if (j >= n):
        return n
    else:
        c = al_at(s, j)
        if al_num_eq(c, 40):
            return xa_dw_skip_datum(s, al_wrap((j + 1)), n, al_wrap((depth + 1)))
        elif (al_num_eq(c, 35) and (al_wrap((j + 1)) < n) and al_num_eq(al_at(s, al_wrap((j + 1))), 40)):
            return xa_dw_skip_datum(s, al_wrap((j + 2)), n, al_wrap((depth + 1)))
        elif al_num_eq(c, 41):
            if (depth <= 1):
                return al_wrap((j + 1))
            else:
                return xa_dw_skip_datum(s, al_wrap((j + 1)), n, al_wrap((depth - 1)))
        elif (al_num_eq(c, 39) or al_num_eq(c, 96)):
            return xa_dw_skip_datum(s, al_wrap((j + 1)), n, depth)
        elif al_num_eq(c, 44):
            return xa_dw_skip_datum(s, (
                al_wrap((j + 2))
                if ((al_wrap((j + 1)) < n) and al_num_eq(al_at(s, al_wrap((j + 1))), 64))
                else al_wrap((j + 1))
            ), n, depth)
        elif (al_num_eq(c, 34) or al_num_eq(c, 124)):
            e = xa_dw_skip_delim(s, al_wrap((j + 1)), n, c)
            if al_num_eq(depth, 0):
                return e
            else:
                return xa_dw_skip_datum(s, e, n, depth)
        else:
            e = xa_std_scan_atom(s, al_wrap((j + 1)), n)
            if al_num_eq(depth, 0):
                return e
            else:
                return xa_dw_skip_datum(s, e, n, depth)

# Decode the escapes of a bar-symbol body as the reader does (`xa-std-unesc`: `\n`, `\t`, `\r`, else the byte itself).
def xa_dw_unbar(s, i, n, acc):
    if (i >= n):
        return xa_dw_join(reverse(acc))
    elif (al_num_eq(al_at(s, i), 92) and (al_wrap((i + 1)) < n)):
        return xa_dw_unbar(s, al_wrap((i + 2)), n, cons(xa_std_unesc(al_sub(s, al_wrap((i + 1)), al_wrap((i + 2)))), acc))
    else:
        return xa_dw_unbar(s, al_wrap((i + 1)), n, cons(al_sub(s, i, al_wrap((i + 1))), acc))

# The symbol token at or after `i` as `(downcased-text . end)`, or nil when the next datum is not a symbol.
def xa_dw_read_sym(s, i, n):
    j = xa_dw_skip_ws(s, i, n)
    if (j >= n):
        return None
    elif al_num_eq(al_at(s, j), 124):
        e = xa_dw_skip_delim(s, al_wrap((j + 1)), n, 124)
        return cons(string_downcase(xa_dw_unbar(s, al_wrap((j + 1)), al_wrap((e - 1)), None)), e)
    elif al_truthy(xa_std_is_delim(al_at(s, j))):
        return None
    else:
        e = xa_std_scan_atom(s, al_wrap((j + 1)), n)
        return cons(string_downcase(al_sub(s, j, e)), e)

# The name of a definition whose header follows `i`: a plain symbol, or the first symbol of a generic header list.
def xa_dw_read_def_name(s, i, n):
    j = xa_dw_skip_ws(s, i, n)
    if ((j < n) and al_num_eq(al_at(s, j), 40)):
        r = xa_dw_read_sym(s, al_wrap((j + 1)), n)
        if (r is None):
            return None
        else:
            return head(r)
    else:
        r = xa_dw_read_sym(s, j, n)
        if (r is None):
            return None
        else:
            return head(r)

# True for a head that defines one compiled function named by the form's second element.
def xa_dw_def_head_p(hd):
    return (
        al_equal(hd, "def") or
        (al_equal(hd, "def-") or (al_equal(hd, "defun") or al_equal(hd, "defun-local")))
    )

# True for a head that declares rather than runs code (it does not start the top-level init code).
def xa_dw_decl_head_p(hd):
    return al_or(
        xa_dw_def_head_p(hd),
        lambda: (
            al_equal(hd, "defmacro") or
            (
                al_equal(hd, "struct") or
                (
                    al_equal(hd, "defstruct") or
                    (
                        al_equal(hd, "data") or
                        (
                            al_equal(hd, "type") or
                            (
                                al_equal(hd, "module") or
                                (
                                    al_equal(hd, "import") or
                                    (
                                        al_equal(hd, "export") or
                                        (
                                            al_equal(hd, "trait") or
                                            (
                                                al_equal(hd, "impl") or
                                                (
                                                    al_equal(hd, "newtype") or
                                                    (al_equal(hd, "declare") or (al_equal(hd, "extern") or al_equal(hd, "ffi-extern")))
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

# Generated function names of a struct with fields `fields`: constructor, predicate, accessors and updaters.
def xa_dw_struct_names(nm, fields, acc):
    if (fields is None):
        return cons(("make-" + nm), cons((nm + "-p"), acc))
    else:
        f = head(fields)
        return xa_dw_struct_names(nm, tail(fields), cons((nm + ("-with-" + f)), cons((nm + ("-" + f)), acc)))

# Field names of the struct field specs from `i` up to the form's closing parenthesis.
def xa_dw_struct_fields(s, i, n, acc):
    j = xa_dw_skip_ws(s, i, n)
    if ((j >= n) or al_num_eq(al_at(s, j), 41)):
        return reverse(acc)
    elif al_num_eq(al_at(s, j), 40):
        r = xa_dw_read_sym(s, al_wrap((j + 1)), n)
        return xa_dw_struct_fields(s, xa_dw_skip_datum(s, j, n, 0), n, (acc if (r is None) else cons(head(r), acc)))
    else:
        r = xa_dw_read_sym(s, j, n)
        return xa_dw_struct_fields(s, xa_dw_skip_datum(s, j, n, 0), n, (acc if (r is None) else cons(head(r), acc)))

# Record `(name . off)` for every name in `names`, each qualified by `pfx`.
def xa_dw_add_names(names, pfx, off, acc):
    if (names is None):
        return acc
    else:
        return xa_dw_add_names(tail(names), pfx, off, cons(cons((pfx + head(names)), off), acc))

# Entries of one list form starting at `j` whose head symbol `hd` ends at `he`: a definition's name, a struct's
# generated names, or nothing.
def xa_dw_form_entries(s, n, j, hd, he, pfx, acc):
    if al_truthy(xa_dw_def_head_p(hd)):
        nm = xa_dw_read_def_name(s, he, n)
        if (nm is None):
            return acc
        else:
            return cons(cons((pfx + nm), j), acc)
    elif (al_equal(hd, "struct") or al_equal(hd, "defstruct")):
        k = xa_dw_skip_ws(s, he, n)
        nm = xa_dw_read_def_name(s, he, n)
        after = xa_dw_skip_datum(s, k, n, 0)
        if (nm is None):
            return acc
        else:
            return xa_dw_add_names(xa_dw_struct_names(nm, xa_dw_struct_fields(s, after, n, None), None), pfx, j, acc)
    elif al_equal(hd, "data"):
        k = xa_dw_skip_ws(s, he, n)
        nm = xa_dw_read_def_name(s, he, n)
        if (nm is None):
            return acc
        else:
            return xa_dw_add_names(cons((nm + "-p"), xa_dw_data_names(s, xa_dw_skip_datum(s, k, n, 0), n, None)), pfx, j, acc)
    elif al_equal(hd, "impl"):
        return xa_dw_impl_entries(s, n, he, acc)
    else:
        return acc

# Generated function names of the variants of a `data` form from `i` to its closing parenthesis: each variant's
# constructor and `-p` predicate, and a `<variant>-<field>` accessor per field.
def xa_dw_data_names(s, i, n, acc):
    j = xa_dw_skip_ws(s, i, n)
    if ((j >= n) or al_num_eq(al_at(s, j), 41)):
        return acc
    elif al_num_eq(al_at(s, j), 40):
        r = xa_dw_read_sym(s, al_wrap((j + 1)), n)
        return xa_dw_data_names(s, xa_dw_skip_datum(s, j, n, 0), n, (
            acc
            if (r is None)
            else xa_dw_variant_names(head(r), xa_dw_struct_fields(s, tail(r), n, None), cons(head(r), cons((head(r) + "-p"), acc)))
        ))
    else:
        r = xa_dw_read_sym(s, j, n)
        return xa_dw_data_names(s, xa_dw_skip_datum(s, j, n, 0), n, (acc if (r is None) else cons(head(r), cons((head(r) + "-p"), acc))))

# Accessor names `<variant>-<field>` of a variant's fields.
def xa_dw_variant_names(v, fields, acc):
    if (fields is None):
        return acc
    else:
        return xa_dw_variant_names(v, tail(fields), cons((v + ("-" + head(fields))), acc))

# Entries of an `(impl (Trait type) (def method ...) ...)` form whose header follows `he`: each method's
# `__xat_impl_<trait>_<type>_<method>` helper (named by the compiler's own `xa-tr-impl-name`) at its `def`. A
# structured target type, or any other shape, adds nothing (the unnamed-function fallback lines those helpers).
def xa_dw_impl_entries(s, n, he, acc):
    k = xa_dw_skip_ws(s, he, n)
    if (not ((k < n) and al_num_eq(al_at(s, k), 40))):
        return acc
    else:
        tr = xa_dw_read_sym(s, al_wrap((k + 1)), n)
        ty = (None if (tr is None) else xa_dw_read_sym(s, tail(tr), n))
        if ((tr is None) or (ty is None)):
            return acc
        else:
            return xa_dw_impl_methods(s, xa_dw_skip_datum(s, k, n, 0), n, head(tr), head(ty), acc)

# Method entries of an impl body from `i` to its closing parenthesis.
def xa_dw_impl_methods(s, i, n, tr, ty, acc):
    j = xa_dw_skip_ws(s, i, n)
    if ((j >= n) or al_num_eq(al_at(s, j), 41)):
        return acc
    elif al_num_eq(al_at(s, j), 40):
        h = xa_dw_read_sym(s, al_wrap((j + 1)), n)
        nm = (
            xa_dw_read_def_name(s, tail(h), n)
            if (al_truthy(h) and al_truthy(xa_dw_def_head_p(head(h))))
            else None
        )
        return xa_dw_impl_methods(s, xa_dw_skip_datum(s, j, n, 0), n, tr, ty, (acc if (nm is None) else cons(cons(xa_tr_impl_name(tr, ty, nm), j), acc)))
    else:
        return xa_dw_impl_methods(s, xa_dw_skip_datum(s, j, n, 0), n, tr, ty, acc)

# Scan the body forms of `(module m ...)` from `i` to its closing parenthesis, qualifying names with `pfx`.
def xa_dw_scan_module(s, i, n, pfx, acc):
    j = xa_dw_skip_ws(s, i, n)
    if ((j >= n) or al_num_eq(al_at(s, j), 41)):
        return acc
    elif al_num_eq(al_at(s, j), 40):
        h = xa_dw_read_sym(s, al_wrap((j + 1)), n)
        return xa_dw_scan_module(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, (acc if (h is None) else xa_dw_form_entries(s, n, j, head(h), tail(h), pfx, acc)))
    else:
        return xa_dw_scan_module(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, acc)

# Scan the top-level data from `i`: returns `#(entries first-init-offset forms)`, entries being reversed
# `(name . offset)` pairs, first-init-offset the first top-level datum that is not a declaration (or -1), and
# forms every top-level datum as reversed `(offset . declaration-p)` pairs.
def xa_dw_scan_top(s, i, n, acc, init, forms):
    j = xa_dw_skip_ws(s, i, n)
    if (j >= n):
        return [acc, init, forms]
    else:
        e = xa_dw_skip_datum(s, j, n, 0)
        h = (xa_dw_read_sym(s, al_wrap((j + 1)), n) if al_num_eq(al_at(s, j), 40) else None)
        hd = ("" if (h is None) else head(h))
        decl = xa_dw_decl_head_p(hd)
        init2 = (j if ((init < 0) and (not al_truthy(decl))) else init)
        forms2 = cons(cons(j, decl), forms)
        if al_equal(hd, "module"):
            m = xa_dw_read_sym(s, tail(h), n)
            return xa_dw_scan_top(s, e, n, (acc if (m is None) else xa_dw_scan_module(s, tail(m), n, (head(m) + "/"), acc)), init2, forms2)
        elif (h is None):
            return xa_dw_scan_top(s, e, n, acc, init2, forms2)
        else:
            return xa_dw_scan_top(s, e, n, xa_dw_form_entries(s, n, j, hd, tail(h), "", acc), init2, forms2)

# One-based line of each ascending byte offset in `offs` (a single forward pass over the newlines of `s`).
def xa_dw_offs_lines(s, offs, pos, line, acc):
    if (offs is None):
        return reverse(acc)
    else:
        nl = string_find(s, "\n", pos)
        if ((nl >= 0) and (nl < head(offs))):
            return xa_dw_offs_lines(s, offs, al_wrap((nl + 1)), al_wrap((line + 1)), acc)
        else:
            return xa_dw_offs_lines(s, tail(offs), pos, line, cons(line, acc))

# Add each name of `names` with the matching line of `lines` to the name -> `(file . line)` map `m`. The last
# definition of a name wins, as in the compiler, which keeps the later of two same-named definitions.
def xa_dw_lines_map(names, lines, file, m):
    if (names is None):
        return m
    else:
        return xa_dw_lines_map(tail(names), tail(lines), file, map_put(m, head(names), cons(file, head(lines))))

# Scan source text `s` of file index `file` into the name -> `(file . line)` map `m`; returns
# `#(m init-line forms)` where init-line is the line of the first top-level code form (or -1) and forms lists every
# top-level form as ascending `(line . declaration-p)` pairs.
def xa_dw_scan_source(s, file, m):
    n = al_len(s)
    start = (xa_std_tok_comment(s, 2, n) if ((n >= 2) and al_truthy(string_eq_at(s, 0, "#!"))) else 0)
    r = xa_dw_scan_top(s, start, n, None, -1, None)
    ents = reverse(al_at(r, 0))
    fofs = reverse(al_at(r, 2))
    offs = append(xa_dw_ents_offs(ents, None), xa_dw_forms_offs(fofs, None))
    sorted = xa_dwc_dedup(xa_dwc_isort(offs), -1, None)
    lm = xa_dw_off_line_map(sorted, xa_dw_offs_lines(s, sorted, 0, 1, None), {})
    return [
        xa_dw_lines_map(xa_dw_ents_names(ents, None), xa_dw_ents_lines(ents, lm, None), file, m),
        (-1 if (al_at(r, 1) < 0) else lm.get(al_at(r, 1))),
        xa_dw_forms_lines(fofs, lm, None)
    ]

# Offsets of `(offset . declaration-p)` forms, in order.
def xa_dw_forms_offs(fofs, acc):
    if (fofs is None):
        return reverse(acc)
    else:
        return xa_dw_forms_offs(tail(fofs), cons(head(head(fofs)), acc))

# `(line . declaration-p)` of each `(offset . declaration-p)` form, in order.
def xa_dw_forms_lines(fofs, lm, acc):
    if (fofs is None):
        return reverse(acc)
    else:
        return xa_dw_forms_lines(tail(fofs), lm, cons(cons(lm.get(head(head(fofs))), tail(head(fofs))), acc))

# Offsets of scanner entries, in order.
def xa_dw_ents_offs(ents, acc):
    if (ents is None):
        return reverse(acc)
    else:
        return xa_dw_ents_offs(tail(ents), cons(tail(head(ents)), acc))

# Names of scanner entries, in order.
def xa_dw_ents_names(ents, acc):
    if (ents is None):
        return reverse(acc)
    else:
        return xa_dw_ents_names(tail(ents), cons(head(head(ents)), acc))

# Lines of scanner entries, in order, through an offset -> line map.
def xa_dw_ents_lines(ents, lm, acc):
    if (ents is None):
        return reverse(acc)
    else:
        return xa_dw_ents_lines(tail(ents), lm, cons(lm.get(tail(head(ents))), acc))

# Map each offset to its line.
def xa_dw_off_line_map(offs, lines, m):
    if (offs is None):
        return m
    else:
        return xa_dw_off_line_map(tail(offs), tail(lines), map_put(m, head(offs), head(lines)))

# True for a code label that starts a function (not a local block, jump-table landing or `-g` statement label).
def xa_dw_fn_label_p(lbl):
    return (
        stringp(lbl) and
        (
            al_bool((al_len(lbl) > 0)) and
            (
                al_bool((not al_num_eq(al_at(lbl, 0), 46))) and
                (
                    al_bool((not al_truthy(xa_dw_prefix_p(lbl, "xjta_")))) and
                    (
                        al_bool((not al_truthy(xa_dw_prefix_p(lbl, "xjtb_")))) and
                        (
                            al_bool((not al_truthy(xa_dw_prefix_p(lbl, "xjtd_")))) and
                            al_bool((not al_truthy(xa_dw_prefix_p(lbl, "xdbg_"))))
                        )
                    )
                )
            )
        )
    )

# Address of a label-table value: a number (x86-64) or `(address . code-p)` (AArch64).
def xa_dw_lbl_addr(v):
    if pairp(v):
        return head(v)
    else:
        return v

# Group the function labels of `lbls` whose address lies in `[lo, hi)` into an address -> labels map.
def xa_dw_code_labels(lbls, tbl, lo, hi, m):
    if (lbls is None):
        return m
    else:
        l = head(lbls)
        a = (xa_dw_lbl_addr(tbl.get(l)) if stringp(l) else None)
        if (numberp(a) and (a >= lo) and (a < hi) and al_truthy(xa_dw_fn_label_p(l))):
            return xa_dw_code_labels(tail(lbls), tbl, lo, hi, map_put(m, a, cons(l, m.get(a))))
        else:
            return xa_dw_code_labels(tail(lbls), tbl, lo, hi, m)

# fid -> name map inverting the module function table `funs` (name -> (fid arity ...)).
def xa_dw_fid_names(names, funs, m):
    if (names is None):
        return m
    else:
        rec = xa_sb_get_val(head(names), funs)
        return xa_dw_fid_names(tail(names), funs, (map_put(m, head(rec), head(names)) if (pairp(rec) and numberp(head(rec))) else m))

# `(chunk-prefix . rest)` of a lifted-lambda label: the parallel lowering workers of programs with 64 or more
# definitions prefix their lambda labels with `_c<k>_` (each numbering its lambdas from 0), else the prefix is "".
def xa_dw_chunk_split(l):
    if (al_truthy(xa_dw_prefix_p(l, "_c")) and (al_len(l) > 3)):
        us = string_find(l, "_", 2)
        if ((us > 2) and (not (xa_dw_digits(al_sub(l, 0, us), 2) is None))):
            return cons(al_sub(l, 0, al_wrap((us + 1))), al_sub(l, al_wrap((us + 1)), al_len(l)))
        else:
            return cons("", l)
    else:
        return cons("", l)

# Lambda key (chunk prefix and index) -> owner fid map (-1 for a top-level lambda) from the `xclo_lam_f<fid>_<idx>` /
# `xclo_lam_t_<idx>` closure labels of the label table, chunk-prefixed or not.
def xa_dw_lam_owners(lbls, m):
    if (lbls is None):
        return m
    else:
        l = head(lbls)
        cs = (xa_dw_chunk_split(l) if stringp(l) else cons("", ""))
        r = tail(cs)
        if al_truthy(xa_dw_prefix_p(r, "xclo_lam_t_")):
            idx = xa_dw_digits(r, 11)
            return xa_dw_lam_owners(tail(lbls), (m if (idx is None) else map_put(m, xa_dw_lam_key(head(cs), idx), -1)))
        elif al_truthy(xa_dw_prefix_p(r, "xclo_lam_f")):
            us = string_find(r, "_", 10)
            fid = (None if (us < 0) else xa_dw_digits(al_sub(r, 0, us), 10))
            idx = (None if (us < 0) else xa_dw_digits(r, al_wrap((us + 1))))
            return xa_dw_lam_owners(tail(lbls), (m if ((fid is None) or (idx is None)) else map_put(m, xa_dw_lam_key(head(cs), idx), fid)))
        else:
            return xa_dw_lam_owners(tail(lbls), m)

# Key of lambda `idx` of the lowering chunk with label prefix `pfx`.
def xa_dw_lam_key(pfx, idx):
    return (pfx + number_to_string(idx))

# Source name of a user-code label (`xfn_<fid>`, `[_c<k>_]xfn_lam_<idx>`, the top-level init, `xfn:<name>`), or nil
# for any other label. Lifted lambdas are named `<owner>.lambda<idx>`, like a compiler-generated part of their owner.
def xa_dw_user_name(lbl, fidn, lamo):
    if al_equal(lbl, "xfn___air_top_init"):
        return "__air_top_init"
    elif al_truthy(xa_dw_prefix_p(tail(xa_dw_chunk_split(lbl)), "xfn_lam_")):
        cs = xa_dw_chunk_split(lbl)
        idx = xa_dw_digits(tail(cs), 8)
        ofid = (None if (idx is None) else lamo.get(xa_dw_lam_key(head(cs), idx)))
        owner = (None if (ofid is None) else ("toplevel" if (ofid < 0) else fidn.get(ofid)))
        if (idx is None):
            return None
        else:
            return (("lambda" if (owner is None) else owner) + (".lambda" + number_to_string(idx)))
    elif al_truthy(xa_dw_prefix_p(lbl, "xfn_")):
        fid = xa_dw_digits(lbl, 4)
        if (fid is None):
            return None
        else:
            return fidn.get(fid)
    elif al_truthy(xa_dw_prefix_p(lbl, "xfn:")):
        return al_sub(lbl, 4, al_len(lbl))
    else:
        return None

# `name` without the `.lambda<digits>` suffix `xa-dw-user-name` gives a lifted lambda: only the last `.lambda` (index
# `best` once the scan from `i` ends, -1 when none) is cut, and only when digits alone follow it.
def xa_dw_strip_lam(name, i, best):
    d = string_find(name, ".lambda", i)
    if (d < 0):
        if ((best > 0) and al_truthy(xa_dw_digits(name, al_wrap((best + 7))))):
            return al_sub(name, 0, best)
        else:
            return name
    else:
        return xa_dw_strip_lam(name, al_wrap((d + 1)), d)

# Strip IPA fixnum/PTW twin suffixes (`__fx`, `__fx_<digits>`, `__pwf`) from `name`, leaving other names unchanged.
def xa_dw_strip_twin(name):
    n = al_len(name)
    fx = string_find(name, "__fx", 0)
    if ((fx > 0) and
        (al_num_eq(al_wrap((fx + 4)), n) or
            ((al_wrap((fx + 5)) < n) and
                al_num_eq(al_at(name, al_wrap((fx + 4))), 95) and
                al_truthy(xa_dw_digits(name, al_wrap((fx + 5))))))):
        return al_sub(name, 0, fx)
    elif ((n > 5) and al_truthy(string_eq_at(name, al_wrap((n - 5)), "__pwf"))):
        return al_sub(name, 0, al_wrap((n - 5)))
    else:
        return name

# Source owner of a user name for line lookup: a lifted lambda's owner (`xa-dw-strip-lam`), then for a trait
# specialization (`<fn>__xat_<type>`, `<fn>__xat__chk`) or IPA twin (`__fx`, `__pwf`) its base function.
def xa_dw_line_key(name):
    base = xa_dw_strip_twin(xa_dw_strip_lam(name, 0, -1))
    x = string_find(base, "__xat_", 0)
    if (x > 0):
        return al_sub(base, 0, x)
    else:
        return base

# CFI seed kind of a function whose labels are `lbls`: 2 for the process entry `_start` and the `--acr` green-stack
# entry trampolines (no return address), 1 for the trampoline continuation labels entered inside an established rbp
# frame, else 0.
def xa_dw_seed_kind(lbls):
    if (lbls is None):
        return 0
    elif (al_equal(head(lbls), "_start") or
        al_equal(head(lbls), "rt_acr_ctx_trampoline") or
        al_equal(head(lbls), "rt_acr_a64_ctx_trampoline")):
        return 2
    elif (al_equal(head(lbls), "rt_tail_guard_ret") or al_equal(head(lbls), "rt_try_catch")):
        return 1
    else:
        return xa_dw_seed_kind(tail(lbls))

# Preferred display label among aliases: a user-code label first, else the shortest (then alphabetically first).
def xa_dw_primary_label(lbls, best):
    if (lbls is None):
        return best
    elif (best is None):
        return xa_dw_primary_label(tail(lbls), head(lbls))
    elif (al_truthy(xa_dw_prefix_p(head(lbls), "xfn")) and (not al_truthy(xa_dw_prefix_p(best, "xfn")))):
        return xa_dw_primary_label(tail(lbls), head(lbls))
    elif (al_truthy(xa_dw_prefix_p(best, "xfn")) and (not al_truthy(xa_dw_prefix_p(head(lbls), "xfn")))):
        return xa_dw_primary_label(tail(lbls), best)
    elif (al_len(head(lbls)) < al_len(best)):
        return xa_dw_primary_label(tail(lbls), head(lbls))
    elif (al_num_eq(al_len(head(lbls)), al_len(best)) and
        al_truthy(xa_dw_str_less_p(head(lbls), best, 0))):
        return xa_dw_primary_label(tail(lbls), head(lbls))
    else:
        return xa_dw_primary_label(tail(lbls), best)

# Byte-wise lexicographic order of two strings of equal length from index `i`.
def xa_dw_str_less_p(a, b, i):
    if (i >= al_len(a)):
        return None
    elif (al_at(a, i) < al_at(b, i)):
        return True
    elif (al_at(a, i) > al_at(b, i)):
        return None
    else:
        return xa_dw_str_less_p(a, b, al_wrap((i + 1)))

# First `(file . line)` of the runtime map `m` for any of the labels `lbls`, else `(pseudo . 1)`.
def xa_dw_rt_line(lbls, m, pseudo):
    if (lbls is None):
        return cons(pseudo, 1)
    elif (head(lbls) in m):
        return m.get(head(lbls))
    else:
        return xa_dw_rt_line(tail(lbls), m, pseudo)

# Build the function records from ascending start addresses `starts` (the last ends at `hi`). `ctx` is
# `#(addr->labels fid->name lambda->owner name->(file . line) init-line rt-name->(file . line) rt-pseudo-file)`;
# user records take file indices of the program's sources, runtime records those of the runtime CU.
def xa_dw_fn_records(starts, hi, ctx, acc):
    if (starts is None):
        return reverse(acc)
    else:
        a = head(starts)
        end = (hi if (tail(starts) is None) else head(tail(starts)))
        lbls = (al_at(ctx, 0)).get(a)
        prim = xa_dw_primary_label(lbls, None)
        uname = xa_dw_user_name(prim, al_at(ctx, 1), al_at(ctx, 2))
        top_p = al_equal(prim, "xfn___air_top_init")
        kf = (cons(None, xa_dw_rt_line(lbls, al_at(ctx, 5), al_at(ctx, 6))) if (uname is None) else (cons(True, (None if (al_at(ctx, 4) < 0) else cons(1, al_at(ctx, 4)))) if al_truthy(top_p) else xa_dw_user_fl(uname, ctx)))
        fl = tail(kf)
        return xa_dw_fn_records(tail(starts), hi, ctx, cons(
            [
                a,
                end,
                (prim if (uname is None) else uname),
                head(kf),
                (0 if (fl is None) else head(fl)),
                (0 if (fl is None) else tail(fl)),
                xa_dw_seed_kind(lbls),
                lbls
            ],
            acc
        ))

# `(kind . (file . line))` of the user-code function `uname`: its definition in the program sources (kind t), else
# its embedded standard library definition (`pvec-push`, `get-or`, `xa-std-*`, ...) in the runtime sources (kind
# `rt`: the runtime CU lines it, still under its source name), else kind t without a line for `xa-dw-fill-lines`.
# The exact name goes first, so a real function named like a lifted lambda (`f.lambda0`) keeps its own definition.
def xa_dw_user_fl(uname, ctx):
    key = xa_dw_line_key(uname)
    ufl = xa_dw_get2(al_at(ctx, 3), uname, key)
    sfl = (xa_dw_get2(al_at(ctx, 5), uname, key) if (ufl is None) else None)
    if (sfl is None):
        return cons(True, ufl)
    else:
        return cons(sym("rt"), sfl)

# Value of key `a` in map `m`, else of key `b` (nil when neither is present).
def xa_dw_get2(m, a, b):
    v = m.get(a)
    if (v is None):
        return m.get(b)
    else:
        return v

# Function id of a record's `xfn_<fid>` label, or -1.
def xa_dw_rec_fid(lbls):
    if (lbls is None):
        return -1
    elif (al_truthy(xa_dw_prefix_p(head(lbls), "xfn_")) and al_truthy(xa_dw_digits(head(lbls), 4))):
        return xa_dw_digits(head(lbls), 4)
    else:
        return xa_dw_rec_fid(tail(lbls))

# fid -> `(file . line)` of the user records with a line.
def xa_dw_known_fids(fs, m):
    if (fs is None):
        return m
    else:
        f = head(fs)
        fid = xa_dw_rec_fid(al_at(f, 7))
        return xa_dw_known_fids(tail(fs), (
            map_put(m, fid, cons(al_at(f, 4), al_at(f, 5)))
            if (al_eq(al_at(f, 3), True) and (al_at(f, 5) > 0) and (fid >= 0))
            else m
        ))

# Largest key of ascending `ks` below `u` (-1 when none).
def xa_dw_below(ks, u, best):
    if ((ks is None) or (head(ks) >= u)):
        return best
    else:
        return xa_dw_below(tail(ks), u, head(ks))

# Smallest key of ascending `ks` above `u` (-1 when none).
def xa_dw_above(ks, u):
    if (ks is None):
        return -1
    elif (head(ks) > u):
        return head(ks)
    else:
        return xa_dw_above(tail(ks), u)

# Line of the first non-declaration form strictly between lines `lo` and `hi`, or 0.
def xa_dw_form_between(forms, lo, hi):
    if (forms is None):
        return 0
    elif ((head(head(forms)) > lo) and (head(head(forms)) < hi) and (not al_truthy(tail(head(forms))))):
        return head(head(forms))
    else:
        return xa_dw_form_between(tail(forms), lo, hi)

# `(file . line)` for the unnamed user function with id `u`, from the known fid map `km`, its ascending keys `ks`
# and the file -> forms map `fm`; 1073741823 (past any source line) stands for "no upper neighbor in this file".
def xa_dw_fallback_line(u, km, ks, fm):
    lo = xa_dw_below(ks, u, -1)
    hi = xa_dw_above(ks, u)
    lof = (None if (lo < 0) else km.get(lo))
    hif = (None if (hi < 0) else km.get(hi))
    file = (head(lof) if al_truthy(lof) else (head(hif) if al_truthy(hif) else 1))
    lol = (tail(lof) if (al_truthy(lof) and al_num_eq(head(lof), file)) else 0)
    hil = (tail(hif) if (al_truthy(hif) and al_num_eq(head(hif), file)) else 1073741823)
    between = xa_dw_form_between(fm.get(file), lol, hil)
    return cons(
        file,
        (between if (between > 0) else (lol if (lol > 0) else (hil if (hil < 1073741823) else (lambda fs: (1 if (fs is None) else head(head(fs))))(fm.get(file)))))
    )

# Copy of record `f` with file and line.
def xa_dw_with_line(f, fl):
    return [al_at(f, 0), al_at(f, 1), al_at(f, 2), al_at(f, 3), head(fl), tail(fl), al_at(f, 6), al_at(f, 7)]

# Fill the lines of unnamed user records with an id (first pass) or a lambda owner (second pass, `nm` maps
# names to `(file . line)`).
def xa_dw_fill_pass(fs, km, ks, fm, nm, acc):
    if (fs is None):
        return reverse(acc)
    else:
        f = head(fs)
        fid = xa_dw_rec_fid(al_at(f, 7))
        owner = (None if (nm is None) else nm.get(xa_dw_line_key(al_at(f, 2))))
        return xa_dw_fill_pass(tail(fs), km, ks, fm, nm, cons(
            (f if ((not al_truthy(al_at(f, 3))) or (al_at(f, 5) > 0)) else (xa_dw_with_line(f, xa_dw_fallback_line(fid, km, ks, fm)) if ((nm is None) and (fid >= 0)) else (f if (nm is None) else (xa_dw_with_line(f, owner) if al_truthy(owner) else xa_dw_with_line(f, cons(1, (lambda fs1: (1 if (fs1 is None) else head(head(fs1))))(fm.get(1)))))))),
            acc
        ))

# name -> `(file . line)` of the lined user records.
def xa_dw_name_lines(fs, m):
    if (fs is None):
        return m
    else:
        return xa_dw_name_lines(tail(fs), (
            map_put(m, al_at(head(fs), 2), cons(al_at(head(fs), 4), al_at(head(fs), 5)))
            if (al_eq(al_at(head(fs), 3), True) and (al_at(head(fs), 5) > 0))
            else m
        ))

# Records with a line for every user function (see the section comment).
def xa_dw_fill_lines(fs, fm):
    km = xa_dw_known_fids(fs, {})
    ks = xa_dwc_isort(map_keys(km))
    p1 = xa_dw_fill_pass(fs, km, ks, fm, None, None)
    return xa_dw_fill_pass(p1, km, ks, fm, xa_dw_name_lines(p1, {}), None)

# Scan every readable program source of `paths` (file indices from 1) into one name -> `(file . line)` map;
# returns `#(map init-line forms)` with the init line of the first (main) source and a file -> forms map. The
# main source is scanned last, so its definitions win over same-named ones of the files it imports.
# !caps: (!fs-ro !try)
def xa_dw_scan_sources(paths):
    r = xa_dw_scan_files(tail(paths), 2, {}, -1, {})
    m = xa_dw_scan_files((None if (paths is None) else [head(paths)]), 1, al_at(r, 0), -1, al_at(r, 2))
    return m

# Scan `paths` with file indices from `file` into the map `m` and the file -> forms map `fm`; `init` is the init
# line found for file 1. Returns `#(map init-line forms)`.
# !caps: (!fs-ro !try)
def xa_dw_scan_files(paths, file, m, init, fm):
    if (paths is None):
        return [m, init, fm]
    else:
        r = xa_try((lambda : read_file(head(paths))))
        txt = (al_at(r, 1) if (al_eq(al_at(r, 0), sym("ok")) and stringp(al_at(r, 1))) else None)
        sr = (None if (txt is None) else xa_dw_scan_source(txt, file, m))
        return xa_dw_scan_files(tail(paths), al_wrap((file + 1)), (m if (sr is None) else al_at(sr, 0)), (al_at(sr, 1) if (al_truthy(sr) and al_num_eq(file, 1)) else init), (fm if (sr is None) else map_put(fm, file, al_at(sr, 2))))

# Earliest of two `string-find` results (-1 = absent).
def xa_dw_min_pos(a, b):
    if (a < 0):
        return b
    elif (b < 0):
        return a
    elif (a < b):
        return a
    else:
        return b

# Record every runtime definition site of runtime source `s` from byte `i` as `(name . offset)` entries: Alien-S
# v2 routines (`routine "NAME"`, built literally or with `(list 'routine "NAME" ...)`), target-matching ASM labels
# (`(label "NAME"` on x86-64; indented `(list 'lbl "NAME"` and `(cons '(lbl "NAME"` on AArch64), Typed Alien-S
# definitions (`(def rt_NAME`) and embedded standard library functions (`(defun NAME` / `(defun-local NAME`).
def xa_dw_rt_entries(s, i, n, a64, acc):
    r = string_find(s, "routine \"", i)
    l = (-1 if al_truthy(a64) else string_find(s, "(label \"", i))
    a = (string_find(s, "\n    (list 'lbl \"", i) if al_truthy(a64) else -1)
    c = (string_find(s, "(cons '(lbl \"", i) if al_truthy(a64) else -1)
    d = string_find(s, "(def rt_", i)
    u = string_find(s, "(defun ", i)
    k = string_find(s, "(defun-local ", i)
    j = xa_dw_min_pos(xa_dw_min_pos(xa_dw_min_pos(r, l), xa_dw_min_pos(a, c)), xa_dw_min_pos(d, xa_dw_min_pos(u, k)))
    if (j < 0):
        return reverse(acc)
    elif (al_num_eq(j, d) or al_num_eq(j, u) or al_num_eq(j, k)):
        b = al_wrap((j + (5 if al_num_eq(j, d) else (7 if al_num_eq(j, u) else 13))))
        e = (xa_std_scan_atom(s, al_wrap((b + 1)), n) if (b < n) else b)
        return xa_dw_rt_entries(s, e, n, a64, (
            acc
            if ((b >= n) or al_truthy(xa_std_is_delim(al_at(s, b))))
            else cons(cons(al_sub(s, b, e), j), acc)
        ))
    else:
        q = al_wrap((string_find(s, "\"", j) + 1))
        e = string_find(s, "\"", q)
        off = (al_wrap((j + 1)) if al_num_eq(j, a) else j)
        if (e < 0):
            return reverse(acc)
        else:
            return xa_dw_rt_entries(s, al_wrap((e + 1)), n, a64, cons(cons(al_sub(s, q, e), off), acc))

# Scan runtime source `s` of file index `file` into the name -> `(file . line)` map `m` for target `a64`
# (a later definition of a name replaces an earlier one, as `xa-dw-lines-map` adds them).
def xa_dw_scan_rt_source(s, file, m, a64):
    ents = xa_dw_rt_entries(s, 0, al_len(s), a64, None)
    offs = xa_dw_ents_offs(ents, None)
    lm = xa_dw_off_line_map(offs, xa_dw_offs_lines(s, offs, 0, 1, None), {})
    return xa_dw_lines_map(xa_dw_ents_names(ents, None), xa_dw_ents_lines(ents, lm, None), file, m)

# Scan every readable runtime source of `paths` (file indices from 1) into one name -> `(file . line)` map for `a64`.
# !caps: (!fs-ro !try)
def xa_dw_scan_rt_sources(paths, file, m, a64):
    if (paths is None):
        return m
    else:
        r = xa_try((lambda : read_file(head(paths))))
        txt = (al_at(r, 1) if (al_eq(al_at(r, 0), sym("ok")) and stringp(al_at(r, 1))) else None)
        return xa_dw_scan_rt_sources(tail(paths), al_wrap((file + 1)), (m if (txt is None) else xa_dw_scan_rt_source(txt, file, m, a64)), a64)

# Lexically normalized form of absolute path `p` (other paths unchanged): empty and `.` segments dropped, each `..`
# removing the segment before it (never above the root), no trailing slash ("/" for the root itself).
def xa_dw_norm_path(p):
    if (not (stringp(p) and (al_len(p) > 0) and al_num_eq(al_at(p, 0), 47))):
        return p
    else:
        segs = xa_dw_norm_segs(p, 1, al_len(p), None)
        if (segs is None):
            return "/"
        else:
            return xa_dw_join(xa_dw_norm_join(reverse(segs), None))

# Push the segments of `p[i..n)` onto the reversed stack `acc`, applying the `.`, empty and `..` rules.
def xa_dw_norm_segs(p, i, n, acc):
    if (i >= n):
        return acc
    else:
        j = string_find(p, "/", i)
        e = (n if (j < 0) else j)
        seg = al_sub(p, i, e)
        return xa_dw_norm_segs(p, al_wrap((e + 1)), n, (acc if (al_num_eq(al_len(seg), 0) or al_equal(seg, ".")) else ((acc if (acc is None) else tail(acc)) if al_equal(seg, "..") else cons(seg, acc))))

# `("/" a "/" b ...)` from the segments `(a b ...)`.
def xa_dw_norm_join(segs, acc):
    if (segs is None):
        return reverse(acc)
    else:
        return xa_dw_norm_join(tail(segs), cons(head(segs), cons("/", acc)))

# `xa-dw-norm-path` over a list of paths.
def xa_dw_norm_all(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_dw_norm_all(tail(ps), cons(xa_dw_norm_path(head(ps)), acc))

# The prefix maps with each old prefix made absolute against the compilation directory `cdir` and normalized.
def xa_dw_resolve_maps(maps, cdir, acc):
    if (maps is None):
        return reverse(acc)
    else:
        old = head(head(maps))
        abs_2 = (old if ((al_len(old) > 0) and al_num_eq(al_at(old, 0), 47)) else (cdir + ("/" + old)))
        return xa_dw_resolve_maps(tail(maps), cdir, cons(cons(xa_dw_norm_path(abs_2), tail(head(maps))), acc))

# The first `(old . new)` of `maps` whose old is `p` itself or a directory prefix of it, or nil.
def xa_dw_map_find(maps, p):
    if (maps is None):
        return None
    elif al_truthy(xa_dw_dir_prefix_p(p, head(head(maps)))):
        return head(maps)
    else:
        return xa_dw_map_find(tail(maps), p)

# True when the non-empty `old` equals `p` or is a prefix of it ending at a `/` boundary.
def xa_dw_dir_prefix_p(p, old):
    n = al_len(old)
    return (
        (
            (
                al_bool(al_num_eq(n, al_len(p))) or
                (al_bool(al_num_eq(al_at(old, al_wrap((n - 1))), 47)) or al_bool(al_num_eq(al_at(p, n), 47)))
            )
            if al_truthy(xa_dw_prefix_p(p, old))
            else None
        )
        if (n > 0)
        else None
    )

# `p` with the prefix of its first matching map replaced, else `p`. The remainder keeps exactly one `/` between
# the new prefix and the rest of the path (the old prefix may be the root, the new one may end in `/`).
def xa_dw_map_path(maps, p):
    m = xa_dw_map_find(maps, p)
    if (m is None):
        return p
    else:
        rest0 = al_sub(p, al_len(head(m)), al_len(p))
        rest = (("/" + rest0) if ((al_len(rest0) > 0) and (not al_num_eq(al_at(rest0, 0), 47))) else rest0)
        nw = tail(m)
        nn = al_len(nw)
        nw2 = (
            al_sub(nw, 0, al_wrap((nn - 1)))
            if ((nn > 0) and al_num_eq(al_at(nw, al_wrap((nn - 1))), 47) and (al_len(rest) > 0))
            else nw
        )
        return (nw2 + rest)

# `xa-dw-map-path` over a list of paths.
def xa_dw_map_all(maps, ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_dw_map_all(maps, tail(ps), cons(xa_dw_map_path(maps, head(ps)), acc))

# Paths relative to `root` (each `root/...` loses that prefix; others stay as they are).
def xa_dw_rel_all(root, ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        r = ((root + "/") if stringp(root) else None)
        return xa_dw_rel_all(root, tail(ps), cons(
            (al_sub(p, al_len(r), al_len(p)) if (al_truthy(r) and al_truthy(xa_dw_prefix_p(p, r))) else p),
            acc
        ))

# Displayed names of the `-g` source description `(comp-dir programs runtimes maps runtime-root)`:
# `#(comp-dir programs runtime-comp-dir runtimes)`, normalized and mapped (relative map prefixes resolved against
# comp-dir). The runtime compilation directory is the mapped checkout root when a map covers it, else "." (runtime
# file names are then `src/...` relative to wherever the debugger runs).
def xa_dw_display(dbg):
    cdir = xa_dw_norm_path(nth(0, dbg))
    maps = xa_dw_resolve_maps(nth(3, dbg), (cdir if stringp(cdir) else "/"), None)
    root = (xa_dw_norm_path(nth(4, dbg)) if stringp(nth(4, dbg)) else None)
    return [
        xa_dw_map_path(maps, cdir),
        xa_dw_map_all(maps, xa_dw_norm_all(nth(1, dbg), None), None),
        (
            xa_dw_map_path(maps, root)
            if (stringp(root) and al_truthy(xa_dw_map_find(maps, root)))
            else "."
        ),
        xa_dw_rel_all(nth(4, dbg), nth(2, dbg), None)
    ]

# Producer string of the compile units.
def xa_dw_producer():
    return "Alien compiler (alien -g, DWARF 4 statement lines)"

# DWARF language code of the CUs: the start of the user range (0x8000), so consumers treat the source as an
# unknown language instead of applying C or assembler conventions.
def xa_dw_lang():
    return 32768

# Initialize a deduplicated `.debug_str` builder `#(str->off chunks-rev next-off)` with the empty string at 0.
def xa_dw_strtab_new():
    return [map_put({}, "", 0), [xa_dw_u8(0)], 1]

# Intern string `s` in `.debug_str` builder `st`, returning `(offset . new-st)`.
def xa_dw_strtab_add(s, st):
    m = al_at(st, 0)
    hit = m.get(s)
    if numberp(hit):
        return cons(hit, st)
    else:
        off = al_at(st, 2)
        return cons(
            off,
            [map_put(m, s, off), cons(xa_dw_cstr(s), al_at(st, 1)), al_wrap((off + al_wrap((al_len(s) + 1))))]
        )

# Finalize `.debug_str` builder `st` into one byte string.
def xa_dw_strtab_bytes(st):
    return xa_dw_join(reverse(al_at(st, 1)))

# Module prefix up to and including the last `/` in `s`, or `""` when unqualified.
def xa_dw_mod_pfx(s, i, last):
    if (i >= al_len(s)):
        if (last < 0):
            return ""
        else:
            return al_sub(s, 0, al_wrap((last + 1)))
    else:
        return xa_dw_mod_pfx(s, al_wrap((i + 1)), (i if al_num_eq(al_at(s, i), 47) else last))

# Resolve non-generic `(type Name Target)` alias chains up to `depth` steps (cycle-safe), honoring module prefix `pfx`.
def xa_dw_resolve_alias(nm, aliases, pfx, depth):
    if ((depth <= 0) or (aliases is None)):
        return nm
    else:
        q = (al_bool((al_len(pfx) > 0)) and al_bool((string_find(nm, "/", 0) < 0)))
        hit = (aliases.get((pfx + nm)) if al_truthy(q) else None)
        tgt = (hit if stringp(hit) else aliases.get(nm))
        if ((not stringp(tgt)) or al_equal(tgt, nm)):
            return nm
        else:
            npfx = (xa_dw_mod_pfx(nm, 0, -1) if (string_find(nm, "/", 0) >= 0) else pfx)
            return xa_dw_resolve_alias(tgt, aliases, npfx, al_wrap((depth - 1)))

# Map a declared struct field type name (resolving `(type ...)` aliases) to a raw-unbox key (`"i64"`, `"f64"`, `"val"`).
def xa_dw_field_ty(tname, aliases, pfx):
    s = xa_dw_resolve_alias(string_downcase(tname), aliases, pfx, 16)
    if (al_equal(s, "i64") or al_equal(s, "fixnum")):
        return "i64"
    elif (al_equal(s, "f64") or al_equal(s, "float")):
        return "f64"
    else:
        return "val"

# True when lowercased symbol `s` is a built-in type name or `!T` unique container type.
def xa_dw_builtin_ty_p(s):
    if ((al_len(s) > 1) and al_num_eq(al_at(s, 0), 33)):
        return xa_type_fbip_base_p(al_sub(s, 1, al_len(s)))
    elif al_truthy(xa_num_prim_name_p(s)):
        return True
    elif al_truthy(xa_builtin_type_name_p(s)):
        return al_bool((not (al_equal(s, "values") or
            al_equal(s, "struct") or
            al_equal(s, "data") or
            al_equal(s, "type") or
            al_equal(s, "module") or
            al_equal(s, "import") or
            al_equal(s, "t") or
            al_equal(s, "nil") or
            al_equal(s, "_") or
            al_equal(s, "?") or
            al_equal(s, "or") or
            al_equal(s, "tuple"))))
    else:
        return None

# True when lowercased symbol `s` is a type expression in a 2-element struct field spec `(a b)`.
# Mirrors `xa-mac-field-texpr-p-in`: built-in type, qualified `mod/Type`, generic type param, or declared type name.
def xa_dw_texpr_sym_p(s, tnames, tpset, pfx):
    return al_or(
        xa_dw_builtin_ty_p(s),
        lambda: (
            al_bool((string_find(s, "/", 0) >= 0)) or
            (
                al_bool((s in tpset)) or
                (al_bool((s in tnames)) or (al_bool((al_len(pfx) > 0)) and al_bool(((pfx + s) in tnames))))
            )
        )
    )

# True when every `(fname . fty)` pair in `fs` has field type `want`.
def xa_dw_all_field_ty_p(fs, want):
    if (fs is None):
        return True
    elif al_equal(tail(head(fs)), want):
        return xa_dw_all_field_ty_p(tail(fs), want)
    else:
        return None

# Read items inside a parenthesized list from `i` up to `)` as forward `(sym-str . is-list-p)` pairs.
def xa_dw_list_items(s, i, n, acc):
    j = xa_dw_skip_ws(s, i, n)
    if ((j >= n) or al_num_eq(al_at(s, j), 41)):
        return reverse(acc)
    elif al_num_eq(al_at(s, j), 40):
        r = xa_dw_read_sym(s, al_wrap((j + 1)), n)
        return xa_dw_list_items(s, xa_dw_skip_datum(s, j, n, 0), n, cons(cons(("any" if (r is None) else head(r)), True), acc))
    else:
        r = xa_dw_read_sym(s, j, n)
        return xa_dw_list_items(s, xa_dw_skip_datum(s, j, n, 0), n, (acc if (r is None) else cons(cons(head(r), None), acc)))

# Build a map of generic type parameter names from `(Name a ...)` header items `cdr-items`.
def xa_dw_tparams_map(items, m):
    if (items is None):
        return m
    else:
        return xa_dw_tparams_map(tail(items), map_put(m, head(head(items)), True))

# Append untyped `(name . "val")` pairs for each `(sym . is-list-p)` item in `xs` onto `acc`.
def xa_dw_untyped_items(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_dw_untyped_items(tail(xs), cons(cons(head(head(xs)), "val"), acc))

# Parse struct/variant field specs from `i` to `)` into ordered `(field-name . type-key)` pairs.
# Mirrors `xa-mac-field-texpr-p-in`: a sole parenthesized form `(a b ...)` is a single typed field only when
# its tail is empty or a refinement list and `b` is a list or recognized type name; otherwise it is a grouped
# untyped field list `(defstruct pt (x y))`. ADT variants (`data-p` non-nil) never use grouped lists.
def xa_dw_struct_field_specs(s, i, n, data_p, tnames, aliases, tpset, pfx, acc):
    j = xa_dw_skip_ws(s, i, n)
    if ((j >= n) or al_num_eq(al_at(s, j), 41)):
        return reverse(acc)
    elif al_num_eq(al_at(s, j), 40):
        nxt = xa_dw_skip_datum(s, j, n, 0)
        more = (
            lambda k:
                (al_bool((k < n)) and al_bool((not al_num_eq(al_at(s, k), 41))))
        )(xa_dw_skip_ws(s, nxt, n))
        items = xa_dw_list_items(s, al_wrap((j + 1)), n, None)
        nxs = al_len(items)
        tail_ok = (
            True
            if al_num_eq(nxs, 2)
            else al_or(
                (tail(nth(2, items)) if al_num_eq(nxs, 3) else None),
                lambda: (al_bool((nxs >= 3)) and al_equal(head(nth(2, items)), ":where"))
            )
        )
        texpr_ok = (
            al_or(tail(nth(1, items)), lambda: xa_dw_texpr_sym_p(head(nth(1, items)), tnames, tpset, pfx))
            if (nxs >= 2)
            else None
        )
        if (items is None):
            return xa_dw_struct_field_specs(s, nxt, n, data_p, tnames, aliases, tpset, pfx, acc)
        elif al_truthy(data_p):
            return xa_dw_struct_field_specs(s, nxt, n, data_p, tnames, aliases, tpset, pfx, cons(cons(head(nth(0, items)), "val"), acc))
        elif (al_truthy(more) or (not (acc is None)) or (al_truthy(tail_ok) and al_truthy(texpr_ok))):
            return xa_dw_struct_field_specs(s, nxt, n, data_p, tnames, aliases, tpset, pfx, cons(
                cons(
                    head(nth(0, items)),
                    (xa_dw_field_ty(head(nth(1, items)), aliases, pfx) if pairp(tail(items)) else "val")
                ),
                acc
            ))
        else:
            return xa_dw_struct_field_specs(s, nxt, n, data_p, tnames, aliases, tpset, pfx, xa_dw_untyped_items(items, acc))
    else:
        r = xa_dw_read_sym(s, j, n)
        return xa_dw_struct_field_specs(s, xa_dw_skip_datum(s, j, n, 0), n, data_p, tnames, aliases, tpset, pfx, (acc if (r is None) else cons(cons(head(r), "val"), acc)))

# Convert `(fname . fty)` pairs into `#(fname fty byte-offset)` records starting at `off` (8-byte stride).
# When `force-val` is non-nil (boxed structs and ADTs), every field has type `"val"` (`aln_value`).
def xa_dw_make_field_recs(fs, off, force_val, acc):
    if (fs is None):
        return reverse(acc)
    else:
        fty = ("val" if al_truthy(force_val) else tail(head(fs)))
        return xa_dw_make_field_recs(tail(fs), al_wrap((off + 8)), force_val, cons([head(head(fs)), fty, off], acc))

# Collect compound struct specs for a `data` ADT's variants from `i` to `)`.
def xa_dw_data_struct_specs(s, i, n, pfx, tnames, aliases, acc):
    j = xa_dw_skip_ws(s, i, n)
    if ((j >= n) or al_num_eq(al_at(s, j), 41)):
        return acc
    elif al_num_eq(al_at(s, j), 40):
        nxt = xa_dw_skip_datum(s, j, n, 0)
        r = xa_dw_read_sym(s, al_wrap((j + 1)), n)
        if (r is None):
            return xa_dw_data_struct_specs(s, nxt, n, pfx, tnames, aliases, acc)
        else:
            vn = (pfx + head(r))
            fs = xa_dw_struct_field_specs(s, tail(r), n, True, tnames, aliases, {}, pfx, None)
            frecs = cons(["_tag", "val", 16], xa_dw_make_field_recs(fs, 24, True, None))
            bsz = al_wrap((24 + al_wrap((8 * al_len(fs)))))
            return xa_dw_data_struct_specs(s, nxt, n, pfx, tnames, aliases, cons([vn, ("data-var:" + string_downcase(vn)), bsz, frecs], acc))
    else:
        return xa_dw_data_struct_specs(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, tnames, aliases, acc)

# Extract struct/ADT specs from one list form starting at `j` with head `hd` ending at `he`.
# Non-generic structs with 1..6 all-`i64` or all-`f64` fields (after resolving `(type ...)` aliases) use
# unboxed layout at offset 16; all other structs and ADTs use boxed `vec` layout at offset 24 (ADT `_tag` at 16).
def xa_dw_form_structs(s, n, hd, he, pfx, tnames, aliases, acc):
    if (al_equal(hd, "struct") or al_equal(hd, "defstruct")):
        k = xa_dw_skip_ws(s, he, n)
        is_gen = (al_bool((k < n)) and al_bool(al_num_eq(al_at(s, k), 40)))
        nm = xa_dw_read_def_name(s, he, n)
        tpset = (
            xa_dw_tparams_map(tail(xa_dw_list_items(s, al_wrap((k + 1)), n, None)), {})
            if al_truthy(is_gen)
            else {}
        )
        after = xa_dw_skip_datum(s, k, n, 0)
        if (nm is None):
            return acc
        else:
            qn = (pfx + nm)
            fs = xa_dw_struct_field_specs(s, after, n, None, tnames, aliases, tpset, pfx, None)
            nf = al_len(fs)
            is_raw = (
                (
                    (
                        al_or(xa_dw_all_field_ty_p(fs, "i64"), lambda: xa_dw_all_field_ty_p(fs, "f64"))
                        if (nf <= 6)
                        else None
                    )
                    if (nf >= 1)
                    else None
                )
                if (not al_truthy(is_gen))
                else None
            )
            frecs = (
                xa_dw_make_field_recs(fs, 16, None, None)
                if al_truthy(is_raw)
                else xa_dw_make_field_recs(fs, 24, True, None)
            )
            bsz = al_wrap(((16 if al_truthy(is_raw) else 24) + al_wrap((8 * nf))))
            return cons([qn, ("struct:" + string_downcase(qn)), bsz, frecs], acc)
    elif al_equal(hd, "data"):
        k = xa_dw_skip_ws(s, he, n)
        nm = xa_dw_read_def_name(s, he, n)
        after = xa_dw_skip_datum(s, k, n, 0)
        if (nm is None):
            return acc
        else:
            qn = (pfx + nm)
            base = [qn, ("struct:" + string_downcase(qn)), 24, [["_tag", "val", 16]]]
            return xa_dw_data_struct_specs(s, after, n, pfx, tnames, aliases, cons(base, acc))
    else:
        return acc

# Record declared type names (`struct`/`defstruct`/`data`/`newtype`/`type`) and non-generic `(type Name Target)`
# aliases from one list form into `(tnames . aliases)`.
def xa_dw_tdecl_form(s, n, hd, he, pfx, st):
    if (al_equal(hd, "struct") or
        al_equal(hd, "defstruct") or
        al_equal(hd, "data") or
        al_equal(hd, "newtype")):
        nm = xa_dw_read_def_name(s, he, n)
        if (nm is None):
            return st
        else:
            return cons(map_put(head(st), (pfx + nm), True), tail(st))
    elif al_equal(hd, "type"):
        k = xa_dw_skip_ws(s, he, n)
        is_gen = (al_bool((k < n)) and al_bool(al_num_eq(al_at(s, k), 40)))
        nm = xa_dw_read_def_name(s, he, n)
        if (nm is None):
            return st
        else:
            qn = (pfx + nm)
            tn1 = map_put(head(st), qn, True)
            after = xa_dw_skip_datum(s, k, n, 0)
            tgt = (None if al_truthy(is_gen) else xa_dw_read_def_name(s, after, n))
            return cons(tn1, (map_put(tail(st), qn, tgt) if stringp(tgt) else tail(st)))
    else:
        return st

# Scan `(module m ...)` body forms from `i` to `)` for type declarations and aliases into `(tnames . aliases)`.
def xa_dw_tdecl_mod(s, i, n, pfx, st):
    j = xa_dw_skip_ws(s, i, n)
    if ((j >= n) or al_num_eq(al_at(s, j), 41)):
        return st
    elif al_num_eq(al_at(s, j), 40):
        h = xa_dw_read_sym(s, al_wrap((j + 1)), n)
        return xa_dw_tdecl_mod(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, (st if (h is None) else xa_dw_tdecl_form(s, n, head(h), tail(h), pfx, st)))
    else:
        return xa_dw_tdecl_mod(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, st)

# Scan top-level forms of source text `s` from `i` for type declarations and aliases into `(tnames . aliases)`.
def xa_dw_tdecl_top(s, i, n, st):
    j = xa_dw_skip_ws(s, i, n)
    if (j >= n):
        return st
    else:
        e = xa_dw_skip_datum(s, j, n, 0)
        h = (xa_dw_read_sym(s, al_wrap((j + 1)), n) if al_num_eq(al_at(s, j), 40) else None)
        hd = ("" if (h is None) else head(h))
        if al_equal(hd, "module"):
            m = xa_dw_read_sym(s, tail(h), n)
            return xa_dw_tdecl_top(s, e, n, (st if (m is None) else xa_dw_tdecl_mod(s, tail(m), n, (head(m) + "/"), st)))
        elif (h is None):
            return xa_dw_tdecl_top(s, e, n, st)
        else:
            return xa_dw_tdecl_top(s, e, n, xa_dw_tdecl_form(s, n, hd, tail(h), "", st))

# Scan `(module m ...)` body forms from `i` to `)` for `defstruct`/`struct`/`data` declarations.
def xa_dw_scan_structs_mod(s, i, n, pfx, tnames, aliases, acc):
    j = xa_dw_skip_ws(s, i, n)
    if ((j >= n) or al_num_eq(al_at(s, j), 41)):
        return acc
    elif al_num_eq(al_at(s, j), 40):
        h = xa_dw_read_sym(s, al_wrap((j + 1)), n)
        return xa_dw_scan_structs_mod(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, tnames, aliases, (acc if (h is None) else xa_dw_form_structs(s, n, head(h), tail(h), pfx, tnames, aliases, acc)))
    else:
        return xa_dw_scan_structs_mod(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, tnames, aliases, acc)

# Scan top-level forms of source text `s` from `i` for `defstruct`/`struct`/`data` declarations.
def xa_dw_scan_structs_top(s, i, n, tnames, aliases, acc):
    j = xa_dw_skip_ws(s, i, n)
    if (j >= n):
        return acc
    else:
        e = xa_dw_skip_datum(s, j, n, 0)
        h = (xa_dw_read_sym(s, al_wrap((j + 1)), n) if al_num_eq(al_at(s, j), 40) else None)
        hd = ("" if (h is None) else head(h))
        if al_equal(hd, "module"):
            m = xa_dw_read_sym(s, tail(h), n)
            return xa_dw_scan_structs_top(s, e, n, tnames, aliases, (
                acc
                if (m is None)
                else xa_dw_scan_structs_mod(s, tail(m), n, (head(m) + "/"), tnames, aliases, acc)
            ))
        elif (h is None):
            return xa_dw_scan_structs_top(s, e, n, tnames, aliases, acc)
        else:
            return xa_dw_scan_structs_top(s, e, n, tnames, aliases, xa_dw_form_structs(s, n, hd, tail(h), "", tnames, aliases, acc))

# Read readable source files from `paths` into a forward list of texts.
# !caps: (!fs-ro !try)
def xa_dw_read_texts(paths, acc):
    if (paths is None):
        return reverse(acc)
    else:
        r = xa_try((lambda : read_file(head(paths))))
        txt = (al_at(r, 1) if (al_eq(al_at(r, 0), sym("ok")) and stringp(al_at(r, 1))) else None)
        return xa_dw_read_texts(tail(paths), (acc if (txt is None) else cons(txt, acc)))

# Pass 1 over source texts `txts`: collect `(tnames . aliases)`.
def xa_dw_tdecl_texts(txts, st):
    if (txts is None):
        return st
    else:
        txt = head(txts)
        n = al_len(txt)
        s0 = (xa_std_tok_comment(txt, 2, n) if ((n >= 2) and al_truthy(string_eq_at(txt, 0, "#!"))) else 0)
        return xa_dw_tdecl_texts(tail(txts), xa_dw_tdecl_top(txt, s0, n, st))

# Pass 2 over source texts `txts`: collect reversed `#(name key byte-size fields)` struct/ADT specs.
def xa_dw_scan_structs_texts(txts, tnames, aliases, acc):
    if (txts is None):
        return acc
    else:
        txt = head(txts)
        n = al_len(txt)
        s0 = (xa_std_tok_comment(txt, 2, n) if ((n >= 2) and al_truthy(string_eq_at(txt, 0, "#!"))) else 0)
        return xa_dw_scan_structs_texts(tail(txts), tnames, aliases, xa_dw_scan_structs_top(txt, s0, n, tnames, aliases, acc))

# Deduplicate reversed struct/ADT specs by key (later definition wins) and return in declaration order.
def xa_dw_dedup_structs(rev, seen, acc):
    if (rev is None):
        return acc
    else:
        sp = head(rev)
        k = al_at(sp, 1)
        if (k in seen):
            return xa_dw_dedup_structs(tail(rev), seen, acc)
        else:
            return xa_dw_dedup_structs(tail(rev), map_put(seen, k, True), cons(sp, acc))

# Scan all program source files `paths` for `defstruct`/`struct`/`data` specs (main source last so it wins).
# !caps: (!fs-ro !try)
def xa_dw_scan_structs(paths):
    if (paths is None):
        return None
    else:
        ordered = append(tail(paths), [head(paths)])
        txts = xa_dw_read_texts(ordered, None)
        td = xa_dw_tdecl_texts(txts, cons({}, {}))
        a2 = xa_dw_scan_structs_texts(txts, head(td), tail(td), None)
        return xa_dw_dedup_structs(a2, {}, None)

# The abbreviation table (all string attributes use `DW_FORM_strp` = 14 into `.debug_str`):
# 1 CU, 2 subprogram (decl, no kids), 3 subprogram (no decl, no kids), 4 subprogram (decl, frame_base, kids),
# 5 formal_parameter (loclist), 6 formal_parameter (no loc), 7 base_type,
# 8 variable (loclist), 9 variable (exprloc), 10 abstract subprogram (DW_INL_inlined),
# 11 inlined_subroutine (no kids), 12 inlined_subroutine (with kids), 13 lexical_block (with kids),
# 14 structure_type (with member kids), 15 member, 16 pointer_type.
def xa_dw_abbrev():
    return xa_dwc_bytes(
        reverse(
            [
                1,
                17,
                1,
                37,
                14,
                19,
                5,
                3,
                14,
                27,
                14,
                17,
                1,
                85,
                23,
                16,
                23,
                0,
                0,
                2,
                46,
                0,
                3,
                14,
                58,
                15,
                59,
                15,
                17,
                1,
                18,
                6,
                0,
                0,
                3,
                46,
                0,
                3,
                14,
                17,
                1,
                18,
                6,
                0,
                0,
                4,
                46,
                1,
                3,
                14,
                58,
                15,
                59,
                15,
                17,
                1,
                18,
                6,
                64,
                24,
                0,
                0,
                5,
                5,
                0,
                3,
                14,
                73,
                19,
                2,
                23,
                0,
                0,
                6,
                5,
                0,
                3,
                14,
                73,
                19,
                0,
                0,
                7,
                36,
                0,
                3,
                14,
                62,
                11,
                11,
                11,
                0,
                0,
                8,
                52,
                0,
                3,
                14,
                58,
                15,
                59,
                15,
                73,
                19,
                2,
                23,
                0,
                0,
                9,
                52,
                0,
                3,
                14,
                58,
                15,
                59,
                15,
                73,
                19,
                2,
                24,
                0,
                0,
                10,
                46,
                0,
                3,
                14,
                58,
                15,
                59,
                15,
                32,
                11,
                0,
                0,
                11,
                29,
                0,
                49,
                19,
                17,
                1,
                18,
                6,
                88,
                15,
                89,
                15,
                0,
                0,
                12,
                29,
                1,
                49,
                19,
                17,
                1,
                18,
                6,
                88,
                15,
                89,
                15,
                0,
                0,
                13,
                11,
                1,
                17,
                1,
                18,
                6,
                0,
                0,
                14,
                19,
                1,
                3,
                14,
                11,
                15,
                0,
                0,
                15,
                13,
                0,
                3,
                14,
                73,
                19,
                56,
                15,
                0,
                0,
                16,
                15,
                0,
                11,
                11,
                73,
                19,
                0,
                0,
                0
            ]
        )
    )

# Emit one DWARF 4 base type (`DW_TAG_base_type`, abbrev 7) into `st`, returning `#(bytes st1 rels1)`.
def xa_dw_one_base_type(name, enc, sz, pos, st, elf_rel, rels):
    sr = xa_dw_strtab_add(name, st)
    b = xa_dw_join([xa_dw_u8(7), xa_dw_u32(head(sr)), xa_dw_u8(enc), xa_dw_u8(sz)])
    r1 = (cons([al_wrap((pos + 1)), 10, sym("str"), head(sr)], rels) if al_truthy(elf_rel) else rels)
    return [b, tail(sr), r1]

# Emit the four Alien DWARF base types (`aln_value`, `i64`, `f64`, `b1`) starting at CU offset `off` (section
# offset `pos`): returns `#(bytes type-key->cu-offset-map st1 rels1)`.
def xa_dw_base_types_st(off, pos, st, elf_rel, rels):
    r0 = xa_dw_one_base_type("aln_value", 5, 8, pos, st, elf_rel, rels)
    o1 = al_wrap((off + 7))
    p1 = al_wrap((pos + 7))
    r1 = xa_dw_one_base_type("i64", 5, 8, p1, al_at(r0, 1), elf_rel, al_at(r0, 2))
    o2 = al_wrap((o1 + 7))
    p2 = al_wrap((p1 + 7))
    r2 = xa_dw_one_base_type("f64", 4, 8, p2, al_at(r1, 1), elf_rel, al_at(r1, 2))
    o3 = al_wrap((o2 + 7))
    p3 = al_wrap((p2 + 7))
    r3 = xa_dw_one_base_type("b1", 2, 1, p3, al_at(r2, 1), elf_rel, al_at(r2, 2))
    tm = map_put(map_put(map_put(map_put({}, "val", off), "i64", o1), "f64", o2), "b1", o3)
    return [
        xa_dw_join([al_at(r0, 0), al_at(r1, 0), al_at(r2, 0), al_at(r3, 0)]),
        tm,
        al_at(r3, 1),
        al_at(r3, 2)
    ]

# Emit `DW_TAG_member` DIEs (abbrev 15) for struct fields `fs` at section offset `pos`, returning `#(bytes st1 rels1)`.
def xa_dw_struct_members(fs, ty_map, pos, st, elf_rel, rels, parts):
    if (fs is None):
        return [xa_dw_join(reverse(parts)), st, rels]
    else:
        f = head(fs)
        sr = xa_dw_strtab_add(al_at(f, 0), st)
        t0 = ty_map.get(al_at(f, 1))
        ty = (t0 if numberp(t0) else ty_map.get("val"))
        die = xa_dw_join([xa_dw_u8(15), xa_dw_u32(head(sr)), xa_dw_u32(ty), xa_dw_uleb(al_at(f, 2))])
        r1 = (cons([al_wrap((pos + 1)), 10, sym("str"), head(sr)], rels) if al_truthy(elf_rel) else rels)
        return xa_dw_struct_members(tail(fs), ty_map, al_wrap((pos + al_len(die))), tail(sr), elf_rel, r1, cons(die, parts))

# Emit `DW_TAG_structure_type` + `DW_TAG_member` + `DW_TAG_pointer_type` DIEs for struct/ADT specs `specs`
# starting at CU offset `off` (section offset `pos`), updating `ty-map` with `key -> ptr-die-off`.
# Returns `#(bytes ty-map1 st1 rels1)`.
def xa_dw_struct_types_st(specs, ty_map, off, pos, ptr_sz, st, elf_rel, rels, parts):
    if (specs is None):
        return [xa_dw_join(reverse(parts)), ty_map, st, rels]
    else:
        sp = head(specs)
        sr = xa_dw_strtab_add(al_at(sp, 0), st)
        head_2 = xa_dw_join([xa_dw_u8(14), xa_dw_u32(head(sr)), xa_dw_uleb(al_at(sp, 2))])
        r1 = (cons([al_wrap((pos + 1)), 10, sym("str"), head(sr)], rels) if al_truthy(elf_rel) else rels)
        mr = xa_dw_struct_members(al_at(sp, 3), ty_map, al_wrap((pos + al_len(head_2))), tail(sr), elf_rel, r1, None)
        sdie = xa_dw_join([head_2, al_at(mr, 0), xa_dw_u8(0)])
        slen = al_len(sdie)
        poff = al_wrap((off + slen))
        pdie = xa_dw_join([xa_dw_u8(16), xa_dw_u8(ptr_sz), xa_dw_u32(off)])
        tlen = al_wrap((slen + al_len(pdie)))
        tm1 = map_put(ty_map, al_at(sp, 1), poff)
        return xa_dw_struct_types_st(tail(specs), tm1, al_wrap((off + tlen)), al_wrap((pos + tlen)), ptr_sz, al_at(mr, 1), elf_rel, al_at(mr, 2), cons(pdie, cons(sdie, parts)))

# Collect all distinct callee names from an inline node list (using mutual helper for nested children).
def xa_dw_collect_inl_callees_kids(kids, seen, acc):
    if (kids is None):
        return cons(seen, acc)
    else:
        return xa_dw_collect_inl_callees(kids, seen, acc)

# Collect all distinct callee names referenced by inline span nodes `nodes`.
def xa_dw_collect_inl_callees(nodes, seen, acc):
    if (nodes is None):
        return cons(seen, acc)
    else:
        nd = head(nodes)
        nm = al_at(nd, 0)
        s1 = (seen if (nm in seen) else map_put(seen, nm, True))
        a1 = (acc if (nm in seen) else cons(nm, acc))
        kr = xa_dw_collect_inl_callees_kids(al_at(nd, 5), s1, a1)
        return xa_dw_collect_inl_callees(tail(nodes), head(kr), tail(kr))

# Collect all distinct callee names across all functions in `inl-spans` (`fn-start -> node-list`).
def xa_dw_all_inl_callees(ks, inl_spans, seen, acc):
    if (ks is None):
        return reverse(acc)
    else:
        r = xa_dw_collect_inl_callees(inl_spans.get(head(ks)), seen, acc)
        return xa_dw_all_inl_callees(tail(ks), inl_spans, head(r), tail(r))

# Emit abstract `DW_TAG_subprogram` DIEs (abbrev 10, `DW_INL_inlined`) for `callees` starting at CU offset `off`
# (section offset `pos`): returns `#(bytes callee-name->cu-offset-map st1 rels1)`.
def xa_dw_abstract_subs_st(callees, lmap, off, pos, st, elf_rel, rels, parts, m):
    if (callees is None):
        return [xa_dw_join(reverse(parts)), m, st, rels]
    else:
        nm = head(callees)
        fl = (xa_dw_get2(lmap, nm, xa_dw_line_key(nm)) if mapp(lmap) else None)
        file = (head(fl) if pairp(fl) else 1)
        line = (tail(fl) if pairp(fl) else 1)
        sr = xa_dw_strtab_add(nm, st)
        die = xa_dw_join([xa_dw_u8(10), xa_dw_u32(head(sr)), xa_dw_uleb(file), xa_dw_uleb(line), xa_dw_u8(1)])
        r1 = (cons([al_wrap((pos + 1)), 10, sym("str"), head(sr)], rels) if al_truthy(elf_rel) else rels)
        dlen = al_len(die)
        return xa_dw_abstract_subs_st(tail(callees), lmap, al_wrap((off + dlen)), al_wrap((pos + dlen)), tail(sr), elf_rel, r1, cons(die, parts), map_put(m, nm, off))

# Resolve a parameter entry `(list name loc-off ty-key)` or legacy `(name . loc-off)` into its CU type offset.
def xa_dw_param_ty(p, ty_map):
    tk = (nth(2, p) if (pairp(tail(p)) and pairp(tail(tail(p)))) else "val")
    hit = ty_map.get(tk)
    if numberp(hit):
        return hit
    else:
        return ty_map.get("val")

# Extract the optional `.debug_loc` offset from a parameter entry `(list name loc-off ty-key)` or `(name . loc-off)`.
def xa_dw_param_loc(p):
    if pairp(tail(p)):
        return nth(1, p)
    else:
        return tail(p)

# DIEs of parameter entries `ps`, threading `.debug_str` builder `st`; returns `(bytes . st1)`.
def xa_dw_param_dies(ps, ty_map, st, acc):
    if (ps is None):
        return cons(xa_dw_join(reverse(acc)), st)
    else:
        p = head(ps)
        sr = xa_dw_strtab_add(head(p), st)
        ty = xa_dw_param_ty(p, ty_map)
        lo = xa_dw_param_loc(p)
        return xa_dw_param_dies(tail(ps), ty_map, tail(sr), cons(
            (
                xa_dw_join([xa_dw_u8(6), xa_dw_u32(head(sr)), xa_dw_u32(ty)])
                if (lo is None)
                else xa_dw_join([xa_dw_u8(5), xa_dw_u32(head(sr)), xa_dw_u32(ty), xa_dw_u32(lo)])
            ),
            acc
        ))

# DIEs of local variable entries `vs`, wrapping shadowed inner bindings in `DW_TAG_lexical_block` (abbrev 13),
# threading `.debug_str` builder `st`; returns `(bytes . st1)`.
def xa_dw_var_dies(vs, ty_map, st, acc):
    if (vs is None):
        return cons(xa_dw_join(reverse(acc)), st)
    else:
        v = head(vs)
        sr = xa_dw_strtab_add(al_at(v, 0), st)
        ty0 = ty_map.get(al_at(v, 3))
        ty = (ty0 if numberp(ty0) else ty_map.get("val"))
        file = (al_at(v, 1) if (al_at(v, 1) > 0) else 1)
        line = (al_at(v, 2) if (al_at(v, 2) > 0) else 1)
        expr = al_at(v, 5)
        vdie = (
            xa_dw_join([
                xa_dw_u8(9),
                xa_dw_u32(head(sr)),
                xa_dw_uleb(file),
                xa_dw_uleb(line),
                xa_dw_u32(ty),
                xa_dw_uleb(al_len(expr)),
                expr
            ])
            if stringp(expr)
            else xa_dw_join([
                xa_dw_u8(8),
                xa_dw_u32(head(sr)),
                xa_dw_uleb(file),
                xa_dw_uleb(line),
                xa_dw_u32(ty),
                xa_dw_u32(al_at(v, 4))
            ])
        )
        die = (
            xa_dw_join([
                xa_dw_u8(13),
                xa_dw_u64(al_at(v, 7)),
                xa_dw_u32(al_wrap((al_at(v, 8) - al_at(v, 7)))),
                vdie,
                xa_dw_u8(0)
            ])
            if ((al_len(v) > 8) and al_truthy(al_at(v, 6)))
            else vdie
        )
        return xa_dw_var_dies(tail(vs), ty_map, tail(sr), cons(die, acc))

# Mutual helper for nested `DW_TAG_inlined_subroutine` children.
def xa_dw_inl_dies_kids(kids, abs_map):
    return xa_dw_inl_dies(kids, abs_map, None)

# DIEs of `DW_TAG_inlined_subroutine` nodes `#(callee call-file call-line lo hi kids)`.
def xa_dw_inl_dies(nodes, abs_map, acc):
    if (nodes is None):
        return xa_dw_join(reverse(acc))
    else:
        nd = head(nodes)
        aoff = abs_map.get(al_at(nd, 0))
        kids = al_at(nd, 5)
        cf = (al_at(nd, 1) if (al_at(nd, 1) > 0) else 1)
        cl = (al_at(nd, 2) if (al_at(nd, 2) > 0) else 1)
        lo = al_at(nd, 3)
        hi = al_at(nd, 4)
        if ((not numberp(aoff)) or (lo >= hi)):
            return xa_dw_inl_dies(tail(nodes), abs_map, acc)
        else:
            return xa_dw_inl_dies(tail(nodes), abs_map, cons(
                (
                    xa_dw_join([
                        xa_dw_u8(11),
                        xa_dw_u32(aoff),
                        xa_dw_u64(lo),
                        xa_dw_u32(al_wrap((hi - lo))),
                        xa_dw_uleb(cf),
                        xa_dw_uleb(cl)
                    ])
                    if (kids is None)
                    else xa_dw_join([
                        xa_dw_u8(12),
                        xa_dw_u32(aoff),
                        xa_dw_u64(lo),
                        xa_dw_u32(al_wrap((hi - lo))),
                        xa_dw_uleb(cf),
                        xa_dw_uleb(cl),
                        xa_dw_inl_dies_kids(kids, abs_map),
                        xa_dw_u8(0)
                    ])
                ),
                acc
            ))

# DIE bytes of one function record without children, threading `.debug_str` builder `st`; returns `(bytes . st1)`.
def xa_dw_subprogram_die(f, st):
    sr = xa_dw_strtab_add(al_at(f, 2), st)
    return cons(
        (
            xa_dw_join([
                xa_dw_u8(2),
                xa_dw_u32(head(sr)),
                xa_dw_uleb(al_at(f, 4)),
                xa_dw_uleb(al_at(f, 5)),
                xa_dw_u64(al_at(f, 0)),
                xa_dw_u32(al_wrap((al_at(f, 1) - al_at(f, 0))))
            ])
            if (al_at(f, 5) > 0)
            else xa_dw_join([
                xa_dw_u8(3),
                xa_dw_u32(head(sr)),
                xa_dw_u64(al_at(f, 0)),
                xa_dw_u32(al_wrap((al_at(f, 1) - al_at(f, 0))))
            ])
        ),
        tail(sr)
    )

# Collect top-level `(lo . hi)` PC intervals of inline nodes `inls`.
def xa_dw_inl_ranges(inls, acc):
    if (inls is None):
        return acc
    else:
        nd = head(inls)
        return xa_dw_inl_ranges(tail(inls), cons(cons(al_at(nd, 3), al_at(nd, 4)), acc))

# True when `[s, e)` overlaps any `(lo . hi)` interval in `rs`.
def xa_dw_range_overlaps_p(s, e, rs):
    if (rs is None):
        return None
    elif ((s < tail(head(rs))) and (e > head(head(rs)))):
        return True
    else:
        return xa_dw_range_overlaps_p(s, e, tail(rs))

# Clear `block-p` on any shadowed local variable whose `[saddr, eaddr)` overlaps an inline range or an earlier
# lexical block in the same subprogram so sibling DWARF scope ranges are strictly disjoint.
def xa_dw_filter_var_blocks(vs, used, acc):
    if (vs is None):
        return reverse(acc)
    else:
        v = head(vs)
        if ((al_len(v) > 8) and al_truthy(al_at(v, 6))):
            s = al_at(v, 7)
            e = al_at(v, 8)
            if al_truthy(xa_dw_range_overlaps_p(s, e, used)):
                return xa_dw_filter_var_blocks(tail(vs), used, cons(
                    [al_at(v, 0), al_at(v, 1), al_at(v, 2), al_at(v, 3), al_at(v, 4), al_at(v, 5), None, s, e],
                    acc
                ))
            else:
                return xa_dw_filter_var_blocks(tail(vs), cons(cons(s, e), used), cons(v, acc))
        else:
            return xa_dw_filter_var_blocks(tail(vs), used, cons(v, acc))

# DIE of a function record with children (`ps`, `vs`, `inls`), threading `.debug_str` builder `st`: `(bytes . st1)`.
def xa_dw_subprogram_die_kids(f, ps, vs, inls, ty_map, abs_map, st):
    vs1 = (None if (vs is None) else xa_dw_filter_var_blocks(vs, xa_dw_inl_ranges(inls, None), None))
    sr = xa_dw_strtab_add(al_at(f, 2), st)
    pr = (cons("", tail(sr)) if (ps is None) else xa_dw_param_dies(ps, ty_map, tail(sr), None))
    vr = (cons("", tail(pr)) if (vs1 is None) else xa_dw_var_dies(vs1, ty_map, tail(pr), None))
    return cons(
        xa_dw_join([
            xa_dw_u8(4),
            xa_dw_u32(head(sr)),
            xa_dw_uleb(al_at(f, 4)),
            xa_dw_uleb(al_at(f, 5)),
            xa_dw_u64(al_at(f, 0)),
            xa_dw_u32(al_wrap((al_at(f, 1) - al_at(f, 0)))),
            xa_dw_u8(1),
            xa_dw_u8(156),
            head(pr),
            head(vr),
            ("" if (inls is None) else xa_dw_inl_dies(inls, abs_map, None)),
            xa_dw_u8(0)
        ]),
        tail(vr)
    )

# DIE byte strings of the function records, threading `.debug_str` builder `st`: `(bytes-list . st1)`.
def xa_dw_subprogram_dies(fs, pm, vm, inlm, ty_map, abs_map, st, acc):
    if (fs is None):
        return cons(reverse(acc), st)
    else:
        f = head(fs)
        has_line = al_bool((al_at(f, 5) > 0))
        ps = (pm.get(al_at(f, 0)) if (al_truthy(has_line) and mapp(pm)) else None)
        vs = (vm.get(al_at(f, 0)) if (al_truthy(has_line) and mapp(vm)) else None)
        inls = (inlm.get(al_at(f, 0)) if (al_truthy(has_line) and mapp(inlm)) else None)
        r = (
            xa_dw_subprogram_die(f, st)
            if ((ps is None) and (vs is None) and (inls is None))
            else xa_dw_subprogram_die_kids(f, ps, vs, inls, ty_map, abs_map, st)
        )
        return xa_dw_subprogram_dies(tail(fs), pm, vm, inlm, ty_map, abs_map, tail(r), cons(head(r), acc))

# One compile unit of `.debug_info` threading `.debug_str` builder `st`: returns `(bytes . st1)`.
# `extra` is `#(pm vm inlm lmap loc-bytes structs)` (or nil for runtime CU).
def xa_dw_cu_info(fs, name, comp_dir, ranges_off, line_off, extra, st):
    sp0 = xa_dw_strtab_add(xa_dw_producer(), st)
    sp1 = xa_dw_strtab_add(name, tail(sp0))
    sp2 = xa_dw_strtab_add(comp_dir, tail(sp1))
    cu = xa_dw_join([
        xa_dw_u8(1),
        xa_dw_u32(head(sp0)),
        xa_dw_u16(xa_dw_lang()),
        xa_dw_u32(head(sp1)),
        xa_dw_u32(head(sp2)),
        xa_dw_u64(0),
        xa_dw_u32(ranges_off),
        xa_dw_u32(line_off)
    ])
    pm = (al_at(extra, 0) if vecp(extra) else None)
    vm = (al_at(extra, 1) if vecp(extra) else None)
    inlm = (al_at(extra, 2) if vecp(extra) else None)
    lmap = (al_at(extra, 3) if vecp(extra) else None)
    structs = (al_at(extra, 5) if (vecp(extra) and (al_len(extra) > 5)) else None)
    off0 = al_wrap((11 + al_len(cu)))
    need_bt = (
        al_bool((not (structs is None))) or
        ((mapp(pm) and al_bool((al_len(pm) > 0))) or (mapp(vm) and al_bool((al_len(vm) > 0))))
    )
    bt = (
        xa_dw_base_types_st(off0, 0, tail(sp2), None, None)
        if al_truthy(need_bt)
        else ["", {}, tail(sp2), None]
    )
    off1 = al_wrap((off0 + al_len(al_at(bt, 0))))
    st_ty = (
        ["", al_at(bt, 1), al_at(bt, 2), None]
        if (structs is None)
        else xa_dw_struct_types_st(structs, al_at(bt, 1), off1, 0, 8, al_at(bt, 2), None, None, None)
    )
    off2 = al_wrap((off1 + al_len(al_at(st_ty, 0))))
    callees = (
        xa_dw_all_inl_callees(xa_dwc_isort(map_keys(inlm)), inlm, {}, None)
        if (mapp(inlm) and (al_len(inlm) > 0))
        else None
    )
    ab = (
        ["", {}, al_at(st_ty, 2), None]
        if (callees is None)
        else xa_dw_abstract_subs_st(callees, lmap, off2, 0, al_at(st_ty, 2), None, None, None, {})
    )
    sr = xa_dw_subprogram_dies(fs, pm, vm, inlm, al_at(st_ty, 1), al_at(ab, 1), al_at(ab, 2), None)
    body = xa_dw_join(cons(
        cu,
        cons(al_at(bt, 0), cons(al_at(st_ty, 0), cons(al_at(ab, 0), append(head(sr), [xa_dw_u8(0)]))))
    ))
    hdr = xa_dw_join([xa_dw_u16(4), xa_dw_u32(0), xa_dw_u8(8)])
    return cons(xa_dw_join([xa_dw_u32(al_wrap((al_len(hdr) + al_len(body)))), hdr, body]), tail(sr))

# Maximal contiguous runs `(start . end)` of the records `fs` (ascending), keeping only those passing `keep`
# (0 = all, 1 = with a known line).
def xa_dw_runs(fs, keep, cur, acc):
    if (fs is None):
        return reverse((acc if (cur is None) else cons(cur, acc)))
    elif (al_num_eq(keep, 1) and al_num_eq(al_at(head(fs), 5), 0)):
        return xa_dw_runs(tail(fs), keep, None, (acc if (cur is None) else cons(cur, acc)))
    elif (pairp(cur) and al_num_eq(tail(cur), al_at(head(fs), 0))):
        return xa_dw_runs(tail(fs), keep, cons(head(cur), al_at(head(fs), 1)), acc)
    else:
        return xa_dw_runs(tail(fs), keep, cons(al_at(head(fs), 0), al_at(head(fs), 1)), (acc if (cur is None) else cons(cur, acc)))

# One `.debug_ranges` list: the CU's address ranges (absolute, base 0) and the end-of-list entry.
def xa_dw_ranges(runs, acc):
    if (runs is None):
        return xa_dw_join(reverse(cons(xa_dw_u64(0), cons(xa_dw_u64(0), acc))))
    else:
        return xa_dw_ranges(tail(runs), cons(xa_dw_u64(tail(head(runs))), cons(xa_dw_u64(head(head(runs))), acc)))

# One `.debug_aranges` set for the CU at `.debug_info` offset `cu-off` (header padded to 16 bytes), its
# `(address, length)` tuples and the terminator.
def xa_dw_aranges(runs, cu_off):
    tuples = xa_dw_aranges_tuples(runs, None)
    body = xa_dw_join([
        xa_dw_u16(2),
        xa_dw_u32(cu_off),
        xa_dw_u8(8),
        xa_dw_u8(0),
        xa_dw_u32(0),
        tuples,
        xa_dw_u64(0),
        xa_dw_u64(0)
    ])
    return (xa_dw_u32(al_len(body)) + body)

# `(address, length)` tuple bytes of the runs.
def xa_dw_aranges_tuples(runs, acc):
    if (runs is None):
        return xa_dw_join(reverse(acc))
    else:
        return xa_dw_aranges_tuples(tail(runs), cons((xa_dw_u64(head(head(runs))) + xa_dw_u64(al_wrap((tail(head(runs)) - head(head(runs)))))), acc))

# Bytes closing the current line sequence `st` (`(addr file line end)`): advance to its end, end_sequence.
def xa_dw_line_close(st):
    return xa_dw_join([xa_dw_u8(2), xa_dw_uleb(al_wrap((nth(3, st) - head(st)))), xa_dw_u8(0), xa_dw_uleb(1), xa_dw_u8(1)])

# Bytes of a row at `addr` for `file`:`line` given the open sequence `st` (nil to start one there).
def xa_dw_line_row_at(addr, file, line, st):
    file0 = (1 if (st is None) else nth(1, st))
    line0 = (1 if (st is None) else nth(2, st))
    return xa_dw_join([
        (
            xa_dw_join([xa_dw_u8(0), xa_dw_uleb(9), xa_dw_u8(2), xa_dw_u64(addr)])
            if (st is None)
            else (xa_dw_u8(2) + xa_dw_uleb(al_wrap((addr - head(st)))))
        ),
        ("" if al_num_eq(file0, file) else (xa_dw_u8(4) + xa_dw_uleb(file))),
        ("" if al_num_eq(line0, line) else (xa_dw_u8(3) + xa_dw_sleb(al_wrap((line - line0))))),
        xa_dw_u8(1)
    ])

# Bytes of the row for record `f` given the open sequence `st` (nil to start one at `f`).
def xa_dw_line_row(f, st):
    return xa_dw_line_row_at(al_at(f, 0), al_at(f, 4), al_at(f, 5), st)

# Statement rows `ss` (ascending `(addr . src)`) from the first one at or after `lo`.
def xa_dw_rows_from(ss, lo):
    if (pairp(ss) and (head(head(ss)) < lo)):
        return xa_dw_rows_from(tail(ss), lo)
    else:
        return ss

# Emit the statement rows of `ss` below `end` into the open sequence `st` (one row wherever the position moves to
# another line); returns `(remaining-rows st acc)`.
def xa_dw_stmt_rows(ss, end, st, acc):
    if ((ss is None) or (head(head(ss)) >= end)):
        return [ss, st, acc]
    else:
        a = head(head(ss))
        file = xa_dws_src_file(tail(head(ss)))
        line = xa_dws_src_line(tail(head(ss)))
        if ((a <= head(st)) or (al_num_eq(file, nth(1, st)) and al_num_eq(line, nth(2, st)))):
            return xa_dw_stmt_rows(tail(ss), end, st, acc)
        else:
            return xa_dw_stmt_rows(tail(ss), end, [a, file, line, nth(3, st)], cons(xa_dw_line_row_at(a, file, line, st), acc))

# Line-program rows for the records `fs` (ascending) and statement rows `ss`: one sequence per contiguous run of
# records with a known line, each record's definition row followed by its statement rows. `st` is nil outside a
# sequence, else `(addr file line end)`; returns the reversed list of byte strings.
def xa_dw_line_rows(fs, ss, st, acc):
    if ((fs is None) and (st is None)):
        return acc
    elif ((fs is None) or
        al_num_eq(al_at(head(fs), 5), 0) or
        (pairp(st) and (not al_num_eq(nth(3, st), al_at(head(fs), 0))))):
        if (st is None):
            return xa_dw_line_rows(tail(fs), ss, None, acc)
        else:
            return xa_dw_line_rows(fs, ss, None, cons(xa_dw_line_close(st), acc))
    else:
        f = head(fs)
        st1 = [al_at(f, 0), al_at(f, 4), al_at(f, 5), al_at(f, 1)]
        r = xa_dw_stmt_rows(xa_dw_rows_from(ss, al_wrap((al_at(f, 0) + 1))), al_at(f, 1), st1, cons(xa_dw_line_row(f, st), acc))
        return xa_dw_line_rows(tail(fs), head(r), head(tail(r)), nth(2, r))

# File-name entries of a line-program header (directory 0 = the compilation directory).
def xa_dw_line_files(paths, acc):
    if (paths is None):
        return xa_dw_join(reverse(cons(xa_dw_u8(0), acc)))
    else:
        return xa_dw_line_files(tail(paths), cons(xa_dw_join([xa_dw_cstr(head(paths)), xa_dw_uleb(0), xa_dw_uleb(0), xa_dw_uleb(0)]), acc))

# One `.debug_line` program (version 4): header with line base -5, line range 14, opcode base 13, no include
# directories and the source files `paths`, then the rows of `fs` and the statement rows `ss`.
def xa_dw_line(fs, paths, ss):
    fixed = xa_dwc_bytes(reverse([1, 1, 1, 251, 14, 13, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0]))
    hrest = (fixed + xa_dw_line_files(paths, None))
    prog = xa_dw_join(reverse(xa_dw_line_rows(fs, ss, None, None)))
    after_len = xa_dw_join([xa_dw_u16(4), xa_dw_u32(al_len(hrest)), hrest, prog])
    return (xa_dw_u32(al_len(after_len)) + after_len)

# The DWARF sections for the program CU (records `ufs`, statement rows `uss`, extra `#(pm vm inlm lmap loc-bytes structs)`
# or nil, displayed sources `usrcs`, directory `comp-dir`) and the runtime CU (records `rfs`, displayed sources
# `rsrcs`, directory `rt-comp-dir`): `#(info line ranges aranges loc str)`.
def xa_dw_debug_sections(ufs, uss, uext, usrcs, rfs, rsrcs, comp_dir, rt_comp_dir):
    l1 = xa_dw_line(ufs, usrcs, uss)
    l2 = xa_dw_line(rfs, rsrcs, None)
    u_runs = xa_dw_runs(ufs, 0, None, None)
    r_runs = xa_dw_runs(rfs, 0, None, None)
    rg1 = xa_dw_ranges(u_runs, None)
    i1r = xa_dw_cu_info(ufs, ("<unknown>" if (usrcs is None) else head(usrcs)), comp_dir, 0, 0, uext, xa_dw_strtab_new())
    i1 = head(i1r)
    i2r = xa_dw_cu_info(rfs, "<alien-runtime>", rt_comp_dir, al_len(rg1), al_len(l1), None, tail(i1r))
    i2 = head(i2r)
    return [
        (i1 + i2),
        (l1 + l2),
        (rg1 + xa_dw_ranges(r_runs, None)),
        (xa_dw_aranges(u_runs, 0) + xa_dw_aranges(r_runs, al_len(i1))),
        (al_at(uext, 4) if vecp(uext) else ""),
        xa_dw_strtab_bytes(tail(i2r))
    ]

# Section record constructor.
def xa_dw_sec(name, type_, flags, addr, off, size, link, info, align, entsize, data):
    return [name, type_, flags, addr, off, size, link, info, align, entsize, data]

# `.shstrtab` bytes and the name offset of each section, in order: `(bytes . offsets)`.
def xa_dw_shstrtab(secs, pos, parts, offs):
    if (secs is None):
        return cons(xa_dw_join(reverse(parts)), reverse(offs))
    else:
        nm = xa_dw_cstr(al_at(head(secs), 0))
        return xa_dw_shstrtab(tail(secs), al_wrap((pos + al_len(nm))), cons(nm, parts), cons(pos, offs))

# One 64-byte section header.
def xa_dw_shdr(sec, name_off):
    return xa_dw_join([
        xa_dw_u32(name_off),
        xa_dw_u32(al_at(sec, 1)),
        xa_dw_u64(al_at(sec, 2)),
        xa_dw_u64(al_at(sec, 3)),
        xa_dw_u64(al_at(sec, 4)),
        xa_dw_u64(al_at(sec, 5)),
        xa_dw_u32(al_at(sec, 6)),
        xa_dw_u32(al_at(sec, 7)),
        xa_dw_u64(al_at(sec, 8)),
        xa_dw_u64(al_at(sec, 9))
    ])

# Place the data of appended sections from file offset `pos`: returns `(blob . placed-secs)` where blob is the
# padded bytes to append and every appended section has its final offset and size.
def xa_dw_place(secs, pos, parts, acc):
    if (secs is None):
        return cons(xa_dw_join(reverse(parts)), reverse(acc))
    else:
        s = head(secs)
        if (al_at(s, 10) is None):
            return xa_dw_place(tail(secs), pos, parts, cons(s, acc))
        else:
            pad = xa_dw_pad(pos, al_at(s, 8))
            off = al_wrap((pos + al_len(pad)))
            d = al_at(s, 10)
            return xa_dw_place(tail(secs), al_wrap((off + al_len(d))), cons(d, cons(pad, parts)), cons(
                xa_dw_sec(al_at(s, 0), al_at(s, 1), al_at(s, 2), al_at(s, 3), off, al_len(d), al_at(s, 6), al_at(s, 7), al_at(s, 8), al_at(s, 9), None),
                acc
            ))

# Section header table bytes for placed sections with their `.shstrtab` name offsets.
def xa_dw_shdrs(secs, offs, acc):
    if (secs is None):
        return xa_dw_join(reverse(acc))
    else:
        return xa_dw_shdrs(tail(secs), tail(offs), cons(xa_dw_shdr(head(secs), head(offs)), acc))

# `.symtab` and `.strtab` for local function symbols `(name addr size)` in section `shndx`: `(symtab . strtab)`.
def xa_dw_symtab(syms, shndx, pos, sparts, nparts):
    if (syms is None):
        return cons(xa_dw_join(reverse(sparts)), xa_dw_join(reverse(nparts)))
    else:
        s = head(syms)
        nm = xa_dw_cstr(nth(0, s))
        ent = xa_dw_join([
            xa_dw_u32(pos),
            xa_dw_u8(2),
            xa_dw_u8(0),
            xa_dw_u16(shndx),
            xa_dw_u64(nth(1, s)),
            xa_dw_u64(nth(2, s))
        ])
        return xa_dw_symtab(tail(syms), shndx, al_wrap((pos + al_len(nm))), cons(ent, sparts), cons(nm, nparts))

# Function symbols of the records: one per label (aliases share an address), user functions named by source name.
def xa_dw_fn_syms(fs, acc):
    if (fs is None):
        return reverse(acc)
    else:
        f = head(fs)
        return xa_dw_fn_syms(tail(fs), (
            cons([al_at(f, 2), al_at(f, 0), al_wrap((al_at(f, 1) - al_at(f, 0)))], acc)
            if al_truthy(al_at(f, 3))
            else xa_dw_label_syms(al_at(f, 7), al_at(f, 0), al_wrap((al_at(f, 1) - al_at(f, 0))), acc)
        ))

# One symbol per label of a non-user function.
def xa_dw_label_syms(lbls, addr, size, acc):
    if (lbls is None):
        return acc
    else:
        return xa_dw_label_syms(tail(lbls), addr, size, cons([head(lbls), addr, size], acc))

# Patch the section-table fields of the ELF header of `img` (e_shoff, e_shentsize 64, e_shnum, e_shstrndx).
def xa_dw_patch_ehdr(img, shoff, shnum, shstrndx):
    return xa_dw_join([
        al_sub(img, 0, 40),
        xa_dw_u64(shoff),
        al_sub(img, 48, 58),
        xa_dw_u16(64),
        xa_dw_u16(shnum),
        xa_dw_u16(shstrndx),
        al_sub(img, 64, al_len(img))
    ])

# Append the sections to the image: lay out the appended data after the last image byte, the section header table
# after it (8-aligned), and patch the ELF header to point at the table. The last section must be `.shstrtab`.
def xa_dw_assemble(img, secs0):
    names = xa_dw_shstrtab(secs0, 0, None, None)
    secs1 = append(xa_dw_butlast(secs0, None), [xa_dw_set_data(xa_dw_last(secs0), head(names))])
    pl = xa_dw_place(secs1, al_len(img), None, None)
    endpos = al_wrap((al_len(img) + al_len(head(pl))))
    pad = xa_dw_pad(endpos, 8)
    shoff = al_wrap((endpos + al_len(pad)))
    table = xa_dw_shdrs(tail(pl), tail(names), None)
    return xa_dw_join([xa_dw_patch_ehdr(img, shoff, al_len(secs1), al_wrap((al_len(secs1) - 1))), head(pl), pad, table])

# All but the last element of a list.
def xa_dw_butlast(xs, acc):
    if ((xs is None) or (tail(xs) is None)):
        return reverse(acc)
    else:
        return xa_dw_butlast(tail(xs), cons(head(xs), acc))

# Last element of a non-empty list.
def xa_dw_last(xs):
    if (tail(xs) is None):
        return head(xs)
    else:
        return xa_dw_last(tail(xs))

# Copy of a section record with new appended data.
def xa_dw_set_data(s, d):
    return xa_dw_sec(al_at(s, 0), al_at(s, 1), al_at(s, 2), al_at(s, 3), al_at(s, 4), al_at(s, 5), al_at(s, 6), al_at(s, 7), al_at(s, 8), al_at(s, 9), d)

# Bytes of one packed scalar chunk: a raw string, a negative zero run, or a word whose top byte holds its length.
def xa_dw_word_str(ch):
    if stringp(ch):
        return ch
    elif (ch < 0):
        return xa_dw_zeros(al_wrap((0 - ch)))
    else:
        n = (ch >> 56)
        return al_sub((bytes_u64((ch & 72057594037927935))), 0, n)

# Bytes of a parallel-chunk vector: its packed words with the patched relocation words spliced in index order.
def xa_dw_pvec_str(pv, plen, rv, rlen, pi, ri, acc):
    if (pi >= plen):
        return xa_dw_join(reverse(acc))
    else:
        hit = (al_bool((ri < rlen)) and al_bool(al_num_eq(pi, al_vec_ref(rv, ri))))
        w = (al_vec_ref(rv, al_wrap((ri + 1))) if al_truthy(hit) else al_vec_ref(pv, pi))
        return xa_dw_pvec_str(pv, plen, rv, rlen, al_wrap((pi + 1)), (al_wrap((ri + 2)) if al_truthy(hit) else ri), cons(xa_dw_word_str(w), acc))

# Bytes of any chunk form of the packed ELF writer.
def xa_dw_chunk_str(ch):
    if vecp(ch):
        return xa_dw_pvec_str(al_at(ch, 0), al_len(al_at(ch, 0)), al_at(ch, 1), al_len(al_at(ch, 1)), 0, 0, None)
    else:
        return xa_dw_word_str(ch)

# Flatten a forward chunk list in blocks of 1024 chunks, so no list ever holds one string per image byte.
def xa_dw_flatten(chunks, blk, nblk, done):
    if (chunks is None):
        return xa_dw_join(reverse((done if (blk is None) else cons(xa_dw_join(reverse(blk)), done))))
    elif (nblk >= 1024):
        return xa_dw_flatten(chunks, None, 0, cons(xa_dw_join(reverse(blk)), done))
    else:
        return xa_dw_flatten(tail(chunks), cons(xa_dw_chunk_str(head(chunks)), blk), al_wrap((nblk + 1)), done)

# ELF finisher of every M4b x86-64 codegen path: an ordinary build gets `xa-stream-finish-elf-opts` unchanged; a
# module flagged `:dbg` gets `#(xa-dwarf-capture layout funs ftypes dbg-ctx)` instead, carrying the finisher's
# layout, function table, type table, and `:dbg` metadata up to `xa-compile-air-m4b-elf-dbg`.
def xa_dwarf_finish_elf(cmod, sst, rtdata, udata, note_desc):
    if (xa_cmod_xcmdbg(cmod) is None):
        return xa_stream_finish_elf_opts(sst, rtdata, udata, 0, note_desc)
    else:
        return [
            sym("xa-dwarf-capture"),
            xa_stream_finish_elf_parts(sst, rtdata, udata, 0, note_desc),
            xa_cmod_xcmfuns(cmod),
            (lambda tt: (head(tt) if pairp(tt) else None))(xa_cmod_typtbl(cmod)),
            xa_cmod_xcmdbg(cmod)
        ]

# The user-code records (`want` t) or the other records (`want` nil), in order.
def xa_dw_filter_user(fs, want, acc):
    if (fs is None):
        return reverse(acc)
    else:
        return xa_dw_filter_user(tail(fs), want, (cons(head(fs), acc) if al_eq(al_eq(al_at(head(fs), 3), True), want) else acc))

# `(code-offset length seed-kind)` CFI inputs of the records, offsets relative to the code start `lo`.
def xa_dw_cfi_funcs(fs, lo, acc):
    if (fs is None):
        return reverse(acc)
    else:
        f = head(fs)
        return xa_dw_cfi_funcs(tail(fs), lo, cons([al_wrap((al_at(f, 0) - lo)), al_wrap((al_at(f, 1) - al_at(f, 0))), al_at(f, 6)], acc))

# True when `[off + p, off + p + 10)` of `s` is `push rbx; push rbp; push r12; push r13; push r14; push r15`.
def xa_dw_x64_ffi_pro_p(s, off, fnlen, p):
    return (
        al_bool((al_wrap((p + 10)) <= fnlen)) and
        (
            al_bool(al_num_eq(al_at(s, al_wrap((off + p))), 83)) and
            (
                al_bool(al_num_eq(al_at(s, al_wrap((off + al_wrap((p + 1))))), 85)) and
                (
                    al_bool(al_num_eq(al_at(s, al_wrap((off + al_wrap((p + 2))))), 65)) and
                    (
                        al_bool(al_num_eq(al_at(s, al_wrap((off + al_wrap((p + 3))))), 84)) and
                        (
                            al_bool(al_num_eq(al_at(s, al_wrap((off + al_wrap((p + 4))))), 65)) and
                            (
                                al_bool(al_num_eq(al_at(s, al_wrap((off + al_wrap((p + 5))))), 85)) and
                                (
                                    al_bool(al_num_eq(al_at(s, al_wrap((off + al_wrap((p + 6))))), 65)) and
                                    (
                                        al_bool(al_num_eq(al_at(s, al_wrap((off + al_wrap((p + 7))))), 86)) and
                                        (
                                            al_bool(al_num_eq(al_at(s, al_wrap((off + al_wrap((p + 8))))), 65)) and
                                            al_bool(al_num_eq(al_at(s, al_wrap((off + al_wrap((p + 9))))), 87))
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

# Find the offset of the x86-64 6-push C-ABI trampoline prologue in `evs`, or -1.
def xa_dw_x64_ffi_find_pro(s, off, fnlen, evs):
    if (evs is None):
        return -1
    elif al_truthy((
        lambda p:
            (
                xa_dw_x64_ffi_pro_p(s, off, fnlen, p)
                if al_num_eq(xa_dwc_pk_kind(tail(head(evs))), 1)
                else None
            )
    )(head(head(evs)))):
        return head(head(evs))
    else:
        return xa_dw_x64_ffi_find_pro(s, off, fnlen, tail(evs))

# Bit (0..4) in the 5-bit C callee-saved mask for x86-64 hardware reg `r` (`rbx/r12..r15`), or -1.
def xa_dw_x64_ffi_bit(r):
    if al_num_eq(r, 3):
        return 1
    elif al_num_eq(r, 12):
        return 2
    elif al_num_eq(r, 13):
        return 4
    elif al_num_eq(r, 14):
        return 8
    elif al_num_eq(r, 15):
        return 16
    else:
        return 0

# Merge two `(cfa-st . cmask)` states with the same strong/weak priority as `xa-dwc-merge`.
def xa_dw_x64_ffi_merge(old, new):
    if (old is None):
        return new
    elif (new is None):
        return old
    else:
        ow = xa_dwc_st_weak_p(head(old))
        nw = xa_dwc_st_weak_p(head(new))
        if (al_truthy(nw) and (not al_truthy(ow))):
            return old
        elif (al_truthy(ow) and (not al_truthy(nw))):
            return new
        else:
            return cons(xa_dwc_merge(head(old), head(new)), (tail(old) & tail(new)))

# Update fallback `body` state `(cfa-st . cmask)` for unreached catch-handler blocks.
def xa_dw_x64_ffi_body(in_, body):
    c = head(in_)
    if (xa_dwc_st_fp(c) < 0):
        return body
    elif ((not al_num_eq(tail(body), 0)) and al_num_eq(tail(in_), 0)):
        return body
    elif (not al_truthy(xa_dwc_st_weak_p(c))):
        return cons(xa_dwc_st_strip(c), tail(in_))
    elif (xa_dwc_st_fp(head(body)) < 0):
        return cons(xa_dwc_st_strip(c), tail(in_))
    else:
        return body

# Emit `DW_CFA_offset` / `DW_CFA_restore` diffs between `prev-cm` and `cur-cm` for `rbx/r12..r15`.
def xa_dw_x64_ffi_emit_cm(prev_cm, cur_cm, specs, ops):
    if (specs is None):
        return ops
    else:
        sp = head(specs)
        b = nth(0, sp)
        was = al_bool((not al_num_eq((prev_cm & b), 0)))
        now = al_bool((not al_num_eq((cur_cm & b), 0)))
        ops1 = (ops if al_eq(was, now) else (xa_dwc_uleb(nth(2, sp), cons((128 | nth(1, sp)), ops)) if al_truthy(now) else cons((192 | nth(1, sp)), ops)))
        return xa_dw_x64_ffi_emit_cm(prev_cm, cur_cm, tail(specs), ops1)

# Emit CFI rule + C callee-saved register changes from `(prev-r . prev-cm)` to `(cur-r . cur-cm)`.
def xa_dw_x64_ffi_emit_rule(prev_r, prev_cm, cur_r, cur_cm, ops):
    specs = [[1, 3, 2], [2, 12, 4], [4, 13, 5], [8, 14, 6], [16, 15, 7]]
    cm2 = (0 if al_num_eq(cur_r, 0) else cur_cm)
    o1 = (ops if al_num_eq(prev_r, cur_r) else xa_dwc_emit_rule(prev_r, cur_r, ops, None, None))
    return xa_dw_x64_ffi_emit_cm(prev_cm, cm2, specs, o1)

# Record a branch edge `(cfa . cmask)` into `pending` map: `(pending1 . changed-p)`.
def xa_dw_x64_ffi_edge(pending, ev, fnlen, p, out):
    tg = xa_dwc_ev_target(ev, fnlen, None)
    if (tg < 0):
        return cons(pending, None)
    else:
        ov = pending.get(tg)
        nv = xa_dw_x64_ffi_merge(ov, out)
        if al_equal(ov, nv):
            return cons(pending, None)
        else:
            return cons(map_put(pending, tg, nv), al_bool((tg <= p)))

# One forward CFI sweep over an x86-64 C-ABI FFI wrapper: `#(ops pending changed)`.
def xa_dw_x64_ffi_sweep(pts, evs, all, pending, fnlen, pro, cur, prev_r, prev_cm, loc, body, changed, ops):
    if (pts is None):
        return [ops, pending, changed]
    else:
        p = head(pts)
        in0 = xa_dw_x64_ffi_merge(cur, pending.get(p))
        in_ = (cons(xa_dwc_st_weak(head(body)), tail(body)) if (in0 is None) else in0)
        rule = xa_dwc_rule(head(in_))
        cm = (0 if al_num_eq(rule, 0) else tail(in_))
        moved = (al_bool((not al_num_eq(rule, prev_r))) or al_bool((not al_num_eq(cm, prev_cm))))
        ops2 = (
            xa_dw_x64_ffi_emit_rule(prev_r, prev_cm, rule, cm, xa_dwc_emit_advance(al_wrap((p - loc)), ops))
            if al_truthy(moved)
            else ops
        )
        body2 = xa_dw_x64_ffi_body(in_, body)
        if (not (pairp(evs) and al_num_eq(head(head(evs)), p))):
            return xa_dw_x64_ffi_sweep(tail(pts), evs, all, pending, fnlen, pro, in_, rule, cm, (p if al_truthy(moved) else loc), body2, changed, ops2)
        else:
            pk = tail(head(evs))
            kind = xa_dwc_pk_kind(pk)
            arg = xa_dwc_pk_arg(pk)
            cfa1 = xa_dwc_step_ev(head(in_), pk, kind, tail(evs), all, fnlen, None)
            bit = xa_dw_x64_ffi_bit(arg)
            exp_sp = (16 if al_num_eq(arg, 3) else (32 if al_num_eq(arg, 12) else (40 if al_num_eq(arg, 13) else (48 if al_num_eq(arg, 14) else (56 if al_num_eq(arg, 15) else -1)))))
            cm1 = ((tail(in_) | bit) if (al_num_eq(kind, 1) and
                (p >= pro) and
                (p < al_wrap((pro + 10))) and
                (not al_num_eq(bit, 0)) and
                al_num_eq(xa_dwc_st_sp(cfa1), exp_sp)) else ((tail(in_) & (bit ^ 31)) if (al_num_eq(kind, 2) and (not al_num_eq(bit, 0))) else tail(in_)))
            out = cons(cfa1, cm1)
            rec = xa_dw_x64_ffi_edge(pending, head(evs), fnlen, p, out)
            cur2 = (None if al_truthy(xa_dwc_path_end_p(kind)) else (cons(xa_dwc_st_weak(cfa1), cm1) if al_num_eq(kind, 18) else out))
            return xa_dw_x64_ffi_sweep(tail(pts), tail(evs), all, head(rec), fnlen, pro, cur2, rule, cm, (p if al_truthy(moved) else loc), body2, (changed if al_truthy(changed) else tail(rec)), ops2)

# Fixed-point wrapper for `xa-dw-x64-ffi-sweep` (at most `left` iterations).
def xa_dw_x64_ffi_fix(pts, evs, pending, fnlen, pro, seed, left):
    r = xa_dw_x64_ffi_sweep(pts, evs, evs, pending, fnlen, pro, seed, xa_dwc_rule_entry(None), 0, 0, seed, None, None)
    if (not al_truthy(al_at(r, 2))):
        if (al_at(r, 0) is None):
            return [0]
        else:
            return al_at(r, 0)
    elif (left <= 0):
        return None
    else:
        return xa_dw_x64_ffi_fix(pts, evs, al_at(r, 1), fnlen, pro, seed, al_wrap((left - 1)))

# Reversed CFI instructions for an x86-64 `export-c` / `ffi-callback` wrapper `[off, off+fnlen)`, or nil if not one.
def xa_dw_x64_ffi_fn_ops(s, off, fnlen):
    dec = xa_dwc_fn_decode(s, off, al_wrap((off + fnlen)), off, None, None)
    evs = (reverse(tail(dec)) if al_truthy(head(dec)) else None)
    pro = (-1 if (evs is None) else xa_dw_x64_ffi_find_pro(s, off, fnlen, evs))
    if (pro < 0):
        return None
    else:
        tgts = xa_dwc_dedup(xa_dwc_isort(xa_dwc_fn_targets(evs, fnlen, None, None)), -1, None)
        if (not al_truthy(xa_dwc_fn_check_targets(s, off, al_wrap((off + fnlen)), off, tgts, None))):
            return None
        else:
            pts = xa_dwc_dedup(xa_dwc_merge_asc(cons(0, xa_dwc_ev_points(evs, fnlen, None)), tgts, None), -1, None)
            return xa_dw_x64_ffi_fix(pts, evs, {}, fnlen, pro, cons(xa_dwc_st_entry(), 0), 8)

# Reversed CFI instructions for one function, using FFI C callee-saved CFI for `export-c` / `ffi-callback` wrappers;
# a precomputed op list in the seed slot (a Wave 4A-1 leaf fast body's descriptor-driven CFI) is used as is.
def xa_dw_fn_ops(s, off, fnlen, seed_kind, a64):
    if pairp(seed_kind):
        return seed_kind
    elif (al_num_eq(seed_kind, 0) and (fnlen > 0)):
        ffi = (xa_dwa_ffi_fn_ops(s, off, fnlen) if al_truthy(a64) else xa_dw_x64_ffi_fn_ops(s, off, fnlen))
        if (not (ffi is None)):
            return ffi
        else:
            return xa_dwc_fn_ops(s, off, fnlen, seed_kind, a64)
    else:
        return xa_dwc_fn_ops(s, off, fnlen, seed_kind, a64)

# Build `.debug_frame` FDEs using `xa-dw-fn-ops`: `#(fde-bytes count failed relocs)`.
def xa_dw_frames_loop(s, base, funcs, pos, acc, rel, nf, nbad, a64):
    if (funcs is None):
        return [("" if (acc is None) else bytes_concat(reverse(acc))), nf, nbad, reverse(rel)]
    else:
        f = head(funcs)
        off = nth(0, f)
        flen = nth(1, f)
        ops = (None if (flen <= 0) else xa_dw_fn_ops(s, off, flen, nth(2, f), a64))
        if (ops is None):
            return xa_dw_frames_loop(s, base, tail(funcs), pos, acc, rel, nf, (nbad if (flen <= 0) else al_wrap((nbad + 1))), a64)
        else:
            fde = xa_dwc_fde(al_wrap((base + off)), flen, ops)
            return xa_dw_frames_loop(s, base, tail(funcs), al_wrap((pos + al_len(fde))), cons(fde, acc), cons(cons(al_wrap((pos + 8)), off), rel), al_wrap((nf + 1)), nbad, a64)

# Assemble `.debug_frame` (including C callee-saved CFI for FFI wrappers): `#(section fde-count failed-count loc-relocs)`.
def xa_dw_debug_frame(s, base, funcs, a64):
    cie = xa_dwc_cie(a64)
    r = xa_dw_frames_loop(s, base, funcs, al_len(cie), None, None, 0, 0, a64)
    return [bytes_concat([cie, al_at(r, 0)]), al_at(r, 1), al_at(r, 2), al_at(r, 3)]

# Assemble `.eh_frame` CIE (version 1, augmentation `"zR"`, FDE encoding `DW_EH_PE_pcrel | DW_EH_PE_sdata4` = 0x1b).
def xa_dw_eh_cie(a64):
    body = reverse(
        (
            [0, 0, 0, 0, 1, 122, 82, 0, 4, 120, 30, 1, 27, 12, 31, 0, 8, 30]
            if al_truthy(a64)
            else [0, 0, 0, 0, 1, 122, 82, 0, 1, 120, 16, 1, 27, 12, 7, 8, 144, 1]
        )
    )
    n = al_wrap((4 + al_len(body)))
    padded = xa_dwc_pad8(n, body)
    total = al_wrap((n + al_wrap((al_len(padded) - al_len(body)))))
    return xa_dwc_bytes(append(padded, xa_dwc_uint(al_wrap((total - 4)), 4, None)))

# One `.eh_frame` FDE (self-relative `cie-ptr`, 4-byte PC-relative `pc_begin` zeroed for RELA, 4-byte `flen`, aug len 0).
def xa_dw_eh_fde(cie_ptr, flen, ops):
    n = al_wrap((17 + al_len(ops)))
    pad = (al_wrap((8 - (n & 7))) & 7)
    hdr = xa_dwc_uint(
        0,
        1,
        xa_dwc_uint(
            flen,
            4,
            xa_dwc_uint(0, 4, xa_dwc_uint(cie_ptr, 4, xa_dwc_uint(al_wrap((al_wrap((n + pad)) - 4)), 4, None)))
        )
    )
    return xa_dwc_bytes(xa_dwc_pad8(n, append(ops, hdr)))

# Build `.eh_frame` FDEs using `xa-dw-fn-ops`: `#(fde-bytes count failed pc32-relocs)`.
def xa_dw_eh_frames_loop(s, funcs, pos, acc, rel, nf, nbad, a64):
    if (funcs is None):
        return [("" if (acc is None) else bytes_concat(reverse(acc))), nf, nbad, reverse(rel)]
    else:
        f = head(funcs)
        off = nth(0, f)
        flen = nth(1, f)
        ops = (None if (flen <= 0) else xa_dw_fn_ops(s, off, flen, nth(2, f), a64))
        if (ops is None):
            return xa_dw_eh_frames_loop(s, tail(funcs), pos, acc, rel, nf, (nbad if (flen <= 0) else al_wrap((nbad + 1))), a64)
        else:
            fde = xa_dw_eh_fde(al_wrap((pos + 4)), flen, ops)
            return xa_dw_eh_frames_loop(s, tail(funcs), al_wrap((pos + al_len(fde))), cons(fde, acc), cons([al_wrap((pos + 8)), 2, sym("text"), off], rel), al_wrap((nf + 1)), nbad, a64)

# Assemble `.eh_frame` for ELF64 relocatable objects (Linux and Android): `#(section fde-count failed-count pc32-relocs)`.
def xa_dw_eh_frame(s, funcs, a64):
    cie = xa_dw_eh_cie(a64)
    r = xa_dw_eh_frames_loop(s, funcs, al_len(cie), None, None, 0, 0, a64)
    return [bytes_concat([cie, al_at(r, 0)]), al_at(r, 1), al_at(r, 2), al_at(r, 3)]

# Section list of a `-g` static ELF: headers over the image's .text/.data/.bss, then the DWARF sections `dw`
# (`#(info line ranges aranges)`), CFI, `.symtab`/`.strtab` and `.shstrtab` (filled in by `xa-dw-assemble`).
# `lay` is `#(code-off code-end data-off data-size data-memsize data-vaddr)`, vbase 0x400000.
def xa_dw_elf_sections(lay, dw, fs, frames):
    codeoff = al_at(lay, 0)
    dataoff = al_at(lay, 2)
    datasz = al_at(lay, 3)
    dva = al_at(lay, 5)
    vb = 4194304
    syms = xa_dw_fn_syms(fs, None)
    st = xa_dw_symtab(syms, 1, 1, [xa_dw_zeros(24)], [xa_dw_u8(0)])
    return [
        xa_dw_sec("", 0, 0, 0, 0, 0, 0, 0, 0, 0, None),
        xa_dw_sec(".text", 1, 6, al_wrap((vb + codeoff)), codeoff, al_wrap((al_at(lay, 1) - codeoff)), 0, 0, 32, 0, None),
        xa_dw_sec(".data", 1, 3, dva, dataoff, datasz, 0, 0, 16, 0, None),
        xa_dw_sec(".bss", 8, 3, al_wrap((dva + datasz)), al_wrap((dataoff + datasz)), al_wrap((al_at(lay, 4) - datasz)), 0, 0, 16, 0, None),
        xa_dw_sec(".debug_abbrev", 1, 0, 0, 0, 0, 0, 0, 1, 0, xa_dw_abbrev()),
        xa_dw_sec(".debug_info", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 0)),
        xa_dw_sec(".debug_line", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 1)),
        xa_dw_sec(".debug_ranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 2)),
        xa_dw_sec(".debug_aranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 3)),
        xa_dw_sec(".debug_frame", 1, 0, 0, 0, 0, 0, 0, 8, 0, frames),
        xa_dw_sec(".debug_loc", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 4)),
        xa_dw_sec(".debug_str", 1, 48, 0, 0, 0, 0, 0, 1, 1, al_at(dw, 5)),
        xa_dw_sec(".symtab", 2, 0, 0, 0, 0, 13, al_wrap((al_len(syms) + 1)), 8, 24, head(st)),
        xa_dw_sec(".strtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, tail(st)),
        xa_dw_sec(".shstrtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, "")
    ]

# Build the `-g` ELF from a capture: the unchanged image (its header's section-table fields aside) followed by the
# debug sections. `dbg` is `(comp-dir (program-sources ...) (runtime-sources ...) ((old . new) ...) runtime-root)`,
# main program source first (see `xa-dw-display`); `a64` selects AArch64 code (CFI decoder and registers).
# !caps: (!fs-ro !try)
def xa_dwarf_elf_from_capture(cap, dbg, a64):
    parts = al_at(cap, 1)
    funs = al_at(cap, 2)
    usrcs = nth(1, dbg)
    rsrcs = nth(2, dbg)
    img = xa_dw_flatten(tail(al_at(parts, 0)), None, 0, None)
    tbl = al_at(parts, 1)
    codeoff = (xa_elf_air_jit_code_off() if al_truthy(al_at(parts, 6)) else xa_elf_code_off())
    lo = al_wrap((4194304 + codeoff))
    hi = al_wrap((4194304 + al_at(parts, 2)))
    lmap = xa_dw_code_labels(map_keys(tbl), tbl, lo, hi, {})
    sc = xa_dw_scan_sources(usrcs)
    ctx = [
        lmap,
        xa_dw_fid_names((None if (funs is None) else map_keys(funs)), funs, {}),
        xa_dw_lam_owners(map_keys(tbl), {}),
        al_at(sc, 0),
        al_at(sc, 1),
        xa_dw_scan_rt_sources(rsrcs, 1, {}, a64),
        al_wrap((al_len(rsrcs) + 1))
    ]
    fs = xa_dw_fill_lines(xa_dw_fn_records(xa_dwc_isort(map_keys(lmap)), hi, ctx, None), al_at(sc, 2))
    frames = xa_dw_debug_frame(al_sub(img, codeoff, al_at(parts, 2)), lo, xa_dw_cfi_funcs(fs, lo, None), a64)
    disp = xa_dw_display(dbg)
    ufs = xa_dw_filter_user(fs, True, None)
    dctx = (al_at(cap, 4) if (al_len(cap) > 4) else None)
    inl_map = (
        al_at(al_at(dctx, 3), 1)
        if (vecp(dctx) and (al_len(dctx) > 3) and vecp(al_at(dctx, 3)))
        else None
    )
    fn_locs = (al_at(dctx, 4) if (vecp(dctx) and (al_len(dctx) > 4)) else None)
    vstarts = xa_dws_var_starts(map_keys(tbl), tbl, lo, hi, {})
    jts = xa_dwl_jt_addrs(map_keys(tbl), tbl, lo, hi, None)
    inlm = xa_dws_inline_spans(tbl, inl_map, ufs, lo, hi)
    va = xa_dwl_cu_all(
        ufs,
        funs,
        (al_at(cap, 3) if (al_len(cap) > 3) else None),
        img,
        4194304,
        fn_locs,
        vstarts,
        jts,
        a64,
        None,
        {},
        {},
        0,
        None,
        None
    )
    uext = [al_at(va, 0), al_at(va, 1), inlm, al_at(sc, 0), al_at(va, 2), xa_dw_scan_structs(usrcs)]
    dw = xa_dw_debug_sections(ufs, xa_dws_label_rows(tbl, lo, hi), uext, al_at(disp, 1), xa_dw_filter_user(fs, None, None), append(al_at(disp, 3), ["<alien-runtime>"]), al_at(disp, 0), al_at(disp, 2))
    lay = [
        codeoff,
        al_at(parts, 2),
        al_at(parts, 3),
        al_at(parts, 4),
        al_at(parts, 5),
        (al_at(parts, 7) if (al_len(parts) > 7) else al_wrap((4194304 + al_at(parts, 3))))
    ]
    return xa_dw_assemble(img, xa_dw_elf_sections(lay, dw, fs, al_at(frames, 0)))

# `-g` twin of `xa-compile-air-m4b-elf-full-prof`: compiles exactly as it does, with the module flagged `:dbg`,
# then appends DWARF 4 debug info, CFI and a symbol table to the unchanged image. `dbg` is the source description
# of `xa-dwarf-elf-from-capture`; the result is the finished ELF as one byte string.
# !caps: (!jit !io !fs-ro !try)
def xa_compile_air_m4b_elf_dbg(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, dbg):
    hd = xa_air_prep_cmod_head(
        forms,
        caps_str,
        shk,
        prof,
        pure,
        o2,
        contracts,
        trace_fn,
        True,
        xa_air_cli_tc_mode(),
        None,
        None,
        None
    )
    mod1c = xa_cmod_upd(al_at(hd, 0), _dbg, xa_dws_ctx(nth(1, dbg)))
    cap = xa_air_m4b_elf_from_prep(mod1c, al_at(hd, 1), o2, prof)
    if (vecp(cap) and al_eq(al_at(cap, 0), sym("xa-dwarf-capture"))):
        return xa_dwarf_elf_from_capture(cap, dbg, None)
    else:
        raise RuntimeError("-g: internal error: the M4b pipeline dropped the debug-info request")

