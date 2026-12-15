# [Alien pure view (python) | 188 fns, 0 structs | 2 effectful]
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
def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
    if type(x) is int: return x
    if type(x) is float:
        if x != x or x == float("inf") or x == float("-inf"): raise ValueError("int of a non-finite float")
        return int(x)
    if type(x) is str:
        i, n = 0, len(x)
        while i < n and x[i] in " \t\n\r": i += 1
        j = i + 1 if i < n and x[i] in "+-" else i
        k = j
        while k < n and "0" <= x[k] <= "9": k += 1
        return int(x[i:k]) if k > j else 0
    raise TypeError("int: unsupported operand")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Homogeneous list of strings (formatted tokens, function order, CLI args).
type XaaeStrList = list[str]

# Homogeneous list of fixnum integers (0..255 byte lists, kind metadata, unpacked float parts).
type XaaeIntList = list[int]

# Set of exited/dead arena generation ids (`gen -> bool`).
type XaaeGenSet = dict[int, bool]

# Map from virtual addresses to fixnum metadata (arena generation ids or allocation byte sizes).
type XaaeIntMap = dict[int, int]

# Sparse word-addressed virtual memory and Thread Context slot map (`addr/offset -> word/val`).
type XaaeMemMap = dict[int, Any]

# String-keyed metadata table (blocks, functions, data labels, SSA valtypes, CLI config).
type XaaeStrMap = dict[str, Any]

# Heterogeneous host map used for user-level AIR map values.
type XaaeAnyMap = dict[Any, Any]

# Runtime SSA environment: dense `vec` when `nregs <= 48` (slot 0 = MV map, slot 1 = slot-map, slots `2..n-1` = values),
# or string-keyed `(map any any)` when `nregs > 48` (O(1) init and updates with zero dead-block precompilation).
type XaaeEnvMap = Any

# Stack of active arena frames pairing `(gen-id . owner-frame-id)`.
type XaaeArenaStack = list[tuple[int, int]]

# Explicit tail-recursive formatter stack of `(0 . literal-str)` and `(1 . runtime-val)` entries.
type XaaeFmtStk = list[tuple[int, Any]]

# Parser result pair `(t . value)` on success or `(nil . error-msg)` on failure.
type XaaeParseRes = tuple[bool, Any]

# Homogeneous list of key-value or element pairs.
type XaaePairList[A, B] = list[tuple[A, B]]

# Unary predicate function type.
type XaaePred[A] = Callable[[A], bool]

# Homogeneous list of arbitrary runtime or AST values.
type XaaeAnyList = list[Any]

# Homogeneous flat vector of arbitrary runtime or AST values.
type XaaeAnyVec = list[Any]

# Self-test case outcome #(name passed-p got-str expected-str).
type XaaeStResult = tuple[str, bool, str, str]

# List of recorded self-test case outcomes.
type XaaeStList = list[XaaeStResult]

# Recursively expands `xaire-ok*` bindings into nested `(bind (ok v ...) ...)` short-circuit guards.
# local
def xaire_expand_ok_star_(bnds, body, ogs, idx):
    if (bnds is None):
        if (tail(body) is None):
            return head(body)
        else:
            return cons(sym("progn"), body)
    else:
        b = head(bnds)
        lhs = head(b)
        expr = head(tail(b))
        ok_sym = string_to_symbol((str(ogs) + "_" + str(idx)))
        rest = xaire_expand_ok_star_(tail(bnds), body, ogs, (idx + 1))
        if pairp(lhs):
            return [sym("bind"), cons(ok_sym, lhs), expr, [sym("if"), [sym("null"), ok_sym], [sym("values"), None, head(lhs)], rest]]
        else:
            return [sym("bind"), [ok_sym, lhs], expr, [sym("if"), [sym("null"), ok_sym], [sym("values"), None, lhs], rest]]

# Threads `(values ok val)` computations sequentially, short-circuiting on `(null ok)` with `(values nil val)`.
# macro
def xaire_ok_star_(bindings, *body):
    return xaire_expand_ok_star_(bindings, body, sym("ok#"), 0)

# Expands to the standard interpreter trap multi-value `(values nil (list 'trap kind msg))`.
# macro
def xaire_trap(kind, msg):
    return [sym("values"), None, [sym("list"), [sym("quote"), sym("trap")], kind, msg]]

# Guards an exact argument count for runtime routine `rname`, trapping with canonical arity wording on mismatch.
# macro
def xaire_req_arity(n, rname, vals, *body):
    suffix = (" expects 1 arg" if al_num_eq(n, 1) else (" expects " + (str(n) + " args")))
    msg = ((rname + suffix) if stringp(rname) else [sym("cat"), rname, suffix])
    then_expr = (head(body) if (tail(body) is None) else cons(sym("progn"), body))
    return [sym("if"), [sym("="), [sym("xaire-list-len"), vals], n], then_expr, [sym("values"), None, [sym("list"), [sym("quote"), sym("trap")], "arity", msg]]]

# Guards a minimum argument count for instruction `op`, trapping with canonical arity wording on shortage.
# macro
def xaire_req_min_arity(n, op, args, *body):
    suffix = (" expects 1 arg" if al_num_eq(n, 1) else (" expects " + (str(n) + " args")))
    msg = ((op + suffix) if stringp(op) else [sym("cat"), op, suffix])
    then_expr = (head(body) if (tail(body) is None) else cons(sym("progn"), body))
    return [sym("if"), [sym("<"), [sym("xaire-list-len"), args], n], [sym("values"), None, [sym("list"), [sym("quote"), sym("trap")], "arity", msg]], then_expr]

# Half-modulus (2^60) used for two's-complement sign folding of 61-bit fixnums.
def xaire_fx_half():
    return 1152921504606846976

# Full 61-bit wraparound modulus (2^61) for h.fx.* wrapping arithmetic.
def xaire_fx_mod():
    return 2305843009213693952

# Signed 64-bit minimum (-2^63), also used as the IEEE-754 f64->i64 overflow/NaN sentinel.
def xaire_i64_min():
    return -9223372036854775808

# Signed 64-bit maximum (2^63 - 1) for AIR-L i64 bounds and overflow checks.
def xaire_i64_max():
    return 9223372036854775807

# Unsigned 64-bit sign-bit threshold (2^63) for two's-complement wrapping and f64 sign bits.
def xaire_i64_half():
    return 9223372036854775808

# Full 64-bit modulus (2^64) for AIR-L unsigned wrapping and high-half multiply scaling.
def xaire_u64_mod():
    return 18446744073709551616

# Full 32-bit modulus (2^32) for splitting 64-bit bitwise ops into fixnum-safe halves.
def xaire_u32_mod():
    return 4294967296

# Checks whether a runtime value is a non-float integer within the signed 61-bit fixnum range.
def xaire_fixnum_p(v: Any) -> bool:
    return (numberp(v) and (al_bool((v >= -1152921504606846976)) and al_bool((v <= 1152921504606846975))))

# Wraps an arbitrary integer into signed 61-bit two's-complement range for h.fx.* ops.
def xaire_fx_wrap(n):
    r = (n % xaire_fx_mod())
    if (r >= xaire_fx_half()):
        return (r - xaire_fx_mod())
    else:
        return r

# Host fixnums fit in signed i64. Keep the original modulo path for boxed integers.
def xaire_i64_wrap(n):
    if al_truthy(xaire_fixnum_p(n)):
        return n
    else:
        r = (n % xaire_u64_mod())
        if (r >= xaire_i64_half()):
            return (r - xaire_u64_mod())
        else:
            return r

# Tail-recursive accumulator for computing 2^k in chunked 16/4/1-bit steps.
def xaire_pow2_loop(k, acc):
    if (k <= 0):
        return acc
    elif (k >= 16):
        return xaire_pow2_loop((k - 16), (acc * 65536))
    elif (k >= 4):
        return xaire_pow2_loop((k - 4), (acc * 16))
    else:
        return xaire_pow2_loop((k - 1), (acc * 2))

# Computes exact integer 2^k (clamping non-positive exponents to 1) for bit-width masks and shifts.
def xaire_pow2(k):
    if (k <= 0):
        return 1
    else:
        return xaire_pow2_loop(k, 1)

# Maps an AIR scalar type name to its bit width (1..64) for integer wrapping and sign/zero extension.
def xaire_type_bits(ty: Any) -> int:
    if al_equal(ty, "i8"):
        return 8
    elif al_equal(ty, "i16"):
        return 16
    elif al_equal(ty, "i32"):
        return 32
    elif al_equal(ty, "i64"):
        return 64
    elif al_equal(ty, "f32"):
        return 32
    elif al_equal(ty, "f64"):
        return 64
    elif al_equal(ty, "ptr"):
        return 64
    elif al_equal(ty, "val"):
        return 64
    elif al_equal(ty, "b1"):
        return 1
    else:
        return 64

# Computes byte size of an AIR scalar or SIMD vector type for memory alignment and stride calculations.
def xaire_type_bytes(ty: Any) -> int:
    if stringp(ty):
        if al_equal(ty, "i8"):
            return 1
        elif al_equal(ty, "i16"):
            return 2
        elif al_equal(ty, "i32"):
            return 4
        elif al_equal(ty, "f32"):
            return 4
        elif al_equal(ty, "b1"):
            return 1
        elif (al_equal(ty, "i64") or al_equal(ty, "f64") or al_equal(ty, "ptr") or al_equal(ty, "val")):
            return 8
        else:
            return 8
    elif (pairp(ty) and al_equal(head(ty), sym("vec"))):
        return (xaire_type_bytes(nth(1, ty)) * nth(2, ty))
    else:
        return 8

# Wraps an integer into signed two's-complement range for an arbitrary AIR integer bit width.
def xaire_int_wrap(n, w):
    if al_num_eq(w, 64):
        return xaire_i64_wrap(n)
    else:
        m = xaire_pow2(w)
        h = xaire_pow2((w - 1))
        r = (n % m)
        if (r >= h):
            return (r - m)
        else:
            return r

# Masks an integer into unsigned [0, 2^w) range for bitwise, shift, and unsigned AIR-L operations.
def xaire_uwrap(n, w):
    if al_num_eq(w, 64):
        return (n % xaire_u64_mod())
    else:
        return (n % xaire_pow2(w))

# Splits 64-bit values into 32-bit halves so bitwise AND/OR/XOR stay within 61-bit host fixnums.
def xaire_u64_binop(a, b, kind):
    ua = xaire_uwrap(a, 64)
    ub = xaire_uwrap(b, 64)
    m = xaire_u32_mod()
    alo = (ua % m)
    ahi = al_div(ua, m)
    blo = (ub % m)
    bhi = al_div(ub, m)
    rlo = (lambda __xar_k: ((alo & blo) if al_equal(__xar_k, 0) else ((alo | blo) if al_equal(__xar_k, 1) else (alo ^ blo))))(kind)
    rhi = (lambda __xar_k: ((ahi & bhi) if al_equal(__xar_k, 0) else ((ahi | bhi) if al_equal(__xar_k, 1) else (ahi ^ bhi))))(kind)
    return ((rhi * m) + rlo)

# Exact 64-bit unsigned bitwise AND implemented via 32-bit fixnum half-words.
def xaire_u64_and(a, b):
    return xaire_u64_binop(a, b, 0)

# Exact 64-bit unsigned bitwise OR implemented via 32-bit fixnum half-words.
def xaire_u64_or(a, b):
    return xaire_u64_binop(a, b, 1)

# Exact 64-bit unsigned bitwise XOR implemented via 32-bit fixnum half-words.
def xaire_u64_xor(a, b):
    return xaire_u64_binop(a, b, 2)

# Computes width-masked bitwise complement by subtracting from 2^w - 1.
def xaire_u64_not(a, w):
    u = xaire_uwrap(a, w)
    m = (xaire_u64_mod() if al_num_eq(w, 64) else xaire_pow2(w))
    return ((m - 1) - u)

# Tail-recursive bit-counting loop over an unsigned integer for l.popcnt.
def xaire_popcnt_loop(u, acc):
    if (u <= 0):
        return acc
    else:
        return xaire_popcnt_loop(al_div(u, 2), (acc + (u % 2)))

# Counts set bits in a width-masked integer for the AIR-L l.popcnt instruction.
def xaire_popcnt(a, w):
    return xaire_popcnt_loop(xaire_uwrap(a, w), 0)

# Tail-recursive bit-length counter used by l.clz and dyadic float normalization.
def xaire_bitlen_loop(u, acc):
    if (u <= 0):
        return acc
    else:
        return xaire_bitlen_loop(al_div(u, 2), (acc + 1))

# Counts leading zeros in a 64-bit unsigned value, returning 64 for zero per AIR-L l.clz.
def xaire_clz64(a):
    u = xaire_uwrap(a, 64)
    if al_num_eq(u, 0):
        return 64
    else:
        return (64 - xaire_bitlen_loop(u, 0))

# Tail-recursive trailing-zero counter that halts at the lowest set bit.
def xaire_ctz_loop(u, acc):
    if ((u <= 0) or al_num_eq((u % 2), 1)):
        return acc
    else:
        return xaire_ctz_loop(al_div(u, 2), (acc + 1))

# Counts trailing zeros in a 64-bit unsigned value, returning 64 for zero per AIR-L l.ctz.
def xaire_ctz64(a):
    u = xaire_uwrap(a, 64)
    if al_num_eq(u, 0):
        return 64
    else:
        return xaire_ctz_loop(u, 0)

# Tail-recursive byte-reversal loop shifting one octet per step for l.bswap.
def xaire_bswap_loop(u, nbytes, acc):
    if (nbytes <= 0):
        return acc
    else:
        return xaire_bswap_loop(al_div(u, 256), (nbytes - 1), ((acc * 256) + (u % 256)))

# Reverses byte order of a w-bit integer and re-wraps as signed for AIR-L l.bswap.
def xaire_bswap(a, w):
    nb = al_div(w, 8)
    return xaire_int_wrap(xaire_bswap_loop(xaire_uwrap(a, w), nb, 0), w)

# Performs 32-bit right rotation modulo 32, wrapping signed only when the destination width is i32.
def xaire_rotr32(a, k, w):
    u = xaire_uwrap(a, 32)
    r = (k % 32)
    res = (
        u
        if al_num_eq(r, 0)
        else (
            lambda p:
                (
                    lambda p2:
                        (lambda lo: (lambda hi: ((lo * p2) + hi))(al_div(u, p)))((u % p))
                )(xaire_pow2((32 - r)))
        )(xaire_pow2(r))
    )
    if al_num_eq(w, 32):
        return xaire_int_wrap(res, 32)
    else:
        return res

# Truncated-toward-zero integer division matching x86-64 IDIV/AIR-L l.sdiv semantics.
def xaire_trunc_div(a, b):
    neg = al_bool((not al_equal(al_bool((a < 0)), al_bool((b < 0)))))
    aa = ((0 - a) if (a < 0) else a)
    bb = ((0 - b) if (b < 0) else b)
    q = al_div(aa, bb)
    if al_truthy(neg):
        return (0 - q)
    else:
        return q

# Truncated-toward-zero integer remainder whose sign matches the dividend for AIR-L l.srem.
def xaire_trunc_rem(a, b):
    return (a - (xaire_trunc_div(a, b) * b))

# Tail-recursive counter for computing proper-list length without host stack growth.
def xaire_list_len_loop[A](xs: list[A], n: int) -> int:
    if (xs is None):
        return n
    else:
        return xaire_list_len_loop(tail(xs), al_wrap((n + 1)))

# Computes the length of a proper list in O(n) tail-recursively.
def xaire_list_len[A](xs: list[A]) -> int:
    return xaire_list_len_loop(xs, 0)

# Verifies that a host value is a nil-terminated proper list (rejecting dotted pairs).
def xaire_proper_list_p(xs: Any) -> bool:
    if (xs is None):
        return True
    elif pairp(xs):
        return xaire_proper_list_p(tail(xs))
    else:
        return None

# Tail-recursively reverses a prefix list onto a tail list.
def xaire_rev_append[A](rxs: list[A], tail_2: list[A]) -> list[A]:
    if (rxs is None):
        return tail_2
    else:
        return xaire_rev_append(tail(rxs), cons(head(rxs), tail_2))

# Tail-recursive list concatenation built on reverse and xaire-rev-append.
def xaire_append[A](xs: list[A], ys: list[A]) -> list[A]:
    return xaire_rev_append(reverse(xs), ys)

# Tail-recursive loop rebuilding a list with one indexed element replaced.
def xaire_list_set_loop[A](xs: list[A], idx: int, v: A, i: int, acc: list[A]) -> list[A]:
    if (xs is None):
        return reverse(acc)
    else:
        return xaire_list_set_loop(tail(xs), idx, v, (i + 1), cons((v if al_num_eq(i, idx) else head(xs)), acc))

# Functional indexed update for struct field lists without mutating host state.
def xaire_list_set[A](xs: list[A], idx: int, v: A) -> list[A]:
    return xaire_list_set_loop(xs, idx, v, 0, None)

# Tail-recursively checks whether every element of a list satisfies an effect-polymorphic unary predicate.
# !caps: !e
def xaire_list_every[A](pred: Callable[[A], bool], xs: list[A]) -> bool:
    if (xs is None):
        return True
    elif al_truthy(pred(head(xs))):
        return xaire_list_every(pred, tail(xs))
    else:
        return None

# Tail-recursively maps an effect-polymorphic unary function over a list, preserving element order.
# !caps: !e
def xaire_list_map_loop[A, B](f: Callable[[A], B], xs: list[A], acc: list[B]) -> list[B]:
    if (xs is None):
        return reverse(acc)
    else:
        return xaire_list_map_loop(f, tail(xs), cons(f(head(xs)), acc))

# Tail-recursive loop interspersing single spaces between string fragments.
def xaire_join_sp_loop(xs: XaaeStrList, acc: XaaeStrList) -> str:
    if (xs is None):
        return bytes_concat(reverse(acc))
    else:
        nxt = tail(xs)
        if (nxt is None):
            return bytes_concat(reverse(cons(head(xs), acc)))
        else:
            return xaire_join_sp_loop(nxt, cons(" ", cons(head(xs), acc)))

# Joins a list of formatted strings with spaces for multi-value and trap output.
def xaire_join_sp(xs: XaaeStrList) -> str:
    if (xs is None):
        return ""
    else:
        return xaire_join_sp_loop(xs, None)

# Decodes an ASCII hex digit code point to 0..15, returning -1 on invalid characters.
def xaire_hex_val(cc: int) -> int:
    if ((cc >= 48) and (cc <= 57)):
        return al_wrap((cc - 48))
    elif ((cc >= 97) and (cc <= 102)):
        return al_wrap((cc - 87))
    elif ((cc >= 65) and (cc <= 70)):
        return al_wrap((cc - 55))
    else:
        return -1

# Tail-recursive hex accumulator returning nil if any character is non-hexadecimal.
def xaire_parse_hex_loop(s: str, i: int, n: int, acc: Any):
    if (i >= n):
        return acc
    else:
        d = xaire_hex_val(al_at(s, i))
        if (d < 0):
            return None
        else:
            return xaire_parse_hex_loop(s, al_wrap((i + 1)), n, ((acc * 16) + d))

# Parses an unsigned hexadecimal string for #x... IEEE-754 bit-pattern float literals.
def xaire_parse_hex(s: str):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    else:
        return xaire_parse_hex_loop(s, 0, n, 0)

# Checks that every character in a string slice is an ASCII decimal digit.
def xaire_all_digits_p(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        cc = al_at(s, i)
        if ((cc >= 48) and (cc <= 57)):
            return xaire_all_digits_p(s, al_wrap((i + 1)), n)
        else:
            return None

# Safely parses an optional-sign decimal integer string (e.g., --fuel), returning nil on invalid text.
def xaire_parse_int_str(s: str):
    n = al_len(s)
    if al_num_eq(n, 0):
        return None
    elif ((n > 1) and al_num_eq(al_at(s, 0), 45) and al_truthy(xaire_all_digits_p(s, 1, n))):
        return al_int(s)
    elif al_truthy(xaire_all_digits_p(s, 0, n)):
        return al_int(s)
    else:
        return None

# Converts a nibble 0..15 to its lowercase ASCII hexadecimal single-byte string.
def xaire_hex_digit_ch(d: int) -> str:
    if (d < 10):
        return bytes_byte(al_wrap((48 + d)))
    else:
        return bytes_byte(al_wrap((87 + d)))

# Tail-recursive unsigned integer to lowercase hex digit accumulator.
def xaire_to_hex_loop(u: Any, acc: XaaeStrList) -> str:
    if al_num_eq(u, 0):
        if (acc is None):
            return "0"
        else:
            return bytes_concat(acc)
    else:
        return xaire_to_hex_loop(al_div(u, 16), cons(xaire_hex_digit_ch((u % 16)), acc))

# Formats a 64-bit unsigned address or value in lowercase hexadecimal for diagnostics and ptr printing.
def xaire_to_hex(u: Any) -> str:
    return xaire_to_hex_loop(xaire_uwrap(u, 64), None)

# Normalizes an AIR symbol or string token to a non-empty identifier string (lowercasing strings).
def xaire_ident_str(x: Any) -> str | None:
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

# Extracts a valid AIR SSA variable or parameter identifier, rejecting the reserved boolean symbol t.
def xaire_val_ident_str(x: Any) -> str | None:
    s = xaire_ident_str(x)
    if ((s is None) or al_equal(s, "t")):
        return None
    else:
        return s

# Converts a host list to a host vector, handling the empty-list case cleanly.
def xaire_list_to_vec[A](xs: list[A]) -> list[A]:
    if (xs is None):
        return []
    else:
        return vec(*xs)

# Tail-recursive reverse-index traversal converting a host vector into a list.
def xaire_vec_to_list_loop[A](v: list[A], i: int, acc: list[A]) -> list[A]:
    if (i < 0):
        return acc
    else:
        return xaire_vec_to_list_loop(v, al_wrap((i - 1)), cons(al_vec_ref(v, i), acc))

# Materializes a host vector's elements as a list for uniform traversal and formatting.
def xaire_vec_to_list[A](v: list[A]) -> list[A]:
    return xaire_vec_to_list_loop(v, al_wrap((al_len(v) - 1)), None)

# Constant f64 value 2^64 used to accelerate large-exponent ldexp scaling.
def xaire_f64_two64() -> float:
    return (f64(4294967296) * f64(4294967296))

# Constructs IEEE-754 negative zero (-0.0) to preserve signed-zero rounding rules.
def xaire_f64_neg_zero() -> float:
    return (f64(0) * f64(-1))

# Constructs a canonical IEEE-754 quiet NaN via 0.0 / 0.0.
def xaire_f64_nan() -> float:
    return al_div(float(f64(0)), float(f64(0)))

# Constructs IEEE-754 positive infinity (+inf).
def xaire_f64_inf() -> float:
    return f64("inf")

# Constructs IEEE-754 negative infinity (-inf).
def xaire_f64_ninf() -> float:
    return f64("-inf")

# Tests IEEE-754 NaN via reflexivity failure (x != x).
def xaire_f64_nan_p(x: float) -> bool:
    return al_bool((not al_num_eq(x, x)))

# Distinguishes -0.0 from +0.0 using the sign of 1.0 / x.
def xaire_f64_neg_zero_p(x: float) -> bool:
    return (al_bool(al_num_eq(x, f64(0))) and al_bool((al_div(float(f64(1)), float(x)) < f64(0))))

# Tail-recursive power-of-two scaling (x * 2^k) in 64-bit and 1-bit steps without libm.
def xaire_f64_ldexp(x: float, k: int) -> float:
    if al_num_eq(k, 0):
        return x
    elif (k >= 64):
        return xaire_f64_ldexp((x * xaire_f64_two64()), (k - 64))
    elif (k >= 1):
        return xaire_f64_ldexp((x * f64(2)), (k - 1))
    elif (k <= -64):
        return xaire_f64_ldexp(al_div(float(x), float(xaire_f64_two64())), (k + 64))
    else:
        return xaire_f64_ldexp(al_div(float(x), float(f64(2))), (k + 1))

# Decodes a raw 64-bit IEEE-754 bit pattern (wrapped to [0, 2^64 - 1]) into the f64 with exactly those bits, NaN
# payloads included, as AIR-L `l.bitcast` does on hardware.
def xaire_bits_to_f64(u64: Any) -> float:
    return bits_to_f64(xaire_uwrap(u64, 64))

# Returns its argument with no static type, so the bit pattern below stays untyped like the field arithmetic its
# callers do on it (each extracts fixnum-sized fields from the 64-bit word).
# local
def xaire_untyped(v):
    return v

# Encodes an f64 into its exact unsigned 64-bit IEEE-754 bit pattern (signed zeros and NaN payloads included).
def xaire_f64_to_bits(x: float):
    return xaire_untyped(f64_to_bits(x))

# Decodes a 32-bit IEEE-754 binary32 bit pattern into an exact f64 representation.
def xaire_bits32_to_f64(u32: Any) -> float:
    u = xaire_uwrap(u32, 32)
    p31 = 2147483648
    p23 = 8388608
    sign = al_div(u, p31)
    rem1 = (u % p31)
    exp = al_div(rem1, p23)
    frac = (rem1 % p23)
    mag = (xaire_f64_inf() if al_num_eq(exp, 255) else ((f64(0) if al_num_eq(frac, 0) else xaire_f64_ldexp(f64(frac), -149)) if al_num_eq(exp, 0) else xaire_f64_ldexp(f64((p23 + frac)), (exp - 150))))
    if al_num_eq(exp, 255):
        return xaire_bits_to_f64(((sign * 9223372036854775808) + 9218868437227405312 + (frac * 536870912)))
    elif al_num_eq(sign, 1):
        return (mag * f64(-1))
    else:
        return mag

# Rounds an f64 to IEEE-754 binary32 bits using exact round-to-nearest-even across normal and subnormal ranges.
def xaire_f64_to_bits32(x: float) -> int:
    if al_truthy(xaire_f64_nan_p(x)):
        u = xaire_f64_to_bits(x)
        sign = al_div(u, 9223372036854775808)
        payload = al_div((u % 4503599627370496), 536870912)
        return ((sign * 2147483648) + 2139095040 + (4194304 if al_num_eq(payload, 0) else payload))
    elif al_num_eq(x, xaire_f64_inf()):
        return 2139095040
    elif al_num_eq(x, xaire_f64_ninf()):
        return 4286578688
    elif al_num_eq(x, f64(0)):
        if al_truthy(xaire_f64_neg_zero_p(x)):
            return 2147483648
        else:
            return 0
    else:
        u64 = xaire_f64_to_bits(x)
        p52 = 4503599627370496
        sign = al_div(u64, xaire_i64_half())
        rem1 = (u64 % xaire_i64_half())
        exp64 = al_div(rem1, p52)
        frac64 = (rem1 % p52)
        mant53 = (p52 + frac64)
        e64 = (exp64 - 1075)
        sb32 = (sign * 2147483648)
        if (e64 <= -203):
            return sb32
        else:
            shift = (-126 - (e64 + 52))
            total_r = ((29 + shift) if (shift > 0) else 29)
            den = xaire_pow2(total_r)
            q = al_div(mant53, den)
            rem = (mant53 % den)
            half = al_div(den, 2)
            up = (al_bool((rem > half)) or (al_bool(al_num_eq(rem, half)) and al_bool(al_num_eq((q % 2), 1))))
            q1 = ((q + 1) if al_truthy(up) else q)
            if (shift > 0):
                if (q1 >= 8388608):
                    return (sb32 + 8388608)
                else:
                    return (sb32 + q1)
            else:
                exp32 = ((exp64 - 896) + (1 if (q1 >= 16777216) else 0))
                q2 = (al_div(q1, 2) if (q1 >= 16777216) else q1)
                if (exp32 >= 255):
                    return (sb32 + 2139095040)
                else:
                    return (sb32 + ((exp32 * 8388608) + (q2 - 8388608)))

# Normalize the nonzero binary16 subnormal significand before rebiasing it to binary32.
# local
def xaire_f16_subnormal(frac: int, exp: int) -> int:
    if (frac < 1024):
        return xaire_f16_subnormal(al_wrap((frac << 1)), al_wrap((exp - 1)))
    else:
        return (al_wrap((exp << 23)) | al_wrap(((frac & 1023) << 13)))

# Widen raw binary16 bits to binary32, preserving NaN sign/payload and setting the quiet bit.
def xaire_f16_widen_bits(bits: int) -> int:
    sign = al_wrap(((bits & 32768) << 16))
    exp = ((bits >> 10) & 31)
    frac = (bits & 1023)
    mant = al_wrap((frac << 13))
    return (sign | ((0 if al_num_eq(frac, 0) else xaire_f16_subnormal(frac, 113)) if al_num_eq(exp, 0) else ((2139095040 | (0 if al_num_eq(frac, 0) else (mant | 4194304))) if al_num_eq(exp, 31) else (al_wrap((al_wrap((exp + 112)) << 23)) | mant))))

# Drop low significand bits without using the host floating-point rounding mode.
# local
def xaire_f16_rne(mant: int, shift: int) -> int:
    q = (mant >> (shift & 63))
    den = al_wrap((1 << (shift & 63)))
    r = (mant & al_wrap((den - 1)))
    half = (den >> 1)
    if ((r > half) or (al_num_eq(r, half) and al_num_eq((q & 1), 1))):
        return al_wrap((q + 1))
    else:
        return q

# Narrow raw binary32 to binary16 with one RNE step and a positive canonical NaN.
def xaire_f16_narrow_bits(bits: int) -> int:
    sign = ((bits >> 16) & 32768)
    exp = ((bits >> 23) & 255)
    frac = (bits & 8388607)
    if (al_num_eq(exp, 255) and (not al_num_eq(frac, 0))):
        return 32256
    else:
        return (sign | (31744 if (exp >= 143) else (al_wrap((al_wrap((al_wrap((exp - 112)) << 10)) + xaire_f16_rne(frac, 13))) if (exp >= 113) else (xaire_f16_rne((frac | 8388608), al_wrap((126 - exp))) if (exp >= 102) else 0))))

# Rounds an f64 value to single-precision binary32 semantics via binary32 bit round-trip.
def xaire_round_f32(x: float) -> float:
    return xaire_bits32_to_f64(xaire_f64_to_bits32(x))

# Implements AIR-L l.cvt.i64.f64 truncating toward zero and returning INT64_MIN on NaN, inf, or |x| >= 2^63.
def xaire_cvt_f64_to_i64(x: float):
    u = xaire_f64_to_bits(x)
    p52 = 4503599627370496
    sign = al_div(u, xaire_i64_half())
    rem1 = (u % xaire_i64_half())
    exp = al_div(rem1, p52)
    frac = (rem1 % p52)
    if al_num_eq(exp, 2047):
        return xaire_i64_min()
    elif (exp < 1023):
        return 0
    else:
        ub = (exp - 1023)
        if (ub >= 63):
            return xaire_i64_min()
        else:
            m = (p52 + frac)
            mag = ((m * xaire_pow2((ub - 52))) if (ub >= 52) else al_div(m, xaire_pow2((52 - ub))))
            if al_num_eq(sign, 1):
                return (0 - mag)
            else:
                return mag

# Rounds an exact arbitrary-precision dyadic integer (sign, mag * 2^exp) to binary64 round-to-nearest-even.
def xaire_round_dyadic_f64(mag: Any, exp: int, sign: int) -> float:
    if al_num_eq(mag, 0):
        if al_num_eq(sign, 1):
            return xaire_f64_neg_zero()
        else:
            return f64(0)
    else:
        bl = xaire_bitlen_loop(mag, 0)
        sh = (bl - 53)
        e_top = (exp + (bl - 1))
        if (e_top > 1023):
            if al_num_eq(sign, 1):
                return xaire_f64_ninf()
            else:
                return xaire_f64_inf()
        elif (e_top < -1075):
            if al_num_eq(sign, 1):
                return xaire_f64_neg_zero()
            else:
                return f64(0)
        else:
            sh1 = ((-1074 - exp) if (e_top < -1022) else sh)
            mant = (
                (mag * xaire_pow2((0 - sh1)))
                if (sh1 <= 0)
                else (
                    lambda d:
                        (
                            lambda q:
                                (
                                    lambda rem:
                                        (
                                            lambda half:
                                                (
                                                    lambda up:
                                                        ((q + 1) if al_truthy(up) else q)
                                                )((al_bool((rem > half)) or (al_bool(al_num_eq(rem, half)) and al_bool(al_num_eq((q % 2), 1)))))
                                        )(al_div(d, 2))
                                )((mag % d))
                        )(al_div(mag, d))
                )(xaire_pow2(sh1))
            )
            exp1 = (exp + sh1)
            p52 = 4503599627370496
            p53 = 9007199254740992
            norm_mant = (al_div(mant, 2) if (mant >= p53) else mant)
            norm_exp = ((exp1 + 1) if (mant >= p53) else exp1)
            top_e = (norm_exp + 52)
            if (top_e > 1023):
                if al_num_eq(sign, 1):
                    return xaire_f64_ninf()
                else:
                    return xaire_f64_inf()
            elif (norm_mant < p52):
                return xaire_bits_to_f64(((sign * xaire_i64_half()) + norm_mant))
            else:
                biased = (top_e + 1023)
                return xaire_bits_to_f64(((sign * xaire_i64_half()) + ((biased * p52) + (norm_mant - p52))))

# Rounds an exact arbitrary-precision dyadic integer (sign, mag * 2^exp) directly to binary32 without double rounding.
def xaire_round_dyadic_f32(mag: Any, exp: int, sign: int) -> float:
    if al_num_eq(mag, 0):
        if al_num_eq(sign, 1):
            return xaire_f64_neg_zero()
        else:
            return f64(0)
    else:
        bl = xaire_bitlen_loop(mag, 0)
        sh = (bl - 24)
        e_top = (exp + (bl - 1))
        if (e_top > 127):
            if al_num_eq(sign, 1):
                return xaire_f64_ninf()
            else:
                return xaire_f64_inf()
        elif (e_top < -150):
            if al_num_eq(sign, 1):
                return xaire_f64_neg_zero()
            else:
                return f64(0)
        else:
            sh1 = ((-149 - exp) if (e_top < -126) else sh)
            mant = (
                (mag * xaire_pow2((0 - sh1)))
                if (sh1 <= 0)
                else (
                    lambda d:
                        (
                            lambda q:
                                (
                                    lambda rem:
                                        (
                                            lambda half:
                                                (
                                                    lambda up:
                                                        ((q + 1) if al_truthy(up) else q)
                                                )((al_bool((rem > half)) or (al_bool(al_num_eq(rem, half)) and al_bool(al_num_eq((q % 2), 1)))))
                                        )(al_div(d, 2))
                                )((mag % d))
                        )(al_div(mag, d))
                )(xaire_pow2(sh1))
            )
            exp1 = (exp + sh1)
            p23 = 8388608
            p24 = 16777216
            norm_mant = (al_div(mant, 2) if (mant >= p24) else mant)
            norm_exp = ((exp1 + 1) if (mant >= p24) else exp1)
            top_e = (norm_exp + 23)
            if (top_e > 127):
                if al_num_eq(sign, 1):
                    return xaire_f64_ninf()
                else:
                    return xaire_f64_inf()
            elif (norm_mant < p23):
                return xaire_bits32_to_f64(((sign * 2147483648) + norm_mant))
            else:
                biased = (top_e + 127)
                return xaire_bits32_to_f64(((sign * 2147483648) + ((biased * p23) + (norm_mant - p23))))

# Unpacks a finite f64 into exact integer components (list sign significand exponent) for software FMA.
def xaire_f64_unpack_fin(x: float) -> XaaeIntList:
    u = xaire_f64_to_bits(x)
    p52 = 4503599627370496
    sign = al_div(u, xaire_i64_half())
    rem1 = (u % xaire_i64_half())
    exp = al_div(rem1, p52)
    frac = (rem1 % p52)
    if (al_num_eq(exp, 0) and al_num_eq(frac, 0)):
        return [sign, 0, 0]
    elif al_num_eq(exp, 0):
        return [sign, frac, -1074]
    else:
        return [sign, (p52 + frac), (exp - 1075)]

# Use the portable FMA NaN rather than relying on the host's invalid-operation sign and payload.
# local
def xaire_fma_nan() -> float:
    return xaire_bits_to_f64(9221120237041090560)

# Computes single-rounding IEEE-754 fused multiply-add (a*b + c) for f64/f32 using exact BigInt arithmetic and sticky bits.
def xaire_fma_core(a: float, b: float, c: float, is_f32: bool) -> float:
    if (al_truthy(xaire_f64_nan_p(a)) or
        al_truthy(xaire_f64_nan_p(b)) or
        al_truthy(xaire_f64_nan_p(c))):
        return xaire_fma_nan()
    elif (al_num_eq(a, xaire_f64_inf()) or
        al_num_eq(a, xaire_f64_ninf()) or
        al_num_eq(b, xaire_f64_inf()) or
        al_num_eq(b, xaire_f64_ninf())):
        if (al_num_eq(a, f64(0)) or al_num_eq(b, f64(0))):
            return xaire_fma_nan()
        else:
            p = (a * b)
            pneg = al_bool((p < f64(0)))
            if (al_num_eq(c, xaire_f64_inf()) and al_truthy(pneg)):
                return xaire_fma_nan()
            elif (al_num_eq(c, xaire_f64_ninf()) and (not al_truthy(pneg))):
                return xaire_fma_nan()
            else:
                return p
    elif (al_num_eq(c, xaire_f64_inf()) or al_num_eq(c, xaire_f64_ninf())):
        return c
    else:
        ua = xaire_f64_unpack_fin(a)
        ub = xaire_f64_unpack_fin(b)
        uc = xaire_f64_unpack_fin(c)
        sa = nth(0, ua)
        ma = nth(1, ua)
        ea = nth(2, ua)
        sb = nth(0, ub)
        mb = nth(1, ub)
        eb = nth(2, ub)
        sc = nth(0, uc)
        mc = nth(1, uc)
        ec = nth(2, uc)
        psign = (0 if al_num_eq(sa, sb) else 1)
        pmag = (ma * mb)
        pexp = (ea + eb)
        if (al_num_eq(pmag, 0) and al_num_eq(mc, 0)):
            if (al_num_eq(psign, 1) and al_num_eq(sc, 1)):
                return xaire_f64_neg_zero()
            else:
                return f64(0)
        elif al_num_eq(pmag, 0):
            if al_truthy(is_f32):
                return xaire_round_f32(c)
            else:
                return c
        elif al_num_eq(mc, 0):
            if al_truthy(is_f32):
                return xaire_round_dyadic_f32(pmag, pexp, psign)
            else:
                return xaire_round_dyadic_f64(pmag, pexp, psign)
        else:
            p_signed = ((0 - pmag) if al_num_eq(psign, 1) else pmag)
            c_signed = ((0 - mc) if al_num_eq(sc, 1) else mc)
            diff = (pexp - ec)
            if (diff > 120):
                sh = (diff - 120)
                d = xaire_pow2(sh)
                c_hi = xaire_trunc_div(c_signed, d)
                c_stk = (0 if al_num_eq((c_signed % d), 0) else (-1 if (c_signed < 0) else 1))
                p_sc = (p_signed * xaire_pow2(120))
                tot = (p_sc + (c_hi + c_stk))
                tsign = (1 if (tot < 0) else 0)
                tmag = ((0 - tot) if (tot < 0) else tot)
                if al_num_eq(tot, 0):
                    return f64(0)
                elif al_truthy(is_f32):
                    return xaire_round_dyadic_f32(tmag, (pexp - 120), tsign)
                else:
                    return xaire_round_dyadic_f64(tmag, (pexp - 120), tsign)
            elif (diff < -120):
                sh = (-120 - diff)
                d = xaire_pow2(sh)
                p_hi = xaire_trunc_div(p_signed, d)
                p_stk = (0 if al_num_eq((p_signed % d), 0) else (-1 if (p_signed < 0) else 1))
                c_sc = (c_signed * xaire_pow2(120))
                tot = (c_sc + (p_hi + p_stk))
                tsign = (1 if (tot < 0) else 0)
                tmag = ((0 - tot) if (tot < 0) else tot)
                if al_num_eq(tot, 0):
                    return f64(0)
                elif al_truthy(is_f32):
                    return xaire_round_dyadic_f32(tmag, (ec - 120), tsign)
                else:
                    return xaire_round_dyadic_f64(tmag, (ec - 120), tsign)
            else:
                base_e = (pexp if (pexp < ec) else ec)
                p_sc = (p_signed * xaire_pow2((pexp - base_e)))
                c_sc = (c_signed * xaire_pow2((ec - base_e)))
                tot = (p_sc + c_sc)
                if al_num_eq(tot, 0):
                    return f64(0)
                else:
                    tsign = (1 if (tot < 0) else 0)
                    tmag = ((0 - tot) if (tot < 0) else tot)
                    if al_truthy(is_f32):
                        return xaire_round_dyadic_f32(tmag, base_e, tsign)
                    else:
                        return xaire_round_dyadic_f64(tmag, base_e, tsign)

# Double-precision single-rounding FMA wrapper for AIR-L l.fma and SIMD f64 v.fma.
def xaire_f64_fma(a: float, b: float, c: float) -> float:
    return xaire_fma_core(a, b, c, None)

# Single-precision single-rounding FMA wrapper avoiding double rounding via direct binary32 rounding.
def xaire_f32_fma(a: float, b: float, c: float) -> float:
    return xaire_fma_core(a, b, c, True)

# Flip the IEEE-754 sign bit of `x` without rounding (exact for signed zeros, subnormals, Infs, and NaNs).
def xaire_f64_neg_bits(x: float) -> float:
    u = xaire_f64_to_bits(x)
    h = xaire_i64_half()
    return xaire_bits_to_f64(((u - h) if (u >= h) else (u + h)))

# Evaluates ordered and unordered IEEE-754 floating-point comparison predicates for AIR-L l.fcmp.
def xaire_fcmp(pred: str, a: float, b: float) -> bool:
    ord = (al_bool(al_num_eq(a, a)) and al_bool(al_num_eq(b, b)))
    if (al_equal(pred, "eq") or al_equal(pred, "oeq") or al_equal(pred, "==")):
        return (al_bool(al_num_eq(a, b)) if al_truthy(ord) else None)
    elif (al_equal(pred, "ne") or al_equal(pred, "une") or al_equal(pred, "!=")):
        return (al_bool((not al_truthy(ord))) or al_bool((not al_num_eq(a, b))))
    elif al_equal(pred, "one"):
        return (al_bool((not al_num_eq(a, b))) if al_truthy(ord) else None)
    elif al_equal(pred, "ueq"):
        return (al_bool((not al_truthy(ord))) or al_bool(al_num_eq(a, b)))
    elif (al_equal(pred, "lt") or al_equal(pred, "olt") or al_equal(pred, "<")):
        return (al_bool((a < b)) if al_truthy(ord) else None)
    elif (al_equal(pred, "le") or al_equal(pred, "ole") or al_equal(pred, "<=")):
        return ((al_bool((a < b)) or al_bool(al_num_eq(a, b))) if al_truthy(ord) else None)
    elif (al_equal(pred, "gt") or al_equal(pred, "ogt") or al_equal(pred, ">")):
        return (al_bool((a > b)) if al_truthy(ord) else None)
    elif (al_equal(pred, "ge") or al_equal(pred, "oge") or al_equal(pred, ">=")):
        return ((al_bool((a > b)) or al_bool(al_num_eq(a, b))) if al_truthy(ord) else None)
    elif al_equal(pred, "ult"):
        return (al_bool((not al_truthy(ord))) or al_bool((a < b)))
    elif al_equal(pred, "ule"):
        return (al_bool((not al_truthy(ord))) or (al_bool((a < b)) or al_bool(al_num_eq(a, b))))
    elif al_equal(pred, "ugt"):
        return (al_bool((not al_truthy(ord))) or al_bool((a > b)))
    elif al_equal(pred, "uge"):
        return (al_bool((not al_truthy(ord))) or (al_bool((a > b)) or al_bool(al_num_eq(a, b))))
    elif al_equal(pred, "ord"):
        return ord
    elif al_equal(pred, "uno"):
        return al_bool((not al_truthy(ord)))
    else:
        return (al_bool(al_num_eq(a, b)) if al_truthy(ord) else None)

# Wraps a signed 64-bit wrapped integer as a tagged AIR-L raw i64 runtime value.
def xaire_mk_i64(n):
    return [sym("xaire-i64"), xaire_i64_wrap(n)]

# Wraps an integer masked to the signed bit width of an AIR integer type as a raw i64 value.
def xaire_mk_int_typed(n, ty):
    return [sym("xaire-i64"), xaire_int_wrap(n, xaire_type_bits(ty))]

# Wraps an unboxed host f64 as a tagged AIR-L raw float value.
def xaire_mk_f64(x):
    return [sym("xaire-f64"), x]

# Wraps an unsigned 64-bit address as a tagged AIR-L raw pointer value.
def xaire_mk_ptr(addr):
    return [sym("xaire-ptr"), xaire_uwrap(addr, 64)]

# Wraps a boolean condition as a tagged AIR b1 value using pre-allocated singleton pairs.
def xaire_mk_b1(b):
    if (b is None):
        return [sym("xaire-b1"), None]
    else:
        return [sym("xaire-b1"), True]

# Constructs a tagged SIMD vector value pairing its element type name with a list of raw lane values.
def xaire_mk_vec(ety, elems):
    return [sym("xaire-vec"), ety, elems]

# Constructs a tagged AIR-L heap reference pairing a 64-bit aligned base address with a 3-bit Alien value tag.
def xaire_mk_href(addr, tag):
    return [sym("xaire-href"), xaire_uwrap(addr, 64), tag]

# Constructs a tagged AIR-H closure value holding the target function name and captured environment list.
def xaire_mk_clo(fn_name, caps):
    return [sym("xaire-clo"), fn_name, caps]

# Constructs a tagged AIR-H struct value pairing its kind name with an ordered field list.
def xaire_mk_struct(kind, fields):
    return [sym("xaire-struct"), kind, fields]

# Wraps an arena-allocated value with its generation id so use-after-free can be detected after arena exit.
def xaire_mk_aobj(gen, payload):
    return [sym("xaire-aobj"), gen, payload]

# Checks whether a runtime value is an internal tagged record with a specific symbol head.
def xaire_tag_head_p(v: Any, tag: str) -> bool:
    return (pairp(v) and al_eq(head(v), tag))

# Recognizes unboxed AIR-L raw values (i64, f64, ptr, b1, SIMD vec) distinct from boxed val objects.
def xaire_raw_p(v: Any) -> bool:
    return (
        pairp(v) and
        (
            al_eq(head(v), sym("xaire-i64")) or
            (
                al_eq(head(v), sym("xaire-f64")) or
                (
                    al_eq(head(v), sym("xaire-ptr")) or
                    (al_eq(head(v), sym("xaire-b1")) or al_eq(head(v), sym("xaire-vec")))
                )
            )
        )
    )

# Wraps a closure thunk as an interpreter future value for `rt_b_future`/`rt_b_force`.
def xaire_mk_fut(clo):
    return [sym("xaire-fut"), clo]

# Recognizes interpreter-internal boxed wrapper records that must not be treated as user cons pairs.
def xaire_special_val_p(v: Any) -> bool:
    return (
        pairp(v) and
        (
            al_eq(head(v), sym("xaire-href")) or
            (
                al_eq(head(v), sym("xaire-clo")) or
                (
                    al_eq(head(v), sym("xaire-fut")) or
                    (
                        al_eq(head(v), sym("xaire-struct")) or
                        (al_eq(head(v), sym("xaire-aobj")) or al_eq(head(v), sym("xaire-hamt-fallback")))
                    )
                )
            )
        )
    )

# Extracts an integer from raw i64/ptr/b1 or boxed integer values for permissive AIR-L integer consumers.
def xaire_unwrap_int(v):
    if al_truthy(xaire_tag_head_p(v, sym("xaire-i64"))):
        return nth(1, v)
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-ptr"))):
        return nth(1, v)
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-b1"))):
        if al_truthy(nth(1, v)):
            return 1
        else:
            return 0
    elif numberp(v):
        return v
    else:
        return None

# Extracts an integer only from raw i64 or boxed integer values, rejecting pointers and b1 booleans.
def xaire_unwrap_strict_int(v):
    if al_truthy(xaire_tag_head_p(v, sym("xaire-i64"))):
        return nth(1, v)
    elif numberp(v):
        return v
    else:
        return None

# Extracts a host f64 from either a raw xaire-f64 wrapper or a boxed host f64.
def xaire_unwrap_f64(v):
    if al_truthy(xaire_tag_head_p(v, sym("xaire-f64"))):
        return nth(1, v)
    elif f64p(v):
        return v
    else:
        return None

# Interprets a b1, raw i64 (nonzero), or boxed val (non-nil) as a branch/select truth value.
def xaire_b1_true_p(v: Any) -> bool:
    if pairp(v):
        h = head(v)
        if al_eq(h, sym("xaire-b1")):
            return al_bool((not (head(tail(v)) is None)))
        elif al_eq(h, sym("xaire-i64")):
            return al_bool((not al_num_eq(head(tail(v)), 0)))
        else:
            return True
    else:
        return al_bool((not (v is None)))

# Dereference arena wrapper (checking dead_gens). Returns (values ok v-or-trap).
def xaire_deref(v: Any, dead_gens: XaaeGenSet) -> tuple[bool, Any]:
    if (pairp(v) and al_eq(head(v), sym("xaire-aobj"))):
        gen = head(tail(v))
        payload = head(tail(tail(v)))
        if (gen in dead_gens):
            return (None, [sym("trap"), "arena-use-after-free", ("deref of dead arena generation " + str(gen))])
        else:
            return xaire_deref(payload, dead_gens)
    else:
        return (True, v)

# Tags a newly allocated value with the innermost active arena generation, or leaves it bare outside arenas.
def xaire_wrap_arena(v: Any, arena_stack: XaaeArenaStack):
    if (arena_stack is None):
        return v
    else:
        return xaire_mk_aobj(head(head(arena_stack)), v)

# Tail-recursive deep check ensuring no nested dead arena objects exist
# Prepends a list of values onto the dead-arena traversal worklist.
def xaire_push_all_wl[A](xs: list[A], wl: list[A]) -> list[A]:
    if (xs is None):
        return wl
    else:
        return xaire_push_all_wl(tail(xs), cons(head(xs), wl))

# Pushes all keys and values of a map onto the dead-arena traversal worklist.
def xaire_push_map_wl[Kt, Vt](ks: list[Kt], m: dict[Kt, Vt], wl: XaaeAnyList) -> XaaeAnyList:
    if (ks is None):
        return wl
    else:
        k = head(ks)
        return xaire_push_map_wl(tail(ks), m, cons(k, cons(m.get(k), wl)))

# Iteratively walks nested values and hrefs via an explicit worklist, trapping on any dead arena generation.
def xaire_check_no_dead_wl(wl: XaaeAnyList, dead_gens: XaaeGenSet, agen: XaaeIntMap) -> tuple[bool, Any]:
    if (wl is None):
        return (True, None)
    else:
        cur = head(wl)
        rem = tail(wl)
        ok, dv = xaire_deref(cur, dead_gens)
        if (ok is None):
            return (None, dv)
        elif al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))):
            addr = nth(1, dv)
            g = agen.get(addr)
            if (numberp(g) and (g in dead_gens)):
                return (None, [sym("trap"), "arena-use-after-free", ("dead arena href 0x" + xaire_to_hex(addr))])
            else:
                return xaire_check_no_dead_wl(rem, dead_gens, agen)
        elif al_truthy(xaire_raw_p(dv)):
            return xaire_check_no_dead_wl(rem, dead_gens, agen)
        elif al_truthy(xaire_tag_head_p(dv, sym("xaire-clo"))):
            return xaire_check_no_dead_wl(xaire_push_all_wl(nth(2, dv), rem), dead_gens, agen)
        elif al_truthy(xaire_tag_head_p(dv, sym("xaire-fut"))):
            return xaire_check_no_dead_wl(cons(nth(1, dv), rem), dead_gens, agen)
        elif al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))):
            return xaire_check_no_dead_wl(xaire_push_all_wl(nth(2, dv), rem), dead_gens, agen)
        elif pairp(dv):
            return xaire_check_no_dead_wl(cons(head(dv), cons(tail(dv), rem)), dead_gens, agen)
        elif vecp(dv):
            return xaire_check_no_dead_wl(xaire_push_all_wl(xaire_vec_to_list(dv), rem), dead_gens, agen)
        elif mapp(dv):
            return xaire_check_no_dead_wl(xaire_push_map_wl(map_keys(dv), dv, rem), dead_gens, agen)
        else:
            return xaire_check_no_dead_wl(rem, dead_gens, agen)

# Tail-recursive deep structural equality (checking dead-gens at every level; closures compared by eq)
# Pushes element-wise pairs from two lists onto the deep structural-equality worklist.
def xaire_push_zip_wl[A, B](xs: list[A], ys: list[B], wl: XaaePairList[A, B]) -> XaaePairList[A, B]:
    if ((xs is None) or (ys is None)):
        return wl
    else:
        return xaire_push_zip_wl(tail(xs), tail(ys), cons(cons(head(xs), head(ys)), wl))

# Verifies matching map keys and pushes corresponding value pairs onto the deep equality worklist.
def xaire_push_map_cmp_wl[Kt, Vt](ks: list[Kt], m1: dict[Kt, Vt], m2: dict[Kt, Vt], wl: XaaePairList[Vt, Vt]) -> tuple[bool, XaaePairList[Vt, Vt]]:
    if (ks is None):
        return (True, wl)
    else:
        k = head(ks)
        if (not (k in m2)):
            return (None, None)
        else:
            return xaire_push_map_cmp_wl(tail(ks), m1, m2, cons(cons(m1.get(k), m2.get(k)), wl))

# Accumulates 32-bit little-endian unsigned limbs of a tag-6 heap BigInt href from highest to lowest limb.
def xaire_href_bigint_mag(mem: XaaeMemMap, addr: Any, i: int, acc: Any):
    if (i < 0):
        return acc
    else:
        limb = xaire_read_bytes_le_loop(mem, (addr + 24 + (i * 4)), 0, 4, 0)
        return xaire_href_bigint_mag(mem, addr, (i - 1), ((acc * 4294967296) + limb))

# Reconstructs the signed host integer value of a tag-6 heap BigInt href (header kind 48, sign at +8, nlimbs at +16, u32 limbs at +24).
def xaire_href_bigint_val(addr: Any, mem: XaaeMemMap):
    hk = xaire_href_hdr_kind(addr, mem)
    sign = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))
    nl = xaire_unwrap_int(xaire_mem_load(mem, (addr + 16), "i64"))
    if (numberp(hk) and
        al_num_eq(hk, 48) and
        numberp(sign) and
        numberp(nl) and
        (nl >= 0) and
        (nl <= 16384)):
        mag = xaire_href_bigint_mag(mem, addr, (nl - 1), 0)
        if (sign < 0):
            return (0 - mag)
        else:
            return mag
    else:
        return None

# Reads raw f64 or i64 fields from a kind-120/152 heap struct href (starting at offset 16 up to totb) as host values.
def xaire_href_raw_struct_fields(mem: XaaeMemMap, addr: Any, off: int, totb: int, is_f64: bool, acc: XaaeAnyList) -> XaaeAnyList:
    if (off >= totb):
        return reverse(acc)
    else:
        el = (
            xaire_unwrap_f64(xaire_mem_load(mem, (addr + off), "f64"))
            if al_truthy(is_f64)
            else xaire_unwrap_int(xaire_mem_load(mem, (addr + off), "i64"))
        )
        return xaire_href_raw_struct_fields(mem, addr, (off + 8), totb, is_f64, cons(el, acc))

# Validates a kind-104 heap vector length against a safe cap (65536) and header totb when present.
# local
def xaire_href_vec_len_ok_p(addr: Any, vlen: Any, mem: XaaeMemMap) -> bool:
    return (
        (
            (
                (
                    (
                        lambda tb:
                            (al_bool(al_num_eq(tb, 0)) or al_bool(((16 + (vlen * 8)) <= tb)))
                    )(xaire_href_totb(addr, mem))
                    if (vlen <= 65536)
                    else None
                )
                if (vlen >= 0)
                else None
            )
            if (not f64p(vlen))
            else None
        )
        if numberp(vlen)
        else None
    )

# Validates a kind-120/152 raw-struct header byte count (8-byte aligned within [16, 524288]).
# local
def xaire_href_raw_totb_ok_p(totb: Any) -> bool:
    return (
        numberp(totb) and
        (
            al_bool((not f64p(totb))) and
            (al_bool((totb >= 16)) and (al_bool((totb <= 524288)) and al_bool(al_num_eq((totb % 8), 0))))
        )
    )

# Dereferences arena wrappers and reifies single-level heap hrefs (pairs, vecs, boxed f64, BigInt) from virtual memory.
def xaire_deref_mem(v: Any, dead_gens: XaaeGenSet, mem: XaaeMemMap) -> tuple[bool, Any]:
    if (not pairp(v)):
        return (True, v)
    else:
        ok, dv = xaire_deref(v, dead_gens)
        if (ok is None):
            return (None, dv)
        elif (pairp(dv) and al_eq(head(dv), sym("xaire-href")) and (not (mem is None))):
            addr = head(tail(dv))
            htag = head(tail(tail(dv)))
            if al_num_eq(htag, 1):
                return (True, cons(xaire_mem_load(mem, (addr + 8), "val"), xaire_mem_load(mem, (addr + 16), "val")))
            elif al_num_eq(htag, 5):
                hk = xaire_href_hdr_kind(addr, mem)
                if (numberp(hk) and al_num_eq(hk, 104)):
                    vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))
                    if al_truthy(xaire_href_vec_len_ok_p(addr, vlen, mem)):
                        return (True, xaire_list_to_vec(xaire_href_vec_to_list(mem, addr, 0, vlen, None)))
                    else:
                        return (True, dv)
                elif (numberp(hk) and al_num_eq(hk, 216)):
                    return (True, xaire_unwrap_f64(xaire_mem_load(mem, (addr + 8), "f64")))
                else:
                    return (True, dv)
            elif al_num_eq(htag, 6):
                iv = xaire_href_bigint_val(addr, mem)
                if numberp(iv):
                    return (True, iv)
                else:
                    return (True, dv)
            else:
                return (True, dv)
        else:
            return (True, dv)

# Walks a cons spine (unwrapping arena wrappers and tag-1 heap hrefs) with cycle detection and node budget.
def xaire_reify_mem_collect_spine(cur: Any, mem: XaaeMemMap, rev_acc: XaaeAnyList, vis: XaaeGenSet, sp_vis: XaaeGenSet, budget: int):
    if (budget <= 0):
        return (reverse(rev_acc), cur, 0)
    elif al_truthy(xaire_tag_head_p(cur, sym("xaire-aobj"))):
        return xaire_reify_mem_collect_spine(nth(2, cur), mem, rev_acc, vis, sp_vis, al_wrap((budget - 1)))
    elif (cur is None):
        return (reverse(rev_acc), None, budget)
    elif (al_truthy(xaire_tag_head_p(cur, sym("xaire-href"))) and
        al_num_eq(nth(2, cur), 1) and
        (not (mem is None))):
        addr = nth(1, cur)
        if ((addr in vis) or (addr in sp_vis)):
            return (reverse(rev_acc), cur, budget)
        else:
            return xaire_reify_mem_collect_spine(xaire_mem_load(mem, (addr + 16), "val"), mem, cons(xaire_mem_load(mem, (addr + 8), "val"), rev_acc), vis, map_put(sp_vis, addr, True), al_wrap((budget - 1)))
    elif (pairp(cur) and (not al_truthy(xaire_raw_p(cur))) and (not al_truthy(xaire_special_val_p(cur)))):
        return xaire_reify_mem_collect_spine(tail(cur), mem, cons(head(cur), rev_acc), vis, sp_vis, al_wrap((budget - 1)))
    else:
        return (reverse(rev_acc), cur, budget)

# Enters an AIR-L heap href during iterative reification, bounding cycles, DAG expansion, and forged header sizes.
# local
def xaire_reify_enter_href(v: Any, stk: XaaeAnyList, mem: XaaeMemMap, vis: XaaeGenSet, budget: int):
    addr = nth(1, v)
    htag = nth(2, v)
    if ((budget <= 0) or (addr in vis)):
        return xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, budget)
    else:
        vis1 = map_put(vis, addr, True)
        stk1 = cons([sym("leave-href"), addr], stk)
        b1 = al_wrap((budget - 1))
        if al_num_eq(htag, 1):
            elems, tail_2, b2 = xaire_reify_mem_collect_spine(v, mem, None, vis, {}, b1)
            if (elems is None):
                return xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, b2)
            else:
                return xaire_reify_mem_loop(sym("enter"), head(elems), cons([sym("list-elems"), tail(elems), None, al_bool((not (tail_2 is None))), tail_2], stk1), mem, vis1, b2)
        elif al_num_eq(htag, 5):
            hk = xaire_href_hdr_kind(addr, mem)
            if (numberp(hk) and al_num_eq(hk, 104)):
                vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))
                if (al_truthy(xaire_href_vec_len_ok_p(addr, vlen, mem)) and (vlen <= b1)):
                    items = xaire_href_vec_to_list(mem, addr, 0, vlen, None)
                    if (items is None):
                        return xaire_reify_mem_loop(sym("ret"), [], stk, mem, vis, b1)
                    else:
                        return xaire_reify_mem_loop(sym("enter"), head(items), cons([sym("vec-items"), tail(items), None], stk1), mem, vis1, al_wrap((b1 - vlen)))
                else:
                    return xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, b1)
            elif (numberp(hk) and (al_num_eq(hk, 120) or al_num_eq(hk, 152))):
                totb = xaire_href_totb(addr, mem)
                if (al_truthy(xaire_href_raw_totb_ok_p(totb)) and (al_div((totb - 16), 8) <= b1)):
                    fs = xaire_href_raw_struct_fields(mem, addr, 16, totb, al_bool(al_num_eq(hk, 120)), None)
                    return xaire_reify_mem_loop(sym("enter"), xaire_mem_load(mem, (addr + 8), "val"), cons([sym("raw-struct"), fs], stk1), mem, vis1, al_wrap((b1 - al_div((totb - 16), 8))))
                else:
                    return xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, b1)
            elif (numberp(hk) and al_num_eq(hk, 216)):
                return xaire_reify_mem_loop(sym("ret"), xaire_unwrap_f64(xaire_mem_load(mem, (addr + 8), "f64")), stk, mem, vis, b1)
            else:
                return xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, b1)
        elif al_num_eq(htag, 6):
            iv = xaire_href_bigint_val(addr, mem)
            return xaire_reify_mem_loop(sym("ret"), (iv if numberp(iv) else v), stk, mem, vis, b1)
        else:
            return xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, b1)

# Explicit-stack iterative loop materializing AIR-L heap hrefs and arena wrappers with cycle and work-budget bounds.
def xaire_reify_mem_loop(mode: str, v: Any, stk: XaaeAnyList, mem: XaaeMemMap, vis: XaaeGenSet, budget: int):
    if al_eq(mode, sym("enter")):
        if (budget <= 0):
            return xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, 0)
        elif al_truthy(xaire_tag_head_p(v, sym("xaire-aobj"))):
            return xaire_reify_mem_loop(sym("enter"), nth(2, v), stk, mem, vis, al_wrap((budget - 1)))
        elif (al_truthy(xaire_tag_head_p(v, sym("xaire-href"))) and (not (mem is None))):
            return xaire_reify_enter_href(v, stk, mem, vis, budget)
        elif (pairp(v) and (not al_truthy(xaire_raw_p(v))) and (not al_truthy(xaire_special_val_p(v)))):
            elems, tail_2, b2 = xaire_reify_mem_collect_spine(v, mem, None, vis, {}, budget)
            if (elems is None):
                return xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, b2)
            else:
                return xaire_reify_mem_loop(sym("enter"), head(elems), cons([sym("list-elems"), tail(elems), None, al_bool((not (tail_2 is None))), tail_2], stk), mem, vis, b2)
        elif vecp(v):
            items = xaire_vec_to_list(v)
            if (items is None):
                return xaire_reify_mem_loop(sym("ret"), [], stk, mem, vis, al_wrap((budget - 1)))
            else:
                return xaire_reify_mem_loop(sym("enter"), head(items), cons([sym("vec-items"), tail(items), None], stk), mem, vis, al_wrap((budget - 1)))
        elif mapp(v):
            kvs = xaire_map_plain_pairs(v)
            if (kvs is None):
                return xaire_reify_mem_loop(sym("ret"), {}, stk, mem, vis, al_wrap((budget - 1)))
            else:
                return xaire_reify_mem_loop(sym("enter"), head(head(kvs)), cons([sym("map-kvs"), tail(kvs), None, sym("key"), tail(head(kvs)), None], stk), mem, vis, al_wrap((budget - 1)))
        else:
            return xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, al_wrap((budget - 1)))
    elif (stk is None):
        return v
    else:
        fr = head(stk)
        rest = tail(stk)
        ftag = head(fr)
        if al_eq(ftag, sym("leave-href")):
            return xaire_reify_mem_loop(sym("ret"), v, rest, mem, map_del(vis, nth(1, fr)), budget)
        elif al_eq(ftag, sym("vec-items")):
            rem = nth(1, fr)
            ndone = cons(v, nth(2, fr))
            if (rem is None):
                return xaire_reify_mem_loop(sym("ret"), xaire_list_to_vec(reverse(ndone)), rest, mem, vis, budget)
            else:
                return xaire_reify_mem_loop(sym("enter"), head(rem), cons([sym("vec-items"), tail(rem), ndone], rest), mem, vis, budget)
        elif al_eq(ftag, sym("raw-struct")):
            return xaire_reify_mem_loop(sym("ret"), xaire_list_to_vec(cons(v, nth(1, fr))), rest, mem, vis, budget)
        elif al_eq(ftag, sym("list-elems")):
            rem = nth(1, fr)
            ndone = cons(v, nth(2, fr))
            has_tail = nth(3, fr)
            raw_tail = nth(4, fr)
            if (not (rem is None)):
                return xaire_reify_mem_loop(sym("enter"), head(rem), cons([sym("list-elems"), tail(rem), ndone, has_tail, raw_tail], rest), mem, vis, budget)
            elif al_truthy(has_tail):
                return xaire_reify_mem_loop(sym("enter"), raw_tail, cons([sym("list-tail"), ndone], rest), mem, vis, budget)
            else:
                return xaire_reify_mem_loop(sym("ret"), reverse(ndone), rest, mem, vis, budget)
        elif al_eq(ftag, sym("list-tail")):
            return xaire_reify_mem_loop(sym("ret"), xaire_rt_append_prefix(nth(1, fr), v), rest, mem, vis, budget)
        else:
            rem_kvs = nth(1, fr)
            phase = nth(3, fr)
            slot = nth(4, fr)
            rpairs = nth(5, fr)
            if al_eq(phase, sym("key")):
                return xaire_reify_mem_loop(sym("enter"), slot, cons([sym("map-kvs"), rem_kvs, None, sym("val"), v, rpairs], rest), mem, vis, budget)
            else:
                np = cons(cons(slot, v), rpairs)
                if (rem_kvs is None):
                    return xaire_reify_mem_loop(sym("ret"), xaire_map_from_reified(np, {}), rest, mem, vis, budget)
                else:
                    return xaire_reify_mem_loop(sym("enter"), head(head(rem_kvs)), cons([sym("map-kvs"), tail(rem_kvs), None, sym("key"), tail(head(rem_kvs)), np], rest), mem, vis, budget)

# Host map of reified (key . value) entries; a key containing NaN gets its own entry with its value kept in the map's
# registry (as xaire-map-put-key does), so displaying the reified map still shows it.
def xaire_map_from_reified(ps: XaaePairList[Any, Any], m: XaaeAnyMap) -> XaaeAnyMap:
    if (ps is None):
        return m
    else:
        k = head(head(ps))
        v = tail(head(ps))
        return xaire_map_from_reified(tail(ps), (
            map_put(m, k, v)
            if al_equal(k, k)
            else map_put(map_put(m, k, xaire_mkv_tag), xaire_nanreg_key(), cons([xaire_mkv_tag, k, v, k], xaire_map_nanreg(m)))
        ))

# Converts AIR-L heap hrefs (pairs, vecs, raw structs, boxed f64, BigInt) and arena wrappers into host values iteratively.
def xaire_reify_mem_val(v: Any, mem: XaaeMemMap):
    return xaire_reify_mem_loop(sym("enter"), v, None, mem, {}, 65536)

# Worklist walk: true when a (dereferenced) map key is an AIR-L heap href, or reaches an href, arena wrapper, or
# internal map-entry box (xaire-mkv / nanreg) through pairs, vectors, structs or maps; such keys need a canonical form
# because host `equal` would compare their addresses, generations, or internal wrapper boxes.
def xaire_key_canon_loop(wl: XaaeAnyList, top: bool) -> bool:
    if (wl is None):
        return None
    else:
        v = head(wl)
        rem = tail(wl)
        if al_truthy(xaire_tag_head_p(v, sym("xaire-href"))):
            return True
        elif al_truthy(xaire_tag_head_p(v, sym("xaire-aobj"))):
            if al_truthy(top):
                return xaire_key_canon_loop(cons(nth(2, v), rem), None)
            else:
                return True
        elif al_truthy(xaire_tag_head_p(v, sym("xaire-struct"))):
            return xaire_key_canon_loop(append(nth(2, v), rem), None)
        elif (al_truthy(xaire_mkv_p(v)) or al_truthy(xaire_nanreg_key_p(v))):
            return True
        elif (pairp(v) and (not al_truthy(xaire_raw_p(v))) and (not al_truthy(xaire_special_val_p(v)))):
            return xaire_key_canon_loop(cons(head(v), cons(tail(v), rem)), None)
        elif vecp(v):
            return xaire_key_canon_loop(append(xaire_vec_to_list(v), rem), None)
        elif mapp(v):
            return xaire_key_canon_loop(xaire_push_map_wl(map_keys(v), v, rem), None)
        else:
            return xaire_key_canon_loop(rem, None)

# Canonical host map key: a key reaching AIR-L heap hrefs (raw structs, pairs, vecs, boxed f64, BigInt) is reified to a
# host value, so lookups use the same structural `equal` (and map-keys the same order) as native code and alien-eval
# instead of the virtual address of one particular copy; other keys are used as-is.
def xaire_map_key(dk, mem: XaaeMemMap):
    if ((not (mem is None)) and al_truthy(xaire_key_canon_loop([dk], True))):
        return xaire_reify_mem_val(dk, mem)
    else:
        return dk

# Unforgeable private tag of a map entry stored under a canonical key: #(tag original-key value), or
# #(tag original-key value canonical-key) for an entry whose key contains NaN (see xaire-map-put-key).
def xaire_mkv_tag(x):
    return x

# True when a stored map value is a canonical-key entry box.
def xaire_mkv_p(v) -> bool:
    return (
        vecp(v) and
        (
            al_bool((al_len(v) >= 3)) and
            (al_bool((al_len(v) <= 4)) and al_eq(al_at(v, 0), xaire_mkv_tag))
        )
    )

# Stored map value -> program value (unboxing a canonical-key entry).
def xaire_mkv_val(v):
    if al_truthy(xaire_mkv_p(v)):
        return al_at(v, 2)
    else:
        return v

# Stored map key/value -> the key object the program inserted (raw-struct hrefs stay usable by accessors).
def xaire_mkv_key(k, v):
    if al_truthy(xaire_mkv_p(v)):
        return al_at(v, 1)
    else:
        return k

# Host key of a map's NaN-key registry: it holds a private host closure, so no program key is ever equal to it.
def xaire_nanreg_key():
    return [xaire_mkv_tag, sym("nanreg")]

# True for the registry key in a host key list.
def xaire_nanreg_key_p(k) -> bool:
    return (vecp(k) and (al_bool(al_num_eq(al_len(k), 2)) and al_eq(al_at(k, 0), xaire_mkv_tag)))

# The NaN-key entry boxes #(tag original-key value canonical-key) of a host map (nil when it has none).
def xaire_map_nanreg(m: XaaeAnyMap) -> XaaeAnyList:
    return al_map_get_or(m, xaire_nanreg_key(), None)

# Insert KEY -> VAL with structural key semantics. A key needing canonicalization is stored under its reified form with
# the value boxed together with the original key object, so map-keys returns what the program put. A key containing
# NaN never equals itself, so (exactly as natively) each such put adds an entry that no get/has/del can find; its host
# entry only orders it among the keys, and its data lives in the map's registry, matched back by xaire-map-entries.
def xaire_map_put_key(m: XaaeAnyMap, k, v, mem: XaaeMemMap) -> XaaeAnyMap:
    ck = xaire_map_key(k, mem)
    if (not al_equal(ck, ck)):
        return map_put(map_put(m, ck, xaire_mkv_tag), xaire_nanreg_key(), cons([xaire_mkv_tag, k, v, ck], xaire_map_nanreg(m)))
    elif al_eq(ck, k):
        return map_put(m, k, v)
    else:
        return map_put(m, ck, [xaire_mkv_tag, k, v])

# Look up KEY with structural key semantics, unboxing canonical-key entries (nil when absent).
def xaire_map_get_key(m: XaaeAnyMap, k, mem: XaaeMemMap):
    return xaire_mkv_val(m.get(xaire_map_key(k, mem)))

# Number of program entries of a host map (the NaN-key registry is not one).
def xaire_map_count(m: XaaeAnyMap) -> int:
    if (xaire_nanreg_key() in m):
        return (al_len(m) - 1)
    else:
        return al_len(m)

# Merge two host maps like map-merge: NaN-key entries never collide, so both registries survive.
def xaire_map_merge(a: XaaeAnyMap, b: XaaeAnyMap) -> XaaeAnyMap:
    ra = xaire_map_nanreg(a)
    rb = xaire_map_nanreg(b)
    m = map_merge(a, b)
    if ((ra is None) or (rb is None)):
        return m
    else:
        return map_put(m, xaire_nanreg_key(), append(rb, ra))

# Element-wise equality of two f64-vec or f32-vec values treating two NaNs as equal.
def xaire_fvec_nan_eq_p(a, b, i: int, n: int, is_f32: bool) -> bool:
    if (i >= n):
        return True
    else:
        x = (al_vec_ref(a, i) if al_truthy(is_f32) else al_vec_ref(a, i))
        y = (al_vec_ref(b, i) if al_truthy(is_f32) else al_vec_ref(b, i))
        if ((al_truthy(xaire_f64_nan_p(x)) and al_truthy(xaire_f64_nan_p(y))) or al_equal(x, y)):
            return xaire_fvec_nan_eq_p(a, b, (i + 1), n, is_f32)
        else:
            return None

# Structural equality treating two NaNs as equal (worklist of pairs), used to match a NaN host key to its registry box.
def xaire_nan_equal_wl(wl: XaaePairList[Any, Any]) -> bool:
    if (wl is None):
        return True
    else:
        a = head(head(wl))
        b = tail(head(wl))
        rem = tail(wl)
        if (f64p(a) and f64p(b)):
            if ((al_truthy(xaire_f64_nan_p(a)) and al_truthy(xaire_f64_nan_p(b))) or al_equal(a, b)):
                return xaire_nan_equal_wl(rem)
            else:
                return None
        elif (pairp(a) and pairp(b)):
            return xaire_nan_equal_wl(cons(cons(head(a), head(b)), cons(cons(tail(a), tail(b)), rem)))
        elif (vecp(a) and vecp(b)):
            if al_num_eq(al_len(a), al_len(b)):
                return xaire_nan_equal_wl(xaire_push_zip_wl(xaire_vec_to_list(a), xaire_vec_to_list(b), rem))
            else:
                return None
        elif (mapp(a) and mapp(b)):
            if al_num_eq(xaire_map_count(a), xaire_map_count(b)):
                return xaire_nan_equal_wl(xaire_push_zip_wl(xaire_map_plain_pairs(a), xaire_map_plain_pairs(b), rem))
            else:
                return None
        elif (isinstance(a, list) and isinstance(b, list)):
            if (al_num_eq(al_len(a), al_len(b)) and al_truthy(xaire_fvec_nan_eq_p(a, b, 0, al_len(a), None))):
                return xaire_nan_equal_wl(rem)
            else:
                return None
        elif (isinstance(a, list) and isinstance(b, list)):
            if (al_num_eq(al_len(a), al_len(b)) and al_truthy(xaire_fvec_nan_eq_p(a, b, 0, al_len(a), True))):
                return xaire_nan_equal_wl(rem)
            else:
                return None
        elif al_equal(a, b):
            return xaire_nan_equal_wl(rem)
        else:
            return None

# Remove and return the first registry box whose canonical key matches CK up to NaN: (values box rest-of-registry).
def xaire_nanreg_take(reg: XaaeAnyList, ck, acc: XaaeAnyList):
    if (reg is None):
        return (None, reverse(acc))
    elif al_truthy(xaire_nan_equal_wl([cons(al_at(head(reg), 3), ck)])):
        return (head(reg), append(reverse(acc), tail(reg)))
    else:
        return xaire_nanreg_take(tail(reg), ck, cons(head(reg), acc))

# (host-key . stored-value) entries of a host map in its (canonical, native-matching) key order, without the registry;
# each NaN key takes one matching registry box (entries with equal-up-to-NaN keys are indistinguishable natively).
def xaire_map_entries_loop(ks: XaaeAnyList, m: XaaeAnyMap, reg: XaaeAnyList, acc: XaaePairList[Any, Any]) -> XaaePairList[Any, Any]:
    if (ks is None):
        return reverse(acc)
    elif al_truthy(xaire_nanreg_key_p(head(ks))):
        return xaire_map_entries_loop(tail(ks), m, reg, acc)
    elif al_equal(head(ks), head(ks)):
        return xaire_map_entries_loop(tail(ks), m, reg, cons(cons(head(ks), m.get(head(ks))), acc))
    else:
        box, reg1 = xaire_nanreg_take(reg, head(ks), None)
        return xaire_map_entries_loop(tail(ks), m, reg1, cons(cons(head(ks), box), acc))

# All program entries of a host map as (host-key . stored-value), in key order.
def xaire_map_entries(m: XaaeAnyMap) -> XaaePairList[Any, Any]:
    return xaire_map_entries_loop(map_keys(m), m, xaire_map_nanreg(m), None)

# Original key objects of a host map in its (canonical, native-matching) key order.
def xaire_map_orig_keys(m: XaaeAnyMap) -> XaaeAnyList:
    return xaire_entries_orig_keys(xaire_map_entries(m), None)

# Original key objects of host-map entries.
def xaire_entries_orig_keys(es: XaaePairList[Any, Any], acc: XaaeAnyList) -> XaaeAnyList:
    if (es is None):
        return reverse(acc)
    else:
        return xaire_entries_orig_keys(tail(es), cons(xaire_mkv_key(head(head(es)), tail(head(es))), acc))

# True when any stored value of the map is a canonical-key entry box.
def xaire_map_has_mkv_p(ks: XaaeAnyList, m: XaaeAnyMap) -> bool:
    if (ks is None):
        return None
    elif al_truthy(xaire_mkv_p(m.get(head(ks)))):
        return True
    else:
        return xaire_map_has_mkv_p(tail(ks), m)

# Rebuild a host map with canonical-key entry boxes replaced by their values and no registry (for printing, equality
# and reification, where the canonical key prints and compares exactly like the original object).
def xaire_map_plain(m: XaaeAnyMap) -> XaaeAnyMap:
    if ((not (xaire_nanreg_key() in m)) and (not al_truthy(xaire_map_has_mkv_p(map_keys(m), m)))):
        return m
    else:
        return xaire_plain_from_entries(xaire_map_entries(m), {})

# Host map of (host-key -> program-value) from entries (a NaN key is re-added as its own entry, as natively).
def xaire_plain_from_entries(es: XaaePairList[Any, Any], acc: XaaeAnyMap) -> XaaeAnyMap:
    if (es is None):
        return acc
    else:
        return xaire_plain_from_entries(tail(es), map_put(acc, head(head(es)), xaire_mkv_val(tail(head(es)))))

# (canonical-key . program-value) pairs of a host map in key order, unboxing canonical-key entries.
def xaire_map_plain_pairs(m: XaaeAnyMap) -> XaaePairList[Any, Any]:
    return xaire_entries_plain_pairs(xaire_map_entries(m), None)

# (host-key . program-value) pairs of host-map entries.
def xaire_entries_plain_pairs(es: XaaePairList[Any, Any], acc: XaaePairList[Any, Any]) -> XaaePairList[Any, Any]:
    if (es is None):
        return reverse(acc)
    else:
        return xaire_entries_plain_pairs(tail(es), cons(cons(head(head(es)), xaire_mkv_val(tail(head(es)))), acc))

# Reifies a list of return values from virtual memory before finalizing interpreter output.
def xaire_reify_mem_list(vals: XaaeAnyList, mem: XaaeMemMap, dgen: XaaeGenSet, acc: XaaeAnyList) -> XaaeAnyList:
    if (vals is None):
        return reverse(acc)
    else:
        return xaire_reify_mem_list(tail(vals), mem, dgen, cons(xaire_reify_mem_val(head(vals), mem), acc))

# Compares raw f64 or i64 payload words of two raw-struct heap objects word-by-word.
def xaire_href_raw_payload_eq(a1: Any, a2: Any, off: int, totb: int, is_f64: bool, mem: XaaeMemMap) -> bool:
    if (off >= totb):
        return True
    elif al_truthy(is_f64):
        f1 = xaire_unwrap_f64(xaire_mem_load(mem, (a1 + off), "f64"))
        f2 = xaire_unwrap_f64(xaire_mem_load(mem, (a2 + off), "f64"))
        if (f64p(f1) and f64p(f2) and al_num_eq(f1, f2)):
            return xaire_href_raw_payload_eq(a1, a2, (off + 8), totb, is_f64, mem)
        else:
            return None
    else:
        i1 = xaire_unwrap_int(xaire_mem_load(mem, (a1 + off), "i64"))
        i2 = xaire_unwrap_int(xaire_mem_load(mem, (a2 + off), "i64"))
        if (numberp(i1) and numberp(i2) and al_num_eq(i1, i2)):
            return xaire_href_raw_payload_eq(a1, a2, (off + 8), totb, is_f64, mem)
        else:
            return None

# Pushes element pairs of two heap-allocated vec hrefs onto the structural-equality worklist.
def xaire_href_vec_push_wl(a1: Any, a2: Any, i: int, n: int, wl: XaaePairList[Any, Any], mem: XaaeMemMap) -> XaaePairList[Any, Any]:
    if (i >= n):
        return wl
    else:
        e1 = xaire_mem_load(mem, (a1 + 16 + (i * 8)), "val")
        e2 = xaire_mem_load(mem, (a2 + 16 + (i * 8)), "val")
        return xaire_href_vec_push_wl(a1, a2, (i + 1), n, cons(cons(e1, e2), wl), mem)

# Compares raw-f64/raw-i64 heap struct payload fields against a host vector's boxed elements.
def xaire_href_raw_vs_vec_eq(a1: Any, v2: XaaeAnyVec, i: int, k: int, is_f64: bool, dead_gens: XaaeGenSet, mem: XaaeMemMap):
    if (i > k):
        return (True, True)
    else:
        ok2, el2 = xaire_deref_mem(al_vec_ref(v2, i), dead_gens, mem)
        if (ok2 is None):
            return (None, el2)
        elif al_truthy(is_f64):
            f1 = xaire_unwrap_f64(xaire_mem_load(mem, (a1 + 8 + (i * 8)), "f64"))
            f2 = xaire_unwrap_f64(el2)
            if (f64p(f1) and f64p(f2) and al_num_eq(f1, f2)):
                return xaire_href_raw_vs_vec_eq(a1, v2, (i + 1), k, is_f64, dead_gens, mem)
            else:
                return (True, None)
        else:
            i1 = xaire_unwrap_int(xaire_mem_load(mem, (a1 + 8 + (i * 8)), "i64"))
            i2 = xaire_unwrap_strict_int(el2)
            if (numberp(i1) and numberp(i2) and al_num_eq(i1, i2)):
                return xaire_href_raw_vs_vec_eq(a1, v2, (i + 1), k, is_f64, dead_gens, mem)
            else:
                return (True, None)

# Tail-recursive structural equality across host values and heap hrefs with cycle/step budget and forged-header caps.
# local
def xaire_deep_equal_wl_step(wl: XaaePairList[Any, Any], dead_gens: XaaeGenSet, mem: XaaeMemMap, budget: int):
    if (wl is None):
        return (True, True)
    elif (budget <= 0):
        return (None, [sym("trap"), "fuel", "equal step or cycle limit exceeded"])
    else:
        pr = head(wl)
        rem = tail(wl)
        b1 = al_wrap((budget - 1))
        ok1, dx = xaire_deref_mem(head(pr), dead_gens, mem)
        if (ok1 is None):
            return (None, dx)
        else:
            ok2, dy = xaire_deref_mem(tail(pr), dead_gens, mem)
            if (ok2 is None):
                return (None, dy)
            elif (al_truthy(xaire_tag_head_p(dx, sym("xaire-clo"))) and
                al_truthy(xaire_tag_head_p(dy, sym("xaire-clo")))):
                if al_eq(dx, dy):
                    return xaire_deep_equal_wl_step(rem, dead_gens, mem, b1)
                else:
                    return (True, None)
            elif (al_truthy(xaire_tag_head_p(dx, sym("xaire-clo"))) or
                al_truthy(xaire_tag_head_p(dy, sym("xaire-clo")))):
                return (True, None)
            elif (al_truthy(xaire_tag_head_p(dx, sym("xaire-fut"))) and
                al_truthy(xaire_tag_head_p(dy, sym("xaire-fut")))):
                if al_eq(dx, dy):
                    return xaire_deep_equal_wl_step(rem, dead_gens, mem, b1)
                else:
                    return (True, None)
            elif (al_truthy(xaire_tag_head_p(dx, sym("xaire-fut"))) or
                al_truthy(xaire_tag_head_p(dy, sym("xaire-fut")))):
                return (True, None)
            elif (al_truthy(xaire_tag_head_p(dx, sym("xaire-href"))) and
                al_truthy(xaire_tag_head_p(dy, sym("xaire-href")))):
                if (al_num_eq(nth(1, dx), nth(1, dy)) and
                    al_num_eq(nth(2, dx), nth(2, dy)) and
                    (not (al_num_eq(nth(2, dx), 5) and
                        (not (mem is None)) and
                        al_equal(xaire_href_hdr_kind(nth(1, dx), mem), 120)))):
                    return xaire_deep_equal_wl_step(rem, dead_gens, mem, b1)
                elif (al_num_eq(nth(2, dx), 5) and al_num_eq(nth(2, dy), 5) and (not (mem is None))):
                    a1 = nth(1, dx)
                    a2 = nth(1, dy)
                    hk1 = xaire_href_hdr_kind(a1, mem)
                    hk2 = xaire_href_hdr_kind(a2, mem)
                    tb1 = xaire_href_totb(a1, mem)
                    tb2 = xaire_href_totb(a2, mem)
                    if (numberp(hk1) and
                        numberp(hk2) and
                        al_num_eq(hk1, hk2) and
                        (al_num_eq(hk1, 120) or al_num_eq(hk1, 152)) and
                        al_num_eq(tb1, tb2) and
                        al_truthy(xaire_href_raw_totb_ok_p(tb1))):
                        if al_truthy(xaire_href_raw_payload_eq(a1, a2, 16, tb1, al_bool(al_num_eq(hk1, 120)), mem)):
                            t1 = xaire_mem_load(mem, (a1 + 8), "val")
                            t2 = xaire_mem_load(mem, (a2 + 8), "val")
                            return xaire_deep_equal_wl_step(cons(cons(t1, t2), rem), dead_gens, mem, b1)
                        else:
                            return (True, None)
                    elif (numberp(hk1) and numberp(hk2) and al_num_eq(hk1, 104) and al_num_eq(hk2, 104)):
                        n1 = xaire_unwrap_int(xaire_mem_load(mem, (a1 + 8), "i64"))
                        n2 = xaire_unwrap_int(xaire_mem_load(mem, (a2 + 8), "i64"))
                        if (al_truthy(xaire_href_vec_len_ok_p(a1, n1, mem)) and
                            al_truthy(xaire_href_vec_len_ok_p(a2, n2, mem)) and
                            al_num_eq(n1, n2)):
                            return xaire_deep_equal_wl_step(xaire_href_vec_push_wl(a1, a2, 0, n1, rem, mem), dead_gens, mem, b1)
                        else:
                            return (True, None)
                    else:
                        return (True, None)
                else:
                    return (True, None)
            elif (((al_truthy(xaire_tag_head_p(dx, sym("xaire-href"))) and al_num_eq(nth(2, dx), 5) and vecp(dy)) or
                    (al_truthy(xaire_tag_head_p(dy, sym("xaire-href"))) and al_num_eq(nth(2, dy), 5) and vecp(dx))) and
                (not (mem is None))):
                hv = (dx if al_truthy(xaire_tag_head_p(dx, sym("xaire-href"))) else dy)
                vv = (dy if al_truthy(xaire_tag_head_p(dx, sym("xaire-href"))) else dx)
                a1 = nth(1, hv)
                hk = xaire_href_hdr_kind(a1, mem)
                tb = xaire_href_totb(a1, mem)
                if (numberp(hk) and
                    (al_num_eq(hk, 120) or al_num_eq(hk, 152)) and
                    al_truthy(xaire_href_raw_totb_ok_p(tb)) and
                    al_num_eq(al_len(vv), al_div((tb - 8), 8))):
                    k = al_div((tb - 16), 8)
                    okc, eqp = xaire_href_raw_vs_vec_eq(a1, vv, 1, k, al_bool(al_num_eq(hk, 120)), dead_gens, mem)
                    if (okc is None):
                        return (None, eqp)
                    elif (eqp is None):
                        return (True, None)
                    else:
                        t1 = xaire_mem_load(mem, (a1 + 8), "val")
                        return xaire_deep_equal_wl_step(cons(cons(t1, vv[0]), rem), dead_gens, mem, b1)
                else:
                    return (True, None)
            elif (al_truthy(xaire_tag_head_p(dx, sym("xaire-struct"))) and
                al_truthy(xaire_tag_head_p(dy, sym("xaire-struct")))):
                fx = nth(2, dx)
                fy = nth(2, dy)
                if (al_equal(nth(1, dx), nth(1, dy)) and al_num_eq(xaire_list_len(fx), xaire_list_len(fy))):
                    return xaire_deep_equal_wl_step(xaire_push_zip_wl(fx, fy, rem), dead_gens, mem, b1)
                else:
                    return (True, None)
            elif (pairp(dx) and
                (not al_truthy(xaire_raw_p(dx))) and
                (not al_truthy(xaire_special_val_p(dx))) and
                pairp(dy) and
                (not al_truthy(xaire_raw_p(dy))) and
                (not al_truthy(xaire_special_val_p(dy)))):
                return xaire_deep_equal_wl_step(cons(cons(head(dx), head(dy)), cons(cons(tail(dx), tail(dy)), rem)), dead_gens, mem, b1)
            elif (vecp(dx) and vecp(dy)):
                if al_num_eq(al_len(dx), al_len(dy)):
                    return xaire_deep_equal_wl_step(xaire_push_zip_wl(xaire_vec_to_list(dx), xaire_vec_to_list(dy), rem), dead_gens, mem, b1)
                else:
                    return (True, None)
            elif (mapp(dx) and mapp(dy)):
                if (not al_num_eq(xaire_map_count(dx), xaire_map_count(dy))):
                    return (True, None)
                else:
                    okm, nwl = xaire_push_map_cmp_wl(map_keys(xaire_map_plain(dx)), xaire_map_plain(dx), xaire_map_plain(dy), rem)
                    if (okm is None):
                        return (True, None)
                    else:
                        return xaire_deep_equal_wl_step(nwl, dead_gens, mem, b1)
            elif al_equal(dx, dy):
                return xaire_deep_equal_wl_step(rem, dead_gens, mem, b1)
            else:
                return (True, None)

# Tail-recursive structural equality across host values and heap hrefs, checking dead arenas and comparing closures by eq.
def xaire_deep_equal_wl(wl: XaaePairList[Any, Any], dead_gens: XaaeGenSet, mem: XaaeMemMap):
    return xaire_deep_equal_wl_step(wl, dead_gens, mem, 262144)

# Computes proper-list length while dereferencing each cons link against dead-arena generations.
def xaire_list_len_deref(xs: Any, dead_gens: XaaeGenSet, n: int):
    ok, dv = xaire_deref(xs, dead_gens)
    if (ok is None):
        return (None, dv)
    elif (dv is None):
        return (True, n)
    elif (pairp(dv) and (not al_truthy(xaire_raw_p(dv))) and (not al_truthy(xaire_special_val_p(dv)))):
        return xaire_list_len_deref(tail(dv), dead_gens, al_wrap((n + 1)))
    else:
        return (True, None)

# Cycle-guarded helper computing runtime list length across host pairs and tag-1 heap pair hrefs.
# local
def xaire_rt_list_length_vis(xs: Any, dead_gens: XaaeGenSet, mem: XaaeMemMap, n: int, vis: XaaeGenSet):
    ok, dv = xaire_deref(xs, dead_gens)
    if (ok is None):
        return (None, dv)
    elif (al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) and al_num_eq(nth(2, dv), 1)):
        addr = nth(1, dv)
        if (addr in vis):
            return (None, [sym("trap"), "fuel", "cyclic heap list in length"])
        else:
            return xaire_rt_list_length_vis(xaire_mem_load(mem, (addr + 16), "val"), dead_gens, mem, al_wrap((n + 1)), map_put(vis, addr, True))
    elif (pairp(dv) and (not al_truthy(xaire_raw_p(dv))) and (not al_truthy(xaire_special_val_p(dv)))):
        return xaire_rt_list_length_vis(tail(dv), dead_gens, mem, al_wrap((n + 1)), vis)
    else:
        return (True, [n])

# Computes runtime list length across both host cons lists and tag-1 heap pair hrefs for rt_b_length.
def xaire_rt_list_length(xs: Any, dead_gens: XaaeGenSet, mem: XaaeMemMap, n: int):
    return xaire_rt_list_length_vis(xs, dead_gens, mem, n, {})

# Cycle-guarded helper reversing a list (host pairs or tag-1 hrefs) onto a tail while checking arena liveness.
# local
def xaire_rev_append_deref_vis(xs: Any, tail_2: XaaeAnyList, dead_gens: XaaeGenSet, mem: XaaeMemMap, vis: XaaeGenSet):
    ok0, dv0 = xaire_deref(xs, dead_gens)
    if (ok0 is None):
        return (None, dv0)
    elif (al_truthy(xaire_tag_head_p(dv0, sym("xaire-href"))) and
        al_num_eq(nth(2, dv0), 1) and
        (not (mem is None))):
        addr = nth(1, dv0)
        if (addr in vis):
            return (None, [sym("trap"), "fuel", "cyclic heap list in h.rev.reuse"])
        else:
            return xaire_rev_append_deref_vis(xaire_mem_load(mem, (addr + 16), "val"), cons(xaire_mem_load(mem, (addr + 8), "val"), tail_2), dead_gens, mem, map_put(vis, addr, True))
    elif (dv0 is None):
        return (True, tail_2)
    elif (pairp(dv0) and (not al_truthy(xaire_raw_p(dv0))) and (not al_truthy(xaire_special_val_p(dv0)))):
        return xaire_rev_append_deref_vis(tail(dv0), cons(head(dv0), tail_2), dead_gens, mem, vis)
    else:
        return (None, [sym("trap"), "type", "h.rev.reuse expects proper list"])

# Reverses a list (host pairs or tag-1 hrefs) onto a tail while checking arena liveness; traps on improper lists.
def xaire_rev_append_deref(xs: Any, tail_2: XaaeAnyList, dead_gens: XaaeGenSet, mem: XaaeMemMap):
    return xaire_rev_append_deref_vis(xs, tail_2, dead_gens, mem, {})

# Marks every 8-byte aligned word of a heap allocation with its owning arena generation for UAF checks.
def xaire_record_alloc_gen(agen: XaaeIntMap, base: Any, off: int, limit: int, gen: int) -> XaaeIntMap:
    if (off >= limit):
        return agen
    else:
        return xaire_record_alloc_gen(map_put(agen, (base + off), gen), base, (off + 8), limit, gen)

# Tail-recursive explicit-stack evacuator for h.arena.exit and h.catch-ret.
# evst = (list mem hp agen asize)
def xaire_evac_href_step(src_addr: Any, dst_base: Any, off: int, limit: int, tag: int, stk: XaaeAnyList, dead_gens: XaaeGenSet, outer_gen: int, evst: XaaeAnyList):
    if (off >= limit):
        return xaire_evac_finish(xaire_mk_href(dst_base, tag), stk, dead_gens, outer_gen, evst)
    else:
        mem = nth(0, evst)
        sw = mem.get((src_addr + off))
        if al_truthy(xaire_tag_head_p(sw, sym("wval"))):
            return xaire_evac_push(nth(1, sw), cons([sym("ev-href-slot"), src_addr, dst_base, off, limit, tag], stk), dead_gens, outer_gen, evst)
        elif (sw is None):
            return xaire_evac_href_step(src_addr, dst_base, (off + 8), limit, tag, stk, dead_gens, outer_gen, evst)
        else:
            nm = map_put(mem, (dst_base + off), sw)
            return xaire_evac_href_step(src_addr, dst_base, (off + 8), limit, tag, stk, dead_gens, outer_gen, [nm, nth(1, evst), nth(2, evst), nth(3, evst)])

# Unwinds explicit evacuation continuation frames, rebuilding copied values in the surviving outer generation.
def xaire_evac_finish(val: Any, stk: XaaeAnyList, dead_gens: XaaeGenSet, outer_gen: int, evst: XaaeAnyList):
    if (stk is None):
        return (True, cons(val, evst))
    else:
        fr = head(stk)
        rem = tail(stk)
        tag = nth(0, fr)
        if al_eq(tag, sym("ev-aobj")):
            og = nth(1, fr)
            return xaire_evac_finish((val if al_num_eq(og, 0) else xaire_mk_aobj(og, val)), rem, dead_gens, outer_gen, evst)
        elif al_eq(tag, sym("ev-href-slot")):
            src_addr = nth(1, fr)
            dst_base = nth(2, fr)
            off = nth(3, fr)
            limit = nth(4, fr)
            htag = nth(5, fr)
            nm = map_put(nth(0, evst), (dst_base + off), [sym("wval"), val])
            nev = [nm, nth(1, evst), nth(2, evst), nth(3, evst)]
            return xaire_evac_href_step(src_addr, dst_base, (off + 8), limit, htag, rem, dead_gens, outer_gen, nev)
        elif al_eq(tag, sym("ev-cons-l")):
            return xaire_evac_push(nth(2, fr), cons([sym("ev-cons-r"), nth(1, fr), val], rem), dead_gens, outer_gen, evst)
        elif al_eq(tag, sym("ev-cons-r")):
            p = cons(nth(2, fr), val)
            return xaire_evac_finish(p, rem, dead_gens, outer_gen, evst)
        elif al_eq(tag, sym("ev-vec")):
            done = cons(val, nth(2, fr))
            todo = nth(3, fr)
            if (todo is None):
                return xaire_evac_finish(xaire_list_to_vec(reverse(done)), rem, dead_gens, outer_gen, evst)
            else:
                return xaire_evac_push(head(todo), cons([sym("ev-vec"), nth(1, fr), done, tail(todo)], rem), dead_gens, outer_gen, evst)
        elif al_eq(tag, sym("ev-struct")):
            done = cons(val, nth(3, fr))
            todo = nth(4, fr)
            if (todo is None):
                return xaire_evac_finish(xaire_mk_struct(nth(2, fr), reverse(done)), rem, dead_gens, outer_gen, evst)
            else:
                return xaire_evac_push(head(todo), cons([sym("ev-struct"), nth(1, fr), nth(2, fr), done, tail(todo)], rem), dead_gens, outer_gen, evst)
        elif al_eq(tag, sym("ev-clo")):
            done = cons(val, nth(3, fr))
            todo = nth(4, fr)
            if (todo is None):
                nclo = (
                    [sym("xaire-clo"), nth(2, fr), reverse(done), sym("builtin")]
                    if al_truthy(nth(1, fr))
                    else xaire_mk_clo(nth(2, fr), reverse(done))
                )
                return xaire_evac_finish(nclo, rem, dead_gens, outer_gen, evst)
            else:
                return xaire_evac_push(head(todo), cons([sym("ev-clo"), nth(1, fr), nth(2, fr), done, tail(todo)], rem), dead_gens, outer_gen, evst)
        elif al_eq(tag, sym("ev-fut")):
            return xaire_evac_finish(xaire_mk_fut(val), rem, dead_gens, outer_gen, evst)
        elif al_eq(tag, sym("ev-map-k")):
            cur_pair = nth(1, fr)
            return xaire_evac_push(tail(cur_pair), cons([sym("ev-map-v"), val, nth(2, fr), nth(3, fr)], rem), dead_gens, outer_gen, evst)
        elif al_eq(tag, sym("ev-map-v")):
            done = cons(cons(nth(1, fr), val), nth(3, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xaire_evac_finish(map_from_pairs(reverse(done)), rem, dead_gens, outer_gen, evst)
            else:
                return xaire_evac_push(head(head(todo)), cons([sym("ev-map-k"), head(todo), tail(todo), done], rem), dead_gens, outer_gen, evst)
        else:
            return xaire_evac_finish(val, rem, dead_gens, outer_gen, evst)

# Extracts a map's entries into an explicit (key . val) list for tail-recursive evacuation and formatting.
def xaire_evac_map_pairs[Kt, Vt](ks: list[Kt], m: dict[Kt, Vt], acc: XaaePairList[Kt, Vt]) -> XaaePairList[Kt, Vt]:
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        return xaire_evac_map_pairs(tail(ks), m, cons(cons(k, m.get(k)), acc))

# Inspects a value during arena evacuation, deep-copying younger-generation aobj/href allocations into outer-gen.
def xaire_evac_push(v: Any, stk: XaaeAnyList, dead_gens: XaaeGenSet, outer_gen: int, evst: XaaeAnyList):
    if al_truthy(xaire_tag_head_p(v, sym("xaire-aobj"))):
        gen = nth(1, v)
        pl = nth(2, v)
        if (gen in dead_gens):
            return (None, [sym("trap"), "arena-use-after-free", ("evacuate dead arena generation " + str(gen))])
        elif (gen > outer_gen):
            return xaire_evac_push(pl, cons([sym("ev-aobj"), outer_gen], stk), dead_gens, outer_gen, evst)
        else:
            return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
    elif al_truthy(xaire_raw_p(v)):
        return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-href"))):
        addr = nth(1, v)
        htag = nth(2, v)
        agen = nth(2, evst)
        g = agen.get(addr)
        if (numberp(g) and (g in dead_gens)):
            return (None, [sym("trap"), "arena-use-after-free", ("evacuate dead arena href 0x" + xaire_to_hex(addr))])
        elif (numberp(g) and (g > outer_gen)):
            asize = nth(3, evst)
            asz = al_map_get_or(asize, addr, 8)
            hp = nth(1, evst)
            nhp = (hp + asz)
            agen1 = (xaire_record_alloc_gen(agen, hp, 0, asz, outer_gen) if (outer_gen > 0) else agen)
            __th_1 = asz
            __th_2 = map_put(asize, hp, __th_1)
            __th_3 = [nth(0, evst), nhp, agen1, __th_2]
            return xaire_evac_href_step(addr, hp, 0, asz, htag, stk, dead_gens, outer_gen, __th_3)
        else:
            return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-clo"))):
        caps = nth(2, v)
        is_bclo = (pairp(tail(tail(tail(v)))) and al_eq(nth(3, v), sym("builtin")))
        if (caps is None):
            return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
        else:
            return xaire_evac_push(head(caps), cons([sym("ev-clo"), is_bclo, nth(1, v), None, tail(caps)], stk), dead_gens, outer_gen, evst)
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-fut"))):
        return xaire_evac_push(nth(1, v), cons([sym("ev-fut")], stk), dead_gens, outer_gen, evst)
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-struct"))):
        fs = nth(2, v)
        if (fs is None):
            return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
        else:
            return xaire_evac_push(head(fs), cons([sym("ev-struct"), 0, nth(1, v), None, tail(fs)], stk), dead_gens, outer_gen, evst)
    elif pairp(v):
        return xaire_evac_push(head(v), cons([sym("ev-cons-l"), 0, tail(v)], stk), dead_gens, outer_gen, evst)
    elif vecp(v):
        xs = xaire_vec_to_list(v)
        if (xs is None):
            return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
        else:
            return xaire_evac_push(head(xs), cons([sym("ev-vec"), 0, None, tail(xs)], stk), dead_gens, outer_gen, evst)
    elif mapp(v):
        ks = map_keys(v)
        if (ks is None):
            return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
        else:
            kvs = xaire_evac_map_pairs(ks, v, None)
            return xaire_evac_push(head(head(kvs)), cons([sym("ev-map-k"), head(kvs), tail(kvs), None], stk), dead_gens, outer_gen, evst)
    else:
        return xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)

# Evacuates a list of escaping values (from h.arena.exit or h.catch-ret) out of dying arena generations.
def xaire_evacuate_list(vals: XaaeAnyList, dead_gens: XaaeGenSet, outer_gen: int, evst: XaaeAnyList, acc: XaaeAnyList):
    if (vals is None):
        return (True, cons(reverse(acc), evst))
    else:
        ok, res = xaire_evac_push(head(vals), None, dead_gens, outer_gen, evst)
        if (ok is None):
            return (None, res)
        else:
            return xaire_evacuate_list(tail(vals), dead_gens, outer_gen, tail(res), cons(head(res), acc))

# Canonical formatter (tail-recursive explicit stack)
# Formats a host f64 using canonical lowercase nan, inf, and -inf spellings for non-finite values.
def xaire_fmt_f64(x: float) -> str:
    if al_truthy(xaire_f64_nan_p(x)):
        return "nan"
    elif al_num_eq(x, xaire_f64_inf()):
        return "inf"
    elif al_num_eq(x, xaire_f64_ninf()):
        return "-inf"
    else:
        return f64_to_str(x)

# Joins a list of strings with a separator string using tail-recursive accumulation.
def xaire_fmt_list_join(xs: XaaeStrList, sep: str, acc: XaaeStrList) -> str:
    if (xs is None):
        return bytes_concat(reverse(acc))
    else:
        nxt = tail(xs)
        if (nxt is None):
            return bytes_concat(reverse(cons(head(xs), acc)))
        else:
            return xaire_fmt_list_join(nxt, sep, cons(sep, cons(head(xs), acc)))

# Schedules reversed map key:value entries onto the explicit formatter stack.
def xaire_push_map_fmt_rev(rkvs: XaaePairList[Any, Any], stk: XaaeFmtStk) -> XaaeFmtStk:
    if (rkvs is None):
        return stk
    else:
        kv = head(rkvs)
        nxt = tail(rkvs)
        s1 = cons(cons(1, head(kv)), cons(cons(0, ":"), cons(cons(1, tail(kv)), stk)))
        if (nxt is None):
            return s1
        else:
            return xaire_push_map_fmt_rev(nxt, cons(cons(0, " "), s1))

# Decodes raw f64/f32 bit lanes of a SIMD vector into printable floats before formatting.
def xaire_fmt_vec_elems(ety: str, elems: XaaeAnyList, acc: XaaeAnyList) -> XaaeAnyList:
    if (elems is None):
        return reverse(acc)
    else:
        el = head(elems)
        return xaire_fmt_vec_elems(ety, tail(elems), cons(
            (xaire_bits_to_f64(el) if al_equal(ety, "f64") else (xaire_bits32_to_f64(el) if al_equal(ety, "f32") else el)),
            acc
        ))

# Tail-recursive explicit-stack value printer handling raw AIR values, hrefs, closures, structs, lists, vecs, and maps.
def xaire_fmt_loop(stk: XaaeFmtStk, out: XaaeStrList) -> str:
    if (stk is None):
        return bytes_concat(reverse(out))
    else:
        top = head(stk)
        rem = tail(stk)
        tag = head(top)
        item = tail(top)
        if al_num_eq(tag, 0):
            return xaire_fmt_loop(rem, cons(item, out))
        elif al_truthy(xaire_tag_head_p(item, sym("xaire-aobj"))):
            return xaire_fmt_loop(cons(cons(1, nth(2, item)), rem), out)
        elif al_truthy(xaire_tag_head_p(item, sym("xaire-i64"))):
            return xaire_fmt_loop(rem, cons(str(nth(1, item)), out))
        elif al_truthy(xaire_tag_head_p(item, sym("xaire-f64"))):
            return xaire_fmt_loop(rem, cons(xaire_fmt_f64(nth(1, item)), out))
        elif al_truthy(xaire_tag_head_p(item, sym("xaire-b1"))):
            return xaire_fmt_loop(rem, cons(("t" if al_truthy(nth(1, item)) else "nil"), out))
        elif al_truthy(xaire_tag_head_p(item, sym("xaire-ptr"))):
            return xaire_fmt_loop(rem, cons(("#<ptr 0x" + (xaire_to_hex(nth(1, item)) + ">")), out))
        elif al_truthy(xaire_tag_head_p(item, sym("xaire-href"))):
            return xaire_fmt_loop(rem, cons(("#<href 0x" + (xaire_to_hex((nth(1, item) + nth(2, item))) + ">")), out))
        elif al_truthy(xaire_tag_head_p(item, sym("xaire-clo"))):
            return xaire_fmt_loop(rem, cons(("#<closure " + (nth(1, item) + ">")), out))
        elif al_truthy(xaire_tag_head_p(item, sym("xaire-fut"))):
            return xaire_fmt_loop(rem, cons("#<future>", out))
        elif al_truthy(xaire_tag_head_p(item, sym("xaire-hamt-fallback"))):
            return xaire_fmt_loop(rem, cons("#<hamt-fallback>", out))
        elif al_truthy(xaire_tag_head_p(item, sym("xaire-struct"))):
            fs = nth(2, item)
            return xaire_fmt_loop(xaire_push_sep_items(fs, cons(cons(0, ">"), rem)), cons(("#<struct " + (nth(1, item) + " ")), out))
        elif al_truthy(xaire_tag_head_p(item, sym("xaire-vec"))):
            es = xaire_fmt_vec_elems(nth(1, item), nth(2, item), None)
            return xaire_fmt_loop(xaire_push_sep_items(es, cons(cons(0, ")"), rem)), cons("#(", out))
        elif pairp(item):
            col = xaire_collect_pair(item, None)
            if ((tail(col) is None) and al_truthy(xaire_quote_form_rev_p(head(col)))):
                return xaire_fmt_loop(cons(cons(1, head(head(col))), rem), cons("'", out))
            else:
                return xaire_fmt_loop(xaire_push_sep_items(reverse(head(col)), (
                    cons(cons(0, ")"), rem)
                    if (tail(col) is None)
                    else cons(cons(0, " . "), cons(cons(1, tail(col)), cons(cons(0, ")"), rem)))
                )), cons("(", out))
        elif vecp(item):
            es = xaire_vec_to_list(item)
            return xaire_fmt_loop(xaire_push_sep_items(es, cons(cons(0, ")"), rem)), cons("#(", out))
        elif mapp(item):
            ks = map_keys(item)
            if (ks is None):
                return xaire_fmt_loop(rem, cons("#{}", out))
            else:
                kvs = xaire_map_plain_pairs(item)
                return xaire_fmt_loop(xaire_push_map_fmt_rev(reverse(kvs), cons(cons(0, "}"), rem)), cons("#{", out))
        elif f64p(item):
            return xaire_fmt_loop(rem, cons(xaire_fmt_f64(item), out))
        else:
            return xaire_fmt_loop(rem, cons(format_sexp(item), out))

# True when reversed proper-list elements spell `(quote x)`, which the native printer abbreviates as `'x`.
def xaire_quote_form_rev_p(ritems: XaaeAnyList) -> bool:
    return (
        pairp(ritems) and
        (
            pairp(tail(ritems)) and
            (al_bool((tail(tail(ritems)) is None)) and al_eq(head(tail(ritems)), sym("quote")))
        )
    )

# Walks a cons spine (unwrapping arena objects) to separate list elements from any non-nil dotted tail.
def xaire_collect_pair(p: Any, acc: XaaeAnyList) -> tuple[XaaeAnyList, Any]:
    if al_truthy(xaire_tag_head_p(p, sym("xaire-aobj"))):
        return xaire_collect_pair(nth(2, p), acc)
    elif (pairp(p) and (not al_truthy(xaire_raw_p(p))) and (not al_truthy(xaire_special_val_p(p)))):
        return xaire_collect_pair(tail(p), cons(head(p), acc))
    else:
        return cons(acc, p)

# Pushes reversed items separated by space tokens onto the explicit formatter stack.
def xaire_push_sep_items_rev(ritems: XaaeAnyList, stk: XaaeFmtStk) -> XaaeFmtStk:
    if (ritems is None):
        return stk
    else:
        it = head(ritems)
        nxt = tail(ritems)
        s1 = cons(cons(1, it), stk)
        if (nxt is None):
            return s1
        else:
            return xaire_push_sep_items_rev(nxt, cons(cons(0, " "), s1))

# Schedules a sequence of values onto the formatter stack in forward order with space separators.
def xaire_push_sep_items(items: XaaeAnyList, stk: XaaeFmtStk) -> XaaeFmtStk:
    return xaire_push_sep_items_rev(reverse(items), stk)

# Formats any interpreter runtime value into its canonical printable string representation.
def xaire_format_val(v: Any) -> str:
    return xaire_fmt_loop([cons(1, v)], None)

# Kind info: (list kind-num tag)
def xaire_kind_info(name: str) -> XaaeIntList:
    if al_equal(name, "pair"):
        return [8, 1]
    elif al_equal(name, "string"):
        return [16, 2]
    elif al_equal(name, "symbol"):
        return [24, 3]
    elif al_equal(name, "closure"):
        return [32, 4]
    elif al_equal(name, "cell"):
        return [40, 5]
    elif al_equal(name, "bigint"):
        return [48, 6]
    elif al_equal(name, "f64-vec"):
        return [56, 5]
    elif al_equal(name, "ext-bytes"):
        return [64, 5]
    elif al_equal(name, "pid"):
        return [72, 5]
    elif al_equal(name, "f32-vec"):
        return [88, 5]
    elif al_equal(name, "vec"):
        return [104, 5]
    elif al_equal(name, "raw-f64-struct"):
        return [120, 5]
    elif al_equal(name, "i64-vec"):
        return [136, 5]
    elif al_equal(name, "raw-i64-struct"):
        return [152, 5]
    elif al_equal(name, "map"):
        return [168, 5]
    elif al_equal(name, "future"):
        return [176, 5]
    elif al_equal(name, "i32-vec"):
        return [184, 5]
    elif al_equal(name, "slice"):
        return [200, 5]
    elif al_equal(name, "strbuf"):
        return [208, 5]
    elif al_equal(name, "f64"):
        return [216, 5]
    elif al_equal(name, "hnode"):
        return [232, 5]
    elif al_equal(name, "u8-vec"):
        return [248, 5]
    else:
        return None

# Maps a Thread Context (TC) slot name to its byte offset and GC-root boolean flag per the Alien runtime ABI.
def xaire_tc_slot_info(name: str) -> XaaeAnyList:
    if al_equal(name, "base"):
        return [0, None]
    elif al_equal(name, "thread-kind"):
        return [8, None]
    elif al_equal(name, "nursery-start"):
        return [16, None]
    elif al_equal(name, "nursery-end"):
        return [24, None]
    elif al_equal(name, "nursery-size"):
        return [32, None]
    elif al_equal(name, "old-start"):
        return [40, None]
    elif al_equal(name, "old-end"):
        return [48, None]
    elif al_equal(name, "old-bump"):
        return [56, None]
    elif al_equal(name, "old-alt-start"):
        return [64, None]
    elif al_equal(name, "old-alt-end"):
        return [72, None]
    elif al_equal(name, "semi-size"):
        return [80, None]
    elif al_equal(name, "is-major"):
        return [96, None]
    elif al_equal(name, "weak-sym-head"):
        return [104, None]
    elif al_equal(name, "weak-sym-dirty"):
        return [112, None]
    elif al_equal(name, "remset-buf"):
        return [120, None]
    elif al_equal(name, "remset-count"):
        return [128, None]
    elif al_equal(name, "remset-cap"):
        return [136, None]
    elif al_equal(name, "gc-minor-cnt"):
        return [144, None]
    elif al_equal(name, "gc-major-cnt"):
        return [152, None]
    elif al_equal(name, "gc-bytes-alloc"):
        return [160, None]
    elif al_equal(name, "gc-bytes-live"):
        return [168, None]
    elif al_equal(name, "extra-argc"):
        return [200, None]
    elif al_equal(name, "catch-top"):
        return [208, None]
    elif al_equal(name, "mv-count"):
        return [216, None]
    elif al_equal(name, "mv-marker"):
        return [224, None]
    elif al_equal(name, "mv-roots"):
        return [232, True]
    elif al_equal(name, "non-main"):
        return [272, None]
    elif al_equal(name, "jit-roots"):
        return [280, True]
    elif al_equal(name, "sandbox"):
        return [320, None]
    elif al_equal(name, "jit-chain"):
        return [400, True]
    elif al_equal(name, "equal-depth"):
        return [440, None]
    elif al_equal(name, "fmt-depth"):
        return [448, None]
    elif al_equal(name, "caps-mask"):
        return [496, None]
    elif al_equal(name, "stack-limit"):
        return [504, None]
    elif al_equal(name, "extra-args"):
        return [512, True]
    elif al_equal(name, "catch-records"):
        return [8704, None]
    elif al_equal(name, "arena-stack"):
        return [63424, None]
    elif al_equal(name, "sb-stack-limit"):
        return [65472, None]
    elif al_equal(name, "root-stash"):
        return [65480, True]
    elif al_equal(name, "arena-base"):
        return [65488, None]
    elif al_equal(name, "arena-depth"):
        return [65496, None]
    elif al_equal(name, "arena-epoch"):
        return [70112, None]
    elif al_equal(name, "arena-epoch-gen"):
        return [70120, None]
    elif al_equal(name, "arena-epochs"):
        return [72192, None]
    elif al_equal(name, "errbuf"):
        return [65536, None]
    elif al_equal(name, "efw"):
        return [66560, None]
    elif al_equal(name, "ffi-saved-hp"):
        return [70016, None]
    elif al_equal(name, "ffi-saved-hl"):
        return [70024, None]
    elif al_equal(name, "ffi-host-gs"):
        return [70032, None]
    elif al_equal(name, "ffi-depth"):
        return [70040, None]
    elif al_equal(name, "ffi-last-err"):
        return [70048, None]
    elif al_equal(name, "ffi-saved-fp"):
        return [70056, None]
    elif al_equal(name, "ffi-cleanup-top"):
        return [70064, None]
    elif al_equal(name, "ffi-tramp-prev"):
        return [70072, None]
    else:
        return None

# Returns the qword array capacity of a named TC slot for bounds-checking indexed l.tc.load/l.tc.store.
def xaire_tc_slot_qwords(name: str) -> int:
    if al_equal(name, "mv-roots"):
        return 4
    elif al_equal(name, "extra-args"):
        return 1024
    elif al_equal(name, "jit-roots"):
        return 2
    elif al_equal(name, "sandbox"):
        return 10
    elif al_equal(name, "catch-records"):
        return 6836
    elif al_equal(name, "arena-stack"):
        return 256
    elif al_equal(name, "arena-epochs"):
        return 64
    elif al_equal(name, "errbuf"):
        return 128
    elif al_equal(name, "efw"):
        return 8
    elif (not (xaire_tc_slot_info(name) is None)):
        return 1
    else:
        return 0

# Computes the 3-bit Alien runtime tag (0..7, or -1 for raw values) of a dereferenced value for (tag N) fact checks.
def xaire_val_tag(v: Any, dead_gens: XaaeGenSet, mem: XaaeMemMap):
    ok, dv = xaire_deref(v, dead_gens)
    if (ok is None):
        return (None, dv)
    else:
        return (True, (-1 if al_truthy(xaire_raw_p(dv)) else (nth(2, dv) if al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) else (0 if al_truthy(xaire_fixnum_p(dv)) else (6 if numberp(dv) else (7 if (dv is None) else (2 if stringp(dv) else (3 if symbolp(dv) else (4 if al_truthy(xaire_tag_head_p(dv, sym("xaire-clo"))) else (5 if al_truthy(xaire_tag_head_p(dv, sym("xaire-fut"))) else (5 if al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))) else (5 if al_truthy(xaire_tag_head_p(dv, sym("xaire-hamt-fallback"))) else (1 if pairp(dv) else (5 if (vecp(dv) or
            mapp(dv) or
            f64p(dv) or
            isinstance(dv, list) or
            isinstance(dv, list) or
            isinstance(dv, list) or
            isinstance(dv, list) or
            isinstance(dv, list) or
            al_truthy(slicep(dv)) or
            al_truthy(strbufp(dv)) or
            al_truthy(pidp(dv)) or
            al_truthy(futurep(dv))) else -1))))))))))))))

# Reads the masked object-kind subtag (bits 3..7) from an AIR-L heap object's header word at its base address.
def xaire_href_hdr_kind(addr: Any, mem: XaaeMemMap):
    w = mem.get(addr)
    if (w is None):
        return None
    elif al_truthy(xaire_tag_head_p(w, sym("wraw"))):
        return ((nth(1, w) % 256) & 248)
    elif numberp(w):
        return ((w % 256) & 248)
    else:
        return None

# Recognizes special guard categories (fix, nil, number, list) alongside heap-header kinds.
def xaire_guard_kind_p(k: Any) -> bool:
    return (
        stringp(k) and
        (
            al_bool((not (xaire_kind_info(k) is None))) or
            (al_equal(k, "fix") or (al_equal(k, "nil") or (al_equal(k, "number") or al_equal(k, "list"))))
        )
    )

# Checks whether a dereferenced value or heap href matches an AIR kind name (fix, nil, number, list, pair, vec, etc.).
def xaire_val_is_kind_p(v: Any, kname: str, dead_gens: XaaeGenSet, mem: XaaeMemMap):
    ok, dv = xaire_deref(v, dead_gens)
    if (ok is None):
        return (None, dv)
    elif al_equal(kname, "fix"):
        return (True, xaire_fixnum_p(dv))
    elif al_equal(kname, "nil"):
        return (True, al_bool((dv is None)))
    elif al_equal(kname, "number"):
        return (True, ((
            lambda tg, hk:
                (
                    al_bool(al_num_eq(tg, 6)) or
                    (al_bool(al_num_eq(tg, 5)) and (numberp(hk) and al_bool(al_num_eq(hk, 216))))
                )
        )(nth(2, dv), xaire_href_hdr_kind(nth(1, dv), mem)) if al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) else (numberp(dv) or f64p(dv))))
    elif al_equal(kname, "list"):
        return (True, (al_bool(al_num_eq(nth(2, dv), 1)) if al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) else (
            al_bool((dv is None)) or
            (
                pairp(dv) and
                (
                    al_bool((not al_truthy(xaire_raw_p(dv)))) and
                    al_bool((not al_truthy(xaire_special_val_p(dv))))
                )
            )
        )))
    elif al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))):
        ki = xaire_kind_info(kname)
        addr = nth(1, dv)
        tg = nth(2, dv)
        hk = xaire_href_hdr_kind(addr, mem)
        return (True, (
            (
                al_bool(al_num_eq(tg, 5)) and
                (
                    numberp(hk) and
                    (al_bool(al_num_eq(hk, 104)) or (al_bool(al_num_eq(hk, 120)) or al_bool(al_num_eq(hk, 152))))
                )
            )
            if al_equal(kname, "vec")
            else (
                al_bool((not (ki is None))) and
                (al_bool(al_num_eq(tg, nth(1, ki))) and (numberp(hk) and al_bool(al_num_eq(hk, nth(0, ki)))))
            )
        ))
    else:
        return (True, (None if al_truthy(xaire_raw_p(dv)) else ((pairp(dv) and al_bool((not al_truthy(xaire_special_val_p(dv))))) if al_equal(kname, "pair") else (stringp(dv) if al_equal(kname, "string") else ((al_bool((not (dv is None))) and symbolp(dv)) if al_equal(kname, "symbol") else (xaire_tag_head_p(dv, sym("xaire-clo")) if al_equal(kname, "closure") else ((numberp(dv) and al_bool((not al_truthy(xaire_fixnum_p(dv))))) if al_equal(kname, "bigint") else (al_bool(isinstance(dv, list)) if al_equal(kname, "f64-vec") else (pidp(dv) if al_equal(kname, "pid") else (al_bool(isinstance(dv, list)) if al_equal(kname, "f32-vec") else ((
            True
            if vecp(dv)
            else (
                (
                    al_equal(nth(1, dv), "vec") or
                    (al_equal(nth(1, dv), "raw-f64-struct") or al_equal(nth(1, dv), "raw-i64-struct"))
                )
                if al_truthy(xaire_tag_head_p(dv, sym("xaire-struct")))
                else None
            )
        ) if al_equal(kname, "vec") else ((
            al_equal(nth(1, dv), "raw-f64-struct")
            if al_truthy(xaire_tag_head_p(dv, sym("xaire-struct")))
            else None
        ) if al_equal(kname, "raw-f64-struct") else (al_bool(isinstance(dv, list)) if al_equal(kname, "i64-vec") else ((
            al_equal(nth(1, dv), "raw-i64-struct")
            if al_truthy(xaire_tag_head_p(dv, sym("xaire-struct")))
            else None
        ) if al_equal(kname, "raw-i64-struct") else (mapp(dv) if al_equal(kname, "map") else (al_or(futurep(dv), lambda: xaire_tag_head_p(dv, sym("xaire-fut"))) if al_equal(kname, "future") else (al_bool(isinstance(dv, list)) if al_equal(kname, "i32-vec") else (slicep(dv) if al_equal(kname, "slice") else (strbufp(dv) if al_equal(kname, "strbuf") else (f64p(dv) if al_equal(kname, "f64") else (al_bool(isinstance(dv, list)) if al_equal(kname, "u8-vec") else ((al_equal(nth(1, dv), "cell") if al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))) else None) if al_equal(kname, "cell") else ((
            al_equal(nth(1, dv), "hnode")
            if al_truthy(xaire_tag_head_p(dv, sym("xaire-struct")))
            else None
        ) if al_equal(kname, "hnode") else ((
            al_equal(nth(1, dv), "ext-bytes")
            if al_truthy(xaire_tag_head_p(dv, sym("xaire-struct")))
            else None
        ) if al_equal(kname, "ext-bytes") else None))))))))))))))))))))))))

# Computes logical length of a collection, string, struct, href, or list for dynamic (len-of ...) fact verification.
def xaire_val_len(v: Any, dead_gens: XaaeGenSet, mem: XaaeMemMap):
    ok, dv = xaire_deref(v, dead_gens)
    if (ok is None):
        return (None, dv)
    elif vecp(dv):
        return (True, al_len(dv))
    elif stringp(dv):
        return (True, al_len(dv))
    elif mapp(dv):
        return (True, xaire_map_count(dv))
    elif isinstance(dv, list):
        return (True, al_len(dv))
    elif isinstance(dv, list):
        return (True, al_len(dv))
    elif isinstance(dv, list):
        return (True, al_len(dv))
    elif isinstance(dv, list):
        return (True, al_len(dv))
    elif isinstance(dv, list):
        return (True, al_len(dv))
    elif al_truthy(slicep(dv)):
        return (True, al_len(dv))
    elif al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))):
        return (True, xaire_list_len(nth(2, dv)))
    elif (al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) and (not (mem is None))):
        addr = nth(1, dv)
        htag = nth(2, dv)
        if al_num_eq(htag, 1):
            okl, rlen = xaire_rt_list_length(dv, dead_gens, mem, 0)
            if (okl is None):
                return (None, rlen)
            else:
                return (True, head(rlen))
        elif al_num_eq(htag, 5):
            hk = xaire_href_hdr_kind(addr, mem)
            if (al_equal(hk, 104) or
                al_equal(hk, 168) or
                al_equal(hk, 56) or
                al_equal(hk, 88) or
                al_equal(hk, 136) or
                al_equal(hk, 184) or
                al_equal(hk, 248)):
                return (True, xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64")))
            elif (al_equal(hk, 120) or al_equal(hk, 152)):
                return (True, al_div((xaire_href_totb(addr, mem) - 8), 8))
            elif al_equal(hk, 200):
                return (True, xaire_unwrap_int(xaire_mem_load(mem, (addr + 24), "i64")))
            else:
                return (True, None)
        else:
            return (True, None)
    elif (pairp(dv) and (not al_truthy(xaire_raw_p(dv))) and (not al_truthy(xaire_special_val_p(dv)))):
        return xaire_list_len_deref(dv, dead_gens, 0)
    elif (dv is None):
        return (True, 0)
    else:
        return (True, None)

# Marks an unbound SSA slot without confusing it with a bound AIR nil value.
def xaire_missing_operand():
    return None

# Looks up an SSA variable by name in the register-file vector via its slot-map at index 1.
def xaire_env_get_by_name(env: XaaeEnvMap, nm: str) -> Any:
    if vecp(env):
        sl = al_map_get_or(al_at(env, 1), nm, -1)
        if (sl >= 2):
            return al_at(env, sl)
        else:
            return xaire_missing_operand
    else:
        return al_map_get_or(env, nm, xaire_missing_operand)

# Dynamically verifies a single AIR §4.2 fact (fix, nonzero, kind, tag, range, len-of, len-lin, shape) under --check-facts.
def xaire_check_fact(v: Any, fact: Any, env: XaaeEnvMap, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: str):
    ok0, dv = xaire_deref(v, dead_gens)
    if (ok0 is None):
        return (None, dv)
    elif stringp(fact):
        if al_equal(fact, "fix"):
            if al_truthy(xaire_fixnum_p(dv)):
                return (True, None)
            else:
                return (None, [sym("fact-fail"), (ctx + ": expected fix, got " + xaire_format_val(v))])
        elif al_equal(fact, "nonzero"):
            nv = xaire_unwrap_strict_int(dv)
            fv = xaire_unwrap_f64(dv)
            if numberp(nv):
                if (not al_num_eq(nv, 0)):
                    return (True, None)
                else:
                    return (None, [sym("fact-fail"), (ctx + ": expected nonzero, got 0")])
            elif f64p(fv):
                if (not al_num_eq(fv, f64(0))):
                    return (True, None)
                else:
                    return (None, [sym("fact-fail"), (ctx + ": expected nonzero f64, got 0.0")])
            else:
                return (None, [sym("fact-fail"), (ctx + ": nonzero on non-numeric " + xaire_format_val(v))])
        else:
            return (True, None)
    elif pairp(fact):
        hd = head(fact)
        if al_equal(hd, "kind"):
            k = nth(1, fact)
            ok, res = xaire_val_is_kind_p(dv, k, dead_gens, mem)
            if (ok is None):
                return (None, res)
            elif al_truthy(res):
                return (True, None)
            else:
                return (None, [sym("fact-fail"), (ctx + ": expected (kind " + (k + ("), got " + xaire_format_val(v))))])
        elif al_equal(hd, "tag"):
            tg = nth(1, fact)
            ok, actual = xaire_val_tag(dv, dead_gens, mem)
            if (ok is None):
                return (None, actual)
            elif al_num_eq(actual, tg):
                return (True, None)
            else:
                return (None, [sym("fact-fail"), (ctx + ": expected (tag " + (str(tg) + ("), got tag " + str(actual))))])
        elif al_equal(hd, "range"):
            lo = nth(1, fact)
            hi = nth(2, fact)
            nv = xaire_unwrap_strict_int(dv)
            if (numberp(nv) and (nv >= lo) and (nv <= hi)):
                return (True, None)
            else:
                return (None, [
                    sym("fact-fail"),
                    (ctx + ": expected (range " + (str(lo) + (" " + (str(hi) + ("), got " + xaire_format_val(v))))))
                ])
        elif al_equal(hd, "len-of"):
            tname = nth(1, fact)
            nv = xaire_unwrap_strict_int(dv)
            tv = xaire_env_get_by_name(env, tname)
            if al_eq(tv, xaire_missing_operand):
                return (None, [sym("fact-fail"), (ctx + ": len-of target not in scope: " + tname)])
            else:
                ok, tlen = xaire_val_len(tv, dead_gens, mem)
                if (ok is None):
                    return (None, tlen)
                elif (numberp(nv) and numberp(tlen) and al_num_eq(nv, tlen)):
                    return (True, None)
                else:
                    return (None, [
                        sym("fact-fail"),
                        (ctx + ": expected (len-of " + (tname + (")=" + (str(tlen) + (", got " + xaire_format_val(v))))))
                    ])
        elif al_equal(hd, "len-is"):
            k = nth(1, fact)
            ok, l = xaire_val_len(v, dead_gens, mem)
            if (ok is None):
                return (None, l)
            elif (numberp(l) and al_num_eq(l, k)):
                return (True, None)
            else:
                return (None, [sym("fact-fail"), (ctx + ": expected (len-is " + (str(k) + ("), got " + str(l))))])
        elif al_equal(hd, "len-class"):
            return (True, None)
        elif al_equal(hd, "len-lin"):
            return xaire_check_len_lin(v, fact, env, dead_gens, mem, ctx)
        elif al_equal(hd, "shape"):
            return xaire_check_shape(dv, str(nth(1, fact)), ctx)
        else:
            return (True, None)
    else:
        return (True, None)

# Exact `K + sum C*len(P)` of the `(C P)` peer terms `ts` of a `len-lin` fact in `env`, or `(values nil err)`.
def xaire_len_lin_rhs(ts: Any, acc: Any, env: XaaeEnvMap, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: str):
    if (ts is None):
        return (True, acc)
    else:
        pn = str(nth(1, head(ts)))
        pv = xaire_env_get_by_name(env, pn)
        if al_eq(pv, xaire_missing_operand):
            return (None, [sym("fact-fail"), (ctx + ": len-lin peer not in scope: " + pn)])
        else:
            ok, l = xaire_val_len(pv, dead_gens, mem)
            if (ok is None):
                return (None, l)
            elif (not numberp(l)):
                return (None, [sym("fact-fail"), (ctx + ": len-lin peer " + (pn + " has no length"))])
            else:
                return xaire_len_lin_rhs(tail(ts), (acc + (nth(0, head(ts)) * l)), env, dead_gens, mem, ctx)

# Dynamically verifies a W13-C `(len-lin K (C P) ...)` claim under --check-facts with exact arithmetic.
def xaire_check_len_lin(v: Any, fact: Any, env: XaaeEnvMap, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: str):
    ok, l = xaire_val_len(v, dead_gens, mem)
    if (ok is None):
        return (None, l)
    else:
        okr, rhs = xaire_len_lin_rhs(tail(tail(fact)), nth(1, fact), env, dead_gens, mem, ctx)
        if (okr is None):
            return (None, rhs)
        elif (numberp(l) and al_num_eq(l, rhs)):
            return (True, None)
        else:
            return (None, [sym("fact-fail"), (ctx + ": expected len-lin length " + (str(rhs) + (", got " + str(l))))])

# Dynamically verifies a W13-C `(shape NAME)` claim: the value is a struct whose name (or slot-0 symbol) is `NAME`.
def xaire_check_shape(dv: Any, nm: str, ctx: str):
    ok = (al_equal(str(nth(1, dv)), nm) if al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))) else ((lambda s0: (al_equal(s0, nm) or al_equal(s0, ("__struct_" + nm))))(str(dv[0])) if (vecp(dv) and (al_len(dv) > 0)) else None))
    if al_truthy(ok):
        return (True, None)
    else:
        return (None, [sym("fact-fail"), (ctx + ": expected (shape " + (nm + ("), got " + xaire_format_val(dv))))])

# Checks a list of AIR facts against a value, halting on the first fact-fail or dead-arena trap.
def xaire_check_facts_list(v: Any, facts: XaaeAnyList, env: XaaeEnvMap, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: str):
    if (facts is None):
        return (True, None)
    else:
        ok, err = xaire_check_fact(v, head(facts), env, dead_gens, mem, ctx)
        if (ok is None):
            return (None, err)
        else:
            return xaire_check_facts_list(v, tail(facts), env, dead_gens, mem, ctx)

