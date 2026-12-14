# [Alien pure view (python) | 292 fns, 0 structs | 0 effectful]
# effects: pmap=3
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

# List of AIR identifiers, names, tokens, or verifier diagnostic messages.
type XaAirStrList = list[str]

# List of AIR integer block IDs or indices.
type XaAirIntList = list[int]

# String-to-string AIR lookup map alias.
type XaAirStrMap = dict[str, str]

# String-to-integer AIR index map alias (e.g., block-name to block-ID maps).
type XaAirIdMap = dict[str, int]

# String membership set alias for AIR passes.
type XaAirSet = dict[str, bool]

# Integer membership set alias for AIR CFG and verifier passes.
type XaAirIntSet = dict[int, bool]

# Pair of fixnum integers for AIR bounds and counts.
type XaAirIntPair = tuple[int, int]

# Tagged AIR parse/verify result pair: `(t . val)` on success, `(nil . msg)` on error.
type XaAirRes = tuple[Any, Any]

# Checked unary mapping function type for AIR list transformers.
type XaAirMapper[A, B] = Callable[[A], B]

# Wraps a successful AIR parse or verification result in a (t . value) pair.
def xa_air_ok(v) -> XaAirRes:
    return cons(True, v)

# Constructs a tagged AIR error result (nil . msg) for uniform failure propagation.
def xa_air_err(msg) -> XaAirRes:
    return cons(None, msg)

# Tests whether an AIR result pair represents an error (car is nil).
def xa_air_err_p(res: XaAirRes) -> bool:
    return al_bool((head(res) is None))

# Converts a Lisp list into a fixed-length vector, handling the empty-list case. Lists of up to 16 elements build the
# vector with one direct `vec` call: `apply` on the variadic `vec` walks the list twice and allocates twice.
def xa_air_list_to_vec(xs: list[Any]) -> list[Any]:
    if (xs is None):
        return []
    else:
        t1 = tail(xs)
        if (t1 is None):
            return [head(xs)]
        else:
            t2 = tail(t1)
            if (t2 is None):
                return [head(xs), head(t1)]
            else:
                t3 = tail(t2)
                if (t3 is None):
                    return [head(xs), head(t1), head(t2)]
                else:
                    t4 = tail(t3)
                    if (t4 is None):
                        return [head(xs), head(t1), head(t2), head(t3)]
                    else:
                        t5 = tail(t4)
                        if (t5 is None):
                            return [head(xs), head(t1), head(t2), head(t3), head(t4)]
                        else:
                            t6 = tail(t5)
                            if (t6 is None):
                                return [head(xs), head(t1), head(t2), head(t3), head(t4), head(t5)]
                            else:
                                t7 = tail(t6)
                                if (t7 is None):
                                    return [head(xs), head(t1), head(t2), head(t3), head(t4), head(t5), head(t6)]
                                elif (tail(t7) is None):
                                    return [head(xs), head(t1), head(t2), head(t3), head(t4), head(t5), head(t6), head(t7)]
                                else:
                                    return xa_air_list_to_vec_long(xs, tail(t7))

# xa-air-list-to-vec for a list of more than 8 elements (`t8`: the cell of its ninth): one direct `vec` call up to 16
# elements, `apply` beyond.
def xa_air_list_to_vec_long(xs: list[Any], t8) -> list[Any]:
    c1 = tail(xs)
    c2 = tail(c1)
    c3 = tail(c2)
    c4 = tail(c3)
    c5 = tail(c4)
    c6 = tail(c5)
    c7 = tail(c6)
    t9 = tail(t8)
    if (t9 is None):
        return [head(xs), head(c1), head(c2), head(c3), head(c4), head(c5), head(c6), head(c7), head(t8)]
    else:
        t10 = tail(t9)
        if (t10 is None):
            return [head(xs), head(c1), head(c2), head(c3), head(c4), head(c5), head(c6), head(c7), head(t8), head(t9)]
        else:
            t11 = tail(t10)
            if (t11 is None):
                return [
                    head(xs),
                    head(c1),
                    head(c2),
                    head(c3),
                    head(c4),
                    head(c5),
                    head(c6),
                    head(c7),
                    head(t8),
                    head(t9),
                    head(t10)
                ]
            else:
                t12 = tail(t11)
                if (t12 is None):
                    return [
                        head(xs),
                        head(c1),
                        head(c2),
                        head(c3),
                        head(c4),
                        head(c5),
                        head(c6),
                        head(c7),
                        head(t8),
                        head(t9),
                        head(t10),
                        head(t11)
                    ]
                else:
                    t13 = tail(t12)
                    if (t13 is None):
                        return [
                            head(xs),
                            head(c1),
                            head(c2),
                            head(c3),
                            head(c4),
                            head(c5),
                            head(c6),
                            head(c7),
                            head(t8),
                            head(t9),
                            head(t10),
                            head(t11),
                            head(t12)
                        ]
                    else:
                        t14 = tail(t13)
                        if (t14 is None):
                            return [
                                head(xs),
                                head(c1),
                                head(c2),
                                head(c3),
                                head(c4),
                                head(c5),
                                head(c6),
                                head(c7),
                                head(t8),
                                head(t9),
                                head(t10),
                                head(t11),
                                head(t12),
                                head(t13)
                            ]
                        else:
                            t15 = tail(t14)
                            if (t15 is None):
                                return [
                                    head(xs),
                                    head(c1),
                                    head(c2),
                                    head(c3),
                                    head(c4),
                                    head(c5),
                                    head(c6),
                                    head(c7),
                                    head(t8),
                                    head(t9),
                                    head(t10),
                                    head(t11),
                                    head(t12),
                                    head(t13),
                                    head(t14)
                                ]
                            elif (tail(t15) is None):
                                return [
                                    head(xs),
                                    head(c1),
                                    head(c2),
                                    head(c3),
                                    head(c4),
                                    head(c5),
                                    head(c6),
                                    head(c7),
                                    head(t8),
                                    head(t9),
                                    head(t10),
                                    head(t11),
                                    head(t12),
                                    head(t13),
                                    head(t14),
                                    head(t15)
                                ]
                            else:
                                return vec(*xs)

# Tail-recursively maps a unary function over a list into an accumulator, preserving order.
def xa_air_map_list_loop[A, B](f: XaAirMapper[A, B], xs: list[A], acc: list[B]) -> list[B]:
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_map_list_loop(f, tail(xs), cons(f(head(xs)), acc))

# Validates that an S-expression is nil-terminated rather than an improper dotted pair.
def xa_air_proper_list_p(xs) -> bool:
    if (xs is None):
        return True
    elif pairp(xs):
        return xa_air_proper_list_p(tail(xs))
    else:
        return None

# Normalizes a non-empty symbol or string into an AIR identifier string (downcasing strings).
def xa_air_ident_str(x):
    if symbolp(x):
        s = symbol_to_string(x)
        if (al_len(s) > 0):
            return s
        else:
            return None
    elif stringp(x):
        if (al_len(x) > 0):
            return string_downcase(x)
        else:
            return None
    else:
        return None

# Extracts a valid SSA value identifier, rejecting empty names and the reserved boolean t.
def xa_air_val_ident_str(x):
    s = xa_air_ident_str(x)
    if ((s is None) or al_equal(s, "t")):
        return None
    else:
        return s

# Formats a symbol name for canonical AIR printing, bar-escaping nil and t so they round-trip.
def xa_air_sym_repr(s) -> str:
    if (not stringp(s)):
        return xa_std_format_sexp(s)
    else:
        low = string_downcase(s)
        if (al_equal(low, "nil") or al_equal(low, "t")):
            return xa_std_sym_bar_esc(s, 0, al_len(s), ["|"])
        else:
            return xa_std_sym_repr(s)

# Tests whether an ASCII byte code is a valid hexadecimal digit (0-9, a-f, A-F).
def xa_air_hex_char_p(c: int) -> bool:
    return (
        (al_bool((c >= 48)) and al_bool((c <= 57))) or
        ((al_bool((c >= 97)) and al_bool((c <= 102))) or (al_bool((c >= 65)) and al_bool((c <= 70))))
    )

# Tail-recursively checks that all remaining characters from the given index are hex digits.
def xa_air_hex_digits_loop(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy(xa_air_hex_char_p(al_at(s, i))):
        return xa_air_hex_digits_loop(s, al_wrap((i + 1)), n)
    else:
        return None

# Recognizes #x... / #X... hexadecimal float bit-pattern immediates of 1 to 16 digits.
def xa_air_hex_imm_p(s: str) -> bool:
    n = al_len(s)
    if ((n < 3) or (n > 18)):
        return None
    else:
        c0 = al_at(s, 0)
        c1 = al_at(s, 1)
        if (al_num_eq(c0, 35) and (al_num_eq(c1, 120) or al_num_eq(c1, 88))):
            return xa_air_hex_digits_loop(s, 2, n)
        else:
            return None

# Tail-recursively accumulates string tokens separated by single spaces in reverse order.
def xa_air_join_sp_loop(xs: XaAirStrList, acc: XaAirStrList) -> str:
    if (xs is None):
        return xa_join_rev(acc)
    else:
        nxt = tail(xs)
        if (nxt is None):
            return xa_join_rev(cons(head(xs), acc))
        else:
            return xa_air_join_sp_loop(nxt, cons(" ", cons(head(xs), acc)))

# Joins a list of string tokens with single spaces for canonical AIR rendering.
def xa_air_join_sp(xs: XaAirStrList) -> str:
    if (xs is None):
        return ""
    else:
        return xa_air_join_sp_loop(xs, None)

# Module: (list 'air-mod name data funcs attrs)
def xa_air_mk_mod(name, data, funcs, attrs):
    return [sym("air-mod"), name, data, funcs, attrs]

# Extracts the module name string from an air-mod record.
def xa_air_mod_name(m):
    return nth(1, m)

# Extracts the list of static data definitions from an air-mod record.
def xa_air_mod_data(m):
    return nth(2, m)

# Extracts the list of air-fn function records from an air-mod record.
def xa_air_mod_funcs(m):
    return nth(3, m)

# Extracts the module-level attribute list from an air-mod record.
def xa_air_mod_attrs(m):
    return nth(3, (tail(m) if pairp(m) else None))

# Function: (list 'air-fn name params rets effects caps blocks valtbl valord blkidx attrs)
def xa_air_mk_fn(name, params, rets, effects, caps, blocks, valtbl, valord, blkidx, attrs):
    return [sym("air-fn"), name, params, rets, effects, caps, blocks, valtbl, valord, blkidx, attrs]

# Extracts the function symbol name from an air-fn record.
def xa_air_fn_name(f):
    return nth(1, f)

# Extracts the parameter specification list from an air-fn record.
def xa_air_fn_params(f):
    return nth(2, f)

# Extracts the declared return type list from an air-fn record.
def xa_air_fn_rets(f):
    return nth(3, f)

# Extracts the declared effect bitmask from an air-fn record.
def xa_air_fn_effects(f):
    return nth(3, (tail(f) if pairp(f) else None))

# Extracts the declared capability bitmask from an air-fn record.
def xa_air_fn_caps(f):
    t1 = (tail(f) if pairp(f) else None)
    t2 = (tail(t1) if pairp(t1) else None)
    return nth(3, t2)

# Extracts the ordered list of air-blk basic blocks from an air-fn record.
def xa_air_fn_blocks(f):
    t1 = (tail(f) if pairp(f) else None)
    t2 = (tail(t1) if pairp(t1) else None)
    t3 = (tail(t2) if pairp(t2) else None)
    return nth(3, t3)

# Extracts the SSA value table mapping names to type and definition metadata.
def xa_air_fn_valtbl(f):
    t1 = (tail(f) if pairp(f) else None)
    t2 = (tail(t1) if pairp(t1) else None)
    t3 = (tail(t2) if pairp(t2) else None)
    t4 = (tail(t3) if pairp(t3) else None)
    return nth(3, t4)

# Extracts the canonical definition-order list of SSA value names in a function.
def xa_air_fn_valord(f):
    t1 = (tail(f) if pairp(f) else None)
    t2 = (tail(t1) if pairp(t1) else None)
    t3 = (tail(t2) if pairp(t2) else None)
    t4 = (tail(t3) if pairp(t3) else None)
    t5 = (tail(t4) if pairp(t4) else None)
    return nth(3, t5)

# Extracts the block-name-to-index map used for fast CFG target lookups.
def xa_air_fn_blkidx(f):
    t1 = (tail(f) if pairp(f) else None)
    t2 = (tail(t1) if pairp(t1) else None)
    t3 = (tail(t2) if pairp(t2) else None)
    t4 = (tail(t3) if pairp(t3) else None)
    t5 = (tail(t4) if pairp(t4) else None)
    t6 = (tail(t5) if pairp(t5) else None)
    return nth(3, t6)

# Extracts the function-level attribute list from an air-fn record.
def xa_air_fn_attrs(f):
    t1 = (tail(f) if pairp(f) else None)
    t2 = (tail(t1) if pairp(t1) else None)
    t3 = (tail(t2) if pairp(t2) else None)
    t4 = (tail(t3) if pairp(t3) else None)
    t5 = (tail(t4) if pairp(t4) else None)
    t6 = (tail(t5) if pairp(t5) else None)
    t7 = (tail(t6) if pairp(t6) else None)
    return nth(3, t7)

# Block: `#('air-blk id name params insts term attrs)`, flat 7-slot vector (1 GC object vs 7 cons cells, O(1) reads).
def xa_air_mk_blk(id, name, params, insts, term, attrs):
    return [sym("air-blk"), id, name, params, insts, term, attrs]

# Extracts the numeric block index from an air-blk record.
def xa_air_blk_id(b):
    if vecp(b):
        return b[1]
    else:
        return nth(1, b)

# Extracts the label string from an air-blk record.
def xa_air_blk_name(b):
    if vecp(b):
        return b[2]
    else:
        return nth(2, b)

# Extracts the block-argument (SSA phi) parameter list from an air-blk record.
def xa_air_blk_params(b):
    if vecp(b):
        return b[3]
    else:
        return nth(3, b)

# Extracts the sequential air-inst instruction vector from an air-blk record.
def xa_air_blk_insts(b):
    if vecp(b):
        return b[4]
    else:
        return nth(3, (tail(b) if pairp(b) else None))

# Extracts the terminating air-term record that ends a basic block.
def xa_air_blk_term(b):
    if vecp(b):
        return b[5]
    else:
        t1 = (tail(b) if pairp(b) else None)
        t2 = (tail(t1) if pairp(t1) else None)
        return nth(3, t2)

# Extracts the block-level attribute list from an air-blk record.
def xa_air_blk_attrs(b):
    if vecp(b):
        return b[6]
    else:
        t1 = (tail(b) if pairp(b) else None)
        t2 = (tail(t1) if pairp(t1) else None)
        t3 = (tail(t2) if pairp(t2) else None)
        return nth(3, t3)

# Inst: `#('air-inst dsts op args facts src attrs)`, flat 7-slot vector (1 GC object vs 4-7 cons cells, O(1) reads).
def xa_air_mk_inst(dsts, op, args, facts, src, attrs):
    return [sym("air-inst"), dsts, op, args, facts, src, attrs]

# Extracts the list of (name type) SSA destinations defined by an instruction.
def xa_air_inst_dsts(ins):
    if vecp(ins):
        return ins[1]
    else:
        return nth(1, ins)

# Extracts the operation mnemonic string from an air-inst record.
def xa_air_inst_op(ins):
    if vecp(ins):
        return ins[2]
    else:
        return nth(2, ins)

# Extracts the parsed operand list from an air-inst record.
def xa_air_inst_args(ins):
    if vecp(ins):
        return ins[3]
    else:
        return nth(3, ins)

# Extracts the refinement facts attached to an instruction's result.
def xa_air_inst_facts(ins):
    if vecp(ins):
        return ins[4]
    else:
        return nth(3, (tail(ins) if pairp(ins) else None))

# Extracts the optional source-location span tag from an air-inst record.
def xa_air_inst_src(ins):
    if vecp(ins):
        return ins[5]
    else:
        t1 = (tail(ins) if pairp(ins) else None)
        t2 = (tail(t1) if pairp(t1) else None)
        return nth(3, t2)

# Extracts the trailing (key value) attribute alist from an air-inst record.
def xa_air_inst_attrs(ins):
    if vecp(ins):
        return ins[6]
    else:
        t1 = (tail(ins) if pairp(ins) else None)
        t2 = (tail(t1) if pairp(t1) else None)
        t3 = (tail(t2) if pairp(t2) else None)
        return nth(3, t3)

# Term: `#('air-term op args src attrs)`, flat 5-slot vector (1 GC object vs 3-5 cons cells, O(1) reads).
def xa_air_mk_term(op, args, src, attrs):
    return [sym("air-term"), op, args, src, attrs]

# Extracts the terminator mnemonic string from an air-term record.
def xa_air_term_op(tm):
    if vecp(tm):
        return tm[1]
    else:
        return nth(1, tm)

# Extracts the parsed operand and branch-target list from an air-term record.
def xa_air_term_args(tm):
    if vecp(tm):
        return tm[2]
    else:
        return nth(2, tm)

# Extracts the optional source-location span tag from an air-term record.
def xa_air_term_src(tm):
    if vecp(tm):
        return tm[3]
    else:
        return nth(3, tm)

# Extracts the trailing (key value) attribute alist from an air-term record.
def xa_air_term_attrs(tm):
    if vecp(tm):
        return tm[4]
    else:
        return nth(3, (tail(tm) if pairp(tm) else None))

# Maximum object byte size (32 KiB) eligible for young-generation nursery allocation.
def xa_air_young_max() -> int:
    return 32768

# Maps each AIR scalar type name to its byte width (0 for b1, -1 if unknown).
def xa_air_scalar_type_bytes(ty: str) -> int:
    if al_equal(ty, "val"):
        return 8
    elif al_equal(ty, "i64"):
        return 8
    elif al_equal(ty, "f64"):
        return 8
    elif al_equal(ty, "ptr"):
        return 8
    elif al_equal(ty, "i32"):
        return 4
    elif al_equal(ty, "f32"):
        return 4
    elif al_equal(ty, "i16"):
        return 2
    elif al_equal(ty, "i8"):
        return 1
    elif al_equal(ty, "b1"):
        return 0
    else:
        return -1

# Tests whether a scalar type is a valid SIMD vector lane element (i8..i64, f32, f64).
def xa_air_vec_elem_type_p(ty: str) -> bool:
    return (
        al_equal(ty, "i64") or
        (
            al_equal(ty, "i32") or
            (al_equal(ty, "i16") or (al_equal(ty, "i8") or (al_equal(ty, "f64") or al_equal(ty, "f32"))))
        )
    )

# Validates that an AIR type is a known scalar or a (vec elem lanes) with 1..65536 lanes.
def xa_air_type_valid_p(ty) -> bool:
    if stringp(ty):
        return al_bool((xa_air_scalar_type_bytes(ty) >= 0))
    elif (pairp(ty) and
        al_equal(head(ty), sym("vec")) and
        pairp(tail(ty)) and
        pairp(tail(tail(ty))) and
        (tail(tail(tail(ty))) is None)):
        elem = nth(1, ty)
        lanes = nth(2, ty)
        return (
            (
                (numberp(lanes) and (al_bool((lanes >= 1)) and al_bool((lanes <= 65536))))
                if al_truthy(xa_air_vec_elem_type_p(elem))
                else None
            )
            if stringp(elem)
            else None
        )
    else:
        return None

# Checks structural equality between two normalized AIR scalar or vector types.
def xa_air_type_eq_p(t1, t2) -> bool:
    if (stringp(t1) and stringp(t2)):
        return al_equal(t1, t2)
    elif (pairp(t1) and pairp(t2) and al_equal(head(t1), sym("vec")) and al_equal(head(t2), sym("vec"))):
        return (al_equal(nth(1, t1), nth(1, t2)) and al_equal(nth(2, t1), nth(2, t2)))
    else:
        return None

# Computes the total storage size in bytes for a scalar or SIMD vector AIR type.
def xa_air_type_bytes(ty) -> int:
    if stringp(ty):
        b = xa_air_scalar_type_bytes(ty)
        if (b >= 0):
            return b
        else:
            return 0
    elif (pairp(ty) and
        al_equal(head(ty), sym("vec")) and
        pairp(tail(ty)) and
        pairp(tail(tail(ty))) and
        (tail(tail(tail(ty))) is None)):
        eb = (xa_air_scalar_type_bytes(nth(1, ty)) if stringp(nth(1, ty)) else -1)
        lanes = nth(2, ty)
        if ((eb > 0) and numberp(lanes) and (lanes >= 1) and (lanes <= 65536)):
            return (eb * lanes)
        else:
            return 0
    else:
        return 0

# Maps a canonical AIR effect name (read..noreturn) to its single-bit mask value.
def xa_air_eff_bit(name: str) -> int:
    if al_equal(name, "read"):
        return 1
    elif al_equal(name, "write"):
        return 2
    elif al_equal(name, "alloc"):
        return 4
    elif al_equal(name, "move"):
        return 8
    elif al_equal(name, "hp"):
        return 16
    elif al_equal(name, "trap"):
        return 32
    elif al_equal(name, "div"):
        return 64
    elif al_equal(name, "sync"):
        return 128
    elif al_equal(name, "noreturn"):
        return 256
    else:
        return 0

# Decodes a 9-bit effect bitmask into its canonical ordered list of effect names.
def xa_air_eff_names(mask) -> XaAirStrList:
    if ((not numberp(mask)) or (mask < 0) or (mask > 511)):
        return None
    else:
        e8 = (["noreturn"] if (not al_equal((mask & 256), 0)) else None)
        e7 = (cons("sync", e8) if (not al_equal((mask & 128), 0)) else e8)
        e6 = (cons("div", e7) if (not al_equal((mask & 64), 0)) else e7)
        e5 = (cons("trap", e6) if (not al_equal((mask & 32), 0)) else e6)
        e4 = (cons("hp", e5) if (not al_equal((mask & 16), 0)) else e5)
        e3 = (cons("move", e4) if (not al_equal((mask & 8), 0)) else e4)
        e2 = (cons("alloc", e3) if (not al_equal((mask & 4), 0)) else e3)
        e1 = (cons("write", e2) if (not al_equal((mask & 2), 0)) else e2)
        if (not al_equal((mask & 1), 0)):
            return cons("read", e1)
        else:
            return e1

# Maps a capability name (io, fs-ro, fs-rw, fs, net, ..., ffi) to its bitmask value.
def xa_air_cap_bit(name: str) -> int:
    if al_equal(name, "io"):
        return 1
    elif al_equal(name, "fs-ro"):
        return 2
    elif al_equal(name, "fs-rw"):
        return 4
    elif al_equal(name, "fs"):
        return 6
    elif al_equal(name, "net"):
        return 8
    elif al_equal(name, "exec"):
        return 16
    elif al_equal(name, "actors"):
        return 32
    elif al_equal(name, "jit"):
        return 64
    elif al_equal(name, "try"):
        return 128
    elif al_equal(name, "dyn"):
        return 256
    elif al_equal(name, "ffi"):
        return 512
    elif al_equal(name, "io+ffi"):
        return 513
    elif al_equal(name, "io+fs-ro"):
        return 3
    elif al_equal(name, "io+fs-rw"):
        return 5
    else:
        return 0

# Decodes a 10-bit capability bitmask (0..1023) into its canonical ordered list of capability names.
def xa_air_cap_names(mask) -> XaAirStrList:
    if ((not numberp(mask)) or (mask < 0) or (mask > 1023)):
        return None
    else:
        c9 = (["ffi"] if (not al_equal((mask & 512), 0)) else None)
        c8 = (cons("dyn", c9) if (not al_equal((mask & 256), 0)) else c9)
        c7 = (cons("try", c8) if (not al_equal((mask & 128), 0)) else c8)
        c6 = (cons("jit", c7) if (not al_equal((mask & 64), 0)) else c7)
        c5 = (cons("actors", c6) if (not al_equal((mask & 32), 0)) else c6)
        c4 = (cons("exec", c5) if (not al_equal((mask & 16), 0)) else c5)
        c3 = (cons("net", c4) if (not al_equal((mask & 8), 0)) else c4)
        c2 = (cons("fs-rw", c3) if (not al_equal((mask & 4), 0)) else c3)
        c1 = (cons("fs-ro", c2) if (not al_equal((mask & 2), 0)) else c2)
        if (not al_equal((mask & 1), 0)):
            return cons("io", c1)
        else:
            return c1

# Checks whether required capabilities are permitted, treating fs-rw as implying fs-ro.
def xa_air_cap_allowed_p(req, allowed) -> bool:
    if ((not numberp(req)) or
        (not numberp(allowed)) or
        (req < 0) or
        (req > 1023) or
        (allowed < 0) or
        (allowed > 1023)):
        return None
    else:
        eff = ((allowed | 2) if (not al_equal((allowed & 4), 0)) else allowed)
        return al_equal((req & eff), req)

# Named target capability-deny bitmasks derived directly from canonical capability bits (io=1..ffi=512).
def xa_tgt_cap_deny_ios() -> int:
    return (xa_air_cap_bit("exec") | xa_air_cap_bit("jit"))

# Return the Windows x64 denied capability bitmask (!jit until W^X JIT support is added).
def xa_tgt_cap_deny_win64() -> int:
    return xa_air_cap_bit("jit")

# Return the Android NDK denied capability bitmask (!exec | !jit): app sandboxes forbid exec and W^X JIT pages, while
# actors run on Bionic pthreads (stock OS-thread actors and the --acr epoll green-actor runtime).
def xa_tgt_cap_deny_android() -> int:
    return (xa_air_cap_bit("exec") | xa_air_cap_bit("jit"))

# Reject capabilities without a runtime implementation on browser wasm32.
def xa_tgt_cap_deny_wasm_unknown() -> int:
    return (xa_air_cap_bit("try") | (xa_air_cap_bit("fs-ro") | (xa_air_cap_bit("fs-rw") | (xa_air_cap_bit("net") | (xa_air_cap_bit("exec") | (xa_air_cap_bit("actors") | xa_air_cap_bit("jit")))))))

# WASI implements stdio and clocks but not filesystem access or xa-try, so use the same deny mask.
def xa_tgt_cap_deny_wasm_wasi() -> int:
    return xa_tgt_cap_deny_wasm_unknown()

# Return the freestanding denied capability bitmask covering all 10 canonical capability bits (io=1..ffi=512).
def xa_tgt_cap_deny_freestanding() -> int:
    return 1023

# Lookup canonical target descriptor (name isa os obj-fmt sym-pfx macho-plat caps-deny impl-chain) or nil.
def xa_tgt_lookup(raw_name):
    if (not stringp(raw_name)):
        return None
    else:
        s = string_downcase(raw_name)
        if (al_equal(s, "x86-64-linux") or al_equal(s, "x86_64-linux") or al_equal(s, "x86-64")):
            return [
                "x86-64-linux",
                "x86-64",
                "linux",
                "elf64",
                "",
                0,
                0,
                ["x86-64-linux", "linux-glibc", "linux", "linux-kernel", "x86-64", "portable"]
            ]
        elif (al_equal(s, "aarch64-linux") or al_equal(s, "arm64-linux") or al_equal(s, "aarch64")):
            return [
                "aarch64-linux",
                "aarch64",
                "linux",
                "elf64",
                "",
                0,
                0,
                ["aarch64-linux", "linux-glibc", "linux", "linux-kernel", "aarch64", "portable"]
            ]
        elif (al_equal(s, "aarch64-apple-darwin") or
            al_equal(s, "arm64-apple-darwin") or
            al_equal(s, "arm64-macos") or
            al_equal(s, "aarch64-darwin")):
            return [
                "aarch64-apple-darwin",
                "aarch64",
                "darwin",
                "macho64",
                "_",
                1,
                0,
                ["aarch64-apple-darwin", "darwin", "apple", "aarch64", "portable"]
            ]
        elif (al_equal(s, "aarch64-apple-ios") or al_equal(s, "arm64-ios")):
            return [
                "aarch64-apple-ios",
                "aarch64",
                "ios",
                "macho64",
                "_",
                2,
                xa_tgt_cap_deny_ios(),
                ["aarch64-apple-ios", "ios", "apple", "aarch64", "portable"]
            ]
        elif (al_equal(s, "aarch64-apple-ios-sim") or al_equal(s, "arm64-ios-sim")):
            return [
                "aarch64-apple-ios-sim",
                "aarch64",
                "ios-sim",
                "macho64",
                "_",
                7,
                xa_tgt_cap_deny_ios(),
                ["aarch64-apple-ios-sim", "ios-sim", "ios", "apple", "aarch64", "portable"]
            ]
        elif (al_equal(s, "aarch64-linux-android") or
            al_equal(s, "aarch64-android") or
            al_equal(s, "arm64-android") or
            al_equal(s, "android-arm64")):
            return [
                "aarch64-linux-android",
                "aarch64",
                "android",
                "elf64",
                "",
                0,
                xa_tgt_cap_deny_android(),
                ["aarch64-linux-android", "android", "linux-kernel", "aarch64", "portable"]
            ]
        elif (al_equal(s, "x86-64-linux-android") or
            al_equal(s, "x86_64-linux-android") or
            al_equal(s, "android-x64")):
            return [
                "x86-64-linux-android",
                "x86-64",
                "android",
                "elf64",
                "",
                0,
                xa_tgt_cap_deny_android(),
                ["x86-64-linux-android", "android", "linux-kernel", "x86-64", "portable"]
            ]
        elif (al_equal(s, "x86-64-pc-windows-msvc") or
            al_equal(s, "x86_64-pc-windows-msvc") or
            al_equal(s, "x86-64-windows") or
            al_equal(s, "win64")):
            return [
                "x86-64-pc-windows-msvc",
                "x86-64",
                "windows",
                "coff64",
                "",
                0,
                xa_tgt_cap_deny_win64(),
                ["x86-64-pc-windows-msvc", "windows", "x86-64", "portable"]
            ]
        elif (al_equal(s, "wasm32-unknown-unknown") or al_equal(s, "wasm32") or al_equal(s, "wasm32-web")):
            return [
                "wasm32-unknown-unknown",
                "wasm32",
                "wasm",
                "wasm32",
                "",
                0,
                xa_tgt_cap_deny_wasm_unknown(),
                ["wasm32-unknown-unknown", "wasm32", "portable"]
            ]
        elif (al_equal(s, "wasm32-wasi") or al_equal(s, "wasm32-wasip1")):
            return [
                "wasm32-wasi",
                "wasm32",
                "wasi",
                "wasm32",
                "",
                0,
                xa_tgt_cap_deny_wasm_wasi(),
                ["wasm32-wasi", "wasi", "wasm32", "portable"]
            ]
        elif (al_equal(s, "x86-64-none") or
            al_equal(s, "x86_64-none") or
            al_equal(s, "x86_64-unknown-none") or
            al_equal(s, "x86-64-unknown-none") or
            al_equal(s, "x86_64-none-elf")):
            return [
                "x86-64-none",
                "x86-64",
                "none",
                "elf64",
                "",
                0,
                xa_tgt_cap_deny_freestanding(),
                ["x86-64-none", "freestanding", "x86-64", "portable"]
            ]
        elif (al_equal(s, "aarch64-none") or
            al_equal(s, "arm64-none") or
            al_equal(s, "aarch64-unknown-none") or
            al_equal(s, "aarch64-none-elf")):
            return [
                "aarch64-none",
                "aarch64",
                "none",
                "elf64",
                "",
                0,
                xa_tgt_cap_deny_freestanding(),
                ["aarch64-none", "freestanding", "aarch64", "portable"]
            ]
        else:
            return None

# Return the canonical triple name string of a target descriptor.
def xa_tgt_name(td):
    return nth(0, td)

# Return the ISA string ("x86-64", "aarch64", or "wasm32") of a target descriptor.
def xa_tgt_isa(td):
    return nth(1, td)

# Return the OS string ("linux", "darwin", "ios", "ios-sim", "android", "windows", "wasm", or "wasi").
def xa_tgt_os(td):
    return nth(2, td)

# Return the object format string ("elf64", "macho64", "coff64", or "wasm32") of a target descriptor.
def xa_tgt_obj_fmt(td):
    return nth(3, td)

# Return the C symbol prefix string ("" on Linux/Android/Win64/Wasm32, "_" on Apple).
def xa_tgt_sym_pfx(td):
    return nth(4, td)

# Return the bitmask of capabilities denied at compile time on this target.
def xa_tgt_caps_deny(td):
    return nth(6, td)

# Return the ordered (impl ...) fallback key chain for this target descriptor.
def xa_tgt_impl_chain(td):
    return nth(7, td)

# Return true when target descriptor represents any Apple OS (macOS, iOS, or iOS Simulator).
def xa_tgt_apple_p(td):
    return al_equal(nth(3, td), "macho64")

# Return true when target descriptor represents macOS (aarch64-apple-darwin).
def xa_tgt_darwin_p(td):
    return al_equal(nth(2, td), "darwin")

# Return true when target descriptor represents iOS device or iOS Simulator.
def xa_tgt_ios_p(td):
    return (al_equal(nth(2, td), "ios") or al_equal(nth(2, td), "ios-sim"))

# Return true when target descriptor represents pure GNU/static Linux (x86-64 or AArch64).
def xa_tgt_linux_p(td):
    return al_equal(nth(2, td), "linux")

# Return true when target descriptor represents Android NDK (aarch64 or x86-64).
def xa_tgt_android_p(td):
    return al_equal(nth(2, td), "android")

# Return true when target descriptor uses the Linux kernel ABI (Linux or Android).
def xa_tgt_linux_kernel_p(td):
    return al_or(xa_tgt_linux_p(td), lambda: xa_tgt_android_p(td))

# Return true when target descriptor represents Windows x64.
def xa_tgt_windows_p(td):
    return al_equal(nth(2, td), "windows")

# Return true when target descriptor uses the Windows x64 ABI.
def xa_tgt_win64_abi_p(td):
    return (xa_tgt_windows_p(td) if al_truthy(xa_tgt_x64_p(td)) else None)

# Return true when target impl-chain list contains tag string.
def xa_tgt_impl_has_p(xs, tag):
    if (xs is None):
        return None
    elif al_equal(head(xs), tag):
        return True
    else:
        return xa_tgt_impl_has_p(tail(xs), tag)

# Return true when x86-64 target pins r15 as TC instead of gs: (Win64, Android x64, or Linux --lib-tc=r15).
def xa_tgt_tc_r15_p(td):
    return al_or(
        xa_tgt_win64_abi_p(td),
        lambda: (
            al_or(xa_tgt_android_p(td), lambda: xa_tgt_impl_has_p(nth(7, td), "tc-r15"))
            if al_truthy(xa_tgt_x64_p(td))
            else None
        )
    )

# Return true when target descriptor uses the WebAssembly 32-bit ISA.
def xa_tgt_wasm_p(td):
    return al_equal(nth(1, td), "wasm32")

# Return true when target descriptor represents WASI Preview 1 (wasm32-wasi).
def xa_tgt_wasi_p(td):
    return al_equal(nth(2, td), "wasi")

# Return true when target descriptor emits PE/COFF x86-64 relocatable objects.
def xa_tgt_coff_p(td):
    return al_equal(nth(3, td), "coff64")

# Return true when target descriptor uses the x86-64 ISA.
def xa_tgt_x64_p(td):
    return al_equal(nth(1, td), "x86-64")

# Return true when target descriptor uses the AArch64 ISA.
def xa_tgt_a64_p(td):
    return al_equal(nth(1, td), "aarch64")

# Return true when target descriptor represents a freestanding bare-metal target (os = "none").
def xa_tgt_freestanding_p(td):
    return al_equal(nth(2, td), "none")

# Validates that a trap reason name belongs to the fixed set of AIR runtime traps.
def xa_air_trap_valid_p(name: str) -> bool:
    return (
        al_equal(name, "type") or
        (
            al_equal(name, "pair") or
            (
                al_equal(name, "int") or
                (
                    al_equal(name, "i64") or
                    (
                        al_equal(name, "bounds") or
                        (
                            al_equal(name, "div0") or
                            (
                                al_equal(name, "arity") or
                                (
                                    al_equal(name, "overflow") or
                                    (
                                        al_equal(name, "cap") or
                                        (
                                            al_equal(name, "stack") or
                                            (al_equal(name, "fuel") or (al_equal(name, "oom") or al_equal(name, "user")))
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

# Recognizes explicit hardware I/O orderings, which are valid only on l.fence.
def xa_air_io_ord_p(name) -> bool:
    return (al_equal(name, "io-acq") or (al_equal(name, "io-rel") or al_equal(name, "io-seq")))

# Recognizes the shared AIR ordering vocabulary; the verifier enforces per-op legality.
def xa_air_ord_valid_p(name) -> bool:
    return (
        True
        if al_equal(name, "rlx")
        else (
            True
            if al_equal(name, "acq")
            else (
                True
                if al_equal(name, "rel")
                else (
                    True
                    if al_equal(name, "acqrel")
                    else (True if al_equal(name, "sc") else xa_air_io_ord_p(name))
                )
            )
        )
    )

# Returns (list kind-num tag min-off max-off var-size-p) or nil
def xa_air_kind_info_lo(name):
    if al_equal(name, "bigint"):
        return [48, 6, -6, -1, True]
    elif al_equal(name, "cell"):
        return [40, 5, -5, 3, None]
    elif al_equal(name, "closure"):
        return [32, 4, -4, -1, True]
    elif al_equal(name, "ext-bytes"):
        return [64, 5, -5, 35, None]
    elif al_equal(name, "f32-vec"):
        return [88, 5, -5, -1, True]
    elif al_equal(name, "f64"):
        return [216, 5, -5, 3, None]
    elif al_equal(name, "f64-vec"):
        return [56, 5, -5, -1, True]
    elif al_equal(name, "future"):
        return [176, 5, -5, 11, None]
    elif al_equal(name, "hnode"):
        return [232, 5, -5, -1, True]
    elif al_equal(name, "i32-vec"):
        return [184, 5, -5, -1, True]
    elif al_equal(name, "i64-vec"):
        return [136, 5, -5, -1, True]
    elif al_equal(name, "map"):
        return [168, 5, -5, 11, None]
    elif al_equal(name, "mut-bytes"):
        return [96, 5, -5, 27, None]
    else:
        return None

# Upper lookup partition (pair..vec) mapping heap header kinds to (kind-num tag min-off max-off var-size-p).
def xa_air_kind_info_hi(name):
    if al_equal(name, "pair"):
        return [8, 1, -1, 15, None]
    elif al_equal(name, "pid"):
        return [72, 5, -5, 3, None]
    elif al_equal(name, "raw-f64-struct"):
        return [120, 5, -5, -1, True]
    elif al_equal(name, "raw-i64-struct"):
        return [152, 5, -5, -1, True]
    elif al_equal(name, "slice"):
        return [200, 5, -5, 19, None]
    elif al_equal(name, "strbuf"):
        return [208, 5, -5, -1, True]
    elif al_equal(name, "string"):
        return [16, 2, -2, -1, True]
    elif al_equal(name, "symbol"):
        return [24, 3, -3, 21, None]
    elif al_equal(name, "u8-vec"):
        return [248, 5, -5, -1, True]
    elif al_equal(name, "vec"):
        return [104, 5, -5, -1, True]
    else:
        return None

# Dispatches heap object header kind metadata lookup across the split alphabetical tables.
def xa_air_kind_info(name):
    if ((not stringp(name)) or al_num_eq(al_len(name), 0)):
        return None
    elif (al_at(name, 0) < 112):
        return xa_air_kind_info_lo(name)
    else:
        return xa_air_kind_info_hi(name)

# Returns (list off scanned-p) or nil
def xa_air_tc_slot_info_lo(name):
    if al_equal(name, "arena-base"):
        return [65488, None]
    elif al_equal(name, "arena-depth"):
        return [65496, None]
    elif al_equal(name, "arena-epoch"):
        return [70112, None]
    elif al_equal(name, "arena-epoch-gen"):
        return [70120, None]
    elif al_equal(name, "arena-epochs"):
        return [72192, None]
    elif al_equal(name, "arena-stack"):
        return [63424, None]
    elif al_equal(name, "base"):
        return [0, None]
    elif al_equal(name, "caps-mask"):
        return [496, None]
    elif al_equal(name, "catch-records"):
        return [8704, None]
    elif al_equal(name, "catch-top"):
        return [208, None]
    elif al_equal(name, "efw"):
        return [66560, None]
    elif al_equal(name, "equal-depth"):
        return [440, None]
    elif al_equal(name, "errbuf"):
        return [65536, None]
    elif al_equal(name, "extra-argc"):
        return [200, None]
    elif al_equal(name, "extra-args"):
        return [512, True]
    elif al_equal(name, "ext-bytes-live-cnt"):
        return [73752, None]
    elif al_equal(name, "ext-bytes-owner-id"):
        return [73728, None]
    elif al_equal(name, "ext-bytes-tab-cap"):
        return [73744, None]
    elif al_equal(name, "ext-bytes-tab-ptr"):
        return [73736, None]
    elif al_equal(name, "ffi-cleanup-top"):
        return [70064, None]
    elif al_equal(name, "ffi-depth"):
        return [70040, None]
    elif al_equal(name, "ffi-host-gs"):
        return [70032, None]
    elif al_equal(name, "ffi-last-err"):
        return [70048, None]
    elif al_equal(name, "ffi-saved-fp"):
        return [70056, None]
    elif al_equal(name, "ffi-saved-hl"):
        return [70024, None]
    elif al_equal(name, "ffi-saved-hp"):
        return [70016, None]
    elif al_equal(name, "ffi-tramp-prev"):
        return [70072, None]
    elif al_equal(name, "fmt-depth"):
        return [448, None]
    elif al_equal(name, "gc-bytes-alloc"):
        return [160, None]
    elif al_equal(name, "gc-bytes-live"):
        return [168, None]
    elif al_equal(name, "gc-major-cnt"):
        return [152, None]
    elif al_equal(name, "gc-minor-cnt"):
        return [144, None]
    else:
        return None

# Middle lookup partition (is-major..old-start) mapping TC slot names to (offset scanned-p).
def xa_air_tc_slot_info_mid(name):
    if al_equal(name, "is-major"):
        return [96, None]
    elif al_equal(name, "jit-chain"):
        return [400, True]
    elif al_equal(name, "jit-roots"):
        return [280, True]
    elif al_equal(name, "mv-count"):
        return [216, None]
    elif al_equal(name, "mv-marker"):
        return [224, None]
    elif al_equal(name, "mv-roots"):
        return [232, True]
    elif al_equal(name, "non-main"):
        return [272, None]
    elif al_equal(name, "nursery-end"):
        return [24, None]
    elif al_equal(name, "nursery-size"):
        return [32, None]
    elif al_equal(name, "nursery-start"):
        return [16, None]
    elif al_equal(name, "old-alt-end"):
        return [72, None]
    elif al_equal(name, "old-alt-start"):
        return [64, None]
    elif al_equal(name, "old-bump"):
        return [56, None]
    elif al_equal(name, "old-end"):
        return [48, None]
    elif al_equal(name, "old-start"):
        return [40, None]
    else:
        return None

# Upper lookup partition (remset-buf..weak-sym-head) mapping TC slot names to (offset scanned-p).
def xa_air_tc_slot_info_hi(name):
    if al_equal(name, "remset-buf"):
        return [120, None]
    elif al_equal(name, "remset-cap"):
        return [136, None]
    elif al_equal(name, "remset-count"):
        return [128, None]
    elif al_equal(name, "root-stash"):
        return [65480, True]
    elif al_equal(name, "sandbox"):
        return [320, None]
    elif al_equal(name, "sb-stack-limit"):
        return [65472, None]
    elif al_equal(name, "semi-size"):
        return [80, None]
    elif al_equal(name, "stack-limit"):
        return [504, None]
    elif al_equal(name, "thread-kind"):
        return [8, None]
    elif al_equal(name, "weak-sym-dirty"):
        return [112, None]
    elif al_equal(name, "weak-sym-head"):
        return [104, None]
    else:
        return None

# Dispatches thread-context (TC) slot metadata lookup by first character across three partitions.
def xa_air_tc_slot_info(name):
    if ((not stringp(name)) or al_num_eq(al_len(name), 0)):
        return None
    else:
        c0 = al_at(name, 0)
        if (c0 < 105):
            return xa_air_tc_slot_info_lo(name)
        elif (c0 < 114):
            return xa_air_tc_slot_info_mid(name)
        else:
            return xa_air_tc_slot_info_hi(name)

# Identifies the small set of TC slots accessible to non-privileged AIR code (extra-args and mv slots).
def xa_air_tc_slot_public_p(slot):
    return (
        al_equal(slot, "extra-args") or
        (
            al_equal(slot, "mv-roots") or
            (al_equal(slot, "extra-argc") or (al_equal(slot, "mv-count") or al_equal(slot, "mv-marker")))
        )
    )

# Returns the 64-bit word count of a named TC slot for bounds-checking indexed TC accesses.
def xa_air_tc_slot_qwords(slot):
    if al_equal(slot, "mv-roots"):
        return 4
    elif al_equal(slot, "extra-args"):
        return 1024
    elif al_equal(slot, "jit-roots"):
        return 2
    elif al_equal(slot, "sandbox"):
        return 10
    elif al_equal(slot, "catch-records"):
        return 6836
    elif al_equal(slot, "arena-stack"):
        return 256
    elif al_equal(slot, "arena-epochs"):
        return 64
    elif al_equal(slot, "errbuf"):
        return 128
    elif al_equal(slot, "efw"):
        return 8
    elif (not (xa_air_tc_slot_info(slot) is None)):
        return 1
    else:
        return 0

# Validates an atomic or structured AIR refinement fact (fix, kind, tag, range, len-of, len-is, len-class, etc.).
def xa_air_fact_valid_p(f):
    if stringp(f):
        return (
            al_equal(f, "fix") or
            (
                al_equal(f, "nonzero") or
                (
                    al_equal(f, "immutable") or
                    (
                        al_equal(f, "unique") or
                        (al_equal(f, "young") or (al_equal(f, "noescape") or al_equal(f, "nogc-imm")))
                    )
                )
            )
        )
    elif (pairp(f) and al_truthy(xa_air_proper_list_p(f))):
        hd = head(f)
        n = xa_list_len(f)
        if (al_equal(hd, "kind") and al_equal(n, 2)):
            return (
                stringp(nth(1, f)) and
                (al_equal(nth(1, f), "list") or al_bool((not (xa_air_kind_info(nth(1, f)) is None))))
            )
        elif (al_equal(hd, "tag") and al_equal(n, 2)):
            tg = nth(1, f)
            return (numberp(tg) and (al_bool((tg >= 0)) and al_bool((tg <= 7))))
        elif (al_equal(hd, "range") and al_equal(n, 3)):
            lo = nth(1, f)
            hi = nth(2, f)
            return (numberp(lo) and (numberp(hi) and al_bool((lo <= hi))))
        elif (al_equal(hd, "len-of") and al_equal(n, 2)):
            return (stringp(nth(1, f)) and al_bool((al_len(nth(1, f)) > 0)))
        elif (al_equal(hd, "len-is") and al_equal(n, 2)):
            k = nth(1, f)
            return (
                numberp(k) and
                (al_bool((f64p(k) is None)) and (al_bool((k >= 0)) and al_bool((k <= 1048576))))
            )
        elif (al_equal(hd, "len-class") and al_equal(n, 2)):
            return (stringp(nth(1, f)) and al_bool((al_len(nth(1, f)) > 0)))
        elif (al_equal(hd, "len-lin") and (n >= 2) and (n <= 6)):
            return xa_air_fact_len_lin_ok_p(nth(1, f), tail(tail(f)))
        elif (al_equal(hd, "shape") and al_equal(n, 2)):
            return (stringp(nth(1, f)) and al_bool((al_len(nth(1, f)) > 0)))
        else:
            return None
    else:
        return None

# True for one `(C P)` term of a `len-lin` fact: integer coefficient `1 <= C <= 2^16` over a named peer `P`.
def xa_air_fact_len_lin_term_ok_p(tm):
    return (
        (
            (
                (
                    lambda c, p:
                        (
                            numberp(c) and
                            (
                                al_bool((f64p(c) is None)) and
                                (al_bool((c >= 1)) and (al_bool((c <= 65536)) and (stringp(p) and al_bool((al_len(p) > 0)))))
                            )
                        )
                )(nth(0, tm), nth(1, tm))
                if al_num_eq(xa_list_len(tm), 2)
                else None
            )
            if al_truthy(xa_air_proper_list_p(tm))
            else None
        )
        if pairp(tm)
        else None
    )

# Validates the `len-lin` schema of Section 7.2: integer `K` with `|K| < 2^40` (`K >= 0` without terms) and
# 0..4 well-formed peer terms.
def xa_air_fact_len_lin_ok_p(k, terms):
    return (
        (
            (
                (
                    (
                        (xa_air_fact_len_lin_terms_ok_p(terms) if (xa_list_len(terms) <= 4) else None)
                        if (pairp(terms) or (k >= 0))
                        else None
                    )
                    if (k > -1099511627776)
                    else None
                )
                if (k < 1099511627776)
                else None
            )
            if (f64p(k) is None)
            else None
        )
        if numberp(k)
        else None
    )

# True when every element of a proper `len-lin` term list passes `xa-air-fact-len-lin-term-ok-p`.
def xa_air_fact_len_lin_terms_ok_p(terms):
    if (terms is None):
        return True
    elif (not pairp(terms)):
        return None
    elif al_truthy(xa_air_fact_len_lin_term_ok_p(head(terms))):
        return xa_air_fact_len_lin_terms_ok_p(tail(terms))
    else:
        return None

# True for a valid fact that names another value of the same function (`len-of`, `len-lin` with peer terms);
# such facts must be dropped or renamed whenever their carrier is copied out of that function.
def xa_air_fact_peer_p(f):
    return (
        (
            (al_equal(head(f), "len-of") or (al_equal(head(f), "len-lin") and pairp(tail(tail(f)))))
            if al_truthy(xa_air_fact_valid_p(f))
            else None
        )
        if pairp(f)
        else None
    )

# Tests whether a valid AIR fact is dynamically checkable at runtime vs. static ownership metadata.
def xa_air_fact_dyn_p(f):
    if (not al_truthy(xa_air_fact_valid_p(f))):
        return None
    elif stringp(f):
        return (al_equal(f, "fix") or al_equal(f, "nonzero"))
    elif (al_equal(head(f), "len-is") or al_equal(head(f), "len-class") or al_equal(head(f), "len-lin")):
        return None
    elif al_equal(head(f), "shape"):
        return True
    else:
        return True

# Operation metadata table for AIR-H fixnum arithmetic, bitwise, and comparison ops (h.fx.*).
def xa_air_op_info_h_fx(op):
    if al_equal(op, "h.fx.add"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.sub"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.mul"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.div"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.mod"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.and"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.or"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.xor"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.shl"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.shr"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.eq"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.lt"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.le"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.gt"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.fx.ge"):
        return ["h", "op", 2, 2, 32, 0]
    else:
        return None

# Operation metadata table for AIR-H h.c* ops (constants, checks, pairs, closures, catches, cases).
def xa_air_op_info_h_c(op):
    if al_equal(op, "h.const"):
        return ["h", "op", 1, 1, 0, 0]
    elif al_equal(op, "h.check"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.cons"):
        return ["h", "op", 2, 2, 28, 17]
    elif al_equal(op, "h.car"):
        return ["h", "op", 1, 1, 33, 16]
    elif al_equal(op, "h.cdr"):
        return ["h", "op", 1, 1, 33, 16]
    elif al_equal(op, "h.clo.new"):
        return ["h", "op", 1, -1, 28, 17]
    elif al_equal(op, "h.catch.enter"):
        return ["h", "op", 1, 1, 56, 128]
    elif al_equal(op, "h.catch.exit"):
        return ["h", "op", 0, -1, 24, 273]
    elif al_equal(op, "h.catch-ret"):
        return ["h", "term", 0, -1, 280, 17]
    elif al_equal(op, "h.case"):
        return ["h", "op", 2, -1, 32, 0]
    else:
        return None

# Operation metadata table for AIR-H h.a*..h.m* ops (generic arithmetic, arenas, f64 box, maps, mv-call).
def xa_air_op_info_h_am(op):
    if al_equal(op, "h.add"):
        return ["h", "op", 2, 2, 60, 17]
    elif al_equal(op, "h.arena.enter"):
        return ["h", "op", 0, 0, 48, 32]
    elif al_equal(op, "h.arena.exit"):
        return ["h", "op", 1, -1, 60, 65]
    elif al_equal(op, "h.div"):
        return ["h", "op", 2, 2, 60, 17]
    elif al_equal(op, "h.eq"):
        return ["h", "op", 2, 2, 0, 0]
    elif al_equal(op, "h.equal"):
        return ["h", "op", 2, 2, 1, 16]
    elif al_equal(op, "h.f64.box"):
        return ["h", "op", 1, 1, 28, 17]
    elif al_equal(op, "h.f64.unbox"):
        return ["h", "op", 1, 1, 32, 0]
    elif al_equal(op, "h.fuel"):
        return ["h", "op", 0, 1, 32, 16]
    elif al_equal(op, "h.ge"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.gt"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.is"):
        return ["h", "op", 2, 2, 0, 0]
    elif al_equal(op, "h.le"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.lt"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.mul"):
        return ["h", "op", 2, 2, 60, 17]
    elif al_equal(op, "h.mod"):
        return ["h", "op", 2, 2, 60, 17]
    elif al_equal(op, "h.map.get"):
        return ["h", "op", 2, 2, 33, 16]
    elif al_equal(op, "h.map.put"):
        return ["h", "op", 3, 3, 60, 17]
    elif al_equal(op, "h.map.put.reuse"):
        return ["h", "op", 3, 3, 62, 19]
    elif al_equal(op, "h.mv.call"):
        return ["h", "op", 1, -1, 127, 17]
    else:
        return None

# Operation metadata table for AIR-H h.n*..h.z* ops (predicates, refinement, strings, structs, vectors).
def xa_air_op_info_h_nz(op):
    if al_equal(op, "h.null?"):
        return ["h", "op", 1, 1, 0, 0]
    elif al_equal(op, "h.num.eq"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.ne"):
        return ["h", "op", 2, 2, 0, 0]
    elif al_equal(op, "h.refine"):
        return ["h", "op", 2, 2, 0, 4]
    elif al_equal(op, "h.rev.reuse"):
        return ["h", "op", 1, 2, 62, 19]
    elif al_equal(op, "h.sub"):
        return ["h", "op", 2, 2, 60, 17]
    elif al_equal(op, "h.str.len"):
        return ["h", "op", 1, 1, 32, 0]
    elif al_equal(op, "h.str.byte"):
        return ["h", "op", 2, 2, 32, 0]
    elif al_equal(op, "h.str.cat"):
        return ["h", "op", 2, -1, 60, 17]
    elif al_equal(op, "h.struct.new"):
        return ["h", "op", 1, -1, 60, 17]
    elif al_equal(op, "h.struct.get"):
        return ["h", "op", 2, 3, 32, 0]
    elif al_equal(op, "h.vec.new"):
        return ["h", "op", 0, -1, 60, 17]
    elif al_equal(op, "h.vec.ref"):
        return ["h", "op", 2, 2, 33, 16]
    elif al_equal(op, "h.vec.len"):
        return ["h", "op", 1, 1, 32, 0]
    elif al_equal(op, "h.vec.set"):
        return ["h", "op", 3, 3, 60, 17]
    elif al_equal(op, "h.vec.set.reuse"):
        return ["h", "op", 3, 3, 62, 19]
    else:
        return None

# Dispatches AIR-H operation descriptor lookup by prefix character to keep Stage-0 cond chains shallow.
def xa_air_op_info_h(op):
    if ((al_len(op) < 3) or (not al_num_eq(al_at(op, 1), 46))):
        return None
    else:
        c2 = al_at(op, 2)
        if al_num_eq(c2, 99):
            return xa_air_op_info_h_c(op)
        elif al_num_eq(c2, 102):
            if ((al_len(op) >= 4) and al_num_eq(al_at(op, 3), 120)):
                return xa_air_op_info_h_fx(op)
            else:
                return xa_air_op_info_h_am(op)
        elif (c2 <= 109):
            return xa_air_op_info_h_am(op)
        else:
            return xa_air_op_info_h_nz(op)

# Operation metadata table for AIR-L l.a*..l.e* ops (integer arithmetic, alloc, bitcasts, CAS, casts).
def xa_air_op_info_l_ae(op):
    if al_equal(op, "l.add"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.add.ovf"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.add.c"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.and"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.alloc"):
        return ["l", "op", 2, 2, 28, 17]
    elif al_equal(op, "l.alloc.fill"):
        return ["l", "op", 3, 3, 28, 17]
    elif al_equal(op, "l.addr"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.alloca"):
        return ["l", "op", 1, 1, 0, 1024]
    elif al_equal(op, "l.bitcast"):
        return ["l", "op", 1, 2, 0, 0]
    elif al_equal(op, "l.bswap"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.cas"):
        return ["l", "op", 5, 5, 131, 24]
    elif al_equal(op, "l.clz"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.ctz"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.cycles"):
        return ["l", "op", 0, 0, 129, 528]
    elif al_equal(op, "l.clo.self"):
        return ["l", "op", 0, 0, 0, 0]
    elif al_equal(op, "l.cpu.has"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.cvt.i64.f64"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.cvt.f64.i64"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.cvt.f32.f64"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.cvt.f64.f32"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.eq"):
        return ["l", "op", 2, 2, 0, 0]
    else:
        return None

# Operation metadata table for AIR-L l.f*..l.l* ops (floats, fences, heap/frame pointers, loads).
def xa_air_op_info_l_fl(op):
    if al_equal(op, "l.fadd"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.fsub"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.fmul"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.fdiv"):
        return ["l", "op", 2, 2, 0, 0]
    elif (al_equal(op, "l.fsqrt") or
        al_equal(op, "l.ffloor") or
        al_equal(op, "l.fceil") or
        al_equal(op, "l.ftrunc")):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.fma"):
        return ["l", "op", 3, 3, 0, 0]
    elif al_equal(op, "l.fmsub"):
        return ["l", "op", 3, 3, 0, 0]
    elif al_equal(op, "l.f16.widen"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.f16.narrow"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.fcmp"):
        return ["l", "op", 2, 3, 0, 0]
    elif al_equal(op, "l.fmin"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.fmax"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.fence"):
        return ["l", "op", 0, 1, 128, 24]
    elif al_equal(op, "l.fp.get"):
        return ["l", "op", 0, 0, 1, 1040]
    elif al_equal(op, "l.fix.word"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.ge"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.gt"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.hp.get"):
        return ["l", "op", 0, 0, 1, 1040]
    elif al_equal(op, "l.hp.set"):
        return ["l", "op", 1, 1, 16, 1040]
    elif al_equal(op, "l.hl.get"):
        return ["l", "op", 0, 0, 1, 1040]
    elif al_equal(op, "l.hl.set"):
        return ["l", "op", 1, 1, 16, 1040]
    elif al_equal(op, "l.i64.to.ptr"):
        return ["l", "op", 1, 1, 0, 1024]
    elif al_equal(op, "l.icache.flush"):
        return ["l", "op", 2, 2, 128, 1024]
    elif al_equal(op, "l.isa"):
        return ["l", "op", 0, 4, 131, 1552]
    elif al_equal(op, "l.le"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.lt"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.load"):
        return ["l", "op", 3, 3, 1, 16]
    elif al_equal(op, "l.load.imm"):
        return ["l", "op", 3, 3, 0, 0]
    elif al_equal(op, "l.load.vol"):
        return ["l", "op", 3, 3, 129, 528]
    elif al_equal(op, "l.loadx"):
        return ["l", "op", 4, 5, 1, 16]
    elif al_equal(op, "l.load.acq"):
        return ["l", "op", 3, 3, 129, 24]
    elif al_equal(op, "l.load.sc"):
        return ["l", "op", 3, 3, 129, 24]
    else:
        return None

# Operation metadata table for AIR-L l.m*..l.p* ops (memcpy/memset, multiply, bitwise, raw pointer math).
def xa_air_op_info_l_mp(op):
    if al_equal(op, "l.memcpy"):
        return ["l", "op", 3, 3, 3, 16]
    elif al_equal(op, "l.memset"):
        return ["l", "op", 3, 3, 2, 16]
    elif al_equal(op, "l.mul"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.mul.ovf"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.mulh"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.ne"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.neg"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.not"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.or"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.popcnt"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.ptr.to.i64"):
        return ["l", "op", 1, 1, 0, 1024]
    elif al_equal(op, "l.ptr.add"):
        return ["l", "op", 2, 2, 0, 1024]
    else:
        return None

# Operation metadata table for AIR-L l.r*..l.s* ops (shifts, signed div/rem, select, stores, syscalls).
def xa_air_op_info_l_rs(op):
    if al_equal(op, "l.rotr32"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.sar"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.sdiv"):
        return ["l", "op", 2, 2, 32, 0]
    elif al_equal(op, "l.select"):
        return ["l", "op", 3, 3, 0, 0]
    elif al_equal(op, "l.sext"):
        return ["l", "op", 1, 2, 0, 0]
    elif al_equal(op, "l.shl"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.shr"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.spin-hint"):
        return ["l", "op", 0, 0, 128, 24]
    elif al_equal(op, "l.srem"):
        return ["l", "op", 2, 2, 32, 0]
    elif al_equal(op, "l.store"):
        return ["l", "op", 4, 4, 2, 16]
    elif al_equal(op, "l.store.vol"):
        return ["l", "op", 4, 4, 130, 528]
    elif al_equal(op, "l.storex"):
        return ["l", "op", 5, 6, 2, 16]
    elif al_equal(op, "l.store.wb"):
        return ["l", "op", 3, 4, 2, 16]
    elif al_equal(op, "l.store.rel"):
        return ["l", "op", 4, 4, 130, 24]
    elif al_equal(op, "l.store.sc"):
        return ["l", "op", 4, 4, 130, 24]
    elif al_equal(op, "l.sub"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.sub.ovf"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.sub.c"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.sym.addr"):
        return ["l", "op", 1, 1, 0, 1024]
    elif al_equal(op, "l.sys"):
        return ["l", "op", 1, 7, 227, 16]
    else:
        return None

# Operation metadata table for AIR-L l.t*..l.z* ops (tagging, TC access, unsigned div/rem, atomics, casts).
def xa_air_op_info_l_tz(op):
    if al_equal(op, "l.tag"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.tc.load"):
        return ["l", "op", 1, 3, 1, 16]
    elif al_equal(op, "l.tc.store"):
        return ["l", "op", 2, 4, 2, 16]
    elif al_equal(op, "l.trunc"):
        return ["l", "op", 1, 2, 0, 0]
    elif al_equal(op, "l.udiv"):
        return ["l", "op", 2, 2, 32, 0]
    elif al_equal(op, "l.uge"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.ugt"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.ule"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.ult"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.umulh"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.urem"):
        return ["l", "op", 2, 2, 32, 0]
    elif al_equal(op, "l.val.bits"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "l.val.from.i64"):
        return ["l", "op", 1, 1, 0, 1024]
    elif al_equal(op, "l.xadd"):
        return ["l", "op", 4, 4, 131, 24]
    elif al_equal(op, "l.xchg"):
        return ["l", "op", 4, 4, 131, 24]
    elif al_equal(op, "l.xor"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "l.zext"):
        return ["l", "op", 1, 2, 0, 0]
    else:
        return None

# Dispatches AIR-L operation descriptor lookup across the five alphabetical sub-tables.
def xa_air_op_info_l(op):
    if ((al_len(op) < 3) or (not al_num_eq(al_at(op, 1), 46))):
        return None
    else:
        c2 = al_at(op, 2)
        if (c2 <= 101):
            return xa_air_op_info_l_ae(op)
        elif (c2 <= 108):
            return xa_air_op_info_l_fl(op)
        elif (c2 <= 112):
            return xa_air_op_info_l_mp(op)
        elif (c2 <= 115):
            return xa_air_op_info_l_rs(op)
        else:
            return xa_air_op_info_l_tz(op)

# Operation metadata table for AIR-L SIMD vector ops (v.*). `v.widen` widens the low lanes of a vector to
# double-width lanes (f32 -> f64 exactly, i32 -> i64 sign-extended); `v.or` is the lane-wise bitwise OR; `v.extract` reads lane k (scalar type) or the k-th narrower sub-vector (vector type);
# `v.div` / `v.sqrt` are the lane-wise IEEE-754 `(vec f64 2)` (or x86-64 `(vec f64 4)`) quotient and square root (each
# lane exactly `l.fdiv` / `l.fsqrt`); `v.zeroupper` marks the end of a 256-bit region (x86-64 `vzeroupper`, a no-op elsewhere).
# `v.sdot` accumulates signed i16/i8 dot products in i32 lanes; FP16 conversions have separate width and lane rules.
def xa_air_op_info_v(op):
    if al_equal(op, "v.load"):
        return ["l", "op", 3, 3, 1, 16]
    elif al_equal(op, "v.store"):
        return ["l", "op", 4, 4, 2, 16]
    elif al_equal(op, "v.add"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "v.sub"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "v.mul"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "v.div"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "v.sqrt"):
        return ["l", "op", 1, 1, 0, 0]
    elif al_equal(op, "v.min"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "v.max"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "v.or"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "v.and"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "v.xor"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "v.fma"):
        return ["l", "op", 3, 3, 0, 0]
    elif al_equal(op, "v.sdot"):
        return ["l", "op", 3, 3, 0, 0]
    elif al_equal(op, "v.f16.widen"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "v.f16.narrow"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "v.broadcast"):
        return ["l", "op", 1, 2, 0, 0]
    elif al_equal(op, "v.pack"):
        return ["l", "op", 3, 3, 0, 0]
    elif al_equal(op, "v.packh"):
        return ["l", "op", 3, 3, 0, 0]
    elif al_equal(op, "v.cmpeq"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "v.cmpgt"):
        return ["l", "op", 2, 2, 0, 0]
    elif al_equal(op, "v.movemask"):
        return ["l", "op", 1, 2, 0, 0]
    elif al_equal(op, "v.reduce"):
        return ["l", "op", 1, 3, 0, 0]
    elif al_equal(op, "v.widen"):
        return ["l", "op", 1, 2, 0, 0]
    elif al_equal(op, "v.extract"):
        return ["l", "op", 3, 3, 0, 0]
    elif al_equal(op, "v.zeroupper"):
        return ["l", "op", 0, 0, 128, 0]
    else:
        return None

# Operation metadata table for direct, unboxed, closure, runtime, and external C call instructions.
def xa_air_op_info_call(op):
    if al_equal(op, "call"):
        return ["both", "op", 1, -1, 127, 17]
    elif al_equal(op, "call.u"):
        return ["both", "op", 1, -1, 127, 17]
    elif al_equal(op, "call.clo"):
        return ["both", "op", 1, -1, 127, 17]
    elif al_equal(op, "call.rt"):
        return ["both", "op", 1, -1, 127, 17]
    elif al_equal(op, "call.ext"):
        return ["l", "op", 2, -1, 127, 1041]
    elif al_equal(op, "call.ext.raw"):
        return ["l", "op", 2, -1, 35, 1040]
    else:
        return None

# Operation metadata table for all AIR block terminators (jump, br, switch, ret, tailcalls, trap, etc.).
def xa_air_op_info_term(op):
    if al_equal(op, "jump"):
        return ["both", "term", 1, -1, 0, 0]
    elif al_equal(op, "br"):
        return ["both", "term", 3, 3, 0, 0]
    elif al_equal(op, "switch"):
        return ["both", "term", 2, -1, 0, 0]
    elif al_equal(op, "ret"):
        return ["both", "term", 0, -1, 0, 0]
    elif al_equal(op, "tailcall"):
        return ["both", "term", 1, -1, 127, 16]
    elif al_equal(op, "tailcall.u"):
        return ["both", "term", 1, -1, 127, 16]
    elif al_equal(op, "tailcall.clo"):
        return ["both", "term", 1, -1, 127, 16]
    elif al_equal(op, "tailcall.rt"):
        return ["both", "term", 1, -1, 127, 16]
    elif al_equal(op, "h.catch-ret"):
        return ["h", "term", 0, -1, 280, 17]
    elif al_equal(op, "trap"):
        return ["both", "term", 1, -1, 288, 16]
    elif al_equal(op, "unreachable"):
        return ["both", "term", 0, 0, 256, 0]
    else:
        return None

# Top-level operation table lookup returning (level cat min-args max-args eff-mask flags) for any opcode.
def xa_air_op_info(op):
    if ((not stringp(op)) or al_num_eq(al_len(op), 0)):
        return None
    else:
        c0 = al_at(op, 0)
        if al_num_eq(c0, 104):
            return xa_air_op_info_h(op)
        elif al_num_eq(c0, 108):
            return xa_air_op_info_l(op)
        elif al_num_eq(c0, 118):
            return xa_air_op_info_v(op)
        elif al_num_eq(c0, 99):
            return xa_air_op_info_call(op)
        else:
            return xa_air_op_info_term(op)

# Formats a verifier diagnostic prefixed with [AIR verify], function name, optional block, and src span.
def xa_air_v_err_fmt(fn_name, blk_name, src, msg: str) -> str:
    p0 = ("[AIR verify] " + str(fn_name))
    p1 = (p0 if (blk_name is None) else xa_cat4(p0, " (", str(blk_name), ")"))
    spos = (src if numberp(src) else (src[1] if (vecp(src) and (al_len(src) >= 2) and al_eq(src[0], sym("inl"))) else src))
    p2 = (p1 if (spos is None) else xa_cat4(p1, " (src ", str(spos), ")"))
    return xa_cat3(p2, ": ", msg)

# Prepends a formatted AIR verifier diagnostic message to the accumulated error list.
def xa_air_v_push_err(errs: XaAirStrList, fn_name, blk_name, src, msg: str) -> XaAirStrList:
    return cons(xa_air_v_err_fmt(fn_name, blk_name, src, msg), errs)

# Returns the number of basic blocks whether stored as a vector or a plain list.
def xa_air_v_nblks(blocks) -> int:
    if vecp(blocks):
        return al_len(blocks)
    else:
        return xa_list_len(blocks)

# Indexes the i-th basic block in the compiler's vector representation or in a list fixture.
def xa_air_v_blk_at(blocks, i: int):
    if pairp(blocks):
        return nth(i, blocks)
    elif (blocks is None):
        return None
    else:
        return al_vec_ref(blocks, i)

# Returns the instruction count of a block whether stored as a vector or a list.
def xa_air_v_ninsts(insts) -> int:
    if vecp(insts):
        return al_len(insts)
    else:
        return xa_list_len(insts)

# Indexes the i-th instruction in the compiler's vector representation or in a list fixture.
def xa_air_v_inst_at(insts, i: int):
    if pairp(insts):
        return nth(i, insts)
    elif (insts is None):
        return None
    else:
        return al_vec_ref(insts, i)

# Safely extracts the SSA name from a (name type [facts]) parameter entry.
def xa_air_v_param_name(p):
    if pairp(p):
        return head(p)
    else:
        return None

# Safely extracts the AIR type from a parameter entry.
def xa_air_v_param_type(p):
    if (pairp(p) and pairp(tail(p))):
        return nth(1, p)
    else:
        return None

# Safely extracts the refinement fact list from a parameter entry.
def xa_air_v_param_facts(p):
    if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p)))):
        return nth(2, p)
    else:
        return None

# Safely extracts the SSA variable name from a (name type) instruction destination.
def xa_air_v_dst_name(d):
    if pairp(d):
        return head(d)
    else:
        return None

# Safely extracts the leading tag symbol (var, imm-i, blk-ref, etc.) from a parsed operand.
def xa_air_v_op_tag(op):
    if pairp(op):
        return head(op)
    else:
        return None

# Reads the first payload field, returning nil on a short or malformed operand (inline cadr, zero `rt_b_nth` call).
def xa_air_v_op_arg1(op):
    if pairp(op):
        d = tail(op)
        if pairp(d):
            return head(d)
        else:
            return None
    else:
        return None

# Reads the second payload field, returning nil on a short or malformed operand (inline caddr, zero `rt_b_nth` call).
def xa_air_v_op_arg2(op):
    if pairp(op):
        d = tail(op)
        if pairp(d):
            d2 = tail(d)
            if pairp(d2):
                return head(d2)
            else:
                return None
        else:
            return None
    else:
        return None

# Linearly tests whether a value is equal to any element of a list.
def xa_air_v_in_list_p[A](x: A, xs: list[A]) -> bool:
    if (xs is None):
        return None
    elif al_equal(x, head(xs)):
        return True
    else:
        return xa_air_v_in_list_p(x, tail(xs))

# Tail-recursively deduplicates a list of integer block IDs while preserving first-seen order.
def xa_air_v_dedup_ints_loop(xs: XaAirIntList, seen, acc: XaAirIntList) -> XaAirIntList:
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        if (not al_truthy(xa_sb_has_p(x, seen))):
            return xa_air_v_dedup_ints_loop(tail(xs), xa_sb_put(x, True, seen), cons(x, acc))
        else:
            return xa_air_v_dedup_ints_loop(tail(xs), seen, acc)

# Removes duplicate integer IDs from a list while preserving order.
def xa_air_v_dedup_ints(xs: XaAirIntList) -> XaAirIntList:
    return xa_air_v_dedup_ints_loop(xs, None, None)

# Tests bare tags and pair heads without formatting the whole pair for a normal tag key.
def xa_air_v_has_tag_p(items: list[Any], key: str) -> bool:
    if (items is None):
        return None
    else:
        it = head(items)
        if al_truthy((
            (
                True
                if al_equal(str(head(it)), key)
                else (
                    al_equal(str(it), key)
                    if al_truthy(al_or(string_eq_at(key, 0, "("), lambda: string_eq_at(key, 0, "'")))
                    else None
                )
            )
            if pairp(it)
            else al_equal(str(it), key)
        )):
            return True
        else:
            return xa_air_v_has_tag_p(tail(items), key)

# Looks up a (key val) pair in an attribute or fact list, returning (t . val) or nil.
def xa_air_v_get_tag_val(items: list[Any], key: str):
    if (items is None):
        return None
    else:
        it = head(items)
        tail_2 = (tail(it) if pairp(it) else None)
        if (pairp(tail_2) and al_equal(str(head(it)), key)):
            return cons(True, head(tail_2))
        else:
            return xa_air_v_get_tag_val(tail(items), key)

# Counts how many (key ...) pair entries in a list match a given tag name.
def xa_air_v_count_tag(items: list[Any], key: str, acc: int) -> int:
    if (items is None):
        return acc
    else:
        it = head(items)
        if (pairp(it) and al_equal(str(head(it)), key)):
            return xa_air_v_count_tag(tail(items), key, al_wrap((acc + 1)))
        else:
            return xa_air_v_count_tag(tail(items), key, acc)

# Tests whether an attribute list contains a given attribute key.
def xa_air_v_has_attr_p(attrs: list[Any], key: str) -> bool:
    return xa_air_v_has_tag_p(attrs, key)

# Retrieves the value associated with a key in an attribute list as (t . val) or nil.
def xa_air_v_get_attr(attrs: list[Any], key: str):
    return xa_air_v_get_tag_val(attrs, key)

# Tests whether a refinement fact list contains a given fact name.
def xa_air_v_has_fact_p(facts: list[Any], fname: str) -> bool:
    return xa_air_v_has_tag_p(facts, fname)

# Retrieves the payload of a structured refinement fact as (t . val) or nil.
def xa_air_v_get_fact(facts: list[Any], fname: str):
    return xa_air_v_get_tag_val(facts, fname)

# Removes a key from a map-backed verifier set, treating nil as the empty set.
def xa_air_v_set_del(k, m):
    if (m is None):
        return None
    else:
        return map_del(m, k)

# Removes all block parameter SSA names from a map set (killing block-entry definitions).
def xa_air_v_set_del_params(params, m):
    if (params is None):
        return m
    else:
        return xa_air_v_set_del_params(tail(params), xa_air_v_set_del(xa_air_v_param_name(head(params)), m))

# Removes all instruction destination SSA names from a map set (killing instruction definitions).
def xa_air_v_set_del_dsts(dsts, m):
    if (dsts is None):
        return m
    else:
        return xa_air_v_set_del_dsts(tail(dsts), xa_air_v_set_del(xa_air_v_dst_name(head(dsts)), m))

# Computes the union of two map-backed verifier sets with first-map values winning: one native unsorted `map-merge`
# (m2 overwritten by m1), avoiding a redundant pre-merge subset allocation.
def xa_air_v_set_union(m1, m2, ordered_keys):
    if ((m1 is None) or al_num_eq(al_len(m1), 0)):
        if (m2 is None):
            return {}
        else:
            return m2
    elif ((m2 is None) or al_num_eq(al_len(m2), 0) or al_eq(m1, m2)):
        return m1
    else:
        return map_merge(m2, m1)

# True when every key of the non-empty map `m1` is a key of the map `m2` (one native unsorted merge).
def xa_air_v_set_keys_sub_p(m1, m2):
    return (al_eq(m1, m2) or al_bool(al_num_eq(al_len(map_merge(m2, m1)), al_len(m2))))

# Retains keys present in both maps while keeping values from the first map.
def xa_air_v_set_inter_loop(keys, m1, m2, acc):
    if (keys is None):
        return acc
    else:
        k = head(keys)
        h1 = xa_sb_get(k, m1)
        if ((not (h1 is None)) and al_truthy(xa_sb_has_p(k, m2))):
            return xa_air_v_set_inter_loop(tail(keys), m1, m2, xa_sb_put(k, tail(h1), acc))
        else:
            return xa_air_v_set_inter_loop(tail(keys), m1, m2, acc)

# Computes the intersection of two map-backed verifier sets (values from the first map): `m1` itself when its keys
# all lie in `m2`, else a scan of the smaller map's keys.
def xa_air_v_set_inter(m1, m2, ordered_keys):
    if ((m1 is None) or al_num_eq(al_len(m1), 0)):
        return {}
    elif ((m2 is None) or al_num_eq(al_len(m2), 0)):
        return {}
    elif (al_len(m1) <= al_len(m2)):
        if al_truthy(xa_air_v_set_keys_sub_p(m1, m2)):
            return m1
        else:
            return xa_air_v_set_inter_loop(map_keys(m1), m1, m2, {})
    else:
        return xa_air_v_set_inter_loop(map_keys(m2), m1, m2, {})

# Tests set equality between two map-backed sets via cardinality and key containment.
def xa_air_v_set_eq_p(m1, m2, ordered_keys):
    n1 = (0 if (m1 is None) else al_len(m1))
    n2 = (0 if (m2 is None) else al_len(m2))
    if (not al_num_eq(n1, n2)):
        return None
    elif al_num_eq(n1, 0):
        return True
    else:
        return xa_air_v_set_keys_sub_p(m1, m2)

# True when `new`, the xa-air-v-set-union of the set `old` (nil for empty) with another set, has more members than
# `old`: a union contains `old`, so equal sizes mean equal sets and no key scan is needed.
def xa_air_v_set_grew_p(old, new):
    return al_bool((not al_num_eq((0 if (old is None) else al_len(old)), (0 if (new is None) else al_len(new)))))

# Pushes a block ID onto a dataflow worklist if not already queued, updating the membership map.
def xa_air_v_wl_push(b, wl, in_wl):
    if (not al_truthy(xa_sb_has_p(b, in_wl))):
        return cons(cons(b, wl), xa_sb_put(b, True, in_wl))
    else:
        return cons(wl, in_wl)

# Enqueues a list of block IDs onto a deduplicated dataflow worklist.
def xa_air_v_wl_push_list(bs, wl, in_wl):
    if (bs is None):
        return cons(wl, in_wl)
    else:
        p = xa_air_v_wl_push(head(bs), wl, in_wl)
        return xa_air_v_wl_push_list(tail(bs), head(p), tail(p))

# Initializes a deduplicated dataflow worklist and membership map from an ordered block list.
def xa_air_v_wl_init_loop(bs, wl, in_wl):
    if (bs is None):
        return cons(reverse(wl), in_wl)
    else:
        b = head(bs)
        if (not al_truthy(xa_sb_has_p(b, in_wl))):
            return xa_air_v_wl_init_loop(tail(bs), cons(b, wl), xa_sb_put(b, True, in_wl))
        else:
            return xa_air_v_wl_init_loop(tail(bs), wl, in_wl)

# Records unique SSA destination names of an instruction into a seen-set and ordered list.
def xa_air_v_collect_all_vars_dsts(dsts, seen, acc):
    if (dsts is None):
        return cons(seen, acc)
    else:
        nm = xa_air_v_dst_name(head(dsts))
        if (not al_truthy(xa_sb_has_p(nm, seen))):
            return xa_air_v_collect_all_vars_dsts(tail(dsts), xa_sb_put(nm, True, seen), cons(nm, acc))
        else:
            return xa_air_v_collect_all_vars_dsts(tail(dsts), seen, acc)

# Records unique SSA parameter names into a seen-set and ordered list.
def xa_air_v_collect_all_vars_params(params, seen, acc):
    if (params is None):
        return cons(seen, acc)
    else:
        nm = xa_air_v_param_name(head(params))
        if (not al_truthy(xa_sb_has_p(nm, seen))):
            return xa_air_v_collect_all_vars_params(tail(params), xa_sb_put(nm, True, seen), cons(nm, acc))
        else:
            return xa_air_v_collect_all_vars_params(tail(params), seen, acc)

# Collects unique SSA variable names defined across a block's instruction array.
def xa_air_v_collect_all_vars_insts(insts, i, n, seen, acc):
    if (i >= n):
        return cons(seen, acc)
    else:
        inst = xa_air_v_inst_at(insts, i)
        res = xa_air_v_collect_all_vars_dsts(xa_air_inst_dsts(inst), seen, acc)
        return xa_air_v_collect_all_vars_insts(insts, al_wrap((i + 1)), n, head(res), tail(res))

# Collects all SSA variable names defined across every block when valord is not pre-populated.
def xa_air_v_collect_all_vars_blks(blocks, b, nb, seen, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = xa_air_v_blk_at(blocks, b)
        r1 = xa_air_v_collect_all_vars_params(xa_air_blk_params(blk), seen, acc)
        insts = xa_air_blk_insts(blk)
        r2 = xa_air_v_collect_all_vars_insts(insts, 0, xa_air_v_ninsts(insts), head(r1), tail(r1))
        return xa_air_v_collect_all_vars_blks(blocks, al_wrap((b + 1)), nb, head(r2), tail(r2))

# Returns the function's canonical SSA variable order, scanning blocks if valord is absent.
def xa_air_v_ordered_vars(fn):
    vo = xa_air_fn_valord(fn)
    if (not (vo is None)):
        return vo
    else:
        blocks = xa_air_fn_blocks(fn)
        return xa_air_v_collect_all_vars_blks(blocks, 0, xa_air_v_nblks(blocks), None, None)

# Looks up an SSA variable's metadata tuple (vid ty facts blk idx op) in valtbl (nil when absent or without a table).
def xa_air_v_val_entry(vname, valtbl):
    if (valtbl is None):
        return None
    else:
        return valtbl.get(vname)

# Looks up an SSA variable's declared AIR type from valtbl; nth already handles an absent entry.
def xa_air_v_val_type(vname, valtbl):
    return nth(1, (None if (valtbl is None) else valtbl.get(vname)))

# Looks up an SSA variable's declared refinement facts from valtbl.
def xa_air_v_val_facts(vname, valtbl):
    return nth(2, (None if (valtbl is None) else valtbl.get(vname)))

# Infers an operand's AIR type from valtbl for SSA vars or from immediate literal tags.
def xa_air_v_op_type(op, valtbl):
    tag = xa_air_v_op_tag(op)
    if al_eq(tag, sym("var")):
        return xa_air_v_val_type(xa_air_v_op_arg1(op), valtbl)
    elif al_eq(tag, sym("imm-i")):
        return "i64"
    elif al_eq(tag, sym("imm-f")):
        return "f64"
    elif al_eq(tag, sym("imm-nil")):
        return "val"
    elif al_eq(tag, sym("imm-t")):
        return "val"
    elif al_eq(tag, sym("imm-sym")):
        return "val"
    elif al_eq(tag, sym("imm-str")):
        return "val"
    elif al_eq(tag, sym("imm-data")):
        return "val"
    else:
        return None

# Tests whether a non-nil AIR type equals a given scalar type name.
def xa_air_v_type_is_p(ty, name):
    return (al_bool((not (ty is None))) and al_equal(str(ty), name))

# Checks whether a static data kind represents a tagged heap `val` constant.
def xa_air_v_data_kind_val_p(kind):
    return (
        al_equal(kind, "string") or
        (
            al_equal(kind, "bytes") or
            (
                al_equal(kind, "symbol") or
                (
                    al_equal(kind, "bigint") or
                    (
                        al_equal(kind, "u8-vec") or
                        (
                            al_equal(kind, "i32-vec") or
                            (
                                al_equal(kind, "i64-vec") or
                                (al_equal(kind, "pair") or (al_equal(kind, "vec") or al_equal(kind, "map")))
                            )
                        )
                    )
                )
            )
        )
    )

# Checks whether an operand evaluates to a tagged `val`, resolving `imm-data` via the module data-kind map.
def xa_air_v_op_is_val_p(op, valtbl, data_map):
    if al_eq(xa_air_v_op_tag(op), sym("imm-data")):
        kind = xa_sb_get_val(xa_air_v_op_arg1(op), data_map)
        return xa_air_v_data_kind_val_p(kind)
    else:
        return xa_air_v_type_is_p(xa_air_v_op_type(op, valtbl), "val")

# Tests whether a type is one of the unboxed raw integer types (i8, i16, i32, i64).
def xa_air_v_raw_int_type_p(ty):
    s = (ty if stringp(ty) else (str(ty) if symbolp(ty) else ""))
    return (al_equal(s, "i64") or (al_equal(s, "i32") or (al_equal(s, "i16") or al_equal(s, "i8"))))

# Tests whether a type is an unboxed scalar float type (f32 or f64).
def xa_air_v_float_type_p(ty):
    s = (ty if stringp(ty) else (str(ty) if symbolp(ty) else ""))
    return (al_equal(s, "f64") or al_equal(s, "f32"))

# Tests whether a type is a structured (vec elem lanes) SIMD vector type.
def xa_air_v_vec_type_p(ty):
    return (pairp(ty) and (al_equal(head(ty), sym("vec")) and (pairp(tail(ty)) and pairp(tail(tail(ty))))))

# Identifies the signed-dot and FP16 conversion ops that use the W13-D operand shape checks.
def xa_air_v_typing_w13_op_p(opstr) -> bool:
    return (
        al_equal(opstr, "v.sdot") or
        (
            al_equal(opstr, "v.f16.widen") or
            (
                al_equal(opstr, "v.f16.narrow") or
                (al_equal(opstr, "l.f16.widen") or al_equal(opstr, "l.f16.narrow"))
            )
        )
    )

# True when `ty` is exactly the vector type `(vec EL N)`.
def xa_air_v_vec_shape_p(ty, el: str, n: int) -> bool:
    return (
        (al_equal(str(nth(1, ty)), el) and al_equal(nth(2, ty), n))
        if al_truthy(xa_air_v_vec_type_p(ty))
        else None
    )

# Operand and result types of the W13-D ops (Section 8.1): `v.sdot` into `(vec i32 4)` from i16x8 or i8x16 pairs,
# the f16 widen/narrow lane forms between `(vec i16 8)` and `(vec f32 4)`, and the scalar `i64` <-> `f32` forms.
def xa_air_v_check_inst_typing_w13(inst, valtbl, fn_name, blk_name, errs):
    opstr = str(xa_air_inst_op(inst))
    args = xa_air_inst_args(inst)
    dsts = xa_air_inst_dsts(inst)
    src = xa_air_inst_src(inst)
    d0ty = (xa_air_v_param_type(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
    nargs = xa_list_len(args)
    t0 = (xa_air_v_op_type(nth(0, args), valtbl) if (nargs >= 1) else None)
    t1 = (xa_air_v_op_type(nth(1, args), valtbl) if (nargs >= 2) else None)
    t2 = (xa_air_v_op_type(nth(2, args), valtbl) if (nargs >= 3) else None)
    ok = ((
        (
            (
                al_or(
                    (xa_air_v_vec_shape_p(t2, "i16", 8) if al_truthy(xa_air_v_vec_shape_p(t1, "i16", 8)) else None),
                    lambda: (xa_air_v_vec_shape_p(t2, "i8", 16) if al_truthy(xa_air_v_vec_shape_p(t1, "i8", 16)) else None)
                )
                if al_truthy(xa_air_v_vec_shape_p(t0, "i32", 4))
                else None
            )
            if al_truthy(xa_air_v_vec_shape_p(d0ty, "i32", 4))
            else None
        )
        if al_num_eq(nargs, 3)
        else None
    ) if al_equal(opstr, "v.sdot") else ((
        lambda h:
            (
                (
                    (
                        (
                            al_eq(xa_air_v_op_tag(h), sym("imm-i")) and
                            (al_equal(xa_air_v_op_arg1(h), 0) or al_equal(xa_air_v_op_arg1(h), 1))
                        )
                        if al_truthy(xa_air_v_vec_shape_p(t0, "i16", 8))
                        else None
                    )
                    if al_truthy(xa_air_v_vec_shape_p(d0ty, "f32", 4))
                    else None
                )
                if al_num_eq(nargs, 2)
                else None
            )
    )(nth(1, args)) if al_equal(opstr, "v.f16.widen") else ((
        (
            (xa_air_v_vec_shape_p(t1, "f32", 4) if al_truthy(xa_air_v_vec_shape_p(t0, "f32", 4)) else None)
            if al_truthy(xa_air_v_vec_shape_p(d0ty, "i16", 8))
            else None
        )
        if al_num_eq(nargs, 2)
        else None
    ) if al_equal(opstr, "v.f16.narrow") else ((
        (xa_air_v_type_is_p(t0, "i64") if al_truthy(xa_air_v_type_is_p(d0ty, "f32")) else None)
        if al_num_eq(nargs, 1)
        else None
    ) if al_equal(opstr, "l.f16.widen") else (
        (xa_air_v_type_is_p(t0, "f32") if al_truthy(xa_air_v_type_is_p(d0ty, "i64")) else None)
        if al_num_eq(nargs, 1)
        else None
    )))))
    if al_truthy(ok):
        return errs
    else:
        return xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " has invalid operand or result types"))

# Whether a `v.extract` sub-vector result is 4, 8 or 16 bytes (the part sizes both backends move as one unit).
def xa_air_v_extract_part_bytes_ok_p(vty):
    ety = str(nth(1, vty))
    eb = (1 if (al_equal(ety, "i8") or al_equal(ety, "u8")) else (2 if al_equal(ety, "i16") else (4 if (al_equal(ety, "i32") or al_equal(ety, "f32")) else 8)))
    nb = (eb * nth(2, vty))
    return (al_bool(al_num_eq(nb, 4)) or (al_bool(al_num_eq(nb, 8)) or al_bool(al_num_eq(nb, 16))))

# Tests whether a type belongs to the FP/SIMD register class (scalar float or vector).
def xa_air_v_fp_type_p(ty):
    return al_or(xa_air_v_float_type_p(ty), lambda: xa_air_v_vec_type_p(ty))

# Enforces the ABI limit of at most 8 GPR-class and 8 FP-class multi-value returns.
def xa_air_v_check_mv_counts(gcnt, fcnt, ctx, fn_name, blk_name, src, errs):
    e1 = (
        xa_air_v_push_err(errs, fn_name, blk_name, src, xa_cat4(ctx, " exceeds max 8 GPR-class return values (got ", str(gcnt), ")"))
        if (gcnt > 8)
        else errs
    )
    if (fcnt > 8):
        return xa_air_v_push_err(e1, fn_name, blk_name, src, xa_cat4(ctx, " exceeds max 8 FP-class return values (got ", str(fcnt), ")"))
    else:
        return e1

# Tallies GPR-class vs. FP-class return slots across a function's return type signature.
def xa_air_v_count_mv_types(tys, gcnt, fcnt):
    if (tys is None):
        return cons(gcnt, fcnt)
    elif al_truthy(xa_air_v_fp_type_p(head(tys))):
        return xa_air_v_count_mv_types(tail(tys), gcnt, al_wrap((fcnt + 1)))
    else:
        return xa_air_v_count_mv_types(tail(tys), al_wrap((gcnt + 1)), fcnt)

# Tallies GPR-class vs. FP-class return slots across the operands of a ret terminator.
def xa_air_v_count_mv_ops(ops, valtbl, gcnt, fcnt):
    if (ops is None):
        return cons(gcnt, fcnt)
    else:
        ty = xa_air_v_op_type(head(ops), valtbl)
        if al_truthy(xa_air_v_fp_type_p(ty)):
            return xa_air_v_count_mv_ops(tail(ops), valtbl, gcnt, al_wrap((fcnt + 1)))
        else:
            return xa_air_v_count_mv_ops(tail(ops), valtbl, al_wrap((gcnt + 1)), fcnt)

# Tallies GPR-class vs. FP-class return slots across the destinations of a multi-value call.
def xa_air_v_count_mv_dsts(dsts, gcnt, fcnt):
    if (dsts is None):
        return cons(gcnt, fcnt)
    else:
        ty = xa_air_v_param_type(head(dsts))
        if al_truthy(xa_air_v_fp_type_p(ty)):
            return xa_air_v_count_mv_dsts(tail(dsts), gcnt, al_wrap((fcnt + 1)))
        else:
            return xa_air_v_count_mv_dsts(tail(dsts), al_wrap((gcnt + 1)), fcnt)

# Counts overflow qwords spilled into TC extra-args beyond 6 GPR and 8 XMM parameter registers.
def xa_air_v_extra_qwords_params(params, gidx, fidx, eidx):
    if (params is None):
        return eidx
    else:
        ty = xa_air_v_param_type(head(params))
        if al_truthy(xa_air_v_vec_type_p(ty)):
            if (fidx < 8):
                return xa_air_v_extra_qwords_params(tail(params), gidx, al_wrap((fidx + 1)), eidx)
            else:
                return xa_air_v_extra_qwords_params(tail(params), gidx, al_wrap((fidx + 1)), al_wrap((eidx + 2)))
        elif al_truthy(xa_air_v_float_type_p(ty)):
            if (fidx < 8):
                return xa_air_v_extra_qwords_params(tail(params), gidx, al_wrap((fidx + 1)), eidx)
            else:
                return xa_air_v_extra_qwords_params(tail(params), gidx, al_wrap((fidx + 1)), al_wrap((eidx + 1)))
        elif (gidx < 6):
            return xa_air_v_extra_qwords_params(tail(params), al_wrap((gidx + 1)), fidx, eidx)
        else:
            return xa_air_v_extra_qwords_params(tail(params), al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)))

# Counts overflow qwords needed in TC extra-args for a call site's argument operands.
def xa_air_v_extra_qwords_ops(ops, valtbl, gidx, fidx, eidx):
    if (ops is None):
        return eidx
    else:
        ty = xa_air_v_op_type(head(ops), valtbl)
        if al_truthy(xa_air_v_vec_type_p(ty)):
            if (fidx < 8):
                return xa_air_v_extra_qwords_ops(tail(ops), valtbl, gidx, al_wrap((fidx + 1)), eidx)
            else:
                return xa_air_v_extra_qwords_ops(tail(ops), valtbl, gidx, al_wrap((fidx + 1)), al_wrap((eidx + 2)))
        elif al_truthy(xa_air_v_float_type_p(ty)):
            if (fidx < 8):
                return xa_air_v_extra_qwords_ops(tail(ops), valtbl, gidx, al_wrap((fidx + 1)), eidx)
            else:
                return xa_air_v_extra_qwords_ops(tail(ops), valtbl, gidx, al_wrap((fidx + 1)), al_wrap((eidx + 1)))
        elif (gidx < 6):
            return xa_air_v_extra_qwords_ops(tail(ops), valtbl, al_wrap((gidx + 1)), fidx, eidx)
        else:
            return xa_air_v_extra_qwords_ops(tail(ops), valtbl, al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)))

# Verifies that overflow call arguments fit within the 1024-qword TC extra-args buffer.
def xa_air_v_check_extra_args(eidx, ctx, fn_name, blk_name, src, errs):
    if (eidx > 1024):
        return xa_air_v_push_err(errs, fn_name, blk_name, src, (ctx + ": Too many call arguments (max 1030; extra-args exceeds 1024 qwords)"))
    else:
        return errs

# Extracts all referenced SSA variable names from operands, descending into blk-ref and sw-arm args.
def xa_air_v_collect_vars_wl(wl, acc):
    if (wl is None):
        return reverse(acc)
    else:
        op = head(wl)
        rem = tail(wl)
        tag = xa_air_v_op_tag(op)
        if al_eq(tag, sym("var")):
            return xa_air_v_collect_vars_wl(rem, cons(xa_air_v_op_arg1(op), acc))
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_v_collect_vars_wl(xa_append_fast(xa_air_v_op_arg2(op), rem), acc)
        elif al_eq(tag, sym("sw-arm")):
            bref = xa_air_v_op_arg2(op)
            if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")):
                return xa_air_v_collect_vars_wl(xa_append_fast(xa_air_v_op_arg2(bref), rem), acc)
            else:
                return xa_air_v_collect_vars_wl(rem, acc)
        else:
            return xa_air_v_collect_vars_wl(rem, acc)

# Returns all SSA variable names read by an instruction's operands.
def xa_air_v_inst_vars(inst):
    return xa_air_v_collect_vars_wl(xa_air_inst_args(inst), None)

# Returns all SSA variable names read by a block terminator's operands and branch arguments.
def xa_air_v_term_vars(term):
    return xa_air_v_collect_vars_wl(xa_air_term_args(term), None)

# Extracts the flags bitmask (field 5) from an xa-air-op-info descriptor.
def xa_air_v_op_flags(info):
    if pairp(info):
        t5 = tail(tail(tail(tail(tail(info)))))
        if pairp(t5):
            return head(t5)
        else:
            return 0
    else:
        return 0

# Extracts the default effect bitmask (field 4) from an xa-air-op-info descriptor.
def xa_air_v_op_eff(info):
    if pairp(info):
        t4 = tail(tail(tail(tail(info))))
        if pairp(t4):
            return head(t4)
        else:
            return 0
    else:
        return 0

# Extracts an optional extra capability tag (field 6) from an op descriptor if present.
def xa_air_v_op_extra_cap(info):
    if pairp(info):
        t5 = tail(tail(tail(tail(tail(info)))))
        if (pairp(t5) and pairp(tail(t5))):
            return head(tail(t5))
        else:
            return None
    else:
        return None

# Extracts the target function or runtime symbol name from the leading argument of a call op.
def xa_air_v_callee_name(args):
    if (args is None):
        return None
    else:
        a0 = head(args)
        tag = xa_air_v_op_tag(a0)
        if (al_eq(tag, sym("imm-sym")) or al_eq(tag, sym("imm-str"))):
            return str(xa_air_v_op_arg1(a0))
        elif stringp(a0):
            return a0
        elif symbolp(a0):
            return str(a0)
        else:
            return None

# Tests whether an opcode is a direct function call or tailcall (call, call.u, tailcall, tailcall.u).
def xa_air_v_call_op_p(opstr):
    return (
        al_equal(opstr, "call") or
        (al_equal(opstr, "call.u") or (al_equal(opstr, "tailcall") or al_equal(opstr, "tailcall.u")))
    )

# Module function an op charges at its effective mask: a direct call's callee, or the module function an h.clo.new
# packs (xa-air-v-clo-local) other than a (dyn Trait) thunk (whose packing charges nothing); nil for anything else.
def xa_air_v_eff_dep(opstr, args, fn_map):
    clo = al_equal(opstr, "h.clo.new")
    cn = (
        xa_air_v_callee_name(args)
        if (al_truthy(clo) or al_truthy(xa_air_v_call_op_p(opstr)))
        else None
    )
    if (stringp(cn) and
        (not (al_truthy(clo) and al_truthy(xa_air_v_dyn_thunk_p(cn)))) and
        (not ((xa_air_v_clo_local(cn, fn_map) if al_truthy(clo) else xa_sb_get_val(cn, fn_map)) is None))):
        return cn
    else:
        return None

# True for an h.clo.new target name that never denotes a module function: a `__xa_b_*` builtin alias, which every
# backend resolves to the builtin's closure first, or an `__acr_b_*` ACR builtin closure, which the ACR backends' label
# map (xa-acr-all-bclo-fn-lbls) binds over any module function of that name.
def xa_air_v_clo_builtin_name_p(name):
    return al_or(string_eq_at(name, 0, "__xa_b_"), lambda: string_eq_at(name, 0, "__acr_b_"))

# Module function record an h.clo.new of `name` packs, resolved as the backends' closure labels are: nil for a builtin
# closure name (xa-air-v-clo-builtin-name-p), even when a module function has that name.
def xa_air_v_clo_local(name, fn_map):
    if (stringp(name) and (not al_truthy(xa_air_v_clo_builtin_name_p(name)))):
        return xa_sb_get_val(name, fn_map)
    else:
        return None

# Compiler-validated sibling signature `(arity rets caps)` an h.clo.new of `name` packs when it names neither a module
# function nor a builtin closure, or nil.
def xa_air_v_clo_ext(name, fn_map):
    if (stringp(name) and
        (not al_truthy(xa_air_v_clo_builtin_name_p(name))) and
        (xa_sb_get_val(name, fn_map) is None)):
        return xa_sb_get_val(name, xa_sb_get_val(sym("xa-verify-extern-sigs"), fn_map))
    else:
        return None

# True when `nm` is a compiler-generated `(dyn Trait)` vtable thunk (`__xat_dyn_*`): user source cannot name it,
# and packing a dyn value does not charge the thunk's capabilities (each dyn method call charges its own effects).
def xa_air_v_dyn_thunk_p(nm):
    return (stringp(nm) and (al_bool((al_len(nm) > 10)) and al_equal(al_sub(nm, 0, 10), "__xat_dyn_")))

# True for a capability mask, a fixnum in 0..1023.
def xa_air_v_cap_mask_p(m):
    return (numberp(m) and (al_bool((m >= 0)) and al_bool((m <= 1023))))

# Declared caps of the module function an h.clo.new charges at its effective mask (xa-air-v-eff-dep): the lowering
# copies them onto the op's (cap ...) / (caps ...) attrs, so those attrs may name them too; 0 for any other op.
def xa_air_v_clo_decl_mask(opstr, args, fn_map):
    dep = (xa_air_v_eff_dep(opstr, args, fn_map) if al_equal(opstr, "h.clo.new") else None)
    d = (None if (dep is None) else xa_air_fn_caps(xa_sb_get_val(dep, fn_map)))
    if al_truthy(xa_air_v_cap_mask_p(d)):
        return d
    else:
        return 0

# Capabilities an op's (cap ...) / (caps ...) attrs may name: the function's own, plus, once the module's effective
# masks are attached to `fn-map`, the declared caps of the module function an h.clo.new packs (xa-air-v-clo-decl-mask).
# Unknown names and bits beyond both still fail, and the target's effective mask is charged separately.
def xa_air_v_attr_allowed(opstr, args, fn_caps, fn_map):
    if (al_equal(opstr, "h.clo.new") and
        al_truthy(xa_air_v_cap_mask_p(fn_caps)) and
        (not (xa_sb_get_val(sym("xa-verify-eff-caps"), fn_map) is None))):
        return (fn_caps | xa_air_v_clo_decl_mask(opstr, args, fn_map))
    else:
        return fn_caps

# Bits of the mask `req` that `allowed` does not grant (fs-rw also granting fs-ro, as xa-air-cap-allowed-p reads it).
def xa_air_v_cap_minus(req, allowed):
    return al_wrap((req - (req & (allowed if al_num_eq((allowed & 4), 0) else (allowed | 2)))))

# The function map a module's functions are verified against, with an unprivileged module's effective capability masks
# (xa-air-v-eff-caps-map) attached; every module-level verifier entry builds it this way, so they agree.
def xa_air_v_attach_eff_caps(funcs, fn_map, priv_p):
    if al_truthy(priv_p):
        return fn_map
    else:
        return map_put(fn_map, sym("xa-verify-eff-caps"), xa_air_v_eff_caps_map(funcs, fn_map))

# Mask a capability requirement charges (nil, a mask, a name or a list of them) OR'ed onto `acc`.
def xa_air_v_req_mask(req, acc):
    if (req is None):
        return acc
    elif pairp(req):
        return xa_air_v_req_mask(tail(req), (acc | xa_air_v_cap_atom_mask(head(req))))
    else:
        return (acc | xa_air_v_cap_atom_mask(req))

# Mask one capability (a mask or a name) charges; an unknown name or a nested list, which the verifier's own check
# rejects, charges all 10 bits.
def xa_air_v_cap_atom_mask(r):
    if numberp(r):
        return r
    elif pairp(r):
        return 1023
    else:
        b = xa_air_cap_bit(str(r))
        if al_num_eq(b, 0):
            return 1023
        else:
            return b

# Mask of the (cap ...) / (caps ...) attrs of an op, as the AIR verifier checks them, OR'ed onto `acc`.
def xa_air_v_attrs_req_mask(attrs, acc):
    if (attrs is None):
        return acc
    else:
        a = head(attrs)
        return xa_air_v_attrs_req_mask(tail(attrs), (acc if (not pairp(a)) else (xa_air_v_req_mask(nth(1, a), acc) if (al_equal(str(head(a)), "cap") and pairp(tail(a))) else (xa_air_v_req_mask(tail(a), acc) if al_equal(str(head(a)), "caps") else acc))))

# Seed map of xa-air-v-eff-fp: the name of each `(name own . deps)` summary of `ss` to its own mask (OR'ed when a
# name repeats).
def xa_air_v_eff_seed(ss, em):
    if (ss is None):
        return em
    else:
        s = head(ss)
        return xa_air_v_eff_seed(tail(ss), map_put(em, head(s), ((em.get(head(s)) if (head(s) in em) else 0) | nth(1, s))))

# Least fixpoint of the capability summaries `ss` from the seed `em`: each mask grows by its dependencies' masks until a
# sweep changes none (masks only grow, so it ends); an unknown dependency charges all 10 bits.
def xa_air_v_eff_fp(ss, em):
    r = xa_air_v_eff_sweep(ss, em, None)
    if al_truthy(tail(r)):
        return xa_air_v_eff_fp(ss, head(r))
    else:
        return head(r)

# One sweep of xa-air-v-eff-fp over `ss`, returning `(em . changed)`.
def xa_air_v_eff_sweep(ss, em, chg):
    if (ss is None):
        return cons(em, chg)
    else:
        s = head(ss)
        old = em.get(head(s))
        new = xa_air_v_eff_deps_or(tail(tail(s)), em, old)
        if al_num_eq(new, old):
            return xa_air_v_eff_sweep(tail(ss), em, chg)
        else:
            return xa_air_v_eff_sweep(tail(ss), map_put(em, head(s), new), True)

# `acc` OR'ed with the masks in `em` of the names `deps`.
def xa_air_v_eff_deps_or(deps, em, acc):
    if (deps is None):
        return acc
    else:
        return xa_air_v_eff_deps_or(tail(deps), em, (acc | (em.get(head(deps)) if (head(deps) in em) else 1023)))

# `(name own . deps)` summaries of `funcs` onto `acc`: own is the body's charges plus the declared !dyn, or the declared
# caps alone (every bit when not a mask) for a body with a direct call out of the module.
def xa_air_v_eff_summs(funcs, fn_map, acc):
    if (funcs is None):
        return acc
    else:
        f = head(funcs)
        d = xa_air_fn_caps(f)
        bs = xa_air_fn_blocks(f)
        s = (
            xa_air_v_eff_blks(bs, 0, xa_air_v_nblks(bs), fn_map, cons((d & 256), None))
            if numberp(d)
            else sym("unk")
        )
        return xa_air_v_eff_summs(tail(funcs), fn_map, cons(cons(xa_air_fn_name(f), ([(d if numberp(d) else 1023)] if al_eq(s, sym("unk")) else s)), acc))

# Effective capability masks (name -> mask) of `funcs`, the least fixpoint the frontend's transitive inference
# (xa-fncap-fp-loop) computes: calling or packing a function that declares more than it uses needs only what it uses.
def xa_air_v_eff_caps_map(funcs, fn_map):
    ss = xa_air_v_eff_summs(funcs, fn_map, None)
    return xa_air_v_eff_fp(ss, xa_air_v_eff_seed(ss, {}))

# Capability mask a call or closure of module function `name` (record `f`) needs: its effective mask when the module's
# xa-air-v-eff-caps-map is attached to `fn-map`, else its declared caps.
def xa_air_v_fn_eff_caps(name, f, fn_map):
    em = xa_sb_get_val(sym("xa-verify-eff-caps"), fn_map)
    m = (em.get(name) if ((not (em is None)) and (name in em)) else None)
    if numberp(m):
        return m
    else:
        return xa_air_fn_caps(f)

# Tests whether an instruction opcode is any non-tail call (call, call.u, call.clo, call.rt, call.ext, call.ext.raw, h.mv.call).
def xa_air_v_any_call_op_p(opstr):
    return (
        al_equal(opstr, "call") or
        (
            al_equal(opstr, "call.u") or
            (
                al_equal(opstr, "call.clo") or
                (
                    al_equal(opstr, "call.rt") or
                    (
                        al_equal(opstr, "call.ext") or
                        (al_equal(opstr, "call.ext.raw") or al_equal(opstr, "h.mv.call"))
                    )
                )
            )
        )
    )

# Tests whether a terminator opcode is any tailcall variant.
def xa_air_v_tailcall_op_p(opstr):
    return (
        al_equal(opstr, "tailcall") or
        (
            al_equal(opstr, "tailcall.u") or
            (al_equal(opstr, "tailcall.clo") or al_equal(opstr, "tailcall.rt"))
        )
    )

# Extracts and ORs numeric (eff ...)/(effects ...) override masks from an instruction's attributes.
def xa_air_v_attr_eff_mask(attrs, acc, found_p):
    if (attrs is None):
        return cons(found_p, acc)
    else:
        a = head(attrs)
        if (pairp(a) and
            (al_equal(str(head(a)), "eff") or al_equal(str(head(a)), "effects")) and
            pairp(tail(a))):
            v = nth(1, a)
            if numberp(v):
                return xa_air_v_attr_eff_mask(tail(attrs), (acc | v), True)
            else:
                return xa_air_v_attr_eff_mask(tail(attrs), acc, found_p)
        else:
            return xa_air_v_attr_eff_mask(tail(attrs), acc, found_p)

# Shares the safepoint rules with callers that have already decoded the opcode flags.
def xa_air_v_safepoint_op_p(inst, opstr, flags, fn_map, priv_p):
    if (al_equal(opstr, "call") or al_equal(opstr, "call.u")):
        cname = xa_air_v_callee_name(xa_air_inst_args(inst))
        callee = (None if (cname is None) else xa_sb_get_val(cname, fn_map))
        if (callee is None):
            return True
        else:
            ceff = xa_air_fn_effects(callee)
            return (
                (
                    True
                    if (not al_num_eq((ceff & 28), 0))
                    else xa_air_v_has_attr_p(xa_air_inst_attrs(inst), "safepoint")
                )
                if (not (ceff is None))
                else None
            )
    elif (al_equal(opstr, "call.clo") or al_equal(opstr, "h.mv.call")):
        return True
    elif al_equal(opstr, "call.ext"):
        return True
    elif al_equal(opstr, "call.ext.raw"):
        return None
    elif al_equal(opstr, "call.rt"):
        if (priv_p is None):
            return True
        else:
            attrs = xa_air_inst_attrs(inst)
            ng = xa_air_v_get_attr(attrs, "nogc")
            return al_bool((not ((not (ng is None)) and
                (not (tail(ng) is None)) and
                al_num_eq((tail(xa_air_v_attr_eff_mask(attrs, 0, None)) & 28), 0) and
                (xa_air_v_has_attr_p(attrs, "safepoint") is None))))
    elif (al_equal(opstr, "l.alloc") or al_equal(opstr, "l.alloc.fill")):
        return True
    else:
        return (al_bool((not al_num_eq((flags & 65), 0))) or al_equal(opstr, "h.arena.exit"))

# Determines whether an instruction can trigger GC, honoring callee effects and privileged nogc attrs.
def xa_air_v_is_safepoint_p(inst, fn_map, priv_p):
    op = xa_air_inst_op(inst)
    return xa_air_v_safepoint_op_p(inst, str(op), xa_air_v_op_flags(xa_air_op_info(op)), fn_map, priv_p)

# Determines whether the opcode or its attributes consume a unique operand in place.
def xa_air_v_consuming_op_p(opstr, flags, attrs):
    return (
        True
        if (not al_num_eq((flags & 2), 0))
        else (
            True
            if al_equal(opstr, "h.vec.set.reuse")
            else (
                True
                if al_equal(opstr, "h.map.put.reuse")
                else (
                    True
                    if al_equal(opstr, "h.rev.reuse")
                    else (
                        (
                            lambda rattr:
                                (
                                    True
                                    if ((not (rattr is None)) and (not (tail(rattr) is None)))
                                    else al_or(xa_air_v_in_list_p("reuse", attrs), lambda: xa_air_v_in_list_p(sym("reuse"), attrs))
                                )
                        )(xa_air_v_get_attr(attrs, "reuse"))
                        if (not (attrs is None))
                        else None
                    )
                )
            )
        )
    )

# Determines whether an instruction consumes a unique operand in place (reuse flag, op, or attr).
def xa_air_v_is_consuming_p(inst):
    op = xa_air_inst_op(inst)
    return xa_air_v_consuming_op_p(str(op), xa_air_v_op_flags(xa_air_op_info(op)), xa_air_inst_attrs(inst))

# For an SSA value defined by h.refine, returns (parent-var . refined-fact) for refinement-chain walks.
def xa_air_v_refine_info(vname, valtbl, blocks):
    ve = xa_air_v_val_entry(vname, valtbl)
    if (ve is None):
        return None
    else:
        def_op = str(nth(5, ve))
        def_blk = nth(3, ve)
        def_idx = nth(4, ve)
        if (al_equal(def_op, "h.refine") and (def_blk >= 0) and (def_idx >= 0)):
            blk = xa_air_v_blk_at(blocks, def_blk)
            inst = xa_air_v_inst_at(xa_air_blk_insts(blk), def_idx)
            args = xa_air_inst_args(inst)
            p_op = (head(args) if pairp(args) else None)
            f_op = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
            pname = (xa_air_v_op_arg1(p_op) if al_eq(xa_air_v_op_tag(p_op), sym("var")) else None)
            rfact = (xa_air_v_op_arg1(f_op) if al_eq(xa_air_v_op_tag(f_op), sym("imm-fact")) else None)
            return cons(pname, rfact)
        else:
            return None

# Walks an SSA value's h.refine chain (up to 64 steps, cycle-guarded) to fetch a structured fact by key.
def xa_air_v_chain_get_fact_loop(vname, key, valtbl, blocks, visited, steps):
    if ((vname is None) or (steps >= 64) or al_truthy(xa_sb_has_p(vname, visited))):
        return None
    else:
        vf = xa_air_v_val_facts(vname, valtbl)
        h0 = xa_air_v_get_fact(vf, key)
        if (not (h0 is None)):
            return h0
        else:
            ri = xa_air_v_refine_info(vname, valtbl, blocks)
            if (ri is None):
                return None
            else:
                rf = tail(ri)
                h1 = (None if (rf is None) else xa_air_v_get_fact([rf], key))
                if (not (h1 is None)):
                    return h1
                else:
                    return xa_air_v_chain_get_fact_loop(head(ri), key, valtbl, blocks, xa_sb_put(vname, True, visited), al_wrap((steps + 1)))

# Walks an SSA value's h.refine chain to test whether a named refinement fact holds on it or an ancestor.
def xa_air_v_chain_has_fact_loop(vname, key, valtbl, blocks, visited, steps):
    if ((vname is None) or (steps >= 64) or al_truthy(xa_sb_has_p(vname, visited))):
        return None
    else:
        vf = xa_air_v_val_facts(vname, valtbl)
        if al_truthy(xa_air_v_has_fact_p(vf, key)):
            return True
        else:
            ri = xa_air_v_refine_info(vname, valtbl, blocks)
            if (ri is None):
                return None
            else:
                rf = tail(ri)
                if ((not (rf is None)) and al_truthy(xa_air_v_has_fact_p([rf], key))):
                    return True
                else:
                    return xa_air_v_chain_has_fact_loop(head(ri), key, valtbl, blocks, xa_sb_put(vname, True, visited), al_wrap((steps + 1)))

# Follows h.refine parents to test whether an SSA value originates from h.const or static imm-data.
def xa_air_v_val_const_origin_loop(vname, valtbl, blocks, visited, steps):
    if ((vname is None) or (steps >= 64) or al_truthy(xa_sb_has_p(vname, visited))):
        return None
    else:
        ve = xa_air_v_val_entry(vname, valtbl)
        if (ve is None):
            return None
        else:
            def_op = str(nth(5, ve))
            if (al_equal(def_op, "h.const") or al_equal(def_op, "imm-data")):
                return True
            elif al_equal(def_op, "h.refine"):
                ri = xa_air_v_refine_info(vname, valtbl, blocks)
                if (ri is None):
                    return None
                else:
                    return xa_air_v_val_const_origin_loop(head(ri), valtbl, blocks, xa_sb_put(vname, True, visited), al_wrap((steps + 1)))
            else:
                return None

# Checks whether an SSA value is guaranteed immutable via an immutable fact or constant/static-data origin.
def xa_air_v_val_immutable_p(vname, valtbl, blocks):
    return al_or(
        xa_air_v_chain_has_fact_loop(vname, "immutable", valtbl, blocks, {}, 0),
        lambda: xa_air_v_val_const_origin_loop(vname, valtbl, blocks, {}, 0)
    )

# Walks h.refine links back to the underlying root SSA value for aliasing and ownership tracking.
def xa_air_v_refine_root(vname, valtbl, blocks, visited, steps):
    if ((vname is None) or (steps >= 64) or al_truthy(xa_sb_has_p(vname, visited))):
        return vname
    else:
        ri = xa_air_v_refine_info(vname, valtbl, blocks)
        if ((ri is None) or (head(ri) is None)):
            return vname
        else:
            return xa_air_v_refine_root(head(ri), valtbl, blocks, xa_sb_put(vname, True, visited), al_wrap((steps + 1)))

# Tests whether an instruction's operand list contains any static imm-data reference.
def xa_air_v_has_imm_data_arg_p(args):
    if (args is None):
        return None
    elif al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")):
        return True
    else:
        return xa_air_v_has_imm_data_arg_p(tail(args))

# `(kind x k dst)` for `dst = l.shl|l.shr x k` with an i64 var x and dst and a constant count 1..63 (kind 'shl or
# 'shr), else nil: one half of the 64-bit rotate idiom `xa-air-rotl-match` recognizes. The count is compared with
# generic `>=`/`<=` because an `imm-i` past the fixnum range (a BigInt such as 2^62) is a valid i64 immediate.
def xa_air_rot_half(ins, valtbl):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    if ((al_equal(op, "l.shl") or al_equal(op, "l.shr")) and
        pairp(ds) and
        (tail(ds) is None) and
        al_truthy(xa_air_type_eq_p(xa_air_v_param_type(head(ds)), "i64")) and
        pairp(args) and
        pairp(tail(args)) and
        (tail(tail(args)) is None) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_truthy(xa_air_type_eq_p(xa_air_v_op_type(head(args), valtbl), "i64")) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
        numberp(xa_air_v_op_arg1(nth(1, args))) and
        (xa_air_v_op_arg1(nth(1, args)) >= 1) and
        (xa_air_v_op_arg1(nth(1, args)) <= 63)):
        return [
            (sym("shl") if al_equal(op, "l.shl") else sym("shr")),
            xa_air_v_op_arg1(head(args)),
            xa_air_v_op_arg1(nth(1, args)),
            xa_air_v_dst_name(head(ds))
        ]
    else:
        return None

# Destination of `d = l.or|l.xor|l.add a b` (either operand order, i64 d), else nil. The two rotate halves have
# disjoint bits, so all three combine ops give the same word.
def xa_air_rot_comb(ins, a, b):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    if ((al_equal(op, "l.or") or al_equal(op, "l.xor") or al_equal(op, "l.add")) and
        pairp(ds) and
        (tail(ds) is None) and
        al_truthy(xa_air_type_eq_p(xa_air_v_param_type(head(ds)), "i64")) and
        pairp(args) and
        pairp(tail(args)) and
        (tail(tail(args)) is None) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        ((al_equal(xa_air_v_op_arg1(head(args)), a) and al_equal(xa_air_v_op_arg1(nth(1, args)), b)) or
            (al_equal(xa_air_v_op_arg1(head(args)), b) and al_equal(xa_air_v_op_arg1(nth(1, args)), a)))):
        return xa_air_v_dst_name(head(ds))
    else:
        return None

# The 64-bit rotate idiom in the three adjacent instructions at index i: `a = l.shl x k` and `b = l.shr x (64 - k)`
# in either order, then `d = l.or|l.xor|l.add a b`. Returns `(x k d a b)` (d = rotl(x, k) = rotr(x, 64 - k)) or
# nil; a backend may emit one rotate for the three only after proving a and b have no other use.
def xa_air_rotl_match(insts, i, n, valtbl):
    if (al_wrap((i + 3)) > n):
        return None
    else:
        h0 = xa_air_rot_half(xa_air_v_inst_at(insts, i), valtbl)
        h1 = (None if (h0 is None) else xa_air_rot_half(xa_air_v_inst_at(insts, al_wrap((i + 1))), valtbl))
        if ((h1 is None) or
            al_eq(head(h0), head(h1)) or
            (not al_equal(nth(1, h0), nth(1, h1))) or
            (not al_num_eq(al_wrap((nth(2, h0) + nth(2, h1))), 64))):
            return None
        else:
            d = xa_air_rot_comb(xa_air_v_inst_at(insts, al_wrap((i + 2))), nth(3, h0), nth(3, h1))
            if (d is None):
                return None
            else:
                return [nth(1, h0), nth(2, (h0 if al_eq(head(h0), sym("shl")) else h1)), d, nth(3, h0), nth(3, h1)]

# Extracts outgoing CFG edges (target-bid arg-ops nil) from a terminator's blk-ref and sw-arm arguments.
def xa_air_v_term_edges_loop(args, blkidx, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        tag = xa_air_v_op_tag(a)
        if al_eq(tag, sym("blk-ref")):
            bid = xa_sb_get_val(xa_air_v_op_arg1(a), blkidx)
            if (bid is None):
                return xa_air_v_term_edges_loop(tail(args), blkidx, acc)
            else:
                return xa_air_v_term_edges_loop(tail(args), blkidx, cons([bid, xa_air_v_op_arg2(a), None], acc))
        elif al_eq(tag, sym("sw-arm")):
            bref = xa_air_v_op_arg2(a)
            if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")):
                bid = xa_sb_get_val(xa_air_v_op_arg1(bref), blkidx)
                if (bid is None):
                    return xa_air_v_term_edges_loop(tail(args), blkidx, acc)
                else:
                    return xa_air_v_term_edges_loop(tail(args), blkidx, cons([bid, xa_air_v_op_arg2(bref), None], acc))
            else:
                return xa_air_v_term_edges_loop(tail(args), blkidx, acc)
        else:
            return xa_air_v_term_edges_loop(tail(args), blkidx, acc)

# Extracts exception handler CFG edges (target-bid arg-ops t) from h.catch.enter arguments.
def xa_air_v_inst_handler_edges_args(args, blkidx, acc):
    if (args is None):
        return acc
    else:
        a = head(args)
        if al_eq(xa_air_v_op_tag(a), sym("blk-ref")):
            bid = xa_sb_get_val(xa_air_v_op_arg1(a), blkidx)
            if (bid is None):
                return xa_air_v_inst_handler_edges_args(tail(args), blkidx, acc)
            else:
                return xa_air_v_inst_handler_edges_args(tail(args), blkidx, cons([bid, xa_air_v_op_arg2(a), True], acc))
        else:
            return xa_air_v_inst_handler_edges_args(tail(args), blkidx, acc)

# Scans for the sole catch-enter opcode, collecting handler CFG edges and target IDs.
def xa_air_v_catch_edges_insts(insts, i, n, blkidx, acc, targets_m):
    if (i >= n):
        return cons(reverse(acc), targets_m)
    else:
        inst = xa_air_v_inst_at(insts, i)
        op = xa_air_inst_op(inst)
        if al_equal((op if stringp(op) else str(op)), "h.catch.enter"):
            hes = xa_air_v_inst_handler_edges_args(xa_air_inst_args(inst), blkidx, None)
            ntm = (xa_sb_put(head(head(hes)), True, targets_m) if pairp(hes) else targets_m)
            return xa_air_v_catch_edges_insts(insts, al_wrap((i + 1)), n, blkidx, xa_rev_prepend(hes, acc), ntm)
        else:
            return xa_air_v_catch_edges_insts(insts, al_wrap((i + 1)), n, blkidx, acc, targets_m)

# Projects an edge list to unique successors in first-seen order, without a map for ordinary branches.
def xa_air_v_edges_to_succs(edges, acc):
    if (edges is None):
        return xa_air_v_dedup_ints(reverse(acc))
    elif ((acc is None) and (tail(edges) is None)):
        return [head(head(edges))]
    elif ((acc is None) and (tail(tail(edges)) is None)):
        first = head(head(edges))
        second = head(head(tail(edges)))
        if al_num_eq(first, second):
            return [first]
        else:
            return [first, second]
    else:
        return xa_air_v_edges_to_succs(tail(edges), cons(head(head(edges)), acc))

# Records a source block as a predecessor of each target block in the CFG predecessor map.
def xa_air_v_add_preds(from_b, tos, preds_map):
    if (tos is None):
        return preds_map
    else:
        to_b = head(tos)
        cur = xa_sb_get_val(to_b, preds_map)
        return xa_air_v_add_preds(from_b, tail(tos), xa_sb_put(to_b, cons(from_b, cur), preds_map))

# Records outgoing edges (from-b arg-ops handler-p) into each target block's incoming-edge list.
def xa_air_v_add_in_edges(from_b, edges, in_edges_map):
    if (edges is None):
        return in_edges_map
    else:
        ed = head(edges)
        to_b = head(ed)
        arg_ops = nth(1, ed)
        handler_p = nth(2, ed)
        cur = xa_sb_get_val(to_b, in_edges_map)
        return xa_air_v_add_in_edges(from_b, tail(edges), xa_sb_put(to_b, cons([from_b, arg_ops, handler_p], cur), in_edges_map))

# Reverses accumulated predecessor or incoming-edge lists across all blocks to restore block order.
def xa_air_v_rev_map_lists(b, nb, m):
    if (b >= nb):
        return m
    else:
        xs = xa_sb_get_val(b, m)
        if ((xs is None) or (tail(xs) is None)):
            return xa_air_v_rev_map_lists(al_wrap((b + 1)), nb, m)
        else:
            return xa_air_v_rev_map_lists(al_wrap((b + 1)), nb, xa_sb_put(b, reverse(xs), m))

# Builds the full CFG representation (edges, succs, preds, in-edges, handler-targets) across all blocks.
# A fresh build can prepend from the last block down; incremental callers retain the original accumulation order.
def xa_air_v_build_cfg_loop(blocks, b, nb, blkidx, edges_m, succs_m, preds_m, in_edges_m, htargets_m):
    if (al_num_eq(b, 0) and
        mapp(edges_m) and
        mapp(succs_m) and
        mapp(preds_m) and
        mapp(in_edges_m) and
        mapp(htargets_m) and
        al_num_eq(al_len(edges_m), 0) and
        al_num_eq(al_len(succs_m), 0) and
        al_num_eq(al_len(preds_m), 0) and
        al_num_eq(al_len(in_edges_m), 0) and
        al_num_eq(al_len(htargets_m), 0)):
        return xa_air_v_build_cfg_desc(blocks, al_wrap((nb - 1)), blkidx, edges_m, succs_m, preds_m, in_edges_m, htargets_m, True)
    else:
        return xa_air_v_build_cfg_opts(blocks, b, nb, blkidx, edges_m, succs_m, preds_m, in_edges_m, htargets_m, True)

# Build fresh predecessor and incoming-edge tables directly in canonical order. Reverse just a source's
# edges when it has more than one: duplicate-target switch arms and handler edges must keep their order.
# local
def xa_air_v_build_cfg_desc(blocks, b, blkidx, edges_m, succs_m, preds_m, in_edges_m, htargets_m, catch_p):
    if (b < 0):
        return [edges_m, succs_m, preds_m, in_edges_m, htargets_m]
    else:
        blk = xa_air_v_blk_at(blocks, b)
        term = xa_air_blk_term(blk)
        tedges = (None if (term is None) else xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None))
        cres = (
            (
                lambda insts:
                    xa_air_v_catch_edges_insts(insts, 0, xa_air_v_ninsts(insts), blkidx, None, htargets_m)
            )(xa_air_blk_insts(blk))
            if al_truthy(catch_p)
            else None
        )
        alledges = (tedges if (cres is None) else xa_append_fast(tedges, head(cres)))
        succs = xa_air_v_edges_to_succs(alledges, None)
        incoming = (reverse(alledges) if (pairp(alledges) and pairp(tail(alledges))) else alledges)
        return xa_air_v_build_cfg_desc(blocks, al_wrap((b - 1)), blkidx, xa_sb_put(b, alledges, edges_m), xa_sb_put(b, succs, succs_m), xa_air_v_add_preds(b, succs, preds_m), xa_air_v_add_in_edges(b, incoming, in_edges_m), (htargets_m if (cres is None) else tail(cres)), catch_p)

# Shares the CFG construction path while eliding the catch-edge rescan for a known catch-free function.
def xa_air_v_build_cfg_opts(blocks, b, nb, blkidx, edges_m, succs_m, preds_m, in_edges_m, htargets_m, catch_p):
    if (b >= nb):
        return [
            edges_m,
            succs_m,
            xa_air_v_rev_map_lists(0, nb, preds_m),
            xa_air_v_rev_map_lists(0, nb, in_edges_m),
            htargets_m
        ]
    else:
        blk = xa_air_v_blk_at(blocks, b)
        term = xa_air_blk_term(blk)
        tedges = (None if (term is None) else xa_air_v_term_edges_loop(xa_air_term_args(term), blkidx, None))
        cres = (
            (
                lambda insts:
                    xa_air_v_catch_edges_insts(insts, 0, xa_air_v_ninsts(insts), blkidx, None, htargets_m)
            )(xa_air_blk_insts(blk))
            if al_truthy(catch_p)
            else None
        )
        alledges = (tedges if (cres is None) else xa_append_fast(tedges, head(cres)))
        succs = xa_air_v_edges_to_succs(alledges, None)
        return xa_air_v_build_cfg_opts(blocks, al_wrap((b + 1)), nb, blkidx, xa_sb_put(b, alledges, edges_m), xa_sb_put(b, succs, succs_m), xa_air_v_add_preds(b, succs, preds_m), xa_air_v_add_in_edges(b, alledges, in_edges_m), (htargets_m if (cres is None) else tail(cres)), catch_p)

# Iterative DFS computing reverse postorder (RPO) over reachable CFG blocks from the entry block.
def xa_air_v_dfs_rpo_loop(stk, visited, post, succs_m):
    if (stk is None):
        return post
    else:
        top = head(stk)
        return xa_air_v_dfs_rpo_cursor(head(top), tail(top), tail(stk), visited, post, succs_m)

# Keep the current DFS frame in arguments. Only descent saves a frame; already-visited edges
# advance their cursor without allocating, preserving the original successor and RPO order.
# local
def xa_air_v_dfs_rpo_cursor(b, rem_s, parents, visited, post, succs_m):
    if (rem_s is None):
        next = cons(b, post)
        if (parents is None):
            return next
        else:
            top = head(parents)
            return xa_air_v_dfs_rpo_cursor(head(top), tail(top), tail(parents), visited, next, succs_m)
    else:
        s = head(rem_s)
        rest = tail(rem_s)
        if al_truthy(xa_sb_has_p(s, visited)):
            return xa_air_v_dfs_rpo_cursor(b, rest, parents, visited, post, succs_m)
        else:
            return xa_air_v_dfs_rpo_cursor(s, xa_sb_get_val(s, succs_m), cons(cons(b, rest), parents), xa_sb_put(s, True, visited), post, succs_m)

# Maps each reachable block ID to its 0-based RPO index for Cooper-Harvey-Kennedy dominator computation.
def xa_air_v_build_rpo_num(rpo, idx, m):
    if (rpo is None):
        return m
    else:
        return xa_air_v_build_rpo_num(tail(rpo), al_wrap((idx + 1)), xa_sb_put(head(rpo), idx, m))

# Walks a dominator-tree finger upward along idom links until its RPO index is at or before the target.
def xa_air_v_chk_up(f, target, idom, rpo_num):
    rf = xa_sb_get_val(f, rpo_num)
    rt = xa_sb_get_val(target, rpo_num)
    if (rf > rt):
        return xa_air_v_chk_up(xa_sb_get_val(f, idom), target, idom, rpo_num)
    else:
        return f

# Computes the nearest common dominator of two blocks using the Cooper-Harvey-Kennedy two-finger algorithm.
def xa_air_v_chk_intersect(b1, b2, idom, rpo_num):
    if al_num_eq(b1, b2):
        return b1
    else:
        f1 = xa_air_v_chk_up(b1, b2, idom, rpo_num)
        f2 = xa_air_v_chk_up(b2, f1, idom, rpo_num)
        return xa_air_v_chk_intersect(f1, f2, idom, rpo_num)

# Finds the first predecessor of a block that already has a computed idom entry.
def xa_air_v_chk_first_pred(preds, idom):
    if (preds is None):
        return None
    elif (not al_truthy(xa_sb_has_p(head(preds), idom))):
        return xa_air_v_chk_first_pred(tail(preds), idom)
    else:
        return cons(head(preds), tail(preds))

# Intersects all processed predecessors' dominator chains to compute a block's new immediate dominator.
def xa_air_v_chk_merge_preds(preds, cur_idom, idom, rpo_num):
    if (preds is None):
        return cur_idom
    else:
        p = head(preds)
        if (not al_truthy(xa_sb_has_p(p, idom))):
            return xa_air_v_chk_merge_preds(tail(preds), cur_idom, idom, rpo_num)
        else:
            return xa_air_v_chk_merge_preds(tail(preds), xa_air_v_chk_intersect(p, cur_idom, idom, rpo_num), idom, rpo_num)

# Runs one iterative Cooper-Harvey-Kennedy pass over RPO blocks, returning updated idom map and changed flag.
def xa_air_v_chk_pass(rpo, preds_m, idom, rpo_num, changed):
    if (rpo is None):
        return cons(idom, changed)
    else:
        b = head(rpo)
        if al_num_eq(b, 0):
            return xa_air_v_chk_pass(tail(rpo), preds_m, idom, rpo_num, changed)
        else:
            ps = xa_sb_get_val(b, preds_m)
            fp = xa_air_v_chk_first_pred(ps, idom)
            if (fp is None):
                return xa_air_v_chk_pass(tail(rpo), preds_m, idom, rpo_num, changed)
            else:
                new_id = xa_air_v_chk_merge_preds(tail(fp), head(fp), idom, rpo_num)
                old_id = xa_sb_get_val(b, idom)
                if ((old_id is None) or (not al_num_eq(old_id, new_id))):
                    return xa_air_v_chk_pass(tail(rpo), preds_m, xa_sb_put(b, new_id, idom), rpo_num, True)
                else:
                    return xa_air_v_chk_pass(tail(rpo), preds_m, idom, rpo_num, changed)

# Iterates CHK dominator passes until convergence to produce the exact immediate-dominator tree.
def xa_air_v_compute_idom_loop(rpo, preds_m, idom, rpo_num):
    res = xa_air_v_chk_pass(rpo, preds_m, idom, rpo_num, None)
    if (tail(res) is None):
        return head(res)
    else:
        return xa_air_v_compute_idom_loop(rpo, preds_m, head(res), rpo_num)

# Tests whether block a dominates block b by walking idom links toward the entry block.
def xa_air_v_dom_p(a, b, idom):
    if al_num_eq(a, b):
        return True
    elif al_num_eq(b, 0):
        return None
    else:
        p = xa_sb_get_val(b, idom)
        if (p is None):
            return None
        elif al_num_eq(p, b):
            return None
        else:
            return xa_air_v_dom_p(a, p, idom)

# Verifies that every SSA variable used at (b, idx) is strictly dominated by its defining site.
def xa_air_v_check_var_dom(vars, b, idx, reachable_p, valtbl, idom, fn_name, blk_name, src, errs):
    if (vars is None):
        return errs
    else:
        vn = head(vars)
        ve = xa_air_v_val_entry(vn, valtbl)
        if (ve is None):
            return xa_air_v_check_var_dom(tail(vars), b, idx, reachable_p, valtbl, idom, fn_name, blk_name, src, errs)
        else:
            def_blk = nth(3, ve)
            def_idx = nth(4, ve)
            def_op = str(nth(5, ve))
            ok = ((al_bool((def_idx < 0)) or (al_bool((def_idx < idx)) or al_equal(def_op, "param"))) if al_num_eq(def_blk, b) else (True if (reachable_p is None) else xa_air_v_dom_p(def_blk, b, idom)))
            if al_truthy(ok):
                return xa_air_v_check_var_dom(tail(vars), b, idx, reachable_p, valtbl, idom, fn_name, blk_name, src, errs)
            else:
                return xa_air_v_check_var_dom(tail(vars), b, idx, reachable_p, valtbl, idom, fn_name, blk_name, src, xa_air_v_push_err(errs, fn_name, blk_name, src, xa_cat5(
                    "SSA dominance violation: use of ",
                    str(vn),
                    " (defined in blk ",
                    str(def_blk),
                    xa_cat3(" idx ", str(def_idx), ") not dominated")
                )))

# Checks SSA dominance for all operand uses across a block's instruction sequence.
def xa_air_v_check_dom_insts(insts, i, n, b, reachable_p, valtbl, idom, fn_name, blk_name, errs):
    if (i >= n):
        return errs
    else:
        inst = xa_air_v_inst_at(insts, i)
        vars = xa_air_v_inst_vars(inst)
        e1 = xa_air_v_check_var_dom(vars, b, i, reachable_p, valtbl, idom, fn_name, blk_name, xa_air_inst_src(inst), errs)
        return xa_air_v_check_dom_insts(insts, al_wrap((i + 1)), n, b, reachable_p, valtbl, idom, fn_name, blk_name, e1)

# Checks SSA dominance across all blocks and rejects orphan handler blocks untargeted by reachable h.catch.enter.
def xa_air_v_check_dom_blks(blocks, b, nb, rpo_num, valtbl, idom, htargets_m, fn_name, errs):
    if (b >= nb):
        return errs
    else:
        blk = xa_air_v_blk_at(blocks, b)
        bname = xa_air_blk_name(blk)
        insts = xa_air_blk_insts(blk)
        n = xa_air_v_ninsts(insts)
        reachable_p = xa_sb_has_p(b, rpo_num)
        is_h = xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")
        e0 = (
            xa_air_v_push_err(errs, fn_name, bname, None, "Orphan handler block not targeted by any reachable h.catch.enter")
            if (al_truthy(is_h) and ((reachable_p is None) or (not al_truthy(xa_sb_has_p(b, htargets_m)))))
            else errs
        )
        e1 = xa_air_v_check_dom_insts(insts, 0, n, b, reachable_p, valtbl, idom, fn_name, bname, e0)
        term = xa_air_blk_term(blk)
        e2 = (
            e1
            if (term is None)
            else xa_air_v_check_var_dom(xa_air_v_term_vars(term), b, n, reachable_p, valtbl, idom, fn_name, bname, xa_air_term_src(term), e1)
        )
        return xa_air_v_check_dom_blks(blocks, al_wrap((b + 1)), nb, rpo_num, valtbl, idom, htargets_m, fn_name, e2)

# Enforces that edges into a unique block param pass a single-use, non-constant unique variable.
def xa_air_v_check_unique_edge_params(arg_ops, bparams, idx, valtbl, blocks, uses_m, fn_name, blk_name, errs):
    if ((arg_ops is None) or (bparams is None)):
        return errs
    else:
        bp = head(bparams)
        aop = head(arg_ops)
        bfacts = xa_air_v_param_facts(bp)
        bname = xa_air_v_param_name(bp)
        is_u = al_or(
            xa_air_v_has_fact_p(bfacts, "unique"),
            lambda: xa_air_v_has_fact_p(xa_air_v_val_facts(bname, valtbl), "unique")
        )
        if (is_u is None):
            return xa_air_v_check_unique_edge_params(tail(arg_ops), tail(bparams), al_wrap((idx + 1)), valtbl, blocks, uses_m, fn_name, blk_name, errs)
        elif (al_eq(xa_air_v_op_tag(aop), sym("var")) and
            al_truthy((
                lambda anm:
                    (
                        al_bool((xa_air_v_val_const_origin_loop(anm, valtbl, blocks, {}, 0) is None))
                        if al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(anm, valtbl), "unique"))
                        else None
                    )
            )(xa_air_v_op_arg1(aop)))):
            anm = xa_air_v_op_arg1(aop)
            aroot = xa_air_v_refine_root(anm, valtbl, blocks, {}, 0)
            uc = (lambda u: (0 if (u is None) else u))(xa_sb_get_val(aroot, uses_m))
            e1 = (
                xa_air_v_push_err(errs, fn_name, blk_name, None, ("Block param " + (str(bname) + (" carries unique fact but edge arg " + (str(anm) + " has multiple uses")))))
                if (uc > 1)
                else errs
            )
            return xa_air_v_check_unique_edge_params(tail(arg_ops), tail(bparams), al_wrap((idx + 1)), valtbl, blocks, uses_m, fn_name, blk_name, e1)
        else:
            return xa_air_v_check_unique_edge_params(tail(arg_ops), tail(bparams), al_wrap((idx + 1)), valtbl, blocks, uses_m, fn_name, blk_name, xa_air_v_push_err(errs, fn_name, blk_name, None, ("Block param " + (str(bname) + " carries unique fact but edge passes non-unique or constant arg"))))

# Checks all incoming CFG edges to a block against its unique block parameters.
def xa_air_v_check_unique_edges_loop(in_edges, bparams, valtbl, blocks, uses_m, fn_name, blk_name, errs):
    if (in_edges is None):
        return errs
    else:
        ed = head(in_edges)
        return xa_air_v_check_unique_edges_loop(tail(in_edges), bparams, valtbl, blocks, uses_m, fn_name, blk_name, xa_air_v_check_unique_edge_params(nth(1, ed), bparams, 0, valtbl, blocks, uses_m, fn_name, blk_name, errs))

# Audits unique block-parameter ownership transfer across all non-entry blocks using root use counts.
def xa_air_v_check_unique_blks_uses(blocks, b, nb, in_edges_m, valtbl, uses_m, fn_name, errs):
    if (b >= nb):
        return errs
    else:
        blk = xa_air_v_blk_at(blocks, b)
        bname = xa_air_blk_name(blk)
        bparams = xa_air_blk_params(blk)
        ies = xa_sb_get_val(b, in_edges_m)
        e1 = (
            errs
            if (al_num_eq(b, 0) or (ies is None))
            else xa_air_v_check_unique_edges_loop(ies, bparams, valtbl, blocks, uses_m, fn_name, bname, errs)
        )
        return xa_air_v_check_unique_blks_uses(blocks, al_wrap((b + 1)), nb, in_edges_m, valtbl, uses_m, fn_name, e1)

# Find the data label recorded for the identical source datum object `src` in bucket `ents`, scanning at most `lim`
# recent entries to stay linear on pathological identical-content tables, or nil.
def xa_air_l_ident_find(ents, src, lim):
    if ((ents is None) or (lim <= 0)):
        return None
    elif al_eq(head(head(ents)), src):
        return tail(head(ents))
    else:
        return xa_air_l_ident_find(tail(ents), src, al_wrap((lim - 1)))

# Compute a cheap deterministic `datatbl` bucket key for source-identity lookup so distinct literals do not trigger
# O(n^2) linear scans and large (>128-node) literals avoid megabyte formatting.
def xa_air_l_ident_bkey(kind, payload):
    if al_equal(kind, "vec"):
        if al_truthy(xa_air_l_small_sexp_p(payload, None, 128)):
            return ("QV:" + xa_std_format_sexp(payload))
        else:
            return ("QVL:" + number_to_string(al_len(payload)))
    elif al_truthy(xa_air_l_small_sexp_p(payload, None, 128)):
        return ("QP:" + xa_std_format_sexp(payload))
    elif symbolp(head(payload)):
        return ("QPL:S:" + symbol_to_string(head(payload)))
    else:
        return "QPL:"

# Reuse the module data label recorded for the identical source datum object `src` (bucketed by `kind` and compact
# content or coarse shape, checking the newest 256 entries), or allocate a fresh label preserving per-occurrence identity.
def xa_air_l_ident_data(pfx, kind, src, payload, st):
    tbl = xa_air_l_st_datatbl(st)
    bkey = xa_air_l_ident_bkey(kind, payload)
    ents = tbl.get(bkey)
    hit = xa_air_l_ident_find(ents, src, 256)
    if (not (hit is None)):
        return cons(hit, st)
    else:
        did = xa_air_l_st_dataid(st)
        lbl = (pfx + number_to_string(did))
        ntbl = map_put(tbl, bkey, cons(cons(src, lbl), ents))
        ndata = cons([lbl, kind, payload], xa_air_l_st_datarev(st))
        st1 = xa_air_l_st_set_data(st, ntbl, ndata, al_wrap((did + 1)))
        return cons(lbl, st1)

# Classify portable non-allocating FFI runtime helpers shared by x86-64, AArch64, and wasm32 call.rt sites so they
# omit safepoint flags and avoid forcing counted GC frames.
def xa_air_ffi_nogc_p(nm):
    return (
        True
        if al_equal(nm, "rt_ffi_find_json_special")
        else (
            True
            if al_equal(nm, "rt_ffi_skip_json_ws")
            else (
                True
                if al_equal(nm, "rt_ffi_span_eq")
                else (
                    True
                    if al_equal(nm, "rt_ffi_memeq")
                    else (
                        True
                        if al_equal(nm, "rt_ffi_copy_at")
                        else (
                            True
                            if al_equal(nm, "rt_ffi_memcpy")
                            else (
                                True
                                if al_equal(nm, "rt_ffi_memset")
                                else (
                                    True
                                    if al_equal(nm, "rt_ffi_read_u8")
                                    else (
                                        True
                                        if al_equal(nm, "rt_ffi_write_u8")
                                        else (
                                            True
                                            if al_equal(nm, "rt_ffi_read_i64_fx")
                                            else (
                                                True
                                                if al_equal(nm, "rt_ffi_read_i32")
                                                else (
                                                    True
                                                    if al_equal(nm, "rt_ffi_read_u32")
                                                    else (
                                                        True
                                                        if al_equal(nm, "rt_ffi_write_i32")
                                                        else (
                                                            True
                                                            if al_equal(nm, "rt_ffi_write_i64")
                                                            else (
                                                                True
                                                                if al_equal(nm, "rt_ffi_write_f64")
                                                                else (
                                                                    True
                                                                    if al_equal(nm, "rt_ffi_write_f32")
                                                                    else (
                                                                        True
                                                                        if al_equal(nm, "rt_ffi_read_u32_be")
                                                                        else (
                                                                            True
                                                                            if al_equal(nm, "rt_ffi_write_u32_be")
                                                                            else (
                                                                                True
                                                                                if al_equal(nm, "rt_ffi_write_u64_be")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(nm, "rt_ffi_f64_dot_ptr_u")
                                                                                    else (
                                                                                        True
                                                                                        if al_equal(nm, "rt_ffi_scan_copy_json_str")
                                                                                        else (
                                                                                            True
                                                                                            if al_equal(nm, "rt_ffi_parse_i64_to")
                                                                                            else (
                                                                                                True
                                                                                                if al_equal(nm, "rt_ffi_parse_f64_to")
                                                                                                else (
                                                                                                    True
                                                                                                    if al_equal(nm, "rt_ffi_read_leb128_to")
                                                                                                    else (
                                                                                                        True
                                                                                                        if al_equal(nm, "rt_ffi_read_zigzag_to")
                                                                                                        else (
                                                                                                            True
                                                                                                            if al_equal(nm, "rt_ffi_read_zigzag_array")
                                                                                                            else (
                                                                                                                True
                                                                                                                if al_equal(nm, "rt_ffi_write_leb128")
                                                                                                                else (
                                                                                                                    True
                                                                                                                    if al_equal(nm, "rt_ffi_write_zigzag")
                                                                                                                    else (
                                                                                                                        True
                                                                                                                        if al_equal(nm, "rt_ffi_write_zigzag_from")
                                                                                                                        else (
                                                                                                                            True
                                                                                                                            if al_equal(nm, "rt_ffi_write_zigzag_array")
                                                                                                                            else (
                                                                                                                                True
                                                                                                                                if al_equal(nm, "rt_ffi_write_bytes")
                                                                                                                                else (True if al_equal(nm, "rt_ffi_write_i64_dec") else xa_word_rt_zc_ffi_p(nm))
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

# Returns `(arch nargs ndsts sysreg-dir)` for a known privileged `l.isa` intrinsic kind, or nil when unknown.
def xa_air_isa_info(kind):
    if (al_equal(kind, "x64-in8") or
        al_equal(kind, "x64-in16") or
        al_equal(kind, "x64-in32") or
        al_equal(kind, "x64-rdmsr")):
        return ["x64", 1, 1, None]
    elif (al_equal(kind, "x64-out8") or
        al_equal(kind, "x64-out16") or
        al_equal(kind, "x64-out32") or
        al_equal(kind, "x64-wrmsr")):
        return ["x64", 2, 0, None]
    elif al_equal(kind, "x64-cpuid"):
        return ["x64", 2, 4, None]
    elif al_equal(kind, "x64-rdtsc"):
        return ["x64", 0, 1, None]
    elif (al_equal(kind, "x64-rdrand") or al_equal(kind, "x64-rdseed")):
        return ["x64", 0, 2, None]
    elif al_equal(kind, "x64-hlt"):
        return ["x64", 0, 0, None]
    elif al_equal(kind, "a64-mrs"):
        return ["a64", 0, 1, "r"]
    elif al_equal(kind, "a64-msr"):
        return ["a64", 1, 0, "w"]
    elif (al_equal(kind, "a64-rndr") or al_equal(kind, "a64-rndrrs")):
        return ["a64", 0, 2, None]
    elif (al_equal(kind, "a64-hvc0") or al_equal(kind, "a64-smc0")):
        return ["a64", 4, 4, None]
    elif (al_equal(kind, "a64-wfi") or
        al_equal(kind, "a64-dsb-sy") or
        al_equal(kind, "a64-dsb-ish") or
        al_equal(kind, "a64-dsb-ishst") or
        al_equal(kind, "a64-isb")):
        return ["a64", 0, 0, None]
    elif (al_equal(kind, "a64-dc-cvac") or
        al_equal(kind, "a64-dc-civac") or
        al_equal(kind, "a64-dc-ivac") or
        al_equal(kind, "a64-ic-ivau")):
        return ["a64", 1, 0, None]
    else:
        return None

# Tail-recursively compares two strings of equal length ASCII case-insensitively.
# local
def xa_air_ascii_eq_ci_loop(a, b, i, n):
    if (i >= n):
        return True
    else:
        ca = al_at(a, i)
        cb = al_at(b, i)
        ua = (al_wrap((ca - 32)) if ((ca >= 97) and (ca <= 122)) else ca)
        ub = (al_wrap((cb - 32)) if ((cb >= 97) and (cb <= 122)) else cb)
        if al_num_eq(ua, ub):
            return xa_air_ascii_eq_ci_loop(a, b, al_wrap((i + 1)), n)
        else:
            return None

# True when string `a` equals ASCII uppercase string `b` case-insensitively.
# local
def xa_air_ascii_eq_ci(a, b):
    return (
        (xa_air_ascii_eq_ci_loop(a, b, 0, al_len(b)) if al_num_eq(al_len(a), al_len(b)) else None)
        if stringp(a)
        else None
    )

# Returns `(enc15 access)` (`"ro"`, `"wo"`, or `"rw"`) for an allowlisted AArch64 system register, or nil.
def xa_air_a64_sysreg_info(name):
    if al_truthy(xa_air_ascii_eq_ci(name, "CNTVCT_EL0")):
        return [24322, "ro"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "CNTFRQ_EL0")):
        return [24320, "ro"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "CNTV_CTL_EL0")):
        return [24345, "rw"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "CNTV_CVAL_EL0")):
        return [24346, "rw"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "CNTV_TVAL_EL0")):
        return [24344, "rw"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "MPIDR_EL1")):
        return [16389, "ro"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ID_AA64ISAR0_EL1")):
        return [16432, "ro"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "RNDR")):
        return [22816, "ro"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "RNDRRS")):
        return [22817, "ro"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_PMR_EL1")):
        return [16944, "rw"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_IAR0_EL1")):
        return [17984, "ro"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_EOIR0_EL1")):
        return [17985, "wo"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_HPPIR0_EL1")):
        return [17986, "ro"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_BPR0_EL1")):
        return [17987, "rw"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_DIR_EL1")):
        return [18009, "wo"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_RPR_EL1")):
        return [18011, "ro"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_SGI1R_EL1")):
        return [18013, "wo"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_ASGI1R_EL1")):
        return [18014, "wo"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_SGI0R_EL1")):
        return [18015, "wo"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_IAR1_EL1")):
        return [18016, "ro"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_EOIR1_EL1")):
        return [18017, "wo"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_HPPIR1_EL1")):
        return [18018, "ro"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_BPR1_EL1")):
        return [18019, "rw"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_CTLR_EL1")):
        return [18020, "rw"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_SRE_EL1")):
        return [18021, "rw"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_IGRPEN0_EL1")):
        return [18022, "rw"]
    elif al_truthy(xa_air_ascii_eq_ci(name, "ICC_IGRPEN1_EL1")):
        return [18023, "rw"]
    else:
        return None

# Checks that every operand in `args` has type `i64` for `l.isa`.
# local
def xa_air_v_check_isa_args(args, valtbl, fn_name, blk_name, src, errs):
    if (args is None):
        return errs
    else:
        ty = xa_air_v_op_type(head(args), valtbl)
        e1 = (
            errs
            if ((not (ty is None)) and al_truthy(xa_air_v_type_is_p(ty, "i64")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.isa operands must have type i64")
        )
        return xa_air_v_check_isa_args(tail(args), valtbl, fn_name, blk_name, src, e1)

# Checks that every destination in `dsts` has type `i64` for `l.isa`.
# local
def xa_air_v_check_isa_dsts(dsts, fn_name, blk_name, src, errs):
    if (dsts is None):
        return errs
    else:
        ty = xa_air_v_param_type(head(dsts))
        e1 = (
            errs
            if al_truthy(xa_air_v_type_is_p(ty, "i64"))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.isa destinations must have type i64")
        )
        return xa_air_v_check_isa_dsts(tail(dsts), fn_name, blk_name, src, e1)

# Fail-closed AIR verifier check for privileged `l.isa` instructions (kind, arity, i64 types, and sysreg allowlist).
def xa_air_v_check_isa_inst(inst, valtbl, fn_name, blk_name, errs):
    attrs = xa_air_inst_attrs(inst)
    args = xa_air_inst_args(inst)
    dsts = xa_air_inst_dsts(inst)
    src = xa_air_inst_src(inst)
    ka = xa_air_v_get_attr(attrs, "isa")
    kind = (tail(ka) if ((not (ka is None)) and stringp(tail(ka))) else None)
    info = (None if (kind is None) else xa_air_isa_info(kind))
    if (info is None):
        return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.isa requires valid (attr isa ...) kind")
    else:
        nargs = nth(1, info)
        ndsts = nth(2, info)
        sdir = nth(3, info)
        e1 = (
            errs
            if al_num_eq(xa_list_len(args), nargs)
            else xa_air_v_push_err(errs, fn_name, blk_name, src, ("l.isa wrong arg count for " + kind))
        )
        e2 = (
            e1
            if al_num_eq(xa_list_len(dsts), ndsts)
            else xa_air_v_push_err(e1, fn_name, blk_name, src, ("l.isa wrong dst count for " + kind))
        )
        e3 = xa_air_v_check_isa_args(args, valtbl, fn_name, blk_name, src, e2)
        e4 = xa_air_v_check_isa_dsts(dsts, fn_name, blk_name, src, e3)
        sa = xa_air_v_get_attr(attrs, "sysreg")
        if (sdir is None):
            if (sa is None):
                return e4
            else:
                return xa_air_v_push_err(e4, fn_name, blk_name, src, ("l.isa unexpected sysreg attr for " + kind))
        else:
            sname = (tail(sa) if ((not (sa is None)) and stringp(tail(sa))) else None)
            sinfo = (None if (sname is None) else xa_air_a64_sysreg_info(sname))
            if (sinfo is None):
                return xa_air_v_push_err(e4, fn_name, blk_name, src, "l.isa unknown or disallowed AArch64 sysreg")
            elif (al_equal(sdir, "r") and al_equal(nth(1, sinfo), "wo")):
                return xa_air_v_push_err(e4, fn_name, blk_name, src, ("l.isa cannot read write-only sysreg " + sname))
            elif (al_equal(sdir, "w") and al_equal(nth(1, sinfo), "ro")):
                return xa_air_v_push_err(e4, fn_name, blk_name, src, ("l.isa cannot write read-only sysreg " + sname))
            else:
                return e4

# True when every word of multi-word bitset `bs` is zero.
# local
def xa_air_v_bs_zero_loop(bs: list[int], i: int, nw: int) -> bool:
    if (i >= nw):
        return True
    elif (not al_num_eq(al_vec_ref(bs, i), 0)):
        return None
    else:
        return xa_air_v_bs_zero_loop(bs, al_wrap((i + 1)), nw)

# True when bitset `bs` (single `i64` for `nw = 1`, else `i64-vec` of `nw` words) is empty.
# local
def xa_air_v_bs_empty_p(bs, nw: int) -> bool:
    if al_num_eq(nw, 1):
        return al_bool(al_num_eq(bs, 0))
    else:
        return xa_air_v_bs_zero_loop(bs, 0, nw)

# True when bit `bit` is set in bitset `bs`.
# local
def xa_air_v_bs_has_p(bs, bit: int, nw: int) -> bool:
    if al_num_eq(nw, 1):
        return al_bool((not al_num_eq((bs & al_wrap((1 << (bit & 63)))), 0)))
    else:
        return al_bool((not al_num_eq((al_vec_ref(bs, al_wrap((bit // 58))) & al_wrap((1 << ((bit % 58) & 63)))), 0)))

# Returns bitset `bs` with `bit` set (reusing `bs` when already set).
# local
def xa_air_v_bs_set(bs, bit: int, nw: int):
    if al_num_eq(nw, 1):
        return (bs | al_wrap((1 << (bit & 63))))
    else:
        w = al_wrap((bit // 58))
        m = al_wrap((1 << ((bit % 58) & 63)))
        old = al_vec_ref(bs, w)
        if (not al_num_eq((old & m), 0)):
            return bs
        else:
            return i64_vec_set(bs, w, (old | m))

# Returns bitset `bs` with `bit` cleared (reusing `bs` when already clear).
# local
def xa_air_v_bs_del(bs, bit: int, nw: int):
    if al_num_eq(nw, 1):
        return (bs & (-1 ^ al_wrap((1 << (bit & 63)))))
    else:
        w = al_wrap((bit // 58))
        m = al_wrap((1 << ((bit % 58) & 63)))
        old = al_vec_ref(bs, w)
        if al_num_eq((old & m), 0):
            return bs
        else:
            return i64_vec_set(bs, w, (old & (-1 ^ m)))

# True when every bit of `b` is already set in `a`.
# local
def xa_air_v_bs_sub_loop(a: list[int], b: list[int], i: int, nw: int) -> bool:
    if (i >= nw):
        return True
    elif (not al_num_eq((al_vec_ref(b, i) & (-1 ^ al_vec_ref(a, i))), 0)):
        return None
    else:
        return xa_air_v_bs_sub_loop(a, b, al_wrap((i + 1)), nw)

# Fills `!i64-vec` `dst` with word-wise OR of `a` and `b`.
# local
# !unique: dst: !i64-vec, -> !i64-vec
def xa_air_v_bs_or_loop(a: list[int], b: list[int], i: int, nw: int, dst: list[int]) -> list[int]:
    if (i >= nw):
        return dst
    else:
        return xa_air_v_bs_or_loop(a, b, al_wrap((i + 1)), nw, i64_vec_set(dst, i, (al_vec_ref(a, i) | al_vec_ref(b, i))))

# Union of bitsets `a` and `b`, returning `a` identically (zero allocation) whenever `b` is a subset of `a`.
# local
def xa_air_v_bs_or(a, b, nw: int):
    if al_num_eq(nw, 1):
        return (a | b)
    elif al_eq(a, b):
        return a
    elif al_truthy(xa_air_v_bs_sub_loop(a, b, 0, nw)):
        return a
    else:
        return xa_air_v_bs_or_loop(a, b, 0, nw, ([0] * nw))

# Registers `ptr` fparams, all block params, and `ptr` inst dsts into `(pmap nid has-ptr)` in one `!map` tail loop.
# local
# !unique: pmap: !map
def xa_air_v_p1_col_all(fparams, blocks, b: int, nb: int, bparams, b0_p: bool, i: int, insts, ni: int, dsts, valtbl, pmap: dict[Any, Any], nid: int, has_ptr):
    if pairp(fparams):
        p = head(fparams)
        nm = xa_air_v_param_name(p)
        is_p = al_or(
            xa_air_v_type_is_p(xa_air_v_param_type(p), "ptr"),
            lambda: xa_air_v_type_is_p(xa_air_v_val_type(nm, valtbl), "ptr")
        )
        if (al_truthy(is_p) and (not (nm in pmap))):
            return xa_air_v_p1_col_all(tail(fparams), blocks, b, nb, bparams, b0_p, i, insts, ni, dsts, valtbl, map_put(pmap, nm, nid), al_wrap((nid + 1)), True)
        else:
            return xa_air_v_p1_col_all(tail(fparams), blocks, b, nb, bparams, b0_p, i, insts, ni, dsts, valtbl, pmap, nid, (has_ptr if al_truthy(has_ptr) else is_p))
    elif pairp(bparams):
        p = head(bparams)
        nm = xa_air_v_param_name(p)
        is_p = (
            al_or(
                xa_air_v_type_is_p(xa_air_v_param_type(p), "ptr"),
                lambda: xa_air_v_type_is_p(xa_air_v_val_type(nm, valtbl), "ptr")
            )
            if al_truthy(b0_p)
            else None
        )
        if (not (nm in pmap)):
            return xa_air_v_p1_col_all(None, blocks, b, nb, tail(bparams), b0_p, i, insts, ni, dsts, valtbl, map_put(pmap, nm, nid), al_wrap((nid + 1)), (has_ptr if al_truthy(has_ptr) else is_p))
        else:
            return xa_air_v_p1_col_all(None, blocks, b, nb, tail(bparams), b0_p, i, insts, ni, dsts, valtbl, pmap, nid, (has_ptr if al_truthy(has_ptr) else is_p))
    elif pairp(dsts):
        d = head(dsts)
        is_p = xa_air_v_type_is_p(xa_air_v_param_type(d), "ptr")
        nm = (xa_air_v_dst_name(d) if al_truthy(is_p) else None)
        if (al_truthy(is_p) and (not (nm in pmap))):
            return xa_air_v_p1_col_all(None, blocks, b, nb, None, None, i, insts, ni, tail(dsts), valtbl, map_put(pmap, nm, nid), al_wrap((nid + 1)), True)
        else:
            return xa_air_v_p1_col_all(None, blocks, b, nb, None, None, i, insts, ni, tail(dsts), valtbl, pmap, nid, (has_ptr if al_truthy(has_ptr) else is_p))
    elif (i < ni):
        ds = xa_air_inst_dsts(al_vec_ref(insts, i))
        return xa_air_v_p1_col_all(None, blocks, b, nb, None, None, al_wrap((i + 1)), insts, ni, ds, valtbl, pmap, nid, has_ptr)
    elif (b >= nb):
        return [pmap, nid, has_ptr]
    else:
        blk = al_vec_ref(blocks, b)
        is_ = xa_air_blk_insts(blk)
        return xa_air_v_p1_col_all(None, blocks, al_wrap((b + 1)), nb, xa_air_blk_params(blk), al_bool(al_num_eq(b, 0)), 0, is_, al_len(is_), None, valtbl, pmap, nid, has_ptr)

# Seeds entry bitset with `ptr`-typed function or entry-block parameters.
# local
def xa_air_v_p1_bs_seed(params, valtbl, pmap, bs, nw: int):
    if (params is None):
        return bs
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        is_p = al_or(
            xa_air_v_type_is_p(xa_air_v_param_type(p), "ptr"),
            lambda: xa_air_v_type_is_p(xa_air_v_val_type(nm, valtbl), "ptr")
        )
        bit = (pmap.get(nm) if al_truthy(is_p) else None)
        return xa_air_v_p1_bs_seed(tail(params), valtbl, pmap, (bs if (bit is None) else xa_air_v_bs_set(bs, bit, nw)), nw)

# Clears all names in `dsts` from bitset `bs`.
# local
def xa_air_v_p1_bs_del_dsts(dsts, bs, pmap, nw: int):
    if (dsts is None):
        return bs
    else:
        bit = pmap.get(xa_air_v_dst_name(head(dsts)))
        return xa_air_v_p1_bs_del_dsts(tail(dsts), (bs if (bit is None) else xa_air_v_bs_del(bs, bit, nw)), pmap, nw)

# Clears all names in `params` from bitset `bs`.
# local
def xa_air_v_p1_bs_del_params(params, bs, pmap, nw: int):
    if (params is None):
        return bs
    else:
        bit = pmap.get(xa_air_v_param_name(head(params)))
        return xa_air_v_p1_bs_del_params(tail(params), (bs if (bit is None) else xa_air_v_bs_del(bs, bit, nw)), pmap, nw)

# Adds all `ptr`-typed names in `dsts` to bitset `bs`.
# local
def xa_air_v_p1_bs_add_ptrs(dsts, bs, pmap, nw: int):
    if (dsts is None):
        return bs
    else:
        d = head(dsts)
        bit = (
            pmap.get(xa_air_v_dst_name(d))
            if al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(d), "ptr"))
            else None
        )
        return xa_air_v_p1_bs_add_ptrs(tail(dsts), (bs if (bit is None) else xa_air_v_bs_set(bs, bit, nw)), pmap, nw)

# True when any top-level `var` operand of `args` is set in bitset `bs`.
# local
def xa_air_v_p1_bs_args_any_p(args, bs, pmap, nw: int):
    if (args is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_truthy((
            lambda bit:
                (xa_air_v_bs_has_p(bs, bit, nw) if (not (bit is None)) else None)
        )(pmap.get(xa_air_v_op_arg1(head(args)))))):
        return True
    else:
        return xa_air_v_p1_bs_args_any_p(tail(args), bs, pmap, nw)

# True when a store or atomic writes a live SSA `ptr` (set in `defd`) into memory.
# local
def xa_air_v_p1_bs_stores_ptr_p(opstr, args, defd, pmap, nw: int):
    return (
        (
            lambda v:
                (
                    (
                        lambda bit:
                            (xa_air_v_bs_has_p(defd, bit, nw) if (not (bit is None)) else None)
                    )(pmap.get(xa_air_v_op_arg1(v)))
                    if al_eq(xa_air_v_op_tag(v), sym("var"))
                    else None
                )
        )(xa_air_v_last_arg(args))
        if al_truthy(xa_air_v_ptr_mem_store_op_p(opstr))
        else None
    )

# Emits Rule P1 errors for any variable in `vars` set in `poisoned`.
# local
def xa_air_v_p1_bs_chk_vars(vars, poisoned, pmap, nw: int, fn_name, blk_name, src, errs):
    if (vars is None):
        return errs
    else:
        vn = head(vars)
        bit = pmap.get(vn)
        if ((not (bit is None)) and al_truthy(xa_air_v_bs_has_p(poisoned, bit, nw))):
            return xa_air_v_p1_bs_chk_vars(tail(vars), poisoned, pmap, nw, fn_name, blk_name, src, xa_air_v_push_err(errs, fn_name, blk_name, src, ("Rule P1 violation: ptr " + (str(vn) + " used after a safepoint"))))
        else:
            return xa_air_v_p1_bs_chk_vars(tail(vars), poisoned, pmap, nw, fn_name, blk_name, src, errs)

# Emits Rule P1 errors for any live heap `ptr` in `vars` passed to a safepointing unknown call.
# local
def xa_air_v_p1_bs_chk_call(vars, defd, pmap, nw: int, opstr, fn_name, blk_name, src, errs):
    if (vars is None):
        return errs
    else:
        vn = head(vars)
        bit = pmap.get(vn)
        if ((not (bit is None)) and al_truthy(xa_air_v_bs_has_p(defd, bit, nw))):
            return xa_air_v_p1_bs_chk_call(tail(vars), defd, pmap, nw, opstr, fn_name, blk_name, src, xa_air_v_push_err(errs, fn_name, blk_name, src, xa_cat4("Rule P1 violation: live heap ptr ", str(vn), " passed to safepointing ", opstr)))
        else:
            return xa_air_v_p1_bs_chk_call(tail(vars), defd, pmap, nw, opstr, fn_name, blk_name, src, errs)

# Transfers live and poisoned `ptr` bits from edge arguments `arg-ops` to block parameters `params`.
# local
def xa_air_v_p1_bs_edge_params(arg_ops, params, dout, pout, dacc, pacc, pmap, nw: int):
    if ((arg_ops is None) or (params is None)):
        return cons(dacc, pacc)
    else:
        aop = head(arg_ops)
        if al_eq(xa_air_v_op_tag(aop), sym("var")):
            abit = pmap.get(xa_air_v_op_arg1(aop))
            pbit = pmap.get(xa_air_v_param_name(head(params)))
            if ((abit is None) or (pbit is None)):
                return xa_air_v_p1_bs_edge_params(tail(arg_ops), tail(params), dout, pout, dacc, pacc, pmap, nw)
            else:
                return xa_air_v_p1_bs_edge_params(tail(arg_ops), tail(params), dout, pout, (xa_air_v_bs_set(dacc, pbit, nw) if al_truthy(xa_air_v_bs_has_p(dout, abit, nw)) else dacc), (xa_air_v_bs_set(pacc, pbit, nw) if al_truthy(xa_air_v_bs_has_p(pout, abit, nw)) else pacc), pmap, nw)
        else:
            return xa_air_v_p1_bs_edge_params(tail(arg_ops), tail(params), dout, pout, dacc, pacc, pmap, nw)

# Bitset twin of `xa-air-v-step-p1-insts`: skips `inst-vars` when `emit-p` is nil and operates on 58-bit word bitsets.
# local
def xa_air_v_p1_bs_step(insts, i: int, n: int, rstk, defd, poisoned, ctx, emit_p, blk_name, errs, hs):
    if (i >= n):
        return [rstk, defd, poisoned, errs, hs]
    else:
        inst = al_vec_ref(insts, i)
        op = xa_air_inst_op(inst)
        opstr = (op if stringp(op) else str(op))
        args = xa_air_inst_args(inst)
        dsts = xa_air_inst_dsts(inst)
        pmap = ctx[0]
        nw = ctx[1]
        zbs = ctx[2]
        fn_map = ctx[5]
        priv_p = ctx[6]
        blkidx = ctx[4]
        p_empty = xa_air_v_bs_empty_p(poisoned, nw)
        d_empty = xa_air_v_bs_empty_p(defd, nw)
        ivars = (
            xa_air_v_inst_vars(inst)
            if (al_truthy(emit_p) and ((not al_truthy(p_empty)) or (not al_truthy(d_empty))))
            else None
        )
        e1 = (
            errs
            if ((not al_truthy(emit_p)) or al_truthy(p_empty))
            else xa_air_v_p1_bs_chk_vars(ivars, poisoned, pmap, nw, ctx[8], blk_name, xa_air_inst_src(inst), errs)
        )
        sp_p = xa_air_v_is_safepoint_p(inst, fn_map, priv_p)
        is_call = xa_air_v_any_call_op_p(opstr)
        callee_known = (
            (
                (
                    (
                        lambda cn:
                            (xa_sb_has_p(cn, fn_map) if (not (cn is None)) else None)
                    )(xa_air_v_callee_name(args))
                    if (al_equal(opstr, "call") or al_equal(opstr, "call.u"))
                    else None
                )
                if al_truthy(is_call)
                else None
            )
            if al_truthy(sp_p)
            else None
        )
        e2 = (
            xa_air_v_p1_bs_chk_call(ivars, defd, pmap, nw, opstr, ctx[8], blk_name, xa_air_inst_src(inst), e1)
            if (al_truthy(emit_p) and
                al_truthy(sp_p) and
                al_truthy(is_call) and
                (callee_known is None) and
                (not al_truthy(d_empty)))
            else e1
        )
        p1 = (
            xa_air_v_bs_or(poisoned, defd, nw)
            if (al_truthy(sp_p) and (not al_truthy(d_empty)))
            else poisoned
        )
        p2 = (
            p1
            if ((dsts is None) or al_truthy(xa_air_v_bs_empty_p(p1, nw)))
            else xa_air_v_p1_bs_del_dsts(dsts, p1, pmap, nw)
        )
        d0 = (
            (zbs if al_truthy(sp_p) else defd)
            if (dsts is None)
            else xa_air_v_p1_bs_add_ptrs(dsts, (zbs if al_truthy(sp_p) else defd), pmap, nw)
        )
        d1 = (
            xa_air_v_bs_set(d0, 0, nw)
            if ((not al_truthy(d_empty)) and
                al_truthy(xa_air_v_p1_bs_stores_ptr_p(opstr, args, defd, pmap, nw)))
            else d0
        )
        p3 = (
            xa_air_v_p1_bs_add_ptrs(dsts, p2, pmap, nw)
            if ((not (dsts is None)) and
                (not al_truthy(p_empty)) and
                (al_truthy(xa_air_v_p1_bs_args_any_p(args, poisoned, pmap, nw)) or
                    (al_truthy(xa_air_v_ptr_mem_load_op_p(opstr)) and al_truthy(xa_air_v_bs_has_p(poisoned, 0, nw)))))
            else p2
        )
        flags = xa_air_v_op_flags(xa_air_op_info(op))
        cf = xa_air_v_stack_catch_frame(rstk)
        is_ce = (al_bool((not al_num_eq((flags & 128), 0))) or al_equal(opstr, "h.catch.enter"))
        need_hs = (
            is_ce
            if al_truthy(is_ce)
            else ((is_call if (not (nth(1, cf) is None)) else None) if (not (cf is None)) else None)
        )
        p3c = (
            xa_air_v_bs_or(p3, d1, nw)
            if (al_truthy(need_hs) and (not al_truthy(xa_air_v_bs_empty_p(d1, nw))))
            else p3
        )
        hs1 = (
            cons([[[nth(1, cf), None, True]], d1, p3c], hs)
            if ((not (cf is None)) and (not (nth(1, cf) is None)) and al_truthy(is_call))
            else hs
        )
        if al_truthy(is_ce):
            hes = xa_air_v_inst_handler_edges_args(args, blkidx, None)
            hid = (head(head(hes)) if pairp(hes) else None)
            return xa_air_v_p1_bs_step(insts, al_wrap((i + 1)), n, cons([sym("catch"), hid, 0, 0], rstk), d1, p3, ctx, emit_p, blk_name, e2, cons([hes, d1, p3c], hs1))
        elif ((not al_num_eq((flags & 256), 0)) or al_equal(opstr, "h.catch.exit")):
            nr = (
                tail(rstk)
                if (pairp(rstk) and pairp(head(rstk)) and al_eq(head(head(rstk)), sym("catch")))
                else rstk
            )
            return xa_air_v_p1_bs_step(insts, al_wrap((i + 1)), n, nr, d1, p3, ctx, emit_p, blk_name, e2, hs1)
        elif ((not al_num_eq((flags & 32), 0)) or al_equal(opstr, "h.arena.enter")):
            return xa_air_v_p1_bs_step(insts, al_wrap((i + 1)), n, cons(sym("arena"), rstk), d1, p3, ctx, emit_p, blk_name, e2, hs1)
        elif ((not al_num_eq((flags & 64), 0)) or al_equal(opstr, "h.arena.exit")):
            nr = (tail(rstk) if (pairp(rstk) and al_eq(head(rstk), sym("arena"))) else rstk)
            return xa_air_v_p1_bs_step(insts, al_wrap((i + 1)), n, nr, d1, p3, ctx, emit_p, blk_name, e2, hs1)
        else:
            return xa_air_v_p1_bs_step(insts, al_wrap((i + 1)), n, rstk, d1, p3, ctx, emit_p, blk_name, e2, hs1)

# Propagates all queued `(edges dout pout)` groups into dense `!vec`/`!i64-vec` tables, then resumes `xa-air-v-p1-bs-df`.
# local
# !unique: din: !vec, pin: !vec, seen: !i64-vec, in_wl: !i64-vec
def xa_air_v_p1_bs_prop(edges, dout, pout, pending, wl, ctx, din: list[Any], pin: list[Any], seen: list[int], in_wl: list[int]):
    if pairp(edges):
        ed = head(edges)
        tb = head(ed)
        blocks = ctx[3]
        pmap = ctx[0]
        nw = ctx[1]
        tparams = xa_air_blk_params(al_vec_ref(blocks, tb))
        ep = (
            cons(dout, pout)
            if (tparams is None)
            else xa_air_v_p1_bs_edge_params(nth(1, ed), tparams, dout, pout, xa_air_v_p1_bs_del_params(tparams, dout, pmap, nw), xa_air_v_p1_bs_del_params(tparams, pout, pmap, nw), pmap, nw)
        )
        ed_d = head(ep)
        ed_p = tail(ep)
        was_seen = al_bool((not al_num_eq(al_vec_ref(seen, tb), 0)))
        old_d = al_vec_ref(din, tb)
        old_p = al_vec_ref(pin, tb)
        new_d = (xa_air_v_bs_or(old_d, ed_d, nw) if al_truthy(was_seen) else ed_d)
        new_p = (xa_air_v_bs_or(old_p, ed_p, nw) if al_truthy(was_seen) else ed_p)
        chg = (
            True
            if (not al_truthy(was_seen))
            else (
                (al_bool((not al_num_eq(old_d, new_d))) or al_bool((not al_num_eq(old_p, new_p))))
                if al_num_eq(nw, 1)
                else (al_bool((not al_eq(old_d, new_d))) or al_bool((not al_eq(old_p, new_p))))
            )
        )
        push_p = (al_bool(al_num_eq(al_vec_ref(in_wl, tb), 0)) if al_truthy(chg) else None)
        return xa_air_v_p1_bs_prop(tail(edges), dout, pout, pending, (cons(tb, wl) if al_truthy(push_p) else wl), ctx, (vec_set(din, tb, new_d) if al_truthy(chg) else din), (vec_set(pin, tb, new_p) if al_truthy(chg) else pin), (seen if al_truthy(was_seen) else i64_vec_set(seen, tb, 1)), (i64_vec_set(in_wl, tb, 1) if al_truthy(push_p) else in_wl))
    elif pairp(pending):
        hs = head(pending)
        raw = head(hs)
        hedges = (
            raw
            if (pairp(raw) and pairp(head(raw)) and numberp(head(head(raw))))
            else xa_air_v_inst_handler_edges_args(raw, ctx[4], None)
        )
        return xa_air_v_p1_bs_prop(hedges, nth(1, hs), nth(2, hs), tail(pending), wl, ctx, din, pin, seen, in_wl)
    else:
        return xa_air_v_p1_bs_df(wl, ctx, din, pin, seen, in_wl)

# Dense bitset forward fixpoint computing per-block Rule P1 live and poisoned `ptr` sets.
# local
# !unique: din: !vec, pin: !vec, seen: !i64-vec, in_wl: !i64-vec
def xa_air_v_p1_bs_df(wl, ctx, din: list[Any], pin: list[Any], seen: list[int], in_wl: list[int]):
    if (wl is None):
        return [din, pin, seen]
    else:
        b = head(wl)
        blocks = ctx[3]
        nw = ctx[1]
        rh = xa_sb_get(b, ctx[7])
        rstk = (None if (rh is None) else tail(rh))
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        sres = xa_air_v_p1_bs_step(insts, 0, al_len(insts), rstk, al_vec_ref(din, b), al_vec_ref(pin, b), ctx, None, None, None, None)
        orstk = head(sres)
        dout = nth(1, sres)
        pout = nth(2, sres)
        hs0 = nth(4, sres)
        term = xa_air_blk_term(blk)
        cf = xa_air_v_stack_catch_frame(orstk)
        hs = (
            cons(
                [
                    [[nth(1, cf), None, True]],
                    dout,
                    (pout if al_truthy(xa_air_v_bs_empty_p(dout, nw)) else xa_air_v_bs_or(pout, dout, nw))
                ],
                hs0
            )
            if ((not (term is None)) and
                (not (cf is None)) and
                (not (nth(1, cf) is None)) and
                al_equal((lambda to: (to if stringp(to) else str(to)))(xa_air_term_op(term)), "h.catch-ret"))
            else hs0
        )
        tedges = (None if (term is None) else xa_air_v_term_edges_loop(xa_air_term_args(term), ctx[4], None))
        return xa_air_v_p1_bs_prop(tedges, dout, pout, hs, tail(wl), ctx, din, pin, seen, i64_vec_set(in_wl, b, 0))

# Emits final Rule P1 diagnostics over all blocks using the converged dense bitsets `din`, `pin`, and `seen`.
# local
def xa_air_v_p1_bs_emit(blocks, b: int, nb: int, rpo_num, din, pin, seen, ctx, errs):
    if (b >= nb):
        return errs
    else:
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        insts = xa_air_blk_insts(blk)
        rh = xa_sb_get(b, ctx[7])
        rstk = (None if (rh is None) else tail(rh))
        zbs = ctx[2]
        ok = (
            al_bool((not al_num_eq(al_vec_ref(seen, b), 0)))
            if al_truthy(xa_sb_has_p(b, rpo_num))
            else None
        )
        sres = xa_air_v_p1_bs_step(insts, 0, al_len(insts), rstk, (al_vec_ref(din, b) if al_truthy(ok) else zbs), (al_vec_ref(pin, b) if al_truthy(ok) else zbs), ctx, True, bname, errs, None)
        dout = nth(1, sres)
        pout = nth(2, sres)
        e1 = nth(3, sres)
        term = xa_air_blk_term(blk)
        if (term is None):
            return xa_air_v_p1_bs_emit(blocks, al_wrap((b + 1)), nb, rpo_num, din, pin, seen, ctx, e1)
        else:
            pmap = ctx[0]
            nw = ctx[1]
            fn_map = ctx[5]
            p_empty = xa_air_v_bs_empty_p(pout, nw)
            d_empty = xa_air_v_bs_empty_p(dout, nw)
            tvars = (None if (al_truthy(p_empty) and al_truthy(d_empty)) else xa_air_v_term_vars(term))
            e2 = (
                e1
                if al_truthy(p_empty)
                else xa_air_v_p1_bs_chk_vars(tvars, pout, pmap, nw, ctx[8], bname, xa_air_term_src(term), e1)
            )
            to = xa_air_term_op(term)
            tc_op = (to if stringp(to) else str(to))
            tc_known = (
                (
                    (
                        lambda cn:
                            (xa_sb_has_p(cn, fn_map) if (not (cn is None)) else None)
                    )(xa_air_v_callee_name(xa_air_term_args(term)))
                    if (al_equal(tc_op, "tailcall") or al_equal(tc_op, "tailcall.u"))
                    else None
                )
                if (not al_truthy(d_empty))
                else None
            )
            e3 = (
                xa_air_v_p1_bs_chk_call(tvars, dout, pmap, nw, tc_op, ctx[8], bname, xa_air_term_src(term), e2)
                if ((not al_truthy(d_empty)) and
                    (tc_known is None) and
                    al_truthy(xa_air_v_tailcall_safepoint_p(term, fn_map, ctx[6])))
                else e2
            )
            return xa_air_v_p1_bs_emit(blocks, al_wrap((b + 1)), nb, rpo_num, din, pin, seen, ctx, e3)

# Builds an `n`-element list repeating `v`, tail-recursively.
# local
def xa_air_rep_val(n: int, v, acc) -> list[Any]:
    if (n <= 0):
        return acc
    else:
        return xa_air_rep_val(al_wrap((n - 1)), v, cons(v, acc))

# Allocates a fresh unique `n`-element vector filled with `v` (Stage-0 safe alternative to `vec-make`).
# !unique: -> !vec
def xa_air_mk_vec_fill(n: int, v) -> list[Any]:
    return vec(*(xa_air_rep_val(n, v, None)))

