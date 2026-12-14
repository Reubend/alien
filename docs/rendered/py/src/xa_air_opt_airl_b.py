# [Alien pure view (python) | 208 fns, 0 structs | 0 effectful]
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
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Fast-path predicate for common pure/read-only AIR-H and AIR-L ops that never act as GVN memory/GC barriers
# when carrying no attribute overrides, dispatching by 1st and 3rd character to avoid xa-air-op-info scans.
def xa_air_opt_gvn_nonbarrier_fast_p(op):
    if (al_len(op) < 3):
        return None
    else:
        c0 = al_at(op, 0)
        c2 = al_at(op, 2)
        if al_num_eq(c0, 104):
            if al_num_eq(c2, 99):
                return (al_equal(op, "h.const") or (al_equal(op, "h.car") or al_equal(op, "h.cdr")))
            elif al_num_eq(c2, 101):
                return al_equal(op, "h.eq")
            elif al_num_eq(c2, 102):
                return (
                    al_equal(op, "h.fx.add") or
                    (
                        al_equal(op, "h.fx.sub") or
                        (
                            al_equal(op, "h.fx.mul") or
                            (
                                al_equal(op, "h.fx.and") or
                                (
                                    al_equal(op, "h.fx.or") or
                                    (
                                        al_equal(op, "h.fx.xor") or
                                        (
                                            al_equal(op, "h.fx.shl") or
                                            (
                                                al_equal(op, "h.fx.shr") or
                                                (
                                                    al_equal(op, "h.fx.eq") or
                                                    (
                                                        al_equal(op, "h.fx.lt") or
                                                        (al_equal(op, "h.fx.gt") or (al_equal(op, "h.fx.le") or al_equal(op, "h.fx.ge")))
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
            elif al_num_eq(c2, 105):
                return al_equal(op, "h.is")
            elif al_num_eq(c2, 110):
                return al_equal(op, "h.null?")
            elif al_num_eq(c2, 114):
                return al_equal(op, "h.refine")
            elif al_num_eq(c2, 115):
                return (al_equal(op, "h.str.len") or al_equal(op, "h.str.byte"))
            elif al_num_eq(c2, 118):
                return (al_equal(op, "h.vec.len") or al_equal(op, "h.vec.ref"))
            else:
                return None
        elif (not al_num_eq(c0, 108)):
            return None
        elif al_num_eq(c2, 97):
            return (al_equal(op, "l.add") or (al_equal(op, "l.and") or al_equal(op, "l.add.ovf")))
        elif al_num_eq(c2, 101):
            return al_equal(op, "l.eq")
        elif al_num_eq(c2, 102):
            return (
                al_equal(op, "l.fix.word") or
                (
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
                                                    al_equal(op, "l.fma") or
                                                    (
                                                        al_equal(op, "l.fmsub") or
                                                        (al_equal(op, "l.fcmp") or (al_equal(op, "l.fmin") or al_equal(op, "l.fmax")))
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
        elif al_num_eq(c2, 103):
            return (al_equal(op, "l.gt") or al_equal(op, "l.ge"))
        elif al_num_eq(c2, 108):
            return (
                al_equal(op, "l.load") or
                (
                    al_equal(op, "l.loadx") or
                    (al_equal(op, "l.load.imm") or (al_equal(op, "l.lt") or al_equal(op, "l.le")))
                )
            )
        elif al_num_eq(c2, 109):
            return (al_equal(op, "l.mul") or al_equal(op, "l.mul.ovf"))
        elif al_num_eq(c2, 110):
            return (al_equal(op, "l.ne") or (al_equal(op, "l.neg") or al_equal(op, "l.not")))
        elif al_num_eq(c2, 111):
            return al_equal(op, "l.or")
        elif al_num_eq(c2, 115):
            return (
                al_equal(op, "l.sub") or
                (
                    al_equal(op, "l.sub.ovf") or
                    (
                        al_equal(op, "l.shl") or
                        (
                            al_equal(op, "l.shr") or
                            (al_equal(op, "l.sar") or (al_equal(op, "l.select") or al_equal(op, "l.sext")))
                        )
                    )
                )
            )
        elif al_num_eq(c2, 116):
            return (al_equal(op, "l.tag") or al_equal(op, "l.tc.load"))
        elif al_num_eq(c2, 117):
            return (
                al_equal(op, "l.ult") or
                (al_equal(op, "l.ule") or (al_equal(op, "l.ugt") or al_equal(op, "l.uge")))
            )
        elif al_num_eq(c2, 118):
            return al_equal(op, "l.val.bits")
        elif al_num_eq(c2, 120):
            return al_equal(op, "l.xor")
        elif al_num_eq(c2, 122):
            return al_equal(op, "l.zext")
        else:
            return None

# Reuse is bounded by calls, allocation, mutation, synchronization and GC. In particular,
# raw l.val.bits (and raw loads from heap memory) must not be kept live across a safepoint.
def xa_air_opt_gvn_barrier_p(op, attrs):
    if ((attrs is None) and al_truthy(xa_air_opt_gvn_nonbarrier_fast_p(op))):
        return None
    else:
        info = xa_air_op_info(op)
        return (
            True
            if (info is None)
            else (
                True
                if (not al_num_eq((nth(4, info) & 158), 0))
                else (
                    True
                    if (not al_num_eq((nth(5, info) & 193), 0))
                    else (
                        True
                        if al_equal(op, "l.gc.check")
                        else (True if al_equal(op, "h.case") else xa_air_opt_gvn_special_attrs_p(attrs))
                    )
                )
            )
        )

# Explicit effects, reuse, or safepoints must not be discarded or crossed by GVN.
def xa_air_opt_gvn_special_attrs_p(attrs):
    if (not pairp(attrs)):
        return None
    elif al_truthy(xa_air_opt_gvn_special_key_p(head(attrs))):
        return True
    else:
        return xa_air_opt_gvn_special_attrs_p(tail(attrs))

# Tests one attribute entry (an atom, or a list headed by its key) against eff/effects/safepoint/reuse.
def xa_air_opt_gvn_special_key_p(it):
    k = str((head(it) if pairp(it) else it))
    return (
        al_equal(k, "eff") or
        (al_equal(k, "effects") or (al_equal(k, "safepoint") or al_equal(k, "reuse")))
    )

# Tests whether an attribute or fact list has an entry keyed `key` (an atom, or a list headed by it), matching
# xa-air-v-has-tag-p without printing list entries.
def xa_air_opt_tags_has_p(items, key):
    if (not pairp(items)):
        return None
    elif al_equal(str((head(head(items)) if pairp(head(items)) else head(items))), key):
        return True
    else:
        return xa_air_opt_tags_has_p(tail(items), key)

# True for AIR-H numeric comparison opcodes that are total, NaN-free, and trap-free when both operands carry fix facts.
def xa_air_opt_h_fix2_cmp_p(op):
    if ((al_len(op) < 4) or (not al_num_eq(al_at(op, 0), 104))):
        return None
    else:
        c2 = al_at(op, 2)
        if al_num_eq(c2, 108):
            return (al_equal(op, "h.lt") or al_equal(op, "h.le"))
        elif al_num_eq(c2, 103):
            return (al_equal(op, "h.gt") or al_equal(op, "h.ge"))
        elif al_num_eq(c2, 110):
            return al_equal(op, "h.num.eq")
        elif al_num_eq(c2, 102):
            return (
                al_equal(op, "h.fx.lt") or
                (
                    al_equal(op, "h.fx.le") or
                    (al_equal(op, "h.fx.gt") or (al_equal(op, "h.fx.ge") or al_equal(op, "h.fx.eq")))
                )
            )
        else:
            return None

# Scans `attrs` once to confirm both `(k0 "fix")` and `(k1 "fix")` are present (`bits`: 1=k0, 2=k1).
def xa_air_opt_h_both_fix_attrs_loop(attrs, bits):
    if al_num_eq(bits, 3):
        return True
    elif (not pairp(attrs)):
        return None
    else:
        it = head(attrs)
        if (pairp(it) and pairp(tail(it)) and al_equal(nth(1, it), "fix")):
            k = (head(it) if stringp(head(it)) else str(head(it)))
            if al_equal(k, "k0"):
                return xa_air_opt_h_both_fix_attrs_loop(tail(attrs), (bits | 1))
            elif al_equal(k, "k1"):
                return xa_air_opt_h_both_fix_attrs_loop(tail(attrs), (bits | 2))
            else:
                return xa_air_opt_h_both_fix_attrs_loop(tail(attrs), bits)
        else:
            return xa_air_opt_h_both_fix_attrs_loop(tail(attrs), bits)

# True when `attrs` carries both `(k0 "fix")` and `(k1 "fix")` from AIR-H fact narrowing.
def xa_air_opt_h_both_fix_attrs_p(attrs):
    return (xa_air_opt_h_both_fix_attrs_loop(attrs, 0) if pairp(attrs) else None)

# Returns the logical complement predicate key for AIR-H fixnum and AIR-L integer comparisons, else nil.
def xa_air_opt_gvn_neg_key(key):
    if ((not stringp(key)) or (al_len(key) < 5)):
        return None
    elif (al_num_eq(al_at(key, 0), 104) and (al_len(key) >= 11) and al_num_eq(al_at(key, 2), 102)):
        p = al_sub(key, 0, 11)
        if al_equal(p, "h.fxcmp.lt:"):
            return ("h.fxcmp.ge:" + al_sub(key, 11, al_len(key)))
        elif al_equal(p, "h.fxcmp.ge:"):
            return ("h.fxcmp.lt:" + al_sub(key, 11, al_len(key)))
        elif al_equal(p, "h.fxcmp.le:"):
            return ("h.fxcmp.gt:" + al_sub(key, 11, al_len(key)))
        elif al_equal(p, "h.fxcmp.gt:"):
            return ("h.fxcmp.le:" + al_sub(key, 11, al_len(key)))
        else:
            return None
    elif (al_num_eq(al_at(key, 0), 108) and al_num_eq(al_at(key, 1), 46)):
        return xa_air_opt_gvn_neg_l_key(key)
    else:
        return None

# Selects only single-result expressions whose reuse never creates an effect or hoists a trap,
# dispatching by prefix character to avoid scanning all op names on every instruction.
def xa_air_opt_gvn_op_p(op, hi):
    if (al_len(op) < 3):
        return None
    else:
        c0 = al_at(op, 0)
        c2 = al_at(op, 2)
        if al_truthy(hi):
            return (
                ((al_equal(op, "h.car") or al_equal(op, "h.cdr")) if al_num_eq(c2, 99) else ((
                    al_equal(op, "h.fx.lt") or
                    (
                        al_equal(op, "h.fx.le") or
                        (al_equal(op, "h.fx.gt") or (al_equal(op, "h.fx.ge") or al_equal(op, "h.fx.eq")))
                    )
                ) if al_num_eq(c2, 102) else ((al_equal(op, "h.gt") or al_equal(op, "h.ge")) if al_num_eq(c2, 103) else (al_equal(op, "h.is") if al_num_eq(c2, 105) else ((al_equal(op, "h.lt") or al_equal(op, "h.le")) if al_num_eq(c2, 108) else ((al_equal(op, "h.null?") or al_equal(op, "h.num.eq")) if al_num_eq(c2, 110) else ((al_equal(op, "h.str.len") or al_equal(op, "h.str.byte")) if al_num_eq(c2, 115) else (al_equal(op, "h.vec.len") if al_num_eq(c2, 118) else None))))))))
                if al_num_eq(c0, 104)
                else None
            )
        else:
            return (
                al_or(
                    (al_equal(op, "l.and") if al_num_eq(c2, 97) else (al_equal(op, "l.eq") if al_num_eq(c2, 101) else (al_equal(op, "l.fix.word") if al_num_eq(c2, 102) else ((al_equal(op, "l.gt") or al_equal(op, "l.ge")) if al_num_eq(c2, 103) else (al_equal(op, "l.i64.to.ptr") if al_num_eq(c2, 105) else ((
                        al_equal(op, "l.load.imm") or
                        (al_equal(op, "l.load") or (al_equal(op, "l.lt") or al_equal(op, "l.le")))
                    ) if al_num_eq(c2, 108) else (al_equal(op, "l.ne") if al_num_eq(c2, 110) else ((
                        al_equal(op, "l.ult") or
                        (al_equal(op, "l.ule") or (al_equal(op, "l.ugt") or al_equal(op, "l.uge")))
                    ) if al_num_eq(c2, 117) else (al_equal(op, "l.val.bits") if al_num_eq(c2, 118) else None))))))))),
                    lambda: xa_air_opt_gvn_arith_op_p(op)
                )
                if al_num_eq(c0, 108)
                else None
            )

# Total, effect-free and trap-free AIR-L arithmetic, bitwise, shift, width-change, bitcast and float opcodes that
# GVN keys by opcode and operands (xa-air-opt-gvn-arith-key): equal operands give equal results, so a dominating
# computation can replace a recomputation (float ops included: IEEE results are deterministic for fixed operands).
def xa_air_opt_gvn_arith_op_p(op):
    c2 = (0 if (al_len(op) < 4) else al_at(op, 2))
    if al_num_eq(c2, 97):
        return (al_equal(op, "l.add") or al_equal(op, "l.and"))
    elif al_num_eq(c2, 98):
        return al_equal(op, "l.bitcast")
    elif al_num_eq(c2, 99):
        return (al_equal(op, "l.cvt.f64.i64") or al_equal(op, "l.cvt.i64.f64"))
    elif al_num_eq(c2, 102):
        return (
            al_equal(op, "l.fadd") or
            (
                al_equal(op, "l.fmul") or
                (
                    al_equal(op, "l.fsub") or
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
                                            al_equal(op, "l.fma") or
                                            (al_equal(op, "l.fmsub") or (al_equal(op, "l.fmin") or al_equal(op, "l.fmax")))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    elif al_num_eq(c2, 109):
        return (al_equal(op, "l.mul") or al_equal(op, "l.mulh"))
    elif al_num_eq(c2, 110):
        return (al_equal(op, "l.neg") or al_equal(op, "l.not"))
    elif al_num_eq(c2, 111):
        return al_equal(op, "l.or")
    elif al_num_eq(c2, 115):
        return (
            al_equal(op, "l.sar") or
            (
                al_equal(op, "l.shl") or
                (al_equal(op, "l.shr") or (al_equal(op, "l.sub") or al_equal(op, "l.sext")))
            )
        )
    elif al_num_eq(c2, 116):
        return al_equal(op, "l.trunc")
    elif al_num_eq(c2, 117):
        return al_equal(op, "l.umulh")
    elif al_num_eq(c2, 120):
        return al_equal(op, "l.xor")
    elif al_num_eq(c2, 122):
        return al_equal(op, "l.zext")
    else:
        return None

# Key fragment of one operand of a GVN arithmetic op: `v<len>:<name>` for a variable, `i<n>;` for an integer,
# `f<text>;` for a float immediate and `t<type>;` for a scalar type operand; nil for any other operand (no key).
def xa_air_opt_gvn_arith_opnd_key(a):
    tag = xa_air_v_op_tag(a)
    x = xa_air_v_op_arg1(a)
    if (al_eq(tag, sym("var")) and stringp(x)):
        return ("v" + str(al_len(x)) + ":" + x)
    elif (al_eq(tag, sym("imm-i")) and numberp(x)):
        return ("i" + str(x) + ";")
    elif (al_eq(tag, sym("imm-f")) and stringp(x)):
        return ("f" + x + ";")
    elif (al_eq(tag, sym("imm-type")) and stringp(x)):
        return ("t" + x + ";")
    else:
        return None

# GVN key of an arithmetic op (xa-air-opt-gvn-arith-op-p): `acc` (`#`, the opcode and `|`) followed by every
# operand's self-delimiting fragment, so distinct operand lists never share a key; nil when an operand has no
# fragment. The `#` prefix marks the entry barrier-sensitive (xa-air-opt-gvn-barrier-safe-key-p) whatever its type.
def xa_air_opt_gvn_arith_key(args, acc):
    if (args is None):
        return acc
    else:
        k = xa_air_opt_gvn_arith_opnd_key(head(args))
        if (k is None):
            return None
        else:
            return xa_air_opt_gvn_arith_key(tail(args), (acc + k))

# Keys a proven-fixnum AIR-H comparison under canonical `h.fxcmp.<op>:` prefixes.
def xa_air_opt_gvn_fxcmp_key(op, a, b):
    atag = xa_air_v_op_tag(a)
    btag = xa_air_v_op_tag(b)
    ck = ("h.fxcmp.lt" if (al_equal(op, "h.lt") or al_equal(op, "h.fx.lt")) else ("h.fxcmp.ge" if (al_equal(op, "h.ge") or al_equal(op, "h.fx.ge")) else ("h.fxcmp.le" if (al_equal(op, "h.le") or al_equal(op, "h.fx.le")) else ("h.fxcmp.gt" if (al_equal(op, "h.gt") or al_equal(op, "h.fx.gt")) else ("h.fxcmp.eq" if (al_equal(op, "h.num.eq") or al_equal(op, "h.fx.eq")) else None)))))
    if (ck is None):
        return None
    elif (al_eq(atag, sym("var")) and al_eq(btag, sym("var"))):
        an = xa_air_v_op_arg1(a)
        return (ck + ":v" + str(al_len(an)) + ":" + an + xa_air_v_op_arg1(b))
    elif (al_eq(atag, sym("var")) and al_eq(btag, sym("imm-i"))):
        return (ck + ":vi:" + xa_air_v_op_arg1(a) + ":" + str(xa_air_v_op_arg1(b)))
    elif (al_eq(atag, sym("imm-i")) and al_eq(btag, sym("var"))):
        return (ck + ":iv:" + str(xa_air_v_op_arg1(a)) + ":" + xa_air_v_op_arg1(b))
    else:
        return None

# Keys AIR-L integer comparison tests, canonicalizing only symmetric equality/inequality (`l.eq`/`l.ne`).
def xa_air_opt_gvn_test_key(op, a, b):
    if (al_eq(xa_air_v_op_tag(a), sym("var")) and al_eq(xa_air_v_op_tag(b), sym("imm-i"))):
        return (op + ":i" + str(xa_air_v_op_arg1(b)) + ":" + xa_air_v_op_arg1(a))
    elif (al_eq(xa_air_v_op_tag(b), sym("var")) and al_eq(xa_air_v_op_tag(a), sym("imm-i"))):
        return (op + (":i" if (al_equal(op, "l.eq") or al_equal(op, "l.ne")) else ":ri") + str(xa_air_v_op_arg1(a)) + ":" + xa_air_v_op_arg1(b))
    elif (al_eq(xa_air_v_op_tag(a), sym("var")) and al_eq(xa_air_v_op_tag(b), sym("var"))):
        an = xa_air_v_op_arg1(a)
        return (op + ":v" + str(al_len(an)) + ":" + an + xa_air_v_op_arg1(b))
    else:
        return None

# Keys an eligible expression; length-prefix the arbitrary part of a two-name key. AIR-L arithmetic ops
# (xa-air-opt-gvn-arith-op-p), single-operand ones included, always take their `#` key (xa-air-opt-gvn-arith-key).
def xa_air_opt_gvn_key(op, args, attrs, hi, valtbl):
    a = head(args)
    b = head(tail(args))
    atag = xa_air_v_op_tag(a)
    btag = xa_air_v_op_tag(b)
    if ((not al_truthy(hi)) and al_equal(op, "l.i64.to.ptr")):
        if (pairp(args) and (tail(args) is None) and al_eq(atag, sym("var"))):
            if (attrs is None):
                return ("#l.i64.to.ptr|0|" + xa_air_v_op_arg1(a))
            elif al_equal(attrs, [["cap", "ffi"]]):
                return ("#l.i64.to.ptr|ffi|" + xa_air_v_op_arg1(a))
            else:
                return None
        else:
            return None
    elif (pairp(args) and
        (tail(args) is None) and
        al_eq(atag, sym("var")) and
        (al_truthy(hi) or (not al_truthy(xa_air_opt_gvn_arith_op_p(op))))):
        return (op + ":" + xa_air_v_op_arg1(a))
    elif (al_truthy(hi) and
        al_equal(op, "h.is") and
        al_eq(atag, sym("imm-kind")) and
        al_eq(btag, sym("var"))):
        return (op + ":" + xa_air_v_op_arg1(a) + ":" + xa_air_v_op_arg1(b))
    elif (al_truthy(hi) and
        al_equal(op, "h.str.byte") and
        al_eq(atag, sym("var")) and
        (al_eq(btag, sym("var")) or al_eq(btag, sym("imm-i")))):
        an = xa_air_v_op_arg1(a)
        if al_eq(btag, sym("var")):
            return ("h.str.byte:v" + str(al_len(an)) + ":" + an + xa_air_v_op_arg1(b))
        else:
            return ("h.str.byte:i" + str(xa_air_v_op_arg1(b)) + ":" + an)
    elif (al_truthy(hi) and
        al_truthy(xa_air_opt_h_fix2_cmp_p(op)) and
        al_truthy(xa_air_opt_h_both_fix_attrs_p(attrs))):
        return xa_air_opt_gvn_fxcmp_key(op, a, b)
    elif ((not al_truthy(hi)) and
        al_equal(op, "l.and") and
        al_eq(atag, sym("var")) and
        al_eq(btag, sym("imm-i"))):
        k = xa_air_v_op_arg1(b)
        if al_equal(k, 7):
            return ("l.and:7:" + xa_air_v_op_arg1(a))
        elif al_equal(k, 248):
            return ("l.and:248:" + xa_air_v_op_arg1(a))
        else:
            return xa_air_opt_gvn_arith_key(args, "#l.and|")
    elif ((not al_truthy(hi)) and (attrs is None) and al_truthy(xa_air_opt_l_cmp_op_p(op))):
        return xa_air_opt_gvn_test_key(op, a, b)
    elif ((not al_truthy(hi)) and
        (al_equal(op, "l.load.imm") or al_equal(op, "l.load")) and
        al_eq(atag, sym("imm-type")) and
        (al_eq(btag, sym("var")) or al_eq(btag, sym("imm-data"))) and
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i")) and
        (al_equal(op, "l.load.imm") or
            al_eq(btag, sym("imm-data")) or
            al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(b), valtbl), "val")) or
            al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(b), valtbl), "immutable")))):
        ty = xa_air_v_op_arg1(a)
        return (op + (":var:" if al_eq(btag, sym("var")) else ":data:") + str(xa_air_v_op_arg1(nth(2, args))) + ":" + (ty if stringp(ty) else format_sexp(ty)) + ":" + xa_air_v_op_arg1(b))
    elif ((not al_truthy(hi)) and al_truthy(xa_air_opt_gvn_arith_op_p(op))):
        return xa_air_opt_gvn_arith_key(args, ("#" + op + "|"))
    else:
        return None

# Scans for at least two potentially reusable expressions before building predecessor maps.
def xa_air_opt_gvn_cands_insts(insts, i, n, seen, hi):
    if ((i >= n) or (seen >= 2)):
        return seen
    else:
        op0 = xa_air_inst_op(al_vec_ref(insts, i))
        op = (op0 if stringp(op0) else str(op0))
        return xa_air_opt_gvn_cands_insts(insts, al_wrap((i + 1)), n, (al_wrap((seen + 1)) if al_truthy(xa_air_opt_gvn_op_p(op, hi)) else seen), hi)

# Avoids a dataflow pass on functions too small to have a redundant expression.
def xa_air_opt_gvn_cands_blks_p(blocks, b, nb, seen, hi):
    if (seen >= 2):
        return True
    elif (b >= nb):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        nseen = xa_air_opt_gvn_cands_insts(insts, 0, al_len(insts), seen, hi)
        return xa_air_opt_gvn_cands_blks_p(blocks, al_wrap((b + 1)), nb, nseen, hi)

# Source blocks are visited once, with all of a source's edges processed together. A duplicate can only be
# the head of the predecessor list. Do not scan the accumulated fan-in of shared traps and switch targets.
# local
def xa_air_opt_gvn_pred_add(s, b: int, m):
    prev = m.get(s)
    if al_eq(prev, sym("handler")):
        return m
    elif (pairp(prev) and al_num_eq(head(prev), b)):
        return m
    else:
        return map_put(m, s, cons(b, prev))

# Records a source block's blk-ref and sw-arm targets during the single RPO visit to that source.
# local
def xa_air_opt_l_spred_args(args, b: int, blkidx, spred_m):
    if (args is None):
        return spred_m
    else:
        a = head(args)
        tag = (head(a) if pairp(a) else None)
        s = (blkidx.get(nth(1, a)) if al_eq(tag, sym("blk-ref")) else ((
            lambda bref:
                (blkidx.get(nth(1, bref)) if (pairp(bref) and al_eq(head(bref), sym("blk-ref"))) else None)
        )(nth(2, a)) if al_eq(tag, sym("sw-arm")) else None))
        return xa_air_opt_l_spred_args(tail(args), b, blkidx, (spred_m if (s is None) else xa_air_opt_gvn_pred_add(s, b, spred_m)))

# Marks body-level transfers because they do not execute the source block's normal exit.
def xa_air_opt_gvn_abnormal_args(args, blkidx, preds):
    if (args is None):
        return preds
    else:
        a = head(args)
        ref = (nth(2, a) if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) else a)
        s = (blkidx.get(nth(1, ref)) if al_eq(xa_air_v_op_tag(ref), sym("blk-ref")) else None)
        return xa_air_opt_gvn_abnormal_args(tail(args), blkidx, (preds if (s is None) else map_put(preds, s, sym("handler"))))

# Marks handler targets so they cannot inherit a source block's normal-exit state.
# h.case is a body-level dispatch outside the optimizer's normal RPO model; skip GVN for that function.
def xa_air_opt_gvn_body_preds(insts, i, n, blkidx, preds):
    if (i >= n):
        return preds
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        if (al_equal(op, "h.case") or al_eq(op, sym("h.case"))):
            return None
        elif (al_equal(op, "h.catch.enter") or al_eq(op, sym("h.catch.enter"))):
            return xa_air_opt_gvn_body_preds(insts, al_wrap((i + 1)), n, blkidx, xa_air_opt_gvn_abnormal_args(xa_air_inst_args(ins), blkidx, preds))
        else:
            return xa_air_opt_gvn_body_preds(insts, al_wrap((i + 1)), n, blkidx, preds)

# Builds predecessor lists from reachable blocks, rejecting unmodelled transfers in the same scan.
def xa_air_opt_gvn_preds(rpo, blocks, blkidx, preds):
    if ((preds is None) or (rpo is None)):
        return preds
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        p1 = (preds if (term is None) else xa_air_opt_l_spred_args(xa_air_term_args(term), b, blkidx, preds))
        insts = xa_air_blk_insts(blk)
        return xa_air_opt_gvn_preds(tail(rpo), blocks, blkidx, xa_air_opt_gvn_body_preds(insts, 0, al_len(insts), blkidx, p1))

# Records a value and its guaranteed facts so reuse cannot discard a stronger SSA fact.
def xa_air_opt_gvn_def(dst, facts):
    return [xa_air_v_dst_name(dst), xa_air_v_dst_type(dst), facts]

# Copies an unchanged prefix into a reverse accumulator once GVN first edits a block.
def xa_air_opt_gvn_prefix(insts, i, end, acc):
    if (i >= end):
        return acc
    else:
        return xa_air_opt_gvn_prefix(insts, al_wrap((i + 1)), end, cons(al_vec_ref(insts, i), acc))

# True for GVN keys that depend on a load from heap, raw memory, or TLS (`l.load`, `l.loadx`, `l.tc.load`).
# `l.load.imm` reads an immutable static and is left pure. Predicate aliases (keys prefixed with `?`) are
# classified by their underlying expression key so complementary branch facts stay consistent.
def xa_air_opt_gvn_key_mem_p(key: str):
    if (not stringp(key)):
        return None
    else:
        n = al_len(key)
        off = (1 if ((n > 0) and al_num_eq(al_at(key, 0), 63)) else 0)
        return (
            (
                (
                    al_or(
                        (
                            (
                                (
                                    (
                                        (
                                            lambda c6:
                                                (
                                                    al_bool(al_num_eq(c6, 58)) or
                                                    (
                                                        al_bool(al_num_eq(c6, 120)) and
                                                        (al_bool((n >= al_wrap((off + 8)))) and al_bool(al_num_eq(al_at(key, al_wrap((off + 7))), 58)))
                                                    )
                                                )
                                        )(al_at(key, al_wrap((off + 6))))
                                        if al_num_eq(al_at(key, al_wrap((off + 5))), 100)
                                        else None
                                    )
                                    if al_num_eq(al_at(key, al_wrap((off + 4))), 97)
                                    else None
                                )
                                if al_num_eq(al_at(key, al_wrap((off + 3))), 111)
                                else None
                            )
                            if al_num_eq(al_at(key, al_wrap((off + 2))), 108)
                            else None
                        ),
                        lambda: (
                            al_bool((n >= al_wrap((off + 10)))) and
                            (
                                al_bool(al_num_eq(al_at(key, al_wrap((off + 2))), 116)) and
                                (
                                    al_bool(al_num_eq(al_at(key, al_wrap((off + 3))), 99)) and
                                    (
                                        al_bool(al_num_eq(al_at(key, al_wrap((off + 4))), 46)) and
                                        (
                                            al_bool(al_num_eq(al_at(key, al_wrap((off + 5))), 108)) and
                                            (
                                                al_bool(al_num_eq(al_at(key, al_wrap((off + 6))), 111)) and
                                                (
                                                    al_bool(al_num_eq(al_at(key, al_wrap((off + 7))), 97)) and
                                                    (
                                                        al_bool(al_num_eq(al_at(key, al_wrap((off + 8))), 100)) and
                                                        al_bool(al_num_eq(al_at(key, al_wrap((off + 9))), 58))
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                    if al_num_eq(al_at(key, al_wrap((off + 1))), 46)
                    else None
                )
                if al_num_eq(al_at(key, off), 108)
                else None
            )
            if (n >= al_wrap((off + 7)))
            else None
        )

# True when a stored pmap entry's dst type is safe to live across a call-level barrier without triggering
# AIR MIR rule R1 (raw unboxed values in callee-saved GC-root registers at a call). `val`-typed entries
# are GC-rooted; `b1`-typed predicate results are never placed in GC-root registers. Raw `i64`/`f64`/`ptr`
# dst types are rejected: extending their SSA live range across a call would be the R1 violation itself.
def xa_air_opt_gvn_entry_safe_across_call_p(ent):
    return (
        (
            (lambda ty: (al_equal(ty, "val") or al_equal(ty, "b1")))(nth(1, ent))
            if pairp(tail(ent))
            else None
        )
        if pairp(ent)
        else None
    )

# Iterator rebuilding a pmap on a GVN barrier, keeping only entries whose key is not memory-dependent and
# whose stored dst type is safe to keep live across a call (`val`/`b1`). Raw `i64`/`f64`/`ptr` dst types
# are dropped: extending their SSA live range across a safepoint would trigger AIR MIR rule R1.
# Filters a GVN map to barrier-safe entries via unordered `map-fold` (zero `map-keys` sort).
def xa_air_opt_gvn_filter_map(src):
    return al_map_fold((lambda acc, k, ent: (
        xa_air_opt_pmap_add(acc, k, ent)
        if ((not (ent is None)) and
            al_truthy(xa_air_opt_gvn_barrier_safe_key_p(k)) and
            al_truthy(xa_air_opt_gvn_entry_safe_across_call_p(ent)))
        else acc
    )), xa_air_opt_pmap_empty(), src)

# Replaces the full wipe on a call/safepoint GVN barrier: keeps call-safe pure `val`/`b1` keys (R1-safe).
def xa_air_opt_gvn_filter_pure(pm):
    if al_num_eq(al_len(pm[0]), 0):
        return pm
    else:
        return xa_air_opt_gvn_av_of(xa_air_opt_gvn_av_safe(pm))

# GVN availability state: a persistent-LCA scalar map whose slot 3 carries the pmap of its barrier-safe entries
# (xa-air-opt-gvn-safe-p), kept in step on every insert and join so a barrier swaps to it in O(1).
def xa_air_opt_gvn_av_of(spm):
    return [spm[0], spm[1], spm[2], spm]

# The empty GVN availability state.
def xa_air_opt_gvn_av_empty():
    return xa_air_opt_gvn_av_of(xa_air_opt_pmap_empty())

# True when entry `ent` under `key` survives a GVN barrier (the same test as xa-air-opt-gvn-filter-keys).
def xa_air_opt_gvn_safe_p(key, ent):
    return (
        (
            xa_air_opt_gvn_entry_safe_across_call_p(ent)
            if al_truthy(xa_air_opt_gvn_barrier_safe_key_p(key))
            else None
        )
        if (not (ent is None))
        else None
    )

# True when a GVN key may survive a barrier: not memory-dependent (xa-air-opt-gvn-key-mem-p) and not an arithmetic
# key (`#` prefix), whose operands may be raw pointer bits that a moving GC invalidates.
def xa_air_opt_gvn_barrier_safe_key_p(key):
    return (
        al_bool((not al_truthy(xa_air_opt_gvn_key_mem_p(key)))) and
        al_bool((not al_truthy(xa_air_opt_gvn_arith_key_p(key))))
    )

# True for an arithmetic GVN key (xa-air-opt-gvn-arith-key), which its `#` prefix marks.
def xa_air_opt_gvn_arith_key_p(key):
    return (stringp(key) and (al_bool((al_len(key) > 0)) and al_bool(al_num_eq(al_at(key, 0), 35))))

# Barrier-safe pmap of a GVN state (rebuilt by filtering when the state lacks slot 3).
def xa_air_opt_gvn_av_safe(av):
    m = av[0]
    if (al_len(av) > 3):
        return av[3]
    elif al_num_eq(al_len(m), 0):
        return av
    else:
        return xa_air_opt_gvn_filter_map(m)

# Adds an entry the caller proved absent to a GVN state, mirroring it into the safe pmap when it survives barriers.
def xa_air_opt_gvn_av_add(av, key, ent):
    f = xa_air_opt_pmap_add(av, key, ent)
    s = xa_air_opt_gvn_av_safe(av)
    return [
        f[0],
        f[1],
        f[2],
        (s if (not al_truthy(xa_air_opt_gvn_safe_p(key, ent))) else (f if al_eq(s[0], av[0]) else xa_air_opt_pmap_add(s, key, ent)))
    ]

# Inserts an entry into a GVN state only when its key is absent.
def xa_air_opt_gvn_av_put(av, key, ent):
    if (key in av[0]):
        return av
    else:
        return xa_air_opt_gvn_av_add(av, key, ent)

# Joins two GVN states: the full maps intersect as before and the safe pmaps intersect alongside (reusing `f` directly
# whenever both inputs are already barrier-safe, cutting AIR-H and pure AIR-L join work in half).
def xa_air_opt_gvn_av_inter(a1, a2):
    f = xa_air_opt_pmap_inter(a1, a2)
    if al_eq(f, a1):
        return a1
    elif al_eq(f, a2):
        return a2
    elif al_num_eq(f[2], 0):
        return xa_air_opt_gvn_av_empty()
    else:
        s1 = xa_air_opt_gvn_av_safe(a1)
        s2 = xa_air_opt_gvn_av_safe(a2)
        return [
            f[0],
            f[1],
            f[2],
            (f if (al_eq(s1[0], a1[0]) and al_eq(s2[0], a2[0])) else xa_air_opt_pmap_inter(s1, s2))
        ]

# Give only the unindexed, plain i64 sandbox load a canonical key. Ordinary GVN barriers
# invalidate it (including raw stores that may alias TC), and joins require a common definition.
def xa_air_opt_gvn_sandbox_key(args, attrs):
    a = head(args)
    b = head(tail(args))
    if ((attrs is None) and
        (tail(tail(args)) is None) and
        al_eq(xa_air_v_op_tag(a), sym("imm-type")) and
        al_equal(xa_air_v_op_arg1(a), "i64") and
        al_eq(xa_air_v_op_tag(b), sym("imm-sym")) and
        al_equal(xa_air_v_op_arg1(b), "sandbox")):
        return "l.tc.load:sandbox"
    else:
        return None

# Reuses an available definition or materializes a predicate whose outcome is known on this path. In a `cold`
# block (`cold`) arithmetic entries (`#` keys) are neither reused nor recorded: reusing a hot-path value there would
# stretch its live range over the hot path (often into a spill slot stored on every iteration) to save work that
# rarely runs.
# local
def xa_air_opt_gvn_insts(insts: list[Any], i: int, n: int, av, cold, subst, tests, acc, chg, hi, valtbl, vctx, lb1):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), av, subst, tests, chg, vctx, lb1]
    else:
        orig = al_vec_ref(insts, i)
        ins = (orig if al_num_eq(al_len(subst), 0) else xa_air_opt_subst_inst(orig, subst))
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        sb_load = (al_bool((not al_truthy(hi))) and al_equal(op, "l.tc.load"))
        eligible = (sb_load if al_truthy(sb_load) else xa_air_opt_gvn_op_p(op, hi))
        dsts = (xa_air_inst_dsts(ins) if al_truthy(eligible) else None)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        vctx1 = (
            (
                lambda ds:
                    (
                        xa_air_opt_gvn_track_vdef(
                            op,
                            xa_air_inst_args(ins),
                            xa_air_v_dst_name(head(ds)),
                            xa_air_inst_facts(ins),
                            valtbl,
                            vctx
                        )
                        if (pairp(ds) and (tail(ds) is None))
                        else vctx
                    )
            )((dsts if al_truthy(eligible) else xa_air_inst_dsts(ins)))
            if ((not (vctx is None)) and
                al_truthy((
                    lambda n_2:
                        (
                            (al_bool(al_num_eq(n_2, 10)) and al_bool(al_num_eq(al_at(op, 2), 118))) or
                            (
                                (al_bool(al_num_eq(n_2, 8)) and al_bool(al_num_eq(al_at(op, 2), 114))) or
                                (
                                    al_bool(al_num_eq(n_2, 5)) and
                                    (
                                        al_bool(al_num_eq(al_at(op, 2), 97)) and
                                        (al_bool(al_num_eq(al_at(op, 3), 110)) and al_bool((al_len(nth(1, vctx)) > 0)))
                                    )
                                )
                            )
                        )
                )(al_len(op))))
            else vctx
        )
        av_m = av[0]
        av_nonempty = al_bool((al_len(av_m) > 0))
        facts = (xa_air_inst_facts(ins) if al_truthy(one) else None)
        attrs = (xa_air_inst_attrs(ins) if (al_truthy(one) or al_truthy(av_nonempty)) else None)
        iargs = (xa_air_inst_args(ins) if al_truthy(one) else None)
        key0 = (
            (xa_air_opt_gvn_sandbox_key(iargs, attrs) if al_truthy(sb_load) else (xa_air_opt_gvn_key(op, iargs, attrs, hi, valtbl) if ((vctx1 is None) or al_num_eq(al_len(nth(0, vctx1)), 0)) else xa_air_opt_gvn_key_ref(op, iargs, attrs, hi, valtbl, nth(0, vctx1))))
            if (al_truthy(one) and
                ((facts is None) or
                    (not (al_truthy(xa_air_opt_tags_has_p(facts, "unique")) or
                        al_truthy(xa_air_opt_tags_has_p(facts, "young"))))) and
                (not al_truthy(xa_air_opt_gvn_special_attrs_p(attrs))))
            else None
        )
        key = (None if (al_truthy(cold) and al_truthy(xa_air_opt_gvn_arith_key_p(key0))) else key0)
        sub_chg = (chg if al_truthy(chg) else al_bool((not al_eq(orig, ins))))
        if (key is None):
            next = (av if (not al_truthy(av_nonempty)) else (xa_air_opt_gvn_av_empty() if al_equal(op, "h.arena.exit") else (xa_air_opt_gvn_filter_store(av, op, xa_air_inst_args(ins), valtbl) if ((not al_truthy(hi)) and
                (attrs is None) and
                (al_equal(op, "l.store") or al_equal(op, "l.storex"))) else (xa_air_opt_gvn_on_barrier(op, attrs, av, vctx1, valtbl) if al_truthy(xa_air_opt_gvn_barrier_p(op, attrs)) else av))))
            nacc = (cons(ins, acc) if al_truthy(chg) else (cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) if al_truthy(sub_chg) else None))
            return xa_air_opt_gvn_insts(insts, al_wrap((i + 1)), n, next, cold, subst, tests, nacc, sub_chg, hi, valtbl, vctx1, xa_air_opt_gvn_lb1_next(op, attrs, lb1))
        else:
            dst = head(dsts)
            name = xa_air_v_dst_name(dst)
            hit = (av_m.get(key) if al_truthy(av_nonempty) else None)
            pred = (
                (
                    True
                    if al_equal(op, "h.is")
                    else (True if al_equal(op, "h.null?") else xa_air_opt_h_fix2_cmp_p(op))
                )
                if al_truthy(hi)
                else xa_air_opt_l_cmp_op_p(op)
            )
            vinfo = (
                xa_air_opt_gvn_vpred_info(op, iargs, attrs, vctx1)
                if ((not (vctx1 is None)) and
                    al_truthy(pred) and
                    (attrs is None) and
                    al_num_eq(al_len(op), 4) and
                    al_truthy((lambda c2: (al_bool(al_num_eq(c2, 101)) or al_bool(al_num_eq(c2, 110))))(al_at(op, 2))) and
                    ((al_len(nth(1, vctx1)) > 0) or (al_len(nth(2, vctx1)) > 0)))
                else None
            )
            known0 = (nth(3, av_m.get(("?" + key))) if (al_truthy(pred) and al_truthy(av_nonempty)) else None)
            known = (
                xa_air_opt_gvn_vpred_lookup(vinfo, av_m)
                if ((known0 is None) and (not (vinfo is None)) and al_truthy(av_nonempty))
                else known0
            )
            if ((not (known is None)) and
                (al_truthy(hi) or al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(dst), "b1")))):
                src = xa_air_inst_src(ins)
                truth = al_eq(known, sym("true"))
                prefix = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
                return xa_air_opt_gvn_insts(insts, al_wrap((i + 1)), n, av, cold, subst, map_put(tests, name, known), cons(
                    (
                        xa_air_opt_h_b1_fold_inst(dsts, src, attrs, truth)
                        if al_truthy(hi)
                        else xa_air_opt_l_b1_fold_inst(dsts, src, attrs, truth)
                    ),
                    prefix
                ), True, hi, valtbl, vctx1, lb1)
            elif (pairp(hit) and
                al_truthy(xa_air_type_eq_p(xa_air_v_dst_type(dst), nth(1, hit))) and
                (al_truthy(hi) or (not al_truthy(pred)) or (head(hit) in lb1)) and
                ((facts is None) or al_equal(facts, nth(2, hit)))):
                return xa_air_opt_gvn_insts(insts, al_wrap((i + 1)), n, av, cold, map_put(subst, name, [sym("var"), head(hit)]), tests, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True, hi, valtbl, vctx1, lb1)
            else:
                nacc = (cons(ins, acc) if al_truthy(chg) else (cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) if al_truthy(sub_chg) else None))
                vctx2 = (
                    vctx1
                    if (vinfo is None)
                    else [nth(0, vctx1), nth(1, vctx1), nth(2, vctx1), map_put(nth(3, vctx1), name, vinfo)]
                )
                return xa_air_opt_gvn_insts(insts, al_wrap((i + 1)), n, (xa_air_opt_gvn_av_add(av, key, xa_air_opt_gvn_def(dst, facts)) if (hit is None) else av), cold, subst, (map_put(tests, name, key) if al_truthy(pred) else tests), nacc, sub_chg, hi, valtbl, vctx2, (map_put(lb1, name, True) if ((not al_truthy(hi)) and al_truthy(pred)) else lb1))

# Applies branch outcome (and logical complement for proven-fixnum AIR-H comparisons) on just the corresponding edge.
def xa_air_opt_gvn_in_edge(state, bname):
    av = head(state)
    br = tail(state)
    if ((not pairp(br)) or al_eq(head(br), sym("only"))):
        return av
    else:
        key = nth(0, br)
        truth = (sym("true") if al_equal(bname, nth(1, br)) else (sym("false") if al_equal(bname, nth(2, br)) else None))
        if (truth is None):
            return av
        else:
            def_ = av[0].get(key)
            av1 = xa_air_opt_gvn_av_put(av, ("?" + key), [head(def_), nth(1, def_), nth(2, def_), truth])
            nkey = xa_air_opt_gvn_neg_key(key)
            av2 = (
                av1
                if (nkey is None)
                else (
                    lambda ndef:
                        (
                            lambda origin:
                                xa_air_opt_gvn_av_put(av1, ("?" + nkey), [
                                    head(origin),
                                    nth(1, origin),
                                    nth(2, origin),
                                    (sym("false") if al_eq(truth, sym("true")) else sym("true"))
                                ])
                        )((def_ if (ndef is None) else ndef))
                )(av[0].get(nkey))
            )
            if pairp(tail(tail(tail(br)))):
                return xa_air_opt_gvn_vpred_edge(av2, nth(3, br), al_eq(truth, sym("true")))
            else:
                return av2

# Fast GVN join with dead-edge skipping enabled only after a branch fold (`has-dead-p`).
# local
def xa_air_opt_gvn_in_opt(preds, exit_m, bname, has_dead_p):
    if (not pairp(preds)):
        return xa_air_opt_gvn_av_empty()
    else:
        state = exit_m.get(head(preds))
        if (state is None):
            return xa_air_opt_gvn_av_empty()
        elif (tail(preds) is None):
            if (tail(state) is None):
                return head(state)
            elif (al_truthy(has_dead_p) and al_truthy(xa_air_opt_gvn_edge_dead_p(state, bname))):
                return sym("dead")
            else:
                return xa_air_opt_gvn_in_edge(state, bname)
        elif al_truthy(has_dead_p):
            return xa_air_opt_gvn_in_multi(preds, exit_m, bname)
        elif ((not pairp(tail(state))) and al_num_eq(head(state)[2], 0)):
            return xa_air_opt_gvn_av_empty()
        elif (not al_truthy(xa_air_opt_gvn_preds_ok_p(tail(preds), exit_m))):
            return xa_air_opt_gvn_av_empty()
        else:
            return xa_air_opt_gvn_in_rest(tail(preds), exit_m, bname, xa_air_opt_gvn_in_edge(state, bname))

# Starts handler or loop-entry paths without facts not proven on each incoming edge; skips dead edges folded away in RPO.
def xa_air_opt_gvn_in(preds, exit_m, bname):
    return xa_air_opt_gvn_in_opt(preds, exit_m, bname, True)

# Describes a branch only if its defining test is still available after walking the block.
def xa_air_opt_gvn_branch(term, av, tests):
    if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br") and (al_len(av[0]) > 0)):
        args = xa_air_term_args(term)
        c = head(args)
        name = (xa_air_v_op_arg1(c) if al_eq(xa_air_v_op_tag(c), sym("var")) else None)
        key = (None if (name is None) else tests.get(name))
        tn = xa_air_v_op_arg1(nth(1, args))
        fn = xa_air_v_op_arg1(nth(2, args))
        if (stringp(key) and (not al_equal(tn, fn)) and al_equal(head(av[0].get(key)), name)):
            return [key, tn, fn]
        else:
            return None
    else:
        return None

# Folds a branch using its known predicate or collapses two identical edges.
def xa_air_opt_gvn_term(term, av, tests):
    if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br")):
        args = xa_air_term_args(term)
        c = head(args)
        name = (xa_air_v_op_arg1(c) if al_eq(xa_air_v_op_tag(c), sym("var")) else None)
        key = (None if (name is None) else tests.get(name))
        av_m = av[0]
        edge = (av_m.get(("?" + key)) if (stringp(key) and (al_len(av_m) > 0)) else None)
        truth = ((nth(3, edge) if al_equal(name, head(edge)) else None) if stringp(key) else key)
        a = nth(1, args)
        b = nth(2, args)
        if (al_eq(truth, sym("true")) or al_equal(a, b)):
            return xa_air_mk_term("jump", [a], xa_air_term_src(term), xa_air_term_attrs(term))
        elif al_eq(truth, sym("false")):
            return xa_air_mk_term("jump", [b], xa_air_term_src(term), xa_air_term_attrs(term))
        else:
            return term
    else:
        return term

# True when a terminator names no successor block (`ret`, `trap`, tail calls): its block's exit state is never read.
def xa_air_opt_gvn_no_succ_p(term):
    return (True if (term is None) else xa_air_opt_gvn_no_blkref_p(xa_air_term_args(term)))

# True when no operand is a `blk-ref` or `sw-arm` CFG edge.
def xa_air_opt_gvn_no_blkref_p(args):
    if (args is None):
        return True
    elif (pairp(head(args)) and
        (al_eq(head(head(args)), sym("blk-ref")) or al_eq(head(head(args)), sym("sw-arm")))):
        return None
    else:
        return xa_air_opt_gvn_no_blkref_p(tail(args))

# Visits reachable blocks in RPO, keeping separate availability, copy, and predicate tables. An instruction-free
# terminal (a shared trap or bare `ret`) cannot introduce a normal or exceptional successor. Rewrite any operands but
# skip its potentially quadratic predecessor intersection, instruction walk, and unused exit-state insertion.
# local
# !unique: edits: !map
def xa_air_opt_gvn_rpo_opt(rpo, blocks: list[Any], pred_m, exit_m, subst, tests, edits: dict[Any, Any], cfg_chg, hi, valtbl, has_hnd, vctx):
    if (rpo is None):
        return [subst, edits, cfg_chg, exit_m, tests]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        bparams = xa_air_blk_params(blk)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        term0 = xa_air_blk_term(blk)
        battrs = xa_air_blk_attrs(blk)
        if (al_num_eq(ni, 0) and al_truthy(xa_air_opt_gvn_no_succ_p(term0))):
            nt = (term0 if al_num_eq(al_len(subst), 0) else xa_air_opt_subst_term(term0, subst))
            return xa_air_opt_gvn_rpo_opt(tail(rpo), blocks, pred_m, exit_m, subst, tests, (
                edits
                if al_eq(nt, term0)
                else map_put(edits, b, xa_air_mk_blk(b, bname, bparams, insts, nt, battrs))
            ), cfg_chg, hi, valtbl, has_hnd, vctx)
        else:
            preds = (
                None
                if (al_num_eq(b, 0) or
                    (al_truthy(has_hnd) and al_truthy(xa_air_opt_tags_has_p(battrs, "handler"))))
                else pred_m.get(b)
            )
            in_ = xa_air_opt_gvn_in_opt(preds, exit_m, bname, cfg_chg)
            if al_eq(in_, sym("dead")):
                ni2 = (
                    insts
                    if al_num_eq(al_len(subst), 0)
                    else xa_air_opt_subst_insts_if_changed(insts, 0, ni, subst)
                )
                nt2 = (term0 if al_num_eq(al_len(subst), 0) else xa_air_opt_subst_term(term0, subst))
                return xa_air_opt_gvn_rpo_opt(tail(rpo), blocks, pred_m, map_put(exit_m, b, cons(xa_air_opt_gvn_av_empty(), sym("dead"))), subst, tests, (
                    edits
                    if (al_eq(ni2, insts) and al_eq(nt2, term0))
                    else map_put(edits, b, xa_air_mk_blk(b, bname, bparams, ni2, nt2, battrs))
                ), cfg_chg, hi, valtbl, has_hnd, vctx)
            else:
                ir = xa_air_opt_gvn_insts(insts, 0, ni, in_, (xa_air_opt_tags_has_p(battrs, "cold") if (not al_truthy(hi)) else None), subst, tests, None, None, hi, valtbl, vctx, {})
                av = nth(1, ir)
                nsubst = nth(2, ir)
                ntests = nth(3, ir)
                nvctx = nth(5, ir)
                term = (term0 if al_num_eq(al_len(nsubst), 0) else xa_air_opt_subst_term(term0, nsubst))
                nterm = xa_air_opt_gvn_term(term, av, ntests)
                ed_p = al_or(nth(4, ir), lambda: al_bool((not al_eq(nterm, term0))))
                no_s = xa_air_opt_gvn_no_succ_p(nterm)
                folded_j = (
                    al_bool((not al_truthy(no_s))) and
                    (al_bool((not al_eq(nterm, term))) and al_equal(str(xa_air_term_op(nterm)), "jump"))
                )
                br0 = (
                    None
                    if (al_truthy(no_s) or al_truthy(folded_j))
                    else xa_air_opt_gvn_branch_ex(nterm, av, ntests, nth(6, ir))
                )
                br1 = (cons(sym("only"), xa_air_v_op_arg1(head(xa_air_term_args(nterm)))) if al_truthy(folded_j) else (br0 if ((br0 is None) or (nvctx is None) or al_num_eq(al_len(nth(3, nvctx)), 0)) else (
                    lambda vi:
                        (br0 if (vi is None) else [nth(0, br0), nth(1, br0), nth(2, br0), vi])
                )((nth(3, nvctx)).get(xa_air_v_op_arg1(head(xa_air_term_args(nterm)))))))
                return xa_air_opt_gvn_rpo_opt(tail(rpo), blocks, pred_m, (exit_m if al_truthy(no_s) else map_put(exit_m, b, cons(av, br1))), nsubst, ntests, (
                    map_put(edits, b, xa_air_mk_blk(b, bname, bparams, nth(0, ir), nterm, battrs))
                    if al_truthy(ed_p)
                    else edits
                ), (cfg_chg if al_truthy(cfg_chg) else al_bool((not al_eq(nterm, term)))), hi, valtbl, has_hnd, nvctx)

# Compatibility wrapper running GVN RPO walk with handler checks enabled.
def xa_air_opt_gvn_rpo(rpo, blocks, pred_m, exit_m, subst, tests, edits, cfg_chg, hi, valtbl):
    return xa_air_opt_gvn_rpo_opt(rpo, blocks, pred_m, exit_m, subst, tests, ({} if al_num_eq(al_len(edits), 0) else xa_air_copy_to_umap(map_keys(edits), edits, {})), cfg_chg, hi, valtbl, True, (None if al_truthy(hi) else [{}, {}, {}, {}]))

# In-place `!map` predecessor-edge builder for `xa-air-opt-gvn-preds-opt`; returns `nil` on `h.case`.
# local
# !unique: preds: !map
def xa_air_opt_gvn_preds_u(rpo, blocks: list[Any], blkidx, scan_insts_p, b: int, targs, insts, i: int, ni: int, ab_args, preds: dict[Any, Any]):
    if pairp(targs):
        a = head(targs)
        tag = (head(a) if pairp(a) else None)
        s = (blkidx.get(nth(1, a)) if al_eq(tag, sym("blk-ref")) else ((
            lambda bref:
                (blkidx.get(nth(1, bref)) if (pairp(bref) and al_eq(head(bref), sym("blk-ref"))) else None)
        )(nth(2, a)) if al_eq(tag, sym("sw-arm")) else None))
        prev = (None if (s is None) else preds.get(s))
        skip = (
            al_bool((s is None)) or
            (al_eq(prev, sym("handler")) or (pairp(prev) and al_bool(al_num_eq(head(prev), b))))
        )
        return xa_air_opt_gvn_preds_u(rpo, blocks, blkidx, scan_insts_p, b, tail(targs), insts, i, ni, None, (preds if al_truthy(skip) else map_put(preds, s, cons(b, prev))))
    elif pairp(ab_args):
        a = head(ab_args)
        ref = (nth(2, a) if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) else a)
        s = (blkidx.get(nth(1, ref)) if al_eq(xa_air_v_op_tag(ref), sym("blk-ref")) else None)
        return xa_air_opt_gvn_preds_u(rpo, blocks, blkidx, scan_insts_p, b, None, insts, i, ni, tail(ab_args), (preds if (s is None) else map_put(preds, s, sym("handler"))))
    elif (i < ni):
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        if (al_equal(op, "h.case") or al_eq(op, sym("h.case"))):
            return None
        elif (al_equal(op, "h.catch.enter") or al_eq(op, sym("h.catch.enter"))):
            return xa_air_opt_gvn_preds_u(rpo, blocks, blkidx, scan_insts_p, b, None, insts, al_wrap((i + 1)), ni, xa_air_inst_args(ins), preds)
        else:
            return xa_air_opt_gvn_preds_u(rpo, blocks, blkidx, scan_insts_p, b, None, insts, al_wrap((i + 1)), ni, None, preds)
    elif (rpo is None):
        return preds
    else:
        nb = head(rpo)
        blk = al_vec_ref(blocks, nb)
        term = xa_air_blk_term(blk)
        is_ = (xa_air_blk_insts(blk) if al_truthy(scan_insts_p) else None)
        return xa_air_opt_gvn_preds_u(tail(rpo), blocks, blkidx, scan_insts_p, nb, (None if (term is None) else xa_air_term_args(term)), is_, 0, (0 if (is_ is None) else al_len(is_)), None, preds)

# Builds predecessor lists from reachable blocks, skipping instruction scans when no handler/h.case is possible.
def xa_air_opt_gvn_preds_opt(rpo, blocks, blkidx, preds, scan_insts_p):
    if (preds is None):
        return None
    else:
        return xa_air_opt_gvn_preds_u(rpo, blocks, blkidx, scan_insts_p, 0, None, None, 0, 0, None, ({} if al_num_eq(al_len(preds), 0) else xa_air_copy_to_umap(map_keys(preds), preds, {})))

# Runs availability-driven GVN and branch folding; tracks `h.refine` / `vtag` predicates only when `vtrack-p` is true.
# local
def xa_air_opt_gvn_opt_aux_v(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p, vtrack_p):
    nb = al_len(blocks)
    if (not al_truthy(xa_air_opt_gvn_cands_blks_p(blocks, 0, nb, 0, hi))):
        return [blocks, None, None, rr_opt, None]
    elif (al_num_eq(nb, 1) and
        (not al_truthy(hi)) and
        (not al_truthy(has_hnd)) and
        (not al_truthy(scan_body_p)) and
        al_truthy(xa_air_opt_gvn_no_succ_p(xa_air_blk_term(blocks[0])))):
        blk = blocks[0]
        insts = xa_air_blk_insts(blk)
        term0 = xa_air_blk_term(blk)
        battrs = xa_air_blk_attrs(blk)
        ir = xa_air_opt_gvn_insts(insts, 0, al_len(insts), xa_air_opt_gvn_av_empty(), xa_air_opt_tags_has_p(battrs, "cold"), {}, {}, None, None, None, valtbl, ([{}, {}, {}, {}] if al_truthy(vtrack_p) else None), {})
        nsubst = nth(2, ir)
        term = (term0 if al_num_eq(al_len(nsubst), 0) else xa_air_opt_subst_term(term0, nsubst))
        if (al_truthy(nth(4, ir)) or (not al_eq(term, term0))):
            return [
                [xa_air_mk_blk(0, xa_air_blk_name(blk), xa_air_blk_params(blk), nth(0, ir), term, battrs)],
                True,
                None,
                rr_opt,
                None
            ]
        else:
            return [blocks, None, None, rr_opt, None]
    else:
        rr_in = (xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd) if (rr_opt is None) else rr_opt)
        rpo = head(rr_in)
        pred_m = xa_air_opt_gvn_preds_opt(rpo, blocks, blkidx, {}, (hi if al_truthy(hi) else (has_hnd if al_truthy(has_hnd) else scan_body_p)))
        if (pred_m is None):
            return [blocks, None, None, rr_in, None]
        else:
            rr = xa_air_opt_gvn_rpo_opt(rpo, blocks, pred_m, {}, {}, {}, {}, None, hi, valtbl, has_hnd, ([{}, {}, {}, {}] if al_truthy(vtrack_p) else None))
            subst = nth(0, rr)
            edits = nth(1, rr)
            aux = [nth(3, rr), nth(4, rr), pred_m, rr_in, nth(2, rr)]
            if al_num_eq(al_len(edits), 0):
                return [blocks, None, None, rr_in, aux]
            else:
                merged = xa_air_opt_h_merge_blks(blocks, 0, nb, edits, None)
                all_vis = al_bool(al_num_eq(xa_list_len(rpo), nb))
                cfg_chg = nth(2, rr)
                return [
                    (
                        merged
                        if (al_num_eq(al_len(subst), 0) or al_truthy(all_vis))
                        else xa_air_opt_apply_subst_blks(merged, 0, nb, subst, None)
                    ),
                    True,
                    cfg_chg,
                    (None if al_truthy(cfg_chg) else rr_in),
                    aux
                ]

# Runs availability-driven GVN and branch folding with precomputed has-hnd and scan-body-p; returns (blocks changed
# cfg-changed rpo-pair aux), preserving any RPO rebuilt here when edges did not change.
def xa_air_opt_gvn_opt_aux(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p):
    return xa_air_opt_gvn_opt_aux_v(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p, al_bool((not al_truthy(hi))))

# Runs availability-driven GVN and branch folding with precomputed has-hnd and scan-body-p;
# returns (blocks changed cfg-changed rpo-pair) preserving any RPO rebuilt here when edges did not change.
def xa_air_opt_gvn_opt(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p):
    r = xa_air_opt_gvn_opt_aux(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p)
    return [nth(0, r), nth(1, r), nth(2, r), nth(3, r)]

# Jump threading over GVN facts (AIR-H and AIR-L)
# A join instruction can be bypassed only when it is pure and non-trapping: zero effects, zero op flags (rejecting
# loads, stores, volatiles, fences, calls, traps, and divs), not `l.load.imm`, not protected, no explicit effects.
def xa_air_opt_jt_pure_insts_p(insts, i, n, hi):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        attrs = xa_air_inst_attrs(ins)
        info = xa_air_op_info(op)
        if ((not (info is None)) and
            (not al_equal(op, "l.load.imm")) and
            (al_truthy(hi) or (al_equal(nth(0, info), "l") and (xa_air_inst_facts(ins) is None))) and
            ((al_num_eq(nth(4, info), 0) and al_num_eq(nth(5, info), 0)) or
                (al_truthy(hi) and
                    al_truthy(xa_air_opt_h_fix2_cmp_p(op)) and
                    al_truthy(xa_air_opt_h_both_fix_attrs_p(attrs)))) and
            (not al_truthy(xa_air_opt_protected_op_p(op))) and
            (not al_truthy(xa_air_opt_gvn_special_attrs_p(attrs)))):
            return xa_air_opt_jt_pure_insts_p(insts, al_wrap((i + 1)), n, hi)
        else:
            return None

# Returns (cond-name t-ref f-ref) when a block is a bypassable two-way join: not a handler or a loop header, at most
# `lim` pure non-trapping instructions, and a `br` on a var between two distinct blk-refs not naming the block itself.
def xa_air_opt_jt_cand(blk, lim: int, hi):
    term = xa_air_blk_term(blk)
    insts = xa_air_blk_insts(blk)
    battrs = xa_air_blk_attrs(blk)
    bname = xa_air_blk_name(blk)
    if ((not (term is None)) and
        al_equal(str(xa_air_term_op(term)), "br") and
        (al_len(insts) <= lim) and
        (not al_truthy(xa_air_opt_tags_has_p(battrs, "handler"))) and
        (not al_truthy(xa_air_opt_tags_has_p(battrs, "loop-header")))):
        targs = xa_air_term_args(term)
        c = nth(0, targs)
        tr = nth(1, targs)
        fr = nth(2, targs)
        if (al_eq(xa_air_v_op_tag(c), sym("var")) and
            al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) and
            (not al_equal(xa_air_v_op_arg1(tr), xa_air_v_op_arg1(fr))) and
            (not al_equal(xa_air_v_op_arg1(tr), bname)) and
            (not al_equal(xa_air_v_op_arg1(fr), bname)) and
            al_truthy(xa_air_opt_jt_pure_insts_p(insts, 0, al_len(insts), hi))):
            return [xa_air_v_op_arg1(c), tr, fr]
        else:
            return None
    else:
        return None

# Lists non-entry candidate joins: up to eight pure instructions at AIR-H, or up to four pure instructions at AIR-L.
# Reject CFG backedges even without a loop-header attr: incoming args and GVN facts can refer to a prior
# execution of the join, but the edge evaluator keys both executions by the same SSA names.
def xa_air_opt_jt_find_cands(blocks, b, nb, pred_m, rpo_num, hi, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        lim = (8 if al_truthy(hi) else 4)
        ps = (pred_m.get(b) if ((b > 0) and (al_len(xa_air_blk_insts(blk)) <= lim)) else None)
        cand = (
            xa_air_opt_jt_cand(blk, lim, hi)
            if (pairp(ps) and
                pairp(tail(ps)) and
                (not al_truthy(xa_air_opt_h_has_backedge_p(ps, xa_air_opt_rn_get(rpo_num, b), rpo_num))))
            else None
        )
        return xa_air_opt_jt_find_cands(blocks, al_wrap((b + 1)), nb, pred_m, rpo_num, hi, (acc if (cand is None) else cons(cons(b, cand), acc)))

# Low three bits (the tag) of an integer word, BigInt-safe so an out-of-range constant can never reach `fxand`.
def xa_air_opt_jt_low3(n):
    if al_truthy(xa_air_l_fixnum_fits(n)):
        return (n & 7)
    else:
        r = (n % 8)
        if (r < 0):
            return (r + 8)
        else:
            return r

# Value info used by threading evaluation: ('b . n) exact word bits (always fixnum-sized), ('t . k) known low-3-bit
# tag, or nil. Reads an immediate as a raw i64 (`raw`, AIR-L ops) or as a tagged fixnum (AIR-H ops and h.const);
# a fixnum outside +-2^57 has a tagged word beyond the fixnum range, so it yields only its tag 0.
def xa_air_opt_jt_imm_info(o, raw):
    tg = xa_air_v_op_tag(o)
    if al_eq(tg, sym("imm-i")):
        n = xa_air_v_op_arg1(o)
        if (not (numberp(n) and (not f64p(n)) and al_truthy(xa_air_l_fixnum_fits(n)))):
            return None
        elif al_truthy(raw):
            return cons(sym("b"), n)
        elif ((n >= -144115188075855872) and (n <= 144115188075855871)):
            return cons(sym("b"), (n * 8))
        else:
            return cons(True, 0)
    elif al_eq(tg, sym("imm-nil")):
        return cons(sym("b"), 7)
    elif (al_eq(tg, sym("imm-t")) or al_eq(tg, sym("imm-sym"))):
        return xa_air_opt_jt_facts_info([["kind", "symbol"]])
    else:
        return None

# Derives value info from a fact list (fix, tag or kind facts); a tag-7 value is exactly nil.
def xa_air_opt_jt_facts_info(flist):
    tg = xa_air_opt_h_facts_known_tag(flist)
    if al_num_eq(tg, 7):
        return cons(sym("b"), 7)
    elif (tg >= 0):
        return cons(True, tg)
    else:
        return None

# Value info proven by a val-producing definition: constants, pointer tagging, fixnum words, or its facts.
def xa_air_opt_jt_def_info(ins):
    op0 = xa_air_inst_op(ins)
    op = (op0 if stringp(op0) else str(op0))
    args = xa_air_inst_args(ins)
    if (al_equal(op, "h.const") and pairp(args)):
        ci = xa_air_opt_jt_imm_info(head(args), None)
        if (ci is None):
            return xa_air_opt_jt_facts_info(xa_air_inst_facts(ins))
        else:
            return ci
    elif (al_equal(op, "l.tag") and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))):
        tg = xa_air_v_op_arg1(nth(1, args))
        if (not (numberp(tg) and (tg >= 0) and (tg <= 6))):
            return None
        else:
            return cons(True, tg)
    elif al_equal(op, "l.fix.word"):
        return cons(True, 0)
    else:
        return xa_air_opt_jt_facts_info(xa_air_inst_facts(ins))

# Records value info for val block parameters carrying fix/tag/kind facts.
def xa_air_opt_jt_param_info(params, cst):
    if (params is None):
        return cst
    else:
        p = head(params)
        inf = (
            xa_air_opt_jt_facts_info(xa_air_v_param_facts(p))
            if al_equal(str(xa_air_v_param_type(p)), "val")
            else None
        )
        return xa_air_opt_jt_param_info(tail(params), (cst if (inf is None) else map_put(cst, xa_air_v_param_name(p), inf)))

# Records value info for every single-destination val or constant i64 definition in a block's instructions.
def xa_air_opt_jt_inst_info(insts, i, n, cst):
    if (i >= n):
        return cst
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        dty = (str(xa_air_v_dst_type(head(dsts))) if (pairp(dsts) and (tail(dsts) is None)) else "")
        inf = (xa_air_opt_jt_def_info(ins) if al_equal(dty, "val") else (xa_air_opt_jt_imm_info(head(xa_air_inst_args(ins)), True) if (al_equal(dty, "i64") and
            al_equal(str(xa_air_inst_op(ins)), "l.add") and
            pairp(xa_air_inst_args(ins)) and
            pairp(tail(xa_air_inst_args(ins))) and
            al_equal(nth(1, xa_air_inst_args(ins)), [sym("imm-i"), 0])) else None))
        return xa_air_opt_jt_inst_info(insts, al_wrap((i + 1)), n, (cst if (inf is None) else map_put(cst, xa_air_v_dst_name(head(dsts)), inf)))

# Records value info for one block's parameters and instructions unless the block was already scanned.
def xa_air_opt_jt_scan_blk(blocks, b, cst):
    if (not (cst.get(b) is None)):
        return cst
    else:
        blk = al_vec_ref(blocks, b)
        c1 = xa_air_opt_jt_param_info(xa_air_blk_params(blk), map_put(cst, b, True))
        insts = xa_air_blk_insts(blk)
        return xa_air_opt_jt_inst_info(insts, 0, al_len(insts), c1)

# Records value info for a list of block ids.
def xa_air_opt_jt_scan_blks(blocks, bs, cst):
    if (not pairp(bs)):
        return cst
    else:
        return xa_air_opt_jt_scan_blks(blocks, tail(bs), xa_air_opt_jt_scan_blk(blocks, head(bs), cst))

# Builds the name -> value-info map from candidate joins and their predecessors only (where edge constants are
# defined), keeping the threader linear in the size of the candidate neighbourhoods for both AIR-H and AIR-L.
def xa_air_opt_jt_const_scan(cands, blocks, pred_m, cst):
    if (cands is None):
        return cst
    else:
        b = head(head(cands))
        return xa_air_opt_jt_const_scan(tail(cands), blocks, pred_m, xa_air_opt_jt_scan_blks(blocks, pred_m.get(b), xa_air_opt_jt_scan_blk(blocks, b, cst)))

# Resolves an operand to value info: evaluated join results first, then scanned definitions, declared facts, and
# immediates. `cst` is (info-map . valtbl).
def xa_air_opt_jt_info(o, raw, kap, cst):
    if al_eq(xa_air_v_op_tag(o), sym("var")):
        nm = xa_air_v_op_arg1(o)
        k = xa_air_opt_jt_aget(kap, nm)
        if (not (k is None)):
            return k
        else:
            c = head(cst).get(nm)
            if (c is None):
                return xa_air_opt_jt_val_facts_info(nm, tail(cst))
            else:
                return c
    else:
        return xa_air_opt_jt_imm_info(o, raw)

# Value info from the declared facts of a val-typed SSA name, or nil for any other type.
def xa_air_opt_jt_val_facts_info(nm, valtbl):
    e = xa_air_v_val_entry(nm, valtbl)
    if (pairp(e) and al_truthy(xa_air_v_type_is_p(nth(1, e), "val"))):
        return xa_air_opt_jt_facts_info(nth(2, e))
    else:
        return None

# Wraps a boolean as exact b1 value info.
def xa_air_opt_jt_b1(v):
    return cons(sym("b"), (1 if al_truthy(v) else 0))

# Equality (`eqp`) or inequality of two operands: same var, two exact words, or a word whose tag rules out the other.
def xa_air_opt_jt_eq_info(eqp, a0, a1, a, b):
    same = (sym("yes") if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
        al_eq(xa_air_v_op_tag(a1), sym("var")) and
        al_equal(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1))) else (None if ((a is None) or (b is None)) else ((sym("yes") if al_num_eq(tail(a), tail(b)) else sym("no")) if (al_eq(head(a), sym("b")) and al_eq(head(b), sym("b"))) else ((None if al_num_eq(xa_air_opt_jt_low3(tail(a)), tail(b)) else sym("no")) if (al_eq(head(a), sym("b")) and al_eq(head(b), True)) else ((None if al_num_eq(xa_air_opt_jt_low3(tail(b)), tail(a)) else sym("no")) if (al_eq(head(a), True) and al_eq(head(b), sym("b"))) else (sym("no") if (not al_num_eq(tail(a), tail(b))) else None))))))
    if (same is None):
        return None
    else:
        return xa_air_opt_jt_b1((al_eq(same, sym("yes")) if al_truthy(eqp) else al_eq(same, sym("no"))))

# Bitwise and of two infos: fixnum-sized exact words fold, and masking a word with 7 yields its tag.
def xa_air_opt_jt_and_info(a, b):
    if (al_eq(head(a), sym("b")) and al_eq(head(b), sym("b"))):
        if (al_truthy(xa_air_l_fixnum_fits(tail(a))) and al_truthy(xa_air_l_fixnum_fits(tail(b)))):
            return cons(sym("b"), (tail(a) & tail(b)))
        elif al_num_eq(tail(b), 7):
            return cons(sym("b"), xa_air_opt_jt_low3(tail(a)))
        elif al_num_eq(tail(a), 7):
            return cons(sym("b"), xa_air_opt_jt_low3(tail(b)))
        else:
            return None
    elif (al_eq(head(a), True) and al_eq(head(b), sym("b")) and al_num_eq(tail(b), 7)):
        return cons(sym("b"), tail(a))
    elif (al_eq(head(a), sym("b")) and al_eq(head(b), True) and al_num_eq(tail(a), 7)):
        return cons(sym("b"), tail(b))
    else:
        return None

# Folds `h.is kind x` from x's value info through the AIR-H fact satisfaction and disjointness rules.
def xa_air_opt_jt_is_info(kind, x):
    if (x is None):
        return None
    else:
        tg = (xa_air_opt_jt_low3(tail(x)) if al_eq(head(x), sym("b")) else tail(x))
        f = ("fix" if al_num_eq(tg, 0) else ["tag", tg])
        if al_truthy(xa_air_opt_h_fact_satisfy_p(f, kind)):
            return xa_air_opt_jt_b1(True)
        elif al_truthy(xa_air_opt_h_fact_disjoint_p(f, kind)):
            return xa_air_opt_jt_b1(None)
        else:
            return None

# Evaluates one pure join instruction (operands already parameter-substituted) to value info, or nil when unknown.
# `dty` is the result type and `oty` the operand type of a raw AIR-L op: arithmetic, masking and ordered comparisons
# are evaluated only at i64, since narrower integer types wrap, and exact-word equality only on i64, val or ptr words.
# `l.fix.word` clears the low three bits (as both backends do).
def xa_air_opt_jt_eval_op(op, args, kap, cst, dty, oty):
    raw = (al_bool((al_len(op) > 1)) and al_bool(al_num_eq(al_at(op, 0), 108)))
    a0 = (head(args) if pairp(args) else None)
    a1 = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
    a = (None if (a0 is None) else xa_air_opt_jt_info(a0, raw, kap, cst))
    b = (None if (a1 is None) else xa_air_opt_jt_info(a1, raw, kap, cst))
    if al_equal(op, "h.const"):
        return a
    elif al_equal(op, "l.val.bits"):
        if al_eq(xa_air_v_op_tag(a0), sym("var")):
            return a
        else:
            return None
    elif al_equal(op, "l.fix.word"):
        if (pairp(a) and al_eq(head(a), sym("b"))):
            return cons(sym("b"), (tail(a) - xa_air_opt_jt_low3(tail(a))))
        else:
            return cons(True, 0)
    elif al_equal(op, "h.null?"):
        if (a is None):
            return None
        elif al_eq(head(a), sym("b")):
            return xa_air_opt_jt_b1(al_bool(al_num_eq(tail(a), 7)))
        else:
            return xa_air_opt_jt_b1(al_bool(al_num_eq(tail(a), 7)))
    elif al_equal(op, "h.is"):
        if al_eq(xa_air_v_op_tag(a0), sym("imm-kind")):
            return xa_air_opt_jt_is_info(xa_air_v_op_arg1(a0), b)
        else:
            return None
    elif (al_equal(op, "h.eq") or al_equal(op, "h.ne")):
        return xa_air_opt_jt_eq_info(al_equal(op, "h.eq"), a0, a1, a, b)
    elif (al_equal(op, "l.eq") or al_equal(op, "l.ne")):
        ok = al_or(
            xa_air_v_type_is_p(oty, "i64"),
            lambda: al_or(xa_air_v_type_is_p(oty, "val"), lambda: xa_air_v_type_is_p(oty, "ptr"))
        )
        return xa_air_opt_jt_eq_info(al_equal(op, "l.eq"), a0, a1, (a if al_truthy(ok) else None), (b if al_truthy(ok) else None))
    elif ((a is None) or (b is None)):
        return None
    elif al_equal(op, "l.and"):
        if al_truthy(xa_air_v_type_is_p(dty, "i64")):
            return xa_air_opt_jt_and_info(a, b)
        else:
            return None
    elif (not (al_eq(head(a), sym("b")) and al_eq(head(b), sym("b")))):
        return None
    elif al_truthy(xa_air_opt_l_cmp_op_p(op)):
        if al_truthy(xa_air_v_type_is_p(oty, "i64")):
            return xa_air_opt_jt_b1(tail(xa_air_opt_l_eval_cmp(op, tail(a), tail(b))))
        else:
            return None
    elif al_truthy(xa_air_opt_l_bin_op_p(op)):
        if al_truthy(xa_air_v_type_is_p(dty, "i64")):
            r = xa_air_opt_l_eval_bin(op, tail(a), tail(b))
            if ((not (r is None)) and al_truthy(xa_air_l_fixnum_fits(tail(r)))):
                return cons(sym("b"), tail(r))
            else:
                return None
        else:
            return None
    else:
        return None

# Type of the first SSA var among an instruction's operands, or nil when it has none.
def xa_air_opt_jt_opnd_ty(args, valtbl):
    if (args is None):
        return None
    elif al_eq(xa_air_v_op_tag(head(args)), sym("var")):
        return xa_air_v_val_type(xa_air_v_op_arg1(head(args)), valtbl)
    else:
        return xa_air_opt_jt_opnd_ty(tail(args), valtbl)

# Looks up a name in a small association list of (name . value) bindings, or nil.
def xa_air_opt_jt_aget(al, nm):
    if (al is None):
        return None
    elif al_equal(head(head(al)), nm):
        return tail(head(al))
    else:
        return xa_air_opt_jt_aget(tail(al), nm)

# Tests whether an operand list mentions a var bound in `sig`.
def xa_air_opt_jt_args_bound_p(args, sig):
    if (args is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        (not (xa_air_opt_jt_aget(sig, xa_air_v_op_arg1(head(args))) is None))):
        return True
    else:
        return xa_air_opt_jt_args_bound_p(tail(args), sig)

# Substitutes join parameters (and earlier reused join results) in an operand list, keeping it when none applies.
def xa_air_opt_jt_subst_args(args, sig):
    if ((sig is None) or (not al_truthy(xa_air_opt_jt_args_bound_p(args, sig)))):
        return args
    else:
        return xa_air_opt_jt_subst_args_loop(args, sig, None)

# Rebuilds an operand list with `sig` bindings applied.
def xa_air_opt_jt_subst_args_loop(args, sig, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        r = (
            xa_air_opt_jt_aget(sig, xa_air_v_op_arg1(a))
            if al_eq(xa_air_v_op_tag(a), sym("var"))
            else None
        )
        return xa_air_opt_jt_subst_args_loop(tail(args), sig, cons((a if (r is None) else r), acc))

# Truth of GVN predicate `key` (or its logical complement) on the edge from a predecessor with exit state `st` into `bname`.
def xa_air_opt_jt_key_truth(st, bname, key):
    e = head(st)[0].get(("?" + key))
    tr = (nth(3, e) if pairp(e) else None)
    br = tail(st)
    if (not (tr is None)):
        return tr
    elif ((not pairp(br)) or al_eq(head(br), sym("only")) or al_equal(nth(1, br), nth(2, br))):
        return None
    elif al_equal(nth(0, br), key):
        if al_equal(bname, nth(1, br)):
            return sym("true")
        elif al_equal(bname, nth(2, br)):
            return sym("false")
        else:
            return None
    else:
        nk = xa_air_opt_gvn_neg_key(key)
        if ((not (nk is None)) and al_equal(nth(0, br), nk)):
            if al_equal(bname, nth(1, br)):
                return sym("false")
            elif al_equal(bname, nth(2, br)):
                return sym("true")
            else:
                return None
        else:
            return None

# Evaluates a join block's instructions along one edge: exact infos where computable, else GVN predicate truths and
# available equivalent values from the predecessor's exit state `st`. `sig` and `kap` are association lists.
# Returns (sig . kap).
def xa_air_opt_jt_eval_insts(insts, i, n, sig, kap, st, bname, hi, valtbl, cst):
    if (i >= n):
        return cons(sig, kap)
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        dsts = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        args0 = xa_air_inst_args(ins)
        args = xa_air_opt_jt_subst_args(args0, sig)
        raw_p = (al_bool((al_len(op) > 1)) and al_bool(al_num_eq(al_at(op, 0), 108)))
        info = (
            None
            if (d0 is None)
            else xa_air_opt_jt_eval_op(op, args, kap, cst, (xa_air_v_dst_type(head(dsts)) if al_truthy(raw_p) else None), (xa_air_opt_jt_opnd_ty(args0, valtbl) if al_truthy(raw_p) else None))
        )
        key = (
            xa_air_opt_gvn_key(op, args, xa_air_inst_attrs(ins), hi, valtbl)
            if (stringp(d0) and al_truthy(xa_air_opt_gvn_op_p(op, hi)))
            else None
        )
        tr = (None if (key is None) else xa_air_opt_jt_key_truth(st, bname, key))
        hit = (None if (key is None) else head(st)[0].get(key))
        return xa_air_opt_jt_eval_insts(insts, al_wrap((i + 1)), n, (cons(cons(d0, [sym("var"), head(hit)]), sig) if pairp(hit) else sig), (cons(cons(d0, info), cons(cons(head(hit), info), kap)) if ((not (info is None)) and pairp(hit)) else (cons(cons(d0, info), kap) if (not (info is None)) else (cons(cons(d0, xa_air_opt_jt_b1(True)), kap) if al_eq(tr, sym("true")) else (cons(cons(d0, xa_air_opt_jt_b1(None)), kap) if al_eq(tr, sym("false")) else kap)))), st, bname, hi, valtbl, cst)

# Decides a join's branch condition on one edge: exact evaluated info, else the GVN predicate truth of the
# (substituted) condition on the edge. Returns 'true, 'false or nil.
def xa_air_opt_jt_cond_truth(c, sig, kap, tests, st, bname, cst):
    r = xa_air_opt_jt_aget(sig, c)
    cop = ([sym("var"), c] if (r is None) else r)
    inf = xa_air_opt_jt_info(cop, True, kap, cst)
    if (pairp(inf) and al_eq(head(inf), sym("b")) and al_num_eq(tail(inf), 0)):
        return sym("false")
    elif (pairp(inf) and al_eq(head(inf), sym("b")) and al_num_eq(tail(inf), 1)):
        return sym("true")
    elif (not al_eq(xa_air_v_op_tag(cop), sym("var"))):
        return None
    else:
        tk = tests.get(xa_air_v_op_arg1(cop))
        if stringp(tk):
            return xa_air_opt_jt_key_truth(st, bname, tk)
        elif (al_eq(tk, sym("true")) or al_eq(tk, sym("false"))):
            return tk
        else:
            return None

# Returns a predecessor terminator's single blk-ref to block `bname` (jump or br only), or nil.
def xa_air_opt_jt_edge_ref(pblk, bname):
    term = xa_air_blk_term(pblk)
    if (term is None):
        return None
    else:
        top = str(xa_air_term_op(term))
        if (not (al_equal(top, "jump") or al_equal(top, "br"))):
            return None
        else:
            return xa_air_opt_jt_edge_ref_loop(xa_air_term_args(term), bname, None, 0)

# Scans terminator operands for blk-refs to `bname`, returning the ref only when there is exactly one.
def xa_air_opt_jt_edge_ref_loop(args, bname, found, cnt: int):
    if (args is None):
        if al_num_eq(cnt, 1):
            return found
        else:
            return None
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")) and
        al_equal(xa_air_v_op_arg1(head(args)), bname)):
        return xa_air_opt_jt_edge_ref_loop(tail(args), bname, head(args), al_wrap((cnt + 1)))
    else:
        return xa_air_opt_jt_edge_ref_loop(tail(args), bname, found, cnt)

# Binds join parameter names to a predecessor's edge arguments as an association list.
def xa_air_opt_jt_bind_params(params, args, sig):
    if ((params is None) or (args is None)):
        return sig
    else:
        return xa_air_opt_jt_bind_params(tail(params), tail(args), cons(cons(xa_air_v_param_name(head(params)), head(args)), sig))

# Decides one predecessor edge into candidate `cand` = (b c t-ref f-ref): returns (p b s-ref o-name sig0) when the
# branch outcome is known on that edge, else nil.
def xa_air_opt_jt_decide_edge(p, pref, cand, blk, st, tests, cst, hi, valtbl):
    bparams = xa_air_blk_params(blk)
    pargs = xa_air_v_op_arg2(pref)
    if (not al_num_eq(xa_list_len(bparams), xa_list_len(pargs))):
        return None
    else:
        sig0 = xa_air_opt_jt_bind_params(bparams, pargs, None)
        bname = xa_air_blk_name(blk)
        insts = xa_air_blk_insts(blk)
        ev = xa_air_opt_jt_eval_insts(insts, 0, al_len(insts), sig0, None, st, bname, hi, valtbl, cst)
        truth = xa_air_opt_jt_cond_truth(nth(1, cand), head(ev), tail(ev), tests, st, bname, cst)
        tref = nth(2, cand)
        fref = nth(3, cand)
        if al_eq(truth, sym("true")):
            return [p, head(cand), tref, xa_air_v_op_arg1(fref), sig0]
        elif al_eq(truth, sym("false")):
            return [p, head(cand), fref, xa_air_v_op_arg1(tref), sig0]
        else:
            return None

# Collects the decided predecessor edges of one candidate join.
def xa_air_opt_jt_decide_preds(preds, cand, blk, blocks, exit_m, tests, cst, hi, valtbl, acc):
    if (preds is None):
        return acc
    else:
        p = head(preds)
        st = exit_m.get(p)
        pref = (
            None
            if ((st is None) or
                al_truthy(xa_air_opt_gvn_edge_dead_p(st, xa_air_blk_name(blk))) or
                ((xa_air_blk_params(blk) is None) and
                    ((not pairp(tail(st))) or al_eq(head(tail(st)), sym("only"))) and
                    al_num_eq(al_len(head(st)[0]), 0)))
            else xa_air_opt_jt_edge_ref(al_vec_ref(blocks, p), xa_air_blk_name(blk))
        )
        dec = (
            None
            if (pref is None)
            else xa_air_opt_jt_decide_edge(p, pref, cand, blk, st, tests, cst, hi, valtbl)
        )
        return xa_air_opt_jt_decide_preds(tail(preds), cand, blk, blocks, exit_m, tests, cst, hi, valtbl, (acc if (dec is None) else cons(dec, acc)))

# Collects decided edges across all candidate joins.
def xa_air_opt_jt_decide_cands(cands, blocks, exit_m, tests, pred_m, cst, hi, valtbl, acc):
    if (cands is None):
        return acc
    else:
        cand = head(cands)
        return xa_air_opt_jt_decide_cands(tail(cands), blocks, exit_m, tests, pred_m, cst, hi, valtbl, xa_air_opt_jt_decide_preds(pred_m.get(head(cand)), cand, al_vec_ref(blocks, head(cand)), blocks, exit_m, tests, cst, hi, valtbl, acc))

# Maps a block's parameter and destination names to its id.
def xa_air_opt_jt_blk_defs(insts, i, n, b, m):
    if (i >= n):
        return m
    else:
        return xa_air_opt_jt_blk_defs(insts, al_wrap((i + 1)), n, b, xa_air_opt_jt_dsts_put(xa_air_inst_dsts(al_vec_ref(insts, i)), b, m))

# Maps each destination name to block id `b`.
def xa_air_opt_jt_dsts_put(dsts, b, m):
    if (dsts is None):
        return m
    else:
        return xa_air_opt_jt_dsts_put(tail(dsts), b, map_put(m, xa_air_v_dst_name(head(dsts)), b))

# Maps each block parameter name to block id `b`.
def xa_air_opt_jt_params_put(params, b, m):
    if (params is None):
        return m
    else:
        return xa_air_opt_jt_params_put(tail(params), b, map_put(m, xa_air_v_param_name(head(params)), b))

# Maps every name defined by a decided join (parameters and instruction results) to the join's id.
def xa_air_opt_jt_defs_map(decs, blocks, m):
    if (decs is None):
        return m
    else:
        b = nth(1, head(decs))
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        return xa_air_opt_jt_defs_map(tail(decs), blocks, xa_air_opt_jt_blk_defs(insts, 0, al_len(insts), b, xa_air_opt_jt_params_put(xa_air_blk_params(blk), b, m)))

# Records block `b` as a use site of the decided join defining SSA name `nm` (other than the join itself).
def xa_air_opt_jt_use_name(nm, b, defs_m, acc):
    d = defs_m.get(nm)
    if ((d is None) or al_num_eq(d, b)):
        return acc
    else:
        prev = acc.get(d)
        if (pairp(prev) and al_num_eq(head(prev), b)):
            return acc
        else:
            return map_put(acc, d, cons(b, prev))

# Records use sites for the SSA names among a blk-ref's edge arguments.
def xa_air_opt_jt_use_args(args, b, defs_m, acc):
    if (args is None):
        return acc
    elif al_eq(xa_air_v_op_tag(head(args)), sym("var")):
        return xa_air_opt_jt_use_args(tail(args), b, defs_m, xa_air_opt_jt_use_name(xa_air_v_op_arg1(head(args)), b, defs_m, acc))
    else:
        return xa_air_opt_jt_use_args(tail(args), b, defs_m, acc)

# Records use sites for every SSA name in an operand list, including blk-ref and sw-arm edge arguments.
def xa_air_opt_jt_use_ops(ops, b, defs_m, acc):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        return xa_air_opt_jt_use_ops(tail(ops), b, defs_m, (xa_air_opt_jt_use_name(nth(1, op), b, defs_m, acc) if al_eq(tag, sym("var")) else (xa_air_opt_jt_use_args(nth(2, op), b, defs_m, acc) if al_eq(tag, sym("blk-ref")) else (xa_air_opt_jt_use_args(nth(2, nth(2, op)), b, defs_m, acc) if (al_eq(tag, sym("sw-arm")) and pairp(nth(2, op)) and al_eq(head(nth(2, op)), sym("blk-ref"))) else acc))))

# Records the use sites in one block's instructions.
def xa_air_opt_jt_use_insts(insts, i, n, b, defs_m, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_opt_jt_use_insts(insts, al_wrap((i + 1)), n, b, defs_m, xa_air_opt_jt_use_ops(xa_air_inst_args(al_vec_ref(insts, i)), b, defs_m, acc))

# Records the use sites in one block's instructions and terminator.
def xa_air_opt_jt_use_blk(blocks, b, defs_m, acc):
    blk = al_vec_ref(blocks, b)
    insts = xa_air_blk_insts(blk)
    a1 = xa_air_opt_jt_use_insts(insts, 0, al_len(insts), b, defs_m, acc)
    term = xa_air_blk_term(blk)
    if (term is None):
        return a1
    else:
        return xa_air_opt_jt_use_ops(xa_air_term_args(term), b, defs_m, a1)

# Maps each decided join id to the other blocks that use one of its names, scanning every block.
def xa_air_opt_jt_use_blocks(blocks, b, nb, defs_m, acc):
    if (b >= nb):
        return acc
    else:
        return xa_air_opt_jt_use_blocks(blocks, al_wrap((b + 1)), nb, defs_m, xa_air_opt_jt_use_blk(blocks, b, defs_m, acc))

# Same map, scanning only the RPO suffix after the earliest decided join: every reachable use of a join's names
# is dominated by that join and so follows it in RPO, and unreachable blocks stay unreachable after threading.
def xa_air_opt_jt_use_rpo(rpo, skip: int, blocks, defs_m, acc):
    if (rpo is None):
        return acc
    elif (skip > 0):
        return xa_air_opt_jt_use_rpo(tail(rpo), al_wrap((skip - 1)), blocks, defs_m, acc)
    else:
        return xa_air_opt_jt_use_rpo(tail(rpo), 0, blocks, defs_m, xa_air_opt_jt_use_blk(blocks, head(rpo), defs_m, acc))

# Smallest RPO position among the decided joins.
def xa_air_opt_jt_min_rpo(decs, rpo_num, m: int):
    if (decs is None):
        return m
    else:
        r = xa_air_opt_rn_get(rpo_num, nth(1, head(decs)))
        return xa_air_opt_jt_min_rpo(tail(decs), rpo_num, (r if ((not (r is None)) and (r < m)) else m))

# Tests whether some decided edge bypasses a join whose names are used outside it (a dominance check is then needed).
def xa_air_opt_jt_need_dom_p(decs, uses_m):
    if (decs is None):
        return None
    elif pairp(uses_m.get(nth(1, head(decs)))):
        return True
    else:
        return xa_air_opt_jt_need_dom_p(tail(decs), uses_m)

# Substitutes the bypassed join's parameters in the chosen successor's edge arguments; 'bad if an argument names
# one of the join's instruction results, which the predecessor cannot supply.
def xa_air_opt_jt_subst_sargs(args, sig0, b, defs_m, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        nm = (xa_air_v_op_arg1(a) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
        r = (None if (nm is None) else xa_air_opt_jt_aget(sig0, nm))
        if (not (r is None)):
            return xa_air_opt_jt_subst_sargs(tail(args), sig0, b, defs_m, cons(r, acc))
        elif (stringp(nm) and al_equal(defs_m.get(nm), b)):
            return sym("bad")
        else:
            return xa_air_opt_jt_subst_sargs(tail(args), sig0, b, defs_m, cons(a, acc))

# Intersects two dominator-tree paths (Cooper-Harvey-Kennedy) by RPO number; -1 stands for the virtual root that
# joins the entry and handler roots.
def xa_air_opt_jt_isect(a: int, b: int, idom, rpo_num, fuel: int) -> int:
    if ((a < 0) or (b < 0) or (fuel <= 0)):
        return -1
    elif al_num_eq(a, b):
        return a
    elif (xa_air_opt_rn_get(rpo_num, a) > xa_air_opt_rn_get(rpo_num, b)):
        pa = idom.get(a)
        if ((pa is None) or al_num_eq(pa, a)):
            return -1
        else:
            return xa_air_opt_jt_isect(pa, b, idom, rpo_num, al_wrap((fuel - 1)))
    else:
        pb = idom.get(b)
        if ((pb is None) or al_num_eq(pb, b)):
            return -1
        else:
            return xa_air_opt_jt_isect(a, pb, idom, rpo_num, al_wrap((fuel - 1)))

# Folds the processed predecessors of a block into its immediate-dominator candidate.
def xa_air_opt_jt_idom_preds(ps, cur, idom, rpo_num, fuel: int):
    if (not pairp(ps)):
        return cur
    elif (idom.get(head(ps)) is None):
        return xa_air_opt_jt_idom_preds(tail(ps), cur, idom, rpo_num, fuel)
    elif (cur is None):
        return xa_air_opt_jt_idom_preds(tail(ps), head(ps), idom, rpo_num, fuel)
    else:
        return xa_air_opt_jt_idom_preds(tail(ps), xa_air_opt_jt_isect(head(ps), cur, idom, rpo_num, fuel), idom, rpo_num, fuel)

# One RPO pass of the iterative dominator computation; returns (idom . changed). Roots (entry, handler targets)
# are their own immediate dominators.
def xa_air_opt_jt_idom_pass(rpo, pred_m, idom, rpo_num, fuel: int, chg):
    if (rpo is None):
        return cons(idom, chg)
    else:
        b = head(rpo)
        ps = pred_m.get(b)
        if (al_num_eq(b, 0) or (not pairp(ps))):
            return xa_air_opt_jt_idom_pass(tail(rpo), pred_m, (map_put(idom, b, b) if (idom.get(b) is None) else idom), rpo_num, fuel, chg)
        else:
            nd = xa_air_opt_jt_idom_preds(ps, None, idom, rpo_num, fuel)
            if ((nd is None) or al_equal(nd, idom.get(b))):
                return xa_air_opt_jt_idom_pass(tail(rpo), pred_m, idom, rpo_num, fuel, chg)
            else:
                return xa_air_opt_jt_idom_pass(tail(rpo), pred_m, map_put(idom, b, nd), rpo_num, fuel, True)

# Computes immediate dominators over GVN's RPO and predecessor map, or nil if not stable within a few passes.
def xa_air_opt_jt_idom(rpo, pred_m, rpo_num, idom, rem: int):
    r = xa_air_opt_jt_idom_pass(rpo, pred_m, idom, rpo_num, al_wrap((xa_air_opt_rn_count(rpo_num) + 2)), None)
    if (tail(r) is None):
        return head(r)
    elif (rem <= 1):
        return None
    else:
        return xa_air_opt_jt_idom(rpo, pred_m, rpo_num, head(r), al_wrap((rem - 1)))

# Tests whether `o` dominates block `x` by walking x's immediate-dominator chain.
def xa_air_opt_jt_dom_p(o: int, x: int, idom, fuel: int):
    if al_num_eq(o, x):
        return True
    elif (fuel <= 0):
        return None
    else:
        p = idom.get(x)
        if ((p is None) or (p < 0) or al_num_eq(p, x)):
            return None
        else:
            return xa_air_opt_jt_dom_p(o, p, idom, al_wrap((fuel - 1)))

# Tests whether every block in `us` is dominated by `o`.
def xa_air_opt_jt_all_dom_p(us, o, idom, fuel: int):
    if (us is None):
        return True
    elif al_truthy(xa_air_opt_jt_dom_p(o, head(us), idom, fuel)):
        return xa_air_opt_jt_all_dom_p(tail(us), o, idom, fuel)
    else:
        return None

# A bypass of join `b` toward `s` keeps every outside use of b's names fresh when those uses lie in the dominator
# subtree of the other successor `o`, `o` is entered only from `b`, and `s` is outside that subtree: any path from
# `s` to such a use must then pass through `b`. `dm` is (idom . pred-m) over the unthreaded CFG.
def xa_air_opt_jt_dom_ok_p(b, o, s, us, dm):
    idom = head(dm)
    ops = (None if (o is None) else tail(dm).get(o))
    fuel = al_wrap((al_len(idom) + 2))
    return (
        (
            (
                (
                    (
                        (
                            (
                                xa_air_opt_jt_all_dom_p(us, o, idom, fuel)
                                if (not al_truthy(xa_air_opt_jt_dom_p(o, s, idom, fuel)))
                                else None
                            )
                            if al_num_eq(head(ops), b)
                            else None
                        )
                        if (tail(ops) is None)
                        else None
                    )
                    if pairp(ops)
                    else None
                )
                if (not (s is None))
                else None
            )
            if (not al_num_eq(o, 0))
            else None
        )
        if (not (o is None))
        else None
    )

# Maps only instruction-defined names (excluding block parameters) of decided joins to their join id.
def xa_air_opt_jt_inst_defs_map(decs, blocks, m):
    if (decs is None):
        return m
    else:
        b = nth(1, head(decs))
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_opt_jt_inst_defs_map(tail(decs), blocks, xa_air_opt_jt_blk_defs(insts, 0, al_len(insts), b, m))

# Renames a join's block parameters with a fresh `__jt<bid>` suffix; returns `(renamed-params subst-map var-args)`
# or nil if any renamed name collides with `valtbl`.
def xa_air_opt_jt_rename_params(params, sfx, valtbl, pacc, sm, vacc):
    if (params is None):
        return [reverse(pacc), sm, reverse(vacc)]
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        nnm = (nm + sfx)
        if (not (xa_air_v_val_entry(nnm, valtbl) is None)):
            return None
        else:
            np = (
                [nnm, xa_air_v_param_type(p)]
                if (xa_air_v_param_facts(p) is None)
                else [nnm, xa_air_v_param_type(p), xa_air_v_param_facts(p)]
            )
            return xa_air_opt_jt_rename_params(tail(params), sfx, valtbl, cons(np, pacc), map_put(sm, nm, [sym("var"), nnm]), cons([sym("var"), nnm], vacc))

# Reconstructs the predecessor's edge argument list in the exact order of `bparams` from `sig0`.
def xa_air_opt_jt_sig_args(bparams, sig0, acc):
    if (bparams is None):
        return reverse(acc)
    else:
        v = xa_air_opt_jt_aget(sig0, xa_air_v_param_name(head(bparams)))
        if (v is None):
            return None
        else:
            return xa_air_opt_jt_sig_args(tail(bparams), sig0, cons(v, acc))

# Tests whether decided edge `p -> b -> s` qualifies for AIR-H single-pred parameter lifting:
# `b` has parameters, zero instruction defs of `b` escape `b`, `s` is a non-handler/non-loop parameter-less
# block whose sole predecessor is `b`, `s` dominates all outside uses of `b` and does not dominate `p`.
def xa_air_opt_jt_lift_ok_p(p, b, s, sref, blocks, us, inst_uses_m, cr, lifts_m, lift_tgts_m, valtbl):
    blk = al_vec_ref(blocks, b)
    bparams = xa_air_blk_params(blk)
    idom = head(cr)
    fuel = al_wrap((al_len(idom) + 2))
    prev = lifts_m.get(b)
    if ((s is None) or al_num_eq(s, 0) or al_num_eq(s, b) or al_num_eq(p, b) or al_num_eq(p, s)):
        return None
    elif ((bparams is None) or pairp(xa_air_v_op_arg2(sref))):
        return None
    elif (not (inst_uses_m.get(b) is None)):
        return None
    elif (not (prev is None)):
        return (
            al_bool(al_num_eq(nth(0, prev), s)) and
            al_bool((not al_truthy(xa_air_opt_jt_dom_p(s, p, idom, fuel))))
        )
    elif ((b in lift_tgts_m) or (s in lift_tgts_m) or (s in lifts_m)):
        return None
    else:
        sblk = al_vec_ref(blocks, s)
        sattrs = xa_air_blk_attrs(sblk)
        sps = tail(cr).get(s)
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        al_bool((not (xa_air_opt_jt_rename_params(bparams, ("__jt" + str(b)), valtbl, None, {}, None) is None)))
                                        if al_truthy(xa_air_opt_jt_all_dom_p(us, s, idom, fuel))
                                        else None
                                    )
                                    if (not al_truthy(xa_air_opt_jt_dom_p(s, p, idom, fuel)))
                                    else None
                                )
                                if al_num_eq(head(sps), b)
                                else None
                            )
                            if (tail(sps) is None)
                            else None
                        )
                        if pairp(sps)
                        else None
                    )
                    if (not al_truthy(xa_air_opt_tags_has_p(sattrs, "loop-header")))
                    else None
                )
                if (not al_truthy(xa_air_opt_tags_has_p(sattrs, "handler")))
                else None
            )
            if (xa_air_blk_params(sblk) is None)
            else None
        )

# Validates decided edges, returning `(oks . lifts-m)` where `oks` are `(p join-name new-ref)` rewrites and
# `lifts-m` maps lifted join ids `b -> (list s renamed-params subst-m var-args sname orig-params)`.
def xa_air_opt_jt_valid_loop(decs, blocks, blkidx, defs_m, uses_m, inst_uses_m, cr, hi, valtbl, oks, lifts_m, lift_tgts_m):
    if (decs is None):
        return cons(oks, lifts_m)
    else:
        dec = head(decs)
        p = nth(0, dec)
        b = nth(1, dec)
        s_ref = nth(2, dec)
        s_name = xa_air_v_op_arg1(s_ref)
        nargs = xa_air_opt_jt_subst_sargs(xa_air_v_op_arg2(s_ref), nth(4, dec), b, defs_m, None)
        us = uses_m.get(b)
        ok = (None if al_eq(nargs, sym("bad")) else (True if (us is None) else (None if (cr is None) else xa_air_opt_jt_dom_ok_p(b, blkidx.get(nth(3, dec)), blkidx.get(s_name), us, cr))))
        if al_truthy(ok):
            return xa_air_opt_jt_valid_loop(tail(decs), blocks, blkidx, defs_m, uses_m, inst_uses_m, cr, hi, valtbl, cons([p, xa_air_blk_name(al_vec_ref(blocks, b)), [sym("blk-ref"), s_name, nargs]], oks), lifts_m, lift_tgts_m)
        else:
            s = (blkidx.get(s_name) if (al_truthy(hi) and (not (cr is None)) and (nargs is None)) else None)
            if ((not (s is None)) and
                al_truthy(xa_air_opt_jt_lift_ok_p(p, b, s, s_ref, blocks, us, inst_uses_m, cr, lifts_m, lift_tgts_m, valtbl))):
                blk = al_vec_ref(blocks, b)
                bparams = xa_air_blk_params(blk)
                pargs = xa_air_opt_jt_sig_args(bparams, nth(4, dec), None)
                if (pargs is None):
                    return xa_air_opt_jt_valid_loop(tail(decs), blocks, blkidx, defs_m, uses_m, inst_uses_m, cr, hi, valtbl, oks, lifts_m, lift_tgts_m)
                else:
                    prev = lifts_m.get(b)
                    nlifts = (
                        lifts_m
                        if (not (prev is None))
                        else (
                            lambda rn:
                                map_put(lifts_m, b, [s, nth(0, rn), nth(1, rn), nth(2, rn), s_name, bparams])
                        )(xa_air_opt_jt_rename_params(bparams, ("__jt" + str(b)), valtbl, None, {}, None))
                    )
                    ntgts = (lift_tgts_m if (not (prev is None)) else map_put(lift_tgts_m, s, b))
                    return xa_air_opt_jt_valid_loop(tail(decs), blocks, blkidx, defs_m, uses_m, inst_uses_m, cr, hi, valtbl, cons([p, xa_air_blk_name(blk), [sym("blk-ref"), s_name, pargs]], oks), nlifts, ntgts)
            else:
                return xa_air_opt_jt_valid_loop(tail(decs), blocks, blkidx, defs_m, uses_m, inst_uses_m, cr, hi, valtbl, oks, lifts_m, lift_tgts_m)

# Substitutes renamed parameters across all instructions of a lifted join block.
def xa_air_opt_jt_subst_insts_vec(insts, i, n, sm, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_opt_jt_subst_insts_vec(insts, al_wrap((i + 1)), n, sm, cons(xa_air_opt_subst_inst(al_vec_ref(insts, i), sm), acc))

# Builds `target-id -> orig-params` from `lifts-m` so `xa-air-opt-jt-apply` installs lifted parameters in O(1).
def xa_air_opt_jt_lift_tgts_map(ks, lifts_m, m):
    if (ks is None):
        return m
    else:
        ent = lifts_m.get(head(ks))
        return xa_air_opt_jt_lift_tgts_map(tail(ks), lifts_m, map_put(m, nth(0, ent), nth(5, ent)))

# Replaces terminator blk-refs to bypassed joins (assoc list name -> new ref) in one operand list.
def xa_air_opt_jt_rewrite_args(args, reps, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        hit = (
            xa_air_opt_jt_rep_get(reps, xa_air_v_op_arg1(a))
            if al_eq(xa_air_v_op_tag(a), sym("blk-ref"))
            else None
        )
        return xa_air_opt_jt_rewrite_args(tail(args), reps, cons((a if (hit is None) else hit), acc))

# Looks up the replacement blk-ref recorded for a bypassed join name in a (name . ref) list.
def xa_air_opt_jt_rep_get(reps, nm):
    if (reps is None):
        return None
    elif al_equal(head(head(reps)), nm):
        return tail(head(reps))
    else:
        return xa_air_opt_jt_rep_get(tail(reps), nm)

# Groups threading rewrites by predecessor id: p -> assoc list (join-name . new-ref).
def xa_air_opt_jt_group(oks, m):
    if (oks is None):
        return m
    else:
        ok = head(oks)
        p = nth(0, ok)
        return xa_air_opt_jt_group(tail(oks), map_put(m, p, cons(cons(nth(1, ok), nth(2, ok)), m.get(p))))

# Applies grouped terminator rewrites and any single-pred lifted parameters to the block vector,
# rewriting terminator blk-refs before applying `sm` so threaded edges out of a lifted join rename cleanly.
def xa_air_opt_jt_apply(blocks, b, nb, grp, lifts_m, ltgt_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        reps = grp.get(b)
        lift = (None if (lifts_m is None) else lifts_m.get(b))
        lpar = (None if (ltgt_m is None) else ltgt_m.get(b))
        nblk = (blk if ((reps is None) and (lift is None) and (lpar is None)) else ((
            lambda nparams:
                (
                    lambda sm:
                        (
                            lambda vargs:
                                (
                                    lambda sname:
                                        (
                                            lambda insts:
                                                (
                                                    lambda ninsts:
                                                        (
                                                            lambda term0:
                                                                (
                                                                    lambda reps1:
                                                                        (
                                                                            lambda term1:
                                                                                (
                                                                                    lambda nterm:
                                                                                        xa_air_mk_blk(
                                                                                            xa_air_blk_id(blk),
                                                                                            xa_air_blk_name(blk),
                                                                                            nparams,
                                                                                            ninsts,
                                                                                            nterm,
                                                                                            xa_air_blk_attrs(blk)
                                                                                        )
                                                                                )(xa_air_opt_subst_term(term1, sm))
                                                                        )(xa_air_opt_collapse_same_br(
                                                                                xa_air_mk_term(
                                                                                    xa_air_term_op(term0),
                                                                                    xa_air_opt_jt_rewrite_args(xa_air_term_args(term0), reps1, None),
                                                                                    xa_air_term_src(term0),
                                                                                    xa_air_term_attrs(term0)
                                                                                )
                                                                            ))
                                                                )(cons(cons(sname, [sym("blk-ref"), sname, vargs]), reps))
                                                        )(xa_air_blk_term(blk))
                                                )(xa_air_opt_jt_subst_insts_vec(insts, 0, al_len(insts), sm, None))
                                        )(xa_air_blk_insts(blk))
                                )(nth(4, lift))
                        )(nth(3, lift))
                )(nth(2, lift))
        )(nth(1, lift)) if (not (lift is None)) else (
            lambda term:
                (
                    lambda nterm:
                        (
                            lambda nparams:
                                xa_air_mk_blk(
                                    xa_air_blk_id(blk),
                                    xa_air_blk_name(blk),
                                    nparams,
                                    xa_air_blk_insts(blk),
                                    nterm,
                                    xa_air_blk_attrs(blk)
                                )
                        )((xa_air_blk_params(blk) if (lpar is None) else lpar))
                )((
                        term
                        if (reps is None)
                        else xa_air_opt_collapse_same_br(
                            xa_air_mk_term(
                                xa_air_term_op(term),
                                xa_air_opt_jt_rewrite_args(xa_air_term_args(term), reps, None),
                                xa_air_term_src(term),
                                xa_air_term_attrs(term)
                            )
                        )
                    ))
        )(xa_air_blk_term(blk))))
        return xa_air_opt_jt_apply(blocks, al_wrap((b + 1)), nb, grp, lifts_m, ltgt_m, cons(nblk, acc))

# Threads every predecessor edge whose target join's branch the GVN dataflow state decides, sending it straight to
# the known successor; returns the rewritten blocks, or nil when nothing was threaded. Joins whose names are used
# later are dominance-checked on GVN's unchanged CFG (and AIR-H also lifts parameters onto a single-pred target
# when all outside uses lie under that target).
def xa_air_opt_jt(blocks, blkidx, aux, hi, valtbl):
    exit_m = nth(0, aux)
    tests = nth(1, aux)
    pred_m = nth(2, aux)
    rr = nth(3, aux)
    nb = al_len(blocks)
    cands = xa_air_opt_jt_find_cands(blocks, 0, nb, pred_m, tail(rr), hi, None)
    if (cands is None):
        return None
    else:
        cst = cons(xa_air_opt_jt_const_scan(cands, blocks, pred_m, {}), valtbl)
        decs = xa_air_opt_jt_decide_cands(cands, blocks, exit_m, tests, pred_m, cst, hi, valtbl, None)
        if (decs is None):
            return None
        else:
            defs_m = xa_air_opt_jt_defs_map(decs, blocks, {})
            rpo_ok = (al_bool((not al_truthy(nth(4, aux)))) and pairp(rr))
            min_rpo = (
                al_wrap((xa_air_opt_jt_min_rpo(decs, tail(rr), nb) + 1))
                if (al_truthy(rpo_ok) and (al_len(defs_m) > 0))
                else 0
            )
            uses_m = (defs_m if al_num_eq(al_len(defs_m), 0) else (xa_air_opt_jt_use_rpo(head(rr), min_rpo, blocks, defs_m, {}) if al_truthy(rpo_ok) else xa_air_opt_jt_use_blocks(blocks, 0, nb, defs_m, {})))
            need_dom = (xa_air_opt_jt_need_dom_p(decs, uses_m) if al_truthy(rpo_ok) else None)
            idom = (xa_air_opt_jt_idom(head(rr), pred_m, tail(rr), {}, 6) if al_truthy(need_dom) else None)
            cr = (None if (idom is None) else cons(idom, pred_m))
            idefs_m = ({} if (cr is None) else xa_air_opt_jt_inst_defs_map(decs, blocks, {}))
            iuses_m = (idefs_m if al_num_eq(al_len(idefs_m), 0) else (xa_air_opt_jt_use_rpo(head(rr), min_rpo, blocks, idefs_m, {}) if al_truthy(rpo_ok) else xa_air_opt_jt_use_blocks(blocks, 0, nb, idefs_m, {})))
            vr = xa_air_opt_jt_valid_loop(decs, blocks, blkidx, defs_m, uses_m, iuses_m, cr, hi, valtbl, None, {}, {})
            oks = head(vr)
            lifts_m = tail(vr)
            if (oks is None):
                return None
            else:
                has_lifts = al_bool((al_len(lifts_m) > 0))
                ltgt_m = (xa_air_opt_jt_lift_tgts_map(map_keys(lifts_m), lifts_m, {}) if al_truthy(has_lifts) else None)
                return xa_air_opt_jt_apply(blocks, 0, nb, xa_air_opt_jt_group(oks, {}), (lifts_m if al_truthy(has_lifts) else None), ltgt_m, None)

# Pure read-only AIR-H opcodes eligible for first-instruction Partial Redundancy Elimination across a join.
def xa_air_opt_h_pre_op_p(op):
    return (
        al_equal(op, "h.str.byte") or
        (
            al_equal(op, "h.str.len") or
            (al_equal(op, "h.vec.len") or (al_equal(op, "h.car") or al_equal(op, "h.cdr")))
        )
    )

# Classifies every predecessor of candidate join `s` into HIT `(p . (pref . vhit))` or MISS `(p . (pref . iargs))`.
# Returns `(hits . misses)` or nil if any predecessor cannot be safely rewritten.
def xa_air_opt_h_pre_classify(preds, sname, sparams, npar, op, iargs0, dty, f0, attrs, blocks, exit_m, valtbl, hits, misses):
    if (preds is None):
        return cons(hits, misses)
    else:
        p = head(preds)
        st = exit_m.get(p)
        pref = (
            None
            if ((st is None) or al_truthy(xa_air_opt_gvn_edge_dead_p(st, sname)))
            else xa_air_opt_jt_edge_ref(al_vec_ref(blocks, p), sname)
        )
        if (pref is None):
            return None
        else:
            pargs = xa_air_v_op_arg2(pref)
            if (not al_num_eq(xa_list_len(pargs), npar)):
                return None
            else:
                sig = xa_air_opt_jt_bind_params(sparams, pargs, None)
                iargs = xa_air_opt_jt_subst_args(iargs0, sig)
                key = xa_air_opt_gvn_key(op, iargs, attrs, True, valtbl)
                hit = (None if (key is None) else head(st)[0].get(key))
                if (pairp(hit) and
                    al_truthy(xa_air_type_eq_p(dty, nth(1, hit))) and
                    ((f0 is None) or al_equal(f0, nth(2, hit)))):
                    return xa_air_opt_h_pre_classify(tail(preds), sname, sparams, npar, op, iargs0, dty, f0, attrs, blocks, exit_m, valtbl, cons([p, pref, head(hit)], hits), misses)
                else:
                    return xa_air_opt_h_pre_classify(tail(preds), sname, sparams, npar, op, iargs0, dty, f0, attrs, blocks, exit_m, valtbl, hits, cons([p, pref, iargs], misses))

# Checks that no predecessor in `preds` is the PRE split block `s` itself or was already touched by an
# earlier insertion, which is what makes inserting into every missing predecessor safe.
def xa_air_opt_h_pre_preds_ok_p(preds, s, touched):
    if (preds is None):
        return True
    elif (al_num_eq(head(preds), s) or (head(preds) in touched)):
        return None
    else:
        return xa_air_opt_h_pre_preds_ok_p(tail(preds), s, touched)

# Marks every predecessor id in `preds` in `touched`.
def xa_air_opt_h_pre_mark(preds, touched):
    if (preds is None):
        return touched
    else:
        return xa_air_opt_h_pre_mark(tail(preds), map_put(touched, head(preds), True))

# Slices instructions `i..n` of `insts` into a fresh vector (dropping instruction 0 after PRE).
def xa_air_opt_h_pre_drop0(insts, i, n, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_opt_h_pre_drop0(insts, al_wrap((i + 1)), n, cons(al_vec_ref(insts, i), acc))

# Records terminator rewrites for every HIT predecessor of a PRE join (appending `(var vhit)` to the edge args).
def xa_air_opt_h_pre_hit_reps(hits, sname, grp):
    if (hits is None):
        return grp
    else:
        h = head(hits)
        ph = nth(0, h)
        nargs = xa_append_fast(xa_air_v_op_arg2(nth(1, h)), [[sym("var"), nth(2, h)]])
        nref = [sym("blk-ref"), sname, nargs]
        return xa_air_opt_h_pre_hit_reps(tail(hits), sname, map_put(grp, ph, cons(cons(sname, nref), grp.get(ph))))

# Scans joins `b..nb` for first-instruction read-only PRE candidates with >= 1 HIT pred and exactly 1 MISS pred.
def xa_air_opt_h_pre_scan(blocks, b, nb, blkidx, valtbl, pred_m, exit_m, touched, grp, mod_s, new_blks, next_id):
    if (b >= nb):
        return [grp, mod_s, reverse(new_blks)]
    else:
        blk = al_vec_ref(blocks, b)
        sparams = xa_air_blk_params(blk)
        insts = xa_air_blk_insts(blk)
        sattrs = xa_air_blk_attrs(blk)
        preds = (
            pred_m.get(b)
            if ((b > 0) and
                pairp(sparams) and
                (al_len(insts) > 0) and
                (not (b in touched)) and
                (not al_truthy(xa_air_opt_tags_has_p(sattrs, "handler"))) and
                (not al_truthy(xa_air_opt_tags_has_p(sattrs, "loop-header"))))
            else None
        )
        if (not (pairp(preds) and
            pairp(tail(preds)) and
            al_truthy(xa_air_opt_h_pre_preds_ok_p(preds, b, touched)))):
            return xa_air_opt_h_pre_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_m, exit_m, touched, grp, mod_s, new_blks, next_id)
        else:
            ins0 = insts[0]
            op0 = xa_air_inst_op(ins0)
            op = (op0 if stringp(op0) else str(op0))
            dsts = xa_air_inst_dsts(ins0)
            f0 = xa_air_inst_facts(ins0)
            attrs = xa_air_inst_attrs(ins0)
            iargs0 = xa_air_inst_args(ins0)
            sig_chk = xa_air_opt_jt_bind_params(sparams, sparams, None)
            if (not (pairp(dsts) and
                (tail(dsts) is None) and
                al_truthy(xa_air_opt_h_pre_op_p(op)) and
                al_truthy(xa_air_opt_jt_args_bound_p(iargs0, sig_chk)) and
                ((f0 is None) or
                    (not (al_truthy(xa_air_opt_tags_has_p(f0, "unique")) or
                        al_truthy(xa_air_opt_tags_has_p(f0, "young"))))) and
                (not al_truthy(xa_air_opt_gvn_special_attrs_p(attrs))))):
                return xa_air_opt_h_pre_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_m, exit_m, touched, grp, mod_s, new_blks, next_id)
            else:
                dst0 = head(dsts)
                d0 = xa_air_v_dst_name(dst0)
                dty = xa_air_v_dst_type(dst0)
                sname = xa_air_blk_name(blk)
                cls = xa_air_opt_h_pre_classify(preds, sname, sparams, xa_list_len(sparams), op, iargs0, dty, f0, attrs, blocks, exit_m, valtbl, None, None)
                if ((cls is None) or (head(cls) is None) or (tail(cls) is None) or (not (tail(tail(cls)) is None))):
                    return xa_air_opt_h_pre_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_m, exit_m, touched, grp, mod_s, new_blks, next_id)
                else:
                    hits = head(cls)
                    miss = head(tail(cls))
                    pm = nth(0, miss)
                    pm_ref = nth(1, miss)
                    pm_iargs = nth(2, miss)
                    pre_name = ("__pre_" + str(b) + "_" + str(pm))
                    nd0 = (d0 + "__pre_" + str(pm))
                    if ((pre_name in blkidx) or (not (xa_air_v_val_entry(nd0, valtbl) is None))):
                        return xa_air_opt_h_pre_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_m, exit_m, touched, grp, mod_s, new_blks, next_id)
                    else:
                        pre_ins = xa_air_mk_inst([[nd0, dty]], op, pm_iargs, f0, xa_air_inst_src(ins0), attrs)
                        pre_args = xa_append_fast(xa_air_v_op_arg2(pm_ref), [[sym("var"), nd0]])
                        pre_term = xa_air_mk_term("jump", [[sym("blk-ref"), sname, pre_args]], xa_air_inst_src(ins0), None)
                        pre_blk = xa_air_mk_blk(next_id, pre_name, None, [pre_ins], pre_term, None)
                        new_par = ([d0, dty] if (f0 is None) else [d0, dty, f0])
                        s_nblk = xa_air_mk_blk(
                            xa_air_blk_id(blk),
                            sname,
                            xa_append_fast(sparams, [new_par]),
                            xa_air_opt_h_pre_drop0(insts, 1, al_len(insts), None),
                            xa_air_blk_term(blk),
                            sattrs
                        )
                        grp1 = xa_air_opt_h_pre_hit_reps(hits, sname, grp)
                        grp2 = map_put(grp1, pm, cons(cons(sname, [sym("blk-ref"), pre_name, None]), grp1.get(pm)))
                        touched1 = xa_air_opt_h_pre_mark(preds, map_put(touched, b, True))
                        return xa_air_opt_h_pre_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_m, exit_m, touched1, grp2, map_put(mod_s, b, s_nblk), cons(pre_blk, new_blks), al_wrap((next_id + 1)))

# Rebuilds the block vector with PRE terminator rewrites, updated joins, and appended edge-split blocks.
def xa_air_opt_h_pre_apply(blocks, b, nb, grp, mod_s, new_blks, acc):
    if (b >= nb):
        return xa_air_list_to_vec(xa_append_fast(reverse(acc), new_blks))
    else:
        mblk = mod_s.get(b)
        blk = (al_vec_ref(blocks, b) if (mblk is None) else mblk)
        reps = grp.get(b)
        nblk = (
            blk
            if (reps is None)
            else (
                lambda term:
                    xa_air_mk_blk(
                        xa_air_blk_id(blk),
                        xa_air_blk_name(blk),
                        xa_air_blk_params(blk),
                        xa_air_blk_insts(blk),
                        xa_air_mk_term(
                            xa_air_term_op(term),
                            xa_air_opt_jt_rewrite_args(xa_air_term_args(term), reps, None),
                            xa_air_term_src(term),
                            xa_air_term_attrs(term)
                        ),
                        xa_air_blk_attrs(blk)
                    )
            )(xa_air_blk_term(blk))
        )
        return xa_air_opt_h_pre_apply(blocks, al_wrap((b + 1)), nb, grp, mod_s, new_blks, cons(nblk, acc))

# Runs a fresh GVN pass after AIR-H jump threading and hoists partially redundant first-instruction
# immutable reads (`h.str.byte`/`h.str.len`/`h.vec.len`/`h.car`/`h.cdr`) off hot paths via single-edge splits.
def xa_air_opt_h_pre_after_jt(blocks, blkidx, valtbl, has_hnd):
    g = xa_air_opt_gvn_opt_aux(blocks, blkidx, None, True, valtbl, has_hnd, True)
    gb = nth(0, g)
    aux = nth(4, g)
    if (aux is None):
        return cons(gb, nth(1, g))
    else:
        nb = al_len(gb)
        pr = xa_air_opt_h_pre_scan(gb, 0, nb, blkidx, valtbl, nth(2, aux), nth(0, aux), {}, {}, {}, None, nb)
        if (nth(2, pr) is None):
            return cons(gb, nth(1, g))
        else:
            return cons(xa_air_opt_h_pre_apply(gb, 0, nb, nth(0, pr), nth(1, pr), nth(2, pr), None), True)

# GVN + jump-threading with explicit `vtrack-p` control (disabled on `-O1` to keep fast-compile overhead zero).
# local
def xa_air_opt_gvn_jt_v(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p, vtrack_p):
    g = xa_air_opt_gvn_opt_aux_v(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p, vtrack_p)
    gb = nth(0, g)
    aux = nth(4, g)
    jb = (None if (aux is None) else xa_air_opt_jt(gb, blkidx, aux, hi, valtbl))
    if (jb is None):
        return [gb, nth(1, g), nth(2, g), nth(3, g)]
    else:
        return [jb, True, True, None]

# GVN followed by one jump-threading pass over its dataflow facts; returns (blocks changed cfg-changed rpo-pair).
def xa_air_opt_gvn_jt(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p):
    return xa_air_opt_gvn_jt_v(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p, al_bool((not al_truthy(hi))))

# Runs availability-driven GVN and branch folding; returns (blocks changed cfg-changed rpo-pair).
def xa_air_opt_gvn(blocks, blkidx, rr_opt, hi, valtbl):
    nb = al_len(blocks)
    return xa_air_opt_gvn_opt(blocks, blkidx, rr_opt, hi, valtbl, (None if (nb <= 1) else xa_air_opt_has_handler_p(blocks, 0, nb)), True)

# Records every incoming blk-ref edge count, and edge arguments only for blocks that declare block parameters.
# Unified in-place `!map` scan of reachable blocks in RPO collecting incoming edge lists/counts and abnormal/catch info.
# local
# !unique: in_edges_m: !map, in_cnt_m: !map, abnormal_m: !map, has_ce_m: !map
def xa_air_opt_l_sc_scan_u(rpo, blocks: list[Any], blkidx, scan_body_p, b: int, targs, insts, i: int, ni: int, ab_args, in_edges_m: dict[Any, Any], in_cnt_m: dict[Any, Any], abnormal_m: dict[Any, Any], has_ce_m: dict[Any, Any]):
    if pairp(targs):
        a = head(targs)
        tag = (head(a) if pairp(a) else None)
        bref = (a if al_eq(tag, sym("blk-ref")) else (nth(2, a) if (al_eq(tag, sym("sw-arm")) and pairp(nth(2, a)) and al_eq(head(nth(2, a)), sym("blk-ref"))) else None))
        tid = (None if (bref is None) else blkidx.get(nth(1, bref)))
        if (tid is None):
            return xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, b, tail(targs), insts, i, ni, None, in_edges_m, in_cnt_m, abnormal_m, has_ce_m)
        else:
            prev_c = in_cnt_m.get(tid)
            nc = (1 if (prev_c is None) else al_wrap((prev_c + 1)))
            has_p = pairp(xa_air_blk_params(al_vec_ref(blocks, tid)))
            return xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, b, tail(targs), insts, i, ni, None, (
                map_put(in_edges_m, tid, cons(nth(2, bref), in_edges_m.get(tid)))
                if al_truthy(has_p)
                else in_edges_m
            ), map_put(in_cnt_m, tid, nc), abnormal_m, has_ce_m)
    elif pairp(ab_args):
        a = head(ab_args)
        ref = (nth(2, a) if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) else a)
        s = (blkidx.get(nth(1, ref)) if al_eq(xa_air_v_op_tag(ref), sym("blk-ref")) else None)
        return xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, b, None, insts, i, ni, tail(ab_args), in_edges_m, in_cnt_m, (abnormal_m if (s is None) else map_put(abnormal_m, s, True)), has_ce_m)
    elif (i < ni):
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        if (al_equal(op, "h.catch.enter") or al_eq(op, sym("h.catch.enter"))):
            return xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, b, None, insts, al_wrap((i + 1)), ni, xa_air_inst_args(ins), in_edges_m, in_cnt_m, abnormal_m, map_put(has_ce_m, b, True))
        elif (al_equal(op, "h.case") or al_eq(op, sym("h.case"))):
            return xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, b, None, insts, al_wrap((i + 1)), ni, xa_air_inst_args(ins), in_edges_m, in_cnt_m, abnormal_m, has_ce_m)
        else:
            return xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, b, None, insts, al_wrap((i + 1)), ni, None, in_edges_m, in_cnt_m, abnormal_m, has_ce_m)
    elif (rpo is None):
        return [in_edges_m, in_cnt_m, abnormal_m, has_ce_m]
    else:
        nb = head(rpo)
        blk = al_vec_ref(blocks, nb)
        term = xa_air_blk_term(blk)
        is_ = (xa_air_blk_insts(blk) if al_truthy(scan_body_p) else None)
        return xa_air_opt_l_sc_scan_u(tail(rpo), blocks, blkidx, scan_body_p, nb, (None if (term is None) else xa_air_term_args(term)), is_, 0, (0 if (is_ is None) else al_len(is_)), None, in_edges_m, in_cnt_m, abnormal_m, has_ce_m)

# Scans reachable blocks in RPO to collect exact incoming edge lists/counts and abnormal/catch metadata via `!map`.
def xa_air_opt_l_sc_scan_rpo(rpo, blocks, blkidx, scan_body_p, in_edges_m, in_cnt_m, abnormal_m, has_ce_m):
    return xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, 0, None, None, 0, 0, None, (
        {}
        if al_num_eq(al_len(in_edges_m), 0)
        else xa_air_copy_to_umap(map_keys(in_edges_m), in_edges_m, {})
    ), (
        {}
        if al_num_eq(al_len(in_cnt_m), 0)
        else xa_air_copy_to_umap(map_keys(in_cnt_m), in_cnt_m, {})
    ), (
        {}
        if al_num_eq(al_len(abnormal_m), 0)
        else xa_air_copy_to_umap(map_keys(abnormal_m), abnormal_m, {})
    ), (
        {}
        if al_num_eq(al_len(has_ce_m), 0)
        else xa_air_copy_to_umap(map_keys(has_ce_m), has_ce_m, {})
    ))

# Checks whether a single fact on a block parameter is safely preserved when substituted with `rep-facts` at AIR-L:
# `"fix"` is always safe to drop; `("kind" K)` and `("tag" T)` require the exact fact on `rep-facts` (needed by atomic
# and offset-checked ops); all other facts (ownership, immutability, range, len-of, noescape, unknown) stay protected.
def xa_air_opt_l_sc_fact_compat_p(f, rep_facts):
    if al_equal(f, "fix"):
        return True
    elif (pairp(f) and (al_equal(head(f), "kind") or al_equal(head(f), "tag"))):
        return xa_air_opt_list_has_eq_p(rep_facts, f)
    else:
        return None

# Checks whether every fact in `facts` is preserved by `rep-facts` during AIR-L block-parameter elimination.
def xa_air_opt_l_sc_facts_compat_p(facts, rep_facts):
    if (facts is None):
        return True
    elif (not al_truthy(xa_air_opt_l_sc_fact_compat_p(head(facts), rep_facts))):
        return None
    else:
        return xa_air_opt_l_sc_facts_compat_p(tail(facts), rep_facts)

# Checks whether a single fact is an AIR-L candidate (safe to inspect against `rep-facts`).
def xa_air_opt_l_sc_droppable_fact_p(f):
    return (al_equal(f, "fix") or (pairp(f) and (al_equal(head(f), "kind") or al_equal(head(f), "tag"))))

# Checks whether a fact list carries any ownership, immutability, range, len-of, noescape, or unknown fact
# that is not guaranteed to be preserved when replacing a block parameter at AIR-L.
def xa_air_opt_l_sc_protected_fact_p(facts):
    if (facts is None):
        return None
    elif (not al_truthy(xa_air_opt_l_sc_droppable_fact_p(head(facts)))):
        return True
    else:
        return xa_air_opt_l_sc_protected_fact_p(tail(facts))

# Builds a membership set of a block's formal parameter names to prevent simultaneous-param substitution cycles.
def xa_air_opt_l_sc_bparam_set(bparams, acc):
    if (bparams is None):
        return acc
    else:
        return xa_air_opt_l_sc_bparam_set(tail(bparams), map_put(acc, xa_air_v_param_name(head(bparams)), True))

# Checks whether every incoming edge slot j passes either self (pname) or a single agreeing 'var name; returns rep or nil.
def xa_air_opt_l_sc_check_param(edges, j, pname, rep):
    if (edges is None):
        return rep
    else:
        arg = nth(j, head(edges))
        if (not al_eq(xa_air_v_op_tag(arg), sym("var"))):
            return None
        else:
            aname = xa_air_v_op_arg1(arg)
            if al_equal(aname, pname):
                return xa_air_opt_l_sc_check_param(tail(edges), j, pname, rep)
            elif (rep is None):
                return xa_air_opt_l_sc_check_param(tail(edges), j, pname, aname)
            elif al_equal(rep, aname):
                return xa_air_opt_l_sc_check_param(tail(edges), j, pname, rep)
            else:
                return None

# Inspects one block's parameters for trivial single-pred or loop-invariant SSA definitions; returns (kept mask subst any-drop).
# Path-compresses rep through subst so long trivial chains always resolve in 1 hop, and guards immutable/unique/young reps.
def xa_air_opt_l_sc_params_loop(bparams, j, edges, bp_set, b_rpo, rpo_num, valtbl, orig_blocks, mut_m, kept_acc, mask_acc, subst, any_drop):
    if (bparams is None):
        return [reverse(kept_acc), reverse(mask_acc), subst, any_drop]
    else:
        p = head(bparams)
        pname = xa_air_v_param_name(p)
        pty = xa_air_v_param_type(p)
        pfacts = xa_air_v_param_facts(p)
        vfacts = xa_air_v_val_facts(pname, valtbl)
        root_op = xa_word_l_sc_resolve_param(
            pname,
            pty,
            pfacts,
            vfacts,
            edges,
            j,
            bp_set,
            b_rpo,
            rpo_num,
            valtbl,
            orig_blocks,
            mut_m,
            subst
        )
        if (not (root_op is None)):
            return xa_air_opt_l_sc_params_loop(tail(bparams), al_wrap((j + 1)), edges, bp_set, b_rpo, rpo_num, valtbl, orig_blocks, mut_m, kept_acc, cons(None, mask_acc), map_put(subst, pname, root_op), True)
        else:
            return xa_air_opt_l_sc_params_loop(tail(bparams), al_wrap((j + 1)), edges, bp_set, b_rpo, rpo_num, valtbl, orig_blocks, mut_m, cons(p, kept_acc), cons(True, mask_acc), subst, any_drop)

# Collects all trivial and loop-invariant block parameters across reachable non-entry, non-handler blocks.
def xa_air_opt_l_sc_find_elim(rpo, blocks, orig_blocks, in_edges_m, abnormal_m, rpo_num, valtbl, mut_m, drop_m, new_bp_m, subst):
    if (rpo is None):
        return [drop_m, new_bp_m, subst]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        bparams = xa_air_blk_params(blk)
        if (al_num_eq(b, 0) or
            (bparams is None) or
            (b in abnormal_m) or
            al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))):
            return xa_air_opt_l_sc_find_elim(tail(rpo), blocks, orig_blocks, in_edges_m, abnormal_m, rpo_num, valtbl, mut_m, drop_m, new_bp_m, subst)
        else:
            edges = in_edges_m.get(b)
            if (edges is None):
                return xa_air_opt_l_sc_find_elim(tail(rpo), blocks, orig_blocks, in_edges_m, abnormal_m, rpo_num, valtbl, mut_m, drop_m, new_bp_m, subst)
            else:
                bp_set = xa_air_opt_l_sc_bparam_set(bparams, {})
                pr = xa_air_opt_l_sc_params_loop(bparams, 0, edges, bp_set, xa_air_opt_rn_get(rpo_num, b), rpo_num, valtbl, orig_blocks, mut_m, None, None, subst, None)
                if (nth(3, pr) is None):
                    return xa_air_opt_l_sc_find_elim(tail(rpo), blocks, orig_blocks, in_edges_m, abnormal_m, rpo_num, valtbl, mut_m, drop_m, new_bp_m, subst)
                else:
                    return xa_air_opt_l_sc_find_elim(tail(rpo), blocks, orig_blocks, in_edges_m, abnormal_m, rpo_num, valtbl, mut_m, map_put(drop_m, xa_air_blk_name(blk), nth(1, pr)), map_put(new_bp_m, b, nth(0, pr)), nth(2, pr))

# Filters a block-reference argument list according to a boolean keep-mask.
def xa_air_opt_l_sc_filter_mask(args, mask, acc):
    if ((args is None) or (mask is None)):
        return reverse(acc)
    else:
        return xa_air_opt_l_sc_filter_mask(tail(args), tail(mask), (cons(head(args), acc) if al_truthy(head(mask)) else acc))

# Strips eliminated parameter slots from a single 'blk-ref operand without self-recursion.
def xa_air_opt_l_sc_strip_blkref(opnd, drop_m):
    if (pairp(opnd) and al_eq(head(opnd), sym("blk-ref"))):
        mask = drop_m.get(nth(1, opnd))
        if (mask is None):
            return opnd
        else:
            return [sym("blk-ref"), nth(1, opnd), xa_air_opt_l_sc_filter_mask(nth(2, opnd), mask, None)]
    else:
        return opnd

# Strips eliminated parameter slots from a single 'blk-ref or 'sw-arm operand.
def xa_air_opt_l_sc_strip_op(opnd, drop_m):
    if (not pairp(opnd)):
        return opnd
    else:
        tag = head(opnd)
        if al_eq(tag, sym("blk-ref")):
            return xa_air_opt_l_sc_strip_blkref(opnd, drop_m)
        elif al_eq(tag, sym("sw-arm")):
            bref = nth(2, opnd)
            nbref = xa_air_opt_l_sc_strip_blkref(bref, drop_m)
            if al_eq(nbref, bref):
                return opnd
            else:
                return [sym("sw-arm"), nth(1, opnd), nbref]
        else:
            return opnd

# Strips eliminated parameter slots across a terminator's operand list, preserving identity when unchanged.
def xa_air_opt_l_sc_strip_ops(ops, drop_m, acc, chg):
    if (ops is None):
        if al_truthy(chg):
            return reverse(acc)
        else:
            return None
    else:
        o0 = head(ops)
        o1 = xa_air_opt_l_sc_strip_op(o0, drop_m)
        return xa_air_opt_l_sc_strip_ops(tail(ops), drop_m, cons(o1, acc), (chg if al_truthy(chg) else al_bool((not al_eq(o0, o1)))))

# Rewrites a terminator's blk-ref argument lists to match stripped target block parameters.
def xa_air_opt_l_sc_strip_term(term, drop_m):
    if ((term is None) or al_num_eq(al_len(drop_m), 0)):
        return term
    else:
        args = xa_air_term_args(term)
        nargs = xa_air_opt_l_sc_strip_ops(args, drop_m, None, None)
        if (nargs is None):
            return term
        else:
            return xa_air_mk_term(xa_air_term_op(term), nargs, xa_air_term_src(term), xa_air_term_attrs(term))

# Applies eliminated block params, stripped edge args, and transitive substitutions (parameter `len-of` facts too)
# across reachable blocks.
def xa_air_opt_l_sc_apply_rpo(rpo, blocks, drop_m, new_bp_m, subst, blks_m):
    if (rpo is None):
        return blks_m
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        bp0 = (new_bp_m.get(b) if (b in new_bp_m) else xa_air_blk_params(blk))
        bp1 = xa_air_opt_subst_params(bp0, subst)
        has_nbp = (al_bool((b in new_bp_m)) or al_bool((not al_eq(bp1, bp0))))
        insts0 = xa_air_blk_insts(blk)
        insts1 = xa_air_opt_subst_insts_if_changed(insts0, 0, al_len(insts0), subst)
        term0 = xa_air_blk_term(blk)
        term1 = xa_air_opt_l_sc_strip_term(term0, drop_m)
        term2 = xa_air_opt_subst_term(term1, subst)
        nblks_m = (
            map_put(blks_m, b, xa_air_mk_blk(b, xa_air_blk_name(blk), bp1, insts1, term2, xa_air_blk_attrs(blk)))
            if (al_truthy(has_nbp) or (not al_eq(insts1, insts0)) or (not al_eq(term2, term0)))
            else blks_m
        )
        return xa_air_opt_l_sc_apply_rpo(tail(rpo), blocks, drop_m, new_bp_m, subst, nblks_m)

# Looks up a block's latest version from an edit overlay map or falls back to the original block vector.
def xa_air_opt_l_sc_blk_at(b, blocks, blks_m):
    eb = blks_m.get(b)
    if (eb is None):
        return al_vec_ref(blocks, b)
    else:
        return eb

# Checks whether target block tblk has compatible attributes for merging into a predecessor with cold flag cur-cold.
def xa_air_opt_l_sc_merge_attrs_ok_p(tattrs, cur_cold):
    return (
        True
        if (tattrs is None)
        else (
            (
                (xa_air_opt_tags_has_p(tattrs, "cold") if (tail(tattrs) is None) else None)
                if pairp(tattrs)
                else None
            )
            if al_truthy(cur_cold)
            else None
        )
    )

# Checks whether a block's first instruction is a pinned op (such as h.refine) that must stay in the leading prefix.
def xa_air_opt_l_sc_starts_pinned_p(insts):
    if (al_len(insts) <= 0):
        return None
    else:
        op = xa_air_inst_op(insts[0])
        opstr = (op if stringp(op) else str(op))
        info = xa_air_op_info(opstr)
        return (al_bool((not (info is None))) and al_bool((not al_num_eq((nth(5, info) & 4), 0))))

# Checks if a terminator is a parameterless unconditional jump and returns its target block ID, or nil.
def xa_air_opt_l_sc_jump_target_id(term, blkidx):
    if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "jump")):
        targs = xa_air_term_args(term)
        if (pairp(targs) and
            (tail(targs) is None) and
            al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) and
            (xa_air_v_op_arg2(head(targs)) is None)):
            return blkidx.get(xa_air_v_op_arg1(head(targs)))
        else:
            return None
    else:
        return None

# Follows a chain of single-predecessor parameterless unconditional jumps from head block b, absorbing each target.
def xa_air_opt_l_sc_merge_chain(b, cur_term, cur_cold, cur_has_ce, rev_acc, blocks, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, absorbed, merged_any):
    tid = (None if al_truthy(cur_has_ce) else xa_air_opt_l_sc_jump_target_id(cur_term, blkidx))
    if ((tid is None) or
        al_num_eq(tid, 0) or
        al_num_eq(tid, b) or
        (tid in absorbed) or
        (tid in abnormal_m) or
        (not al_equal(in_cnt_m.get(tid), 1))):
        return [rev_acc, cur_term, absorbed, merged_any]
    else:
        tblk = xa_air_opt_l_sc_blk_at(tid, blocks, blks_m)
        tparams = xa_air_blk_params(tblk)
        tattrs = xa_air_blk_attrs(tblk)
        ti = xa_air_blk_insts(tblk)
        pred_nonempty = (
            pairp(rev_acc)
            if al_truthy(merged_any)
            else al_bool((al_len(xa_air_blk_insts(xa_air_opt_l_sc_blk_at(b, blocks, blks_m))) > 0))
        )
        if ((not (tparams is None)) or
            (not al_truthy(xa_air_opt_l_sc_merge_attrs_ok_p(tattrs, cur_cold))) or
            (al_truthy(pred_nonempty) and al_truthy(xa_air_opt_l_sc_starts_pinned_p(ti)))):
            return [rev_acc, cur_term, absorbed, merged_any]
        else:
            base_rev = (
                rev_acc
                if al_truthy(merged_any)
                else (
                    lambda bi:
                        xa_air_opt_vec_to_rev_list(bi, 0, al_len(bi), None)
                )(xa_air_blk_insts(xa_air_opt_l_sc_blk_at(b, blocks, blks_m)))
            )
            nrev = xa_air_opt_vec_to_rev_list(ti, 0, al_len(ti), base_rev)
            return xa_air_opt_l_sc_merge_chain(b, xa_air_blk_term(tblk), cur_cold, al_bool((tid in has_ce_m)), nrev, blocks, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, map_put(absorbed, tid, True), True)

# Merges single-predecessor unconditional-jump blocks in forward RPO order (always starting at chain heads).
def xa_air_opt_l_sc_merge_rpo(rpo, blocks, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, merged_m, absorbed):
    if (rpo is None):
        return cons(merged_m, absorbed)
    else:
        b = head(rpo)
        if (b in absorbed):
            return xa_air_opt_l_sc_merge_rpo(tail(rpo), blocks, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, merged_m, absorbed)
        else:
            blk = xa_air_opt_l_sc_blk_at(b, blocks, blks_m)
            cold_p = xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "cold")
            mc = xa_air_opt_l_sc_merge_chain(b, xa_air_blk_term(blk), cold_p, al_bool((b in has_ce_m)), None, blocks, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, absorbed, None)
            if (nth(3, mc) is None):
                return xa_air_opt_l_sc_merge_rpo(tail(rpo), blocks, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, merged_m, absorbed)
            else:
                nblk = xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_list_to_vec(reverse(nth(0, mc))),
                    nth(1, mc),
                    xa_air_blk_attrs(blk)
                )
                return xa_air_opt_l_sc_merge_rpo(tail(rpo), blocks, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, map_put(merged_m, b, nblk), nth(2, mc))

# Compacts surviving reachable, non-absorbed blocks contiguously from 0 while recording old-to-new IDs and blkidx.
def xa_air_opt_l_sc_compact_loop(blocks, b, nb, rpo_num, blks_m, merged_m, absorbed, next_id, acc, blkidx, id_map):
    if (b >= nb):
        return [xa_air_list_to_vec(reverse(acc)), blkidx, id_map]
    elif ((al_num_eq(b, 0) or al_truthy(xa_air_opt_rn_has(rpo_num, b))) and (not (b in absorbed))):
        mb = merged_m.get(b)
        blk0 = (mb if (not (mb is None)) else xa_air_opt_l_sc_blk_at(b, blocks, blks_m))
        bname = xa_air_blk_name(blk0)
        nblk = (
            blk0
            if al_num_eq(xa_air_blk_id(blk0), next_id)
            else xa_air_mk_blk(
                next_id,
                bname,
                xa_air_blk_params(blk0),
                xa_air_blk_insts(blk0),
                xa_air_blk_term(blk0),
                xa_air_blk_attrs(blk0)
            )
        )
        return xa_air_opt_l_sc_compact_loop(blocks, al_wrap((b + 1)), nb, rpo_num, blks_m, merged_m, absorbed, al_wrap((next_id + 1)), cons(nblk, acc), map_put(blkidx, bname, next_id), (None if (id_map is None) else map_put(id_map, b, next_id)))
    else:
        return xa_air_opt_l_sc_compact_loop(blocks, al_wrap((b + 1)), nb, rpo_num, blks_m, merged_m, absorbed, next_id, acc, blkidx, id_map)

# Runs AIR-L trivial/loop-invariant block-parameter elimination, single-predecessor jump block merging,
# and unreachable-block compaction; returns (blocks blkidx changed rpo-pair).
def xa_air_opt_l_simp_cfg_core(blocks, orig_blocks, blkidx, valtbl, rr_opt, has_hnd, has_hcase):
    nb = al_len(blocks)
    if (nb <= 1):
        return [blocks, blkidx, None, (cons([0], map_put({}, 0, 0)) if al_num_eq(nb, 1) else None)]
    else:
        rr = (xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd) if (rr_opt is None) else rr_opt)
        rpo = head(rr)
        rpo_num = tail(rr)
        sc = xa_air_opt_l_sc_scan_rpo(rpo, blocks, blkidx, (has_hnd if al_truthy(has_hnd) else has_hcase), {}, {}, {}, {})
        in_edges_m = nth(0, sc)
        in_cnt_m = nth(1, sc)
        abnormal_m = nth(2, sc)
        has_ce_m = nth(3, sc)
        rw = (
            None
            if (al_truthy(has_hnd) or al_truthy(has_hcase))
            else xa_air_opt_l_pair_first(blocks, blkidx, in_cnt_m, valtbl)
        )
        bs = (blocks if (rw is None) else xa_air_opt_h_merge_blks(blocks, 0, nb, rw, None))
        rr1 = (rr if (rw is None) else xa_air_opt_blks_rpo_opt(bs, blkidx, None))
        rpo1 = head(rr1)
        rn1 = tail(rr1)
        mut_m = xa_air_opt_l_sc_build_mut_set(orig_blocks, in_edges_m, valtbl)
        el = xa_air_opt_l_sc_find_elim(rpo1, bs, orig_blocks, in_edges_m, abnormal_m, rn1, valtbl, mut_m, {}, {}, {})
        drop_m = nth(0, el)
        new_bp_m = nth(1, el)
        subst = nth(2, el)
        blks_m = (
            {}
            if al_num_eq(al_len(drop_m), 0)
            else xa_air_opt_l_sc_apply_rpo(rpo1, bs, drop_m, new_bp_m, subst, {})
        )
        mr = xa_air_opt_l_sc_merge_rpo(rpo1, bs, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, {}, {})
        merged_m = head(mr)
        absorbed = tail(mr)
        has_unreach = al_bool((xa_air_opt_rn_count(rn1) < nb))
        if (al_num_eq(al_len(drop_m), 0) and
            al_num_eq(al_len(merged_m), 0) and
            (not al_truthy(has_unreach))):
            return [bs, blkidx, al_bool((not (rw is None))), rr1]
        else:
            cp = xa_air_opt_l_sc_compact_loop(bs, 0, nb, rn1, blks_m, merged_m, absorbed, 0, None, {}, xa_air_opt_idm_init(nb))
            nblks = nth(0, cp)
            nblkidx = nth(1, cp)
            id_map = xa_air_opt_idm_table(nb, rn1, absorbed, nth(2, cp))
            nrpo = xa_air_opt_remap_rpo(rpo1, id_map, None)
            nrpo_num = xa_air_opt_rpo_rank(nrpo, al_len(nblks))
            return [nblks, nblkidx, True, cons(nrpo, nrpo_num)]

# Extracts `(cond-var h-id c-id)` from a 0-arg `br` terminator between two distinct non-self blocks, else nil.
def xa_air_opt_l_fd_br(blk, b, blkidx):
    term = xa_air_blk_term(blk)
    if ((term is None) or
        (not al_equal((lambda o: (o if stringp(o) else str(o)))(xa_air_term_op(term)), "br"))):
        return None
    else:
        targs = xa_air_term_args(term)
        c = nth(0, targs)
        tr = nth(1, targs)
        fr = nth(2, targs)
        if (al_eq(xa_air_v_op_tag(c), sym("var")) and
            al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) and
            (xa_air_v_op_arg2(tr) is None) and
            al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) and
            (xa_air_v_op_arg2(fr) is None)):
            hi = blkidx.get(xa_air_v_op_arg1(tr))
            ci = blkidx.get(xa_air_v_op_arg1(fr))
            if ((not (hi is None)) and
                (not (ci is None)) and
                (not al_num_eq(hi, ci)) and
                (not al_num_eq(hi, b)) and
                (not al_num_eq(ci, b)) and
                (hi > 0) and
                (ci > 0)):
                return [xa_air_v_op_arg1(c), hi, ci]
            else:
                return None
        else:
            return None

# Extracts `(tgt-id . edge-args)` from an unconditional `jump` terminator, else nil.
def xa_air_opt_l_fd_jump(blk, blkidx):
    term = xa_air_blk_term(blk)
    if ((term is None) or
        (not al_equal((lambda o: (o if stringp(o) else str(o)))(xa_air_term_op(term)), "jump"))):
        return None
    else:
        r = head(xa_air_term_args(term))
        if al_eq(xa_air_v_op_tag(r), sym("blk-ref")):
            tid = blkidx.get(xa_air_v_op_arg1(r))
            if ((not (tid is None)) and (tid > 0)):
                return cons(tid, xa_air_v_op_arg2(r))
            else:
                return None
        else:
            return None

# Fast zero-map probe checking whether any block in `blocks` starts two consecutive diamond shapes
# `P->(h1,c1)->j1->(h2,c2)->j2` whose join `j1` has at most 3 instructions.
def xa_air_opt_l_fd_has_cand_p(blocks, b, nb, blkidx):
    if (b >= nb):
        return None
    else:
        br1 = xa_air_opt_l_fd_br(al_vec_ref(blocks, b), b, blkidx)
        if (br1 is None):
            return xa_air_opt_l_fd_has_cand_p(blocks, al_wrap((b + 1)), nb, blkidx)
        else:
            j1a = xa_air_opt_l_fd_jump(al_vec_ref(blocks, nth(1, br1)), blkidx)
            j1b = (None if (j1a is None) else xa_air_opt_l_fd_jump(al_vec_ref(blocks, nth(2, br1)), blkidx))
            if ((not (j1b is None)) and al_num_eq(head(j1a), head(j1b))):
                bj1 = al_vec_ref(blocks, head(j1a))
                br2 = (xa_air_opt_l_fd_br(bj1, head(j1a), blkidx) if (al_len(xa_air_blk_insts(bj1)) <= 3) else None)
                if (br2 is None):
                    return xa_air_opt_l_fd_has_cand_p(blocks, al_wrap((b + 1)), nb, blkidx)
                else:
                    j2a = xa_air_opt_l_fd_jump(al_vec_ref(blocks, nth(1, br2)), blkidx)
                    j2b = (None if (j2a is None) else xa_air_opt_l_fd_jump(al_vec_ref(blocks, nth(2, br2)), blkidx))
                    if ((not (j2b is None)) and al_num_eq(head(j2a), head(j2b))):
                        return True
                    else:
                        return xa_air_opt_l_fd_has_cand_p(blocks, al_wrap((b + 1)), nb, blkidx)
            else:
                return xa_air_opt_l_fd_has_cand_p(blocks, al_wrap((b + 1)), nb, blkidx)

# Tail-recursive counting worklist: `ops` is the operand list being scanned and `rest` the stack of operand lists
# suspended at a nested blk-ref or sw-arm, keeping the nested walk free of non-tail direct self-recursion.
def xa_air_opt_l_fd_use_ops_wl(ops, rest, want, um):
    if (ops is None):
        if (rest is None):
            return um
        else:
            return xa_air_opt_l_fd_use_ops_wl(head(rest), tail(rest), want, um)
    else:
        o = head(ops)
        tg = (head(o) if pairp(o) else None)
        if al_eq(tg, sym("var")):
            nm = nth(1, o)
            if ((not (want is None)) and (not (nm in want))):
                return xa_air_opt_l_fd_use_ops_wl(tail(ops), rest, want, um)
            else:
                c = um.get(nm)
                return xa_air_opt_l_fd_use_ops_wl(tail(ops), rest, want, map_put(um, nm, (1 if (c is None) else al_wrap((c + 1)))))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_opt_l_fd_use_ops_wl(nth(2, o), cons(tail(ops), rest), want, um)
        elif (al_eq(tg, sym("sw-arm")) and pairp(nth(2, o)) and al_eq(head(nth(2, o)), sym("blk-ref"))):
            return xa_air_opt_l_fd_use_ops_wl(nth(2, nth(2, o)), cons(tail(ops), rest), want, um)
        else:
            return xa_air_opt_l_fd_use_ops_wl(tail(ops), rest, want, um)

# Increments SSA var use counts in `um` for an operand list (only for vars in `want` when `want` is non-nil).
def xa_air_opt_l_fd_use_ops(ops, want, um):
    return xa_air_opt_l_fd_use_ops_wl(ops, None, want, um)

# Records canonical unattributed `l.eq`/`l.ne` definitions in `eq-m` across one block's instructions.
def xa_air_opt_l_fd_scan_eq(insts, i, n, eq_m):
    if (i >= n):
        return eq_m
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        eq1 = (
            (
                lambda k:
                    (eq_m if (k is None) else map_put(eq_m, xa_air_v_dst_name(head(dsts)), k))
            )(xa_air_opt_gvn_test_key(op, nth(0, args), nth(1, args)))
            if (pairp(dsts) and
                (tail(dsts) is None) and
                (xa_air_inst_attrs(ins) is None) and
                (al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
                pairp(args) and
                pairp(tail(args)))
            else eq_m
        )
        return xa_air_opt_l_fd_scan_eq(insts, al_wrap((i + 1)), n, eq1)

# Adds single-dst names of `insts` to `want` so global use counting ignores unrelated SSA variables.
def xa_air_opt_l_fd_add_want(insts, i, n, want):
    if (i >= n):
        return want
    else:
        dsts = xa_air_inst_dsts(al_vec_ref(insts, i))
        return xa_air_opt_l_fd_add_want(insts, al_wrap((i + 1)), n, (
            map_put(want, xa_air_v_dst_name(head(dsts)), True)
            if (pairp(dsts) and (tail(dsts) is None))
            else want
        ))

# Counts incoming terminator edges into each block id.
def xa_air_opt_l_fd_incnt_ops(ops, blkidx, ic):
    if (ops is None):
        return ic
    else:
        o = head(ops)
        tg = (head(o) if pairp(o) else None)
        bref = (o if al_eq(tg, sym("blk-ref")) else (nth(2, o) if (al_eq(tg, sym("sw-arm")) and pairp(nth(2, o)) and al_eq(head(nth(2, o)), sym("blk-ref"))) else None))
        tid = (None if (bref is None) else blkidx.get(nth(1, bref)))
        return xa_air_opt_l_fd_incnt_ops(tail(ops), blkidx, (
            ic
            if (tid is None)
            else (lambda c: map_put(ic, tid, (1 if (c is None) else al_wrap((c + 1)))))(ic.get(tid))
        ))

# Pass 1: builds `in-cnt-m` and `eq-def-m` across all blocks without counting unrelated SSA variable uses.
def xa_air_opt_l_fd_analyze1(blocks, b, nb, blkidx, ic, eq_m):
    if (b >= nb):
        return cons(ic, eq_m)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        targs = (None if (term is None) else xa_air_term_args(term))
        return xa_air_opt_l_fd_analyze1(blocks, al_wrap((b + 1)), nb, blkidx, xa_air_opt_l_fd_incnt_ops(targs, blkidx, ic), xa_air_opt_l_fd_scan_eq(insts, 0, al_len(insts), eq_m))

# Collects dst names of candidate diamond joins `j1` whose branch condition matches their predecessor diamond's,
# returning `(want . any-candidate)` so a 0-instruction `j1` still reports a candidate and fusion stays local.
def xa_air_opt_l_fd_collect_want(blocks, b, nb, blkidx, ic, eq_m, want, cand):
    if (b >= nb):
        return cons(want, cand)
    else:
        br1 = xa_air_opt_l_fd_br(al_vec_ref(blocks, b), b, blkidx)
        if (br1 is None):
            return xa_air_opt_l_fd_collect_want(blocks, al_wrap((b + 1)), nb, blkidx, ic, eq_m, want, cand)
        else:
            h1 = nth(1, br1)
            c1b = nth(2, br1)
            j1a = (
                xa_air_opt_l_fd_jump(al_vec_ref(blocks, h1), blkidx)
                if (al_equal(ic.get(h1), 1) and al_equal(ic.get(c1b), 1))
                else None
            )
            j1b = (None if (j1a is None) else xa_air_opt_l_fd_jump(al_vec_ref(blocks, c1b), blkidx))
            if ((not (j1b is None)) and al_num_eq(head(j1a), head(j1b)) and al_equal(ic.get(head(j1a)), 2)):
                j1 = head(j1a)
                bj1 = al_vec_ref(blocks, j1)
                j1i = xa_air_blk_insts(bj1)
                br2 = (xa_air_opt_l_fd_br(bj1, j1, blkidx) if (al_len(j1i) <= 3) else None)
                if ((not (br2 is None)) and al_truthy(xa_air_opt_l_fd_same_cond_p(nth(0, br1), nth(0, br2), eq_m))):
                    return xa_air_opt_l_fd_collect_want(blocks, al_wrap((b + 1)), nb, blkidx, ic, eq_m, xa_air_opt_l_fd_add_want(j1i, 0, al_len(j1i), want), True)
                else:
                    return xa_air_opt_l_fd_collect_want(blocks, al_wrap((b + 1)), nb, blkidx, ic, eq_m, want, cand)
            else:
                return xa_air_opt_l_fd_collect_want(blocks, al_wrap((b + 1)), nb, blkidx, ic, eq_m, want, cand)

# Counts uses inside one block's instruction range `i..n`, restricted to the tiny `want` set of
# candidate join-block SSA values so unrelated variables never enter the count map.
def xa_air_opt_l_fd_count_want_insts(insts, i, n, want, um):
    if (i >= n):
        return um
    else:
        return xa_air_opt_l_fd_count_want_insts(insts, al_wrap((i + 1)), n, want, xa_air_opt_l_fd_use_ops(xa_air_inst_args(al_vec_ref(insts, i)), want, um))

# Counts uses across all blocks restricted to `want`.
def xa_air_opt_l_fd_count_want(blocks, b, nb, want, um):
    if (b >= nb):
        return um
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        u1 = xa_air_opt_l_fd_count_want_insts(insts, 0, al_len(insts), want, um)
        term = xa_air_blk_term(blk)
        return xa_air_opt_l_fd_count_want(blocks, al_wrap((b + 1)), nb, want, (u1 if (term is None) else xa_air_opt_l_fd_use_ops(xa_air_term_args(term), want, u1)))

# Counts only candidate join definitions used by an arm; unrelated SSA values need no counts.
def xa_air_opt_l_fd_blk_uses(blk, want):
    insts = xa_air_blk_insts(blk)
    u1 = xa_air_opt_l_fd_count_want_insts(insts, 0, al_len(insts), want, {})
    term = xa_air_blk_term(blk)
    if (term is None):
        return u1
    else:
        return xa_air_opt_l_fd_use_ops(xa_air_term_args(term), want, u1)

# Partitions `j1`'s instructions into `(h-insts . c-insts)` (dropping the redundant `br` condition `c2`),
# returning nil if any instruction has effects or escapes beyond a single successor arm (`h2` or `c2b`).
def xa_air_opt_l_fd_split_j1(insts, i, n, c2, um, uh2, uc2, h_acc, c_acc):
    if (i >= n):
        return cons(reverse(h_acc), reverse(c_acc))
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        d0 = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        if (d0 is None):
            return None
        elif (al_equal(d0, c2) and al_equal(um.get(d0), 1)):
            return xa_air_opt_l_fd_split_j1(insts, al_wrap((i + 1)), n, c2, um, uh2, uc2, h_acc, c_acc)
        elif (not ((xa_air_inst_attrs(ins) is None) and al_truthy(xa_air_opt_dce_pure_fast_p(op)))):
            return None
        else:
            tot = um.get(d0)
            nh = uh2.get(d0)
            nc = uc2.get(d0)
            if ((not (nc is None)) and (nh is None) and al_equal(tot, nc)):
                return xa_air_opt_l_fd_split_j1(insts, al_wrap((i + 1)), n, c2, um, uh2, uc2, h_acc, cons(ins, c_acc))
            elif ((not (nh is None)) and (nc is None) and al_equal(tot, nh)):
                return xa_air_opt_l_fd_split_j1(insts, al_wrap((i + 1)), n, c2, um, uh2, uc2, cons(ins, h_acc), c_acc)
            else:
                return None

# Builds substitution map `param-name -> arg-op` from block parameters and edge arguments.
def xa_air_opt_l_fd_subst_map(params, args, sm):
    if ((params is None) or (args is None)):
        return sm
    else:
        return xa_air_opt_l_fd_subst_map(tail(params), tail(args), map_put(sm, xa_air_v_param_name(head(params)), head(args)))

# Appends vector `v` of instructions onto reverse accumulator `acc` (optionally substituting with `sm`).
def xa_air_opt_l_fd_append_vec(v, i, n, sm, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(v, i)
        return xa_air_opt_l_fd_append_vec(v, al_wrap((i + 1)), n, sm, cons((ins if (sm is None) else xa_air_opt_subst_inst(ins, sm)), acc))

# Appends list `ls` of instructions onto reverse accumulator `acc` (optionally substituting with `sm`).
def xa_air_opt_l_fd_append_list(ls, sm, acc):
    if (ls is None):
        return acc
    else:
        ins = head(ls)
        return xa_air_opt_l_fd_append_list(tail(ls), sm, cons((ins if (sm is None) else xa_air_opt_subst_inst(ins, sm)), acc))

# Substitutes an operand list with `sm` (or returns `args` unchanged when `sm` is nil).
def xa_air_opt_l_fd_subst_ops(args, sm, acc):
    if (sm is None):
        return args
    elif (args is None):
        return reverse(acc)
    else:
        return xa_air_opt_l_fd_subst_ops(tail(args), sm, cons(xa_air_opt_subst_op(head(args), sm), acc))

# True when two branch condition vars `c1` and `c2` are provably identical (`eq` or same pure `l.eq`/`l.ne` key).
def xa_air_opt_l_fd_same_cond_p(c1, c2, eq_m):
    return (
        True
        if al_equal(c1, c2)
        else (lambda k1: (al_bool((not (k1 is None))) and al_equal(k1, eq_m.get(c2))))(eq_m.get(c1))
    )

# True when a block has no handler or loop-header attribute.
def xa_air_opt_l_fd_plain_blk_p(blk):
    a = xa_air_blk_attrs(blk)
    return (
        al_bool((not al_truthy(xa_air_opt_tags_has_p(a, "handler")))) and
        al_bool((not al_truthy(xa_air_opt_tags_has_p(a, "loop-header"))))
    )

# Looks up current version of block `id` in `blks-m` fallback `blocks`.
def xa_air_opt_l_fd_get_blk(id, blocks, blks_m):
    b = blks_m.get(id)
    if (b is None):
        return al_vec_ref(blocks, id)
    else:
        return b

# True when every edge argument in `args` is a `'var` operand (preserving var-only ops and `h.refine` dominance).
def xa_air_opt_l_fd_all_vars_p(args):
    if (args is None):
        return True
    elif al_eq(xa_air_v_op_tag(head(args)), sym("var")):
        return xa_air_opt_l_fd_all_vars_p(tail(args))
    else:
        return None

# Rejects a join parameter whose value cannot be carried across the second diamond's arms once fused:
# a `ptr` param would be re-read after an intervening safepoint (Rule P1) and any non-droppable fact
# (`unique`, `young`, arena/immutable ownership) stops holding once the incoming value outlives the join.
def xa_air_opt_l_fd_param_fusable_p(p):
    return (
        al_bool((not al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(p), "ptr")))) and
        al_bool((not al_truthy(xa_air_opt_l_sc_protected_fact_p(xa_air_v_param_facts(p)))))
    )

# Gates a join's whole parameter list for fusion, symmetric with `xa-air-opt-l-sc-params-loop`'s rejections.
def xa_air_opt_l_fd_params_fusable_p(ps):
    if (ps is None):
        return True
    elif al_truthy(xa_air_opt_l_fd_param_fusable_p(head(ps))):
        return xa_air_opt_l_fd_params_fusable_p(tail(ps))
    else:
        return None

# True when an instruction ends the lifetime of a value a fused arm would carry past it: `h.arena.exit`
# kills every val of the closing arena region and a consuming reuse op invalidates its unique operand.
def xa_air_opt_l_fd_kills_carried_p(ins):
    op0 = xa_air_inst_op(ins)
    opstr = (op0 if stringp(op0) else str(op0))
    return (
        True
        if al_equal(opstr, "h.arena.exit")
        else (
            True
            if (not al_num_eq((xa_air_v_op_flags(xa_air_op_info(opstr)) & 64), 0))
            else xa_air_v_is_consuming_p(ins)
        )
    )

# Scans `insts[i..n)` for any instruction that would kill a join-parameter value carried into the fused terminator.
def xa_air_opt_l_fd_kills_carried_insts_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy(xa_air_opt_l_fd_kills_carried_p(al_vec_ref(insts, i))):
        return True
    else:
        return xa_air_opt_l_fd_kills_carried_insts_p(insts, al_wrap((i + 1)), n)

# True when either second-diamond arm kills a value that the join parameters would carry to the new terminator.
def xa_air_opt_l_fd_arms_kill_p(h2i, c2i):
    return al_or(
        xa_air_opt_l_fd_kills_carried_insts_p(h2i, 0, al_len(h2i)),
        lambda: xa_air_opt_l_fd_kills_carried_insts_p(c2i, 0, al_len(c2i))
    )

# Attempts to fuse consecutive same-condition diamonds starting at header `p` (`c1`, `h1`, `c1b` -> `j1` -> ...).
# Returns `(list blks-m dead-m fused-p)`.
def xa_air_opt_l_fd_fuse_from(p, c1, h1, c1b, blocks, blkidx, ic, um, eq_m, blks_m, dead_m, fused):
    bh1 = xa_air_opt_l_fd_get_blk(h1, blocks, blks_m)
    bc1 = xa_air_opt_l_fd_get_blk(c1b, blocks, blks_m)
    j1a = xa_air_opt_l_fd_jump(bh1, blkidx)
    j1b = (None if (j1a is None) else xa_air_opt_l_fd_jump(bc1, blkidx))
    if ((j1b is None) or (not al_num_eq(head(j1a), head(j1b)))):
        return [blks_m, dead_m, fused]
    else:
        j1 = head(j1a)
        bj1 = xa_air_opt_l_fd_get_blk(j1, blocks, blks_m)
        j1i = xa_air_blk_insts(bj1)
        br2 = (
            None
            if (al_num_eq(j1, p) or
                al_num_eq(j1, h1) or
                al_num_eq(j1, c1b) or
                (j1 in dead_m) or
                (al_len(j1i) > 3) or
                (not al_equal(ic.get(j1), 2)) or
                (not al_truthy(xa_air_opt_l_fd_plain_blk_p(bj1))))
            else xa_air_opt_l_fd_br(bj1, j1, blkidx)
        )
        if ((br2 is None) or (not al_truthy(xa_air_opt_l_fd_same_cond_p(c1, nth(0, br2), eq_m)))):
            return [blks_m, dead_m, fused]
        else:
            c2 = nth(0, br2)
            h2 = nth(1, br2)
            c2b = nth(2, br2)
            bh2 = xa_air_opt_l_fd_get_blk(h2, blocks, blks_m)
            bc2 = xa_air_opt_l_fd_get_blk(c2b, blocks, blks_m)
            j2a = (
                None
                if ((h2 in dead_m) or
                    (c2b in dead_m) or
                    (h2 in blks_m) or
                    (c2b in blks_m) or
                    al_num_eq(h2, p) or
                    al_num_eq(h2, h1) or
                    al_num_eq(h2, c1b) or
                    al_num_eq(c2b, p) or
                    al_num_eq(c2b, h1) or
                    al_num_eq(c2b, c1b) or
                    (not al_equal(ic.get(h2), 1)) or
                    (not al_equal(ic.get(c2b), 1)) or
                    pairp(xa_air_blk_params(bh2)) or
                    pairp(xa_air_blk_params(bc2)) or
                    (not al_truthy(xa_air_opt_l_fd_plain_blk_p(bh2))) or
                    (not al_truthy(xa_air_opt_l_fd_plain_blk_p(bc2))))
                else xa_air_opt_l_fd_jump(bh2, blkidx)
            )
            j2b = (None if (j2a is None) else xa_air_opt_l_fd_jump(bc2, blkidx))
            if ((j2b is None) or (not al_num_eq(head(j2a), head(j2b)))):
                return [blks_m, dead_m, fused]
            else:
                j2 = head(j2a)
                bj2 = xa_air_opt_l_fd_get_blk(j2, blocks, blks_m)
                j1p = xa_air_blk_params(bj1)
                j2p = xa_air_blk_params(bj2)
                if ((j2 in dead_m) or
                    (j2 in blks_m) or
                    al_num_eq(j2, p) or
                    al_num_eq(j2, h1) or
                    al_num_eq(j2, c1b) or
                    al_num_eq(j2, j1) or
                    al_num_eq(j2, h2) or
                    al_num_eq(j2, c2b) or
                    (not al_equal(ic.get(j2), 2)) or
                    (not al_truthy(xa_air_opt_l_fd_plain_blk_p(bj2))) or
                    (not al_num_eq(xa_list_len(j1p), xa_list_len(tail(j1a)))) or
                    (not al_num_eq(xa_list_len(j1p), xa_list_len(tail(j1b)))) or
                    (not al_num_eq(xa_list_len(j2p), xa_list_len(tail(j2a)))) or
                    (not al_num_eq(xa_list_len(j2p), xa_list_len(tail(j2b)))) or
                    al_truthy(xa_air_opt_l_sc_starts_pinned_p(xa_air_blk_insts(bh2))) or
                    al_truthy(xa_air_opt_l_sc_starts_pinned_p(xa_air_blk_insts(bc2))) or
                    (pairp(j1p) and
                        ((not al_truthy(xa_air_opt_l_fd_params_fusable_p(j1p))) or
                            al_truthy(xa_air_opt_l_fd_arms_kill_p(xa_air_blk_insts(bh2), xa_air_blk_insts(bc2))) or
                            (not (al_truthy(xa_air_opt_l_fd_all_vars_p(tail(j1a))) and
                                al_truthy(xa_air_opt_l_fd_all_vars_p(tail(j1b)))))))):
                    return [blks_m, dead_m, fused]
                else:
                    ni = al_len(j1i)
                    sp = (
                        cons(None, None)
                        if al_num_eq(ni, 0)
                        else xa_air_opt_l_fd_split_j1(j1i, 0, ni, c2, um, xa_air_opt_l_fd_blk_uses(bh2, um), xa_air_opt_l_fd_blk_uses(bc2, um), None, None)
                    )
                    if (sp is None):
                        return [blks_m, dead_m, fused]
                    else:
                        sm_h = (None if (j1p is None) else xa_air_opt_l_fd_subst_map(j1p, tail(j1a), {}))
                        sm_c = (None if (j1p is None) else xa_air_opt_l_fd_subst_map(j1p, tail(j1b), {}))
                        h1i = xa_air_blk_insts(bh1)
                        h2i = xa_air_blk_insts(bh2)
                        c1i = xa_air_blk_insts(bc1)
                        c2i = xa_air_blk_insts(bc2)
                        nh1i = xa_air_list_to_vec(reverse(xa_air_opt_l_fd_append_vec(h2i, 0, al_len(h2i), sm_h, xa_air_opt_l_fd_append_list(head(sp), sm_h, xa_air_opt_l_fd_append_vec(h1i, 0, al_len(h1i), None, None)))))
                        nc1i = xa_air_list_to_vec(reverse(xa_air_opt_l_fd_append_vec(c2i, 0, al_len(c2i), sm_c, xa_air_opt_l_fd_append_list(tail(sp), sm_c, xa_air_opt_l_fd_append_vec(c1i, 0, al_len(c1i), None, None)))))
                        j2name = xa_air_blk_name(bj2)
                        nh1args = xa_append_fast(tail(j1a), xa_air_opt_l_fd_subst_ops(tail(j2a), sm_h, None))
                        nc1args = xa_append_fast(tail(j1b), xa_air_opt_l_fd_subst_ops(tail(j2b), sm_c, None))
                        nh1 = xa_air_mk_blk(
                            xa_air_blk_id(bh1),
                            xa_air_blk_name(bh1),
                            None,
                            nh1i,
                            xa_air_mk_term(
                                "jump",
                                [[sym("blk-ref"), j2name, nh1args]],
                                xa_air_term_src(xa_air_blk_term(bh1)),
                                None
                            ),
                            xa_air_blk_attrs(bh1)
                        )
                        nc1 = xa_air_mk_blk(
                            xa_air_blk_id(bc1),
                            xa_air_blk_name(bc1),
                            None,
                            nc1i,
                            xa_air_mk_term(
                                "jump",
                                [[sym("blk-ref"), j2name, nc1args]],
                                xa_air_term_src(xa_air_blk_term(bc1)),
                                None
                            ),
                            xa_air_blk_attrs(bc1)
                        )
                        nj2 = xa_air_mk_blk(
                            xa_air_blk_id(bj2),
                            j2name,
                            xa_append_fast(j1p, j2p),
                            xa_air_blk_insts(bj2),
                            xa_air_blk_term(bj2),
                            xa_air_blk_attrs(bj2)
                        )
                        bm1 = map_put(map_put(map_put(blks_m, h1, nh1), c1b, nc1), j2, nj2)
                        dm1 = map_put(map_put(map_put(dead_m, j1, True), h2, True), c2b, True)
                        return xa_air_opt_l_fd_fuse_from(p, c1, h1, c1b, blocks, blkidx, ic, um, eq_m, bm1, dm1, True)

# Drives consecutive same-condition diamond fusion across all blocks `b..nb`.
def xa_air_opt_l_fd_loop(blocks, b, nb, blkidx, ic, um, eq_m, blks_m, dead_m, chg):
    if (b >= nb):
        return cons(blks_m, chg)
    elif (b in dead_m):
        return xa_air_opt_l_fd_loop(blocks, al_wrap((b + 1)), nb, blkidx, ic, um, eq_m, blks_m, dead_m, chg)
    else:
        blk = xa_air_opt_l_fd_get_blk(b, blocks, blks_m)
        br = xa_air_opt_l_fd_br(blk, b, blkidx)
        if (br is None):
            return xa_air_opt_l_fd_loop(blocks, al_wrap((b + 1)), nb, blkidx, ic, um, eq_m, blks_m, dead_m, chg)
        else:
            h1 = nth(1, br)
            c1b = nth(2, br)
            bh1 = xa_air_opt_l_fd_get_blk(h1, blocks, blks_m)
            bc1 = xa_air_opt_l_fd_get_blk(c1b, blocks, blks_m)
            if ((h1 in dead_m) or
                (c1b in dead_m) or
                (not al_equal(ic.get(h1), 1)) or
                (not al_equal(ic.get(c1b), 1)) or
                pairp(xa_air_blk_params(bh1)) or
                pairp(xa_air_blk_params(bc1)) or
                (not al_truthy(xa_air_opt_l_fd_plain_blk_p(bh1))) or
                (not al_truthy(xa_air_opt_l_fd_plain_blk_p(bc1)))):
                return xa_air_opt_l_fd_loop(blocks, al_wrap((b + 1)), nb, blkidx, ic, um, eq_m, blks_m, dead_m, chg)
            else:
                fr = xa_air_opt_l_fd_fuse_from(b, nth(0, br), h1, c1b, blocks, blkidx, ic, um, eq_m, blks_m, dead_m, None)
                return xa_air_opt_l_fd_loop(blocks, al_wrap((b + 1)), nb, blkidx, ic, um, eq_m, nth(0, fr), nth(1, fr), (chg if al_truthy(chg) else nth(2, fr)))

# Rebuilds the block vector applying fused diamond updates from `blks-m`.
def xa_air_opt_l_fd_rebuild(blocks, b, nb, blks_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        u = blks_m.get(b)
        return xa_air_opt_l_fd_rebuild(blocks, al_wrap((b + 1)), nb, blks_m, cons((al_vec_ref(blocks, b) if (u is None) else u), acc))

# Fuses consecutive same-condition AIR-L diamonds (such as repeated `vec-ref` mutable-vs-immutable kind checks)
# into a single branch with straight-line hot loads and a unified cold fallback; zero-map fast exit when absent.
def xa_air_opt_l_fuse_diamonds_core(blocks, blkidx, has_hnd, has_hcase):
    nb = al_len(blocks)
    if (al_truthy(has_hnd) or
        al_truthy(has_hcase) or
        (nb < 7) or
        (not al_truthy(xa_air_opt_l_fd_has_cand_p(blocks, 0, nb, blkidx)))):
        return cons(blocks, None)
    else:
        an = xa_air_opt_l_fd_analyze1(blocks, 0, nb, blkidx, {}, {})
        ic = head(an)
        eq_m = tail(an)
        wr = xa_air_opt_l_fd_collect_want(blocks, 0, nb, blkidx, ic, eq_m, {}, None)
        want = head(wr)
        if (tail(wr) is None):
            return cons(blocks, None)
        else:
            um = ({} if al_num_eq(al_len(want), 0) else xa_air_opt_l_fd_count_want(blocks, 0, nb, want, {}))
            lr = xa_air_opt_l_fd_loop(blocks, 0, nb, blkidx, ic, um, eq_m, {}, {}, None)
            if (tail(lr) is None):
                return cons(blocks, None)
            else:
                return cons(xa_air_opt_l_fd_rebuild(blocks, 0, nb, head(lr), None), True)

# Kind-Contradicted Guard Folding
# Defining instruction of SSA value `vname` from its valtbl block/index, or nil for params and unknown names.
def xa_air_opt_l_kgf_def(vname, valtbl, blocks):
    ve = xa_air_v_val_entry(vname, valtbl)
    if (ve is None):
        return None
    else:
        db = nth(3, ve)
        di = nth(4, ve)
        if (numberp(db) and numberp(di) and (db >= 0) and (di >= 0) and (db < al_len(blocks))):
            insts = xa_air_blk_insts(al_vec_ref(blocks, db))
            if (di < xa_air_v_ninsts(insts)):
                return xa_air_v_inst_at(insts, di)
            else:
                return None
        else:
            return None

# Mnemonic string of an instruction whose op may be a string or a symbol ("" for nil).
def xa_air_opt_l_kgf_op(ins):
    if (ins is None):
        return ""
    else:
        op = xa_air_inst_op(ins)
        if stringp(op):
            return op
        else:
            return str(op)

# `(var-name . imm)` for a two-operand list holding one SSA var and one `imm-i` in either order, else nil.
def xa_air_opt_l_kgf_var_imm(args):
    if (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None)):
        a = head(args)
        b = nth(1, args)
        if (al_eq(xa_air_v_op_tag(a), sym("var")) and al_eq(xa_air_v_op_tag(b), sym("imm-i"))):
            return cons(xa_air_v_op_arg1(a), xa_air_v_op_arg1(b))
        elif (al_eq(xa_air_v_op_tag(b), sym("var")) and al_eq(xa_air_v_op_tag(a), sym("imm-i"))):
            return cons(xa_air_v_op_arg1(b), xa_air_v_op_arg1(a))
        else:
            return None
    else:
        return None

# Base SSA name of a raw tag-5 header read `(l.load (type i64) x (i -5))`, or nil for any other load.
def xa_air_opt_l_kgf_hdr_base(args):
    if (pairp(args) and
        pairp(tail(args)) and
        pairp(tail(tail(args))) and
        (tail(tail(tail(args))) is None) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(head(args))), "i64") and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i")) and
        al_equal(xa_air_v_op_arg1(nth(2, args)), -5)):
        return xa_air_v_op_arg1(nth(1, args))
    else:
        return None

# True when integer `x` is one of the subtag codes in `xs`.
def xa_air_opt_l_kgf_memq(x, xs):
    if (xs is None):
        return None
    elif al_equal(x, head(xs)):
        return True
    else:
        return xa_air_opt_l_kgf_memq(x, tail(xs))

# True when every value admitted by kind spec `spec` (xa-air-h2l-kind-spec, the representation test `h.is`/`h.check`
# lower to) fails a guard comparing the masked low tag (`mask` 7) or header subtag (`mask` 248) with `want`. A family
# kind admits each of its members: "vec" and "struct" cover subtags 104, 120 and 152 (raw structs pass `vec` checks
# and keep their raw subtag through `vec-set`), so a raw-struct predicate on a `vec` value never folds.
def xa_air_opt_l_kgf_contra_p(spec, mask, want):
    if (not pairp(spec)):
        return None
    elif al_equal(mask, 7):
        if al_eq(head(spec), sym("tag")):
            return al_bool((not al_equal(tail(spec), want)))
        elif al_eq(head(spec), sym("subtags")):
            return al_bool((not al_equal(want, 5)))
        elif al_eq(head(spec), sym("word")):
            return al_bool((not al_equal((tail(spec) & 7), want)))
        else:
            return None
    else:
        return (
            al_eq(head(spec), sym("subtags")) and
            al_bool((not al_truthy(xa_air_opt_l_kgf_memq(want, tail(spec)))))
        )

# Static value of branch condition `cname` when it is an H-to-L fast-path guard that the tested value's `kind`
# fact (the verifier's h.refine chain lookup) contradicts: `(l.eq (l.and (l.val.bits x) 7) tag)` or
# `(l.eq (l.and (l.load i64 x -5) 248) subtag)` gives 'false (`l.ne` gives 'true); nil otherwise.
def xa_air_opt_l_kgf_cond(cname, valtbl, blocks):
    ci = xa_air_opt_l_kgf_def(cname, valtbl, blocks)
    cop = xa_air_opt_l_kgf_op(ci)
    is_eq = al_equal(cop, "l.eq")
    if (not (al_truthy(is_eq) or al_equal(cop, "l.ne"))):
        return None
    else:
        vk = xa_air_opt_l_kgf_var_imm(xa_air_inst_args(ci))
        if (vk is None):
            return None
        else:
            mi = xa_air_opt_l_kgf_def(head(vk), valtbl, blocks)
            mk = (
                xa_air_opt_l_kgf_var_imm(xa_air_inst_args(mi))
                if al_equal(xa_air_opt_l_kgf_op(mi), "l.and")
                else None
            )
            mask = (None if (mk is None) else tail(mk))
            si = (
                xa_air_opt_l_kgf_def(head(mk), valtbl, blocks)
                if (al_equal(mask, 7) or al_equal(mask, 248))
                else None
            )
            sop = xa_air_opt_l_kgf_op(si)
            sargs = (None if (si is None) else xa_air_inst_args(si))
            x = (xa_air_v_op_arg1(head(sargs)) if (al_equal(mask, 7) and
                al_equal(sop, "l.val.bits") and
                pairp(sargs) and
                (tail(sargs) is None) and
                al_eq(xa_air_v_op_tag(head(sargs)), sym("var"))) else (xa_air_opt_l_kgf_hdr_base(sargs) if (al_equal(mask, 248) and al_equal(sop, "l.load")) else None))
            kf = (None if (x is None) else xa_air_v_chain_get_fact_loop(x, "kind", valtbl, blocks, {}, 0))
            spec = (None if ((kf is None) or (not stringp(tail(kf)))) else xa_air_h2l_kind_spec(tail(kf)))
            contra = xa_air_opt_l_kgf_contra_p(spec, mask, tail(vk))
            if (not al_truthy(contra)):
                return None
            elif al_truthy(is_eq):
                return sym("false")
            else:
                return sym("true")

# Collects `(block-index . folded-term)` for every `br` on a kind-contradicted guard (nil when none folds).
def xa_air_opt_l_kgf_scan(blocks, b, nb, valtbl, acc):
    if (b >= nb):
        return acc
    else:
        term = xa_air_blk_term(al_vec_ref(blocks, b))
        args = (
            xa_air_term_args(term)
            if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br"))
            else None
        )
        c_op = (head(args) if pairp(args) else None)
        cv = (
            xa_air_opt_l_kgf_cond(xa_air_v_op_arg1(c_op), valtbl, blocks)
            if al_eq(xa_air_v_op_tag(c_op), sym("var"))
            else None
        )
        return xa_air_opt_l_kgf_scan(blocks, al_wrap((b + 1)), nb, valtbl, (
            acc
            if (cv is None)
            else cons(cons(b, xa_air_opt_cfold_term(term, map_put({}, xa_air_v_op_arg1(c_op), cv))), acc)
        ))

# Copies the block vector, replacing the terminator of each block listed in `fm` (a block-index -> term map).
def xa_air_opt_l_kgf_rebuild(blocks, b, nb, fm, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        nt = fm.get(b)
        return xa_air_opt_l_kgf_rebuild(blocks, al_wrap((b + 1)), nb, fm, cons(
            (
                blk
                if (nt is None)
                else xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    nt,
                    xa_air_blk_attrs(blk)
                )
            ),
            acc
        ))

# Converts a `(block-index . term)` list into a block-index -> term map.
def xa_air_opt_l_kgf_pairs_map(fl, m):
    if (fl is None):
        return m
    else:
        return xa_air_opt_l_kgf_pairs_map(tail(fl), map_put(m, head(head(fl)), tail(head(fl))))

# Folds fast-path guards whose tested tag or header subtag contradicts the operand's kind fact into jumps to the
# generic path, so statically dead inline fast paths (fixed-offset loads past the known kind's bounds, e.g. `at`
# on a map or a symbol-key `get` with an f64 key) are pruned before the AIR verifier sees them. Only contradicted
# guards fold, never a passing one, so every surviving path keeps its dynamic checks. A folding function is cleaned
# (xa-air-opt-l-cfg-dce) at once, so a guard block left with only its dead test empties into a pass-through the main
# pipeline threads away; a surviving empty block would reach the backend as an orphan label after its branch
# threading, which the ACR post-RA CFG check must treat as a possible landing-pad root.
def xa_air_opt_l_kind_guard_fold(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if (nb <= 1):
        return fn
    else:
        fl = xa_air_opt_l_kgf_scan(blocks, 0, nb, xa_air_fn_valtbl(fn), None)
        if (fl is None):
            return fn
        else:
            return xa_air_opt_l_cfg_dce(
                xa_air_opt_rebuild_fn(
                    fn,
                    xa_air_opt_l_kgf_rebuild(blocks, 0, nb, xa_air_opt_l_kgf_pairs_map(fl, {}), None)
                )
            )

# Public AIR-L Entry Points
# Main AIR-L pipeline: kind-contradicted guard folding, strength reduction, jump threading, sandbox/pos constant
# folding, CFG/param simplification, availability GVN, consecutive same-condition diamond fusion, post-GVN CFG
# merge when edges changed, pruning, DCE, and alloc coalescing, then on `-O2` (`loop-opt`) functions cold-path f64
# box sinking (xa-air-opt-licm-sink-fn), branchless f64 min/max fusion (xa-air-opt-l-fminmax-fn), natural-loop
# invariant code motion (xa-air-opt-licm-fn), on `loop-opt` functions the counted-loop pass (xa-air-opt-loop-fn) and
# straight-line bounds-check window coalescing (xa-air-opt-bw-fn), writable-flag threading between chained in-place
# FBIP updates (xa-air-opt-pwf-fn) and back-edge identity trampoline collapse (xa-air-opt-lv-id-tramp-fn, final CFG);
# W13-C first drops stale peer facts (xa-air-wproof-peer-drop) and last revalidates (or demotes) `wproof` sites.
def xa_air_opt_l_fn_pre(fn0):
    wasm_p = xa_air_v_has_attr_p(xa_air_fn_attrs(fn0), "tgt-wasm")
    f0 = xa_air_opt_l_alg_fold_fn(xa_air_opt_l_ifconv_fn(xa_air_opt_l_fminmax_fn(xa_air_opt_l_str_bypass_fn(xa_air_opt_l_unswitch_fn(xa_air_opt_licm_sink_fn(xa_air_opt_l_bswap_fn(xa_air_opt_l_fn_core(xa_air_wproof_peer_drop(fn0)))))))))
    f1 = xa_air_opt_licm_fn(xa_air_opt_licm_vsum_fn(f0))
    caps1 = xa_air_fn_caps(f1)
    f2 = (
        xa_air_opt_l_fn_core(f1)
        if ((not al_eq(f1, f0)) and
            numberp(caps1) and
            (not al_num_eq((caps1 & 512), 0)) and
            (not al_num_eq(al_len(xa_air_fn_blocks(f1)), al_len(xa_air_fn_blocks(f0)))))
        else f1
    )
    f3 = (
        xa_air_opt_l_o2_pre(f2)
        if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(f2), "opt-size"))
        else xa_air_opt_bw_fn(xa_air_opt_loop_fn(xa_air_opt_l_o2_pre(xa_air_opt_l_unroll_scan_fn(f2))))
    )
    return xa_air_opt_l_o2_post_pre((f3 if al_truthy(wasm_p) else xa_air_opt_l_cse_imm64_fn(xa_air_opt_l_hoist_imm64_fn(f3))))

def xa_air_opt_l_fn(fn0):
    return xa_air_opt_l_fn_post(xa_air_opt_l_fn_pre(fn0))

# The AIR-L cleanup pipeline of xa-air-opt-l-fn without loop-invariant code motion; exact f64 constant folding and
# strength reduction (xa-air-opt-kb-f64-fn) and the known-bits pass (xa-air-opt-kb-fn) run first, so strength
# reduction folds the branches they decide.
def xa_air_opt_l_fn_core(fn0):
    fn = xa_word_l_cse_addc_fn(xa_air_opt_l_dom_prop_fn(xa_air_opt_kd_fn(xa_air_opt_kb_fn(xa_air_opt_kb_f64_fn(xa_air_opt_l_kind_guard_fold(xa_dws_airl_unbox_locals(fn0)))))))
    blocks0 = xa_air_fn_blocks(fn)
    valtbl0 = xa_air_fn_valtbl(fn)
    blkidx0 = xa_air_fn_blkidx(fn)
    nb = al_len(blocks0)
    has_hnd = (None if (nb <= 1) else xa_air_opt_has_handler_p(blocks0, 0, nb))
    sr = xa_air_opt_l_sr_with_rpo_opt(blocks0, valtbl0, blkidx0, has_hnd)
    sr_blks = nth(0, sr)
    sr_chg = nth(1, sr)
    sr_rr = nth(2, sr)
    has_hcase = nth(3, sr)
    tr = (cons(sr_blks, None) if (nb <= 1) else xa_air_opt_l_jump_thread_core_opt(sr_blks, has_hcase))
    rr0 = (None if (al_truthy(tail(tr)) or al_truthy(has_hcase)) else sr_rr)
    sp = (
        cons(head(tr), None)
        if (nb <= 1)
        else xa_air_opt_l_sb_pos_core(head(tr), blkidx0, rr0, has_hnd, has_hcase)
    )
    sp_blks = head(sp)
    sp_nb = al_len(sp_blks)
    sp_grown = al_bool((not al_num_eq(sp_nb, nb)))
    blkidx1 = (xa_air_opt_l_build_blkidx(sp_blks, 0, sp_nb, {}) if al_truthy(sp_grown) else blkidx0)
    valtbl1 = (
        (
            lambda vr1:
                (valtbl0 if (vr1 is None) else nth(0, vr1))
        )(xa_air_opt_rebuild_vt_loop(sp_blks, 0, sp_nb, {}, None, 0))
        if al_truthy(sp_grown)
        else valtbl0
    )
    sp2 = (
        xa_air_opt_l_sb_pos_core(sp_blks, blkidx1, None, has_hnd, has_hcase)
        if al_truthy(tail(sp))
        else cons(sp_blks, None)
    )
    sp_blks2a = head(sp2)
    sp2a_nb = al_len(sp_blks2a)
    sp2_grown = al_bool((not al_num_eq(sp2a_nb, sp_nb)))
    blkidx2a = (xa_air_opt_l_build_blkidx(sp_blks2a, 0, sp2a_nb, {}) if al_truthy(sp2_grown) else blkidx1)
    sp3 = (
        xa_air_opt_l_sb_pos_core(sp_blks2a, blkidx2a, None, has_hnd, has_hcase)
        if al_truthy(sp2_grown)
        else cons(sp_blks2a, None)
    )
    sp_blks2 = head(sp3)
    sp2_nb = al_len(sp_blks2)
    sp3_grown = al_bool((not al_num_eq(sp2_nb, sp2a_nb)))
    blkidx2 = (xa_air_opt_l_build_blkidx(sp_blks2, 0, sp2_nb, {}) if al_truthy(sp3_grown) else blkidx2a)
    valtbl2 = (
        (
            lambda vr2:
                (valtbl1 if (vr2 is None) else nth(0, vr2))
        )(xa_air_opt_rebuild_vt_loop(sp_blks2, 0, sp2_nb, {}, None, 0))
        if (al_truthy(sp2_grown) or al_truthy(sp3_grown))
        else valtbl1
    )
    tr0 = (
        xa_air_opt_l_jump_thread_core_opt(sp_blks2, has_hcase)
        if (al_truthy(tail(sp)) or al_truthy(tail(sp2)) or al_truthy(tail(sp3)))
        else cons(sp_blks2, None)
    )
    rr1 = (None if (al_truthy(tail(sp)) or al_truthy(tail(sp2)) or al_truthy(tail(sp3))) else rr0)
    sc0 = (
        [head(tr0), blkidx2, None, (cons([0], map_put({}, 0, 0)) if al_num_eq(sp2_nb, 1) else None)]
        if (sp2_nb <= 1)
        else xa_air_opt_l_simp_cfg_core(head(tr0), blocks0, blkidx2, valtbl2, rr1, (has_hnd if al_truthy(has_hnd) else has_hcase), has_hcase)
    )
    o2_p = xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "loop-opt")
    sc = (
        xa_air_opt_l_sc_sr_cascade(
            nth(0, sc0),
            nth(1, sc0),
            valtbl2,
            nth(3, sc0),
            has_hnd,
            has_hcase,
            True,
            6
        )
        if (al_truthy(o2_p) and al_truthy(nth(2, sc0)) and (al_len(nth(0, sc0)) > 1))
        else sc0
    )
    sc_blks = nth(0, sc)
    sc_blkidx = nth(1, sc)
    sc_chg = nth(2, sc)
    sc_rr = nth(3, sc)
    valtbl3 = (
        valtbl2
        if al_eq(sc, sc0)
        else (
            lambda vr3:
                (valtbl2 if (vr3 is None) else nth(0, vr3))
        )(xa_air_opt_rebuild_vt_loop(sc_blks, 0, al_len(sc_blks), {}, None, 0))
    )
    gv = xa_air_opt_gvn_jt_v(sc_blks, sc_blkidx, sc_rr, None, valtbl3, has_hnd, has_hcase, o2_p)
    tr1 = (
        xa_air_opt_l_jump_thread_core_opt(head(gv), has_hcase)
        if al_truthy(nth(2, gv))
        else cons(head(gv), None)
    )
    fd = xa_air_opt_l_fuse_diamonds_core(head(tr1), sc_blkidx, has_hnd, has_hcase)
    pr = xa_air_opt_prune_unreachable_with_rpo(
        head(fd),
        sc_blkidx,
        (None if (al_truthy(tail(tr1)) or al_truthy(tail(fd))) else nth(3, gv))
    )
    dr0 = xa_air_opt_dce_after_prune(pr, (has_hnd if al_truthy(has_hnd) else has_hcase))
    tr2 = (
        xa_air_opt_l_jump_thread_core_opt(head(dr0), has_hcase)
        if (al_truthy(tail(dr0)) and (al_truthy(tail(tr)) or al_truthy(tail(tr0)) or al_truthy(tail(tr1))))
        else cons(head(dr0), None)
    )
    pr2 = (
        xa_air_opt_prune_unreachable_with_rpo(head(tr2), nth(1, pr), None)
        if al_truthy(tail(tr2))
        else [head(dr0), nth(1, pr), None]
    )
    dr = cons(nth(0, pr2), al_or(tail(dr0), lambda: al_or(tail(tr2), lambda: nth(2, pr2))))
    pc = (
        xa_air_opt_l_post_dce_cascade(head(dr), nth(1, pr2), None, has_hnd, has_hcase, 2)
        if (al_truthy(o2_p) and
            al_truthy(nth(2, gv)) and
            al_truthy(tail(dr)) and
            al_truthy(xa_air_opt_l_can_cascade_p(head(dr), 1, al_len(head(dr)))))
        else [head(dr), nth(1, pr2), None]
    )
    cr = xa_air_opt_l_coalesce_blks(nth(0, pc), 0, al_len(nth(0, pc)), None, None)
    if (al_truthy(sr_chg) or
        al_truthy(tail(tr)) or
        al_truthy(tail(sp)) or
        al_truthy(tail(tr0)) or
        al_truthy(sc_chg) or
        al_truthy(nth(1, gv)) or
        al_truthy(tail(tr1)) or
        al_truthy(tail(fd)) or
        al_truthy(nth(2, pr)) or
        al_truthy(tail(dr)) or
        al_truthy(nth(2, pc))):
        nfn = xa_air_opt_rebuild_fn_bi(fn, head(cr), nth(1, pc))
        if (al_truthy(o2_p) and (al_truthy(sr_chg) or al_truthy(nth(2, gv)) or al_truthy(nth(2, pc)))):
            dfn = xa_air_opt_l_dom_prop_fn(nfn)
            if al_eq(dfn, nfn):
                return nfn
            else:
                return xa_air_opt_l_cfg_dce(dfn)
        else:
            return nfn
    elif al_truthy(tail(cr)):
        return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            head(cr),
            valtbl0,
            xa_air_fn_valord(fn),
            blkidx0,
            xa_air_fn_attrs(fn)
        )
    else:
        return fn

# Applies the per-function AIR-L optimization pipeline across a module's function list.
def xa_air_opt_l_fns_loop(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_l_fns_loop(tail(fns), cons(xa_air_opt_l_fn(head(fns)), acc))

# Public AIR-L module optimizer entry point: optimizes all functions and recomputes effect fixpoints.
def xa_air_opt_l_mod(lmod):
    if (not (pairp(lmod) and al_eq(head(lmod), sym("air-mod")))):
        return xa_air_err("xa-air-opt-l-mod: expected air-mod record")
    else:
        fns0 = xa_air_opt_kd_mod_pass(xa_air_mod_funcs(lmod), xa_air_mod_data(lmod))
        fns0b = xa_air_ptw_mod_pass_safe(xa_air_opt_l_fns_pre_loop(fns0, None), xa_air_mod_data(lmod))
        fns1 = xa_air_ptw_post_fns_data(fns0b, xa_air_mod_data(lmod))
        priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "privileged")
        fns = xa_air_l_fix_effects_opts(fns1, priv_p)
        return xa_air_ok(xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), fns, xa_air_mod_attrs(lmod)))

# Computes constant byte offset `k * sc + disp` when `idx` is a constant i64 and result fits signed 32-bit.
# local
def xa_air_opt_l_idx_const_disp(idx_op, sc_op, disp_op, ci64_m):
    kc = xa_air_opt_l_op_const_i64(idx_op, ci64_m)
    if ((kc is None) or (not al_eq(xa_air_v_op_tag(sc_op), sym("imm-i")))):
        return None
    else:
        k = tail(kc)
        sc = xa_air_v_op_arg1(sc_op)
        d = (0 if (disp_op is None) else (xa_air_v_op_arg1(disp_op) if al_eq(xa_air_v_op_tag(disp_op), sym("imm-i")) else None))
        if ((d is None) or
            (not numberp(k)) or
            (not numberp(sc)) or
            (not numberp(d)) or
            ((d > 0) and (k < 0)) or
            (k < -2147483648) or
            (k > 2147483647) or
            (sc < 1) or
            (sc > 8)):
            return None
        else:
            comb = ((k * sc) + d)
            if ((comb >= -2147483648) and (comb <= 2147483647)):
                return cons(True, comb)
            else:
                return None

# Folds `(l.loadx (type T) base (i k) (i sc) [(i d)])` to `(l.load (type T) base (i k*sc+d))`.
def xa_air_opt_l_fold_loadx_inst(dsts, args, facts, isrc, attrs, ci64_m):
    n = xa_list_len(args)
    if ((n < 4) or (n > 5) or (not al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")))):
        return None
    else:
        c = xa_air_opt_l_idx_const_disp(nth(2, args), nth(3, args), (nth(4, args) if al_num_eq(n, 5) else None), ci64_m)
        if (c is None):
            return None
        else:
            return xa_air_mk_inst(
                dsts,
                "l.load",
                [nth(0, args), nth(1, args), [sym("imm-i"), tail(c)]],
                facts,
                isrc,
                attrs
            )

# Folds `(l.storex (type T) base (i k) (i sc) [(i d)] val)` to `(l.store (type T) base (i k*sc+d) val)`.
def xa_air_opt_l_fold_storex_inst(args, facts, isrc, attrs, ci64_m):
    n = xa_list_len(args)
    if ((n < 5) or (n > 6) or (not al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type")))):
        return None
    else:
        c = xa_air_opt_l_idx_const_disp(nth(2, args), nth(3, args), (nth(4, args) if al_num_eq(n, 6) else None), ci64_m)
        val_op = (nth(5, args) if al_num_eq(n, 6) else nth(4, args))
        if (c is None):
            return None
        else:
            return xa_air_mk_inst(
                None,
                "l.store",
                [nth(0, args), nth(1, args), [sym("imm-i"), tail(c)], val_op],
                facts,
                isrc,
                attrs
            )

# Handles void instructions in `xa-air-opt-l-sr-insts`: tracks f64 box stores, folds const-idx `l.storex` -> `l.store`.
def xa_air_opt_l_sr_void_inst(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext, tmp_id, acc, chg, iop, iargs, ifacts, isrc, iattrs, ins, sub_chg, fit61_m, alloc_m, fstore_m):
    opstr = (iop if stringp(iop) else str(iop))
    nalloc = (
        map_put(({} if (alloc_m is None) else alloc_m), "__hcase__", True)
        if al_equal(opstr, "h.case")
        else alloc_m
    )
    nfstore = (xa_air_opt_l_update_fstore(iargs, valtbl, nalloc) if al_equal(opstr, "l.store") else (None if ((not (fstore_m is None)) and al_truthy(xa_air_opt_l_sr_kills_mem_p(ins))) else fstore_m))
    next = (ext if (al_eq(nfstore, fstore_m) and al_eq(nalloc, alloc_m)) else [fit61_m, nalloc, nfstore])
    sxf0 = (
        xa_air_opt_l_fold_storex_inst(iargs, ifacts, isrc, iattrs, ci64_m)
        if al_equal(opstr, "l.storex")
        else None
    )
    sxf = (
        xa_word_l_fold_storex_add(iargs, ifacts, isrc, iattrs, def_m)
        if ((sxf0 is None) and al_equal(opstr, "l.storex"))
        else sxf0
    )
    ins1 = (ins if (sxf is None) else sxf)
    schg1 = (sub_chg if al_truthy(sub_chg) else al_bool((not (sxf is None))))
    return xa_air_opt_l_sr_insts(
        insts,
        al_wrap((i + 1)),
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        cb1_m,
        not_b1_m,
        def_m,
        subst,
        next,
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, ins1, acc, chg, schg1),
        (chg if al_truthy(chg) else schg1)
    )

# Returns the logical complement key for an AIR-L integer comparison predicate key (`l.eq:`..`l.ugt:`), else nil.
# local
def xa_air_opt_gvn_neg_l_key(key):
    n = al_len(key)
    p5 = al_sub(key, 0, 5)
    p6 = (al_sub(key, 0, 6) if (n >= 6) else "")
    if al_equal(p5, "l.eq:"):
        return ("l.ne:" + al_sub(key, 5, n))
    elif al_equal(p5, "l.ne:"):
        return ("l.eq:" + al_sub(key, 5, n))
    elif al_equal(p5, "l.lt:"):
        return ("l.ge:" + al_sub(key, 5, n))
    elif al_equal(p5, "l.ge:"):
        return ("l.lt:" + al_sub(key, 5, n))
    elif al_equal(p5, "l.le:"):
        return ("l.gt:" + al_sub(key, 5, n))
    elif al_equal(p5, "l.gt:"):
        return ("l.le:" + al_sub(key, 5, n))
    elif al_equal(p6, "l.ult:"):
        return ("l.uge:" + al_sub(key, 6, n))
    elif al_equal(p6, "l.uge:"):
        return ("l.ult:" + al_sub(key, 6, n))
    elif al_equal(p6, "l.ule:"):
        return ("l.ugt:" + al_sub(key, 6, n))
    elif al_equal(p6, "l.ugt:"):
        return ("l.ule:" + al_sub(key, 6, n))
    else:
        return None

