# [Alien pure view (python) | 221 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# List of string chunks, label names, or mnemonics used across IR and assembler passes.
type XaIrStrList = list[str]

# List of fixnum integers used for register indices, opcodes, and packed byte chunks.
type XaIrIntList = list[int]

# Pair of strings for two-part assembler and label records.
type XaIrStrPair = tuple[str, str]

# Pair of fixnum integers for offset/size and code/data records.
type XaIrIntPair = tuple[int, int]

# String-to-integer map alias for assembler label and symbol tables.
type XaIrIdMap = dict[str, int]

# String membership set alias for assembler label and routine tables.
type XaIrStrSet = dict[str, bool]

# Concatenate three strings using Stage-0-safe fixed-arity cat.
def xa_cat3(s1: str, s2: str, s3: str) -> str:
    return (s1 + s2 + s3)

# Concatenate four strings without variadic cat overhead in Stage-0.
def xa_cat4(s1: str, s2: str, s3: str, s4: str) -> str:
    return (s1 + (s2 + s3 + s4))

# Concatenate five strings via nested fixed-arity cat calls for Stage-0 compatibility.
def xa_cat5(s1: str, s2: str, s3: str, s4: str, s5: str) -> str:
    return (s1 + xa_cat4(s2, s3, s4, s5))

# Pairwise-merge adjacent strings in one O(n) pass so tree-joining avoids quadratic copying.
def xa_join_pass(xs: XaIrStrList, acc: XaIrStrList) -> XaIrStrList:
    if (xs is None):
        return reverse(acc)
    elif (tail(xs) is None):
        return reverse(cons(head(xs), acc))
    else:
        merged = (head(xs) + nth(1, xs))
        return xa_join_pass(tail(tail(xs)), cons(merged, acc))

# Concatenate a list of string chunks in O(n log n) via repeated pairwise merges.
def xa_join_chunks(xs: XaIrStrList) -> str:
    if (xs is None):
        return ""
    elif (tail(xs) is None):
        return head(xs)
    else:
        return xa_join_chunks(xa_join_pass(xs, None))

# Reverse an accumulated string-chunk list and join it via balanced pairwise concatenation.
def xa_join_rev(revxs: XaIrStrList) -> str:
    return xa_join_chunks(reverse(revxs))

# Prepend two cells at a time so the native compiler can combine their allocation checks.
# local
def xa_rev_prepend_pairs(xs, acc):
    if pairp(xs):
        rest = tail(xs)
        if pairp(rest):
            return xa_rev_prepend_pairs(tail(rest), cons(head(rest), cons(head(xs), acc)))
        elif (rest is None):
            return cons(head(xs), acc)
        else:
            raise RuntimeError("Expected a proper list")
    elif (xs is None):
        return acc
    else:
        raise RuntimeError("Expected a proper list")

# Reverse-prepend without copying the destination tail. An empty tail needs only the native reverse.
def xa_rev_prepend(xs: list[Any], acc):
    if (acc is None):
        return reverse(xs)
    else:
        return xa_rev_prepend_pairs(xs, acc)

# Append two lists, copying only the first rather than building and then copying its reversal.
def xa_append_fast(xs: list[Any], ys: list[Any]) -> list[Any]:
    return append(xs, ys)

# Count a proper compiler list using the native unrolled list traversal.
def xa_list_len(xs: list[Any]) -> int:
    return al_len(xs)

# Abort compilation with an explicit diagnostic when an unknown x86-64 IR mnemonic is encountered.
def xa_op_id_bad(op: str) -> int:
    raise RuntimeError(("Unknown IR opcode: " + op))

# Fail closed on an x86-64 MIR opcode that no sizer, encoder or GAS printer arm names (an unassigned id from 227 up, a
# negative id): their catch-all arms used to size it as 3 bytes, encode it as the 0xF7 unary `idiv` and print `imul`.
def xa_x64_mir_unknown_err(op):
    raise RuntimeError(("Unknown x86-64 MIR opcode: " + str(op)))

# Map 'a'-prefixed x86-64 IR mnemonics (add/and/adc/ascii/align/SSE add) to dense integer opcode IDs.
def xa_op_id_a(op: str) -> int:
    if al_equal(op, "add-ri"):
        return 11
    elif al_equal(op, "add32-ri"):
        return 266
    elif al_equal(op, "add-rr"):
        return 23
    elif al_equal(op, "and-ri"):
        return 31
    elif al_equal(op, "and-rr"):
        return 26
    elif al_equal(op, "adc-rr"):
        return 29
    elif al_equal(op, "ascii"):
        return 48
    elif al_equal(op, "align8"):
        return 50
    elif al_equal(op, "align16"):
        return 51
    elif al_equal(op, "align32"):
        return 191
    elif al_equal(op, "align64"):
        return 267
    elif al_equal(op, "addsd-xx"):
        return 86
    elif al_equal(op, "addpd-xx"):
        return 99
    elif al_equal(op, "addss-xx"):
        return 118
    elif al_equal(op, "addps-xx"):
        return 169
    else:
        return xa_op_id_bad(op)

# Map 'c'-prefixed x86-64 IR mnemonics (cmp/call/cpuid/cqo/cmovcc/FP conversions) to opcode IDs.
def xa_op_id_c(op: str) -> int:
    if al_equal(op, "cmp-ri"):
        return 10
    elif al_equal(op, "cmp-rr"):
        return 22
    elif al_equal(op, "call"):
        return 9
    elif al_equal(op, "call-r"):
        return 59
    elif al_equal(op, "cpuid"):
        return 103
    elif al_equal(op, "cqo"):
        return 52
    elif al_equal(op, "cmovcc"):
        return 76
    elif al_equal(op, "cvtsi2sd-xr"):
        return 92
    elif al_equal(op, "cvttsd2si-rx"):
        return 93
    elif al_equal(op, "cvtss2sd-xx"):
        return 116
    elif al_equal(op, "cvtsd2ss-xx"):
        return 117
    elif al_equal(op, "cmpps-xxi"):
        return 223
    else:
        return xa_op_id_bad(op)

# Map the primary 'm'-prefixed x86-64 IR mov/movzx mnemonics to dense integer opcode IDs.
def xa_op_id_m(op: str) -> int:
    if al_equal(op, "mov-rr"):
        return 1
    elif al_equal(op, "mov-rm"):
        return 2
    elif al_equal(op, "mov-mr"):
        return 3
    elif al_equal(op, "mov-ri"):
        return 4
    elif al_equal(op, "mov-rrip"):
        return 16
    elif al_equal(op, "mov-ripr"):
        return 17
    elif al_equal(op, "mov-mr8"):
        return 39
    elif al_equal(op, "movzx-rm8"):
        return 38
    elif al_equal(op, "movzx-rx8"):
        return 40
    elif al_equal(op, "mov-xr8"):
        return 41
    elif al_equal(op, "mov-rx32"):
        return 42
    else:
        return xa_op_id_m2(op)

# Map extended 'm'-prefixed IR mnemonics (indexed/32-bit/16-bit/TLS/SSE/mul) to opcode IDs.
def xa_op_id_m2(op: str) -> int:
    if al_equal(op, "mov-xr32"):
        return 43
    elif al_equal(op, "mov-rx64"):
        return 44
    elif al_equal(op, "mov-xr64"):
        return 45
    elif al_equal(op, "mov-rr32"):
        return 56
    elif al_equal(op, "mov-rgs"):
        return 70
    elif al_equal(op, "mov-gsr"):
        return 71
    elif al_equal(op, "mul-r"):
        return 63
    elif al_equal(op, "movq-xr"):
        return 79
    elif al_equal(op, "movq-rx"):
        return 80
    elif al_equal(op, "movdqu-xm"):
        return 81
    elif al_equal(op, "mulsd-xx"):
        return 88
    elif al_equal(op, "minsd-xx"):
        return 184
    elif al_equal(op, "maxsd-xx"):
        return 185
    elif al_equal(op, "minps-xx"):
        return 200
    elif al_equal(op, "minpd-xx"):
        return 201
    elif al_equal(op, "maxps-xx"):
        return 202
    elif al_equal(op, "maxpd-xx"):
        return 203
    elif al_equal(op, "mulpd-xx"):
        return 100
    elif al_equal(op, "movsd-xx"):
        return 94
    elif al_equal(op, "movsd-xm"):
        return 95
    elif al_equal(op, "movsd-mx"):
        return 96
    elif al_equal(op, "movupd-xm"):
        return 97
    elif al_equal(op, "movupd-mx"):
        return 98
    elif al_equal(op, "movss-xm"):
        return 114
    elif al_equal(op, "movss-mx"):
        return 115
    elif al_equal(op, "mulss-xx"):
        return 119
    elif al_equal(op, "mulps-xx"):
        return 170
    elif al_equal(op, "movsxd-rx32"):
        return 120
    elif al_equal(op, "mov-rm32"):
        return 135
    elif al_equal(op, "movsxd-rm32"):
        return 261
    elif al_equal(op, "bt-rr"):
        return 263
    elif al_equal(op, "mov-mr32"):
        return 136
    elif al_equal(op, "movzx-rb"):
        return 141
    elif al_equal(op, "mov-mi64"):
        return 142
    elif al_equal(op, "movsx-rm16"):
        return 143
    elif al_equal(op, "movzx-rm16"):
        return 245
    elif al_equal(op, "movzx-rx16"):
        return 246
    elif al_equal(op, "mov-rx32-1"):
        return 247
    elif al_equal(op, "mov-xr32-1"):
        return 248
    elif al_equal(op, "mov-mr16"):
        return 144
    elif al_equal(op, "movsx-rr"):
        return 145
    elif al_equal(op, "mov-gsi64"):
        return 150
    elif al_equal(op, "movdqu-mx"):
        return 151
    elif al_equal(op, "movdqa-xx"):
        return 152
    elif al_equal(op, "movdqu-xrip"):
        return 180
    else:
        return xa_op_id_bad(op)

# Map 'p'-prefixed IR mnemonics (push/pop/popcnt/pause/SSE/SSSE3 packed ops) to dense opcode IDs.
def xa_op_id_p(op: str) -> int:
    if al_equal(op, "push"):
        return 18
    elif al_equal(op, "pop"):
        return 19
    elif al_equal(op, "push-i"):
        return 20
    elif al_equal(op, "popcnt-rr"):
        return 69
    elif al_equal(op, "pause"):
        return 75
    elif al_equal(op, "pcmpeqb-xx"):
        return 82
    elif al_equal(op, "por-xx"):
        return 83
    elif al_equal(op, "pmovmskb-rx"):
        return 84
    elif al_equal(op, "punpcklqdq-xx"):
        return 85
    elif al_equal(op, "punpckhqdq-xx"):
        return 153
    elif al_equal(op, "paddd-xx"):
        return 154
    elif al_equal(op, "paddb-xx"):
        return 179
    elif al_equal(op, "pcmpgtb-xx"):
        return 181
    elif al_equal(op, "paddq-xx"):
        return 192
    elif al_equal(op, "psubq-xx"):
        return 193
    elif al_equal(op, "pand-xx"):
        return 195
    elif al_equal(op, "psubd-xx"):
        return 199
    elif al_equal(op, "pcmpgtd-xx"):
        return 204
    elif al_equal(op, "pmuludq-xx"):
        return 205
    elif al_equal(op, "punpckldq-xx"):
        return 206
    elif al_equal(op, "pshufd-xxi"):
        return 155
    elif al_equal(op, "pshufb-xx"):
        return 156
    elif al_equal(op, "palignr-xxi"):
        return 157
    elif al_equal(op, "pxor-xx"):
        return 168
    elif al_equal(op, "pmaddwd-xx"):
        return 217
    elif al_equal(op, "punpcklbw-xx"):
        return 218
    elif al_equal(op, "punpckhbw-xx"):
        return 219
    elif al_equal(op, "psraw-xi"):
        return 220
    elif al_equal(op, "packssdw-xx"):
        return 222
    elif al_equal(op, "pandn-xx"):
        return 224
    else:
        return xa_op_id_bad(op)

# Map 's'-prefixed IR mnemonics (sub/sbb/shifts/syscall/SSE scalar/setcc/SHA-NI) to opcode IDs.
def xa_op_id_s(op: str) -> int:
    if al_equal(op, "sub-ri"):
        return 12
    elif al_equal(op, "sub-rr"):
        return 24
    elif al_equal(op, "sbb-rr"):
        return 30
    elif al_equal(op, "shl-ri"):
        return 34
    elif al_equal(op, "shr-ri"):
        return 35
    elif al_equal(op, "sar-ri"):
        return 36
    elif al_equal(op, "syscall"):
        return 53
    elif al_equal(op, "shl-rcl"):
        return 57
    elif al_equal(op, "shr-rcl"):
        return 58
    elif al_equal(op, "sar-rcl"):
        return 67
    elif al_equal(op, "subsd-xx"):
        return 87
    elif al_equal(op, "subpd-xx"):
        return 194
    elif al_equal(op, "subps-xx"):
        return 198
    elif al_equal(op, "sqrtsd-xx"):
        return 90
    elif al_equal(op, "sqrtpd-xx"):
        return 209
    elif al_equal(op, "setcc"):
        return 140
    elif al_equal(op, "sha256rnds2-xx"):
        return 158
    elif al_equal(op, "sha256msg1-xx"):
        return 159
    elif al_equal(op, "sha256msg2-xx"):
        return 160
    elif al_equal(op, "sha1rnds4-xxi"):
        return 239
    elif al_equal(op, "sha1nexte-xx"):
        return 240
    elif al_equal(op, "sha1msg1-xx"):
        return 241
    elif al_equal(op, "sha1msg2-xx"):
        return 242
    elif al_equal(op, "shufps-xxi"):
        return 221
    else:
        return xa_op_id_bad(op)

# Map primary AVX/AVX2/FMA 'v'-prefixed f64 and vzeroupper IR mnemonics to opcode IDs.
def xa_op_id_v(op: str) -> int:
    if al_equal(op, "vzeroupper"):
        return 105
    elif al_equal(op, "vmovupd-ym"):
        return 106
    elif al_equal(op, "vmovupd-my"):
        return 107
    elif al_equal(op, "vaddpd-yyy"):
        return 108
    elif al_equal(op, "vmulpd-yyy"):
        return 109
    elif al_equal(op, "vfmadd231pd-yyy"):
        return 110
    elif al_equal(op, "vfmadd231sd-xxx"):
        return 161
    elif al_equal(op, "vbroadcastsd-ym"):
        return 111
    elif al_equal(op, "vextractf128-xyi"):
        return 112
    elif al_equal(op, "vpxor-yyy"):
        return 113
    elif al_equal(op, "vsubpd-yyy"):
        return 212
    elif al_equal(op, "vdivpd-yyy"):
        return 213
    elif al_equal(op, "vsqrtpd-yy"):
        return 214
    elif al_equal(op, "vfnmadd231sd-xxx"):
        return 215
    elif al_equal(op, "vfnmadd231ss-xxx"):
        return 216
    elif al_equal(op, "vcvtph2ps-xx"):
        return 225
    elif al_equal(op, "vcvtps2ph-xxi"):
        return 226
    else:
        return xa_op_id_v2(op)

# Map secondary AVX/AVX2/FMA 'v'-prefixed f32 and packed-integer IR mnemonics to opcode IDs.
def xa_op_id_v2(op: str) -> int:
    if al_equal(op, "vmovups-ym"):
        return 121
    elif al_equal(op, "vmovups-my"):
        return 122
    elif al_equal(op, "vaddps-yyy"):
        return 123
    elif al_equal(op, "vmulps-yyy"):
        return 124
    elif al_equal(op, "vfmadd231ps-yyy"):
        return 125
    elif al_equal(op, "vfmadd231ss-xxx"):
        return 162
    elif al_equal(op, "vbroadcastss-ym"):
        return 126
    elif al_equal(op, "vmovdqu-ym"):
        return 127
    elif al_equal(op, "vmovdqu-my"):
        return 128
    elif al_equal(op, "vpaddd-yyy"):
        return 129
    elif al_equal(op, "vpmulld-yyy"):
        return 130
    elif al_equal(op, "vpcmpeqb-yyy"):
        return 131
    elif al_equal(op, "vpmovmskb-ry"):
        return 132
    elif al_equal(op, "vpbroadcastb-yx"):
        return 133
    elif al_equal(op, "vcvtps2pd-ym"):
        return 134
    elif al_equal(op, "vmovapd-yy"):
        return 164
    elif al_equal(op, "vbroadcastsd-yx"):
        return 165
    elif al_equal(op, "vbroadcastss-yx"):
        return 166
    elif al_equal(op, "vcvtps2pd-yx"):
        return 167
    elif al_equal(op, "vpmovsxdq-ym"):
        return 171
    elif al_equal(op, "vpaddq-yyy"):
        return 172
    elif al_equal(op, "vpmovsxdq-yx"):
        return 173
    elif al_equal(op, "vpor-yyy"):
        return 174
    elif al_equal(op, "vfmadd213pd-yyy"):
        return 175
    elif al_equal(op, "vfmadd213ps-yyy"):
        return 176
    elif al_equal(op, "vpsubq-yyy"):
        return 249
    elif al_equal(op, "vpand-yyy"):
        return 250
    elif al_equal(op, "vpmuludq-yyy"):
        return 251
    elif al_equal(op, "vpunpcklqdq-yyy"):
        return 252
    elif al_equal(op, "vpsrlq-yyi"):
        return 253
    elif al_equal(op, "vpsllq-yyi"):
        return 254
    elif al_equal(op, "vpshufd-yyi"):
        return 255
    elif al_equal(op, "vpbroadcastq-yx"):
        return 256
    elif al_equal(op, "vinserti128-yyxi"):
        return 257
    elif al_equal(op, "vextracti128-xyi"):
        return 258
    elif al_equal(op, "vmovq-xr"):
        return 259
    elif al_equal(op, "vmovq-rx"):
        return 260
    elif al_equal(op, "vpmullq-yyy"):
        return 264
    elif al_equal(op, "vprolq-yyi"):
        return 265
    elif al_equal(op, "vpcmpgtb-yyy"):
        return 268
    elif al_equal(op, "vpcmpgtd-yyy"):
        return 269
    elif al_equal(op, "vcmppd-yyyi"):
        return 270
    elif al_equal(op, "vmovmskps-ry"):
        return 271
    elif al_equal(op, "vmovmskpd-ry"):
        return 272
    else:
        return xa_op_id_bad(op)

# Dispatch an IR mnemonic string (or passthrough integer ID) by first byte to its numeric opcode.
def xa_op_id(op) -> int:
    if numberp(op):
        return op
    elif al_num_eq(al_len(op), 0):
        raise RuntimeError("Empty IR opcode")
    else:
        __xar_case_k = al_at(op, 0)
        if al_equal(__xar_case_k, 97):
            return xa_op_id_a(op)
        elif al_equal(__xar_case_k, 98):
            if al_equal(op, "bsf-rr"):
                return 78
            elif al_equal(op, "bsr-rr"):
                return 139
            elif al_equal(op, "bswap32"):
                return 138
            elif al_equal(op, "bswap64"):
                return 207
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 99):
            return xa_op_id_c(op)
        elif al_equal(__xar_case_k, 100):
            if al_equal(op, "div-r"):
                return 65
            elif al_equal(op, "div-r32"):
                return 238
            elif al_equal(op, "divsd-xx"):
                return 89
            elif al_equal(op, "divpd-xx"):
                return 208
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 102):
            if al_equal(op, "fence"):
                return 186
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 104):
            if al_equal(op, "hlt"):
                return 237
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 105):
            if al_equal(op, "imul-rr"):
                return 37
            elif al_equal(op, "imul-r"):
                return 64
            elif al_equal(op, "idiv-r"):
                return 66
            elif al_equal(op, "imul-rri"):
                return 77
            elif al_equal(op, "in-al-dx"):
                return 227
            elif al_equal(op, "in-ax-dx"):
                return 228
            elif al_equal(op, "in-eax-dx"):
                return 229
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 106):
            if al_equal(op, "jcc"):
                return 5
            elif al_equal(op, "jcc-s"):
                return 6
            elif al_equal(op, "jmp"):
                return 7
            elif al_equal(op, "jmp-s"):
                return 8
            elif al_equal(op, "jmp-r"):
                return 60
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 108):
            if al_equal(op, "label"):
                return 0
            elif al_equal(op, "lea-rm"):
                return 14
            elif al_equal(op, "lea-rip"):
                return 15
            elif al_equal(op, "lea-sib"):
                return 148
            elif al_equal(op, "lock-xadd-mr"):
                return 72
            elif al_equal(op, "lock-xchg-mr"):
                return 73
            elif al_equal(op, "lock-cmpxchg-mr"):
                return 74
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 109):
            return xa_op_id_m(op)
        elif al_equal(__xar_case_k, 110):
            if al_equal(op, "neg-r"):
                return 61
            elif al_equal(op, "not-r"):
                return 62
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 111):
            if al_equal(op, "or-rr"):
                return 25
            elif al_equal(op, "or-ri"):
                return 32
            elif al_equal(op, "out-dx-al"):
                return 230
            elif al_equal(op, "out-dx-ax"):
                return 231
            elif al_equal(op, "out-dx-eax"):
                return 232
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 112):
            return xa_op_id_p(op)
        elif al_equal(__xar_case_k, 113):
            if al_equal(op, "quad-data"):
                return 46
            elif al_equal(op, "quad-label"):
                return 47
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 114):
            if al_equal(op, "ret"):
                return 21
            elif al_equal(op, "rep-movsb"):
                return 54
            elif al_equal(op, "rep-movsq"):
                return 55
            elif al_equal(op, "rep-stosb"):
                return 243
            elif al_equal(op, "rep-stosq"):
                return 244
            elif al_equal(op, "rdtsc"):
                return 68
            elif al_equal(op, "ror-ri32"):
                return 137
            elif al_equal(op, "ror-ri64"):
                return 183
            elif al_equal(op, "rdgsbase"):
                return 177
            elif al_equal(op, "rdmsr"):
                return 233
            elif al_equal(op, "rdrand-r"):
                return 235
            elif al_equal(op, "rdseed-r"):
                return 236
            elif al_equal(op, "roundsd-xxi"):
                return 262
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 115):
            return xa_op_id_s(op)
        elif al_equal(__xar_case_k, 116):
            if al_equal(op, "test-ri"):
                return 13
            elif al_equal(op, "test-rr"):
                return 28
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 117):
            if al_equal(op, "ucomisd-xx"):
                return 91
            elif al_equal(op, "unpcklpd-xx"):
                return 101
            elif al_equal(op, "unpckhpd-xx"):
                return 102
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 118):
            return xa_op_id_v(op)
        elif al_equal(__xar_case_k, 119):
            if al_equal(op, "wrgsbase"):
                return 178
            elif al_equal(op, "wrmsr"):
                return 234
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 120):
            if al_equal(op, "xor-rr"):
                return 27
            elif al_equal(op, "xor-rr32"):
                return 163
            elif al_equal(op, "xor-ri"):
                return 33
            elif al_equal(op, "xgetbv"):
                return 104
            else:
                return xa_op_id_bad(op)
        elif al_equal(__xar_case_k, 122):
            if al_equal(op, "zero-bytes"):
                return 49
            else:
                return xa_op_id_bad(op)
        else:
            return xa_op_id_bad(op)

# Tail-recursively convert any string-head IR instructions into dense numeric-opcode form.
def xa_norm_insts_loop(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if numberp(op):
            return xa_norm_insts_loop(tail(xs), cons(ins, acc))
        else:
            nins = cons(xa_op_id(op), tail(ins))
            return xa_norm_insts_loop(tail(xs), cons(nins, acc))

# Fast-path scan checking whether an instruction list still contains string mnemonics needing normalization.
def xa_has_str_op_p(xs):
    if (xs is None):
        return None
    elif (numberp(head(head(xs))) is None):
        return True
    else:
        return xa_has_str_op_p(tail(xs))

# Normalize an IR stream to numeric opcodes only if any string mnemonics are present.
def xa_norm_insts(xs):
    if (xa_has_str_op_p(xs) is None):
        return xs
    else:
        return xa_norm_insts_loop(xs, None)

# Prepend a zero-operand x86-64 IR instruction onto a reverse instruction accumulator.
def xa_op0(op, acc):
    return cons([xa_op_id(op)], acc)

# Prepend a one-operand x86-64 IR instruction onto a reverse instruction accumulator.
def xa_op1(op, x, acc):
    return cons([xa_op_id(op), x], acc)

# Prepend a two-operand x86-64 IR instruction onto a reverse instruction accumulator.
def xa_op2(op, x, y, acc):
    return cons([xa_op_id(op), x, y], acc)

# Prepend a three-operand x86-64 IR instruction onto a reverse instruction accumulator.
def xa_op3(op, x, y, z, acc):
    return cons([xa_op_id(op), x, y, z], acc)

# Detect symbols with the 'xa-' prefix so xa-asm/xa-emit pass helper calls through unchanged.
def xa_asm_is_xa_sym_p(s):
    if (symbolp(s) is None):
        return None
    else:
        st = string_downcase(str(s))
        return (al_bool((al_len(st) >= 3)) and al_equal(al_sub(st, 0, 3), "xa-"))

# Reject nested xa-asm/xa-emit/xa-cmod-upd/xa-fnctx-upd macros inside instruction pipelines.
def xa_asm_forbid_nested_p(s):
    if (symbolp(s) is None):
        return None
    else:
        st = string_downcase(str(s))
        return (
            al_equal(st, "xa-asm") or
            (al_equal(st, "xa-emit") or (al_equal(st, "xa-cmod-upd") or al_equal(st, "xa-fnctx-upd")))
        )

# Verify an S-expression operand list is nil-terminated before macro-expanding IR steps.
def xa_asm_proper_list_p(xs):
    if (xs is None):
        return True
    elif pairp(xs):
        return xa_asm_proper_list_p(tail(xs))
    else:
        return None

# Lower one xa-asm step into a threaded xa-op0..3 call or pass through a valid xa-* helper.
def xa_asm_step(op):
    if (symbolp(op) and (not (op is None)) and (not al_eq(op, True))):
        if al_truthy(xa_asm_forbid_nested_p(op)):
            raise RuntimeError(("xa-asm: nested macro step not allowed: " + str(op)))
        else:
            return op
    elif (pairp(op) and al_truthy(xa_asm_is_xa_sym_p(head(op)))):
        if al_truthy(xa_asm_forbid_nested_p(head(op))):
            raise RuntimeError(("xa-asm: nested macro step not allowed: " + str(head(op))))
        else:
            return op
    elif (pairp(op) and symbolp(head(op)) and al_truthy(xa_asm_proper_list_p(tail(op)))):
        mn = string_downcase(str(head(op)))
        id = xa_op_id(mn)
        args = tail(op)
        n = xa_list_len(args)
        if al_equal(n, 0):
            return [sym("xa-op0"), id]
        elif al_equal(n, 1):
            return [sym("xa-op1"), id, nth(0, args)]
        elif al_equal(n, 2):
            return [sym("xa-op2"), id, nth(0, args), nth(1, args)]
        elif al_equal(n, 3):
            return [sym("xa-op3"), id, nth(0, args), nth(1, args), nth(2, args)]
        else:
            raise RuntimeError(("xa-asm: invalid operand count for " + mn))
    else:
        raise RuntimeError("xa-asm: invalid instruction form")

# Tail-recursively expand every step in an xa-asm body into a list of ->> pipeline forms.
def xa_asm_steps_loop(ops, acc):
    if (ops is None):
        return reverse(acc)
    else:
        return xa_asm_steps_loop(tail(ops), cons(xa_asm_step(head(ops)), acc))

# Compile-time macro threading x86-64 IR instructions onto a reverse accumulator via ->>.
# macro
def xa_asm(acc, *ops):
    return cons(sym("->>"), cons(acc, xa_asm_steps_loop(ops, None)))

# Lower one xa-emit step into an xa-cmod-emit call or pass through a valid xa-* module helper.
def xa_emit_step(op):
    if (symbolp(op) and (not (op is None)) and (not al_eq(op, True))):
        if al_truthy(xa_asm_forbid_nested_p(op)):
            raise RuntimeError(("xa-emit: nested macro step not allowed: " + str(op)))
        else:
            return op
    elif (pairp(op) and al_truthy(xa_asm_is_xa_sym_p(head(op)))):
        if al_truthy(xa_asm_forbid_nested_p(head(op))):
            raise RuntimeError(("xa-emit: nested macro step not allowed: " + str(head(op))))
        else:
            return op
    elif (pairp(op) and symbolp(head(op)) and al_truthy(xa_asm_proper_list_p(tail(op)))):
        mn = string_downcase(str(head(op)))
        id = xa_op_id(mn)
        args = tail(op)
        n = xa_list_len(args)
        if (n > 4):
            raise RuntimeError(("xa-emit: invalid operand count for " + mn))
        else:
            return [sym("xa-cmod-emit"), cons(sym("list"), cons(id, args))]
    else:
        raise RuntimeError("xa-emit: invalid instruction form")

# Tail-recursively expand every step in an xa-emit body into a list of ->> pipeline forms.
def xa_emit_steps_loop(ops, acc):
    if (ops is None):
        return reverse(acc)
    else:
        return xa_emit_steps_loop(tail(ops), cons(xa_emit_step(head(ops)), acc))

# Compile-time macro threading x86-64 IR instructions directly onto a compiler module state via ->>.
# macro
def xa_emit(mod, *ops):
    return cons(sym("->>"), cons(mod, xa_emit_steps_loop(ops, None)))

# Linear membership test over small keyword, register, and label lists.
def xa_sys_memq[A](x: A, xs: list[A]) -> bool:
    if (xs is None):
        return None
    elif al_equal(head(xs), x):
        return True
    else:
        return xa_sys_memq(x, tail(xs))

# Emit cnt pushes of rax (= tag 7 nil) to zero-initialize large GC root frames.
def xa_rt_pro_loop(cnt, acc):
    if (cnt <= 0):
        return acc
    else:
        buf = xa_asm(acc, push(0))
        return xa_rt_pro_loop((cnt - 1), buf)

# Emit cnt compact push-imm 7 instructions to initialize small GC root slots to nil.
def xa_rt_pro_push7_loop(cnt, acc):
    if (cnt <= 0):
        return acc
    else:
        buf = xa_asm(acc, push_i(7))
        return xa_rt_pro_push7_loop((cnt - 1), buf)

# Initialize extra GC-traced stack frame slots with tagged nil (7) using inline pushes or rax.
def xa_rt_pro_slots(extra, acc):
    if (extra <= 0):
        return acc
    elif (extra <= 4):
        return xa_rt_pro_push7_loop(extra, acc)
    else:
        buf = xa_asm(acc, mov_ri(0, 7))
        return xa_rt_pro_loop(extra, buf)

# Emit the standard Alien runtime GC-scannable frame prologue: push rbp, nslots tag, rbx/r14/r15, nil slots, and raw scratch.
# A frame needing more GC slots than the walkers scan fails the compile (`xa-frame-slots-check`).
def xa_rt_pro_with(nslots, rawb, acc):
    _n = xa_frame_slots_check(nslots)
    buf = xa_asm(acc, push(5))
    buf_2 = xa_asm(buf, mov_rr(5, 4))
    buf_3 = xa_asm(buf_2, push_i(nslots))
    buf_4 = xa_asm(buf_3, push(3))
    buf_5 = xa_asm(buf_4, push(14))
    buf_6 = xa_asm(buf_5, push(15))
    extra = (nslots - 3)
    buf_7 = xa_rt_pro_slots(extra, buf_6)
    if (rawb > 0):
        return xa_asm(buf_7, sub_ri(4, rawb))
    else:
        return buf_7

# Emit the standard Alien runtime frame epilogue restoring r15/r14/rbx/rsp/rbp and returning.
def xa_rt_epi_onto(acc):
    return xa_asm(acc, mov_rm(15, 5, -32), mov_rm(14, 5, -24), mov_rm(3, 5, -16), mov_rr(4, 5), pop(5), ret())

# Emit a NUL-terminated 8-byte-aligned C string literal into .data under label lbl (shared by the
# portable-runtime and AIR XAO data emitters).
def xa_rt_data_cstr(lbl, text, acc):
    return xa_asm(acc, label(lbl), ascii(text), zero_bytes(1), align8())

# Emit a byte-addressed C string without padding; callers must align any following tagged objects.
def xa_rt_data_packed_cstr(lbl, text, acc):
    return xa_asm(acc, label(lbl), ascii(text), zero_bytes(1))

# Emit a labeled 64-bit integer scalar word into .data.
def xa_rt_data_q(lbl, val, acc):
    buf = xa_asm(acc, label(lbl))
    return xa_asm(buf, quad_data(val))

# Convert a 0-based local frame slot index to its negative rbp byte offset below the saved prologue registers
# (shared by the buffer-based init/quote emitters).
def xa_slot_off(slot: int) -> int:
    s8 = (slot * 8)
    return (-40 - s8)

# Largest GC slot count a counted frame may declare in its `[fp-8]` header: the runtime GC stack walkers scan a frame
# only while that header is below 65536, so the slots of a larger frame would never be traced or updated.
def xa_frame_max_slots() -> int:
    return 65535

# Return `nslots` when a counted frame of that many GC slots stays within `xa-frame-max-slots`; otherwise fail the
# compile, since the GC would silently skip the whole frame and leave its objects stale after the first collection.
def xa_frame_slots_check(nslots: int) -> int:
    if (nslots > xa_frame_max_slots()):
        raise RuntimeError(("Frame error: a counted GC frame needs " + (str(nslots) + " slots, above the 65535 the GC stack walkers scan (nest quoted literals less deeply or split the function)")))
    else:
        return nslots

# Highest init-frame GC slot a quoted `#(...)` literal may stage its elements in for one `rt_b_vec` call (16 KiB of
# slots, half the 4096-slot sandbox frame cap). A literal whose `n` staging slots would end past it is built in place in
# a heap vector instead (one slot), which keeps every startup init frame small and far below `xa-frame-max-slots`
# however wide its quoted vectors are.
def xa_init_qvec_slot_budget() -> int:
    return 2048

# True when a quoted vector literal of `n` elements whose staging slots start at init-frame slot `slot` evaluates its
# elements into consecutive GC slots for `rt_b_vec`; nil selects the in-place build (`rt_w2p_alloc_vec_nil`, then one
# `rt_rem_slot` barrier store per element). Every x86-64 and AArch64 quote emitter and slot counter uses this test.
def xa_init_qvec_staged_p(slot: int, n: int) -> bool:
    return al_bool((al_wrap((slot + n)) <= xa_init_qvec_slot_budget()))

# Emits one static 40-byte first-class builtin closure descriptor (header 10272, entry label, arity, nenv=0, self=nil),
# self-aligned to 8 bytes: its tagged value is address + 4, so an odd start after an unaligned record reads as tag 5.
def xa_rt_data_bclo(clbl, flbl, arity, acc):
    return xa_asm(acc, align8(), label(clbl), quad_data(10272), quad_label(flbl), quad_data(arity), quad_data(0), quad_data(7))

# Pack an even-length list of 32-bit unsigned constants into little-endian 64-bit .data quad words.
def xa_rt_act_emit_u32s_onto(xs, acc):
    if (xs is None):
        return acc
    else:
        w0 = head(xs)
        w1 = nth(1, xs)
        q = ((w1 * 4294967296) + w0)
        return xa_rt_act_emit_u32s_onto(tail(tail(xs)), xa_asm(acc, quad_data(q)))

# Return the 64 FIPS 180-4 SHA-256 round constants K[0..63].
def xa_rt_act_sha_k_list():
    return [
        1116352408,
        1899447441,
        3049323471,
        3921009573,
        961987163,
        1508970993,
        2453635748,
        2870763221,
        3624381080,
        310598401,
        607225278,
        1426881987,
        1925078388,
        2162078206,
        2614888103,
        3248222580,
        3835390401,
        4022224774,
        264347078,
        604807628,
        770255983,
        1249150122,
        1555081692,
        1996064986,
        2554220882,
        2821834349,
        2952996808,
        3210313671,
        3336571891,
        3584528711,
        113926993,
        338241895,
        666307205,
        773529912,
        1294757372,
        1396182291,
        1695183700,
        1986661051,
        2177026350,
        2456956037,
        2730485921,
        2820302411,
        3259730800,
        3345764771,
        3516065817,
        3600352804,
        4094571909,
        275423344,
        430227734,
        506948616,
        659060556,
        883997877,
        958139571,
        1322822218,
        1537002063,
        1747873779,
        1955562222,
        2024104815,
        2227730452,
        2361852424,
        2428436474,
        2756734187,
        3204031479,
        3329325298
    ]

# Emit one 4-round Intel SHA-NI group g (0..15) with interleaved message schedule expansion.
# Expects rsi=block64, r8=&K32[0], xmm1=STATE0[A,B,E,F], xmm2=STATE1[C,D,G,H], xmm8=SHUF_MASK,
# xmm3..xmm6 preloaded & byte-swapped with W[0..15], and xmm11..xmm14 preloaded with K[0..3].
# Places `pshufd xmm0, xmm0, 14` immediately after the first `sha256rnds2` to hide its latency behind msg2.
def xa_rt_act_emit_shani_group_onto(g, acc):
    m0 = (3 + (g & 3))
    m1 = (3 + ((g + 1) & 3))
    m3 = (3 + ((g + 3) & 3))
    koff = (g * 16)
    a2 = (
        xa_asm(acc, movdqa_xx(0, (11 + g)), paddd_xx(0, m0), sha256rnds2_xx(2, 1), pshufd_xxi(0, 0, 14))
        if (g < 4)
        else xa_asm(acc, movdqu_xm(0, 8, koff), paddd_xx(0, m0), sha256rnds2_xx(2, 1), pshufd_xxi(0, 0, 14))
    )
    a3 = (
        xa_asm(a2, movdqa_xx(7, m0), palignr_xxi(7, m3, 4), paddd_xx(m1, 7), sha256msg2_xx(m1, m0))
        if ((g >= 3) and (g <= 14))
        else a2
    )
    a4 = (xa_asm(a3, sha256msg1_xx(m3, m0)) if ((g >= 1) and (g <= 12)) else a3)
    return xa_asm(a4, sha256rnds2_xx(1, 2))

# Tail-recursively emit all 16 4-round SHA-NI groups (rounds 0..63).
def xa_rt_act_emit_shani_groups_loop(g, acc):
    if (g >= 16):
        return acc
    else:
        return xa_rt_act_emit_shani_groups_loop((g + 1), xa_rt_act_emit_shani_group_onto(g, acc))

# Emit the shared 64-round SHA-NI block compression core: preloads all 4 message words W[0..15] up front,
# saves initial STATE0/STATE1 in xmm9/xmm10, runs 16 4-round groups using preloaded K[0..3] in xmm11..xmm14,
# and accumulates back into xmm1/xmm2. Preserves GPRs, xmm8, and xmm11..xmm14; clobbers xmm0, xmm3..7, xmm9..10.
def xa_rt_act_emit_shani_64rounds_onto(acc):
    __th_1 = xa_asm(acc, movdqu_xm(3, 6, 0), movdqu_xm(4, 6, 16), movdqu_xm(5, 6, 32), movdqu_xm(6, 6, 48), pshufb_xx(3, 8), pshufb_xx(4, 8), pshufb_xx(5, 8), pshufb_xx(6, 8), movdqa_xx(9, 1), movdqa_xx(10, 2))
    __th_2 = xa_rt_act_emit_shani_groups_loop(0, __th_1)
    __th_3 = xa_op2("paddd-xx", 1, 9, __th_2)
    return xa_op2("paddd-xx", 2, 10, __th_3)

# Return the 6-byte encoding of SSE4.2 `crc32 rax, qword ptr [rsi]` (F2 48 0F 38 F1 06).
def xa_rt_crc32c_q_bytes():
    return bytes_concat([bytes_byte(242), bytes_byte(72), bytes_byte(15), bytes_byte(56), bytes_byte(241), bytes_byte(6)])

# Return the 5-byte encoding of SSE4.2 `crc32 eax, byte ptr [rsi]` (F2 0F 38 F0 06).
def xa_rt_crc32c_b_bytes():
    return bytes_concat([bytes_byte(242), bytes_byte(15), bytes_byte(56), bytes_byte(240), bytes_byte(6)])

# Emit the x86-64 SSE4.2 (+ optional PCLMULQDQ / AVX2+VPCLMULQDQ) CRC32C leaf `rt_crc32c_hw(rdi=seed_u32, rsi=ptr, rdx=len) -> rax=crc_u32`.
# Frameless SysV nogc leaf; callers gate on `(rt_has_sse42 & 1) != 0` (`1`=SSE4.2, `3`=SSE4.2+PCLMUL, `7`=+VPCLMUL, `2`=SW).
# Negative len runs `m4b_detect_sse42` and returns the flag stored.
def xa_rt_crc32c_hw_onto(acc):
    a0 = xa_asm(acc, label("rt_crc32c_hw"), cmp_ri(2, 0), jcc("l", ".Lrt_crc32c_hw_probe"), mov_rr32(0, 7), not_r(0), mov_rr32(0, 0))
    a1 = xa_rt_crc32c_fast_onto(a0)
    return xa_asm(a1, label(".Lrt_crc32c_hw_1w"), cmp_ri(2, 8), jcc("b", ".Lrt_crc32c_hw_tail"), label(".Lrt_crc32c_hw_q"), ascii(xa_rt_crc32c_q_bytes()), add_ri(6, 8), sub_ri(2, 8), cmp_ri(2, 8), jcc("ae", ".Lrt_crc32c_hw_q"), label(".Lrt_crc32c_hw_tail"), cmp_ri(2, 0), jcc("e", ".Lrt_crc32c_hw_done"), label(".Lrt_crc32c_hw_b"), ascii(xa_rt_crc32c_b_bytes()), add_ri(6, 1), sub_ri(2, 1), jcc("ne", ".Lrt_crc32c_hw_b"), label(".Lrt_crc32c_hw_done"), not_r(0), mov_rr32(0, 0), ret(), label(".Lrt_crc32c_hw_probe"), call("m4b_detect_sse42"), mov_rrip(0, "rt_has_sse42"), ret(), xa_rt_crc32c_detect_onto)

# Emit `m4b_detect_sse42()`, called by `m4b_detect_cpu_features`: sets `rt_has_sse42` to 1 when CPUID.1:ECX bit 20
# (SSE4.2) is set and `ALIEN_NO_SSE42=1` is absent from the environment, else to 2 (portable CRC32C loop). Keeps rbx.
def xa_rt_crc32c_detect_onto(acc):
    return xa_asm(acc, label("m4b_detect_sse42"), push(3), mov_ri(0, 1), xor_rr(1, 1), cpuid(), pop(3), mov_ri(0, 2), test_ri(1, 1048576), jcc("e", ".Lrt_sse42_store"), mov_rrip(8, "rt_cli_envp"), cmp_ri(8, 0), jcc("e", ".Lrt_sse42_set"), label(".Lrt_sse42_env_lp"), mov_rm(9, 8, 0), cmp_ri(9, 0), jcc("e", ".Lrt_sse42_set"), add_ri(8, 8), lea_rip(10, ".Lrt_sse42_env_key"), mov_ri(11, 15), label(".Lrt_sse42_env_cmp"), cmp_ri(11, 0), jcc("e", ".Lrt_sse42_env_hit"), movzx_rm8(0, 9, 0), movzx_rm8(2, 10, 0), cmp_rr(0, 2), jcc("ne", ".Lrt_sse42_env_lp"), add_ri(9, 1), add_ri(10, 1), sub_ri(11, 1), jmp(".Lrt_sse42_env_cmp"), label(".Lrt_sse42_env_hit"), movzx_rm8(0, 9, 0), cmp_ri(0, 49), jcc("ne", ".Lrt_sse42_env_lp"), movzx_rm8(0, 9, 1), cmp_ri(0, 0), jcc("e", ".Lrt_sse42_no"), jmp(".Lrt_sse42_env_lp"), label(".Lrt_sse42_no"), mov_ri(0, 2), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_set"), mov_ri(0, 1), test_ri(1, 2), jcc("e", ".Lrt_sse42_store"), mov_ri(0, 3), mov_rr(10, 1), and_ri(10, 402653184), cmp_ri(10, 402653184), jcc("ne", ".Lrt_sse42_store"), mov_rrip(8, "rt_has_sse42"), test_ri(8, 8), jcc("ne", ".Lrt_sse42_cap3_sticky"), mov_rrip(8, "rt_cli_envp"), cmp_ri(8, 0), jcc("e", ".Lrt_sse42_vpchk"), label(".Lrt_sse42_noavx_lp"), mov_rm(9, 8, 0), cmp_ri(9, 0), jcc("e", ".Lrt_sse42_vpchk"), add_ri(8, 8), lea_rip(10, ".Lrt_sse42_noavx_key"), mov_ri(11, 14), label(".Lrt_sse42_noavx_cmp"), cmp_ri(11, 0), jcc("e", ".Lrt_sse42_noavx_hit"), movzx_rm8(0, 9, 0), movzx_rm8(2, 10, 0), cmp_rr(0, 2), jcc("ne", ".Lrt_sse42_noavx_lp"), add_ri(9, 1), add_ri(10, 1), sub_ri(11, 1), jmp(".Lrt_sse42_noavx_cmp"), label(".Lrt_sse42_noavx_hit"), movzx_rm8(0, 9, 0), cmp_ri(0, 49), jcc("ne", ".Lrt_sse42_noavx_lp"), movzx_rm8(0, 9, 1), cmp_ri(0, 0), jcc("e", ".Lrt_sse42_cap3"), jmp(".Lrt_sse42_noavx_lp"), label(".Lrt_sse42_cap3"), mov_ri(0, 3), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_vpchk"), push(3), mov_ri(0, 0), cpuid(), cmp_ri(0, 7), jcc("b", ".Lrt_sse42_novp"), xor_rr(1, 1), xgetbv(), and_ri(0, 6), cmp_ri(0, 6), jcc("ne", ".Lrt_sse42_novp"), mov_ri(0, 7), xor_rr(1, 1), cpuid(), test_ri(3, 32), jcc("e", ".Lrt_sse42_novp"), test_ri(1, 1024), jcc("e", ".Lrt_sse42_novp"), pop(3), mov_ri(0, 7), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_novp"), pop(3), mov_ri(0, 3), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_cap3_sticky"), mov_ri(0, 11), label(".Lrt_sse42_store"), mov_ripr("rt_has_sse42", 0), ret(), label(".Lrt_sse42_env_key"), ascii("ALIEN_NO_SSE42="), label(".Lrt_sse42_noavx_key"), ascii("ALIEN_NO_AVX2="))

# Emit `rt_x64_detect_avx2_fma()` and `rt_x64_detect_avx512vl_dq()`: probe CPUID + OSXSAVE + XGETBV(0) + F16C + AVX2
# and AVX-512F+DQ+VL for C-hosted `--out-obj`/`--lib`/ACR/Win64 binaries. Preserves rbx, rsi, rdi (SysV & Win64 safe).
def xa_rt_x64_detect_avx2_onto(acc):
    return xa_asm(acc, label("rt_x64_detect_avx2_fma"), push(3), xor_rr(0, 0), mov_ripr("rt_has_avx512vl_dq", 0), cpuid(), mov_rr(8, 0), cmp_ri(8, 1), jcc("b", ".Lrt_det_avx2_done"), mov_ri(0, 1), cpuid(), mov_rr(9, 1), mov_rr(10, 9), and_ri(10, 939524096), cmp_ri(10, 939524096), jcc("ne", ".Lrt_det_chk_avx2"), xor_rr(1, 1), xgetbv(), and_ri(0, 6), cmp_ri(0, 6), jcc("ne", ".Lrt_det_avx2_done"), mov_ri(0, 1), mov_ripr("rt_has_f16c", 0), label(".Lrt_det_chk_avx2"), cmp_ri(8, 7), jcc("b", ".Lrt_det_avx2_done"), mov_rr(10, 9), and_ri(10, 402657280), cmp_ri(10, 402657280), jcc("ne", ".Lrt_det_avx2_done"), xor_rr(1, 1), xgetbv(), and_ri(0, 6), cmp_ri(0, 6), jcc("ne", ".Lrt_det_avx2_done"), mov_ri(0, 7), xor_rr(1, 1), cpuid(), test_ri(3, 32), jcc("e", ".Lrt_det_avx2_done"), mov_ri(0, 1), mov_ripr("rt_has_avx2_fma", 0), label(".Lrt_det_avx2_done"), pop(3), ret(), label("rt_x64_detect_avx512vl_dq"), push(3), mov_rrip(0, "rt_has_avx2_fma"), cmp_ri(0, 0), jcc("e", ".Lrt_det_a512_done"), mov_ri(0, 7), xor_rr(1, 1), cpuid(), shr_ri(3, 16), and_ri(3, 32771), cmp_ri(3, 32771), jcc("ne", ".Lrt_det_a512_done"), xor_rr(1, 1), xgetbv(), and_ri(0, 230), cmp_ri(0, 230), jcc("ne", ".Lrt_det_a512_done"), mov_ri(0, 1), mov_ripr("rt_has_avx512vl_dq", 0), label(".Lrt_det_a512_done"), pop(3), ret())

# Compare two equal-length strings right-to-left so label suffixes (e.g. .L123) diverge immediately.
def xa_str_cmp_rev(s1: str, s2: str, idx: int) -> int:
    if (idx < 0):
        return 0
    else:
        c1 = al_at(s1, idx)
        c2 = al_at(s2, idx)
        if (c1 < c2):
            return -1
        elif (c1 > c2):
            return 1
        else:
            return xa_str_cmp_rev(s1, s2, al_wrap((idx - 1)))

# Fast length-first, reverse-byte string comparator providing a total order for AVL symbol trees.
def xa_str_cmp(s1: str, s2: str) -> int:
    if al_equal(s1, s2):
        return 0
    else:
        l1 = al_len(s1)
        l2 = al_len(s2)
        if (l1 < l2):
            return -1
        elif (l1 > l2):
            return 1
        else:
            return xa_str_cmp_rev(s1, s2, al_wrap((l1 - 1)))

# Return the greater of two numbers (used for AVL subtree height maintenance).
def xa_max2(x, y):
    if (x > y):
        return x
    else:
        return y

# Insert or update a key-value entry in an immutable Stage-0 AVL map.
def xa_avl_put(k, v, tr):
    return map_put(({} if (tr is None) else tr), k, v)

# Look up a string key in an AVL tree, returning (t . val) if present or nil if absent.
def xa_avl_get(k, tr):
    if (tr is None):
        return None
    else:
        v = tr.get(k)
        if (v is None):
            if (k in tr):
                return cons(True, None)
            else:
                return None
        else:
            return cons(True, v)

# Look up a key in a hash-map symbol table, returning (t . val) to disambiguate stored nil from absent.
def xa_sb_get(s, sb):
    if (sb is None):
        return None
    else:
        v = sb.get(s)
        if (v is None):
            if (s in sb):
                return cons(True, None)
            else:
                return None
        else:
            return cons(True, v)

# Insert or update a key in a hash-map symbol table, lazily allocating the map when nil.
def xa_sb_put(s, v, sb):
    return map_put(({} if (sb is None) else sb), s, v)

# Non-consing lookup: returns the stored value directly (nil if absent).
# ONLY use on maps whose stored values are never nil (else absent vs nil is ambiguous).
def xa_sb_get_val(s, sb):
    if (sb is None):
        return None
    else:
        return sb.get(s)

# Non-consing membership test.
def xa_sb_has_p(s, sb):
    if (sb is None):
        return None
    else:
        return al_bool((s in sb))

# Record a label's address/entry in the assembler label map, lazily creating the map if nil.
def xa_lbl_put(lbl, v, ltbl):
    return map_put(({} if (ltbl is None) else ltbl), lbl, v)

# Map x86-64 GPR number 0..15 to its 64-bit Intel/GAS register name (rax..r15).
def xa_reg_name(r: int) -> str:
    __xar_case_k = r
    if al_equal(__xar_case_k, 0):
        return "rax"
    elif al_equal(__xar_case_k, 1):
        return "rcx"
    elif al_equal(__xar_case_k, 2):
        return "rdx"
    elif al_equal(__xar_case_k, 3):
        return "rbx"
    elif al_equal(__xar_case_k, 4):
        return "rsp"
    elif al_equal(__xar_case_k, 5):
        return "rbp"
    elif al_equal(__xar_case_k, 6):
        return "rsi"
    elif al_equal(__xar_case_k, 7):
        return "rdi"
    elif al_equal(__xar_case_k, 8):
        return "r8"
    elif al_equal(__xar_case_k, 9):
        return "r9"
    elif al_equal(__xar_case_k, 10):
        return "r10"
    elif al_equal(__xar_case_k, 11):
        return "r11"
    elif al_equal(__xar_case_k, 12):
        return "r12"
    elif al_equal(__xar_case_k, 13):
        return "r13"
    elif al_equal(__xar_case_k, 14):
        return "r14"
    else:
        return "r15"

# Map x86-64 GPR number 0..15 to its low 8-bit register name (al..r15b).
def xa_reg8_name(r: int) -> str:
    __xar_case_k = r
    if al_equal(__xar_case_k, 0):
        return "al"
    elif al_equal(__xar_case_k, 1):
        return "cl"
    elif al_equal(__xar_case_k, 2):
        return "dl"
    elif al_equal(__xar_case_k, 3):
        return "bl"
    elif al_equal(__xar_case_k, 4):
        return "spl"
    elif al_equal(__xar_case_k, 5):
        return "bpl"
    elif al_equal(__xar_case_k, 6):
        return "sil"
    elif al_equal(__xar_case_k, 7):
        return "dil"
    elif al_equal(__xar_case_k, 8):
        return "r8b"
    elif al_equal(__xar_case_k, 9):
        return "r9b"
    elif al_equal(__xar_case_k, 10):
        return "r10b"
    elif al_equal(__xar_case_k, 11):
        return "r11b"
    elif al_equal(__xar_case_k, 12):
        return "r12b"
    elif al_equal(__xar_case_k, 13):
        return "r13b"
    elif al_equal(__xar_case_k, 14):
        return "r14b"
    else:
        return "r15b"

# Map x86-64 GPR number 0..15 to its 32-bit register name (eax..r15d).
def xa_reg32_name(r: int) -> str:
    __xar_case_k = r
    if al_equal(__xar_case_k, 0):
        return "eax"
    elif al_equal(__xar_case_k, 1):
        return "ecx"
    elif al_equal(__xar_case_k, 2):
        return "edx"
    elif al_equal(__xar_case_k, 3):
        return "ebx"
    elif al_equal(__xar_case_k, 4):
        return "esp"
    elif al_equal(__xar_case_k, 5):
        return "ebp"
    elif al_equal(__xar_case_k, 6):
        return "esi"
    elif al_equal(__xar_case_k, 7):
        return "edi"
    elif al_equal(__xar_case_k, 8):
        return "r8d"
    elif al_equal(__xar_case_k, 9):
        return "r9d"
    elif al_equal(__xar_case_k, 10):
        return "r10d"
    elif al_equal(__xar_case_k, 11):
        return "r11d"
    elif al_equal(__xar_case_k, 12):
        return "r12d"
    elif al_equal(__xar_case_k, 13):
        return "r13d"
    elif al_equal(__xar_case_k, 14):
        return "r14d"
    else:
        return "r15d"

# Map x86-64 GPR number 0..15 to its 16-bit register name (ax..r15w).
def xa_reg16_name(r: int) -> str:
    __xar_case_k = r
    if al_equal(__xar_case_k, 0):
        return "ax"
    elif al_equal(__xar_case_k, 1):
        return "cx"
    elif al_equal(__xar_case_k, 2):
        return "dx"
    elif al_equal(__xar_case_k, 3):
        return "bx"
    elif al_equal(__xar_case_k, 4):
        return "sp"
    elif al_equal(__xar_case_k, 5):
        return "bp"
    elif al_equal(__xar_case_k, 6):
        return "si"
    elif al_equal(__xar_case_k, 7):
        return "di"
    elif al_equal(__xar_case_k, 8):
        return "r8w"
    elif al_equal(__xar_case_k, 9):
        return "r9w"
    elif al_equal(__xar_case_k, 10):
        return "r10w"
    elif al_equal(__xar_case_k, 11):
        return "r11w"
    elif al_equal(__xar_case_k, 12):
        return "r12w"
    elif al_equal(__xar_case_k, 13):
        return "r13w"
    elif al_equal(__xar_case_k, 14):
        return "r14w"
    else:
        return "r15w"

# Format an XMM vector register index as its Intel/GAS name (xmm0..xmm15).
def xa_xmm_name(r: int) -> str:
    return ("xmm" + str(r))

# Format a YMM AVX register index as its Intel/GAS name (ymm0..ymm15).
def xa_ymm_name(r: int) -> str:
    return ("ymm" + str(r))

# Map a canonical x86-64 condition-code mnemonic (o/no/b/ae/e/ne/be/a/s/ns/l/ge/le/g) to its 4-bit opcode nibble 0..15; fail closed on any other string.
def xa_cc_code(cc: str) -> int:
    if al_num_eq(al_len(cc), 0):
        raise RuntimeError("xa-cc-code: empty condition code")
    else:
        __xar_case_k = al_at(cc, 0)
        if al_equal(__xar_case_k, 110):
            if al_equal(cc, "ne"):
                return 5
            elif al_equal(cc, "no"):
                return 1
            elif al_equal(cc, "ns"):
                return 9
            else:
                raise RuntimeError(("xa-cc-code: unknown condition code: " + cc))
        elif al_equal(__xar_case_k, 101):
            if al_equal(cc, "e"):
                return 4
            else:
                raise RuntimeError(("xa-cc-code: unknown condition code: " + cc))
        elif al_equal(__xar_case_k, 108):
            if al_equal(cc, "l"):
                return 12
            elif al_equal(cc, "le"):
                return 14
            else:
                raise RuntimeError(("xa-cc-code: unknown condition code: " + cc))
        elif al_equal(__xar_case_k, 103):
            if al_equal(cc, "g"):
                return 15
            elif al_equal(cc, "ge"):
                return 13
            else:
                raise RuntimeError(("xa-cc-code: unknown condition code: " + cc))
        elif al_equal(__xar_case_k, 97):
            if al_equal(cc, "a"):
                return 7
            elif al_equal(cc, "ae"):
                return 3
            else:
                raise RuntimeError(("xa-cc-code: unknown condition code: " + cc))
        elif al_equal(__xar_case_k, 98):
            if al_equal(cc, "b"):
                return 2
            elif al_equal(cc, "be"):
                return 6
            else:
                raise RuntimeError(("xa-cc-code: unknown condition code: " + cc))
        elif al_equal(__xar_case_k, 111):
            if al_equal(cc, "o"):
                return 0
            else:
                raise RuntimeError(("xa-cc-code: unknown condition code: " + cc))
        elif al_equal(__xar_case_k, 115):
            if al_equal(cc, "s"):
                return 8
            else:
                raise RuntimeError(("xa-cc-code: unknown condition code: " + cc))
        else:
            raise RuntimeError(("xa-cc-code: unknown condition code: " + cc))

# Format the low 8 bits of an integer as a two-character lowercase hex string via table slice.
def xa_hex_byte(b: int) -> str:
    u = (b & 255)
    off = al_wrap((u << 1))
    return al_sub("000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9fa0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebfc0c1c2c3c4c5c6c7c8c9cacbcccdcecfd0d1d2d3d4d5d6d7d8d9dadbdcdddedfe0e1e2e3e4e5e6e7e8e9eaebecedeeeff0f1f2f3f4f5f6f7f8f9fafbfcfdfeff", off, al_wrap((off + 2)))

# Build a hex string of cnt zero bytes using 8-byte chunks for fast padding.
def xa_hex_zeros_loop(cnt: int, acc: XaIrStrList) -> str:
    if (cnt <= 0):
        return xa_join_rev(acc)
    elif (cnt >= 8):
        return xa_hex_zeros_loop(al_wrap((cnt - 8)), cons("0000000000000000", acc))
    else:
        return xa_hex_zeros_loop(al_wrap((cnt - 1)), cons("00", acc))

# Tail-recursively hex-encode bytes of an ASCII/raw string slice into a chunk accumulator.
def xa_hex_str_loop(s: str, idx: int, lim: int, acc: XaIrStrList) -> str:
    if (idx >= lim):
        return xa_join_rev(acc)
    else:
        cc = al_at(s, idx)
        return xa_hex_str_loop(s, al_wrap((idx + 1)), lim, cons(xa_hex_byte(cc), acc))

# Encode a raw byte string into lowercase hex for ELF hex output.
def xa_hex_ascii(s: str) -> str:
    return xa_hex_str_loop(s, 0, al_len(s), None)

# Pack 1 machine-code byte into a tagged fixnum chunk (byte count 1 in bits 56..63).
def xa_pk1(b0: int) -> int:
    return (72057594037927936 | (b0 & 255))

# Pack 2 machine-code bytes little-endian into a single fixnum chunk (length 2 in high byte).
def xa_pk2(b0: int, b1: int) -> int:
    return (144115188075855872 | ((b0 & 255) | al_wrap(((b1 & 255) << 8))))

# Pack 3 machine-code bytes little-endian into a single fixnum chunk (length 3 in high byte).
def xa_pk3(b0: int, b1: int, b2: int) -> int:
    return (216172782113783808 | ((b0 & 255) | (al_wrap(((b1 & 255) << 8)) | al_wrap(((b2 & 255) << 16)))))

# Pack 4 machine-code bytes little-endian into a single fixnum chunk (length 4 in high byte).
def xa_pk4(b0: int, b1: int, b2: int, b3: int) -> int:
    return (288230376151711744 | ((b0 & 255) | (al_wrap(((b1 & 255) << 8)) | (al_wrap(((b2 & 255) << 16)) | al_wrap(((b3 & 255) << 24))))))

# Pack 5 machine-code bytes little-endian into a single fixnum chunk (length 5 in high byte).
def xa_pk5(b0: int, b1: int, b2: int, b3: int, b4: int) -> int:
    return (360287970189639680 | ((b0 & 255) | (al_wrap(((b1 & 255) << 8)) | (al_wrap(((b2 & 255) << 16)) | (al_wrap(((b3 & 255) << 24)) | al_wrap(((b4 & 255) << 32)))))))

# Pack 6 machine-code bytes little-endian into a single fixnum chunk (length 6 in high byte).
def xa_pk6(b0: int, b1: int, b2: int, b3: int, b4: int, b5: int) -> int:
    return (432345564227567616 | ((b0 & 255) | (al_wrap(((b1 & 255) << 8)) | (al_wrap(((b2 & 255) << 16)) | (al_wrap(((b3 & 255) << 24)) | (al_wrap(((b4 & 255) << 32)) | al_wrap(((b5 & 255) << 40))))))))

# Pack a little-endian 32-bit word into a 4-byte fixnum chunk (length 4 in bits 56..63).
def xa_pk_u32(n: int) -> int:
    return (288230376151711744 | (n & 4294967295))

# Pack 1 prefix/opcode byte followed by a little-endian 32-bit word into a 5-byte fixnum chunk.
def xa_pk1_u32(b0: int, n: int) -> int:
    return (360287970189639680 | ((b0 & 255) | al_wrap(((n & 4294967295) << 8))))

# Pack 2 prefix/opcode bytes followed by a little-endian 32-bit word into a 6-byte fixnum chunk.
def xa_pk2_u32(b0: int, b1: int, n: int) -> int:
    return (432345564227567616 | ((b0 & 255) | (al_wrap(((b1 & 255) << 8)) | al_wrap(((n & 4294967295) << 16)))))

# Pack 3 prefix/opcode/ModRM bytes followed by a little-endian 32-bit word into a 7-byte fixnum chunk.
def xa_pk3_u32(b0: int, b1: int, b2: int, n: int) -> int:
    return (504403158265495552 | ((b0 & 255) | (al_wrap(((b1 & 255) << 8)) | (al_wrap(((b2 & 255) << 16)) | al_wrap(((n & 4294967295) << 24))))))

# Emit a 64-bit little-endian integer as two 4-byte packed chunks onto the raw byte stream.
def xa_push_u64_raw(n, acc):
    if ((n >= 0) and (n <= 1152921504606846975)):
        lo = (n & 4294967295)
        hi = (n >> 32)
        return cons(xa_pk_u32(hi), cons(xa_pk_u32(lo), acc))
    else:
        lo = (n % 4294967296)
        diff = (n - lo)
        q = al_div(diff, 4294967296)
        hi = (q % 4294967296)
        a1 = cons(xa_pk_u32(lo), acc)
        return cons(xa_pk_u32(hi), a1)

# Emit cnt bytes of NOP alignment padding as few instructions using Intel/AMD/GAS canonical 1..10-byte forms
# (66 90 for 2B, 0F 1F /0 for 3..10B) pre-packed into fixnum chunks so fall-through paths decode fast.
def xa_push_nops_raw(cnt, acc):
    if (cnt <= 0):
        return acc
    elif (cnt >= 10):
        return xa_push_nops_raw(al_wrap((cnt - 10)), cons(288230376151711744, cons(432346131684339302, acc)))
    else:
        __xar_case_k = cnt
        if al_equal(__xar_case_k, 9):
            return cons(288230376151711744, cons(360287972406267750, acc))
        elif al_equal(__xar_case_k, 8):
            return cons(288230376151711744, cons(288230376160370447, acc))
        elif al_equal(__xar_case_k, 7):
            return cons(504403158273892111, acc)
        elif al_equal(__xar_case_k, 6):
            return cons(432345565370453862, acc)
        elif al_equal(__xar_case_k, 5):
            return cons(360287970194104079, acc)
        elif al_equal(__xar_case_k, 4):
            return cons(288230376155913999, acc)
        elif al_equal(__xar_case_k, 3):
            return cons(216172782113791759, acc)
        elif al_equal(__xar_case_k, 2):
            return cons(144115188075892838, acc)
        else:
            return cons(72057594037928080, acc)

# Test whether an integer fits in unsigned 32-bit range [0, 2^32 - 1] (enables shorter mov r32, imm32).
def xa_u32_fits(n):
    return (al_bool((n >= 0)) and al_bool((n <= 4294967295)))

# Test whether an integer fits in signed 32-bit range [-2^31, 2^31 - 1].
def xa_i32_fits(n):
    return (al_bool((n >= -2147483648)) and al_bool((n <= 2147483647)))

# Assert that a displacement, immediate, or branch offset fits in signed 32-bit range.
def xa_chk_i32(n, ctx):
    if al_truthy(xa_i32_fits(n)):
        return n
    else:
        raise RuntimeError(("32-bit immediate/disp/rel out of range: " + ctx))

# Test whether a displacement, immediate, or short-branch offset fits in signed 8-bit [-128, 127].
def xa_i8_fits(n: int) -> bool:
    return (al_bool((n >= -128)) and al_bool((n <= 127)))

# Return 1 if register index is extended (r8..r15 / xmm8..xmm15), else 0 for REX/VEX encoding.
def xa_reg_hi(r: int) -> int:
    if (r >= 8):
        return 1
    else:
        return 0

# Extract the low 3-bit hardware register encoding field (0..7).
def xa_reg_lo(r: int) -> int:
    return (r & 7)

# Compose an x86-64 REX prefix byte (0x40 | W<<3 | R<<2 | X<<1 | B).
def xa_rex(w: int, r: int, x: int, b: int) -> int:
    return (64 | (al_wrap((w << 3)) | (al_wrap((r << 2)) | (al_wrap((x << 1)) | b))))

# Encodes a 64-bit x86-64 REX.W (`0x48`) prefix byte with `R` and `B` high-register bits and `X=0`.
def xa_rex_w1(rhi: int, bhi: int) -> int:
    return (72 | (al_wrap((rhi << 2)) | bhi))

# Encodes a 64-bit REX.W (`0x48`) prefix byte with only the `B` register-extension bit set.
def xa_rex_b(bhi: int) -> int:
    return (72 | bhi)

# Compose an x86-64 ModR/M byte (mod<<6 | reg<<3 | rm).
def xa_modrm(m: int, reg: int, rm: int) -> int:
    return (al_wrap((m << 6)) | (al_wrap((reg << 3)) | rm))

# O1 streaming peephole emitter: folds push/pop, jmp-to-next-label, redundant movs, and dead imm loads.
# It has no lookahead, so only flag-preserving shifts by 0 are dropped here (never `add/sub/or/xor r, 0`).
def xa_peep_emit(ins, acc):
    op2 = head(ins)
    if (acc is None):
        __xar_case_k = op2
        if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 94):
            if al_num_eq(head(tail(ins)), head(tail(tail(ins)))):
                return acc
            else:
                return cons(ins, acc)
        elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
            if al_equal(head(tail(tail(ins))), 0):
                return acc
            else:
                return cons(ins, acc)
        else:
            return cons(ins, acc)
    else:
        prev = head(acc)
        op1 = head(prev)
        __xar_case_k = op2
        if al_equal(__xar_case_k, 0):
            if ((al_num_eq(op1, 7) or al_num_eq(op1, 8)) and al_equal(head(tail(prev)), head(tail(ins)))):
                return cons(ins, tail(acc))
            else:
                return cons(ins, acc)
        elif al_equal(__xar_case_k, 1):
            if al_num_eq(head(tail(ins)), head(tail(tail(ins)))):
                return acc
            elif al_num_eq(op1, 1):
                return xa_peep_fold_movmov(prev, ins, acc)
            elif (al_num_eq(op1, 4) and al_num_eq(head(tail(prev)), head(tail(ins)))):
                return xa_peep_emit(ins, tail(acc))
            else:
                return cons(ins, acc)
        elif al_equal(__xar_case_k, 2):
            if (al_num_eq(op1, 3) and
                al_num_eq(head(tail(prev)), 5) and
                al_num_eq(head(tail(tail(ins))), 5) and
                al_num_eq(head(tail(tail(prev))), head(tail(tail(tail(ins)))))):
                return xa_peep_fold_pp(head(tail(tail(tail(prev)))), head(tail(ins)), acc)
            elif (al_num_eq(op1, 2) and
                al_num_eq(head(tail(prev)), head(tail(ins))) and
                al_num_eq(head(tail(tail(prev))), head(tail(tail(ins)))) and
                al_num_eq(head(tail(tail(tail(prev)))), head(tail(tail(tail(ins))))) and
                (not al_num_eq(head(tail(prev)), head(tail(tail(prev)))))):
                return acc
            else:
                if al_num_eq(head(tail(tail(ins))), 5):
                    fw = xa_peep_fwd_storeload2(ins, acc)
                    if (fw is None):
                        return cons(ins, acc)
                    else:
                        return fw
                else:
                    return cons(ins, acc)
        elif al_equal(__xar_case_k, 4):
            if ((al_num_eq(op1, 4) or al_num_eq(op1, 1)) and al_num_eq(head(tail(prev)), head(tail(ins)))):
                return xa_peep_emit(ins, tail(acc))
            else:
                return cons(ins, acc)
        elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
            if al_equal(head(tail(tail(ins))), 0):
                return acc
            else:
                return cons(ins, acc)
        elif al_equal(__xar_case_k, 19):
            if al_num_eq(op1, 18):
                return xa_peep_fold_pp(head(tail(prev)), head(tail(ins)), tail(acc))
            else:
                return cons(ins, acc)
        elif al_equal(__xar_case_k, 79):
            if (al_num_eq(op1, 79) and
                al_num_eq(head(tail(prev)), head(tail(ins))) and
                al_num_eq(head(tail(tail(prev))), head(tail(tail(ins))))):
                return acc
            else:
                return cons(ins, acc)
        elif al_equal(__xar_case_k, 80):
            if ((al_num_eq(op1, 79) and
                    al_num_eq(head(tail(prev)), head(tail(tail(ins)))) and
                    al_num_eq(head(tail(tail(prev))), head(tail(ins)))) or
                (al_num_eq(op1, 80) and
                    al_num_eq(head(tail(prev)), head(tail(ins))) and
                    al_num_eq(head(tail(tail(prev))), head(tail(tail(ins)))))):
                return acc
            else:
                return cons(ins, acc)
        elif al_equal(__xar_case_k, 94):
            if al_num_eq(head(tail(ins)), head(tail(tail(ins)))):
                return acc
            elif (al_num_eq(op1, 94) and
                ((al_num_eq(head(tail(prev)), head(tail(tail(ins)))) and
                        al_num_eq(head(tail(tail(prev))), head(tail(ins)))) or
                    (al_num_eq(head(tail(prev)), head(tail(ins))) and
                        al_num_eq(head(tail(tail(prev))), head(tail(tail(ins))))))):
                return acc
            else:
                return cons(ins, acc)
        else:
            return cons(ins, acc)

# O1 peephole rule canceling back-to-back inverse or overwritten mov-rr pairs.
def xa_peep_fold_movmov(prev, ins, acc):
    p1 = head(tail(prev))
    p2 = head(tail(tail(prev)))
    i1 = head(tail(ins))
    i2 = head(tail(tail(ins)))
    if (al_num_eq(p1, i2) and al_num_eq(p2, i1)):
        return acc
    elif al_num_eq(p1, i1):
        if al_num_eq(p2, i2):
            return acc
        elif (not al_num_eq(i2, i1)):
            return xa_peep_emit(ins, tail(acc))
        else:
            return cons(ins, acc)
    else:
        return cons(ins, acc)

# Fold push src; pop dst into nothing (same reg) or mov-rr dst, src during O1 peephole.
def xa_peep_fold_pp(src, dst, acc):
    if al_num_eq(src, dst):
        return acc
    else:
        return xa_peep_emit([1, dst, src], acc)

# Detect flag-preserving no-op IR instructions (self-moves, shifts by 0) to drop anywhere. `add/sub/or/xor r, 0`
# are NOT listed: they rewrite ZF/SF/PF/CF/OF, so they may only be elided when the next real instruction kills EFLAGS.
def xa_peep_nop_p(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 94):
        return al_bool(al_num_eq(nth(1, ins), nth(2, ins)))
    elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
        return al_equal(nth(2, ins), 0)
    else:
        return None

# Tail-recursively drive the O1 peephole pass over an IR stream; returns `'xa-need-norm` if symbolic opcodes appear.
def xa_peep_loop(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        i1 = head(xs)
        r1 = tail(xs)
        op = head(i1)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 94):
            return xa_peep_loop(r1, xa_peep_emit(i1, acc))
        elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
            if al_equal(nth(2, i1), 0):
                return xa_peep_loop(r1, acc)
            else:
                return xa_peep_loop(r1, cons(i1, acc))
        elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33):
            if (al_equal(nth(2, i1), 0) and al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(r1)))):
                return xa_peep_loop(r1, acc)
            else:
                return xa_peep_loop(r1, cons(i1, acc))
        else:
            if numberp(op):
                return xa_peep_loop(r1, cons(i1, acc))
            else:
                return sym("xa-need-norm")

# Run the O1 peephole optimizer over an instruction list, normalizing symbolic opcodes lazily on demand (`-g`
# statement labels are kept out of its way by `xa-dws-peep`).
def xa_peephole(insts):
    if al_truthy(xa_dws_ir_marked_p(insts)):
        return xa_dws_peep(insts, None)
    else:
        res = xa_peep_loop(insts, None)
        if al_eq(res, sym("xa-need-norm")):
            return xa_peep_loop(xa_norm_insts_loop(insts, None), None)
        else:
            return res

# Test whether an instruction is a direct jmp or jcc targeting a specific label.
def xa_o2_branch_to_p(ins, lbl):
    op = head(ins)
    if (al_num_eq(op, 7) or al_num_eq(op, 8)):
        return al_equal(nth(1, ins), lbl)
    elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
        return al_equal(nth(2, ins), lbl)
    else:
        return None

# Test whether an instruction unconditionally overwrites a register without reading it first.
def xa_o2_overwrites_reg_p(ins, reg):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 16):
        return al_bool(al_num_eq(nth(1, ins), reg))
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14):
        return (al_bool(al_num_eq(nth(1, ins), reg)) and al_bool((not al_num_eq(nth(2, ins), reg))))
    else:
        return None

# Advance past consecutive numeric label definitions to inspect the first real instruction at that address.
def xa_o2_skip_labels(xs):
    if (xs is None):
        return None
    elif al_eq(head(head(xs)), 0):
        return xa_o2_skip_labels(tail(xs))
    else:
        return xs

# Promote a small jump-threading alist to a hash map when more than 8 labels are recorded.
def xa_o2_fwd_alist_to_map(xs, m):
    if (xs is None):
        return m
    else:
        e = head(xs)
        return xa_o2_fwd_alist_to_map(tail(xs), map_put(m, head(e), tail(e)))

# Insert a label -> forward-target entry into the O2 jump-threading table (alist for <=8 entries, hash map above).
def xa_o2_fwd_put(lbl, val, tbl, cnt):
    if (cnt < 8):
        return cons(cons(lbl, val), tbl)
    elif al_num_eq(cnt, 8):
        return map_put(xa_o2_fwd_alist_to_map(reverse(tbl), {}), lbl, val)
    else:
        return map_put(tbl, lbl, val)

# Build the O2 jump-threading table mapping labels that land directly on jmp or ret to their targets;
# returns `'xa-need-norm` if any symbolic (non-numeric) opcode is encountered.
def xa_o2_build_fwd_loop(xs, tbl, cnt):
    if (xs is None):
        return tbl
    else:
        ins = head(xs)
        op = head(ins)
        if al_eq(op, 0):
            nxt = xa_o2_skip_labels(tail(xs))
            if (nxt is None):
                return xa_o2_build_fwd_loop(tail(xs), tbl, cnt)
            else:
                lbl = nth(1, ins)
                ni = head(nxt)
                nop = head(ni)
                if (not numberp(nop)):
                    return sym("xa-need-norm")
                elif (al_num_eq(nop, 7) or al_num_eq(nop, 8)):
                    dst = nth(1, ni)
                    if (not al_equal(lbl, dst)):
                        return xa_o2_build_fwd_loop(tail(xs), xa_o2_fwd_put(lbl, cons(1, dst), tbl, cnt), al_wrap((cnt + 1)))
                    else:
                        return xa_o2_build_fwd_loop(tail(xs), tbl, cnt)
                elif al_num_eq(nop, 21):
                    return xa_o2_build_fwd_loop(tail(xs), xa_o2_fwd_put(lbl, cons(2, True), tbl, cnt), al_wrap((cnt + 1)))
                else:
                    return xa_o2_build_fwd_loop(tail(xs), tbl, cnt)
        elif numberp(op):
            return xa_o2_build_fwd_loop(tail(xs), tbl, cnt)
        else:
            return sym("xa-need-norm")

# Chase up to hops entries in the O2 jump-threading table, collapsing jump chains and jmp-to-ret.
def xa_o2_resolve_lbl(lbl, ftbl, hops, isjmp):
    if (hops <= 0):
        return cons(1, lbl)
    else:
        ent = xa_lbl_get_val(lbl, ftbl)
        if (ent is None):
            return cons(1, lbl)
        elif al_num_eq(head(ent), 2):
            if al_truthy(isjmp):
                return cons(2, True)
            else:
                return cons(1, lbl)
        else:
            dst = tail(ent)
            if al_equal(dst, lbl):
                return cons(1, lbl)
            else:
                return xa_o2_resolve_lbl(dst, ftbl, al_wrap((hops - 1)), isjmp)

# Rewrite jmp/jcc targets through the O2 jump-threading table (converting jmp-to-ret into ret).
def xa_o2_thread_inst(ins, ftbl):
    if (ftbl is None):
        return ins
    else:
        op = head(ins)
        if (al_num_eq(op, 7) or al_num_eq(op, 8)):
            lbl = nth(1, ins)
            res = xa_o2_resolve_lbl(lbl, ftbl, 4, True)
            if al_num_eq(head(res), 2):
                return [21]
            elif (not al_equal(tail(res), lbl)):
                return [7, tail(res)]
            else:
                return ins
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            lbl = nth(2, ins)
            res = xa_o2_resolve_lbl(lbl, ftbl, 4, None)
            if (not al_equal(tail(res), lbl)):
                return [5, nth(1, ins), tail(res)]
            else:
                return ins
        else:
            return ins

# Register-only instruction (no store, call, branch, label or implicit register) that a stack-slot reload may be
# forwarded across: returns its destination register, -1 if it writes only flags, or nil if it is not such an op.
def xa_peep_fwd_dst(x):
    __xar_case_k = head(x)
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 266):
        return nth(1, x)
    elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263):
        return -1
    else:
        return None

# Walk back over at most `k` already-emitted instructions looking for a store `mov [rbp+off], S` or prior load
# `mov R, [rbp+off]` that a reload of [rbp+off] can be forwarded from; `wmask` accumulates registers written on the
# way. Only register-only ops, conditional branches (fall-through path), and 8-byte stores (`mov-mr`/`mov-mi64`) to
# OTHER, non-overlapping rbp slots may intervene; anything writing rbp is a blocker. Returns source reg, or nil.
def xa_peep_fwd_find(xs, off, k, wmask):
    if ((xs is None) or (k <= 0)):
        return None
    else:
        x = head(xs)
        op = head(x)
        if al_num_eq(op, 3):
            if (not al_num_eq(nth(1, x), 5)):
                return None
            elif al_num_eq(nth(2, x), off):
                sr = nth(3, x)
                if (al_num_eq(sr, 5) or
                    al_num_eq(sr, 4) or
                    (not al_num_eq((wmask & al_wrap((1 << (sr & 63)))), 0))):
                    return None
                else:
                    return sr
            elif ((al_wrap((nth(2, x) - off)) >= 8) or (al_wrap((off - nth(2, x))) >= 8)):
                return xa_peep_fwd_find(tail(xs), off, al_wrap((k - 1)), wmask)
            else:
                return None
        elif al_num_eq(op, 142):
            if (al_num_eq(nth(1, x), 5) and
                ((al_wrap((nth(2, x) - off)) >= 8) or (al_wrap((off - nth(2, x))) >= 8))):
                return xa_peep_fwd_find(tail(xs), off, al_wrap((k - 1)), wmask)
            else:
                return None
        elif al_num_eq(op, 2):
            xd = nth(1, x)
            if al_num_eq(xd, 5):
                return None
            elif (al_num_eq(nth(2, x), 5) and
                al_num_eq(nth(3, x), off) and
                (not al_num_eq(xd, 4)) and
                al_num_eq((wmask & al_wrap((1 << (xd & 63)))), 0)):
                return xd
            else:
                return xa_peep_fwd_find(tail(xs), off, al_wrap((k - 1)), (wmask | al_wrap((1 << (xd & 63)))))
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            return xa_peep_fwd_find(tail(xs), off, al_wrap((k - 1)), wmask)
        else:
            xd = xa_peep_fwd_dst(x)
            if (xd is None):
                return None
            elif al_num_eq(xd, -1):
                return xa_peep_fwd_find(tail(xs), off, al_wrap((k - 1)), wmask)
            elif al_num_eq(xd, 5):
                return None
            else:
                return xa_peep_fwd_find(tail(xs), off, al_wrap((k - 1)), (wmask | al_wrap((1 << (xd & 63)))))

# Store/load-to-load forwarding: `mov [rbp+off], S` or `mov S, [rbp+off]` followed by `mov D, [rbp+off]` becomes
# `mov D, S` (or drops the reload when D = S) when intervening instructions leave S and the slot intact (no GC).
# Returns the new accumulator, or nil when the pattern does not apply.
def xa_peep_fwd_storeload2(ins, acc):
    if ((acc is None) or (not al_num_eq(head(tail(tail(ins))), 5))):
        return None
    else:
        sr = xa_peep_fwd_find(acc, head(tail(tail(tail(ins)))), 8, 0)
        if (sr is None):
            return None
        elif al_num_eq(sr, head(tail(ins))):
            return acc
        else:
            return cons([1, head(tail(ins)), sr], acc)

# O2 peephole rule folding dead lea overwrites and combining lea + mov-rm/lea displacements within i32.
def xa_peep_o2_fold_lea(prev, ins, op2, acc, rem):
    if al_num_eq(nth(1, prev), nth(1, ins)):
        if al_num_eq(op2, 4):
            return xa_peep_o2_emit(ins, tail(acc), rem)
        elif (al_num_eq(op2, 1) and (not al_num_eq(nth(2, ins), nth(1, ins)))):
            return xa_peep_o2_emit(ins, tail(acc), rem)
        elif ((al_num_eq(op2, 2) or al_num_eq(op2, 14)) and al_num_eq(nth(1, prev), nth(2, ins))):
            sum_2 = (nth(3, prev) + nth(3, ins))
            if al_truthy(xa_i32_fits(sum_2)):
                return xa_peep_o2_emit([op2, nth(1, ins), nth(2, prev), sum_2], tail(acc), rem)
            else:
                return cons(ins, acc)
        else:
            return cons(ins, acc)
    else:
        return cons(ins, acc)

# Test whether an instruction writes a register or imposes a barrier to cross-instruction peephole copy tracking.
def xa_peep_op_modifies_reg_p(ins, reg):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 112) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 171) or al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 178) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213) or al_equal(__xar_case_k, 214) or al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226) or al_equal(__xar_case_k, 249) or al_equal(__xar_case_k, 250) or al_equal(__xar_case_k, 251) or al_equal(__xar_case_k, 252) or al_equal(__xar_case_k, 253) or al_equal(__xar_case_k, 254) or al_equal(__xar_case_k, 255) or al_equal(__xar_case_k, 256) or al_equal(__xar_case_k, 257) or al_equal(__xar_case_k, 258) or al_equal(__xar_case_k, 259) or al_equal(__xar_case_k, 262) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 265) or al_equal(__xar_case_k, 268) or al_equal(__xar_case_k, 269) or al_equal(__xar_case_k, 270):
        return None
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 177) or al_equal(__xar_case_k, 260) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 266) or al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        return al_bool(al_num_eq(nth(1, ins), reg))
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 145):
        return al_bool(al_num_eq(nth(2, ins), reg))
    else:
        return True

# Test whether a single lookahead instruction is guaranteed to clobber EFLAGS without reading them.
def xa_peep_eflags_safe_next_p(ins):
    if (pairp(ins) is None):
        return None
    else:
        __xar_case_k = head(ins)
        if al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 266):
            return True
        else:
            return None

# Test whether EFLAGS is provably dead across at most `depth` straight-line non-flag-reading instructions before
# reaching an instruction that unconditionally kills EFLAGS without reading them.
def xa_peep_eflags_dead_p(xs, depth):
    if ((xs is None) or (depth <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_truthy(xa_peep_nop_p(ins)):
            return xa_peep_eflags_dead_p(tail(xs), depth)
        elif (al_num_eq(op, 50) or al_num_eq(op, 51) or al_num_eq(op, 191) or al_num_eq(op, 267)):
            return xa_peep_eflags_dead_p(tail(xs), depth)
        elif al_truthy(xa_peep_eflags_safe_next_p(ins)):
            return True
        else:
            __xar_case_k = op
            if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 248) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 261):
                return xa_peep_eflags_dead_p(tail(xs), al_wrap((depth - 1)))
            else:
                return None

# Scan lookahead instruction stream skipping nops and align directives to find the next real instruction.
def xa_peep_next_real_ins(xs):
    if (xs is None):
        return None
    elif al_truthy(xa_peep_nop_p(head(xs))):
        return xa_peep_next_real_ins(tail(xs))
    elif al_truthy((
        lambda op:
            (al_eq(op, 50) or (al_eq(op, 51) or (al_eq(op, 191) or al_eq(op, 267))))
    )(head(head(xs)))):
        return xa_peep_next_real_ins(tail(xs))
    else:
        return head(xs)

# Drop a dead pure register producer `prev2` sitting immediately behind a non-reading `mov-mr`/`mov-mi64` store
# `prev` when `ins` unconditionally overwrites `prev2`'s destination register without reading it.
def xa_peep_o2_dead_before_store(prev, ins, acc, rem):
    if (tail(acc) is None):
        return None
    else:
        prev2 = head(tail(acc))
        op2a = head(prev2)
        if (al_num_eq(op2a, 1) or
            al_num_eq(op2a, 4) or
            al_num_eq(op2a, 14) or
            (al_num_eq(op2a, 2) and al_num_eq(head(tail(tail(prev2))), 5))):
            ra = head(tail(prev2))
            op1 = head(prev)
            if (al_truthy(xa_o2_overwrites_reg_p(ins, ra)) and
                (not al_num_eq(head(tail(prev)), ra)) and
                (al_num_eq(op1, 142) or (not al_num_eq(head(tail(tail(tail(prev)))), ra)))):
                return xa_peep_o2_emit(ins, cons(prev, tail(tail(acc))), rem)
            else:
                return None
        else:
            return None

# Process mov-rr against immediate previous instruction in O2 peephole pass.
# local
def xa_peep_o2_emit_mov(prev, op1, ins, acc, rem):
    if al_num_eq(op1, 1):
        return xa_peep_o2_fold_movmov(prev, ins, acc, rem)
    elif al_num_eq(op1, 14):
        return xa_peep_o2_fold_lea(prev, ins, 1, acc, rem)
    elif (al_num_eq(op1, 4) and
        al_num_eq(head(tail(prev)), head(tail(ins))) and
        (not al_num_eq(head(tail(tail(ins))), head(tail(ins))))):
        return xa_peep_o2_emit(ins, tail(acc), rem)
    elif (al_num_eq(op1, 2) and
        al_num_eq(head(tail(tail(prev))), 5) and
        al_num_eq(head(tail(prev)), head(tail(ins))) and
        (not al_num_eq(head(tail(tail(ins))), head(tail(ins))))):
        return xa_peep_o2_emit(ins, tail(acc), rem)
    elif (al_num_eq(op1, 3) or al_num_eq(op1, 142)):
        ds = xa_peep_o2_dead_before_store(prev, ins, acc, rem)
        if (ds is None):
            return cons(ins, acc)
        else:
            return ds
    else:
        return cons(ins, acc)

# Fold `mov r, 0` into the shorter zero-latency `xor r64, r64` (`27`) when EFLAGS is provably dead and
# the next instruction does not immediately overwrite or copy-fold `r`.
def xa_peep_o2_zero_ri(ins, acc, rem):
    if (al_equal(head(tail(tail(ins))), 0) and
        (not (pairp(rem) and
            (al_truthy(xa_o2_overwrites_reg_p(head(rem), head(tail(ins)))) or
                (al_num_eq(head(head(rem)), 1) and al_num_eq(nth(2, head(rem)), head(tail(ins))))))) and
        al_truthy(xa_peep_eflags_dead_p(rem, 3))):
        return cons([27, head(tail(ins)), head(tail(ins))], acc)
    else:
        return cons(ins, acc)

# Handles a mov-rr step against the previous instruction, dropping swaps and redundant moves.
# local
def xa_peep_o2_emit_op1(prev, op1, ins, acc, rem):
    if al_num_eq(head(tail(ins)), head(tail(tail(ins)))):
        return acc
    elif ((not (tail(acc) is None)) and al_num_eq(head(head(tail(acc))), 1)):
        prev2 = head(tail(acc))
        ra = head(tail(prev2))
        rb = head(tail(tail(prev2)))
        i1 = head(tail(ins))
        i2 = head(tail(tail(ins)))
        if (((al_num_eq(i1, rb) and al_num_eq(i2, ra)) or (al_num_eq(i1, ra) and al_num_eq(i2, rb))) and
            (xa_peep_op_modifies_reg_p(prev, ra) is None) and
            (xa_peep_op_modifies_reg_p(prev, rb) is None)):
            return acc
        else:
            return xa_peep_o2_emit_mov(prev, op1, ins, acc, rem)
    else:
        return xa_peep_o2_emit_mov(prev, op1, ins, acc, rem)

# Handles a mov-mi step, folding it into a preceding mov, lea, store or load when safe.
# local
def xa_peep_o2_emit_op2(prev, op1, ins, acc, rem):
    if al_num_eq(op1, 1):
        if (al_num_eq(head(tail(prev)), head(tail(ins))) and
            al_num_eq(head(tail(prev)), head(tail(tail(ins))))):
            return xa_peep_o2_emit([2, head(tail(ins)), head(tail(tail(prev))), head(tail(tail(tail(ins))))], tail(acc), rem)
        else:
            return xa_peep_o2_emit_copy3(prev, ins, acc, rem)
    elif al_num_eq(op1, 14):
        return xa_peep_o2_fold_lea(prev, ins, 2, acc, rem)
    elif (al_num_eq(op1, 3) and
        al_num_eq(head(tail(prev)), 5) and
        al_num_eq(head(tail(tail(ins))), 5) and
        al_num_eq(head(tail(tail(prev))), head(tail(tail(tail(ins)))))):
        return xa_peep_o2_fold_pp(head(tail(tail(tail(prev)))), head(tail(ins)), acc, rem)
    elif (al_num_eq(op1, 2) and
        al_num_eq(head(tail(tail(ins))), 5) and
        al_num_eq(head(tail(prev)), head(tail(ins))) and
        al_num_eq(head(tail(tail(prev))), head(tail(tail(ins)))) and
        al_num_eq(head(tail(tail(tail(prev)))), head(tail(tail(tail(ins))))) and
        (not al_num_eq(head(tail(prev)), head(tail(tail(prev)))))):
        return acc
    else:
        ds = (
            xa_peep_o2_dead_before_store(prev, ins, acc, rem)
            if (al_num_eq(op1, 3) or al_num_eq(op1, 142))
            else None
        )
        if (not (ds is None)):
            return ds
        elif al_num_eq(head(tail(tail(ins))), 5):
            fw = xa_peep_fwd_storeload2(ins, acc)
            if (fw is None):
                return cons(ins, acc)
            else:
                return fw
        else:
            return cons(ins, acc)

# Handles a store step, folding it against a preceding mov, load or store.
# local
def xa_peep_o2_emit_op3(prev, op1, ins, acc, rem):
    if (al_num_eq(op1, 1) and
        al_num_eq(head(tail(tail(tail(ins)))), head(tail(prev))) and
        (not al_num_eq(head(tail(prev)), head(tail(tail(prev)))))):
        return cons([3, head(tail(ins)), head(tail(tail(ins))), head(tail(tail(prev)))], acc)
    elif (al_num_eq(op1, 2) and
        al_num_eq(head(tail(tail(prev))), 5) and
        al_num_eq(head(tail(ins)), 5) and
        al_num_eq(head(tail(prev)), head(tail(tail(tail(ins))))) and
        al_num_eq(head(tail(tail(tail(prev)))), head(tail(tail(ins)))) and
        (not al_num_eq(head(tail(prev)), 5))):
        return acc
    elif (al_num_eq(op1, 3) and
        al_num_eq(head(tail(prev)), 5) and
        al_num_eq(head(tail(ins)), 5) and
        al_num_eq(head(tail(tail(prev))), head(tail(tail(ins))))):
        return xa_peep_o2_emit(ins, tail(acc), rem)
    else:
        return cons(ins, acc)

# Handles a mov-ri step, folding it into a preceding lea, mov or store when safe.
# local
def xa_peep_o2_emit_op4(prev, op1, ins, acc, rem):
    if al_num_eq(op1, 14):
        return xa_peep_o2_fold_lea(prev, ins, 4, acc, rem)
    elif (al_num_eq(op1, 4) and al_num_eq(head(tail(prev)), head(tail(ins)))):
        return xa_peep_o2_emit(ins, tail(acc), rem)
    elif al_num_eq(op1, 1):
        if al_num_eq(head(tail(prev)), head(tail(ins))):
            return xa_peep_o2_emit(ins, tail(acc), rem)
        else:
            return xa_peep_o2_emit_copy3(prev, ins, acc, rem)
    elif (al_num_eq(op1, 2) and
        al_num_eq(head(tail(tail(prev))), 5) and
        al_num_eq(head(tail(prev)), head(tail(ins)))):
        return xa_peep_o2_emit(ins, tail(acc), rem)
    elif (al_num_eq(op1, 3) or al_num_eq(op1, 142)):
        ds = xa_peep_o2_dead_before_store(prev, ins, acc, rem)
        if (not (ds is None)):
            return ds
        else:
            return xa_peep_o2_zero_ri(ins, acc, rem)
    else:
        return xa_peep_o2_zero_ri(ins, acc, rem)

# Folds consecutive add/sub immediate steps with a zero or fitting sum.
# local
def xa_peep_o2_emit_alu_ri(op2, prev, op1, ins, acc, rem):
    __xar_case_k = op2
    if al_equal(__xar_case_k, 11):
        if (al_equal(head(tail(tail(ins))), 0) and
            al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))):
            return acc
        elif (al_num_eq(op1, 11) and
            al_num_eq(head(tail(prev)), head(tail(ins))) and
            al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))):
            sum_2 = (head(tail(tail(prev))) + head(tail(tail(ins))))
            if al_equal(sum_2, 0):
                return tail(acc)
            elif al_truthy(xa_i32_fits(sum_2)):
                return xa_peep_o2_emit([11, head(tail(ins)), sum_2], tail(acc), rem)
            else:
                return cons(ins, acc)
        else:
            return cons(ins, acc)
    elif al_equal(__xar_case_k, 12):
        if (al_equal(head(tail(tail(ins))), 0) and
            al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))):
            return acc
        elif (al_num_eq(op1, 12) and
            al_num_eq(head(tail(prev)), head(tail(ins))) and
            al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))):
            sum_2 = (head(tail(tail(prev))) + head(tail(tail(ins))))
            if al_equal(sum_2, 0):
                return tail(acc)
            elif al_truthy(xa_i32_fits(sum_2)):
                return xa_peep_o2_emit([12, head(tail(ins)), sum_2], tail(acc), rem)
            else:
                return cons(ins, acc)
        else:
            return cons(ins, acc)
    else:
        return None

# Folds consecutive shift steps whose combined count stays below 64.
# local
def xa_peep_o2_emit_shift(op2, prev, op1, ins, acc, rem):
    __xar_case_k = op2
    if al_equal(__xar_case_k, 34):
        if al_equal(head(tail(tail(ins))), 0):
            return acc
        elif (al_num_eq(op1, 34) and
            al_num_eq(head(tail(prev)), head(tail(ins))) and
            al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))):
            k1 = head(tail(tail(prev)))
            k2 = head(tail(tail(ins)))
            sum_2 = (k1 + k2)
            if ((k1 > 0) and (k1 < 64) and (k2 > 0) and (k2 < 64) and (sum_2 < 64)):
                return xa_peep_o2_emit([34, head(tail(ins)), sum_2], tail(acc), rem)
            else:
                return cons(ins, acc)
        else:
            return cons(ins, acc)
    elif al_equal(__xar_case_k, 36):
        if al_equal(head(tail(tail(ins))), 0):
            return acc
        elif (al_num_eq(op1, 36) and
            al_num_eq(head(tail(prev)), head(tail(ins))) and
            al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))):
            k1 = head(tail(tail(prev)))
            k2 = head(tail(tail(ins)))
            sum_2 = (k1 + k2)
            if ((k1 > 0) and (k1 < 64) and (k2 > 0) and (k2 < 64) and (sum_2 < 64)):
                return xa_peep_o2_emit([36, head(tail(ins)), sum_2], tail(acc), rem)
            else:
                return cons(ins, acc)
        else:
            return cons(ins, acc)
    else:
        return None

# Handles the remaining SIMD and exchange steps that only fold against an identical predecessor.
# local
def xa_peep_o2_emit_misc(op2, prev, op1, ins, acc, rem):
    __xar_case_k = op2
    if al_equal(__xar_case_k, 79):
        if (al_num_eq(op1, 79) and
            al_num_eq(head(tail(prev)), head(tail(ins))) and
            al_num_eq(head(tail(tail(prev))), head(tail(tail(ins))))):
            return acc
        else:
            return cons(ins, acc)
    elif al_equal(__xar_case_k, 80):
        if ((al_num_eq(op1, 79) and
                al_num_eq(head(tail(prev)), head(tail(tail(ins)))) and
                al_num_eq(head(tail(tail(prev))), head(tail(ins)))) or
            (al_num_eq(op1, 80) and
                al_num_eq(head(tail(prev)), head(tail(ins))) and
                al_num_eq(head(tail(tail(prev))), head(tail(tail(ins)))))):
            return acc
        else:
            return cons(ins, acc)
    elif al_equal(__xar_case_k, 94):
        if (al_num_eq(op1, 94) and
            ((al_num_eq(head(tail(prev)), head(tail(tail(ins)))) and
                    al_num_eq(head(tail(tail(prev))), head(tail(ins)))) or
                (al_num_eq(head(tail(prev)), head(tail(ins))) and
                    al_num_eq(head(tail(tail(prev))), head(tail(tail(ins))))))):
            return acc
        else:
            return cons(ins, acc)
    else:
        return cons(ins, acc)

# Primary O2 streaming peephole emitter adding label branch-fallthrough elimination, base forwarding, and lea folding.
# EFLAGS-visible rewrites (zero-imm ALU elision, add/sub/shl/sar folds) lazily inspect `rem` for a flag-killing next instruction.
def xa_peep_o2_emit(ins, acc, rem):
    op2 = head(ins)
    if (acc is None):
        if al_num_eq(op2, 4):
            return xa_peep_o2_zero_ri(ins, acc, rem)
        elif ((al_num_eq(op2, 11) or al_num_eq(op2, 12) or al_num_eq(op2, 32) or al_num_eq(op2, 33)) and
            al_equal(head(tail(tail(ins))), 0) and
            al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))):
            return acc
        else:
            return cons(ins, acc)
    else:
        prev = head(acc)
        op1 = head(prev)
        __xar_case_k = op2
        if al_equal(__xar_case_k, 0):
            return xa_peep_o2_emit_lbl(ins, acc, rem)
        elif al_equal(__xar_case_k, 1):
            return xa_peep_o2_emit_op1(prev, op1, ins, acc, rem)
        elif al_equal(__xar_case_k, 2):
            return xa_peep_o2_emit_op2(prev, op1, ins, acc, rem)
        elif al_equal(__xar_case_k, 3):
            return xa_peep_o2_emit_op3(prev, op1, ins, acc, rem)
        elif al_equal(__xar_case_k, 4):
            return xa_peep_o2_emit_op4(prev, op1, ins, acc, rem)
        elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12):
            return xa_peep_o2_emit_alu_ri(op2, prev, op1, ins, acc, rem)
        elif al_equal(__xar_case_k, 14):
            if al_num_eq(op1, 1):
                if (al_num_eq(head(tail(prev)), head(tail(ins))) and
                    al_num_eq(head(tail(prev)), head(tail(tail(ins))))):
                    return xa_peep_o2_emit([14, head(tail(ins)), head(tail(tail(prev))), head(tail(tail(tail(ins))))], tail(acc), rem)
                else:
                    return xa_peep_o2_emit_copy3(prev, ins, acc, rem)
            elif al_num_eq(op1, 14):
                return xa_peep_o2_fold_lea(prev, ins, 14, acc, rem)
            elif (al_num_eq(op1, 3) or al_num_eq(op1, 142)):
                ds = xa_peep_o2_dead_before_store(prev, ins, acc, rem)
                if (ds is None):
                    return cons(ins, acc)
                else:
                    return ds
            else:
                return cons(ins, acc)
        elif al_equal(__xar_case_k, 16):
            if al_num_eq(op1, 1):
                return xa_peep_o2_emit_copy3(prev, ins, acc, rem)
            elif (al_num_eq(op1, 3) or al_num_eq(op1, 142)):
                ds = xa_peep_o2_dead_before_store(prev, ins, acc, rem)
                if (ds is None):
                    return cons(ins, acc)
                else:
                    return ds
            else:
                return cons(ins, acc)
        elif al_equal(__xar_case_k, 19):
            if al_num_eq(op1, 18):
                return xa_peep_o2_fold_pp(head(tail(prev)), head(tail(ins)), tail(acc), rem)
            else:
                return cons(ins, acc)
        elif al_equal(__xar_case_k, 31):
            if (al_num_eq(op1, 31) and al_num_eq(head(tail(prev)), head(tail(ins)))):
                k = (head(tail(tail(prev))) & head(tail(tail(ins))))
                return xa_peep_o2_emit([31, head(tail(ins)), k], tail(acc), rem)
            else:
                return cons(ins, acc)
        elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 36):
            return xa_peep_o2_emit_shift(op2, prev, op1, ins, acc, rem)
        elif al_equal(__xar_case_k, 35):
            if al_equal(head(tail(tail(ins))), 0):
                return acc
            else:
                return cons(ins, acc)
        elif al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33):
            if (al_equal(head(tail(tail(ins))), 0) and
                al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(rem)))):
                return acc
            else:
                return cons(ins, acc)
        else:
            return xa_peep_o2_emit_misc(op2, prev, op1, ins, acc, rem)

# Drop redundant jumps/conditional branches immediately preceding their target label (even across align16).
def xa_peep_o2_emit_lbl(ins, acc, rem):
    lbl = nth(1, ins)
    prev = head(acc)
    if al_truthy(xa_o2_branch_to_p(prev, lbl)):
        return xa_peep_o2_emit(ins, tail(acc), rem)
    elif ((al_num_eq(head(prev), 51) or al_num_eq(head(prev), 191) or al_num_eq(head(prev), 267)) and
        (not (tail(acc) is None)) and
        al_truthy(xa_o2_branch_to_p(head(tail(acc)), lbl))):
        return xa_peep_o2_emit(ins, cons(prev, tail(tail(acc))), rem)
    else:
        return cons(ins, acc)

# Identify single-destination producer ops (mov/lea/mov-rrip) eligible for O2 3-instruction copy retargeting.
def xa_peep_o2_copy3_src_p(op):
    return (
        al_bool(al_num_eq(op, 1)) or
        (
            al_bool(al_num_eq(op, 2)) or
            (al_bool(al_num_eq(op, 14)) or (al_bool(al_num_eq(op, 4)) or al_bool(al_num_eq(op, 16))))
        )
    )

# Retarget a producer instruction directly to the final destination register in O2 copy3 folding.
def xa_peep_o2_copy3_rewrite(prev2, rc):
    op2a = head(prev2)
    if (al_num_eq(op2a, 2) or al_num_eq(op2a, 14)):
        return [op2a, rc, nth(2, prev2), nth(3, prev2)]
    else:
        return [op2a, rc, nth(2, prev2)]

# Identify register-immediate ALU/shift opcodes eligible for O2 `mov rA,rB; op rA,imm; mov rB,rA; kill rA` folding.
def xa_peep_o2_alu_ri_p(op):
    return (
        al_bool(al_num_eq(op, 11)) or
        (
            al_bool(al_num_eq(op, 12)) or
            (
                al_bool(al_num_eq(op, 31)) or
                (
                    al_bool(al_num_eq(op, 32)) or
                    (
                        al_bool(al_num_eq(op, 33)) or
                        (al_bool(al_num_eq(op, 34)) or (al_bool(al_num_eq(op, 35)) or al_bool(al_num_eq(op, 36))))
                    )
                )
            )
        )
    )

# O2 3/4-instruction window collapsing `prod rB; mov rC, rB; kill rB` into `prod rC`, and collapsing
# `mov rA, rB; alu-ri rA, imm; mov rB, rA; kill rA` directly into `alu-ri rB, imm` (exact same EFLAGS).
def xa_peep_o2_emit_copy3(prev, ins, acc, rem):
    if ((not (tail(acc) is None)) and al_num_eq(head(prev), 1)):
        prev2 = head(tail(acc))
        op2a = head(prev2)
        if (al_truthy(xa_peep_o2_copy3_src_p(op2a)) and
            al_num_eq(head(tail(tail(prev))), head(tail(prev2))) and
            (not al_num_eq(head(tail(prev)), head(tail(tail(prev))))) and
            al_truthy(xa_o2_overwrites_reg_p(ins, head(tail(prev2))))):
            rc = head(tail(prev))
            if (al_num_eq(op2a, 1) and al_num_eq(rc, head(tail(tail(prev2))))):
                return xa_peep_o2_emit(ins, tail(tail(acc)), rem)
            else:
                return xa_peep_o2_emit(ins, cons(xa_peep_o2_copy3_rewrite(prev2, rc), tail(tail(acc))), rem)
        elif (al_truthy(xa_peep_o2_alu_ri_p(op2a)) and
            al_num_eq(head(tail(tail(prev))), head(tail(prev2))) and
            (not al_num_eq(head(tail(prev)), head(tail(tail(prev))))) and
            (not (tail(tail(acc)) is None)) and
            al_truthy(xa_o2_overwrites_reg_p(ins, head(tail(prev2))))):
            prev3 = head(tail(tail(acc)))
            if (al_num_eq(head(prev3), 1) and
                al_num_eq(nth(1, prev3), head(tail(prev2))) and
                al_num_eq(nth(2, prev3), head(tail(prev)))):
                return xa_peep_o2_emit(ins, cons([op2a, head(tail(prev)), head(tail(tail(prev2)))], tail(tail(tail(acc)))), rem)
            else:
                return cons(ins, acc)
        else:
            return cons(ins, acc)
    else:
        return cons(ins, acc)

# O2 peephole rule canceling redundant/inverse mov-rr pairs or delegating to 3-instruction copy folding.
def xa_peep_o2_fold_movmov(prev, ins, acc, rem):
    p1 = head(tail(prev))
    p2 = head(tail(tail(prev)))
    i1 = head(tail(ins))
    i2 = head(tail(tail(ins)))
    if (al_num_eq(p1, i2) and al_num_eq(p2, i1)):
        return acc
    elif al_num_eq(p1, i1):
        if al_num_eq(p2, i2):
            return acc
        elif (not al_num_eq(i2, i1)):
            return xa_peep_o2_emit(ins, tail(acc), rem)
        else:
            return cons(ins, acc)
    else:
        return xa_peep_o2_emit_copy3(prev, ins, acc, rem)

# Fold push src; pop dst into nothing or mov-rr dst, src during O2 peephole.
def xa_peep_o2_fold_pp(src, dst, acc, rem):
    if al_num_eq(src, dst):
        return acc
    else:
        return xa_peep_o2_emit([1, dst, src], acc, rem)

# Combine dead-code elimination, jump threading and folding. Return (insts . t) on change, else nil.
# local
def xa_peep_o2_loop(xs, acc, ftbl, dead, chg):
    if (xs is None):
        if al_truthy(chg):
            return cons(reverse(acc), True)
        else:
            return None
    else:
        orig = head(xs)
        r1 = tail(xs)
        op0 = head(orig)
        if al_truthy(dead):
            if al_num_eq(op0, 0):
                a1 = xa_peep_o2_emit(orig, acc, r1)
                return xa_peep_o2_loop(r1, a1, ftbl, None, (
                    chg
                    if al_truthy(chg)
                    else al_bool((not (pairp(a1) and al_eq(head(a1), orig) and al_eq(tail(a1), acc))))
                ))
            elif (((op0 >= 46) and (op0 <= 51)) or al_num_eq(op0, 191) or al_num_eq(op0, 267)):
                return xa_peep_o2_loop(r1, cons(orig, acc), ftbl, True, chg)
            else:
                return xa_peep_o2_loop(r1, acc, ftbl, True, True)
        else:
            __xar_case_k = op0
            if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33):
                a1 = xa_peep_o2_emit(orig, acc, r1)
                return xa_peep_o2_loop(r1, a1, ftbl, None, (
                    chg
                    if al_truthy(chg)
                    else al_bool((not (pairp(a1) and al_eq(head(a1), orig) and al_eq(tail(a1), acc))))
                ))
            elif al_equal(__xar_case_k, 1):
                if al_num_eq(head(tail(orig)), head(tail(tail(orig)))):
                    return xa_peep_o2_loop(r1, acc, ftbl, None, True)
                else:
                    a1 = xa_peep_o2_emit(orig, acc, r1)
                    return xa_peep_o2_loop(r1, a1, ftbl, None, (
                        chg
                        if al_truthy(chg)
                        else al_bool((not (pairp(a1) and al_eq(head(a1), orig) and al_eq(tail(a1), acc))))
                    ))
            elif al_equal(__xar_case_k, 14):
                i0 = (
                    [1, head(tail(orig)), head(tail(tail(orig)))]
                    if al_num_eq(head(tail(tail(tail(orig)))), 0)
                    else orig
                )
                if (al_num_eq(head(i0), 1) and al_num_eq(head(tail(i0)), head(tail(tail(i0))))):
                    return xa_peep_o2_loop(r1, acc, ftbl, None, True)
                else:
                    a1 = xa_peep_o2_emit(i0, acc, r1)
                    return xa_peep_o2_loop(r1, a1, ftbl, None, (
                        chg
                        if al_truthy(chg)
                        else al_bool((not (al_eq(i0, orig) and pairp(a1) and al_eq(head(a1), orig) and al_eq(tail(a1), acc))))
                    ))
            elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 36):
                if al_equal(head(tail(tail(orig))), 0):
                    return xa_peep_o2_loop(r1, acc, ftbl, None, True)
                else:
                    a1 = xa_peep_o2_emit(orig, acc, r1)
                    return xa_peep_o2_loop(r1, a1, ftbl, None, (
                        chg
                        if al_truthy(chg)
                        else al_bool((not (pairp(a1) and al_eq(head(a1), orig) and al_eq(tail(a1), acc))))
                    ))
            elif al_equal(__xar_case_k, 35):
                if al_equal(head(tail(tail(orig))), 0):
                    return xa_peep_o2_loop(r1, acc, ftbl, None, True)
                else:
                    return xa_peep_o2_loop(r1, cons(orig, acc), ftbl, None, chg)
            elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
                ti = (orig if (ftbl is None) else xa_o2_thread_inst(orig, ftbl))
                nchg = (chg if al_truthy(chg) else al_bool((not al_eq(ti, orig))))
                return xa_peep_o2_loop(r1, cons(ti, acc), ftbl, True, nchg)
            elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
                ti = (orig if (ftbl is None) else xa_o2_thread_inst(orig, ftbl))
                nchg = (chg if al_truthy(chg) else al_bool((not al_eq(ti, orig))))
                return xa_peep_o2_loop(r1, cons(ti, acc), ftbl, None, nchg)
            elif al_equal(__xar_case_k, 21):
                return xa_peep_o2_loop(r1, cons(orig, acc), ftbl, True, chg)
            else:
                __xar_case_k_2 = op0
                if al_equal(__xar_case_k_2, 60):
                    return xa_peep_o2_loop(r1, cons(orig, acc), ftbl, True, chg)
                elif al_equal(__xar_case_k_2, 79) or al_equal(__xar_case_k_2, 80):
                    a1 = xa_peep_o2_emit(orig, acc, r1)
                    return xa_peep_o2_loop(r1, a1, ftbl, None, (
                        chg
                        if al_truthy(chg)
                        else al_bool((not (pairp(a1) and al_eq(head(a1), orig) and al_eq(tail(a1), acc))))
                    ))
                elif al_equal(__xar_case_k_2, 94):
                    if al_num_eq(head(tail(orig)), head(tail(tail(orig)))):
                        return xa_peep_o2_loop(r1, acc, ftbl, None, True)
                    else:
                        a1 = xa_peep_o2_emit(orig, acc, r1)
                        return xa_peep_o2_loop(r1, a1, ftbl, None, (
                            chg
                            if al_truthy(chg)
                            else al_bool((not (pairp(a1) and al_eq(head(a1), orig) and al_eq(tail(a1), acc))))
                        ))
                else:
                    return xa_peep_o2_loop(r1, cons(orig, acc), ftbl, None, chg)

# Reuse the original forward list if no rewrite changed any instruction or its position.
# local
def xa_peep_o2_run(insts, ftbl):
    res = xa_peep_o2_loop(insts, None, ftbl, None, None)
    if (res is None):
        return cons(insts, None)
    else:
        return res

# Runs one `-O2` IR peephole/jump-threading/DCE pass and returns `(insts . changed-p)` so `xa-peephole-o2` skips redundant passes.
def xa_peep_o2_pass_chg(insts):
    ftbl = xa_o2_build_fwd_loop(insts, None, 0)
    if al_eq(ftbl, sym("xa-need-norm")):
        n = xa_norm_insts_loop(insts, None)
        return xa_peep_o2_run(n, xa_o2_build_fwd_loop(n, None, 0))
    else:
        return xa_peep_o2_run(insts, ftbl)

# Build the jump-threading table and execute one full O2 optimization pass over an IR stream.
def xa_peep_o2_pass(insts):
    return head(xa_peep_o2_pass_chg(insts))

# Run two consecutive O2 peephole/threading/DCE passes so secondary simplifications converge (`-g` statement labels
# are kept out of their way by `xa-dws-peep`).
def xa_peephole_o2(insts):
    if al_truthy(xa_dws_ir_marked_p(insts)):
        return xa_dws_peep(insts, True)
    else:
        p1 = xa_peep_o2_pass_chg(insts)
        if al_truthy(tail(p1)):
            return xa_peep_o2_pass(head(p1))
        else:
            return head(p1)

# Bitmask with bits 0..k-1 set: the GC slots a running count of k scans.
def xa_gcd_lowmask(k):
    if (k <= 0):
        return 0
    else:
        return al_wrap((al_wrap((1 << (k & 63))) - 1))

# Count of slots needed to cover a slot mask: one plus the index of its highest set bit (0 when empty).
def xa_gcd_hibit(m, i):
    if al_num_eq(m, 0):
        return i
    else:
        return xa_gcd_hibit((m >> 1), al_wrap((i + 1)))

# Memory operand of an IR instruction as (base disp width kind): kind 0 load, 1 validating 8-byte store,
# 2 other store, 3 read-modify-write, 4 lea, 5 indexed (disp/width unknown); nil when it has none.
def xa_gcd_memop(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 261):
        return [
            nth(2, ins),
            nth(3, ins),
            (lambda __xar_k: (8 if al_equal(__xar_k, 2) else (4 if al_equal(__xar_k, 135) or al_equal(__xar_k, 261) else (2 if al_equal(__xar_k, 143) or al_equal(__xar_k, 245) else 1))))(op),
            0
        ]
    elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 171):
        return [
            nth(2, ins),
            nth(3, ins),
            (lambda __xar_k: (32 if al_equal(__xar_k, 106) or al_equal(__xar_k, 121) or al_equal(__xar_k, 127) else (16 if al_equal(__xar_k, 81) or al_equal(__xar_k, 97) or al_equal(__xar_k, 134) or al_equal(__xar_k, 171) else (4 if al_equal(__xar_k, 114) or al_equal(__xar_k, 126) else 8))))(op),
            0
        ]
    elif al_equal(__xar_case_k, 3):
        return [nth(1, ins), nth(2, ins), 8, 1]
    elif al_equal(__xar_case_k, 142):
        return [
            nth(1, ins),
            nth(2, ins),
            8,
            (1 if (al_equal(nth(3, ins), 7) or al_num_eq((nth(3, ins) & 7), 0)) else 2)
        ]
    elif al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 151):
        return [
            nth(1, ins),
            nth(2, ins),
            (lambda __xar_k: (1 if al_equal(__xar_k, 39) else (2 if al_equal(__xar_k, 144) else (4 if al_equal(__xar_k, 136) or al_equal(__xar_k, 115) else (8 if al_equal(__xar_k, 96) else (16 if al_equal(__xar_k, 98) or al_equal(__xar_k, 151) else 32))))))(op),
            2
        ]
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74):
        return [nth(1, ins), nth(2, ins), 8, 3]
    elif al_equal(__xar_case_k, 14):
        return [nth(2, ins), nth(3, ins), 0, 4]
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        return [nth(2, ins), None, None, 5]
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 248):
        return [nth(1, ins), None, None, 5]
    else:
        return None

# Register operand positions (excluding memory bases) of a known IR opcode, or 'unk for an opcode the pass does not model.
def xa_gcd_regpos(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 46) or al_equal(__xar_case_k, 47) or al_equal(__xar_case_k, 48) or al_equal(__xar_case_k, 49) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267) or al_equal(__xar_case_k, 52) or al_equal(__xar_case_k, 53) or al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 55) or al_equal(__xar_case_k, 68) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 103) or al_equal(__xar_case_k, 104) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 227) or al_equal(__xar_case_k, 228) or al_equal(__xar_case_k, 229) or al_equal(__xar_case_k, 230) or al_equal(__xar_case_k, 231) or al_equal(__xar_case_k, 232) or al_equal(__xar_case_k, 233) or al_equal(__xar_case_k, 234) or al_equal(__xar_case_k, 237) or al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
        return None
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 263):
        return [1, 2]
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 238) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 177) or al_equal(__xar_case_k, 178) or al_equal(__xar_case_k, 235) or al_equal(__xar_case_k, 236) or al_equal(__xar_case_k, 260) or al_equal(__xar_case_k, 266) or al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        return [1]
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        return [1]
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74):
        return [3]
    elif al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 259):
        return [2]
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        return [1, 3]
    elif al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210):
        return [3]
    elif al_equal(__xar_case_k, 211):
        return [2]
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248):
        return [2, 3]
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 145):
        return [2, 3]
    elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 112) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 151) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 171) or al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213) or al_equal(__xar_case_k, 214) or al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226) or al_equal(__xar_case_k, 239) or al_equal(__xar_case_k, 240) or al_equal(__xar_case_k, 241) or al_equal(__xar_case_k, 242) or al_equal(__xar_case_k, 249) or al_equal(__xar_case_k, 250) or al_equal(__xar_case_k, 251) or al_equal(__xar_case_k, 252) or al_equal(__xar_case_k, 253) or al_equal(__xar_case_k, 254) or al_equal(__xar_case_k, 255) or al_equal(__xar_case_k, 256) or al_equal(__xar_case_k, 257) or al_equal(__xar_case_k, 258) or al_equal(__xar_case_k, 262) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 265) or al_equal(__xar_case_k, 268) or al_equal(__xar_case_k, 269) or al_equal(__xar_case_k, 270):
        return None
    else:
        return sym("unk")

# True when register r occupies one of the given operand positions of ins.
def xa_gcd_reg_at_p(ins, poss, r):
    if (poss is None):
        return None
    elif al_equal(nth(head(poss), ins), r):
        return True
    else:
        return xa_gcd_reg_at_p(ins, tail(poss), r)

# Slot mask of the rbp-relative byte range [lo, lo+w) inside the GC area of an n-slot frame, or -1 when the range
# touches the count header or straddles the GC area boundary (0 when it lies wholly outside the area).
def xa_gcd_range_mask(lo, w, n):
    hi = al_wrap((lo + al_wrap(((1 if (w < 1) else w) - 1))))
    gclo = al_wrap((-8 - al_wrap((8 * n))))
    if (lo >= 0):
        return 0
    elif (hi < gclo):
        return 0
    elif (hi >= -8):
        return -1
    elif (lo < gclo):
        return -1
    else:
        ihi = (al_wrap((-9 - lo)) >> 3)
        ilo = (al_wrap((-9 - hi)) >> 3)
        return (xa_gcd_lowmask(al_wrap((ihi + 1))) & (xa_gcd_lowmask(ilo) ^ -1))

# True when ins may sit between a slot-address lea and the call that consumes it: a simple move/lea/store that
# neither reads nor overwrites any pending staged-pointer register.
def xa_gcd_window_ok_p(ins, regs):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 70):
        return al_bool((not al_truthy(xa_sys_memq(nth(1, ins), regs))))
    elif al_equal(__xar_case_k, 1):
        return (
            al_bool((not al_truthy(xa_sys_memq(nth(1, ins), regs)))) and
            al_bool((not al_truthy(xa_sys_memq(nth(2, ins), regs))))
        )
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14):
        return (
            al_bool((not al_truthy(xa_sys_memq(nth(1, ins), regs)))) and
            al_bool((not al_truthy(xa_sys_memq(nth(2, ins), regs))))
        )
    elif al_equal(__xar_case_k, 3):
        return (
            al_bool((not al_truthy(xa_sys_memq(nth(1, ins), regs)))) and
            al_bool((not al_truthy(xa_sys_memq(nth(3, ins), regs))))
        )
    elif al_equal(__xar_case_k, 142):
        return al_bool((not al_truthy(xa_sys_memq(nth(1, ins), regs))))
    else:
        return None

# Caller-saved registers that may carry a staged-argument slot pointer into the call that consumes it.
def xa_gcd_scratch_reg_p(r):
    return xa_sys_memq(r, [0, 1, 2, 6, 7, 8, 9, 10, 11])

# Jump tables emitted to the data section, as label -> list of target labels (data entries in forward order).
def xa_gcd_jtables(ds, cur, acc):
    if (ds is None):
        return acc
    elif al_num_eq(head(head(ds)), 0):
        return xa_gcd_jtables(tail(ds), nth(1, head(ds)), acc)
    elif (al_num_eq(head(head(ds)), 47) and (not (cur is None))):
        return xa_gcd_jtables(tail(ds), cur, map_put(acc, cur, cons(nth(1, head(ds)), (acc.get(cur) if (cur in acc) else None))))
    else:
        return xa_gcd_jtables(tail(ds), None, acc)

# Data entries a function added to the module data accumulator: the prefix of CUR before OLD, in forward order.
def xa_gcd_new_data(cur, old, acc):
    if ((cur is None) or al_eq(cur, old)):
        return acc
    else:
        return xa_gcd_new_data(tail(cur), old, cons(head(cur), acc))

# Label pre-pass over the instruction chunks: (ids leas jmpr-p count), IDS numbering the function's labels 0, 1,
# ... in order (map label -> id), LEAS the labels materialized by lea-rip, JMPR-P whether it has an indirect jump,
# COUNT the number of label definitions (more than the size of IDS only if a label is defined twice).
def xa_gcd_label_ids(xs, chunks, k, ids, leas, jr):
    if (xs is None):
        if (chunks is None):
            return [ids, leas, jr, k]
        else:
            return xa_gcd_label_ids(head(chunks), tail(chunks), k, ids, leas, jr)
    elif al_eq(head(head(xs)), 0):
        return xa_gcd_label_ids(tail(xs), chunks, al_wrap((k + 1)), map_put(ids, head(tail(head(xs))), k), leas, jr)
    elif al_eq(head(head(xs)), 15):
        return xa_gcd_label_ids(tail(xs), chunks, k, ids, cons(head(tail(tail(head(xs)))), leas), jr)
    elif al_eq(head(head(xs)), 60):
        return xa_gcd_label_ids(tail(xs), chunks, k, ids, leas, True)
    else:
        return xa_gcd_label_ids(tail(xs), chunks, k, ids, leas, jr)

# Ids of the labels of a list that the function defines (address-taken code labels = possible landing pads).
def xa_gcd_local_ids(ls, ids, acc):
    if (ls is None):
        return acc
    elif ((head(ls) in ids) and (not al_truthy(xa_sys_memq(ids.get(head(ls)), acc)))):
        return xa_gcd_local_ids(tail(ls), ids, cons(ids.get(head(ls)), acc))
    else:
        return xa_gcd_local_ids(tail(ls), ids, acc)

# True when ins may disturb a jump-table dispatch register rb between its table load and the jmp-r: control flow,
# an opcode the pass does not model, or any use of rb as a register operand or memory base.
def xa_gcd_jt_touch_p(ins, rb):
    op = head(ins)
    rp = xa_gcd_regpos(op)
    mo = xa_gcd_memop(ins)
    return al_or(
        xa_sys_memq(op, [0, 5, 6, 7, 8, 9, 21, 46, 47, 48, 49, 59, 60]),
        lambda: (
            True
            if al_eq(rp, sym("unk"))
            else al_or(
                xa_gcd_reg_at_p(ins, rp, rb),
                lambda: (al_bool((not (mo is None))) and al_equal(head(mo), rb))
            )
        )
    )

# True when the instructions after a table load, up to K of them, reach the jmp-r JINS itself without disturbing rb.
def xa_gcd_jt_gap_ok_p(xs, jins, rb, k):
    if (xs is None):
        return None
    elif al_eq(head(xs), jins):
        return True
    elif ((k <= 0) or al_truthy(xa_gcd_jt_touch_p(head(xs), rb))):
        return None
    else:
        return xa_gcd_jt_gap_ok_p(tail(xs), jins, rb, al_wrap((k - 1)))

# True when TAIL (the instruction list from a lea-rip of a jump table) is exactly a dispatch through it ending at the
# jmp-r JINS: lea-rip rA, table; mov rB, [rA + idx*8]; up to two instructions that leave rB alone; jmp-r rB.
def xa_gcd_jt_match_p(tail_2, jins):
    lea = head(tail_2)
    ld = (head(tail(tail_2)) if pairp(tail(tail_2)) else None)
    return (
        (
            (
                (
                    (
                        xa_gcd_jt_gap_ok_p(tail(tail(tail_2)), jins, nth(1, jins), 2)
                        if al_equal(nth(1, ld), nth(1, jins))
                        else None
                    )
                    if al_equal(nth(2, ld), nth(1, lea))
                    else None
                )
                if al_eq(head(ld), 44)
                else None
            )
            if al_eq(head(lea), 15)
            else None
        )
        if pairp(ld)
        else None
    )

# Ids of a jump table's targets, or 'all when a target is not a label of this function.
def xa_gcd_table_ids(ls, ids, acc):
    if (ls is None):
        return acc
    elif (head(ls) in ids):
        return xa_gcd_table_ids(tail(ls), ids, cons(ids.get(head(ls)), acc))
    else:
        return sym("all")

# Flush the pending GC slot effects as an event.
def xa_gcd_flush(gen, kill, evs):
    if (al_num_eq(gen, 0) and al_num_eq(kill, 0)):
        return evs
    else:
        return cons([0, gen, kill], evs)

# Effect of an rbp-based memory operand (base disp width kind) or 'bail: (gen kill st).
def xa_gcd_fwd_rbp(ins, i, mo, gen, kill, st):
    m = xa_gcd_range_mask(nth(1, mo), nth(2, mo), st[2])
    knd = nth(3, mo)
    pregs = st[5]
    if al_truthy(st[4]):
        return sym("bail")
    elif al_num_eq(knd, 5):
        return sym("bail")
    elif (m < 0):
        return sym("bail")
    elif al_num_eq(m, 0):
        return [gen, kill, st]
    elif ((not (pregs is None)) and (not al_num_eq(knd, 4))):
        return sym("bail")
    elif al_num_eq(knd, 0):
        return [(gen | (m & (kill ^ -1))), kill, st]
    elif (al_num_eq(knd, 1) and al_num_eq((nth(1, mo) & 7), 0) and al_num_eq(m, (m & al_wrap((0 - m))))):
        return [gen, (kill | m), st]
    elif (al_num_eq(knd, 4) and
        al_truthy(xa_gcd_scratch_reg_p(nth(1, ins))) and
        (not al_truthy(xa_sys_memq(nth(1, ins), pregs)))):
        return [
            gen,
            kill,
            map_put(map_put((map_put(st, 11, i) if (pregs is None) else st), 5, cons(nth(1, ins), pregs)), 6, (st[6] | xa_gcd_lowmask(xa_gcd_hibit(m, 0))))
        ]
    else:
        return sym("bail")

# Effect of any other instruction (register operands, memory operands, lea-rip) or 'bail: (gen kill st).
def xa_gcd_fwd_mem(ins, i, gen, kill, st):
    rp = xa_gcd_regpos(head(ins))
    pregs = st[5]
    if al_eq(rp, sym("unk")):
        return sym("bail")
    elif al_truthy(xa_gcd_reg_at_p(ins, rp, 5)):
        return sym("bail")
    elif ((not (pregs is None)) and (not al_truthy(xa_gcd_window_ok_p(ins, pregs)))):
        return sym("bail")
    elif al_eq(head(ins), 15):
        return [gen, kill, map_put(st, 7, nth(2, ins))]
    else:
        mo = xa_gcd_memop(ins)
        if (mo is None):
            return [gen, kill, st]
        elif al_eq(head(mo), 4):
            if (al_num_eq(nth(3, mo), 4) and al_truthy(st[4])):
                return [gen, kill, st]
            else:
                return sym("bail")
        elif al_eq(head(mo), 5):
            return xa_gcd_fwd_rbp(ins, i, mo, gen, kill, st)
        else:
            return [gen, kill, st]

# Generic forward step through xa-gcd-fwd-mem.
def xa_gcd_fwd_gen(xs, i, gen, kill, evs, st):
    r = xa_gcd_fwd_mem(head(xs), i, gen, kill, st)
    if al_eq(r, sym("bail")):
        return sym("bail")
    elif al_eq(head(head(xs)), 15):
        return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), nth(0, r), nth(1, r), evs, map_put(nth(2, r), 8, xs))
    else:
        return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), nth(0, r), nth(1, r), evs, nth(2, r))

# Close a block at an exit: flush, emit the exit event and leave frame-dead mode (no staged pointer may be pending).
def xa_gcd_fwd_exit(xs, i, gen, kill, evs, st):
    if (not (st[5] is None)):
        return sym("bail")
    else:
        return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons([4], xa_gcd_flush(gen, kill, evs)), (map_put(st, 4, None) if al_truthy(st[4]) else st))

# Forward validation pass over the instruction chunks: checks every rbp use, records GC slot effects, labels,
# branches, calls and exits as reversed events. Returns (events . instruction-count) or 'bail. Code after the
# epilogue's mov rsp, rbp may only pop rbp, use non-rbp operands and leave the function.
def xa_gcd_fwd(xs, i, gen, kill, evs, st):
    if (xs is None):
        more = st[9]
        if (not (more is None)):
            return xa_gcd_fwd(head(more), i, gen, kill, evs, map_put(st, 9, tail(more)))
        elif ((not (st[5] is None)) or al_truthy(st[4])):
            return sym("bail")
        else:
            return cons(xa_gcd_flush(gen, kill, evs), i)
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 238) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 266):
            if (al_eq(head(tail(ins)), 5) or (not (st[5] is None))):
                return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)
            else:
                return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
        elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 263):
            if (al_eq(head(tail(ins)), 5) or al_eq(head(tail(tail(ins))), 5) or (not (st[5] is None))):
                return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)
            else:
                return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
        elif al_equal(__xar_case_k, 2):
            b = head(tail(tail(ins)))
            if (al_eq(b, 5) and (st[5] is None) and (not al_truthy(st[4])) and (not al_eq(head(tail(ins)), 5))):
                m = xa_gcd_range_mask(nth(3, ins), 8, st[2])
                if al_num_eq(m, 0):
                    return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
                elif (m > 0):
                    return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), (gen | (m & (kill ^ -1))), kill, evs, st)
                else:
                    return sym("bail")
            elif (al_eq(b, 5) or al_eq(b, 4) or al_eq(head(tail(ins)), 5) or (not (st[5] is None))):
                return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)
            else:
                return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
        elif al_equal(__xar_case_k, 3):
            b = head(tail(ins))
            if (al_eq(b, 5) and (st[5] is None) and (not al_truthy(st[4])) and (not al_eq(nth(3, ins), 5))):
                m = xa_gcd_range_mask(nth(2, ins), 8, st[2])
                if al_num_eq(m, 0):
                    return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
                elif ((m > 0) and al_num_eq((nth(2, ins) & 7), 0)):
                    return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, (kill | m), evs, st)
                else:
                    return sym("bail")
            elif (al_eq(b, 5) or al_eq(b, 4) or al_eq(nth(3, ins), 5) or (not (st[5] is None))):
                return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)
            else:
                return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
        elif al_equal(__xar_case_k, 0):
            if (al_truthy(st[4]) or (not (st[5] is None))):
                return sym("bail")
            else:
                return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons([1, st[0].get(head(tail(ins))), i], xa_gcd_flush(gen, kill, evs)), st)
        elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
            id = st[0].get(nth(2, ins))
            if (al_truthy(st[4]) or (not (st[5] is None))):
                return sym("bail")
            elif (not (id is None)):
                return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons([2, id, i], xa_gcd_flush(gen, kill, evs)), st)
            elif al_truthy(st[1]):
                return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons([7, i, 0], xa_gcd_flush(gen, kill, evs)), st)
            else:
                return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons([8], xa_gcd_flush(gen, kill, evs)), st)
        elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
            id = st[0].get(head(tail(ins)))
            if (not (st[5] is None)):
                return sym("bail")
            elif (not (id is None)):
                if al_truthy(st[4]):
                    return sym("bail")
                else:
                    return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons([3, id, i], xa_gcd_flush(gen, kill, evs)), st)
            elif (al_truthy(st[1]) and (not al_truthy(st[4]))):
                return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons([4], cons([7, i, 1], xa_gcd_flush(gen, kill, evs))), st)
            else:
                return xa_gcd_fwd_exit(xs, i, gen, kill, evs, st)
        elif al_equal(__xar_case_k, 60):
            if ((not (st[5] is None)) or al_eq(head(tail(ins)), 5)):
                return sym("bail")
            elif al_truthy(st[4]):
                return xa_gcd_fwd_exit(xs, i, gen, kill, evs, st)
            else:
                tl = st[7]
                jt = st[10]
                tids = (
                    xa_gcd_table_ids(jt.get(tl), st[0], None)
                    if ((not (tl is None)) and
                        pairp(st[8]) and
                        (tl in jt) and
                        al_truthy(xa_gcd_jt_match_p(st[8], ins)))
                    else sym("all")
                )
                return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons([5, tids, i], xa_gcd_flush(gen, kill, evs)), st)
        elif al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 59):
            if al_truthy(st[4]):
                return sym("bail")
            elif (al_eq(op, 59) and al_eq(head(tail(ins)), 5)):
                return sym("bail")
            else:
                sp = (2 if (al_eq(op, 9) and (head(tail(ins)) in st[3])) else 1)
                return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons([6, i, st[6], sp, (i if (st[5] is None) else st[11])], xa_gcd_flush(gen, kill, evs)), (st if (st[5] is None) else map_put(map_put(st, 5, None), 6, 0)))
        elif al_equal(__xar_case_k, 21):
            if al_truthy(st[4]):
                return xa_gcd_fwd_exit(xs, i, gen, kill, evs, st)
            else:
                return sym("bail")
        elif al_equal(__xar_case_k, 46) or al_equal(__xar_case_k, 47) or al_equal(__xar_case_k, 48) or al_equal(__xar_case_k, 49):
            if al_truthy(st[4]):
                return sym("bail")
            else:
                return xa_gcd_fwd_exit(xs, i, gen, kill, evs, st)
        elif al_equal(__xar_case_k, 1):
            if (al_eq(head(tail(ins)), 4) and al_eq(head(tail(tail(ins))), 5)):
                if (al_truthy(st[4]) or (not (st[5] is None))):
                    return sym("bail")
                else:
                    return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), 0, 0, cons([4], xa_gcd_flush(gen, kill, evs)), map_put(st, 4, True))
            elif (al_eq(head(tail(ins)), 5) or al_eq(head(tail(tail(ins))), 5) or (not (st[5] is None))):
                return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)
            else:
                return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
        elif al_equal(__xar_case_k, 19):
            if al_eq(head(tail(ins)), 5):
                if al_truthy(st[4]):
                    return xa_gcd_fwd(tail(xs), al_wrap((i + 1)), gen, kill, evs, st)
                else:
                    return sym("bail")
            else:
                return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)
        else:
            return xa_gcd_fwd_gen(xs, i, gen, kill, evs, st)

# Live-in of label id t while walking backward: this pass's value when the label was already visited and is
# near (CUR lists the visited labels k, k+1, ... in order), else -1 - (the previous pass's value), flagging staleness.
def xa_gcd_lv(t1, k, cur, old):
    d = al_wrap((t1 - k))
    if ((d >= 0) and (d < 48)):
        return nth(d, cur)
    else:
        return al_wrap((-1 - al_vec_ref(old, t1)))

# Union of the live-ins of a list of label ids as (mask . stale-p).
def xa_gcd_lv_union(ts, k, cur, old, acc, stale):
    if (ts is None):
        return cons(acc, stale)
    else:
        v = xa_gcd_lv(head(ts), k, cur, old)
        if (v < 0):
            return xa_gcd_lv_union(tail(ts), k, cur, old, (acc | al_wrap((-1 - v))), True)
        else:
            return xa_gcd_lv_union(tail(ts), k, cur, old, (acc | v), stale)

# List of label ids 0..n-1.
def xa_gcd_iota(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_gcd_iota(al_wrap((n - 1)), cons(al_wrap((n - 1)), acc))

# Backward state vector: 0 old (previous pass values), 1 handler ids, 2 n labels, 3 changed-p, 4 stale-p.
# One backward liveness pass over the reversed events. LIVE is the GC slot set live at the current point, K the id
# of the nearest following label (its block region), CUR this pass's label values. Records every GC safepoint as
# (vec idx live-after region ins) in program order, INS the index its count store goes before. Returns (vec cur entry-live records changed-p stale-p).
def xa_gcd_bwd(evs, live, k, cur, recs, bs):
    if (evs is None):
        return [cur, live, recs, bs[3], bs[4]]
    else:
        e = head(evs)
        tag = e[0]
        __xar_case_k = tag
        if al_equal(__xar_case_k, 0):
            return xa_gcd_bwd(tail(evs), (e[1] | (live & (e[2] ^ -1))), k, cur, recs, bs)
        elif al_equal(__xar_case_k, 1):
            id = e[1]
            return xa_gcd_bwd(tail(evs), live, id, cons(live, cur), recs, (bs if (al_truthy(bs[3]) or al_num_eq(live, al_vec_ref(bs[0], id))) else map_put(bs, 3, True)))
        elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 3):
            v = xa_gcd_lv(e[1], k, cur, bs[0])
            return xa_gcd_bwd(tail(evs), ((live if al_num_eq(tag, 2) else 0) | (al_wrap((-1 - v)) if (v < 0) else v)), k, cur, recs, (map_put(bs, 4, True) if ((v < 0) and (not al_truthy(bs[4]))) else bs))
        elif al_equal(__xar_case_k, 4):
            return xa_gcd_bwd(tail(evs), 0, k, cur, recs, bs)
        elif al_equal(__xar_case_k, 5):
            u = xa_gcd_lv_union((xa_gcd_iota(bs[2], None) if al_eq(e[1], sym("all")) else e[1]), k, cur, bs[0], 0, None)
            return xa_gcd_bwd(tail(evs), head(u), k, cur, recs, (map_put(bs, 4, True) if (al_truthy(tail(u)) and (not al_truthy(bs[4]))) else bs))
        elif al_equal(__xar_case_k, 6):
            hu = (cons(0, None) if (bs[1] is None) else xa_gcd_lv_union(bs[1], k, cur, bs[0], 0, None))
            la = ((live | e[2]) | head(hu))
            bs1 = (map_put(bs, 4, True) if (al_truthy(tail(hu)) and (not al_truthy(bs[4]))) else bs)
            return xa_gcd_bwd(tail(evs), la, k, cur, (cons([e[1], la, k, e[4]], recs) if al_eq(e[3], 1) else recs), bs1)
        elif al_equal(__xar_case_k, 7):
            hu = xa_gcd_lv_union(bs[1], k, cur, bs[0], 0, None)
            la = ((live if al_eq(e[2], 0) else 0) | head(hu))
            bs1 = (map_put(bs, 4, True) if (al_truthy(tail(hu)) and (not al_truthy(bs[4]))) else bs)
            return xa_gcd_bwd(tail(evs), la, k, cur, cons([e[1], la, k, e[1]], recs), bs1)
        else:
            return xa_gcd_bwd(tail(evs), live, k, cur, recs, bs)

# Iterate backward passes to a fixed point; returns (entry-live . records) or nil after 40 passes.
def xa_gcd_solve(evs, nl, hids, old, n):
    if (n > 40):
        return None
    else:
        r = xa_gcd_bwd(evs, 0, nl, None, None, [old, hids, nl, None, None])
        if (al_truthy(r[3]) and al_truthy(r[4])):
            return xa_gcd_solve(evs, nl, hids, vec(*r[0]), al_wrap((n + 1)))
        else:
            return cons(r[1], r[2])

# List of k zeros.
def xa_gcd_zeros(k, acc):
    if (k <= 0):
        return acc
    else:
        return xa_gcd_zeros(al_wrap((k - 1)), cons(0, acc))

# Mask of GC slots unconditionally written (and never read before written) in the entry straight-line prefix
# before the first label, branch, exit, or safepoint. `evs` is in reverse program order, so the entry prefix
# is the final contiguous run of tag-0 `(vec 0 gen kill)` events.
def xa_gcd_entry_kill(evs, gen, kill):
    if (evs is None):
        return (kill & (gen ^ -1))
    else:
        e = head(evs)
        if al_num_eq(e[0], 0):
            return xa_gcd_entry_kill(tail(evs), (e[1] | (gen & (e[2] ^ -1))), (kill | e[2]))
        else:
            return xa_gcd_entry_kill(tail(evs), 0, 0)

# Decide the count stores over the GC safepoint records in program order. BASE here is the count floor F: the
# count in [rbp-8] never drops below it and slots below it stay valid (filled by the prologue or entry prefix, always
# scanned). The count known to be in [rbp-8] is F at every block region start (label) and the stored need after each
# store; a safepoint whose live slots reach past it stores its need (F or one past its highest live slot) after
# nil-filling every dead slot between `l1` and `nd` (slots < `l1` were already scanned at every earlier safepoint in
# this straight-line region, while slots >= `l1` may hold stale pointers from an earlier GC and must be nil-filled).
def xa_gcd_decide(recs, l, rg, base, acc):
    if (recs is None):
        return reverse(acc)
    else:
        rc = head(recs)
        l1 = (l if al_eq(rc[2], rg) else base)
        le = rc[1]
        h = xa_gcd_hibit(le, 0)
        nd = (h if (h > base) else base)
        if (l1 >= nd):
            return xa_gcd_decide(tail(recs), l1, rc[2], base, acc)
        else:
            return xa_gcd_decide(tail(recs), nd, rc[2], base, cons([rc[3], (xa_gcd_lowmask(nd) & ((le | xa_gcd_lowmask(l1)) ^ -1)), nd], acc))

# Prepend nil stores for every slot in mask m (slot i lives at [rbp-16-8i]) onto a reversed accumulator.
def xa_gcd_emit_fills(m, i, acc):
    if al_num_eq(m, 0):
        return acc
    elif al_num_eq((m & 1), 1):
        return xa_gcd_emit_fills((m >> 1), al_wrap((i + 1)), cons([142, 5, al_wrap((-16 - al_wrap((8 * i)))), 7], acc))
    else:
        return xa_gcd_emit_fills((m >> 1), al_wrap((i + 1)), acc)

# Instruction indices of the labels, in id order (label events arrive in reverse program order, highest id first).
def xa_gcd_label_pos(evs, acc):
    if (evs is None):
        return acc
    elif al_eq(head(evs)[0], 1):
        return xa_gcd_label_pos(tail(evs), cons(head(evs)[2], acc))
    else:
        return xa_gcd_label_pos(tail(evs), acc)

# Smallest index among label ids TS whose position is at or before instruction i, or -1.
def xa_gcd_min_back(ts, pos, i, acc):
    if (ts is None):
        return acc
    else:
        q = al_vec_ref(pos, head(ts))
        return xa_gcd_min_back(tail(ts), pos, i, (q if ((q <= i) and ((acc < 0) or (q < acc))) else acc))

# Back-edge intervals (start . end) of the event CFG: a local jump, jump-table jump (any label for 'all) or, with
# landing pads HIDS, a safepoint that may reach a label at or before it closes a possible cycle [start, end].
def xa_gcd_back_edges(evs, pos, hids, all, acc):
    if (evs is None):
        return acc
    else:
        e = head(evs)
        tag = e[0]
        b = (lambda __xar_k: ((al_vec_ref(pos, e[1]) if (al_vec_ref(pos, e[1]) <= e[2]) else -1) if al_equal(__xar_k, 2) or al_equal(__xar_k, 3) else (xa_gcd_min_back((all if al_eq(e[1], sym("all")) else e[1]), pos, e[2], -1) if al_equal(__xar_k, 5) else ((-1 if (hids is None) else xa_gcd_min_back(hids, pos, e[1], -1)) if al_equal(__xar_k, 6) or al_equal(__xar_k, 7) else -1))))(tag)
        return xa_gcd_back_edges(tail(evs), pos, hids, all, (acc if (b < 0) else cons(cons(b, (e[1] if (tag >= 6) else e[2])), acc)))

# True when position q starts a back-edge interval closed from hot code (before COLD): a loop head label. Jumps
# from the out-of-line slow paths back into the body are returns from rare paths, not loops.
def xa_gcd_loop_head_p(q, ivs, cold):
    if (ivs is None):
        return None
    elif (al_num_eq(head(head(ivs)), q) and (tail(head(ivs)) < cold)):
        return True
    else:
        return xa_gcd_loop_head_p(q, tail(ivs), cold)

# Largest count needed by a hot GC safepoint record (before instruction COLD) in a loop head's block region (the
# label opening its region is a back-edge target, so it runs on every iteration that passes the head), at least M.
# Those needs become the count floor set once by the prologue instead of count stores repeated per iteration;
# safepoints elsewhere in a loop (one arm of a dispatch, slow paths) keep count stores on their own paths.
def xa_gcd_loop_floor(recs, cold, ivs, pos, m):
    if (recs is None):
        return m
    else:
        rc = head(recs)
        h = xa_gcd_hibit(rc[1], 0)
        k = rc[2]
        return xa_gcd_loop_floor(tail(recs), cold, ivs, pos, (
            h
            if ((h > m) and
                (rc[0] < cold) and
                (k > 0) and
                al_truthy(xa_gcd_loop_head_p(al_vec_ref(pos, al_wrap((k - 1))), ivs, cold)))
            else m
        ))

# True when some GC safepoint record needs more than M slots.
def xa_gcd_needs_above_p(recs, m):
    if (recs is None):
        return None
    elif (xa_gcd_hibit(head(recs)[1], 0) > m):
        return True
    else:
        return xa_gcd_needs_above_p(tail(recs), m)

# Push the instruction chunks onto the reversed accumulator ACC (the caller's code buffer), each planned
# safepoint preceded by its nil fills and its count store.
def xa_gcd_rewrite(xs, chunks, i, plan, acc):
    if (xs is None):
        if (chunks is None):
            return acc
        else:
            return xa_gcd_rewrite(head(chunks), tail(chunks), i, plan, acc)
    elif (plan is None):
        return xa_gcd_rewrite(None, chunks, i, plan, xa_rev_prepend(xs, acc))
    elif al_num_eq(i, head(head(plan))):
        p = head(plan)
        return xa_gcd_rewrite(tail(xs), chunks, al_wrap((i + 1)), tail(plan), cons(head(xs), cons([142, 5, -8, nth(2, p)], xa_gcd_emit_fills(nth(1, p), 0, acc))))
    else:
        return xa_gcd_rewrite(tail(xs), chunks, al_wrap((i + 1)), plan, cons(head(xs), acc))

# Entry point. CHUNKS: a counted function's instructions after its prologue, as a list of forward instruction lists
# (numeric opcodes; anything else makes the pass decline); NS: its GC slot count (slot i at [rbp-16-8i]); BASE:
# slots 0..BASE-1 the prologue always fills (saved callee roots); DNEW/DOLD: the module data accumulator after and
# before the function was compiled (its jump tables are the data entries in between, read only when it has an
# indirect jump); NOGC: call targets that can neither collect nor unwind (map label -> t, nil = none); COLD: index of the first
# instruction of the out-of-line cold code (slow paths), or a huge number. Returns (initmask plan count) for
# xa-gcd-rewrite, or nil when the pass does not apply (keep the full nil-filling prologue). COUNT, the count the
# prologue pushes, is the floor F: the largest need of the hot-code safepoints that may repeat inside a loop (BASE
# when none). INITMASK = every non-base slot below F plus the slots read before written; PLAN = the count stores
# raising the count above F where needed. nil when F = NS (that is the full prologue). In a function that
# materializes the address of one of its own labels (a catch landing pad), every call and external jump may also
# enter every such label.
# Extended entry point returning `(initmask plan count ekill)` or nil when the pass declines (`ekill` is the entry
# straight-line unconditionally-written slot mask, valid only for suppressing prologue nil-fills below the floor).
def xa_gcd_run_ex(chunks, ns, base, dnew, dold, nogc, cold):
    if ((ns <= base) or (ns > 50) or (chunks is None)):
        return None
    else:
        lp = xa_gcd_label_ids(head(chunks), tail(chunks), 0, {}, None, None)
        ids = head(lp)
        hids = xa_gcd_local_ids(nth(1, lp), ids, None)
        jt = (xa_gcd_jtables(xa_gcd_new_data(dnew, dold, None), None, {}) if al_truthy(nth(2, lp)) else {})
        st0 = [
            ids,
            al_bool((not (hids is None))),
            ns,
            ({} if (nogc is None) else nogc),
            None,
            None,
            0,
            None,
            None,
            tail(chunks),
            jt,
            0
        ]
        fw = xa_gcd_fwd(head(chunks), 0, 0, 0, None, st0)
        if (al_eq(fw, sym("bail")) or (not al_num_eq(nth(3, lp), al_len(ids)))):
            return None
        else:
            nl = al_len(ids)
            sol = xa_gcd_solve(head(fw), nl, hids, vec(*(xa_gcd_zeros(nl, None))), 0)
            if (sol is None):
                return None
            else:
                fl = (
                    base
                    if (not al_truthy(xa_gcd_needs_above_p(tail(sol), base)))
                    else (
                        lambda pos:
                            xa_gcd_loop_floor(tail(sol), cold, xa_gcd_back_edges(head(fw), pos, hids, xa_gcd_iota(nl, None), None), pos, base)
                    )(vec(*(xa_gcd_label_pos(head(fw), None))))
                )
                ekill = (0 if (fl <= base) else xa_gcd_entry_kill(head(fw), 0, 0))
                initm = (((xa_gcd_lowmask(fl) & (ekill ^ -1)) | head(sol)) & (xa_gcd_lowmask(base) ^ -1))
                fullm = (xa_gcd_lowmask(ns) & (xa_gcd_lowmask(base) ^ -1))
                if ((fl >= ns) and al_num_eq(initm, fullm)):
                    return None
                else:
                    return [initm, (None if (fl >= ns) else xa_gcd_decide(tail(sol), fl, -1, fl, None)), fl, ekill]

# Public 3-tuple entry point returning `(initmask plan count)` or nil (see `xa-gcd-run-ex`).
def xa_gcd_run(chunks, ns, base, dnew, dold, nogc, cold):
    r = xa_gcd_run_ex(chunks, ns, base, dnew, dold, nogc, cold)
    if (r is None):
        return None
    else:
        return [nth(0, r), nth(1, r), nth(2, r)]

# Format a [base +/- disp] memory operand in Intel-syntax GAS assembly.
def xa_gas_mem(base: int, disp: int) -> str:
    bn = xa_reg_name(base)
    if al_equal(disp, 0):
        return xa_cat3("[", bn, "]")
    elif (disp > 0):
        return xa_cat5("[", bn, " + ", str(disp), "]")
    else:
        negd = (0 - disp)
        return xa_cat5("[", bn, " - ", str(negd), "]")

# Format a scaled SIB [base + idx*scale +/- disp] memory operand in Intel-syntax GAS assembly.
def xa_gas_idxmem_disp(base: int, idx: int, scale: int, disp: int) -> str:
    bn = xa_reg_name(base)
    iname = xa_reg_name(idx)
    idxpart = (iname if al_equal(scale, 1) else (iname + ("*" + str(scale))))
    dpart = ("" if al_equal(disp, 0) else ((" + " + str(disp)) if (disp > 0) else (" - " + str((0 - disp)))))
    return ("[" + (bn + (" + " + (idxpart + (dpart + "]")))))

# Format a raw string's bytes as a comma-separated decimal list for GAS .byte directives.
def xa_gas_bytes_loop(s: str, idx: int, lim: int, acc: XaIrStrList) -> str:
    if (idx >= lim):
        return xa_join_rev(acc)
    else:
        cc = al_at(s, idx)
        piece = str(cc)
        if (acc is None):
            return xa_gas_bytes_loop(s, al_wrap((idx + 1)), lim, [piece])
        else:
            return xa_gas_bytes_loop(s, al_wrap((idx + 1)), lim, cons(piece, cons(", ", acc)))

# Map numeric ALU/shift/compare IR opcodes to their GAS Intel mnemonic strings.
def xa_gas_alu_op(op: int) -> str:
    __xar_case_k = op
    if al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 11):
        return "add"
    elif al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 12):
        return "sub"
    elif al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 31):
        return "and"
    elif al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 32):
        return "or"
    elif al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 33):
        return "xor"
    elif al_equal(__xar_case_k, 29):
        return "adc"
    elif al_equal(__xar_case_k, 30):
        return "sbb"
    elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 10):
        return "cmp"
    elif al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 13):
        return "test"
    elif al_equal(__xar_case_k, 34):
        return "shl"
    elif al_equal(__xar_case_k, 35):
        return "shr"
    elif al_equal(__xar_case_k, 36):
        return "sar"
    else:
        return "imul"

# Render a raw byte string as a GAS .byte directive line (or empty string if length 0).
def xa_gas_ascii(s: str) -> str:
    if al_num_eq(al_len(s), 0):
        return ""
    else:
        body = xa_gas_bytes_loop(s, 0, al_len(s), None)
        return xa_cat3("  .byte ", body, "\n")

# Format a label ID as a GAS symbol name, prefixing numeric local labels with '.L'.
def xa_gas_lbl(lbl):
    if numberp(lbl):
        return (".L" + str(lbl))
    else:
        return lbl

# Renders GAS lines for low opcodes (labels, moves, branches and ALU immediates).
# local
def xa_gas_inst_low(op, ins):
    __xar_case_k = op
    if al_equal(__xar_case_k, 0):
        return (xa_gas_lbl(nth(1, ins)) + ":\n")
    elif al_equal(__xar_case_k, 1):
        return xa_cat5("  mov ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 2):
        return xa_gas_rm("  mov ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 3):
        return xa_gas_mr("  mov qword ptr ", nth(1, ins), nth(2, ins), xa_reg_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 4):
        return xa_cat5("  mov ", xa_reg_name(nth(1, ins)), ", ", str(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
        return xa_cat5("  j", nth(1, ins), " ", xa_gas_lbl(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
        return xa_cat3("  jmp ", xa_gas_lbl(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 9):
        return xa_cat3("  call ", xa_gas_lbl(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
        return xa_gas_alu_line(("  " + xa_gas_alu_op(op)), xa_reg_name(nth(1, ins)), str(nth(2, ins)))
    elif al_equal(__xar_case_k, 14):
        return xa_gas_learm(nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 15):
        return xa_cat5("  lea ", xa_reg_name(nth(1, ins)), ", [rip + ", xa_gas_lbl(nth(2, ins)), "]\n")
    elif al_equal(__xar_case_k, 16):
        return xa_cat5("  mov ", xa_reg_name(nth(1, ins)), ", qword ptr [rip + ", xa_gas_lbl(nth(2, ins)), "]\n")
    elif al_equal(__xar_case_k, 17):
        return xa_cat5("  mov qword ptr [rip + ", xa_gas_lbl(nth(1, ins)), "], ", xa_reg_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 18):
        return xa_cat3("  push ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 19):
        return xa_cat3("  pop ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 20):
        return xa_cat3("  push ", str(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 21):
        return "  ret\n"
    elif al_equal(__xar_case_k, 38):
        return xa_gas_movzxrm(nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 39):
        return xa_gas_mr("  mov byte ptr ", nth(1, ins), nth(2, ins), xa_reg8_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 40):
        return xa_gas_rx_disp("  movzx ", xa_reg_name(nth(1, ins)), ", byte ptr ", nth(2, ins), nth(3, ins), 1, xa_idx_disp(ins))
    elif al_equal(__xar_case_k, 41):
        return xa_gas_xr_disp("  mov byte ptr ", nth(1, ins), nth(2, ins), 1, xa_idx_disp(ins), xa_reg8_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 42):
        return xa_gas_rx_disp("  mov ", xa_reg32_name(nth(1, ins)), ", dword ptr ", nth(2, ins), nth(3, ins), 4, xa_idx_disp(ins))
    elif al_equal(__xar_case_k, 43):
        return xa_gas_xr_disp("  mov dword ptr ", nth(1, ins), nth(2, ins), 4, xa_idx_disp(ins), xa_reg32_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 44):
        return xa_gas_rx_disp("  mov ", xa_reg_name(nth(1, ins)), ", qword ptr ", nth(2, ins), nth(3, ins), 8, xa_idx_disp(ins))
    elif al_equal(__xar_case_k, 45):
        return xa_gas_xr_disp("  mov qword ptr ", nth(1, ins), nth(2, ins), 8, xa_idx_disp(ins), xa_reg_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 46):
        return xa_cat3("  .quad ", str(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 47):
        return xa_cat3("  .quad ", xa_gas_lbl(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 48):
        return xa_gas_ascii(nth(1, ins))
    elif al_equal(__xar_case_k, 49):
        return xa_cat3("  .zero ", str(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 50):
        return "  .p2align 3\n"
    elif al_equal(__xar_case_k, 51):
        return "  .p2align 4\n"
    elif al_equal(__xar_case_k, 52):
        return "  cqo\n"
    elif al_equal(__xar_case_k, 53):
        return "  syscall\n"
    elif al_equal(__xar_case_k, 54):
        return "  rep movsb\n"
    elif al_equal(__xar_case_k, 55):
        return "  rep movsq\n"
    elif al_equal(__xar_case_k, 56):
        return xa_cat5("  mov ", xa_reg32_name(nth(1, ins)), ", ", xa_reg32_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 57):
        return xa_cat3("  shl ", xa_reg_name(nth(1, ins)), ", cl\n")
    elif al_equal(__xar_case_k, 58):
        return xa_cat3("  shr ", xa_reg_name(nth(1, ins)), ", cl\n")
    elif al_equal(__xar_case_k, 59):
        return xa_cat3("  call ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 60):
        return xa_cat3("  jmp ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 61):
        return xa_cat3("  neg ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 62):
        return xa_cat3("  not ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 63):
        return xa_cat3("  mul ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 64):
        return xa_cat3("  imul ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 65):
        return xa_cat3("  div ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 66):
        return xa_cat3("  idiv ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 67):
        return xa_cat3("  sar ", xa_reg_name(nth(1, ins)), ", cl\n")
    elif al_equal(__xar_case_k, 68):
        return "  rdtsc\n"
    elif al_equal(__xar_case_k, 69):
        return xa_cat5("  popcnt ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 37):
        return xa_gas_alu_line(("  " + xa_gas_alu_op(op)), xa_reg_name(nth(1, ins)), xa_reg_name(nth(2, ins)))
    else:
        return xa_x64_mir_unknown_err(op)

# Renders GAS lines for mid opcodes (shifts, calls, 32-bit ops and SSE2 scalar ops).
# local
def xa_gas_inst_mid(op, ins):
    __xar_case_k = op
    if al_equal(__xar_case_k, 70):
        return xa_cat5("  mov ", xa_reg_name(nth(1, ins)), ", qword ptr gs:[", str(nth(2, ins)), "]\n")
    elif al_equal(__xar_case_k, 71):
        return xa_cat5("  mov qword ptr gs:[", str(nth(1, ins)), "], ", xa_reg_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 72):
        return xa_gas_mr("  lock xadd qword ptr ", nth(1, ins), nth(2, ins), xa_reg_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 73):
        return xa_gas_mr("  lock xchg qword ptr ", nth(1, ins), nth(2, ins), xa_reg_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 74):
        return xa_gas_mr("  lock cmpxchg qword ptr ", nth(1, ins), nth(2, ins), xa_reg_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 75):
        return "  pause\n"
    elif al_equal(__xar_case_k, 76):
        return xa_cat5("  cmov", nth(1, ins), " ", xa_reg_name(nth(2, ins)), xa_cat3(", ", xa_reg_name(nth(3, ins)), "\n"))
    elif al_equal(__xar_case_k, 77):
        return xa_cat5("  imul ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), xa_cat3(", ", str(nth(3, ins)), "\n"))
    elif al_equal(__xar_case_k, 78):
        return xa_cat5("  bsf ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 79):
        return xa_cat5("  movq ", xa_xmm_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 80):
        return xa_cat5("  movq ", xa_reg_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 81):
        return xa_gas_movdquxm(nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 82):
        return xa_gas_xx("  pcmpeqb ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 83):
        return xa_gas_xx("  por ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 84):
        return xa_cat5("  pmovmskb ", xa_reg32_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 85):
        return xa_gas_xx("  punpcklqdq ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 86):
        return xa_gas_xx("  addsd ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 87):
        return xa_gas_xx("  subsd ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 88):
        return xa_gas_xx("  mulsd ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 89):
        return xa_gas_xx("  divsd ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 90):
        return xa_gas_xx("  sqrtsd ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 91):
        return xa_gas_xx("  ucomisd ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 92):
        return xa_cat5("  cvtsi2sd ", xa_xmm_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 93):
        return xa_cat5("  cvttsd2si ", xa_reg_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 94):
        return xa_gas_xx("  movsd ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 95):
        return xa_gas_movsdxm(nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 96):
        return xa_gas_mr("  movsd qword ptr ", nth(1, ins), nth(2, ins), xa_xmm_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 97):
        return xa_gas_xm("  movupd ", "xmmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 98):
        return xa_gas_mr("  movupd xmmword ptr ", nth(1, ins), nth(2, ins), xa_xmm_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 99):
        return xa_gas_xx("  addpd ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 100):
        return xa_gas_xx("  mulpd ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 101):
        return xa_gas_xx("  unpcklpd ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 102):
        return xa_gas_xx("  unpckhpd ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 103):
        return "  cpuid\n"
    elif al_equal(__xar_case_k, 104):
        return "  xgetbv\n"
    elif al_equal(__xar_case_k, 105):
        return "  vzeroupper\n"
    elif al_equal(__xar_case_k, 106):
        return xa_gas_ym("  vmovupd ", "ymmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 107):
        return xa_gas_mr("  vmovupd ymmword ptr ", nth(1, ins), nth(2, ins), xa_ymm_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 108):
        return xa_gas_yyy("  vaddpd ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 109):
        return xa_gas_yyy("  vmulpd ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 110):
        return xa_gas_packed_fma("  vfmadd231pd ", ins)
    elif al_equal(__xar_case_k, 111):
        return xa_gas_ym("  vbroadcastsd ", "qword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 112):
        return xa_cat5("  vextractf128 ", xa_xmm_name(nth(1, ins)), ", ", xa_ymm_name(nth(2, ins)), xa_cat3(", ", str(nth(3, ins)), "\n"))
    elif al_equal(__xar_case_k, 113):
        return xa_gas_yyy("  vpxor ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 114):
        return xa_gas_xm("  movss ", "dword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 115):
        return xa_gas_mr("  movss dword ptr ", nth(1, ins), nth(2, ins), xa_xmm_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 116):
        return xa_gas_xx("  cvtss2sd ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 117):
        return xa_gas_xx("  cvtsd2ss ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 118):
        return xa_gas_xx("  addss ", nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 119):
        return xa_gas_xx("  mulss ", nth(1, ins), nth(2, ins))
    else:
        return xa_x64_mir_unknown_err(op)

# Renders GAS lines for high opcodes (AVX, packed, SHA-NI, GS-base and setcc ops).
# local
def xa_gas_inst_high(op, ins):
    __xar_case_k = op
    if al_equal(__xar_case_k, 135):
        return xa_cat5("  mov ", xa_reg32_name(nth(1, ins)), ", dword ptr ", xa_gas_mem(nth(2, ins), nth(3, ins)), "\n")
    elif al_equal(__xar_case_k, 261):
        return xa_cat5("  movsxd ", xa_reg_name(nth(1, ins)), ", dword ptr ", xa_gas_mem(nth(2, ins), nth(3, ins)), "\n")
    elif al_equal(__xar_case_k, 263):
        return xa_cat5("  bt ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 266):
        return xa_cat5("  add ", xa_reg32_name(nth(1, ins)), ", ", str(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 136):
        return xa_cat5("  mov dword ptr ", xa_gas_mem(nth(1, ins), nth(2, ins)), ", ", xa_reg32_name(nth(3, ins)), "\n")
    elif al_equal(__xar_case_k, 137):
        return xa_cat5("  ror ", xa_reg32_name(nth(1, ins)), ", ", str(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 183):
        return xa_cat5("  ror ", xa_reg_name(nth(1, ins)), ", ", str(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 187):
        return xa_gas_rx_disp("  mov ", xa_reg_name(nth(1, ins)), ", qword ptr ", nth(2, ins), nth(3, ins), 1, xa_idx_disp(ins))
    elif al_equal(__xar_case_k, 188):
        return xa_gas_xr_disp("  mov qword ptr ", nth(1, ins), nth(2, ins), 1, xa_idx_disp(ins), xa_reg_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 196):
        return xa_gas_xidx("  movsd ", "qword ptr ", ins)
    elif al_equal(__xar_case_k, 197):
        return xa_gas_xidx("  movss ", "dword ptr ", ins)
    elif al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 211):
        return xa_gas_vsib(ins)
    elif al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226):
        return xa_gas_fpx(op, ins)
    elif al_equal(__xar_case_k, 227):
        return "  in al, dx\n"
    elif al_equal(__xar_case_k, 228):
        return "  in ax, dx\n"
    elif al_equal(__xar_case_k, 229):
        return "  in eax, dx\n"
    elif al_equal(__xar_case_k, 230):
        return "  out dx, al\n"
    elif al_equal(__xar_case_k, 231):
        return "  out dx, ax\n"
    elif al_equal(__xar_case_k, 232):
        return "  out dx, eax\n"
    elif al_equal(__xar_case_k, 233):
        return "  rdmsr\n"
    elif al_equal(__xar_case_k, 234):
        return "  wrmsr\n"
    elif al_equal(__xar_case_k, 235):
        return xa_cat3("  rdrand ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 236):
        return xa_cat3("  rdseed ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 237):
        return "  hlt\n"
    elif al_equal(__xar_case_k, 191):
        if pairp(tail(ins)):
            return ("  .skip " + str(nth(1, ins)) + ", 0x90\n")
        else:
            return "  .p2align 5\n"
    elif al_equal(__xar_case_k, 267):
        if pairp(tail(ins)):
            return ("  .skip " + str(nth(1, ins)) + ", 0x90\n")
        else:
            return "  .p2align 6\n"
    elif al_equal(__xar_case_k, 189):
        return xa_cat5("  tzcnt ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 190):
        return xa_gas_xr_disp(("  " + xa_gas_alu_op(nth(5, ins)) + " qword ptr "), nth(1, ins), nth(2, ins), 1, nth(4, ins), xa_reg_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 138):
        return xa_cat3("  bswap ", xa_reg32_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 207):
        return xa_cat3("  bswap ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 139):
        return xa_cat5("  bsr ", xa_reg_name(nth(1, ins)), ", ", xa_reg_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 120):
        return xa_gas_rx_disp("  movsxd ", xa_reg_name(nth(1, ins)), ", dword ptr ", nth(2, ins), nth(3, ins), 4, xa_idx_disp(ins))
    elif al_equal(__xar_case_k, 121):
        return xa_gas_ym("  vmovups ", "ymmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 134):
        return xa_gas_ym("  vcvtps2pd ", "xmmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 122):
        return xa_gas_mr("  vmovups ymmword ptr ", nth(1, ins), nth(2, ins), xa_ymm_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 123):
        return xa_gas_yyy("  vaddps ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 124):
        return xa_gas_yyy("  vmulps ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 125):
        return xa_gas_packed_fma("  vfmadd231ps ", ins)
    elif al_equal(__xar_case_k, 126):
        return xa_gas_ym("  vbroadcastss ", "dword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 127):
        return xa_gas_ym("  vmovdqu ", "ymmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 128):
        return xa_gas_mr("  vmovdqu ymmword ptr ", nth(1, ins), nth(2, ins), xa_ymm_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 129):
        return xa_gas_yyy("  vpaddd ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 130):
        return xa_gas_yyy("  vpmulld ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 131):
        return xa_gas_yyy("  vpcmpeqb ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 132):
        return xa_cat5("  vpmovmskb ", xa_reg32_name(nth(1, ins)), ", ", xa_ymm_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 133):
        return xa_cat5("  vpbroadcastb ", xa_ymm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 140):
        return xa_cat5("  set", nth(1, ins), " ", xa_reg8_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 141):
        return xa_cat5("  movzx ", xa_reg32_name(nth(1, ins)), ", ", xa_reg8_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 142):
        return xa_gas_mr("  mov qword ptr ", nth(1, ins), nth(2, ins), str(nth(3, ins)))
    elif al_equal(__xar_case_k, 143):
        return xa_cat5("  movsx ", xa_reg_name(nth(1, ins)), ", word ptr ", xa_gas_mem(nth(2, ins), nth(3, ins)), "\n")
    elif al_equal(__xar_case_k, 144):
        return xa_gas_mr("  mov word ptr ", nth(1, ins), nth(2, ins), xa_reg16_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 145):
        return xa_gas_movsx_rr(nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 148):
        return xa_cat5("  lea ", xa_reg_name(nth(1, ins)), ", ", xa_gas_idxmem_disp(nth(2, ins), nth(3, ins), al_wrap((1 << (nth(4, ins) & 63))), nth(5, ins)), "\n")
    elif al_equal(__xar_case_k, 150):
        return xa_cat5("  mov qword ptr gs:[", str(nth(1, ins)), "], ", str(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 151):
        return xa_gas_mr("  movdqu xmmword ptr ", nth(1, ins), nth(2, ins), xa_xmm_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 240) or al_equal(__xar_case_k, 241) or al_equal(__xar_case_k, 242):
        return xa_gas_xx((lambda __xar_k: ("  movdqa " if al_equal(__xar_k, 152) else ("  punpckhqdq " if al_equal(__xar_k, 153) else ("  paddd " if al_equal(__xar_k, 154) else ("  pshufb " if al_equal(__xar_k, 156) else ("  sha256msg1 " if al_equal(__xar_k, 159) else ("  sha256msg2 " if al_equal(__xar_k, 160) else ("  pxor " if al_equal(__xar_k, 168) else ("  addps " if al_equal(__xar_k, 169) else ("  mulps " if al_equal(__xar_k, 170) else ("  paddb " if al_equal(__xar_k, 179) else ("  pcmpgtb " if al_equal(__xar_k, 181) else ("  minsd " if al_equal(__xar_k, 184) else ("  maxsd " if al_equal(__xar_k, 185) else ("  paddq " if al_equal(__xar_k, 192) else ("  psubq " if al_equal(__xar_k, 193) else ("  subpd " if al_equal(__xar_k, 194) else ("  pand " if al_equal(__xar_k, 195) else ("  subps " if al_equal(__xar_k, 198) else ("  psubd " if al_equal(__xar_k, 199) else ("  minps " if al_equal(__xar_k, 200) else ("  minpd " if al_equal(__xar_k, 201) else ("  maxps " if al_equal(__xar_k, 202) else ("  maxpd " if al_equal(__xar_k, 203) else ("  pcmpgtd " if al_equal(__xar_k, 204) else ("  pmuludq " if al_equal(__xar_k, 205) else ("  punpckldq " if al_equal(__xar_k, 206) else ("  divpd " if al_equal(__xar_k, 208) else ("  sqrtpd " if al_equal(__xar_k, 209) else ("  sha1nexte " if al_equal(__xar_k, 240) else ("  sha1msg1 " if al_equal(__xar_k, 241) else "  sha1msg2 ")))))))))))))))))))))))))))))))(op), nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 155):
        return xa_cat5("  pshufd ", xa_xmm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), xa_cat3(", ", str(nth(3, ins)), "\n"))
    elif al_equal(__xar_case_k, 157):
        return xa_cat5("  palignr ", xa_xmm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), xa_cat3(", ", str(nth(3, ins)), "\n"))
    elif al_equal(__xar_case_k, 262):
        return xa_cat5("  roundsd ", xa_xmm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), xa_cat3(", ", str(nth(3, ins)), "\n"))
    elif al_equal(__xar_case_k, 158):
        return xa_cat5("  sha256rnds2 ", xa_xmm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), ", xmm0\n")
    elif al_equal(__xar_case_k, 239):
        return xa_cat5("  sha1rnds4 ", xa_xmm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), xa_cat3(", ", str(nth(3, ins)), "\n"))
    elif al_equal(__xar_case_k, 243):
        return "  rep stosb\n"
    elif al_equal(__xar_case_k, 244):
        return "  rep stosq\n"
    elif al_equal(__xar_case_k, 245):
        return xa_cat5("  movzx ", xa_reg_name(nth(1, ins)), ", word ptr ", xa_gas_mem(nth(2, ins), nth(3, ins)), "\n")
    elif al_equal(__xar_case_k, 246):
        return xa_gas_rx_disp("  movzx ", xa_reg_name(nth(1, ins)), ", word ptr ", nth(2, ins), nth(3, ins), 1, xa_idx_disp(ins))
    elif al_equal(__xar_case_k, 247):
        return xa_gas_rx_disp("  mov ", xa_reg32_name(nth(1, ins)), ", dword ptr ", nth(2, ins), nth(3, ins), 1, xa_idx_disp(ins))
    elif al_equal(__xar_case_k, 248):
        return xa_gas_xr_disp("  mov dword ptr ", nth(1, ins), nth(2, ins), 1, xa_idx_disp(ins), xa_reg32_name(nth(3, ins)))
    elif al_equal(__xar_case_k, 161):
        return xa_gas_xxx("  vfmadd231sd ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 162):
        return xa_gas_xxx("  vfmadd231ss ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 163):
        return xa_cat5("  xor ", xa_reg32_name(nth(1, ins)), ", ", xa_reg32_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 164):
        return xa_cat5("  vmovapd ", xa_ymm_name(nth(1, ins)), ", ", xa_ymm_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 165):
        return xa_cat5("  vbroadcastsd ", xa_ymm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 166):
        return xa_cat5("  vbroadcastss ", xa_ymm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 167):
        return xa_cat5("  vcvtps2pd ", xa_ymm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 171):
        return xa_gas_ym("  vpmovsxdq ", "xmmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 173):
        return xa_cat5("  vpmovsxdq ", xa_ymm_name(nth(1, ins)), ", ", xa_xmm_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213):
        return xa_gas_yyy((lambda __xar_k: ("  vpaddq " if al_equal(__xar_k, 172) else ("  vpor " if al_equal(__xar_k, 174) else ("  vfmadd213pd " if al_equal(__xar_k, 175) else ("  vfmadd213ps " if al_equal(__xar_k, 176) else ("  vsubpd " if al_equal(__xar_k, 212) else "  vdivpd "))))))(op), nth(1, ins), nth(2, ins), nth(3, ins))
    elif al_equal(__xar_case_k, 177):
        return xa_cat3("  rdgsbase ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 178):
        return xa_cat3("  wrgsbase ", xa_reg_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 180):
        return xa_cat5("  movdqu ", xa_xmm_name(nth(1, ins)), ", xmmword ptr [rip + ", xa_gas_lbl(nth(2, ins)), "]\n")
    elif al_equal(__xar_case_k, 214):
        return xa_cat5("  vsqrtpd ", xa_ymm_name(nth(1, ins)), ", ", xa_ymm_name(nth(2, ins)), "\n")
    elif al_equal(__xar_case_k, 238):
        return xa_cat3("  div ", xa_reg32_name(nth(1, ins)), "\n")
    elif al_equal(__xar_case_k, 186):
        __xar_case_k_2 = nth(1, ins)
        if al_equal(__xar_case_k_2, 0):
            return "  lfence\n"
        elif al_equal(__xar_case_k_2, 1):
            return "  sfence\n"
        elif al_equal(__xar_case_k_2, 2):
            return "  mfence\n"
        else:
            raise RuntimeError(("xa-gas-inst: invalid fence kind: " + str(nth(1, ins))))
    elif al_equal(__xar_case_k, 182):
        raise RuntimeError("xa-gas-inst: op 182 is the Win64 page-probe pseudo-op, valid only in a Win64 object")
    else:
        return xa_x64_mir_unknown_err(op)

# Render one normalized x86-64 IR instruction as an Intel-syntax GAS assembly line.
def xa_gas_inst(ins):
    op = head(ins)
    if (op < 70):
        return xa_gas_inst_low(op, ins)
    elif (op < 120):
        return xa_gas_inst_mid(op, ins)
    elif (((op >= 249) and (op <= 260)) or
        al_num_eq(op, 264) or
        al_num_eq(op, 265) or
        ((op >= 268) and (op <= 272))):
        return xa_gas_avx2_int(op, ins)
    else:
        return xa_gas_inst_high(op, ins)

# Render a register-to-register sign-extension (8/16/32 -> 64) in Intel-syntax GAS.
def xa_gas_movsx_rr(wty, rd, rs):
    dn = xa_reg_name(rd)
    __xar_case_k = wty
    if al_equal(__xar_case_k, 32):
        return xa_cat5("  movsxd ", dn, ", ", xa_reg32_name(rs), "\n")
    elif al_equal(__xar_case_k, 16):
        return xa_cat5("  movsx ", dn, ", ", xa_reg16_name(rs), "\n")
    else:
        return xa_cat5("  movsx ", dn, ", ", xa_reg8_name(rs), "\n")

# Render a 64-bit memory-to-register load instruction line in Intel-syntax GAS.
def xa_gas_rm(pfx, dst, base, disp):
    m = xa_gas_mem(base, disp)
    return xa_cat5(pfx, xa_reg_name(dst), ", qword ptr ", m, "\n")

# Render a base+disp lea instruction line in Intel-syntax GAS.
def xa_gas_learm(dst, base, disp):
    m = xa_gas_mem(base, disp)
    return xa_cat5("  lea ", xa_reg_name(dst), ", ", m, "\n")

# Render a register/immediate-to-memory store instruction line in Intel-syntax GAS.
def xa_gas_mr(pfx, base, disp, rname):
    m = xa_gas_mem(base, disp)
    return xa_cat5(pfx, m, ", ", rname, "\n")

# Render an indexed SIB memory-to-register load with optional displacement in GAS.
def xa_gas_rx_disp(pfx, rname, mid, base, idx, sc, disp):
    m = xa_gas_idxmem_disp(base, idx, sc, disp)
    return xa_cat5(pfx, rname, mid, m, "\n")

# Render a scalar SSE SIB load `(196|197 xmm base idx disp sc)` as `movsd/movss xmmN, ptr [base + idx*2^sc + disp]`.
def xa_gas_xidx(pfx, ptr, ins):
    m = xa_gas_idxmem_disp(nth(2, ins), nth(3, ins), al_wrap((1 << (nth(5, ins) & 63))), nth(4, ins))
    return xa_cat5(pfx, xa_xmm_name(nth(1, ins)), (", " + ptr), m, "\n")

# Render a SIB vector move, load `(210 x base idx disp sc kind)` or store `(211 base idx x disp sc kind)`, as
# movupd / movdqu (xmmword, kinds 0 / 1) or vmovupd / vmovdqu (ymmword, kinds 2 / 3).
def xa_gas_vsib(ins):
    st_p = al_bool(al_num_eq(head(ins), 211))
    k = nth(6, ins)
    r = (nth(3, ins) if al_truthy(st_p) else nth(1, ins))
    rn = (xa_ymm_name(r) if (k >= 2) else xa_xmm_name(r))
    m = (("ymmword ptr " if (k >= 2) else "xmmword ptr ") + xa_gas_idxmem_disp((nth(1, ins) if al_truthy(st_p) else nth(2, ins)), (nth(2, ins) if al_truthy(st_p) else nth(3, ins)), al_wrap((1 << (nth(5, ins) & 63))), nth(4, ins)))
    mn = (lambda __xar_k: ("  movupd " if al_equal(__xar_k, 0) else ("  movdqu " if al_equal(__xar_k, 1) else ("  vmovupd " if al_equal(__xar_k, 2) else "  vmovdqu "))))(k)
    if al_truthy(st_p):
        return xa_cat5(mn, m, ", ", rn, "\n")
    else:
        return xa_cat5(mn, rn, ", ", m, "\n")

# Render an indexed SIB register-to-memory store with optional displacement in GAS.
def xa_gas_xr_disp(pfx, base, idx, sc, disp, rname):
    m = xa_gas_idxmem_disp(base, idx, sc, disp)
    return xa_cat5(pfx, m, ", ", rname, "\n")

# Render a zero-extending byte memory load (movzx r64, byte ptr [base+disp]) in GAS.
def xa_gas_movzxrm(dst, base, disp):
    m = xa_gas_mem(base, disp)
    return xa_cat5("  movzx ", xa_reg_name(dst), ", byte ptr ", m, "\n")

# Render an XMM memory-load instruction line with explicit pointer width in GAS.
def xa_gas_xm(pfx, ptr, xmm, base, disp):
    m = xa_gas_mem(base, disp)
    return xa_cat5(pfx, xa_xmm_name(xmm), (", " + ptr), m, "\n")

# Render an unaligned 128-bit movdqu XMM load in Intel-syntax GAS.
def xa_gas_movdquxm(xmm, base, disp):
    return xa_gas_xm("  movdqu ", "xmmword ptr ", xmm, base, disp)

# Render a scalar 64-bit movsd XMM load in Intel-syntax GAS.
def xa_gas_movsdxm(xmm, base, disp):
    return xa_gas_xm("  movsd ", "qword ptr ", xmm, base, disp)

# Render a two-operand XMM-to-XMM SSE instruction line in Intel-syntax GAS.
def xa_gas_xx(pfx, xdst, xsrc):
    return xa_cat5(pfx, xa_xmm_name(xdst), ", ", xa_xmm_name(xsrc), "\n")

# Render a YMM memory-load/broadcast AVX instruction line in Intel-syntax GAS.
def xa_gas_ym(pfx, ptr, ymm, base, disp):
    m = xa_gas_mem(base, disp)
    return xa_cat5(pfx, xa_ymm_name(ymm), (", " + ptr), m, "\n")

# Render a three-operand YMM AVX/AVX2/FMA instruction line in Intel-syntax GAS.
def xa_gas_yyy(pfx, ydst, ysrc1, ysrc2):
    return xa_cat5(pfx, xa_ymm_name(ydst), ", ", xa_ymm_name(ysrc1), xa_cat3(", ", xa_ymm_name(ysrc2), "\n"))

# Render a scalar three-operand VEX instruction with XMM operands in Intel syntax.
def xa_gas_xxx(pfx, dst, src1, src2):
    return xa_cat5(pfx, xa_xmm_name(dst), ", ", xa_xmm_name(src1), xa_cat3(", ", xa_xmm_name(src2), "\n"))

# Packed FMA defaults to YMM for legacy runtime kernels; an explicit zero selects XMM.
# local
def xa_gas_packed_fma(pfx, ins):
    d = nth(1, ins)
    a = nth(2, ins)
    b = nth(3, ins)
    if al_equal(nth(4, ins), 0):
        return xa_gas_xxx(pfx, d, a, b)
    else:
        return xa_gas_yyy(pfx, d, a, b)

# Render the SIMD forms used by signed dot, scalar negated FMA and F16C conversion.
def xa_gas_fpx(op, ins):
    d = nth(1, ins)
    s = nth(2, ins)
    u = nth(3, ins)
    pfx = nth(
        al_wrap((op - 215)),
        [
            "  vfnmadd231sd ",
            "  vfnmadd231ss ",
            "  pmaddwd ",
            "  punpcklbw ",
            "  punpckhbw ",
            "  psraw ",
            "  shufps ",
            "  packssdw ",
            "  cmpps ",
            "  pandn ",
            "  vcvtph2ps ",
            "  vcvtps2ph "
        ]
    )
    __xar_case_k = op
    if al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216):
        return xa_gas_xxx(pfx, d, s, u)
    elif al_equal(__xar_case_k, 220):
        return xa_cat5(pfx, xa_xmm_name(d), ", ", str(s), "\n")
    elif al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 226):
        if (al_num_eq(op, 226) and (not al_equal(u, 0))):
            raise RuntimeError("vcvtps2ph requires the RNE immediate 0")
        else:
            return (pfx + xa_xmm_name(d) + ", " + xa_xmm_name(s) + ", " + str(u) + "\n")
    else:
        return xa_gas_xx(pfx, d, s)

# Format a generic two-operand Intel-syntax GAS ALU instruction line.
def xa_gas_alu_line(pfx: str, lhs: str, rhs: str) -> str:
    head_2 = (pfx + " ")
    tail_2 = (", " + rhs)
    return xa_cat4(head_2, lhs, tail_2, "\n")

# Tail-recursively render an entire normalized IR list into Intel-syntax GAS text.
def xa_emit_gas_loop(insts: list[Any], acc: XaIrStrList) -> str:
    if (insts is None):
        return xa_join_rev(acc)
    else:
        return xa_emit_gas_loop(tail(insts), cons(xa_gas_inst(head(insts)), acc))

# Emit a complete Linux x86-64 .s assembly file (.text, .data, .bss) for optional GAS cross-checks.
def xa_emit_gas(codeinsts: list[Any], datainsts: list[Any], bsssize: int) -> str:
    hdr = ".intel_syntax noprefix\n.text\n.global _start\n"
    ctxt = xa_emit_gas_loop(xa_x64_compact_tc_stores(xa_norm_insts(codeinsts)), None)
    dhdr = "\n.data\n.p2align 3\n"
    dtxt = xa_emit_gas_loop(xa_norm_insts(datainsts), None)
    btxt = xa_cat3("\n.bss\n.p2align 3\nxa_bss_base:\n  .zero ", str(bsssize), "\n")
    return xa_cat5(hdr, ctxt, dhdr, dtxt, btxt)

# Size & raw byte encoding for 32-bit `add r32, imm` (`op 266`, sets 32-bit OF/ZF and zero-extends dst).
def xa_add32ri_size(dst: int, imm: int) -> int:
    hi = xa_reg_hi(dst)
    if al_truthy(xa_i8_fits(imm)):
        return al_wrap((3 + hi))
    elif al_num_eq(dst, 0):
        return 5
    else:
        return al_wrap((6 + hi))

def xa_enc_add32ri_raw(dst, imm, acc):
    d = (
        dst
        if (numberp(dst) and (dst >= 0) and (dst <= 15))
        else raise_err("add32-ri: reg out of range")
    )
    hi = xa_reg_hi(d)
    mrm = xa_modrm(3, 0, xa_reg_lo(d))
    if al_truthy(xa_i8_fits(imm)):
        if al_num_eq(hi, 0):
            return cons(xa_pk3(131, mrm, imm), acc)
        else:
            return cons(xa_pk4(65, 131, mrm, imm), acc)
    elif al_num_eq(d, 0):
        return cons(xa_pk1_u32(5, xa_chk_i32(imm, "add32-ri")), acc)
    elif al_num_eq(hi, 0):
        return cons(xa_pk2_u32(129, mrm, xa_chk_i32(imm, "add32-ri")), acc)
    else:
        return cons(xa_pk3_u32(65, 129, mrm, xa_chk_i32(imm, "add32-ri")), acc)

