# [Alien pure view (python) | 228 fns, 0 structs | 0 effectful]
# effects: pmap=1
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Parses an S-expression scalar or (v/vec elem lanes) vector type into canonical AIR representation.
def xa_air_parse_type(form):
    if symbolp(form):
        s = symbol_to_string(form)
        if al_truthy(xa_air_type_valid_p(s)):
            return xa_air_ok(s)
        else:
            return xa_air_err(("air-parse: invalid type " + s))
    elif stringp(form):
        if al_truthy(xa_air_type_valid_p(form)):
            return xa_air_ok(form)
        else:
            return xa_air_err(("air-parse: invalid type " + form))
    elif (pairp(form) and al_truthy(xa_air_proper_list_p(form)) and al_equal(xa_list_len(form), 3)):
        hd = xa_air_ident_str(head(form))
        el = xa_air_ident_str(nth(1, form))
        lanes = nth(2, form)
        if ((al_equal(hd, "v") or al_equal(hd, "vec")) and stringp(el)):
            vty = [sym("vec"), el, lanes]
            if al_truthy(xa_air_type_valid_p(vty)):
                return xa_air_ok(vty)
            else:
                return xa_air_err("air-parse: invalid vector type")
        else:
            return xa_air_err("air-parse: invalid type form")
    else:
        return xa_air_err("air-parse: invalid type form")

# Parses an S-expression refinement fact (fix, kind, tag, range, len-of, len-is, len-class, the W13-C claims
# `len-lin` / `shape`, etc.) with domain validation; the internal `cert` wrapper is rejected.
def xa_air_parse_fact(form):
    if symbolp(form):
        s = symbol_to_string(form)
        if al_truthy(xa_air_fact_valid_p(s)):
            return xa_air_ok(s)
        else:
            return xa_air_err(("air-parse: invalid fact " + s))
    elif stringp(form):
        if al_truthy(xa_air_fact_valid_p(form)):
            return xa_air_ok(form)
        else:
            return xa_air_err(("air-parse: invalid fact " + form))
    elif (pairp(form) and al_truthy(xa_air_proper_list_p(form))):
        hd = xa_air_ident_str(head(form))
        n = xa_list_len(form)
        if (al_equal(hd, "kind") and al_equal(n, 2)):
            k = xa_air_ident_str(nth(1, form))
            if (stringp(k) and (al_equal(k, "list") or (not (xa_air_kind_info(k) is None)))):
                return xa_air_ok(["kind", k])
            else:
                return xa_air_err("air-parse: invalid kind in fact")
        elif (al_equal(hd, "tag") and al_equal(n, 2)):
            tg = nth(1, form)
            if (numberp(tg) and (tg >= 0) and (tg <= 7)):
                return xa_air_ok(["tag", tg])
            else:
                return xa_air_err("air-parse: invalid tag in fact")
        elif (al_equal(hd, "range") and al_equal(n, 3)):
            lo = nth(1, form)
            hi = nth(2, form)
            if (numberp(lo) and numberp(hi) and (lo <= hi)):
                return xa_air_ok(["range", lo, hi])
            else:
                return xa_air_err("air-parse: invalid range in fact")
        elif (al_equal(hd, "len-of") and al_equal(n, 2)):
            vn = xa_air_val_ident_str(nth(1, form))
            if stringp(vn):
                return xa_air_ok(["len-of", vn])
            else:
                return xa_air_err("air-parse: invalid len-of in fact")
        elif ((al_equal(hd, "len-is") or al_equal(hd, "len-class")) and al_equal(n, 2)):
            f = [hd, (nth(1, form) if al_equal(hd, "len-is") else xa_air_ident_str(nth(1, form)))]
            if al_truthy(xa_air_fact_valid_p(f)):
                return xa_air_ok(f)
            else:
                return xa_air_err(("air-parse: invalid " + (hd + " in fact")))
        elif (al_equal(hd, "len-lin") or al_equal(hd, "shape") or al_equal(hd, "cert")):
            return xa_air_wproof_parse_fact(hd, form)
        else:
            return xa_air_err("air-parse: invalid fact form")
    else:
        return xa_air_err("air-parse: invalid fact form")

# Tail-recursively parses a list of refinement facts, short-circuiting on the first error.
def xa_air_parse_facts_loop(xs, acc):
    if (xs is None):
        return xa_air_ok(reverse(acc))
    else:
        fr = xa_air_parse_fact(head(xs))
        if al_truthy(xa_air_err_p(fr)):
            return fr
        else:
            return xa_air_parse_facts_loop(tail(xs), cons(tail(fr), acc))

# Parses a function or block parameter (bare name defaulting to val, or typed with optional facts).
def xa_air_parse_param(form):
    if symbolp(form):
        nm = xa_air_val_ident_str(form)
        if (nm is None):
            return xa_air_err("air-parse: invalid param name")
        else:
            return xa_air_ok([nm, "val", None])
    elif (pairp(form) and al_truthy(xa_air_proper_list_p(form)) and (xa_list_len(form) >= 2)):
        nm = xa_air_val_ident_str(head(form))
        if (nm is None):
            return xa_air_err("air-parse: param name must be non-empty symbol or string (not t)")
        else:
            tr = xa_air_parse_type(nth(1, form))
            if al_truthy(xa_air_err_p(tr)):
                return tr
            else:
                rest = tail(tail(form))
                if (rest is None):
                    return xa_air_ok([nm, tail(tr), None])
                elif (tail(rest) is None):
                    f1 = head(rest)
                    if (f1 is None):
                        return xa_air_ok([nm, tail(tr), None])
                    else:
                        sfr = xa_air_parse_fact(f1)
                        if (not al_truthy(xa_air_err_p(sfr))):
                            return xa_air_ok([nm, tail(tr), [tail(sfr)]])
                        elif (pairp(f1) and al_truthy(xa_air_proper_list_p(f1))):
                            lfr = xa_air_parse_facts_loop(f1, None)
                            if al_truthy(xa_air_err_p(lfr)):
                                return lfr
                            else:
                                return xa_air_ok([nm, tail(tr), tail(lfr)])
                        else:
                            return sfr
                else:
                    fr = xa_air_parse_facts_loop(rest, None)
                    if al_truthy(xa_air_err_p(fr)):
                        return fr
                    else:
                        return xa_air_ok([nm, tail(tr), tail(fr)])
    else:
        return xa_air_err("air-parse: malformed parameter")

# Tail-recursively parses a parameter list into canonical (name type facts) entries.
def xa_air_parse_params_loop(xs, acc):
    if (xs is None):
        return xa_air_ok(reverse(acc))
    else:
        pr = xa_air_parse_param(head(xs))
        if al_truthy(xa_air_err_p(pr)):
            return pr
        else:
            return xa_air_parse_params_loop(tail(xs), cons(tail(pr), acc))

# Rejects duplicate SSA value names within a parameter list using a balanced string map.
def xa_air_check_dup_params_loop(ps, seen):
    if (ps is None):
        return xa_air_ok(True)
    else:
        nm = nth(0, head(ps))
        if al_truthy(xa_sb_has_p(nm, seen)):
            return xa_air_err(("air-parse: duplicate SSA value " + nm))
        else:
            return xa_air_check_dup_params_loop(tail(ps), xa_sb_put(nm, True, seen))

# Tail-recursively parses a function's return type signature list.
def xa_air_parse_rets_loop(xs, acc):
    if (xs is None):
        return xa_air_ok(reverse(acc))
    else:
        tr = xa_air_parse_type(head(xs))
        if al_truthy(xa_air_err_p(tr)):
            return tr
        else:
            return xa_air_parse_rets_loop(tail(xs), cons(tail(tr), acc))

# Folds a list of effect names or integer masks into a validated 9-bit effect bitmask.
def xa_air_parse_effs_loop(xs, mask):
    if (xs is None):
        return xa_air_ok(mask)
    else:
        x = head(xs)
        if numberp(x):
            if ((x >= 0) and (x <= 511)):
                return xa_air_parse_effs_loop(tail(xs), (mask | x))
            else:
                return xa_air_err("air-parse: effect mask out of range 0..511")
        else:
            s = xa_air_ident_str(x)
            if (s is None):
                return xa_air_err("air-parse: invalid effect entry")
            else:
                b = xa_air_eff_bit(s)
                if al_equal(b, 0):
                    return xa_air_err(("air-parse: unknown effect " + s))
                else:
                    return xa_air_parse_effs_loop(tail(xs), (mask | b))

# Folds a list of capability names or integer masks into a validated 10-bit capability bitmask (0..1023).
def xa_air_parse_caps_loop(xs, mask):
    if (xs is None):
        return xa_air_ok(mask)
    else:
        x = head(xs)
        if numberp(x):
            if ((x >= 0) and (x <= 1023)):
                return xa_air_parse_caps_loop(tail(xs), (mask | x))
            else:
                return xa_air_err("air-parse: cap mask out of range 0..1023")
        else:
            s = xa_air_ident_str(x)
            if (s is None):
                return xa_air_err("air-parse: invalid cap entry")
            else:
                b = xa_air_cap_bit(s)
                if al_equal(b, 0):
                    return xa_air_err(("air-parse: unknown cap " + s))
                else:
                    return xa_air_parse_caps_loop(tail(xs), (mask | b))

# Canonicalizes textual special floating-point literals (inf, +inf, -inf, nan).
def xa_air_special_float_str(s):
    low = string_downcase(s)
    if (al_equal(low, "inf") or al_equal(low, "+inf")):
        return "inf"
    elif al_equal(low, "-inf"):
        return "-inf"
    elif al_equal(low, "nan"):
        return "nan"
    else:
        return None

# Parses an (f ...) float immediate payload, accepting numbers, hex bit patterns, and special floats.
def xa_air_parse_operand_f(v):
    if f64p(v):
        return xa_air_ok([sym("imm-f"), f64_to_str(v)])
    elif numberp(v):
        return xa_air_ok([sym("imm-f"), f64_to_str(f64(v))])
    elif symbolp(v):
        s = symbol_to_string(v)
        if al_truthy(xa_air_hex_imm_p(s)):
            return xa_air_ok([sym("imm-f"), s])
        else:
            sp = xa_air_special_float_str(s)
            if stringp(sp):
                return xa_air_ok([sym("imm-f"), sp])
            else:
                return xa_air_err(("air-parse: invalid (f ...) float literal " + s))
    elif stringp(v):
        if al_truthy(xa_air_hex_imm_p(v)):
            return xa_air_ok([sym("imm-f"), v])
        elif al_truthy(xa_std_fl_lit_p(v)):
            return xa_air_ok([sym("imm-f"), f64_to_str(f64(v))])
        else:
            sp = xa_air_special_float_str(v)
            if stringp(sp):
                return xa_air_ok([sym("imm-f"), sp])
            else:
                return xa_air_err(("air-parse: invalid (f ...) float literal " + v))
    else:
        return xa_air_err("air-parse: invalid (f ...) operand")

# Parses a non-block-ref AIR operand (literals, SSA vars, and tagged immediate forms).
def xa_air_parse_simple_operand(form):
    if (form is None):
        return xa_air_ok([sym("imm-nil")])
    elif al_equal(form, True):
        return xa_air_ok([sym("imm-t")])
    elif symbolp(form):
        s = symbol_to_string(form)
        if (al_len(s) > 0):
            return xa_air_ok([sym("var"), s])
        else:
            return xa_air_err("air-parse: empty var name")
    elif numberp(form):
        return xa_air_ok([sym("imm-i"), form])
    elif f64p(form):
        return xa_air_ok([sym("imm-f"), f64_to_str(form)])
    elif stringp(form):
        return xa_air_ok([sym("imm-str"), form])
    elif (pairp(form) and al_truthy(xa_air_proper_list_p(form))):
        hd = xa_air_ident_str(head(form))
        n = xa_list_len(form)
        if (al_equal(hd, "i") and al_equal(n, 2) and numberp(nth(1, form))):
            return xa_air_ok([sym("imm-i"), nth(1, form)])
        elif (al_equal(hd, "f") and al_equal(n, 2)):
            return xa_air_parse_operand_f(nth(1, form))
        elif (al_equal(hd, "sym") and al_equal(n, 2)):
            v = nth(1, form)
            if symbolp(v):
                return xa_air_ok([sym("imm-sym"), symbol_to_string(v)])
            elif stringp(v):
                return xa_air_ok([sym("imm-sym"), string_downcase(v)])
            else:
                return xa_air_err("air-parse: invalid (sym ...) operand")
        elif (al_equal(hd, "str") and al_equal(n, 2) and stringp(nth(1, form))):
            return xa_air_ok([sym("imm-str"), nth(1, form)])
        elif (al_equal(hd, "data") and al_equal(n, 2)):
            lbl = xa_air_ident_str(nth(1, form))
            if (lbl is None):
                return xa_air_err("air-parse: invalid (data ...) operand")
            else:
                return xa_air_ok([sym("imm-data"), lbl])
        elif (al_equal(hd, "type") and al_equal(n, 2)):
            tr = xa_air_parse_type(nth(1, form))
            if al_truthy(xa_air_err_p(tr)):
                return tr
            else:
                return xa_air_ok([sym("imm-type"), tail(tr)])
        elif (al_equal(hd, "kind") and al_equal(n, 2)):
            k = xa_air_ident_str(nth(1, form))
            if al_truthy(xa_air_guard_kind_p(k)):
                return xa_air_ok([sym("imm-kind"), k])
            else:
                return xa_air_err("air-parse: unknown kind in (kind ...)")
        elif (al_equal(hd, "fact") and al_equal(n, 2)):
            fr = xa_air_parse_fact(nth(1, form))
            if al_truthy(xa_air_err_p(fr)):
                return fr
            else:
                return xa_air_ok([sym("imm-fact"), tail(fr)])
        elif al_equal(hd, "blk"):
            return xa_air_err("air-parse: nested (blk ...) not allowed inside block-ref args")
        elif (al_equal(hd, "v") or al_equal(hd, "vec")):
            tr = xa_air_parse_type(form)
            if al_truthy(xa_air_err_p(tr)):
                return tr
            else:
                return xa_air_ok([sym("imm-type"), tail(tr)])
        else:
            return xa_air_err("air-parse: malformed operand form")
    else:
        return xa_air_err("air-parse: malformed operand")

# Tail-recursively parses the argument operands passed to a block target reference.
def xa_air_parse_blk_ref_args(xs, acc):
    if (xs is None):
        return xa_air_ok(reverse(acc))
    else:
        or1 = xa_air_parse_simple_operand(head(xs))
        if al_truthy(xa_air_err_p(or1)):
            return or1
        else:
            return xa_air_parse_blk_ref_args(tail(xs), cons(tail(or1), acc))

# Parses a block jump target as either a bare label or (label arg...) carrying block arguments.
def xa_air_parse_blk_ref(form):
    if (symbolp(form) or stringp(form)):
        bn = xa_air_ident_str(form)
        if (bn is None):
            return xa_air_err("air-parse: block ref name must be non-empty symbol or string")
        else:
            return xa_air_ok([sym("blk-ref"), bn, None])
    elif (pairp(form) and al_truthy(xa_air_proper_list_p(form))):
        bn = xa_air_ident_str(head(form))
        if (bn is None):
            return xa_air_err("air-parse: block ref name must be non-empty symbol or string")
        else:
            ar = xa_air_parse_blk_ref_args(tail(form), None)
            if al_truthy(xa_air_err_p(ar)):
                return ar
            else:
                return xa_air_ok([sym("blk-ref"), bn, tail(ar)])
    else:
        return xa_air_err("air-parse: malformed block ref")

# Parses any instruction operand, routing (blk ...) forms to block-ref parsing and others to simple operands.
def xa_air_parse_operand(form):
    if (pairp(form) and
        al_truthy(xa_air_proper_list_p(form)) and
        (xa_list_len(form) >= 2) and
        al_equal(xa_air_ident_str(head(form)), "blk")):
        return xa_air_parse_blk_ref(tail(form))
    else:
        return xa_air_parse_simple_operand(form)

# Tests whether an S-expression is a trailing metadata clause (facts, src, ord, reuse, cap, eff, attr).
def xa_air_clause_head_p(x):
    if (pairp(x) and al_truthy(xa_air_proper_list_p(x))):
        hd = xa_air_ident_str(head(x))
        return (
            True
            if al_equal(hd, "facts")
            else (
                True
                if al_equal(hd, "src")
                else (
                    True
                    if al_equal(hd, "ord")
                    else (
                        True
                        if al_equal(hd, "reuse")
                        else (
                            True
                            if al_equal(hd, "cap")
                            else (
                                True
                                if al_equal(hd, "eff")
                                else (True if al_equal(hd, "attr") else xa_air_reserved_clause_p(hd))
                            )
                        )
                    )
                )
            )
        )
    else:
        return None

# Wave-13 internal trailing clauses: only the compiler creates them in memory, so parsed input must not carry them.
def xa_air_reserved_clause_p(hd) -> bool:
    return (
        al_equal(hd, "wproof") or
        (
            al_equal(hd, "wproof-body") or
            (
                al_equal(hd, "wproof-calls") or
                (
                    al_equal(hd, "abi") or
                    (
                        al_equal(hd, "fma3") or
                        (
                            al_equal(hd, "f16c") or
                            (al_equal(hd, "sse41") or (al_equal(hd, "fpre") or (al_equal(hd, "nz") or al_equal(hd, "u32"))))
                        )
                    )
                )
            )
        )
    )

# Internal function attributes (`wproof-body`, `wproof-calls`, `fpre`, `h-final`, `mod-local`, `raw-mv`, `raw-f64-v2`,
# `closed-world`, and the leaf clone compile's `leaf-nojt`), rejected in parsed input as atoms and as list heads since
# `xa-air-v-has-tag-p` matches both shapes.
def xa_air_reserved_fn_attr_p(x) -> bool:
    k = (xa_air_ident_str(head(x)) if (pairp(x) and al_truthy(xa_air_proper_list_p(x))) else (xa_air_ident_str(x) if (symbolp(x) or stringp(x)) else None))
    return (
        al_equal(k, "h-final") or
        (
            al_equal(k, "wproof-body") or
            (
                al_equal(k, "wproof-calls") or
                (
                    al_equal(k, "fpre") or
                    (
                        al_equal(k, "mod-local") or
                        (
                            al_equal(k, "raw-mv") or
                            (al_equal(k, "raw-f64-v2") or (al_equal(k, "closed-world") or al_equal(k, "leaf-nojt")))
                        )
                    )
                )
            )
        )
    )

# Rejects (attr k v) keys that have dedicated first-class clause syntax.
def xa_air_reserved_attr_key_p(k):
    return (
        True
        if al_equal(k, "ord")
        else (
            True
            if al_equal(k, "reuse")
            else (
                True
                if al_equal(k, "cap")
                else (
                    True
                    if al_equal(k, "eff")
                    else (
                        True
                        if al_equal(k, "facts")
                        else (True if al_equal(k, "src") else xa_air_reserved_clause_p(k))
                    )
                )
            )
        )
    )

# Checks whether an attribute alist already contains a key to detect duplicate clauses.
def xa_air_attr_has_key_p(attrs, k):
    if (attrs is None):
        return None
    elif al_equal(nth(0, head(attrs)), k):
        return True
    else:
        return xa_air_attr_has_key_p(tail(attrs), k)

# Strips trailing metadata clauses off a reversed raw argument list, separating operands from clauses.
def xa_air_split_tail_clauses_loop(rev_xs, clauses):
    if (pairp(rev_xs) and al_truthy(xa_air_clause_head_p(head(rev_xs)))):
        return xa_air_split_tail_clauses_loop(tail(rev_xs), cons(head(rev_xs), clauses))
    else:
        return cons(reverse(rev_xs), clauses)

# Parses trailing instruction/terminator clauses into (facts src attrs), enforcing uniqueness and domains.
def xa_air_parse_clauses_loop(xs, facts, src, attrs):
    if (xs is None):
        return xa_air_ok([facts, src, reverse(attrs)])
    else:
        cl = head(xs)
        if (not (pairp(cl) and al_truthy(xa_air_proper_list_p(cl)))):
            return xa_air_err("air-parse: malformed trailing clause")
        else:
            hd = xa_air_ident_str(head(cl))
            n = xa_list_len(cl)
            if al_truthy(xa_air_reserved_clause_p(hd)):
                return xa_air_err(xa_cat3("air-parse: reserved (", hd, " ...) clause"))
            elif al_equal(hd, "facts"):
                fr = xa_air_parse_facts_loop(tail(cl), None)
                if al_truthy(xa_air_err_p(fr)):
                    return fr
                else:
                    return xa_air_parse_clauses_loop(tail(xs), xa_append_fast(facts, tail(fr)), src, attrs)
            elif (al_equal(hd, "src") and al_equal(n, 2)):
                v = nth(1, cl)
                if ((v is None) or (numberp(v) and (v >= 0) and (v <= 2305843009213693951))):
                    return xa_air_parse_clauses_loop(tail(xs), facts, v, attrs)
                else:
                    return xa_air_err("air-parse: (src ...) expects non-negative fixnum or nil")
            elif (al_equal(hd, "ord") and al_equal(n, 2)):
                o = xa_air_ident_str(nth(1, cl))
                if ((not stringp(o)) or (not al_truthy(xa_air_ord_valid_p(o)))):
                    return xa_air_err("air-parse: invalid (ord ...) clause")
                elif al_truthy(xa_air_attr_has_key_p(attrs, "ord")):
                    return xa_air_err("air-parse: duplicate (ord ...) clause")
                else:
                    return xa_air_parse_clauses_loop(tail(xs), facts, src, cons(["ord", o], attrs))
            elif (al_equal(hd, "reuse") and (n <= 2)):
                rv = (nth(1, cl) if al_num_eq(n, 2) else True)
                if ((not (rv is None)) and (not al_equal(rv, True))):
                    return xa_air_err("air-parse: (reuse ...) expects boolean or no args")
                elif al_truthy(xa_air_attr_has_key_p(attrs, "reuse")):
                    return xa_air_err("air-parse: duplicate (reuse ...) clause")
                else:
                    return xa_air_parse_clauses_loop(tail(xs), facts, src, cons(["reuse", (None if (rv is None) else True)], attrs))
            elif (al_equal(hd, "cap") and al_equal(n, 2)):
                cp = xa_air_ident_str(nth(1, cl))
                if ((not stringp(cp)) or al_equal(xa_air_cap_bit(cp), 0)):
                    return xa_air_err(("air-parse: invalid (cap ...) clause " + (cp if stringp(cp) else "")))
                elif al_truthy(xa_air_attr_has_key_p(attrs, "cap")):
                    return xa_air_err("air-parse: duplicate (cap ...) clause")
                else:
                    return xa_air_parse_clauses_loop(tail(xs), facts, src, cons(["cap", cp], attrs))
            elif (al_equal(hd, "eff") and (n >= 2)):
                if al_truthy(xa_air_attr_has_key_p(attrs, "eff")):
                    return xa_air_err("air-parse: duplicate (eff ...) clause")
                else:
                    er = xa_air_parse_effs_loop(tail(cl), 0)
                    if al_truthy(xa_air_err_p(er)):
                        return er
                    else:
                        return xa_air_parse_clauses_loop(tail(xs), facts, src, cons(["eff", tail(er)], attrs))
            elif (al_equal(hd, "attr") and al_equal(n, 3)):
                ak = xa_air_ident_str(nth(1, cl))
                if (not stringp(ak)):
                    return xa_air_err("air-parse: invalid (attr ...) key")
                elif al_truthy(xa_air_reserved_attr_key_p(ak)):
                    return xa_air_err(("air-parse: reserved attr key " + ak))
                else:
                    return xa_air_parse_clauses_loop(tail(xs), facts, src, cons([ak, nth(2, cl)], attrs))
            else:
                return xa_air_err(("air-parse: invalid or unknown clause " + (hd if stringp(hd) else "")))

# Tail-recursively parses a homogeneous list of general AIR operands.
def xa_air_parse_op_list_loop(xs, acc):
    if (xs is None):
        return xa_air_ok(reverse(acc))
    else:
        or1 = xa_air_parse_operand(head(xs))
        if al_truthy(xa_air_err_p(or1)):
            return or1
        else:
            return xa_air_parse_op_list_loop(tail(xs), cons(tail(or1), acc))

# Identifies memory and atomic ops whose first argument is a type token rather than a regular operand.
def xa_air_op_takes_type0_p(op):
    return (
        al_equal(op, "l.load") or
        (
            al_equal(op, "l.load.imm") or
            (
                al_equal(op, "l.load.vol") or
                (
                    al_equal(op, "l.store") or
                    (
                        al_equal(op, "l.store.vol") or
                        (
                            al_equal(op, "l.loadx") or
                            (
                                al_equal(op, "l.storex") or
                                (
                                    al_equal(op, "l.load.acq") or
                                    (
                                        al_equal(op, "l.load.sc") or
                                        (
                                            al_equal(op, "l.store.rel") or
                                            (
                                                al_equal(op, "l.store.sc") or
                                                (
                                                    al_equal(op, "l.cas") or
                                                    (
                                                        al_equal(op, "l.xchg") or
                                                        (al_equal(op, "l.xadd") or (al_equal(op, "v.load") or al_equal(op, "v.store")))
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

# Identifies call, trap, syscall, and symbol ops whose first argument is a bare symbol name.
def xa_air_op_takes_sym0_p(op):
    return (
        al_equal(op, "call") or
        (
            al_equal(op, "call.u") or
            (
                al_equal(op, "call.rt") or
                (
                    al_equal(op, "call.ext") or
                    (
                        al_equal(op, "call.ext.raw") or
                        (
                            al_equal(op, "tailcall") or
                            (
                                al_equal(op, "tailcall.u") or
                                (
                                    al_equal(op, "tailcall.rt") or
                                    (
                                        al_equal(op, "h.clo.new") or
                                        (
                                            al_equal(op, "l.cpu.has") or
                                            (al_equal(op, "l.sys") or (al_equal(op, "l.sym.addr") or al_equal(op, "trap")))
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

# Identifies guard ops (h.is, h.check) whose first argument is a runtime kind tag.
def xa_air_op_takes_kind0_p(op):
    return (al_equal(op, "h.is") or al_equal(op, "h.check"))

# Tests whether a raw argument parses as an explicit (type ...) form or a bare AIR type name.
def xa_air_type_form_p(x):
    return al_or(
        (
            (al_equal(xa_air_ident_str(head(x)), "type") if al_truthy(xa_air_proper_list_p(x)) else None)
            if pairp(x)
            else None
        ),
        lambda: al_bool((not al_truthy(xa_air_err_p(xa_air_parse_type(x)))))
    )

# Parses a leading type argument, accepting either bare type syntax or explicit (type ...).
def xa_air_parse_type_arg0(a0):
    if (pairp(a0) and
        al_truthy(xa_air_proper_list_p(a0)) and
        al_equal(xa_air_ident_str(head(a0)), "type")):
        return xa_air_parse_simple_operand(a0)
    else:
        tr = xa_air_parse_type(a0)
        if al_truthy(xa_air_err_p(tr)):
            return tr
        else:
            return xa_air_ok([sym("imm-type"), tail(tr)])

# Parses a leading symbol argument, promoting bare symbols or strings to (imm-sym ...) immediates.
def xa_air_parse_sym_arg0(a0):
    if (symbolp(a0) and (not al_equal(a0, True))):
        s = symbol_to_string(a0)
        if (al_len(s) > 0):
            return xa_air_ok([sym("imm-sym"), s])
        else:
            return xa_air_err("air-parse: empty symbol arg")
    elif stringp(a0):
        if (al_len(a0) > 0):
            return xa_air_ok([sym("imm-sym"), a0])
        else:
            return xa_air_err("air-parse: empty string arg")
    else:
        return xa_air_parse_operand(a0)

# Checks whether a string is a valid runtime guard kind (header kinds plus fix, nil, number, and list).
def xa_air_guard_kind_p(k):
    return (
        stringp(k) and
        (
            al_bool((not al_equal(k, "t"))) and
            (
                al_equal(k, "fix") or
                (
                    al_equal(k, "nil") or
                    (al_equal(k, "number") or (al_equal(k, "list") or al_bool((not (xa_air_kind_info(k) is None)))))
                )
            )
        )
    )

# Parses a leading kind argument for h.is/h.check, accepting bare names or (kind ...).
def xa_air_parse_kind_arg0(a0):
    if (pairp(a0) and
        al_truthy(xa_air_proper_list_p(a0)) and
        al_equal(xa_air_ident_str(head(a0)), "kind")):
        return xa_air_parse_simple_operand(a0)
    else:
        k = xa_air_ident_str(a0)
        if al_truthy(xa_air_guard_kind_p(k)):
            return xa_air_ok([sym("imm-kind"), k])
        else:
            return xa_air_err(("air-parse: unknown kind " + (k if stringp(k) else "")))

# Parses the refinement fact argument of h.refine, accepting bare fact syntax or (fact ...).
def xa_air_parse_fact_arg(a1):
    if (pairp(a1) and
        al_truthy(xa_air_proper_list_p(a1)) and
        al_equal(xa_air_ident_str(head(a1)), "fact")):
        return xa_air_parse_simple_operand(a1)
    else:
        fr = xa_air_parse_fact(a1)
        if al_truthy(xa_air_err_p(fr)):
            return fr
        else:
            return xa_air_ok([sym("imm-fact"), tail(fr)])

# Parses a switch or h.case arm key (integer, symbol, string, (i ...), or (sym ...)).
def xa_air_parse_sw_key(k):
    if numberp(k):
        return xa_air_ok(k)
    elif symbolp(k):
        s = symbol_to_string(k)
        if (al_len(s) > 0):
            return xa_air_ok(s)
        else:
            return xa_air_err("air-parse: empty switch key")
    elif stringp(k):
        if (al_len(k) > 0):
            return xa_air_ok(k)
        else:
            return xa_air_err("air-parse: empty switch key")
    elif (pairp(k) and
        al_truthy(xa_air_proper_list_p(k)) and
        al_equal(xa_air_ident_str(head(k)), "sym") and
        al_equal(xa_list_len(k), 2)):
        s = xa_air_ident_str(nth(1, k))
        if stringp(s):
            return xa_air_ok(s)
        else:
            return xa_air_err("air-parse: invalid switch key")
    elif (pairp(k) and
        al_truthy(xa_air_proper_list_p(k)) and
        al_equal(xa_air_ident_str(head(k)), "i") and
        al_equal(xa_list_len(k), 2) and
        numberp(nth(1, k))):
        return xa_air_ok(nth(1, k))
    else:
        return xa_air_err("air-parse: invalid switch key")

# Parses a single (key target) branch arm into a (sw-arm key blk-ref) record.
def xa_air_parse_sw_arm(arm):
    if (not (pairp(arm) and al_truthy(xa_air_proper_list_p(arm)) and al_equal(xa_list_len(arm), 2))):
        return xa_air_err("air-parse: malformed switch arm")
    else:
        kr = xa_air_parse_sw_key(head(arm))
        if al_truthy(xa_air_err_p(kr)):
            return kr
        else:
            br1 = xa_air_parse_blk_ref(nth(1, arm))
            if al_truthy(xa_air_err_p(br1)):
                return br1
            else:
                return xa_air_ok([sym("sw-arm"), tail(kr), tail(br1)])

# Tail-recursively parses a list of switch arms into sw-arm records.
def xa_air_parse_sw_arms_loop(xs, acc):
    if (xs is None):
        return xa_air_ok(reverse(acc))
    else:
        ar = xa_air_parse_sw_arm(head(xs))
        if al_truthy(xa_air_err_p(ar)):
            return ar
        else:
            return xa_air_parse_sw_arms_loop(tail(xs), cons(tail(ar), acc))

# Checks whether an element has the 2-item proper-list shape of a grouped switch arm.
def xa_air_grouped_sw_arm_elem_p(a):
    return (
        (al_equal(xa_list_len(a), 2) if al_truthy(xa_air_proper_list_p(a)) else None)
        if pairp(a)
        else None
    )

# Verifies that every entry in a candidate grouped switch-arm list has valid 2-item arm shape.
def xa_air_all_sw_arms_p(xs):
    if (xs is None):
        return True
    elif al_truthy(xa_air_grouped_sw_arm_elem_p(head(xs))):
        return xa_air_all_sw_arms_p(tail(xs))
    else:
        return None

# Distinguishes grouped ((k blk) ...) switch syntax from flat arm lists or tagged (i/sym ...) operands.
def xa_air_grouped_sw_arms_p(r1):
    if (r1 is None):
        return True
    elif (pairp(r1) and al_truthy(xa_air_proper_list_p(r1)) and al_truthy(xa_air_all_sw_arms_p(r1))):
        a0 = head(r1)
        hd = xa_air_ident_str(head(a0))
        return ((al_bool((not al_equal(hd, "i"))) and al_bool((not al_equal(hd, "sym")))) or pairp(nth(1, a0)))
    else:
        return None

# Recognizes a (default target) clause in switch and h.case forms.
def xa_air_default_clause_p(x):
    return (
        (
            (al_equal(xa_list_len(x), 2) and al_equal(xa_air_ident_str(head(x)), "default"))
            if al_truthy(xa_air_proper_list_p(x))
            else None
        )
        if pairp(x)
        else None
    )

# Identifies S-expression heads that denote tagged AIR operands rather than h.case dispatch arms.
def xa_air_operand_tag_hd_p(hd):
    return (
        al_equal(hd, "i") or
        (
            al_equal(hd, "f") or
            (
                al_equal(hd, "sym") or
                (
                    al_equal(hd, "str") or
                    (
                        al_equal(hd, "data") or
                        (
                            al_equal(hd, "type") or
                            (al_equal(hd, "kind") or (al_equal(hd, "fact") or al_equal(hd, "blk")))
                        )
                    )
                )
            )
        )
    )

# Parses flat h.case arguments, disambiguating (default ...), tagged operands, and (key target) arms.
def xa_air_parse_hcase_flat_loop(xs, acc):
    if (xs is None):
        return xa_air_ok(reverse(acc))
    else:
        x = head(xs)
        if (pairp(x) and al_truthy(xa_air_proper_list_p(x)) and al_equal(xa_list_len(x), 2)):
            hd = xa_air_ident_str(head(x))
            x1 = nth(1, x)
            if al_equal(hd, "default"):
                dr = xa_air_parse_blk_ref(x1)
                if al_truthy(xa_air_err_p(dr)):
                    return dr
                else:
                    return xa_air_parse_hcase_flat_loop(tail(xs), cons(tail(dr), acc))
            elif (al_truthy(xa_air_operand_tag_hd_p(hd)) and (not pairp(x1))):
                or1 = xa_air_parse_operand(x)
                if al_truthy(xa_air_err_p(or1)):
                    return or1
                else:
                    return xa_air_parse_hcase_flat_loop(tail(xs), cons(tail(or1), acc))
            else:
                ar = xa_air_parse_sw_arm(x)
                if al_truthy(xa_air_err_p(ar)):
                    return ar
                else:
                    return xa_air_parse_hcase_flat_loop(tail(xs), cons(tail(ar), acc))
        else:
            or1 = xa_air_parse_operand(x)
            if al_truthy(xa_air_err_p(or1)):
                return or1
            else:
                return xa_air_parse_hcase_flat_loop(tail(xs), cons(tail(or1), acc))

# Parses h.case arms and optional default target in either grouped or flat textual syntax.
def xa_air_parse_hcase_tail(rest):
    if (rest is None):
        return xa_air_ok(None)
    else:
        r1 = head(rest)
        tail_2 = tail(rest)
        if (al_truthy(xa_air_grouped_sw_arms_p(r1)) and
            ((tail_2 is None) or al_truthy(xa_air_default_clause_p(head(tail_2))))):
            ar = xa_air_parse_sw_arms_loop(r1, None)
            if al_truthy(xa_air_err_p(ar)):
                return ar
            elif (tail_2 is None):
                return xa_air_ok(tail(ar))
            else:
                dr = xa_air_parse_blk_ref(nth(1, head(tail_2)))
                rr = xa_air_parse_op_list_loop(tail(tail_2), None)
                if al_truthy(xa_air_err_p(dr)):
                    return dr
                elif al_truthy(xa_air_err_p(rr)):
                    return rr
                else:
                    return xa_air_ok(xa_append_fast(tail(ar), cons(tail(dr), tail(rr))))
        else:
            return xa_air_parse_hcase_flat_loop(rest, None)

# Parses a leading type argument followed by standard operands for typed memory and cast ops.
def xa_air_parse_typed0_and_rest(a0, rest):
    r0 = xa_air_parse_type_arg0(a0)
    if al_truthy(xa_air_err_p(r0)):
        return r0
    else:
        rr = xa_air_parse_op_list_loop(rest, None)
        if al_truthy(xa_air_err_p(rr)):
            return rr
        else:
            return xa_air_ok(cons(tail(r0), tail(rr)))

# Parses a leading symbol argument followed by standard operands for calls, traps, and intrinsics.
def xa_air_parse_sym0_and_rest(a0, rest):
    r0 = xa_air_parse_sym_arg0(a0)
    if al_truthy(xa_air_err_p(r0)):
        return r0
    else:
        rr = xa_air_parse_op_list_loop(rest, None)
        if al_truthy(xa_air_err_p(rr)):
            return rr
        else:
            return xa_air_ok(cons(tail(r0), tail(rr)))

# Parses l.tc.load/l.tc.store arguments, handling the optional leading type before the TC slot name.
def xa_air_parse_tc_args(op, a0, rest, n):
    if ((al_equal(op, "l.tc.load") and (al_equal(n, 2) or al_equal(n, 3))) or
        (al_equal(op, "l.tc.store") and (al_equal(n, 3) or al_equal(n, 4)))):
        if al_truthy(xa_air_type_form_p(a0)):
            r0 = xa_air_parse_type_arg0(a0)
            r1 = xa_air_parse_sym_arg0(head(rest))
            rr = xa_air_parse_op_list_loop(tail(rest), None)
            if al_truthy(xa_air_err_p(r0)):
                return r0
            elif al_truthy(xa_air_err_p(r1)):
                return r1
            elif al_truthy(xa_air_err_p(rr)):
                return rr
            else:
                return xa_air_ok(cons(tail(r0), cons(tail(r1), tail(rr))))
        else:
            return xa_air_parse_sym0_and_rest(a0, rest)
    else:
        return xa_air_parse_sym0_and_rest(a0, rest)

# Identifies conversion and broadcast ops that accept an optional leading target-type argument.
def xa_air_parse_opt_width_op_p(op):
    return (
        al_equal(op, "l.zext") or
        (
            al_equal(op, "l.sext") or
            (
                al_equal(op, "l.trunc") or
                (
                    al_equal(op, "l.bitcast") or
                    (
                        (al_equal(op, "v.broadcast") or (al_equal(op, "v.pack") or al_equal(op, "v.packh"))) or
                        (al_equal(op, "v.movemask") or (al_equal(op, "v.widen") or al_equal(op, "v.extract")))
                    )
                )
            )
        )
    )

# Dispatches op-specific argument parsing so bare types, symbols, kinds, facts, and h.case arms normalize cleanly.
def xa_air_parse_op_args(op, raw_args):
    if (raw_args is None):
        return xa_air_ok(None)
    else:
        a0 = head(raw_args)
        rest = tail(raw_args)
        n = xa_list_len(raw_args)
        if al_truthy(xa_air_op_takes_type0_p(op)):
            return xa_air_parse_typed0_and_rest(a0, rest)
        elif (al_equal(op, "l.tc.load") or al_equal(op, "l.tc.store")):
            return xa_air_parse_tc_args(op, a0, rest, n)
        elif (al_equal(op, "l.store.wb") and al_equal(n, 4) and al_truthy(xa_air_type_form_p(a0))):
            return xa_air_parse_typed0_and_rest(a0, rest)
        elif (al_truthy(xa_air_parse_opt_width_op_p(op)) and
            al_equal(n, 2) and
            al_truthy(xa_air_type_form_p(a0))):
            return xa_air_parse_typed0_and_rest(a0, rest)
        elif al_truthy(xa_air_op_takes_sym0_p(op)):
            return xa_air_parse_sym0_and_rest(a0, rest)
        elif al_truthy(xa_air_op_takes_kind0_p(op)):
            r0 = xa_air_parse_kind_arg0(a0)
            if al_truthy(xa_air_err_p(r0)):
                return r0
            else:
                rr = xa_air_parse_op_list_loop(rest, None)
                if al_truthy(xa_air_err_p(rr)):
                    return rr
                else:
                    return xa_air_ok(cons(tail(r0), tail(rr)))
        elif (al_equal(op, "h.refine") and al_equal(n, 2)):
            r0 = xa_air_parse_operand(a0)
            if al_truthy(xa_air_err_p(r0)):
                return r0
            else:
                r1 = xa_air_parse_fact_arg(nth(1, raw_args))
                if al_truthy(xa_air_err_p(r1)):
                    return r1
                else:
                    return xa_air_ok([tail(r0), tail(r1)])
        elif (al_equal(op, "h.catch.enter") and al_equal(n, 1)):
            br1 = (
                xa_air_parse_blk_ref(tail(a0))
                if (pairp(a0) and
                    al_truthy(xa_air_proper_list_p(a0)) and
                    al_equal(xa_air_ident_str(head(a0)), "blk"))
                else xa_air_parse_blk_ref(a0)
            )
            if al_truthy(xa_air_err_p(br1)):
                return br1
            else:
                return xa_air_ok([tail(br1)])
        elif (al_equal(op, "l.fcmp") and
            al_equal(n, 3) and
            (symbolp(a0) or
                stringp(a0) or
                (pairp(a0) and
                    al_truthy(xa_air_proper_list_p(a0)) and
                    al_equal(xa_air_ident_str(head(a0)), "sym")))):
            return xa_air_parse_sym0_and_rest(a0, rest)
        elif (al_equal(op, "v.reduce") and
            (al_equal(n, 2) or al_equal(n, 3)) and
            (symbolp(a0) or
                stringp(a0) or
                (pairp(a0) and
                    al_truthy(xa_air_proper_list_p(a0)) and
                    al_equal(xa_air_ident_str(head(a0)), "sym")))):
            return xa_air_parse_sym0_and_rest(a0, rest)
        elif (al_equal(op, "l.fence") and al_equal(n, 1) and symbolp(a0)):
            s = xa_air_ident_str(a0)
            if (s is None):
                return xa_air_err("air-parse: empty fence ordering")
            else:
                return xa_air_ok([[sym("imm-sym"), s]])
        elif al_equal(op, "h.struct.new"):
            k0 = xa_air_ident_str(a0)
            if (stringp(k0) and (not (xa_air_kind_info(k0) is None))):
                rr = xa_air_parse_op_list_loop(rest, None)
                if al_truthy(xa_air_err_p(rr)):
                    return rr
                else:
                    return xa_air_ok(cons([sym("imm-kind"), k0], tail(rr)))
            else:
                return xa_air_parse_op_list_loop(raw_args, None)
        elif (al_equal(op, "h.struct.get") and al_equal(n, 3)):
            k0 = xa_air_ident_str(a0)
            if (stringp(k0) and (not (xa_air_kind_info(k0) is None))):
                rr = xa_air_parse_op_list_loop(rest, None)
                if al_truthy(xa_air_err_p(rr)):
                    return rr
                else:
                    return xa_air_ok(cons([sym("imm-kind"), k0], tail(rr)))
            else:
                return xa_air_parse_op_list_loop(raw_args, None)
        elif al_equal(op, "h.case"):
            r0 = xa_air_parse_operand(a0)
            if al_truthy(xa_air_err_p(r0)):
                return r0
            else:
                rr = xa_air_parse_hcase_tail(rest)
                if al_truthy(xa_air_err_p(rr)):
                    return rr
                else:
                    return xa_air_ok(cons(tail(r0), tail(rr)))
        else:
            return xa_air_parse_op_list_loop(raw_args, None)

# Parses a single SSA destination as either a bare name (defaulting to val) or (name type).
def xa_air_parse_dst_spec(spec):
    if symbolp(spec):
        nm = xa_air_val_ident_str(spec)
        if (nm is None):
            return xa_air_err("air-parse: invalid dst name")
        else:
            return xa_air_ok([nm, "val"])
    elif stringp(spec):
        nm = xa_air_val_ident_str(spec)
        if (nm is None):
            return xa_air_err("air-parse: invalid dst name")
        else:
            return xa_air_ok([nm, "val"])
    elif (pairp(spec) and al_truthy(xa_air_proper_list_p(spec)) and al_equal(xa_list_len(spec), 2)):
        nm = xa_air_val_ident_str(head(spec))
        if (nm is None):
            return xa_air_err("air-parse: dst name must be non-empty symbol or string (not t)")
        else:
            tr = xa_air_parse_type(nth(1, spec))
            if al_truthy(xa_air_err_p(tr)):
                return tr
            else:
                return xa_air_ok([nm, tail(tr)])
    else:
        return xa_air_err("air-parse: malformed dst spec")

# Tail-recursively parses a multi-destination list for instructions returning multiple SSA values.
def xa_air_parse_dsts_loop(xs, acc):
    if (xs is None):
        return xa_air_ok(reverse(acc))
    else:
        dr = xa_air_parse_dst_spec(head(xs))
        if al_truthy(xa_air_err_p(dr)):
            return dr
        else:
            return xa_air_parse_dsts_loop(tail(xs), cons(tail(dr), acc))

# Disambiguates a single typed destination (v i64) from a 2-element list of untyped destinations.
def xa_air_single_typed_dst_p(dst_form):
    if (pairp(dst_form) and
        al_truthy(xa_air_proper_list_p(dst_form)) and
        al_equal(xa_list_len(dst_form), 2)):
        nm = head(dst_form)
        ty = nth(1, dst_form)
        return (
            al_bool((not (xa_air_val_ident_str(nm) is None))) and
            al_bool((not al_truthy(xa_air_err_p(xa_air_parse_type(ty)))))
        )
    else:
        return None

# Parses the destination clause of (= dst ...) for bare, single-typed, or multi-value bindings.
def xa_air_parse_dsts(dst_form):
    if (dst_form is None):
        return xa_air_ok(None)
    elif symbolp(dst_form):
        nm = xa_air_val_ident_str(dst_form)
        if (nm is None):
            return xa_air_err("air-parse: invalid dst name")
        else:
            return xa_air_ok([[nm, "val"]])
    elif al_truthy(xa_air_single_typed_dst_p(dst_form)):
        tr = xa_air_parse_type(nth(1, dst_form))
        return xa_air_ok([[xa_air_val_ident_str(head(dst_form)), tail(tr)]])
    elif (pairp(dst_form) and al_truthy(xa_air_proper_list_p(dst_form))):
        return xa_air_parse_dsts_loop(dst_form, None)
    else:
        return xa_air_err("air-parse: malformed dst list")

# Parses a single AIR instruction in either (= dst (op ...)) or void (op ...) form with trailing clauses.
def xa_air_parse_inst(form):
    if (not (pairp(form) and al_truthy(xa_air_proper_list_p(form)))):
        return xa_air_err("air-parse: malformed instruction")
    else:
        hd = xa_air_ident_str(head(form))
        if al_equal(hd, "="):
            if (xa_list_len(form) < 3):
                return xa_air_err("air-parse: (= dst (op ...)) requires dst and op form")
            else:
                dr = xa_air_parse_dsts(nth(1, form))
                opform = nth(2, form)
                clauses = tail(tail(tail(form)))
                if al_truthy(xa_air_err_p(dr)):
                    return dr
                elif (tail(dr) is None):
                    return xa_air_err("air-parse: = requires at least one destination")
                elif (not (pairp(opform) and al_truthy(xa_air_proper_list_p(opform)))):
                    return xa_air_err("air-parse: expected (op args...) in =")
                else:
                    op = xa_air_ident_str(head(opform))
                    if (op is None):
                        return xa_air_err("air-parse: op must be non-empty symbol or string")
                    else:
                        ar = xa_air_parse_op_args(op, tail(opform))
                        cr = xa_air_parse_clauses_loop(clauses, None, None, None)
                        if al_truthy(xa_air_err_p(ar)):
                            return ar
                        elif al_truthy(xa_air_err_p(cr)):
                            return cr
                        else:
                            cinfo = tail(cr)
                            return xa_air_ok(xa_air_mk_inst(tail(dr), op, tail(ar), nth(0, cinfo), nth(1, cinfo), nth(2, cinfo)))
        else:
            split = xa_air_split_tail_clauses_loop(reverse(tail(form)), None)
            raw_args = head(split)
            clauses = tail(split)
            if (hd is None):
                return xa_air_err("air-parse: op must be non-empty symbol or string")
            else:
                ar = xa_air_parse_op_args(hd, raw_args)
                cr = xa_air_parse_clauses_loop(clauses, None, None, None)
                if al_truthy(xa_air_err_p(ar)):
                    return ar
                elif al_truthy(xa_air_err_p(cr)):
                    return cr
                else:
                    cinfo = tail(cr)
                    return xa_air_ok(xa_air_mk_inst(None, hd, tail(ar), nth(0, cinfo), nth(1, cinfo), nth(2, cinfo)))

# Parses a jump terminator supporting both (jump (blk args...)) and shorthand (jump blk args...).
def xa_air_parse_jump_term(raw_args):
    if (raw_args is None):
        return xa_air_err("air-parse: jump requires target block")
    elif (al_equal(xa_list_len(raw_args), 1) and pairp(head(raw_args))):
        br1 = xa_air_parse_blk_ref(head(raw_args))
        if al_truthy(xa_air_err_p(br1)):
            return br1
        else:
            return xa_air_ok([tail(br1)])
    else:
        bn = xa_air_ident_str(head(raw_args))
        if (bn is None):
            return xa_air_err("air-parse: jump target must be block name")
        else:
            ar = xa_air_parse_blk_ref_args(tail(raw_args), None)
            if al_truthy(xa_air_err_p(ar)):
                return ar
            else:
                return xa_air_ok([[sym("blk-ref"), bn, tail(ar)]])

# Parses a conditional br terminator's condition operand and true/false block references.
def xa_air_parse_br_term(raw_args):
    if (not al_equal(xa_list_len(raw_args), 3)):
        return xa_air_err("air-parse: br requires cond and 2 branch targets")
    else:
        cnd = xa_air_parse_operand(nth(0, raw_args))
        b1 = xa_air_parse_blk_ref(nth(1, raw_args))
        b2 = xa_air_parse_blk_ref(nth(2, raw_args))
        if al_truthy(xa_air_err_p(cnd)):
            return cnd
        elif al_truthy(xa_air_err_p(b1)):
            return b1
        elif al_truthy(xa_air_err_p(b2)):
            return b2
        else:
            return xa_air_ok([tail(cnd), tail(b1), tail(b2)])

# Splits flat switch arguments at the (default ...) clause into arms, default, and trailing clauses.
def xa_air_split_switch_flat(xs, acc):
    if (xs is None):
        return xa_air_err("air-parse: switch missing (default ...) clause")
    elif al_truthy(xa_air_default_clause_p(head(xs))):
        return xa_air_ok([reverse(acc), head(xs), tail(xs)])
    else:
        return xa_air_split_switch_flat(tail(xs), cons(head(xs), acc))

# Parses a switch terminator in grouped or flat arm syntax along with its default target and clauses.
def xa_air_parse_switch_term(raw_args):
    if (xa_list_len(raw_args) < 2):
        return xa_air_err("air-parse: switch requires value, arms, and default")
    else:
        vr = xa_air_parse_operand(head(raw_args))
        rest = tail(raw_args)
        if al_truthy(xa_air_err_p(vr)):
            return vr
        else:
            r1 = head(rest)
            if (al_truthy(xa_air_grouped_sw_arms_p(r1)) and
                (xa_list_len(rest) >= 2) and
                al_truthy(xa_air_default_clause_p(nth(1, rest)))):
                ar = xa_air_parse_sw_arms_loop(r1, None)
                dr = xa_air_parse_blk_ref(nth(1, nth(1, rest)))
                cr = xa_air_parse_clauses_loop(tail(tail(rest)), None, None, None)
                if al_truthy(xa_air_err_p(ar)):
                    return ar
                elif al_truthy(xa_air_err_p(dr)):
                    return dr
                elif al_truthy(xa_air_err_p(cr)):
                    return cr
                else:
                    return xa_air_ok([cons(tail(vr), xa_append_fast(tail(ar), [tail(dr)])), tail(cr)])
            else:
                sr = xa_air_split_switch_flat(rest, None)
                if al_truthy(xa_air_err_p(sr)):
                    return sr
                else:
                    sinfo = tail(sr)
                    ar = xa_air_parse_sw_arms_loop(nth(0, sinfo), None)
                    dr = xa_air_parse_blk_ref(nth(1, nth(1, sinfo)))
                    cr = xa_air_parse_clauses_loop(nth(2, sinfo), None, None, None)
                    if al_truthy(xa_air_err_p(ar)):
                        return ar
                    elif al_truthy(xa_air_err_p(dr)):
                        return dr
                    elif al_truthy(xa_air_err_p(cr)):
                        return cr
                    else:
                        return xa_air_ok([cons(tail(vr), xa_append_fast(tail(ar), [tail(dr)])), tail(cr)])

# Validates that a parsed terminator carries no (facts ...) clause and constructs the air-term record.
def xa_air_finish_term(op, args, ci):
    if (not (nth(0, ci) is None)):
        return xa_air_err("air-parse: terminators cannot have (facts ...) clause")
    else:
        return xa_air_ok(xa_air_mk_term(op, args, nth(1, ci), nth(2, ci)))

# Parses a basic block's final terminator form (br, switch, jump, ret, tailcall, trap, unreachable, h.catch-ret).
def xa_air_parse_term(form):
    if (not (pairp(form) and al_truthy(xa_air_proper_list_p(form)))):
        return xa_air_err("air-parse: malformed terminator")
    else:
        op = xa_air_ident_str(head(form))
        if (op is None):
            return xa_air_err("air-parse: terminator op must be symbol or string")
        elif al_equal(op, "="):
            return xa_air_err("air-parse: block cannot end with = instruction")
        elif al_equal(op, "br"):
            raw = tail(form)
            if (xa_list_len(raw) < 3):
                return xa_air_err("air-parse: br requires cond and 2 targets")
            else:
                fixed = [nth(0, raw), nth(1, raw), nth(2, raw)]
                clauses = tail(tail(tail(raw)))
                brr = xa_air_parse_br_term(fixed)
                cr = xa_air_parse_clauses_loop(clauses, None, None, None)
                if al_truthy(xa_air_err_p(brr)):
                    return brr
                elif al_truthy(xa_air_err_p(cr)):
                    return cr
                else:
                    return xa_air_finish_term(op, tail(brr), tail(cr))
        elif al_equal(op, "switch"):
            swr = xa_air_parse_switch_term(tail(form))
            if al_truthy(xa_air_err_p(swr)):
                return swr
            else:
                swi = tail(swr)
                return xa_air_finish_term(op, nth(0, swi), nth(1, swi))
        elif al_equal(op, "jump"):
            raw = tail(form)
            if (raw is None):
                return xa_air_err("air-parse: jump requires target block")
            else:
                split = xa_air_split_tail_clauses_loop(reverse(tail(raw)), None)
                raw_args = cons(head(raw), head(split))
                clauses = tail(split)
                ar = xa_air_parse_jump_term(raw_args)
                cr = xa_air_parse_clauses_loop(clauses, None, None, None)
                if al_truthy(xa_air_err_p(ar)):
                    return ar
                elif al_truthy(xa_air_err_p(cr)):
                    return cr
                else:
                    return xa_air_finish_term(op, tail(ar), tail(cr))
        else:
            split = xa_air_split_tail_clauses_loop(reverse(tail(form)), None)
            raw_args = head(split)
            clauses = tail(split)
            ar = xa_air_parse_op_args(op, raw_args)
            cr = xa_air_parse_clauses_loop(clauses, None, None, None)
            if al_truthy(xa_air_err_p(ar)):
                return ar
            elif al_truthy(xa_air_err_p(cr)):
                return cr
            else:
                return xa_air_finish_term(op, tail(ar), tail(cr))

# Tests whether an opcode mnemonic names a block terminator rather than an ordinary instruction.
def xa_air_term_op_p(op):
    info = xa_air_op_info_term(op)
    return al_bool((not (info is None)))

# Tail-recursively parses a list of non-empty symbol or string attribute tags.
def xa_air_parse_str_attrs_loop(xs, acc):
    if (xs is None):
        return xa_air_ok(reverse(acc))
    else:
        s = xa_air_ident_str(head(xs))
        if stringp(s):
            return xa_air_parse_str_attrs_loop(tail(xs), cons(s, acc))
        else:
            return xa_air_err("air-parse: attr must be non-empty symbol or string")

# Parses a block's body forms into sequential instructions and requires the final form to be a terminator.
def xa_air_parse_blk_insts_loop(xs, acc):
    if (xs is None):
        return xa_air_err("air-parse: block missing terminator")
    elif (tail(xs) is None):
        lastf = head(xs)
        if (not (pairp(lastf) and al_truthy(xa_air_proper_list_p(lastf)))):
            return xa_air_err("air-parse: malformed block terminator")
        else:
            hd = xa_air_ident_str(head(lastf))
            if al_equal(hd, "="):
                return xa_air_err("air-parse: block cannot end with = instruction")
            elif (stringp(hd) and (not al_truthy(xa_air_term_op_p(hd))) and (not (xa_air_op_info(hd) is None))):
                return xa_air_err(("air-parse: block missing terminator after " + hd))
            else:
                tr = xa_air_parse_term(lastf)
                if al_truthy(xa_air_err_p(tr)):
                    return tr
                else:
                    return xa_air_ok(cons(reverse(acc), tail(tr)))
    else:
        ir = xa_air_parse_inst(head(xs))
        if al_truthy(xa_air_err_p(ir)):
            return ir
        else:
            return xa_air_parse_blk_insts_loop(tail(xs), cons(tail(ir), acc))

# Parses a (block name (params...) [(attrs ...)] insts... term) form into an air-blk record.
def xa_air_parse_block(form, blk_id):
    if (not (pairp(form) and al_truthy(xa_air_proper_list_p(form)) and (xa_list_len(form) >= 4))):
        return xa_air_err("air-parse: malformed block form")
    else:
        hd = xa_air_ident_str(head(form))
        bname = xa_air_ident_str(nth(1, form))
        pforms = nth(2, form)
        rest = tail(tail(tail(form)))
        if (not al_equal(hd, "block")):
            return xa_air_err("air-parse: expected (block ...)")
        elif (bname is None):
            return xa_air_err("air-parse: block name must be non-empty symbol or string")
        elif (not al_truthy(xa_air_proper_list_p(pforms))):
            return xa_air_err("air-parse: block params must be a proper list")
        else:
            pr = xa_air_parse_params_loop(pforms, None)
            if al_truthy(xa_air_err_p(pr)):
                return pr
            else:
                has_attrs = (
                    (
                        (
                            al_equal(xa_air_ident_str(head(head(rest))), "attrs")
                            if al_truthy(xa_air_proper_list_p(head(rest)))
                            else None
                        )
                        if pairp(head(rest))
                        else None
                    )
                    if pairp(rest)
                    else None
                )
                ar = (
                    xa_air_parse_str_attrs_loop(tail(head(rest)), None)
                    if al_truthy(has_attrs)
                    else xa_air_ok(None)
                )
                body = (tail(rest) if al_truthy(has_attrs) else rest)
                if al_truthy(xa_air_err_p(ar)):
                    return ar
                else:
                    br1 = xa_air_parse_blk_insts_loop(body, None)
                    if al_truthy(xa_air_err_p(br1)):
                        return br1
                    else:
                        ilist = head(tail(br1))
                        term = tail(tail(br1))
                        return xa_air_ok(xa_air_mk_blk(blk_id, bname, tail(pr), xa_air_list_to_vec(ilist), term, tail(ar)))

# Registers block parameter SSA bindings into the function value table, rejecting duplicate names.
def xa_air_reg_params_valtbl(params, blk_id, valtbl, valord_rev, vid):
    if (params is None):
        return xa_air_ok([valtbl, valord_rev, vid])
    else:
        p = head(params)
        pname = nth(0, p)
        pty = nth(1, p)
        pfacts = nth(2, p)
        if al_truthy(xa_sb_has_p(pname, valtbl)):
            return xa_air_err(("air-parse: duplicate SSA value " + pname))
        else:
            return xa_air_reg_params_valtbl(tail(params), blk_id, xa_sb_put(pname, [vid, pty, pfacts, blk_id, -1, "param"], valtbl), cons(pname, valord_rev), al_wrap((vid + 1)))

# Registers an instruction's SSA destination bindings into the value table, rejecting duplicate names.
def xa_air_reg_dsts_valtbl(dsts, op, facts, blk_id, idx, valtbl, valord_rev, vid):
    if (dsts is None):
        return xa_air_ok([valtbl, valord_rev, vid])
    else:
        d = head(dsts)
        dname = nth(0, d)
        dty = nth(1, d)
        if al_truthy(xa_sb_has_p(dname, valtbl)):
            return xa_air_err(("air-parse: duplicate SSA value " + dname))
        else:
            return xa_air_reg_dsts_valtbl(tail(dsts), op, facts, blk_id, idx, xa_sb_put(dname, [vid, dty, facts, blk_id, idx, op], valtbl), cons(dname, valord_rev), al_wrap((vid + 1)))

# Walks all instructions in a block to populate the function's SSA value table and definition order.
def xa_air_reg_insts_valtbl(insts, i, n, blk_id, valtbl, valord_rev, vid):
    if (i >= n):
        return xa_air_ok([valtbl, valord_rev, vid])
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        op = xa_air_inst_op(ins)
        facts = xa_air_inst_facts(ins)
        str_2 = xa_air_reg_dsts_valtbl(dsts, op, facts, blk_id, i, valtbl, valord_rev, vid)
        if al_truthy(xa_air_err_p(str_2)):
            return str_2
        else:
            st = tail(str_2)
            return xa_air_reg_insts_valtbl(insts, al_wrap((i + 1)), n, blk_id, nth(0, st), nth(1, st), nth(2, st))

# Parses all blocks in a function while building its value table, definition order, and block-name index.
def xa_air_parse_blocks_loop(bforms, blk_id, blk_acc, valtbl, valord_rev, vid, blkidx):
    if (bforms is None):
        return xa_air_ok([reverse(blk_acc), valtbl, reverse(valord_rev), blkidx])
    else:
        br1 = xa_air_parse_block(head(bforms), blk_id)
        if al_truthy(xa_air_err_p(br1)):
            return br1
        else:
            blk = tail(br1)
            bname = xa_air_blk_name(blk)
            nblkidx = (xa_sb_put(bname, blk_id, blkidx) if (not al_truthy(xa_sb_has_p(bname, blkidx))) else blkidx)
            stpr = xa_air_reg_params_valtbl(xa_air_blk_params(blk), blk_id, valtbl, valord_rev, vid)
            if al_truthy(xa_air_err_p(stpr)):
                return stpr
            else:
                stp = tail(stpr)
                insts = xa_air_blk_insts(blk)
                stir = xa_air_reg_insts_valtbl(insts, 0, al_len(insts), blk_id, nth(0, stp), nth(1, stp), nth(2, stp))
                if al_truthy(xa_air_err_p(stir)):
                    return stir
                else:
                    sti = tail(stir)
                    return xa_air_parse_blocks_loop(tail(bforms), al_wrap((blk_id + 1)), cons(blk, blk_acc), nth(0, sti), nth(1, sti), nth(2, sti), nblkidx)

# Validates that an (entry ...) function attribute lists at least one valid exported alias.
def xa_air_entry_attr_valid_p(xs):
    return (xa_air_entry_aliases_ok_p(xs) if pairp(xs) else None)

# Checks that every entry-point alias in an (entry ...) attribute is a non-empty string or non-t symbol.
def xa_air_entry_aliases_ok_p(xs):
    if (xs is None):
        return True
    else:
        a = head(xs)
        if ((stringp(a) and (al_len(a) > 0)) or
            (symbolp(a) and (not al_equal(a, True)) and (al_len(symbol_to_string(a)) > 0))):
            return xa_air_entry_aliases_ok_p(tail(xs))
        else:
            return None

# Parses a function's (attrs ...) clause, folding effects/caps bitmasks and preserving extra attributes.
def xa_air_parse_fn_attrs_loop(xs, effs, caps, attrs):
    if (xs is None):
        return xa_air_ok([effs, caps, reverse(attrs)])
    else:
        x = head(xs)
        if al_truthy(xa_air_reserved_fn_attr_p(x)):
            return xa_air_err(xa_cat3("air-parse: reserved (", xa_air_ident_str((head(x) if pairp(x) else x)), " ...) clause"))
        elif (pairp(x) and
            al_truthy(xa_air_proper_list_p(x)) and
            al_equal(xa_air_ident_str(head(x)), "effects")):
            er = xa_air_parse_effs_loop(tail(x), effs)
            if al_truthy(xa_air_err_p(er)):
                return er
            else:
                return xa_air_parse_fn_attrs_loop(tail(xs), tail(er), caps, attrs)
        elif (pairp(x) and
            al_truthy(xa_air_proper_list_p(x)) and
            al_equal(xa_air_ident_str(head(x)), "caps")):
            cr = xa_air_parse_caps_loop(tail(x), caps)
            if al_truthy(xa_air_err_p(cr)):
                return cr
            else:
                return xa_air_parse_fn_attrs_loop(tail(xs), effs, tail(cr), attrs)
        elif (pairp(x) and
            al_truthy(xa_air_proper_list_p(x)) and
            al_equal(xa_air_ident_str(head(x)), "entry")):
            if al_truthy(xa_air_entry_attr_valid_p(tail(x))):
                return xa_air_parse_fn_attrs_loop(tail(xs), effs, caps, cons(cons(sym("entry"), tail(x)), attrs))
            else:
                return xa_air_err("air-parse: (entry ...) requires non-empty string or symbol aliases")
        elif (symbolp(x) or stringp(x)):
            s = xa_air_ident_str(x)
            if stringp(s):
                return xa_air_parse_fn_attrs_loop(tail(xs), effs, caps, cons(s, attrs))
            else:
                return xa_air_err("air-parse: empty function attr")
        elif (pairp(x) and al_truthy(xa_air_proper_list_p(x))):
            return xa_air_parse_fn_attrs_loop(tail(xs), effs, caps, cons(x, attrs))
        else:
            return xa_air_err("air-parse: invalid function attr")

# Parses a (func name (params) [-> (rets)] [(attrs ...)] blocks...) form into an air-fn record.
def xa_air_parse_func(form):
    if (not (pairp(form) and al_truthy(xa_air_proper_list_p(form)) and (xa_list_len(form) >= 4))):
        return xa_air_err("air-parse: malformed func form")
    else:
        hd = xa_air_ident_str(head(form))
        fname = xa_air_ident_str(nth(1, form))
        pforms = nth(2, form)
        after_p = tail(tail(tail(form)))
        if (not al_equal(hd, "func")):
            return xa_air_err("air-parse: expected (func ...)")
        elif (fname is None):
            return xa_air_err("air-parse: func name must be non-empty symbol or string")
        elif (not al_truthy(xa_air_proper_list_p(pforms))):
            return xa_air_err("air-parse: func params must be a proper list")
        else:
            pr = xa_air_parse_params_loop(pforms, None)
            if al_truthy(xa_air_err_p(pr)):
                return pr
            else:
                dpr = xa_air_check_dup_params_loop(tail(pr), None)
                if al_truthy(xa_air_err_p(dpr)):
                    return dpr
                else:
                    has_arrow = (pairp(after_p) and al_equal(xa_air_ident_str(head(after_p)), "->"))
                    rr = (
                        (
                            xa_air_parse_rets_loop(nth(1, after_p), None)
                            if (pairp(tail(after_p)) and al_truthy(xa_air_proper_list_p(nth(1, after_p))))
                            else xa_air_err("air-parse: -> must be followed by proper return type list")
                        )
                        if al_truthy(has_arrow)
                        else xa_air_ok(None)
                    )
                    body0 = (tail(tail(after_p)) if al_truthy(has_arrow) else after_p)
                    if al_truthy(xa_air_err_p(rr)):
                        return rr
                    else:
                        has_attrs = (
                            (
                                (
                                    al_equal(xa_air_ident_str(head(head(body0))), "attrs")
                                    if al_truthy(xa_air_proper_list_p(head(body0)))
                                    else None
                                )
                                if pairp(head(body0))
                                else None
                            )
                            if pairp(body0)
                            else None
                        )
                        ar = (
                            xa_air_parse_fn_attrs_loop(tail(head(body0)), 0, 0, None)
                            if al_truthy(has_attrs)
                            else xa_air_ok([0, 0, None])
                        )
                        bforms = (tail(body0) if al_truthy(has_attrs) else body0)
                        if al_truthy(xa_air_err_p(ar)):
                            return ar
                        elif (bforms is None):
                            return xa_air_err("air-parse: func requires at least one block")
                        else:
                            br1 = xa_air_parse_blocks_loop(bforms, 0, None, None, None, 0, None)
                            if al_truthy(xa_air_err_p(br1)):
                                return br1
                            else:
                                ai = tail(ar)
                                bi = tail(br1)
                                return xa_air_ok(
                                    xa_air_mk_fn(
                                        fname,
                                        tail(pr),
                                        tail(rr),
                                        nth(0, ai),
                                        nth(1, ai),
                                        xa_air_list_to_vec(nth(0, bi)),
                                        nth(1, bi),
                                        nth(2, bi),
                                        nth(3, bi),
                                        nth(2, ai)
                                    )
                                )

# Tests whether a value is a non-float integer in the unsigned byte range 0..255.
def xa_air_v_byte_int_p(x):
    return (numberp(x) and (al_bool((not f64p(x))) and (al_bool((x >= 0)) and al_bool((x <= 255)))))

# Validates that a proper list contains only unsigned byte integers (0..255) for static data payloads.
def xa_air_v_byte_list_ok_p(xs):
    if (xs is None):
        return True
    elif pairp(xs):
        if al_truthy(xa_air_v_byte_int_p(head(xs))):
            return xa_air_v_byte_list_ok_p(tail(xs))
        else:
            return None
    else:
        return None

# Tail-recursively verifies that every element of a vector is an unsigned byte (0..255).
def xa_air_v_byte_vec_ok_loop(v, i, n):
    if (i >= n):
        return True
    elif al_truthy(xa_air_v_byte_int_p(al_vec_ref(v, i))):
        return xa_air_v_byte_vec_ok_loop(v, al_wrap((i + 1)), n)
    else:
        return None

# Tests whether a value is a vector of valid unsigned bytes (0..255).
def xa_air_v_byte_vec_ok_p(v):
    return (xa_air_v_byte_vec_ok_loop(v, 0, al_len(v)) if vecp(v) else None)

# Validates static (data ...) payload shapes for bytes (string/byte-list/byte-vec) and raw (plus integers).
def xa_air_v_data_payload_ok_p(kind, payload):
    if al_equal(kind, "bytes"):
        return (
            True
            if stringp(payload)
            else al_or(xa_air_v_byte_list_ok_p(payload), lambda: xa_air_v_byte_vec_ok_p(payload))
        )
    elif al_equal(kind, "raw"):
        return (
            True
            if (numberp(payload) and (not f64p(payload)))
            else (
                True
                if stringp(payload)
                else al_or(xa_air_v_byte_list_ok_p(payload), lambda: xa_air_v_byte_vec_ok_p(payload))
            )
        )
    else:
        return True

# Checks whether a static data kind is a known heap header kind, bytes, or raw.
def xa_air_data_kind_valid_p(k):
    return (al_bool((not (xa_air_kind_info(k) is None))) or (al_equal(k, "bytes") or al_equal(k, "raw")))

# Parses a module-level (data label kind payload) declaration after validating its kind and payload.
def xa_air_parse_data(form):
    if (not (pairp(form) and al_truthy(xa_air_proper_list_p(form)) and al_equal(xa_list_len(form), 4))):
        return xa_air_err("air-parse: (data LABEL KIND PAYLOAD) expects 3 arguments")
    else:
        lbl = xa_air_ident_str(nth(1, form))
        kind = xa_air_ident_str(nth(2, form))
        payload = nth(3, form)
        if ((not stringp(lbl)) or (not stringp(kind))):
            return xa_air_err("air-parse: data label and kind must be non-empty symbols or strings")
        elif (not al_truthy(xa_air_data_kind_valid_p(kind))):
            return xa_air_err(("air-parse: invalid data kind " + kind))
        elif (not al_truthy(xa_air_v_data_payload_ok_p(kind, payload))):
            return xa_air_err(xa_cat4("air-parse: invalid ", kind, " data payload on ", lbl))
        else:
            return xa_air_ok([lbl, kind, payload])

# Partitions top-level module body forms into (attrs ...), (data ...), and (func ...) lists.
def xa_air_parse_mod_items(items, data_acc, fn_acc, attr_acc):
    if (items is None):
        return xa_air_ok([reverse(data_acc), reverse(fn_acc), reverse(attr_acc)])
    else:
        it = head(items)
        if (not (pairp(it) and al_truthy(xa_air_proper_list_p(it)))):
            return xa_air_err("air-parse: malformed module item")
        else:
            hd = xa_air_ident_str(head(it))
            if al_equal(hd, "attrs"):
                ar = xa_air_parse_str_attrs_loop(tail(it), None)
                if al_truthy(xa_air_err_p(ar)):
                    return ar
                else:
                    return xa_air_parse_mod_items(tail(items), data_acc, fn_acc, xa_rev_prepend(tail(ar), attr_acc))
            elif al_equal(hd, "data"):
                dr = xa_air_parse_data(it)
                if al_truthy(xa_air_err_p(dr)):
                    return dr
                else:
                    return xa_air_parse_mod_items(tail(items), cons(tail(dr), data_acc), fn_acc, attr_acc)
            elif al_equal(hd, "func"):
                fr = xa_air_parse_func(it)
                if al_truthy(xa_air_err_p(fr)):
                    return fr
                else:
                    return xa_air_parse_mod_items(tail(items), data_acc, cons(tail(fr), fn_acc), attr_acc)
            else:
                return xa_air_err(("air-parse: unknown module item " + (hd if stringp(hd) else "")))

# Parses an (air-module name ...) S-expression into a complete air-mod record.
def xa_air_parse_mod(form):
    if (not (pairp(form) and al_truthy(xa_air_proper_list_p(form)) and (xa_list_len(form) >= 2))):
        return xa_air_err("air-parse: expected (air-module NAME ...)")
    else:
        hd = xa_air_ident_str(head(form))
        mname = xa_air_ident_str(nth(1, form))
        if (not al_equal(hd, "air-module")):
            return xa_air_err("air-parse: expected air-module")
        elif (mname is None):
            return xa_air_err("air-parse: module name must be non-empty symbol or string")
        else:
            ir = xa_air_parse_mod_items(tail(tail(form)), None, None, None)
            if al_truthy(xa_air_err_p(ir)):
                return ir
            else:
                info = tail(ir)
                return xa_air_ok(xa_air_mk_mod(mname, nth(0, info), nth(1, info), nth(2, info)))

# Reads textual AIR source via xa-std-parse-lisp and parses its single top-level air-module.
def xa_air_parse_str(src):
    if (not stringp(src)):
        return xa_air_err("air-parse: expected string source")
    else:
        forms = xa_std_parse_lisp(src)
        if (forms is None):
            return xa_air_err("air-parse: empty input")
        elif (not al_truthy(xa_air_proper_list_p(forms))):
            return xa_air_err("air-parse: malformed top-level forms")
        elif pairp(tail(forms)):
            return xa_air_err("air-parse: expected single air-module form")
        else:
            return xa_air_parse_mod(head(forms))

# Renders a normalized scalar or SIMD vector AIR type to its canonical S-expression string.
def xa_air_fmt_type(ty) -> str:
    if stringp(ty):
        return xa_air_sym_repr(ty)
    elif (pairp(ty) and al_equal(head(ty), sym("vec"))):
        return xa_cat5("(v ", xa_air_sym_repr(nth(1, ty)), " ", number_to_string(nth(2, ty)), ")")
    else:
        return "val"

# Renders an atomic or structured AIR refinement fact (kind, tag, range, len-of, len-is, len-class) to canonical text.
def xa_air_fmt_fact(f) -> str:
    if stringp(f):
        return xa_air_sym_repr(f)
    elif pairp(f):
        hd = head(f)
        if al_equal(hd, "kind"):
            return ("(kind " + (xa_air_sym_repr(nth(1, f)) + ")"))
        elif al_equal(hd, "tag"):
            return ("(tag " + (number_to_string(nth(1, f)) + ")"))
        elif al_equal(hd, "range"):
            return xa_cat5("(range ", number_to_string(nth(1, f)), " ", number_to_string(nth(2, f)), ")")
        elif al_equal(hd, "len-of"):
            return ("(len-of " + (xa_air_sym_repr(nth(1, f)) + ")"))
        elif al_equal(hd, "len-is"):
            return ("(len-is " + (number_to_string(nth(1, f)) + ")"))
        elif al_equal(hd, "len-class"):
            return ("(len-class " + (xa_air_sym_repr(nth(1, f)) + ")"))
        elif (al_equal(hd, "len-lin") or al_equal(hd, "shape") or al_equal(hd, "cert")):
            return xa_air_wproof_fmt_fact(f)
        else:
            return xa_std_format_sexp(f)
    else:
        return xa_std_format_sexp(f)

# Tail-recursively formats a list of refinement facts into printable strings.
def xa_air_fmt_facts_loop(fs: list[Any], acc: XaAirStrList) -> XaAirStrList:
    return xa_air_map_list_loop(xa_air_fmt_fact, fs, acc)

# Formats a function or block parameter as (name type) or (name type (facts...)).
def xa_air_fmt_param(p: list[Any]) -> str:
    nm = xa_air_sym_repr(nth(0, p))
    ty = xa_air_fmt_type(nth(1, p))
    fs = nth(2, p)
    if (fs is None):
        return xa_cat5("(", nm, " ", ty, ")")
    else:
        return xa_cat5("(", nm, " ", ty, xa_cat3(" (", xa_air_join_sp(xa_air_fmt_facts_loop(fs, None)), "))"))

# Formats a parameter list as a parenthesized, space-separated sequence.
def xa_air_fmt_params_loop(ps: list[Any], acc: XaAirStrList) -> str:
    if (ps is None):
        return xa_cat3("(", xa_air_join_sp(reverse(acc)), ")")
    else:
        return xa_air_fmt_params_loop(tail(ps), cons(xa_air_fmt_param(head(ps)), acc))

# Formats a function's return type list as a parenthesized, space-separated sequence.
def xa_air_fmt_rets_loop(rs: list[Any], acc: XaAirStrList) -> str:
    if (rs is None):
        return xa_cat3("(", xa_air_join_sp(reverse(acc)), ")")
    else:
        return xa_air_fmt_rets_loop(tail(rs), cons(xa_air_fmt_type(head(rs)), acc))

# Renders a float immediate as (f literal) for hex/numeric literals or (f "str") for special values.
def xa_air_fmt_imm_f(s: str) -> str:
    if (al_truthy(xa_air_hex_imm_p(s)) or al_truthy(xa_std_fl_lit_p(s))):
        return xa_cat3("(f ", s, ")")
    else:
        return xa_cat3("(f ", xa_std_escape_str(s), ")")

# Renders a non-block-ref AIR operand (SSA var or tagged immediate) into canonical syntax.
def xa_air_fmt_simple_operand(opnd) -> str:
    if (not pairp(opnd)):
        return xa_std_format_sexp(opnd)
    else:
        tag = head(opnd)
        if al_equal(tag, sym("var")):
            return xa_air_sym_repr(nth(1, opnd))
        elif al_equal(tag, sym("imm-i")):
            return xa_cat3("(i ", number_to_string(nth(1, opnd)), ")")
        elif al_equal(tag, sym("imm-f")):
            return xa_air_fmt_imm_f(nth(1, opnd))
        elif al_equal(tag, sym("imm-nil")):
            return "nil"
        elif al_equal(tag, sym("imm-t")):
            return "t"
        elif al_equal(tag, sym("imm-sym")):
            return xa_cat3("(sym ", xa_air_sym_repr(nth(1, opnd)), ")")
        elif al_equal(tag, sym("imm-str")):
            return xa_cat3("(str ", xa_std_escape_str(nth(1, opnd)), ")")
        elif al_equal(tag, sym("imm-data")):
            return xa_cat3("(data ", xa_air_sym_repr(nth(1, opnd)), ")")
        elif al_equal(tag, sym("imm-type")):
            return xa_cat3("(type ", xa_air_fmt_type(nth(1, opnd)), ")")
        elif al_equal(tag, sym("imm-kind")):
            return xa_cat3("(kind ", xa_air_sym_repr(nth(1, opnd)), ")")
        elif al_equal(tag, sym("imm-fact")):
            return xa_cat3("(fact ", xa_air_fmt_fact(nth(1, opnd)), ")")
        elif al_equal(tag, sym("blk-ref")):
            raise RuntimeError("air-print: nested blk-ref not allowed in block-ref args")
        else:
            return xa_std_format_sexp(opnd)

# Tail-recursively formats a list of simple operands into canonical text fragments.
def xa_air_fmt_simple_op_list_loop(xs: list[Any], acc: XaAirStrList) -> XaAirStrList:
    return xa_air_map_list_loop(xa_air_fmt_simple_operand, xs, acc)

# Renders a block reference as a parenthesized (label args...) form (used in switch and h.case arms).
def xa_air_fmt_blk_ref_list(br1: list[Any]) -> str:
    bn = xa_air_sym_repr(nth(1, br1))
    args = nth(2, br1)
    if (args is None):
        return xa_cat3("(", bn, ")")
    else:
        return xa_cat4("(", bn, " ", (xa_air_join_sp(xa_air_fmt_simple_op_list_loop(args, None)) + ")"))

# Renders a br target as bare label when nullary or (label args...) when passing block arguments.
def xa_air_fmt_blk_ref_br(br1: list[Any]) -> str:
    bn = xa_air_sym_repr(nth(1, br1))
    args = nth(2, br1)
    if (args is None):
        return bn
    else:
        return xa_cat4("(", bn, " ", (xa_air_join_sp(xa_air_fmt_simple_op_list_loop(args, None)) + ")"))

# Renders a switch arm key as a decimal integer or canonical AIR symbol.
def xa_air_fmt_sw_key(k) -> str:
    if numberp(k):
        return number_to_string(k)
    else:
        return xa_air_sym_repr(k)

# Renders a (sw-arm key blk-ref) entry as (key (label args...)).
def xa_air_fmt_sw_arm(arm: list[Any]) -> str:
    k = xa_air_fmt_sw_key(nth(1, arm))
    br1 = xa_air_fmt_blk_ref_list(nth(2, arm))
    return xa_cat5("(", k, " ", br1, ")")

# Renders any instruction operand, including (blk label args...) references and sw-arm entries.
def xa_air_fmt_operand(opnd) -> str:
    if (not pairp(opnd)):
        return xa_std_format_sexp(opnd)
    else:
        tag = head(opnd)
        if al_equal(tag, sym("blk-ref")):
            bn = xa_air_sym_repr(nth(1, opnd))
            args = nth(2, opnd)
            if (args is None):
                return xa_cat3("(blk ", bn, ")")
            else:
                return xa_cat3("(blk ", bn, (" " + (xa_air_join_sp(xa_air_fmt_simple_op_list_loop(args, None)) + ")")))
        elif al_equal(tag, sym("sw-arm")):
            return xa_air_fmt_sw_arm(opnd)
        else:
            return xa_air_fmt_simple_operand(opnd)

# Tail-recursively formats a list of general AIR operands into canonical strings.
def xa_air_fmt_op_list_loop(xs: list[Any], acc: XaAirStrList) -> XaAirStrList:
    return xa_air_map_list_loop(xa_air_fmt_operand, xs, acc)

# Renders an attribute entry as its dedicated clause (ord/reuse/cap/eff) or generic (attr k v).
def xa_air_fmt_attr(kv):
    if (not (pairp(kv) and pairp(tail(kv)))):
        return xa_cat3("(attr unknown ", xa_std_format_sexp(kv), ")")
    else:
        k = nth(0, kv)
        v = nth(1, kv)
        if al_equal(k, "ord"):
            return xa_cat3("(ord ", (xa_air_sym_repr(v) if stringp(v) else xa_std_format_sexp(v)), ")")
        elif al_equal(k, "reuse"):
            if (v is None):
                return "(reuse nil)"
            else:
                return "(reuse t)"
        elif al_equal(k, "wproof"):
            return xa_air_wproof_fmt_clause(v)
        elif al_equal(k, "cap"):
            return xa_cat3("(cap ", (xa_air_sym_repr(v) if stringp(v) else xa_std_format_sexp(v)), ")")
        elif al_equal(k, "eff"):
            if numberp(v):
                names = xa_air_eff_names(v)
                if (names is None):
                    return "(eff 0)"
                else:
                    return xa_cat3("(eff ", xa_air_join_sp(names), ")")
            else:
                return xa_cat3("(eff ", (xa_air_sym_repr(v) if stringp(v) else xa_std_format_sexp(v)), ")")
        else:
            return xa_cat5(
                "(attr ",
                (xa_air_sym_repr(k) if stringp(k) else xa_std_format_sexp(k)),
                " ",
                xa_std_format_sexp(v),
                ")"
            )

# Tail-recursively formats an instruction or terminator attribute list into trailing clause strings.
def xa_air_fmt_attrs_clauses(attrs, acc):
    if (attrs is None):
        return reverse(acc)
    else:
        return xa_air_fmt_attrs_clauses(tail(attrs), cons(xa_air_fmt_attr(head(attrs)), acc))

# Extracts the integer source position from a plain fixnum or an inlined `#(inl pos chain)` tag.
def xa_air_fmt_src_pos(src):
    if numberp(src):
        return src
    elif (vecp(src) and (al_len(src) >= 2) and al_eq(src[0], sym("inl"))):
        return src[1]
    else:
        return None

# Assembles trailing (facts ...), (src ...), and attribute clauses for canonical printing.
def xa_air_fmt_tail_clauses(facts, src, attrs):
    c1 = (
        None
        if (facts is None)
        else [xa_cat3("(facts ", xa_air_join_sp(xa_air_fmt_facts_loop(facts, None)), ")")]
    )
    spos = xa_air_fmt_src_pos(src)
    c2 = (c1 if (spos is None) else xa_append_fast(c1, [xa_cat3("(src ", number_to_string(spos), ")")]))
    c3 = (c2 if (attrs is None) else xa_append_fast(c2, xa_air_fmt_attrs_clauses(attrs, None)))
    return c3

# Formats a single SSA destination binding as (name type).
def xa_air_fmt_dst(d):
    return xa_cat5("(", xa_air_sym_repr(nth(0, d)), " ", xa_air_fmt_type(nth(1, d)), ")")

# Formats a multi-value SSA destination list as ((v1 t1) (v2 t2) ...).
def xa_air_fmt_dsts_loop(ds, acc):
    if (ds is None):
        return xa_cat3("(", xa_air_join_sp(reverse(acc)), ")")
    else:
        return xa_air_fmt_dsts_loop(tail(ds), cons(xa_air_fmt_dst(head(ds)), acc))

# Formats an instruction's destination list, omitting outer parens for single-result bindings.
def xa_air_fmt_dsts(ds):
    if (tail(ds) is None):
        return xa_air_fmt_dst(head(ds))
    else:
        return xa_air_fmt_dsts_loop(ds, None)

# Separates h.case arguments into formatted arms, the optional default block ref, and trailing operands.
def xa_air_split_hcase_args(xs, arms_acc, def_blk, extra_acc):
    if (xs is None):
        return [reverse(arms_acc), def_blk, reverse(extra_acc)]
    else:
        x = head(xs)
        if (pairp(x) and al_equal(head(x), sym("sw-arm")) and (def_blk is None) and (extra_acc is None)):
            return xa_air_split_hcase_args(tail(xs), cons(xa_air_fmt_sw_arm(x), arms_acc), def_blk, extra_acc)
        elif (pairp(x) and al_equal(head(x), sym("blk-ref")) and (def_blk is None) and (extra_acc is None)):
            return xa_air_split_hcase_args(tail(xs), arms_acc, x, extra_acc)
        else:
            return xa_air_split_hcase_args(tail(xs), arms_acc, def_blk, cons(xa_air_fmt_operand(x), extra_acc))

# Formats h.case into its canonical grouped-arms and (default ...) token sequence.
def xa_air_fmt_hcase_parts(args):
    if (args is None):
        return ["h.case"]
    else:
        vstr = xa_air_fmt_operand(head(args))
        hc = xa_air_split_hcase_args(tail(args), None, None, None)
        arms = nth(0, hc)
        def_blk = nth(1, hc)
        extras = nth(2, hc)
        arms_str = xa_cat3("(", xa_air_join_sp(arms), ")")
        p1 = ["h.case", vstr, arms_str]
        p2 = (
            p1
            if (def_blk is None)
            else xa_append_fast(p1, [xa_cat3("(default ", xa_air_fmt_blk_ref_list(def_blk), ")")])
        )
        return xa_append_fast(p2, extras)

# Renders the (op args...) RHS expression of an assignment instruction, special-casing h.case.
def xa_air_fmt_call_str(op, args):
    if al_equal(op, "h.case"):
        return xa_cat3("(", xa_air_join_sp(xa_air_fmt_hcase_parts(args)), ")")
    else:
        sop = xa_air_sym_repr(op)
        if (args is None):
            return xa_cat3("(", sop, ")")
        else:
            return xa_cat5("(", sop, " ", xa_air_join_sp(xa_air_fmt_op_list_loop(args, None)), ")")

# Renders a single AIR instruction line (assignment or void form) with 6-space indentation and clauses.
def xa_air_fmt_inst(ins):
    dsts = xa_air_inst_dsts(ins)
    op = xa_air_inst_op(ins)
    args = xa_air_inst_args(ins)
    facts = xa_air_inst_facts(ins)
    src = xa_air_inst_src(ins)
    attrs = xa_air_inst_attrs(ins)
    clauses = xa_air_fmt_tail_clauses(facts, src, attrs)
    if (dsts is None):
        base_parts = (
            xa_air_fmt_hcase_parts(args)
            if al_equal(op, "h.case")
            else cons(xa_air_sym_repr(op), xa_air_fmt_op_list_loop(args, None))
        )
        parts = xa_append_fast(base_parts, clauses)
        return xa_cat3("      (", xa_air_join_sp(parts), ")")
    else:
        dstr = xa_air_fmt_dsts(dsts)
        cstr = xa_air_fmt_call_str(op, args)
        if (clauses is None):
            return xa_cat5("      (= ", dstr, " ", cstr, ")")
        else:
            return xa_cat5("      (= ", dstr, (" " + cstr), (" " + xa_air_join_sp(clauses)), ")")

# Splits a switch terminator's argument tail into formatted arms and the final default block ref.
def xa_air_fmt_switch_arms(xs, arms_acc):
    if (xs is None):
        return cons(reverse(arms_acc), None)
    elif (tail(xs) is None):
        return cons(reverse(arms_acc), head(xs))
    else:
        return xa_air_fmt_switch_arms(tail(xs), cons(xa_air_fmt_sw_arm(head(xs)), arms_acc))

# Renders a block's terminator line with canonical syntax for jump, br, switch, and general terminators.
def xa_air_fmt_term(tm):
    op = xa_air_term_op(tm)
    args = xa_air_term_args(tm)
    src = xa_air_term_src(tm)
    attrs = xa_air_term_attrs(tm)
    clauses = xa_air_fmt_tail_clauses(None, src, attrs)
    core = ((
        lambda br1:
            (
                lambda bn:
                    (lambda bargs: cons("jump", cons(bn, xa_air_fmt_simple_op_list_loop(bargs, None))))(nth(2, br1))
            )(xa_air_sym_repr(nth(1, br1)))
    )(head(args)) if (al_equal(op, "jump") and
        pairp(args) and
        pairp(head(args)) and
        al_equal(head(head(args)), sym("blk-ref"))) else ([
        "br",
        xa_air_fmt_operand(nth(0, args)),
        xa_air_fmt_blk_ref_br(nth(1, args)),
        xa_air_fmt_blk_ref_br(nth(2, args))
    ] if (al_equal(op, "br") and al_equal(xa_list_len(args), 3)) else ((
        lambda vstr:
            (
                lambda sa:
                    (
                        lambda arms_str:
                            (
                                lambda def_str:
                                    ["switch", vstr, arms_str, def_str]
                            )(xa_cat3("(default ", xa_air_fmt_blk_ref_list(tail(sa)), ")"))
                    )(xa_cat3("(", xa_air_join_sp(head(sa)), ")"))
            )(xa_air_fmt_switch_arms(tail(args), None))
    )(xa_air_fmt_operand(head(args))) if (al_equal(op, "switch") and (xa_list_len(args) >= 2)) else cons(xa_air_sym_repr(op), xa_air_fmt_op_list_loop(args, None)))))
    return xa_cat3("      (", xa_air_join_sp(xa_append_fast(core, clauses)), ")")

# Tail-recursively formats a list of attribute symbol names using canonical escaping.
def xa_air_fmt_sym_list(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_fmt_sym_list(tail(xs), cons(xa_air_sym_repr(head(xs)), acc))

# Appends all formatted instructions of a basic block onto a reversed string accumulator.
def xa_air_fmt_blk_insts(insts, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_fmt_blk_insts(insts, al_wrap((i + 1)), n, cons("\n", cons(xa_air_fmt_inst(al_vec_ref(insts, i)), acc)))

# Appends a formatted (block ...) form (header, attrs, instructions, terminator) onto a reversed accumulator.
def xa_air_fmt_block(blk, acc):
    bname = xa_air_sym_repr(xa_air_blk_name(blk))
    pstr = xa_air_fmt_params_loop(xa_air_blk_params(blk), None)
    attrs = xa_air_blk_attrs(blk)
    insts = xa_air_blk_insts(blk)
    term = xa_air_blk_term(blk)
    acc1 = cons("\n", cons(xa_cat4("    (block ", bname, " ", pstr), acc))
    acc2 = (
        acc1
        if (attrs is None)
        else cons(
            "\n",
            cons(xa_cat3("      (attrs ", xa_air_join_sp(xa_air_fmt_sym_list(attrs, None)), ")"), acc1)
        )
    )
    acc3 = xa_air_fmt_blk_insts(insts, 0, al_len(insts), acc2)
    acc4 = cons(")", cons(xa_air_fmt_term(term), acc3))
    return acc4

# Appends all formatted basic blocks of a function onto a reversed string accumulator.
def xa_air_fmt_fn_blocks(blocks, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_fmt_fn_blocks(blocks, al_wrap((i + 1)), n, xa_air_fmt_block(al_vec_ref(blocks, i), cons("\n", acc)))

# Formats non-effects/non-caps function attributes for inclusion in a function's (attrs ...) clause.
def xa_air_fmt_fn_extra_attrs(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        if al_equal(x, "mod-local"):
            return xa_air_fmt_fn_extra_attrs(tail(xs), acc)
        else:
            return xa_air_fmt_fn_extra_attrs(tail(xs), cons(
                (xa_air_sym_repr(x) if stringp(x) else (xa_air_wproof_fmt_body(x) if (pairp(x) and al_equal(head(x), "wproof-body")) else xa_std_format_sexp(x))),
                acc
            ))

# Collects formatted (effects ...), (caps ...), and extra attribute entries for a function header.
def xa_air_fmt_fn_attrs(fn):
    effs = xa_air_fn_effects(fn)
    caps = xa_air_fn_caps(fn)
    extra = xa_air_fn_attrs(fn)
    p1 = (
        None
        if al_equal(effs, 0)
        else [xa_cat3("(effects ", xa_air_join_sp(xa_air_eff_names(effs)), ")")]
    )
    p2 = (
        p1
        if al_equal(caps, 0)
        else xa_append_fast(p1, [xa_cat3("(caps ", xa_air_join_sp(xa_air_cap_names(caps)), ")")])
    )
    p3 = (p2 if (extra is None) else xa_append_fast(p2, xa_air_fmt_fn_extra_attrs(extra, None)))
    return p3

# Appends a complete formatted (func ...) definition onto a reversed string accumulator.
def xa_air_fmt_fn_into(fn, acc):
    fname = xa_air_sym_repr(xa_air_fn_name(fn))
    pstr = xa_air_fmt_params_loop(xa_air_fn_params(fn), None)
    rstr = xa_air_fmt_rets_loop(xa_air_fn_rets(fn), None)
    fattrs = xa_air_fmt_fn_attrs(fn)
    blocks = xa_air_fn_blocks(fn)
    hdr = xa_cat5("  (func ", fname, " ", pstr, (" -> " + rstr))
    acc1 = cons(hdr, acc)
    __th_1 = (
        acc1
        if (fattrs is None)
        else cons(xa_cat3("    (attrs ", xa_air_join_sp(fattrs), ")"), cons("\n", acc1))
    )
    __th_2 = xa_air_fmt_fn_blocks(blocks, 0, al_len(blocks), __th_1)
    return cons(")", __th_2)

# Renders a single air-fn record to a canonical S-expression string.
def xa_air_print_fn(fn):
    return xa_join_rev(xa_air_fmt_fn_into(fn, None))

# Appends all formatted (data ...) declarations of a module onto a reversed string accumulator.
def xa_air_fmt_mod_data(ds, acc):
    if (ds is None):
        return acc
    else:
        d = head(ds)
        line = xa_cat5(
            "  (data ",
            xa_air_sym_repr(nth(0, d)),
            " ",
            xa_air_sym_repr(nth(1, d)),
            (" " + (xa_std_format_sexp(nth(2, d)) + ")"))
        )
        return xa_air_fmt_mod_data(tail(ds), cons(line, cons("\n", acc)))

# Appends all formatted (func ...) definitions of a module onto a reversed string accumulator.
def xa_air_fmt_mod_funcs(fns, acc):
    if (fns is None):
        return acc
    else:
        return xa_air_fmt_mod_funcs(tail(fns), xa_air_fmt_fn_into(head(fns), cons("\n", acc)))

# Renders a complete air-mod record to a canonical round-trippable S-expression string.
def xa_air_print_mod(mod):
    mname = xa_air_sym_repr(xa_air_mod_name(mod))
    attrs = xa_air_mod_attrs(mod)
    data = xa_air_mod_data(mod)
    funcs = xa_air_mod_funcs(mod)
    acc0 = [("(air-module " + mname)]
    __th_1 = (
        acc0
        if (attrs is None)
        else cons(xa_cat3("  (attrs ", xa_air_join_sp(xa_air_fmt_sym_list(attrs, None)), ")"), cons("\n", acc0))
    )
    __th_2 = xa_air_fmt_mod_data(data, __th_1)
    __th_3 = xa_air_fmt_mod_funcs(funcs, __th_2)
    __th_4 = cons(")", __th_3)
    return xa_join_rev(__th_4)

# Claim-fact errors of function `fn` (consed onto `acc`): C-F1 `len-lin` / `shape` only on entry and `body_0` loop
# parameters with peers among the same parameters and never on an instruction; C-F2 no `cert` wrapper anywhere and
# no claim in AIR-L (a function with no AIR-H operation beyond `h.const` / `h.refine`); C-F3 a `shape` names a
# `__struct_` symbol; C-N1 no `nt:` string in an attribute, a fact or an `h.const` type.
def xa_air_wproof_fact_errs(fn, fname, acc):
    blocks = xa_air_fn_blocks(fn)
    l_p = al_bool((not al_truthy(xa_air_wproof_h_ops_p(blocks, 0))))
    e0 = xa_air_wproof_ps_errs(xa_air_fn_params(fn), xa_air_fn_params(fn), True, l_p, fname, acc)
    e1 = (
        cons(("[AIR verify] " + (fname + ": nt: string survives (C-N1)")), e0)
        if al_truthy(xa_air_wproof_nt_p(xa_air_fn_attrs(fn), 4096))
        else e0
    )
    return xa_air_wproof_blk_errs(blocks, 0, l_p, fname, e1)

# True when a block of `blocks` from `b` holds an AIR-H operation other than `h.const` / `h.refine`.
def xa_air_wproof_h_ops_p(blocks, b):
    if (b >= al_len(blocks)):
        return None
    elif al_truthy(xa_air_wproof_h_insts_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0)):
        return True
    else:
        return xa_air_wproof_h_ops_p(blocks, al_wrap((b + 1)))

# Scan of instructions `i..` for xa-air-wproof-h-ops-p.
def xa_air_wproof_h_insts_p(insts, i):
    if (i >= al_len(insts)):
        return None
    elif al_truthy((
        lambda o:
            (
                (al_bool((not al_equal(o, "h.const"))) and al_bool((not al_equal(o, "h.refine"))))
                if al_truthy(string_eq_at(o, 0, "h."))
                else None
            )
    )(str(xa_air_inst_op(al_vec_ref(insts, i))))):
        return True
    else:
        return xa_air_wproof_h_insts_p(insts, al_wrap((i + 1)))

# Errors of blocks `b..`: their parameters (claims allowed only on block 0 and `body_0` of AIR-H) and instructions.
def xa_air_wproof_blk_errs(blocks, b, l_p, fname, acc):
    if (b >= al_len(blocks)):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        ps = xa_air_blk_params(blk)
        e1 = xa_air_wproof_ps_errs(ps, ps, (al_bool(al_num_eq(b, 0)) or al_equal(xa_air_blk_name(blk), "body_0")), l_p, fname, acc)
        return xa_air_wproof_blk_errs(blocks, al_wrap((b + 1)), l_p, fname, xa_air_wproof_inst_errs(xa_air_blk_insts(blk), 0, fname, e1))

# Errors of parameters `ps` (peer scope `all`, claims placed legally when `ok-place` and not AIR-L `l-p`).
def xa_air_wproof_ps_errs(ps, all, ok_place, l_p, fname, acc):
    if (ps is None):
        return acc
    else:
        return xa_air_wproof_ps_errs(tail(ps), all, ok_place, l_p, fname, xa_air_wproof_fs_errs(xa_air_v_param_facts(head(ps)), all, ok_place, l_p, fname, acc))

# Errors of the fact list `fs` of one parameter.
def xa_air_wproof_fs_errs(fs, all, ok_place, l_p, fname, acc):
    if (fs is None):
        return acc
    else:
        f = head(fs)
        h = (str(head(f)) if pairp(f) else "")
        e = ("nt: string survives (C-N1)" if al_truthy(xa_air_wproof_nt_p(f, 256)) else ("internal (cert ...) fact (C-F2)" if al_equal(h, "cert") else (None if (not (al_equal(h, "len-lin") or al_equal(h, "shape"))) else ("len-lin / shape claim survives into AIR-L (C-F2)" if al_truthy(l_p) else ("len-lin / shape claim off an entry or body_0 parameter (C-F1)" if (not al_truthy(ok_place)) else ("shape names no struct symbol (C-F3)" if (al_equal(h, "shape") and (not al_truthy(string_eq_at(str(nth(1, f)), 0, "__struct_")))) else ("len-lin peer is no parameter of the same list (C-F1)" if (al_equal(h, "len-lin") and (not al_truthy(xa_air_wproof_peers_in_p(tail(tail(f)), all)))) else None)))))))
        return xa_air_wproof_fs_errs(tail(fs), all, ok_place, l_p, fname, (acc if (e is None) else cons(("[AIR verify] " + (fname + (": " + e))), acc)))

# True when every `(C P)` term of `ts` names a parameter of `ps`.
def xa_air_wproof_peers_in_p(ts, ps):
    if (ts is None):
        return True
    elif (pairp(head(ts)) and al_truthy(xa_air_wproof_param_named_p(ps, str(nth(1, head(ts)))))):
        return xa_air_wproof_peers_in_p(tail(ts), ps)
    else:
        return None

# True when a parameter of `ps` is named `n`.
def xa_air_wproof_param_named_p(ps, n):
    if (ps is None):
        return None
    elif al_equal(xa_air_v_param_name(head(ps)), n):
        return True
    else:
        return xa_air_wproof_param_named_p(tail(ps), n)

# Errors of instructions `i..`: a claim or `cert` in instruction facts (C-F1 / C-F2) and `nt:` strings (C-N1).
def xa_air_wproof_inst_errs(insts, i, fname, acc):
    if (i >= al_len(insts)):
        return acc
    else:
        x = al_vec_ref(insts, i)
        e = ("claim or (cert ...) fact on an instruction (C-F1/C-F2)" if al_truthy(xa_air_wproof_facts_claim_p(xa_air_inst_facts(x))) else ("nt: string survives (C-N1)" if (al_truthy(xa_air_wproof_nt_p(xa_air_inst_facts(x), 256)) or
            al_truthy(xa_air_wproof_nt_p(xa_air_inst_attrs(x), 256)) or
            (al_equal(str(xa_air_inst_op(x)), "h.const") and
                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(x))), sym("imm-type")) and
                al_truthy(xa_air_wproof_nt_p(xa_air_inst_args(x), 64)))) else None))
        return xa_air_wproof_inst_errs(insts, al_wrap((i + 1)), fname, (acc if (e is None) else cons(("[AIR verify] " + (fname + (": " + e))), acc)))

# True when the tree `x` (at most `k` nodes visited) holds a string or symbol starting with `nt:`.
def xa_air_wproof_nt_p(x, k):
    return xa_air_wproof_nt_loop([x], k)

# Worklist loop of xa-air-wproof-nt-p.
def xa_air_wproof_nt_loop(stk, k):
    if ((stk is None) or (k <= 0)):
        return None
    elif pairp(head(stk)):
        return xa_air_wproof_nt_loop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), al_wrap((k - 1)))
    elif ((stringp(head(stk)) or (symbolp(head(stk)) and (not (head(stk) is None)))) and
        al_truthy(string_eq_at(str(head(stk)), 0, "nt:"))):
        return True
    else:
        return xa_air_wproof_nt_loop(tail(stk), al_wrap((k - 1)))

# Defensive peer drop (Section 7.1) at the start of the AIR-L pipeline: every `len-of` fact on a parameter that names
# no value of `fn`, and every `len-lin` / `shape` / `cert` claim, is removed; `fn` itself when none is present.
def xa_air_wproof_peer_drop(fn):
    blocks = xa_air_fn_blocks(fn)
    if (not (vecp(blocks) and
        (al_truthy(xa_air_wproof_pd_ps_p(xa_air_fn_params(fn), xa_air_fn_valtbl(fn))) or
            al_truthy(xa_air_wproof_pd_blks_p(blocks, 0, xa_air_fn_valtbl(fn)))))):
        return fn
    else:
        return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_wproof_pd_ps(xa_air_fn_params(fn), xa_air_fn_valtbl(fn), None),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            xa_air_list_to_vec(xa_air_wproof_pd_blks(blocks, 0, xa_air_fn_valtbl(fn), None)),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            xa_air_fn_attrs(fn)
        )

# True for a parameter fact the peer drop removes.
def xa_air_wproof_pd_fact_p(f, vt):
    return al_or(
        xa_air_wproof_claim_p(f),
        lambda: (
            pairp(f) and
            (
                al_equal(str(head(f)), "len-of") and
                (pairp(tail(f)) and al_bool((xa_air_v_val_entry(str(nth(1, f)), vt) is None)))
            )
        )
    )

# True when a parameter of `ps` carries a fact the peer drop removes.
def xa_air_wproof_pd_ps_p(ps, vt):
    if (ps is None):
        return None
    elif al_truthy(xa_air_wproof_pd_fs_p(xa_air_v_param_facts(head(ps)), vt)):
        return True
    else:
        return xa_air_wproof_pd_ps_p(tail(ps), vt)

# True when the fact list `fs` holds a fact the peer drop removes.
def xa_air_wproof_pd_fs_p(fs, vt):
    if (fs is None):
        return None
    elif al_truthy(xa_air_wproof_pd_fact_p(head(fs), vt)):
        return True
    else:
        return xa_air_wproof_pd_fs_p(tail(fs), vt)

# True when the function or a block of `blocks` (from `b`) carries a fact the peer drop removes.
def xa_air_wproof_pd_blks_p(blocks, b, vt):
    if (b >= al_len(blocks)):
        return None
    elif al_truthy(xa_air_wproof_pd_ps_p(xa_air_blk_params(al_vec_ref(blocks, b)), vt)):
        return True
    else:
        return xa_air_wproof_pd_blks_p(blocks, al_wrap((b + 1)), vt)

# Parameters `ps` with the dropped facts removed.
def xa_air_wproof_pd_ps(ps, vt, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        fs = xa_air_wproof_pd_fs(xa_air_v_param_facts(p), vt, None)
        return xa_air_wproof_pd_ps(tail(ps), vt, cons(([nth(0, p), nth(1, p)] if (fs is None) else [nth(0, p), nth(1, p), fs]), acc))

# Fact list `fs` without the dropped facts.
def xa_air_wproof_pd_fs(fs, vt, acc):
    if (fs is None):
        return reverse(acc)
    elif al_truthy(xa_air_wproof_pd_fact_p(head(fs), vt)):
        return xa_air_wproof_pd_fs(tail(fs), vt, acc)
    else:
        return xa_air_wproof_pd_fs(tail(fs), vt, cons(head(fs), acc))

# Blocks `b..` with the dropped parameter facts removed.
def xa_air_wproof_pd_blks(blocks, b, vt, acc):
    if (b >= al_len(blocks)):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        return xa_air_wproof_pd_blks(blocks, al_wrap((b + 1)), vt, cons(
            (
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_wproof_pd_ps(xa_air_blk_params(blk), vt, None),
                    xa_air_blk_insts(blk),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
                if al_truthy(xa_air_wproof_pd_ps_p(xa_air_blk_params(blk), vt))
                else blk
            ),
            acc
        ))

# Parse a W13-C claim fact form `(len-lin K (C P) ...)` or `(shape NAME)` (head `hd`) into its validated fact; the
# internal `(cert ...)` wrapper is never accepted from input.
def xa_air_wproof_parse_fact(hd, form):
    if al_equal(hd, "cert"):
        return xa_air_err("air-parse: reserved (cert ...) fact")
    elif al_equal(hd, "shape"):
        f = ["shape", xa_air_ident_str(nth(1, form))]
        if (al_num_eq(xa_list_len(form), 2) and al_truthy(xa_air_fact_valid_p(f))):
            return xa_air_ok(f)
        else:
            return xa_air_err("air-parse: invalid shape in fact")
    else:
        ts = xa_air_wproof_parse_terms(tail(tail(form)), None)
        f = (None if al_eq(ts, sym("bad")) else cons("len-lin", cons(nth(1, form), ts)))
        if (pairp(f) and al_truthy(xa_air_fact_valid_p(f))):
            return xa_air_ok(f)
        else:
            return xa_air_err("air-parse: invalid len-lin in fact")

# `(C "P")` terms of a parsed `len-lin` form, or 'bad.
def xa_air_wproof_parse_terms(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(head(xs)) and
        al_truthy(xa_air_proper_list_p(head(xs))) and
        al_num_eq(xa_list_len(head(xs)), 2) and
        numberp(nth(0, head(xs)))):
        p = xa_air_val_ident_str(nth(1, head(xs)))
        if stringp(p):
            return xa_air_wproof_parse_terms(tail(xs), cons([nth(0, head(xs)), p], acc))
        else:
            return sym("bad")
    else:
        return sym("bad")

# Canonical text of a claim fact (`len-lin`, `shape`) or of the internal `cert` wrapper (dumps only).
def xa_air_wproof_fmt_fact(f):
    if al_equal(head(f), "cert"):
        return ("(cert " + (xa_air_wproof_fmt_claim(nth(1, f)) + ")"))
    else:
        return xa_air_wproof_fmt_claim(f)

# Canonical text of a `len-lin` or `shape` claim.
def xa_air_wproof_fmt_claim(f):
    if (not pairp(f)):
        return xa_std_format_sexp(f)
    elif al_equal(head(f), "shape"):
        return ("(shape " + (xa_air_sym_repr(str(nth(1, f))) + ")"))
    else:
        return ("(len-lin " + (str(nth(1, f)) + (xa_air_wproof_fmt_named(tail(tail(f)), None) + ")")))

# ` (C P)` texts of named `len-lin` terms.
def xa_air_wproof_fmt_named(ts, acc):
    if (ts is None):
        return xa_join_rev(acc)
    else:
        return xa_air_wproof_fmt_named(tail(ts), cons((" (" + (str(nth(0, head(ts))) + (" " + (xa_air_sym_repr(str(nth(1, head(ts)))) + ")")))), acc))

# Text `(len-lin K (C J) ...)` of a canonical fact `(K . ((J . C) ...))`, peers named by parameter index, or
# `(shape S)` of a `shape` fact.
def xa_air_wproof_fmt_canon(cn):
    if al_truthy(xa_air_wproof_shape_p(cn)):
        return ("(shape " + (xa_air_sym_repr(str(nth(1, cn))) + ")"))
    else:
        return ("(len-lin " + (str(head(cn)) + (xa_air_wproof_fmt_idx(tail(cn), None) + ")")))

# ` (C J)` texts of canonical terms.
def xa_air_wproof_fmt_idx(ts, acc):
    if (ts is None):
        return xa_join_rev(acc)
    else:
        return xa_air_wproof_fmt_idx(tail(ts), cons((" (" + (str(tail(head(ts))) + (" " + (str(head(head(ts))) + ")")))), acc))

# Text of a `wproof` clause `(ID ("ops" V ...) ("wit" (I KIND canon) ...))`: `(attr wproof (ID (ops V ...) (wit (I KIND
# FACT) ...)))`, printed for dumps only. The compiler parser rejects the reserved `wproof` attribute key, and the
# generic `(attr ...)` shape keeps the dump readable by `alien-ir-verify`, which treats it as an untrusted claim.
def xa_air_wproof_fmt_clause(v):
    if (not (pairp(v) and pairp(tail(v)) and pairp(tail(tail(v))))):
        return "(attr wproof ?)"
    else:
        return ("(attr wproof (" + (xa_air_sym_repr(str(head(v))) + (" (ops" + (xa_air_wproof_fmt_ops(tail(nth(1, v)), None) + (") (wit" + (xa_air_wproof_fmt_wits(tail(nth(2, v)), None) + ")))"))))))

# ` V` texts of clause operands (`_` for a non-variable operand).
def xa_air_wproof_fmt_ops(xs, acc):
    if (xs is None):
        return xa_join_rev(acc)
    else:
        return xa_air_wproof_fmt_ops(tail(xs), cons((" " + (xa_air_sym_repr(head(xs)) if stringp(head(xs)) else "_")), acc))

# ` (I KIND FACT)` texts of clause witnesses.
def xa_air_wproof_fmt_wits(ws, acc):
    if (ws is None):
        return xa_join_rev(acc)
    else:
        w = head(ws)
        return xa_air_wproof_fmt_wits(tail(ws), cons(
            (
                (" (" + (str(nth(0, w)) + (" " + (str(nth(1, w)) + (" " + (xa_air_wproof_fmt_canon(nth(2, w)) + ")"))))))
                if (pairp(w) and pairp(tail(w)) and pairp(tail(tail(w))) and pairp(nth(2, w)))
                else " ?"
            ),
            acc
        ))

# Text of the internal function attribute `("wproof-body" ("twin" ("entry" (I . canon) ...)))` (or `checked`).
def xa_air_wproof_fmt_body(x):
    b = (nth(1, x) if pairp(tail(x)) else None)
    k = (str(head(b)) if pairp(b) else "checked")
    es = (tail(nth(1, b)) if (pairp(b) and pairp(tail(b))) else None)
    if al_equal(k, "twin"):
        return ("(wproof-body twin (entry" + (xa_air_wproof_fmt_entry(es, None) + "))"))
    else:
        return ("(wproof-body " + (k + ")"))

# ` (I FACT)` texts of a twin's entry facts.
def xa_air_wproof_fmt_entry(es, acc):
    if (es is None):
        return xa_join_rev(acc)
    else:
        return xa_air_wproof_fmt_entry(tail(es), cons((" (" + (str(head(head(es))) + (" " + (xa_air_wproof_fmt_canon(tail(head(es))) + ")")))), acc))

# AIR-L caller text of the self-test: `len(a) = len(b) + 1` guarded by the value-word `l.eq` H2L emits (compare word
# `cmp`, success branch order `ord`), then `pre` instructions and the site `site` in block `ok`.
def xa_air_wproof_st_src(cmp, ord, pre, site):
    return ("(air-module st (attrs target-independent)\n  (func c ((a val) (b val) (d val)) -> (val)\n    (block entry ((a val) (b val) (d val))\n" + ("      (= (r0 val) (call.rt (sym rt_b_len) a))\n      (= (r1 val) (call.rt (sym rt_b_len) b))\n" + ("      (= (v2 val) (h.const (i 1)))\n      (= (s val) (call.rt (sym rt_add2) r1 v2))\n" + ("      (= (x0 i64) (l.val.bits r0))\n      (= (x1 i64) (l.val.bits " + (cmp + ("))\n      (= (c0 b1) (l.eq x0 x1))\n      (br c0 " + (ord + ("))\n    (block ok ()\n" + (pre + (site + "\n    (block bad ()\n      (trap (sym type)))))\n"))))))))))

# First function of parsed AIR text `src`, or nil.
def xa_air_wproof_st_fn(src):
    pr = xa_air_parse_str(src)
    if (head(pr) is None):
        return None
    else:
        return head(xa_air_mod_funcs(tail(pr)))

# `fn` with the `wproof` clause `wits` attached to every worker call (instructions and terminators).
def xa_air_wproof_st_attach(fn, wits):
    blocks = xa_air_fn_blocks(fn)
    sm = xa_air_wproof_st_sites(blocks, 0, wits, {})
    return xa_air_wproof_retarget_fn(fn, sm)

# Retarget map naming each worker call of blocks `b..` with itself as the target and the claimed `wits`.
def xa_air_wproof_st_sites(blocks, b, wits, acc):
    if (b >= al_len(blocks)):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        a1 = (
            map_put(acc, xa_air_wproof_site_key(b, -1), [xa_air_v_callee_name(xa_air_term_args(term)), wits])
            if ((not (term is None)) and
                al_truthy(xa_air_wproof_st_call_p(str(xa_air_term_op(term)), xa_air_term_args(term))))
            else acc
        )
        return xa_air_wproof_st_sites(blocks, al_wrap((b + 1)), wits, xa_air_wproof_st_isites(xa_air_blk_insts(blk), 0, b, wits, a1))

# Instruction part of xa-air-wproof-st-sites.
def xa_air_wproof_st_isites(insts, i, b, wits, acc):
    if (i >= al_len(insts)):
        return acc
    else:
        x = al_vec_ref(insts, i)
        return xa_air_wproof_st_isites(insts, al_wrap((i + 1)), b, wits, (
            map_put(acc, xa_air_wproof_site_key(b, i), [xa_air_v_callee_name(xa_air_inst_args(x)), wits])
            if al_truthy(xa_air_wproof_st_call_p(str(xa_air_inst_op(x)), xa_air_inst_args(x)))
            else acc
        ))

# True for a self-test call whose callee has a worker prefix (fixtures only; production uses worker sets).
def xa_air_wproof_st_call_p(op, args):
    return (
        (xa_air_wproof_worker_sym_p(xa_air_v_callee_name(args)) if pairp(args) else None)
        if (al_equal(op, "call") or al_equal(op, "tailcall"))
        else None
    )

# `fn` with every `wproof` clause dropped (its `wproof-calls` attribute kept): a pass that lost the clauses.
def xa_air_wproof_st_strip(fn):
    blocks = xa_air_fn_blocks(fn)
    return xa_air_mk_fn(
        xa_air_fn_name(fn),
        xa_air_fn_params(fn),
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        xa_air_list_to_vec(xa_air_wproof_st_strip_blks(blocks, 0, None)),
        xa_air_fn_valtbl(fn),
        xa_air_fn_valord(fn),
        xa_air_fn_blkidx(fn),
        xa_air_fn_attrs(fn)
    )

# Blocks `b..` with clause-free terminators.
def xa_air_wproof_st_strip_blks(blocks, b, acc):
    if (b >= al_len(blocks)):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        return xa_air_wproof_st_strip_blks(blocks, al_wrap((b + 1)), cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                (
                    term
                    if (term is None)
                    else xa_air_mk_term(
                        xa_air_term_op(term),
                        xa_air_term_args(term),
                        xa_air_term_src(term),
                        xa_air_wproof_drop_clause(xa_air_term_attrs(term), None)
                    )
                ),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# `fn` carrying the twin attribute with entry facts `efs` (in memory; no parser accepts it).
def xa_air_wproof_st_twin(fn, efs):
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
        cons(["wproof-body", ["twin", cons("entry", efs)]], xa_air_fn_attrs(fn))
    )

# Callee of the terminator call of `fn`'s block named `bname`, else of its first call instruction, else nil.
def xa_air_wproof_st_callee(fn, bname):
    b = xa_air_fn_blkidx(fn).get(bname)
    blk = (None if (b is None) else al_vec_ref(xa_air_fn_blocks(fn), b))
    if (blk is None):
        return None
    else:
        return xa_air_wproof_st_first_call(cons(
            [xa_air_term_op(xa_air_blk_term(blk)), xa_air_term_args(xa_air_blk_term(blk)), None],
            reverse(xa_air_wproof_triples_insts(xa_air_blk_insts(blk), 0, None))
        ))

# Callee of the first call triple of `ts`.
def xa_air_wproof_st_first_call(ts):
    if (ts is None):
        return None
    elif al_truthy((lambda o: (al_equal(o, "call") or al_equal(o, "tailcall")))(str(head(head(ts))))):
        return xa_air_v_callee_name(nth(1, head(ts)))
    else:
        return xa_air_wproof_st_first_call(tail(ts))

# True when AIR-L function `fn` (with `wits` attached unless `bare`) keeps its site in block `ok` on the worker when
# `keep`, or demotes it to `partner` otherwise, and the strict backstop agrees (no error exactly when kept).
def xa_air_wproof_st_case_p(fn, wits, bare, keep, partner):
    if (fn is None):
        return None
    else:
        f1 = (fn if al_truthy(bare) else xa_air_wproof_st_attach(fn, wits))
        l = xa_air_wproof_l_check(f1)
        errs = xa_air_wproof_verify_mod([f1, xa_air_wproof_st_callee_twin()], None)
        cn = xa_air_wproof_st_callee(l, "ok")
        if al_truthy(keep):
            return (al_bool((errs is None)) if al_truthy(xa_air_wproof_worker_sym_p(cn)) else None)
        else:
            return (
                al_equal(cn, partner) and
                (pairp(errs) and al_bool((xa_air_wproof_clause_of(xa_air_wproof_st_site_attrs(l)) is None)))
            )

# The self-test callee twin `__air_u_f` (entry fact `len(a) = 1 + len(b)`), so the backstop knows it is a worker.
def xa_air_wproof_st_callee_twin():
    return xa_air_wproof_st_twin(xa_air_wproof_st_fn("(air-module st (attrs target-independent)\n  (func __air_u_f ((a val) (b val) (d val)) -> (val)\n    (block entry ((a val) (b val) (d val))\n      (ret a))))\n"), [cons(0, cons(1, [cons(1, 1)]))])

# Attributes of the site in block `ok` of `fn` (terminator first, else the first call instruction).
def xa_air_wproof_st_site_attrs(fn):
    b = xa_air_fn_blkidx(fn).get("ok")
    term = (None if (b is None) else xa_air_blk_term(al_vec_ref(xa_air_fn_blocks(fn), b)))
    if (term is None):
        return None
    else:
        return xa_air_term_attrs(term)

# Pillar C arithmetic bound pins: `x + (2^28 - 2)` and `(-200000000) + 3 * 100000000 + x` normalize, while a literal
# `2^28` and an accumulator `c0 + sc*k = 2^28 - 1` do not.
def xa_air_wproof_st_bounds_p():
    fn = xa_air_wproof_st_fn(("(air-module st (attrs target-independent)\n  (func h ((x val)) -> (val)\n    (block entry ((x val))\n" + ("      (= (n val) (call.rt (sym rt_b_len) x))\n      (= (k1 val) (h.const (i 268435454)))\n" + ("      (= (e1 val) (h.add n k1))\n      (= (m val) (h.const (i -200000000)))\n      (= (k3 val) (h.const (i 3)))\n" + ("      (= (h8 val) (h.const (i 100000000)))\n      (= (p val) (h.mul k3 h8))\n      (= (q val) (h.add m p))\n" + ("      (= (e2 val) (h.add q n))\n      (= (big val) (h.const (i 268435456)))\n      (= (e3 val) (h.add n big))\n" + ("      (= (one val) (h.const (i 1)))\n      (= (w val) (h.add e1 one))\n" + "      (ret n))))\n")))))))
    if (fn is None):
        return None
    else:
        fi = xa_air_wproof_h_info(fn)
        return (
            pairp(xa_air_wproof_h_eval(fi, [sym("var"), "e1"])) and
            (
                pairp(xa_air_wproof_h_eval(fi, [sym("var"), "e2"])) and
                (
                    al_bool((xa_air_wproof_h_eval(fi, [sym("var"), "e3"]) is None)) and
                    (
                        al_bool((xa_air_wproof_h_eval(fi, [sym("var"), "w"]) is None)) and
                        al_equal(xa_air_wproof_lin_canon(
                            cons(1, [cons("q", 2), cons("p", 1)]),
                            xa_sb_put("q", 1, xa_sb_put("p", 0, {}))
                        ), cons(1, [cons(0, 1), cons(1, 2)]))
                    )
                )
            )
        )

# Self-test entry: certify the parsed AIR-H module `src`, then lower its first relied-upon base body after an extra
# function attribute changed its text; the gate must stop with `wproof: <fn> changed after certification`.
def xa_air_wproof_st_changed(src):
    pr = xa_air_parse_str(src)
    fns = (None if (head(pr) is None) else xa_air_mod_funcs(tail(pr)))
    dk = ({} if (fns is None) else xa_air_h2l_build_data_kinds(xa_air_mod_data(tail(pr)), {}))
    wcr = xa_air_wproof_certify_fns(fns, dk)
    tbl = xa_air_wproof_tbl(tail(wcr))
    fn = xa_air_wproof_st_relied(head(wcr), tbl)
    if (fn is None):
        return "no certified body"
    else:
        m = xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            xa_air_fn_blocks(fn),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            cons("no-loop-vec", xa_air_fn_attrs(fn))
        )
        return xa_air_print_fn(xa_air_h2l_fn_with_data(m, tail(wcr)))

# First function of `fns` whose table entry pins its text (a base or twin something relies on), else nil.
def xa_air_wproof_st_relied(fns, tbl):
    if ((fns is None) or (tbl is None)):
        return None
    elif al_truthy((
        lambda e:
            (al_bool((not (e is None))) and stringp(e[1]))
    )(xa_sb_get_val(xa_air_fn_name(head(fns)), tbl))):
        return head(fns)
    else:
        return xa_air_wproof_st_relied(tail(fns), tbl)

# Self-test entry over AIR-L text `src` (driven by tests/compiler/w13c_wproof_airl_test.aln): the first function,
# marked a twin with entry facts `efs` when given, gets the `wproof` clause `wits` on every worker call; then
# xa-air-wproof-l-check runs, and the backstop verifies the clause beside the second function marked a twin with
# entry facts `cefs`. Returns `(callee-of-block-ok backstop-error-count)`, or `("parse-error" -1)`.
def xa_air_wproof_st_l(src, wits, efs, cefs):
    pr = xa_air_parse_str(src)
    fs = (None if (head(pr) is None) else xa_air_mod_funcs(tail(pr)))
    if (fs is None):
        return ["parse-error", -1]
    else:
        f0 = (head(fs) if (efs is None) else xa_air_wproof_st_twin(head(fs), efs))
        f1 = xa_air_wproof_st_attach(f0, wits)
        l = xa_air_wproof_l_check(f1)
        tw = ([xa_air_wproof_st_twin(nth(1, fs), cefs)] if pairp(tail(fs)) else None)
        return [xa_air_wproof_st_callee(l, "ok"), xa_list_len(xa_air_wproof_verify_mod(cons(f1, tw), None))]

# Peer-drop pin (Section 7.1): a block parameter `len-of` fact naming a value the function lacks is removed by
# xa-air-wproof-peer-drop while one naming a live value stays, and a function without such facts comes back `eq`.
def xa_air_wproof_st_peer_drop_p():
    fn = xa_air_wproof_st_fn(("(air-module st (attrs target-independent)\n  (func h ((a val)) -> (val)\n    (block entry ((a val))\n" + "      (jump k a a))\n    (block k ((x val ((len-of zz))) (y val ((len-of a))))\n      (ret x))))\n"))
    d = (None if (fn is None) else xa_air_wproof_peer_drop(fn))
    ps = (None if (d is None) else xa_air_blk_params(xa_air_fn_blocks(d)[1]))
    return (
        pairp(ps) and
        (
            al_bool((xa_air_v_param_facts(nth(0, ps)) is None)) and
            (
                al_equal(xa_air_v_param_facts(nth(1, ps)), [["len-of", "a"]]) and
                al_eq(xa_air_wproof_peer_drop(d), d)
            )
        )
    )

# Self-test helper: verify AIR-L len/range IPA (call + tailcall), AIR-H plist IPA, x86-64 sv-nomv promotion,
# and KD constant seeding all propagate W13-C worker (`__air_u_*`) call sites into their checked fallback partners.
def xa_air_wproof_ipa_st_p():
    lr_src = ("(air-module st_wp_lr\n" + "  (func f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((w val (fix))) (ret w)))\n" + "  (func __air_u_f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((w val (fix))) (ret w)))\n" + "  (func main ((k val)) -> (val) (attrs entry)\n" + "    (block entry ((k val)) (= (z val) (h.const (i 0)) (facts fix))\n" + "      (= (o val) (h.const (i 1)) (facts fix)) (= (r0 val) (call (sym __air_u_f) z))\n" + "      (= (r1 val) (call (sym f) o)) (ret r1))))")
    tc_src = ("(air-module st_wp_tc\n" + "  (func f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((w val (fix))) (ret w)))\n" + "  (func __air_u_f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((w val (fix))) (ret w)))\n" + "  (func main ((k val)) -> (val) (attrs entry)\n" + "    (block entry ((k val)) (= (z val) (h.const (i 0)) (facts fix))\n" + "      (= (o val) (h.const (i 2)) (facts fix)) (= (r1 val) (call (sym f) o))\n" + "      (tailcall (sym __air_u_f) z))))")
    pl_src = ("(air-module st_wp_pl\n" + "  (func f ((x val)) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((x val)) (ret x)))\n" + "  (func __air_u_f ((x val)) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((x val)) (ret x)))\n" + "  (func main ((k val)) -> (val) (attrs entry)\n" + "    (block entry ((k val)) (= (n val) (h.const (i 42)) (facts fix))\n" + "      (= (e val) (h.const nil) (facts (tag 7))) (= (r0 val) (call (sym __air_u_f) n))\n" + "      (= (r1 val) (call (sym f) e)) (ret r1))))")
    sv_src = ("(air-module st_wp_sv\n" + "  (func f ((x val)) -> (val) (attrs (effects read write alloc))\n" + "    (block entry ((x val)) (= (r val) (call.rt (sym rt_b_apply) x x)) (ret r)))\n" + "  (func __air_u_f ((x val)) -> (val)\n" + "    (block entry ((x val)) (ret x)))\n" + "  (func caller ((x val)) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((x val)) (= (r val) (call (sym __air_u_f) x)) (ret r))))")
    kd_src = ("(air-module st_wp_kd\n" + "  (func f ((w val (fix))) -> (val) (block entry ((w val (fix))) (ret w)))\n" + "  (func __air_u_f ((w val (fix))) -> (val) (block entry ((w val (fix))) (ret w)))\n" + "  (func main ((k val)) -> (val) (attrs entry)\n" + "    (block entry ((k val)) (= (a val) (h.const (i -5)) (facts fix))\n" + "      (= (b val) (h.const (i 10)) (facts fix)) (= (r0 val) (call (sym __air_u_f) a))\n" + "      (= (r1 val) (call (sym f) b)) (ret r1))))")
    lr_p = xa_air_parse_str(lr_src)
    tc_p = xa_air_parse_str(tc_src)
    pl_p = xa_air_parse_str(pl_src)
    sv_p = xa_air_parse_str(sv_src)
    kd_p = xa_air_parse_str(kd_src)
    lr_fns = (
        None
        if al_truthy(xa_air_err_p(lr_p))
        else xa_air_ipa_len_range_l_mod(xa_air_mod_funcs(tail(lr_p)), None)
    )
    tc_fns = (
        None
        if al_truthy(xa_air_err_p(tc_p))
        else xa_air_ipa_len_range_l_mod(xa_air_mod_funcs(tail(tc_p)), None)
    )
    pl_fns = (
        None
        if al_truthy(xa_air_err_p(pl_p))
        else xa_air_ipa_plist_mod(xa_air_mod_funcs(tail(pl_p)), {})
    )
    sv_fns0 = (None if al_truthy(xa_air_err_p(sv_p)) else xa_air_mod_funcs(tail(sv_p)))
    sv_c0 = (
        nth(2, sv_fns0)
        if (pairp(sv_fns0) and pairp(tail(sv_fns0)) and pairp(tail(tail(sv_fns0))))
        else None
    )
    sv_c1 = (
        None
        if (sv_c0 is None)
        else xa_air_mk_fn(
            xa_air_fn_name(sv_c0),
            xa_air_fn_params(sv_c0),
            xa_air_fn_rets(sv_c0),
            xa_air_fn_effects(sv_c0),
            xa_air_fn_caps(sv_c0),
            xa_air_fn_blocks(sv_c0),
            xa_air_fn_valtbl(sv_c0),
            xa_air_fn_valord(sv_c0),
            xa_air_fn_blkidx(sv_c0),
            cons("sv-nomv-a64", xa_air_fn_attrs(sv_c0))
        )
    )
    sv_fns = (
        None
        if (sv_c1 is None)
        else xa_air_ipa_svnm_promote_x64([nth(0, sv_fns0), nth(1, sv_fns0), sv_c1])
    )
    kd_sr = (
        None
        if al_truthy(xa_air_err_p(kd_p))
        else xa_air_opt_kd_collect_seeds(xa_air_mod_funcs(tail(kd_p)), None)
    )
    lr_r = (
        xa_air_opt_kb_param_rng(xa_air_v_param_facts(head(xa_air_fn_params(head(lr_fns)))))
        if pairp(lr_fns)
        else None
    )
    tc_r = (
        xa_air_opt_kb_param_rng(xa_air_v_param_facts(head(xa_air_fn_params(head(tc_fns)))))
        if pairp(tc_fns)
        else None
    )
    pl_fs = (xa_air_v_param_facts(head(xa_air_fn_params(head(pl_fns)))) if pairp(pl_fns) else None)
    sv_ok = (
        pairp(sv_fns) and
        (
            pairp(tail(tail(sv_fns))) and
            al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(nth(2, sv_fns)), "sv-nomv"))))
        )
    )
    kd_tup = (tail(kd_sr).get("f") if pairp(kd_sr) else None)
    kd_ok = (pairp(kd_tup) and (pairp(head(kd_tup)) and al_bool((head(head(kd_tup)) <= -40))))
    return (
        (
            (
                (
                    (
                        (
                            ((kd_ok if al_truthy(sv_ok) else None) if (pl_fs is None) else None)
                            if (tail(tc_r) >= 2)
                            else None
                        )
                        if (head(tc_r) <= 0)
                        else None
                    )
                    if pairp(tc_r)
                    else None
                )
                if (tail(lr_r) >= 1)
                else None
            )
            if (head(lr_r) <= 0)
            else None
        )
        if pairp(lr_r)
        else None
    )

# True when `pred` is a valid IEEE-754 floating-point comparison predicate for `l.fcmp`.
def xa_air_v_fcmp_pred_ok_p(pred) -> bool:
    p = string_downcase(str(pred))
    return (
        al_equal(p, "eq") or
        (
            al_equal(p, "ne") or
            (
                al_equal(p, "lt") or
                (
                    al_equal(p, "le") or
                    (
                        al_equal(p, "gt") or
                        (
                            al_equal(p, "ge") or
                            (
                                al_equal(p, "oeq") or
                                (
                                    al_equal(p, "one") or
                                    (
                                        al_equal(p, "olt") or
                                        (
                                            al_equal(p, "ole") or
                                            (
                                                al_equal(p, "ogt") or
                                                (
                                                    al_equal(p, "oge") or
                                                    (
                                                        al_equal(p, "ueq") or
                                                        (
                                                            al_equal(p, "une") or
                                                            (
                                                                al_equal(p, "ult") or
                                                                (
                                                                    al_equal(p, "ule") or
                                                                    (
                                                                        al_equal(p, "ugt") or
                                                                        (
                                                                            al_equal(p, "uge") or
                                                                            (
                                                                                al_equal(p, "ord") or
                                                                                (
                                                                                    al_equal(p, "uno") or
                                                                                    (
                                                                                        al_equal(p, "==") or
                                                                                        (
                                                                                            al_equal(p, "!=") or
                                                                                            (al_equal(p, "<") or (al_equal(p, "<=") or (al_equal(p, ">") or al_equal(p, ">="))))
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

# Validate optional `scale` and `off` operands of `l.loadx` (`has-val-p` nil) / `l.storex` (`has-val-p` t) are i64.
def xa_air_v_check_idx_tail(rem, has_val_p, valtbl, fn_name, blk_name, src, opstr, errs):
    nrem = xa_list_len(rem)
    has_sc = al_bool((nrem >= (4 if al_truthy(has_val_p) else 3)))
    has_off = al_bool((nrem >= (5 if al_truthy(has_val_p) else 4)))
    sty = (xa_air_v_op_type(nth(2, rem), valtbl) if al_truthy(has_sc) else None)
    oty = (xa_air_v_op_type(nth(3, rem), valtbl) if al_truthy(has_off) else None)
    e1 = (
        errs
        if ((not al_truthy(has_sc)) or ((not (sty is None)) and al_truthy(xa_air_v_type_is_p(sty, "i64"))))
        else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " scale must be i64"))
    )
    if ((not al_truthy(has_off)) or
        ((not (oty is None)) and al_truthy(xa_air_v_type_is_p(oty, "i64")))):
        return e1
    else:
        return xa_air_v_push_err(e1, fn_name, blk_name, src, (opstr + " offset must be i64"))

# Reject writes or atomic RMWs targeting static read-only `(data ...)` in unprivileged AIR modules.
def xa_air_v_check_mut_base(base_op, priv_p, fn_name, blk_name, src, opstr, errs):
    if ((priv_p is None) and al_eq(xa_air_v_op_tag(base_op), sym("imm-data"))):
        return xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " illegal on immutable static data base"))
    else:
        return errs

# Check typing of `l.fcmp` (valid IEEE-754 predicate, 1 b1 dst, matching float operands).
def xa_air_v_check_fcmp(args, ndsts, d0ty, valtbl, fn_name, blk_name, src, errs):
    has_p = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
    rem = (tail(args) if al_truthy(has_p) else args)
    a0ty = (xa_air_v_op_type(nth(0, rem), valtbl) if pairp(rem) else None)
    a1ty = (xa_air_v_op_type(nth(1, rem), valtbl) if (pairp(rem) and pairp(tail(rem))) else None)
    e0 = (
        errs
        if ((not al_truthy(has_p)) or al_truthy(xa_air_v_fcmp_pred_ok_p(xa_air_v_op_arg1(head(args)))))
        else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.fcmp unknown predicate")
    )
    e1 = (
        e0
        if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "b1")))
        else xa_air_v_push_err(e0, fn_name, blk_name, src, "l.fcmp must produce 1 b1 dst")
    )
    if (al_truthy(xa_air_v_float_type_p(a0ty)) and
        al_truthy(xa_air_v_float_type_p(a1ty)) and
        al_truthy(xa_air_type_eq_p(a0ty, a1ty))):
        return e1
    else:
        return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.fcmp expects matching float operands")

# Rename ops/insts/blocks of one unrolled copy `k` (blocks in `lset` get suffix `sfx`; header back-edges target `nxt-h`).
# local
def xa_air_r2u_ren_bargs(ops, vren, acc):
    if (ops is None):
        return reverse(acc)
    else:
        op = head(ops)
        nv = (vren.get(xa_air_v_op_arg1(op)) if al_eq(xa_air_v_op_tag(op), sym("var")) else None)
        return xa_air_r2u_ren_bargs(tail(ops), vren, cons((op if (nv is None) else [sym("var"), nv]), acc))

# local
def xa_air_r2u_ren_bref(op, vren, lset_n, hname, nxt_h, sfx):
    bn = str(xa_air_v_op_arg1(op))
    nbn = (nxt_h if al_equal(bn, hname) else ((bn + sfx) if (bn in lset_n) else bn))
    return [sym("blk-ref"), nbn, xa_air_r2u_ren_bargs(xa_air_v_op_arg2(op), vren, None)]

def xa_air_r2u_ren_ops(ops, vren, lset_n, hname, nxt_h, sfx, acc):
    if (ops is None):
        return reverse(acc)
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        nop = ((lambda nv: (op if (nv is None) else [sym("var"), nv]))(vren.get(xa_air_v_op_arg1(op))) if al_eq(tg, sym("var")) else (xa_air_r2u_ren_bref(op, vren, lset_n, hname, nxt_h, sfx) if al_eq(tg, sym("blk-ref")) else ((
            lambda br:
                [
                    sym("sw-arm"),
                    nth(1, op),
                    (
                        xa_air_r2u_ren_bref(br, vren, lset_n, hname, nxt_h, sfx)
                        if al_eq(xa_air_v_op_tag(br), sym("blk-ref"))
                        else br
                    )
                ]
        )(nth(2, op)) if al_eq(tg, sym("sw-arm")) else op)))
        return xa_air_r2u_ren_ops(tail(ops), vren, lset_n, hname, nxt_h, sfx, cons(nop, acc))

def xa_air_r2u_ren_dsts(ds, vren, acc):
    if (ds is None):
        return reverse(acc)
    else:
        d = head(ds)
        nm = xa_air_v_dst_name(d)
        nv = vren.get(nm)
        return xa_air_r2u_ren_dsts(tail(ds), vren, cons((d if (nv is None) else cons(nv, tail(d))), acc))

def xa_air_r2u_ren_insts(insts: list[Any], i: int, n: int, vren, lset_n, hname, nxt_h, sfx, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_r2u_ren_insts(insts, al_wrap((i + 1)), n, vren, lset_n, hname, nxt_h, sfx, cons(
            xa_air_mk_inst(
                xa_air_r2u_ren_dsts(xa_air_inst_dsts(ins), vren, None),
                xa_air_inst_op(ins),
                xa_air_r2u_ren_ops(xa_air_inst_args(ins), vren, lset_n, hname, nxt_h, sfx, None),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))

def xa_air_r2u_strip_lh(at, acc):
    if (at is None):
        return reverse(acc)
    else:
        return xa_air_r2u_strip_lh(tail(at), (acc if al_equal(str(head(at)), "loop-header") else cons(head(at), acc)))

def xa_air_r2u_build_vren(keys, sfx, m):
    if (keys is None):
        return m
    else:
        return xa_air_r2u_build_vren(tail(keys), sfx, map_put(m, head(keys), (head(keys) + sfx)))

# local
def xa_air_r2u_pin_iv(insts: list[Any], i: int, n: int, ivb_nm, vk: int, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        hit = (
            pairp(ds) and
            (
                al_bool((tail(ds) is None)) and
                (
                    al_equal(xa_air_v_dst_name(head(ds)), ivb_nm) and
                    al_equal(str(xa_air_inst_op(ins)), "l.val.bits")
                )
            )
        )
        nins = (
            xa_air_mk_inst(
                ds,
                "l.add",
                [[sym("imm-i"), vk], [sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                None
            )
            if al_truthy(hit)
            else ins
        )
        return xa_air_r2u_pin_iv(insts, al_wrap((i + 1)), n, ivb_nm, vk, cons(nins, acc))

# local
def xa_air_r2u_clone_copy(lbids, hbid: int, blocks, hname, nxt_h, lset_n, sfx, vren, exit_on_true, ivb_nm, vk: int, pin_p, acc):
    if (lbids is None):
        return reverse(acc)
    else:
        b = head(lbids)
        blk = al_vec_ref(blocks, b)
        bn = (str(xa_air_blk_name(blk)) + sfx)
        nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, None)
        nis0 = xa_air_r2u_ren_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), vren, lset_n, hname, nxt_h, sfx, None)
        nis = (
            xa_air_r2u_pin_iv(nis0, 0, al_len(nis0), (ivb_nm + sfx), vk, None)
            if (al_truthy(pin_p) and al_num_eq(b, hbid) and (not (ivb_nm is None)))
            else nis0
        )
        tm = xa_air_blk_term(blk)
        ntm = (None if (tm is None) else ((
            lambda tas:
                xa_air_mk_term(
                    "jump",
                    [(nth(2, tas) if al_truthy(exit_on_true) else nth(1, tas))],
                    xa_air_term_src(tm),
                    None
                )
        )(xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, lset_n, hname, nxt_h, sfx, None)) if al_num_eq(b, hbid) else xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, lset_n, hname, nxt_h, sfx, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )))
        nat = (
            xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), None)
            if al_num_eq(b, hbid)
            else xa_air_blk_attrs(blk)
        )
        return xa_air_r2u_clone_copy(tail(lbids), hbid, blocks, hname, nxt_h, lset_n, sfx, vren, exit_on_true, ivb_nm, vk, pin_p, cons(xa_air_mk_blk(-1, bn, nps, nis, ntm, nat), acc))

def xa_air_r2u_clone_all(k: int, trip: int, lbids, hbid: int, blocks, hname, lset_n, defkeys, pfx, exit_on_true, ivb_nm, start: int, stp: int, pin_p, acc):
    if (k >= trip):
        return acc
    else:
        sfx = (pfx + number_to_string(k))
        nxt = (hname + (pfx + number_to_string(al_wrap((k + 1)))))
        vren = xa_air_r2u_build_vren(defkeys, sfx, {})
        cl = xa_air_r2u_clone_copy(lbids, hbid, blocks, hname, nxt, lset_n, sfx, vren, exit_on_true, ivb_nm, (start + (k * stp)), pin_p, None)
        return xa_air_r2u_clone_all(al_wrap((k + 1)), trip, lbids, hbid, blocks, hname, lset_n, defkeys, pfx, exit_on_true, ivb_nm, start, stp, pin_p, xa_append_fast(acc, cl))

# local
def xa_air_r2_no_frefs_p(ks, frefs):
    if (ks is None):
        return True
    elif (head(ks) in frefs):
        return None
    else:
        return xa_air_r2_no_frefs_p(tail(ks), frefs)

def xa_air_r2u_facts_clean_p(fn, blocks, defset):
    return xa_air_r2_no_frefs_p(map_keys(defset), xa_air_uiv_fact_refs(
        fn,
        blocks,
        0,
        al_len(blocks),
        xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {})
    ))

def xa_air_r2u_try_header(fn, blocks, hbid: int, preds_m, idom, inst_tgts, def_m, vt):
    nb = al_len(blocks)
    hblk = al_vec_ref(blocks, hbid)
    hname = str(xa_air_blk_name(hblk))
    ps = preds_m.get(hbid)
    if ((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(hblk), "loop-header"))) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(hblk), "handler")) or
        (hname in inst_tgts) or
        (ps is None)):
        return None
    else:
        pp = xa_air_r2u_part_preds(ps, hbid, idom, nb, None, None)
        exts = head(pp)
        lats = tail(pp)
        if ((exts is None) or pairp(tail(exts)) or (lats is None)):
            return None
        else:
            pre_bid = head(exts)
            pblk = al_vec_ref(blocks, pre_bid)
            ptm = xa_air_blk_term(pblk)
            lset_raw = xa_air_r2u_bfs(lats, hbid, preds_m, idom, nb, map_put({}, hbid, True))
            htm = xa_air_blk_term(hblk)
            htas = (None if (htm is None) else xa_air_term_args(htm))
            blkidx = xa_air_fn_blkidx(fn)
            hexit = (
                (
                    lambda tb, fb:
                        (tb if ((not (tb is None)) and (not (tb in lset_raw))) else (fb if ((not (fb is None)) and (not (fb in lset_raw))) else -1))
                )(blkidx.get(xa_air_v_op_arg1(nth(1, htas))), blkidx.get(xa_air_v_op_arg1(nth(2, htas))))
                if ((not (lset_raw is None)) and
                    (not (htm is None)) and
                    al_equal(str(xa_air_term_op(htm)), "br") and
                    (xa_list_len(htas) >= 3) and
                    al_eq(xa_air_v_op_tag(nth(1, htas)), sym("blk-ref")) and
                    al_eq(xa_air_v_op_tag(nth(2, htas)), sym("blk-ref")))
                else -1
            )
            lset0 = (
                None
                if (lset_raw is None)
                else xa_air_r2u_add_exits(blocks, 0, nb, hbid, hexit, preds_m, idom, lset_raw)
            )
            he_blk = (al_vec_ref(blocks, hexit) if (hexit >= 0) else None)
            he_ok = (
                al_bool((not (he_blk is None))) and
                (
                    al_equal(xa_list_len(preds_m.get(hexit)), 1) and
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(he_blk), "handler")))) and
                        (
                            al_bool((not (str(xa_air_blk_name(he_blk)) in inst_tgts))) and
                            (
                                al_bool((lset0 is None)) or
                                al_bool((not al_truthy(xa_air_r2u_he_reenters_p(he_blk, lset0, blkidx))))
                            )
                        )
                    )
                )
            )
            esc_set = (map_put(lset0, hexit, True) if ((not (lset0 is None)) and al_truthy(he_ok)) else lset0)
            if ((lset0 is None) or
                (ptm is None) or
                (not al_equal(str(xa_air_term_op(ptm)), "jump")) or
                (not (xa_air_term_attrs(htm) is None))):
                return None
            else:
                lbids = map_keys(lset0)
                ck = xa_air_r2u_check_body(lbids, hbid, blocks, preds_m, lset0, inst_tgts, 0, 0, {})
                if (ck is None):
                    return None
                else:
                    nins = nth(0, ck)
                    ninner = nth(1, ck)
                    defset = nth(2, ck)
                    he_clone = (
                        al_bool((not al_truthy(xa_air_r2u_no_esc(blocks, hexit, al_wrap((hexit + 1)), {}, defset))))
                        if al_truthy(he_ok)
                        else None
                    )
                    esc_set1 = (esc_set if al_truthy(he_clone) else lset0)
                    max_t = (8 if al_num_eq(ninner, 0) else (4 if (ninner <= 2) else 0))
                    sz_ok = (
                        (
                            (al_bool((xa_list_len(lbids) <= 12)) and al_bool((nins <= 52)))
                            if al_num_eq(ninner, 0)
                            else (al_bool((xa_list_len(lbids) <= 22)) and al_bool((nins <= 205)))
                        )
                        if (max_t > 0)
                        else None
                    )
                    if ((not al_truthy(sz_ok)) or
                        (not al_truthy(xa_air_r2u_no_esc(blocks, 0, nb, esc_set1, defset))) or
                        (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, defset)))):
                        return None
                    else:
                        return xa_air_r2u_match_iv(fn, blocks, hbid, pre_bid, lbids, lset0, defset, max_t, def_m, vt)

# local
def xa_air_r2u_lset_names(lbids, blocks, m):
    if (lbids is None):
        return m
    else:
        return xa_air_r2u_lset_names(tail(lbids), blocks, map_put(m, str(xa_air_blk_name(al_vec_ref(blocks, head(lbids)))), True))

# local
def xa_air_r2u_pick_base(vkeys, bkeys, vt, bi, k: int, trip: int):
    pfx = ("_u" + (number_to_string(k) + "_"))
    if al_truthy(xa_air_r2u_base_free_p(0, al_wrap((trip + 1)), pfx, vkeys, bkeys, vt, bi)):
        return pfx
    else:
        return xa_air_r2u_pick_base(vkeys, bkeys, vt, bi, al_wrap((k + 1)), trip)

# local
def xa_air_r2u_base_free_p(j: int, lim: int, pfx, vkeys, bkeys, vt, bi):
    if (j >= lim):
        return True
    else:
        sfx = (pfx + number_to_string(j))
        if (al_truthy(xa_air_r2_sfx_free_p(vkeys, sfx, vt)) and
            al_truthy(xa_air_r2_sfx_free_p(bkeys, sfx, bi))):
            return xa_air_r2u_base_free_p(al_wrap((j + 1)), lim, pfx, vkeys, bkeys, vt, bi)
        else:
            return None

def xa_air_r2u_emit(fn, blocks, hbid: int, pre_bid: int, lbids, lset, defset, trip: int, pos: int, ic, stp: int, iv_bits, exit_on_true, hexit: int, vt):
    nb = al_len(blocks)
    bi = xa_air_fn_blkidx(fn)
    hblk = al_vec_ref(blocks, hbid)
    hname = str(xa_air_blk_name(hblk))
    pblk = al_vec_ref(blocks, pre_bid)
    ptm = xa_air_blk_term(pblk)
    lset_n = xa_air_r2u_lset_names(lbids, blocks, {})
    he_blk = (al_vec_ref(blocks, hexit) if ((hexit >= 0) and (not (hexit in lset))) else None)
    he_clone_p = (
        al_bool((not (he_blk is None))) and
        al_bool((not al_truthy(xa_air_r2u_no_esc(blocks, hexit, al_wrap((hexit + 1)), {}, defset))))
    )
    defkeys = map_keys(defset)
    pfx = xa_air_r2u_pick_base(defkeys, map_keys(lset_n), vt, bi, hbid, trip)
    tsfx = (pfx + number_to_string(trip))
    h0_nm = (hname + (pfx + "0"))
    ht_nm = (hname + tsfx)
    pin_p = al_bool((not (head(ic) is None)))
    clones = xa_air_r2u_clone_all(0, trip, lbids, hbid, blocks, hname, lset_n, defkeys, pfx, exit_on_true, iv_bits, tail(ic), stp, pin_p, None)
    vren_t = xa_air_r2u_build_vren(defkeys, tsfx, {})
    ht_tas = xa_air_r2u_ren_ops(xa_air_term_args(xa_air_blk_term(hblk)), vren_t, lset_n, hname, ht_nm, tsfx, None)
    ht_ntm = xa_air_mk_term(
        "jump",
        [(nth(1, ht_tas) if al_truthy(exit_on_true) else nth(2, ht_tas))],
        xa_air_term_src(xa_air_blk_term(hblk)),
        None
    )
    ht_blk = xa_air_mk_blk(
        -1,
        ht_nm,
        xa_air_r2u_ren_dsts(xa_air_blk_params(hblk), vren_t, None),
        xa_air_r2u_ren_insts(xa_air_blk_insts(hblk), 0, al_len(xa_air_blk_insts(hblk)), vren_t, lset_n, hname, ht_nm, tsfx, None),
        ht_ntm,
        xa_air_r2u_strip_lh(xa_air_blk_attrs(hblk), None)
    )
    he_cl = (
        None
        if (not al_truthy(he_clone_p))
        else (
            lambda he_is:
                (
                    lambda he_tm:
                        (
                            lambda he_ntm:
                                [
                                    xa_air_mk_blk(
                                        -1,
                                        xa_air_blk_name(he_blk),
                                        xa_air_blk_params(he_blk),
                                        he_is,
                                        he_ntm,
                                        xa_air_blk_attrs(he_blk)
                                    )
                                ]
                        )((
                                None
                                if (he_tm is None)
                                else xa_air_mk_term(
                                    xa_air_term_op(he_tm),
                                    xa_air_r2u_ren_ops(xa_air_term_args(he_tm), vren_t, {}, "", "", "", None),
                                    xa_air_term_src(he_tm),
                                    xa_air_term_attrs(he_tm)
                                )
                            ))
                )(xa_air_blk_term(he_blk))
        )(xa_air_r2u_ren_he_insts(xa_air_blk_insts(he_blk), 0, al_len(xa_air_blk_insts(he_blk)), vren_t, None))
    )
    need_hc = al_eq(head(ic), sym("range"))
    hc_nm = (xa_air_opt_loop_fresh_blk("_r2u_c", "", hbid, vt, {}) if al_truthy(need_hc) else None)
    pinsts = (
        (
            lambda kv:
                xa_air_list_to_vec(
                    xa_append_fast(
                        reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(pblk), 0, al_len(xa_air_blk_insts(pblk)), None)),
                        [
                            xa_air_mk_inst(
                                [[hc_nm, "val"]],
                                "h.const",
                                [[sym("imm-i"), kv]],
                                ["fix", ["range", kv, kv]],
                                None,
                                None
                            )
                        ]
                    )
                )
        )((tail(ic) >> 3))
        if al_truthy(need_hc)
        else xa_air_blk_insts(pblk)
    )
    p_bref = head(xa_air_term_args(ptm))
    p_args = (
        xa_air_uiv_set_nth(nth(2, p_bref), pos, [sym("var"), hc_nm], None)
        if al_truthy(need_hc)
        else nth(2, p_bref)
    )
    npblk = xa_air_mk_blk(
        pre_bid,
        xa_air_blk_name(pblk),
        xa_air_blk_params(pblk),
        pinsts,
        xa_air_mk_term(
            "jump",
            [[sym("blk-ref"), h0_nm, p_args]],
            xa_air_term_src(ptm),
            xa_air_term_attrs(ptm)
        ),
        xa_air_blk_attrs(pblk)
    )
    drop_m = (map_put(lset, hexit, True) if al_truthy(he_clone_p) else lset)
    blks1 = xa_air_r2u_keep_blks(blocks, 0, nb, pre_bid, npblk, drop_m, None)
    blks2 = xa_air_opt_l_append_blks(blks1, 0, al_len(blks1), xa_append_fast(clones, cons(ht_blk, he_cl)), None)
    return xa_air_opt_l_fn_core(xa_air_opt_l_alg_fold_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, blks2))))

# local
def xa_air_r2u_keep_blks(blocks: list[Any], b: int, nb: int, pre_bid: int, npblk, drop_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        if al_num_eq(b, pre_bid):
            return xa_air_r2u_keep_blks(blocks, al_wrap((b + 1)), nb, pre_bid, npblk, drop_m, cons(npblk, acc))
        elif (b in drop_m):
            return xa_air_r2u_keep_blks(blocks, al_wrap((b + 1)), nb, pre_bid, npblk, drop_m, acc)
        else:
            return xa_air_r2u_keep_blks(blocks, al_wrap((b + 1)), nb, pre_bid, npblk, drop_m, cons(al_vec_ref(blocks, b), acc))

# Constant-offset `v.load`/`v.store` & `l.load`/`l.store` forwarding + self-store DSE.
# Caps store->load forwarding distance at `<= 160` insts on large blocks (`> 64` insts) to avoid extending live ranges across hundreds of FP ops and causing XMM stack spills.
# local
def xa_air_r2m_fwd_insts(insts: list[Any], i: int, n: int, vt, ents, sub_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), sub_m, chg]
    else:
        ins0 = al_vec_ref(insts, i)
        ins = (
            ins0
            if al_num_eq(al_len(sub_m), 0)
            else xa_air_mk_inst(
                xa_air_inst_dsts(ins0),
                xa_air_inst_op(ins0),
                xa_air_opt_subst_ops(xa_air_inst_args(ins0), sub_m, None),
                xa_air_inst_facts(ins0),
                xa_air_inst_src(ins0),
                xa_air_inst_attrs(ins0)
            )
        )
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if ((al_equal(op, "l.load") or al_equal(op, "v.load")) and
            al_num_eq(xa_list_len(as_), 3) and
            pairp(ds) and
            (tail(ds) is None) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_air_inst_facts(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))) and
            (xa_air_v_op_arg1(nth(2, as_)) >= 0)):
            ty0 = xa_air_v_op_arg1(nth(0, as_))
            tk = xa_air_r2m_ty_key(ty0)
            sz = xa_air_r2m_ty_sz(ty0)
            base = xa_air_v_op_arg1(nth(1, as_))
            d = xa_air_v_op_arg1(nth(2, as_))
            hit = (xa_air_r2m_find(ents, base, tk, d) if (sz > 0) else None)
            dist_ok = (
                (
                    True
                    if (n <= 64)
                    else (lambda hp: (numberp(hp) and al_bool((al_wrap((i - hp)) <= 160))))(nth(6, hit))
                )
                if (not (hit is None))
                else None
            )
            hit_ok = (
                (
                    True
                    if al_eq(nth(5, hit), sym("ld"))
                    else (
                        xa_air_type_eq_p(xa_air_v_op_type(nth(4, hit), vt), xa_air_v_dst_type(head(ds)))
                        if (al_num_eq(sz, 8) or al_num_eq(sz, 16))
                        else None
                    )
                )
                if al_truthy(dist_ok)
                else None
            )
            if al_truthy(hit_ok):
                return xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, ents, map_put(sub_m, xa_air_v_dst_name(head(ds)), nth(4, hit)), acc, True)
            else:
                e1 = (
                    cons([base, tk, d, sz, [sym("var"), xa_air_v_dst_name(head(ds))], sym("ld"), i], ents)
                    if ((n <= 40) and (sz > 0))
                    else ents
                )
                return xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, e1, sub_m, cons(ins, acc), chg)
        elif ((al_equal(op, "l.store") or al_equal(op, "v.store")) and
            al_num_eq(xa_list_len(as_), 4) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_air_inst_facts(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))) and
            (xa_air_v_op_arg1(nth(2, as_)) >= 0)):
            ty0 = xa_air_v_op_arg1(nth(0, as_))
            tk = xa_air_r2m_ty_key(ty0)
            sz = xa_air_r2m_ty_sz(ty0)
            base = xa_air_v_op_arg1(nth(1, as_))
            d = xa_air_v_op_arg1(nth(2, as_))
            val = nth(3, as_)
            cur = (xa_air_r2m_find(ents, base, tk, d) if (sz > 0) else None)
            if (sz <= 0):
                return xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, None, sub_m, cons(ins, acc), chg)
            elif ((not (cur is None)) and al_eq(nth(5, cur), sym("st")) and al_equal(nth(4, cur), val)):
                return xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, ents, sub_m, acc, True)
            else:
                e1 = (
                    cons([base, tk, d, sz, val, sym("st"), i], xa_air_r2m_kill(ents, base, d, sz, None))
                    if al_eq(xa_air_v_op_tag(val), sym("var"))
                    else xa_air_r2m_kill(ents, base, d, sz, None)
                )
                return xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, e1, sub_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.loadx") or
            al_equal(op, "l.val.bits") or
            al_equal(op, "l.fix.word") or
            al_equal(op, "l.bitcast") or
            al_equal(op, "l.fadd") or
            al_equal(op, "l.fsub") or
            al_equal(op, "l.fmul") or
            al_equal(op, "l.fdiv") or
            al_equal(op, "l.fsqrt") or
            al_equal(op, "l.ffloor") or
            al_equal(op, "l.fceil") or
            al_equal(op, "l.ftrunc") or
            al_equal(op, "v.add") or
            al_equal(op, "v.sub") or
            al_equal(op, "v.mul") or
            al_equal(op, "v.div") or
            al_equal(op, "v.sqrt") or
            al_equal(op, "v.broadcast") or
            al_equal(op, "v.pack") or
            al_equal(op, "v.packh") or
            al_equal(op, "v.extract") or
            al_equal(op, "l.add") or
            al_equal(op, "l.sub") or
            al_equal(op, "l.mul") or
            al_equal(op, "l.sar") or
            al_equal(op, "l.shl") or
            al_equal(op, "l.sext") or
            al_equal(op, "l.zext") or
            al_equal(op, "l.trunc") or
            al_equal(op, "l.and") or
            al_equal(op, "l.or") or
            al_equal(op, "l.xor") or
            al_equal(op, "l.eq") or
            al_equal(op, "l.ne") or
            al_equal(op, "l.lt") or
            al_equal(op, "l.le") or
            al_equal(op, "l.gt") or
            al_equal(op, "l.ge") or
            al_equal(op, "l.ult") or
            al_equal(op, "l.ule") or
            al_equal(op, "l.select") or
            al_equal(op, "h.const")):
            return xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, ents, sub_m, cons(ins, acc), chg)
        else:
            return xa_air_r2m_fwd_insts(insts, al_wrap((i + 1)), n, vt, None, sub_m, cons(ins, acc), chg)

# local
def xa_air_r2m_dse_insts(insts: list[Any], i: int, live_st, acc, chg):
    if (i < 0):
        return cons((xa_air_list_to_vec(acc) if al_truthy(chg) else insts), chg)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if ((al_equal(op, "l.store") or al_equal(op, "v.store")) and
            al_num_eq(xa_list_len(as_), 4) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_air_inst_facts(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))) and
            (xa_air_v_op_arg1(nth(2, as_)) >= 0)):
            ty0 = xa_air_v_op_arg1(nth(0, as_))
            tk = xa_air_r2m_ty_key(ty0)
            sz = xa_air_r2m_ty_sz(ty0)
            base = xa_air_v_op_arg1(nth(1, as_))
            d = xa_air_v_op_arg1(nth(2, as_))
            if (sz <= 0):
                return xa_air_r2m_dse_insts(insts, al_wrap((i - 1)), None, cons(ins, acc), chg)
            elif (not (xa_air_r2m_find(live_st, base, tk, d) is None)):
                return xa_air_r2m_dse_insts(insts, al_wrap((i - 1)), live_st, acc, True)
            else:
                return xa_air_r2m_dse_insts(insts, al_wrap((i - 1)), cons([base, tk, d, sz, True], xa_air_r2m_kill(live_st, base, d, sz, None)), cons(ins, acc), chg)
        elif ((al_equal(op, "l.load") or al_equal(op, "v.load")) and
            al_num_eq(xa_list_len(as_), 3) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_air_inst_facts(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))):
            sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(nth(0, as_)))
            base = xa_air_v_op_arg1(nth(1, as_))
            d = xa_air_v_op_arg1(nth(2, as_))
            return xa_air_r2m_dse_insts(insts, al_wrap((i - 1)), (xa_air_r2m_kill(live_st, base, d, sz, None) if (sz > 0) else None), cons(ins, acc), chg)
        elif (al_equal(op, "l.val.bits") or
            al_equal(op, "l.fix.word") or
            al_equal(op, "l.bitcast") or
            al_equal(op, "l.fadd") or
            al_equal(op, "l.fsub") or
            al_equal(op, "l.fmul") or
            al_equal(op, "l.fdiv") or
            al_equal(op, "l.fsqrt") or
            al_equal(op, "l.ffloor") or
            al_equal(op, "l.fceil") or
            al_equal(op, "l.ftrunc") or
            al_equal(op, "v.add") or
            al_equal(op, "v.sub") or
            al_equal(op, "v.mul") or
            al_equal(op, "v.div") or
            al_equal(op, "v.sqrt") or
            al_equal(op, "v.broadcast") or
            al_equal(op, "v.pack") or
            al_equal(op, "v.packh") or
            al_equal(op, "v.extract") or
            al_equal(op, "l.add") or
            al_equal(op, "l.sub") or
            al_equal(op, "l.mul") or
            al_equal(op, "l.sar") or
            al_equal(op, "l.shl") or
            al_equal(op, "l.sext") or
            al_equal(op, "l.zext") or
            al_equal(op, "l.trunc") or
            al_equal(op, "l.and") or
            al_equal(op, "l.or") or
            al_equal(op, "l.xor") or
            al_equal(op, "l.eq") or
            al_equal(op, "l.ne") or
            al_equal(op, "l.lt") or
            al_equal(op, "l.le") or
            al_equal(op, "l.gt") or
            al_equal(op, "l.ge") or
            al_equal(op, "l.ult") or
            al_equal(op, "l.ule") or
            al_equal(op, "l.select") or
            al_equal(op, "h.const")):
            return xa_air_r2m_dse_insts(insts, al_wrap((i - 1)), live_st, cons(ins, acc), chg)
        else:
            return xa_air_r2m_dse_insts(insts, al_wrap((i - 1)), None, cons(ins, acc), chg)

# local
def xa_air_r2m_blks(blocks: list[Any], b: int, nb: int, vt, sub_m, acc, chg):
    if (b >= nb):
        return [xa_air_list_to_vec(reverse(acc)), sub_m, chg]
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        fr = xa_air_r2m_fwd_insts(iv, 0, al_len(iv), vt, None, {}, None, None)
        dr = xa_air_r2m_dse_insts(nth(0, fr), al_wrap((al_len(nth(0, fr)) - 1)), None, None, None)
        bchg = al_or(nth(2, fr), lambda: tail(dr))
        nblk = (
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(dr),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(bchg)
            else blk
        )
        sm1 = (
            sub_m
            if al_num_eq(al_len(nth(1, fr)), 0)
            else xa_air_r2m_merge_map(map_keys(nth(1, fr)), nth(1, fr), sub_m)
        )
        return xa_air_r2m_blks(blocks, al_wrap((b + 1)), nb, vt, sm1, cons(nblk, acc), (chg if al_truthy(chg) else bchg))

def xa_air_r2m_merge_map(ks, src, dst):
    if (ks is None):
        return dst
    else:
        return xa_air_r2m_merge_map(tail(ks), src, map_put(dst, head(ks), src.get(head(ks))))

def xa_air_opt_r2_memfwd_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        vt = xa_air_fn_valtbl(fn)
        r = xa_air_r2m_blks(blocks, 0, nb, vt, {}, None, None)
        if (not al_truthy(nth(2, r))):
            return fn
        else:
            blks1 = nth(0, r)
            sm0 = nth(1, r)
            n0 = al_len(sm0)
            sm = (sm0 if al_num_eq(n0, 0) else xa_air_r2m_flatten(map_keys(sm0), sm0, al_wrap((n0 + 2)), {}))
            if ((sm is None) or
                ((al_len(sm) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, sm))))):
                return fn
            else:
                blks2 = (blks1 if al_num_eq(al_len(sm), 0) else xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None))
                return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, blks2))

def xa_air_r2j_bind_params(ps, args, sm):
    if ((ps is None) or (args is None)):
        return sm
    else:
        return xa_air_r2j_bind_params(tail(ps), tail(args), map_put(sm, xa_air_v_param_name(head(ps)), head(args)))

# Preserve `handler`, `loop-header`, `lv-avx2`, `lv-wdisp`, `pwf-cold`, `cold` (unless `cur-cold`), and `lv-wfh`
# whenever the function has any `lv-wdisp` ACR-revocable dispatch block; allow benign unrolled metadata attrs.
# local
def xa_air_r2j_attrs_ok_p(tat, cur_cold, has_wdisp):
    if (tat is None):
        return True
    elif al_truthy((
        lambda s:
            (
                True
                if al_equal(s, "r3wg-done")
                else (
                    True
                    if al_equal(s, "lv-bce-fh")
                    else al_or(
                        (al_equal(s, "cold") if al_truthy(cur_cold) else None),
                        lambda: (al_bool((not al_truthy(has_wdisp))) and al_equal(s, "lv-wfh"))
                    )
                )
            )
    )(str((head(head(tat)) if pairp(head(tat)) else head(tat))))):
        return xa_air_r2j_attrs_ok_p(tail(tat), cur_cold, has_wdisp)
    else:
        return None

# local
def xa_air_r2j_has_wdisp_p(blocks: list[Any], b: int, nb: int):
    if (b >= nb):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "lv-wdisp")):
        return True
    else:
        return xa_air_r2j_has_wdisp_p(blocks, al_wrap((b + 1)), nb)

# Find a single-pred jump target `tid` safe to merge into `b`, preserving target block attributes (`lv-avx2`, `cold`, etc.).
# local
def xa_air_r2j_find(blocks: list[Any], b: int, nb: int, blkidx, pred_cnt, inst_tgts, frefs, max_bi: int, has_wdisp):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        if ((tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "jump")) or
            (not (xa_air_term_attrs(tm) is None))):
            return xa_air_r2j_find(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, inst_tgts, frefs, max_bi, has_wdisp)
        else:
            tas = xa_air_term_args(tm)
            bref = (
                head(tas)
                if (pairp(tas) and (tail(tas) is None) and al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")))
                else None
            )
            tnm = (None if (bref is None) else str(xa_air_v_op_arg1(bref)))
            tid = (None if (tnm is None) else blkidx.get(tnm))
            if ((tid is None) or
                al_num_eq(tid, 0) or
                al_num_eq(tid, b) or
                (not al_equal(pred_cnt.get(tid), 1)) or
                (tnm in inst_tgts)):
                return xa_air_r2j_find(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, inst_tgts, frefs, max_bi, has_wdisp)
            else:
                tblk = al_vec_ref(blocks, tid)
                tat = xa_air_blk_attrs(tblk)
                tps = xa_air_blk_params(tblk)
                if ((not al_truthy(xa_air_r2j_attrs_ok_p(tat, xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"), has_wdisp))) or
                    al_truthy(xa_air_opt_l_sc_starts_pinned_p(xa_air_blk_insts(tblk))) or
                    ((max_bi >= 0) and (al_len(xa_air_blk_insts(tblk)) > max_bi)) or
                    (not al_num_eq(xa_list_len(tps), xa_list_len(nth(2, bref)))) or
                    (not al_truthy(xa_air_r2_no_frefs_p(map_keys(xa_air_opt_loop_dset(tps, {})), frefs)))):
                    return xa_air_r2j_find(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, inst_tgts, frefs, max_bi, has_wdisp)
                else:
                    return [b, tid, nth(2, bref)]

# local
def xa_air_r2j_apply(fn, blocks: list[Any], nb: int, hit):
    aid = nth(0, hit)
    bid = nth(1, hit)
    eargs = nth(2, hit)
    ablk = al_vec_ref(blocks, aid)
    bblk = al_vec_ref(blocks, bid)
    sm = xa_air_r2j_bind_params(xa_air_blk_params(bblk), eargs, {})
    ai = xa_air_blk_insts(ablk)
    bi = xa_air_blk_insts(bblk)
    comb = xa_air_list_to_vec(
        xa_append_fast(
            reverse(xa_air_opt_gvn_prefix(ai, 0, al_len(ai), None)),
            reverse(xa_air_opt_gvn_prefix(bi, 0, al_len(bi), None))
        )
    )
    nablk = xa_air_mk_blk(
        aid,
        xa_air_blk_name(ablk),
        xa_air_blk_params(ablk),
        comb,
        xa_air_blk_term(bblk),
        xa_air_blk_attrs(ablk)
    )
    blks1 = xa_air_r2u_keep_blks(blocks, 0, nb, aid, nablk, map_put({}, bid, True), None)
    blks2 = (
        blks1
        if al_num_eq(al_len(sm), 0)
        else xa_air_opt_apply_subst_blks(blks1, 0, al_len(blks1), sm, None)
    )
    return xa_air_opt_rebuild_fn(fn, blks2)

def xa_air_r2j_loop_ex(fn, rem: int, max_bi: int):
    if (rem <= 0):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (nb < 2):
            return fn
        else:
            blkidx = xa_air_fn_blkidx(fn)
            pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, {})
            inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            frefs = xa_air_uiv_fact_refs(fn, blocks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
            has_wdisp = xa_air_r2j_has_wdisp_p(blocks, 0, nb)
            hit = xa_air_r2j_find(blocks, 0, nb, blkidx, pred_cnt, inst_tgts, frefs, max_bi, has_wdisp)
            if (hit is None):
                return fn
            else:
                return xa_air_r2j_loop_ex(xa_air_r2j_apply(fn, blocks, nb, hit), al_wrap((rem - 1)), max_bi)

def xa_air_r2j_loop(fn, rem: int):
    return xa_air_r2j_loop_ex(fn, rem, -1)

# Recognize a self-recursive call/alloc-free leaf base case at entry (stores allowed; cloned faithfully):
#   entry -> [optional cold-trap-guarded fallthrough b1] -> br (l.eq (l.val.bits p_k) (i C)) base_blk rec_blk
# where `base_blk` is call/alloc-free (<= 6 insts) ending in `(ret rv)`.
# local
def xa_air_r2rl_pure_insts_p(insts: list[Any], i: int, n: int):
    if (i >= n):
        return True
    else:
        op = str(xa_air_inst_op(al_vec_ref(insts, i)))
        if (al_truthy(xa_air_v_any_call_op_p(op)) or
            al_equal(op, "h.refine") or
            al_equal(op, "l.alloc") or
            al_equal(op, "l.alloc.clo") or
            al_equal(op, "h.arena.enter") or
            al_equal(op, "h.arena.exit") or
            al_equal(op, "h.catch.enter") or
            al_equal(op, "h.catch.exit")):
            return None
        else:
            return xa_air_r2rl_pure_insts_p(insts, al_wrap((i + 1)), n)

def xa_air_r2rl_cold_trap_p(blk):
    tm = xa_air_blk_term(blk)
    return (
        al_bool((not (tm is None))) and
        (
            (al_equal(str(xa_air_term_op(tm)), "trap") or al_equal(str(xa_air_term_op(tm)), "unreachable")) and
            al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))
        )
    )

# local
def xa_air_r2rl_blk_plain_p(blk, inst_tgts):
    at = xa_air_blk_attrs(blk)
    return (
        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "handler")))) and
        (
            al_bool((not al_truthy(xa_air_v_has_attr_p(at, "loop-header")))) and
            al_bool((not (str(xa_air_blk_name(blk)) in inst_tgts)))
        )
    )

# local
def xa_air_r2rl_match_base(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    if ((nb < 4) or
        (not al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wproof-body"))):
        return None
    else:
        inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
        b0 = blocks[0]
        tm0 = xa_air_blk_term(b0)
        i0 = xa_air_blk_insts(b0)
        if ((tm0 is None) or
            (not al_equal(str(xa_air_term_op(tm0)), "br")) or
            (not (xa_air_term_attrs(tm0) is None)) or
            (not al_truthy(xa_air_r2rl_blk_plain_p(b0, inst_tgts))) or
            (not al_truthy(xa_air_r2rl_pure_insts_p(i0, 0, al_len(i0)))) or
            (al_len(i0) > 8)):
            return None
        else:
            tas0 = xa_air_term_args(tm0)
            t0 = (
                blkidx.get(xa_air_v_op_arg1(nth(1, tas0)))
                if ((xa_list_len(tas0) >= 3) and al_eq(xa_air_v_op_tag(nth(1, tas0)), sym("blk-ref")))
                else None
            )
            f0 = (
                blkidx.get(xa_air_v_op_arg1(nth(2, tas0)))
                if ((xa_list_len(tas0) >= 3) and al_eq(xa_air_v_op_tag(nth(2, tas0)), sym("blk-ref")))
                else None
            )
            step1 = ([t0, f0, True] if ((not (t0 is None)) and
                (not (f0 is None)) and
                al_truthy(xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, f0))) and
                (nth(2, nth(1, tas0)) is None) and
                (nth(2, nth(2, tas0)) is None)) else ([f0, t0, None] if ((not (t0 is None)) and
                (not (f0 is None)) and
                al_truthy(xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, t0))) and
                (nth(2, nth(1, tas0)) is None) and
                (nth(2, nth(2, tas0)) is None)) else None))
            chk_bid = (0 if (step1 is None) else nth(0, step1))
            trap_bid = (-1 if (step1 is None) else nth(1, step1))
            bchk = al_vec_ref(blocks, chk_bid)
            ichk = xa_air_blk_insts(bchk)
            tmc = xa_air_blk_term(bchk)
            if ((tmc is None) or
                (not al_equal(str(xa_air_term_op(tmc)), "br")) or
                (not (xa_air_term_attrs(tmc) is None)) or
                (not al_truthy(xa_air_r2rl_blk_plain_p(bchk, inst_tgts))) or
                ((trap_bid >= 0) and (str(xa_air_blk_name(al_vec_ref(blocks, trap_bid))) in inst_tgts)) or
                (not al_truthy(xa_air_r2rl_pure_insts_p(ichk, 0, al_len(ichk)))) or
                (al_len(ichk) > 8)):
                return None
            else:
                tasc = xa_air_term_args(tmc)
                nc = al_len(ichk)
                cins = (al_vec_ref(ichk, al_wrap((nc - 1))) if (nc >= 1) else None)
                cop = ("" if (cins is None) else str(xa_air_inst_op(cins)))
                cas = (None if (cins is None) else xa_air_inst_args(cins))
                cond_ok = (
                    al_bool((not (cins is None))) and
                    (
                        (al_equal(cop, "l.eq") or al_equal(cop, "l.ne")) and
                        (
                            al_bool(al_num_eq(xa_list_len(cas), 2)) and
                            (
                                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                                    (
                                        al_eq(xa_air_v_op_tag(nth(0, tasc)), sym("var")) and
                                        al_equal(xa_air_v_op_arg1(nth(0, tasc)), xa_air_v_dst_name(head(xa_air_inst_dsts(cins))))
                                    )
                                )
                            )
                        )
                    )
                )
                base_ref = (
                    None
                    if (not al_truthy(cond_ok))
                    else (nth(1, tasc) if al_equal(cop, "l.eq") else nth(2, tasc))
                )
                base_id = (
                    blkidx.get(xa_air_v_op_arg1(base_ref))
                    if ((not (base_ref is None)) and
                        al_eq(xa_air_v_op_tag(base_ref), sym("blk-ref")) and
                        (nth(2, base_ref) is None))
                    else None
                )
                bbase = (None if (base_id is None) else al_vec_ref(blocks, base_id))
                tmb = (None if (bbase is None) else xa_air_blk_term(bbase))
                rv = (
                    head(xa_air_term_args(tmb))
                    if ((not (tmb is None)) and
                        al_equal(str(xa_air_term_op(tmb)), "ret") and
                        (xa_air_term_attrs(tmb) is None) and
                        al_truthy(xa_air_r2rl_blk_plain_p(bbase, inst_tgts)) and
                        al_num_eq(xa_list_len(xa_air_term_args(tmb)), 1) and
                        al_truthy(xa_air_r2rl_pure_insts_p(xa_air_blk_insts(bbase), 0, al_len(xa_air_blk_insts(bbase)))) and
                        (al_len(xa_air_blk_insts(bbase)) <= 6))
                    else None
                )
                vb_p = (
                    al_bool((not (rv is None))) and
                    al_bool((not al_truthy(xa_air_r2rl_is_param_p(xa_air_v_op_arg1(nth(0, cas)), xa_air_blk_params(b0)))))
                )
                pidx = (
                    -1
                    if (rv is None)
                    else xa_air_r2rl_param_of(xa_air_v_op_arg1(nth(0, cas)), xa_air_blk_params(b0), i0, ichk, 0)
                )
                if (pidx < 0):
                    return None
                else:
                    return [
                        pidx,
                        xa_air_v_op_arg1(nth(1, cas)),
                        chk_bid,
                        trap_bid,
                        base_id,
                        rv,
                        (None if (step1 is None) else nth(2, step1)),
                        vb_p
                    ]

# local
def xa_air_r2rl_is_param_p(vnm, ps):
    if (ps is None):
        return None
    elif al_equal(xa_air_v_param_name(head(ps)), vnm):
        return True
    else:
        return xa_air_r2rl_is_param_p(vnm, tail(ps))

def xa_air_r2rl_param_of(vnm, ps, i0, ichk, i: int) -> int:
    if (ps is None):
        return -1
    else:
        pn = xa_air_v_param_name(head(ps))
        if (al_equal(pn, vnm) or
            al_equal(xa_air_uiv_find_vbits(i0, 0, al_len(i0), pn), vnm) or
            al_equal(xa_air_uiv_find_vbits(ichk, 0, al_len(ichk), pn), vnm)):
            return i
        else:
            return xa_air_r2rl_param_of(vnm, tail(ps), i0, ichk, al_wrap((i + 1)))

def xa_air_r2rl_no_reg_p(iv: list[Any], i: int, n: int):
    if (i >= n):
        return True
    else:
        op = str(xa_air_inst_op(al_vec_ref(iv, i)))
        if (((al_len(op) >= 8) and al_truthy(string_eq_at(op, 0, "h.catch."))) or
            ((al_len(op) >= 8) and al_truthy(string_eq_at(op, 0, "h.arena.")))):
            return None
        else:
            return xa_air_r2rl_no_reg_p(iv, al_wrap((i + 1)), n)

# local
def xa_air_r2rl_find_inst(insts: list[Any], i: int, n: int, fname, np: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if ((al_equal(op, "call") or al_equal(op, "call.u")) and
            pairp(ds) and
            (tail(ds) is None) and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(head(as_))), fname) and
            al_num_eq(xa_list_len(tail(as_)), np)):
            return [i, ins]
        else:
            return xa_air_r2rl_find_inst(insts, al_wrap((i + 1)), n, fname, np)

# local
def xa_air_r2rl_find_site(blocks: list[Any], b: int, lim: int, fname, np: int, skip_m, inst_tgts):
    if (b >= lim):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        if ((b in skip_m) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
            (str(xa_air_blk_name(blk)) in inst_tgts) or
            (not al_truthy(xa_air_r2rl_no_reg_p(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)))))):
            return xa_air_r2rl_find_site(blocks, al_wrap((b + 1)), lim, fname, np, skip_m, inst_tgts)
        else:
            iv = xa_air_blk_insts(blk)
            hit = xa_air_r2rl_find_inst(iv, 0, al_len(iv), fname, np)
            if (hit is None):
                return xa_air_r2rl_find_site(blocks, al_wrap((b + 1)), lim, fname, np, skip_m, inst_tgts)
            else:
                return cons(b, hit)

# Inline the matched leaf base case at self-call site `(bid idx call-ins)` in `fn`.
# local
def xa_air_r2rl_apply(fn, spec, site, seq: int):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    vt = xa_air_fn_valtbl(fn)
    bi = xa_air_fn_blkidx(fn)
    pidx = nth(0, spec)
    kval = nth(1, spec)
    chk_bid = nth(2, spec)
    trap_bid = nth(3, spec)
    base_id = nth(4, spec)
    rv = nth(5, spec)
    t_is_chk = nth(6, spec)
    vb_p = nth(7, spec)
    bid = nth(0, site)
    idx = nth(1, site)
    cins = nth(2, site)
    cdst = head(xa_air_inst_dsts(cins))
    rty = xa_air_v_dst_type(cdst)
    cargs = tail(xa_air_inst_args(cins))
    blk = al_vec_ref(blocks, bid)
    iv = xa_air_blk_insts(blk)
    ni = al_len(iv)
    b0 = blocks[0]
    bchk = al_vec_ref(blocks, chk_bid)
    bbase = al_vec_ref(blocks, base_id)
    ps0 = xa_air_blk_params(b0)
    pmap = xa_air_r2j_bind_params(ps0, cargs, {})
    dset0 = xa_air_opt_loop_dset_insts(xa_air_blk_insts(b0), 0, al_len(xa_air_blk_insts(b0)), {})
    dset1 = (
        dset0
        if al_num_eq(chk_bid, 0)
        else xa_air_opt_loop_dset_insts(xa_air_blk_insts(bchk), 0, al_len(xa_air_blk_insts(bchk)), dset0)
    )
    dset2 = xa_air_opt_loop_dset_insts(xa_air_blk_insts(bbase), 0, al_len(xa_air_blk_insts(bbase)), dset1)
    dset3 = (
        dset2
        if (trap_bid < 0)
        else xa_air_opt_loop_dset_insts(
            xa_air_blk_insts(al_vec_ref(blocks, trap_bid)),
            0,
            al_len(xa_air_blk_insts(al_vec_ref(blocks, trap_bid))),
            dset2
        )
    )
    rv_sub = (
        pmap.get(xa_air_v_op_arg1(rv))
        if (al_eq(xa_air_v_op_tag(rv), sym("var")) and (xa_air_v_op_arg1(rv) in pmap))
        else rv
    )
    c_fs = xa_air_inst_facts(cins)
    if ((not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, dset3))) or
        (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, pmap))) or
        ((not (c_fs is None)) and
            (not (((not al_eq(xa_air_v_op_tag(rv), sym("var"))) or (xa_air_v_op_arg1(rv) in pmap)) and
                al_truthy(xa_air_opt_ll_facts_cover_p(c_fs, xa_air_opt_ll_arg_facts(rv_sub, vt, blocks))))))):
        return fn
    else:
        sfx = xa_air_r2_pick_sfx("_rl", map_keys(dset3), None, vt, bi, seq)
        vren = xa_air_r2u_build_vren(map_keys(dset3), sfx, {})
        lset_n = {}
        argk = nth(pidx, cargs)
        vb_nm = xa_air_opt_loop_fresh_blk("_rlb_", "", seq, vt, {})
        cmp_nm = xa_air_opt_loop_fresh_blk("_rlc_", "", seq, vt, map_put({}, vb_nm, True))
        rsl_nm = xa_air_opt_loop_fresh_blk("_rls_", "", seq, vt, map_put(map_put({}, vb_nm, True), cmp_nm, True))
        fast_nm = xa_air_opt_loop_fresh_blk("rl_fast_", "", seq, bi, {})
        fchk_nm = xa_air_opt_loop_fresh_blk("rl_fchk_", "", seq, bi, map_put({}, fast_nm, True))
        ftrap_nm = xa_air_opt_loop_fresh_blk(
            "rl_ftrap_",
            "",
            seq,
            bi,
            map_put(map_put({}, fast_nm, True), fchk_nm, True)
        )
        slow_nm = xa_air_opt_loop_fresh_blk(
            "rl_slow_",
            "",
            seq,
            bi,
            map_put(map_put(map_put({}, fast_nm, True), fchk_nm, True), ftrap_nm, True)
        )
        cont_nm = xa_air_opt_loop_fresh_blk(
            "rl_cont_",
            "",
            seq,
            bi,
            map_put(map_put(map_put(map_put({}, fast_nm, True), fchk_nm, True), ftrap_nm, True), slow_nm, True)
        )
        pre_is = reverse(xa_air_opt_gvn_prefix(iv, 0, idx, None))
        chk_is = (
            [
                xa_air_mk_inst([[vb_nm, "i64"]], "l.val.bits", [argk], None, None, None),
                xa_air_mk_inst(
                    [[cmp_nm, "b1"]],
                    "l.eq",
                    [[sym("var"), vb_nm], [sym("imm-i"), kval]],
                    None,
                    None,
                    None
                )
            ]
            if al_truthy(vb_p)
            else [xa_air_mk_inst([[cmp_nm, "b1"]], "l.eq", [argk, [sym("imm-i"), kval]], None, None, None)]
        )
        nb_head = xa_air_mk_blk(
            bid,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_list_to_vec(xa_append_fast(pre_is, chk_is)),
            xa_air_mk_term(
                "br",
                [[sym("var"), cmp_nm], [sym("blk-ref"), fast_nm, None], [sym("blk-ref"), slow_nm, None]],
                None,
                None
            ),
            xa_air_blk_attrs(blk)
        )
        post_is = xa_air_r1_vec_slice(iv, al_wrap((idx + 1)), ni, None)
        cdst_p = (
            [xa_air_v_dst_name(cdst), rty]
            if (xa_air_inst_facts(cins) is None)
            else [xa_air_v_dst_name(cdst), rty, xa_air_inst_facts(cins)]
        )
        nb_cont = xa_air_mk_blk(
            -1,
            cont_nm,
            [cdst_p],
            post_is,
            xa_air_blk_term(blk),
            xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), None)
        )
        cins2 = xa_air_mk_inst(
            [[rsl_nm, rty]],
            xa_air_inst_op(cins),
            xa_air_inst_args(cins),
            xa_air_inst_facts(cins),
            xa_air_inst_src(cins),
            xa_air_inst_attrs(cins)
        )
        nb_slow = xa_air_mk_blk(
            -1,
            slow_nm,
            None,
            xa_air_list_to_vec([cins2]),
            xa_air_mk_term("jump", [[sym("blk-ref"), cont_nm, [[sym("var"), rsl_nm]]]], None, None),
            None
        )
        rv_r = head(xa_air_opt_subst_ops(xa_air_r2u_ren_ops([rv], vren, lset_n, "", "", sfx, None), pmap, None))
        i0_r = xa_air_r2rl_sub_insts(xa_air_r2u_ren_insts(xa_air_blk_insts(b0), 0, al_len(xa_air_blk_insts(b0)), vren, lset_n, "", "", sfx, None), pmap)
        ib_r = xa_air_r2rl_sub_insts(xa_air_r2u_ren_insts(xa_air_blk_insts(bbase), 0, al_len(xa_air_blk_insts(bbase)), vren, lset_n, "", "", sfx, None), pmap)
        extra = (
            (
                lambda fi:
                    (
                        lambda nb_fast:
                            [nb_fast, nb_slow, nb_cont]
                    )(xa_air_mk_blk(
                            -1,
                            fast_nm,
                            None,
                            fi,
                            xa_air_mk_term("jump", [[sym("blk-ref"), cont_nm, [rv_r]]], None, None),
                            None
                        ))
            )(xa_air_list_to_vec(
                    xa_append_fast(
                        reverse(xa_air_opt_gvn_prefix(i0_r, 0, al_len(i0_r), None)),
                        reverse(xa_air_opt_gvn_prefix(ib_r, 0, al_len(ib_r), None))
                    )
                ))
            if al_num_eq(chk_bid, 0)
            else (
                lambda ic_r:
                    (
                        lambda c0_op:
                            (
                                lambda nb_fast:
                                    (
                                        lambda fc_is:
                                            (
                                                lambda nb_fchk:
                                                    (
                                                        lambda btr:
                                                            (
                                                                lambda tr_tm:
                                                                    (
                                                                        lambda tr_is:
                                                                            (
                                                                                lambda tr_tm1:
                                                                                    (
                                                                                        lambda nb_ftrap:
                                                                                            [nb_fast, nb_fchk, nb_ftrap, nb_slow, nb_cont]
                                                                                    )(xa_air_mk_blk(-1, ftrap_nm, None, tr_is, tr_tm1, ["cold"]))
                                                                            )(xa_air_mk_term(
                                                                                    xa_air_term_op(tr_tm),
                                                                                    xa_air_opt_subst_ops(
                                                                                        xa_air_r2u_ren_ops(xa_air_term_args(tr_tm), vren, lset_n, "", "", sfx, None),
                                                                                        pmap,
                                                                                        None
                                                                                    ),
                                                                                    xa_air_term_src(tr_tm),
                                                                                    xa_air_term_attrs(tr_tm)
                                                                                ))
                                                                    )(xa_air_r2rl_sub_insts(xa_air_r2u_ren_insts(xa_air_blk_insts(btr), 0, al_len(xa_air_blk_insts(btr)), vren, lset_n, "", "", sfx, None), pmap))
                                                            )(xa_air_blk_term(btr))
                                                    )(al_vec_ref(blocks, trap_bid))
                                            )(xa_air_mk_blk(
                                                    -1,
                                                    fchk_nm,
                                                    None,
                                                    fc_is,
                                                    xa_air_mk_term("jump", [[sym("blk-ref"), cont_nm, [rv_r]]], None, None),
                                                    None
                                                ))
                                    )(xa_air_list_to_vec(
                                            xa_append_fast(
                                                reverse(xa_air_opt_gvn_prefix(ic_r, 0, al_len(ic_r), None)),
                                                reverse(xa_air_opt_gvn_prefix(ib_r, 0, al_len(ib_r), None))
                                            )
                                        ))
                            )(xa_air_mk_blk(
                                    -1,
                                    fast_nm,
                                    None,
                                    i0_r,
                                    xa_air_mk_term(
                                        "br",
                                        (
                                            [c0_op, [sym("blk-ref"), fchk_nm, None], [sym("blk-ref"), ftrap_nm, None]]
                                            if al_truthy(t_is_chk)
                                            else [c0_op, [sym("blk-ref"), ftrap_nm, None], [sym("blk-ref"), fchk_nm, None]]
                                        ),
                                        None,
                                        None
                                    ),
                                    None
                                ))
                    )(head(xa_air_opt_subst_ops(
                            xa_air_r2u_ren_ops([nth(0, xa_air_term_args(xa_air_blk_term(b0)))], vren, lset_n, "", "", sfx, None),
                            pmap,
                            None
                        )))
            )(xa_air_r2rl_sub_insts(xa_air_r2u_ren_insts(xa_air_blk_insts(bchk), 0, al_len(xa_air_blk_insts(bchk)), vren, lset_n, "", "", sfx, None), pmap))
        )
        blks1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put({}, bid, nb_head), None)
        blks2 = xa_air_opt_l_append_blks(blks1, 0, nb, extra, None)
        return xa_air_opt_rebuild_fn(fn, blks2)

def xa_air_r2rl_sub_insts(insts: list[Any], sm):
    return xa_air_r2rl_sub_loop(insts, 0, al_len(insts), sm, None)

# local
def xa_air_r2rl_sub_loop(insts: list[Any], i: int, n: int, sm, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_r2rl_sub_loop(insts, al_wrap((i + 1)), n, sm, cons(
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))

# local
def xa_air_r2rl_rounds(fn, spec, orig_nb: int, seq: int, rem: int):
    if (rem <= 0):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        skip_m = map_put(map_put(map_put(map_put({}, 0, True), nth(2, spec), True), nth(3, spec), True), nth(4, spec), True)
        inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, al_len(blocks), {})
        site = xa_air_r2rl_find_site(blocks, 1, orig_nb, str(xa_air_fn_name(fn)), xa_list_len(xa_air_fn_params(fn)), skip_m, inst_tgts)
        if (site is None):
            return fn
        else:
            fn1 = xa_air_r2rl_apply(fn, spec, site, seq)
            if al_eq(fn1, fn):
                return fn
            else:
                return xa_air_r2rl_rounds(fn1, spec, orig_nb, al_wrap((seq + 1)), al_wrap((rem - 1)))

def xa_air_opt_r2_rec_leaf_fn(fn):
    at = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(at, "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body"))):
        return fn
    else:
        spec = xa_air_r2rl_match_base(fn)
        if (spec is None):
            return fn
        else:
            f1 = xa_air_r2rl_rounds(fn, spec, al_len(xa_air_fn_blocks(fn)), 0, 3)
            if al_eq(f1, fn):
                return fn
            else:
                return xa_air_opt_l_fn_core(f1)

# local
def xa_air_r2eq_reach(wl, blocks, blkidx, seen):
    if (wl is None):
        return seen
    else:
        b = head(wl)
        if (b in seen):
            return xa_air_r2eq_reach(tail(wl), blocks, blkidx, seen)
        else:
            tm = xa_air_blk_term(al_vec_ref(blocks, b))
            nx = (None if (tm is None) else xa_air_r2eq_targs(xa_air_term_args(tm), blkidx, None))
            return xa_air_r2eq_reach(xa_rev_prepend(nx, tail(wl)), blocks, blkidx, map_put(seen, b, True))

def xa_air_r2eq_targs(ops, bi, acc):
    if (ops is None):
        return acc
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("blk-ref")):
            id = bi.get(str(xa_air_v_op_arg1(a)))
            return xa_air_r2eq_targs(tail(ops), bi, (acc if (id is None) else cons(id, acc)))
        elif al_eq(tg, sym("sw-arm")):
            br = nth(2, a)
            id = (bi.get(str(xa_air_v_op_arg1(br))) if al_eq(xa_air_v_op_tag(br), sym("blk-ref")) else None)
            return xa_air_r2eq_targs(tail(ops), bi, (acc if (id is None) else cons(id, acc)))
        else:
            return xa_air_r2eq_targs(tail(ops), bi, acc)

# local
def xa_air_r2eq_has_eq(bids, blocks, v, k: int):
    if (bids is None):
        return None
    elif al_truthy(xa_air_r2eq_insts_has(xa_air_blk_insts(al_vec_ref(blocks, head(bids))), 0, al_len(xa_air_blk_insts(al_vec_ref(blocks, head(bids)))), v, k)):
        return True
    else:
        return xa_air_r2eq_has_eq(tail(bids), blocks, v, k)

# local
def xa_air_r2eq_insts_has(insts: list[Any], i: int, n: int, v, k: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        as_ = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.eq") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), v) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), k)):
            return True
        else:
            return xa_air_r2eq_insts_has(insts, al_wrap((i + 1)), n, v, k)

# local
def xa_air_r2eq_find_fast_jmp(b: int, blocks, blkidx, pred_cnt, fuel: int):
    if (fuel <= 0):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        if al_equal(top, "jump"):
            jid = blkidx.get(str(xa_air_v_op_arg1(head(xa_air_term_args(tm)))))
            if ((not (jid is None)) and (not al_equal(pred_cnt.get(jid), 1))):
                return cons(b, jid)
            else:
                return None
        elif al_equal(top, "br"):
            tas = xa_air_term_args(tm)
            t1 = blkidx.get(str(xa_air_v_op_arg1(nth(1, tas))))
            f1 = blkidx.get(str(xa_air_v_op_arg1(nth(2, tas))))
            if ((not (t1 is None)) and
                (not (f1 is None)) and
                al_truthy(xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, f1))) and
                al_equal(pred_cnt.get(t1), 1)):
                return xa_air_r2eq_find_fast_jmp(t1, blocks, blkidx, pred_cnt, al_wrap((fuel - 1)))
            elif ((not (t1 is None)) and
                (not (f1 is None)) and
                al_truthy(xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, t1))) and
                al_equal(pred_cnt.get(f1), 1)):
                return xa_air_r2eq_find_fast_jmp(f1, blocks, blkidx, pred_cnt, al_wrap((fuel - 1)))
            else:
                return None
        else:
            return None

# local
def xa_air_r2eq_scan(blocks: list[Any], b: int, nb: int, bi, pred_cnt, def_m):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        if ((tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"))):
            return xa_air_r2eq_scan(blocks, al_wrap((b + 1)), nb, bi, pred_cnt, def_m)
        else:
            tas = xa_air_term_args(tm)
            ci = (
                def_m.get(xa_air_v_op_arg1(nth(0, tas)))
                if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))
                else None
            )
            cas = (
                xa_air_inst_args(ci)
                if ((not (ci is None)) and al_equal(str(xa_air_inst_op(ci)), "l.eq"))
                else None
            )
            tid = (
                bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
                if (al_num_eq(xa_list_len(cas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))) and
                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))
                else None
            )
            fj = (
                xa_air_r2eq_find_fast_jmp(tid, blocks, bi, pred_cnt, 3)
                if ((not (tid is None)) and al_equal(pred_cnt.get(tid), 1))
                else None
            )
            if (fj is None):
                return xa_air_r2eq_scan(blocks, al_wrap((b + 1)), nb, bi, pred_cnt, def_m)
            else:
                v = xa_air_v_op_arg1(nth(0, cas))
                k = xa_air_v_op_arg1(nth(1, cas))
                rset = xa_air_r2eq_reach([tail(fj)], blocks, bi, {})
                rbids = map_keys(rset)
                if ((xa_list_len(rbids) <= 12) and
                    (not (b in rset)) and
                    (not (head(fj) in rset)) and
                    al_truthy(xa_air_r2eq_has_eq(rbids, blocks, v, k))):
                    return [head(fj), tail(fj), v, k, rset, rbids]
                else:
                    return xa_air_r2eq_scan(blocks, al_wrap((b + 1)), nb, bi, pred_cnt, def_m)

def xa_air_r2eq_dset(bids, blocks, dset, bset_n):
    if (bids is None):
        return cons(dset, bset_n)
    else:
        blk = al_vec_ref(blocks, head(bids))
        iv = xa_air_blk_insts(blk)
        d1 = xa_air_opt_loop_dset(xa_air_blk_params(blk), xa_air_opt_loop_dset_insts(iv, 0, al_len(iv), dset))
        return xa_air_r2eq_dset(tail(bids), blocks, d1, map_put(bset_n, str(xa_air_blk_name(blk)), True))

# local
def xa_air_r2eq_clone(bids, blocks, vren, bset_n, sfx, v, k: int, acc):
    if (bids is None):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, head(bids))
        bn = (str(xa_air_blk_name(blk)) + sfx)
        nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, None)
        is0 = xa_air_r2u_ren_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), vren, bset_n, "", "", sfx, None)
        nis = xa_air_r2rl_sub_insts(is0, map_put({}, v, [sym("imm-i"), k]))
        tm = xa_air_blk_term(blk)
        ntm = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_opt_subst_ops(
                    xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
                    map_put({}, v, [sym("imm-i"), k]),
                    None
                ),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        return xa_air_r2eq_clone(tail(bids), blocks, vren, bset_n, sfx, v, k, cons(xa_air_mk_blk(-1, bn, nps, nis, ntm, xa_air_blk_attrs(blk)), acc))

def xa_air_r2eq_no_tgts_p(ks, inst_tgts):
    if (ks is None):
        return True
    elif (head(ks) in inst_tgts):
        return None
    else:
        return xa_air_r2eq_no_tgts_p(tail(ks), inst_tgts)

def xa_air_opt_r2_split_dom_eq_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    at = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(at, "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) or
        (nb < 4) or
        (nb > 24) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        bi = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, {})
        def_m = nth(0, xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {}))
        inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
        hit = xa_air_r2eq_scan(blocks, 0, nb, bi, pred_cnt, def_m)
        if (hit is None):
            return fn
        else:
            fbid = nth(0, hit)
            jbid = nth(1, hit)
            v = nth(2, hit)
            k = nth(3, hit)
            rset = nth(4, hit)
            rbids = nth(5, hit)
            db = xa_air_r2eq_dset(rbids, blocks, {}, {})
            if ((not al_equal(str(xa_air_v_val_type(v, vt)), "i64")) or
                (not al_truthy(xa_air_r2eq_no_tgts_p(map_keys(tail(db)), inst_tgts))) or
                (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, map_put(head(db), v, True))))):
                return fn
            else:
                sfx = xa_air_r2_pick_sfx("_eq", map_keys(head(db)), map_keys(tail(db)), vt, bi, 1)
                vren = xa_air_r2u_build_vren(map_keys(head(db)), sfx, {})
                clones = xa_air_r2eq_clone(rbids, blocks, vren, tail(db), sfx, v, k, None)
                fblk = al_vec_ref(blocks, fbid)
                ftm = xa_air_blk_term(fblk)
                fbref = head(xa_air_term_args(ftm))
                nfblk = xa_air_mk_blk(
                    fbid,
                    xa_air_blk_name(fblk),
                    xa_air_blk_params(fblk),
                    xa_air_blk_insts(fblk),
                    xa_air_mk_term(
                        "jump",
                        [[sym("blk-ref"), (str(xa_air_v_op_arg1(fbref)) + sfx), nth(2, fbref)]],
                        xa_air_term_src(ftm),
                        xa_air_term_attrs(ftm)
                    ),
                    xa_air_blk_attrs(fblk)
                )
                blks1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put({}, fbid, nfblk), None)
                return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, xa_air_opt_l_append_blks(blks1, 0, nb, clones, None)))

