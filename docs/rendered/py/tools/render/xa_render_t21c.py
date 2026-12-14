# [Alien pure view (python) | 59 fns, 0 structs | 0 effectful]
from __future__ import annotations
def _al_vec_append_max(a, b, max_len):
    if not isinstance(a, list) or not isinstance(b, list): raise TypeError("vec-append: expected vector")
    if len(a) + len(b) > max_len: raise IndexError("vector size limit exceeded")
    return [*a, *b]
def al_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)
def al_i64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)
def al_f64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)
def al_f32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)
def al_i32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)
def al_u8_vec_append(a, b): return _al_vec_append_max(a, b, 268435456)
def al_vec_push(v, x):
    if not isinstance(v, list): raise TypeError("vec-push: expected vector")
    if len(v) >= 33554432: raise IndexError("vector size limit exceeded")
    return [*v, x]
def al_i64_vec_push(v, x):
    if not isinstance(v, list): raise TypeError("vec-push: expected i64-vec")
    if type(x) is not int or x < -(1 << 63) or x > (1 << 63) - 1: raise ValueError("i64 out of range")
    if len(v) >= 33554432: raise IndexError("vector size limit exceeded")
    return [*v, x]
def al_f64_vec_push(v, x):
    if not isinstance(v, list): raise TypeError("vec-push: expected f64-vec")
    if type(x) not in (int, float): raise TypeError("f64-vec: expected number")
    if len(v) >= 33554432: raise IndexError("vector size limit exceeded")
    return [*v, float(x)]
def al_f32_vec_push(v, x):
    import math, struct
    if not isinstance(v, list): raise TypeError("vec-push: expected f32-vec")
    if type(x) not in (int, float): raise TypeError("f32-vec: expected number")
    fx = float(x)
    try: fx = struct.unpack("f", struct.pack("f", fx))[0]
    except OverflowError: fx = math.copysign(float("inf"), fx)
    if len(v) >= 134217724: raise IndexError("vector size limit exceeded")
    return [*v, fx]
def al_i32_vec_push(v, x):
    if not isinstance(v, list): raise TypeError("vec-push: expected i32-vec")
    if type(x) is not int or x < -2147483648 or x > 2147483647: raise ValueError("i32 out of range")
    if len(v) >= 134217724: raise IndexError("vector size limit exceeded")
    return [*v, x]
def al_u8_vec_push(v, x):
    if not isinstance(v, list): raise TypeError("vec-push: expected u8-vec")
    if type(x) is not int or x < 0 or x > 255: raise ValueError("u8 out of range")
    if len(v) >= 268435456: raise IndexError("vector size limit exceeded")
    return [*v, x]
def al_vec_sub(v, lo, hi):
    if not isinstance(v, list): raise TypeError("vec-sub: expected vector")
    if type(lo) is not int or type(hi) is not int: raise TypeError("vec-sub: expected integer bounds")
    if lo < 0 or hi < lo or hi > len(v): raise IndexError("Index out of bounds")
    return v[lo:hi]
def al_vec_take(v, k):
    if not isinstance(v, list): raise TypeError("vec-take: expected vector")
    if type(k) is not int: raise TypeError("vec-take: expected integer")
    return al_vec_sub(v, 0, k)
def al_vec_drop(v, k):
    if not isinstance(v, list): raise TypeError("vec-drop: expected vector")
    if type(k) is not int: raise TypeError("vec-drop: expected integer")
    return al_vec_sub(v, k, len(v))
def al_vec_tail(v):
    if not isinstance(v, list): raise TypeError("vec-tail: expected vector")
    return al_vec_sub(v, 1, len(v))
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Recognize an exact non-negative surface length integer literal in 0..1048576.
# local
def xar_t21_len_lit_p(x) -> bool:
    return (numberp(x) and (al_bool((not f64p(x))) and (al_bool((x >= 0)) and al_bool((x <= 1048576)))))

# Recognize a linear length arithmetic operator head (`+`, `-`, or `*`).
# local
def xar_t21_len_op_p(x) -> bool:
    return (
        (
            (
                (
                    lambda s:
                        (al_equal(s, "+") or (al_equal(s, "-") or al_equal(s, "*")))
                )(string_downcase(str(x)))
                if (not al_eq(x, True))
                else None
            )
            if (not (x is None))
            else None
        )
        if symbolp(x)
        else None
    )

# Syntactic shape check for a compound length slot (`(+ ...)`, `(- ...)`, or `(* ...)`), used during header pre-scan.
def xar_t21_len_shape_p(x) -> bool:
    return (
        (
            ((pairp(tail(x)) and pairp(tail(tail(x)))) if al_truthy(xar_t21_len_op_p(head(x))) else None)
            if al_truthy(xar_proper_list_p(x))
            else None
        )
        if pairp(x)
        else None
    )

# Collect every symbol inside a compound length expression into the length-parameter set `lens`.
def xar_t21_collect_len_vars(x, lens):
    return xar_t21_collect_len_vars_loop([x], lens, 64)

# Explicit-stack walk recording every variable symbol occurring inside a compound length slot into `lens`.
# local
def xar_t21_collect_len_vars_loop(stk, lens, fuel: int):
    if ((stk is None) or (fuel <= 0)):
        return lens
    else:
        cur = head(stk)
        rem = tail(stk)
        if (symbolp(cur) and (not (cur is None)) and (not al_eq(cur, True))):
            return xar_t21_collect_len_vars_loop(rem, map_put(lens, string_downcase(str(cur)), True), al_wrap((fuel - 1)))
        elif (pairp(cur) and al_truthy(xar_proper_list_p(cur)) and al_truthy(xar_t21_len_op_p(head(cur)))):
            return xar_t21_collect_len_vars_loop(xar_push_list_rev(tail(cur), rem), lens, al_wrap((fuel - 1)))
        else:
            return xar_t21_collect_len_vars_loop(rem, lens, al_wrap((fuel - 1)))

# Validate a list of operands of a `(+ ...)` compound length expression within depth/node budgets.
# local
def xar_t21_len_args_ok_p(xs, stbl, tpset, depth: int, budget: int) -> tuple[bool, int]:
    if (xs is None):
        return cons(True, budget)
    else:
        r = xar_t21_len_node_ok_p(head(xs), stbl, tpset, depth, budget)
        if (head(r) is None):
            return r
        else:
            return xar_t21_len_args_ok_p(tail(xs), stbl, tpset, depth, tail(r))

# Validate one length AST node against Section 4.1 grammar (`n`, `N`, `(+ ...)`, `(- l1 l2)`, `(* k l)` / `(* l k)`).
# local
def xar_t21_len_node_ok_p(x, stbl, tpset, depth: int, budget: int) -> tuple[bool, int]:
    b1 = al_wrap((budget - 1))
    if ((depth > 8) or (b1 < 0)):
        return cons(None, b1)
    elif al_truthy(xar_t21_len_lit_p(x)):
        return cons(True, b1)
    elif al_truthy(xar_t12_len_var_p(x, stbl, tpset)):
        return cons(True, b1)
    elif (pairp(x) and al_truthy(xar_proper_list_p(x)) and al_truthy(xar_t21_len_op_p(head(x)))):
        op = string_downcase(str(head(x)))
        args = tail(x)
        n = xar_proper_list_len(args)
        d1 = al_wrap((depth + 1))
        if (al_equal(op, "+") and (n >= 2) and (n <= 8)):
            return xar_t21_len_args_ok_p(args, stbl, tpset, d1, b1)
        elif (al_equal(op, "-") and al_num_eq(n, 2)):
            return xar_t21_len_args_ok_p(args, stbl, tpset, d1, b1)
        elif (al_equal(op, "*") and al_num_eq(n, 2)):
            a = head(args)
            b = head(tail(args))
            if al_truthy(xar_t21_len_lit_p(a)):
                return xar_t21_len_node_ok_p(b, stbl, tpset, d1, al_wrap((b1 - 1)))
            elif al_truthy(xar_t21_len_lit_p(b)):
                return xar_t21_len_node_ok_p(a, stbl, tpset, d1, al_wrap((b1 - 1)))
            else:
                return cons(None, b1)
        else:
            return cons(None, b1)
    else:
        return cons(None, b1)

# Return true when `x` is a compound linear length expression (`+`/`-`/`*`) valid under `stbl`/`tpset`.
def xar_t21_compound_len_p(x, stbl, tpset) -> bool:
    return (
        head(xar_t21_len_node_ok_p(x, stbl, tpset, 0, 32))
        if al_truthy(xar_t21_len_shape_p(x))
        else None
    )

# Print a compound length expression in lowercase canonical S-exp form (`(+ m n)`) for `xar-t12-len-ident`.
def xar_t21_len_raw_str(x) -> str:
    if al_truthy(xar_t21_len_lit_p(x)):
        return str(x)
    elif (symbolp(x) and (not (x is None)) and (not al_eq(x, True))):
        return string_downcase(str(x))
    elif (pairp(x) and al_truthy(xar_proper_list_p(x))):
        return ("(" + string_downcase(str(head(x))) + " " + string_join(xar_map_list(tail(x), xar_t21_len_raw_str), " ") + ")")
    else:
        return ""

# Check whether byte `b` is an ASCII identifier character inside a printed compound length string.
# local
def xar_t21_ident_byte_p(b: int) -> bool:
    return (
        (al_bool((b >= 97)) and al_bool((b <= 122))) or
        (
            (al_bool((b >= 65)) and al_bool((b <= 90))) or
            (
                (al_bool((b >= 48)) and al_bool((b <= 57))) or
                (al_bool(al_num_eq(b, 95)) or al_bool(al_num_eq(b, 45)))
            )
        )
    )

# Advance past one identifier token inside a printed compound length string.
# local
def xar_t21_scan_ident_end(s: str, i: int, n: int) -> int:
    if ((i < n) and al_truthy(xar_t21_ident_byte_p(al_at(s, i)))):
        return xar_t21_scan_ident_end(s, al_wrap((i + 1)), n)
    else:
        return i

# Pascal-case every variable identifier token inside a printed compound length string `(+ m n)` -> `(+ M N)`.
# local
def xar_t21_len_ident_loop(s: str, i: int, n: int, kw, acc: list[str]) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        b = al_at(s, i)
        if (((b >= 97) and (b <= 122)) or ((b >= 65) and (b <= 90)) or al_num_eq(b, 95)):
            j = xar_t21_scan_ident_end(s, i, n)
            tok = al_sub(s, i, j)
            return xar_t21_len_ident_loop(s, j, n, kw, cons(xar_pascal_ident(tok, kw), acc))
        else:
            return xar_t21_len_ident_loop(s, al_wrap((i + 1)), n, kw, cons(al_sub(s, i, al_wrap((i + 1))), acc))

# Format a symbolic or compound length string for target provenance comments, keeping compound structure intact.
def xar_t21_len_ident(s: str, kw) -> str:
    if ((al_len(s) > 0) and al_num_eq(al_at(s, 0), 40)):
        return xar_t21_len_ident_loop(s, 0, al_len(s), kw, None)
    elif al_num_eq(al_len(s), 0):
        return s
    else:
        return xar_pascal_ident(s, kw)

# Recognize the six Pillar C vector builtins and return their fixed arity, or -1 for any other head.
# local
def xar_t21_vecop_arity(hn: str) -> int:
    if (al_equal(hn, "vec-append") or
        al_equal(hn, "vec-push") or
        al_equal(hn, "vec-take") or
        al_equal(hn, "vec-drop")):
        return 2
    elif al_equal(hn, "vec-sub"):
        return 3
    elif al_equal(hn, "vec-tail"):
        return 1
    else:
        return -1

# Fast O(N) scan checking whether `forms` mentions any of the six Pillar C vector builtins outside quotes.
# local
def xar_t21_forms_has_vecop_p(stk) -> bool:
    if (stk is None):
        return None
    else:
        cur = head(stk)
        rem = tail(stk)
        if (symbolp(cur) and (not (cur is None)) and (not al_eq(cur, True))):
            if (xar_t21_vecop_arity(string_downcase(str(cur))) > 0):
                return True
            else:
                return xar_t21_forms_has_vecop_p(rem)
        elif pairp(cur):
            if (symbolp(head(cur)) and
                (not (head(cur) is None)) and
                (al_equal(string_downcase(str(head(cur))), "quote") or
                    al_equal(string_downcase(str(head(cur))), "quasiquote"))):
                return xar_t21_forms_has_vecop_p(rem)
            else:
                return xar_t21_forms_has_vecop_p(cons(head(cur), cons(tail(cur), rem)))
        else:
            return xar_t21_forms_has_vecop_p(rem)

# Qualify a lowercased declaration name with the enclosing module scope when inside a `(module ...)` body.
# local
def xar_t21_scope_key(scope: str, nm: str) -> str:
    if al_equal(scope, ""):
        return nm
    else:
        return (scope + "/" + nm)

# Look up an indexed key (`"alias/"`, `"ret/"`, `"def/"`) in current module scope first, then top level.
# local
def xar_t21_idx_get(idx, pfx: str, nm: str, scope: str):
    hit = (
        None
        if (al_equal(scope, "") or (bytes_find_byte(nm, 0, 47) >= 0))
        else idx.get((pfx + scope + "/" + nm))
    )
    if (not (hit is None)):
        return hit
    else:
        return idx.get((pfx + nm))

# Register struct field accessors (`<skey>-<field> -> fty`) in `idx` for family inference on field reads.
# local
def xar_t21_index_struct_fields(fields, skey: str, idx):
    if (not pairp(fields)):
        return idx
    else:
        fsym, has_ty, ty = xar_split_typed_item(head(fields))
        fl = string_downcase(str(fsym))
        i1 = (map_put(idx, ("ret/" + skey + "-" + fl), ty) if al_truthy(has_ty) else idx)
        return xar_t21_index_struct_fields(tail(fields), skey, i1)

# Index top-level and module declarations (`type` aliases, `def` return types & shadow defs, `struct` fields, `trait` methods).
# local
def xar_t21_build_idx(forms, scope: str, idx):
    if (not pairp(forms)):
        return idx
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)) and (not (head(f) is None)))):
            return xar_t21_build_idx(rem, scope, idx)
        else:
            hn = string_downcase(str(head(f)))
            flen = xar_proper_list_len(f)
            if (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
                return xar_t21_build_idx(rem, scope, xar_t21_build_idx(tail(tail(f)), string_downcase(str(head(tail(f)))), idx))
            elif (al_equal(hn, "type") and al_num_eq(flen, 3)):
                _ts, traw, _tps = xar_split_type_hdr(head(tail(f)))
                return xar_t21_build_idx(rem, scope, map_put(idx, ("alias/" + xar_t21_scope_key(scope, string_downcase(traw))), nth(2, f)))
            elif ((flen >= 3) and
                (al_equal(hn, "def") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "defun-local")) and
                al_truthy(xar_fn_hdr_p(head(tail(f))))):
                _fs, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
                has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, _bd = xar_split_defun_parts_ev(tail(tail(tail(f))), None)
                fk = xar_t21_scope_key(scope, string_downcase(fraw))
                i1 = map_put(idx, ("def/" + fk), True)
                i2 = (map_put(i1, ("ret/" + fk), raw_ret) if al_truthy(has_ret) else i1)
                return xar_t21_build_idx(rem, scope, i2)
            elif ((al_equal(hn, "struct") or al_equal(hn, "defstruct")) and
                (flen >= 2) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                _ss, sraw, _tps = xar_split_type_hdr(head(tail(f)))
                sk = xar_t21_scope_key(scope, string_downcase(sraw))
                return xar_t21_build_idx(rem, scope, xar_t21_index_struct_fields(tail(tail(f)), sk, idx))
            elif al_truthy(xar_impl_form_p(f)):
                return xar_t21_build_idx(rem, scope, xar_t21_build_idx(xar_impl_members(f), scope, idx))
            else:
                return xar_t21_build_idx(rem, scope, idx)

# Strip a leading `!` or `&` qualifier sigil from a lowercased type name.
# local
def xar_t21_strip_sigil(s: str) -> str:
    if ((al_len(s) > 1) and (al_num_eq(al_at(s, 0), 33) or al_num_eq(al_at(s, 0), 38))):
        return al_sub(s, 1, al_len(s))
    else:
        return s

# Map a bare lowercased type head (after stripping `!`/`&`) to one of the six vector family names, or nil.
# local
def xar_t21_head_to_family(nm: str):
    if (al_equal(nm, "vec") or al_equal(nm, "vector")):
        return "vec"
    elif (al_equal(nm, "i64-vec") or
        al_equal(nm, "f64-vec") or
        al_equal(nm, "f32-vec") or
        al_equal(nm, "i32-vec") or
        al_equal(nm, "u8-vec")):
        return nm
    else:
        return None

# Resolve a raw Alien type expression (following aliases and unwrapping refinements) to one of the six vector families, or nil.
# local
def xar_t21_type_family(ty, idx, scope: str, depth: int):
    if ((ty is None) or (depth >= 8)):
        return None
    elif (symbolp(ty) and (not al_eq(ty, True))):
        low = xar_t21_strip_sigil(string_downcase(str(ty)))
        fam = xar_t21_head_to_family(low)
        if (not (fam is None)):
            return fam
        else:
            al = xar_t21_idx_get(idx, "alias/", low, scope)
            if (not (al is None)):
                return xar_t21_type_family(al, idx, scope, al_wrap((depth + 1)))
            else:
                return None
    elif (pairp(ty) and symbolp(head(ty)) and (not (head(ty) is None))):
        low = xar_t21_strip_sigil(string_downcase(str(head(ty))))
        fam = xar_t21_head_to_family(low)
        if (not (fam is None)):
            return fam
        else:
            al = xar_t21_idx_get(idx, "alias/", low, scope)
            if (not (al is None)):
                return xar_t21_type_family(al, idx, scope, al_wrap((depth + 1)))
            elif (pairp(tail(ty)) and
                pairp(tail(tail(ty))) and
                symbolp(head(tail(ty))) and
                pairp(head(tail(tail(ty))))):
                return xar_t21_type_family(head(ty), idx, scope, al_wrap((depth + 1)))
            else:
                return None
    else:
        return None

# Human-readable label for a non-vector or unknown operand type in fail-closed diagnostics.
# local
def xar_t21_nonvec_label(ty, idx, scope: str, depth: int) -> str:
    if ((ty is None) or (depth >= 8)):
        return "unknown"
    elif (symbolp(ty) and (not al_eq(ty, True))):
        low = string_downcase(str(ty))
        if (al_equal(low, "any") or al_equal(low, "val")):
            return "unknown"
        else:
            al = xar_t21_idx_get(idx, "alias/", xar_t21_strip_sigil(low), scope)
            if (not (al is None)):
                return xar_t21_nonvec_label(al, idx, scope, al_wrap((depth + 1)))
            else:
                return low
    elif (pairp(ty) and symbolp(head(ty)) and (not (head(ty) is None))):
        return string_downcase(str(head(ty)))
    else:
        return "unknown"

# Infer the vector family produced by a built-in vector constructor or vector-preserving builtin head, or nil.
# local
def xar_t21_builtin_ret_ty(hn: str):
    if (al_equal(hn, "vec") or
        al_equal(hn, "__xa_vec_lit") or
        al_equal(hn, "vec-make") or
        al_equal(hn, "vec-set") or
        al_equal(hn, "list->vec") or
        al_equal(hn, "list-to-vec")):
        return sym("vec")
    elif (al_equal(hn, "i64-vec-make") or
        al_equal(hn, "i64-vec-from-list") or
        al_equal(hn, "i64-vec-set")):
        return sym("i64-vec")
    elif (al_equal(hn, "f64-vec-make") or
        al_equal(hn, "f64-vec-from-list") or
        al_equal(hn, "f64-vec-set") or
        al_equal(hn, "f64-vec-add") or
        al_equal(hn, "f64-vec-mul") or
        al_equal(hn, "f64-vec-scale") or
        al_equal(hn, "f64-vec-axpy")):
        return sym("f64-vec")
    elif (al_equal(hn, "f32-vec-make") or
        al_equal(hn, "f32-vec-from-list") or
        al_equal(hn, "f32-vec-set") or
        al_equal(hn, "f32-vec-add") or
        al_equal(hn, "f32-vec-scale")):
        return sym("f32-vec")
    elif (al_equal(hn, "i32-vec-make") or
        al_equal(hn, "i32-vec-from-list") or
        al_equal(hn, "i32-vec-set") or
        al_equal(hn, "i32-vec-add")):
        return sym("i32-vec")
    elif (al_equal(hn, "u8-vec-make") or al_equal(hn, "u8-vec-from-list") or al_equal(hn, "u8-vec-set")):
        return sym("u8-vec")
    else:
        return None

# Bind a list of `bind`/`mv-let` variables (possibly typed) into `vmap`.
# local
def xar_t21_bind_vars(vs, vmap):
    if (not pairp(vs)):
        return vmap
    else:
        sym_2, ht, ty = xar_split_let_lhs(head(vs))
        return xar_t21_bind_vars(tail(vs), map_put(vmap, string_downcase(str(sym_2)), (ty if al_truthy(ht) else None)))

# Clear pattern-bound symbols from `vmap` (setting them to nil so they shadow outer names cleanly).
# local
def xar_t21_shadow_pat(pat, vmap):
    if (symbolp(pat) and (not (pat is None)) and (not al_eq(pat, True))):
        s = string_downcase(str(pat))
        if (al_equal(s, "_") or al_equal(s, "else") or al_num_eq(al_at(s, 0), 58)):
            return vmap
        else:
            return map_put(vmap, s, None)
    elif pairp(pat):
        if (symbolp(head(pat)) and
            (not (head(pat) is None)) and
            al_equal(string_downcase(str(head(pat))), "quote")):
            return vmap
        else:
            return xar_t21_shadow_pat_list(tail(pat), vmap)
    else:
        return vmap

# Shadow every pattern variable across a sub-pattern list.
# local
def xar_t21_shadow_pat_list(ps, vmap):
    if (not pairp(ps)):
        return vmap
    else:
        return xar_t21_shadow_pat_list(tail(ps), xar_t21_shadow_pat(head(ps), vmap))

# Walk a list of expressions under `vmap`, returning `(values new-exprs inferred-types)`.
# local
def xar_t21_walk_exprs(xs, vmap, idx, scope: str, lang: str, acc_e, acc_t):
    if (not pairp(xs)):
        return (reverse(acc_e), reverse(acc_t))
    else:
        e, ty = xar_t21_walk_expr(head(xs), vmap, idx, scope, lang)
        return xar_t21_walk_exprs(tail(xs), vmap, idx, scope, lang, cons(e, acc_e), cons(ty, acc_t))

# Walk `let` / `let*` / `par-let` bindings, propagating declared or inferred RHS types into `inner`.
# local
def xar_t21_walk_let(bs, outer, inner, star: bool, idx, scope: str, lang: str, acc):
    if (not pairp(bs)):
        return (reverse(acc), inner)
    else:
        b = head(bs)
        if (not (pairp(b) and pairp(tail(b)))):
            return xar_t21_walk_let(tail(bs), outer, inner, star, idx, scope, lang, cons(b, acc))
        else:
            sym_2, ht, dty = xar_split_let_lhs(head(b))
            e, ity = xar_t21_walk_expr(head(tail(b)), (inner if al_truthy(star) else outer), idx, scope, lang)
            ty = (dty if al_truthy(ht) else ity)
            return xar_t21_walk_let(tail(bs), outer, map_put(inner, string_downcase(str(sym_2)), ty), star, idx, scope, lang, cons(cons(head(b), cons(e, tail(tail(b)))), acc))

# Walk `cond`, `case`, or `match` clauses, respecting pattern binder shadowing in `match`.
# local
def xar_t21_walk_clauses(cls, mode: str, vmap, idx, scope: str, lang: str, acc):
    if (not pairp(cls)):
        return reverse(acc)
    else:
        c = head(cls)
        if (not pairp(c)):
            return xar_t21_walk_clauses(tail(cls), mode, vmap, idx, scope, lang, cons(c, acc))
        else:
            vm1 = (xar_t21_shadow_pat(head(c), vmap) if al_equal(mode, "match") else vmap)
            hd, _ht = (
    xar_t21_walk_expr(head(c), vmap, idx, scope, lang)
    if al_equal(mode, "cond")
    else (head(c), None)
)
            bs, _ts = xar_t21_walk_exprs(tail(c), vm1, idx, scope, lang, None, None)
            return xar_t21_walk_clauses(tail(cls), mode, vmap, idx, scope, lang, cons(cons(hd, bs), acc))

# Unwrap a nullable `(? T)` type when passing through `__xar_t18_nonnil`.
# local
def xar_t21_unwrap_opt(ty):
    if (pairp(ty) and
        symbolp(head(ty)) and
        al_equal(string_downcase(str(head(ty))), "?") and
        pairp(tail(ty))):
        return head(tail(ty))
    else:
        return ty

# Lower an unshadowed Pillar C vector builtin call into `(__xar_t21_vecop op fam args...)`, failing closed when unknown or mismatched.
# local
def xar_t21_lower_vecop(hn: str, es, ts, idx, scope: str, lang: str):
    want = xar_t21_vecop_arity(hn)
    got = xar_proper_list_len(es)
    if (not al_num_eq(got, want)):
        raise RuntimeError(("render: " + hn + " arity mismatch is not supported in " + lang))
    else:
        t0 = (head(ts) if pairp(ts) else None)
        fam0 = xar_t21_type_family(t0, idx, scope, 0)
        if (fam0 is None):
            raise RuntimeError(("render: " + hn + " on " + xar_t21_nonvec_label(t0, idx, scope, 0) + " is not supported in " + lang))
        elif al_equal(hn, "vec-append"):
            t1 = head(tail(ts))
            fam1 = xar_t21_type_family(t1, idx, scope, 0)
            if (fam1 is None):
                raise RuntimeError(("render: vec-append on " + xar_t21_nonvec_label(t1, idx, scope, 0) + " is not supported in " + lang))
            elif (not al_equal(fam0, fam1)):
                raise RuntimeError(("render: vec-append on " + fam0 + " and " + fam1 + " is not supported in " + lang))
            else:
                return (cons(sym("__xar_t21_vecop"), cons(hn, cons(fam0, es))), t0)
        else:
            return (cons(sym("__xar_t21_vecop"), cons(hn, cons(fam0, es))), t0)

# Walk one expression for Pillar C vector builtins, preserving all metadata slots of T15/T18/T18B markers.
# local
def xar_t21_walk_expr(x, vmap, idx, scope: str, lang: str):
    if (x is None):
        return (None, None)
    elif al_eq(x, True):
        return (True, sym("bool"))
    elif numberp(x):
        return (x, (sym("f64") if f64p(x) else sym("i64")))
    elif stringp(x):
        return (x, sym("str"))
    elif symbolp(x):
        return (x, vmap.get(string_downcase(str(x))))
    elif (not (pairp(x) and al_truthy(xar_proper_list_p(x)) and symbolp(head(x)) and (not (head(x) is None)))):
        if pairp(x):
            es, _ts = xar_t21_walk_exprs(x, vmap, idx, scope, lang, None, None)
            return (es, None)
        else:
            return (x, None)
    else:
        hd = head(x)
        hn = string_downcase(str(head(x)))
        if (al_equal(hn, "quote") or al_equal(hn, "quasiquote")):
            return (x, None)
        elif (al_equal(hn, "->>") and
            (not ("->>" in vmap)) and
            al_truthy(xar_t21_forms_has_vecop_p([tail(x)]))):
            return xar_t21_walk_expr(xar_desugar_thread(tail(x), None), vmap, idx, scope, lang)
        elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and pairp(tail(x))):
            bs, vm2 = xar_t21_walk_let(head(tail(x)), vmap, vmap, al_equal(hn, "let*"), idx, scope, lang, None)
            es, ts = xar_t21_walk_exprs(tail(tail(x)), vm2, idx, scope, lang, None, None)
            return (cons(hd, cons(bs, es)), (None if (ts is None) else head(reverse(ts))))
        elif ((al_equal(hn, "bind") or al_equal(hn, "mv-let")) and pairp(tail(x)) and pairp(tail(tail(x)))):
            rhs, _rt = xar_t21_walk_expr(nth(2, x), vmap, idx, scope, lang)
            vm2 = xar_t21_bind_vars(head(tail(x)), vmap)
            es, ts = xar_t21_walk_exprs(tail(tail(tail(x))), vm2, idx, scope, lang, None, None)
            return (cons(hd, cons(head(tail(x)), cons(rhs, es))), (None if (ts is None) else head(reverse(ts))))
        elif (al_equal(hn, "lambda") and pairp(tail(x))):
            vm2 = xar_t18b_bind_params(head(tail(x)), vmap)
            es, _ts = xar_t21_walk_exprs(tail(tail(x)), vm2, idx, scope, lang, None, None)
            return (cons(hd, cons(head(tail(x)), es)), None)
        elif (al_equal(hn, "if") and (xar_proper_list_len(x) >= 3)):
            es, ts = xar_t21_walk_exprs(tail(x), vmap, idx, scope, lang, None, None)
            ft = (xar_t21_type_family(head(tail(ts)), idx, scope, 0) if pairp(tail(ts)) else None)
            fe = (xar_t21_type_family(nth(2, ts), idx, scope, 0) if pairp(tail(tail(ts))) else None)
            rt = (head(tail(ts)) if ((not (ft is None)) and al_equal(ft, fe)) else None)
            return (cons(hd, es), rt)
        elif (al_equal(hn, "progn") or al_equal(hn, "with-arena")):
            es, ts = xar_t21_walk_exprs(tail(x), vmap, idx, scope, lang, None, None)
            return (cons(hd, es), (None if (ts is None) else head(reverse(ts))))
        elif al_equal(hn, "cond"):
            return (cons(hd, xar_t21_walk_clauses(tail(x), "cond", vmap, idx, scope, lang, None)), None)
        elif ((al_equal(hn, "case") or al_equal(hn, "match")) and pairp(tail(x))):
            sc, _st = xar_t21_walk_expr(head(tail(x)), vmap, idx, scope, lang)
            return (cons(hd, cons(sc, xar_t21_walk_clauses(tail(tail(x)), hn, vmap, idx, scope, lang, None))), None)
        elif (al_equal(hn, "__xar_t18_nonnil") and pairp(tail(x))):
            e2, t2 = xar_t21_walk_expr(head(tail(x)), vmap, idx, scope, lang)
            return ([hd, e2], xar_t21_unwrap_opt(t2))
        elif (al_equal(hn, "__xar_t18_as") and pairp(tail(x)) and pairp(tail(tail(x)))):
            e2, _t2 = xar_t21_walk_expr(nth(2, x), vmap, idx, scope, lang)
            return ([hd, head(tail(x)), e2], head(tail(x)))
        elif (al_equal(hn, "__xar_t18b_dyn_pack") or
            al_equal(hn, "__xar_t18b_dyn_call") or
            al_equal(hn, "__xar_t15_call") or
            al_equal(hn, "__xar_t15_generic") or
            al_equal(hn, "__xar_t18_kind") or
            al_equal(hn, "__xar_t18_nominal")):
            if pairp(tail(x)):
                es, _ts = xar_t21_walk_exprs(tail(tail(x)), vmap, idx, scope, lang, None, None)
                return (cons(hd, cons(head(tail(x)), es)), None)
            else:
                return (x, None)
        elif (al_equal(hn, "__xar_t18_field") and al_num_eq(xar_proper_list_len(x), 4)):
            e2, _t2 = xar_t21_walk_expr(nth(2, x), vmap, idx, scope, lang)
            return ([hd, head(tail(x)), e2, nth(3, x)], None)
        else:
            es, ts = xar_t21_walk_exprs(tail(x), vmap, idx, scope, lang, None, None)
            is_vecop = (
                al_bool((xar_t21_vecop_arity(hn) > 0)) and
                (al_bool((not (hn in vmap))) and al_bool((xar_t21_idx_get(idx, "def/", hn, scope) is None)))
            )
            if al_truthy(is_vecop):
                return xar_t21_lower_vecop(hn, es, ts, idx, scope, lang)
            else:
                bty = (None if (hn in vmap) else xar_t21_builtin_ret_ty(hn))
                return (cons(hd, es), (bty if (not (bty is None)) else (None if (hn in vmap) else xar_t21_idx_get(idx, "ret/", hn, scope))))

# Split a `def` tail past optional `-> ret`, `!caps`, and `requires`/`ensures`/`decreases` clauses into `(values pre body)`.
# local
def xar_t21_split_def_prefix(rest, acc):
    if (not pairp(rest)):
        return (reverse(acc), None)
    elif (symbolp(head(rest)) and
        al_eq(head(rest), sym("->")) and
        pairp(tail(rest)) and
        pairp(tail(tail(rest)))):
        return xar_t21_split_def_prefix(tail(tail(rest)), cons(head(tail(rest)), cons(head(rest), acc)))
    elif (pairp(tail(rest)) and
        ((symbolp(head(rest)) and
                (not (head(rest) is None)) and
                (al_len(str(head(rest))) > 1) and
                al_num_eq(al_at(str(head(rest)), 0), 33)) or
            (pairp(head(rest)) and
                symbolp(head(head(rest))) and
                (not (head(head(rest)) is None)) and
                (al_len(str(head(head(rest)))) > 1) and
                al_num_eq(al_at(str(head(head(rest))), 0), 33)))):
        return xar_t21_split_def_prefix(tail(rest), cons(head(rest), acc))
    elif (pairp(tail(rest)) and
        pairp(head(rest)) and
        symbolp(head(head(rest))) and
        (not (head(head(rest)) is None)) and
        al_truthy((
            lambda ch:
                (al_equal(ch, "requires") or (al_equal(ch, "ensures") or al_equal(ch, "decreases")))
        )(string_downcase(str(head(head(rest))))))):
        return xar_t21_split_def_prefix(tail(rest), cons(head(rest), acc))
    else:
        return (reverse(acc), rest)

# Walk a `def`/`def-`/`defun`/`defun-local` body under its declared parameter types.
# local
def xar_t21_walk_def(f, idx, scope: str, lang: str):
    params = nth(2, f)
    vmap = xar_t18b_bind_params(params, {})
    rest = tail(tail(tail(f)))
    pre, body = xar_t21_split_def_prefix(rest, None)
    b2, _ts = xar_t21_walk_exprs(body, vmap, idx, scope, lang, None, None)
    return cons(head(f), cons(head(tail(f)), cons(params, xar_append_fast(pre, b2))))

# Walk top-level and inline-module forms for Pillar C vector builtins.
# local
def xar_t21_walk_forms(forms, idx, scope: str, lang: str, acc):
    if (not pairp(forms)):
        return reverse(acc)
    else:
        f = head(forms)
        rem = tail(forms)
        if (not (pairp(f) and symbolp(head(f)) and (not (head(f) is None)))):
            e2, _t = xar_t21_walk_expr(f, {}, idx, scope, lang)
            return xar_t21_walk_forms(rem, idx, scope, lang, cons(e2, acc))
        else:
            hn = string_downcase(str(head(f)))
            flen = xar_proper_list_len(f)
            if (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
                body2 = xar_t21_walk_forms(tail(tail(f)), idx, string_downcase(str(head(tail(f)))), lang, None)
                return xar_t21_walk_forms(rem, idx, scope, lang, cons(cons(head(f), cons(head(tail(f)), body2)), acc))
            elif ((flen >= 3) and
                (al_equal(hn, "def") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "defun-local")) and
                al_truthy(xar_fn_hdr_p(head(tail(f))))):
                return xar_t21_walk_forms(rem, idx, scope, lang, cons(xar_t21_walk_def(f, idx, scope, lang), acc))
            elif al_truthy(xar_impl_form_p(f)):
                mems = xar_impl_members(f)
                mems2 = xar_t21_walk_forms(mems, idx, scope, lang, None)
                nf = (
                    cons(head(f), cons(head(tail(f)), mems2))
                    if al_eq(tail(tail(f)), mems)
                    else cons(head(f), cons(head(tail(f)), cons(nth(2, f), mems2)))
                )
                return xar_t21_walk_forms(rem, idx, scope, lang, cons(nf, acc))
            elif (al_equal(hn, "struct") or
                al_equal(hn, "defstruct") or
                al_equal(hn, "data") or
                al_equal(hn, "type") or
                al_equal(hn, "trait") or
                al_equal(hn, "import") or
                al_equal(hn, "export") or
                al_equal(hn, "defmacro")):
                return xar_t21_walk_forms(rem, idx, scope, lang, cons(f, acc))
            else:
                e2, _t = xar_t21_walk_expr(f, {}, idx, scope, lang)
                return xar_t21_walk_forms(rem, idx, scope, lang, cons(e2, acc))

# Entry point called by `xar-t11-prepare`: lower Pillar C vector builtins with six-family checking and fail-closed diagnostics.
def xar_t21_prepare_vecops(forms, lang: str):
    if (not al_truthy(xar_t21_forms_has_vecop_p([forms]))):
        return forms
    else:
        idx = xar_t21_build_idx(forms, "", {})
        return xar_t21_walk_forms(forms, idx, "", lang, None)

# Map `(op, fam)` to the checked Python or Erlang helper function name.
# local
def xar_t21_snake_helper(op: str, fam: str, is_erl: bool) -> str:
    if al_equal(op, "vec-append"):
        if al_truthy(is_erl):
            if al_equal(fam, "u8-vec"):
                return "al_vec_append_u8"
            elif (al_equal(fam, "i32-vec") or al_equal(fam, "f32-vec")):
                return "al_vec_append32"
            else:
                return "al_vec_append"
        elif al_equal(fam, "i64-vec"):
            return "al_i64_vec_append"
        elif al_equal(fam, "f64-vec"):
            return "al_f64_vec_append"
        elif al_equal(fam, "f32-vec"):
            return "al_f32_vec_append"
        elif al_equal(fam, "i32-vec"):
            return "al_i32_vec_append"
        elif al_equal(fam, "u8-vec"):
            return "al_u8_vec_append"
        else:
            return "al_vec_append"
    elif al_equal(op, "vec-push"):
        if al_equal(fam, "i64-vec"):
            return "al_i64_vec_push"
        elif al_equal(fam, "f64-vec"):
            return "al_f64_vec_push"
        elif al_equal(fam, "f32-vec"):
            return "al_f32_vec_push"
        elif al_equal(fam, "i32-vec"):
            return "al_i32_vec_push"
        elif al_equal(fam, "u8-vec"):
            return "al_u8_vec_push"
        else:
            return "al_vec_push"
    elif al_equal(op, "vec-sub"):
        return "al_vec_sub"
    elif al_equal(op, "vec-take"):
        return "al_vec_take"
    elif al_equal(op, "vec-drop"):
        return "al_vec_drop"
    else:
        return "al_vec_tail"

# Map `(op, fam)` to the checked Rust helper function name.
# local
def xar_t21_rust_helper(op: str, fam: str) -> str:
    if al_equal(op, "vec-append"):
        if al_equal(fam, "u8-vec"):
            return "al_vec_append_u8"
        elif (al_equal(fam, "i32-vec") or al_equal(fam, "f32-vec")):
            return "al_vec_append_32"
        else:
            return "al_vec_append"
    elif al_equal(op, "vec-push"):
        if al_equal(fam, "i32-vec"):
            return "al_vec_push_i32"
        elif al_equal(fam, "u8-vec"):
            return "al_vec_push_u8"
        elif al_equal(fam, "f32-vec"):
            return "al_vec_push_f32"
        else:
            return "al_vec_push"
    elif al_equal(op, "vec-sub"):
        return "al_vec_sub"
    elif al_equal(op, "vec-take"):
        return "al_vec_take"
    elif al_equal(op, "vec-drop"):
        return "al_vec_drop"
    else:
        return "al_vec_tail"

# Map `(op, fam)` to the checked camelCase helper name for JS/TS, Go, Swift, or Kotlin.
# local
def xar_t21_camel_helper(op: str, fam: str, lang: str) -> str:
    if al_equal(op, "vec-append"):
        return "alVecAppend"
    elif al_equal(op, "vec-push"):
        if ((al_equal(lang, "js") or al_equal(lang, "ts")) and al_equal(fam, "i64-vec")):
            return "alVecPushI64"
        elif ((al_equal(lang, "go") or al_equal(lang, "swift")) and al_equal(fam, "i32-vec")):
            return "alVecPushI32"
        elif ((al_equal(lang, "go") or al_equal(lang, "swift")) and al_equal(fam, "u8-vec")):
            return "alVecPushU8"
        elif ((al_equal(lang, "go") or al_equal(lang, "swift")) and al_equal(fam, "f32-vec")):
            return "alVecPushF32"
        else:
            return "alVecPush"
    elif al_equal(op, "vec-sub"):
        return "alVecSub"
    elif al_equal(op, "vec-take"):
        return "alVecTake"
    elif al_equal(op, "vec-drop"):
        return "alVecDrop"
    else:
        return "alVecTail"

# Render `(__xar_t21_vecop op fam args...)` for Python, JavaScript, TypeScript, and Rust.
def xar_t21_render_pjtr(args, env, stbl, lang: str) -> str:
    op = head(args)
    fam = head(tail(args))
    vals = xar_render_expr_list(tail(tail(args)), env, stbl, lang, None)
    if al_equal(lang, "py"):
        return (xar_t21_snake_helper(op, fam, None) + "(" + string_join(vals, ", ") + ")")
    elif (al_equal(lang, "js") or al_equal(lang, "ts")):
        return (xar_t21_camel_helper(op, fam, lang) + "(" + string_join(vals, ", ") + ")")
    else:
        fn = xar_t21_rust_helper(op, fam)
        raws = tail(tail(args))
        a0 = (
            head(vals)
            if al_truthy(xar_t21_rust_is_bor_var_p(head(raws), stbl))
            else ("&(" + head(vals) + ")")
        )
        if al_equal(op, "vec-append"):
            a1 = (
                head(tail(vals))
                if al_truthy(xar_t21_rust_is_bor_var_p(head(tail(raws)), stbl))
                else ("&(" + head(tail(vals)) + ")")
            )
            return (fn + "(" + a0 + ", " + a1 + ")")
        elif al_equal(op, "vec-tail"):
            return (fn + "(" + a0 + ")")
        else:
            return (fn + "(" + a0 + ", " + string_join(tail(vals), ", ") + ")")

# Render `(__xar_t21_vecop op fam args...)` for Go.
def xar_t21_render_go(args, env, stbl) -> str:
    op = head(args)
    fam = head(tail(args))
    vals = xar_go_render_expr_list(tail(tail(args)), env, stbl, None)
    return (xar_t21_camel_helper(op, fam, "go") + "(" + string_join(vals, ", ") + ")")

# Render `(__xar_t21_vecop op fam args...)` for C++20.
def xar_t21_render_cpp(args, env, stbl) -> str:
    op = head(args)
    vals = xar_cpp_render_expr_list(tail(tail(args)), env, stbl, None)
    fn = ("al_vec_append" if al_equal(op, "vec-append") else ("al_vec_push" if al_equal(op, "vec-push") else ("al_vec_sub" if al_equal(op, "vec-sub") else ("al_vec_take" if al_equal(op, "vec-take") else ("al_vec_drop" if al_equal(op, "vec-drop") else "al_vec_tail")))))
    return (fn + "(" + string_join(vals, ", ") + ")")

# Render `(__xar_t21_vecop op fam args...)` for Erlang, returning `(values code used)`.
def xar_t21_render_erl(args, env, stbl):
    op = head(args)
    fam = head(tail(args))
    vals, u1 = xar_erl_expr_list(tail(tail(args)), env, stbl, None)
    return ((xar_t21_snake_helper(op, fam, True) + "(" + string_join(vals, ", ") + ")"), u1)

# Render `(__xar_t21_vecop op fam args...)` for Swift.
def xar_t21_render_swift(args, env, stbl) -> str:
    op = head(args)
    fam = head(tail(args))
    vals = xar_sw_render_expr_list(tail(tail(args)), env, stbl, None)
    return (xar_t21_camel_helper(op, fam, "swift") + "(" + string_join(vals, ", ") + ")")

# Render `(__xar_t21_vecop op fam args...)` for Kotlin.
def xar_t21_render_kotlin(args, env, stbl) -> str:
    op = head(args)
    fam = head(tail(args))
    vals = xar_kt_render_expr_list(tail(tail(args)), env, stbl, None)
    return (xar_t21_camel_helper(op, fam, "kotlin") + "(" + string_join(vals, ", ") + ")")

# Test whether `body` calls helper `name(` so preludes emit only referenced helpers.
# local
def xar_t21_uses_p(body: str, name: str) -> bool:
    return xar_str_contains_p(body, (name + "("))

# Emit checked Python prelude helpers for all six vector families used in `body`.
# local
def xar_t21_py_prelude(body: str) -> str:
    u_app = xar_t21_uses_p(body, "al_vec_append")
    u_ai64 = xar_t21_uses_p(body, "al_i64_vec_append")
    u_af64 = xar_t21_uses_p(body, "al_f64_vec_append")
    u_af32 = xar_t21_uses_p(body, "al_f32_vec_append")
    u_ai32 = xar_t21_uses_p(body, "al_i32_vec_append")
    u_au8 = xar_t21_uses_p(body, "al_u8_vec_append")
    u_p = xar_t21_uses_p(body, "al_vec_push")
    u_pi64 = xar_t21_uses_p(body, "al_i64_vec_push")
    u_pf64 = xar_t21_uses_p(body, "al_f64_vec_push")
    u_pf32 = xar_t21_uses_p(body, "al_f32_vec_push")
    u_pi32 = xar_t21_uses_p(body, "al_i32_vec_push")
    u_pu8 = xar_t21_uses_p(body, "al_u8_vec_push")
    u_tk = xar_t21_uses_p(body, "al_vec_take")
    u_dr = xar_t21_uses_p(body, "al_vec_drop")
    u_tl = xar_t21_uses_p(body, "al_vec_tail")
    u_sub = al_or(
        xar_t21_uses_p(body, "al_vec_sub"),
        lambda: (u_tk if al_truthy(u_tk) else (u_dr if al_truthy(u_dr) else u_tl))
    )
    u_any_app = (
        u_app
        if al_truthy(u_app)
        else (
            u_ai64
            if al_truthy(u_ai64)
            else (
                u_af64
                if al_truthy(u_af64)
                else (u_af32 if al_truthy(u_af32) else (u_ai32 if al_truthy(u_ai32) else u_au8))
            )
        )
    )
    return ((
        ("def _al_vec_append_max(a, b, max_len):\n" + "    if not isinstance(a, list) or not isinstance(b, list): raise TypeError(\"vec-append: expected vector\")\n" + "    if len(a) + len(b) > max_len: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*a, *b]\n")
        if al_truthy(u_any_app)
        else ""
    ) + (
        "def al_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n"
        if al_truthy(u_app)
        else ""
    ) + (
        "def al_i64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n"
        if al_truthy(u_ai64)
        else ""
    ) + (
        "def al_f64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n"
        if al_truthy(u_af64)
        else ""
    ) + (
        "def al_f32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)\n"
        if al_truthy(u_af32)
        else ""
    ) + (
        "def al_i32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)\n"
        if al_truthy(u_ai32)
        else ""
    ) + (
        "def al_u8_vec_append(a, b): return _al_vec_append_max(a, b, 268435456)\n"
        if al_truthy(u_au8)
        else ""
    ) + (
        ("def al_vec_push(v, x):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-push: expected vector\")\n" + "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*v, x]\n")
        if al_truthy(u_p)
        else ""
    ) + (
        ("def al_i64_vec_push(v, x):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-push: expected i64-vec\")\n" + "    if type(x) is not int or x < -(1 << 63) or x > (1 << 63) - 1: raise ValueError(\"i64 out of range\")\n" + "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*v, x]\n")
        if al_truthy(u_pi64)
        else ""
    ) + (
        ("def al_f64_vec_push(v, x):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-push: expected f64-vec\")\n" + "    if type(x) not in (int, float): raise TypeError(\"f64-vec: expected number\")\n" + "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*v, float(x)]\n")
        if al_truthy(u_pf64)
        else ""
    ) + (
        ("def al_f32_vec_push(v, x):\n" + "    import math, struct\n" + "    if not isinstance(v, list): raise TypeError(\"vec-push: expected f32-vec\")\n" + "    if type(x) not in (int, float): raise TypeError(\"f32-vec: expected number\")\n" + "    fx = float(x)\n" + "    try: fx = struct.unpack(\"f\", struct.pack(\"f\", fx))[0]\n" + "    except OverflowError: fx = math.copysign(float(\"inf\"), fx)\n" + "    if len(v) >= 134217724: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*v, fx]\n")
        if al_truthy(u_pf32)
        else ""
    ) + (
        ("def al_i32_vec_push(v, x):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-push: expected i32-vec\")\n" + "    if type(x) is not int or x < -2147483648 or x > 2147483647: raise ValueError(\"i32 out of range\")\n" + "    if len(v) >= 134217724: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*v, x]\n")
        if al_truthy(u_pi32)
        else ""
    ) + (
        ("def al_u8_vec_push(v, x):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-push: expected u8-vec\")\n" + "    if type(x) is not int or x < 0 or x > 255: raise ValueError(\"u8 out of range\")\n" + "    if len(v) >= 268435456: raise IndexError(\"vector size limit exceeded\")\n" + "    return [*v, x]\n")
        if al_truthy(u_pu8)
        else ""
    ) + (
        ("def al_vec_sub(v, lo, hi):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-sub: expected vector\")\n" + "    if type(lo) is not int or type(hi) is not int: raise TypeError(\"vec-sub: expected integer bounds\")\n" + "    if lo < 0 or hi < lo or hi > len(v): raise IndexError(\"Index out of bounds\")\n" + "    return v[lo:hi]\n")
        if al_truthy(u_sub)
        else ""
    ) + (
        ("def al_vec_take(v, k):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-take: expected vector\")\n" + "    if type(k) is not int: raise TypeError(\"vec-take: expected integer\")\n" + "    return al_vec_sub(v, 0, k)\n")
        if al_truthy(u_tk)
        else ""
    ) + (
        ("def al_vec_drop(v, k):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-drop: expected vector\")\n" + "    if type(k) is not int: raise TypeError(\"vec-drop: expected integer\")\n" + "    return al_vec_sub(v, k, len(v))\n")
        if al_truthy(u_dr)
        else ""
    ) + (
        ("def al_vec_tail(v):\n" + "    if not isinstance(v, list): raise TypeError(\"vec-tail: expected vector\")\n" + "    return al_vec_sub(v, 1, len(v))\n")
        if al_truthy(u_tl)
        else ""
    ))

# Emit checked family-preserving JavaScript or TypeScript prelude helpers for `alVecAppend` / `alVecPush*` / `alVecSub*`.
# local
def xar_t21_jsts_prelude(body: str, ts: bool) -> str:
    u_app = xar_t21_uses_p(body, "alVecAppend")
    u_p = xar_t21_uses_p(body, "alVecPush")
    u_pi64 = xar_t21_uses_p(body, "alVecPushI64")
    u_tk = xar_t21_uses_p(body, "alVecTake")
    u_dr = xar_t21_uses_p(body, "alVecDrop")
    u_tl = xar_t21_uses_p(body, "alVecTail")
    u_sub = al_or(
        xar_t21_uses_p(body, "alVecSub"),
        lambda: (u_tk if al_truthy(u_tk) else (u_dr if al_truthy(u_dr) else u_tl))
    )
    u_max = (u_app if al_truthy(u_app) else (u_p if al_truthy(u_p) else u_sub))
    a = (": any" if al_truthy(ts) else "")
    r = (": any" if al_truthy(ts) else "")
    return ((
        ("function _alVecMax(v" + a + ")" + (": number" if al_truthy(ts) else "") + " {\n" + "  if (Array.isArray(v) || v instanceof Float64Array) return 33554432;\n" + "  if (v instanceof Float32Array || v instanceof Int32Array) return 134217724;\n" + "  if (v instanceof Uint8Array) return 268435456;\n" + "  return -1;\n" + "}\n")
        if al_truthy(u_max)
        else ""
    ) + (
        ((
            ("function alVecAppend(a: Readonly<Float64Array>, b: Readonly<Float64Array>): Float64Array;\n" + "function alVecAppend(a: Readonly<Float32Array>, b: Readonly<Float32Array>): Float32Array;\n" + "function alVecAppend(a: Readonly<Int32Array>, b: Readonly<Int32Array>): Int32Array;\n" + "function alVecAppend(a: Readonly<Uint8Array>, b: Readonly<Uint8Array>): Uint8Array;\n" + "function alVecAppend<T>(a: readonly T[], b: readonly T[]): T[];\n")
            if al_truthy(ts)
            else ""
        ) + "function alVecAppend(a" + a + ", b" + a + ")" + r + " {\n" + "  const maxLen = _alVecMax(a);\n" + "  if (maxLen < 0) throw new TypeError(\"vec-append: expected vector\");\n" + "  if (_alVecMax(b) < 0 || a.constructor !== b.constructor) throw new TypeError(\"vec-append: vector family mismatch\");\n" + "  if (a.length + b.length > maxLen) throw new RangeError(\"vector size limit exceeded\");\n" + "  if (Array.isArray(a)) return [...a, ...b];\n" + "  const out = new a.constructor(a.length + b.length);\n" + "  out.set(a, 0); out.set(b, a.length); return out;\n" + "}\n")
        if al_truthy(u_app)
        else ""
    ) + (
        ((
            ("function alVecPush(v: Readonly<Float64Array>, x: number | bigint): Float64Array;\n" + "function alVecPush(v: Readonly<Float32Array>, x: number | bigint): Float32Array;\n" + "function alVecPush(v: Readonly<Int32Array>, x: bigint): Int32Array;\n" + "function alVecPush(v: Readonly<Uint8Array>, x: bigint): Uint8Array;\n" + "function alVecPush<T>(v: readonly T[], x: T): T[];\n")
            if al_truthy(ts)
            else ""
        ) + "function alVecPush(v" + a + ", x" + a + ")" + r + " {\n" + "  const maxLen = _alVecMax(v);\n" + "  if (maxLen < 0) throw new TypeError(\"vec-push: expected vector\");\n" + "  if (Array.isArray(v)) {\n" + "    if (v.length >= maxLen) throw new RangeError(\"vector size limit exceeded\");\n" + "    return [...v, x];\n" + "  }\n" + "  let elem" + (": number" if al_truthy(ts) else "") + ";\n" + "  if (v instanceof Float64Array) {\n" + "    if (typeof x !== \"number\" && typeof x !== \"bigint\") throw new TypeError(\"f64-vec: expected number\");\n" + "    elem = Number(x);\n" + "  } else if (v instanceof Float32Array) {\n" + "    if (typeof x !== \"number\" && typeof x !== \"bigint\") throw new TypeError(\"f32-vec: expected number\");\n" + "    elem = Math.fround(Number(x));\n" + "  } else if (v instanceof Int32Array) {\n" + "    if (typeof x !== \"bigint\" || x < -2147483648n || x > 2147483647n) throw new RangeError(\"i32 out of range\");\n" + "    elem = Number(x);\n" + "  } else {\n" + "    if (typeof x !== \"bigint\" || x < 0n || x > 255n) throw new RangeError(\"u8 out of range\");\n" + "    elem = Number(x);\n" + "  }\n" + "  if (v.length >= maxLen) throw new RangeError(\"vector size limit exceeded\");\n" + "  const out = new v.constructor(v.length + 1);\n" + "  out.set(v, 0); out[v.length] = elem; return out;\n" + "}\n")
        if al_truthy(u_p)
        else ""
    ) + (
        ("function alVecPushI64(v" + (": readonly bigint[]" if al_truthy(ts) else "") + ", x" + (": bigint" if al_truthy(ts) else "") + ")" + (": bigint[]" if al_truthy(ts) else "") + " {\n" + "  if (!Array.isArray(v)) throw new TypeError(\"vec-push: expected i64-vec\");\n" + "  if (typeof x !== \"bigint\" || x < -9223372036854775808n || x > 9223372036854775807n) throw new RangeError(\"i64 out of range\");\n" + "  if (v.length >= 33554432) throw new RangeError(\"vector size limit exceeded\");\n" + "  return [...v, x];\n" + "}\n")
        if al_truthy(u_pi64)
        else ""
    ) + (
        ((
            ("function alVecSub(v: Readonly<Float64Array>, lo: bigint, hi: bigint): Float64Array;\n" + "function alVecSub(v: Readonly<Float32Array>, lo: bigint, hi: bigint): Float32Array;\n" + "function alVecSub(v: Readonly<Int32Array>, lo: bigint, hi: bigint): Int32Array;\n" + "function alVecSub(v: Readonly<Uint8Array>, lo: bigint, hi: bigint): Uint8Array;\n" + "function alVecSub<T>(v: readonly T[], lo: bigint, hi: bigint): T[];\n")
            if al_truthy(ts)
            else ""
        ) + "function alVecSub(v" + a + ", lo" + a + ", hi" + a + ")" + r + " {\n" + "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-sub: expected vector\");\n" + "  if (typeof lo !== \"bigint\" || typeof hi !== \"bigint\") throw new TypeError(\"index must be an integer\");\n" + "  const i = Number(lo), j = Number(hi);\n" + "  if (i < 0 || j < i || j > v.length) throw new RangeError(\"Index out of bounds\");\n" + "  return Array.isArray(v) ? v.slice(i, j) : new v.constructor(v.subarray(i, j));\n" + "}\n")
        if al_truthy(u_sub)
        else ""
    ) + (
        ((
            ("function alVecTake(v: Readonly<Float64Array>, k: bigint): Float64Array;\n" + "function alVecTake(v: Readonly<Float32Array>, k: bigint): Float32Array;\n" + "function alVecTake(v: Readonly<Int32Array>, k: bigint): Int32Array;\n" + "function alVecTake(v: Readonly<Uint8Array>, k: bigint): Uint8Array;\n" + "function alVecTake<T>(v: readonly T[], k: bigint): T[];\n")
            if al_truthy(ts)
            else ""
        ) + "function alVecTake(v" + a + ", k" + a + ")" + r + " { return alVecSub(v, 0n, k); }\n")
        if al_truthy(u_tk)
        else ""
    ) + (
        ((
            ("function alVecDrop(v: Readonly<Float64Array>, k: bigint): Float64Array;\n" + "function alVecDrop(v: Readonly<Float32Array>, k: bigint): Float32Array;\n" + "function alVecDrop(v: Readonly<Int32Array>, k: bigint): Int32Array;\n" + "function alVecDrop(v: Readonly<Uint8Array>, k: bigint): Uint8Array;\n" + "function alVecDrop<T>(v: readonly T[], k: bigint): T[];\n")
            if al_truthy(ts)
            else ""
        ) + "function alVecDrop(v" + a + ", k" + a + ")" + r + " {\n" + "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-drop: expected vector\");\n" + "  return alVecSub(v, k, BigInt(v.length));\n" + "}\n")
        if al_truthy(u_dr)
        else ""
    ) + (
        ((
            ("function alVecTail(v: Readonly<Float64Array>): Float64Array;\n" + "function alVecTail(v: Readonly<Float32Array>): Float32Array;\n" + "function alVecTail(v: Readonly<Int32Array>): Int32Array;\n" + "function alVecTail(v: Readonly<Uint8Array>): Uint8Array;\n" + "function alVecTail<T>(v: readonly T[]): T[];\n")
            if al_truthy(ts)
            else ""
        ) + "function alVecTail(v" + a + ")" + r + " {\n" + "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-tail: expected vector\");\n" + "  return alVecSub(v, 1n, BigInt(v.length));\n" + "}\n")
        if al_truthy(u_tl)
        else ""
    ))

# Emit checked family-preserving Rust prelude helpers for `al_vec_*` used in `body`.
# local
def xar_t21_rust_prelude(body: str) -> str:
    u_a = xar_t21_uses_p(body, "al_vec_append")
    u_a32 = xar_t21_uses_p(body, "al_vec_append_32")
    u_au8 = xar_t21_uses_p(body, "al_vec_append_u8")
    u_p = xar_t21_uses_p(body, "al_vec_push")
    u_pi32 = xar_t21_uses_p(body, "al_vec_push_i32")
    u_pu8 = xar_t21_uses_p(body, "al_vec_push_u8")
    u_pf32 = xar_t21_uses_p(body, "al_vec_push_f32")
    u_tk = xar_t21_uses_p(body, "al_vec_take")
    u_dr = xar_t21_uses_p(body, "al_vec_drop")
    u_tl = xar_t21_uses_p(body, "al_vec_tail")
    u_sub = al_or(
        xar_t21_uses_p(body, "al_vec_sub"),
        lambda: (u_tk if al_truthy(u_tk) else (u_dr if al_truthy(u_dr) else u_tl))
    )
    return ((
        "fn _al_vec_append_max<T: Clone>(a: &[T], b: &[T], max_len: usize) -> Vec<T> { if a.len().checked_add(b.len()).map_or(true, |n| n > max_len) { panic!(\"vector size limit exceeded\"); } [a, b].concat() }\n"
        if (al_truthy(u_a) or al_truthy(u_a32) or al_truthy(u_au8))
        else ""
    ) + (
        "fn al_vec_append<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 33554432) }\n"
        if al_truthy(u_a)
        else ""
    ) + (
        "fn al_vec_append_32<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 134217724) }\n"
        if al_truthy(u_a32)
        else ""
    ) + (
        "fn al_vec_append_u8(a: &[u8], b: &[u8]) -> Vec<u8> { _al_vec_append_max(a, b, 268435456) }\n"
        if al_truthy(u_au8)
        else ""
    ) + (
        "fn al_vec_push<T: Clone>(v: &[T], x: T) -> Vec<T> { if v.len() >= 33554432 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(x); out }\n"
        if al_truthy(u_p)
        else ""
    ) + (
        "fn al_vec_push_i32(v: &[i32], x: i64) -> Vec<i32> { let e = i32::try_from(x).expect(\"i32 out of range\"); if v.len() >= 134217724 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(e); out }\n"
        if al_truthy(u_pi32)
        else ""
    ) + (
        "fn al_vec_push_u8(v: &[u8], x: i64) -> Vec<u8> { let e = u8::try_from(x).expect(\"u8 out of range\"); if v.len() >= 268435456 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(e); out }\n"
        if al_truthy(u_pu8)
        else ""
    ) + (
        "fn al_vec_push_f32(v: &[f32], x: f64) -> Vec<f32> { if v.len() >= 134217724 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(x as f32); out }\n"
        if al_truthy(u_pf32)
        else ""
    ) + (
        "fn al_vec_sub<T: Clone>(v: &[T], lo: i64, hi: i64) -> Vec<T> { if lo < 0 || hi < lo || (hi as usize) > v.len() { panic!(\"Index out of bounds\"); } v[lo as usize..hi as usize].to_vec() }\n"
        if al_truthy(u_sub)
        else ""
    ) + (
        "fn al_vec_take<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, 0, k) }\n"
        if al_truthy(u_tk)
        else ""
    ) + (
        "fn al_vec_drop<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, k, v.len() as i64) }\n"
        if al_truthy(u_dr)
        else ""
    ) + (
        "fn al_vec_tail<T: Clone>(v: &[T]) -> Vec<T> { al_vec_sub(v, 1, v.len() as i64) }\n"
        if al_truthy(u_tl)
        else ""
    ))

# Dispatch Pillar C prelude emission for Python, JavaScript, TypeScript, and Rust.
def xar_t21_pjtr_prelude(body: str, lang: str) -> str:
    if al_equal(lang, "py"):
        return xar_t21_py_prelude(body)
    elif al_equal(lang, "js"):
        return xar_t21_jsts_prelude(body, None)
    elif al_equal(lang, "ts"):
        return xar_t21_jsts_prelude(body, True)
    else:
        return xar_t21_rust_prelude(body)

# Emit checked family-preserving Go prelude helpers for `alVecAppend`, `alVecPush*`, and `alVecSub*`.
def xar_t21_go_prelude(body: str) -> str:
    u_app = xar_t21_uses_p(body, "alVecAppend")
    u_p = xar_t21_uses_p(body, "alVecPush")
    u_pi32 = xar_t21_uses_p(body, "alVecPushI32")
    u_pu8 = xar_t21_uses_p(body, "alVecPushU8")
    u_pf32 = xar_t21_uses_p(body, "alVecPushF32")
    u_tk = xar_t21_uses_p(body, "alVecTake")
    u_dr = xar_t21_uses_p(body, "alVecDrop")
    u_tl = xar_t21_uses_p(body, "alVecTail")
    u_sub = al_or(
        xar_t21_uses_p(body, "alVecSub"),
        lambda: (u_tk if al_truthy(u_tk) else (u_dr if al_truthy(u_dr) else u_tl))
    )
    return ((
        ("func alVecMaxLen[T any](v []T) int {\n" + "\tswitch any(v).(type) {\n" + "\tcase []uint8:\n\t\treturn 268435456\n" + "\tcase []int32, []float32:\n\t\treturn 134217724\n" + "\tdefault:\n\t\treturn 33554432\n" + "\t}\n}\n" + "func alVecAppend[T any](a, b []T) []T {\n" + "\tif len(a)+len(b) > alVecMaxLen(a) {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" + "\tout := make([]T, len(a)+len(b))\n" + "\tcopy(out, a)\n\tcopy(out[len(a):], b)\n\treturn out\n}\n")
        if al_truthy(u_app)
        else ""
    ) + (
        ("func alVecPush[T any](v []T, x T) []T {\n" + "\tif len(v) >= 33554432 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" + "\tout := make([]T, len(v)+1)\n" + "\tcopy(out, v)\n\tout[len(v)] = x\n\treturn out\n}\n")
        if al_truthy(u_p)
        else ""
    ) + (
        ("func alVecPushI32(v []int32, x int64) []int32 {\n" + "\tif x < -2147483648 || x > 2147483647 {\n\t\tpanic(\"i32 out of range\")\n\t}\n" + "\tif len(v) >= 134217724 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" + "\tout := make([]int32, len(v)+1)\n" + "\tcopy(out, v)\n\tout[len(v)] = int32(x)\n\treturn out\n}\n")
        if al_truthy(u_pi32)
        else ""
    ) + (
        ("func alVecPushU8(v []uint8, x int64) []uint8 {\n" + "\tif x < 0 || x > 255 {\n\t\tpanic(\"u8 out of range\")\n\t}\n" + "\tif len(v) >= 268435456 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" + "\tout := make([]uint8, len(v)+1)\n" + "\tcopy(out, v)\n\tout[len(v)] = uint8(x)\n\treturn out\n}\n")
        if al_truthy(u_pu8)
        else ""
    ) + (
        ("func alVecPushF32(v []float32, x float64) []float32 {\n" + "\tif len(v) >= 134217724 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n" + "\tout := make([]float32, len(v)+1)\n" + "\tcopy(out, v)\n\tout[len(v)] = float32(x)\n\treturn out\n}\n")
        if al_truthy(u_pf32)
        else ""
    ) + (
        ("func alVecSub[T any](v []T, lo, hi int64) []T {\n" + "\tif lo < 0 || hi < lo || hi > int64(len(v)) {\n\t\tpanic(\"Index out of bounds\")\n\t}\n" + "\tout := make([]T, hi-lo)\n" + "\tcopy(out, v[lo:hi])\n\treturn out\n}\n")
        if al_truthy(u_sub)
        else ""
    ) + (
        "func alVecTake[T any](v []T, k int64) []T { return alVecSub(v, 0, k) }\n"
        if al_truthy(u_tk)
        else ""
    ) + (
        "func alVecDrop[T any](v []T, k int64) []T { return alVecSub(v, k, int64(len(v))) }\n"
        if al_truthy(u_dr)
        else ""
    ) + (
        "func alVecTail[T any](v []T) []T { return alVecSub(v, 1, int64(len(v))) }\n"
        if al_truthy(u_tl)
        else ""
    ))

# Checked C++20 `al_vec_push` definition validating six-family lane conversions, types, and max sizes.
def xar_t21_cpp_vec_push_def() -> str:
    return ("template <typename C, typename V> inline C al_vec_push(C c, const V& v) {\n" + "  using DC = std::decay_t<C>;\n" + "  if constexpr (requires { typename DC::value_type; c.size(); c.push_back(std::declval<typename DC::value_type>()); } && !std::is_same_v<DC, std::string>) {\n" + "    using E = typename DC::value_type;\n" + "    using DV = std::decay_t<V>;\n" + "    constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);\n" + "    if constexpr (std::is_same_v<E, uint8_t>) {\n" + "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"u8-vec: expected integer\");\n" + "      const int64_t iv = static_cast<int64_t>(v);\n" + "      if (iv < 0 || iv > 255) throw std::runtime_error(\"u8 out of range\");\n" + "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" + "      c.push_back(static_cast<uint8_t>(iv));\n" + "    } else if constexpr (std::is_same_v<E, int32_t>) {\n" + "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"i32-vec: expected integer\");\n" + "      const int64_t iv = static_cast<int64_t>(v);\n" + "      if (iv < -2147483648LL || iv > 2147483647LL) throw std::runtime_error(\"i32 out of range\");\n" + "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" + "      c.push_back(static_cast<int32_t>(iv));\n" + "    } else if constexpr (std::is_same_v<E, int64_t>) {\n" + "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"i64-vec: expected integer\");\n" + "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" + "      c.push_back(static_cast<int64_t>(v));\n" + "    } else if constexpr (std::is_same_v<E, float> || std::is_same_v<E, double>) {\n" + "      if constexpr (!std::is_arithmetic_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"float-vec: expected number\");\n" + "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" + "      c.push_back(static_cast<E>(v));\n" + "    } else {\n" + "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n" + "      c.push_back(static_cast<E>(v));\n" + "    }\n" + "    return c;\n" + "  } else { (void)v; throw std::runtime_error(\"vec-push: expected vector\"); }\n" + "}\n")

# Emit checked C++20 prelude helpers for `al_vec_append`, `al_vec_sub`, `al_vec_take`, `al_vec_drop`, and `al_vec_tail`.
def xar_t21_cpp_prelude(body: str) -> str:
    u_app = xar_t21_uses_p(body, "al_vec_append")
    u_tk = xar_t21_uses_p(body, "al_vec_take")
    u_dr = xar_t21_uses_p(body, "al_vec_drop")
    u_tl = xar_t21_uses_p(body, "al_vec_tail")
    u_sub = al_or(
        xar_t21_uses_p(body, "al_vec_sub"),
        lambda: (u_tk if al_truthy(u_tk) else (u_dr if al_truthy(u_dr) else u_tl))
    )
    return ((
        ("template <typename E> inline std::vector<E> al_vec_append(const std::vector<E>& a, const std::vector<E>& b) {\n" + "  constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);\n" + "  if (a.size() > max_len || b.size() > max_len - a.size()) throw std::out_of_range(\"vector size limit exceeded\");\n" + "  std::vector<E> out; out.reserve(a.size() + b.size());\n" + "  out.insert(out.end(), a.begin(), a.end());\n" + "  out.insert(out.end(), b.begin(), b.end());\n" + "  return out;\n" + "}\n")
        if al_truthy(u_app)
        else ""
    ) + (
        ("template <typename E> inline std::vector<E> al_vec_sub(const std::vector<E>& v, int64_t lo, int64_t hi) {\n" + "  if (lo < 0 || hi < lo || static_cast<std::size_t>(hi) > v.size()) throw std::out_of_range(\"Index out of bounds\");\n" + "  return std::vector<E>(v.begin() + lo, v.begin() + hi);\n" + "}\n")
        if al_truthy(u_sub)
        else ""
    ) + (
        "template <typename E> inline std::vector<E> al_vec_take(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, 0, k); }\n"
        if al_truthy(u_tk)
        else ""
    ) + (
        "template <typename E> inline std::vector<E> al_vec_drop(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, k, static_cast<int64_t>(v.size())); }\n"
        if al_truthy(u_dr)
        else ""
    ) + (
        "template <typename E> inline std::vector<E> al_vec_tail(const std::vector<E>& v) { return al_vec_sub(v, 1, static_cast<int64_t>(v.size())); }\n"
        if al_truthy(u_tl)
        else ""
    ))

# Emit checked Erlang prelude helpers for all six vector families used in `body`.
def xar_t21_erl_prelude(body: str) -> str:
    u_a = xar_t21_uses_p(body, "al_vec_append")
    u_a32 = xar_t21_uses_p(body, "al_vec_append32")
    u_au8 = xar_t21_uses_p(body, "al_vec_append_u8")
    u_p = xar_t21_uses_p(body, "al_vec_push")
    u_pi64 = xar_t21_uses_p(body, "al_i64_vec_push")
    u_pi32 = xar_t21_uses_p(body, "al_i32_vec_push")
    u_pu8 = xar_t21_uses_p(body, "al_u8_vec_push")
    u_pf64 = xar_t21_uses_p(body, "al_f64_vec_push")
    u_pf32 = xar_t21_uses_p(body, "al_f32_vec_push")
    u_tk = xar_t21_uses_p(body, "al_vec_take")
    u_dr = xar_t21_uses_p(body, "al_vec_drop")
    u_tl = xar_t21_uses_p(body, "al_vec_tail")
    u_sub = al_or(
        xar_t21_uses_p(body, "al_vec_sub"),
        lambda: (u_tk if al_truthy(u_tk) else (u_dr if al_truthy(u_dr) else u_tl))
    )
    return ((
        ("al_vec_append_max({al_vec, A}, {al_vec, B}, Max) when is_list(A), is_list(B) ->\n" + "    case length(A) + length(B) =< Max of true -> {al_vec, A ++ B}; false -> erlang:error(badarg) end;\n" + "al_vec_append_max(_, _, _) -> erlang:error(badarg).\n\n")
        if (al_truthy(u_a) or al_truthy(u_a32) or al_truthy(u_au8))
        else ""
    ) + ("al_vec_append(A, B) -> al_vec_append_max(A, B, 33554432).\n\n" if al_truthy(u_a) else "") + ("al_vec_append32(A, B) -> al_vec_append_max(A, B, 134217724).\n\n" if al_truthy(u_a32) else "") + (
        "al_vec_append_u8(A, B) -> al_vec_append_max(A, B, 268435456).\n\n"
        if al_truthy(u_au8)
        else ""
    ) + (
        ("al_vec_push({al_vec, V}, X) when is_list(V) ->\n" + "    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n" + "al_vec_push(_, _) -> erlang:error(badarg).\n\n")
        if al_truthy(u_p)
        else ""
    ) + (
        ("al_i64_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -9223372036854775808, X =< 9223372036854775807 ->\n" + "    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n" + "al_i64_vec_push(_, _) -> erlang:error(badarg).\n\n")
        if al_truthy(u_pi64)
        else ""
    ) + (
        ("al_i32_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -2147483648, X =< 2147483647 ->\n" + "    case length(V) < 134217724 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n" + "al_i32_vec_push(_, _) -> erlang:error(badarg).\n\n")
        if al_truthy(u_pi32)
        else ""
    ) + (
        ("al_u8_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= 0, X =< 255 ->\n" + "    case length(V) < 268435456 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n" + "al_u8_vec_push(_, _) -> erlang:error(badarg).\n\n")
        if al_truthy(u_pu8)
        else ""
    ) + (
        ("al_f64_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->\n" + "    case length(V) < 33554432 of true -> {al_vec, V ++ [float(X)]}; false -> erlang:error(badarg) end;\n" + "al_f64_vec_push(_, _) -> erlang:error(badarg).\n\n")
        if al_truthy(u_pf64)
        else ""
    ) + (
        ("al_f32_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->\n" + "    <<F:32/float>> = <<(float(X)):32/float>>,\n" + "    case length(V) < 134217724 of true -> {al_vec, V ++ [F]}; false -> erlang:error(badarg) end;\n" + "al_f32_vec_push(_, _) -> erlang:error(badarg).\n\n")
        if al_truthy(u_pf32)
        else ""
    ) + (
        ("al_vec_sub({al_vec, V}, Lo, Hi) when is_list(V), is_integer(Lo), is_integer(Hi), Lo >= 0, Lo =< Hi ->\n" + "    case Hi =< length(V) of true -> {al_vec, lists:sublist(V, Lo + 1, Hi - Lo)}; false -> erlang:error(badarg) end;\n" + "al_vec_sub(_, _, _) -> erlang:error(badarg).\n\n")
        if al_truthy(u_sub)
        else ""
    ) + (
        ("al_vec_take({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, 0, K);\n" + "al_vec_take(_, _) -> erlang:error(badarg).\n\n")
        if al_truthy(u_tk)
        else ""
    ) + (
        ("al_vec_drop({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, K, length(V));\n" + "al_vec_drop(_, _) -> erlang:error(badarg).\n\n")
        if al_truthy(u_dr)
        else ""
    ) + (
        ("al_vec_tail({al_vec, V}) when is_list(V) -> al_vec_sub({al_vec, V}, 1, length(V));\n" + "al_vec_tail(_) -> erlang:error(badarg).\n\n")
        if al_truthy(u_tl)
        else ""
    ))

# Emit checked family-preserving Swift prelude helpers for `alVecAppend`, `alVecPush*`, and `alVecSub*`.
def xar_t21_swift_prelude(body: str) -> str:
    u_app = xar_t21_uses_p(body, "alVecAppend")
    u_p = xar_t21_uses_p(body, "alVecPush")
    u_pi32 = xar_t21_uses_p(body, "alVecPushI32")
    u_pu8 = xar_t21_uses_p(body, "alVecPushU8")
    u_pf32 = xar_t21_uses_p(body, "alVecPushF32")
    u_tk = xar_t21_uses_p(body, "alVecTake")
    u_dr = xar_t21_uses_p(body, "alVecDrop")
    u_tl = xar_t21_uses_p(body, "alVecTail")
    u_sub = al_or(
        xar_t21_uses_p(body, "alVecSub"),
        lambda: (u_tk if al_truthy(u_tk) else (u_dr if al_truthy(u_dr) else u_tl))
    )
    code = ((
        ("private func alVecAppend<T>(_ a: [T], _ b: [T]) -> [T] {\n" + "    let maxLen = T.self == UInt8.self ? 268435456 : ((T.self == Int32.self || T.self == Float.self) ? 134217724 : 33554432)\n" + "    if a.count + b.count > maxLen { fatalError(\"vector size limit exceeded\") }\n" + "    return a + b\n}\n")
        if al_truthy(u_app)
        else ""
    ) + (
        ("private func alVecPush<T>(_ v: [T], _ x: T) -> [T] {\n" + "    if v.count >= 33554432 { fatalError(\"vector size limit exceeded\") }\n" + "    return v + [x]\n}\n")
        if al_truthy(u_p)
        else ""
    ) + (
        ("private func alVecPushI32(_ v: [Int32], _ x: Int64) -> [Int32] {\n" + "    guard let e = Int32(exactly: x) else { fatalError(\"i32 out of range\") }\n" + "    if v.count >= 134217724 { fatalError(\"vector size limit exceeded\") }\n" + "    return v + [e]\n}\n")
        if al_truthy(u_pi32)
        else ""
    ) + (
        ("private func alVecPushU8(_ v: [UInt8], _ x: Int64) -> [UInt8] {\n" + "    guard let e = UInt8(exactly: x) else { fatalError(\"u8 out of range\") }\n" + "    if v.count >= 268435456 { fatalError(\"vector size limit exceeded\") }\n" + "    return v + [e]\n}\n")
        if al_truthy(u_pu8)
        else ""
    ) + (
        ("private func alVecPushF32(_ v: [Float], _ x: Double) -> [Float] {\n" + "    if v.count >= 134217724 { fatalError(\"vector size limit exceeded\") }\n" + "    return v + [Float(x)]\n}\n")
        if al_truthy(u_pf32)
        else ""
    ) + (
        ("private func alVecSub<T>(_ v: [T], _ lo: Int64, _ hi: Int64) -> [T] {\n" + "    if lo < 0 || hi < lo || hi > Int64(v.count) { fatalError(\"Index out of bounds\") }\n" + "    return Array(v[Int(lo)..<Int(hi)])\n}\n")
        if al_truthy(u_sub)
        else ""
    ) + (
        "private func alVecTake<T>(_ v: [T], _ k: Int64) -> [T] { alVecSub(v, 0, k) }\n"
        if al_truthy(u_tk)
        else ""
    ) + (
        "private func alVecDrop<T>(_ v: [T], _ k: Int64) -> [T] { alVecSub(v, k, Int64(v.count)) }\n"
        if al_truthy(u_dr)
        else ""
    ) + (
        "private func alVecTail<T>(_ v: [T]) -> [T] { alVecSub(v, 1, Int64(v.count)) }\n"
        if al_truthy(u_tl)
        else ""
    ))
    if al_num_eq(al_len(code), 0):
        return ""
    else:
        return (code + "\n")

# Emit Kotlin six-family overloads for `alVecAppend` and `alVecPush`.
# local
def xar_t21_kotlin_prelude_ap(u_app: bool, u_p: bool) -> str:
    return ((
        ("private fun <T> alVecAppend(a: List<T>, b: List<T>): List<T> { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" + "private fun alVecAppend(a: LongArray, b: LongArray): LongArray { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" + "private fun alVecAppend(a: DoubleArray, b: DoubleArray): DoubleArray { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" + "private fun alVecAppend(a: FloatArray, b: FloatArray): FloatArray { if (a.size + b.size > 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" + "private fun alVecAppend(a: IntArray, b: IntArray): IntArray { if (a.size + b.size > 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n" + "private fun alVecAppend(a: ByteArray, b: ByteArray): ByteArray { if (a.size + b.size > 268435456) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n")
        if al_truthy(u_app)
        else ""
    ) + (
        ("private fun <T> alVecPush(v: List<T>, x: T): List<T> { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n" + "private fun alVecPush(v: LongArray, x: Long): LongArray { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n" + "private fun alVecPush(v: DoubleArray, x: Double): DoubleArray { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n" + "private fun alVecPush(v: FloatArray, x: Double): FloatArray { if (v.size >= 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toFloat() }\n" + "private fun alVecPush(v: IntArray, x: Long): IntArray { if (x < Int.MIN_VALUE || x > Int.MAX_VALUE) throw IllegalArgumentException(\"i32 out of range\"); if (v.size >= 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toInt() }\n" + "private fun alVecPush(v: ByteArray, x: Long): ByteArray { if (x < 0L || x > 255L) throw IllegalArgumentException(\"u8 out of range\"); if (v.size >= 268435456) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toByte() }\n")
        if al_truthy(u_p)
        else ""
    ))

# Emit Kotlin six-family overloads for `alVecSub`, `alVecTake`, `alVecDrop`, and `alVecTail`.
# local
def xar_t21_kotlin_prelude_slice(u_sub: bool, u_tk: bool, u_dr: bool, u_tl: bool) -> str:
    return ((
        ("private fun <T> alVecSub(v: List<T>, lo: Long, hi: Long): List<T> { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.subList(lo.toInt(), hi.toInt()).toList() }\n" + "private fun alVecSub(v: LongArray, lo: Long, hi: Long): LongArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n" + "private fun alVecSub(v: DoubleArray, lo: Long, hi: Long): DoubleArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n" + "private fun alVecSub(v: FloatArray, lo: Long, hi: Long): FloatArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n" + "private fun alVecSub(v: IntArray, lo: Long, hi: Long): IntArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n" + "private fun alVecSub(v: ByteArray, lo: Long, hi: Long): ByteArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n")
        if al_truthy(u_sub)
        else ""
    ) + (
        ("private fun <T> alVecTake(v: List<T>, k: Long): List<T> = alVecSub(v, 0L, k)\n" + "private fun alVecTake(v: LongArray, k: Long): LongArray = alVecSub(v, 0L, k)\n" + "private fun alVecTake(v: DoubleArray, k: Long): DoubleArray = alVecSub(v, 0L, k)\n" + "private fun alVecTake(v: FloatArray, k: Long): FloatArray = alVecSub(v, 0L, k)\n" + "private fun alVecTake(v: IntArray, k: Long): IntArray = alVecSub(v, 0L, k)\n" + "private fun alVecTake(v: ByteArray, k: Long): ByteArray = alVecSub(v, 0L, k)\n")
        if al_truthy(u_tk)
        else ""
    ) + (
        ("private fun <T> alVecDrop(v: List<T>, k: Long): List<T> = alVecSub(v, k, v.size.toLong())\n" + "private fun alVecDrop(v: LongArray, k: Long): LongArray = alVecSub(v, k, v.size.toLong())\n" + "private fun alVecDrop(v: DoubleArray, k: Long): DoubleArray = alVecSub(v, k, v.size.toLong())\n" + "private fun alVecDrop(v: FloatArray, k: Long): FloatArray = alVecSub(v, k, v.size.toLong())\n" + "private fun alVecDrop(v: IntArray, k: Long): IntArray = alVecSub(v, k, v.size.toLong())\n" + "private fun alVecDrop(v: ByteArray, k: Long): ByteArray = alVecSub(v, k, v.size.toLong())\n")
        if al_truthy(u_dr)
        else ""
    ) + (
        ("private fun <T> alVecTail(v: List<T>): List<T> = alVecSub(v, 1L, v.size.toLong())\n" + "private fun alVecTail(v: LongArray): LongArray = alVecSub(v, 1L, v.size.toLong())\n" + "private fun alVecTail(v: DoubleArray): DoubleArray = alVecSub(v, 1L, v.size.toLong())\n" + "private fun alVecTail(v: FloatArray): FloatArray = alVecSub(v, 1L, v.size.toLong())\n" + "private fun alVecTail(v: IntArray): IntArray = alVecSub(v, 1L, v.size.toLong())\n" + "private fun alVecTail(v: ByteArray): ByteArray = alVecSub(v, 1L, v.size.toLong())\n")
        if al_truthy(u_tl)
        else ""
    ))

# Emit checked six-family Kotlin prelude helpers referenced by `body`.
def xar_t21_kotlin_prelude(body: str) -> str:
    u_app = xar_t21_uses_p(body, "alVecAppend")
    u_p = xar_t21_uses_p(body, "alVecPush")
    u_tk = xar_t21_uses_p(body, "alVecTake")
    u_dr = xar_t21_uses_p(body, "alVecDrop")
    u_tl = xar_t21_uses_p(body, "alVecTail")
    u_sub = al_or(
        xar_t21_uses_p(body, "alVecSub"),
        lambda: (u_tk if al_truthy(u_tk) else (u_dr if al_truthy(u_dr) else u_tl))
    )
    code = (xar_t21_kotlin_prelude_ap(u_app, u_p) + xar_t21_kotlin_prelude_slice(u_sub, u_tk, u_dr, u_tl))
    if al_num_eq(al_len(code), 0):
        return ""
    else:
        return (code + "\n")

