# [Alien pure view (python) | 93 fns, 0 structs | 45 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Tests whether a dereferenced scrutinee matches a parsed `switch` / `h.case` key descriptor.
def xaire_match_sw_key_p(v: Any, kdesc: XaaeAnyList) -> bool:
    ktag = head(kdesc)
    if al_eq(ktag, sym("k-int")):
        nv = xaire_unwrap_strict_int(v)
        return (numberp(nv) and al_bool(al_num_eq(nv, nth(1, kdesc))))
    elif al_eq(ktag, sym("k-sym")):
        return (
            al_bool((not (v is None))) and
            (
                al_bool((not al_eq(v, True))) and
                (symbolp(v) and al_equal(symbol_to_string(v), nth(1, kdesc)))
            )
        )
    elif al_eq(ktag, sym("k-str")):
        return (stringp(v) and al_equal(v, nth(1, kdesc)))
    elif al_eq(ktag, sym("k-nil")):
        return al_bool((v is None))
    elif al_eq(ktag, sym("k-t")):
        return al_eq(v, True)
    else:
        return None

# Scans `switch` / `h.case` arms in order, returning the first matching target block or trailing default `blk-ref`.
def xaire_match_case_arms(v: Any, arms: XaaeAnyList, dead_gens: XaaeGenSet):
    if (arms is None):
        return None
    else:
        arm = head(arms)
        if al_eq(head(arm), sym("sw-arm")):
            if al_truthy(xaire_match_sw_key_p(v, nth(1, arm))):
                return nth(2, arm)
            else:
                return xaire_match_case_arms(v, tail(arms), dead_gens)
        elif al_eq(head(arm), sym("blk-ref")):
            return arm
        else:
            return xaire_match_case_arms(v, tail(arms), dead_gens)

# Checks a function's attribute list for `var-results`, indicating variable-arity multi-value return padding.
def xaire_var_results_p(attrs: XaaeAnyList) -> bool:
    if (attrs is None):
        return None
    elif al_equal(xaire_ident_str(head(attrs)), "var-results"):
        return True
    else:
        return xaire_var_results_p(tail(attrs))

# Determines whether a call site should pad/truncate multi-value returns (indirect/MV/builtin calls or `var-results` callees).
def xaire_call_fills_results_p(callee_fn: list[Any], st: XaaeState) -> bool:
    ins = al_vec_ref(al_at(xaire_st_blk(st), 3), xaire_st_pc(st))
    op = nth(2, ins)
    args = nth(3, ins)
    rname = (nth(1, head(args)) if (al_equal(op, "call.rt") and pairp(args)) else None)
    return (
        True
        if al_equal(op, "call.clo")
        else (
            True
            if al_equal(op, "h.mv.call")
            else (
                True
                if al_equal(rname, "rt_b_funcall")
                else (
                    True
                    if al_equal(rname, "rt_b_apply")
                    else al_or(
                        xaire_var_results_p(al_at(callee_fn, 7)),
                        lambda: al_bool((xaire_list_len(al_at(callee_fn, 3)) >= 1))
                    )
                )
            )
        )
    )

# Removes any existing occurrence of guard kind `k` from a pending ret-guard list before move-to-front insertion.
def xaire_rg_remove(k, rgs, acc):
    if (rgs is None):
        return reverse(acc)
    elif al_equal(k, head(rgs)):
        return xaire_rg_remove(k, tail(rgs), acc)
    else:
        return xaire_rg_remove(k, tail(rgs), cons(head(rgs), acc))

# Inserts guard kind `k` at the front of the active frame's pending ret-guard list (preserving inner-to-outer order).
def xaire_rg_add(k, rgs):
    if (k is None):
        return rgs
    else:
        return cons(k, xaire_rg_remove(k, rgs, None))

# Extracts the string kind from a terminator's `(attr ret-guard <kind>)` attribute, or nil when absent.
def xaire_term_retguard(attrs):
    if (attrs is None):
        return None
    elif (pairp(head(attrs)) and
        al_equal(xaire_ident_str(head(head(attrs))), "ret-guard") and
        pairp(tail(head(attrs)))):
        v = nth(1, head(attrs))
        if stringp(v):
            return v
        elif symbolp(v):
            return symbol_to_string(v)
        else:
            return None
    else:
        return xaire_term_retguard(tail(attrs))

# Records a tailcall's ret-guard kind in O(1) space on the top call-stack frame (or a single `'root-rg` frame).
def xaire_push_tail_rg(rg, st):
    if (rg is None):
        return st
    else:
        cstk = xaire_st_cstk(st)
        ncstk = ([[sym("root-rg"), None, None, None, None, -1, None, None, [rg]]] if (cstk is None) else ((
            lambda fr:
                cons(
                    [sym("root-rg"), None, None, None, None, -1, None, None, xaire_rg_add(rg, nth(8, fr))],
                    tail(cstk)
                )
        )(head(cstk)) if al_eq(head(head(cstk)), sym("root-rg")) else ((
            lambda fr:
                cons(
                    [
                        sym("try-frame"),
                        nth(1, fr),
                        nth(2, fr),
                        nth(3, fr),
                        nth(4, fr),
                        nth(5, fr),
                        nth(6, fr),
                        nth(7, fr),
                        xaire_rg_add(rg, nth(8, fr)),
                        nth(9, fr),
                        nth(10, fr),
                        nth(11, fr)
                    ],
                    tail(cstk)
                )
        )(head(cstk)) if al_eq(head(head(cstk)), sym("try-frame")) else ((
            lambda fr:
                cons(
                    [
                        sym("fold-frame"),
                        nth(1, fr),
                        nth(2, fr),
                        nth(3, fr),
                        nth(4, fr),
                        nth(5, fr),
                        nth(6, fr),
                        nth(7, fr),
                        xaire_rg_add(rg, nth(8, fr)),
                        nth(9, fr),
                        nth(10, fr),
                        nth(11, fr),
                        nth(12, fr),
                        nth(13, fr)
                    ],
                    tail(cstk)
                )
        )(head(cstk)) if al_eq(head(head(cstk)), sym("fold-frame")) else (
            lambda fr:
                cons(
                    [
                        nth(0, fr),
                        nth(1, fr),
                        nth(2, fr),
                        nth(3, fr),
                        nth(4, fr),
                        nth(5, fr),
                        nth(6, fr),
                        nth(7, fr),
                        xaire_rg_add(rg, nth(8, fr))
                    ],
                    tail(cstk)
                )
        )(head(cstk))))))
        return [
            st[0],
            st[1],
            st[2],
            st[3],
            ncstk,
            st[5],
            st[6],
            st[7],
            st[8],
            st[9],
            st[10],
            st[11],
            st[12],
            st[13],
            st[14],
            st[15],
            st[16],
            st[17],
            st[18],
            st[19],
            st[20],
            st[21]
        ]

# Checks a single return value against a pending list of ret-guard kinds in inner-to-outer order, trapping on mismatch.
def xaire_check_rgs_loop(rgs, v, dgen, mem):
    if (rgs is None):
        return (True, True)
    elif al_equal(head(rgs), "any"):
        return xaire_check_rgs_loop(tail(rgs), v, dgen, mem)
    else:
        okm, hit = xaire_val_is_kind_p(v, head(rgs), dgen, mem)
        if (okm is None):
            return (None, hit)
        elif (hit is None):
            return (None, [sym("trap"), "type", ("ret-guard failed: expected " + head(rgs))])
        else:
            return xaire_check_rgs_loop(tail(rgs), v, dgen, mem)

# Truncates multi-value results to one value and runs any pending frame ret-guards before resuming the caller.
def xaire_apply_frame_rgs(rgs, rvals, dgen, mem):
    if (rgs is None):
        return (True, rvals)
    else:
        v0 = (head(rvals) if pairp(rvals) else None)
        ok, err = xaire_check_rgs_loop(rgs, v0, dgen, mem)
        if (ok is None):
            return (None, err)
        else:
            return (True, [v0])

# Invokes an AIR function (with optional active closure), performing O(1) TCO frame replacement
# on tail calls and trapping if a tail call occurs inside an active catch or arena region.
def xaire_exec_call_clo(callee_fn: list[Any], arg_vals: XaaeAnyList, clo_v: Any, dsts: XaaeAnyList, is_tail: bool, st: XaaeState):
    cfid = xaire_st_cfid(st)
    kstk = xaire_st_kstk(st)
    astk = xaire_st_astk(st)
    if (al_truthy(is_tail) and
        ((pairp(kstk) and al_num_eq(nth(0, head(kstk)), cfid)) or
            (pairp(astk) and al_num_eq(tail(head(astk)), cfid)))):
        return (None, [sym("trap"), "user", "tailcall illegal inside active catch or arena region"])
    else:
        cfn, fmap1 = xaire_ensure_fn(callee_fn, xaire_st_fmap(st))
        fparams = al_at(cfn, 2)
        eblk = al_at(cfn, 8)
        ok, env1 = xaire_bind_params_loop(
    fparams,
    arg_vals,
    xaire_new_regs(al_at(cfn, 9), al_at(cfn, 10)),
    xaire_st_chkf(st),
    xaire_st_dgen(st),
    xaire_st_mem(st),
    al_at(cfn, 1)
)
        if (ok is None):
            return (None, env1)
        else:
            ok2, env2 = xaire_bind_params_loop(
    al_at(eblk, 2),
    arg_vals,
    env1,
    xaire_st_chkf(st),
    xaire_st_dgen(st),
    xaire_st_mem(st),
    (al_at(cfn, 1) + ":entry")
)
            if (ok2 is None):
                return (None, env2)
            elif al_truthy(is_tail):
                return (True, [
                    cfn,
                    eblk,
                    0,
                    env2,
                    st[4],
                    kstk,
                    astk,
                    st[7],
                    st[8],
                    st[9],
                    st[10],
                    st[11],
                    st[12],
                    (st[13] - 1),
                    (st[14] + 1),
                    st[15],
                    fmap1,
                    st[17],
                    st[18],
                    cfid,
                    st[20],
                    clo_v
                ])
            else:
                nfid = st[18]
                ret_frame = [
                    xaire_st_fn(st),
                    xaire_st_blk(st),
                    al_wrap((xaire_st_pc(st) + 1)),
                    xaire_st_env(st),
                    dsts,
                    cfid,
                    xaire_st_cur_clo(st),
                    xaire_call_fills_results_p(cfn, st),
                    None
                ]
                return (True, [
                    cfn,
                    eblk,
                    0,
                    env2,
                    cons(ret_frame, st[4]),
                    kstk,
                    astk,
                    st[7],
                    st[8],
                    st[9],
                    st[10],
                    st[11],
                    st[12],
                    (st[13] - 1),
                    (st[14] + 1),
                    st[15],
                    fmap1,
                    st[17],
                    (nfid + 1),
                    nfid,
                    st[20],
                    clo_v
                ])

# Direct non-closure wrapper around `xaire-exec-call-clo` for `call`, `call.u`, `tailcall`, and `tailcall.u`.
def xaire_exec_call(callee_fn: list[Any], arg_vals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState):
    return xaire_exec_call_clo(callee_fn, arg_vals, None, dsts, is_tail, st)

# Left-folds variadic builtin arithmetic (`+`, `-`, `*`) through two-argument runtime routines.
# !caps: !try
def xaire_fold_rt_binop(rname: str, acc: Any, rest: XaaeAnyList, st: XaaeState):
    if (rest is None):
        return (True, [acc])
    else:
        ok, r = xaire_call_rt(rname, [acc, head(rest)], st)
        if (ok is None):
            return (None, r)
        else:
            return xaire_fold_rt_binop(rname, head(r), tail(rest), st)

# Puts flat alternating key/value closure arguments into acc for the first-class `map` builtin (rt_b_map_new).
# !caps: !try
def xaire_map_new_loop(acc: Any, kvs: XaaeAnyList, st: XaaeState):
    if (kvs is None):
        return (True, [acc])
    else:
        ok, r = xaire_call_rt("rt_b_map_put", [acc, head(kvs), head(tail(kvs))], st)
        if (ok is None):
            return (None, r)
        else:
            return xaire_map_new_loop(head(r), tail(tail(kvs)), st)

# Translate the spelling of a first-class builtin to a packed runtime label, if it is supported.
def xaire_packed_builtin_label(name: str, i: int, acc: XaaeStrList) -> str:
    if (i >= al_len(name)):
        return ("rt_b_" + bytes_concat(reverse(acc)))
    else:
        ch = al_at(name, i)
        return xaire_packed_builtin_label(name, al_wrap((i + 1)), cons(bytes_byte((95 if al_num_eq(ch, 45) else ch)), acc))

# Maps a first-class Alien builtin name to its direct `rt_b_*` / `rt_*` runtime routine target, or `nil`.
# local
def xaire_builtin_rt_alias(bname: str) -> str | None:
    match bname:
        case "vec":
            return "rt_b_vec"
        case "/":
            return "rt_div2"
        case "mod":
            return "rt_mod2"
        case "<":
            return "rt_b_lt"
        case "<=":
            return "rt_b_le"
        case ">":
            return "rt_b_gt"
        case ">=":
            return "rt_b_ge"
        case "=":
            return "rt_b_num_eq"
        case "equal":
            return "rt_b_equal"
        case "cons":
            return "rt_b_cons"
        case "numberp" | "integerp":
            return "rt_b_numberp"
        case "strbufp":
            return "rt_b_strbufp"
        case "strbuf-push-byte!":
            return "rt_b_strbuf_push_byte"
        case "strbuf-push-str!":
            return "rt_b_strbuf_push_str"
        case "strbuf-push-slice!":
            return "rt_b_strbuf_push_slice"
        case "strbuf-push-i64!":
            return "rt_b_strbuf_push_i64"
        case "strbuf-push-backref!":
            return "rt_b_strbuf_push_backref"
        case "strbuf-push-u16!":
            return "rt_b_strbuf_push_u16"
        case "strbuf-push-u32!":
            return "rt_b_strbuf_push_u32"
        case "strbuf-push-u56!":
            return "rt_b_strbuf_push_u56"
        case "strbuf-push-u64!":
            return "rt_b_strbuf_push_u64"
        case "strbuf-push-f64!":
            return "rt_b_strbuf_push_f64"
        case "strbuf-push-f32!":
            return "rt_b_strbuf_push_f32"
        case "f64-vec-make":
            return "rt_b_f64_vec_make"
        case "vec-make":
            return "rt_b_vec_make"
        case "bytes-ascii-upcase":
            return "rt_b_bytes_ascii_upcase"
        case "bytes-ascii-downcase":
            return "rt_b_bytes_ascii_downcase"
        case "f64->bits":
            return "rt_b_f64_to_bits"
        case "bits->f64":
            return "rt_b_bits_to_f64"
        case "i64-popcnt":
            return "rt_b_i64_popcnt"
        case "i64-ctz":
            return "rt_b_i64_ctz"
        case "i64-clz":
            return "rt_b_i64_clz"
        case "strbuf-clear!":
            return "rt_b_strbuf_clear"
        case "vec-len":
            return "rt_b_vec_len"
        case "length":
            return "rt_b_length"
        case "vec-ref":
            return "rt_b_vec_ref"
        case "vec-set":
            return "rt_b_vec_set"
        case "vec-append":
            return "rt_b_vecx_append"
        case "vec-push":
            return "rt_b_vecx_push"
        case "vec-sub":
            return "rt_b_vecx_sub"
        case "vec-take":
            return "rt_b_vecx_take"
        case "vec-drop":
            return "rt_b_vecx_drop"
        case "vec-tail":
            return "rt_b_vecx_tail"
        case "string-eq-at" | "bytes-span-eq":
            return "rt_b_string_eq_at"
        case "string-join":
            return "rt_b_string_join"
        case "string-length":
            return "rt_b_string_length"
        case "string-find":
            return "rt_b_string_find"
        case "string-ref":
            return "rt_b_string_ref"
        case "char-code":
            return "rt_b_char_code"
        case "sub" | "substring":
            return "rt_b_substring"
        case "string-downcase":
            return "rt_b_string_downcase"
        case "string-to-number":
            return "rt_b_string_to_number"
        case "string-to-symbol":
            return "rt_b_string_to_symbol"
        case "sym":
            return "rt_b_sym"
        case "int":
            return "rt_b_int"
        case "f64":
            return "rt_b_f64"
        case "f64->int":
            return "rt_b_f64_to_int"
        case "f64->str":
            return "rt_b_f64_to_str"
        case "nth":
            return "rt_b_nth"
        case "char-code-at" | "byte":
            return "rt_b_char_code_at"
        case "cat" | "string-append":
            return "rt_b_string_append"
        case "make-map":
            return "rt_b_make_map"
        case "map-len":
            return "rt_b_map_len"
        case "get" | "map-get":
            return "rt_b_map_get"
        case "has" | "map-has":
            return "rt_b_map_has"
        case "map-put":
            return "rt_b_map_put"
        case "put":
            return "rt_b_put"
        case "len":
            return "rt_b_len"
        case "at":
            return "rt_b_at"
        case "elt":
            return "rt_b_elt"
        case "append":
            return "rt_b_append"
        case "assoc":
            return "rt_b_assoc"
        case "member":
            return "rt_b_member"
        case "map-keys":
            return "rt_b_map_keys"
        case "del" | "map-del":
            return "rt_b_map_del"
        case "map-from-pairs":
            return "rt_b_map_from_pairs"
        case "map-merge":
            return "rt_b_map_merge"
        case "map-fold":
            return "rt_b_map_fold"
        case "str":
            return "rt_b_str"
        case "format-sexp":
            return "rt_b_format_sexp"
        case "format-program":
            return "rt_b_format_program"
        case "parse-lisp":
            return "rt_b_parse_lisp"
        case "number-to-string":
            return "rt_b_number_to_string"
        case "symbol-to-string":
            return "rt_b_symbol_to_string"
        case "sha256":
            return "rt_b_sha256"
        case "hmac-sha256":
            return "rt_b_hmac_sha256"
        case "f64+":
            return "rt_b_f64_add"
        case "f64-":
            return "rt_b_f64_sub"
        case "f64*":
            return "rt_b_f64_mul"
        case "f64/":
            return "rt_b_f64_div"
        case "f64<":
            return "rt_b_f64_lt"
        case "f64>":
            return "rt_b_f64_gt"
        case "f64=":
            return "rt_b_f64_eq"
        case "f64sqrt":
            return "rt_b_f64_sqrt"
        case "f64-floor":
            return "rt_b_f64_floor"
        case "f64-ceil":
            return "rt_b_f64_ceil"
        case "f64-trunc":
            return "rt_b_f64_trunc"
        case "f64-fma":
            return "rt_b_f64_fma"
        case "f32-fma":
            return "rt_b_f32_fma"
        case "f16-bits->f32":
            return "rt_b_f16_bits_to_f32"
        case "f32->f16-bits":
            return "rt_b_f32_to_f16_bits"
        case "u64->i64":
            return "rt_b_u64_to_i64"
        case "u64+":
            return "rt_b_u64_add"
        case "u64-":
            return "rt_b_u64_sub"
        case "u64*":
            return "rt_b_u64_mul"
        case "u64=":
            return "rt_b_u64_eq"
        case "u64<":
            return "rt_b_u64_lt"
        case "u64<=":
            return "rt_b_u64_le"
        case "u64>":
            return "rt_b_u64_gt"
        case "u64>=":
            return "rt_b_u64_ge"
        case "reverse":
            return "rt_b_reverse"
        case _:
            return None

# Dispatches `__xa_b_*` first-class builtin closures inside `call.clo`.
# !caps: !try
def xaire_call_builtin_vals(bname: str, vals: XaaeAnyList, st: XaaeState):
    dgen = xaire_st_dgen(st)
    astk = xaire_st_astk(st)
    mem = xaire_st_mem(st)
    rt_alias = xaire_builtin_rt_alias(bname)
    if (not (rt_alias is None)):
        return xaire_call_rt(rt_alias, vals, st)
    else:
        match bname:
            case "map":
                if al_num_eq((xaire_list_len(vals) & 1), 1):
                    return xaire_trap("user", "map expects even number of key/value arguments\n")
                else:
                    return xaire_ok_star_(
                        (r0(xaire_call_rt("rt_b_make_map", None, st)))(),
                        xaire_map_new_loop(head(r0), vals, st)
                    )
            case "error":
                if (vals is None):
                    return xaire_trap("user", "error")
                else:
                    return xaire_ok_star_(
                        (parts(xaire_fmt_trap_vals(vals, dgen, mem, None)))(),
                        xaire_trap("user", xaire_join_sp(parts))
                    )
            case "+":
                if (vals is None):
                    return (True, [0])
                elif (tail(vals) is None):
                    return xaire_call_rt("rt_add2", [head(vals), 0], st)
                else:
                    return xaire_fold_rt_binop("rt_add2", head(vals), tail(vals), st)
            case "-":
                if (vals is None):
                    return xaire_trap("arity", "- expects at least 1 arg")
                elif (tail(vals) is None):
                    return xaire_call_rt("rt_sub2", [0, head(vals)], st)
                else:
                    return xaire_fold_rt_binop("rt_sub2", head(vals), tail(vals), st)
            case "*":
                if (vals is None):
                    return (True, [1])
                elif (tail(vals) is None):
                    return xaire_call_rt("rt_mul2", [head(vals), 1], st)
                else:
                    return xaire_fold_rt_binop("rt_mul2", head(vals), tail(vals), st)
            case "eq":
                return xaire_req_arity(
                    2,
                    "eq",
                    vals,
                    xaire_ok_star_(
                        (da(xaire_deref_mem(nth(0, vals), dgen, mem)))(db(xaire_deref_mem(nth(1, vals), dgen, mem))),
                        (True, [
                            ((True if (al_num_eq(nth(1, da), nth(1, db)) and al_num_eq(nth(2, da), nth(2, db))) else None) if (al_truthy(xaire_tag_head_p(da, sym("xaire-href"))) and
                                al_truthy(xaire_tag_head_p(db, sym("xaire-href")))) else (True if al_eq(da, db) else None))
                        ])
                    )
                )
            case "car" | "cdr" | "caar" | "cadr" | "cdar" | "cddr":
                return xaire_rt_accessor(("rt_b_" + bname), vals, dgen, mem)
            case "list":
                return (True, [xaire_wrap_arena(vals, astk)])
            case "not" | "null":
                return xaire_req_arity(
                    1,
                    bname,
                    vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
                        (True, [(True if (dv is None) else None)])
                    )
                )
            case "pairp" | "stringp" | "symbolp" | "vecp" | "mapp" | "f64p" | "slicep" | "functionp" | "pidp" | "futurep" | "fixnump":
                return xaire_req_arity(
                    1,
                    bname,
                    vals,
                    (
                        lambda k:
                            xaire_ok_star_(
                                (res(xaire_val_is_kind_p(nth(0, vals), k, dgen, mem)))(),
                                (True, [(True if al_truthy(res) else None)])
                            )
                    )((lambda __xar_k: ("closure" if al_equal(__xar_k, "functionp") else ("string" if al_equal(__xar_k, "stringp") else ("map" if al_equal(__xar_k, "mapp") else ("fix" if al_equal(__xar_k, "fixnump") else al_sub(bname, 0, al_wrap((al_len(bname) - 1))))))))(bname))
                )
            case "fx+" | "fx-" | "fx*" | "fx/" | "fxmod" | "fx<" | "fx>" | "fx<=" | "fx>=" | "fx=" | "fxand" | "fxor" | "fxxor" | "fxshl" | "fxshr" | "fxmulhi":
                return xaire_rt_fx(bname, vals, dgen)
            case _:
                rname = xaire_packed_builtin_label(bname, 0, None)
                pspec = xaire_packed_rt_spec(rname)
                if (not (pspec is None)):
                    return xaire_call_packed_rt(rname, pspec, vals, st)
                else:
                    bspec = xaire_byte_op(bname)
                    if (bspec is None):
                        return (sym("unknown"), None)
                    else:
                        return xaire_call_byte_op(bspec, vals, st)

# AIR SSA identifiers are strings. Symbol keys keep the result-count
# tables separate from every identifier the parser can introduce.
def xaire_save_result_count(env: XaaeEnvMap, kind: str, name: str, count: Any) -> XaaeEnvMap:
    if vecp(env):
        rc0 = al_at(env, 0)
        rc = ({} if (rc0 is None) else rc0)
        counts = al_map_get_or(rc, kind, {})
        return vec_set(env, 0, map_put(rc, kind, map_put(counts, name, count)))
    else:
        counts = al_map_get_or(env, kind, {})
        return map_put(env, kind, map_put(counts, name, count))

# Looks up a recorded dynamic multi-value result count from slot 0 (`vec` env) or symbol key `kind` (`map` env).
def xaire_read_result_count(env: XaaeEnvMap, kind: str, name: str):
    counts = (
        (lambda rc: (None if (rc is None) else rc.get(kind)))(al_at(env, 0))
        if vecp(env)
        else env.get(kind)
    )
    if (counts is None):
        return None
    else:
        return counts.get(name)

# Records the actual returned MV count for multi-destination calls so downstream `catch-result-count` attrs preserve arity.
def xaire_save_call_result_count(dsts: XaaeAnyList, rvals: XaaeAnyList, env: XaaeEnvMap) -> XaaeEnvMap:
    if ((dsts is None) or (tail(dsts) is None)):
        return env
    else:
        return xaire_save_result_count(env, sym("xaire-call-results"), nth(0, head(dsts)), xaire_list_len(rvals))

# Returns engine state with its Thread Context slot map replaced, preserving all other fields.
# local
def xaire_st_with_tc(st: XaaeState, ntc: XaaeMemMap) -> XaaeState:
    return [
        st[0],
        st[1],
        st[2],
        st[3],
        st[4],
        st[5],
        st[6],
        st[7],
        st[8],
        st[9],
        st[10],
        st[11],
        ntc,
        st[13],
        st[14],
        st[15],
        st[16],
        st[17],
        st[18],
        st[19],
        st[20],
        st[21]
    ]

# Scans a block's instruction vector for `l.clo.self` so `call.clo` distinguishes capture-loading lambdas from legacy arg-prepended ones.
def xaire_insts_has_clo_self_p(insts: XaaeAnyVec, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_equal(nth(2, al_vec_ref(insts, i)), "l.clo.self"):
        return True
    else:
        return xaire_insts_has_clo_self_p(insts, al_wrap((i + 1)), n)

# Checks whether a parsed AIR function's entry block accesses its closure via `l.clo.self`.
def xaire_fn_uses_clo_self_p(fn: list[Any]) -> bool:
    eblk = al_at(fn, 8)
    if (eblk is None):
        return None
    else:
        insts = al_at(eblk, 3)
        return xaire_insts_has_clo_self_p(insts, 0, al_len(insts))

# Extracts the string error payload from a `(trap kind msg)` tuple for `xa-try`'s `#(err msg)` result.
def xaire_trap_err_msg(trap_res: XaaeAnyList) -> str:
    m = nth(2, trap_res)
    if stringp(m):
        return m
    else:
        return xaire_format_val(m)

# Walks the call stack to locate the nearest enclosing `'try-frame` and its outer remainder.
def xaire_find_try_frame(cstk: XaaeAnyList):
    if (cstk is None):
        return (None, None)
    elif al_eq(head(head(cstk)), sym("try-frame")):
        return (head(cstk), tail(cstk))
    else:
        return xaire_find_try_frame(tail(cstk))

# Restores saved caller state from a `'try-frame` while preserving live heap, TC, fuel, and cycle updates.
def xaire_restore_try_st(tf: XaaeAnyList, outer_cstk: XaaeAnyList, nastk: XaaeArenaStack, ndgen: XaaeGenSet, st: XaaeState) -> XaaeState:
    return [
        nth(1, tf),
        nth(2, tf),
        nth(3, tf),
        nth(4, tf),
        outer_cstk,
        nth(10, tf),
        nastk,
        xaire_st_ngen(st),
        ndgen,
        xaire_st_agen(st),
        xaire_st_mem(st),
        xaire_st_hp(st),
        xaire_st_tc(st),
        xaire_st_fuel(st),
        xaire_st_cyc(st),
        xaire_st_data(st),
        xaire_st_fmap(st),
        xaire_st_chkf(st),
        xaire_st_nfid(st),
        nth(5, tf),
        xaire_st_asize(st),
        nth(6, tf)
    ]

# Unwinds arenas to a specific `'try-frame`'s saved depth and delivers `#(err msg)` to its continuation.
# !caps: (!io !try)
def xaire_unwind_trap_frame(trap_res: XaaeAnyList, tf: XaaeAnyList, outer_cstk: XaaeAnyList, st: XaaeState):
    ua = xaire_unwind_arenas_to(xaire_st_astk(st), nth(11, tf), xaire_st_dgen(st))
    nastk = head(ua)
    ndgen = tail(ua)
    st_out = xaire_restore_try_st(tf, outer_cstk, nastk, ndgen, st)
    err_vec = xaire_wrap_arena([sym("err"), xaire_trap_err_msg(trap_res)], nastk)
    return xaire_return_rvals([err_vec], nth(7, tf), nth(9, tf), st_out)

# Catches non-fuel `'trap` outcomes into the nearest enclosing `'try-frame`; passes through `'done`, `'fact-fail`, `"fuel"`, and uncaught traps.
# !caps: (!io !try)
def xaire_unwind_trap(res: XaaeAnyList, st: XaaeState):
    if (pairp(res) and al_eq(head(res), sym("trap")) and (not al_equal(nth(1, res), "fuel"))):
        tf, outer_cstk = xaire_find_try_frame(xaire_st_cstk(st))
        if (tf is None):
            return (None, res)
        else:
            return xaire_unwind_trap_frame(res, tf, outer_cstk, st)
    else:
        return (None, res)

# Delivers runtime/builtin return values to the current call's destinations, or directly
# to the caller frame (popping stale catches and unwinding `'try-frame` boundaries) on tail calls.
# !caps: (!io !try)
def xaire_return_rvals(rvals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState):
    fn = xaire_st_fn(st)
    blk = xaire_st_blk(st)
    pc = xaire_st_pc(st)
    env = xaire_st_env(st)
    dgen = xaire_st_dgen(st)
    mem = xaire_st_mem(st)
    chkf = xaire_st_chkf(st)
    if (not al_truthy(is_tail)):
        ins = al_vec_ref(al_at(blk, 3), pc)
        facts = nth(4, ins)
        ok2, nenv = xaire_bind_dsts_loop(
    dsts,
    xaire_fit_mv_vals(rvals, xaire_list_len(dsts), None),
    xaire_save_call_result_count(dsts, rvals, env),
    facts,
    chkf,
    dgen,
    mem,
    al_at(fn, 1)
)
        if (ok2 is None):
            return xaire_unwind_trap(nenv, st)
        else:
            return (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
    else:
        cstk = xaire_st_cstk(st)
        if (cstk is None):
            return (None, cons(sym("done"), xaire_reify_mem_list(rvals, mem, dgen, None)))
        else:
            fr = head(cstk)
            rgs = nth(8, fr)
            okrg, rvals1 = xaire_apply_frame_rgs(rgs, rvals, dgen, mem)
            if al_eq(head(fr), sym("try-frame")):
                if (okrg is None):
                    return xaire_unwind_trap_frame(rvals1, fr, tail(cstk), st)
                else:
                    ua = xaire_unwind_arenas_to(xaire_st_astk(st), nth(11, fr), dgen)
                    nastk = head(ua)
                    ndgen = tail(ua)
                    st_out = xaire_restore_try_st(fr, tail(cstk), nastk, ndgen, st)
                    v0 = (head(rvals1) if pairp(rvals1) else None)
                    ok_vec = xaire_wrap_arena([sym("ok"), v0], nastk)
                    return xaire_return_rvals([ok_vec], nth(7, fr), nth(9, fr), st_out)
            elif al_eq(head(fr), sym("fold-frame")):
                if (okrg is None):
                    return xaire_unwind_trap(rvals1, st)
                else:
                    ua = xaire_unwind_arenas_to(xaire_st_astk(st), nth(11, fr), dgen)
                    st_out = xaire_restore_try_st(fr, tail(cstk), head(ua), tail(ua), st)
                    acc_v = (head(rvals1) if pairp(rvals1) else None)
                    rem_es = nth(13, fr)
                    if (rem_es is None):
                        return xaire_return_rvals([acc_v], nth(7, fr), nth(9, fr), st_out)
                    else:
                        return xaire_step_map_fold(nth(12, fr), acc_v, rem_es, nth(7, fr), nth(9, fr), st_out)
            elif (okrg is None):
                return xaire_unwind_trap(rvals1, st)
            elif al_eq(head(fr), sym("root-rg")):
                return (None, cons(sym("done"), xaire_reify_mem_list(rvals1, mem, dgen, None)))
            else:
                rfn = nth(0, fr)
                rblk = nth(1, fr)
                rpc = nth(2, fr)
                renv = nth(3, fr)
                rdsts = nth(4, fr)
                rfid = nth(5, fr)
                rclo = nth(6, fr)
                nkstk = xaire_drop_catches_for_frame(xaire_st_kstk(st), rfid)
                rins = al_vec_ref(al_at(rblk, 3), al_wrap((rpc - 1)))
                rfacts = nth(4, rins)
                ok2, nenv = (
    (True, renv)
    if (rdsts is None)
    else xaire_bind_dsts_loop(
        rdsts,
        (xaire_fit_mv_vals(rvals1, xaire_list_len(rdsts), None) if al_truthy(nth(7, fr)) else rvals1),
        xaire_save_call_result_count(rdsts, rvals1, renv),
        rfacts,
        chkf,
        dgen,
        mem,
        al_at(rfn, 1)
    )
)
                if (ok2 is None):
                    return xaire_unwind_trap(nenv, st)
                else:
                    return (True, [
                        rfn,
                        rblk,
                        rpc,
                        nenv,
                        tail(cstk),
                        nkstk,
                        xaire_st_astk(st),
                        xaire_st_ngen(st),
                        dgen,
                        xaire_st_agen(st),
                        mem,
                        xaire_st_hp(st),
                        xaire_st_tc(st),
                        (xaire_st_fuel(st) - 1),
                        (xaire_st_cyc(st) + 1),
                        xaire_st_data(st),
                        xaire_st_fmap(st),
                        chkf,
                        st[18],
                        rfid,
                        xaire_st_asize(st),
                        rclo
                    ])

# Updates a raw-f64-struct (hk=120) or raw-i64-struct (hk=152) heap href per rt_vec_set_raw: preserves raw storage
# in a fresh virtual-heap copy for representable field writes (idx > 0), or materializes a boxed vector otherwise.
def xaire_raw_struct_set(addr: Any, hk: int, idx_v: Any, rep_v: Any, opname: str, st: XaaeState):
    mem = xaire_st_mem(st)
    dgen = xaire_st_dgen(st)
    astk = xaire_st_astk(st)
    totb = xaire_href_totb(addr, mem)
    nfields = al_div((totb - 8), 8)
    if (totb < 16):
        return (None, [sym("trap"), "type", (opname + " expects vec or struct")], st)
    else:
        oki, idx = xaire_resolve_idx(idx_v, nfields, opname)
        if (oki is None):
            return (None, idx, st)
        else:
            okv, drep = xaire_deref_mem(rep_v, dgen, mem)
            if (okv is None):
                return (None, drep, st)
            else:
                is_f64 = al_bool(al_num_eq(hk, 120))
                raw_ok = (
                    (
                        f64p(drep)
                        if al_truthy(is_f64)
                        else (
                            numberp(drep) and
                            (
                                al_bool((not f64p(drep))) and
                                (al_bool((drep >= xaire_i64_min())) and al_bool((drep <= xaire_i64_max())))
                            )
                        )
                    )
                    if (idx > 0)
                    else None
                )
                if al_truthy(raw_ok):
                    base = xaire_st_hp(st)
                    nhp = (base + totb)
                    m1 = xaire_memcpy_words_loop(mem, base, addr, 0, totb)
                    m2 = xaire_mem_store(
                        m1,
                        (base + 8 + (idx * 8)),
                        ("f64" if al_truthy(is_f64) else "i64"),
                        (xaire_mk_f64(drep) if al_truthy(is_f64) else xaire_mk_i64(drep))
                    )
                    agen0 = xaire_st_agen(st)
                    agen1 = (agen0 if (astk is None) else xaire_record_alloc_gen(agen0, base, 0, totb, head(head(astk))))
                    asize1 = map_put(xaire_st_asize(st), base, totb)
                    st1 = xaire_st_with_mem(st, xaire_st_pc(st), xaire_st_env(st), agen1, m2, nhp, xaire_st_tc(st), 0, asize1)
                    return (True, xaire_mk_href(base, 5), st1)
                else:
                    tag_v = xaire_mem_load(mem, (addr + 8), "val")
                    fs = cons(tag_v, xaire_href_raw_struct_fields(mem, addr, 16, totb, is_f64, None))
                    nv = xaire_list_to_vec(xaire_list_set(fs, idx, rep_v))
                    return (True, xaire_wrap_arena(nv, astk), st)

# Executes rt_b_vec_set / rt_fbip_vec_set / rt_b_put with virtual-heap state updates for raw-struct hrefs,
# delegating all other receivers to xaire-call-rt.
# !caps: (!io !try)
def xaire_exec_vec_set_or_put(rname: str, vals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState):
    if al_num_eq(xaire_list_len(vals), 3):
        okd, dv = xaire_deref_live_href(nth(0, vals), xaire_st_dgen(st), xaire_st_agen(st))
        if (okd is None):
            return (None, dv)
        elif (al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) and
            al_num_eq(nth(2, dv), 5) and
            (not (xaire_st_mem(st) is None))):
            addr = nth(1, dv)
            hk = xaire_href_hdr_kind(addr, xaire_st_mem(st))
            if (al_equal(hk, 120) or al_equal(hk, 152)):
                oks, res, st1 = xaire_raw_struct_set(addr, hk, nth(1, vals), nth(2, vals), rname, st)
                if (oks is None):
                    return (None, res)
                else:
                    return xaire_return_rvals([res], dsts, is_tail, st1)
            else:
                okr, rvals = xaire_call_rt(rname, vals, st)
                if (okr is None):
                    return (None, rvals)
                else:
                    return xaire_return_rvals(rvals, dsts, is_tail, st)
        else:
            okr, rvals = xaire_call_rt(rname, vals, st)
            if (okr is None):
                return (None, rvals)
            else:
                return xaire_return_rvals(rvals, dsts, is_tail, st)
    else:
        okr, rvals = xaire_call_rt(rname, vals, st)
        if (okr is None):
            return (None, rvals)
        else:
            return xaire_return_rvals(rvals, dsts, is_tail, st)

# Executes `rt_b_write_stdout` / `__xa_b_write-stdout`, emitting raw bytes to stdout (or capturing into TC slot -3 in self-tests) and returning `t`.
# !caps: (!io !try)
def xaire_exec_write_stdout(vals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState):
    if (not al_num_eq(xaire_list_len(vals), 1)):
        return (None, [sym("trap"), "arity", "rt_b_write_stdout expects 1 arg"])
    else:
        okd, dv = xaire_deref(nth(0, vals), xaire_st_dgen(st))
        if (okd is None):
            return (None, dv)
        elif (not stringp(dv)):
            return (None, [sym("trap"), "type", "rt_b_write_stdout expects string"])
        else:
            tc = xaire_st_tc(st)
            cap = tc.get(-3)
            st1 = (
                xaire_st_with_tc(st, map_put(tc, -3, cons(sym("capture"), cons(dv, tail(cap)))))
                if (pairp(cap) and al_eq(head(cap), sym("capture")))
                else (write_stdout(dv), st)[-1]
            )
            okr, res = xaire_return_rvals([True], dsts, is_tail, st1)
            if (not (okr is None)):
                return (True, res)
            else:
                return (None, [sym("xaire-halt"), res, xaire_st_tc(st1)])

# Executes `rt_b_xa_try` / `__xa_b_xa-try`: validates closure before installing a `'try-frame` catch barrier and invokes the 0-arg thunk.
# !caps: (!io !try)
def xaire_exec_xa_try(vals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState):
    if (not al_num_eq(xaire_list_len(vals), 1)):
        return (None, [sym("trap"), "arity", "rt_b_xa_try expects 1 arg"])
    else:
        clo_v = nth(0, vals)
        ok, dc = xaire_deref(clo_v, xaire_st_dgen(st))
        if (ok is None):
            return (None, dc)
        elif (not al_truthy(xaire_tag_head_p(dc, sym("xaire-clo")))):
            return (None, [sym("trap"), "type", "xa-try expects a 0-arg function"])
        else:
            nfid = xaire_st_nfid(st)
            try_fid = nfid
            astk = xaire_st_astk(st)
            tf = [
                sym("try-frame"),
                xaire_st_fn(st),
                xaire_st_blk(st),
                xaire_st_pc(st),
                xaire_st_env(st),
                xaire_st_cfid(st),
                xaire_st_cur_clo(st),
                dsts,
                None,
                is_tail,
                xaire_st_kstk(st),
                xaire_list_len(astk)
            ]
            st_try = [
                xaire_st_fn(st),
                xaire_st_blk(st),
                xaire_st_pc(st),
                xaire_st_env(st),
                cons(tf, xaire_st_cstk(st)),
                None,
                astk,
                xaire_st_ngen(st),
                xaire_st_dgen(st),
                xaire_st_agen(st),
                xaire_st_mem(st),
                xaire_st_hp(st),
                xaire_st_tc(st),
                xaire_st_fuel(st),
                xaire_st_cyc(st),
                xaire_st_data(st),
                xaire_st_fmap(st),
                xaire_st_chkf(st),
                (nfid + 1),
                try_fid,
                xaire_st_asize(st),
                xaire_st_cur_clo(st)
            ]
            okc, res = xaire_exec_clo_call(clo_v, None, None, True, st_try)
            if (not (okc is None)):
                return (True, res)
            else:
                return xaire_unwind_trap(res, st_try)

# Unboxes `(orig-key . val)` entry pairs from a host map for `rt_b_map_fold`.
# local
def xaire_map_fold_orig_pairs(es: XaaePairList[Any, Any], acc: XaaePairList[Any, Any]) -> XaaePairList[Any, Any]:
    if (es is None):
        return reverse(acc)
    else:
        e = head(es)
        return xaire_map_fold_orig_pairs(tail(es), cons(cons(xaire_mkv_key(head(e), tail(e)), xaire_mkv_val(tail(e))), acc))

# Pushes a `'fold-frame` continuation for remaining entries and invokes `(fn acc k v)` on the head entry.
# local
# !caps: (!io !try)
def xaire_step_map_fold(clo_v: Any, acc_v: Any, entries: XaaePairList[Any, Any], dsts: XaaeAnyList, is_tail: bool, st: XaaeState):
    e = head(entries)
    nfid = xaire_st_nfid(st)
    astk = xaire_st_astk(st)
    ff = [
        sym("fold-frame"),
        xaire_st_fn(st),
        xaire_st_blk(st),
        xaire_st_pc(st),
        xaire_st_env(st),
        xaire_st_cfid(st),
        xaire_st_cur_clo(st),
        dsts,
        None,
        is_tail,
        xaire_st_kstk(st),
        xaire_list_len(astk),
        clo_v,
        tail(entries)
    ]
    st_fold = [
        xaire_st_fn(st),
        xaire_st_blk(st),
        xaire_st_pc(st),
        xaire_st_env(st),
        cons(ff, xaire_st_cstk(st)),
        xaire_st_kstk(st),
        astk,
        xaire_st_ngen(st),
        xaire_st_dgen(st),
        xaire_st_agen(st),
        xaire_st_mem(st),
        xaire_st_hp(st),
        xaire_st_tc(st),
        xaire_st_fuel(st),
        xaire_st_cyc(st),
        xaire_st_data(st),
        xaire_st_fmap(st),
        xaire_st_chkf(st),
        (nfid + 1),
        nfid,
        xaire_st_asize(st),
        xaire_st_cur_clo(st)
    ]
    return xaire_exec_clo_call(clo_v, [acc_v, head(e), tail(e)], None, True, st_fold)

# Executes `rt_b_map_fold` / `__xa_b_map-fold`: validates closure and map before folding entries via `'fold-frame`.
# !caps: (!io !try)
def xaire_exec_map_fold(vals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState):
    if (not al_num_eq(xaire_list_len(vals), 3)):
        return (None, [sym("trap"), "arity", "rt_b_map_fold expects 3 args"])
    else:
        clo_v = nth(0, vals)
        init_v = nth(1, vals)
        map_v = nth(2, vals)
        okc, dc = xaire_deref(clo_v, xaire_st_dgen(st))
        if (okc is None):
            return (None, dc)
        elif (not al_truthy(xaire_tag_head_p(dc, sym("xaire-clo")))):
            return (None, [sym("trap"), "type", "Expected function"])
        else:
            okm, dm = xaire_deref_mem(map_v, xaire_st_dgen(st), xaire_st_mem(st))
            if (okm is None):
                return (None, dm)
            elif (not mapp(dm)):
                return (None, [sym("trap"), "type", "Expected map\n"])
            else:
                entries = xaire_map_fold_orig_pairs(xaire_map_entries(dm), None)
                if (entries is None):
                    return xaire_return_rvals([init_v], dsts, is_tail, st)
                else:
                    return xaire_step_map_fold(clo_v, init_v, entries, dsts, is_tail, st)

# Evaluates `rt_b_force` by invoking the future's wrapped closure thunk in either tail or non-tail position.
# !caps: (!io !try)
def xaire_exec_force(vals: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState):
    if (not al_num_eq(xaire_list_len(vals), 1)):
        return (None, [sym("trap"), "arity", "rt_b_force expects 1 arg"])
    else:
        okd, dv = xaire_deref(nth(0, vals), xaire_st_dgen(st))
        if (okd is None):
            return (None, dv)
        elif (not al_truthy(xaire_tag_head_p(dv, sym("xaire-fut")))):
            return (None, [sym("trap"), "type", ("rt_b_force: expected future, got " + xaire_format_val(nth(0, vals)))])
        else:
            cstk0 = xaire_st_cstk(st)
            fid0 = (xaire_st_cfid(st) if al_truthy(is_tail) else xaire_st_nfid(st))
            okc, nst = xaire_exec_clo_call(nth(1, dv), None, dsts, is_tail, st)
            if (okc is None):
                return (okc, nst)
            elif al_truthy(is_tail):
                return (True, xaire_push_task_rec(nst, (head(cstk0) if pairp(cstk0) else None), fid0))
            elif (pairp(xaire_st_cstk(nst)) and
                (not al_eq(xaire_st_cstk(nst), cstk0)) and
                al_eq(tail(xaire_st_cstk(nst)), cstk0)):
                return (True, xaire_push_task_rec(nst, head(xaire_st_cstk(nst)), fid0))
            else:
                return (True, nst)

# True when frame record fr is still on the call stack (compared by identity), i.e. the task returning through it
# has not returned or unwound yet; a nil record (a tail-forced task of the entry frame) stays live.
def xaire_frame_live_p(fr, cstk: XaaeAnyList) -> bool:
    if (fr is None):
        return True
    elif (cstk is None):
        return None
    elif al_eq(head(cstk), fr):
        return True
    else:
        return xaire_frame_live_p(fr, tail(cstk))

# Drops task records (innermost first) whose task already returned or unwound.
def xaire_live_task_recs(recs: XaaeAnyList, cstk: XaaeAnyList) -> XaaeAnyList:
    if (recs is None):
        return None
    elif al_truthy(xaire_frame_live_p(head(head(recs)), cstk)):
        return recs
    else:
        return xaire_live_task_recs(tail(recs), cstk)

# Records a forced future body as a task in TC slot -4: (return-frame . first-frame-id), so arenas it opens get the
# compiled runtime's fresh per-task with-arena budget (xaire-task-arena-depth).
def xaire_push_task_rec(st: XaaeState, fr, fid: int) -> XaaeState:
    tc = xaire_st_tc(st)
    live = xaire_live_task_recs(al_map_get_or(tc, -4, None), xaire_st_cstk(st))
    return xaire_st_with_tc(st, map_put(tc, -4, cons(cons(fr, fid), live)))

# Counts arena entries opened by frames with id >= fid (the frames of the innermost live task).
def xaire_count_arenas_from(astk: XaaeArenaStack, fid: int, acc: int) -> int:
    if (astk is None):
        return acc
    elif (tail(head(astk)) >= fid):
        return xaire_count_arenas_from(tail(astk), fid, al_wrap((acc + 1)))
    else:
        return xaire_count_arenas_from(tail(astk), fid, acc)

# Depth that counts toward the 64-level with-arena limit: all open arenas, or inside a forced future body only the
# ones opened since that task began (the compiled runtime gives every task a fresh budget).
def xaire_task_arena_depth(astk: XaaeArenaStack, cstk: XaaeAnyList, tc: XaaeMemMap) -> int:
    n = xaire_list_len(astk)
    if (n < 64):
        return n
    else:
        recs = xaire_live_task_recs(al_map_get_or(tc, -4, None), cstk)
        if (recs is None):
            return n
        else:
            return xaire_count_arenas_from(astk, tail(head(recs)), 0)

# Dispatches closure calls to AIR module functions (matching explicit, captured, or self-passing
# arity) or to `__xa_b_*` builtin routines.
# !caps: (!io !try)
def xaire_exec_clo_call(clo_v: Any, call_args: XaaeAnyList, dsts: XaaeAnyList, is_tail: bool, st: XaaeState):
    ok, dc = xaire_deref(clo_v, xaire_st_dgen(st))
    if (ok is None):
        return (None, dc)
    elif (not al_truthy(xaire_tag_head_p(dc, sym("xaire-clo")))):
        return (None, [sym("trap"), "type", ("call.clo: expected closure, got " + xaire_format_val(clo_v))])
    else:
        cname = nth(1, dc)
        caps = nth(2, dc)
        is_bclo = (pairp(tail(tail(tail(dc)))) and al_eq(nth(3, dc), sym("builtin")))
        callee = (None if al_truthy(is_bclo) else xaire_st_fmap(st).get(cname))
        if (not (callee is None)):
            callee1, fmap1 = xaire_ensure_fn(callee, xaire_st_fmap(st))
            st1 = (st if al_eq(fmap1, xaire_st_fmap(st)) else map_put(st, 16, fmap1))
            nparams = xaire_list_len(al_at(callee1, 2))
            ncaps = xaire_list_len(caps)
            nargs = xaire_list_len(call_args)
            if al_num_eq(nparams, nargs):
                return xaire_exec_call_clo(callee1, call_args, clo_v, dsts, is_tail, st1)
            elif ((ncaps > 0) and
                (not al_truthy(xaire_fn_uses_clo_self_p(callee1))) and
                al_num_eq(nparams, (ncaps + nargs))):
                return xaire_exec_call_clo(callee1, xaire_append(caps, call_args), clo_v, dsts, is_tail, st1)
            elif ((ncaps > 0) and
                (not al_truthy(xaire_fn_uses_clo_self_p(callee1))) and
                al_num_eq(nparams, (1 + nargs))):
                return xaire_exec_call_clo(callee1, cons(dc, call_args), clo_v, dsts, is_tail, st1)
            else:
                return (None, [sym("trap"), "arity", ("call.clo arity mismatch to " + cname)])
        else:
            bargs = xaire_append(caps, call_args)
            if al_equal(cname, "write-stdout"):
                return xaire_exec_write_stdout(bargs, dsts, is_tail, st)
            elif al_equal(cname, "xa-try"):
                return xaire_exec_xa_try(bargs, dsts, is_tail, st)
            elif al_equal(cname, "map-fold"):
                return xaire_exec_map_fold(bargs, dsts, is_tail, st)
            elif al_equal(cname, "force"):
                return xaire_exec_force(bargs, dsts, is_tail, st)
            elif al_equal(cname, "vec-set"):
                return xaire_exec_vec_set_or_put("rt_b_vec_set", bargs, dsts, is_tail, st)
            elif al_equal(cname, "put"):
                return xaire_exec_vec_set_or_put("rt_b_put", bargs, dsts, is_tail, st)
            elif al_equal(cname, "funcall"):
                if (bargs is None):
                    return (None, [sym("trap"), "arity", "rt_b_funcall expects closure"])
                else:
                    return xaire_exec_clo_call(head(bargs), tail(bargs), dsts, is_tail, st)
            elif al_equal(cname, "apply"):
                if ((bargs is None) or (tail(bargs) is None)):
                    return (None, [sym("trap"), "arity", "rt_b_apply expects closure and args"])
                else:
                    oka, args = xaire_flatten_apply_args(tail(bargs), xaire_st_dgen(st), xaire_st_mem(st), None)
                    if al_truthy(oka):
                        return xaire_exec_clo_call(head(bargs), args, dsts, is_tail, st)
                    else:
                        return (None, args)
            else:
                okb, rvals = xaire_call_builtin_vals(cname, bargs, st)
                if al_eq(okb, sym("unknown")):
                    return (None, [sym("trap"), "user", ("call.clo: unknown closure target " + cname)])
                elif (okb is None):
                    return (None, rvals)
                else:
                    return xaire_return_rvals(rvals, dsts, is_tail, st)

# Dereferences and flattens the trailing proper-list argument of `rt_b_apply` into individual call arguments.
def xaire_flatten_apply_tail(xs: Any, dgen: XaaeGenSet, mem: XaaeMemMap, acc: XaaeAnyList):
    ok, dv = xaire_deref_mem(xs, dgen, mem)
    if (ok is None):
        return (None, dv)
    elif (dv is None):
        return (True, reverse(acc))
    elif (pairp(dv) and (not al_truthy(xaire_raw_p(dv))) and (not al_truthy(xaire_special_val_p(dv)))):
        ok1, el = xaire_deref(head(dv), dgen)
        if (ok1 is None):
            return (None, el)
        else:
            return xaire_flatten_apply_tail(tail(dv), dgen, mem, cons(el, acc))
    else:
        return (None, [sym("trap"), "type", "rt_b_apply expects proper list"])

# Collects leading positional arguments and appends the flattened final list argument for `rt_b_apply`.
def xaire_flatten_apply_args(args: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap, acc: XaaeAnyList):
    if (args is None):
        return (None, [sym("trap"), "arity", "rt_b_apply expects closure and list"])
    elif (tail(args) is None):
        return xaire_flatten_apply_tail(head(args), dgen, mem, acc)
    else:
        return xaire_flatten_apply_args(tail(args), dgen, mem, cons(head(args), acc))

# Binds the instruction operands and interpreter state fields shared by the `xaire-exec-*`
# opcode-group handlers (expects `inst` and `st` in scope).
# macro
def xaire_with_inst_ctx(*body):
    return [sym("let*"), [[sym("dsts"), [sym("nth"), 1, sym("inst")]], [sym("op"), [sym("nth"), 2, sym("inst")]], [sym("args"), [sym("nth"), 3, sym("inst")]], [sym("facts"), [sym("nth"), 4, sym("inst")]], [sym("fn"), [sym("xaire-st-fn"), sym("st")]], [sym("blk"), [sym("xaire-st-blk"), sym("st")]], [sym("pc"), [sym("xaire-st-pc"), sym("st")]], [sym("env"), [sym("xaire-st-env"), sym("st")]], [sym("vt"), [sym("at"), sym("fn"), 6]], [sym("astk"), [sym("xaire-st-astk"), sym("st")]], [sym("ngen"), [sym("xaire-st-ngen"), sym("st")]], [sym("dgen"), [sym("xaire-st-dgen"), sym("st")]], [sym("mem"), [sym("xaire-st-mem"), sym("st")]], [sym("chkf"), [sym("xaire-st-chkf"), sym("st")]], [sym("mdata"), [sym("xaire-st-data"), sym("st")]], [sym("fmap"), [sym("xaire-st-fmap"), sym("st")]]], *body]

# AIR-H constants, `h.null?`/`h.is` kind predicates, `h.check` and `h.refine` fact checks.
# local
# !caps: (!io !try)
def xaire_exec_h_pred(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_inst_ctx((lambda __xar_k: ((
        (None, [sym("trap"), "arity", "h.const expects 1 arg"])
        if (args is None)
        else (
            lambda op0:
                (
                    lambda t0:
                        ((
                            lambda ok2, nenv:
                                (
                                    (None, nenv)
                                    if (ok2 is None)
                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                )
                        )(*(xaire_bind_dsts_loop(dsts, [nth(1, op0)], env, facts, chkf, dgen, mem, al_at(fn, 1)))) if al_eq(t0, sym("imm-i")) else ((
                            lambda ok2, nenv:
                                (
                                    (None, nenv)
                                    if (ok2 is None)
                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                )
                        )(*(xaire_bind_dsts_loop(dsts, [nth(1, op0)], env, facts, chkf, dgen, mem, al_at(fn, 1)))) if al_eq(t0, sym("imm-f")) else (
                            lambda ok, vals:
                                (
                                    (None, vals)
                                    if (ok is None)
                                    else (
                                        lambda ok2, nenv:
                                            (
                                                (None, nenv)
                                                if (ok2 is None)
                                                else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                            )
                                    )(*(xaire_bind_dsts_loop(dsts, vals, env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                )
                        )(*(xaire_eval_ops(args, env, mdata, vt)))))
                )(head(op0))
        )(nth(0, args))
    ) if al_equal(__xar_k, sym("h.const")) else ((
        (None, [sym("trap"), "arity", "h.null? expects 1 arg"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okd, dv:
                            (
                                (None, dv)
                                if (okd is None)
                                else (
                                    lambda ok2, nenv:
                                        (
                                            (None, nenv)
                                            if (ok2 is None)
                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                        )
                                )(*(xaire_bind_dsts_loop(
                                        dsts,
                                        [xaire_mk_b1(al_bool((dv is None)))],
                                        env,
                                        facts,
                                        chkf,
                                        dgen,
                                        mem,
                                        al_at(fn, 1)
                                    )))
                            )
                    )(*(xaire_deref_mem(nth(0, vals), dgen, mem)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.null?")) else ((
        (None, [sym("trap"), "arity", "h.is expects kind and val"])
        if ((xaire_list_len(args) < 2) or (not al_eq(head(nth(0, args)), sym("imm-kind"))))
        else (
            lambda kname:
                (
                    lambda ok, vals:
                        (
                            (None, vals)
                            if (ok is None)
                            else (
                                lambda okk, res:
                                    (
                                        (None, res)
                                        if (okk is None)
                                        else (
                                            lambda ok2, nenv:
                                                (
                                                    (None, nenv)
                                                    if (ok2 is None)
                                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                )
                                        )(*(xaire_bind_dsts_loop(dsts, [xaire_mk_b1(res)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                    )
                            )(*(xaire_val_is_kind_p(nth(0, vals), kname, dgen, mem)))
                        )
                )(*(xaire_eval_ops(tail(args), env, mdata, vt)))
        )(nth(1, nth(0, args)))
    ) if al_equal(__xar_k, sym("h.is")) else ((
        (None, [sym("trap"), "arity", "h.check expects kind and val"])
        if ((xaire_list_len(args) < 2) or (not al_eq(head(nth(0, args)), sym("imm-kind"))))
        else (
            lambda kname:
                (
                    lambda ok, vals:
                        (
                            (None, vals)
                            if (ok is None)
                            else (
                                lambda okk, res:
                                    ((None, res) if (okk is None) else ((None, [sym("trap"), "type", ("h.check failed: expected " + kname)]) if (res is None) else (
                                        lambda ok2, nenv:
                                            (
                                                (None, nenv)
                                                if (ok2 is None)
                                                else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                            )
                                    )(*(xaire_bind_dsts_loop(dsts, vals, env, facts, chkf, dgen, mem, al_at(fn, 1))))))
                            )(*(xaire_val_is_kind_p(nth(0, vals), kname, dgen, mem)))
                        )
                )(*(xaire_eval_ops(tail(args), env, mdata, vt)))
        )(nth(1, nth(0, args)))
    ) if al_equal(__xar_k, sym("h.check")) else ((
        (None, [sym("trap"), "arity", "h.refine expects val and fact"])
        if ((xaire_list_len(args) < 2) or (not al_eq(head(nth(1, args)), sym("imm-fact"))))
        else (
            lambda rfact:
                (
                    lambda ok, val0:
                        (
                            (None, val0)
                            if (ok is None)
                            else (
                                lambda okc, err:
                                    (
                                        (None, err)
                                        if (okc is None)
                                        else (
                                            lambda ok2, nenv:
                                                (
                                                    (None, nenv)
                                                    if (ok2 is None)
                                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                )
                                        )(*(xaire_bind_dsts_loop(dsts, [val0], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                    )
                            )(*((
                                    xaire_check_fact(val0, rfact, env, dgen, mem, (al_at(fn, 1) + " h.refine"))
                                    if al_truthy(chkf)
                                    else (True, None)
                                )))
                        )
                )(*(xaire_eval_op(nth(0, args), env, mdata, vt)))
        )(nth(1, nth(1, args)))
    ) if al_equal(__xar_k, sym("h.refine")) else (None, [sym("trap"), "user", ("unsupported instruction: " + op)])))))))(head(inst)))

# AIR-H generic/fixnum arithmetic, comparisons, f64 boxing and `h.cons`/`h.car`/`h.cdr`.
# local
# !caps: (!io !try)
def xaire_exec_h_arith(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_inst_ctx((lambda __xar_k: ((
        (None, [sym("trap"), "arity", (op + " expects 2 args")])
        if (xaire_list_len(args) < 2)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda ok1, dv0:
                            (
                                (None, dv0)
                                if (ok1 is None)
                                else (
                                    lambda ok2, dv1:
                                        (
                                            (None, dv1)
                                            if (ok2 is None)
                                            else (
                                                lambda ok3, res:
                                                    (
                                                        (None, res)
                                                        if (ok3 is None)
                                                        else (
                                                            lambda ok4, nenv:
                                                                (
                                                                    (None, nenv)
                                                                    if (ok4 is None)
                                                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                )
                                                        )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                    )
                                            )(*(xaire_eval_h_num_op(op, dv0, dv1, astk)))
                                        )
                                )(*(xaire_deref_mem(nth(1, vals), dgen, mem)))
                            )
                    )(*(xaire_deref_mem(nth(0, vals), dgen, mem)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.add")) or al_equal(__xar_k, sym("h.sub")) or al_equal(__xar_k, sym("h.mul")) or al_equal(__xar_k, sym("h.div")) or al_equal(__xar_k, sym("h.mod")) else ((
        (None, [sym("trap"), "arity", (op + " expects 2 args")])
        if (xaire_list_len(args) < 2)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okd, dvals:
                            (
                                (None, dvals)
                                if (okd is None)
                                else (
                                    lambda ok3, res:
                                        (
                                            (None, res)
                                            if (ok3 is None)
                                            else (
                                                lambda ok4, nenv:
                                                    (
                                                        (None, nenv)
                                                        if (ok4 is None)
                                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                    )
                                            )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                        )
                                )(*(xaire_eval_h_fx_op(op, nth(0, dvals), nth(1, dvals))))
                            )
                    )(*(xaire_deref_list(vals, dgen, None)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.fx.add")) or al_equal(__xar_k, sym("h.fx.sub")) or al_equal(__xar_k, sym("h.fx.mul")) or al_equal(__xar_k, sym("h.fx.div")) or al_equal(__xar_k, sym("h.fx.mod")) or al_equal(__xar_k, sym("h.fx.and")) or al_equal(__xar_k, sym("h.fx.or")) or al_equal(__xar_k, sym("h.fx.xor")) or al_equal(__xar_k, sym("h.fx.shl")) or al_equal(__xar_k, sym("h.fx.shr")) else ((
        (None, [sym("trap"), "arity", (op + " expects 2 args")])
        if (xaire_list_len(args) < 2)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okd, dvals:
                            (
                                (None, dvals)
                                if (okd is None)
                                else (
                                    lambda ok3, res:
                                        (
                                            (None, res)
                                            if (ok3 is None)
                                            else (
                                                lambda ok4, nenv:
                                                    (
                                                        (None, nenv)
                                                        if (ok4 is None)
                                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                    )
                                            )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                        )
                                )(*(xaire_eval_h_cmp(op, nth(0, dvals), nth(1, dvals), dgen, mem)))
                            )
                    )(*(xaire_deref_list(vals, dgen, None)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.lt")) or al_equal(__xar_k, sym("h.le")) or al_equal(__xar_k, sym("h.gt")) or al_equal(__xar_k, sym("h.ge")) or al_equal(__xar_k, sym("h.num.eq")) or al_equal(__xar_k, sym("h.fx.eq")) or al_equal(__xar_k, sym("h.fx.lt")) or al_equal(__xar_k, sym("h.fx.le")) or al_equal(__xar_k, sym("h.fx.gt")) or al_equal(__xar_k, sym("h.fx.ge")) or al_equal(__xar_k, sym("h.eq")) or al_equal(__xar_k, sym("h.ne")) or al_equal(__xar_k, sym("h.equal")) else ((
        (None, [sym("trap"), "arity", "h.f64.box expects 1 arg"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda fv:
                            (
                                (None, [sym("trap"), "type", "h.f64.box expects f64"])
                                if (not f64p(fv))
                                else (
                                    lambda res:
                                        (
                                            lambda ok2, nenv:
                                                (
                                                    (None, nenv)
                                                    if (ok2 is None)
                                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                )
                                        )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                )(xaire_wrap_arena(fv, astk))
                            )
                    )(xaire_unwrap_f64(nth(0, vals)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.f64.box")) else ((
        (None, [sym("trap"), "arity", "h.f64.unbox expects 1 arg"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okd, dv:
                            (
                                (None, dv)
                                if (okd is None)
                                else (
                                    lambda fv:
                                        (
                                            (None, [sym("trap"), "type", "h.f64.unbox expects boxed f64 or int"])
                                            if (not f64p(fv))
                                            else (
                                                lambda ok2, nenv:
                                                    (
                                                        (None, nenv)
                                                        if (ok2 is None)
                                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                    )
                                            )(*(xaire_bind_dsts_loop(dsts, [xaire_mk_f64(fv)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                        )
                                )((dv if f64p(dv) else (f64(dv) if numberp(dv) else None)))
                            )
                    )(*(xaire_deref_mem(nth(0, vals), dgen, mem)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.f64.unbox")) else ((
        (None, [sym("trap"), "arity", "h.cons expects 2 args"])
        if (xaire_list_len(args) < 2)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda res:
                            (
                                lambda ok2, nenv:
                                    (
                                        (None, nenv)
                                        if (ok2 is None)
                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                    )
                            )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                    )(xaire_wrap_arena(cons(nth(0, vals), nth(1, vals)), astk))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.cons")) else ((
        (None, [sym("trap"), "arity", (op + " expects 1 arg")])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okd, dv:
                            ((None, dv) if (okd is None) else ((
                                lambda ok2, nenv:
                                    (
                                        (None, nenv)
                                        if (ok2 is None)
                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                    )
                            )(*(xaire_bind_dsts_loop(dsts, [None], env, facts, chkf, dgen, mem, al_at(fn, 1)))) if (dv is None) else ((None, [sym("trap"), "type", (op + ": expected pair")]) if ((not pairp(dv)) or al_truthy(xaire_raw_p(dv)) or al_truthy(xaire_special_val_p(dv))) else (
                                lambda res:
                                    (
                                        lambda ok2, nenv:
                                            (
                                                (None, nenv)
                                                if (ok2 is None)
                                                else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                            )
                                    )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                            )((head(dv) if al_equal(op, "h.car") else tail(dv))))))
                    )(*(xaire_deref_mem(nth(0, vals), dgen, mem)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.car")) or al_equal(__xar_k, sym("h.cdr")) else (None, [sym("trap"), "user", ("unsupported instruction: " + op)])))))))))(head(inst)))

# AIR-H vector construction, `h.vec.len` and bounds-checked `h.vec.ref` (host and AIR-L heap vectors).
# local
# !caps: (!io !try)
def xaire_exec_h_vec(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_inst_ctx((lambda __xar_k: ((
        lambda ok, vals:
            (
                (None, vals)
                if (ok is None)
                else (
                    lambda res:
                        (
                            lambda ok2, nenv:
                                (
                                    (None, nenv)
                                    if (ok2 is None)
                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                )
                        )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                )(xaire_wrap_arena(xaire_list_to_vec(vals), astk))
            )
    )(*(xaire_eval_ops(args, env, mdata, vt))) if al_equal(__xar_k, sym("h.vec.new")) else ((
        (None, [sym("trap"), "arity", "h.vec.len expects 1 arg"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okd, dv:
                            ((None, dv) if (okd is None) else ((
                                lambda ok2, nenv:
                                    (
                                        (None, nenv)
                                        if (ok2 is None)
                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                    )
                            )(*(xaire_bind_dsts_loop(dsts, [al_len(dv)], env, facts, chkf, dgen, mem, al_at(fn, 1)))) if vecp(dv) else ((
                                lambda ok2, nenv:
                                    (
                                        (None, nenv)
                                        if (ok2 is None)
                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                    )
                            )(*(xaire_bind_dsts_loop(dsts, [xaire_list_len(nth(2, dv))], env, facts, chkf, dgen, mem, al_at(fn, 1)))) if al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))) else ((
                                lambda addr:
                                    (
                                        lambda hk:
                                            (
                                                lambda vlen:
                                                    (
                                                        (None, [sym("trap"), "type", "h.vec.len expects vec or struct"])
                                                        if (vlen is None)
                                                        else (
                                                            lambda ok2, nenv:
                                                                (
                                                                    (None, nenv)
                                                                    if (ok2 is None)
                                                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                )
                                                        )(*(xaire_bind_dsts_loop(dsts, [vlen], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                    )
                                            )((xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64")) if (numberp(hk) and al_num_eq(hk, 104)) else (al_div((xaire_href_totb(addr, mem) - 8), 8) if (numberp(hk) and (al_num_eq(hk, 120) or al_num_eq(hk, 152))) else None)))
                                    )(xaire_href_hdr_kind(addr, mem))
                            )(nth(1, dv)) if (al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) and al_num_eq(nth(2, dv), 5)) else (None, [sym("trap"), "type", "h.vec.len expects vec or struct"])))))
                    )(*(xaire_deref(nth(0, vals), dgen)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.vec.len")) else ((
        (None, [sym("trap"), "arity", "h.vec.ref expects 2 args"])
        if (xaire_list_len(args) < 2)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okd, dv:
                            ((None, dv) if (okd is None) else ((
                                lambda oki, idx:
                                    (
                                        (None, idx)
                                        if (oki is None)
                                        else (
                                            lambda ok2, nenv:
                                                (
                                                    (None, nenv)
                                                    if (ok2 is None)
                                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                )
                                        )(*(xaire_bind_dsts_loop(dsts, [al_vec_ref(dv, idx)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                    )
                            )(*(xaire_resolve_idx(nth(1, vals), al_len(dv), "h.vec.ref"))) if vecp(dv) else ((
                                lambda fs:
                                    (
                                        lambda oki, idx:
                                            (
                                                (None, idx)
                                                if (oki is None)
                                                else (
                                                    lambda ok2, nenv:
                                                        (
                                                            (None, nenv)
                                                            if (ok2 is None)
                                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                        )
                                                )(*(xaire_bind_dsts_loop(dsts, [nth(idx, fs)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                            )
                                    )(*(xaire_resolve_idx(nth(1, vals), xaire_list_len(fs), "h.vec.ref")))
                            )(nth(2, dv)) if al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))) else ((
                                lambda addr:
                                    (
                                        lambda hk:
                                            ((
                                                lambda vlen:
                                                    (
                                                        lambda oki, idx:
                                                            (
                                                                (None, idx)
                                                                if (oki is None)
                                                                else (
                                                                    lambda ok2, nenv:
                                                                        (
                                                                            (None, nenv)
                                                                            if (ok2 is None)
                                                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                        )
                                                                )(*(xaire_bind_dsts_loop(
                                                                        dsts,
                                                                        [xaire_mem_load(mem, (addr + 16 + (idx * 8)), "val")],
                                                                        env,
                                                                        facts,
                                                                        chkf,
                                                                        dgen,
                                                                        mem,
                                                                        al_at(fn, 1)
                                                                    )))
                                                            )
                                                    )(*(xaire_resolve_idx(nth(1, vals), vlen, "h.vec.ref")))
                                            )(xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))) if (numberp(hk) and al_num_eq(hk, 104)) else ((
                                                lambda nfields:
                                                    (
                                                        lambda oki, idx:
                                                            (
                                                                (None, idx)
                                                                if (oki is None)
                                                                else (
                                                                    lambda rv:
                                                                        (
                                                                            lambda ok2, nenv:
                                                                                (
                                                                                    (None, nenv)
                                                                                    if (ok2 is None)
                                                                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                                )
                                                                        )(*(xaire_bind_dsts_loop(dsts, [rv], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                                )((xaire_mem_load(mem, (addr + 8), "val") if al_num_eq(idx, 0) else (xaire_wrap_arena(xaire_unwrap_f64(xaire_mem_load(mem, (addr + 16 + ((idx - 1) * 8)), "f64")), astk) if al_num_eq(hk, 120) else (
                                                                        lambda iv:
                                                                            (iv if al_truthy(xaire_fixnum_p(iv)) else xaire_wrap_arena(iv, astk))
                                                                    )(xaire_unwrap_int(xaire_mem_load(mem, (addr + 16 + ((idx - 1) * 8)), "i64"))))))
                                                            )
                                                    )(*(xaire_resolve_idx(nth(1, vals), nfields, "h.vec.ref")))
                                            )(al_div((xaire_href_totb(addr, mem) - 8), 8)) if (numberp(hk) and (al_num_eq(hk, 120) or al_num_eq(hk, 152))) else (None, [sym("trap"), "type", "h.vec.ref expects vec or struct"])))
                                    )(xaire_href_hdr_kind(addr, mem))
                            )(nth(1, dv)) if (al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) and al_num_eq(nth(2, dv), 5)) else (None, [sym("trap"), "type", "h.vec.ref expects vec or struct"])))))
                    )(*(xaire_deref(nth(0, vals), dgen)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.vec.ref")) else (None, [sym("trap"), "user", ("unsupported instruction: " + op)])))))(head(inst)))

# AIR-H `h.vec.set[.reuse]` across host, struct and heap vectors, plus `h.str.len`/`h.str.byte`/`h.str.cat`.
# local
# !caps: (!io !try)
def xaire_exec_h_vec_set_str(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_inst_ctx((lambda __xar_k: ((
        (None, [sym("trap"), "arity", (op + " expects 3 args")])
        if (xaire_list_len(args) < 3)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okd, dv:
                            ((None, dv) if (okd is None) else ((
                                lambda oki, idx:
                                    (
                                        (None, idx)
                                        if (oki is None)
                                        else (
                                            lambda res:
                                                (
                                                    lambda ok2, nenv:
                                                        (
                                                            (None, nenv)
                                                            if (ok2 is None)
                                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                        )
                                                )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                        )(xaire_wrap_arena(vec_set(dv, idx, nth(2, vals)), astk))
                                    )
                            )(*(xaire_resolve_idx(nth(1, vals), al_len(dv), op))) if vecp(dv) else ((
                                lambda fs, sk:
                                    (
                                        lambda oki, idx:
                                            (
                                                (None, idx)
                                                if (oki is None)
                                                else (
                                                    lambda okv, drep:
                                                        (
                                                            (None, drep)
                                                            if (okv is None)
                                                            else (
                                                                lambda keep_raw:
                                                                    (
                                                                        lambda nfs:
                                                                            (
                                                                                lambda res:
                                                                                    (
                                                                                        lambda ok2, nenv:
                                                                                            (
                                                                                                (None, nenv)
                                                                                                if (ok2 is None)
                                                                                                else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                                            )
                                                                                    )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                                            )(xaire_wrap_arena(
                                                                                    (xaire_mk_struct(sk, nfs) if al_truthy(keep_raw) else xaire_list_to_vec(nfs)),
                                                                                    astk
                                                                                ))
                                                                    )(xaire_list_set(fs, idx, nth(2, vals)))
                                                            )(((al_bool((idx > 0)) and f64p(drep)) if al_equal(sk, "raw-f64-struct") else ((
                                                                    al_bool((idx > 0)) and
                                                                    (
                                                                        numberp(drep) and
                                                                        (
                                                                            al_bool((not f64p(drep))) and
                                                                            (al_bool((drep >= xaire_i64_min())) and al_bool((drep <= xaire_i64_max())))
                                                                        )
                                                                    )
                                                                ) if al_equal(sk, "raw-i64-struct") else True)))
                                                        )
                                                )(*(xaire_deref_mem(nth(2, vals), dgen, mem)))
                                            )
                                    )(*(xaire_resolve_idx(nth(1, vals), xaire_list_len(fs), op)))
                            )(nth(2, dv), nth(1, dv)) if al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))) else ((
                                lambda addr:
                                    (
                                        lambda hk:
                                            ((
                                                lambda vlen:
                                                    (
                                                        lambda oki, idx:
                                                            (
                                                                (None, idx)
                                                                if (oki is None)
                                                                else (
                                                                    lambda nv:
                                                                        (
                                                                            lambda res:
                                                                                (
                                                                                    lambda ok2, nenv:
                                                                                        (
                                                                                            (None, nenv)
                                                                                            if (ok2 is None)
                                                                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                                        )
                                                                                )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                                        )(xaire_wrap_arena(vec_set(nv, idx, nth(2, vals)), astk))
                                                                )(xaire_list_to_vec(xaire_href_vec_to_list(mem, addr, 0, vlen, None)))
                                                            )
                                                    )(*(xaire_resolve_idx(nth(1, vals), vlen, op)))
                                            )(xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))) if (numberp(hk) and al_num_eq(hk, 104)) else ((
                                                lambda oks, res, st1:
                                                    (
                                                        (None, res)
                                                        if (oks is None)
                                                        else (
                                                            lambda ok2, nenv:
                                                                (
                                                                    (None, nenv)
                                                                    if (ok2 is None)
                                                                    else (True, xaire_st_with_pc(st1, fn, blk, al_wrap((pc + 1)), nenv))
                                                                )
                                                        )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, xaire_st_mem(st1), al_at(fn, 1))))
                                                    )
                                            )(*(xaire_raw_struct_set(addr, hk, nth(1, vals), nth(2, vals), op, st))) if (numberp(hk) and (al_num_eq(hk, 120) or al_num_eq(hk, 152))) else (None, [sym("trap"), "type", (op + " expects vec or struct")])))
                                    )(xaire_href_hdr_kind(addr, mem))
                            )(nth(1, dv)) if (al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) and
                                al_num_eq(nth(2, dv), 5) and
                                (not (mem is None))) else (None, [sym("trap"), "type", (op + " expects vec or struct")])))))
                    )(*(xaire_deref_live_href(nth(0, vals), dgen, xaire_st_agen(st))))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.vec.set")) or al_equal(__xar_k, sym("h.vec.set.reuse")) else ((
        (None, [sym("trap"), "arity", "h.str.len expects 1 arg"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okd, dv:
                            ((None, dv) if (okd is None) else ((None, [sym("trap"), "type", "h.str.len expects string"]) if (not stringp(dv)) else (
                                lambda ok2, nenv:
                                    (
                                        (None, nenv)
                                        if (ok2 is None)
                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                    )
                            )(*(xaire_bind_dsts_loop(dsts, [al_len(dv)], env, facts, chkf, dgen, mem, al_at(fn, 1))))))
                    )(*(xaire_deref(nth(0, vals), dgen)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.str.len")) else ((
        (None, [sym("trap"), "arity", "h.str.byte expects 2 args"])
        if (xaire_list_len(args) < 2)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okd, dv:
                            ((None, dv) if (okd is None) else ((None, [sym("trap"), "type", "h.str.byte expects string"]) if (not stringp(dv)) else (
                                lambda oki, idx:
                                    (
                                        (None, idx)
                                        if (oki is None)
                                        else (
                                            lambda ok2, nenv:
                                                (
                                                    (None, nenv)
                                                    if (ok2 is None)
                                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                )
                                        )(*(xaire_bind_dsts_loop(dsts, [al_at(dv, idx)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                    )
                            )(*(xaire_resolve_idx(nth(1, vals), al_len(dv), "h.str.byte")))))
                    )(*(xaire_deref(nth(0, vals), dgen)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.str.byte")) else ((
        lambda ok, vals:
            (
                (None, vals)
                if (ok is None)
                else (
                    lambda okd, dvals:
                        ((None, dvals) if (okd is None) else ((None, [sym("trap"), "type", "h.str.cat expects strings"]) if (not al_truthy(xaire_all_strs_p(dvals))) else (
                            lambda res:
                                (
                                    lambda ok2, nenv:
                                        (
                                            (None, nenv)
                                            if (ok2 is None)
                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                        )
                                )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                        )(xaire_wrap_arena(bytes_concat(dvals), astk))))
                )(*(xaire_deref_list(vals, dgen, None)))
            )
    )(*(xaire_eval_ops(args, env, mdata, vt))) if al_equal(__xar_k, sym("h.str.cat")) else (None, [sym("trap"), "user", ("unsupported instruction: " + op)]))))))(head(inst)))

# AIR-H map get/put, `h.rev.reuse`, struct construction/access and closure creation.
# local
# !caps: (!io !try)
def xaire_exec_h_map_struct(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_inst_ctx((lambda __xar_k: ((
        (None, [sym("trap"), "arity", "h.map.get expects 2 args"])
        if (xaire_list_len(args) < 2)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okd, dm:
                            (
                                (None, dm)
                                if (okd is None)
                                else (
                                    lambda okc, err:
                                        (
                                            (None, err)
                                            if (okc is None)
                                            else (
                                                lambda okd2, dk:
                                                    ((None, dk) if (okd2 is None) else ((None, [sym("trap"), "type", "h.map.get expects map"]) if (not mapp(dm)) else (
                                                        lambda ok2, nenv:
                                                            (
                                                                (None, nenv)
                                                                if (ok2 is None)
                                                                else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                            )
                                                    )(*(xaire_bind_dsts_loop(
                                                            dsts,
                                                            [xaire_map_get_key(dm, dk, mem)],
                                                            env,
                                                            facts,
                                                            chkf,
                                                            dgen,
                                                            mem,
                                                            al_at(fn, 1)
                                                        )))))
                                            )(*(xaire_deref(nth(1, vals), dgen)))
                                        )
                                )(*(xaire_check_no_dead_wl([nth(1, vals)], dgen, xaire_st_agen(st))))
                            )
                    )(*(xaire_deref(nth(0, vals), dgen)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.map.get")) else ((
        (None, [sym("trap"), "arity", (op + " expects 3 args")])
        if (xaire_list_len(args) < 3)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okd, dm:
                            (
                                (None, dm)
                                if (okd is None)
                                else (
                                    lambda okc, err:
                                        (
                                            (None, err)
                                            if (okc is None)
                                            else (
                                                lambda okd2, dk:
                                                    ((None, dk) if (okd2 is None) else ((None, [sym("trap"), "type", (op + " expects map")]) if (not mapp(dm)) else (
                                                        lambda res:
                                                            (
                                                                lambda ok2, nenv:
                                                                    (
                                                                        (None, nenv)
                                                                        if (ok2 is None)
                                                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                    )
                                                            )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                    )(xaire_wrap_arena(xaire_map_put_key(dm, dk, nth(2, vals), mem), astk))))
                                            )(*(xaire_deref(nth(1, vals), dgen)))
                                        )
                                )(*(xaire_check_no_dead_wl([nth(1, vals)], dgen, xaire_st_agen(st))))
                            )
                    )(*(xaire_deref(nth(0, vals), dgen)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.map.put")) or al_equal(__xar_k, sym("h.map.put.reuse")) else ((
        (None, [sym("trap"), "arity", "h.rev.reuse expects 1 or 2 args"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda tail_2:
                            (
                                lambda okr, revl:
                                    (
                                        (None, revl)
                                        if (okr is None)
                                        else (
                                            lambda res:
                                                (
                                                    lambda ok2, nenv:
                                                        (
                                                            (None, nenv)
                                                            if (ok2 is None)
                                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                        )
                                                )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                        )(xaire_wrap_arena(revl, astk))
                                    )
                            )(*(xaire_rev_append_deref(nth(0, vals), tail_2, dgen, mem)))
                    )((nth(1, vals) if (xaire_list_len(vals) >= 2) else None))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.rev.reuse")) else ((
        lambda has_k:
            (
                lambda kname:
                    (
                        lambda fargs:
                            (
                                lambda ok, vals:
                                    (
                                        (None, vals)
                                        if (ok is None)
                                        else (
                                            lambda res:
                                                (
                                                    lambda ok2, nenv:
                                                        (
                                                            (None, nenv)
                                                            if (ok2 is None)
                                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                        )
                                                )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                        )(xaire_wrap_arena(xaire_mk_struct(kname, vals), astk))
                                    )
                            )(*(xaire_eval_ops(fargs, env, mdata, vt)))
                    )((tail(args) if al_truthy(has_k) else args))
            )((nth(1, nth(0, args)) if al_truthy(has_k) else "vec"))
    )((pairp(args) and al_eq(head(nth(0, args)), sym("imm-kind")))) if al_equal(__xar_k, sym("h.struct.new")) else ((
        lambda has_k:
            (
                lambda kname:
                    (
                        lambda rem:
                            (
                                (None, [sym("trap"), "arity", "h.struct.get expects struct and index"])
                                if (xaire_list_len(rem) < 2)
                                else (
                                    lambda ok, vals:
                                        (
                                            (None, vals)
                                            if (ok is None)
                                            else (
                                                lambda okd, ds:
                                                    (
                                                        (None, ds)
                                                        if (okd is None)
                                                        else (
                                                            lambda idx:
                                                                ((None, [sym("trap"), "type", "h.struct.get expects int index"]) if (idx is None) else ((
                                                                    (None, [sym("trap"), "type", ("h.struct.get kind mismatch: expected " + kname)])
                                                                    if ((not (kname is None)) and (not al_equal(kname, nth(1, ds))))
                                                                    else (
                                                                        lambda fs:
                                                                            (
                                                                                (None, [sym("trap"), "bounds", "h.struct.get index out of bounds"])
                                                                                if ((idx < 0) or (idx >= xaire_list_len(fs)))
                                                                                else (
                                                                                    lambda ok2, nenv:
                                                                                        (
                                                                                            (None, nenv)
                                                                                            if (ok2 is None)
                                                                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                                        )
                                                                                )(*(xaire_bind_dsts_loop(dsts, [nth(idx, fs)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                                            )
                                                                    )(nth(2, ds))
                                                                ) if al_truthy(xaire_tag_head_p(ds, sym("xaire-struct"))) else ((
                                                                    (None, [sym("trap"), "bounds", "h.struct.get index out of bounds"])
                                                                    if ((idx < 0) or (idx >= al_len(ds)))
                                                                    else (
                                                                        lambda ok2, nenv:
                                                                            (
                                                                                (None, nenv)
                                                                                if (ok2 is None)
                                                                                else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                            )
                                                                    )(*(xaire_bind_dsts_loop(dsts, [al_vec_ref(ds, idx)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                                ) if vecp(ds) else (None, [sym("trap"), "type", "h.struct.get expects struct or vec"]))))
                                                        )(xaire_unwrap_strict_int(nth(1, vals)))
                                                    )
                                            )(*(xaire_deref(nth(0, vals), dgen)))
                                        )
                                )(*(xaire_eval_ops(rem, env, mdata, vt)))
                            )
                    )((tail(args) if al_truthy(has_k) else args))
            )((nth(1, nth(0, args)) if al_truthy(has_k) else None))
    )((pairp(args) and al_eq(head(nth(0, args)), sym("imm-kind")))) if al_equal(__xar_k, sym("h.struct.get")) else ((
        (None, [sym("trap"), "arity", "h.clo.new expects closure fn name"])
        if ((xaire_list_len(args) < 1) or (nth(1, nth(0, args)) is None))
        else (
            lambda cname:
                (
                    lambda ok, caps:
                        (
                            (None, caps)
                            if (ok is None)
                            else (
                                lambda clo:
                                    (
                                        lambda res:
                                            (
                                                lambda ok2, nenv:
                                                    (
                                                        (None, nenv)
                                                        if (ok2 is None)
                                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                    )
                                            )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                    )(xaire_wrap_arena(clo, astk))
                            )((
                                    [sym("xaire-clo"), al_sub(cname, 7, al_len(cname)), caps, sym("builtin")]
                                    if (stringp(cname) and (al_len(cname) > 7) and al_equal(al_sub(cname, 0, 7), "__xa_b_"))
                                    else xaire_mk_clo(cname, caps)
                                ))
                        )
                )(*(xaire_eval_ops(tail(args), env, mdata, vt)))
        )(nth(1, nth(0, args)))
    ) if al_equal(__xar_k, sym("h.clo.new")) else (None, [sym("trap"), "user", ("unsupported instruction: " + op)]))))))))(head(inst)))

# AIR-H catch frames, generational arena enter/exit with evacuation, and `h.fuel` accounting.
# local
# !caps: (!io !try)
def xaire_exec_h_region(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_inst_ctx((lambda __xar_k: ((
        (None, [sym("trap"), "arity", "h.catch.enter expects handler block"])
        if ((xaire_list_len(args) < 1) or (not al_eq(head(nth(0, args)), sym("blk-ref"))))
        else (
            lambda bref:
                (
                    lambda hname:
                        (
                            lambda harg_ops:
                                (
                                    lambda ok, hargs:
                                        (
                                            (None, hargs)
                                            if (ok is None)
                                            else (
                                                lambda nenv:
                                                    (
                                                        lambda cf:
                                                            (
                                                                lambda nkstk:
                                                                    (True, [
                                                                        fn,
                                                                        blk,
                                                                        al_wrap((pc + 1)),
                                                                        nenv,
                                                                        st[4],
                                                                        nkstk,
                                                                        astk,
                                                                        ngen,
                                                                        dgen,
                                                                        st[9],
                                                                        mem,
                                                                        st[11],
                                                                        st[12],
                                                                        (st[13] - 1),
                                                                        (st[14] + 1),
                                                                        mdata,
                                                                        fmap,
                                                                        chkf,
                                                                        st[18],
                                                                        st[19],
                                                                        st[20],
                                                                        st[21]
                                                                    ])
                                                            )(cons(cf, xaire_st_kstk(st)))
                                                    )([xaire_st_cfid(st), fn, hname, nenv, xaire_list_len(astk), hargs, xaire_st_cur_clo(st)])
                                            )(xaire_save_result_count(env, sym("xaire-catch-results"), hname, None))
                                        )
                                )(*(xaire_eval_ops(harg_ops, env, mdata, vt)))
                        )(nth(2, bref))
                )(nth(1, bref))
        )(nth(0, args))
    ) if al_equal(__xar_k, sym("h.catch.enter")) else ((
        lambda kstk:
            (
                (None, [sym("trap"), "user", "h.catch.exit without active catch frame in current call"])
                if ((kstk is None) or (not al_num_eq(nth(0, head(kstk)), xaire_st_cfid(st))))
                else (
                    lambda ok, vals:
                        (
                            (None, vals)
                            if (ok is None)
                            else (
                                lambda ok2, nenv:
                                    (
                                        (None, nenv)
                                        if (ok2 is None)
                                        else (True, [
                                            fn,
                                            blk,
                                            al_wrap((pc + 1)),
                                            xaire_save_result_count(nenv, sym("xaire-catch-results"), nth(2, head(kstk)), xaire_result_count_attr(nth(6, inst), args, env)),
                                            st[4],
                                            tail(kstk),
                                            astk,
                                            ngen,
                                            dgen,
                                            st[9],
                                            mem,
                                            st[11],
                                            st[12],
                                            (st[13] - 1),
                                            (st[14] + 1),
                                            mdata,
                                            fmap,
                                            chkf,
                                            st[18],
                                            st[19],
                                            st[20],
                                            st[21]
                                        ])
                                    )
                            )(*((
                                    (True, env)
                                    if (dsts is None)
                                    else xaire_bind_dsts_loop(dsts, vals, env, facts, chkf, dgen, mem, al_at(fn, 1))
                                )))
                        )
                )(*(xaire_eval_ops(args, env, mdata, vt)))
            )
    )(xaire_st_kstk(st)) if al_equal(__xar_k, sym("h.catch.exit")) else ((
        (None, [sym("trap"), "user", "with-arena nesting depth exceeded"])
        if (xaire_task_arena_depth(astk, st[4], st[12]) >= 64)
        else (
            lambda nastk:
                (True, [
                    fn,
                    blk,
                    al_wrap((pc + 1)),
                    env,
                    st[4],
                    st[5],
                    nastk,
                    (ngen + 1),
                    dgen,
                    st[9],
                    mem,
                    st[11],
                    st[12],
                    (st[13] - 1),
                    (st[14] + 1),
                    mdata,
                    fmap,
                    chkf,
                    st[18],
                    st[19],
                    st[20],
                    st[21]
                ])
        )(cons(cons(ngen, xaire_st_cfid(st)), astk))
    ) if al_equal(__xar_k, sym("h.arena.enter")) else ((
        (None, [sym("trap"), "user", "h.arena.exit without active arena in current frame"])
        if ((astk is None) or (not al_num_eq(tail(head(astk)), xaire_st_cfid(st))))
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda cur_gen:
                            (
                                lambda rest_astk:
                                    (
                                        lambda outer_gen:
                                            (
                                                lambda evst:
                                                    (
                                                        lambda oke, eres:
                                                            (
                                                                (None, eres)
                                                                if (oke is None)
                                                                else (
                                                                    lambda evac_vals:
                                                                        (
                                                                            lambda nev:
                                                                                (
                                                                                    lambda nmem:
                                                                                        (
                                                                                            lambda nhp:
                                                                                                (
                                                                                                    lambda nagen:
                                                                                                        (
                                                                                                            lambda nasize:
                                                                                                                (
                                                                                                                    lambda ndgen:
                                                                                                                        (
                                                                                                                            lambda count:
                                                                                                                                (
                                                                                                                                    lambda renv:
                                                                                                                                        (
                                                                                                                                            lambda ok2, nenv:
                                                                                                                                                (
                                                                                                                                                    (None, nenv)
                                                                                                                                                    if (ok2 is None)
                                                                                                                                                    else (True, [
                                                                                                                                                        fn,
                                                                                                                                                        blk,
                                                                                                                                                        al_wrap((pc + 1)),
                                                                                                                                                        nenv,
                                                                                                                                                        st[4],
                                                                                                                                                        st[5],
                                                                                                                                                        rest_astk,
                                                                                                                                                        ngen,
                                                                                                                                                        ndgen,
                                                                                                                                                        nagen,
                                                                                                                                                        nmem,
                                                                                                                                                        nhp,
                                                                                                                                                        st[12],
                                                                                                                                                        (st[13] - 1),
                                                                                                                                                        (st[14] + 1),
                                                                                                                                                        mdata,
                                                                                                                                                        fmap,
                                                                                                                                                        chkf,
                                                                                                                                                        st[18],
                                                                                                                                                        st[19],
                                                                                                                                                        nasize,
                                                                                                                                                        st[21]
                                                                                                                                                    ])
                                                                                                                                                )
                                                                                                                                        )(*(xaire_bind_dsts_loop(dsts, evac_vals, renv, facts, chkf, ndgen, nmem, al_at(fn, 1))))
                                                                                                                                )((
                                                                                                                                        xaire_save_result_count(env, sym("xaire-call-results"), nth(0, head(dsts)), count)
                                                                                                                                        if (pairp(dsts) and pairp(tail(dsts)))
                                                                                                                                        else env
                                                                                                                                    ))
                                                                                                                        )(xaire_result_count_attr(nth(6, inst), args, env))
                                                                                                                )(map_put(dgen, cur_gen, True))
                                                                                                        )(nth(3, nev))
                                                                                                )(nth(2, nev))
                                                                                        )(nth(1, nev))
                                                                                )(nth(0, nev))
                                                                        )(tail(eres))
                                                                )(head(eres))
                                                            )
                                                    )(*(xaire_evacuate_list(vals, dgen, outer_gen, evst, None)))
                                            )([mem, xaire_st_hp(st), xaire_st_agen(st), xaire_st_asize(st)])
                                    )((0 if (rest_astk is None) else head(head(rest_astk))))
                            )(tail(astk))
                    )(head(head(astk)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.arena.exit")) else ((
        lambda ok1, amt:
            ((None, amt) if (ok1 is None) else ((None, [sym("trap"), "bounds", "h.fuel negative amount"]) if (amt < 0) else (
                lambda cost:
                    (
                        lambda nf:
                            (
                                (None, [sym("trap"), "fuel", "h.fuel exhausted"])
                                if (nf < 0)
                                else (True, [
                                    fn,
                                    blk,
                                    al_wrap((pc + 1)),
                                    env,
                                    st[4],
                                    st[5],
                                    astk,
                                    ngen,
                                    dgen,
                                    st[9],
                                    mem,
                                    st[11],
                                    st[12],
                                    nf,
                                    (st[14] + cost),
                                    mdata,
                                    fmap,
                                    chkf,
                                    st[18],
                                    st[19],
                                    st[20],
                                    st[21]
                                ])
                            )
                    )((xaire_st_fuel(st) - cost))
            )((amt if (amt > 0) else 1))))
    )(*((
            (True, 1)
            if (args is None)
            else (
                lambda okv, fv:
                    (
                        (None, fv)
                        if (okv is None)
                        else (
                            lambda iv:
                                ((True, iv) if numberp(iv) else (None, [sym("trap"), "type", "h.fuel expects integer amount"]))
                        )(xaire_unwrap_strict_int(fv))
                    )
            )(*(xaire_eval_op(nth(0, args), env, mdata, vt)))
        ))) if al_equal(__xar_k, sym("h.fuel")) else (None, [sym("trap"), "user", ("unsupported instruction: " + op)])))))))(head(inst)))

# AIR-H `h.case` dispatch and the `call`/`call.clo`/`call.ext`/`call.rt`/`h.mv.call` call family.
# local
# !caps: (!io !try)
def xaire_exec_h_calls(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_inst_ctx((lambda __xar_k: ((
        (None, [sym("trap"), "arity", "h.case expects scrutinee"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, v0:
                (
                    (None, v0)
                    if (ok is None)
                    else (
                        lambda okd, dv:
                            (
                                (None, dv)
                                if (okd is None)
                                else (
                                    lambda bref:
                                        (
                                            (None, [sym("trap"), "bounds", "h.case: no matching arm and no default"])
                                            if (bref is None)
                                            else xaire_jump_to_blk(st, fn, nth(1, bref), nth(2, bref))
                                        )
                                )(xaire_match_case_arms(dv, tail(args), dgen))
                            )
                    )(*(xaire_deref(v0, dgen)))
                )
        )(*(xaire_eval_op(nth(0, args), env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.case")) else ((
        (None, [sym("trap"), "arity", (op + " expects callee")])
        if ((xaire_list_len(args) < 1) or (nth(1, nth(0, args)) is None))
        else (
            lambda cname:
                (
                    lambda callee:
                        (
                            (None, [sym("trap"), "user", ("unknown function: " + cname)])
                            if (callee is None)
                            else (
                                lambda ok, vals:
                                    ((None, vals) if (ok is None) else xaire_exec_call(callee, vals, dsts, None, st))
                            )(*(xaire_eval_ops(tail(args), env, mdata, vt)))
                        )
                )(fmap.get(cname))
        )(nth(1, nth(0, args)))
    ) if al_equal(__xar_k, sym("call")) or al_equal(__xar_k, sym("call.u")) else ((
        (None, [sym("trap"), "arity", "call.clo expects closure"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                ((None, vals) if (ok is None) else xaire_exec_clo_call(head(vals), tail(vals), dsts, None, st))
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("call.clo")) else ((
        (None, [sym("trap"), "arity", (op + " expects (sym C_NAME) (i nfixed) metadata operands")])
        if ((xaire_list_len(args) < 2) or
            (not al_eq(head(nth(0, args)), sym("imm-sym"))) or
            (not al_eq(head(nth(1, args)), sym("imm-i"))) or
            (nth(1, nth(1, args)) < 0))
        else (
            lambda cname:
                (None, [sym("trap"), "cap", (op + " not supported in alien-air-eval interpreter: " + cname)])
        )(nth(1, nth(0, args)))
    ) if al_equal(__xar_k, sym("call.ext")) or al_equal(__xar_k, sym("call.ext.raw")) else ((
        (None, [sym("trap"), "arity", "call.rt expects runtime fn"])
        if ((xaire_list_len(args) < 1) or (nth(1, nth(0, args)) is None))
        else (
            lambda rname, cfn:
                (
                    lambda ok, vals:
                        ((None, vals) if (ok is None) else (xaire_exec_call(cfn, vals, dsts, None, st) if (not (cfn is None)) else ((
                            (None, [sym("trap"), "arity", "rt_b_funcall expects closure"])
                            if (xaire_list_len(vals) < 1)
                            else xaire_exec_clo_call(head(vals), tail(vals), dsts, None, st)
                        ) if al_equal(rname, "rt_b_funcall") else ((
                            (None, [sym("trap"), "arity", "rt_b_apply expects closure and args"])
                            if (xaire_list_len(vals) < 2)
                            else (
                                lambda oka, fargs:
                                    ((None, fargs) if (oka is None) else xaire_exec_clo_call(head(vals), fargs, dsts, None, st))
                            )(*(xaire_flatten_apply_args(tail(vals), dgen, mem, None)))
                        ) if al_equal(rname, "rt_b_apply") else (xaire_exec_write_stdout(vals, dsts, None, st) if al_equal(rname, "rt_b_write_stdout") else (xaire_exec_xa_try(vals, dsts, None, st) if al_equal(rname, "rt_b_xa_try") else (xaire_exec_map_fold(vals, dsts, None, st) if al_equal(rname, "rt_b_map_fold") else (xaire_exec_force(vals, dsts, None, st) if al_equal(rname, "rt_b_force") else (xaire_exec_vec_set_or_put(rname, vals, dsts, None, st) if (al_equal(rname, "rt_b_vec_set") or
                            al_equal(rname, "rt_fbip_vec_set") or
                            al_equal(rname, "rt_b_put")) else (
                            lambda okr, rvals:
                                (
                                    (None, rvals)
                                    if (okr is None)
                                    else (
                                        lambda ok2, nenv:
                                            (
                                                (None, nenv)
                                                if (ok2 is None)
                                                else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                            )
                                    )(*(xaire_bind_dsts_loop(dsts, rvals, env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                )
                        )(*(xaire_call_rt(rname, vals, st))))))))))))
                )(*(xaire_eval_ops(tail(args), env, mdata, vt)))
        )(nth(1, nth(0, args)), fmap.get(nth(1, nth(0, args))))
    ) if al_equal(__xar_k, sym("call.rt")) else ((
        (None, [sym("trap"), "arity", "h.mv.call expects target"])
        if (xaire_list_len(args) < 1)
        else (
            lambda a0:
                (
                    (
                        lambda cname:
                            (
                                lambda callee:
                                    (
                                        (None, [sym("trap"), "user", ("h.mv.call unknown fn: " + cname)])
                                        if (callee is None)
                                        else (
                                            lambda ok, vals:
                                                ((None, vals) if (ok is None) else xaire_exec_call(callee, vals, dsts, None, st))
                                        )(*(xaire_eval_ops(tail(args), env, mdata, vt)))
                                    )
                            )(fmap.get(cname))
                    )(nth(1, a0))
                    if (al_eq(head(a0), sym("imm-sym")) or al_eq(head(a0), sym("imm-str")))
                    else (
                        lambda ok, vals:
                            ((None, vals) if (ok is None) else xaire_exec_clo_call(head(vals), tail(vals), dsts, None, st))
                    )(*(xaire_eval_ops(args, env, mdata, vt)))
                )
        )(nth(0, args))
    ) if al_equal(__xar_k, sym("h.mv.call")) else (None, [sym("trap"), "user", ("unsupported instruction: " + op)]))))))))(head(inst)))

# AIR-L integer binary/overflow/unary ops, integer comparisons, `l.select` and width conversions.
# local
# !caps: (!io !try)
def xaire_exec_l_int(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_inst_ctx((lambda __xar_k: ((
        (None, [sym("trap"), "arity", (op + " expects 2 args")])
        if (xaire_list_len(args) < 2)
        else (
            lambda w:
                (
                    lambda ok, vals:
                        (
                            (None, vals)
                            if (ok is None)
                            else (
                                lambda ok1, ia:
                                    (
                                        (None, ia)
                                        if (ok1 is None)
                                        else (
                                            lambda ok2, ib:
                                                (
                                                    (None, ib)
                                                    if (ok2 is None)
                                                    else (
                                                        lambda ok3, res:
                                                            (
                                                                (None, res)
                                                                if (ok3 is None)
                                                                else (
                                                                    lambda ok4, nenv:
                                                                        (
                                                                            (None, nenv)
                                                                            if (ok4 is None)
                                                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                        )
                                                                )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                            )
                                                    )(*(xaire_eval_l_int2(op, ia, ib, w)))
                                                )
                                        )(*(xaire_req_int(nth(1, vals), op)))
                                    )
                            )(*(xaire_req_int(nth(0, vals), op)))
                        )
                )(*(xaire_eval_ops(args, env, mdata, vt)))
        )((xaire_type_bits(nth(1, head(dsts))) if pairp(dsts) else 64))
    ) if al_equal(__xar_k, sym("l.add")) or al_equal(__xar_k, sym("l.sub")) or al_equal(__xar_k, sym("l.mul")) or al_equal(__xar_k, sym("l.and")) or al_equal(__xar_k, sym("l.or")) or al_equal(__xar_k, sym("l.xor")) or al_equal(__xar_k, sym("l.shl")) or al_equal(__xar_k, sym("l.shr")) or al_equal(__xar_k, sym("l.sar")) or al_equal(__xar_k, sym("l.sdiv")) or al_equal(__xar_k, sym("l.udiv")) or al_equal(__xar_k, sym("l.srem")) or al_equal(__xar_k, sym("l.urem")) or al_equal(__xar_k, sym("l.mulh")) or al_equal(__xar_k, sym("l.umulh")) or al_equal(__xar_k, sym("l.rotr32")) else ((
        (None, [sym("trap"), "arity", (op + " expects 2 args")])
        if (xaire_list_len(args) < 2)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda ok1, ia:
                            (
                                (None, ia)
                                if (ok1 is None)
                                else (
                                    lambda ok2, ib:
                                        (
                                            (None, ib)
                                            if (ok2 is None)
                                            else (
                                                lambda ok3, res:
                                                    (
                                                        (None, res)
                                                        if (ok3 is None)
                                                        else (
                                                            lambda ok4, nenv:
                                                                (
                                                                    (None, nenv)
                                                                    if (ok4 is None)
                                                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                )
                                                        )(*(xaire_bind_dsts_loop(dsts, res, env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                    )
                                            )(*(xaire_eval_l_ovf(op, ia, ib)))
                                        )
                                )(*(xaire_req_int(nth(1, vals), op)))
                            )
                    )(*(xaire_req_int(nth(0, vals), op)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("l.add.ovf")) or al_equal(__xar_k, sym("l.sub.ovf")) or al_equal(__xar_k, sym("l.mul.ovf")) or al_equal(__xar_k, sym("l.add.c")) or al_equal(__xar_k, sym("l.sub.c")) else ((
        (None, [sym("trap"), "arity", (op + " expects 1 arg")])
        if (xaire_list_len(args) < 1)
        else (
            lambda w:
                (
                    lambda ok, vals:
                        (
                            (None, vals)
                            if (ok is None)
                            else (
                                lambda ok1, a:
                                    (
                                        (None, a)
                                        if (ok1 is None)
                                        else (
                                            lambda rv:
                                                (
                                                    lambda res:
                                                        (
                                                            lambda ok2, nenv:
                                                                (
                                                                    (None, nenv)
                                                                    if (ok2 is None)
                                                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                )
                                                        )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                )(xaire_mk_int_typed(rv, (nth(1, head(dsts)) if pairp(dsts) else "i64")))
                                        )((xaire_int_wrap(xaire_u64_not(a, w), w) if al_equal(op, "l.not") else (xaire_int_wrap((0 - a), w) if al_equal(op, "l.neg") else (xaire_popcnt(a, w) if al_equal(op, "l.popcnt") else (xaire_clz64(a) if al_equal(op, "l.clz") else (xaire_ctz64(a) if al_equal(op, "l.ctz") else xaire_bswap(a, w)))))))
                                    )
                            )(*(xaire_req_int(nth(0, vals), op)))
                        )
                )(*(xaire_eval_ops(args, env, mdata, vt)))
        )((xaire_type_bits(nth(1, head(dsts))) if pairp(dsts) else 64))
    ) if al_equal(__xar_k, sym("l.not")) or al_equal(__xar_k, sym("l.neg")) or al_equal(__xar_k, sym("l.popcnt")) or al_equal(__xar_k, sym("l.clz")) or al_equal(__xar_k, sym("l.ctz")) or al_equal(__xar_k, sym("l.bswap")) else ((
        (None, [sym("trap"), "arity", (op + " expects 2 args")])
        if (xaire_list_len(args) < 2)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda ok1, ia:
                            (
                                (None, ia)
                                if (ok1 is None)
                                else (
                                    lambda ok2, ib:
                                        (
                                            (None, ib)
                                            if (ok2 is None)
                                            else (
                                                lambda res:
                                                    (
                                                        lambda ok3, nenv:
                                                            (
                                                                (None, nenv)
                                                                if (ok3 is None)
                                                                else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                            )
                                                    )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                            )(xaire_eval_l_cmp(op, ia, ib))
                                        )
                                )(*(xaire_req_int(nth(1, vals), op)))
                            )
                    )(*(xaire_req_int(nth(0, vals), op)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("l.eq")) or al_equal(__xar_k, sym("l.ne")) or al_equal(__xar_k, sym("l.lt")) or al_equal(__xar_k, sym("l.le")) or al_equal(__xar_k, sym("l.gt")) or al_equal(__xar_k, sym("l.ge")) or al_equal(__xar_k, sym("l.ult")) or al_equal(__xar_k, sym("l.ule")) or al_equal(__xar_k, sym("l.ugt")) or al_equal(__xar_k, sym("l.uge")) else ((
        (None, [sym("trap"), "arity", "l.select expects 3 args"])
        if (xaire_list_len(args) < 3)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda res:
                            (
                                lambda ok2, nenv:
                                    (
                                        (None, nenv)
                                        if (ok2 is None)
                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                    )
                            )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                    )((nth(1, vals) if al_truthy(xaire_b1_true_p(nth(0, vals))) else nth(2, vals)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("l.select")) else ((
        lambda dty:
            (
                lambda mr:
                    (
                        lambda mty:
                            (
                                lambda rem:
                                    (
                                        (None, [sym("trap"), "arity", (op + " expects 1 operand")])
                                        if (xaire_list_len(rem) < 1)
                                        else (
                                            lambda sty:
                                                (
                                                    lambda ok, vals:
                                                        (
                                                            (None, vals)
                                                            if (ok is None)
                                                            else (
                                                                lambda ok1, raw:
                                                                    (
                                                                        (None, raw)
                                                                        if (ok1 is None)
                                                                        else (
                                                                            lambda sw:
                                                                                (
                                                                                    lambda dw:
                                                                                        (
                                                                                            lambda rv:
                                                                                                (
                                                                                                    lambda res:
                                                                                                        (
                                                                                                            lambda ok2, nenv:
                                                                                                                (
                                                                                                                    (None, nenv)
                                                                                                                    if (ok2 is None)
                                                                                                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                                                                )
                                                                                                        )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                                                                )(xaire_mk_int_typed(rv, mty))
                                                                                        )((xaire_int_wrap(xaire_uwrap(raw, sw), dw) if al_equal(op, "l.zext") else (xaire_int_wrap(xaire_int_wrap(raw, sw), dw) if al_equal(op, "l.sext") else xaire_int_wrap(xaire_uwrap(raw, dw), dw))))
                                                                                )(xaire_type_bits(mty))
                                                                        )(xaire_type_bits(sty))
                                                                    )
                                                            )(*(xaire_req_int(nth(0, vals), op)))
                                                        )
                                                )(*(xaire_eval_ops(rem, env, mdata, vt)))
                                        )(xaire_op_val_type(head(rem), vt))
                                    )
                            )(tail(mr))
                    )(head(mr))
            )(xaire_extract_mty_and_rest(args, dty))
    )((nth(1, head(dsts)) if pairp(dsts) else "i64")) if al_equal(__xar_k, sym("l.zext")) or al_equal(__xar_k, sym("l.sext")) or al_equal(__xar_k, sym("l.trunc")) else (None, [sym("trap"), "user", ("unsupported instruction: " + op)]))))))))(head(inst)))

# AIR-L `l.bitcast`, `l.val.bits` tagged-word hashing, `l.fix.word` and the float arithmetic/conversion ops.
# local
# !caps: (!io !try)
def xaire_exec_l_conv(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_inst_ctx((lambda __xar_k: ((
        lambda dty:
            (
                lambda mr:
                    (
                        lambda mty:
                            (
                                lambda rem:
                                    (
                                        (None, [sym("trap"), "arity", "l.bitcast expects 1 operand"])
                                        if (xaire_list_len(rem) < 1)
                                        else (
                                            lambda sty:
                                                (
                                                    lambda ok, vals:
                                                        (
                                                            (None, vals)
                                                            if (ok is None)
                                                            else (
                                                                lambda v0:
                                                                    (
                                                                        lambda okr, res:
                                                                            (
                                                                                (None, res)
                                                                                if (okr is None)
                                                                                else (
                                                                                    lambda ok2, nenv:
                                                                                        (
                                                                                            (None, nenv)
                                                                                            if (ok2 is None)
                                                                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                                        )
                                                                                )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                                            )
                                                                    )(*(((
                                                                            lambda oki, iv:
                                                                                ((None, iv) if (oki is None) else (True, xaire_mk_f64(xaire_bits_to_f64(iv))))
                                                                        )(*(xaire_req_int(v0, op))) if (al_equal(mty, "f64") and
                                                                            (al_equal(sty, "i64") or al_truthy(xaire_tag_head_p(v0, sym("xaire-i64"))))) else ((
                                                                            lambda okf, fv:
                                                                                ((None, fv) if (okf is None) else (True, xaire_mk_i64(xaire_f64_to_bits(fv))))
                                                                        )(*(xaire_req_f64(v0, op))) if (al_equal(mty, "i64") and
                                                                            (al_equal(sty, "f64") or al_truthy(xaire_tag_head_p(v0, sym("xaire-f64"))))) else ((
                                                                            lambda oki, iv:
                                                                                ((None, iv) if (oki is None) else (True, xaire_mk_f64(xaire_bits32_to_f64(iv))))
                                                                        )(*(xaire_req_int(v0, op))) if (al_equal(mty, "f32") and
                                                                            (al_equal(sty, "i32") or al_truthy(xaire_tag_head_p(v0, sym("xaire-i64"))))) else ((
                                                                            lambda okf, fv:
                                                                                ((None, fv) if (okf is None) else (True, xaire_mk_int_typed(xaire_f64_to_bits32(fv), "i32")))
                                                                        )(*(xaire_req_f64(v0, op))) if (al_equal(mty, "i32") and
                                                                            (al_equal(sty, "f32") or al_truthy(xaire_tag_head_p(v0, sym("xaire-f64"))))) else ((
                                                                            lambda oki, iv:
                                                                                ((None, iv) if (oki is None) else (True, xaire_mk_ptr(iv)))
                                                                        )(*(xaire_req_int(v0, op))) if (al_equal(mty, "ptr") and
                                                                            (al_equal(sty, "i64") or al_truthy(xaire_tag_head_p(v0, sym("xaire-i64"))))) else ((
                                                                            lambda oki, iv:
                                                                                ((None, iv) if (oki is None) else (True, xaire_mk_i64(iv)))
                                                                        )(*(xaire_req_int(v0, op))) if (al_equal(mty, "i64") and
                                                                            (al_equal(sty, "ptr") or al_truthy(xaire_tag_head_p(v0, sym("xaire-ptr"))))) else ((
                                                                            lambda okd, dv:
                                                                                ((None, dv) if (okd is None) else (True, xaire_mk_i64(xaire_val_to_word64(dv))))
                                                                        )(*(xaire_deref(v0, dgen))) if (al_equal(mty, "i64") and (al_equal(sty, "val") or (not al_truthy(xaire_raw_p(v0))))) else ((
                                                                            lambda oki, iv:
                                                                                ((None, iv) if (oki is None) else (True, xaire_word64_to_val(xaire_uwrap(iv, 64))))
                                                                        )(*(xaire_req_int(v0, op))) if (al_equal(mty, "val") and
                                                                            (al_equal(sty, "i64") or
                                                                                al_truthy(xaire_tag_head_p(v0, sym("xaire-i64"))) or
                                                                                al_truthy(xaire_tag_head_p(v0, sym("xaire-ptr"))))) else (True, v0)))))))))))
                                                            )(nth(0, vals))
                                                        )
                                                )(*(xaire_eval_ops(rem, env, mdata, vt)))
                                        )(xaire_op_val_type(head(rem), vt))
                                    )
                            )(tail(mr))
                    )(head(mr))
            )(xaire_extract_mty_and_rest(args, dty))
    )((nth(1, head(dsts)) if pairp(dsts) else "i64")) if al_equal(__xar_k, sym("l.bitcast")) else ((
        (None, [sym("trap"), "arity", "l.val.bits expects 1 operand"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okd, dv:
                            (
                                (None, dv)
                                if (okd is None)
                                else (
                                    lambda w64:
                                        (
                                            lambda ok2, nenv:
                                                (
                                                    (None, nenv)
                                                    if (ok2 is None)
                                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                )
                                        )(*(xaire_bind_dsts_loop(dsts, [xaire_mk_i64(w64)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                )((xaire_val_to_word64(dv) if (al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) or
                                        al_truthy(xaire_tag_head_p(dv, sym("xaire-ptr"))) or
                                        al_truthy(xaire_tag_head_p(dv, sym("xaire-i64"))) or
                                        al_truthy(xaire_tag_head_p(dv, sym("xaire-f64"))) or
                                        al_truthy(xaire_tag_head_p(dv, sym("xaire-b1"))) or
                                        (dv is None) or
                                        al_eq(dv, True) or
                                        al_truthy(xaire_fixnum_p(dv))) else (((xaire_str_hash56(("B:" + str(dv))) * 8) + 6) if numberp(dv) else (((xaire_str_hash56(("S:" + symbol_to_string(dv))) * 8) + 3) if symbolp(dv) else (((xaire_str_hash56(("T:" + dv)) * 8) + 2) if stringp(dv) else (((xaire_str_hash56(("C:" + format_sexp(dv))) * 8) + 4) if al_truthy(xaire_tag_head_p(dv, sym("xaire-clo"))) else (341 if al_truthy(xaire_tag_head_p(dv, sym("xaire-hamt-fallback"))) else (((xaire_str_hash56(("F:" + str(xaire_f64_to_bits(dv)))) * 8) + 5) if f64p(dv) else (((xaire_str_hash56(("P:" + xaire_format_val(dv))) * 8) + 1) if (pairp(dv) and (not al_truthy(xaire_raw_p(dv))) and (not al_truthy(xaire_special_val_p(dv)))) else (
                                        lambda okt, tg:
                                            (
                                                ((xaire_str_hash56(("V:" + xaire_format_val(dv))) * 8) + tg)
                                                if (al_truthy(okt) and numberp(tg) and (tg >= 1) and (tg <= 6))
                                                else 0
                                            )
                                    )(*(xaire_val_tag(dv, dgen, mem))))))))))))
                            )
                    )(*(xaire_deref(nth(0, vals), dgen)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("l.val.bits")) else ((
        (None, [sym("trap"), "arity", "l.fix.word expects 1 operand"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda oki, w:
                            (
                                (None, w)
                                if (oki is None)
                                else (
                                    lambda ok2, nenv:
                                        (
                                            (None, nenv)
                                            if (ok2 is None)
                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                        )
                                )(*(xaire_bind_dsts_loop(dsts, [xaire_fix_word_to_val(w)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                            )
                    )(*(xaire_req_int(nth(0, vals), op)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("l.fix.word")) else ((
        lambda d0ty:
            (
                lambda ok, vals:
                    (
                        (None, vals)
                        if (ok is None)
                        else (
                            lambda ok3, res:
                                (
                                    (None, res)
                                    if (ok3 is None)
                                    else (
                                        lambda ok4, nenv:
                                            (
                                                (None, nenv)
                                                if (ok4 is None)
                                                else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                            )
                                    )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                )
                        )(*(xaire_eval_l_float(op, vals, d0ty)))
                    )
            )(*(xaire_eval_ops(args, env, mdata, vt)))
    )((nth(1, head(dsts)) if pairp(dsts) else "f64")) if al_equal(__xar_k, sym("l.fadd")) or al_equal(__xar_k, sym("l.fsub")) or al_equal(__xar_k, sym("l.fmul")) or al_equal(__xar_k, sym("l.fdiv")) or al_equal(__xar_k, sym("l.fsqrt")) or al_equal(__xar_k, sym("l.ffloor")) or al_equal(__xar_k, sym("l.fceil")) or al_equal(__xar_k, sym("l.ftrunc")) or al_equal(__xar_k, sym("l.fma")) or al_equal(__xar_k, sym("l.fmsub")) or al_equal(__xar_k, sym("l.fmin")) or al_equal(__xar_k, sym("l.fmax")) or al_equal(__xar_k, sym("l.cvt.i64.f64")) or al_equal(__xar_k, sym("l.cvt.f64.i64")) or al_equal(__xar_k, sym("l.cvt.f32.f64")) or al_equal(__xar_k, sym("l.cvt.f64.f32")) or al_equal(__xar_k, sym("l.f16.widen")) or al_equal(__xar_k, sym("l.f16.narrow")) else (None, [sym("trap"), "user", ("unsupported instruction: " + op)]))))))(head(inst)))

# AIR-L float compare, cycle counter, closure self, CPU feature probe and raw pointer/word conversions.
# local
# !caps: (!io !try)
def xaire_exec_l_word(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_inst_ctx((lambda __xar_k: ((
        lambda has_p:
            (
                lambda pred:
                    (
                        lambda rem:
                            (
                                (None, [sym("trap"), "arity", "l.fcmp expects 2 float args"])
                                if (xaire_list_len(rem) < 2)
                                else (
                                    lambda ok, vals:
                                        (
                                            (None, vals)
                                            if (ok is None)
                                            else (
                                                lambda ok1, fa:
                                                    (
                                                        (None, fa)
                                                        if (ok1 is None)
                                                        else (
                                                            lambda ok2, fb:
                                                                (
                                                                    (None, fb)
                                                                    if (ok2 is None)
                                                                    else (
                                                                        lambda res:
                                                                            (
                                                                                lambda ok3, nenv:
                                                                                    (
                                                                                        (None, nenv)
                                                                                        if (ok3 is None)
                                                                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                                                    )
                                                                            )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                                                    )(xaire_mk_b1(xaire_fcmp(pred, fa, fb)))
                                                                )
                                                        )(*(xaire_req_f64(nth(1, vals), op)))
                                                    )
                                            )(*(xaire_req_f64(nth(0, vals), op)))
                                        )
                                )(*(xaire_eval_ops(rem, env, mdata, vt)))
                            )
                    )((tail(args) if al_truthy(has_p) else args))
            )((nth(1, head(args)) if al_truthy(has_p) else "eq"))
    )((pairp(args) and al_eq(head(head(args)), sym("imm-sym")))) if al_equal(__xar_k, sym("l.fcmp")) else ((
        lambda ok2, nenv:
            (
                (None, nenv)
                if (ok2 is None)
                else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
            )
    )(*(xaire_bind_dsts_loop(
            dsts,
            [xaire_mk_i64(xaire_st_cyc(st))],
            env,
            facts,
            chkf,
            dgen,
            mem,
            al_at(fn, 1)
        ))) if al_equal(__xar_k, sym("l.cycles")) else ((
        lambda cclo:
            (
                (None, [sym("trap"), "type", "l.clo.self called outside closure invocation"])
                if (cclo is None)
                else (
                    lambda ok2, nenv:
                        (
                            (None, nenv)
                            if (ok2 is None)
                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                        )
                )(*(xaire_bind_dsts_loop(dsts, [cclo], env, facts, chkf, dgen, mem, al_at(fn, 1))))
            )
    )(xaire_st_cur_clo(st)) if al_equal(__xar_k, sym("l.clo.self")) else ((
        (None, [sym("trap"), "arity", "l.cpu.has expects feature name"])
        if ((xaire_list_len(args) < 1) or (nth(1, nth(0, args)) is None))
        else (
            lambda feat:
                (
                    lambda ok2, nenv:
                        (
                            (None, nenv)
                            if (ok2 is None)
                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                        )
                )(*(xaire_bind_dsts_loop(
                        dsts,
                        [xaire_mk_b1(xaire_cpu_has_p(feat))],
                        env,
                        facts,
                        chkf,
                        dgen,
                        mem,
                        al_at(fn, 1)
                    )))
        )(nth(1, nth(0, args)))
    ) if al_equal(__xar_k, sym("l.cpu.has")) else ((
        (None, [sym("trap"), "arity", "l.ptr.to.i64 expects 1 operand"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda oki, iv:
                            (
                                (None, iv)
                                if (oki is None)
                                else (
                                    lambda ok2, nenv:
                                        (
                                            (None, nenv)
                                            if (ok2 is None)
                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                        )
                                )(*(xaire_bind_dsts_loop(dsts, [xaire_mk_i64(iv)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                            )
                    )(*(xaire_req_int(nth(0, vals), op)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("l.ptr.to.i64")) else ((
        (None, [sym("trap"), "arity", "l.i64.to.ptr expects 1 operand"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda oki, iv:
                            (
                                (None, iv)
                                if (oki is None)
                                else (
                                    lambda ok2, nenv:
                                        (
                                            (None, nenv)
                                            if (ok2 is None)
                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                        )
                                )(*(xaire_bind_dsts_loop(dsts, [xaire_mk_ptr(iv)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                            )
                    )(*(xaire_req_int(nth(0, vals), op)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("l.i64.to.ptr")) else ((
        (None, [sym("trap"), "arity", "l.ptr.add expects 2 operands"])
        if (xaire_list_len(args) < 2)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda okb, b:
                            (
                                (None, b)
                                if (okb is None)
                                else (
                                    lambda oko, off:
                                        (
                                            (None, off)
                                            if (oko is None)
                                            else (
                                                lambda ok2, nenv:
                                                    (
                                                        (None, nenv)
                                                        if (ok2 is None)
                                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                                    )
                                            )(*(xaire_bind_dsts_loop(dsts, [xaire_mk_ptr((b + off))], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                                        )
                                )(*(xaire_req_int(nth(1, vals), op)))
                            )
                    )(*(xaire_req_int(nth(0, vals), op)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("l.ptr.add")) else ((
        (None, [sym("trap"), "arity", "l.val.from.i64 expects 1 operand"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda oki, w:
                            (
                                (None, w)
                                if (oki is None)
                                else (
                                    lambda ok2, nenv:
                                        (
                                            (None, nenv)
                                            if (ok2 is None)
                                            else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                        )
                                )(*(xaire_bind_dsts_loop(
                                        dsts,
                                        [xaire_word64_to_val(xaire_uwrap(w, 64))],
                                        env,
                                        facts,
                                        chkf,
                                        dgen,
                                        mem,
                                        al_at(fn, 1)
                                    )))
                            )
                    )(*(xaire_req_int(nth(0, vals), op)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("l.val.from.i64")) else (None, [sym("trap"), "user", ("unsupported instruction: " + op)]))))))))))(head(inst)))

# AIR-L heap pointer/limit and frame pointer access, symbol addresses, `l.alloca`, icache flush,
# fences and the trapping `l.sys`.
# local
# !caps: (!io !try)
def xaire_exec_l_rt(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_inst_ctx((lambda __xar_k: ((
        lambda ok2, nenv:
            (
                (None, nenv)
                if (ok2 is None)
                else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
            )
    )(*(xaire_bind_dsts_loop(
            dsts,
            [xaire_mk_i64(xaire_st_hp(st))],
            env,
            facts,
            chkf,
            dgen,
            mem,
            al_at(fn, 1)
        ))) if al_equal(__xar_k, sym("l.hp.get")) else ((
        (None, [sym("trap"), "arity", "l.hp.set expects 1 operand"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda oki, nhp:
                            (
                                (None, nhp)
                                if (oki is None)
                                else (True, xaire_st_with_mem(
                                    st,
                                    al_wrap((pc + 1)),
                                    env,
                                    xaire_st_agen(st),
                                    mem,
                                    xaire_uwrap(nhp, 64),
                                    xaire_st_tc(st),
                                    1,
                                    xaire_st_asize(st)
                                ))
                            )
                    )(*(xaire_req_int(nth(0, vals), op)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("l.hp.set")) else ((
        lambda tc:
            (
                lambda hl0:
                    (
                        lambda hl:
                            (
                                lambda ok2, nenv:
                                    (
                                        (None, nenv)
                                        if (ok2 is None)
                                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                    )
                            )(*(xaire_bind_dsts_loop(dsts, [xaire_mk_i64(hl)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                    )((hl0 if numberp(hl0) else (lambda ne: (ne if numberp(ne) else 268500992))(tc.get(24))))
            )(tc.get(-1))
    )(xaire_st_tc(st)) if al_equal(__xar_k, sym("l.hl.get")) else ((
        (None, [sym("trap"), "arity", "l.hl.set expects 1 operand"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda oki, nhl:
                            (
                                (None, nhl)
                                if (oki is None)
                                else (
                                    lambda ntc:
                                        (True, xaire_st_with_mem(
                                            st,
                                            al_wrap((pc + 1)),
                                            env,
                                            xaire_st_agen(st),
                                            mem,
                                            xaire_st_hp(st),
                                            ntc,
                                            1,
                                            xaire_st_asize(st)
                                        ))
                                )(map_put(xaire_st_tc(st), -1, xaire_uwrap(nhl, 64)))
                            )
                    )(*(xaire_req_int(nth(0, vals), op)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("l.hl.set")) else ((
        lambda fp:
            (
                lambda ok2, nenv:
                    (
                        (None, nenv)
                        if (ok2 is None)
                        else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                    )
            )(*(xaire_bind_dsts_loop(dsts, [xaire_mk_i64(fp)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
    )((140737488355328 - ((1 + xaire_st_cfid(st)) * 64))) if al_equal(__xar_k, sym("l.fp.get")) else ((
        (None, [sym("trap"), "arity", "l.sym.addr expects (sym LABEL)"])
        if ((xaire_list_len(args) < 1) or
            (not al_eq(head(nth(0, args)), sym("imm-sym"))) or
            (not stringp(nth(1, nth(0, args)))))
        else (
            lambda sname:
                (
                    lambda addr:
                        (
                            lambda ok2, nenv:
                                (
                                    (None, nenv)
                                    if (ok2 is None)
                                    else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), nenv))
                                )
                        )(*(xaire_bind_dsts_loop(dsts, [xaire_mk_i64(addr)], env, facts, chkf, dgen, mem, al_at(fn, 1))))
                )((4194304 + (xaire_str_hash56(("SYM:" + sname)) * 8)))
        )(nth(1, nth(0, args)))
    ) if al_equal(__xar_k, sym("l.sym.addr")) else ((
        (None, [sym("trap"), "arity", "l.alloca expects 1 operand"])
        if (xaire_list_len(args) < 1)
        else (
            lambda a0:
                (
                    (None, [sym("trap"), "type", "l.alloca expects immediate integer size"])
                    if (not al_eq(head(a0), sym("imm-i")))
                    else (
                        lambda sz:
                            ((None, [sym("trap"), "bounds", "l.alloca size must be in 1..65536"]) if ((not numberp(sz)) or f64p(sz) or (sz < 1) or (sz > 65536)) else ((None, [sym("trap"), "fuel", "l.alloca fuel limit exhausted"]) if ((xaire_st_fuel(st) - 1) < 0) else (
                                lambda asz:
                                    (
                                        lambda tc:
                                            (
                                                lambda base:
                                                    (
                                                        lambda nsp:
                                                            (
                                                                lambda m1:
                                                                    (
                                                                        lambda ntc:
                                                                            (
                                                                                lambda res:
                                                                                    (
                                                                                        lambda ok2, nenv:
                                                                                            (
                                                                                                (None, nenv)
                                                                                                if (ok2 is None)
                                                                                                else (True, xaire_st_with_mem(
                                                                                                    st,
                                                                                                    al_wrap((pc + 1)),
                                                                                                    nenv,
                                                                                                    xaire_st_agen(st),
                                                                                                    m1,
                                                                                                    xaire_st_hp(st),
                                                                                                    ntc,
                                                                                                    1,
                                                                                                    xaire_st_asize(st)
                                                                                                ))
                                                                                            )
                                                                                    )(*(xaire_bind_dsts_loop(dsts, [res], env, facts, chkf, dgen, m1, al_at(fn, 1))))
                                                                            )(xaire_mk_ptr(base))
                                                                    )(map_put(tc, -2, nsp))
                                                            )(xaire_zero_mem_loop(mem, base, 0, asz))
                                                    )((base + asz))
                                            )(al_map_get_or(tc, -2, 536870912))
                                    )(xaire_st_tc(st))
                            )((al_div((sz + 15), 16) * 16))))
                    )(nth(1, a0))
                )
        )(nth(0, args))
    ) if al_equal(__xar_k, sym("l.alloca")) else ((
        (None, [sym("trap"), "arity", "l.icache.flush expects 2 operands"])
        if (xaire_list_len(args) < 2)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda ok0, _b:
                            (
                                (None, _b)
                                if (ok0 is None)
                                else (
                                    lambda ok1, _l:
                                        ((None, _l) if (ok1 is None) else (True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), env)))
                                )(*(xaire_req_int(nth(1, vals), op)))
                            )
                    )(*(xaire_req_int(nth(0, vals), op)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ) if al_equal(__xar_k, sym("l.icache.flush")) else ((True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), env)) if al_equal(__xar_k, sym("l.fence")) or al_equal(__xar_k, sym("l.spin-hint")) else ((
        lambda sname:
            (None, [sym("trap"), "cap", ("l.sys syscall not permitted in interpreter: " + sname)])
    )((nth(1, nth(0, args)) if (pairp(args) and stringp(nth(1, nth(0, args)))) else "")) if al_equal(__xar_k, sym("l.sys")) else (None, [sym("trap"), "user", ("unsupported instruction: " + op)]))))))))))))(head(inst)))

# Main instruction dispatcher: routes one AIR-H or AIR-L non-terminator instruction to its opcode-group
# handler, returning updated state or a trap (unknown opcodes trap as `user`).
# local
# !caps: (!io !try)
def xaire_exec_inst(inst: XaaeAnyList, st: XaaeState):
    __xar_case_k = head(inst)
    if al_equal(__xar_case_k, sym("h.const")) or al_equal(__xar_case_k, sym("h.null?")) or al_equal(__xar_case_k, sym("h.is")) or al_equal(__xar_case_k, sym("h.check")) or al_equal(__xar_case_k, sym("h.refine")):
        return xaire_exec_h_pred(inst, st)
    elif al_equal(__xar_case_k, sym("h.add")) or al_equal(__xar_case_k, sym("h.sub")) or al_equal(__xar_case_k, sym("h.mul")) or al_equal(__xar_case_k, sym("h.div")) or al_equal(__xar_case_k, sym("h.mod")) or al_equal(__xar_case_k, sym("h.fx.add")) or al_equal(__xar_case_k, sym("h.fx.sub")) or al_equal(__xar_case_k, sym("h.fx.mul")) or al_equal(__xar_case_k, sym("h.fx.div")) or al_equal(__xar_case_k, sym("h.fx.mod")) or al_equal(__xar_case_k, sym("h.fx.and")) or al_equal(__xar_case_k, sym("h.fx.or")) or al_equal(__xar_case_k, sym("h.fx.xor")) or al_equal(__xar_case_k, sym("h.fx.shl")) or al_equal(__xar_case_k, sym("h.fx.shr")) or al_equal(__xar_case_k, sym("h.lt")) or al_equal(__xar_case_k, sym("h.le")) or al_equal(__xar_case_k, sym("h.gt")) or al_equal(__xar_case_k, sym("h.ge")) or al_equal(__xar_case_k, sym("h.num.eq")) or al_equal(__xar_case_k, sym("h.fx.eq")) or al_equal(__xar_case_k, sym("h.fx.lt")) or al_equal(__xar_case_k, sym("h.fx.le")) or al_equal(__xar_case_k, sym("h.fx.gt")) or al_equal(__xar_case_k, sym("h.fx.ge")) or al_equal(__xar_case_k, sym("h.eq")) or al_equal(__xar_case_k, sym("h.ne")) or al_equal(__xar_case_k, sym("h.equal")) or al_equal(__xar_case_k, sym("h.f64.box")) or al_equal(__xar_case_k, sym("h.f64.unbox")) or al_equal(__xar_case_k, sym("h.cons")) or al_equal(__xar_case_k, sym("h.car")) or al_equal(__xar_case_k, sym("h.cdr")):
        return xaire_exec_h_arith(inst, st)
    elif al_equal(__xar_case_k, sym("h.vec.new")) or al_equal(__xar_case_k, sym("h.vec.len")) or al_equal(__xar_case_k, sym("h.vec.ref")):
        return xaire_exec_h_vec(inst, st)
    elif al_equal(__xar_case_k, sym("h.vec.set")) or al_equal(__xar_case_k, sym("h.vec.set.reuse")) or al_equal(__xar_case_k, sym("h.str.len")) or al_equal(__xar_case_k, sym("h.str.byte")) or al_equal(__xar_case_k, sym("h.str.cat")):
        return xaire_exec_h_vec_set_str(inst, st)
    elif al_equal(__xar_case_k, sym("h.map.get")) or al_equal(__xar_case_k, sym("h.map.put")) or al_equal(__xar_case_k, sym("h.map.put.reuse")) or al_equal(__xar_case_k, sym("h.rev.reuse")) or al_equal(__xar_case_k, sym("h.struct.new")) or al_equal(__xar_case_k, sym("h.struct.get")) or al_equal(__xar_case_k, sym("h.clo.new")):
        return xaire_exec_h_map_struct(inst, st)
    elif al_equal(__xar_case_k, sym("h.catch.enter")) or al_equal(__xar_case_k, sym("h.catch.exit")) or al_equal(__xar_case_k, sym("h.arena.enter")) or al_equal(__xar_case_k, sym("h.arena.exit")) or al_equal(__xar_case_k, sym("h.fuel")):
        return xaire_exec_h_region(inst, st)
    elif al_equal(__xar_case_k, sym("h.case")) or al_equal(__xar_case_k, sym("call")) or al_equal(__xar_case_k, sym("call.u")) or al_equal(__xar_case_k, sym("call.clo")) or al_equal(__xar_case_k, sym("call.ext")) or al_equal(__xar_case_k, sym("call.ext.raw")) or al_equal(__xar_case_k, sym("call.rt")) or al_equal(__xar_case_k, sym("h.mv.call")):
        return xaire_exec_h_calls(inst, st)
    elif al_equal(__xar_case_k, sym("l.add")) or al_equal(__xar_case_k, sym("l.sub")) or al_equal(__xar_case_k, sym("l.mul")) or al_equal(__xar_case_k, sym("l.and")) or al_equal(__xar_case_k, sym("l.or")) or al_equal(__xar_case_k, sym("l.xor")) or al_equal(__xar_case_k, sym("l.shl")) or al_equal(__xar_case_k, sym("l.shr")) or al_equal(__xar_case_k, sym("l.sar")) or al_equal(__xar_case_k, sym("l.sdiv")) or al_equal(__xar_case_k, sym("l.udiv")) or al_equal(__xar_case_k, sym("l.srem")) or al_equal(__xar_case_k, sym("l.urem")) or al_equal(__xar_case_k, sym("l.mulh")) or al_equal(__xar_case_k, sym("l.umulh")) or al_equal(__xar_case_k, sym("l.rotr32")) or al_equal(__xar_case_k, sym("l.add.ovf")) or al_equal(__xar_case_k, sym("l.sub.ovf")) or al_equal(__xar_case_k, sym("l.mul.ovf")) or al_equal(__xar_case_k, sym("l.add.c")) or al_equal(__xar_case_k, sym("l.sub.c")) or al_equal(__xar_case_k, sym("l.not")) or al_equal(__xar_case_k, sym("l.neg")) or al_equal(__xar_case_k, sym("l.popcnt")) or al_equal(__xar_case_k, sym("l.clz")) or al_equal(__xar_case_k, sym("l.ctz")) or al_equal(__xar_case_k, sym("l.bswap")) or al_equal(__xar_case_k, sym("l.eq")) or al_equal(__xar_case_k, sym("l.ne")) or al_equal(__xar_case_k, sym("l.lt")) or al_equal(__xar_case_k, sym("l.le")) or al_equal(__xar_case_k, sym("l.gt")) or al_equal(__xar_case_k, sym("l.ge")) or al_equal(__xar_case_k, sym("l.ult")) or al_equal(__xar_case_k, sym("l.ule")) or al_equal(__xar_case_k, sym("l.ugt")) or al_equal(__xar_case_k, sym("l.uge")) or al_equal(__xar_case_k, sym("l.select")) or al_equal(__xar_case_k, sym("l.zext")) or al_equal(__xar_case_k, sym("l.sext")) or al_equal(__xar_case_k, sym("l.trunc")):
        return xaire_exec_l_int(inst, st)
    elif al_equal(__xar_case_k, sym("l.bitcast")) or al_equal(__xar_case_k, sym("l.val.bits")) or al_equal(__xar_case_k, sym("l.fix.word")) or al_equal(__xar_case_k, sym("l.fadd")) or al_equal(__xar_case_k, sym("l.fsub")) or al_equal(__xar_case_k, sym("l.fmul")) or al_equal(__xar_case_k, sym("l.fdiv")) or al_equal(__xar_case_k, sym("l.fsqrt")) or al_equal(__xar_case_k, sym("l.ffloor")) or al_equal(__xar_case_k, sym("l.fceil")) or al_equal(__xar_case_k, sym("l.ftrunc")) or al_equal(__xar_case_k, sym("l.fma")) or al_equal(__xar_case_k, sym("l.fmsub")) or al_equal(__xar_case_k, sym("l.fmin")) or al_equal(__xar_case_k, sym("l.fmax")) or al_equal(__xar_case_k, sym("l.cvt.i64.f64")) or al_equal(__xar_case_k, sym("l.cvt.f64.i64")) or al_equal(__xar_case_k, sym("l.cvt.f32.f64")) or al_equal(__xar_case_k, sym("l.cvt.f64.f32")) or al_equal(__xar_case_k, sym("l.f16.widen")) or al_equal(__xar_case_k, sym("l.f16.narrow")):
        return xaire_exec_l_conv(inst, st)
    elif al_equal(__xar_case_k, sym("l.fcmp")) or al_equal(__xar_case_k, sym("l.cycles")) or al_equal(__xar_case_k, sym("l.clo.self")) or al_equal(__xar_case_k, sym("l.cpu.has")) or al_equal(__xar_case_k, sym("l.ptr.to.i64")) or al_equal(__xar_case_k, sym("l.i64.to.ptr")) or al_equal(__xar_case_k, sym("l.ptr.add")) or al_equal(__xar_case_k, sym("l.val.from.i64")):
        return xaire_exec_l_word(inst, st)
    elif al_equal(__xar_case_k, sym("l.hp.get")) or al_equal(__xar_case_k, sym("l.hp.set")) or al_equal(__xar_case_k, sym("l.hl.get")) or al_equal(__xar_case_k, sym("l.hl.set")) or al_equal(__xar_case_k, sym("l.fp.get")) or al_equal(__xar_case_k, sym("l.sym.addr")) or al_equal(__xar_case_k, sym("l.alloca")) or al_equal(__xar_case_k, sym("l.icache.flush")) or al_equal(__xar_case_k, sym("l.fence")) or al_equal(__xar_case_k, sym("l.spin-hint")) or al_equal(__xar_case_k, sym("l.sys")):
        return xaire_exec_l_rt(inst, st)
    elif al_equal(__xar_case_k, sym("l.alloc")) or al_equal(__xar_case_k, sym("l.alloc.fill")) or al_equal(__xar_case_k, sym("l.tag")) or al_equal(__xar_case_k, sym("l.addr")) or al_equal(__xar_case_k, sym("l.load")) or al_equal(__xar_case_k, sym("l.load.imm")) or al_equal(__xar_case_k, sym("l.load.vol")) or al_equal(__xar_case_k, sym("l.store")) or al_equal(__xar_case_k, sym("l.store.vol")) or al_equal(__xar_case_k, sym("l.loadx")) or al_equal(__xar_case_k, sym("l.storex")) or al_equal(__xar_case_k, sym("l.store.wb")) or al_equal(__xar_case_k, sym("l.memcpy")) or al_equal(__xar_case_k, sym("l.memset")) or al_equal(__xar_case_k, sym("l.tc.load")) or al_equal(__xar_case_k, sym("l.tc.store")) or al_equal(__xar_case_k, sym("l.load.acq")) or al_equal(__xar_case_k, sym("l.load.sc")) or al_equal(__xar_case_k, sym("l.store.rel")) or al_equal(__xar_case_k, sym("l.store.sc")) or al_equal(__xar_case_k, sym("l.cas")) or al_equal(__xar_case_k, sym("l.xchg")) or al_equal(__xar_case_k, sym("l.xadd")):
        return xaire_eval_l_mem(inst, st)
    elif al_equal(__xar_case_k, sym("v.load")) or al_equal(__xar_case_k, sym("v.store")) or al_equal(__xar_case_k, sym("v.add")) or al_equal(__xar_case_k, sym("v.sub")) or al_equal(__xar_case_k, sym("v.mul")) or al_equal(__xar_case_k, sym("v.div")) or al_equal(__xar_case_k, sym("v.sqrt")) or al_equal(__xar_case_k, sym("v.min")) or al_equal(__xar_case_k, sym("v.max")) or al_equal(__xar_case_k, sym("v.fma")) or al_equal(__xar_case_k, sym("v.sdot")) or al_equal(__xar_case_k, sym("v.f16.widen")) or al_equal(__xar_case_k, sym("v.f16.narrow")) or al_equal(__xar_case_k, sym("v.broadcast")) or al_equal(__xar_case_k, sym("v.cmpeq")) or al_equal(__xar_case_k, sym("v.cmpgt")) or al_equal(__xar_case_k, sym("v.movemask")) or al_equal(__xar_case_k, sym("v.reduce")) or al_equal(__xar_case_k, sym("v.or")) or al_equal(__xar_case_k, sym("v.and")) or al_equal(__xar_case_k, sym("v.xor")) or al_equal(__xar_case_k, sym("v.widen")) or al_equal(__xar_case_k, sym("v.extract")) or al_equal(__xar_case_k, sym("v.zeroupper")):
        return xaire_eval_simd(inst, st)
    else:
        return (None, [sym("trap"), "user", ("unsupported instruction: " + nth(2, inst))])

# Truncates excess multi-value results or pads missing slots with `nil` to match an exact target arity.
def xaire_fit_mv_vals(xs: XaaeAnyList, n: int, acc: XaaeAnyList) -> XaaeAnyList:
    if (n <= 0):
        return reverse(acc)
    elif (xs is None):
        return xaire_fit_mv_vals(None, (n - 1), cons(None, acc))
    else:
        return xaire_fit_mv_vals(tail(xs), (n - 1), cons(head(xs), acc))

# Pops any arenas owned by a returning call frame and marks their generations dead in `dead-gens`.
def xaire_drop_arenas_for_frame(astk: XaaeArenaStack, dgen: XaaeGenSet, cfid: int) -> tuple[XaaeArenaStack, XaaeGenSet]:
    if (pairp(astk) and al_num_eq(tail(head(astk)), cfid)):
        return xaire_drop_arenas_for_frame(tail(astk), map_put(dgen, head(head(astk)), True), cfid)
    else:
        return cons(astk, dgen)

# Resolves a `catch-result-count` attribute (literal count, prior `call`, `handler`, or `join`) for exact MV propagation.
def xaire_result_count_attr(attrs: XaaeAnyList, args: XaaeAnyList, env: XaaeEnvMap):
    if (attrs is None):
        return None
    else:
        a = head(attrs)
        if al_equal(head(a), "catch-result-count"):
            v = nth(1, a)
            if (numberp(v) and (not f64p(v)) and (v >= 0) and (v <= 8)):
                return v
            elif (al_equal(v, "call") and pairp(args) and al_eq(head(head(args)), sym("var"))):
                return xaire_read_result_count(env, sym("xaire-call-results"), nth(1, head(args)))
            elif (pairp(v) and pairp(tail(v)) and stringp(nth(1, v))):
                if al_equal(head(v), "handler"):
                    return xaire_read_result_count(env, sym("xaire-catch-results"), nth(1, v))
                elif al_equal(head(v), "join"):
                    return xaire_read_result_count(env, sym("xaire-join-results"), nth(1, v))
                else:
                    return None
            else:
                return None
        else:
            return xaire_result_count_attr(tail(attrs), args, env)

# Slices a returned value list down to the dynamic result count when fewer values were produced than static slots.
def xaire_take_result_count(vals: XaaeAnyList, count: Any) -> XaaeAnyList:
    n = xaire_list_len(vals)
    if ((count is None) or (count >= n)):
        return vals
    else:
        return xaire_fit_mv_vals(vals, count, None)

# Reads a `catch-result-handler` attribute on `ret` to forward the dynamic MV count delivered to that catch handler.
def xaire_ret_result_count(attrs: XaaeAnyList, env: XaaeEnvMap):
    if (attrs is None):
        return None
    else:
        a = head(attrs)
        if al_equal(head(a), "catch-result-handler"):
            handler = nth(1, a)
            if stringp(handler):
                return xaire_read_result_count(env, sym("xaire-catch-results"), handler)
            else:
                return None
        else:
            return xaire_ret_result_count(tail(attrs), env)

# Binds the terminator operands and interpreter state fields shared by `xaire-exec-term` and
# its extracted terminator handlers (expects `term` and `st` in scope).
# macro
def xaire_with_term_ctx(*body):
    return [sym("let*"), [[sym("op"), [sym("nth"), 1, sym("term")]], [sym("args"), [sym("nth"), 2, sym("term")]], [sym("fn"), [sym("xaire-st-fn"), sym("st")]], [sym("env"), [sym("xaire-st-env"), sym("st")]], [sym("vt"), [sym("at"), sym("fn"), 6]], [sym("dgen"), [sym("xaire-st-dgen"), sym("st")]], [sym("mem"), [sym("xaire-st-mem"), sym("st")]], [sym("chkf"), [sym("xaire-st-chkf"), sym("st")]], [sym("mdata"), [sym("xaire-st-data"), sym("st")]], [sym("fmap"), [sym("xaire-st-fmap"), sym("st")]]], *body]

# `ret` terminator: forwards dynamic MV counts, applies frame return guards and resumes the
# caller frame (dropping its catches and arenas) or finishes the program.
# local
# !caps: (!io !try)
def xaire_term_ret(term: XaaeAnyList, st: XaaeState):
    return xaire_with_term_ctx((
        lambda ok, vals:
            (
                (None, vals)
                if (ok is None)
                else (
                    lambda attrs:
                        (
                            lambda count:
                                (
                                    lambda rvals:
                                        (
                                            lambda cstk:
                                                (
                                                    (None, cons(sym("done"), xaire_reify_mem_list(rvals, mem, dgen, None)))
                                                    if (cstk is None)
                                                    else (
                                                        lambda fr:
                                                            (
                                                                lambda rgs:
                                                                    (
                                                                        xaire_return_rvals(rvals, None, True, st)
                                                                        if (al_eq(head(fr), sym("try-frame")) or al_eq(head(fr), sym("fold-frame")))
                                                                        else (
                                                                            lambda okrg, rvals1:
                                                                                ((None, rvals1) if (okrg is None) else ((None, cons(sym("done"), xaire_reify_mem_list(rvals1, mem, dgen, None))) if al_eq(head(fr), sym("root-rg")) else (
                                                                                    lambda rfn:
                                                                                        (
                                                                                            lambda rblk:
                                                                                                (
                                                                                                    lambda rpc:
                                                                                                        (
                                                                                                            lambda renv:
                                                                                                                (
                                                                                                                    lambda rdsts:
                                                                                                                        (
                                                                                                                            lambda rfid:
                                                                                                                                (
                                                                                                                                    lambda rclo:
                                                                                                                                        (
                                                                                                                                            lambda nkstk:
                                                                                                                                                (
                                                                                                                                                    lambda ad:
                                                                                                                                                        (
                                                                                                                                                            lambda nastk:
                                                                                                                                                                (
                                                                                                                                                                    lambda ndgen:
                                                                                                                                                                        (
                                                                                                                                                                            lambda rins:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda rfacts:
                                                                                                                                                                                        (
                                                                                                                                                                                            lambda ok2, nenv:
                                                                                                                                                                                                (
                                                                                                                                                                                                    (None, nenv)
                                                                                                                                                                                                    if (ok2 is None)
                                                                                                                                                                                                    else (True, [
                                                                                                                                                                                                        rfn,
                                                                                                                                                                                                        rblk,
                                                                                                                                                                                                        rpc,
                                                                                                                                                                                                        nenv,
                                                                                                                                                                                                        tail(cstk),
                                                                                                                                                                                                        nkstk,
                                                                                                                                                                                                        nastk,
                                                                                                                                                                                                        st[7],
                                                                                                                                                                                                        ndgen,
                                                                                                                                                                                                        st[9],
                                                                                                                                                                                                        mem,
                                                                                                                                                                                                        st[11],
                                                                                                                                                                                                        st[12],
                                                                                                                                                                                                        (st[13] - 1),
                                                                                                                                                                                                        (st[14] + 1),
                                                                                                                                                                                                        mdata,
                                                                                                                                                                                                        fmap,
                                                                                                                                                                                                        chkf,
                                                                                                                                                                                                        st[18],
                                                                                                                                                                                                        rfid,
                                                                                                                                                                                                        st[20],
                                                                                                                                                                                                        rclo
                                                                                                                                                                                                    ])
                                                                                                                                                                                                )
                                                                                                                                                                                        )(*((
                                                                                                                                                                                                (True, renv)
                                                                                                                                                                                                if (rdsts is None)
                                                                                                                                                                                                else xaire_bind_dsts_loop(
                                                                                                                                                                                                    rdsts,
                                                                                                                                                                                                    (xaire_fit_mv_vals(rvals1, xaire_list_len(rdsts), None) if al_truthy(nth(7, fr)) else rvals1),
                                                                                                                                                                                                    xaire_save_call_result_count(rdsts, rvals1, renv),
                                                                                                                                                                                                    rfacts,
                                                                                                                                                                                                    chkf,
                                                                                                                                                                                                    ndgen,
                                                                                                                                                                                                    mem,
                                                                                                                                                                                                    al_at(rfn, 1)
                                                                                                                                                                                                )
                                                                                                                                                                                            )))
                                                                                                                                                                                )(nth(4, rins))
                                                                                                                                                                        )(al_vec_ref(al_at(rblk, 3), al_wrap((rpc - 1))))
                                                                                                                                                                )(tail(ad))
                                                                                                                                                        )(head(ad))
                                                                                                                                                )(xaire_drop_arenas_for_frame(xaire_st_astk(st), dgen, xaire_st_cfid(st)))
                                                                                                                                        )(xaire_drop_catches_for_frame(xaire_st_kstk(st), rfid))
                                                                                                                                )(nth(6, fr))
                                                                                                                        )(nth(5, fr))
                                                                                                                )(nth(4, fr))
                                                                                                        )(nth(3, fr))
                                                                                                )(nth(2, fr))
                                                                                        )(nth(1, fr))
                                                                                )(nth(0, fr))))
                                                                        )(*(xaire_apply_frame_rgs(rgs, rvals, dgen, mem)))
                                                                    )
                                                            )(nth(8, fr))
                                                    )(head(cstk))
                                                )
                                        )(xaire_st_cstk(st))
                                )(xaire_take_result_count(vals, count))
                        )(al_or(xaire_result_count_attr(attrs, args, env), lambda: xaire_ret_result_count(attrs, env)))
                )(nth(3, term))
            )
    )(*(xaire_eval_ops(args, env, mdata, vt))))

# `tailcall.rt` terminator: rejects tail calls inside active catch/arena regions, then
# dispatches to a defined fn, closure helper or runtime routine in tail position.
# local
# !caps: (!io !try)
def xaire_term_tailcall_rt(term: XaaeAnyList, st: XaaeState):
    return xaire_with_term_ctx((
        (None, [sym("trap"), "arity", "tailcall.rt expects runtime fn"])
        if ((xaire_list_len(args) < 1) or (nth(1, nth(0, args)) is None))
        else (
            lambda cfid, kstk, astk, rg:
                (
                    (None, [sym("trap"), "user", "tailcall.rt illegal inside active catch or arena region"])
                    if ((pairp(kstk) and al_num_eq(nth(0, head(kstk)), cfid)) or
                        (pairp(astk) and al_num_eq(tail(head(astk)), cfid)))
                    else (
                        lambda rname, cfn, st1:
                            (
                                lambda ok, vals:
                                    ((None, vals) if (ok is None) else (xaire_exec_call(cfn, vals, None, True, st1) if (not (cfn is None)) else ((
                                        (None, [sym("trap"), "arity", "rt_b_funcall expects closure"])
                                        if (xaire_list_len(vals) < 1)
                                        else xaire_exec_clo_call(head(vals), tail(vals), None, True, st1)
                                    ) if al_equal(rname, "rt_b_funcall") else ((
                                        (None, [sym("trap"), "arity", "rt_b_apply expects closure and args"])
                                        if (xaire_list_len(vals) < 2)
                                        else (
                                            lambda oka, fargs:
                                                ((None, fargs) if (oka is None) else xaire_exec_clo_call(head(vals), fargs, None, True, st1))
                                        )(*(xaire_flatten_apply_args(tail(vals), dgen, mem, None)))
                                    ) if al_equal(rname, "rt_b_apply") else (xaire_exec_write_stdout(vals, None, True, st1) if al_equal(rname, "rt_b_write_stdout") else (xaire_exec_xa_try(vals, None, True, st1) if al_equal(rname, "rt_b_xa_try") else (xaire_exec_map_fold(vals, None, True, st1) if al_equal(rname, "rt_b_map_fold") else (xaire_exec_force(vals, None, True, st1) if al_equal(rname, "rt_b_force") else (xaire_exec_vec_set_or_put(rname, vals, None, True, st1) if (al_equal(rname, "rt_b_vec_set") or
                                        al_equal(rname, "rt_fbip_vec_set") or
                                        al_equal(rname, "rt_b_put")) else (
                                        lambda okr, rvals:
                                            ((None, rvals) if (okr is None) else xaire_return_rvals(rvals, None, True, st1))
                                    )(*(xaire_call_rt(rname, vals, st1))))))))))))
                            )(*(xaire_eval_ops(tail(args), env, mdata, vt)))
                    )(nth(1, nth(0, args)), fmap.get(nth(1, nth(0, args))), xaire_push_tail_rg(rg, st))
                )
        )(xaire_st_cfid(st), xaire_st_kstk(st), xaire_st_astk(st), xaire_term_retguard(nth(3, term)))
    ))

# `h.catch-ret` terminator: unwinds calls and arenas to the innermost catch frame, evacuates
# the values and enters its handler block with exact MV binding.
# local
# !caps: (!io !try)
def xaire_term_catch_ret(term: XaaeAnyList, st: XaaeState):
    return xaire_with_term_ctx((
        (None, [sym("trap"), "user", "h.catch-ret with no active catch frame"])
        if (xaire_st_kstk(st) is None)
        else (
            lambda ok, vals:
                (
                    (None, vals)
                    if (ok is None)
                    else (
                        lambda rvals:
                            (
                                lambda cf:
                                    (
                                        lambda nkstk:
                                            (
                                                lambda target_fid:
                                                    (
                                                        lambda target_fn:
                                                            (
                                                                lambda hname:
                                                                    (
                                                                        lambda senv:
                                                                            (
                                                                                lambda sadepth:
                                                                                    (
                                                                                        lambda extra:
                                                                                            (
                                                                                                lambda sclo:
                                                                                                    (
                                                                                                        lambda ncstk:
                                                                                                            (
                                                                                                                lambda outer_astk:
                                                                                                                    (
                                                                                                                        lambda nastk:
                                                                                                                            (
                                                                                                                                lambda ndgen:
                                                                                                                                    (
                                                                                                                                        lambda outer_gen:
                                                                                                                                            (
                                                                                                                                                lambda evst:
                                                                                                                                                    (
                                                                                                                                                        lambda oke, eres:
                                                                                                                                                            (
                                                                                                                                                                (None, eres)
                                                                                                                                                                if (oke is None)
                                                                                                                                                                else (
                                                                                                                                                                    lambda evac_vals:
                                                                                                                                                                        (
                                                                                                                                                                            lambda nev:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda nmem:
                                                                                                                                                                                        (
                                                                                                                                                                                            lambda nhp:
                                                                                                                                                                                                (
                                                                                                                                                                                                    lambda nagen:
                                                                                                                                                                                                        (
                                                                                                                                                                                                            lambda nasize:
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    lambda hblk:
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (None, [sym("trap"), "user", ("catch handler block not found: " + hname)])
                                                                                                                                                                                                                            if (hblk is None)
                                                                                                                                                                                                                            else (
                                                                                                                                                                                                                                lambda hparams:
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        lambda np:
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                lambda nv:
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        lambda ne:
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                lambda cand:
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        lambda bind_vals:
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                lambda henv:
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        lambda ok2, nenv:
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                (None, nenv)
                                                                                                                                                                                                                                                                                                if (ok2 is None)
                                                                                                                                                                                                                                                                                                else (True, [
                                                                                                                                                                                                                                                                                                    target_fn,
                                                                                                                                                                                                                                                                                                    hblk,
                                                                                                                                                                                                                                                                                                    0,
                                                                                                                                                                                                                                                                                                    nenv,
                                                                                                                                                                                                                                                                                                    ncstk,
                                                                                                                                                                                                                                                                                                    nkstk,
                                                                                                                                                                                                                                                                                                    nastk,
                                                                                                                                                                                                                                                                                                    st[7],
                                                                                                                                                                                                                                                                                                    ndgen,
                                                                                                                                                                                                                                                                                                    nagen,
                                                                                                                                                                                                                                                                                                    nmem,
                                                                                                                                                                                                                                                                                                    nhp,
                                                                                                                                                                                                                                                                                                    st[12],
                                                                                                                                                                                                                                                                                                    (st[13] - 1),
                                                                                                                                                                                                                                                                                                    (st[14] + 1),
                                                                                                                                                                                                                                                                                                    mdata,
                                                                                                                                                                                                                                                                                                    fmap,
                                                                                                                                                                                                                                                                                                    chkf,
                                                                                                                                                                                                                                                                                                    st[18],
                                                                                                                                                                                                                                                                                                    target_fid,
                                                                                                                                                                                                                                                                                                    nasize,
                                                                                                                                                                                                                                                                                                    sclo
                                                                                                                                                                                                                                                                                                ])
                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                    )(*(xaire_bind_params_loop(
                                                                                                                                                                                                                                                                                            hparams,
                                                                                                                                                                                                                                                                                            bind_vals,
                                                                                                                                                                                                                                                                                            henv,
                                                                                                                                                                                                                                                                                            chkf,
                                                                                                                                                                                                                                                                                            ndgen,
                                                                                                                                                                                                                                                                                            nmem,
                                                                                                                                                                                                                                                                                            (al_at(target_fn, 1) + ":" + hname)
                                                                                                                                                                                                                                                                                        )))
                                                                                                                                                                                                                                                                            )(xaire_save_result_count(senv, sym("xaire-catch-results"), hname, nv))
                                                                                                                                                                                                                                                                    )((None if al_num_eq(np, 0) else xaire_fit_mv_vals(cand, np, None)))
                                                                                                                                                                                                                                                            )((None if al_num_eq(np, 0) else (evac_vals if ((ne > 0) and al_num_eq(np, nv)) else (xaire_append(extra, evac_vals) if (ne > 0) else evac_vals))))
                                                                                                                                                                                                                                                    )(xaire_list_len(extra))
                                                                                                                                                                                                                                            )(xaire_list_len(evac_vals))
                                                                                                                                                                                                                                    )(xaire_list_len(hparams))
                                                                                                                                                                                                                            )(al_at(hblk, 2))
                                                                                                                                                                                                                        )
                                                                                                                                                                                                                )((al_at(target_fn, 4)).get(hname))
                                                                                                                                                                                                        )(nth(3, nev))
                                                                                                                                                                                                )(nth(2, nev))
                                                                                                                                                                                        )(nth(1, nev))
                                                                                                                                                                                )(nth(0, nev))
                                                                                                                                                                        )(tail(eres))
                                                                                                                                                                )(head(eres))
                                                                                                                                                            )
                                                                                                                                                    )(*(xaire_evacuate_list(rvals, dgen, outer_gen, evst, None)))
                                                                                                                                            )([mem, xaire_st_hp(st), xaire_st_agen(st), xaire_st_asize(st)])
                                                                                                                                    )((0 if (nastk is None) else head(head(nastk))))
                                                                                                                            )(tail(outer_astk))
                                                                                                                    )(head(outer_astk))
                                                                                                            )(xaire_unwind_arenas_to(xaire_st_astk(st), sadepth, dgen))
                                                                                                    )(xaire_unwind_cstk_to(xaire_st_cstk(st), target_fid))
                                                                                            )(nth(6, cf))
                                                                                    )(nth(5, cf))
                                                                            )(nth(4, cf))
                                                                    )(nth(3, cf))
                                                            )(nth(2, cf))
                                                    )(nth(1, cf))
                                            )(nth(0, cf))
                                    )(tail(xaire_st_kstk(st)))
                            )(head(xaire_st_kstk(st)))
                    )(xaire_take_result_count(vals, xaire_result_count_attr(nth(3, term), args, env)))
                )
        )(*(xaire_eval_ops(args, env, mdata, vt)))
    ))

# Main terminator dispatcher for `jump`, `br`, `switch`, `tailcall`/`tailcall.clo`, `trap`, `h.case` and
# `unreachable`, routing `ret`, `tailcall.rt` and `h.catch-ret` to their `xaire-term-*` handlers.
# local
# !caps: (!io !try)
def xaire_exec_term(term: XaaeAnyList, st: XaaeState):
    return xaire_with_term_ctx((lambda __xar_k: ((
        (None, [sym("trap"), "arity", "jump expects block ref"])
        if ((xaire_list_len(args) < 1) or (not al_eq(head(nth(0, args)), sym("blk-ref"))))
        else (
            lambda bref:
                (
                    lambda bname:
                        (
                            lambda bargs:
                                (
                                    lambda attrs:
                                        (
                                            lambda count:
                                                (
                                                    lambda nst:
                                                        xaire_jump_to_blk(nst, fn, bname, bargs)
                                                )((
                                                        st
                                                        if ((count is None) and (xaire_read_result_count(env, sym("xaire-join-results"), bname) is None))
                                                        else xaire_st_with_pc(
                                                            st,
                                                            fn,
                                                            xaire_st_blk(st),
                                                            xaire_st_pc(st),
                                                            xaire_save_result_count(env, sym("xaire-join-results"), bname, count)
                                                        )
                                                    ))
                                        )((None if (attrs is None) else xaire_result_count_attr(attrs, bargs, env)))
                                )(nth(3, term))
                        )(nth(2, bref))
                )(nth(1, bref))
        )(nth(0, args))
    ) if al_equal(__xar_k, sym("jump")) else ((
        (None, [sym("trap"), "arity", "br expects cond and 2 targets"])
        if (xaire_list_len(args) < 3)
        else (
            lambda ok, cnd:
                (
                    (None, cnd)
                    if (ok is None)
                    else (
                        lambda bref:
                            xaire_jump_to_blk(st, fn, nth(1, bref), nth(2, bref))
                    )((nth(1, args) if al_truthy(xaire_b1_true_p(cnd)) else nth(2, args)))
                )
        )(*(xaire_eval_op(nth(0, args), env, mdata, vt)))
    ) if al_equal(__xar_k, sym("br")) else ((
        (None, [sym("trap"), "arity", "switch expects scrutinee"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, v0:
                (
                    (None, v0)
                    if (ok is None)
                    else (
                        lambda okd, dv:
                            (
                                (None, dv)
                                if (okd is None)
                                else (
                                    lambda bref:
                                        (
                                            (None, [sym("trap"), "bounds", "switch: no default block"])
                                            if (bref is None)
                                            else xaire_jump_to_blk(st, fn, nth(1, bref), nth(2, bref))
                                        )
                                )(xaire_match_case_arms(dv, tail(args), dgen))
                            )
                    )(*(xaire_deref(v0, dgen)))
                )
        )(*(xaire_eval_op(nth(0, args), env, mdata, vt)))
    ) if al_equal(__xar_k, sym("switch")) else (xaire_term_ret(term, st) if al_equal(__xar_k, sym("ret")) else ((
        (None, [sym("trap"), "arity", (op + " expects callee")])
        if ((xaire_list_len(args) < 1) or (nth(1, nth(0, args)) is None))
        else (
            lambda cname:
                (
                    lambda callee:
                        (
                            lambda rg:
                                (
                                    (None, [sym("trap"), "user", ("tailcall unknown fn: " + cname)])
                                    if (callee is None)
                                    else (
                                        lambda ok, vals:
                                            (
                                                (None, vals)
                                                if (ok is None)
                                                else xaire_exec_call(callee, vals, None, True, xaire_push_tail_rg(rg, st))
                                            )
                                    )(*(xaire_eval_ops(tail(args), env, mdata, vt)))
                                )
                        )(xaire_term_retguard(nth(3, term)))
                )(fmap.get(cname))
        )(nth(1, nth(0, args)))
    ) if al_equal(__xar_k, sym("tailcall")) or al_equal(__xar_k, sym("tailcall.u")) else ((
        (None, [sym("trap"), "arity", "tailcall.clo expects closure"])
        if (xaire_list_len(args) < 1)
        else (
            lambda rg:
                (
                    lambda ok, vals:
                        (
                            (None, vals)
                            if (ok is None)
                            else xaire_exec_clo_call(head(vals), tail(vals), None, True, xaire_push_tail_rg(rg, st))
                        )
                )(*(xaire_eval_ops(args, env, mdata, vt)))
        )(xaire_term_retguard(nth(3, term)))
    ) if al_equal(__xar_k, sym("tailcall.clo")) else (xaire_term_tailcall_rt(term, st) if al_equal(__xar_k, sym("tailcall.rt")) else (xaire_term_catch_ret(term, st) if al_equal(__xar_k, sym("h.catch-ret")) else ((
        lambda kind:
            (
                lambda ok, rvals:
                    ((None, rvals) if (ok is None) else ((None, [sym("trap"), kind, kind]) if (rvals is None) else (
                        lambda okf, parts:
                            ((None, parts) if (okf is None) else (None, [sym("trap"), kind, xaire_join_sp(parts)]))
                    )(*(xaire_fmt_trap_vals(rvals, dgen, mem, None)))))
            )(*((xaire_eval_ops(tail(args), env, mdata, vt) if pairp(args) else (True, None))))
    )((nth(1, nth(0, args)) if (pairp(args) and stringp(nth(1, nth(0, args)))) else "user")) if al_equal(__xar_k, sym("trap")) else ((
        (None, [sym("trap"), "arity", "h.case expects scrutinee"])
        if (xaire_list_len(args) < 1)
        else (
            lambda ok, v0:
                (
                    (None, v0)
                    if (ok is None)
                    else (
                        lambda okd, dv:
                            (
                                (None, dv)
                                if (okd is None)
                                else (
                                    lambda bref:
                                        (
                                            (None, [sym("trap"), "bounds", "h.case: no matching arm and no default"])
                                            if (bref is None)
                                            else xaire_jump_to_blk(st, fn, nth(1, bref), nth(2, bref))
                                        )
                                )(xaire_match_case_arms(dv, tail(args), dgen))
                            )
                    )(*(xaire_deref(v0, dgen)))
                )
        )(*(xaire_eval_op(nth(0, args), env, mdata, vt)))
    ) if al_equal(__xar_k, sym("h.case")) else ((None, [sym("trap"), "user", "reached unreachable"]) if al_equal(__xar_k, sym("unreachable")) else (None, [sym("trap"), "user", ("unsupported terminator: " + op)])))))))))))))(head(term)))

# Unwinds the call stack down to the frame owning a `h.catch-ret` target handler, never crossing a `'try-frame`.
def xaire_unwind_cstk_to(cstk: XaaeAnyList, target_fid: int) -> XaaeAnyList:
    if (cstk is None):
        return None
    else:
        fr = head(cstk)
        if (al_eq(head(fr), sym("root-rg")) or
            al_eq(head(fr), sym("try-frame")) or
            (nth(5, fr) < target_fid)):
            return cstk
        else:
            return xaire_unwind_cstk_to(tail(cstk), target_fid)

# Formats a list of runtime values via `xaire-format-val` for multi-value output and trap messages.
def xaire_fmt_vals_list(vals: XaaeAnyList, acc: XaaeStrList) -> XaaeStrList:
    return xaire_list_map_loop(xaire_format_val, vals, acc)

# Formats `(trap kind arg...)` operands with strings unquoted (matching `error` / `xa-try`) and arena/href deref.
def xaire_fmt_trap_vals(vals: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap, acc: XaaeStrList):
    if (vals is None):
        return (True, reverse(acc))
    else:
        ok, dv = xaire_deref(head(vals), dgen)
        if (ok is None):
            return (None, dv)
        else:
            s = (dv if stringp(dv) else xaire_format_val(xaire_reify_mem_val(dv, mem)))
            return xaire_fmt_trap_vals(tail(vals), dgen, mem, cons(s, acc))

# Syncs unpacked hot-loop registers `(fn, blk, pc, env, fuel, cyc)` back into the 22-slot engine state vector.
# local
def xaire_sync_st(st: XaaeState, fn: list[Any], blk: list[Any], pc: int, env: XaaeEnvMap, fuel: int, cyc: int) -> XaaeState:
    return [
        fn,
        blk,
        pc,
        env,
        st[4],
        st[5],
        st[6],
        st[7],
        st[8],
        st[9],
        st[10],
        st[11],
        st[12],
        fuel,
        cyc,
        st[15],
        st[16],
        st[17],
        st[18],
        st[19],
        st[20],
        st[21]
    ]

# Fast-path lookup macro for an SSA variable operand in string-keyed map `env`.
# macro
def xaire_map_var(op, env):
    return [sym("let"), [[sym("_xmv_op"), op]], [sym("if"), [sym("eq"), [sym("car"), sym("_xmv_op")], [sym("quote"), sym("var")]], [sym("get-or"), env, [sym("cadr"), sym("_xmv_op")], sym("xaire-missing-operand")], sym("xaire-missing-operand")]]

# Fast-path 0..3 edge parameter binder for string-keyed map `env` (`nregs > 48`), reading all operands before writes.
# local
def xaire_bind_edge_map(bps: XaaeAnyList, eops: XaaeAnyList, env: dict[Any, Any], mdata: XaaeStrMap, vt: XaaeStrMap):
    if ((bps is None) and (eops is None)):
        return (True, env)
    elif ((bps is None) or (eops is None)):
        return (None, None)
    elif ((tail(bps) is None) and (tail(eops) is None)):
        ok0, rv0 = xaire_eval_op(head(eops), env, mdata, vt)
        if (ok0 is None):
            return (None, None)
        else:
            return (True, map_put(env, head(head(bps)), rv0))
    elif (pairp(tail(bps)) and
        (tail(tail(bps)) is None) and
        pairp(tail(eops)) and
        (tail(tail(eops)) is None)):
        ok0, rv0 = xaire_eval_op(head(eops), env, mdata, vt)
        if (ok0 is None):
            return (None, None)
        else:
            ok1, rv1 = xaire_eval_op(head(tail(eops)), env, mdata, vt)
            if (ok1 is None):
                return (None, None)
            else:
                return (True, map_put(map_put(env, head(head(bps)), rv0), head(head(tail(bps))), rv1))
    else:
        return (None, None)

# Fast-path pure AIR-H binary arithmetic and comparison step on string-keyed map `env` (`nregs > 48`).
# local
# !caps: (!io !try)
def xaire_step_map_binop(tag: str, dnm: str, args: XaaeAnyList, inst: XaaeAnyList, fn: list[Any], blk: list[Any], insts: list[Any], ninsts: int, pc: int, env: dict[Any, Any], fuel: int, cyc: int, st: XaaeState):
    if (not (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None))):
        return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st)
    else:
        v0 = xaire_map_var(head(args), env)
        v1 = xaire_map_var(head(tail(args)), env)
        __xar_case_k = tag
        if al_equal(__xar_case_k, sym("h.add")) or al_equal(__xar_case_k, sym("h.sub")) or al_equal(__xar_case_k, sym("h.mul")) or al_equal(__xar_case_k, sym("h.div")) or al_equal(__xar_case_k, sym("h.mod")):
            if (numberp(v0) and
                numberp(v1) and
                (((not al_eq(tag, sym("h.div"))) and (not al_eq(tag, sym("h.mod")))) or (not al_num_eq(v1, 0)))):
                r = (lambda __xar_k: ((v0 + v1) if al_equal(__xar_k, sym("h.add")) else ((v0 - v1) if al_equal(__xar_k, sym("h.sub")) else ((v0 * v1) if al_equal(__xar_k, sym("h.mul")) else (al_div(v0, v1) if al_equal(__xar_k, sym("h.div")) else (v0 % v1))))))(tag)
                if ((xaire_st_astk(st) is None) or al_truthy(xaire_fixnum_p(r))):
                    return xaire_step_map_inst(fn, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, r), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                else:
                    return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st)
            else:
                return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st)
        elif al_equal(__xar_case_k, sym("h.lt")) or al_equal(__xar_case_k, sym("h.le")) or al_equal(__xar_case_k, sym("h.gt")) or al_equal(__xar_case_k, sym("h.ge")) or al_equal(__xar_case_k, sym("h.num.eq")):
            if (numberp(v0) and numberp(v1)):
                b = (lambda __xar_k: (al_bool((v0 < v1)) if al_equal(__xar_k, sym("h.lt")) else (al_bool((v0 <= v1)) if al_equal(__xar_k, sym("h.le")) else (al_bool((v0 > v1)) if al_equal(__xar_k, sym("h.gt")) else (al_bool((v0 >= v1)) if al_equal(__xar_k, sym("h.ge")) else al_bool(al_num_eq(v0, v1)))))))(tag)
                return xaire_step_map_inst(fn, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, ([sym("xaire-b1"), True] if al_truthy(b) else [sym("xaire-b1"), None])), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
            else:
                return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st)
        elif al_equal(__xar_case_k, sym("h.fx.add")) or al_equal(__xar_case_k, sym("h.fx.sub")) or al_equal(__xar_case_k, sym("h.fx.mul")) or al_equal(__xar_case_k, sym("h.fx.and")) or al_equal(__xar_case_k, sym("h.fx.or")) or al_equal(__xar_case_k, sym("h.fx.xor")) or al_equal(__xar_case_k, sym("h.fx.shl")) or al_equal(__xar_case_k, sym("h.fx.shr")):
            if (al_truthy(xaire_fixnum_p(v0)) and al_truthy(xaire_fixnum_p(v1))):
                r = (lambda __xar_k: (al_wrap((v0 + v1)) if al_equal(__xar_k, sym("h.fx.add")) else (al_wrap((v0 - v1)) if al_equal(__xar_k, sym("h.fx.sub")) else (al_wrap((v0 * v1)) if al_equal(__xar_k, sym("h.fx.mul")) else ((v0 & v1) if al_equal(__xar_k, sym("h.fx.and")) else ((v0 | v1) if al_equal(__xar_k, sym("h.fx.or")) else ((v0 ^ v1) if al_equal(__xar_k, sym("h.fx.xor")) else (al_wrap((v0 << ((v1 & 63) & 63))) if al_equal(__xar_k, sym("h.fx.shl")) else (v0 >> ((v1 & 63) & 63))))))))))(tag)
                return xaire_step_map_inst(fn, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, r), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
            else:
                return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st)
        elif al_equal(__xar_case_k, sym("h.fx.eq")) or al_equal(__xar_case_k, sym("h.fx.lt")) or al_equal(__xar_case_k, sym("h.fx.le")) or al_equal(__xar_case_k, sym("h.fx.gt")) or al_equal(__xar_case_k, sym("h.fx.ge")):
            if (al_truthy(xaire_fixnum_p(v0)) and al_truthy(xaire_fixnum_p(v1))):
                b = (lambda __xar_k: (al_bool(al_num_eq(v0, v1)) if al_equal(__xar_k, sym("h.fx.eq")) else (al_bool((v0 < v1)) if al_equal(__xar_k, sym("h.fx.lt")) else (al_bool((v0 <= v1)) if al_equal(__xar_k, sym("h.fx.le")) else (al_bool((v0 > v1)) if al_equal(__xar_k, sym("h.fx.gt")) else al_bool((v0 >= v1)))))))(tag)
                return xaire_step_map_inst(fn, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, ([sym("xaire-b1"), True] if al_truthy(b) else [sym("xaire-b1"), None])), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
            else:
                return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st)
        elif al_equal(__xar_case_k, sym("h.eq")) or al_equal(__xar_case_k, sym("h.ne")):
            if ((not al_eq(v0, xaire_missing_operand)) and
                (not al_eq(v1, xaire_missing_operand)) and
                (not pairp(v0)) and
                (not pairp(v1))):
                b = (al_eq(v0, v1) if al_eq(tag, sym("h.eq")) else al_bool((not al_eq(v0, v1))))
                return xaire_step_map_inst(fn, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, ([sym("xaire-b1"), True] if al_truthy(b) else [sym("xaire-b1"), None])), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
            else:
                return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st)
        else:
            return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st)

# Fast-path terminator step on string-keyed map `env` (`nregs > 48`) for `br` and `jump` with zero `st` copies.
# local
# !caps: (!io !try)
def xaire_step_map_term(fn: list[Any], blk: list[Any], pc: int, env: dict[Any, Any], fuel: int, cyc: int, st: XaaeState):
    term = al_at(blk, 4)
    ttag = head(term)
    targs = head(tail(tail(term)))
    if (not (xaire_st_chkf(st) is None)):
        return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st)
    else:
        __xar_case_k = ttag
        if al_equal(__xar_case_k, sym("br")):
            if (pairp(targs) and pairp(tail(targs)) and pairp(tail(tail(targs)))):
                cnd = xaire_map_var(head(targs), env)
                if al_eq(cnd, xaire_missing_operand):
                    return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st)
                else:
                    bref = (head(tail(targs)) if al_truthy(xaire_b1_true_p(cnd)) else head(tail(tail(targs))))
                    tblk = (al_at(fn, 4)).get(head(tail(bref)))
                    if (tblk is None):
                        return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st)
                    else:
                        ok, nenv = xaire_bind_edge_map(al_at(tblk, 2), head(tail(tail(bref))), env, xaire_st_data(st), al_at(fn, 6))
                        if (ok is None):
                            return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st)
                        else:
                            ni = al_at(tblk, 3)
                            return xaire_step_map_inst(fn, tblk, ni, al_len(ni), 0, nenv, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
            else:
                return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st)
        elif al_equal(__xar_case_k, sym("jump")):
            if ((head(tail(tail(tail(term)))) is None) and
                pairp(targs) and
                al_eq(head(head(targs)), sym("blk-ref")) and
                (al_map_get_or(env, sym("xaire-join-results"), None) is None)):
                bref = head(targs)
                tblk = (al_at(fn, 4)).get(head(tail(bref)))
                if (tblk is None):
                    return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st)
                else:
                    ok, nenv = xaire_bind_edge_map(al_at(tblk, 2), head(tail(tail(bref))), env, xaire_st_data(st), al_at(fn, 6))
                    if (ok is None):
                        return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st)
                    else:
                        ni = al_at(tblk, 3)
                        return xaire_step_map_inst(fn, tblk, ni, al_len(ni), 0, nenv, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
            else:
                return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st)
        else:
            return xaire_step_slow_term(term, fn, blk, pc, env, fuel, cyc, st)

# Unpacked tail-recursive hot step loop for large functions (`nregs > 48`) on string-keyed map `env`
# with zero `st` copies on fast ops and zero vector copies on slow ops.
# local
# !caps: (!io !try)
def xaire_step_map_inst(fn: list[Any], blk: list[Any], insts: list[Any], ninsts: int, pc: int, env: dict[Any, Any], fuel: int, cyc: int, st: XaaeState):
    if (fuel <= 0):
        return ([sym("trap"), "fuel", "fuel limit exhausted"], xaire_st_tc(st))
    elif (pc >= ninsts):
        return xaire_step_map_term(fn, blk, pc, env, fuel, cyc, st)
    else:
        inst = al_at(insts, pc)
        tag = head(inst)
        dsts = head(tail(inst))
        args = head(tail(tail(tail(inst))))
        facts = head(tail(tail(tail(tail(inst)))))
        if (pairp(dsts) and (tail(dsts) is None) and ((xaire_st_chkf(st) is None) or (facts is None))):
            dnm = head(head(dsts))
            if al_eq(tag, sym("h.const")):
                if (pairp(args) and (tail(args) is None)):
                    op0 = head(args)
                    t0 = head(op0)
                    if (al_eq(t0, sym("imm-i")) or al_eq(t0, sym("imm-f"))):
                        return xaire_step_map_inst(fn, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, head(tail(op0))), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                    else:
                        return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st)
                else:
                    return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st)
            elif al_eq(tag, sym("h.null?")):
                if (pairp(args) and (tail(args) is None)):
                    v0 = xaire_map_var(head(args), env)
                    if ((not al_eq(v0, xaire_missing_operand)) and (not pairp(v0))):
                        return xaire_step_map_inst(fn, blk, insts, ninsts, al_wrap((pc + 1)), map_put(env, dnm, ([sym("xaire-b1"), True] if (v0 is None) else [sym("xaire-b1"), None])), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                    else:
                        return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st)
                else:
                    return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st)
            else:
                return xaire_step_map_binop(tag, dnm, args, inst, fn, blk, insts, ninsts, pc, env, fuel, cyc, st)
        else:
            return xaire_step_slow_inst(inst, fn, blk, pc, env, fuel, cyc, st)

# Re-enters the `!vec` (`nregs <= 48`) or map (`nregs > 48`) fast step loop from an updated state vector `res`.
# local
# !caps: (!io !try)
def xaire_resume_fast(res: XaaeState):
    nfn = res[0]
    nblk = res[1]
    env = res[3]
    if vecp(env):
        nfinsts = al_at(nblk, 5)
        return xaire_step_fast_inst(nfn, nblk, nfinsts, al_len(nfinsts), res[2], xaire_thaw_regs(env), al_at(nfn, 12), res[13], res[14], res)
    else:
        ni = al_at(nblk, 3)
        return xaire_step_map_inst(nfn, nblk, ni, al_len(ni), res[2], env, res[13], res[14], res)

# Cold fallback for instructions that mutate memory, stack, check facts, or take slow/trapping paths.
# local
# !caps: (!io !try)
def xaire_step_slow_inst(inst: XaaeAnyList, fn: list[Any], blk: list[Any], pc: int, env: XaaeEnvMap, fuel: int, cyc: int, st: XaaeState):
    st1 = xaire_sync_st(st, fn, blk, pc, env, fuel, cyc)
    ok, res = xaire_exec_inst(inst, st1)
    if (not (ok is None)):
        return xaire_resume_fast(res)
    else:
        ok2, res2 = xaire_unwind_trap(res, st1)
        if (not (ok2 is None)):
            return xaire_resume_fast(res2)
        elif (pairp(res2) and al_eq(head(res2), sym("xaire-halt"))):
            return (nth(1, res2), nth(2, res2))
        else:
            return (res2, xaire_st_tc(st1))

# Cold fallback for terminators not handled inline by `xaire-step-fast-term`.
# local
# !caps: (!io !try)
def xaire_step_slow_term(term: XaaeAnyList, fn: list[Any], blk: list[Any], pc: int, env: XaaeEnvMap, fuel: int, cyc: int, st: XaaeState):
    st1 = xaire_sync_st(st, fn, blk, pc, env, fuel, cyc)
    ok, res = xaire_exec_term(term, st1)
    if (not (ok is None)):
        return xaire_resume_fast(res)
    else:
        ok2, res2 = xaire_unwind_trap(res, st1)
        if (not (ok2 is None)):
            return xaire_resume_fast(res2)
        elif (pairp(res2) and al_eq(head(res2), sym("xaire-halt"))):
            return (nth(1, res2), nth(2, res2))
        else:
            return (res2, xaire_st_tc(st1))

# Fast-path 64-bit AIR-L integer ALU and comparison step writing in place into `!vec` `regs`.
# local
# !caps: (!io !try)
# !unique: regs: (!vec any)
def xaire_step_fast_l_inst(fi: list[Any], fn: list[Any], blk: list[Any], finsts: list[Any], ninsts: int, pc: int, regs: list[Any], blks: list[Any], fuel: int, cyc: int, st: XaaeState):
    fop = al_at(fi, 0)
    dsl = al_at(fi, 1)
    o0 = al_at(fi, 2)
    o1 = al_at(fi, 3)
    v0 = (al_at(regs, o0) if al_truthy(fixnump(o0)) else o0)
    v1 = (al_at(regs, o1) if al_truthy(fixnump(o1)) else o1)
    if (pairp(v0) and
        al_eq(head(v0), sym("xaire-i64")) and
        pairp(v1) and
        al_eq(head(v1), sym("xaire-i64"))):
        ia = head(tail(v0))
        ib = head(tail(v1))
        if (fop <= 30):
            r = (lambda __xar_k: (xaire_mk_i64((ia + ib)) if al_equal(__xar_k, 28) else (xaire_mk_i64((ia - ib)) if al_equal(__xar_k, 29) else xaire_mk_i64((ia * ib)))))(fop)
            return xaire_step_fast_inst(fn, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, r), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
        else:
            b = (lambda __xar_k: (al_bool(al_num_eq(ia, ib)) if al_equal(__xar_k, 31) else (al_bool((not al_num_eq(ia, ib))) if al_equal(__xar_k, 32) else (al_bool((ia < ib)) if al_equal(__xar_k, 33) else (al_bool((ia <= ib)) if al_equal(__xar_k, 34) else (al_bool((ia > ib)) if al_equal(__xar_k, 35) else al_bool((ia >= ib))))))))(fop)
            return xaire_step_fast_inst(fn, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, ([sym("xaire-b1"), True] if al_truthy(b) else [sym("xaire-b1"), None])), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
    else:
        return xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)

# Self-tail-recursive hot instruction loop: charges fuel and executes pre-compiled dense opcodes in place on `!vec` `regs`.
# local
# !caps: (!io !try)
# !unique: regs: (!vec any)
def xaire_step_fast_inst(fn: list[Any], blk: list[Any], finsts: list[Any], ninsts: int, pc: int, regs: list[Any], blks: list[Any], fuel: int, cyc: int, st: XaaeState):
    if (fuel <= 0):
        return ([sym("trap"), "fuel", "fuel limit exhausted"], xaire_st_tc(st))
    elif (pc >= ninsts):
        return xaire_step_fast_term(fn, blk, pc, regs, blks, fuel, cyc, st)
    else:
        fi = al_at(finsts, pc)
        if (fi is None):
            return xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
        else:
            fop = al_at(fi, 0)
            if (fop >= 28):
                return xaire_step_fast_l_inst(fi, fn, blk, finsts, ninsts, pc, regs, blks, fuel, cyc, st)
            else:
                dsl = al_at(fi, 1)
                a0 = al_at(fi, 2)
                a1 = al_at(fi, 3)
                __xar_case_k = fop
                if al_equal(__xar_case_k, 1):
                    return xaire_step_fast_inst(fn, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, a0), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
                    v0 = al_at(regs, a0)
                    v1 = al_at(regs, a1)
                    if (numberp(v0) and numberp(v1) and ((fop < 5) or (not al_num_eq(v1, 0)))):
                        r = (lambda __xar_k: ((v0 + v1) if al_equal(__xar_k, 2) else ((v0 - v1) if al_equal(__xar_k, 3) else ((v0 * v1) if al_equal(__xar_k, 4) else (al_div(v0, v1) if al_equal(__xar_k, 5) else (v0 % v1))))))(fop)
                        if ((xaire_st_astk(st) is None) or al_truthy(xaire_fixnum_p(r))):
                            return xaire_step_fast_inst(fn, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, r), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                        else:
                            return xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
                    else:
                        return xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
                elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11):
                    v0 = al_at(regs, a0)
                    v1 = al_at(regs, a1)
                    if (numberp(v0) and numberp(v1)):
                        b = (lambda __xar_k: (al_bool((v0 < v1)) if al_equal(__xar_k, 7) else (al_bool((v0 <= v1)) if al_equal(__xar_k, 8) else (al_bool((v0 > v1)) if al_equal(__xar_k, 9) else (al_bool((v0 >= v1)) if al_equal(__xar_k, 10) else al_bool(al_num_eq(v0, v1)))))))(fop)
                        return xaire_step_fast_inst(fn, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, ([sym("xaire-b1"), True] if al_truthy(b) else [sym("xaire-b1"), None])), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                    else:
                        return xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
                elif al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19):
                    v0 = al_at(regs, a0)
                    v1 = al_at(regs, a1)
                    if (al_truthy(xaire_fixnum_p(v0)) and al_truthy(xaire_fixnum_p(v1))):
                        r = (lambda __xar_k: (al_wrap((v0 + v1)) if al_equal(__xar_k, 12) else (al_wrap((v0 - v1)) if al_equal(__xar_k, 13) else (al_wrap((v0 * v1)) if al_equal(__xar_k, 14) else ((v0 & v1) if al_equal(__xar_k, 15) else ((v0 | v1) if al_equal(__xar_k, 16) else ((v0 ^ v1) if al_equal(__xar_k, 17) else (al_wrap((v0 << ((v1 & 63) & 63))) if al_equal(__xar_k, 18) else (v0 >> ((v1 & 63) & 63))))))))))(fop)
                        return xaire_step_fast_inst(fn, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, r), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                    else:
                        return xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
                elif al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24):
                    v0 = al_at(regs, a0)
                    v1 = al_at(regs, a1)
                    if (al_truthy(xaire_fixnum_p(v0)) and al_truthy(xaire_fixnum_p(v1))):
                        b = (lambda __xar_k: (al_bool(al_num_eq(v0, v1)) if al_equal(__xar_k, 20) else (al_bool((v0 < v1)) if al_equal(__xar_k, 21) else (al_bool((v0 <= v1)) if al_equal(__xar_k, 22) else (al_bool((v0 > v1)) if al_equal(__xar_k, 23) else al_bool((v0 >= v1)))))))(fop)
                        return xaire_step_fast_inst(fn, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, ([sym("xaire-b1"), True] if al_truthy(b) else [sym("xaire-b1"), None])), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                    else:
                        return xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
                elif al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26):
                    v0 = al_at(regs, a0)
                    v1 = al_at(regs, a1)
                    if ((not al_eq(v0, xaire_missing_operand)) and
                        (not al_eq(v1, xaire_missing_operand)) and
                        (not pairp(v0)) and
                        (not pairp(v1))):
                        b = (al_eq(v0, v1) if al_num_eq(fop, 25) else al_bool((not al_eq(v0, v1))))
                        return xaire_step_fast_inst(fn, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, ([sym("xaire-b1"), True] if al_truthy(b) else [sym("xaire-b1"), None])), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                    else:
                        return xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
                else:
                    v0 = al_at(regs, a0)
                    if ((not al_eq(v0, xaire_missing_operand)) and (not pairp(v0))):
                        return xaire_step_fast_inst(fn, blk, finsts, ninsts, al_wrap((pc + 1)), map_put(regs, dsl, ([sym("xaire-b1"), True] if (v0 is None) else [sym("xaire-b1"), None])), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
                    else:
                        return xaire_step_slow_inst(al_at(al_at(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)

# Transfers control along a pre-resolved `br`/`jump` edge, binding 0..3 edge parameters in parallel on `!vec` `regs`.
# local
# !caps: (!io !try)
# !unique: regs: (!vec any)
def xaire_step_fast_edge(fn: list[Any], blk: list[Any], pc: int, regs: list[Any], blks: list[Any], fuel: int, cyc: int, st: XaaeState, bid: int, ps: list[Any], as_: list[Any]):
    np = al_len(ps)
    tblk = al_at(blks, bid)
    __xar_case_k = np
    if al_equal(__xar_case_k, 0):
        nf = al_at(tblk, 5)
        return xaire_step_fast_inst(fn, tblk, nf, al_len(nf), 0, regs, blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
    elif al_equal(__xar_case_k, 1):
        v0 = al_at(regs, al_at(as_, 0))
        if al_eq(v0, xaire_missing_operand):
            return xaire_step_slow_term(al_at(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
        else:
            nf = al_at(tblk, 5)
            return xaire_step_fast_inst(fn, tblk, nf, al_len(nf), 0, map_put(regs, al_at(ps, 0), v0), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
    elif al_equal(__xar_case_k, 2):
        v0 = al_at(regs, al_at(as_, 0))
        v1 = al_at(regs, al_at(as_, 1))
        if (al_eq(v0, xaire_missing_operand) or al_eq(v1, xaire_missing_operand)):
            return xaire_step_slow_term(al_at(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
        else:
            nf = al_at(tblk, 5)
            return xaire_step_fast_inst(fn, tblk, nf, al_len(nf), 0, map_put(map_put(regs, al_at(ps, 0), v0), al_at(ps, 1), v1), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)
    else:
        v0 = al_at(regs, al_at(as_, 0))
        v1 = al_at(regs, al_at(as_, 1))
        v2 = al_at(regs, al_at(as_, 2))
        if (al_eq(v0, xaire_missing_operand) or
            al_eq(v1, xaire_missing_operand) or
            al_eq(v2, xaire_missing_operand)):
            return xaire_step_slow_term(al_at(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
        else:
            nf = al_at(tblk, 5)
            return xaire_step_fast_inst(fn, tblk, nf, al_len(nf), 0, map_put(map_put(map_put(regs, al_at(ps, 0), v0), al_at(ps, 1), v1), al_at(ps, 2), v2), blks, al_wrap((fuel - 1)), al_wrap((cyc + 1)), st)

# Binds 0..3 tail-call arguments into callee's fresh or reused register file `!vec` for both func and entry params.
# local
# !unique: r0: (!vec any), -> (!vec any)
def xaire_write_tcall_regs(r0: list[Any], fps: list[Any], eps: list[Any], na: int, v0: Any, v1: Any, v2: Any) -> list[Any]:
    __xar_case_k = na
    if al_equal(__xar_case_k, 0):
        return r0
    elif al_equal(__xar_case_k, 1):
        f0 = al_at(fps, 0)
        e0 = al_at(eps, 0)
        if al_num_eq(f0, e0):
            return map_put(r0, f0, v0)
        else:
            return map_put(map_put(r0, f0, v0), e0, v0)
    elif al_equal(__xar_case_k, 2):
        f0 = al_at(fps, 0)
        f1 = al_at(fps, 1)
        e0 = al_at(eps, 0)
        e1 = al_at(eps, 1)
        r1: list[Any] = map_put(map_put(r0, f0, v0), f1, v1)  # !unique
        r2: list[Any] = (r1 if al_num_eq(f0, e0) else map_put(r1, e0, v0))  # !unique
        if al_num_eq(f1, e1):
            return r2
        else:
            return map_put(r2, e1, v1)
    else:
        f0 = al_at(fps, 0)
        f1 = al_at(fps, 1)
        f2 = al_at(fps, 2)
        e0 = al_at(eps, 0)
        e1 = al_at(eps, 1)
        e2 = al_at(eps, 2)
        r1: list[Any] = map_put(map_put(map_put(r0, f0, v0), f1, v1), f2, v2)  # !unique
        r2: list[Any] = (r1 if al_num_eq(f0, e0) else map_put(r1, e0, v0))  # !unique
        r3: list[Any] = (r2 if al_num_eq(f1, e1) else map_put(r2, e1, v1))  # !unique
        if al_num_eq(f2, e2):
            return r3
        else:
            return map_put(r3, e2, v2)

# Executes a pre-compiled `tailcall`/`tailcall.u` with zero-allocation `!vec` reuse on self-tailcalls.
# local
# !caps: (!io !try)
# !unique: regs: (!vec any)
def xaire_step_fast_tcall(fn: list[Any], blk: list[Any], pc: int, regs: list[Any], fuel: int, cyc: int, st: XaaeState, self_p: bool, cname: str, as_: list[Any]):
    if ((not (xaire_st_kstk(st) is None)) or (not (xaire_st_astk(st) is None))):
        return xaire_step_slow_term(al_at(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
    else:
        callee0 = (fn if al_truthy(self_p) else xaire_st_fmap(st).get(cname))
        if (callee0 is None):
            return xaire_step_slow_term(al_at(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
        else:
            callee, fmap1 = ((fn, xaire_st_fmap(st)) if al_truthy(self_p) else xaire_ensure_fn(callee0, xaire_st_fmap(st)))
            st_m = (st if al_eq(fmap1, xaire_st_fmap(st)) else map_put(st, 16, fmap1))
            if ((not al_truthy(self_p)) and al_num_eq(al_at(callee, 9), 0)):
                return xaire_step_slow_term(al_at(blk, 4), fn, blk, pc, regs, fuel, cyc, st_m)
            else:
                eblk = al_at(callee, 8)
                fps = al_at(callee, 11)
                eps = al_at(eblk, 7)
                na = al_len(as_)
                if ((not al_num_eq(na, al_len(fps))) or (not al_num_eq(na, al_len(eps)))):
                    return xaire_step_slow_term(al_at(blk, 4), fn, blk, pc, regs, fuel, cyc, st_m)
                else:
                    v0 = (al_at(regs, al_at(as_, 0)) if (na >= 1) else None)
                    v1 = (al_at(regs, al_at(as_, 1)) if (na >= 2) else None)
                    v2 = (al_at(regs, al_at(as_, 2)) if (na >= 3) else None)
                    miss = (
                        (al_bool((na >= 1)) and al_eq(v0, xaire_missing_operand)) or
                        (
                            (al_bool((na >= 2)) and al_eq(v1, xaire_missing_operand)) or
                            (al_bool((na >= 3)) and al_eq(v2, xaire_missing_operand))
                        )
                    )
                    if al_truthy(miss):
                        return xaire_step_slow_term(al_at(blk, 4), fn, blk, pc, regs, fuel, cyc, st_m)
                    else:
                        nf = al_at(eblk, 5)
                        st2 = (st_m if (xaire_st_cur_clo(st_m) is None) else map_put(st_m, 21, None))
                        r2: list[Any] = xaire_write_tcall_regs((
                            xaire_clear_regs(regs, al_at(callee, 9))
                            if al_truthy(self_p)
                            else xaire_new_regs_mut(al_at(callee, 9), al_at(callee, 10))
                        ), fps, eps, na, v0, v1, v2)  # !unique
                        return xaire_step_fast_inst(callee, eblk, nf, al_len(nf), 0, r2, al_at(callee, 12), al_wrap((fuel - 1)), al_wrap((cyc + 1)), st2)

# Fast-path terminator step: follows pre-compiled `br`, `jump` and `tailcall*` edges directly via block IDs.
# local
# !caps: (!io !try)
# !unique: regs: (!vec any)
def xaire_step_fast_term(fn: list[Any], blk: list[Any], pc: int, regs: list[Any], blks: list[Any], fuel: int, cyc: int, st: XaaeState):
    ft = al_at(blk, 6)
    if ((ft is None) or (not (xaire_st_chkf(st) is None))):
        return xaire_step_slow_term(al_at(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
    else:
        __xar_case_k = al_at(ft, 0)
        if al_equal(__xar_case_k, 1):
            cnd = al_at(regs, al_at(ft, 1))
            if al_eq(cnd, xaire_missing_operand):
                return xaire_step_slow_term(al_at(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
            elif al_truthy(xaire_b1_true_p(cnd)):
                return xaire_step_fast_edge(fn, blk, pc, regs, blks, fuel, cyc, st, al_at(ft, 2), al_at(ft, 3), al_at(ft, 4))
            else:
                return xaire_step_fast_edge(fn, blk, pc, regs, blks, fuel, cyc, st, al_at(ft, 5), al_at(ft, 6), al_at(ft, 7))
        elif al_equal(__xar_case_k, 2):
            if (al_at(regs, 0) is None):
                return xaire_step_fast_edge(fn, blk, pc, regs, blks, fuel, cyc, st, al_at(ft, 1), al_at(ft, 2), al_at(ft, 3))
            else:
                return xaire_step_slow_term(al_at(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
        elif al_equal(__xar_case_k, 4):
            return xaire_step_fast_tcall(fn, blk, pc, regs, fuel, cyc, st, True, al_at(ft, 1), al_at(ft, 2))
        else:
            return xaire_step_fast_tcall(fn, blk, pc, regs, fuel, cyc, st, None, al_at(ft, 1), al_at(ft, 2))

# Main trampoline step loop (100% tail-recursive), returning (values outcome final-tc) with `xa-try` trap unwinding.
# local
# !caps: (!io !try)
def xaire_step_loop(st: XaaeState):
    return xaire_resume_fast(st)

# Coerces a parsed CLI literal argument into the raw AIR-L wrapper expected by an entry parameter's declared type.
def xaire_coerce_cli_arg(arg: Any, pty: Any):
    if al_equal(pty, "i64"):
        return xaire_mk_i64((arg if numberp(arg) else 0))
    elif al_equal(pty, "i32"):
        return xaire_mk_int_typed((arg if numberp(arg) else 0), "i32")
    elif al_equal(pty, "i16"):
        return xaire_mk_int_typed((arg if numberp(arg) else 0), "i16")
    elif al_equal(pty, "i8"):
        return xaire_mk_int_typed((arg if numberp(arg) else 0), "i8")
    elif al_equal(pty, "f64"):
        return xaire_mk_f64((arg if f64p(arg) else (f64(arg) if numberp(arg) else f64(0))))
    elif al_equal(pty, "f32"):
        return xaire_mk_f64(xaire_round_f32((arg if f64p(arg) else (f64(arg) if numberp(arg) else f64(0)))))
    elif al_equal(pty, "b1"):
        return xaire_mk_b1(al_bool((not (arg is None))))
    elif al_equal(pty, "ptr"):
        return xaire_mk_ptr((arg if numberp(arg) else 0))
    else:
        return arg

# Coerces CLI arguments pairwise against the entry function's parameter list.
def xaire_coerce_cli_args(args: XaaeAnyList, params: XaaeAnyList, acc: XaaeAnyList) -> XaaeAnyList:
    if (args is None):
        return reverse(acc)
    elif (params is None):
        return xaire_append(reverse(acc), args)
    else:
        return xaire_coerce_cli_args(tail(args), tail(params), cons(xaire_coerce_cli_arg(head(args), nth(1, head(params))), acc))

# Writes a `raw` data section's byte sequence into virtual memory and yields the updated memory and byte length.
def xaire_write_raw_bytes_loop(mem: XaaeMemMap, addr: Any, bs: XaaeIntList, i: int):
    if (bs is None):
        return (mem, i)
    else:
        return xaire_write_raw_bytes_loop(xaire_write_byte(mem, (addr + i), head(bs)), addr, tail(bs), al_wrap((i + 1)))

# Allocates all `xaire-raw-bytes` module data buffers into virtual memory (8-byte aligned from
# 0x08000000) and rebinds their data labels to raw pointers.
def xaire_materialize_raw_data_loop(keys: XaaeStrList, mdata: XaaeStrMap, mem: XaaeMemMap, dptr: Any):
    if (keys is None):
        return (mdata, mem)
    else:
        k = head(keys)
        v = mdata.get(k)
        if al_truthy(xaire_tag_head_p(v, sym("xaire-raw-bytes"))):
            nmem, nbytes = xaire_write_raw_bytes_loop(mem, dptr, nth(1, v), 0)
            step = (8 if (nbytes <= 0) else (al_div((nbytes + 7), 8) * 8))
            nmdata = map_put(mdata, k, xaire_mk_ptr(dptr))
            return xaire_materialize_raw_data_loop(tail(keys), nmdata, nmem, (dptr + step))
        else:
            return xaire_materialize_raw_data_loop(tail(keys), mdata, mem, dptr)

# Extracts the concatenated stdout string recorded in TC slot -3 when running with I/O capture enabled.
def xaire_tc_captured_stdout(tc: XaaeMemMap) -> str:
    cap = tc.get(-3)
    if (pairp(cap) and al_eq(head(cap), sym("capture"))):
        return bytes_concat(reverse(tail(cap)))
    else:
        return ""

# Materializes raw data, selects the entry function, binds coerced CLI args, and runs the step loop
# with optional stdout capture into TC slot -3 (returning `(values outcome captured-stdout)`).
# !caps: (!io !try)
def xaire_eval_module_opts(mod: XaaeAnyList, fn_name_opt: str | None, cli_args: XaaeAnyList, fuel: Any, check_facts: bool, capture_io: bool) -> tuple[XaaeAnyList, str]:
    mdata0 = nth(2, mod)
    fmap = nth(3, mod)
    forder = nth(4, mod)
    fname = (fn_name_opt if (not (fn_name_opt is None)) else ("xa_main" if ("xa_main" in fmap) else ("main" if ("main" in fmap) else al_list_head_or(forder, "xa_main"))))
    entry_fn0 = fmap.get(fname)
    if (entry_fn0 is None):
        return ([sym("trap"), "user", ("function not found: " + fname)], "")
    else:
        entry_fn, fmap1 = xaire_ensure_fn(entry_fn0, fmap)
        mdata, mem = xaire_materialize_raw_data_loop(map_keys(mdata0), mdata0, {}, 134217728)
        fparams = al_at(entry_fn, 2)
        cargs = xaire_coerce_cli_args(cli_args, fparams, None)
        eblk = al_at(entry_fn, 8)
        tc0 = xaire_tc_init()
        tc = (map_put(tc0, -3, cons(sym("capture"), None)) if al_truthy(capture_io) else tc0)
        ok, env1 = xaire_bind_params_loop(
    fparams,
    cargs,
    xaire_new_regs(al_at(entry_fn, 9), al_at(entry_fn, 10)),
    check_facts,
    {},
    mem,
    fname
)
        if (ok is None):
            return (env1, "")
        else:
            ok2, env2 = xaire_bind_params_loop(al_at(eblk, 2), cargs, env1, check_facts, {}, mem, (fname + ":entry"))
            if (ok2 is None):
                return (env2, "")
            else:
                res, final_tc = xaire_step_loop([
    entry_fn,
    eblk,
    0,
    env2,
    None,
    None,
    None,
    1,
    {},
    {},
    mem,
    xaire_hp_init(),
    tc,
    fuel,
    0,
    mdata,
    fmap1,
    check_facts,
    1,
    0,
    {},
    None
])
                erets = al_at(entry_fn, 3)
                en = xaire_list_len(erets)
                fres = (
                    cons(sym("done"), xaire_fit_mv_vals(tail(res), en, None))
                    if (pairp(res) and
                        al_eq(head(res), sym("done")) and
                        (not al_truthy(xaire_var_results_p(al_at(entry_fn, 7)))) and
                        (en >= 1) and
                        (xaire_list_len(tail(res)) < en))
                    else res
                )
                return (fres, xaire_tc_captured_stdout(final_tc))

# Materializes raw data, selects the entry function (`--call`, `xa_main`, `main`, or first func),
# binds coerced CLI args, and starts the trampoline step loop.
# !caps: (!io !try)
def xaire_eval_module(mod: XaaeAnyList, fn_name_opt: str | None, cli_args: XaaeAnyList, fuel: Any, check_facts: bool) -> XaaeAnyList:
    res, _out = xaire_eval_module_opts(mod, fn_name_opt, cli_args, fuel, check_facts, None)
    return res

# Parses an AIR module source string and executes it, turning parse failures into `(trap "parse" ...)` results.
# !caps: (!io !try)
def xaire_run_src(src: Any, fn_name: str | None, args: XaaeAnyList, fuel: Any, check_facts: bool) -> XaaeAnyList:
    mr = xaire_parse_module(src)
    if al_truthy(xaire_err_p(mr)):
        return [sym("trap"), "parse", tail(mr)]
    else:
        return xaire_eval_module(tail(mr), fn_name, args, fuel, check_facts)

# Parses and runs an AIR module with stdout capture enabled, returning `(values outcome captured-stdout)`.
# !caps: (!io !try)
def xaire_run_src_io(src: Any, fn_name: str | None, args: XaaeAnyList, fuel: Any, check_facts: bool) -> tuple[XaaeAnyList, str]:
    mr = xaire_parse_module(src)
    if al_truthy(xaire_err_p(mr)):
        return ([sym("trap"), "parse", tail(mr)], "")
    else:
        return xaire_eval_module_opts(tail(mr), fn_name, args, fuel, check_facts, True)

