# [Alien pure view (python) | 67 fns, 0 structs | 0 effectful]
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
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Search byte strings with the native scanner rather than walking candidate offsets in Alien.
def xao_str_contains_p(hay: str, needle: str) -> bool:
    return (al_bool(al_num_eq(al_len(needle), 0)) or al_bool((string_find(hay, needle, 0) >= 0)))

# Test a literal prefix without slicing or walking its bytes in Alien.
def xao_str_starts_with_p(s: str, pfx: str) -> bool:
    return string_eq_at(s, 0, pfx)

# Concatenate certificate fragments with the native separator-aware builder.
def xao_join(items: XaoStrList, sep: str) -> str:
    return string_join(items, sep)

# Identify Lean 4 reserved keywords and forbidden proof tokens (sorry, axiom, native_decide) for identifier escaping.
def xao_lean_keyword_p(s):
    return (
        al_equal(s, "def") or
        (
            al_equal(s, "end") or
            (
                al_equal(s, "if") or
                (
                    al_equal(s, "then") or
                    (
                        al_equal(s, "else") or
                        (
                            al_equal(s, "match") or
                            (
                                al_equal(s, "with") or
                                (
                                    al_equal(s, "let") or
                                    (
                                        al_equal(s, "in") or
                                        (
                                            al_equal(s, "do") or
                                            (
                                                al_equal(s, "fun") or
                                                (
                                                    al_equal(s, "by") or
                                                    (
                                                        al_equal(s, "where") or
                                                        (
                                                            al_equal(s, "import") or
                                                            (
                                                                al_equal(s, "namespace") or
                                                                (
                                                                    al_equal(s, "theorem") or
                                                                    (
                                                                        al_equal(s, "lemma") or
                                                                        (
                                                                            al_equal(s, "inductive") or
                                                                            (
                                                                                al_equal(s, "structure") or
                                                                                (
                                                                                    al_equal(s, "class") or
                                                                                    (
                                                                                        al_equal(s, "instance") or
                                                                                        (
                                                                                            al_equal(s, "return") or
                                                                                            (
                                                                                                al_equal(s, "for") or
                                                                                                (
                                                                                                    al_equal(s, "partial") or
                                                                                                    (
                                                                                                        al_equal(s, "mutual") or
                                                                                                        (
                                                                                                            al_equal(s, "open") or
                                                                                                            (
                                                                                                                al_equal(s, "variable") or
                                                                                                                (
                                                                                                                    al_equal(s, "section") or
                                                                                                                    (
                                                                                                                        al_equal(s, "private") or
                                                                                                                        (
                                                                                                                            al_equal(s, "protected") or
                                                                                                                            (
                                                                                                                                al_equal(s, "abbrev") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "axiom") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "opaque") or
                                                                                                                                        (
                                                                                                                                            al_equal(s, "example") or
                                                                                                                                            (
                                                                                                                                                al_equal(s, "have") or
                                                                                                                                                (
                                                                                                                                                    al_equal(s, "show") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(s, "from") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(s, "calc") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(s, "try") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(s, "deriving") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(s, "extends") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(s, "true") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(s, "false") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(s, "type") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(s, "prop") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(s, "at") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(s, "of") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(s, "to") or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(s, "is") or
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_equal(s, "as") or
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_equal(s, "noncomputable") or
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_equal(s, "forall") or
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_equal(s, "exists") or
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            al_equal(s, "sorry") or
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                al_equal(s, "admit") or
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    al_equal(s, "sorryAx") or
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        al_equal(s, "unsafe") or
                                                                                                                                                                                                                                        (al_equal(s, "extern") or (al_equal(s, "implemented_by") or al_equal(s, "native_decide")))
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
            )
        )
    )

# Check whether a byte is valid in an ASCII Lean 4 identifier (letter, digit, or underscore).
def xao_lean_ident_char_p(c):
    return (
        (al_bool((c >= 97)) and al_bool((c <= 122))) or
        (
            (al_bool((c >= 65)) and al_bool((c <= 90))) or
            ((al_bool((c >= 48)) and al_bool((c <= 57))) or al_bool(al_num_eq(c, 95)))
        )
    )

# Map non-identifier Alien symbol punctuation to readable, injective Lean 4 identifier suffixes.
def xao_lean_san_char(c):
    if al_num_eq(c, 45):
        return "_"
    elif al_num_eq(c, 63):
        return "_p"
    elif al_num_eq(c, 33):
        return "_bang"
    elif al_num_eq(c, 43):
        return "_plus"
    elif al_num_eq(c, 42):
        return "_star"
    elif al_num_eq(c, 47):
        return "_slash"
    elif al_num_eq(c, 61):
        return "_eq"
    elif al_num_eq(c, 60):
        return "_lt"
    elif al_num_eq(c, 62):
        return "_gt"
    else:
        return ("_c" + str(c) + "_")

# Sanitize every character of an Alien symbol into valid Lean 4 identifier syntax.
def xao_lean_san_loop(s, i, n, start, acc):
    if (i >= n):
        if ((acc is None) and al_num_eq(start, 0)):
            return s
        else:
            acc1 = (cons(al_sub(s, start, n), acc) if (start < n) else acc)
            return bytes_concat(reverse(acc1))
    else:
        c = al_at(s, i)
        if al_truthy(xao_lean_ident_char_p(c)):
            return xao_lean_san_loop(s, al_wrap((i + 1)), n, start, acc)
        else:
            acc1 = (cons(al_sub(s, start, i), acc) if (i > start) else acc)
            return xao_lean_san_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xao_lean_san_char(c), acc1))

# Convert an Alien symbol into a hygienic Lean 4 identifier avoiding keywords and internal _lv_/_xa_ prefixes.
def xao_lean_ident(sym_2):
    raw = (str(sym_2) if symbolp(sym_2) else sym_2)
    san = xao_lean_san_loop(raw, 0, al_len(raw), 0, None)
    san1 = ("v_empty" if al_num_eq(al_len(san), 0) else san)
    c0 = al_at(san1, 0)
    san2 = (("v_" + san1) if ((c0 >= 48) and (c0 <= 57)) else san1)
    san3 = (
        ("u" + san2)
        if (al_truthy(xao_str_starts_with_p(san2, "_lv_")) or
            al_truthy(xao_str_starts_with_p(san2, "_hlv_")) or
            al_truthy(xao_str_starts_with_p(san2, "_xa_")))
        else san2
    )
    if al_truthy(xao_lean_keyword_p(san3)):
        return (san3 + "_v")
    else:
        return san3

# Sanitize a built-in law name to match its theorem name (law_<name>_sound) in alien_opt_rules.lean.
def xao_lean_law_ident(sym_2):
    s = str(sym_2)
    return xao_lean_san_loop(s, 0, al_len(s), 0, None)

# Format an integer literal for Lean 4, parenthesizing negative values.
def xao_lean_int(n):
    if (n < 0):
        return ("(" + str(n) + ")")
    else:
        return str(n)

# Escape quotes, backslashes, and control characters for Lean 4 string literals.
def xao_lean_esc_loop(s, i, n, start, acc):
    if (i >= n):
        if ((acc is None) and al_num_eq(start, 0)):
            return s
        else:
            acc1 = (cons(al_sub(s, start, n), acc) if (start < n) else acc)
            return bytes_concat(reverse(acc1))
    else:
        c = al_at(s, i)
        esc = (lambda __xar_k: ("\\\"" if al_equal(__xar_k, 34) else ("\\\\" if al_equal(__xar_k, 92) else ("\\n" if al_equal(__xar_k, 10) else ("\\r" if al_equal(__xar_k, 13) else ("\\t" if al_equal(__xar_k, 9) else None))))))(c)
        if (esc is None):
            return xao_lean_esc_loop(s, al_wrap((i + 1)), n, start, acc)
        else:
            acc1 = (cons(al_sub(s, start, i), acc) if (i > start) else acc)
            return xao_lean_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(esc, acc1))

# Format a string as a double-quoted Lean 4 literal.
def xao_lean_str(s):
    return ("\"" + xao_lean_esc_loop(s, 0, al_len(s), 0, None) + "\"")

# Prepend a string to a list only if not already present (preserving manifest uniqueness).
def xao_add_uniq_str(s: str, xs: XaoStrList) -> XaoStrList:
    return xao_add_uniq_elem(s, xs)

# Collect distinct law names and step rule names referenced in a rewrite step chain.
def xao_collect_steps_rules(steps, laws_acc, steps_acc):
    if (steps is None):
        return (laws_acc, steps_acc)
    else:
        st = head(steps)
        rname = nth(2, st)
        rs = str(rname)
        sacc1 = xao_add_uniq_str(rs, steps_acc)
        lacc1 = (laws_acc if al_eq(rname, sym("const-fold")) else xao_add_uniq_str(rs, laws_acc))
        return xao_collect_steps_rules(tail(steps), lacc1, sacc1)

# Collect used law and step names across a list of structured proof certificates.
def xao_pcert_list_collect_rules(pcs, laws_acc, steps_acc):
    if (pcs is None):
        return (laws_acc, steps_acc)
    else:
        l1, s1 = xao_pcert_collect_rules(head(pcs), laws_acc, steps_acc)
        return xao_pcert_list_collect_rules(tail(pcs), l1, s1)

# Collect used law and step names from per-binding proof certificates.
def xao_bcerts_collect_rules(bcerts, laws_acc, steps_acc):
    if (bcerts is None):
        return (laws_acc, steps_acc)
    else:
        bc = head(bcerts)
        if (bc is None):
            return xao_bcerts_collect_rules(tail(bcerts), laws_acc, steps_acc)
        else:
            l1, s1 = xao_pcert_collect_rules(al_at(bc, 3), laws_acc, steps_acc)
            return xao_bcerts_collect_rules(tail(bcerts), l1, s1)

# Recursively traverse a structured proof certificate (steps, let, let*, app, opaque) to list used rules.
def xao_pcert_collect_rules(pc, laws_acc, steps_acc):
    if (pc is None):
        return (laws_acc, steps_acc)
    else:
        tag = al_at(pc, 0)
        if al_eq(tag, sym("steps")):
            return xao_collect_steps_rules(al_at(pc, 1), laws_acc, steps_acc)
        elif (al_eq(tag, sym("let*")) or al_eq(tag, sym("let"))):
            l1, s1 = xao_bcerts_collect_rules(al_at(pc, 1), laws_acc, steps_acc)
            return xao_pcert_collect_rules(al_at(pc, 2), l1, s1)
        elif al_eq(tag, sym("app")):
            l1, s1 = xao_pcert_list_collect_rules(al_at(pc, 4), laws_acc, steps_acc)
            return xao_collect_steps_rules(al_at(pc, 5), l1, s1)
        elif al_eq(tag, sym("opaque")):
            return xao_pcert_list_collect_rules(al_at(pc, 1), laws_acc, steps_acc)
        else:
            return (laws_acc, steps_acc)

# Aggregate all law and step names used across every certified defun record for the Lean 4 manifest.
def xao_collect_crecs_rules(crecs, laws_acc, steps_acc):
    if (crecs is None):
        return (reverse(laws_acc), reverse(steps_acc))
    else:
        rec = head(crecs)
        l1, s1 = xao_pcert_list_collect_rules(al_at(rec, 5), laws_acc, steps_acc)
        return xao_collect_crecs_rules(tail(crecs), l1, s1)

# Insert the declared built-in law names into a linear lookup map.
def xao_builtin_law_names_map_loop(names: XaoSymList, m: XaoUniqSymSet) -> XaoUniqSymSet:
    if (names is None):
        return m
    else:
        return xao_builtin_law_names_map_loop(tail(names), map_put(m, head(names), True))

# Build the membership map of kernel-certified built-in law names without recompiling the law suite.
def xao_builtin_law_names_map() -> XaoSymSet:
    return xao_builtin_law_names_map_loop(xao_builtin_law_names(), {})

# Map each Alien operator supported by AlienOptRules to its arity and Lean 4 evaluator function name.
def xao_cert_op_info(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("+")):
        return cons(2, "evalAdd")
    elif al_equal(__xar_case_k, sym("-")):
        return cons(2, "evalSub")
    elif al_equal(__xar_case_k, sym("*")):
        return cons(2, "evalMul")
    elif al_equal(__xar_case_k, sym("fx+")):
        return cons(2, "evalFxAdd")
    elif al_equal(__xar_case_k, sym("fx-")):
        return cons(2, "evalFxSub")
    elif al_equal(__xar_case_k, sym("fx*")):
        return cons(2, "evalFxMul")
    elif al_equal(__xar_case_k, sym("fxand")):
        return cons(2, "evalFxAnd")
    elif al_equal(__xar_case_k, sym("fxor")):
        return cons(2, "evalFxOr")
    elif al_equal(__xar_case_k, sym("fxxor")):
        return cons(2, "evalFxXor")
    elif al_equal(__xar_case_k, sym("fxshl")):
        return cons(2, "evalFxShl")
    elif al_equal(__xar_case_k, sym("fxshr")):
        return cons(2, "evalFxShr")
    elif al_equal(__xar_case_k, sym("fx<")):
        return cons(2, "evalFxLt")
    elif al_equal(__xar_case_k, sym("fx>")):
        return cons(2, "evalFxGt")
    elif al_equal(__xar_case_k, sym("fx<=")):
        return cons(2, "evalFxLe")
    elif al_equal(__xar_case_k, sym("fx>=")):
        return cons(2, "evalFxGe")
    elif al_equal(__xar_case_k, sym("fx=")):
        return cons(2, "evalFxEq")
    elif al_equal(__xar_case_k, sym("<")):
        return cons(2, "evalLt")
    elif al_equal(__xar_case_k, sym(">")):
        return cons(2, "evalGt")
    elif al_equal(__xar_case_k, sym("<=")):
        return cons(2, "evalLe")
    elif al_equal(__xar_case_k, sym(">=")):
        return cons(2, "evalGe")
    elif al_equal(__xar_case_k, sym("=")):
        return cons(2, "evalNumEq")
    elif al_equal(__xar_case_k, sym("equal")):
        return cons(2, "evalEqual")
    elif al_equal(__xar_case_k, sym("not")):
        return cons(1, "evalNot")
    elif al_equal(__xar_case_k, sym("null")):
        return cons(1, "evalNull")
    elif al_equal(__xar_case_k, sym("pairp")):
        return cons(1, "evalPairp")
    elif al_equal(__xar_case_k, sym("numberp")):
        return cons(1, "evalNumberp")
    elif al_equal(__xar_case_k, sym("car")):
        return cons(1, "evalCar")
    elif al_equal(__xar_case_k, sym("cdr")):
        return cons(1, "evalCdr")
    elif al_equal(__xar_case_k, sym("reverse")):
        return cons(1, "evalReverse")
    elif al_equal(__xar_case_k, sym("cons")):
        return cons(2, "evalCons")
    elif al_equal(__xar_case_k, sym("append")):
        return cons(2, "evalAppend")
    elif al_equal(__xar_case_k, sym("and")):
        return cons(2, "evalAnd")
    elif al_equal(__xar_case_k, sym("or")):
        return cons(2, "evalOr")
    elif al_equal(__xar_case_k, sym("if")):
        return cons(3, "evalIf")
    else:
        return None

# Verify that every argument expression lies within the Lean 4 certificateable fragment.
def xao_cert_expr_list_ok_p(args, vmap, shadow):
    if (args is None):
        return True
    elif al_truthy(xao_cert_expr_ok_p(head(args), vmap, shadow)):
        return xao_cert_expr_list_ok_p(tail(args), vmap, shadow)
    else:
        return None

# Validate let/let* bindings for Lean 4 certificate emission while updating bound-variable and shadow maps.
def xao_cert_let_binds_ok_p(binds, vmap, shadow, seq_p, vmap_out, shadow_out):
    if (binds is None):
        return (True, vmap_out, shadow_out)
    else:
        b = head(binds)
        if (not (pairp(b) and al_truthy(xao_list_len_eq(b, 2)))):
            return (None, vmap_out, shadow_out)
        else:
            vs = xao_bind_var_sym(b)
            if ((vs is None) or
                al_eq(vs, sym("__xa_nil_sym")) or
                (not al_truthy(xao_cert_expr_ok_p(head(tail(b)), vmap, shadow)))):
                return (None, vmap_out, shadow_out)
            else:
                vm1 = map_put(vmap_out, vs, True)
                sh1 = map_put(shadow_out, vs, True)
                if al_truthy(seq_p):
                    return xao_cert_let_binds_ok_p(tail(binds), vm1, sh1, True, vm1, sh1)
                else:
                    return xao_cert_let_binds_ok_p(tail(binds), vmap, shadow, None, vm1, sh1)

# Check whether an expression can be faithfully translated into AlienOptRules Lean 4 terms.
def xao_cert_expr_ok_p(expr, vmap, shadow):
    if (expr is None):
        return al_bool((not (sym("__xa_nil_sym") in shadow)))
    elif al_eq(expr, True):
        return al_bool((not (True in shadow)))
    elif al_truthy(xao_int_lit_p(expr)):
        return True
    elif symbolp(expr):
        return al_bool((expr in vmap))
    elif (not (pairp(expr) and al_truthy(xao_proper_list_p(expr)) and symbolp(head(expr)))):
        return None
    else:
        hd = head(expr)
        args = tail(expr)
        if ((al_eq(hd, sym("let")) or al_eq(hd, sym("let*"))) and
            al_truthy(xao_list_len_eq(expr, 3)) and
            al_truthy(xao_proper_list_p(head(tail(expr))))):
            ok, vm2, sh2 = xao_cert_let_binds_ok_p(head(tail(expr)), vmap, shadow, al_eq(hd, sym("let*")), vmap, shadow)
            return (xao_cert_expr_ok_p(nth(2, expr), vm2, sh2) if al_truthy(ok) else None)
        elif (hd in shadow):
            return None
        elif al_eq(hd, sym("list")):
            return xao_cert_expr_list_ok_p(args, vmap, shadow)
        else:
            info = xao_cert_op_info(hd)
            return (
                (
                    xao_cert_expr_list_ok_p(args, vmap, shadow)
                    if al_truthy(xao_list_len_eq(args, head(info)))
                    else None
                )
                if (not (info is None))
                else None
            )

# Check that a single Lean certificate rewrite step replays cleanly at root or via valid single-argument congruence under `tctx`.
# local
def xao_cert_one_step_replays_p(sfrom, sto, srule, sdir, vmap, shadow, int_vars, law_map, tctx) -> bool:
    vshadow = xao_shadow_add_syms(map_keys(vmap), shadow)
    if al_equal(sfrom, sto):
        return True
    elif ((not (law_map is None)) and
        al_truthy(xao_verify_root_step_k_ctx(
            sfrom,
            sto,
            srule,
            sdir,
            law_map,
            None,
            vshadow,
            int_vars,
            sym("untyped"),
            tctx
        ))):
        return True
    elif (not (pairp(sfrom) and
        pairp(sto) and
        symbolp(head(sfrom)) and
        al_eq(head(sfrom), head(sto)) and
        al_truthy(xao_proper_list_p(tail(sfrom))) and
        al_truthy(xao_proper_list_p(tail(sto))) and
        al_num_eq(xao_proper_list_len(tail(sfrom)), xao_proper_list_len(tail(sto))))):
        return None
    else:
        a1 = tail(sfrom)
        a2 = tail(sto)
        sdiff = xao_find_single_diff_loop(a1, a2, None)
        if (sdiff is None):
            return None
        else:
            didx = xao_find_diff_idx_loop(a1, a2, 0)
            if (didx < 0):
                return None
            else:
                return xao_cert_one_step_replays_p(nth(didx, a1), nth(didx, a2), srule, sdir, vmap, vshadow, int_vars, law_map, tctx)

# Verify that every step in a proof chain uses only built-in/const-fold rules, certificateable terms, and replays under `tctx`.
# local
def xao_cert_steps_ok_p_ctx(steps, vmap, shadow, int_vars, law_map, bmap, tctx):
    if (steps is None):
        return True
    else:
        st = head(steps)
        sfrom = nth(0, st)
        sto = nth(1, st)
        srule = nth(2, st)
        sdir = nth(3, st)
        if ((al_eq(srule, sym("const-fold")) or (srule in bmap)) and
            al_truthy(xao_cert_expr_ok_p(sfrom, vmap, shadow)) and
            al_truthy(xao_cert_expr_ok_p(sto, vmap, shadow)) and
            ((law_map is None) or
                al_truthy(xao_cert_one_step_replays_p(sfrom, sto, srule, sdir, vmap, shadow, int_vars, law_map, tctx)))):
            return xao_cert_steps_ok_p_ctx(tail(steps), vmap, shadow, int_vars, law_map, bmap, tctx)
        else:
            return None

# Verify per-argument proof certificates for a bottom-up optimized operator application under `tctx`.
# local
def xao_cert_arg_pcerts_ok_p_ctx(origs, opts, pcs, vmap, shadow, int_vars, law_map, bmap, tctx):
    if ((origs is None) and (opts is None) and (pcs is None)):
        return True
    elif ((origs is None) or (opts is None) or (pcs is None)):
        return None
    else:
        if al_truthy(xao_cert_pcert_ok_p_ctx(head(origs), head(opts), head(pcs), vmap, shadow, int_vars, law_map, bmap, tctx)):
            return xao_cert_arg_pcerts_ok_p_ctx(tail(origs), tail(opts), tail(pcs), vmap, shadow, int_vars, law_map, bmap, tctx)
        else:
            return None

# Verify binding RHS proof certificates for a let or let* form under `tctx`, tracking `int-vars` for step replay.
# local
def xao_cert_bcerts_ok_p_ctx(bcerts, vmap, shadow, eval_iv, seq_p, vmap_out, shadow_out, iv_out, law_map, bmap, tctx):
    if (bcerts is None):
        return (True, vmap_out, shadow_out, iv_out)
    else:
        bc = head(bcerts)
        if (bc is None):
            return (None, vmap_out, shadow_out, iv_out)
        else:
            vs = al_at(bc, 0)
            ro = al_at(bc, 1)
            rn = al_at(bc, 2)
            rp = al_at(bc, 3)
            if ((vs is None) or
                al_eq(vs, sym("__xa_nil_sym")) or
                (not al_truthy(xao_cert_pcert_ok_p_ctx(ro, rn, rp, vmap, shadow, eval_iv, law_map, bmap, tctx)))):
                return (None, vmap_out, shadow_out, iv_out)
            else:
                vm1 = map_put(vmap_out, vs, True)
                sh1 = map_put(shadow_out, vs, True)
                blhs = al_vec_get_or(bc, 4, vs)
                iv1 = (iv_out if (eval_iv is None) else (xao_bind_update_intvars_ctx([blhs, rn], shadow, eval_iv, tctx) if al_truthy(seq_p) else xao_bind_update_intvars_into_ctx([blhs, rn], shadow, eval_iv, iv_out, tctx)))
                if al_truthy(seq_p):
                    return xao_cert_bcerts_ok_p_ctx(tail(bcerts), vm1, sh1, iv1, True, vm1, sh1, iv1, law_map, bmap, tctx)
                else:
                    return xao_cert_bcerts_ok_p_ctx(tail(bcerts), vmap, shadow, eval_iv, None, vm1, sh1, iv1, law_map, bmap, tctx)

# Decide whether a structured proof certificate can be emitted as a complete sorry-free Lean 4 proof under `tctx`.
# local
def xao_cert_pcert_ok_p_ctx(orig, opt, pcert, vmap, shadow, int_vars, law_map, bmap, tctx):
    if (pcert is None):
        return (xao_cert_expr_ok_p(orig, vmap, shadow) if al_equal(orig, opt) else None)
    else:
        tag = al_at(pcert, 0)
        if al_eq(tag, sym("steps")):
            return (
                (
                    xao_cert_steps_ok_p_ctx(al_at(pcert, 1), vmap, shadow, int_vars, law_map, bmap, tctx)
                    if al_truthy(xao_cert_expr_ok_p(opt, vmap, shadow))
                    else None
                )
                if al_truthy(xao_cert_expr_ok_p(orig, vmap, shadow))
                else None
            )
        elif (al_eq(tag, sym("let*")) or al_eq(tag, sym("let"))):
            return (
                (
                    (
                        (
                            (
                                lambda ok, vm2, sh2, iv2:
                                    (
                                        xao_cert_pcert_ok_p_ctx(nth(2, orig), nth(2, opt), al_at(pcert, 2), vm2, sh2, iv2, law_map, bmap, tctx)
                                        if al_truthy(ok)
                                        else None
                                    )
                            )(*(xao_cert_bcerts_ok_p_ctx(al_at(pcert, 1), vmap, shadow, int_vars, al_eq(tag, sym("let*")), vmap, shadow, int_vars, law_map, bmap, tctx)))
                            if al_truthy(xao_list_len_eq(opt, 3))
                            else None
                        )
                        if al_truthy(xao_list_len_eq(orig, 3))
                        else None
                    )
                    if pairp(opt)
                    else None
                )
                if pairp(orig)
                else None
            )
        elif al_eq(tag, sym("app")):
            return (
                (
                    (
                        xao_cert_steps_ok_p_ctx(al_at(pcert, 5), vmap, shadow, int_vars, law_map, bmap, tctx)
                        if al_truthy(xao_cert_arg_pcerts_ok_p_ctx(al_at(pcert, 2), al_at(pcert, 3), al_at(pcert, 4), vmap, shadow, int_vars, law_map, bmap, tctx))
                        else None
                    )
                    if al_truthy(xao_cert_expr_ok_p(opt, vmap, shadow))
                    else None
                )
                if al_truthy(xao_cert_expr_ok_p(orig, vmap, shadow))
                else None
            )
        else:
            return None

# Return true if an inferred Lean 4 semantic predicate guarantees trap-free totality.
def xao_pred_is_total_p(pk):
    return (
        al_eq(pk, sym("tfix")) or
        (al_eq(pk, sym("tint")) or (al_eq(pk, sym("tlist")) or al_eq(pk, sym("total"))))
    )

# Return true if an inferred Lean 4 semantic predicate guarantees an integer result when ok.
def xao_pred_is_int_p(pk):
    return (
        al_eq(pk, sym("tfix")) or
        (al_eq(pk, sym("tint")) or (al_eq(pk, sym("fix")) or al_eq(pk, sym("int"))))
    )

# Return true if an inferred Lean 4 semantic predicate guarantees a total integer result.
def xao_pred_is_tint_p(pk):
    return (al_eq(pk, sym("tfix")) or al_eq(pk, sym("tint")))

# Return true if an inferred Lean 4 semantic predicate guarantees a 61-bit fixnum result when ok.
def xao_pred_is_fix_p(pk):
    return (al_eq(pk, sym("tfix")) or al_eq(pk, sym("fix")))

# Return true if an inferred Lean 4 semantic predicate guarantees a list result when ok.
def xao_pred_is_list_p(pk):
    return (al_eq(pk, sym("tlist")) or al_eq(pk, sym("list")))

# Join two branch predicates across an if-expression, preserving totality only when condition and both branches are total.
def xao_pred_join(p1, p2, c_total):
    if (al_truthy(c_total) and al_eq(p1, sym("tfix")) and al_eq(p2, sym("tfix"))):
        return sym("tfix")
    elif (al_truthy(xao_pred_is_fix_p(p1)) and al_truthy(xao_pred_is_fix_p(p2))):
        return sym("fix")
    elif (al_truthy(c_total) and al_truthy(xao_pred_is_tint_p(p1)) and al_truthy(xao_pred_is_tint_p(p2))):
        return sym("tint")
    elif (al_truthy(xao_pred_is_int_p(p1)) and al_truthy(xao_pred_is_int_p(p2))):
        return sym("int")
    elif (al_truthy(c_total) and al_eq(p1, sym("tlist")) and al_eq(p2, sym("tlist"))):
        return sym("tlist")
    elif (al_truthy(xao_pred_is_list_p(p1)) and al_truthy(xao_pred_is_list_p(p2))):
        return sym("list")
    elif (al_truthy(c_total) and
        al_truthy(xao_pred_is_total_p(p1)) and
        al_truthy(xao_pred_is_total_p(p2))):
        return sym("total")
    else:
        return None

# Check that every argument expression infers a total Lean 4 semantic predicate.
def xao_cert_all_total_p(args, pmap, shadow):
    if (args is None):
        return True
    elif al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(head(args), pmap, shadow))):
        return xao_cert_all_total_p(tail(args), pmap, shadow)
    else:
        return None

# Infer the strongest AlienOptRules result predicate (tfix/fix/tint/int/tlist/list/total) for let-binding proof hygiene.
def xao_cert_infer_pred(expr, pmap: XaoSymAnyMap, shadow: XaoShadowSet):
    if (expr is None):
        if (sym("__xa_nil_sym") in shadow):
            return None
        else:
            return sym("tlist")
    elif al_eq(expr, True):
        if (True in shadow):
            return None
        else:
            return sym("total")
    elif al_truthy(xao_int_lit_p(expr)):
        if al_truthy(xao_fixnum_fits(expr)):
            return sym("tfix")
        else:
            return sym("tint")
    elif symbolp(expr):
        return al_map_get_or(pmap, expr, None)
    elif (not (pairp(expr) and al_truthy(xao_proper_list_p(expr)) and symbolp(head(expr)))):
        return None
    else:
        op = head(expr)
        args = tail(expr)
        if (op in shadow):
            return None
        elif al_truthy(xao_fix_op_p(op)):
            if al_truthy(xao_list_len_eq(args, 2)):
                if (al_eq(xao_cert_infer_pred(nth(0, args), pmap, shadow), sym("tfix")) and
                    al_eq(xao_cert_infer_pred(nth(1, args), pmap, shadow), sym("tfix"))):
                    return sym("tfix")
                else:
                    return sym("fix")
            else:
                return None
        elif (al_eq(op, sym("+")) or al_eq(op, sym("-")) or al_eq(op, sym("*"))):
            if al_truthy(xao_list_len_eq(args, 2)):
                p0 = xao_cert_infer_pred(nth(0, args), pmap, shadow)
                p1 = xao_cert_infer_pred(nth(1, args), pmap, shadow)
                if (al_truthy(xao_pred_is_tint_p(p0)) and al_truthy(xao_pred_is_tint_p(p1))):
                    return sym("tint")
                elif (al_truthy(xao_pred_is_int_p(p0)) and al_truthy(xao_pred_is_int_p(p1))):
                    return sym("int")
                else:
                    return None
            else:
                return None
        elif al_eq(op, sym("list")):
            if al_truthy(xao_cert_all_total_p(args, pmap, shadow)):
                return sym("tlist")
            else:
                return sym("list")
        elif (al_eq(op, sym("cons")) and al_truthy(xao_list_len_eq(args, 2))):
            pa = xao_cert_infer_pred(nth(0, args), pmap, shadow)
            pd = xao_cert_infer_pred(nth(1, args), pmap, shadow)
            if (al_truthy(xao_pred_is_total_p(pa)) and al_eq(pd, sym("tlist"))):
                return sym("tlist")
            elif al_truthy(xao_pred_is_list_p(pd)):
                return sym("list")
            elif (al_truthy(xao_pred_is_total_p(pa)) and al_truthy(xao_pred_is_total_p(pd))):
                return sym("total")
            else:
                return None
        elif (al_eq(op, sym("reverse")) and al_truthy(xao_list_len_eq(args, 1))):
            if al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(nth(0, args), pmap, shadow))):
                return sym("tlist")
            else:
                return sym("list")
        elif (al_eq(op, sym("append")) and al_truthy(xao_list_len_eq(args, 2))):
            pa = xao_cert_infer_pred(nth(0, args), pmap, shadow)
            pb = xao_cert_infer_pred(nth(1, args), pmap, shadow)
            if (al_truthy(xao_pred_is_total_p(pa)) and al_eq(pb, sym("tlist"))):
                return sym("tlist")
            elif al_truthy(xao_pred_is_list_p(pb)):
                return sym("list")
            elif (al_truthy(xao_pred_is_total_p(pa)) and al_truthy(xao_pred_is_total_p(pb))):
                return sym("total")
            else:
                return None
        elif (al_eq(op, sym("if")) and al_truthy(xao_list_len_eq(args, 3))):
            return xao_pred_join(xao_cert_infer_pred(nth(1, args), pmap, shadow), xao_cert_infer_pred(nth(2, args), pmap, shadow), xao_pred_is_total_p(xao_cert_infer_pred(nth(0, args), pmap, shadow)))
        elif ((al_eq(op, sym("not")) or
                al_eq(op, sym("null")) or
                al_eq(op, sym("pairp")) or
                al_eq(op, sym("numberp"))) and
            al_truthy(xao_list_len_eq(args, 1))):
            if al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(nth(0, args), pmap, shadow))):
                return sym("total")
            else:
                return None
        elif ((al_eq(op, sym("and")) or al_eq(op, sym("or")) or al_eq(op, sym("equal"))) and
            al_truthy(xao_list_len_eq(args, 2))):
            if (al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(nth(0, args), pmap, shadow))) and
                al_truthy(xao_pred_is_total_p(xao_cert_infer_pred(nth(1, args), pmap, shadow)))):
                return sym("total")
            else:
                return None
        elif (al_truthy(xao_total_cmp_fix_op_p(op)) and al_truthy(xao_list_len_eq(args, 2))):
            if (al_eq(xao_cert_infer_pred(nth(0, args), pmap, shadow), sym("tfix")) and
                al_eq(xao_cert_infer_pred(nth(1, args), pmap, shadow), sym("tfix"))):
                return sym("total")
            else:
                return None
        elif (al_truthy(xao_total_cmp_int_op_p(op)) and al_truthy(xao_list_len_eq(args, 2))):
            if (al_truthy(xao_pred_is_tint_p(xao_cert_infer_pred(nth(0, args), pmap, shadow))) and
                al_truthy(xao_pred_is_tint_p(xao_cert_infer_pred(nth(1, args), pmap, shadow)))):
                return sym("total")
            else:
                return None
        else:
            return None

# Map an internal semantic predicate tag to its Lean 4 predicate name in AlienOptRules.
def xao_cert_pred_lean_name(pk):
    __xar_case_k = pk
    if al_equal(__xar_case_k, sym("tfix")):
        return "isTotalFixRes"
    elif al_equal(__xar_case_k, sym("fix")):
        return "isFixRes"
    elif al_equal(__xar_case_k, sym("tint")):
        return "isTotalIntRes"
    elif al_equal(__xar_case_k, sym("int")):
        return "isIntRes"
    elif al_equal(__xar_case_k, sym("tlist")):
        return "isTotalListRes"
    elif al_equal(__xar_case_k, sym("list")):
        return "isListRes"
    elif al_equal(__xar_case_k, sym("total")):
        return "isTotalRes"
    else:
        return None

# Emit Lean 4 AlienOptRules evaluation terms for a list of call arguments.
def xao_emit_cert_args(args: list[Any], vmap: XaoSymStrMap, ctr: int, acc: XaoStrList) -> tuple[XaoStrList, int]:
    if (args is None):
        return (reverse(acc), ctr)
    else:
        s, c1 = xao_emit_cert_expr(head(args), vmap, ctr)
        return xao_emit_cert_args(tail(args), vmap, c1, cons(s, acc))

# Emit nested evalCons / (.ok .nil) Lean 4 terms for a (list ...) expression.
def xao_emit_cert_list_elems(elems: list[Any], vmap: XaoSymStrMap, ctr: int) -> tuple[str, int]:
    if (elems is None):
        return ("(.ok .nil)", ctr)
    else:
        sh, c1 = xao_emit_cert_expr(head(elems), vmap, ctr)
        st, c2 = xao_emit_cert_list_elems(tail(elems), vmap, c1)
        return (("(evalCons " + sh + " " + st + ")"), c2)

# Emit nested evalLet Lean 4 terms for sequential let* bindings with fresh _lv_ binders.
def xao_emit_cert_letstar(binds: list[Any], body, vmap: XaoSymStrMap, ctr: int) -> tuple[str, int]:
    if (binds is None):
        return xao_emit_cert_expr(body, vmap, ctr)
    else:
        b = head(binds)
        vs = xao_bind_var_sym(b)
        lid = ("_lv_" + str(ctr))
        rs, c1 = xao_emit_cert_expr(head(tail(b)), vmap, al_wrap((ctr + 1)))
        bs, c2 = xao_emit_cert_letstar(tail(binds), body, map_put(vmap, vs, ("(.ok " + lid + ")")), c1)
        return (("(evalLet " + rs + " (fun " + lid + " => " + bs + "))"), c2)

# Emit nested evalLet Lean 4 terms for parallel let bindings evaluating all RHSes in the outer env.
def xao_emit_cert_let(binds: list[Any], body, eval_vmap: XaoSymStrMap, body_vmap: XaoSymStrMap, ctr: int) -> tuple[str, int]:
    if (binds is None):
        return xao_emit_cert_expr(body, body_vmap, ctr)
    else:
        b = head(binds)
        vs = xao_bind_var_sym(b)
        lid = ("_lv_" + str(ctr))
        rs, c1 = xao_emit_cert_expr(head(tail(b)), eval_vmap, al_wrap((ctr + 1)))
        bs, c2 = xao_emit_cert_let(tail(binds), body, eval_vmap, map_put(body_vmap, vs, ("(.ok " + lid + ")")), c1)
        return (("(evalLet " + rs + " (fun " + lid + " => " + bs + "))"), c2)

# Translate a certificateable Alien expression into its AlienOptRules Lean 4 evaluation term.
def xao_emit_cert_expr(expr, vmap: XaoSymStrMap, ctr: int) -> tuple[str, int]:
    if (expr is None):
        return ("(.ok .nil)", ctr)
    elif al_eq(expr, True):
        return ("(.ok .tVal)", ctr)
    elif al_truthy(xao_int_lit_p(expr)):
        if al_truthy(xao_fixnum_fits(expr)):
            return (("(.ok (ofFix " + xao_lean_int(expr) + "))"), ctr)
        else:
            return (("(.ok (ofInt " + xao_lean_int(expr) + "))"), ctr)
    elif symbolp(expr):
        return (vmap.get(expr), ctr)
    elif pairp(expr):
        hd = head(expr)
        args = tail(expr)
        if al_eq(hd, sym("let*")):
            return xao_emit_cert_letstar(head(args), head(tail(args)), vmap, ctr)
        elif al_eq(hd, sym("let")):
            return xao_emit_cert_let(head(args), head(tail(args)), vmap, vmap, ctr)
        elif al_eq(hd, sym("list")):
            return xao_emit_cert_list_elems(args, vmap, ctr)
        else:
            info = xao_cert_op_info(hd)
            astrs, c1 = xao_emit_cert_args(args, vmap, ctr, None)
            return (("(" + tail(info) + " " + xao_join(astrs, " ") + ")"), c1)
    else:
        return ("(.ok .nil)", ctr)

# Emit the Lean 4 tactic proving one root rewrite step (decide for const-fold, or apply law_*_sound).
def xao_emit_cert_root_step(srule: str, sdir: str, law_map: XaoLawMap) -> str:
    if al_eq(srule, sym("const-fold")):
        return "decide"
    else:
        law = law_map.get(srule)
        thm = ("law_" + xao_lean_law_ident(srule) + "_sound")
        reqs = (xao_law_bwd_reqs(law) if al_eq(sdir, sym("bwd")) else xao_law_fwd_reqs(law))
        pfx = ("symm; apply " if al_eq(sdir, sym("bwd")) else "apply ")
        if (reqs is None):
            return (pfx + thm)
        else:
            return (pfx + thm + " <;> opt_guard")

# Return the 0-based index of the first differing element between two lists, or -1 if identical.
def xao_find_diff_idx_loop[A](xs: list[A], ys: list[A], idx: int) -> int:
    if ((xs is None) or (ys is None)):
        return -1
    elif al_equal(head(xs), head(ys)):
        return xao_find_diff_idx_loop(tail(xs), tail(ys), al_wrap((idx + 1)))
    else:
        return idx

# Emit Lean 4 call arguments with a single argument slot replaced by a congruence hole variable.
def xao_emit_cert_args_with_hole(args, idx, cur, hole_str, vmap, ctr, acc):
    if (args is None):
        return (reverse(acc), ctr)
    elif al_num_eq(cur, idx):
        return xao_emit_cert_args_with_hole(tail(args), idx, al_wrap((cur + 1)), hole_str, vmap, ctr, cons(hole_str, acc))
    else:
        s, c1 = xao_emit_cert_expr(head(args), vmap, ctr)
        return xao_emit_cert_args_with_hole(tail(args), idx, al_wrap((cur + 1)), hole_str, vmap, c1, cons(s, acc))

# Emit nested evalCons Lean 4 terms with one list element replaced by a congruence hole variable.
def xao_emit_cert_list_with_hole(args, idx, cur, hole_str, vmap, ctr):
    if (args is None):
        return ("(.ok .nil)", ctr)
    elif al_num_eq(cur, idx):
        st, c1 = xao_emit_cert_list_with_hole(tail(args), idx, al_wrap((cur + 1)), hole_str, vmap, ctr)
        return (("(evalCons " + hole_str + " " + st + ")"), c1)
    else:
        sh, c1 = xao_emit_cert_expr(head(args), vmap, ctr)
        st, c2 = xao_emit_cert_list_with_hole(tail(args), idx, al_wrap((cur + 1)), hole_str, vmap, c1)
        return (("(evalCons " + sh + " " + st + ")"), c2)

# Emit the single-hole Lean 4 context lambda body for congrArg congruence lifting.
def xao_emit_cert_ctx_hole(op, args, idx, vmap, ctr):
    if al_eq(op, sym("list")):
        return xao_emit_cert_list_with_hole(args, idx, 0, "_xa_hole", vmap, ctr)
    else:
        info = xao_cert_op_info(op)
        astrs, c1 = xao_emit_cert_args_with_hole(args, idx, 0, "_xa_hole", vmap, ctr, None)
        return (("(" + tail(info) + " " + xao_join(astrs, " ") + ")"), c1)

# Emit a Lean 4 tactic proof for one equational rewrite step under `tctx`, wrapping single-arg nested edits in congrArg.
# local
def xao_emit_cert_one_step_ctx(sfrom, sto, srule, sdir, vmap, shadow, int_vars, law_map, tctx, ctr):
    vshadow = xao_shadow_add_syms(map_keys(vmap), shadow)
    if al_equal(sfrom, sto):
        return ("rfl", ctr)
    elif al_truthy(xao_verify_root_step_k_ctx(
        sfrom,
        sto,
        srule,
        sdir,
        law_map,
        None,
        vshadow,
        int_vars,
        sym("untyped"),
        tctx
    )):
        return (xao_emit_cert_root_step(srule, sdir, law_map), ctr)
    elif (not (pairp(sfrom) and pairp(sto) and symbolp(head(sfrom)) and al_eq(head(sfrom), head(sto)))):
        return ("rfl", ctr)
    else:
        op = head(sfrom)
        a1 = tail(sfrom)
        a2 = tail(sto)
        didx = xao_find_diff_idx_loop(a1, a2, 0)
        if (didx < 0):
            return ("rfl", ctr)
        else:
            ctx_s, c1 = xao_emit_cert_ctx_hole(op, a1, didx, vmap, ctr)
            sub_t, c2 = xao_emit_cert_one_step_ctx(nth(didx, a1), nth(didx, a2), srule, sdir, vmap, vshadow, int_vars, law_map, tctx, c1)
            return (("exact congrArg (fun _xa_hole => " + ctx_s + ") (by " + sub_t + ")"), c2)

# Accumulate Eq.trans prefixes in order under `tctx`, sharing one closing parenthesis per preceding step.
# local
def xao_emit_cert_step_chain_loop_ctx(steps, vmap, shadow, int_vars, law_map, tctx, ctr, prefix: XaoStrList, suffix: XaoStrList):
    st = head(steps)
    from_ = head(st)
    to = head(tail(st))
    rule = head(tail(tail(st)))
    dir = head(tail(tail(tail(st))))
    if (tail(steps) is None):
        last, c1 = xao_emit_cert_one_step_ctx(from_, to, rule, dir, vmap, shadow, int_vars, law_map, tctx, ctr)
        return ((last if (prefix is None) else bytes_concat(xao_rev_append(prefix, cons(last, suffix)))), c1)
    else:
        mid_s, c1 = xao_emit_cert_expr(to, vmap, ctr)
        proof, c2 = xao_emit_cert_one_step_ctx(from_, to, rule, dir, vmap, shadow, int_vars, law_map, tctx, c1)
        return xao_emit_cert_step_chain_loop_ctx(tail(steps), vmap, shadow, int_vars, law_map, tctx, c2, cons(") (by ", cons(proof, cons(") (by ", cons(mid_s, cons("exact Eq.trans (b := ", prefix))))), cons(")", suffix))

# Chain Lean rewrite steps in one pass under `tctx` without repeatedly copying the remaining proof string.
# local
def xao_emit_cert_step_chain_ctx(steps, vmap, shadow, int_vars, law_map, tctx, ctr):
    if (steps is None):
        return ("rfl", ctr)
    else:
        return xao_emit_cert_step_chain_loop_ctx(steps, vmap, shadow, int_vars, law_map, tctx, ctr, None, None)

# Replace the nth element of a list (used to step arguments one by one during app congruence proof emission).
def xao_replace_nth_loop[A](xs: list[A], idx: int, val: A, cur: int, acc: list[A]) -> list[A]:
    if (xs is None):
        return reverse(acc)
    else:
        return xao_replace_nth_loop(tail(xs), idx, val, al_wrap((cur + 1)), cons((val if al_num_eq(cur, idx) else head(xs)), acc))

# Emit sequential congrArg + Eq.trans proofs under `tctx` for optimized call arguments followed by outer e-graph steps.
# local
def xao_emit_cert_app_args_ctx(op, cur_args, arg_opts, arg_pcs, idx, vmap, pmap, shadow, int_vars, law_map, outer_steps, tctx, ctr):
    if (arg_pcs is None):
        if (outer_steps is None):
            return ("rfl", ctr)
        else:
            return xao_emit_cert_step_chain_ctx(outer_steps, vmap, shadow, int_vars, law_map, tctx, ctr)
    else:
        a_old = nth(idx, cur_args)
        a_new = head(arg_opts)
        apc = head(arg_pcs)
        if al_equal(a_old, a_new):
            return xao_emit_cert_app_args_ctx(op, cur_args, tail(arg_opts), tail(arg_pcs), al_wrap((idx + 1)), vmap, pmap, shadow, int_vars, law_map, outer_steps, tctx, ctr)
        else:
            next_args = xao_replace_nth_loop(cur_args, idx, a_new, 0, None)
            ctx_s, c1 = xao_emit_cert_ctx_hole(op, cur_args, idx, vmap, ctr)
            sub_t, c2 = xao_emit_cert_proof_ctx(a_old, a_new, apc, vmap, pmap, shadow, int_vars, law_map, tctx, c1)
            step_t = ("exact congrArg (fun _xa_hole => " + ctx_s + ") (by " + sub_t + ")")
            rest_t, c3 = xao_emit_cert_app_args_ctx(op, next_args, tail(arg_opts), tail(arg_pcs), al_wrap((idx + 1)), vmap, pmap, shadow, int_vars, law_map, outer_steps, tctx, c2)
            if al_equal(rest_t, "rfl"):
                return (step_t, c3)
            else:
                mid_s, c4 = xao_emit_cert_expr(cons(op, next_args), vmap, c3)
                return (("exact Eq.trans (b := " + mid_s + ") (by " + step_t + ") (by " + rest_t + ")"), c4)

# Unconditional AlienOptRules closure lemma for a partial fix (fx ops) or int (generic + - *) predicate, or nil.
def xao_cert_closure_lemma(pk, op):
    if al_eq(pk, sym("fix")):
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("fx+")):
            return "isFixRes_evalFxAdd"
        elif al_equal(__xar_case_k, sym("fx-")):
            return "isFixRes_evalFxSub"
        elif al_equal(__xar_case_k, sym("fx*")):
            return "isFixRes_evalFxMul"
        elif al_equal(__xar_case_k, sym("fxand")):
            return "isFixRes_evalFxAnd"
        elif al_equal(__xar_case_k, sym("fxor")):
            return "isFixRes_evalFxOr"
        elif al_equal(__xar_case_k, sym("fxxor")):
            return "isFixRes_evalFxXor"
        elif al_equal(__xar_case_k, sym("fxshl")):
            return "isFixRes_evalFxShl"
        elif al_equal(__xar_case_k, sym("fxshr")):
            return "isFixRes_evalFxShr"
        else:
            return None
    elif al_eq(pk, sym("int")):
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("+")):
            return "isIntRes_evalAdd"
        elif al_equal(__xar_case_k, sym("-")):
            return "isIntRes_evalSub"
        elif al_equal(__xar_case_k, sym("*")):
            return "isIntRes_evalMul"
        else:
            return None
    else:
        return None

# Tactic proving a let binding's predicate on its optimized RHS: a partial fix/int predicate of a binary fx or generic
# op uses its unconditional closure lemma directly (opt_guard's depth-first search can time out there).
def xao_cert_let_guard_tactic(pk, rn, shadow) -> str:
    lem = (
        xao_cert_closure_lemma(pk, head(rn))
        if (pairp(rn) and
            symbolp(head(rn)) and
            al_truthy(xao_list_len_eq(rn, 3)) and
            (not (head(rn) in shadow)))
        else None
    )
    if (lem is None):
        return "opt_guard"
    else:
        return ("exact " + lem + " _ _")

# Promote a binding RHS predicate to its total counterpart inside evalLet_congr_pred once evaluation succeeds.
def xao_cert_promote_let_pred(pk):
    __xar_case_k = pk
    if al_equal(__xar_case_k, sym("tfix")):
        return sym("tfix")
    elif al_equal(__xar_case_k, sym("fix")):
        return sym("tfix")
    elif al_equal(__xar_case_k, sym("tint")):
        return sym("tint")
    elif al_equal(__xar_case_k, sym("int")):
        return sym("tint")
    elif al_equal(__xar_case_k, sym("tlist")):
        return sym("tlist")
    elif al_equal(__xar_case_k, sym("list")):
        return sym("tlist")
    else:
        return sym("total")

# Emit nested evalLet_congr / evalLet_congr_pred Lean 4 proofs for a sequential let* expression under `tctx`.
# local
def xao_emit_cert_letstar_proof_ctx(bcerts, orig_body, opt_body, body_pc, vmap, pmap, shadow, int_vars, law_map, tctx, ctr):
    if (bcerts is None):
        return xao_emit_cert_proof_ctx(orig_body, opt_body, body_pc, vmap, pmap, shadow, int_vars, law_map, tctx, ctr)
    else:
        bc = head(bcerts)
        vs = al_at(bc, 0)
        ro = al_at(bc, 1)
        rn = al_at(bc, 2)
        rp = al_at(bc, 3)
        lid = ("_lv_" + str(ctr))
        hid = ("_hlv_" + str(ctr))
        rhs_t, c1 = xao_emit_cert_proof_ctx(ro, rn, rp, vmap, pmap, shadow, int_vars, law_map, tctx, al_wrap((ctr + 1)))
        pk = xao_cert_infer_pred(rn, pmap, shadow)
        pname = xao_cert_pred_lean_name(pk)
        vm1 = map_put(vmap, vs, ("(.ok " + lid + ")"))
        pm1 = map_put(pmap, vs, xao_cert_promote_let_pred(pk))
        sh1 = map_put(shadow, vs, True)
        blhs = al_vec_get_or(bc, 4, vs)
        iv1 = xao_bind_update_intvars_ctx([blhs, rn], shadow, int_vars, tctx)
        rest_t, c2 = xao_emit_cert_letstar_proof_ctx(tail(bcerts), orig_body, opt_body, body_pc, vm1, pm1, sh1, iv1, law_map, tctx, c1)
        if (not (pname is None)):
            return (("exact evalLet_congr_pred (P := " + pname + ") (by " + rhs_t + ") (by " + xao_cert_let_guard_tactic(pk, rn, shadow) + ") (fun " + lid + " " + hid + " => by " + rest_t + ")"), c2)
        else:
            return (("exact evalLet_congr (by " + rhs_t + ") (fun " + lid + " => by " + rest_t + ")"), c2)

# Emit nested evalLet_congr / evalLet_congr_pred Lean 4 proofs for a parallel let expression under `tctx`.
# local
def xao_emit_cert_let_proof_ctx(bcerts, orig_body, opt_body, body_pc, eval_vm, eval_pm, eval_sh, eval_iv, body_vm, body_pm, body_sh, body_iv, law_map, tctx, ctr):
    if (bcerts is None):
        return xao_emit_cert_proof_ctx(orig_body, opt_body, body_pc, body_vm, body_pm, body_sh, body_iv, law_map, tctx, ctr)
    else:
        bc = head(bcerts)
        vs = al_at(bc, 0)
        ro = al_at(bc, 1)
        rn = al_at(bc, 2)
        rp = al_at(bc, 3)
        lid = ("_lv_" + str(ctr))
        hid = ("_hlv_" + str(ctr))
        rhs_t, c1 = xao_emit_cert_proof_ctx(ro, rn, rp, eval_vm, eval_pm, eval_sh, eval_iv, law_map, tctx, al_wrap((ctr + 1)))
        pk = xao_cert_infer_pred(rn, eval_pm, eval_sh)
        pname = xao_cert_pred_lean_name(pk)
        bvm1 = map_put(body_vm, vs, ("(.ok " + lid + ")"))
        bpm1 = map_put(body_pm, vs, xao_cert_promote_let_pred(pk))
        bsh1 = map_put(body_sh, vs, True)
        blhs = al_vec_get_or(bc, 4, vs)
        biv1 = xao_bind_update_intvars_into_ctx([blhs, rn], eval_sh, eval_iv, body_iv, tctx)
        rest_t, c2 = xao_emit_cert_let_proof_ctx(tail(bcerts), orig_body, opt_body, body_pc, eval_vm, eval_pm, eval_sh, eval_iv, bvm1, bpm1, bsh1, biv1, law_map, tctx, c1)
        if (not (pname is None)):
            return (("exact evalLet_congr_pred (P := " + pname + ") (by " + rhs_t + ") (by " + xao_cert_let_guard_tactic(pk, rn, eval_sh) + ") (fun " + lid + " " + hid + " => by " + rest_t + ")"), c2)
        else:
            return (("exact evalLet_congr (by " + rhs_t + ") (fun " + lid + " => by " + rest_t + ")"), c2)

# Dispatch Lean 4 tactic proof generation over structured proof certificates under `tctx`.
# local
def xao_emit_cert_proof_ctx(orig, opt, pcert, vmap, pmap, shadow, int_vars, law_map, tctx, ctr):
    if (al_equal(orig, opt) or (pcert is None)):
        return ("rfl", ctr)
    else:
        tag = al_at(pcert, 0)
        if al_eq(tag, sym("steps")):
            return xao_emit_cert_step_chain_ctx(al_at(pcert, 1), vmap, shadow, int_vars, law_map, tctx, ctr)
        elif al_eq(tag, sym("let*")):
            return xao_emit_cert_letstar_proof_ctx(al_at(pcert, 1), nth(2, orig), nth(2, opt), al_at(pcert, 2), vmap, pmap, shadow, int_vars, law_map, tctx, ctr)
        elif al_eq(tag, sym("let")):
            return xao_emit_cert_let_proof_ctx(al_at(pcert, 1), nth(2, orig), nth(2, opt), al_at(pcert, 2), vmap, pmap, shadow, int_vars, vmap, pmap, shadow, int_vars, law_map, tctx, ctr)
        elif al_eq(tag, sym("app")):
            return xao_emit_cert_app_args_ctx(al_at(pcert, 1), al_at(pcert, 2), al_at(pcert, 3), al_at(pcert, 4), 0, vmap, pmap, shadow, int_vars, law_map, al_at(pcert, 5), tctx, ctr)
        else:
            return ("rfl", ctr)

# Build Lean 4 theorem parameter binders, value mappings, and initial semantic predicates for a defun (skipping valid `&rest`).
# Only an i64/fixnum parameter outside a BigInt-capable scope gets the `BitVec 61` fix61 binder; an exact `int`
# parameter is modelled as a mathematical `Int`, and a `num` parameter stays an opaque total `OptVal`.
def xao_build_param_cert_envs(params: list[Any], allow_big: bool, seen_lids: XaoStrSet, binders: XaoStrList, vmap: XaoSymStrMap, pmap: XaoSymAnyMap) -> tuple[bool, XaoStrList, XaoSymStrMap, XaoSymAnyMap]:
    if (params is None):
        return (True, reverse(binders), vmap, pmap)
    else:
        p = head(params)
        if al_truthy(xao_rest_kw_p(p)):
            if (pairp(tail(params)) and
                (tail(tail(params)) is None) and
                (not al_truthy(xao_rest_kw_p(head(tail(params)))))):
                return xao_build_param_cert_envs(tail(params), allow_big, seen_lids, binders, vmap, pmap)
            else:
                return (None, None, vmap, pmap)
        else:
            ps = xao_param_sym(p)
            pt = xao_param_type(p)
            if ((ps is None) or al_eq(ps, sym("__xa_nil_sym"))):
                return (None, None, vmap, pmap)
            else:
                lid = ("p_" + xao_lean_ident(ps))
                if ((lid in seen_lids) or (ps in vmap)):
                    return (None, None, vmap, pmap)
                else:
                    is_int = xao_int_type_p(pt)
                    is_fix = (al_bool((allow_big is None)) if al_truthy(xao_i64_type_p(pt)) else None)
                    bstr = (("(" + lid + " : BitVec 61)") if al_truthy(is_fix) else (("(" + lid + " : Int)") if al_truthy(is_int) else ("(" + lid + " : OptVal)")))
                    vexpr = (("(.ok (.fix " + lid + "))") if al_truthy(is_fix) else (("(.ok (ofInt " + lid + "))") if al_truthy(is_int) else ("(.ok " + lid + ")")))
                    pk = (sym("tfix") if al_truthy(is_fix) else (sym("tint") if al_truthy(is_int) else sym("total")))
                    return xao_build_param_cert_envs(tail(params), allow_big, map_put(seen_lids, lid, True), cons(bstr, binders), map_put(vmap, ps, vexpr), map_put(pmap, ps, pk))

# Disambiguate colliding Lean 4 theorem names by appending a numeric suffix.
def xao_pick_unique_thm_name_loop(base: str, idx: int, seen: XaoStrSet) -> str:
    cand = (base if al_num_eq(idx, 0) else (base + "_" + str(idx)))
    if (cand in seen):
        return xao_pick_unique_thm_name_loop(base, al_wrap((idx + 1)), seen)
    else:
        return cand

# Emit one Lean 4 equivalence theorem and `#print axioms` check inside a scratch arena under `tctx`.
# local
def xao_emit_defun_cert_body_ctx(tname: str, bstr: str, e_orig, e_opt, pc, vmap: XaoSymStrMap, pmap: XaoSymAnyMap, psh: XaoShadowSet, piv: XaoSymAnyMap, law_map: XaoLawMap, tctx) -> str:
    # with-arena
    s_orig, _c1 = xao_emit_cert_expr(e_orig, vmap, 0)
    s_opt, _c2 = xao_emit_cert_expr(e_opt, vmap, 0)
    s_proof, _c3 = xao_emit_cert_proof_ctx(e_orig, e_opt, pc, vmap, pmap, psh, piv, law_map, tctx, 0)
    return ("theorem " + tname + bstr + " :\n" + "    " + s_orig + " =\n" + "    " + s_opt + " := by\n" + "  " + s_proof + "\n" + "#print axioms " + tname + "\n\n")

# Emit one complete Lean 4 soundness theorem and #print axioms check for a rewritten defun.
def xao_emit_defun_cert(rec: list[Any], law_map: XaoLawMap, bmap: XaoSymSet, seen_thms: XaoStrSet) -> tuple[str, XaoStrSet]:
    fname = al_at(rec, 0)
    params = al_at(rec, 1)
    allow_big = al_at(rec, 2)
    orig_body = al_at(rec, 3)
    opt_body = al_at(rec, 4)
    body_certs = al_at(rec, 5)
    chg = al_at(rec, 6)
    ok = al_at(rec, 7)
    psh = al_at(rec, 8)
    piv = al_at(rec, 9)
    tctx = (al_at(rec, 10) if (al_len(rec) > 10) else None)
    if ((chg is None) or
        (ok is None) or
        (not al_truthy(xao_list_len_eq_fast(orig_body, 1))) or
        (not al_truthy(xao_list_len_eq_fast(opt_body, 1))) or
        (not al_truthy(xao_list_len_eq_fast(body_certs, 1)))):
        return ("", seen_thms)
    else:
        pok, binders, vmap, pmap = xao_build_param_cert_envs(params, allow_big, {}, None, {}, {})
        if (pok is None):
            return ("", seen_thms)
        else:
            e_orig = head(orig_body)
            e_opt = head(opt_body)
            pc = head(body_certs)
            if (al_equal(e_orig, e_opt) or
                (not al_truthy(xao_cert_pcert_ok_p_ctx(e_orig, e_opt, pc, vmap, psh, piv, law_map, bmap, tctx)))):
                return ("", seen_thms)
            else:
                base_thm = ("opt_" + xao_lean_ident(fname) + "_sound")
                tname = xao_pick_unique_thm_name_loop(base_thm, 0, seen_thms)
                bstr = ("" if (binders is None) else (" " + xao_join(binders, " ")))
                return (xao_emit_defun_cert_body_ctx(tname, bstr, e_orig, e_opt, pc, vmap, pmap, psh, piv, law_map, tctx), map_put(seen_thms, tname, True))

# Emit Lean 4 soundness theorems for all certified defun records in a program.
def xao_emit_defun_certs_loop(crecs: list[list[Any]], law_map: XaoLawMap, bmap: XaoSymSet, seen_thms: XaoStrSet, acc: XaoStrList) -> str:
    if (crecs is None):
        return bytes_concat(reverse(acc))
    else:
        txt, seen2 = xao_emit_defun_cert(head(crecs), law_map, bmap, seen_thms)
        return xao_emit_defun_certs_loop(tail(crecs), law_map, bmap, seen2, (acc if al_num_eq(al_len(txt), 0) else cons(txt, acc)))

# Format a list of strings as a Lean 4 list literal for the usedLaws / usedSteps manifest.
def xao_lean_str_list(xs: XaoStrList, acc: XaoStrList) -> str:
    if (xs is None):
        return ("[" + xao_join(reverse(acc), ", ") + "]")
    else:
        return xao_lean_str_list(tail(xs), cons(xao_lean_str(head(xs)), acc))

# Assemble the full AlienOptCert Lean 4 certificate file with manifest decide-theorems and per-defun proofs.
def xao_emit_lean_proof_text_core(crecs, laws):
    law_map = xao_build_law_map(laws)
    bmap = xao_builtin_law_names_map()
    used_laws, used_steps = xao_collect_crecs_rules(crecs, None, None)
    init_seen = map_put(map_put({}, "opt_cert_laws_certified", True), "opt_cert_steps_certified", True)
    thms_txt = xao_emit_defun_certs_loop(crecs, law_map, bmap, init_seen, None)
    return bytes_concat(
        [
            "-- Mechanically generated proof-carrying optimization certificate by alien-opt\n",
            "-- Kernel-checked in Lean 4 against AlienOptRules (complete proof, Init only).\n",
            "import alien_opt_rules\n",
            "open AlienOptRules\n\n",
            "set_option linter.unusedVariables false\n\n",
            "namespace AlienOptCert\n\n",
            "def usedLaws : List String :=\n",
            "  ",
            xao_lean_str_list(used_laws, None),
            "\n\n",
            "def usedSteps : List String :=\n",
            "  ",
            xao_lean_str_list(used_steps, None),
            "\n\n",
            "theorem opt_cert_laws_certified : allLawsCertified usedLaws = true := by\n",
            "  decide\n",
            "#print axioms opt_cert_laws_certified\n\n",
            "theorem opt_cert_steps_certified : allStepsCertified usedSteps = true := by\n",
            "  decide\n",
            "#print axioms opt_cert_steps_certified\n\n",
            thms_txt,
            "end AlienOptCert\n"
        ]
    )

# Generate the complete Lean 4 optimization certificate inside a temporary allocation arena.
def xao_emit_lean_proof_text(crecs, laws):
    return xao_emit_lean_proof_text_core(crecs, laws)

