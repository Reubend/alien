# [Alien pure view (python) | 133 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# List of AArch64 register names, labels, or symbol strings.
type XaBeA64StrList = list[str]

# List of 64-bit integer register IDs, offsets, or immediates for AArch64 codegen.
type XaBeA64I64List = list[int]

# Pair of 64-bit integers representing AArch64 offsets, bounds, or register pairs.
type XaBeA64I64Pair = tuple[int, int]

# Map from integer vreg or slot indices to 64-bit stack frame offsets.
type XaBeA64SlotMap = dict[int, int]

# Association list pairing physical register names with saved stack offsets.
type XaBeA64RegOffList = list[tuple[str, int]]

# List of integer register-ID pairs used for AArch64 `stp`/`ldp` pair grouping.
type XaBeA64RegPairList = list[tuple[int, int]]

# Generic association list mapping keys of type `k` to values of type `v`.
type XaBeA64Alist[K, V] = list[tuple[K, V]]

# Check whether a signed integer fits in Alien's 61-bit tagged fixnum range
# ([-2^60, 2^60 - 1]) so immediate constants avoid heap bigint boxing.
def xa_be_a64_fixnum_fits(n):
    return (al_bool((n >= -1152921504606846976)) and al_bool((n <= 1152921504606846975)))

# Check whether a signed integer fits in signed 32-bit range ([-2^31, 2^31 - 1]).
def xa_be_a64_i32_fits(n):
    return (al_bool((n >= -2147483648)) and al_bool((n <= 2147483647)))

# Round a non-negative integer up to the next multiple of `align` (used for
# 16B stack frames, 64KiB ELF segments, and static data object alignment).
def xa_be_a64_align_up(n: int, align: int) -> int:
    if ((align <= 1) or (n <= 0)):
        if (n < 0):
            return 0
        else:
            return n
    else:
        rem = (n % align)
        if al_equal(rem, 0):
            return n
        else:
            return (n + (align - rem))

# Return the larger of two fixnums; used to compute peak frame staging slots.
def xa_be_a64_max2(a: int, b: int) -> int:
    if (a >= b):
        return a
    else:
        return b

# Fast O(1) AIR opcode symbol extractor avoiding string allocation when already a symbol.
def xa_be_a64_op_sym(op):
    if symbolp(op):
        return op
    elif stringp(op):
        return string_to_symbol(op)
    else:
        return string_to_symbol(str(op))

# Fast AIR opcode string extractor using zero-alloc `symbol-to-string` when already a symbol.
def xa_be_a64_op_str(op):
    if stringp(op):
        return op
    elif symbolp(op):
        return symbol_to_string(op)
    else:
        return str(op)

# Structural list membership predicate used for forbidden-register filtering and selftests.
def xa_be_a64_in_list_p[A](x: A, xs: list[A]) -> bool:
    if (xs is None):
        return None
    elif al_equal(x, head(xs)):
        return True
    else:
        return xa_be_a64_in_list_p(x, tail(xs))

# Tail-recursive helper concatenating diagnostic entries with "; " separators.
def xa_be_a64_join_errs_loop(errs, acc):
    if (errs is None):
        return acc
    elif pairp(errs):
        s = (head(errs) if stringp(head(errs)) else format_sexp(head(errs)))
        return xa_be_a64_join_errs_loop(tail(errs), (s if al_equal(acc, "") else xa_cat3(acc, "; ", s)))
    else:
        if stringp(errs):
            return errs
        else:
            return format_sexp(errs)

# Format a list of verifier or IR-checker error values into a single message string.
def xa_be_a64_join_errs(errs):
    return xa_be_a64_join_errs_loop(errs, "")

# Decode an ASCII hex character ('0'-'9', 'a'-'f', 'A'-'F') to 0..15, or -1.
def xa_be_a64_hex_digit(cc: int) -> int:
    if ((cc >= 48) and (cc <= 57)):
        return al_wrap((cc - 48))
    elif ((cc >= 97) and (cc <= 102)):
        return al_wrap((10 + al_wrap((cc - 97))))
    elif ((cc >= 65) and (cc <= 70)):
        return al_wrap((10 + al_wrap((cc - 65))))
    else:
        return -1

# Tail-recursively parse hexadecimal digits into an unsigned integer accumulator.
def xa_be_a64_parse_hex_loop(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        d = xa_be_a64_hex_digit(al_at(s, i))
        if (d < 0):
            return acc
        else:
            return xa_be_a64_parse_hex_loop(s, al_wrap((i + 1)), n, ((acc * 16) + d))

# Reinterpret an unsigned 64-bit value above INT64_MAX as a signed two's-complement i64.
def xa_be_a64_u64_to_i64(u):
    if (u > 9223372036854775807):
        return (u - 18446744073709551616)
    else:
        return u

# Parse a "0x..." float bit-pattern literal into a signed 64-bit integer.
def xa_be_a64_parse_hex_i64(s):
    return xa_be_a64_u64_to_i64(xa_be_a64_parse_hex_loop(s, 2, al_len(s), 0))

# Map symbolic IEEE-754 special literals (+inf, -inf, nan) to their signed 64-bit encodings.
def xa_be_a64_float_special_bits(s):
    low = string_downcase(s)
    if (al_equal(low, "inf") or al_equal(low, "+inf")):
        return 9218868437227405312
    elif al_equal(low, "-inf"):
        return -4503599627370496
    elif al_equal(low, "nan"):
        return 9221120237041090560
    else:
        return None

# Push vector elements in reverse index order onto the quote-normalizer work stack.
def xa_be_a64_norm_qval_push_vec(v, i, n, stk):
    if (i < 0):
        return stk
    else:
        return xa_be_a64_norm_qval_push_vec(v, al_wrap((i - 1)), n, cons([sym("eval"), al_vec_ref(v, i)], stk))

# Convert a compile-time map literal into an association list for quote initialization.
def xa_be_a64_norm_qval_map_alist[Tk, Tv](ks: list[Tk], m: dict[Tk, Tv], acc: XaBeA64Alist[Tk, Tv]) -> XaBeA64Alist[Tk, Tv]:
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        return xa_be_a64_norm_qval_map_alist(tail(ks), m, cons(cons(k, m.get(k)), acc))

# Iterative stack machine rewriting nested vectors and maps in quoted AIR data
# into tagged __xa_vec_lit / __xa_map_lit lists for module quote interning.
def xa_be_a64_norm_qval_loop(stk, valstk):
    if (stk is None):
        if pairp(valstk):
            return head(valstk)
        else:
            return None
    else:
        cmd = head(stk)
        rem = tail(stk)
        tag = head(cmd)
        if al_eq(tag, sym("eval")):
            x = nth(1, cmd)
            if mapp(x):
                alist = xa_be_a64_norm_qval_map_alist(map_keys(x), x, None)
                return xa_be_a64_norm_qval_loop(cons([sym("eval"), alist], cons([sym("mkmap")], rem)), valstk)
            elif vecp(x):
                n = al_len(x)
                return xa_be_a64_norm_qval_loop(xa_be_a64_norm_qval_push_vec(x, al_wrap((n - 1)), n, cons([sym("mkvec"), n], rem)), valstk)
            elif pairp(x):
                return xa_be_a64_norm_qval_loop(cons([sym("eval"), head(x)], cons([sym("eval"), tail(x)], cons([sym("mkcons")], rem))), valstk)
            else:
                return xa_be_a64_norm_qval_loop(rem, cons(x, valstk))
        elif al_eq(tag, sym("mkcons")):
            d = head(valstk)
            a = head(tail(valstk))
            return xa_be_a64_norm_qval_loop(rem, cons(cons(a, d), tail(tail(valstk))))
        elif al_eq(tag, sym("mkmap")):
            return xa_be_a64_norm_qval_loop(rem, cons(cons(sym("__xa_map_lit"), head(valstk)), tail(valstk)))
        elif al_eq(tag, sym("mkvec")):
            return xa_be_a64_norm_qval_take(nth(1, cmd), rem, valstk, None)
        else:
            return xa_be_a64_norm_qval_loop(rem, valstk)

# Pop k normalized elements from the value stack and wrap them in a __xa_vec_lit list.
def xa_be_a64_norm_qval_take(k, rem, valstk, acc):
    if (k <= 0):
        return xa_be_a64_norm_qval_loop(rem, cons(cons(sym("__xa_vec_lit"), acc), valstk))
    else:
        return xa_be_a64_norm_qval_take(al_wrap((k - 1)), rem, tail(valstk), cons(head(valstk), acc))

# Normalize a quoted constant datum so xa-cmod-add-quote and init-qval can serialize it.
def xa_be_a64_norm_qval(x):
    return xa_be_a64_norm_qval_loop([[sym("eval"), x]], None)

# Resolve an AIR function name to its AArch64 code label, defaulting to "xfn_<name>".
def xa_be_a64_fn_lbl(fname, fn_lbl_map):
    h = (None if (fn_lbl_map is None) else fn_lbl_map.get(fname))
    if (h is None):
        return ("xfn_" + fname)
    else:
        return nth(0, h)

# Resolve a function or __xa_b_ builtin name to its static closure label, keeping
# builtin closures protected from user function-map overrides.
def xa_be_a64_clo_lbl(fname, fn_lbl_map):
    if ((al_len(fname) >= 7) and al_equal(al_sub(fname, 0, 7), "__xa_b_")):
        bi = xa_builtin_info(al_sub(fname, 7, al_len(fname)))
        if (not (bi is None)):
            return nth(2, bi)
        else:
            return None
    else:
        h = (None if (fn_lbl_map is None) else fn_lbl_map.get(fname))
        if (not (h is None)):
            return nth(1, h)
        else:
            bi = xa_builtin_info(fname)
            if (not (bi is None)):
                return nth(2, bi)
            else:
                return ("xclo_" + fname)

# Look up a compiled function's declared fixed arity in the label map, or -1.
def xa_be_a64_fn_arity(fname, fn_lbl_map):
    h = (None if (fn_lbl_map is None) else fn_lbl_map.get(fname))
    if (h is None):
        return -1
    else:
        return nth(2, h)

# Tail-recursively copy elements of a vector into a list.
def xa_be_a64_vec_to_list_loop[A](v: list[A], i: int, n: int, acc: list[A]) -> list[A]:
    if (i >= n):
        return reverse(acc)
    else:
        return xa_be_a64_vec_to_list_loop(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))

# Convert a vector datum into a list (passing lists through unchanged) for data emission.
def xa_be_a64_vec_to_list(v):
    if vecp(v):
        return xa_be_a64_vec_to_list_loop(v, 0, al_len(v), None)
    else:
        return v

# Map AArch64 (and x86-alias) condition code strings or 4-bit integers to ARMv8 cond nibble 0..15.
def xa_be_a64_cc_code(cc):
    if (al_equal(cc, "eq") or al_equal(cc, "e")):
        return 0
    elif al_equal(cc, "ne"):
        return 1
    elif (al_equal(cc, "cs") or al_equal(cc, "hs") or al_equal(cc, "ae")):
        return 2
    elif (al_equal(cc, "cc") or al_equal(cc, "lo") or al_equal(cc, "b")):
        return 3
    elif (al_equal(cc, "mi") or al_equal(cc, "s")):
        return 4
    elif (al_equal(cc, "pl") or al_equal(cc, "ns")):
        return 5
    elif (al_equal(cc, "vs") or al_equal(cc, "o")):
        return 6
    elif (al_equal(cc, "vc") or al_equal(cc, "no")):
        return 7
    elif (al_equal(cc, "hi") or al_equal(cc, "a")):
        return 8
    elif (al_equal(cc, "ls") or al_equal(cc, "be")):
        return 9
    elif al_equal(cc, "ge"):
        return 10
    elif (al_equal(cc, "lt") or al_equal(cc, "l")):
        return 11
    elif (al_equal(cc, "gt") or al_equal(cc, "g")):
        return 12
    elif al_equal(cc, "le"):
        return 13
    elif al_equal(cc, "al"):
        return 14
    elif al_equal(cc, "nv"):
        return 15
    elif numberp(cc):
        return (cc & 15)
    else:
        raise RuntimeError(("Unknown AArch64 cond: " + str(cc)))

# Return the inverted ARMv8 condition mnemonic (used for fallthrough branches and far-branch widening).
def xa_be_a64_invert_cc(cc):
    __xar_case_k = xa_be_a64_cc_code(cc)
    if al_equal(__xar_case_k, 0):
        return "ne"
    elif al_equal(__xar_case_k, 1):
        return "eq"
    elif al_equal(__xar_case_k, 2):
        return "cc"
    elif al_equal(__xar_case_k, 3):
        return "cs"
    elif al_equal(__xar_case_k, 4):
        return "pl"
    elif al_equal(__xar_case_k, 5):
        return "mi"
    elif al_equal(__xar_case_k, 6):
        return "vc"
    elif al_equal(__xar_case_k, 7):
        return "vs"
    elif al_equal(__xar_case_k, 8):
        return "ls"
    elif al_equal(__xar_case_k, 9):
        return "hi"
    elif al_equal(__xar_case_k, 10):
        return "lt"
    elif al_equal(__xar_case_k, 11):
        return "ge"
    elif al_equal(__xar_case_k, 12):
        return "le"
    elif al_equal(__xar_case_k, 13):
        return "gt"
    elif al_equal(__xar_case_k, 14):
        return "nv"
    elif al_equal(__xar_case_k, 15):
        return "al"
    else:
        return "ne"

# Raise a formatted AArch64 encoder bounds error out-of-line so hot `chk-*` validators stay small enough to inline.
# local
def xa_be_a64_chk_err(pfx, what, v):
    raise RuntimeError((pfx + (what + (": " + str(v)))))

# Validate that a hardware register index is an integer in 0..31 before bit-packing.
def xa_be_a64_chk_reg31(r, what):
    if (numberp(r) and (not f64p(r)) and (r >= 0) and (r <= 31)):
        return r
    else:
        return xa_be_a64_chk_err("Invalid AArch64 register for ", what, r)

# Bounds-check an unsigned immediate field against [0, max] during instruction encoding.
def xa_be_a64_chk_u(v, max_2, what):
    if (numberp(v) and (v >= 0) and (v <= max_2)):
        return v
    else:
        return xa_be_a64_chk_err("Invalid AArch64 ", what, v)

# Bounds-check a signed immediate field against [lo, hi] during instruction encoding.
def xa_be_a64_chk_s(v, lo, hi, what):
    if (numberp(v) and (v >= lo) and (v <= hi)):
        return v
    else:
        return xa_be_a64_chk_err("Invalid AArch64 ", what, v)

# Mask an encoded AArch64 instruction word to 32 unsigned bits.
def xa_be_a64_u32(w):
    return (w & 4294967295)

# Encode a 64-bit move-wide instruction (MOVZ/MOVK/MOVN) with imm16 and 16-bit lane shift hw (0..3).
def xa_be_a64_movw_word(base, rd, imm16, hw):
    return xa_be_a64_u32((base | (al_wrap((xa_be_a64_chk_u(hw, 3, "movw hw") << 21)) | (al_wrap((xa_be_a64_chk_u(imm16, 65535, "movw imm16") << 5)) | xa_be_a64_chk_reg31(rd, "movw rd")))))

# Encode a standard 3-register ARMv8 data-processing/FP instruction word (rd, rn, rm).
def xa_be_a64_dproc2_word(base, rd, rn, rm):
    return xa_be_a64_u32((base | (al_wrap((xa_be_a64_chk_reg31(rm, "rm") << 16)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rd, "rd")))))

# Encode a shifted 3-register ARMv8 ALU/logical instruction word (rd, rn, rm, shift 0..63).
def xa_be_a64_dproc2_sh_word(base, rd, rn, rm, sh):
    return xa_be_a64_u32((xa_be_a64_dproc2_word(base, rd, rn, rm) | al_wrap((xa_be_a64_chk_u(sh, 63, "shift") << 10))))

# Encode a 4-register ARMv8 multiply-accumulate instruction word (MADD/MSUB/FMADD: rd, rn, rm, ra).
def xa_be_a64_dproc3_word(base, rd, rn, rm, ra):
    return xa_be_a64_u32((base | (al_wrap((xa_be_a64_chk_reg31(rm, "rm") << 16)) | (al_wrap((xa_be_a64_chk_reg31(ra, "ra") << 10)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rd, "rd"))))))

# Encode an ARMv8 12-bit unsigned immediate ALU/load-store word (rd, rn, imm12).
def xa_be_a64_imm12_word(base, rd, rn, imm12):
    return xa_be_a64_u32((base | (al_wrap((xa_be_a64_chk_u(imm12, 4095, "imm12") << 10)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rd, "rd")))))

# Encode an ARMv8 logical-immediate or bitfield instruction word (N, immr, imms, rn, rd).
def xa_be_a64_bitm_word(base, rd, rn, n, immr, imms):
    return xa_be_a64_u32((base | (al_wrap(((n & 1) << 22)) | (al_wrap((xa_be_a64_chk_u(immr, 63, "immr") << 16)) | (al_wrap((xa_be_a64_chk_u(imms, 63, "imms") << 10)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rd, "rd")))))))

# Encode an ARMv8 unscaled load/store (LDUR*/STUR*) with 9-bit signed byte offset [-256, 255].
def xa_be_a64_ldst_unscaled_word(base, rt, rn, simm9):
    s = xa_be_a64_chk_s(simm9, -256, 255, "simm9")
    return xa_be_a64_u32((base | (al_wrap(((s & 511) << 12)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rt, "rt")))))

# Encode an ARMv8 register-offset load/store `[Xn, Xm, LSL #scale]` with S-bit scaling toggle (0 or 1, else raises).
def xa_be_a64_ldst_reg_word(base, rt, rn, rm, sbit):
    return xa_be_a64_u32((base | (al_wrap((xa_be_a64_chk_reg31(rm, "rm") << 16)) | (al_wrap((xa_be_a64_chk_u(sbit, 1, "ldst-reg S bit") << 12)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rt, "rt"))))))

# Encode an ARMv8 unsigned scaled-offset load/store (LDR*/STR*), verifying alignment and imm12 range via bit-shifts.
def xa_be_a64_ldst_scaled_word(base, rt, rn, off, scale):
    lg = (lambda __xar_k: (0 if al_equal(__xar_k, 1) else (1 if al_equal(__xar_k, 2) else (2 if al_equal(__xar_k, 4) else (3 if al_equal(__xar_k, 8) else (4 if al_equal(__xar_k, 16) else -1))))))(scale)
    u = xa_be_a64_chk_u(off, (al_wrap((4095 << (lg & 63))) if (lg >= 0) else (4095 * scale)), "scaled offset")
    if (lg >= 0):
        if (not al_num_eq((u & al_wrap((scale - 1))), 0)):
            raise RuntimeError(("Unaligned scaled offset: " + str(off)))
        else:
            return xa_be_a64_imm12_word(base, rt, rn, (u >> (lg & 63)))
    elif (not al_num_eq((u % scale), 0)):
        raise RuntimeError(("Unaligned scaled offset: " + str(off)))
    else:
        return xa_be_a64_imm12_word(base, rt, rn, al_div(u, scale))

# Encode an ARMv8 64-bit register-pair load/store (STP/LDP pre, post, or signed offset) with simm7.
def xa_be_a64_pair_word(base, rt1, rt2, rn, simm7):
    s = xa_be_a64_chk_s(simm7, -64, 63, "pair simm7")
    return xa_be_a64_u32((base | (al_wrap(((s & 127) << 15)) | (al_wrap((xa_be_a64_chk_reg31(rt2, "rt2") << 10)) | (al_wrap((xa_be_a64_chk_reg31(rn, "rn") << 5)) | xa_be_a64_chk_reg31(rt1, "rt1"))))))

# NEON (AdvSIMD) integer arrangement bits Q<<30 | size<<22 for `b8 b16 h4 h8 s2 s4 d2`; `d2-ok` is nil for the
# ops that reserve 64-bit lanes (MUL, MLA). Raises on any other arrangement.
def xa_be_a64_v_arr_bits(arr, d2_ok):
    __xar_case_k = arr
    if al_equal(__xar_case_k, sym("b8")):
        return 0
    elif al_equal(__xar_case_k, sym("b16")):
        return 1073741824
    elif al_equal(__xar_case_k, sym("h4")):
        return 4194304
    elif al_equal(__xar_case_k, sym("h8")):
        return 1077936128
    elif al_equal(__xar_case_k, sym("s2")):
        return 8388608
    elif al_equal(__xar_case_k, sym("s4")):
        return 1082130432
    elif al_equal(__xar_case_k, sym("d2")):
        if al_truthy(d2_ok):
            return 1086324736
        else:
            raise RuntimeError("Invalid AArch64 NEON arrangement d2 for this op")
    else:
        raise RuntimeError(("Invalid AArch64 NEON arrangement: " + str(arr)))

# NEON floating-point arrangement bits Q<<30 | sz<<22 for `s2 s4 d2` (bit 23 belongs to the FP opcode).
def xa_be_a64_v_fp_arr_bits(arr):
    __xar_case_k = arr
    if al_equal(__xar_case_k, sym("s2")):
        return 0
    elif al_equal(__xar_case_k, sym("s4")):
        return 1073741824
    elif al_equal(__xar_case_k, sym("d2")):
        return 1077936128
    else:
        raise RuntimeError(("Invalid AArch64 NEON FP arrangement: " + str(arr)))

# Element width in bits of a NEON arrangement symbol.
def xa_be_a64_v_arr_ebits(arr):
    __xar_case_k = arr
    if al_equal(__xar_case_k, sym("b8")) or al_equal(__xar_case_k, sym("b16")):
        return 8
    elif al_equal(__xar_case_k, sym("h4")) or al_equal(__xar_case_k, sym("h8")):
        return 16
    elif al_equal(__xar_case_k, sym("s2")) or al_equal(__xar_case_k, sym("s4")):
        return 32
    elif al_equal(__xar_case_k, sym("d2")):
        return 64
    else:
        raise RuntimeError(("Invalid AArch64 NEON arrangement: " + str(arr)))

# NEON across-lanes (ADDV/SMINV/SMAXV) arrangement bits: as xa-be-a64-v-arr-bits minus the reserved s2 and d2.
def xa_be_a64_v_across_bits(arr):
    if al_eq(arr, sym("s2")):
        raise RuntimeError("Invalid AArch64 NEON across-lanes arrangement s2")
    else:
        return xa_be_a64_v_arr_bits(arr, None)

# Encode a NEON shift-by-immediate (USHR/USRA): immh:immb = 2*esize - shift for a shift of 1..esize bits; only
# the Q bit of the arrangement is used (immh carries the element size).
def xa_be_a64_v_shr_word(base, arr, rd, rn, sh):
    eb = xa_be_a64_v_arr_ebits(arr)
    s = xa_be_a64_chk_s(sh, 1, eb, "NEON shift")
    qbit = (xa_be_a64_v_arr_bits(arr, True) & 1073741824)
    return xa_be_a64_dproc2_word(((base | qbit) | al_wrap((al_wrap((al_wrap((2 * eb)) - s)) << 16))), rd, rn, 0)

# imm5 field of a NEON element copy (DUP/UMOV/SMOV): index << (log2(bytes) + 1) | 1 << log2(bytes), the index
# ranging over one 128-bit register.
def xa_be_a64_v_imm5(ebits, idx):
    lg = (lambda __xar_k: (0 if al_equal(__xar_k, 8) else (1 if al_equal(__xar_k, 16) else (2 if al_equal(__xar_k, 32) else (3 if al_equal(__xar_k, 64) else raise_err("Invalid AArch64 NEON element width"))))))(ebits)
    return (al_wrap((xa_be_a64_chk_u(idx, al_wrap(((16 >> (lg & 63)) - 1)), "NEON lane index") << (al_wrap((lg + 1)) & 63))) | al_wrap((1 << (lg & 63))))

# Encode a NEON element copy word: base | imm5<<16 | Rn<<5 | Rd (imm5 occupies the 3-register Rm field).
def xa_be_a64_v_copy_word(base, ebits, rd, rn, idx):
    return xa_be_a64_dproc2_word(base, rd, rn, xa_be_a64_v_imm5(ebits, idx))

# Look up a label's resolved virtual address in the assembler symbol table, enforcing code-label checks.
def xa_be_a64_lookup_lbl(name, lbls, code_p):
    info = (None if (lbls is None) else lbls.get(name))
    if (info is None):
        raise RuntimeError(("Unknown AArch64 label: " + str(name)))
    elif pairp(info):
        if (al_truthy(code_p) and (tail(info) is None)):
            raise RuntimeError(("AArch64 code label required: " + str(name)))
        else:
            return head(info)
    else:
        return info

# Encode a 2-instruction `ADRP rd, page; ADD rd, rd, #pageoff` PC-relative address sequence (±4 GiB).
def xa_be_a64_adrp_words_addr(rd, tgt_vaddr, pc_vaddr):
    pc_page = (pc_vaddr >> 12)
    tgt_page = (tgt_vaddr >> 12)
    imm21 = (tgt_page - pc_page)
    _chk = xa_be_a64_chk_s(imm21, -1048576, 1048575, "adrp imm21")
    immlo = (imm21 & 3)
    immhi = ((imm21 >> 2) & 524287)
    w0 = xa_be_a64_u32((2415919104 | (al_wrap((immlo << 29)) | (al_wrap((immhi << 5)) | xa_be_a64_chk_reg31(rd, "adrp rd")))))
    __th_1 = (tgt_vaddr & 4095)
    __th_2 = xa_be_a64_imm12_word(2432696320, rd, rd, __th_1)
    return cons(w0, __th_2)

# Resolve a label address and encode its 2-word ADRP+ADD sequence relative to pc-vaddr.
def xa_be_a64_adrp_words(rd, lbl, pc_vaddr, lbls):
    return xa_be_a64_adrp_words_addr(rd, xa_be_a64_lookup_lbl(lbl, lbls, None), pc_vaddr)

# Encode a 2-word `ADRP rd, page; ADD rd, rd, #(pageoff + addend)` for an 8B-aligned label and tag addend in 0..7.
def xa_be_a64_adrp_add_words_addr(rd, tgt_vaddr, addend, pc_vaddr):
    _a = xa_be_a64_chk_u(addend, 7, "adrp addend")
    _al = (True if al_num_eq((tgt_vaddr & 7), 0) else raise_err("Unaligned AArch64 adr-lbl-add target"))
    _r = (
        rd
        if (numberp(rd) and (not f64p(rd)) and (rd >= 0) and (rd <= 30))
        else raise_err(("Invalid AArch64 adr-lbl-add rd: " + str(rd)))
    )
    pc_page = (pc_vaddr >> 12)
    tgt_page = (tgt_vaddr >> 12)
    imm21 = (tgt_page - pc_page)
    _chk = xa_be_a64_chk_s(imm21, -1048576, 1048575, "adrp imm21")
    immlo = (imm21 & 3)
    immhi = ((imm21 >> 2) & 524287)
    w0 = xa_be_a64_u32((2415919104 | (al_wrap((immlo << 29)) | (al_wrap((immhi << 5)) | rd))))
    w1 = xa_be_a64_imm12_word(2432696320, rd, rd, al_wrap(((tgt_vaddr & 4095) + addend)))
    return cons(w0, w1)

# Resolve a label and encode its 2-word `ADRP + ADD #(pageoff + addend)` tagged-address sequence.
def xa_be_a64_adrp_add_words(rd, lbl, addend, pc_vaddr, lbls):
    return xa_be_a64_adrp_add_words_addr(rd, xa_be_a64_lookup_lbl(lbl, lbls, None), addend, pc_vaddr)

# Encode a 2-word `ADRP rt, page; LDR rt, [rt, #pageoff]` for an 8B-aligned global label.
def xa_be_a64_adrp_ldr_words_addr(rt, tgt_vaddr, pc_vaddr):
    _al = (True if al_num_eq((tgt_vaddr & 7), 0) else raise_err("Unaligned AArch64 adr-ldr-x target"))
    _r = (
        rt
        if (numberp(rt) and (not f64p(rt)) and (rt >= 0) and (rt <= 30))
        else raise_err(("Invalid AArch64 adr-ldr-x rt: " + str(rt)))
    )
    pc_page = (pc_vaddr >> 12)
    tgt_page = (tgt_vaddr >> 12)
    imm21 = (tgt_page - pc_page)
    _chk = xa_be_a64_chk_s(imm21, -1048576, 1048575, "adrp imm21")
    immlo = (imm21 & 3)
    immhi = ((imm21 >> 2) & 524287)
    w0 = xa_be_a64_u32((2415919104 | (al_wrap((immlo << 29)) | (al_wrap((immhi << 5)) | rt))))
    w1 = xa_be_a64_ldst_scaled_word(4181721088, rt, rt, (tgt_vaddr & 4095), 8)
    return cons(w0, w1)

# Resolve an 8B-aligned label and encode its 2-word `ADRP + LDR` global load sequence.
def xa_be_a64_adrp_ldr_words(rt, lbl, pc_vaddr, lbls):
    return xa_be_a64_adrp_ldr_words_addr(rt, xa_be_a64_lookup_lbl(lbl, lbls, None), pc_vaddr)

# Encode a 2-word `ADRP rd, page; STR rt, [rd, #pageoff]` for an 8B-aligned global label (`rt != rd`).
def xa_be_a64_adrp_str_words_addr(rt, rd, tgt_vaddr, pc_vaddr):
    _al = (True if al_num_eq((tgt_vaddr & 7), 0) else raise_err("Unaligned AArch64 adr-str-x target"))
    _r = (
        rd
        if (numberp(rd) and (not f64p(rd)) and (rd >= 0) and (rd <= 30) and (not al_equal(rt, rd)))
        else raise_err(("Invalid AArch64 adr-str-x rd: " + str(rd)))
    )
    pc_page = (pc_vaddr >> 12)
    tgt_page = (tgt_vaddr >> 12)
    imm21 = (tgt_page - pc_page)
    _chk = xa_be_a64_chk_s(imm21, -1048576, 1048575, "adrp imm21")
    immlo = (imm21 & 3)
    immhi = ((imm21 >> 2) & 524287)
    w0 = xa_be_a64_u32((2415919104 | (al_wrap((immlo << 29)) | (al_wrap((immhi << 5)) | rd))))
    w1 = xa_be_a64_ldst_scaled_word(4177526784, rt, rd, (tgt_vaddr & 4095), 8)
    return cons(w0, w1)

# Resolve an 8B-aligned label and encode its 2-word `ADRP + STR` global store sequence.
def xa_be_a64_adrp_str_words(rt, rd, lbl, pc_vaddr, lbls):
    return xa_be_a64_adrp_str_words_addr(rt, rd, xa_be_a64_lookup_lbl(lbl, lbls, None), pc_vaddr)

# Encode an unconditional PC-relative branch (`B`/`BL`) from a 4-byte-aligned ±128 MiB byte delta.
def xa_be_a64_branch_delta_word(base, delta, lbl):
    if ((delta >= -134217728) and (delta < 134217728) and al_num_eq((delta & 3), 0)):
        return xa_be_a64_u32((base | ((delta >> 2) & 67108863)))
    else:
        raise RuntimeError(("AArch64 branch target out of ±128MiB range: " + str(lbl)))

# Resolve a code label and encode a PC-relative `B` or `BL` instruction word.
def xa_be_a64_branch_word(base, lbl, pc_vaddr, lbls):
    tgt = xa_be_a64_lookup_lbl(lbl, lbls, True)
    return xa_be_a64_branch_delta_word(base, (tgt - pc_vaddr), lbl)

# Encode `B.<cond> label` within ARMv8's ±1 MiB signed imm19 branch range.
def xa_be_a64_bcond_word(cc, lbl, pc_vaddr, lbls):
    tgt = xa_be_a64_lookup_lbl(lbl, lbls, True)
    delta = (tgt - pc_vaddr)
    code = xa_be_a64_cc_code(cc)
    if ((delta >= -1048576) and (delta < 1048576) and al_num_eq((delta & 3), 0)):
        return xa_be_a64_u32((1409286144 | (al_wrap((((delta >> 2) & 524287) << 5)) | code)))
    else:
        raise RuntimeError(("AArch64 b.cond target out of ±1MiB range: " + str(lbl)))

# Encode a widened 8-byte conditional branch (`B.!cond +8; B label`, or `B label; NOP` for AL/NV)
# to reach targets beyond ±1 MiB up to ±128 MiB.
def xa_be_a64_bcond_far_words(cc, lbl, pc_vaddr, lbls):
    c = xa_be_a64_cc_code(cc)
    if (c >= 14):
        return cons(xa_be_a64_branch_word(335544320, lbl, pc_vaddr, lbls), 3573751839)
    else:
        inv = xa_be_a64_cc_code(xa_be_a64_invert_cc(cc))
        w0 = xa_be_a64_u32((1409286144 | (al_wrap((2 << 5)) | inv)))
        w1 = xa_be_a64_branch_word(335544320, lbl, (pc_vaddr + 4), lbls)
        return cons(w0, w1)

# Encode `CBZ`/`CBNZ Xt, label` within ARMv8's ±1 MiB signed imm19 range.
def xa_be_a64_cbz_word(is_nz, rt, lbl, pc_vaddr, lbls):
    tgt = xa_be_a64_lookup_lbl(lbl, lbls, True)
    delta = (tgt - pc_vaddr)
    base = (3036676096 if al_truthy(is_nz) else 3019898880)
    r = xa_be_a64_chk_reg31(rt, "cbz rt")
    if ((delta >= -1048576) and (delta < 1048576) and al_num_eq((delta & 3), 0)):
        return xa_be_a64_u32((base | (al_wrap((((delta >> 2) & 524287) << 5)) | r)))
    else:
        raise RuntimeError(("AArch64 cbz/cbnz target out of ±1MiB range: " + str(lbl)))

# Encode a widened 8-byte `CB(N)Z Xt, +8; B label` branch for targets beyond ±1 MiB.
def xa_be_a64_cbz_far_words(is_nz, rt, lbl, pc_vaddr, lbls):
    inv_base = (3019898880 if al_truthy(is_nz) else 3036676096)
    r = xa_be_a64_chk_reg31(rt, "cbz rt")
    w0 = xa_be_a64_u32((inv_base | (al_wrap((2 << 5)) | r)))
    w1 = xa_be_a64_branch_word(335544320, lbl, (pc_vaddr + 4), lbls)
    return cons(w0, w1)

# Encode `TBZ`/`TBNZ Xt, #bit, label` within ARMv8's ±32 KiB signed imm14 range.
def xa_be_a64_tbz_word(is_nz, rt, bit, lbl, pc_vaddr, lbls):
    tgt = xa_be_a64_lookup_lbl(lbl, lbls, True)
    delta = (tgt - pc_vaddr)
    base = (922746880 if al_truthy(is_nz) else 905969664)
    b = xa_be_a64_chk_u(bit, 63, "tbz bit")
    b5 = (b >> 5)
    b40 = (b & 31)
    r = xa_be_a64_chk_reg31(rt, "tbz rt")
    if ((delta >= -32768) and (delta < 32768) and al_num_eq((delta & 3), 0)):
        return xa_be_a64_u32((base | (al_wrap((b5 << 31)) | (al_wrap((b40 << 19)) | (al_wrap((((delta >> 2) & 16383) << 5)) | r)))))
    else:
        raise RuntimeError(("AArch64 tbz/tbnz target out of ±32KiB range: " + str(lbl)))

# Encode a widened 8-byte `TB(N)Z Xt, #bit, +8; B label` branch for targets beyond ±32 KiB.
def xa_be_a64_tbz_far_words(is_nz, rt, bit, lbl, pc_vaddr, lbls):
    inv_base = (905969664 if al_truthy(is_nz) else 922746880)
    b = xa_be_a64_chk_u(bit, 63, "tbz bit")
    b5 = (b >> 5)
    b40 = (b & 31)
    r = xa_be_a64_chk_reg31(rt, "tbz rt")
    w0 = xa_be_a64_u32((inv_base | (al_wrap((b5 << 31)) | (al_wrap((b40 << 19)) | (al_wrap((2 << 5)) | r)))))
    w1 = xa_be_a64_branch_word(335544320, lbl, (pc_vaddr + 4), lbls)
    return cons(w0, w1)

# Assemble one symbolic AArch64 IR instruction into its 32-bit little-endian ARMv8-A machine word.
def xa_be_a64_inst_word(ins, pc_vaddr, lbls):
    op = head(ins)
    args = tail(ins)
    a1 = (head(args) if pairp(args) else None)
    r1 = (tail(args) if pairp(args) else None)
    a2 = (head(r1) if pairp(r1) else None)
    r2 = (tail(r1) if pairp(r1) else None)
    a3 = (head(r2) if pairp(r2) else None)
    r3 = (tail(r2) if pairp(r2) else None)
    a4 = (head(r3) if pairp(r3) else None)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("movz")):
        return xa_be_a64_movw_word(3531603968, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("movk")):
        return xa_be_a64_movw_word(4068474880, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("movn")):
        return xa_be_a64_movw_word(2457862144, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("mov-rr")):
        if (al_num_eq(a1, 31) or al_num_eq(a2, 31)):
            return xa_be_a64_imm12_word(2432696320, a1, a2, 0)
        else:
            return xa_be_a64_dproc2_word(2852126720, a1, 31, a2)
    elif al_equal(__xar_case_k, sym("add-r")):
        return xa_be_a64_dproc2_word(2332033024, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("adds-r")):
        return xa_be_a64_dproc2_word(2868903936, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("sub-r")):
        return xa_be_a64_dproc2_word(3405774848, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("subs-r")):
        return xa_be_a64_dproc2_word(3942645760, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("add-r-lsl")):
        return xa_be_a64_dproc2_sh_word(2332033024, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("add-r-lsr")):
        return xa_be_a64_dproc2_sh_word(2336227328, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("add-r-asr")):
        return xa_be_a64_dproc2_sh_word(2340421632, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("sub-r-lsl")):
        return xa_be_a64_dproc2_sh_word(3405774848, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("sub-r-lsr")):
        return xa_be_a64_dproc2_sh_word(3409969152, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("sub-r-asr")):
        return xa_be_a64_dproc2_sh_word(3414163456, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("and-r-lsl")):
        return xa_be_a64_dproc2_sh_word(2315255808, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("and-r-lsr")):
        return xa_be_a64_dproc2_sh_word(2319450112, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("and-r-asr")):
        return xa_be_a64_dproc2_sh_word(2323644416, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("orr-r-lsl")):
        return xa_be_a64_dproc2_sh_word(2852126720, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("orr-r-lsr")):
        return xa_be_a64_dproc2_sh_word(2856321024, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("orr-r-asr")):
        return xa_be_a64_dproc2_sh_word(2860515328, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("eor-r-lsl")):
        return xa_be_a64_dproc2_sh_word(3388997632, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("eor-r-lsr")):
        return xa_be_a64_dproc2_sh_word(3393191936, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("eor-r-asr")):
        return xa_be_a64_dproc2_sh_word(3397386240, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("add-ext")):
        return xa_be_a64_dproc2_word(2334154752, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("sub-ext")):
        return xa_be_a64_dproc2_word(3407896576, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("cmp-sp")):
        return xa_be_a64_dproc2_word(3944767488, 31, a1, a2)
    elif al_equal(__xar_case_k, sym("add-i")):
        return xa_be_a64_imm12_word(2432696320, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("add-i12")):
        return xa_be_a64_imm12_word(2436890624, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("sub-i")):
        return xa_be_a64_imm12_word(3506438144, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("sub-i12")):
        return xa_be_a64_imm12_word(3510632448, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("adds-i")):
        return xa_be_a64_imm12_word(2969567232, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("adds-i12")):
        return xa_be_a64_imm12_word(2973761536, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("subs-i")):
        return xa_be_a64_imm12_word(4043309056, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("subs-i12")):
        return xa_be_a64_imm12_word(4047503360, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("cmp-r")):
        return xa_be_a64_dproc2_word(3942645760, 31, a1, a2)
    elif al_equal(__xar_case_k, sym("cmp-r-lsl")):
        return xa_be_a64_dproc2_sh_word(3942645760, 31, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("cmp-r-lsr")):
        return xa_be_a64_dproc2_sh_word(3946840064, 31, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("cmp-r-asr")):
        return xa_be_a64_dproc2_sh_word(3951034368, 31, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("cmp-i")):
        return xa_be_a64_imm12_word(4043309056, 31, a1, a2)
    elif al_equal(__xar_case_k, sym("ccmp-i")):
        rn = xa_be_a64_chk_reg31(a1, "ccmp rn")
        imm5 = xa_be_a64_chk_u(a2, 31, "ccmp imm5")
        nzcv = xa_be_a64_chk_u(a3, 15, "ccmp nzcv")
        cc = xa_be_a64_cc_code(a4)
        return xa_be_a64_u32((4198500352 | (al_wrap((imm5 << 16)) | (al_wrap((cc << 12)) | (al_wrap((rn << 5)) | nzcv)))))
    elif al_equal(__xar_case_k, sym("cmp-i12")):
        return xa_be_a64_imm12_word(4047503360, 31, a1, a2)
    elif al_equal(__xar_case_k, sym("cmn-i")):
        return xa_be_a64_imm12_word(2969567232, 31, a1, a2)
    elif al_equal(__xar_case_k, sym("cmn-i12")):
        return xa_be_a64_imm12_word(2973761536, 31, a1, a2)
    elif al_equal(__xar_case_k, sym("cmp-r-asr63")):
        return xa_be_a64_dproc2_word(3951098880, 31, a1, a2)
    elif al_equal(__xar_case_k, sym("and-r")):
        return xa_be_a64_dproc2_word(2315255808, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("bic-r")):
        return xa_be_a64_dproc2_word(2317352960, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("orr-r")):
        return xa_be_a64_dproc2_word(2852126720, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("eor-r")):
        return xa_be_a64_dproc2_word(3388997632, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("orn-r")):
        return xa_be_a64_dproc2_word(2854223872, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("mvn-r")):
        return xa_be_a64_dproc2_word(2854223872, a1, 31, a2)
    elif al_equal(__xar_case_k, sym("tst-r")):
        return xa_be_a64_dproc2_word(3925868544, 31, a1, a2)
    elif al_equal(__xar_case_k, sym("tst-r-lsl")):
        return xa_be_a64_dproc2_sh_word(3925868544, 31, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("tst-r-lsr")):
        return xa_be_a64_dproc2_sh_word(3930062848, 31, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("tst-r-asr")):
        return xa_be_a64_dproc2_sh_word(3934257152, 31, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("neg-r")):
        return xa_be_a64_dproc2_word(3405774848, a1, 31, a2)
    elif al_equal(__xar_case_k, sym("and-bm")):
        return xa_be_a64_bitm_word(2449473536, a1, a2, 1, a3, a4)
    elif al_equal(__xar_case_k, sym("orr-bm")):
        return xa_be_a64_bitm_word(2986344448, a1, a2, 1, a3, a4)
    elif al_equal(__xar_case_k, sym("eor-bm")):
        return xa_be_a64_bitm_word(3523215360, a1, a2, 1, a3, a4)
    elif al_equal(__xar_case_k, sym("tst-bm")):
        return xa_be_a64_bitm_word(4060086272, 31, a1, 1, a2, a3)
    elif al_equal(__xar_case_k, sym("and-bm0")):
        return xa_be_a64_bitm_word(2449473536, a1, a2, 0, a3, a4)
    elif al_equal(__xar_case_k, sym("orr-bm0")):
        return xa_be_a64_bitm_word(2986344448, a1, a2, 0, a3, a4)
    elif al_equal(__xar_case_k, sym("eor-bm0")):
        return xa_be_a64_bitm_word(3523215360, a1, a2, 0, a3, a4)
    elif al_equal(__xar_case_k, sym("tst-bm0")):
        return xa_be_a64_bitm_word(4060086272, 31, a1, 0, a2, a3)
    elif al_equal(__xar_case_k, sym("mul")):
        return xa_be_a64_dproc2_word(2600500224, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("madd")):
        return xa_be_a64_dproc3_word(2600468480, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("msub")):
        return xa_be_a64_dproc3_word(2600501248, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("smulh")):
        return xa_be_a64_dproc2_word(2604694528, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("umulh")):
        return xa_be_a64_dproc2_word(2613083136, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("sdiv")):
        return xa_be_a64_dproc2_word(2596277248, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("udiv")):
        return xa_be_a64_dproc2_word(2596276224, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("udiv32")):
        return xa_be_a64_dproc2_word(448792576, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("lslv")):
        return xa_be_a64_dproc2_word(2596282368, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("lsrv")):
        return xa_be_a64_dproc2_word(2596283392, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("asrv")):
        return xa_be_a64_dproc2_word(2596284416, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("rorv")):
        return xa_be_a64_dproc2_word(2596285440, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("rorv32")):
        return xa_be_a64_dproc2_word(448801792, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("ror-i32")):
        sh = xa_be_a64_chk_u(a3, 31, "ror-i32")
        return xa_be_a64_u32((327155712 | (al_wrap((xa_be_a64_chk_reg31(a2, "rn") << 16)) | (al_wrap((sh << 10)) | (al_wrap((a2 << 5)) | xa_be_a64_chk_reg31(a1, "rd"))))))
    elif al_equal(__xar_case_k, sym("ror-i64")):
        sh = xa_be_a64_chk_u(a3, 63, "ror-i64")
        return xa_be_a64_u32((2478833664 | (al_wrap((xa_be_a64_chk_reg31(a2, "rn") << 16)) | (al_wrap((sh << 10)) | (al_wrap((a2 << 5)) | xa_be_a64_chk_reg31(a1, "rd"))))))
    elif al_equal(__xar_case_k, sym("ubfm")):
        return xa_be_a64_bitm_word(3544186880, a1, a2, 1, a3, a4)
    elif al_equal(__xar_case_k, sym("sbfm")):
        return xa_be_a64_bitm_word(2470445056, a1, a2, 1, a3, a4)
    elif al_equal(__xar_case_k, sym("clz")):
        return xa_be_a64_dproc2_word(3670020096, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("rbit")):
        return xa_be_a64_dproc2_word(3670016000, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("rev")):
        return xa_be_a64_dproc2_word(3670019072, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("rev32")):
        return xa_be_a64_dproc2_word(1522534400, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("csel")):
        return xa_be_a64_u32((xa_be_a64_dproc2_word(2592079872, a1, a2, a3) | al_wrap((xa_be_a64_cc_code(a4) << 12))))
    elif al_equal(__xar_case_k, sym("csinc")):
        return xa_be_a64_u32((xa_be_a64_dproc2_word(2592080896, a1, a2, a3) | al_wrap((xa_be_a64_cc_code(a4) << 12))))
    elif al_equal(__xar_case_k, sym("csinv")):
        return xa_be_a64_u32((xa_be_a64_dproc2_word(3665821696, a1, a2, a3) | al_wrap((xa_be_a64_cc_code(a4) << 12))))
    elif al_equal(__xar_case_k, sym("csneg")):
        return xa_be_a64_u32((xa_be_a64_dproc2_word(3665822720, a1, a2, a3) | al_wrap((xa_be_a64_cc_code(a4) << 12))))
    elif al_equal(__xar_case_k, sym("cset")):
        inv = (xa_be_a64_cc_code(a2) ^ 1)
        return xa_be_a64_u32((xa_be_a64_dproc2_word(2592080896, a1, 31, 31) | al_wrap((inv << 12))))
    elif al_equal(__xar_case_k, sym("ldur-x")):
        return xa_be_a64_ldst_unscaled_word(4164943872, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("stur-x")):
        return xa_be_a64_ldst_unscaled_word(4160749568, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("ldur-w")):
        return xa_be_a64_ldst_unscaled_word(3091202048, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("stur-w")):
        return xa_be_a64_ldst_unscaled_word(3087007744, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("ldursw-x")):
        return xa_be_a64_ldst_unscaled_word(3095396352, a1, a2, a3)
    else:
        return xa_be_a64_inst_word_g2(pc_vaddr, lbls, op, a1, a2, a3, a4)

# Encodes AArch64 system, exception, cache-maintenance, and sysreg instructions into 32-bit machine words.
# local
def xa_be_a64_sys_word(op, a1, a2):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("svc")):
        return xa_be_a64_u32((3556769793 | al_wrap((xa_be_a64_chk_u(a1, 65535, "svc") << 5))))
    elif al_equal(__xar_case_k, sym("hvc")):
        return xa_be_a64_u32((3556769794 | al_wrap((xa_be_a64_chk_u(a1, 65535, "hvc") << 5))))
    elif al_equal(__xar_case_k, sym("smc")):
        return xa_be_a64_u32((3556769795 | al_wrap((xa_be_a64_chk_u(a1, 65535, "smc") << 5))))
    elif al_equal(__xar_case_k, sym("brk")):
        return xa_be_a64_u32((3558866944 | al_wrap((xa_be_a64_chk_u(a1, 65535, "brk") << 5))))
    elif al_equal(__xar_case_k, sym("dc-cvau")):
        return xa_be_a64_u32((3574299424 | xa_be_a64_chk_reg31(a1, "dc-cvau")))
    elif al_equal(__xar_case_k, sym("dc-cvac")):
        return xa_be_a64_u32((3574299168 | xa_be_a64_chk_reg31(a1, "dc-cvac")))
    elif al_equal(__xar_case_k, sym("dc-civac")):
        return xa_be_a64_u32((3574300192 | xa_be_a64_chk_reg31(a1, "dc-civac")))
    elif al_equal(__xar_case_k, sym("dc-ivac")):
        return xa_be_a64_u32((3574101536 | xa_be_a64_chk_reg31(a1, "dc-ivac")))
    elif al_equal(__xar_case_k, sym("ic-ivau")):
        return xa_be_a64_u32((3574297888 | xa_be_a64_chk_reg31(a1, "ic-ivau")))
    elif al_equal(__xar_case_k, sym("mrs-ctr-el0")):
        return xa_be_a64_u32((3577413664 | xa_be_a64_chk_reg31(a1, "mrs-ctr-el0")))
    elif al_equal(__xar_case_k, sym("msr-tpidr")):
        return xa_be_a64_u32((3575369792 | xa_be_a64_chk_reg31(a1, "msr")))
    elif al_equal(__xar_case_k, sym("mrs-tpidr")):
        return xa_be_a64_u32((3577466944 | xa_be_a64_chk_reg31(a1, "mrs")))
    elif al_equal(__xar_case_k, sym("mrs-cntvct")):
        return xa_be_a64_u32((3577471040 | xa_be_a64_chk_reg31(a1, "cntvct")))
    elif al_equal(__xar_case_k, sym("mrs-sysreg")):
        return xa_be_a64_u32((3576692736 | (al_wrap((xa_be_a64_chk_u(a2, 32767, "mrs-sysreg") << 5)) | xa_be_a64_chk_reg31(a1, "mrs-sysreg"))))
    else:
        return xa_be_a64_u32((3574595584 | (al_wrap((xa_be_a64_chk_u(a2, 32767, "msr-sysreg") << 5)) | xa_be_a64_chk_reg31(a1, "msr-sysreg"))))

# Dispatch group 2 of `xa-be-a64-inst-word` covering the `ldur-h` through `v-fmul` arms, split out to
# respect the function size cap; unmatched keys fall through to `xa-be-a64-inst-word-g3`.
# local
def xa_be_a64_inst_word_g2(pc_vaddr, lbls, op, a1, a2, a3, a4):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldur-h")):
        return xa_be_a64_ldst_unscaled_word(2017460224, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("stur-h")):
        return xa_be_a64_ldst_unscaled_word(2013265920, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("ldursh-x")):
        return xa_be_a64_ldst_unscaled_word(2021654528, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("ldur-b")):
        return xa_be_a64_ldst_unscaled_word(943718400, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("stur-b")):
        return xa_be_a64_ldst_unscaled_word(939524096, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("ldursb-x")):
        return xa_be_a64_ldst_unscaled_word(947912704, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("ldur-d")):
        return xa_be_a64_ldst_unscaled_word(4232052736, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("stur-d")):
        return xa_be_a64_ldst_unscaled_word(4227858432, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("ldur-s")):
        return xa_be_a64_ldst_unscaled_word(3158310912, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("stur-s")):
        return xa_be_a64_ldst_unscaled_word(3154116608, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("ldur-q")):
        return xa_be_a64_ldst_unscaled_word(1019215872, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("stur-q")):
        return xa_be_a64_ldst_unscaled_word(1015021568, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("ldr-x")):
        return xa_be_a64_ldst_scaled_word(4181721088, a1, a2, a3, 8)
    elif al_equal(__xar_case_k, sym("str-x")):
        return xa_be_a64_ldst_scaled_word(4177526784, a1, a2, a3, 8)
    elif al_equal(__xar_case_k, sym("ldr-w")):
        return xa_be_a64_ldst_scaled_word(3107979264, a1, a2, a3, 4)
    elif al_equal(__xar_case_k, sym("str-w")):
        return xa_be_a64_ldst_scaled_word(3103784960, a1, a2, a3, 4)
    elif al_equal(__xar_case_k, sym("ldrsw-x")):
        return xa_be_a64_ldst_scaled_word(3112173568, a1, a2, a3, 4)
    elif al_equal(__xar_case_k, sym("ldr-h")):
        return xa_be_a64_ldst_scaled_word(2034237440, a1, a2, a3, 2)
    elif al_equal(__xar_case_k, sym("str-h")):
        return xa_be_a64_ldst_scaled_word(2030043136, a1, a2, a3, 2)
    elif al_equal(__xar_case_k, sym("ldrsh-x")):
        return xa_be_a64_ldst_scaled_word(2038431744, a1, a2, a3, 2)
    elif al_equal(__xar_case_k, sym("ldr-b")):
        return xa_be_a64_ldst_scaled_word(960495616, a1, a2, a3, 1)
    elif al_equal(__xar_case_k, sym("str-b")):
        return xa_be_a64_ldst_scaled_word(956301312, a1, a2, a3, 1)
    elif al_equal(__xar_case_k, sym("ldrsb-x")):
        return xa_be_a64_ldst_scaled_word(964689920, a1, a2, a3, 1)
    elif al_equal(__xar_case_k, sym("ldr-d")):
        return xa_be_a64_ldst_scaled_word(4248829952, a1, a2, a3, 8)
    elif al_equal(__xar_case_k, sym("str-d")):
        return xa_be_a64_ldst_scaled_word(4244635648, a1, a2, a3, 8)
    elif al_equal(__xar_case_k, sym("ldr-s")):
        return xa_be_a64_ldst_scaled_word(3175088128, a1, a2, a3, 4)
    elif al_equal(__xar_case_k, sym("str-s")):
        return xa_be_a64_ldst_scaled_word(3170893824, a1, a2, a3, 4)
    elif al_equal(__xar_case_k, sym("ldr-q")):
        return xa_be_a64_ldst_scaled_word(1035993088, a1, a2, a3, 16)
    elif al_equal(__xar_case_k, sym("str-q")):
        return xa_be_a64_ldst_scaled_word(1031798784, a1, a2, a3, 16)
    elif al_equal(__xar_case_k, sym("ldr-rx")):
        return xa_be_a64_ldst_reg_word(4167067648, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("str-rx")):
        return xa_be_a64_ldst_reg_word(4162873344, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("ldr-rw")):
        return xa_be_a64_ldst_reg_word(3093325824, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("str-rw")):
        return xa_be_a64_ldst_reg_word(3089131520, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("ldrsw-rx")):
        return xa_be_a64_ldst_reg_word(3097520128, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("ldr-rh")):
        return xa_be_a64_ldst_reg_word(2019584000, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("str-rh")):
        return xa_be_a64_ldst_reg_word(2015389696, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("ldrsh-rx")):
        return xa_be_a64_ldst_reg_word(2023778304, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("ldr-rb")):
        return xa_be_a64_ldst_reg_word(945842176, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("str-rb")):
        return xa_be_a64_ldst_reg_word(941647872, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("ldrsb-rx")):
        return xa_be_a64_ldst_reg_word(950036480, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("ldr-rd")):
        return xa_be_a64_ldst_reg_word(4234176512, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("str-rd")):
        return xa_be_a64_ldst_reg_word(4229982208, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("ldr-rs")):
        return xa_be_a64_ldst_reg_word(3160434688, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("str-rs")):
        return xa_be_a64_ldst_reg_word(3156240384, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("stp-pre")):
        return xa_be_a64_pair_word(2843738112, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("ldp-post")):
        return xa_be_a64_pair_word(2831155200, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("stp-off")):
        return xa_be_a64_pair_word(2835349504, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("ldp-off")):
        return xa_be_a64_pair_word(2839543808, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("stp-d-off")):
        return xa_be_a64_pair_word(1828716544, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("ldp-d-off")):
        return xa_be_a64_pair_word(1832910848, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("stp-q-off")):
        return xa_be_a64_pair_word(2902458368, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("ldp-q-off")):
        return xa_be_a64_pair_word(2906652672, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("ldar-x")):
        return xa_be_a64_dproc2_word(3370122240, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("stlr-x")):
        return xa_be_a64_dproc2_word(3365927936, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("ldaxr-x")):
        return xa_be_a64_dproc2_word(3361733632, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("stlxr-x")):
        return xa_be_a64_dproc2_word(3355507712, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("ldar-w")):
        return xa_be_a64_dproc2_word(2296380416, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("stlr-w")):
        return xa_be_a64_dproc2_word(2292186112, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("ldaxr-w")):
        return xa_be_a64_dproc2_word(2287991808, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("stlxr-w")):
        return xa_be_a64_dproc2_word(2281765888, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("ldar-h")):
        return xa_be_a64_dproc2_word(1222638592, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("stlr-h")):
        return xa_be_a64_dproc2_word(1218444288, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("ldaxr-h")):
        return xa_be_a64_dproc2_word(1214249984, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("stlxr-h")):
        return xa_be_a64_dproc2_word(1208024064, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("ldar-b")):
        return xa_be_a64_dproc2_word(148896768, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("stlr-b")):
        return xa_be_a64_dproc2_word(144702464, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("ldaxr-b")):
        return xa_be_a64_dproc2_word(140508160, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("stlxr-b")):
        return xa_be_a64_dproc2_word(134282240, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("dmb-oshld")):
        return 3573756351
    elif al_equal(__xar_case_k, sym("dmb-osh")):
        return 3573756863
    elif al_equal(__xar_case_k, sym("dmb-ishld")):
        return 3573758399
    elif al_equal(__xar_case_k, sym("dmb-ish")):
        return 3573758911
    elif al_equal(__xar_case_k, sym("dsb-ish")):
        return 3573758879
    elif al_equal(__xar_case_k, sym("dsb-ishst")):
        return 3573758623
    elif al_equal(__xar_case_k, sym("dsb-sy")):
        return 3573759903
    elif al_equal(__xar_case_k, sym("isb")):
        return 3573759967
    elif al_equal(__xar_case_k, sym("wfi")):
        return 3573751935
    elif al_equal(__xar_case_k, sym("yield")):
        return 3573751871
    elif al_equal(__xar_case_k, sym("clrex")):
        return 3573759839
    elif al_equal(__xar_case_k, sym("b")):
        return xa_be_a64_branch_word(335544320, a1, pc_vaddr, lbls)
    elif al_equal(__xar_case_k, sym("bl")):
        return xa_be_a64_branch_word(2483027968, a1, pc_vaddr, lbls)
    elif al_equal(__xar_case_k, sym("bcond")):
        return xa_be_a64_bcond_word(a1, a2, pc_vaddr, lbls)
    elif al_equal(__xar_case_k, sym("cbz")):
        return xa_be_a64_cbz_word(None, a1, a2, pc_vaddr, lbls)
    elif al_equal(__xar_case_k, sym("cbnz")):
        return xa_be_a64_cbz_word(True, a1, a2, pc_vaddr, lbls)
    elif al_equal(__xar_case_k, sym("tbz")):
        return xa_be_a64_tbz_word(None, a1, a2, a3, pc_vaddr, lbls)
    elif al_equal(__xar_case_k, sym("tbnz")):
        return xa_be_a64_tbz_word(True, a1, a2, a3, pc_vaddr, lbls)
    elif al_equal(__xar_case_k, sym("br")):
        return xa_be_a64_dproc2_word(3592355840, 0, a1, 0)
    elif al_equal(__xar_case_k, sym("blr")):
        return xa_be_a64_dproc2_word(3594452992, 0, a1, 0)
    elif al_equal(__xar_case_k, sym("ret")):
        return 3596551104
    elif al_equal(__xar_case_k, sym("svc")) or al_equal(__xar_case_k, sym("hvc")) or al_equal(__xar_case_k, sym("smc")) or al_equal(__xar_case_k, sym("brk")) or al_equal(__xar_case_k, sym("dc-cvau")) or al_equal(__xar_case_k, sym("dc-cvac")) or al_equal(__xar_case_k, sym("dc-civac")) or al_equal(__xar_case_k, sym("dc-ivac")) or al_equal(__xar_case_k, sym("ic-ivau")) or al_equal(__xar_case_k, sym("mrs-ctr-el0")) or al_equal(__xar_case_k, sym("msr-tpidr")) or al_equal(__xar_case_k, sym("mrs-tpidr")) or al_equal(__xar_case_k, sym("mrs-cntvct")) or al_equal(__xar_case_k, sym("mrs-sysreg")) or al_equal(__xar_case_k, sym("msr-sysreg")):
        return xa_be_a64_sys_word(op, a1, a2)
    elif al_equal(__xar_case_k, sym("nop")):
        return 3573751839
    elif al_equal(__xar_case_k, sym("fadd-d")):
        return xa_be_a64_dproc2_word(509618176, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("fsub-d")):
        return xa_be_a64_dproc2_word(509622272, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("fmul-d")):
        return xa_be_a64_dproc2_word(509609984, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("fdiv-d")):
        return xa_be_a64_dproc2_word(509614080, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("fsqrt-d")):
        return xa_be_a64_dproc2_word(509722624, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("frintm-d")):
        return xa_be_a64_dproc2_word(509952000, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("frintp-d")):
        return xa_be_a64_dproc2_word(509919232, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("frintz-d")):
        return xa_be_a64_dproc2_word(509984768, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("fmadd-d")):
        return xa_be_a64_dproc3_word(524288000, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("fcmp-d")):
        return xa_be_a64_dproc2_word(509616128, 0, a1, a2)
    elif al_equal(__xar_case_k, sym("fcsel-d")):
        return xa_be_a64_u32((xa_be_a64_dproc2_word(509611008, a1, a2, a3) | al_wrap((xa_be_a64_cc_code(a4) << 12))))
    elif al_equal(__xar_case_k, sym("fmov-dd")):
        return xa_be_a64_dproc2_word(509624320, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("fmov-dx")):
        return xa_be_a64_dproc2_word(2657550336, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("fmov-xd")):
        return xa_be_a64_dproc2_word(2657484800, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("scvtf-dx")):
        return xa_be_a64_dproc2_word(2657222656, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("fcvtzs-xd")):
        return xa_be_a64_dproc2_word(2658664448, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("fadd-s")):
        return xa_be_a64_dproc2_word(505423872, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("fsub-s")):
        return xa_be_a64_dproc2_word(505427968, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("fmul-s")):
        return xa_be_a64_dproc2_word(505415680, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("fdiv-s")):
        return xa_be_a64_dproc2_word(505419776, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("fsqrt-s")):
        return xa_be_a64_dproc2_word(505528320, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("fmadd-s")):
        return xa_be_a64_dproc3_word(520093696, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("fcmp-s")):
        return xa_be_a64_dproc2_word(505421824, 0, a1, a2)
    elif al_equal(__xar_case_k, sym("fmov-ss")):
        return xa_be_a64_dproc2_word(505430016, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("fmov-sx")):
        return xa_be_a64_dproc2_word(505872384, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("fmov-xs")):
        return xa_be_a64_dproc2_word(505806848, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("fcvt-ds")):
        return xa_be_a64_dproc2_word(505593856, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("fcvt-sd")):
        return xa_be_a64_dproc2_word(509755392, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("cnt-8b")):
        return xa_be_a64_dproc2_word(237000704, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("addv-8b")):
        return xa_be_a64_dproc2_word(238139392, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-add")):
        return xa_be_a64_dproc2_word((237011968 | xa_be_a64_v_arr_bits(a1, True)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-sub")):
        return xa_be_a64_dproc2_word((773882880 | xa_be_a64_v_arr_bits(a1, True)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-mul")):
        return xa_be_a64_dproc2_word((237018112 | xa_be_a64_v_arr_bits(a1, None)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-mla")):
        return xa_be_a64_dproc2_word((237016064 | xa_be_a64_v_arr_bits(a1, None)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-smin")):
        return xa_be_a64_dproc2_word((237005824 | xa_be_a64_v_arr_bits(a1, None)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-smax")):
        return xa_be_a64_dproc2_word((237003776 | xa_be_a64_v_arr_bits(a1, None)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-cmeq")):
        return xa_be_a64_dproc2_word((773884928 | xa_be_a64_v_arr_bits(a1, True)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-fadd")):
        return xa_be_a64_dproc2_word((237032448 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-fsub")):
        return xa_be_a64_dproc2_word((245421056 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-fmul")):
        return xa_be_a64_dproc2_word((773905408 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    else:
        return xa_be_a64_inst_word_g3(op, a1, a2, a3, a4)

# Dispatch group 3 of `xa-be-a64-inst-word` covering the `v-fmla` through `str-rq` arms, split out to
# respect the function size cap; it also holds the original fallback.
# local
def xa_be_a64_inst_word_g3(op, a1, a2, a3, a4):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("v-fmla")):
        return xa_be_a64_dproc2_word((237030400 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-fmls")):
        return xa_be_a64_dproc2_word((245419008 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-fcmeq")):
        return xa_be_a64_dproc2_word((237036544 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-cmgt")):
        return xa_be_a64_dproc2_word((236991488 | xa_be_a64_v_arr_bits(a1, True)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-fcmgt")):
        return xa_be_a64_dproc2_word((782296064 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-fdiv")):
        return xa_be_a64_dproc2_word((773913600 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-fsqrt")):
        return xa_be_a64_dproc2_word((782366720 | xa_be_a64_v_fp_arr_bits(a1)), a2, a3, 0)
    elif al_equal(__xar_case_k, sym("v-orr")):
        return xa_be_a64_dproc2_word((245373952 | (lambda __xar_k: (0 if al_equal(__xar_k, sym("b8")) else (1073741824 if al_equal(__xar_k, sym("b16")) else raise_err("Invalid AArch64 NEON orr arrangement"))))(a1)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-and")):
        return xa_be_a64_dproc2_word((236985344 | (lambda __xar_k: (0 if al_equal(__xar_k, sym("b8")) else (1073741824 if al_equal(__xar_k, sym("b16")) else raise_err("Invalid AArch64 NEON and arrangement"))))(a1)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-bsl")):
        return xa_be_a64_dproc2_word((778050560 | (lambda __xar_k: (0 if al_equal(__xar_k, sym("b8")) else (1073741824 if al_equal(__xar_k, sym("b16")) else raise_err("Invalid AArch64 NEON bsl arrangement"))))(a1)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-eor")):
        if numberp(a1):
            return xa_be_a64_dproc2_word(1847598080, a1, a2, a3)
        else:
            return xa_be_a64_dproc2_word((773856256 | (lambda __xar_k: (0 if al_equal(__xar_k, sym("b8")) else (1073741824 if al_equal(__xar_k, sym("b16")) else raise_err("Invalid AArch64 NEON eor arrangement"))))(a1)), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-mov")):
        return xa_be_a64_dproc2_word(1319115776, a1, a2, a2)
    elif al_equal(__xar_case_k, sym("v-fcvtl")):
        return xa_be_a64_dproc2_word(241268736, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-fcvtl2")):
        return xa_be_a64_dproc2_word(1315010560, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-sxtl")):
        return xa_be_a64_dproc2_word(253797376, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-ushr")):
        return xa_be_a64_v_shr_word(788530176, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-usra")):
        return xa_be_a64_v_shr_word(788534272, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-addv")):
        return xa_be_a64_dproc2_word((238139392 | xa_be_a64_v_across_bits(a1)), a2, a3, 0)
    elif al_equal(__xar_case_k, sym("v-sminv")):
        return xa_be_a64_dproc2_word((238135296 | xa_be_a64_v_across_bits(a1)), a2, a3, 0)
    elif al_equal(__xar_case_k, sym("v-smaxv")):
        return xa_be_a64_dproc2_word((238069760 | xa_be_a64_v_across_bits(a1)), a2, a3, 0)
    elif al_equal(__xar_case_k, sym("v-addp-d")):
        return xa_be_a64_dproc2_word(1592899584, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-faddp-d")):
        return xa_be_a64_dproc2_word(2121324544, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-dup-gpr")):
        ab = xa_be_a64_v_arr_bits(a1, True)
        return xa_be_a64_v_copy_word((234884096 | (ab & 1073741824)), xa_be_a64_v_arr_ebits(a1), a2, a3, 0)
    elif al_equal(__xar_case_k, sym("v-dup-elt")):
        ab = xa_be_a64_v_arr_bits(a1, True)
        return xa_be_a64_v_copy_word((234882048 | (ab & 1073741824)), xa_be_a64_v_arr_ebits(a1), a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-dup-s")):
        return xa_be_a64_v_copy_word(1577059328, 32, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-dup-d")):
        return xa_be_a64_v_copy_word(1577059328, 64, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-umov-b")):
        return xa_be_a64_v_copy_word(234896384, 8, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-umov-h")):
        return xa_be_a64_v_copy_word(234896384, 16, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-umov-s")):
        return xa_be_a64_v_copy_word(234896384, 32, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-umov-d")):
        return xa_be_a64_v_copy_word(1308638208, 64, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-smov-b")):
        return xa_be_a64_v_copy_word(1308634112, 8, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-smov-h")):
        return xa_be_a64_v_copy_word(1308634112, 16, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-smov-s")):
        return xa_be_a64_v_copy_word(1308634112, 32, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-movi0")):
        return xa_be_a64_u32((1862329344 | xa_be_a64_chk_reg31(a1, "rd")))
    elif al_equal(__xar_case_k, sym("fmov-di")):
        return xa_be_a64_u32((509612032 | (al_wrap((xa_be_a64_chk_u(a2, 255, "fmov imm8") << 13)) | xa_be_a64_chk_reg31(a1, "rd"))))
    elif al_equal(__xar_case_k, sym("ldr-rq")):
        return xa_be_a64_ldst_reg_word(1021339648, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("str-rq")):
        return xa_be_a64_ldst_reg_word(1017145344, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("casal-x")):
        return xa_be_a64_dproc2_word(3370187776, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("casal-w")):
        return xa_be_a64_dproc2_word(2296445952, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("casal-h")):
        return xa_be_a64_dproc2_word(1222704128, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("casal-b")):
        return xa_be_a64_dproc2_word(148962304, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("ldaddal-x")):
        return xa_be_a64_dproc2_word(4175429632, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("ldaddal-w")):
        return xa_be_a64_dproc2_word(3101687808, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("ldaddal-h")):
        return xa_be_a64_dproc2_word(2027945984, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("ldaddal-b")):
        return xa_be_a64_dproc2_word(954204160, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("swpal-x")):
        return xa_be_a64_dproc2_word(4175462400, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("swpal-w")):
        return xa_be_a64_dproc2_word(3101720576, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("swpal-h")):
        return xa_be_a64_dproc2_word(2027978752, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("swpal-b")):
        return xa_be_a64_dproc2_word(954236928, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("ldsetal-x")):
        return xa_be_a64_dproc2_word(4175441920, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("ldsetal-w")):
        return xa_be_a64_dproc2_word(3101700096, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("ldclral-x")):
        return xa_be_a64_dproc2_word(4175433728, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("ldclral-w")):
        return xa_be_a64_dproc2_word(3101691904, a2, a3, a1)
    elif al_equal(__xar_case_k, sym("fmsub-d")):
        return xa_be_a64_dproc3_word(524320768, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("fmsub-s")):
        return xa_be_a64_dproc3_word(520126464, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("crc32cb")):
        return xa_be_a64_dproc2_word(448811008, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("crc32ch")):
        return xa_be_a64_dproc2_word(448812032, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("crc32cw")):
        return xa_be_a64_dproc2_word(448813056, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("crc32cx")):
        return xa_be_a64_dproc2_word(2596297728, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-rev32")):
        return xa_be_a64_dproc2_word(1847592960, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-sha1c")):
        return xa_be_a64_dproc2_word(1577058304, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-sha1p")):
        return xa_be_a64_dproc2_word(1577062400, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-sha1m")):
        return xa_be_a64_dproc2_word(1577066496, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-sha1su0")):
        return xa_be_a64_dproc2_word(1577070592, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-sha1h")):
        return xa_be_a64_dproc2_word(1579681792, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-sha1su1")):
        return xa_be_a64_dproc2_word(1579685888, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-sha256h")):
        return xa_be_a64_dproc2_word(1577074688, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-sha256h2")):
        return xa_be_a64_dproc2_word(1577078784, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-sha256su0")):
        return xa_be_a64_dproc2_word(1579689984, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-sha256su1")):
        return xa_be_a64_dproc2_word(1577082880, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-aese")):
        return xa_be_a64_dproc2_word(1311262720, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-aesd")):
        return xa_be_a64_dproc2_word(1311266816, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-aesmc")):
        return xa_be_a64_dproc2_word(1311270912, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-aesimc")):
        return xa_be_a64_dproc2_word(1311275008, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-pmull")):
        return xa_be_a64_dproc2_word(249618432, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-pmull2")):
        return xa_be_a64_dproc2_word(1323360256, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-ext")):
        return xa_be_a64_dproc2_word((1845493760 | al_wrap((xa_be_a64_chk_u(a4, 15, "ext imm4") << 11))), a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-rbit")):
        return xa_be_a64_dproc2_word(1851807744, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-zip1-d")):
        return xa_be_a64_dproc2_word(1321220096, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-ins-s")):
        return xa_be_a64_v_copy_word(1308630016, 32, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-sha512h")):
        return xa_be_a64_dproc2_word(3462430720, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-sha512h2")):
        return xa_be_a64_dproc2_word(3462431744, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-sha512su1")):
        return xa_be_a64_dproc2_word(3462432768, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-sha512su0")):
        return xa_be_a64_dproc2_word(3468722176, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-rev64")):
        return xa_be_a64_dproc2_word(1310722048, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-eor3")):
        return xa_be_a64_dproc3_word(3456106496, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-bcax")):
        return xa_be_a64_dproc3_word(3458203648, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-rax1")):
        return xa_be_a64_dproc2_word(3462433792, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-xar")):
        return xa_be_a64_dproc2_sh_word(3464495104, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-rev32-h")):
        return xa_be_a64_dproc2_word(1851787264, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-shl-s4")):
        return xa_be_a64_dproc2_word((1325421568 | al_wrap(((32 + xa_be_a64_chk_u(a3, 31, "shl imm")) << 16))), a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-sri-s4")):
        return xa_be_a64_dproc2_word((1862288384 | al_wrap(((64 - xa_be_a64_chk_u(a3, 32, "sri imm")) << 16))), a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-zip1-s4")):
        return xa_be_a64_dproc2_word(1317025792, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-zip2-s4")):
        return xa_be_a64_dproc2_word(1317042176, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-zip2-d")):
        return xa_be_a64_dproc2_word(1321236480, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("adcs")):
        return xa_be_a64_dproc2_word(3120562176, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("adc")):
        return xa_be_a64_dproc2_word(2583691264, a1, a2, a3)
    else:
        return xa_be_a64_inst_word_pq(op, a1, a2, a3, a4)

# Extended integer NEON and binary16 conversion encodings.
# local
def xa_be_a64_inst_word_pq(op, a1, a2, a3, a4):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("v-uzp1-s4")):
        return xa_be_a64_dproc2_word(1317017600, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-rev64-s4")):
        return xa_be_a64_dproc2_word(1319110656, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-addp-s4")):
        return xa_be_a64_dproc2_word(1319156736, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-sdot-s4")):
        return xa_be_a64_dproc2_word(1317049344, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-umull-s2")):
        return xa_be_a64_dproc2_word(782286848, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-smull-s2")):
        return xa_be_a64_dproc2_word(245415936, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-smull-s4")):
        return xa_be_a64_dproc2_word(241221632, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-smull2-s4")):
        return xa_be_a64_dproc2_word(1314963456, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-smull-h8")):
        return xa_be_a64_dproc2_word(237027328, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-smull2-h8")):
        return xa_be_a64_dproc2_word(1310769152, a1, a2, a3)
    elif al_equal(__xar_case_k, sym("v-saddlp-s4")):
        return xa_be_a64_dproc2_word(1314924544, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("fcvt-sh")):
        return xa_be_a64_dproc2_word(518144000, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("fcvt-hs")):
        return xa_be_a64_dproc2_word(505659392, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-fcvtl-h")):
        return xa_be_a64_dproc2_word(237074432, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-fcvtl2-h")):
        return xa_be_a64_dproc2_word(1310816256, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-fcvtn-h")):
        return xa_be_a64_dproc2_word(237070336, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-fcvtn2-h")):
        return xa_be_a64_dproc2_word(1310812160, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-shll-s2")):
        return xa_be_a64_dproc2_word(782317568, a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-sshr")):
        return xa_be_a64_v_shr_word(251659264, a1, a2, a3, a4)
    elif al_equal(__xar_case_k, sym("v-shl-d2")):
        return xa_be_a64_dproc2_word((1329615872 | al_wrap((xa_be_a64_chk_u(a3, 63, "shl imm") << 16))), a1, a2, 0)
    elif al_equal(__xar_case_k, sym("v-shl-s2")):
        return xa_be_a64_dproc2_word((253776896 | al_wrap((xa_be_a64_chk_u(a3, 31, "shl imm") << 16))), a1, a2, 0)
    elif al_equal(__xar_case_k, sym("raw-u32")):
        return a1
    else:
        raise RuntimeError(("Unknown AArch64 opcode: " + str(op)))

# Split a 64-bit integer into its four 16-bit unsigned halfwords (hw0..hw3) for MOVZ/MOVN/MOVK synthesis.
def xa_be_a64_u64_chunks(n):
    w0 = (n % 65536)
    q0 = al_div((n - w0), 65536)
    w1 = (q0 % 65536)
    q1 = al_div((q0 - w1), 65536)
    w2 = (q1 % 65536)
    q2 = al_div((q1 - w2), 65536)
    w3 = (q2 % 65536)
    return [w0, w1, w2, w3]

# Count how many 16-bit chunks equal 0 or 0xffff to choose the shorter MOVZ vs MOVN immediate sequence.
def xa_be_a64_count_eq(xs: XaBeA64I64List, v: int, acc: int) -> int:
    if (xs is None):
        return acc
    else:
        return xa_be_a64_count_eq(tail(xs), v, (al_wrap((acc + 1)) if al_num_eq(head(xs), v) else acc))

# Emit minimal MOVZ/MOVN + MOVK instructions skipping all-zero (or all-one) 16-bit halfwords.
def xa_be_a64_emit_imm64_movk_loop(rd, chunks, hw, started, inv_p, acc):
    if (chunks is None):
        return acc
    else:
        w = head(chunks)
        skip = (al_bool(al_num_eq(w, 65535)) if al_truthy(inv_p) else al_bool(al_num_eq(w, 0)))
        if al_truthy(skip):
            return xa_be_a64_emit_imm64_movk_loop(rd, tail(chunks), al_wrap((hw + 1)), started, inv_p, acc)
        else:
            ins = ([sym("movk"), rd, w, hw] if al_truthy(started) else ([sym("movn"), rd, (w ^ 65535), hw] if al_truthy(inv_p) else [sym("movz"), rd, w, hw]))
            return xa_be_a64_emit_imm64_movk_loop(rd, tail(chunks), al_wrap((hw + 1)), True, inv_p, cons(ins, acc))

# Materialize any 64-bit constant into `rd` using fast fixnum MOVZ/MOVN, 1-word logical-immediate ORR when encodable,
# else the shortest MOVZ/MOVN + MOVK sequence.
def xa_be_a64_emit_imm64_onto(rd, val, acc):
    if ((val >= 0) and (val <= 65535)):
        return cons([sym("movz"), rd, val, 0], acc)
    elif ((val < 0) and (val >= -65536)):
        return cons([sym("movn"), rd, al_wrap((-1 - val)), 0], acc)
    else:
        cs = xa_be_a64_u64_chunks(val)
        n0 = xa_be_a64_count_eq(cs, 0, 0)
        nf = xa_be_a64_count_eq(cs, 65535, 0)
        if al_num_eq(n0, 4):
            return cons([sym("movz"), rd, 0, 0], acc)
        elif al_num_eq(nf, 4):
            return cons([sym("movn"), rd, 0, 0], acc)
        elif ((rd < 31) and (n0 < 3) and (nf < 3)):
            bm = xa_be_a64_encode_bitmask(val)
            if (not (bm is None)):
                return cons(
                    [(sym("orr-bm") if al_num_eq(nth(0, bm), 1) else sym("orr-bm0")), rd, 31, nth(1, bm), nth(2, bm)],
                    acc
                )
            elif (nf > n0):
                return xa_be_a64_emit_imm64_movk_loop(rd, cs, 0, None, True, acc)
            else:
                return xa_be_a64_emit_imm64_movk_loop(rd, cs, 0, None, None, acc)
        elif (nf > n0):
            return xa_be_a64_emit_imm64_movk_loop(rd, cs, 0, None, True, acc)
        else:
            return xa_be_a64_emit_imm64_movk_loop(rd, cs, 0, None, None, acc)

# Fast fixnum trailing-zero scanner for positive 32-bit masks (zero BigInt allocations).
def xa_be_a64_fx_ctz_shift(w, r):
    if al_num_eq((w & 1), 1):
        return cons(r, w)
    else:
        return xa_be_a64_fx_ctz_shift((w >> 1), al_wrap((r + 1)))

# Fast fixnum bit-length counter for all-ones positive fixnum `(1<<k)-1`.
def xa_be_a64_fx_ones_len(w, acc):
    if al_num_eq(w, 0):
        return acc
    else:
        return xa_be_a64_fx_ones_len((w >> 1), al_wrap((acc + 1)))

# Fast N=1 bitmask encoder for positive 32-bit integers (`0 < u < 2^32`) using pure fixnum ops.
def xa_be_a64_encode_bm_u32(u):
    p = xa_be_a64_fx_ctz_shift(u, 0)
    r = head(p)
    s = tail(p)
    if al_num_eq((s & al_wrap((s + 1))), 0):
        return [1, (al_wrap((64 - r)) & 63), al_wrap((xa_be_a64_fx_ones_len(s, 0) - 1))]
    else:
        return None

# Fast N=1 bitmask encoder for negative 32-bit integers (`-2^32 <= val <= -2`) via `inv = -1 - val`.
def xa_be_a64_encode_bm_neg32(val):
    inv = al_wrap((-1 - val))
    p = xa_be_a64_fx_ctz_shift(inv, 0)
    r0 = head(p)
    s0 = tail(p)
    if al_num_eq((s0 & al_wrap((s0 + 1))), 0):
        k0 = xa_be_a64_fx_ones_len(s0, 0)
        k = al_wrap((64 - k0))
        r = (al_wrap((r0 + k0)) & 63)
        return [1, (al_wrap((64 - r)) & 63), al_wrap((k - 1))]
    else:
        return None

# Bitmask encoder: returns (list n immr imms) for N=1 (64b) and N=0 (32/16/8/4/2b) or nil
# Find the lowest set bit position `r` and shifted remainder of a candidate bitmask pattern.
def xa_be_a64_bitmask_match_loop(w, r):
    if (r >= 64):
        return None
    else:
        lsb = (w % 2)
        next = al_div((w - lsb), 2)
        if al_num_eq(lsb, 1):
            return cons(r, w)
        else:
            return xa_be_a64_bitmask_match_loop(next, al_wrap((r + 1)))

# Verify that a shifted value consists solely of a contiguous run of 1-bits and return its length, or nil.
def xa_be_a64_count_ones_u64(w, acc):
    if al_equal(w, 0):
        return acc
    else:
        b = (w % 2)
        if al_num_eq(b, 0):
            return None
        else:
            return xa_be_a64_count_ones_u64(al_div((w - 1), 2), al_wrap((acc + 1)))

# Attempt ARMv8 N=0 repeating sub-element bitmask encoding (element width 2/4/8/16/32 bits).
def xa_be_a64_encode_bitmask_sub_one(u, esize, mode, mult):
    pat = (u % mode)
    if (al_num_eq(pat, 0) or al_num_eq(pat, al_wrap((mode - 1))) or (not al_equal(u, (pat * mult)))):
        return None
    else:
        emask = al_wrap((mode - 1))
        if al_num_eq((pat & 1), 0):
            m = xa_be_a64_bitmask_match_loop(pat, 0)
            r = head(m)
            k = xa_be_a64_count_ones_u64(tail(m), 0)
            if ((not (k is None)) and (k >= 1) and (k < esize)):
                return [
                    0,
                    (al_wrap((esize - r)) & al_wrap((esize - 1))),
                    al_wrap((al_wrap((64 - al_wrap((2 * esize)))) + al_wrap((k - 1))))
                ]
            else:
                return None
        else:
            inv_p = al_wrap((emask - pat))
            m = xa_be_a64_bitmask_match_loop(inv_p, 0)
            r0 = head(m)
            k0 = xa_be_a64_count_ones_u64(tail(m), 0)
            if ((not (k0 is None)) and (k0 >= 1) and (k0 < esize)):
                k = al_wrap((esize - k0))
                r = (al_wrap((r0 + k0)) & al_wrap((esize - 1)))
                return [
                    0,
                    (al_wrap((esize - r)) & al_wrap((esize - 1))),
                    al_wrap((al_wrap((64 - al_wrap((2 * esize)))) + al_wrap((k - 1))))
                ]
            else:
                return None

# Search ARMv8 sub-64-bit repeating element widths (32..2) for a valid N=0 logical immediate encoding.
def xa_be_a64_encode_bitmask_sub(u, esizes):
    if (esizes is None):
        return None
    else:
        e = head(esizes)
        mode = (lambda __xar_k: (4294967296 if al_equal(__xar_k, 32) else (65536 if al_equal(__xar_k, 16) else (256 if al_equal(__xar_k, 8) else (16 if al_equal(__xar_k, 4) else 4)))))(e)
        mult = (lambda __xar_k: (4294967297 if al_equal(__xar_k, 32) else (281479271743489 if al_equal(__xar_k, 16) else (72340172838076673 if al_equal(__xar_k, 8) else (1229782938247303441 if al_equal(__xar_k, 4) else 6148914691236517205)))))(e)
        hit = xa_be_a64_encode_bitmask_sub_one(u, e, mode, mult)
        if (not (hit is None)):
            return hit
        else:
            return xa_be_a64_encode_bitmask_sub(u, tail(esizes))

# Encode a 64-bit integer as an ARMv8 logical bitmask immediate `(N immr imms)` for AND/ORR/EOR/TST, or nil.
def xa_be_a64_encode_bitmask(val):
    if al_equal(val, 7):
        return [1, 0, 2]
    elif al_equal(val, -8):
        return [1, 61, 60]
    elif al_equal(val, 248):
        return [1, 61, 4]
    elif al_equal(val, 255):
        return [1, 0, 7]
    elif al_equal(val, 1):
        return [1, 0, 0]
    elif al_equal(val, 3):
        return [1, 0, 1]
    elif al_equal(val, 15):
        return [1, 0, 3]
    elif al_equal(val, 31):
        return [1, 0, 4]
    elif al_equal(val, 63):
        return [1, 0, 5]
    elif al_equal(val, 127):
        return [1, 0, 6]
    elif al_equal(val, 65535):
        return [1, 0, 15]
    elif al_equal(val, 4294967295):
        return [1, 0, 31]
    elif al_equal(val, -16):
        return [1, 60, 59]
    elif al_equal(val, -4096):
        return [1, 52, 51]
    elif (al_equal(val, 0) or al_equal(val, -1)):
        return None
    elif ((val > 0) and (val < 4294967296)):
        return xa_be_a64_encode_bm_u32(val)
    elif ((val < -1) and (val >= -4294967296)):
        return xa_be_a64_encode_bm_neg32(val)
    else:
        u = (val % 18446744073709551616)
        if (al_equal(u, 0) or al_equal(u, 18446744073709551615)):
            return None
        else:
            inv_u = (18446744073709551615 - u)
            lo1 = (u % 2)
            n1 = (
                (
                    lambda m:
                        (
                            lambda r:
                                (
                                    lambda k:
                                        (
                                            [1, (al_wrap((64 - r)) & 63), al_wrap((k - 1))]
                                            if ((not (k is None)) and (k >= 1) and (k <= 63))
                                            else None
                                        )
                                )(xa_be_a64_count_ones_u64(tail(m), 0))
                        )(head(m))
                )(xa_be_a64_bitmask_match_loop(u, 0))
                if al_num_eq(lo1, 0)
                else (
                    lambda m:
                        (
                            lambda r0:
                                (
                                    lambda k0:
                                        (
                                            (
                                                lambda k:
                                                    (lambda r: [1, (al_wrap((64 - r)) & 63), al_wrap((k - 1))])((al_wrap((r0 + k0)) % 64))
                                            )(al_wrap((64 - k0)))
                                            if ((not (k0 is None)) and (k0 >= 1) and (k0 <= 63))
                                            else None
                                        )
                                )(xa_be_a64_count_ones_u64(tail(m), 0))
                        )(head(m))
                )(xa_be_a64_bitmask_match_loop(inv_u, 0))
            )
            if (not (n1 is None)):
                return n1
            else:
                return xa_be_a64_encode_bitmask_sub(u, [32, 16, 8, 4, 2])

# Convert an N=1 bitmask opcode (`and-bm`/`orr-bm`/`eor-bm`/`tst-bm`) to its N=0 (`*-bm0`) variant.
def xa_be_a64_bm0_op(bm_op):
    __xar_case_k = bm_op
    if al_equal(__xar_case_k, sym("and-bm")):
        return sym("and-bm0")
    elif al_equal(__xar_case_k, sym("orr-bm")):
        return sym("orr-bm0")
    elif al_equal(__xar_case_k, sym("eor-bm")):
        return sym("eor-bm0")
    elif al_equal(__xar_case_k, sym("tst-bm")):
        return sym("tst-bm0")
    else:
        return bm_op

# Emit a single-instruction logical immediate when the mask encodes cleanly, else materialize via `tmp`.
def xa_be_a64_emit_bitm_op_onto(bm_op, rr_op, rd, rn, val, tmp, acc):
    bm = xa_be_a64_encode_bitmask(val)
    if (not (bm is None)):
        op = (bm_op if al_num_eq(nth(0, bm), 1) else xa_be_a64_bm0_op(bm_op))
        return cons([op, rd, rn, nth(1, bm), nth(2, bm)], acc)
    else:
        __th_1 = acc
        __th_2 = xa_be_a64_emit_imm64_onto(tmp, val, __th_1)
        return cons([rr_op, rd, rn, tmp], __th_2)

# Emit `rd = rn + off` using ADD/SUB imm12, shifted imm12 (<<12), 2-step 24-bit imm, or imm64 + ADD/ADD-EXT.
def xa_be_a64_emit_add_off_onto(rd, rn, off, tmp, acc):
    if al_equal(off, 0):
        if al_num_eq(rd, rn):
            return acc
        else:
            return cons([sym("mov-rr"), rd, rn], acc)
    elif ((off > 0) and (off <= 4095)):
        return cons([sym("add-i"), rd, rn, off], acc)
    elif ((off < 0) and (off >= -4095)):
        return cons([sym("sub-i"), rd, rn, (0 - off)], acc)
    elif ((off > 0) and (off <= 16773120) and al_num_eq((off % 4096), 0)):
        return cons([sym("add-i12"), rd, rn, al_div(off, 4096)], acc)
    elif ((off < 0) and (off >= -16773120) and al_num_eq(((0 - off) % 4096), 0)):
        return cons([sym("sub-i12"), rd, rn, al_div((0 - off), 4096)], acc)
    elif ((off > 0) and (off <= 16777215)):
        hi = al_div(off, 4096)
        lo = (off & 4095)
        __th_1 = acc
        __th_2 = cons([sym("add-i12"), rd, rn, hi], __th_1)
        return cons([sym("add-i"), rd, rd, lo], __th_2)
    elif ((off < 0) and (off >= -16777215)):
        a = (0 - off)
        hi = al_div(a, 4096)
        lo = (a & 4095)
        __th_1 = acc
        __th_2 = cons([sym("sub-i12"), rd, rn, hi], __th_1)
        return cons([sym("sub-i"), rd, rd, lo], __th_2)
    else:
        treg = (tmp if (al_num_eq(rd, rn) or al_num_eq(rd, 31)) else rd)
        __th_1 = acc
        __th_2 = xa_be_a64_emit_imm64_onto(treg, off, __th_1)
        return cons(
            [(sym("add-ext") if (al_num_eq(rd, 31) or al_num_eq(rn, 31)) else sym("add-r")), rd, rn, treg],
            __th_2
        )

# Smart load/store with arbitrary offset:
# `width-kind`: 'x 'w 'sw 'h 'sh 'b 'sb 'd 's 'q
# Map a width-kind symbol (`x/w/sw/h/sh/b/sb/d/s/q`) to its unscaled LDUR* mnemonic.
def xa_be_a64_ld_unscaled_op(wk):
    __xar_case_k = wk
    if al_equal(__xar_case_k, sym("x")):
        return sym("ldur-x")
    elif al_equal(__xar_case_k, sym("w")):
        return sym("ldur-w")
    elif al_equal(__xar_case_k, sym("sw")):
        return sym("ldursw-x")
    elif al_equal(__xar_case_k, sym("h")):
        return sym("ldur-h")
    elif al_equal(__xar_case_k, sym("sh")):
        return sym("ldursh-x")
    elif al_equal(__xar_case_k, sym("b")):
        return sym("ldur-b")
    elif al_equal(__xar_case_k, sym("sb")):
        return sym("ldursb-x")
    elif al_equal(__xar_case_k, sym("d")):
        return sym("ldur-d")
    elif al_equal(__xar_case_k, sym("s")):
        return sym("ldur-s")
    elif al_equal(__xar_case_k, sym("q")):
        return sym("ldur-q")
    else:
        return sym("ldur-x")

# Map a width-kind symbol (`x/w/h/b/d/s/q`) to its unscaled STUR* mnemonic.
def xa_be_a64_st_unscaled_op(wk):
    __xar_case_k = wk
    if al_equal(__xar_case_k, sym("x")):
        return sym("stur-x")
    elif al_equal(__xar_case_k, sym("w")):
        return sym("stur-w")
    elif al_equal(__xar_case_k, sym("h")):
        return sym("stur-h")
    elif al_equal(__xar_case_k, sym("b")):
        return sym("stur-b")
    elif al_equal(__xar_case_k, sym("d")):
        return sym("stur-d")
    elif al_equal(__xar_case_k, sym("s")):
        return sym("stur-s")
    elif al_equal(__xar_case_k, sym("q")):
        return sym("stur-q")
    else:
        return sym("stur-x")

# Map a width-kind symbol (`x/w/sw/h/sh/b/sb/d/s/q`) to its scaled unsigned-offset LDR* mnemonic.
def xa_be_a64_ld_scaled_op(wk):
    __xar_case_k = wk
    if al_equal(__xar_case_k, sym("x")):
        return sym("ldr-x")
    elif al_equal(__xar_case_k, sym("w")):
        return sym("ldr-w")
    elif al_equal(__xar_case_k, sym("sw")):
        return sym("ldrsw-x")
    elif al_equal(__xar_case_k, sym("h")):
        return sym("ldr-h")
    elif al_equal(__xar_case_k, sym("sh")):
        return sym("ldrsh-x")
    elif al_equal(__xar_case_k, sym("b")):
        return sym("ldr-b")
    elif al_equal(__xar_case_k, sym("sb")):
        return sym("ldrsb-x")
    elif al_equal(__xar_case_k, sym("d")):
        return sym("ldr-d")
    elif al_equal(__xar_case_k, sym("s")):
        return sym("ldr-s")
    elif al_equal(__xar_case_k, sym("q")):
        return sym("ldr-q")
    else:
        return sym("ldr-x")

# Map a width-kind symbol (`x/w/h/b/d/s/q`) to its scaled unsigned-offset STR* mnemonic.
def xa_be_a64_st_scaled_op(wk):
    __xar_case_k = wk
    if al_equal(__xar_case_k, sym("x")):
        return sym("str-x")
    elif al_equal(__xar_case_k, sym("w")):
        return sym("str-w")
    elif al_equal(__xar_case_k, sym("h")):
        return sym("str-h")
    elif al_equal(__xar_case_k, sym("b")):
        return sym("str-b")
    elif al_equal(__xar_case_k, sym("d")):
        return sym("str-d")
    elif al_equal(__xar_case_k, sym("s")):
        return sym("str-s")
    elif al_equal(__xar_case_k, sym("q")):
        return sym("str-q")
    else:
        return sym("str-x")

# Return the natural byte alignment/scale (1, 2, 4, 8, or 16) for a load/store width-kind.
def xa_be_a64_wk_scale(wk):
    __xar_case_k = wk
    if al_equal(__xar_case_k, sym("x")) or al_equal(__xar_case_k, sym("d")):
        return 8
    elif al_equal(__xar_case_k, sym("w")) or al_equal(__xar_case_k, sym("sw")) or al_equal(__xar_case_k, sym("s")):
        return 4
    elif al_equal(__xar_case_k, sym("h")) or al_equal(__xar_case_k, sym("sh")):
        return 2
    elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("sb")):
        return 1
    elif al_equal(__xar_case_k, sym("q")):
        return 16
    else:
        return 8

# Test whether an offset fits directly in either LDUR/STUR simm9 [-256, 255] or scaled imm12.
def xa_be_a64_off_direct_p(off, scale):
    return (
        (al_bool((off >= -256)) and al_bool((off <= 255))) or
        (al_bool((off >= 0)) and (al_bool((off <= (4095 * scale))) and al_equal((off % scale), 0)))
    )

# Emit a load from `[rn + off]` using LDUR/LDR, 2-insn `add-i12/sub-i12 + mem` for 24-bit offsets, else addr + LDR.
def xa_be_a64_emit_load_off_onto(wk, rt, rn, off, tmp_hint, acc):
    scale = xa_be_a64_wk_scale(wk)
    if ((off >= -256) and (off <= 255)):
        return cons([xa_be_a64_ld_unscaled_op(wk), rt, rn, off], acc)
    elif ((off >= 0) and (off <= (4095 * scale)) and al_equal((off % scale), 0)):
        return cons([xa_be_a64_ld_scaled_op(wk), rt, rn, off], acc)
    else:
        is_fp = (al_eq(wk, sym("d")) or (al_eq(wk, sym("s")) or al_eq(wk, sym("q"))))
        areg = ((rt if ((rt >= 0) and (rt <= 30) and (not al_num_eq(rt, rn))) else tmp_hint) if (not al_truthy(is_fp)) else tmp_hint)
        if ((off > 0) and (off <= 16777215)):
            hi = al_div(off, 4096)
            lo = (off & 4095)
            if al_num_eq((lo % scale), 0):
                __th_1 = acc
                __th_2 = cons([sym("add-i12"), areg, rn, hi], __th_1)
                return cons([xa_be_a64_ld_scaled_op(wk), rt, areg, lo], __th_2)
            elif (lo <= 255):
                __th_1 = acc
                __th_2 = cons([sym("add-i12"), areg, rn, hi], __th_1)
                return cons([xa_be_a64_ld_unscaled_op(wk), rt, areg, lo], __th_2)
            else:
                acc1 = xa_be_a64_emit_add_off_onto(areg, rn, off, (16 if al_num_eq(areg, 17) else 17), acc)
                return cons([xa_be_a64_ld_scaled_op(wk), rt, areg, 0], acc1)
        elif ((off < -256) and
            (off >= -16777215) and
            (al_div((0 - off), 4096) > 0) and
            (((0 - off) & 4095) <= 256)):
            a = (0 - off)
            hi = al_div(a, 4096)
            lo = (a & 4095)
            __th_1 = acc
            __th_2 = cons([sym("sub-i12"), areg, rn, hi], __th_1)
            return cons([xa_be_a64_ld_unscaled_op(wk), rt, areg, al_wrap((0 - lo))], __th_2)
        else:
            acc1 = xa_be_a64_emit_add_off_onto(areg, rn, off, (16 if al_num_eq(areg, 17) else 17), acc)
            return cons([xa_be_a64_ld_scaled_op(wk), rt, areg, 0], acc1)

# Emit a store to `[rn + off]` using STUR/STR, 2-insn `add-i12/sub-i12 + mem` for 24-bit offsets, else addr + STR
# (preserving live `rt`/`rn` and adjusting `off` by +16 if an emergency stack push is needed when `rn == sp`).
def xa_be_a64_emit_store_off_onto(wk, rt, rn, off, tmp_hint, acc):
    scale = xa_be_a64_wk_scale(wk)
    if ((off >= -256) and (off <= 255)):
        return cons([xa_be_a64_st_unscaled_op(wk), rt, rn, off], acc)
    elif ((off >= 0) and (off <= (4095 * scale)) and al_equal((off % scale), 0)):
        return cons([xa_be_a64_st_scaled_op(wk), rt, rn, off], acc)
    else:
        is_fp = (al_eq(wk, sym("d")) or (al_eq(wk, sym("s")) or al_eq(wk, sym("q"))))
        cand = (
            (16 if al_num_eq(tmp_hint, 17) else 17)
            if ((not al_truthy(is_fp)) and al_num_eq(tmp_hint, rt))
            else tmp_hint
        )
        areg = ((16 if al_num_eq(cand, 17) else 17) if al_num_eq(cand, rn) else cand)
        if (((not al_truthy(is_fp)) and al_num_eq(areg, rt)) or al_num_eq(areg, rn)):
            sreg = (15 if ((not al_num_eq(rt, 15)) and (not al_num_eq(rn, 15))) else (14 if ((not al_num_eq(rt, 14)) and (not al_num_eq(rn, 14))) else 13))
            __th_1 = acc
            __th_2 = cons([sym("sub-i"), 31, 31, 16], __th_1)
            __th_3 = cons([sym("str-x"), sreg, 31, 0], __th_2)
            __th_4 = xa_be_a64_emit_add_off_onto(sreg, rn, (al_wrap((off + 16)) if al_num_eq(rn, 31) else off), sreg, __th_3)
            __th_5 = cons([xa_be_a64_st_scaled_op(wk), rt, sreg, 0], __th_4)
            __th_6 = cons([sym("ldr-x"), sreg, 31, 0], __th_5)
            return cons([sym("add-i"), 31, 31, 16], __th_6)
        elif ((off > 0) and (off <= 16777215)):
            hi = al_div(off, 4096)
            lo = (off & 4095)
            if al_num_eq((lo % scale), 0):
                __th_1 = acc
                __th_2 = cons([sym("add-i12"), areg, rn, hi], __th_1)
                return cons([xa_be_a64_st_scaled_op(wk), rt, areg, lo], __th_2)
            elif (lo <= 255):
                __th_1 = acc
                __th_2 = cons([sym("add-i12"), areg, rn, hi], __th_1)
                return cons([xa_be_a64_st_unscaled_op(wk), rt, areg, lo], __th_2)
            else:
                acc1 = xa_be_a64_emit_add_off_onto(areg, rn, off, (16 if al_num_eq(areg, 17) else 17), acc)
                return cons([xa_be_a64_st_scaled_op(wk), rt, areg, 0], acc1)
        elif ((off < -256) and
            (off >= -16777215) and
            (al_div((0 - off), 4096) > 0) and
            (((0 - off) & 4095) <= 256)):
            a = (0 - off)
            hi = al_div(a, 4096)
            lo = (a & 4095)
            __th_1 = acc
            __th_2 = cons([sym("sub-i12"), areg, rn, hi], __th_1)
            return cons([xa_be_a64_st_unscaled_op(wk), rt, areg, al_wrap((0 - lo))], __th_2)
        else:
            acc1 = xa_be_a64_emit_add_off_onto(areg, rn, off, (16 if al_num_eq(areg, 17) else 17), acc)
            return cons([xa_be_a64_st_scaled_op(wk), rt, areg, 0], acc1)

# Compute the byte padding needed to advance `pos` to the next multiple of power-of-2 `align` (or general `align`).
def xa_be_a64_align_pad(pos, align):
    rem = (
        (pos & al_wrap((align - 1)))
        if al_num_eq((align & al_wrap((align - 1))), 0)
        else (pos % align)
    )
    if al_num_eq(rem, 0):
        return 0
    else:
        return al_wrap((align - rem))

# Test whether an assembler form is a data/directive item rather than an executable instruction.
def xa_be_a64_data_form_p(op):
    return (
        al_eq(op, sym("lbl")) or
        (
            al_eq(op, sym("align8")) or
            (
                al_eq(op, sym("align16")) or
                (
                    al_eq(op, sym("align32")) or
                    (
                        al_eq(op, sym("u64")) or
                        (
                            al_eq(op, sym("u64-lbl")) or
                            (al_eq(op, sym("addr")) or (al_eq(op, sym("bytes")) or al_eq(op, sym("zeros"))))
                        )
                    )
                )
            )
        )
    )

# Push `n` AArch64 `nop` (`0xd503201f`) 4-byte chunks onto `acc` (in reverse order).
# local
def xa_be_a64_push_nops_enc(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_be_a64_push_nops_enc(al_wrap((n - 1)), cons(xa_pk_u32(3573751839), acc))

# Bind queued label names to a virtual address and code/data flag, rejecting duplicate definitions.
def xa_be_a64_bind_pending(pending, vaddr, code_p, lbls):
    if (pending is None):
        return lbls
    else:
        nm = head(pending)
        if (nm in lbls):
            raise RuntimeError(("Duplicate AArch64 label: " + str(nm)))
        else:
            return xa_be_a64_bind_pending(tail(pending), vaddr, code_p, map_put(lbls, nm, cons(vaddr, code_p)))

# Return the encoded byte length of one AArch64 instruction, far-branch pair (8B), or data directive.
def xa_be_a64_form_size(form, pos):
    op = head(form)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")):
        return 0
    elif al_equal(__xar_case_k, sym("align8")):
        return xa_be_a64_align_pad(pos, 8)
    elif al_equal(__xar_case_k, sym("align16")):
        return xa_be_a64_align_pad(pos, 16)
    elif al_equal(__xar_case_k, sym("align32")):
        return xa_be_a64_align_pad(pos, 32)
    elif al_equal(__xar_case_k, sym("u64")) or al_equal(__xar_case_k, sym("u64-lbl")) or al_equal(__xar_case_k, sym("addr")):
        return 8
    elif al_equal(__xar_case_k, sym("bytes")):
        return al_len(nth(1, form))
    elif al_equal(__xar_case_k, sym("zeros")):
        cnt = nth(1, form)
        if (cnt > 0):
            return cnt
        else:
            return 0
    elif al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("adr-str-x")) or al_equal(__xar_case_k, sym("adrp-lbl")) or al_equal(__xar_case_k, sym("adrp-add-lbl")) or al_equal(__xar_case_k, sym("adrp-ldr-lbl")) or al_equal(__xar_case_k, sym("adrp-str-lbl")) or al_equal(__xar_case_k, sym("adr-ldr-w")) or al_equal(__xar_case_k, sym("adr-ldr-h")) or al_equal(__xar_case_k, sym("adr-ldr-b")) or al_equal(__xar_case_k, sym("adr-str-w")) or al_equal(__xar_case_k, sym("adr-str-h")) or al_equal(__xar_case_k, sym("adr-str-b")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")):
        return 8
    elif al_equal(__xar_case_k, sym("qs-chk")):
        return 12
    else:
        return 4

# Pass-1 layout walk assigning virtual addresses to all labels and checking 4-byte instruction alignment.
def xa_be_a64_layout_loop(forms, pos, vbase, pending, lbls):
    if (forms is None):
        return cons(
            pos,
            (lbls if (pending is None) else xa_be_a64_bind_pending(pending, (vbase + pos), None, lbls))
        )
    else:
        form = head(forms)
        op = head(form)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            return xa_be_a64_layout_loop(tail(forms), pos, vbase, cons(head(tail(form)), pending), lbls)
        elif al_equal(__xar_case_k, sym("align8")) or al_equal(__xar_case_k, sym("align16")) or al_equal(__xar_case_k, sym("align32")):
            pad = xa_be_a64_align_pad(pos, (32 if al_eq(op, sym("align32")) else (16 if al_eq(op, sym("align16")) else 8)))
            return xa_be_a64_layout_loop(tail(forms), al_wrap((pos + pad)), vbase, pending, lbls)
        elif al_equal(__xar_case_k, sym("u64")) or al_equal(__xar_case_k, sym("u64-lbl")) or al_equal(__xar_case_k, sym("addr")) or al_equal(__xar_case_k, sym("bytes")) or al_equal(__xar_case_k, sym("zeros")):
            sz = xa_be_a64_form_size(form, pos)
            return xa_be_a64_layout_loop(tail(forms), al_wrap((pos + sz)), vbase, None, (lbls if (pending is None) else xa_be_a64_bind_pending(pending, (vbase + pos), None, lbls)))
        else:
            if (not al_num_eq((pos & 3), 0)):
                raise RuntimeError(("Unaligned AArch64 instruction at " + str(pos)))
            else:
                sz = (lambda __xar_k: (8 if al_equal(__xar_k, sym("adr-lbl")) or al_equal(__xar_k, sym("adr-lbl-add")) or al_equal(__xar_k, sym("adr-ldr-x")) or al_equal(__xar_k, sym("adr-str-x")) or al_equal(__xar_k, sym("adrp-lbl")) or al_equal(__xar_k, sym("adrp-add-lbl")) or al_equal(__xar_k, sym("adrp-ldr-lbl")) or al_equal(__xar_k, sym("adrp-str-lbl")) or al_equal(__xar_k, sym("adr-ldr-w")) or al_equal(__xar_k, sym("adr-ldr-h")) or al_equal(__xar_k, sym("adr-ldr-b")) or al_equal(__xar_k, sym("adr-str-w")) or al_equal(__xar_k, sym("adr-str-h")) or al_equal(__xar_k, sym("adr-str-b")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz-far")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz-far")) else 4))(op)
                return xa_be_a64_layout_loop(tail(forms), al_wrap((pos + sz)), vbase, None, (lbls if (pending is None) else xa_be_a64_bind_pending(pending, (vbase + pos), True, lbls)))

# Rewrite out-of-range conditional branches (`bcond`/`cbz`/`cbnz` > ±1 MiB, `tbz`/`tbnz` > ±32 KiB) to `*-far`.
def xa_be_a64_widen_bcond_loop(forms, pos, vbase, lbls, changed, acc):
    if (forms is None):
        return cons(changed, reverse(acc))
    else:
        form = head(forms)
        op = head(form)
        sz = xa_be_a64_form_size(form, pos)
        if (al_eq(op, sym("bcond")) or al_eq(op, sym("cbz")) or al_eq(op, sym("cbnz"))):
            tgt = xa_be_a64_lookup_lbl(nth(2, form), lbls, True)
            delta = (tgt - (vbase + pos))
            if ((delta < -1048576) or (delta >= 1048576)):
                far_op = (lambda __xar_k: (sym("bcond-far") if al_equal(__xar_k, sym("bcond")) else (sym("cbz-far") if al_equal(__xar_k, sym("cbz")) else sym("cbnz-far"))))(op)
                return xa_be_a64_widen_bcond_loop(tail(forms), (pos + sz), vbase, lbls, True, cons([far_op, nth(1, form), nth(2, form)], acc))
            else:
                return xa_be_a64_widen_bcond_loop(tail(forms), (pos + sz), vbase, lbls, changed, cons(form, acc))
        elif (al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz"))):
            tgt = xa_be_a64_lookup_lbl(nth(3, form), lbls, True)
            delta = (tgt - (vbase + pos))
            if ((delta < -32768) or (delta >= 32768)):
                far_op = (sym("tbz-far") if al_eq(op, sym("tbz")) else sym("tbnz-far"))
                return xa_be_a64_widen_bcond_loop(tail(forms), (pos + sz), vbase, lbls, True, cons([far_op, nth(1, form), nth(2, form), nth(3, form)], acc))
            else:
                return xa_be_a64_widen_bcond_loop(tail(forms), (pos + sz), vbase, lbls, changed, cons(form, acc))
        else:
            return xa_be_a64_widen_bcond_loop(tail(forms), (pos + sz), vbase, lbls, changed, cons(form, acc))

# Fast check for any `tbz`/`tbnz` exceeding ±32 KiB when total code span is between 32 KiB and 1 MiB.
def xa_be_a64_has_oob_tbz_p(forms, pos, vbase, lbls):
    if (forms is None):
        return None
    else:
        form = head(forms)
        op = head(form)
        sz = xa_be_a64_form_size(form, pos)
        if ((al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz"))) and
            al_truthy((
                lambda delta:
                    (al_bool((delta < -32768)) or al_bool((delta >= 32768)))
            )((xa_be_a64_lookup_lbl(nth(3, form), lbls, True) - (vbase + pos))))):
            return True
        else:
            return xa_be_a64_has_oob_tbz_p(tail(forms), (pos + sz), vbase, lbls)

# Iterate layout and conditional-branch widening until all branch displacements fit their instruction ranges.
def xa_be_a64_layout_code_fixpoint(forms, start_pos, vbase):
    lay = xa_be_a64_layout_loop(forms, start_pos, vbase, None, {})
    span = (head(lay) - start_pos)
    if (span < 32768):
        return [head(lay), tail(lay), forms]
    elif ((span < 1048576) and
        (not al_truthy(xa_be_a64_has_oob_tbz_p(forms, start_pos, vbase, tail(lay))))):
        return [head(lay), tail(lay), forms]
    else:
        wr = xa_be_a64_widen_bcond_loop(forms, start_pos, vbase, tail(lay), None, None)
        if al_truthy(head(wr)):
            return xa_be_a64_layout_code_fixpoint(tail(wr), start_pos, vbase)
        else:
            return [head(lay), tail(lay), forms]

# Pass-2 encoder converting laid-out code (`code-p = t`) or data (`code-p = nil`) forms into little-endian chunks.
# Emits AArch64 `nop` (`0xd503201f`) padding for `align32` in code, and zero bytes in data.
def xa_be_a64_encode_loop_ex(forms, pos, vbase, lbls, code_p, acc):
    if (forms is None):
        return acc
    else:
        form = head(forms)
        op = head(form)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            return xa_be_a64_encode_loop_ex(tail(forms), pos, vbase, lbls, code_p, acc)
        elif al_equal(__xar_case_k, sym("align8")) or al_equal(__xar_case_k, sym("align16")) or al_equal(__xar_case_k, sym("align32")):
            pad = xa_be_a64_align_pad(pos, (32 if al_eq(op, sym("align32")) else (16 if al_eq(op, sym("align16")) else 8)))
            return xa_be_a64_encode_loop_ex(tail(forms), (pos + pad), vbase, lbls, code_p, (
                xa_be_a64_push_nops_enc((pad >> 2), acc)
                if (al_truthy(code_p) and al_eq(op, sym("align32")) and al_num_eq((pad & 3), 0))
                else xa_push_zeros_raw(pad, acc)
            ))
        elif al_equal(__xar_case_k, sym("zeros")):
            cnt = nth(1, form)
            if (cnt > 0):
                return xa_be_a64_encode_loop_ex(tail(forms), (pos + cnt), vbase, lbls, code_p, xa_push_zeros_raw(cnt, acc))
            else:
                return xa_be_a64_encode_loop_ex(tail(forms), pos, vbase, lbls, code_p, acc)
        elif al_equal(__xar_case_k, sym("bytes")):
            s = nth(1, form)
            return xa_be_a64_encode_loop_ex(tail(forms), (pos + al_len(s)), vbase, lbls, code_p, xa_push_ascii_raw(s, acc))
        elif al_equal(__xar_case_k, sym("u64")):
            return xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, xa_push_u64_raw(nth(1, form), acc))
        elif al_equal(__xar_case_k, sym("u64-lbl")) or al_equal(__xar_case_k, sym("addr")):
            tgt = xa_be_a64_lookup_lbl(nth(1, form), lbls, None)
            addend = (nth(2, form) if (xa_list_len(form) >= 3) else 0)
            return xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, xa_push_u64_raw((tgt + addend), acc))
        elif al_equal(__xar_case_k, sym("adr-lbl")):
            ws = xa_be_a64_adrp_words(nth(1, form), nth(2, form), (vbase + pos), lbls)
            return xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        elif al_equal(__xar_case_k, sym("adr-lbl-add")):
            ws = xa_be_a64_adrp_add_words(nth(1, form), nth(2, form), nth(3, form), (vbase + pos), lbls)
            return xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        elif al_equal(__xar_case_k, sym("adr-ldr-x")):
            ws = xa_be_a64_adrp_ldr_words(nth(1, form), nth(2, form), (vbase + pos), lbls)
            return xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        elif al_equal(__xar_case_k, sym("adr-str-x")):
            ws = xa_be_a64_adrp_str_words(nth(1, form), nth(2, form), nth(3, form), (vbase + pos), lbls)
            return xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        elif al_equal(__xar_case_k, sym("bcond-far")):
            ws = xa_be_a64_bcond_far_words(nth(1, form), nth(2, form), (vbase + pos), lbls)
            return xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        elif al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")):
            ws = xa_be_a64_cbz_far_words(al_eq(op, sym("cbnz-far")), nth(1, form), nth(2, form), (vbase + pos), lbls)
            return xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        elif al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")):
            ws = xa_be_a64_tbz_far_words(al_eq(op, sym("tbnz-far")), nth(1, form), nth(2, form), nth(3, form), (vbase + pos), lbls)
            return xa_be_a64_encode_loop_ex(tail(forms), (pos + 8), vbase, lbls, code_p, cons(xa_pk_u32(tail(ws)), cons(xa_pk_u32(head(ws)), acc)))
        else:
            w = xa_be_a64_inst_word(form, (vbase + pos), lbls)
            return xa_be_a64_encode_loop_ex(tail(forms), (pos + 4), vbase, lbls, code_p, cons(xa_pk_u32(w), acc))

# Pass-2 code encoder converting laid-out code forms into packed little-endian byte chunks.
def xa_be_a64_encode_loop(forms, pos, vbase, lbls, acc):
    return xa_be_a64_encode_loop_ex(forms, pos, vbase, lbls, True, acc)

# Emit the 64-byte ELF64 executable header for Linux AArch64 (`e_machine = EM_AARCH64 = 183`).
def xa_be_a64_push_ehdr(entry, phnum, acc):
    __th_1 = acc
    __th_2 = cons(xa_pk4(127, 69, 76, 70), __th_1)
    __th_3 = cons(xa_pk4(2, 1, 1, 0), __th_2)
    __th_4 = cons(-8, __th_3)
    __th_5 = cons(xa_pk4(2, 0, 183, 0), __th_4)
    __th_6 = cons(xa_pk4(1, 0, 0, 0), __th_5)
    __th_7 = xa_push_u64_raw(entry, __th_6)
    __th_8 = xa_push_u64_raw(64, __th_7)
    __th_9 = cons(-12, __th_8)
    __th_10 = cons(xa_pk4(64, 0, 56, 0), __th_9)
    __th_11 = cons(xa_pk_u32(phnum), __th_10)
    return cons(-4, __th_11)

# Emit one 56-byte `PT_LOAD` ELF64 program header describing an RX code or RW data+bss segment.
def xa_be_a64_push_phdr(flags, off, vaddr, filesz, memsz, align, acc):
    __th_1 = acc
    __th_2 = cons(xa_pk_u32(1), __th_1)
    __th_3 = cons(xa_pk_u32(flags), __th_2)
    __th_4 = xa_push_u64_raw(off, __th_3)
    __th_5 = xa_push_u64_raw(vaddr, __th_4)
    __th_6 = xa_push_u64_raw(vaddr, __th_5)
    __th_7 = xa_push_u64_raw(filesz, __th_6)
    __th_8 = xa_push_u64_raw(memsz, __th_7)
    return xa_push_u64_raw(align, __th_8)

# File offset and virtual address of the RW data segment behind `code-end` code bytes, as (offset . vaddr). The
# offset is only 16-byte aligned, so no zero padding fills the file up to a 64 KiB boundary; the address keeps
# it congruent modulo the 64 KiB maximum page size and starts past the code segment's last 64 KiB page, so
# 4/16/64 KiB page kernels and qemu-aarch64 map the two segments without overlap.
def xa_be_a64_data_seg_layout(code_end: int, vbase: int):
    off = xa_be_a64_align_up(code_end, 16)
    return cons(off, ((vbase + xa_be_a64_align_up(code_end, 65536)) + (off & 65535)))

# Two-segment static Linux AArch64 ELF64 writer:
# Segment 0 (RX): ELF header + 2 Phdrs (176B) + 16B zero pad (32B aligned, 0x4000c0) + code-forms
# Segment 1 (RW): data-forms + bss, unpadded in the file and 64 KiB page-congruent in memory
def xa_be_a64_emit_elf(code_forms, data_forms, bss_size):
    vbase = 4194304
    code_off = xa_elf_code_off()
    cinfo = xa_be_a64_layout_code_fixpoint(code_forms, code_off, vbase)
    code_end = nth(0, cinfo)
    tbl1 = nth(1, cinfo)
    wcode = nth(2, cinfo)
    dseg = xa_be_a64_data_seg_layout(code_end, vbase)
    data_off = head(dseg)
    data_vaddr = tail(dseg)
    dlay = xa_be_a64_layout_loop(data_forms, 0, data_vaddr, None, tbl1)
    data_sz = head(dlay)
    tbl2 = tail(dlay)
    bss_pad = xa_be_a64_align_pad(data_sz, 8)
    bss_vaddr = ((data_vaddr + data_sz) + bss_pad)
    tbl3 = map_put(tbl2, "xa_bss_base", cons(bss_vaddr, None))
    entry = xa_be_a64_lookup_lbl("_start", tbl3, True)
    dmemsz = ((data_sz + bss_pad) + bss_size)
    r0 = xa_be_a64_push_ehdr(entry, 2, None)
    r1 = xa_be_a64_push_phdr(5, 0, vbase, code_end, code_end, 65536, r0)
    r2 = xa_be_a64_push_phdr(6, data_off, data_vaddr, data_sz, dmemsz, 65536, r1)
    r2p = xa_push_zeros_raw(xa_elf_hdr_pad(code_off, 176), r2)
    r3 = xa_be_a64_encode_loop(wcode, code_off, vbase, tbl3, r2p)
    gap = (data_off - code_end)
    r4 = xa_push_zeros_raw(gap, r3)
    r5 = xa_be_a64_encode_loop_ex(data_forms, 0, data_vaddr, tbl3, None, r4)
    tot_bytes = (data_off + data_sz)
    return cons(tot_bytes, reverse(r5))

# Push one packed instruction word onto the reversed chunk list shared with the x86-64 encoder.
# local
def xa_be_a64_obj_push_u32(w, acc):
    return cons(xa_pk_u32(w), acc)

# Keep the existing modulo-2^64 encoding of arbitrary integer data words.
# local
def xa_be_a64_obj_push_u64(v, acc):
    u = ((v + 18446744073709551616) if (v < 0) else v)
    lo = (u % 4294967296)
    hi = (al_div(u, 4294967296) % 4294967296)
    return xa_be_a64_obj_push_u32(hi, xa_be_a64_obj_push_u32(lo, acc))

# Query an option from an opts map or alist, returning `default` when absent.
def xa_be_a64_obj_opt(opts, key, default):
    if (opts is None):
        return default
    elif pairp(opts):
        h = head(opts)
        if (pairp(h) and (al_equal(head(h), key) or al_equal(str(head(h)), str(key)))):
            return tail(h)
        else:
            return xa_be_a64_obj_opt(tail(opts), key, default)
    else:
        v = opts.get(key)
        if (v is None):
            return default
        else:
            return v

# Build a name -> t membership map from a list of external symbol name strings.
def xa_be_a64_obj_ext_set(exts, m):
    if (exts is None):
        return m
    else:
        return xa_be_a64_obj_ext_set(tail(exts), map_put(m, head(exts), True))

# Build a name -> offset map for extra .bss labels supplied via opts.
def xa_be_a64_obj_bss_map(pairs, m):
    if (pairs is None):
        return m
    else:
        p = head(pairs)
        return xa_be_a64_obj_bss_map(tail(pairs), map_put(m, head(p), tail(p)))

# Classify a symbolic relocation target into its section/binding kind (text, data, bss, or ext).
def xa_be_a64_obj_sym_kind(name, text_lbls, data_lbls, bss_lbls, ext_set):
    if ((not (text_lbls is None)) and (name in text_lbls)):
        return sym("text")
    elif ((not (data_lbls is None)) and (name in data_lbls)):
        return sym("data")
    elif ((not (bss_lbls is None)) and (name in bss_lbls)):
        return sym("bss")
    elif ((not (ext_set is None)) and (name in ext_set)):
        return sym("ext")
    else:
        raise RuntimeError(("xa-be-a64-emit-obj-bundle: unresolved symbol: " + str(name)))

# Select the AArch64 scaled LDR/STR base opcode and relocation kind for a bit width (8, 16, 32, or 64).
def xa_be_a64_obj_ldst_info(is_store, width):
    __xar_case_k = width
    if al_equal(__xar_case_k, 64):
        return cons((4177526784 if al_truthy(is_store) else 4181721088), sym("a64-ldst64-lo12"))
    elif al_equal(__xar_case_k, 32):
        return cons((3103784960 if al_truthy(is_store) else 3107979264), sym("a64-ldst32-lo12"))
    elif al_equal(__xar_case_k, 16):
        return cons((2030043136 if al_truthy(is_store) else 2034237440), sym("a64-ldst16-lo12"))
    elif al_equal(__xar_case_k, 8):
        return cons((956301312 if al_truthy(is_store) else 960495616), sym("a64-ldst8-lo12"))
    else:
        raise RuntimeError(("xa-be-a64-emit-obj-bundle: unsupported ldst width: " + str(width)))

# Collect ordered label definitions from a code or data form list into ObjBundle local-def records.
def xa_be_a64_obj_collect_defs(forms, sec, lbls, kind, seen, acc):
    if (forms is None):
        return reverse(acc)
    else:
        form = head(forms)
        if (pairp(form) and al_eq(head(form), sym("lbl"))):
            nm = nth(1, form)
            if ((not stringp(nm)) or (nm in seen)):
                return xa_be_a64_obj_collect_defs(tail(forms), sec, lbls, kind, seen, acc)
            else:
                info = lbls.get(nm)
                off = (head(info) if pairp(info) else info)
                return xa_be_a64_obj_collect_defs(tail(forms), sec, lbls, kind, map_put(seen, nm, True), cons(xa_obj_mk_sym(nm, sec, off, 0, kind), acc))
        else:
            return xa_be_a64_obj_collect_defs(tail(forms), sec, lbls, kind, seen, acc)

# Collect .bss local-def records from (name . off) pairs plus xa_bss_base.
def xa_be_a64_obj_collect_bss_defs(pairs, seen, acc):
    if (pairs is None):
        return reverse(acc)
    else:
        p = head(pairs)
        nm = head(p)
        off = tail(p)
        if (nm in seen):
            return xa_be_a64_obj_collect_bss_defs(tail(pairs), seen, acc)
        else:
            return xa_be_a64_obj_collect_bss_defs(tail(pairs), map_put(seen, nm, True), cons(xa_obj_mk_sym(nm, sym("bss"), off, 0, sym("obj")), acc))

# Resolve user-supplied global-defs entries (5-tuple, (c-name . lbl-name), or string) to ObjBundle sym records.
def xa_be_a64_obj_resolve_globals(gdefs, text_lbls, data_lbls, bss_lbls, acc):
    if (gdefs is None):
        return reverse(acc)
    else:
        g = head(gdefs)
        if (pairp(g) and (xa_list_len(g) >= 5) and numberp(xa_obj_sym_off(g))):
            return xa_be_a64_obj_resolve_globals(tail(gdefs), text_lbls, data_lbls, bss_lbls, cons(g, acc))
        else:
            cname = (g if stringp(g) else (xa_obj_sym_name(g) if (pairp(g) and (xa_list_len(g) >= 5)) else (head(g) if pairp(g) else raise_err("xa-be-a64-emit-obj-bundle: invalid global-def"))))
            lname = (g if stringp(g) else ((xa_obj_sym_off(g) if stringp(xa_obj_sym_off(g)) else cname) if (pairp(g) and (xa_list_len(g) >= 5)) else (tail(g) if pairp(g) else cname)))
            sym_2 = (xa_obj_mk_sym(cname, sym("text"), head(text_lbls.get(lname)), 0, sym("func")) if (lname in text_lbls) else (xa_obj_mk_sym(cname, sym("data"), head(data_lbls.get(lname)), 0, sym("obj")) if (lname in data_lbls) else (xa_obj_mk_sym(cname, sym("bss"), bss_lbls.get(lname), 0, sym("obj")) if (lname in bss_lbls) else raise_err(("xa-be-a64-emit-obj-bundle: global symbol not defined: " + str(lname))))))
            return xa_be_a64_obj_resolve_globals(tail(gdefs), text_lbls, data_lbls, bss_lbls, cons(sym_2, acc))

# Encode relocatable .text forms, resolving intra-.text branches directly and collecting relocations.
# Compact 6-arg inner loop encoding relocatable .text forms using packed `oenv = (vec text-lbls data-lbls bss-lbls apple-p)`
# and `ext-st = (cons ext-set exts-acc)` so loop state stays in registers on x86-64.
# local
def xa_be_a64_obj_encode_code_loop(forms, pos, oenv, bytes_acc, trels_acc, ext_st):
    if (forms is None):
        return [xa_obj_chunks_str(bytes_acc), reverse(trels_acc), reverse(tail(ext_st))]
    else:
        form = head(forms)
        op = head(form)
        text_lbls = oenv[0]
        if (al_truthy(oenv[3]) and al_eq(op, sym("svc"))):
            raise RuntimeError("Apple targets forbid raw Linux svc instruction")
        else:
            __xar_case_k = op
            if al_equal(__xar_case_k, sym("lbl")):
                return xa_be_a64_obj_encode_code_loop(tail(forms), pos, oenv, bytes_acc, trels_acc, ext_st)
            elif al_equal(__xar_case_k, sym("align8")) or al_equal(__xar_case_k, sym("align16")) or al_equal(__xar_case_k, sym("align32")):
                pad = xa_be_a64_align_pad(pos, (32 if al_eq(op, sym("align32")) else (16 if al_eq(op, sym("align16")) else 8)))
                return xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + pad)), oenv, (
                    xa_be_a64_push_nops_enc((pad >> 2), bytes_acc)
                    if (al_eq(op, sym("align32")) and al_num_eq((pad & 3), 0))
                    else xa_push_zeros_raw(pad, bytes_acc)
                ), trels_acc, ext_st)
            elif al_equal(__xar_case_k, sym("zeros")):
                cnt = head(tail(form))
                if (cnt > 0):
                    return xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + cnt)), oenv, xa_push_zeros_raw(cnt, bytes_acc), trels_acc, ext_st)
                else:
                    return xa_be_a64_obj_encode_code_loop(tail(forms), pos, oenv, bytes_acc, trels_acc, ext_st)
            elif al_equal(__xar_case_k, sym("bytes")):
                s = head(tail(form))
                return xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + al_len(s))), oenv, xa_push_ascii_raw(s, bytes_acc), trels_acc, ext_st)
            elif al_equal(__xar_case_k, sym("u64")):
                return xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u64(head(tail(form)), bytes_acc), trels_acc, ext_st)
            elif al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("b")):
                lbl = head(tail(form))
                if (lbl in text_lbls):
                    w = xa_be_a64_inst_word(form, pos, text_lbls)
                    return xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 4)), oenv, xa_be_a64_obj_push_u32(w, bytes_acc), trels_acc, ext_st)
                else:
                    w = (2483027968 if al_eq(op, sym("bl")) else 335544320)
                    rk = (sym("a64-call26") if al_eq(op, sym("bl")) else sym("a64-jump26"))
                    tr = xa_obj_mk_treloc(pos, rk, sym("ext"), lbl, 0, al_wrap((pos + 4)))
                    ext_set = head(ext_st)
                    exts_acc = tail(ext_st)
                    ext_st1 = (ext_st if (lbl in ext_set) else cons(map_put(ext_set, lbl, True), cons(lbl, exts_acc)))
                    return xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 4)), oenv, xa_be_a64_obj_push_u32(w, bytes_acc), cons(tr, trels_acc), ext_st1)
            elif al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adrp-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adrp-add-lbl")):
                rd = xa_be_a64_chk_reg31(head(tail(form)), "adrp rd")
                lbl = nth(2, form)
                addend = (nth(3, form) if pairp(tail(tail(tail(form)))) else 0)
                sk = xa_be_a64_obj_sym_kind(lbl, text_lbls, oenv[1], oenv[2], head(ext_st))
                w0 = xa_be_a64_u32((2415919104 | rd))
                w1 = xa_be_a64_imm12_word(2432696320, rd, rd, 0)
                tr0 = xa_obj_mk_treloc(pos, sym("a64-adrp"), sk, lbl, addend, al_wrap((pos + 4)))
                tr1 = xa_obj_mk_treloc(al_wrap((pos + 4)), sym("a64-add-lo12"), sk, lbl, addend, al_wrap((pos + 8)))
                return xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u32(w1, xa_be_a64_obj_push_u32(w0, bytes_acc)), cons(tr1, cons(tr0, trels_acc)), ext_st)
            elif al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("adr-ldr-w")) or al_equal(__xar_case_k, sym("adr-ldr-h")) or al_equal(__xar_case_k, sym("adr-ldr-b")) or al_equal(__xar_case_k, sym("adrp-ldr-lbl")):
                rt = xa_be_a64_chk_reg31(head(tail(form)), "adrp-ldr rt")
                lbl = nth(2, form)
                width = (64 if al_eq(op, sym("adr-ldr-x")) else (32 if al_eq(op, sym("adr-ldr-w")) else (16 if al_eq(op, sym("adr-ldr-h")) else (8 if al_eq(op, sym("adr-ldr-b")) else (nth(3, form) if pairp(tail(tail(tail(form)))) else 64)))))
                addend = (nth(4, form) if (al_eq(op, sym("adrp-ldr-lbl")) and (xa_list_len(form) >= 5)) else 0)
                li = xa_be_a64_obj_ldst_info(None, width)
                sk = xa_be_a64_obj_sym_kind(lbl, text_lbls, oenv[1], oenv[2], head(ext_st))
                w0 = xa_be_a64_u32((2415919104 | rt))
                w1 = xa_be_a64_ldst_scaled_word(head(li), rt, rt, 0, (width >> 3))
                tr0 = xa_obj_mk_treloc(pos, sym("a64-adrp"), sk, lbl, addend, al_wrap((pos + 4)))
                tr1 = xa_obj_mk_treloc(al_wrap((pos + 4)), tail(li), sk, lbl, addend, al_wrap((pos + 8)))
                return xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u32(w1, xa_be_a64_obj_push_u32(w0, bytes_acc)), cons(tr1, cons(tr0, trels_acc)), ext_st)
            elif al_equal(__xar_case_k, sym("adr-str-x")) or al_equal(__xar_case_k, sym("adr-str-w")) or al_equal(__xar_case_k, sym("adr-str-h")) or al_equal(__xar_case_k, sym("adr-str-b")) or al_equal(__xar_case_k, sym("adrp-str-lbl")):
                rt = xa_be_a64_chk_reg31(head(tail(form)), "adrp-str rt")
                rd = xa_be_a64_chk_reg31(nth(2, form), "adrp-str rd")
                lbl = nth(3, form)
                width = (64 if al_eq(op, sym("adr-str-x")) else (32 if al_eq(op, sym("adr-str-w")) else (16 if al_eq(op, sym("adr-str-h")) else (8 if al_eq(op, sym("adr-str-b")) else (nth(4, form) if (xa_list_len(form) >= 5) else 64)))))
                addend = (nth(5, form) if (al_eq(op, sym("adrp-str-lbl")) and (xa_list_len(form) >= 6)) else 0)
                li = xa_be_a64_obj_ldst_info(True, width)
                sk = xa_be_a64_obj_sym_kind(lbl, text_lbls, oenv[1], oenv[2], head(ext_st))
                w0 = xa_be_a64_u32((2415919104 | rd))
                w1 = xa_be_a64_ldst_scaled_word(head(li), rt, rd, 0, (width >> 3))
                tr0 = xa_obj_mk_treloc(pos, sym("a64-adrp"), sk, lbl, addend, al_wrap((pos + 4)))
                tr1 = xa_obj_mk_treloc(al_wrap((pos + 4)), tail(li), sk, lbl, addend, al_wrap((pos + 8)))
                return xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u32(w1, xa_be_a64_obj_push_u32(w0, bytes_acc)), cons(tr1, cons(tr0, trels_acc)), ext_st)
            elif al_equal(__xar_case_k, sym("bcond-far")):
                ws = xa_be_a64_bcond_far_words(head(tail(form)), nth(2, form), pos, text_lbls)
                return xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u32(tail(ws), xa_be_a64_obj_push_u32(head(ws), bytes_acc)), trels_acc, ext_st)
            elif al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")):
                ws = xa_be_a64_cbz_far_words(al_eq(op, sym("cbnz-far")), head(tail(form)), nth(2, form), pos, text_lbls)
                return xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u32(tail(ws), xa_be_a64_obj_push_u32(head(ws), bytes_acc)), trels_acc, ext_st)
            elif al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")):
                ws = xa_be_a64_tbz_far_words(al_eq(op, sym("tbnz-far")), head(tail(form)), nth(2, form), nth(3, form), pos, text_lbls)
                return xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 8)), oenv, xa_be_a64_obj_push_u32(tail(ws), xa_be_a64_obj_push_u32(head(ws), bytes_acc)), trels_acc, ext_st)
            else:
                w = xa_be_a64_inst_word(form, pos, text_lbls)
                return xa_be_a64_obj_encode_code_loop(tail(forms), al_wrap((pos + 4)), oenv, xa_be_a64_obj_push_u32(w, bytes_acc), trels_acc, ext_st)

# Encode relocatable .text forms into bytes, AArch64 relocations, and discovered external symbols (enforcing Apple zero-svc).
def xa_be_a64_obj_encode_code(forms, pos, text_lbls, data_lbls, bss_lbls, ext_set, apple_p, bytes_acc, trels_acc, exts_acc):
    return xa_be_a64_obj_encode_code_loop(forms, pos, [text_lbls, data_lbls, bss_lbls, apple_p], bytes_acc, trels_acc, cons(ext_set, exts_acc))

# Encode relocatable .data forms into bytes and collect 64-bit pointer relocations for u64-lbl/addr.
def xa_be_a64_obj_encode_data(forms, pos, text_lbls, data_lbls, bss_lbls, ext_set, bytes_acc, drels_acc):
    if (forms is None):
        return cons(xa_obj_chunks_str(bytes_acc), reverse(drels_acc))
    else:
        form = head(forms)
        op = head(form)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            return xa_be_a64_obj_encode_data(tail(forms), pos, text_lbls, data_lbls, bss_lbls, ext_set, bytes_acc, drels_acc)
        elif al_equal(__xar_case_k, sym("align8")) or al_equal(__xar_case_k, sym("align16")) or al_equal(__xar_case_k, sym("align32")):
            pad = xa_be_a64_align_pad(pos, (32 if al_eq(op, sym("align32")) else (16 if al_eq(op, sym("align16")) else 8)))
            return xa_be_a64_obj_encode_data(tail(forms), al_wrap((pos + pad)), text_lbls, data_lbls, bss_lbls, ext_set, xa_push_zeros_raw(pad, bytes_acc), drels_acc)
        elif al_equal(__xar_case_k, sym("zeros")):
            cnt = nth(1, form)
            if (cnt > 0):
                return xa_be_a64_obj_encode_data(tail(forms), al_wrap((pos + cnt)), text_lbls, data_lbls, bss_lbls, ext_set, xa_push_zeros_raw(cnt, bytes_acc), drels_acc)
            else:
                return xa_be_a64_obj_encode_data(tail(forms), pos, text_lbls, data_lbls, bss_lbls, ext_set, bytes_acc, drels_acc)
        elif al_equal(__xar_case_k, sym("bytes")):
            s = nth(1, form)
            return xa_be_a64_obj_encode_data(tail(forms), al_wrap((pos + al_len(s))), text_lbls, data_lbls, bss_lbls, ext_set, xa_push_ascii_raw(s, bytes_acc), drels_acc)
        elif al_equal(__xar_case_k, sym("u64")):
            v = nth(1, form)
            if stringp(v):
                sk = xa_be_a64_obj_sym_kind(v, text_lbls, data_lbls, bss_lbls, ext_set)
                dr = xa_obj_mk_dreloc(pos, sk, v, 0)
                return xa_be_a64_obj_encode_data(tail(forms), al_wrap((pos + 8)), text_lbls, data_lbls, bss_lbls, ext_set, xa_push_zeros_raw(8, bytes_acc), cons(dr, drels_acc))
            else:
                return xa_be_a64_obj_encode_data(tail(forms), al_wrap((pos + 8)), text_lbls, data_lbls, bss_lbls, ext_set, xa_be_a64_obj_push_u64(v, bytes_acc), drels_acc)
        elif al_equal(__xar_case_k, sym("u64-lbl")) or al_equal(__xar_case_k, sym("addr")):
            lbl = nth(1, form)
            addend = (nth(2, form) if (xa_list_len(form) >= 3) else 0)
            sk = xa_be_a64_obj_sym_kind(lbl, text_lbls, data_lbls, bss_lbls, ext_set)
            dr = xa_obj_mk_dreloc(pos, sk, lbl, addend)
            return xa_be_a64_obj_encode_data(tail(forms), al_wrap((pos + 8)), text_lbls, data_lbls, bss_lbls, ext_set, xa_push_zeros_raw(8, bytes_acc), cons(dr, drels_acc))
        else:
            raise RuntimeError(("xa-be-a64-emit-obj-bundle: unsupported .data form: " + str(op)))

# Build a map of static quote IDs from `(qid . datum)` list `sq` for O(1) filtering.
# local
def xa_be_a64_qs_qid_set(sq, m):
    if (sq is None):
        return m
    else:
        return xa_be_a64_qs_qid_set(tail(sq), map_put(m, head(head(sq)), True))

# Append one field unpack of AArch64 `xa_qs_fix` onto reversed IR `acc`: load u32 `[x7+src-off]`,
# decode tag 1 (DAG cell), 2 (source slot deref), 4 (static string), or sign-extended small fixnum / nil (7),
# and store the 64-bit value at `[x2+dst-off]`.
# local
def xa_be_a64_qs_fix_field_ir(src_off, dst_off, sfx, acc):
    la = (".Lxa_qs_fa" + sfx)
    lb = (".Lxa_qs_fb" + sfx)
    lc = (".Lxa_qs_fc" + sfx)
    le = (".Lxa_qs_fe" + sfx)
    return xa_rev_prepend(
        [
            [sym("ldr-w"), 0, 7, src_off],
            [sym("and-bm"), 9, 0, 0, 2],
            [sym("cmp-i"), 9, 1],
            [sym("bcond"), "ne", la],
            [sym("ubfm"), 0, 0, 3, 63],
            [sym("add-r-lsl"), 0, 0, 0, 1],
            [sym("add-r-lsl"), 0, 6, 0, 3],
            [sym("add-i"), 0, 0, 1],
            [sym("b"), le],
            [sym("lbl"), la],
            [sym("cmp-i"), 9, 2],
            [sym("bcond"), "ne", lb],
            [sym("ubfm"), 0, 0, 3, 63],
            [sym("ldr-rx"), 0, 8, 0, 1],
            [sym("ldr-x"), 0, 0, 0],
            [sym("b"), le],
            [sym("lbl"), lb],
            [sym("cmp-i"), 9, 4],
            [sym("bcond"), "ne", lc],
            [sym("ubfm"), 0, 0, 3, 63],
            [sym("ldr-rx"), 0, 8, 0, 1],
            [sym("add-i"), 0, 0, 2],
            [sym("b"), le],
            [sym("lbl"), lc],
            [sym("sbfm"), 0, 0, 0, 31],
            [sym("lbl"), le],
            [sym("str-x"), 0, 2, dst_off]
        ],
        acc
    )

# Self-contained AArch64 `xa_qs_chk` / `xa_qs_fix` routines (forward IR). Fast path uses acquire `ldar` on
# `[xa_qs_state]` without touching NZCV; slow path preserves x0..x10, x16..x17, x29..x30, and NZCV, takes the
# ARMv8.0 LL/SC spin lock at `[xa_qs_state+8]`, unpacks `xqp_all` into `.bss` `xa_qs_cells`, fills every `xq_*`
# root slot, and publishes `[xa_qs_state] = 1` with release `stlr`.
def xa_be_a64_qs_routines_ir():
    __th_1 = None
    __th_2 = xa_rev_prepend(
        [
            [sym("lbl"), "xa_qs_chk"],
            [sym("stp-pre"), 16, 17, 31, -2],
            [sym("adr-lbl"), 16, "xa_qs_state"],
            [sym("ldar-x"), 17, 16],
            [sym("cbz"), 17, ".Lxa_qs_slow"],
            [sym("ldp-post"), 16, 17, 31, 2],
            [sym("ret")],
            [sym("lbl"), ".Lxa_qs_slow"],
            [sym("sub-i"), 31, 31, 112],
            [sym("stp-off"), 0, 1, 31, 0],
            [sym("stp-off"), 2, 3, 31, 2],
            [sym("stp-off"), 4, 5, 31, 4],
            [sym("stp-off"), 6, 7, 31, 6],
            [sym("stp-off"), 8, 9, 31, 8],
            [sym("mrs-sysreg"), 17, 23056],
            [sym("stp-off"), 10, 17, 31, 10],
            [sym("stp-off"), 29, 30, 31, 12],
            [sym("mov-rr"), 3, 16],
            [sym("add-i"), 4, 3, 8],
            [sym("movz"), 5, 1, 0],
            [sym("lbl"), ".Lxa_qs_retry"],
            [sym("ldar-x"), 0, 3],
            [sym("cbnz"), 0, ".Lxa_qs_out"],
            [sym("ldaxr-x"), 0, 4],
            [sym("cbnz"), 0, ".Lxa_qs_spin"],
            [sym("stlxr-x"), 1, 5, 4],
            [sym("cbnz"), 1, ".Lxa_qs_spin"],
            [sym("ldar-x"), 0, 3],
            [sym("cbnz"), 0, ".Lxa_qs_unlock"],
            [sym("bl"), "xa_qs_fix"],
            [sym("stlr-x"), 5, 3],
            [sym("lbl"), ".Lxa_qs_unlock"],
            [sym("movz"), 0, 0, 0],
            [sym("stlr-x"), 0, 4],
            [sym("b"), ".Lxa_qs_out"],
            [sym("lbl"), ".Lxa_qs_spin"],
            [sym("clrex")],
            [sym("yield")],
            [sym("b"), ".Lxa_qs_retry"],
            [sym("lbl"), ".Lxa_qs_out"],
            [sym("ldp-off"), 29, 30, 31, 12],
            [sym("ldp-off"), 10, 17, 31, 10],
            [sym("msr-sysreg"), 17, 23056],
            [sym("ldp-off"), 8, 9, 31, 8],
            [sym("ldp-off"), 6, 7, 31, 6],
            [sym("ldp-off"), 4, 5, 31, 4],
            [sym("ldp-off"), 2, 3, 31, 2],
            [sym("ldp-off"), 0, 1, 31, 0],
            [sym("add-i"), 31, 31, 112],
            [sym("ldp-post"), 16, 17, 31, 2],
            [sym("ret")],
            [sym("lbl"), "xa_qs_fix"],
            [sym("adr-lbl"), 6, "xa_qs_cells"],
            [sym("mov-rr"), 2, 6],
            [sym("adr-lbl"), 7, "xqp_all"],
            [sym("ldr-x"), 1, 3, 24],
            [sym("adr-lbl"), 8, "xa_qs_src"],
            [sym("movz"), 10, 6152, 0],
            [sym("lbl"), ".Lxa_qs_cell"],
            [sym("cbz"), 1, ".Lxa_qs_roots"],
            [sym("str-x"), 10, 2, 0]
        ],
        __th_1
    )
    __th_3 = xa_be_a64_qs_fix_field_ir(0, 8, "a", __th_2)
    __th_4 = xa_be_a64_qs_fix_field_ir(4, 16, "d", __th_3)
    __th_5 = xa_rev_prepend(
        [
            [sym("add-i"), 7, 7, 8],
            [sym("add-i"), 2, 2, 24],
            [sym("sub-i"), 1, 1, 1],
            [sym("b"), ".Lxa_qs_cell"],
            [sym("lbl"), ".Lxa_qs_roots"],
            [sym("adr-lbl"), 7, "xa_qs_roots"],
            [sym("ldr-x"), 1, 3, 32],
            [sym("lbl"), ".Lxa_qs_rloop"],
            [sym("cbz"), 1, ".Lxa_qs_done"],
            [sym("ldr-x"), 0, 7, 0],
            [sym("add-r"), 0, 0, 6],
            [sym("ldr-x"), 9, 7, 8],
            [sym("str-x"), 0, 9, 0],
            [sym("add-i"), 7, 7, 16],
            [sym("sub-i"), 1, 1, 1],
            [sym("b"), ".Lxa_qs_rloop"],
            [sym("lbl"), ".Lxa_qs_done"],
            [sym("ret")]
        ],
        __th_4
    )
    return reverse(__th_5)

# Collect the set of static quote slot labels (`xq_<qid>`) listed in `xa_qs_roots` of AArch64 `data-forms`.
def xa_be_a64_qs_roots_set(data_forms, in_roots, m):
    if (data_forms is None):
        return m
    else:
        f = head(data_forms)
        op = (head(f) if pairp(f) else None)
        if al_eq(op, sym("lbl")):
            nm = nth(1, f)
            if al_equal(nm, "xa_qs_roots"):
                return xa_be_a64_qs_roots_set(tail(data_forms), True, m)
            elif al_truthy(in_roots):
                return m
            else:
                return xa_be_a64_qs_roots_set(tail(data_forms), None, m)
        elif (al_truthy(in_roots) and
            (al_eq(op, sym("addr")) or al_eq(op, sym("u64-lbl"))) and
            stringp(nth(1, f))):
            return xa_be_a64_qs_roots_set(tail(data_forms), True, map_put(m, nth(1, f), True))
        else:
            return xa_be_a64_qs_roots_set(tail(data_forms), in_roots, m)

# Shift `(label . offset)` BSS pairs by `base`, prepending onto `acc`.
def xa_be_a64_qs_shift_bss_pairs(pairs, base, acc):
    if (pairs is None):
        return acc
    else:
        p = head(pairs)
        return xa_be_a64_qs_shift_bss_pairs(tail(pairs), base, cons(cons(head(p), al_wrap((base + tail(p)))), acc))

# True when any string operand in `ops` is a static quote slot in `qs-set`.
# local
def xa_be_a64_qs_ops_in_set_p(ops, qs_set):
    if (not pairp(ops)):
        return None
    elif (stringp(head(ops)) and (head(ops) in qs_set)):
        return True
    else:
        return xa_be_a64_qs_ops_in_set_p(tail(ops), qs_set)

# Guard every `(adr-ldr-x reg lbl)` targeting a static quote slot in `qs-set` with a register/flag-preserving
# `stp x29, x30; bl xa_qs_chk; ldp x29, x30` prefix for relocatable object bundles; fail closed on other refs.
# local
def xa_be_a64_qs_rewrite_obj_code(forms, qs_set, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("adr-ldr-x")) and (nth(2, f) in qs_set)):
            return xa_be_a64_qs_rewrite_obj_code(tail(forms), qs_set, cons(
                f,
                cons(
                    [sym("ldp-post"), 29, 30, 31, 2],
                    cons([sym("bl"), "xa_qs_chk"], cons([sym("stp-pre"), 29, 30, 31, -2], acc))
                )
            ))
        elif (pairp(f) and
            (not al_eq(head(f), sym("lbl"))) and
            al_truthy(xa_be_a64_qs_ops_in_set_p(tail(f), qs_set))):
            raise RuntimeError(("xa-be-a64-qs-rewrite-obj-code: unguarded static quote op: " + str(head(f))))
        else:
            return xa_be_a64_qs_rewrite_obj_code(tail(forms), qs_set, cons(f, acc))

# Synthesize module init IR under `initlbl` building all quotes eagerly (used by XAO, JIT, and sandbox builds).
def xa_be_a64_init_program_ir_as(initlbl, allowskip, cmod, top_fn, fn_lbl_map):
    return xa_be_a64_init_program_core(
        initlbl,
        allowskip,
        cmod,
        reverse(xa_cmod_xcmquos(cmod)),
        top_fn,
        fn_lbl_map
    )

# Dispatch `xa_init_program` to the lazy global static-quote DAG builder when non-sandbox static quotes exist.
def xa_be_a64_init_program_qs_dispatch(cmod, top_fn, fn_lbl_map):
    sq = (
        None
        if al_truthy(xa_cmod_sandbox_p(cmod))
        else xa_qs_static_quos(reverse(xa_cmod_xcmquos(cmod)), None)
    )
    if (sq is None):
        return xa_be_a64_init_program_ir_as("xa_init_program", True, cmod, top_fn, fn_lbl_map)
    else:
        return xa_be_a64_init_program_qs(cmod, sq, top_fn, fn_lbl_map)

# Build `xa_init_program` plus lazy global-DAG static quote data (`xqp_all`, `.bss` `xa_qs_cells`) and AArch64
# unpack routines (`xa_qs_chk`, `xa_qs_fix`), keeping only eager quotes in `xa_init_program`.
def xa_be_a64_init_program_qs(cmod, sq, top_fn, fn_lbl_map):
    st0 = [cmod, {}, None, 0, {}, None, 0, {}, {}, None, 0]
    ir = xa_qs_images_loop(sq, None, st0)
    st1 = al_at(ir, 1)
    qmod1 = al_at(st1, 0)
    ncells = al_at(st1, 10)
    packed = bytes_concat(reverse(al_at(st1, 9)))
    eager = xa_qs_eager_quos(reverse(xa_cmod_xcmquos(qmod1)), xa_be_a64_qs_qid_set(sq, {}), None)
    ipr = xa_be_a64_init_program_core("xa_init_program", True, qmod1, eager, top_fn, fn_lbl_map)
    mod1 = head(ipr)
    qs_data = xa_qs_data(al_at(ir, 0), al_at(st1, 5), reverse(al_at(st1, 2)), packed, ncells, mod1)
    mod2 = xa_be_a64_cmod_set_data(mod1, xa_rev_prepend(qs_data, xa_cmod_xcmdata(mod1)))
    return cons(mod2, xa_append_fast(tail(ipr), xa_be_a64_qs_routines_ir()))

# Collect relocatable AArch64 code/data/bss forms into a unified ObjBundle feeding both ELF64 and Mach-O emitters.
def xa_be_a64_emit_obj_bundle(code_forms0, data_forms0, bss_size0, global_defs, ext_syms, tgt_desc, opts):
    dsplit = xa_rt_bss_split(data_forms0, sym("lbl"), sym("zeros"))
    data_forms = head(dsplit)
    ubss_sz = head(tail(dsplit))
    ubss_base = (xa_be_a64_align_up(bss_size0, 16) if (ubss_sz > 0) else bss_size0)
    bss_size = al_wrap((ubss_base + ubss_sz))
    qs_set = xa_be_a64_qs_roots_set(data_forms, None, {})
    code_forms = (
        xa_be_a64_qs_rewrite_obj_code(code_forms0, qs_set, None)
        if (al_len(qs_set) > 0)
        else code_forms0
    )
    cinfo = xa_be_a64_layout_code_fixpoint(code_forms, 0, 0)
    text_lbls = nth(1, cinfo)
    wcode = nth(2, cinfo)
    dlay = xa_be_a64_layout_loop(data_forms, 0, 0, None, {})
    data_lbls = tail(dlay)
    extra_bss0 = xa_be_a64_obj_opt(opts, sym("bss-lbls"), None)
    extra_bss = (
        xa_be_a64_qs_shift_bss_pairs(tail(tail(dsplit)), ubss_base, extra_bss0)
        if (ubss_sz > 0)
        else extra_bss0
    )
    bss_pairs = cons(cons("xa_bss_base", 0), extra_bss)
    bss_lbls = xa_be_a64_obj_bss_map(bss_pairs, {})
    ext_set0 = xa_be_a64_obj_ext_set(ext_syms, {})
    apple_p = (xa_tgt_apple_p(tgt_desc) if (not (tgt_desc is None)) else None)
    cres = xa_be_a64_obj_encode_code(wcode, 0, text_lbls, data_lbls, bss_lbls, ext_set0, apple_p, None, None, ext_syms)
    text_bytes = nth(0, cres)
    all_exts = nth(2, cres)
    dres = xa_be_a64_obj_encode_data(data_forms, 0, text_lbls, data_lbls, bss_lbls, ext_set0, None, None)
    data_bytes = head(dres)
    tmap = xa_obj_map_num_trelocs(nth(1, cres), text_lbls, data_lbls, {}, None, None)
    dmap = xa_obj_map_num_drelocs(tail(dres), text_lbls, data_lbls, nth(2, tmap), nth(1, tmap), None)
    text_relocs = nth(0, tmap)
    data_relocs = nth(0, dmap)
    t_defs = xa_be_a64_obj_collect_defs(wcode, sym("text"), text_lbls, sym("func"), {}, None)
    d_defs = xa_be_a64_obj_collect_defs(data_forms, sym("data"), data_lbls, sym("obj"), {}, None)
    b_defs = xa_be_a64_obj_collect_bss_defs(bss_pairs, {}, None)
    local_defs = xa_append_fast(t_defs, xa_append_fast(d_defs, xa_append_fast(b_defs, reverse(nth(1, dmap)))))
    resolved_globals = xa_be_a64_obj_resolve_globals(global_defs, text_lbls, data_lbls, bss_lbls, None)
    os = xa_tgt_os(tgt_desc)
    obj_fmt = xa_tgt_obj_fmt(tgt_desc)
    lib_p = xa_be_a64_obj_opt(opts, sym("lib-p"), None)
    lib_pfx = xa_be_a64_obj_opt(opts, sym("lib-pfx"), "")
    minos = xa_be_a64_obj_opt(opts, sym("minos"), 0)
    sdk = xa_be_a64_obj_opt(opts, sym("sdk"), 0)
    return xa_obj_mk_bundle(
        "aarch64",
        os,
        obj_fmt,
        lib_p,
        lib_pfx,
        minos,
        sdk,
        text_bytes,
        data_bytes,
        bss_size,
        text_relocs,
        data_relocs,
        local_defs,
        resolved_globals,
        all_exts
    )

