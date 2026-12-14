# [Alien pure view (python) | 63 fns, 0 structs | 0 effectful]
from __future__ import annotations
from typing import Annotated
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Builds the raw byte table of 256 pre-allocated 1-byte Alien string heap objects (255..0)
# so rt_d_byte_strs serves zero-allocation single-byte strings for byte and slice indexing.
def xa_air_rt_w1d_byte_strs_rev(b, acc):
    if (b < 0):
        return acc
    else:
        __th_1 = acc
        __th_2 = cons(0, __th_1)
        __th_3 = cons(0, __th_2)
        __th_4 = cons(0, __th_3)
        __th_5 = cons(0, __th_4)
        __th_6 = cons(0, __th_5)
        __th_7 = cons(0, __th_6)
        __th_8 = cons(0, __th_7)
        __th_9 = cons(b, __th_8)
        __th_10 = cons(0, __th_9)
        __th_11 = cons(0, __th_10)
        __th_12 = cons(0, __th_11)
        __th_13 = cons(0, __th_12)
        __th_14 = cons(0, __th_13)
        __th_15 = cons(0, __th_14)
        __th_16 = cons(0, __th_15)
        __th_17 = cons(1, __th_16)
        __th_18 = cons(0, __th_17)
        __th_19 = cons(0, __th_18)
        __th_20 = cons(0, __th_19)
        __th_21 = cons(0, __th_20)
        __th_22 = cons(0, __th_21)
        __th_23 = cons(0, __th_22)
        __th_24 = cons(24, __th_23)
        __th_25 = cons(16, __th_24)
        return xa_air_rt_w1d_byte_strs_rev((b - 1), __th_25)

# Tail-recursively encodes 32-bit unsigned integers into reversed little-endian bytes for static tables.
def xa_air_rt_w1d_u32s_to_le_rev(xs, acc):
    if (xs is None):
        return acc
    else:
        w = head(xs)
        b0 = (w & 255)
        b1 = ((w >> 8) & 255)
        b2 = ((w >> 16) & 255)
        b3 = ((w >> 24) & 255)
        return xa_air_rt_w1d_u32s_to_le_rev(tail(xs), cons(b3, cons(b2, cons(b1, cons(b0, acc)))))

# Serializes a list of 32-bit unsigned constants (SHA-256 H0 and K) to little-endian raw data bytes.
def xa_air_rt_w1d_u32s_to_le(xs):
    return reverse(xa_air_rt_w1d_u32s_to_le_rev(xs, None))

# Single bit-loop computing one entry of the Castagnoli CRC32C (0x82F63B78) lookup table.
# local
def xa_air_rt_w1d_crc32c_bits(c, k):
    if (k <= 0):
        return c
    else:
        return xa_air_rt_w1d_crc32c_bits((((c >> 1) ^ 2197175160) if al_num_eq((c & 1), 1) else (c >> 1)), al_wrap((k - 1)))

# Builds the base 256-entry Castagnoli CRC32C table T0 in a fresh mutable i64-vec.
# local
def xa_air_rt_w1d_crc32c_t0(i, v):
    if (i >= 256):
        return v
    else:
        return xa_air_rt_w1d_crc32c_t0(al_wrap((i + 1)), i64_vec_set(v, i, xa_air_rt_w1d_crc32c_bits(i, 8)))

# Derives slicing-by-8 table T_k from T0 and T_{k-1}.
# local
def xa_air_rt_w1d_crc32c_next(t0, prev, i, out):
    if (i >= 256):
        return out
    else:
        p = al_vec_ref(prev, i)
        nx = (al_vec_ref(t0, (p & 255)) ^ (p >> 8))
        return xa_air_rt_w1d_crc32c_next(t0, prev, al_wrap((i + 1)), i64_vec_set(out, i, nx))

# Appends 256 u32 entries of one CRC32C table in little-endian order onto reversed byte list acc.
# local
def xa_air_rt_w1d_crc32c_ser(tbl, i, acc):
    if (i >= 256):
        return acc
    else:
        w = al_vec_ref(tbl, i)
        b0 = (w & 255)
        b1 = ((w >> 8) & 255)
        b2 = ((w >> 16) & 255)
        b3 = ((w >> 24) & 255)
        return xa_air_rt_w1d_crc32c_ser(tbl, al_wrap((i + 1)), cons(b3, cons(b2, cons(b1, cons(b0, acc)))))

# Builds all 8 slicing-by-8 Castagnoli CRC32C tables (T0..T7, 8192 bytes) for static .rodata.
# local
def xa_air_rt_w1d_crc32c_s8_loop(t0, cur, k, acc):
    acc1 = xa_air_rt_w1d_crc32c_ser(cur, 0, acc)
    if (k >= 7):
        return reverse(acc1)
    else:
        nxt = xa_air_rt_w1d_crc32c_next(t0, cur, 0, ([0] * 256))
        return xa_air_rt_w1d_crc32c_s8_loop(t0, nxt, al_wrap((k + 1)), acc1)

# Returns the 8192-byte little-endian slicing-by-8 Castagnoli CRC32C table (T0..T7).
def xa_air_rt_w1d_crc32c_s8_bytes():
    t0 = xa_air_rt_w1d_crc32c_t0(0, ([0] * 256))
    return xa_air_rt_w1d_crc32c_s8_loop(t0, t0, 0, None)

# Builds one 8-byte row of rt_d_mask8_idx for 8-bit mask m: set bit positions 0..7 packed first, padded with 0.
# local
def xa_air_rt_w1d_mask8_row(m, bit, cnt, acc):
    if (bit >= 8):
        return xa_air_rt_w1d_mask8_pad(cnt, acc)
    elif (not al_num_eq(((m >> (bit & 63)) & 1), 0)):
        return xa_air_rt_w1d_mask8_row(m, al_wrap((bit + 1)), al_wrap((cnt + 1)), cons(bit, acc))
    else:
        return xa_air_rt_w1d_mask8_row(m, al_wrap((bit + 1)), cnt, acc)

# Pads a reversed mask8 row to 8 bytes with trailing 0s.
# local
def xa_air_rt_w1d_mask8_pad(cnt, acc):
    if (cnt >= 8):
        return acc
    else:
        return xa_air_rt_w1d_mask8_pad(al_wrap((cnt + 1)), cons(0, acc))

# Builds the 2048-byte static LUT rt_d_mask8_idx (256 x 8 bytes) for branchless AVX2 mask unpacking.
# local
def xa_air_rt_w1d_mask8_bytes_loop(m, acc):
    if (m >= 256):
        return reverse(acc)
    else:
        return xa_air_rt_w1d_mask8_bytes_loop(al_wrap((m + 1)), xa_air_rt_w1d_mask8_row(m, 0, 0, acc))

# Returns the 2048-byte static LUT rt_d_mask8_idx mapping each 8-bit mask to 8 packed lane indices.
def xa_air_rt_w1d_mask8_bytes():
    return xa_air_rt_w1d_mask8_bytes_loop(0, None)

# Tail-recursively zero-extends 32-bit constants to 64-bit little-endian bytes in reverse order.
def xa_air_rt_w1d_u32s_to_u64_le_rev(xs, acc):
    if (xs is None):
        return acc
    else:
        w = head(xs)
        b0 = (w & 255)
        b1 = ((w >> 8) & 255)
        b2 = ((w >> 16) & 255)
        b3 = ((w >> 24) & 255)
        return xa_air_rt_w1d_u32s_to_u64_le_rev(tail(xs), cons(0, cons(0, cons(0, cons(0, cons(b3, cons(b2, cons(b1, cons(b0, acc)))))))))

# Zero-extends SHA-256 round constants to 64-bit little-endian slots for unextended i64 loads.
def xa_air_rt_w1d_u32s_to_u64_le(xs):
    return reverse(xa_air_rt_w1d_u32s_to_u64_le_rev(xs, None))

# Generates one unrolled Alien-S v2 SHA-256 compression round, reading bswapped input pairs
# for rounds 0..15 or expanding the message schedule W[t] on the fly for rounds 16..63.
def xa_air_rt_w1d_sha_round_form(idx, is_sched, stvars):
    va = nth(0, stvars)
    vb = nth(1, stvars)
    vc = nth(2, stvars)
    vd = nth(3, stvars)
    ve = nth(4, stvars)
    vf = nth(5, stvars)
    vg = nth(6, stvars)
    vh = nth(7, stvars)
    koff = (idx * 8)
    wbind = (
        (
            lambda m15, m2, m16, m7:
                [
                    [sym("x15"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("wp"), m15]]],
                    [sym("x2"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("wp"), m2]]],
                    [
                        sym("w0"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("wp"), m16]],
                            [
                                sym("xor"),
                                [sym("rotr32"), sym("x15"), 7],
                                [sym("rotr32"), sym("x15"), 18],
                                [sym("shr"), sym("x15"), 3]
                            ],
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("wp"), m7]],
                            [
                                sym("xor"),
                                [sym("rotr32"), sym("x2"), 17],
                                [sym("rotr32"), sym("x2"), 19],
                                [sym("shr"), sym("x2"), 10]
                            ]
                        ]
                    ],
                    [
                        sym("t1"),
                        sym("i64"),
                        [
                            sym("+"),
                            vh,
                            [sym("xor"), [sym("rotr32"), ve, 6], [sym("rotr32"), ve, 11], [sym("rotr32"), ve, 25]]
                        ]
                    ]
                ]
        )((-60 + (idx * 4)), (-8 + (idx * 4)), (-64 + (idx * 4)), (-28 + (idx * 4)))
        if al_truthy(is_sched)
        else (
            lambda wexpr:
                [
                    [sym("w0"), sym("i64"), wexpr],
                    [
                        sym("t1"),
                        sym("i64"),
                        [
                            sym("+"),
                            vh,
                            [sym("xor"), [sym("rotr32"), ve, 6], [sym("rotr32"), ve, 11], [sym("rotr32"), ve, 25]]
                        ]
                    ]
                ]
        )(([sym("shr"), sym("q01"), 32] if al_equal(idx, 0) else (sym("q01") if al_equal(idx, 1) else ([sym("shr"), sym("q23"), 32] if al_equal(idx, 2) else sym("q23")))))
    )
    return [
        sym("let*"),
        wbind,
        [sym("store"), sym("i32"), sym("wp"), (idx * 4), [sym("trunc"), sym("i32"), sym("w0")]],
        [
            sym("set!"),
            sym("t1"),
            [sym("+"), sym("t1"), [sym("xor"), vg, [sym("and"), ve, [sym("xor"), vf, vg]]]]
        ],
        [
            sym("set!"),
            sym("t1"),
            [sym("+"), sym("t1"), [sym("load"), sym("i64"), sym("kptr"), koff], sym("w0")]
        ],
        [sym("set!"), vd, [sym("+"), vd, sym("t1")]],
        [
            sym("set!"),
            sym("t1"),
            [
                sym("+"),
                sym("t1"),
                [sym("xor"), [sym("rotr32"), va, 2], [sym("rotr32"), va, 13], [sym("rotr32"), va, 22]]
            ]
        ],
        [
            sym("set!"),
            vh,
            [sym("+"), sym("t1"), [sym("or"), [sym("and"), va, vb], [sym("and"), vc, [sym("or"), va, vb]]]]
        ]
    ]

# Emits consecutive unrolled SHA-256 round forms while rotating the 8 state variable names each step.
def xa_air_rt_w1d_sha_rounds_loop(idx, n, is_sched, stvars, acc):
    if (idx >= n):
        return reverse(acc)
    else:
        frm = xa_air_rt_w1d_sha_round_form(idx, is_sched, stvars)
        nst = [
            nth(7, stvars),
            nth(0, stvars),
            nth(1, stvars),
            nth(2, stvars),
            nth(3, stvars),
            nth(4, stvars),
            nth(5, stvars),
            nth(6, stvars)
        ]
        return xa_air_rt_w1d_sha_rounds_loop((idx + 1), n, is_sched, nst, cons(frm, acc))

# Constructs the noguard multi-block rt_w1d_sha256_blocks_scalar(st, blk, nblks) routine with 8x-unrolled
# 64-round compression over a stack-allocated 264-byte message schedule scratch buffer wiped once on exit.
def xa_air_rt_w1d_sha256_block_routine():
    stvars = [sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f"), sym("g"), sym("h")]
    stvars4 = [sym("e"), sym("f"), sym("g"), sym("h"), sym("a"), sym("b"), sym("c"), sym("d")]
    r0_3 = xa_air_rt_w1d_sha_rounds_loop(0, 4, None, stvars, None)
    r4_7 = xa_air_rt_w1d_sha_rounds_loop(0, 4, None, stvars4, None)
    r_sched8 = xa_air_rt_w1d_sha_rounds_loop(0, 8, True, stvars, None)
    return [
        sym("routine"),
        "rt_w1d_sha256_blocks_scalar",
        [[sym("st"), sym("ptr")], [sym("blk"), sym("i64")], [sym("nblks"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [sym("if"), [sym("<="), sym("nblks"), 0], [sym("ret")]],
        [
            sym("let"),
            [
                [sym("wbuf"), sym("ptr"), [sym("alloca"), 256]],
                [sym("stslot"), sym("ptr"), [sym("alloca"), 8]],
                [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("blk")]],
                [sym("nrem"), sym("i64"), sym("nblks")]
            ],
            [sym("store"), sym("i64"), sym("stslot"), 0, [sym("ptr->i64"), sym("st")]],
            [
                sym("while"),
                [sym(">"), sym("nrem"), 0],
                [
                    sym("let*"),
                    [
                        [sym("stp0"), sym("ptr"), [sym("i64->ptr"), [sym("load"), sym("i64"), sym("stslot"), 0]]],
                        [sym("kptr"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_k64"]]]],
                        [sym("wp"), sym("ptr"), sym("wbuf")],
                        [sym("a"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp0"), 0]]],
                        [sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp0"), 4]]],
                        [sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp0"), 8]]],
                        [sym("d"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp0"), 12]]],
                        [sym("e"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp0"), 16]]],
                        [sym("f"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp0"), 20]]],
                        [sym("g"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp0"), 24]]],
                        [sym("h"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp0"), 28]]],
                        [sym("woff"), sym("i64"), 0]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("while"),
                            [sym("<"), sym("woff"), 64],
                            [
                                sym("progn"),
                                [sym("set!"), sym("wp"), [sym("ptr+"), sym("wbuf"), sym("woff")]],
                                cons(
                                    sym("let"),
                                    cons(
                                        [
                                            [sym("q01"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("bp"), 0]]],
                                            [sym("q23"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("bp"), 8]]]
                                        ],
                                        r0_3
                                    )
                                ),
                                [sym("set!"), sym("wp"), [sym("ptr+"), sym("wbuf"), [sym("+"), sym("woff"), 16]]],
                                [sym("set!"), sym("kptr"), [sym("ptr+"), sym("kptr"), 32]],
                                cons(
                                    sym("let"),
                                    cons(
                                        [
                                            [sym("q01"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("bp"), 16]]],
                                            [sym("q23"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("bp"), 24]]]
                                        ],
                                        r4_7
                                    )
                                ),
                                [sym("set!"), sym("bp"), [sym("ptr+"), sym("bp"), 32]],
                                [sym("set!"), sym("kptr"), [sym("ptr+"), sym("kptr"), 32]],
                                [sym("set!"), sym("woff"), [sym("+"), sym("woff"), 32]]
                            ]
                        ],
                        [sym("set!"), sym("woff"), 64],
                        [
                            sym("while"),
                            [sym("<"), sym("woff"), 256],
                            cons(
                                sym("progn"),
                                cons(
                                    [sym("set!"), sym("wp"), [sym("ptr+"), sym("wbuf"), sym("woff")]],
                                    append(
                                        r_sched8,
                                        [
                                            [sym("set!"), sym("kptr"), [sym("ptr+"), sym("kptr"), 64]],
                                            [sym("set!"), sym("woff"), [sym("+"), sym("woff"), 32]]
                                        ]
                                    )
                                )
                            )
                        ],
                        [
                            sym("let"),
                            [[sym("stp"), sym("ptr"), [sym("i64->ptr"), [sym("load"), sym("i64"), sym("stslot"), 0]]]],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("stp"),
                                0,
                                [
                                    sym("trunc"),
                                    sym("i32"),
                                    [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp"), 0]], sym("a")]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("stp"),
                                4,
                                [
                                    sym("trunc"),
                                    sym("i32"),
                                    [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp"), 4]], sym("b")]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("stp"),
                                8,
                                [
                                    sym("trunc"),
                                    sym("i32"),
                                    [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp"), 8]], sym("c")]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("stp"),
                                12,
                                [
                                    sym("trunc"),
                                    sym("i32"),
                                    [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp"), 12]], sym("d")]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("stp"),
                                16,
                                [
                                    sym("trunc"),
                                    sym("i32"),
                                    [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp"), 16]], sym("e")]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("stp"),
                                20,
                                [
                                    sym("trunc"),
                                    sym("i32"),
                                    [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp"), 20]], sym("f")]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("stp"),
                                24,
                                [
                                    sym("trunc"),
                                    sym("i32"),
                                    [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp"), 24]], sym("g")]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("stp"),
                                28,
                                [
                                    sym("trunc"),
                                    sym("i32"),
                                    [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("stp"), 28]], sym("h")]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("nrem"), [sym("-"), sym("nrem"), 1]]
                    ]
                ]
            ],
            [
                sym("let"),
                [[sym("wbase"), sym("i64"), [sym("ptr->i64"), sym("wbuf")]], [sym("wi"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("wi"), 256],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wbase"), sym("wi")]], 0, 0],
                    [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 8]]
                ]
            ],
            [sym("fence")]
        ]
    ]

# Builds a 256-byte 0/1 classification LUT (whitespace or S-exp delimiters) in reverse countdown order.
def xa_air_rt_w1d_lut256_rev(i, vals, acc):
    if (i < 0):
        return acc
    else:
        v = (1 if al_truthy(xa_air_dual_str_mem_p(i, vals)) else 0)
        return xa_air_rt_w1d_lut256_rev((i - 1), vals, cons(v, acc))

# Builds 32-byte splat rows (one per byte value, in the order of the reversed list `rvals`) for the AVX2 byte
# classifiers (rt_w1x_skip_ws_avx / rt_w1x_scan_atom_avx).
def xa_air_rt_w1d_splats32_rev(rvals, acc):
    if (rvals is None):
        return acc
    else:
        return xa_air_rt_w1d_splats32_rev(tail(rvals), xa_air_rt_w1d_rep_rev(head(rvals), 32, acc))

# Builds the little-endian u64 table hmask[k] = 2^32 - 2^k (bits k..31), k = 0..32: ANDing a byte-match bitmask of
# an overlapping final block with hmask[k] drops its first k (already scanned) bytes with no variable shift.
def xa_air_rt_w1d_hmask_rev(k, acc):
    if (k < 0):
        return acc
    else:
        w = (4294967296 - al_wrap((1 << (k & 63))))
        b0 = (w & 255)
        b1 = ((w >> 8) & 255)
        b2 = ((w >> 16) & 255)
        b3 = ((w >> 24) & 255)
        return xa_air_rt_w1d_hmask_rev((k - 1), cons(b0, cons(b1, cons(b2, cons(b3, cons(0, cons(0, cons(0, cons(0, acc)))))))))

# Prepends n copies of byte b onto acc.
def xa_air_rt_w1d_rep_rev(b, n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_air_rt_w1d_rep_rev(b, (n - 1), cons(b, acc))

# Concatenates a list of routine-form lists in order; every shard aggregator uses it to splice its
# per-part `def-` helpers back into one bundle `equal` to the original single quoted list.
def xa_air_rt_w1d_concat(parts):
    return xa_air_rt_w1d_concat_rev(reverse(parts), None)

# Tail-recursive worker for xa-air-rt-w1d-concat: prepends each part, last to first, onto acc.
def xa_air_rt_w1d_concat_rev(rparts, acc):
    if (rparts is None):
        return acc
    else:
        return xa_air_rt_w1d_concat_rev(tail(rparts), xa_append_fast(head(rparts), acc))

# Exports Wave 1 Data static (data ...) forms: canonical empty HAMT map, 256 single-byte strings,
# SHA-256 H0/K tables, scanner LUTs, and data-structure error/formatting strings.
def xa_air_rt_w1d_data():
    empty_map_raw = [
        sym("data"),
        "rt_d_empty_map_raw",
        "raw",
        [168, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0]
    ]
    byte_strs = [sym("data"), "rt_d_byte_strs", "raw", xa_air_rt_w1d_byte_strs_rev(255, None)]
    sha_h0 = [
        sym("data"),
        "rt_d_sha_h0",
        "raw",
        xa_air_rt_w1d_u32s_to_le([1779033703, 3144134277, 1013904242, 2773480762, 1359893119, 2600822924, 528734635, 1541459225])
    ]
    sha_k = [
        sym("data"),
        "rt_d_sha_k",
        "raw",
        xa_air_rt_w1d_u32s_to_le([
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
        ])
    ]
    sha_k64 = [
        sym("data"),
        "rt_d_sha_k64",
        "raw",
        xa_air_rt_w1d_u32s_to_u64_le([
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
        ])
    ]
    lut_ws = [sym("data"), "rt_d_lut_ws", "raw", xa_air_rt_w1d_lut256_rev(255, [9, 10, 13, 32], None)]
    lut_delim = [
        sym("data"),
        "rt_d_lut_delim",
        "raw",
        xa_air_rt_w1d_lut256_rev(255, [9, 10, 13, 32, 34, 39, 40, 41, 44, 59, 96], None)
    ]
    simd_ws = [sym("data"), "rt_d_simd_ws", "raw", xa_air_rt_w1d_splats32_rev(reverse([9, 10, 13, 32]), None)]
    simd_hmask = [sym("data"), "rt_d_simd_hmask", "raw", xa_air_rt_w1d_hmask_rev(32, None)]
    simd_atom_k = [sym("data"), "rt_d_simd_atom_k", "raw", xa_air_rt_w1d_splats32_rev(reverse([211, 59, 96]), None)]
    bit32 = [
        sym("data"),
        "rt_d_bit32",
        "raw",
        xa_air_rt_w1d_u32s_to_le([
            1,
            2,
            4,
            8,
            16,
            32,
            64,
            128,
            256,
            512,
            1024,
            2048,
            4096,
            8192,
            16384,
            32768,
            65536,
            131072,
            262144,
            524288,
            1048576,
            2097152,
            4194304,
            8388608,
            16777216,
            33554432,
            67108864,
            134217728,
            268435456,
            536870912,
            1073741824,
            2147483648
        ])
    ]
    hmac_consts = [
        sym("data"),
        "rt_d_hmac_consts",
        "raw",
        [
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            128,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            3,
            0
        ]
    ]
    crc32c_s8 = [sym("data"), "rt_d_crc32c_s8", "raw", xa_air_rt_w1d_crc32c_s8_bytes()]
    mask8_idx = [sym("data"), "rt_d_mask8_idx", "raw", xa_air_rt_w1d_mask8_bytes()]
    strs = [
        [sym("data"), "rt_d_msg_not_map", "string", "Expected map\n"],
        [sym("data"), "rt_d_msg_not_slice", "string", "Expected slice\n"],
        [sym("data"), "rt_d_msg_depth", "string", "Maximum recursion depth exceeded\n"],
        [
            sym("data"),
            "rt_d_msg_i32_rng",
            "string",
            "i32 element out of range (expected -2147483648..2147483647)\n"
        ],
        [sym("data"), "rt_d_msg_u8_rng", "string", "u8 element out of range (expected 0..255)\n"],
        [sym("data"), "rt_d_msg_f32add_len", "string", "f32-vec-add length mismatch\n"],
        [sym("data"), "rt_d_msg_i32add_len", "string", "i32-vec-add length mismatch\n"],
        [sym("data"), "rt_d_msg_nul", "string", "Path contains interior NUL byte\n"],
        [sym("data"), "rt_d_msg_map_odd", "string", "map expects even number of key/value arguments\n"],
        [sym("data"), "rt_d_fmt_map_pfx", "string", "#<map:"],
        [sym("data"), "rt_d_fmt_pid_pfx", "string", "#<pid:"],
        [sym("data"), "rt_d_fmt_fut", "string", "#<future>"],
        [sym("data"), "rt_d_fmt_f64v_pfx", "string", "#<f64-vec:"],
        [sym("data"), "rt_d_fmt_i64v_pfx", "string", "#<i64-vec:"],
        [sym("data"), "rt_d_fmt_f32v_pfx", "string", "#<f32-vec:"],
        [sym("data"), "rt_d_fmt_i32v_pfx", "string", "#<i32-vec:"],
        [sym("data"), "rt_d_fmt_u8v_pfx", "string", "#<u8-vec:"],
        [sym("data"), "rt_d_fmt_eb_pfx", "string", "#<ext-bytes len="],
        [sym("data"), "rt_d_fmt_mb", "string", "#<mut-bytes>"],
        [sym("data"), "rt_d_msg_eb_nothash", "string", "ext-bytes: not-hashable\n"],
        [sym("data"), "rt_d_ef_strbuf", "string", "strbuf: expected builder, got "],
        [sym("data"), "rt_d_fmt_gt", "string", ">"],
        [sym("data"), "rt_d_fmt_squote", "string", "'"],
        [sym("data"), "rt_d_fmt_dotch", "string", "."],
        [sym("data"), "rt_d_fmt_bar", "string", "|"],
        [sym("data"), "rt_d_fmt_esc_nl", "string", "\\n"],
        [sym("data"), "rt_d_fmt_esc_tab", "string", "\\t"],
        [sym("data"), "rt_d_fmt_esc_cr", "string", "\\r"],
        [sym("data"), "rt_d_w1d_io", "string", "File I/O error\n"]
    ]
    return cons(
        empty_map_raw,
        cons(
            byte_strs,
            cons(
                sha_h0,
                cons(
                    sha_k,
                    cons(
                        sha_k64,
                        cons(
                            lut_ws,
                            cons(
                                lut_delim,
                                cons(
                                    simd_ws,
                                    cons(
                                        simd_hmask,
                                        cons(
                                            simd_atom_k,
                                            cons(
                                                bit32,
                                                cons(
                                                    hmac_consts,
                                                    cons(
                                                        crc32c_s8,
                                                        cons(
                                                            mask8_idx,
                                                            xa_append_fast(
                                                                strs,
                                                                xa_append_fast(
                                                                    xa_air_rt_w1d_html_data(),
                                                                    xa_append_fast(
                                                                        xa_air_rt_w1d_aead_data(),
                                                                        xa_append_fast(
                                                                            xa_air_rt_w1d_blake2b_data(),
                                                                            xa_append_fast(
                                                                                xa_air_rt_w1d_sha1_data(),
                                                                                xa_append_fast(
                                                                                    xa_air_rt_w1d_hmac_data(),
                                                                                    xa_append_fast(xa_air_rt_w1d_modexp_data(), xa_air_rt_w1d_siv_data())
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

# Part 1 of the Group A helper routine bundle assembled by xa-air-rt-w1d-helper-routines:
# `rt_err_not_map` .. `rt_w1d_err_len_type_val` (28 routines), verbatim in template order.
# local
def xa_air_rt_w1d_helper_part_01():
    return [
        [
            sym("routine"),
            "rt_err_not_map",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_not_map"]]
        ],
        [
            sym("routine"),
            "rt_err_not_slice",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_not_slice"]]
        ],
        [
            sym("routine"),
            "rt_err_depth",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_depth"]]
        ],
        [
            sym("routine"),
            "rt_err_i32_rng",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_i32_rng"]]
        ],
        [
            sym("routine"),
            "rt_err_u8_rng",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_u8_rng"]]
        ],
        [
            sym("routine"),
            "rt_err_vsz",
            [[sym("mx"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_restore_heap_regs"],
            [
                sym("if"),
                [sym("=="), sym("mx"), 33554432],
                [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_ef_vsz_33m"]]
            ],
            [
                sym("if"),
                [sym("=="), sym("mx"), 134217724],
                [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_ef_vsz_134m"]]
            ],
            [
                sym("if"),
                [sym("=="), sym("mx"), 268435456],
                [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_ef_vsz_268m"]]
            ],
            [sym("tailcall"), "rt_prim_oob"]
        ],
        [
            sym("routine"),
            "rt_err_not_f64",
            [[sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noreturn")],
            [sym("tailcall"), "rt_err_expects", [sym("data"), "rt_d_ef_f64"], sym("w")]
        ],
        [
            sym("routine"),
            "rt_err_not_i64v",
            [[sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noreturn")],
            [sym("tailcall"), "rt_err_expects", [sym("data"), "rt_d_ef_i64v"], sym("w")]
        ],
        [
            sym("routine"),
            "rt_err_not_f64v",
            [[sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noreturn")],
            [sym("tailcall"), "rt_err_expects", [sym("data"), "rt_d_ef_f64v"], sym("w")]
        ],
        [
            sym("routine"),
            "rt_err_not_f32v",
            [[sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noreturn")],
            [sym("tailcall"), "rt_err_expects", [sym("data"), "rt_d_ef_f32v"], sym("w")]
        ],
        [
            sym("routine"),
            "rt_err_not_i32v",
            [[sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noreturn")],
            [sym("tailcall"), "rt_err_expects", [sym("data"), "rt_d_ef_i32v"], sym("w")]
        ],
        [
            sym("routine"),
            "rt_err_not_u8v",
            [[sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noreturn")],
            [sym("tailcall"), "rt_err_expects", [sym("data"), "rt_d_ef_u8v"], sym("w")]
        ],
        [
            sym("routine"),
            "rt_err_f32add_len",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_f32add_len"]]
        ],
        [
            sym("routine"),
            "rt_err_i32add_len",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_i32add_len"]]
        ],
        [
            sym("routine"),
            "rt_err_nul",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_nul"]]
        ],
        [
            sym("routine"),
            "rt_err_io",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w1d_io"]]
        ],
        [
            sym("routine"),
            "rt_w1d_err_not_map_val",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_not_map"],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_err_not_slice_val",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_not_slice"],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_err_not_str_val",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_not_str"],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_err_not_num_val",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_not_num"],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_err_not_i64v_val",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_not_i64v", sym("w")],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_err_not_f64v_val",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_not_f64v", sym("w")],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_err_not_f32v_val",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_not_f32v", sym("w")],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_err_not_i32v_val",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_not_i32v", sym("w")],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_err_not_u8v_val",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_not_u8v", sym("w")],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_err_i32_rng_val",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_i32_rng"],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_err_u8_rng_val",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_u8_rng"],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_err_len_type_val",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_len_type", sym("v")],
            [sym("ret"), [None]]
        ]
    ]

# Part 2 of the Group A helper routine bundle assembled by xa-air-rt-w1d-helper-routines:
# `rt_w1d_err_expects_val` .. `rt_w1d_val_to_i32` (12 routines), verbatim in template order.
# local
def xa_air_rt_w1d_helper_part_02():
    return [
        [
            sym("routine"),
            "rt_w1d_err_expects_val",
            [[sym("pfx"), sym("val")], [sym("w"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_expects", sym("pfx"), sym("w")],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_err_vsz_val",
            [[sym("mx"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_vsz", sym("mx")],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_sb_charge",
            [[sym("cost"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320]], 0], 2],
                    [
                        sym("let"),
                        [
                            [
                                sym("cur"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("cur"), sym("cost")],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328]], 0, -1],
                                [sym("call-void"), "rt_sandbox_fuel_err"],
                                [sym("ret")]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 328]],
                            0,
                            [sym("-"), sym("cur"), sym("cost")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_in_nursery",
            [[sym("obj"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                    [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
                    [sym("lo"), sym("i64"), [sym("if"), [sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]],
                    [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("and"), [sym("u>="), sym("obj"), sym("lo")], [sym("u<"), sym("obj"), sym("ne")]],
                        1,
                        0
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_vec_writable",
            [[sym("obj"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                    [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
                    [sym("lo"), sym("i64"), [sym("if"), [sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]],
                    [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("u>="), sym("obj"), sym("lo")], [sym("u<"), sym("obj"), sym("ne")]],
                    [sym("ret"), 1]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), sym("ab"), 0], [sym("!="), [sym("tc-load"), sym("arena-depth")], 0]],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
                    [sym("if"), [sym("and"), [sym("!="), sym("sb"), 0], [sym("!="), sym("sb"), 3]], [sym("ret"), 0]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("u>="), sym("obj"), [sym("tc-load"), sym("old-start")]],
                            [sym("u<"), sym("obj"), [sym("tc-load"), sym("old-bump")]]
                        ],
                        [sym("ret"), 1]
                    ],
                    [sym("if"), [sym("!="), [sym("and"), sym("obj"), 4095], 16], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]]],
                        [
                            sym("ret"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), [sym("and"), sym("hdr"), 4], 0],
                                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("obj")], -8], 1],
                                    [
                                        sym("=="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("obj"), [sym("shr"), sym("hdr"), 8]]], 0],
                                        0
                                    ]
                                ],
                                1,
                                0
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_alloc_big2",
            [[sym("sign"), sym("i64")], [sym("lo"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 32]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, 8240],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("sign")],
                [sym("store"), sym("i64"), sym("pp"), 16, 2],
                [sym("store"), sym("i32"), sym("pp"), 24, [sym("trunc"), sym("i32"), sym("lo")]],
                [sym("store"), sym("i32"), sym("pp"), 28, [sym("trunc"), sym("i32"), [sym("shr"), sym("lo"), 32]]],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 6]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_u64_to_val",
            [[sym("u"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("shr"), sym("u"), 60], 0],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("u"), 3]]]
            ],
            [sym("tailcall"), "rt_w1d_alloc_big2", 1, sym("u")]
        ],
        [
            sym("routine"),
            "rt_w1d_i64_to_val",
            [[sym("x"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("sx"), sym("i64"), [sym("shl"), sym("x"), 3]]],
                [
                    sym("if"),
                    [sym("=="), [sym("sar"), sym("sx"), 3], sym("x")],
                    [sym("ret"), [sym("fix-word"), sym("sx")]]
                ]
            ],
            [
                sym("if"),
                [sym(">"), sym("x"), 0],
                [sym("tailcall"), "rt_w1d_alloc_big2", 1, sym("x")],
                [sym("tailcall"), "rt_w1d_alloc_big2", -1, [sym("-"), 0, sym("x")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_i128_to_val",
            [[sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), sym("hi"), [sym("sar"), sym("lo"), 63]],
                [sym("tailcall"), "rt_w1d_i64_to_val", sym("lo")]
            ],
            [
                sym("let"),
                [
                    [sym("sign"), sym("i64"), 1],
                    [sym("mlo"), sym("i64"), sym("lo")],
                    [sym("mhi"), sym("i64"), sym("hi")]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("hi"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("sign"), -1],
                        [
                            sym("let"),
                            [
                                [sym("nlo"), sym("i64"), [sym("xor"), sym("lo"), -1]],
                                [sym("nhi"), sym("i64"), [sym("xor"), sym("hi"), -1]]
                            ],
                            [sym("set!"), sym("mlo"), [sym("+"), sym("nlo"), 1]],
                            [
                                sym("set!"),
                                sym("mhi"),
                                [sym("+"), sym("nhi"), [sym("if"), [sym("u<"), sym("mlo"), sym("nlo")], 1, 0]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("nl"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("mhi"), 0],
                                2,
                                [sym("if"), [sym("=="), [sym("shr"), sym("mhi"), 32], 0], 3, 4]
                            ]
                        ],
                        [sym("totb"), sym("i64"), [sym("and"), [sym("+"), 24, [sym("*"), sym("nl"), 4], 7], -8]],
                        [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                    ],
                    [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 48]],
                    [sym("store"), sym("i64"), sym("pp"), 8, sym("sign")],
                    [sym("store"), sym("i64"), sym("pp"), 16, sym("nl")],
                    [sym("store"), sym("i32"), sym("pp"), 24, [sym("trunc"), sym("i32"), sym("mlo")]],
                    [sym("store"), sym("i32"), sym("pp"), 28, [sym("trunc"), sym("i32"), [sym("shr"), sym("mlo"), 32]]],
                    [
                        sym("if"),
                        [sym(">"), sym("nl"), 2],
                        [sym("store"), sym("i32"), sym("pp"), 32, [sym("trunc"), sym("i32"), sym("mhi")]]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("nl"), 3],
                        [sym("store"), sym("i32"), sym("pp"), 36, [sym("trunc"), sym("i32"), [sym("shr"), sym("mhi"), 32]]]
                    ],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 6]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_val_to_low_u64",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [sym("if"), [sym("=="), sym("tg"), 0], [sym("ret"), [sym("sar"), sym("w"), 3]]],
                [
                    sym("if"),
                    [sym("!="), sym("tg"), 6],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 6]]],
                        [sym("sign"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]],
                        [sym("nl"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16]]
                    ],
                    [sym("if"), [sym("<="), sym("nl"), 0], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [[sym("mag"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("op"), 24]]]],
                        [
                            sym("if"),
                            [sym(">"), sym("nl"), 1],
                            [
                                sym("set!"),
                                sym("mag"),
                                [
                                    sym("or"),
                                    sym("mag"),
                                    [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("op"), 28]], 32]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("if"), [sym("<"), sym("sign"), 0], [sym("-"), 0, sym("mag")], sym("mag")]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_val_to_i64_slow",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("lane"), sym("i64")], [sym("ok"), sym("i64")]],
                [sym("call"), "rt_try_unbox_i64", sym("x")],
                [
                    sym("if"),
                    [sym("=="), sym("ok"), 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [sym("ret"), sym("lane")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_val_to_i64",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                [sym("if"), [sym("=="), [sym("and"), sym("w"), 7], 0], [sym("ret"), [sym("sar"), sym("w"), 3]]],
                [sym("tailcall"), "rt_w1d_val_to_i64_slow", [sym("i64->val"), sym("w")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_val_to_i32",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("w"), 7], 6],
                            [sym("call-void"), "rt_err_i32_rng"],
                            [sym("call-void"), "rt_err_not_num"]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("v"), sym("i64"), [sym("sar"), sym("w"), 3]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("v"), -2147483648], [sym(">"), sym("v"), 2147483647]],
                        [sym("progn"), [sym("call-void"), "rt_err_i32_rng"], [sym("ret"), 0]]
                    ],
                    [sym("ret"), sym("v")]
                ]
            ]
        ]
    ]

# Part 3 of the Group A helper routine bundle assembled by xa-air-rt-w1d-helper-routines:
# `rt_w1d_val_to_u8` .. `rt_w1d_f64_box` (4 routines), verbatim in template order.
# local
def xa_air_rt_w1d_helper_part_03():
    return [
        [
            sym("routine"),
            "rt_w1d_val_to_u8",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("w"), 7], 6],
                            [sym("call-void"), "rt_err_u8_rng"],
                            [sym("call-void"), "rt_err_not_num"]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("v"), sym("i64"), [sym("sar"), sym("w"), 3]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("v"), 0], [sym(">"), sym("v"), 255]],
                        [sym("progn"), [sym("call-void"), "rt_err_u8_rng"], [sym("ret"), 0]]
                    ],
                    [sym("ret"), sym("v")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_big_to_f64",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("x")], 6]],
                    [sym("sign"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]],
                    [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16]],
                    [sym("lbase"), sym("i64"), [sym("+"), sym("obj"), 24]]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("nl"), 0],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("lbase")], [sym("*"), [sym("-"), sym("nl"), 1], 4]]
                            ],
                            0
                        ],
                        [sym("break")],
                        [sym("set!"), sym("nl"), [sym("-"), sym("nl"), 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<="), sym("nl"), 0],
                    [
                        sym("let"),
                        [[sym("zbits"), sym("i64"), [sym("if"), [sym("<"), sym("sign"), 0], -9223372036854775808, 0]]],
                        [sym("ret"), [sym("bits->f64"), sym("zbits")]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("top_idx"), sym("i64"), [sym("-"), sym("nl"), 1]],
                        [
                            sym("l0"),
                            sym("i64"),
                            [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("lbase")], [sym("*"), sym("top_idx"), 4]]
                            ]
                        ],
                        [sym("hi64"), sym("i64"), [sym("shl"), sym("l0"), 32]],
                        [sym("lo32"), sym("i64"), 0],
                        [sym("sticky"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("top_idx"), 1],
                        [
                            sym("set!"),
                            sym("hi64"),
                            [
                                sym("or"),
                                sym("hi64"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("lbase")],
                                        [sym("*"), [sym("-"), sym("top_idx"), 1], 4]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("top_idx"), 2],
                        [
                            sym("set!"),
                            sym("lo32"),
                            [
                                sym("zext"),
                                sym("i64"),
                                [
                                    sym("load"),
                                    sym("i32"),
                                    [sym("i64->ptr"), sym("lbase")],
                                    [sym("*"), [sym("-"), sym("top_idx"), 2], 4]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("si"), sym("i64"), [sym("-"), sym("top_idx"), 2]]],
                        [
                            sym("while"),
                            [sym(">"), sym("si"), 0],
                            [sym("set!"), sym("si"), [sym("-"), sym("si"), 1]],
                            [
                                sym("set!"),
                                sym("sticky"),
                                [
                                    sym("or"),
                                    sym("sticky"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("lbase")], [sym("*"), sym("si"), 4]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("lz"), sym("i64"), [sym("clz"), sym("hi64")]],
                            [
                                sym("norm64"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym(">"), sym("lz"), 0],
                                    [
                                        sym("or"),
                                        [sym("shl"), sym("hi64"), sym("lz")],
                                        [sym("shr"), sym("lo32"), [sym("-"), 32, sym("lz")]]
                                    ],
                                    sym("hi64")
                                ]
                            ],
                            [
                                sym("rem_lo32"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym(">"), sym("lz"), 0],
                                    [sym("and"), [sym("shl"), sym("lo32"), sym("lz")], 4294967295],
                                    sym("lo32")
                                ]
                            ],
                            [sym("exp"), sym("i64"), [sym("-"), [sym("+"), [sym("shl"), sym("top_idx"), 5], 31], sym("lz")]],
                            [sym("mant"), sym("i64"), [sym("shr"), sym("norm64"), 11]],
                            [sym("rem11"), sym("i64"), [sym("and"), sym("norm64"), 2047]],
                            [sym("rnd"), sym("i64"), [sym("shr"), sym("rem11"), 10]],
                            [
                                sym("stk"),
                                sym("i64"),
                                [sym("or"), [sym("and"), sym("rem11"), 1023], [sym("or"), sym("rem_lo32"), sym("sticky")]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("rnd"), 0],
                            [
                                sym("if"),
                                [sym("or"), [sym("!="), sym("stk"), 0], [sym("!="), [sym("and"), sym("mant"), 1], 0]],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("mant"), [sym("+"), sym("mant"), 1]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("shr"), sym("mant"), 53], 0],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("mant"), [sym("shr"), sym("mant"), 1]],
                                            [sym("set!"), sym("exp"), [sym("+"), sym("exp"), 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("bexp"), sym("i64"), [sym("+"), sym("exp"), 1023]],
                                [
                                    sym("fbits"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym(">="), sym("bexp"), 2047],
                                        9218868437227405312,
                                        [sym("or"), [sym("shl"), sym("bexp"), 52], [sym("and"), sym("mant"), 4503599627370495]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("sign"), 0],
                                [sym("set!"), sym("fbits"), [sym("xor"), sym("fbits"), -9223372036854775808]]
                            ],
                            [sym("ret"), [sym("bits->f64"), sym("fbits")]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_val_to_f64",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [sym("if"), [sym("=="), sym("tg"), 0], [sym("ret"), [sym("i64->f64"), [sym("sar"), sym("w"), 3]]]],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("let"),
                        [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("hdr"), 248], 216],
                            [sym("ret"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]]
                        ]
                    ]
                ],
                [sym("if"), [sym("=="), sym("tg"), 6], [sym("tailcall"), "rt_w1d_big_to_f64", sym("x")]],
                [sym("call-void"), "rt_err_not_f64", sym("w")],
                [sym("ret"), [sym("f"), 0.0]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_f64_box",
            [[sym("x"), sym("f64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_f64_box", sym("x")]
        ]
    ]

# Part 4 of the Group A helper routine bundle assembled by xa-air-rt-w1d-helper-routines:
# `rt_w1d_val_to_f32_bits` .. `rt_w1d_u64_to_str` (3 routines), verbatim in template order.
# local
def xa_air_rt_w1d_helper_part_04():
    return [
        [
            sym("routine"),
            "rt_w1d_val_to_f32_bits",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("i32")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 0],
                    [
                        sym("let"),
                        [[sym("v"), sym("i64"), [sym("sar"), sym("w"), 3]]],
                        [sym("if"), [sym("=="), sym("v"), 0], [sym("ret"), [sym("trunc"), sym("i32"), 0]]],
                        [
                            sym("let*"),
                            [
                                [sym("neg"), sym("i64"), [sym("if"), [sym("<"), sym("v"), 0], 1, 0]],
                                [sym("mag"), sym("i64"), [sym("if"), [sym("!="), sym("neg"), 0], [sym("-"), 0, sym("v")], sym("v")]],
                                [sym("lz"), sym("i64"), [sym("clz"), sym("mag")]],
                                [sym("norm64"), sym("i64"), [sym("shl"), sym("mag"), sym("lz")]],
                                [sym("exp"), sym("i64"), [sym("-"), 63, sym("lz")]],
                                [sym("mant"), sym("i64"), [sym("shr"), sym("norm64"), 40]],
                                [sym("rem40"), sym("i64"), [sym("and"), sym("norm64"), 1099511627775]],
                                [sym("rnd"), sym("i64"), [sym("shr"), sym("rem40"), 39]],
                                [sym("stk"), sym("i64"), [sym("and"), sym("rem40"), 549755813887]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("rnd"), 0],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("!="), sym("stk"), 0], [sym("!="), [sym("and"), sym("mant"), 1], 0]],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("mant"), [sym("+"), sym("mant"), 1]],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("shr"), sym("mant"), 24], 0],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("mant"), [sym("shr"), sym("mant"), 1]],
                                                [sym("set!"), sym("exp"), [sym("+"), sym("exp"), 1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("fbits"),
                                        sym("i64"),
                                        [sym("or"), [sym("shl"), [sym("+"), sym("exp"), 127], 23], [sym("and"), sym("mant"), 8388607]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("neg"), 0],
                                    [sym("set!"), sym("fbits"), [sym("or"), sym("fbits"), 2147483648]]
                                ],
                                [sym("ret"), [sym("trunc"), sym("i32"), sym("fbits")]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("let"),
                        [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("hdr"), 248], 216],
                            [
                                sym("ret"),
                                [
                                    sym("f32->bits"),
                                    [sym("f64->f32"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 6],
                    [
                        sym("let*"),
                        [
                            [sym("obj"), sym("i64"), [sym("-"), sym("w"), 6]],
                            [sym("sign"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]],
                            [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16]],
                            [sym("lbase"), sym("i64"), [sym("+"), sym("obj"), 24]]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("nl"), 0],
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("lbase")], [sym("*"), [sym("-"), sym("nl"), 1], 4]]
                                    ],
                                    0
                                ],
                                [sym("break")],
                                [sym("set!"), sym("nl"), [sym("-"), sym("nl"), 1]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<="), sym("nl"), 0],
                            [sym("ret"), [sym("trunc"), sym("i32"), [sym("if"), [sym("<"), sym("sign"), 0], -2147483648, 0]]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("top_idx"), sym("i64"), [sym("-"), sym("nl"), 1]],
                                [
                                    sym("l0"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i32"), [sym("i64->ptr"), sym("lbase")], [sym("*"), sym("top_idx"), 4]]
                                    ]
                                ],
                                [sym("hi64"), sym("i64"), [sym("shl"), sym("l0"), 32]],
                                [sym("lo32"), sym("i64"), 0],
                                [sym("sticky"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("top_idx"), 1],
                                [
                                    sym("set!"),
                                    sym("hi64"),
                                    [
                                        sym("or"),
                                        sym("hi64"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [
                                                sym("load"),
                                                sym("i32"),
                                                [sym("i64->ptr"), sym("lbase")],
                                                [sym("*"), [sym("-"), sym("top_idx"), 1], 4]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("top_idx"), 2],
                                [
                                    sym("set!"),
                                    sym("lo32"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [sym("i64->ptr"), sym("lbase")],
                                            [sym("*"), [sym("-"), sym("top_idx"), 2], 4]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("si"), sym("i64"), [sym("-"), sym("top_idx"), 2]]],
                                [
                                    sym("while"),
                                    [sym(">"), sym("si"), 0],
                                    [sym("set!"), sym("si"), [sym("-"), sym("si"), 1]],
                                    [
                                        sym("set!"),
                                        sym("sticky"),
                                        [
                                            sym("or"),
                                            sym("sticky"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("lbase")], [sym("*"), sym("si"), 4]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("lz"), sym("i64"), [sym("clz"), sym("hi64")]],
                                    [
                                        sym("norm64"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym(">"), sym("lz"), 0],
                                            [
                                                sym("or"),
                                                [sym("shl"), sym("hi64"), sym("lz")],
                                                [sym("shr"), sym("lo32"), [sym("-"), 32, sym("lz")]]
                                            ],
                                            sym("hi64")
                                        ]
                                    ],
                                    [
                                        sym("rem_lo32"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym(">"), sym("lz"), 0],
                                            [sym("and"), [sym("shl"), sym("lo32"), sym("lz")], 4294967295],
                                            sym("lo32")
                                        ]
                                    ],
                                    [sym("exp"), sym("i64"), [sym("-"), [sym("+"), [sym("shl"), sym("top_idx"), 5], 31], sym("lz")]],
                                    [sym("mant"), sym("i64"), [sym("shr"), sym("norm64"), 40]],
                                    [sym("rem40"), sym("i64"), [sym("and"), sym("norm64"), 1099511627775]],
                                    [sym("rnd"), sym("i64"), [sym("shr"), sym("rem40"), 39]],
                                    [
                                        sym("stk"),
                                        sym("i64"),
                                        [sym("or"), [sym("and"), sym("rem40"), 549755813887], [sym("or"), sym("rem_lo32"), sym("sticky")]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("rnd"), 0],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("!="), sym("stk"), 0], [sym("!="), [sym("and"), sym("mant"), 1], 0]],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("mant"), [sym("+"), sym("mant"), 1]],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("shr"), sym("mant"), 24], 0],
                                                [
                                                    sym("progn"),
                                                    [sym("set!"), sym("mant"), [sym("shr"), sym("mant"), 1]],
                                                    [sym("set!"), sym("exp"), [sym("+"), sym("exp"), 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("bexp"), sym("i64"), [sym("+"), sym("exp"), 127]],
                                        [
                                            sym("fbits"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym(">="), sym("bexp"), 255],
                                                2139095040,
                                                [sym("or"), [sym("shl"), sym("bexp"), 23], [sym("and"), sym("mant"), 8388607]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("sign"), 0],
                                        [sym("set!"), sym("fbits"), [sym("or"), sym("fbits"), 2147483648]]
                                    ],
                                    [sym("ret"), [sym("trunc"), sym("i32"), sym("fbits")]]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_err_not_num"],
                [sym("ret"), [sym("trunc"), sym("i32"), 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_idx_bounds",
            [[sym("idx"), sym("val")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wi"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3]]],
                    [sym("if"), [sym("<"), sym("i"), 0], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("i"), 0], [sym(">="), sym("i"), sym("n")]],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                    ],
                    [sym("ret"), sym("i")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_u64_to_str",
            [[sym("u"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("tmp"), sym("i64"), sym("u")], [sym("nd"), sym("i64"), 1]],
                [
                    sym("while"),
                    [sym("u>="), sym("tmp"), 10],
                    [sym("set!"), sym("nd"), [sym("+"), sym("nd"), 1]],
                    [sym("set!"), sym("tmp"), [sym("udiv"), sym("tmp"), 10]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("nd")]],
                        [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]],
                        [sym("rem"), sym("i64"), sym("u")],
                        [sym("idx"), sym("i64"), [sym("-"), sym("nd"), 1]]
                    ],
                    [
                        sym("while"),
                        [sym("u>="), sym("rem"), 10],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                            sym("idx"),
                            [sym("trunc"), sym("i8"), [sym("+"), [sym("urem"), sym("rem"), 10], 48]]
                        ],
                        [sym("set!"), sym("rem"), [sym("udiv"), sym("rem"), 10]],
                        [sym("set!"), sym("idx"), [sym("-"), sym("idx"), 1]]
                    ],
                    [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                        sym("idx"),
                        [sym("trunc"), sym("i8"), [sym("+"), sym("rem"), 48]]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Part 5 of the Group A helper routine bundle: native wrapping 64-bit u64 ALU runtime fallbacks (unary + arithmetic).
# local
def xa_air_rt_w1d_helper_part_05():
    return [
        [
            sym("routine"),
            "rt_b_u64",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1d_u64_to_val", [sym("call"), "rt_w1d_val_to_low_u64", sym("x")]]
        ],
        [
            sym("routine"),
            "rt_b_u64_to_i64",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1d_i64_to_val", [sym("call"), "rt_w1d_val_to_low_u64", sym("x")]]
        ],
        [
            sym("routine"),
            "rt_b_u64_not",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_u64_to_val",
                [sym("xor"), [sym("call"), "rt_w1d_val_to_low_u64", sym("x")], -1]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_bswap",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_u64_to_val",
                [sym("bswap64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("x")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_add",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("tailcall"), "rt_w1d_u64_to_val", [sym("+"), sym("ua"), sym("ub")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_sub",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("tailcall"), "rt_w1d_u64_to_val", [sym("-"), sym("ua"), sym("ub")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_mul",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("tailcall"), "rt_w1d_u64_to_val", [sym("*"), sym("ua"), sym("ub")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_mulhi",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("tailcall"), "rt_w1d_u64_to_val", [sym("umulh"), sym("ua"), sym("ub")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_div",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("ub"), 0],
                    [sym("progn"), [sym("call-void"), "rt_div_zero"], [sym("ret"), [None]]]
                ],
                [sym("tailcall"), "rt_w1d_u64_to_val", [sym("udiv"), sym("ua"), sym("ub")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_rem",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("ub"), 0],
                    [sym("progn"), [sym("call-void"), "rt_div_zero"], [sym("ret"), [None]]]
                ],
                [sym("tailcall"), "rt_w1d_u64_to_val", [sym("urem"), sym("ua"), sym("ub")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_add_carry",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("u<"), [sym("+"), sym("ua"), sym("ub")], sym("ua")],
                        [sym("fix-word"), 8],
                        [sym("fix-word"), 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_sub_borrow",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [
                    sym("ret"),
                    [sym("if"), [sym("u<"), sym("ua"), sym("ub")], [sym("fix-word"), 8], [sym("fix-word"), 0]]
                ]
            ]
        ]
    ]

# Part 6 of the Group A helper routine bundle: native wrapping 64-bit u64 bitwise, shift, rotate and compare fallbacks.
# local
def xa_air_rt_w1d_helper_part_06():
    return [
        [
            sym("routine"),
            "rt_b_u64_and",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("tailcall"), "rt_w1d_u64_to_val", [sym("and"), sym("ua"), sym("ub")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_or",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("tailcall"), "rt_w1d_u64_to_val", [sym("or"), sym("ua"), sym("ub")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_xor",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("tailcall"), "rt_w1d_u64_to_val", [sym("xor"), sym("ua"), sym("ub")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_shl",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("tailcall"), "rt_w1d_u64_to_val", [sym("shl"), sym("ua"), sym("ub")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_shr",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("tailcall"), "rt_w1d_u64_to_val", [sym("shr"), sym("ua"), sym("ub")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_sar",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("tailcall"), "rt_w1d_u64_to_val", [sym("sar"), sym("ua"), sym("ub")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_rotl",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("k"), sym("i64"), [sym("and"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")], 63]]
                ],
                [
                    sym("tailcall"),
                    "rt_w1d_u64_to_val",
                    [sym("or"), [sym("shl"), sym("ua"), sym("k")], [sym("shr"), sym("ua"), [sym("-"), 0, sym("k")]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_rotr",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("k"), sym("i64"), [sym("and"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")], 63]]
                ],
                [
                    sym("tailcall"),
                    "rt_w1d_u64_to_val",
                    [sym("or"), [sym("shr"), sym("ua"), sym("k")], [sym("shl"), sym("ua"), [sym("-"), 0, sym("k")]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_eq",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("ret"), [sym("if"), [sym("=="), sym("ua"), sym("ub")], [sym("true")], [None]]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_lt",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("ret"), [sym("if"), [sym("u<"), sym("ua"), sym("ub")], [sym("true")], [None]]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_le",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("ret"), [sym("if"), [sym("u<="), sym("ua"), sym("ub")], [sym("true")], [None]]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_gt",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("ret"), [sym("if"), [sym("u>"), sym("ua"), sym("ub")], [sym("true")], [None]]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_u64_ge",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ua"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("a")]],
                    [sym("ub"), sym("i64"), [sym("call"), "rt_w1d_val_to_low_u64", sym("b")]]
                ],
                [sym("ret"), [sym("if"), [sym("u>="), sym("ua"), sym("ub")], [sym("true")], [None]]]
            ]
        ]
    ]

# Returns Wave 1 Data error traps, sandbox-tick/nursery checks, bounds validation,
# and numeric/BigInt/f64/f32 value conversion helper routines.
def xa_air_rt_w1d_helper_routines():
    return xa_air_rt_w1d_concat([
        xa_air_rt_w1d_helper_part_01(),
        xa_air_rt_w1d_helper_part_02(),
        xa_air_rt_w1d_helper_part_03(),
        xa_air_rt_w1d_helper_part_04(),
        xa_air_rt_w1d_helper_part_05(),
        xa_air_rt_w1d_helper_part_06()
    ])

# Builds an x86-64 elementwise kernel d[i] = x[i] OP y[i] (or x[i] OP s, s broadcast from the expression `bcast` over
# the f64 param sc) over n lanes: four W-byte vector steps per iteration, single vector steps, then scalar lanes via
# `tail`. W = 32 (AVX/AVX2, ending in vzeroupper) or 16 (SSE2); when `ret-res` is true, carries and returns `res` for
# frameless tail-call dispatch. The 16-byte body is also the AArch64 arm (NEON).
def xa_air_rt_w1d_x64_ew_routine(rname, vop, vt, w, sh_grp, sh_vec, msk, esz, bcast, tail_2, ret_res):
    step = (
        [
            sym("vstore"),
            vt,
            sym("d"),
            sym("off"),
            [vop, [sym("vload"), vt, sym("x"), sym("off")], sym("vs")]
        ]
        if al_truthy(bcast)
        else [
            sym("vstore"),
            vt,
            sym("d"),
            sym("off"),
            [vop, [sym("vload"), vt, sym("x"), sym("off")], [sym("vload"), vt, sym("y"), sym("off")]]
        ]
    )
    s0 = xa_air_rt_w1d_x64_subst_off(step, 0)
    s1 = xa_air_rt_w1d_x64_subst_off(step, w)
    s2 = xa_air_rt_w1d_x64_subst_off(step, (2 * w))
    s3 = xa_air_rt_w1d_x64_subst_off(step, (3 * w))
    adv4 = (
        [
            [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), sym("grp")]],
            [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), sym("grp")]]
        ]
        if al_truthy(bcast)
        else [
            [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), sym("grp")]],
            [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), sym("grp")]],
            [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), sym("grp")]]
        ]
    )
    adv1 = (
        [
            [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), sym("vw")]],
            [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), sym("vw")]]
        ]
        if al_truthy(bcast)
        else [
            [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), sym("vw")]],
            [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), sym("vw")]],
            [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), sym("vw")]]
        ]
    )
    adve = (
        [
            [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), esz]],
            [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), esz]]
        ]
        if al_truthy(bcast)
        else [
            [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), esz]],
            [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), esz]],
            [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), esz]]
        ]
    )
    grp_loop = append(
        [sym("while"), [sym(">"), sym("k"), 0], s0, s1, s2, s3],
        append(
            xa_air_rt_w1d_x64_subst_sym_list(adv4, sym("grp"), (4 * w)),
            [[sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]]
        )
    )
    vec_loop = append(
        [sym("while"), [sym(">"), sym("k"), 0], s0],
        append(
            xa_air_rt_w1d_x64_subst_sym_list(adv1, sym("vw"), w),
            [[sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]]
        )
    )
    tail_loop = append(
        [sym("while"), [sym(">"), sym("k"), 0], tail_2],
        append(adve, [[sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]])
    )
    vs_bind = ([[sym("vs"), vt, [sym("vbcast"), vt, bcast]]] if al_truthy(bcast) else None)
    ret_form = ([sym("ret"), sym("res")] if al_truthy(ret_res) else [sym("ret")])
    rets = ([sym("val")] if al_truthy(ret_res) else None)
    body = append(
        [
            [sym("set!"), sym("k"), [sym("shr"), sym("n"), sh_grp]],
            grp_loop,
            [sym("set!"), sym("k"), [sym("and"), [sym("shr"), sym("n"), sh_vec], 3]],
            vec_loop
        ],
        append(
            ([[sym("vzeroupper")]] if al_num_eq(w, 32) else None),
            [[sym("set!"), sym("k"), [sym("and"), sym("n"), msk]], tail_loop, ret_form]
        )
    )
    base_params = (
        [[sym("dp"), sym("i64")], [sym("xp"), sym("i64")], [sym("n"), sym("i64")], [sym("sc"), sym("f64")]]
        if al_truthy(bcast)
        else [[sym("dp"), sym("i64")], [sym("xp"), sym("i64")], [sym("yp"), sym("i64")], [sym("n"), sym("i64")]]
    )
    params = (append(base_params, [[sym("res"), sym("val")]]) if al_truthy(ret_res) else base_params)
    binds = append(
        [
            [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
            [sym("x"), sym("ptr"), [sym("i64->ptr"), sym("xp")]]
        ],
        append(
            (None if al_truthy(bcast) else [[sym("y"), sym("ptr"), [sym("i64->ptr"), sym("yp")]]]),
            append([[sym("k"), sym("i64"), 0]], vs_bind)
        )
    )
    return [
        sym("routine"),
        rname,
        params,
        sym("->"),
        rets,
        [sym("attrs"), sym("noguard")],
        cons(
            sym("impl"),
            cons(
                [sym("x86-64"), cons(sym("let"), cons(binds, body))],
                (
                    [[sym("aarch64"), cons(sym("let"), cons(binds, body))], [sym("portable"), ret_form]]
                    if al_num_eq(w, 16)
                    else [[sym("portable"), ret_form]]
                )
            )
        )
    ]

# Replaces the OFF placeholder of a vector step template with a byte offset.
def xa_air_rt_w1d_x64_subst_off(step, off):
    return xa_air_rt_w1d_x64_subst_sym(step, sym("off"), off)

# Replaces symbol `from` with `to` throughout a nested statement template (explicit-stack tree walk).
def xa_air_rt_w1d_x64_subst_sym(form, from_, to):
    return head(xa_air_rt_w1d_x64_subst_sym_list([form], from_, to))

# Replaces symbol `from` with `to` in every form of a list of templates, rebuilding nested lists iteratively.
def xa_air_rt_w1d_x64_subst_sym_list(forms, from_, to):
    return xa_air_rt_w1d_x64_subst_walk([cons(forms, None)], from_, to)

# Explicit-stack tree rebuild for `xa-air-rt-w1d-x64-subst-sym-list`: each frame is (pending . done-reversed).
def xa_air_rt_w1d_x64_subst_walk(stk, from_, to):
    fr = head(stk)
    pending = head(fr)
    done = tail(fr)
    if (pending is None):
        built = reverse(done)
        if (tail(stk) is None):
            return built
        else:
            up = head(tail(stk))
            return xa_air_rt_w1d_x64_subst_walk(cons(cons(head(up), cons(built, tail(up))), tail(tail(stk))), from_, to)
    elif pairp(head(pending)):
        return xa_air_rt_w1d_x64_subst_walk(cons(cons(head(pending), None), cons(cons(tail(pending), done), tail(stk))), from_, to)
    else:
        x = head(pending)
        return xa_air_rt_w1d_x64_subst_walk(cons(cons(tail(pending), cons((to if al_eq(x, from_) else x), done)), tail(stk)), from_, to)

# Returns the generated x86-64 elementwise kernels (AVX2 and SSE2 variants) behind the f64/f32/i32 vector add/mul/
# scale lane routines.
def xa_air_rt_w1d_x64_ew_routines():
    return [
        xa_air_rt_w1d_x64_ew_routine("rt_w1x_f64_add_avx", sym("vadd"), [sym("vec"), sym("f64"), 4], 32, 4, 2, 3, 8, None, [
            sym("store"),
            sym("f64"),
            sym("d"),
            0,
            [sym("fadd"), [sym("load"), sym("f64"), sym("x"), 0], [sym("load"), sym("f64"), sym("y"), 0]]
        ], True),
        xa_air_rt_w1d_x64_ew_routine("rt_w1x_f64_add_sse", sym("vadd"), [sym("vec"), sym("f64"), 2], 16, 3, 1, 1, 8, None, [
            sym("store"),
            sym("f64"),
            sym("d"),
            0,
            [sym("fadd"), [sym("load"), sym("f64"), sym("x"), 0], [sym("load"), sym("f64"), sym("y"), 0]]
        ], True),
        xa_air_rt_w1d_x64_ew_routine("rt_w1x_f64_mul_avx", sym("vmul"), [sym("vec"), sym("f64"), 4], 32, 4, 2, 3, 8, None, [
            sym("store"),
            sym("f64"),
            sym("d"),
            0,
            [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 0], [sym("load"), sym("f64"), sym("y"), 0]]
        ], True),
        xa_air_rt_w1d_x64_ew_routine("rt_w1x_f64_mul_sse", sym("vmul"), [sym("vec"), sym("f64"), 2], 16, 3, 1, 1, 8, None, [
            sym("store"),
            sym("f64"),
            sym("d"),
            0,
            [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 0], [sym("load"), sym("f64"), sym("y"), 0]]
        ], True),
        xa_air_rt_w1d_x64_ew_routine("rt_w1x_f64_scale_avx", sym("vmul"), [sym("vec"), sym("f64"), 4], 32, 4, 2, 3, 8, sym("sc"), [
            sym("store"),
            sym("f64"),
            sym("d"),
            0,
            [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 0], sym("sc")]
        ], None),
        xa_air_rt_w1d_x64_ew_routine("rt_w1x_f64_scale_sse", sym("vmul"), [sym("vec"), sym("f64"), 2], 16, 3, 1, 1, 8, sym("sc"), [
            sym("store"),
            sym("f64"),
            sym("d"),
            0,
            [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 0], sym("sc")]
        ], None),
        xa_air_rt_w1d_x64_ew_routine("rt_w1x_f32_add_avx", sym("vadd"), [sym("vec"), sym("f32"), 8], 32, 5, 3, 7, 4, None, [
            sym("store"),
            sym("f32"),
            sym("d"),
            0,
            [sym("f32-add"), [sym("load"), sym("f32"), sym("x"), 0], [sym("load"), sym("f32"), sym("y"), 0]]
        ], True),
        xa_air_rt_w1d_x64_ew_routine("rt_w1x_f32_add_sse", sym("vadd"), [sym("vec"), sym("f32"), 4], 16, 4, 2, 3, 4, None, [
            sym("store"),
            sym("f32"),
            sym("d"),
            0,
            [sym("f32-add"), [sym("load"), sym("f32"), sym("x"), 0], [sym("load"), sym("f32"), sym("y"), 0]]
        ], True),
        xa_air_rt_w1d_x64_ew_routine("rt_w1x_f32_scale_avx", sym("vmul"), [sym("vec"), sym("f32"), 8], 32, 5, 3, 7, 4, [sym("f64->f32"), sym("sc")], [
            sym("store"),
            sym("f32"),
            sym("d"),
            0,
            [sym("f32-mul"), [sym("load"), sym("f32"), sym("x"), 0], [sym("f64->f32"), sym("sc")]]
        ], True),
        xa_air_rt_w1d_x64_ew_routine("rt_w1x_f32_scale_sse", sym("vmul"), [sym("vec"), sym("f32"), 4], 16, 4, 2, 3, 4, [sym("f64->f32"), sym("sc")], [
            sym("store"),
            sym("f32"),
            sym("d"),
            0,
            [sym("f32-mul"), [sym("load"), sym("f32"), sym("x"), 0], [sym("f64->f32"), sym("sc")]]
        ], True),
        xa_air_rt_w1d_x64_ew_routine("rt_w1x_i32_add_avx", sym("vadd"), [sym("vec"), sym("i32"), 8], 32, 5, 3, 7, 4, None, [
            sym("store"),
            sym("i32"),
            sym("d"),
            0,
            [
                sym("trunc"),
                sym("i32"),
                [
                    sym("+"),
                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("x"), 0]],
                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("y"), 0]]
                ]
            ]
        ], True),
        xa_air_rt_w1d_x64_ew_routine("rt_w1x_i32_add_sse", sym("vadd"), [sym("vec"), sym("i32"), 4], 16, 4, 2, 3, 4, None, [
            sym("store"),
            sym("i32"),
            sym("d"),
            0,
            [
                sym("trunc"),
                sym("i32"),
                [
                    sym("+"),
                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("x"), 0]],
                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("y"), 0]]
                ]
            ]
        ], True)
    ]

# Names of the 16-byte SSE2 kernels whose x86-64 body is also their AArch64 (NEON) arm, unchanged.
def xa_air_rt_w1d_a64_shared():
    return ["rt_w1x_f64_sum_sse", "rt_w1x_f64_dot_sse", "rt_w1x_f64_axpy_sse"]

# Gives each routine form named in `names` an aarch64 `impl` arm equal to its x86-64 arm; others pass through. Raises
# unless every name matched exactly one routine, so a rename cannot leave a kernel on its portable stub.
def xa_air_rt_w1d_share_x64_arms(names, forms, acc):
    if (forms is None):
        if al_truthy(xa_air_rt_w1d_all_once_p(names, acc)):
            return reverse(acc)
        else:
            raise RuntimeError("xa-air-rt-w1d: a shared x86-64 kernel name matches no routine or several")
    else:
        f = head(forms)
        return xa_air_rt_w1d_share_x64_arms(names, tail(forms), cons(
            (xa_air_rt_w1d_add_a64_arm(f) if al_truthy(xa_air_dual_str_mem_p(nth(1, f), names)) else f),
            acc
        ))

# Number of routine forms in `forms` named `name`.
def xa_air_rt_w1d_name_count(forms, name, n):
    if (forms is None):
        return n
    else:
        return xa_air_rt_w1d_name_count(tail(forms), name, (al_wrap((n + 1)) if al_equal(nth(1, head(forms)), name) else n))

# Whether every name in `names` names exactly one routine form in `forms`.
def xa_air_rt_w1d_all_once_p(names, forms):
    if (names is None):
        return True
    elif (not al_num_eq(xa_air_rt_w1d_name_count(forms, head(names), 0), 1)):
        return None
    else:
        return xa_air_rt_w1d_all_once_p(tail(names), forms)

# Whether an `impl` arm list already has an arm for target symbol `tgt`.
def xa_air_rt_w1d_has_arm_p(arms, tgt):
    if (arms is None):
        return None
    elif (pairp(head(arms)) and al_eq(head(head(arms)), tgt)):
        return True
    else:
        return xa_air_rt_w1d_has_arm_p(tail(arms), tgt)

# Inserts `(aarch64 . S)` right after the `(x86-64 . S)` arm of a `(routine name params -> rets (attrs ...) (impl ...))`
# form, raising if the form does not have that shape or already has an aarch64 arm.
def xa_air_rt_w1d_add_a64_arm(f):
    impl = nth(6, f)
    x86 = (nth(1, impl) if (pairp(impl) and al_eq(head(impl), sym("impl"))) else None)
    if (not (pairp(x86) and
        al_eq(head(x86), sym("x86-64")) and
        al_num_eq(xa_list_len(f), 7) and
        (not al_truthy(xa_air_rt_w1d_has_arm_p(tail(impl), sym("aarch64")))))):
        raise RuntimeError(("xa-air-rt-w1d: cannot share the x86-64 arm of " + str(nth(1, f))))
    else:
        return [
            nth(0, f),
            nth(1, f),
            nth(2, f),
            nth(3, f),
            nth(4, f),
            nth(5, f),
            cons(sym("impl"), cons(x86, cons(cons(sym("aarch64"), tail(x86)), tail(tail(impl)))))
        ]

# Part 1 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
# `rt_w1x_f64_sum_avx`, verbatim in template order.
# local
def xa_air_rt_w1d_simd_part_01():
    return [
        [
            sym("routine"),
            "rt_w1x_f64_sum_avx",
            [[sym("p"), sym("ptr")], [sym("m"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("y0"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y1"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y2"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y3"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("cur"), sym("ptr"), sym("p")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16]],
                            [sym("lim32"), sym("i64"), [sym("and"), sym("m"), -32]],
                            [sym("res"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim32")],
                            [
                                sym("set!"),
                                sym("y0"),
                                [sym("vadd"), sym("y0"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 0]]
                            ],
                            [
                                sym("set!"),
                                sym("y1"),
                                [sym("vadd"), sym("y1"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 32]]
                            ],
                            [
                                sym("set!"),
                                sym("y2"),
                                [sym("vadd"), sym("y2"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 64]]
                            ],
                            [
                                sym("set!"),
                                sym("y3"),
                                [sym("vadd"), sym("y3"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 96]]
                            ],
                            [
                                sym("set!"),
                                sym("y0"),
                                [sym("vadd"), sym("y0"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 128]]
                            ],
                            [
                                sym("set!"),
                                sym("y1"),
                                [sym("vadd"), sym("y1"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 160]]
                            ],
                            [
                                sym("set!"),
                                sym("y2"),
                                [sym("vadd"), sym("y2"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 192]]
                            ],
                            [
                                sym("set!"),
                                sym("y3"),
                                [sym("vadd"), sym("y3"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 224]]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 256]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 32]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [
                                sym("progn"),
                                [
                                    sym("set!"),
                                    sym("y0"),
                                    [sym("vadd"), sym("y0"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 0]]
                                ],
                                [
                                    sym("set!"),
                                    sym("y1"),
                                    [sym("vadd"), sym("y1"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 32]]
                                ],
                                [
                                    sym("set!"),
                                    sym("y2"),
                                    [sym("vadd"), sym("y2"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 64]]
                                ],
                                [
                                    sym("set!"),
                                    sym("y3"),
                                    [sym("vadd"), sym("y3"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 96]]
                                ],
                                [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 128]],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                            ]
                        ],
                        [sym("set!"), sym("y0"), [sym("vadd"), sym("y0"), sym("y1")]],
                        [sym("set!"), sym("y2"), [sym("vadd"), sym("y2"), sym("y3")]],
                        [sym("set!"), sym("y0"), [sym("vadd"), sym("y0"), sym("y2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                            [
                                sym("set!"),
                                sym("y0"),
                                [sym("vadd"), sym("y0"), [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 0]]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("hi"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("y0"), 1]],
                                [sym("lo"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("y0"), 0]]
                            ],
                            [sym("vzeroupper")],
                            [
                                sym("let"),
                                [[sym("x"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("lo"), sym("hi")]]],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                                    [
                                        sym("progn"),
                                        [
                                            sym("set!"),
                                            sym("x"),
                                            [sym("vadd"), sym("x"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 0]]
                                        ],
                                        [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 16]],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("res"),
                                    [sym("fadd"), [sym("vget"), sym("f64"), sym("x"), 0], [sym("vget"), sym("f64"), sym("x"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("k"), sym("m")],
                                    [sym("set!"), sym("res"), [sym("fadd"), sym("res"), [sym("load"), sym("f64"), sym("cur"), 0]]]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let"),
                        [
                            [sym("a0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("cur"), sym("ptr"), sym("p")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16]],
                            [sym("res"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [
                                sym("set!"),
                                sym("a0"),
                                [sym("vadd"), sym("a0"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 0]]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [sym("vadd"), sym("b0"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 16]]
                            ],
                            [
                                sym("set!"),
                                sym("a1"),
                                [sym("vadd"), sym("a1"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 32]]
                            ],
                            [
                                sym("set!"),
                                sym("b1"),
                                [sym("vadd"), sym("b1"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 48]]
                            ],
                            [
                                sym("set!"),
                                sym("a2"),
                                [sym("vadd"), sym("a2"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 64]]
                            ],
                            [
                                sym("set!"),
                                sym("b2"),
                                [sym("vadd"), sym("b2"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 80]]
                            ],
                            [
                                sym("set!"),
                                sym("a3"),
                                [sym("vadd"), sym("a3"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 96]]
                            ],
                            [
                                sym("set!"),
                                sym("b3"),
                                [sym("vadd"), sym("b3"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 112]]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 128]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                        ],
                        [sym("set!"), sym("a0"), [sym("vadd"), sym("a0"), sym("a1")]],
                        [sym("set!"), sym("b0"), [sym("vadd"), sym("b0"), sym("b1")]],
                        [sym("set!"), sym("a2"), [sym("vadd"), sym("a2"), sym("a3")]],
                        [sym("set!"), sym("b2"), [sym("vadd"), sym("b2"), sym("b3")]],
                        [sym("set!"), sym("a0"), [sym("vadd"), sym("a0"), sym("a2")]],
                        [sym("set!"), sym("b0"), [sym("vadd"), sym("b0"), sym("b2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                            [
                                sym("set!"),
                                sym("a0"),
                                [sym("vadd"), sym("a0"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 0]]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [sym("vadd"), sym("b0"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 16]]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                        ],
                        [
                            sym("let"),
                            [[sym("x"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("a0"), sym("b0")]]],
                            [
                                sym("if"),
                                [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                                [
                                    sym("progn"),
                                    [
                                        sym("set!"),
                                        sym("x"),
                                        [sym("vadd"), sym("x"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 0]]
                                    ],
                                    [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 16]],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("res"),
                                [sym("fadd"), [sym("vget"), sym("f64"), sym("x"), 0], [sym("vget"), sym("f64"), sym("x"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("k"), sym("m")],
                                [sym("set!"), sym("res"), [sym("fadd"), sym("res"), [sym("load"), sym("f64"), sym("cur"), 0]]]
                            ]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("f"), 0.0]]]
            ]
        ]
    ]

# Part 2 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
# `rt_w1x_f64_sum_sse`, verbatim in template order.
# local
def xa_air_rt_w1d_simd_part_02():
    return [
        [
            sym("routine"),
            "rt_w1x_f64_sum_sse",
            [[sym("p"), sym("ptr")], [sym("m"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("x0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("x1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("x2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("x3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("cur"), sym("ptr"), sym("p")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim8"), sym("i64"), [sym("and"), sym("m"), -8]],
                            [sym("res"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim8")],
                            [
                                sym("set!"),
                                sym("x0"),
                                [sym("vadd"), sym("x0"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 0]]
                            ],
                            [
                                sym("set!"),
                                sym("x1"),
                                [sym("vadd"), sym("x1"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 16]]
                            ],
                            [
                                sym("set!"),
                                sym("x2"),
                                [sym("vadd"), sym("x2"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 32]]
                            ],
                            [
                                sym("set!"),
                                sym("x3"),
                                [sym("vadd"), sym("x3"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 48]]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 64]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                        ],
                        [sym("set!"), sym("x0"), [sym("vadd"), sym("x0"), sym("x1")]],
                        [sym("set!"), sym("x2"), [sym("vadd"), sym("x2"), sym("x3")]],
                        [sym("set!"), sym("x0"), [sym("vadd"), sym("x0"), sym("x2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                            [
                                sym("set!"),
                                sym("x0"),
                                [sym("vadd"), sym("x0"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cur"), 0]]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 16]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                        ],
                        [
                            sym("set!"),
                            sym("res"),
                            [sym("fadd"), [sym("vget"), sym("f64"), sym("x0"), 0], [sym("vget"), sym("f64"), sym("x0"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("k"), sym("m")],
                            [sym("set!"), sym("res"), [sym("fadd"), sym("res"), [sym("load"), sym("f64"), sym("cur"), 0]]]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("f"), 0.0]]]
            ]
        ]
    ]

# Part 3 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
# `rt_w1x_f64_dot_avx`, verbatim in template order.
# local
def xa_air_rt_w1d_simd_part_03():
    return [
        [
            sym("routine"),
            "rt_w1x_f64_dot_avx",
            [[sym("pa"), sym("ptr")], [sym("pb"), sym("ptr")], [sym("m"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("y0"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y1"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y2"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y3"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16]],
                            [sym("lim32"), sym("i64"), [sym("and"), sym("m"), -32]],
                            [sym("res"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim32")],
                            [
                                sym("set!"),
                                sym("y0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 0],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 0],
                                    sym("y0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y1"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 32],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 32],
                                    sym("y1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y2"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 64],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 64],
                                    sym("y2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y3"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 96],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 96],
                                    sym("y3")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 128],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 128],
                                    sym("y0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y1"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 160],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 160],
                                    sym("y1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y2"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 192],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 192],
                                    sym("y2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y3"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 224],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 224],
                                    sym("y3")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 256]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 256]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 32]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [
                                sym("progn"),
                                [
                                    sym("set!"),
                                    sym("y0"),
                                    [
                                        sym("vfma"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 0],
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 0],
                                        sym("y0")
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("y1"),
                                    [
                                        sym("vfma"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 32],
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 32],
                                        sym("y1")
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("y2"),
                                    [
                                        sym("vfma"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 64],
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 64],
                                        sym("y2")
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("y3"),
                                    [
                                        sym("vfma"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 96],
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 96],
                                        sym("y3")
                                    ]
                                ],
                                [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 128]],
                                [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 128]],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                            ]
                        ],
                        [sym("set!"), sym("y0"), [sym("vadd"), sym("y0"), sym("y1")]],
                        [sym("set!"), sym("y2"), [sym("vadd"), sym("y2"), sym("y3")]],
                        [sym("set!"), sym("y0"), [sym("vadd"), sym("y0"), sym("y2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                            [
                                sym("set!"),
                                sym("y0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 0],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 0],
                                    sym("y0")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 32]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("hi"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("y0"), 1]],
                                [sym("lo"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("y0"), 0]]
                            ],
                            [sym("vzeroupper")],
                            [
                                sym("let"),
                                [[sym("x"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("lo"), sym("hi")]]],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                                    [
                                        sym("progn"),
                                        [
                                            sym("set!"),
                                            sym("x"),
                                            [
                                                sym("vadd"),
                                                sym("x"),
                                                [
                                                    sym("vmul"),
                                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16]],
                                        [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16]],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("res"),
                                    [sym("fadd"), [sym("vget"), sym("f64"), sym("x"), 0], [sym("vget"), sym("f64"), sym("x"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("k"), sym("m")],
                                    [
                                        sym("set!"),
                                        sym("res"),
                                        [
                                            sym("fadd"),
                                            sym("res"),
                                            [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], [sym("load"), sym("f64"), sym("cb"), 0]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let"),
                        [
                            [sym("a0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16]],
                            [sym("res"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [
                                sym("set!"),
                                sym("a0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0],
                                    sym("a0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 16],
                                    sym("b0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a1"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 32],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 32],
                                    sym("a1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b1"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 48],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 48],
                                    sym("b1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a2"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 64],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 64],
                                    sym("a2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b2"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 80],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 80],
                                    sym("b2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a3"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 96],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 96],
                                    sym("a3")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b3"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 112],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 112],
                                    sym("b3")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 128]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 128]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                        ],
                        [sym("set!"), sym("a0"), [sym("vadd"), sym("a0"), sym("a1")]],
                        [sym("set!"), sym("b0"), [sym("vadd"), sym("b0"), sym("b1")]],
                        [sym("set!"), sym("a2"), [sym("vadd"), sym("a2"), sym("a3")]],
                        [sym("set!"), sym("b2"), [sym("vadd"), sym("b2"), sym("b3")]],
                        [sym("set!"), sym("a0"), [sym("vadd"), sym("a0"), sym("a2")]],
                        [sym("set!"), sym("b0"), [sym("vadd"), sym("b0"), sym("b2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                            [
                                sym("set!"),
                                sym("a0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0],
                                    sym("a0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 16],
                                    sym("b0")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 32]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                        ],
                        [
                            sym("let"),
                            [[sym("x"), [sym("vec"), sym("f64"), 2], [sym("vadd"), sym("a0"), sym("b0")]]],
                            [
                                sym("if"),
                                [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                                [
                                    sym("progn"),
                                    [
                                        sym("set!"),
                                        sym("x"),
                                        [
                                            sym("vadd"),
                                            sym("x"),
                                            [
                                                sym("vmul"),
                                                [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                                [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16]],
                                    [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16]],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("res"),
                                [sym("fadd"), [sym("vget"), sym("f64"), sym("x"), 0], [sym("vget"), sym("f64"), sym("x"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("k"), sym("m")],
                                [
                                    sym("set!"),
                                    sym("res"),
                                    [
                                        sym("fadd"),
                                        sym("res"),
                                        [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], [sym("load"), sym("f64"), sym("cb"), 0]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("f"), 0.0]]]
            ]
        ]
    ]

# Part 4 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
# `rt_w1x_f64_dot_sse` .. `rt_w1x_f64_axpy_sse` (3 routines), verbatim in template order.
# local
def xa_air_rt_w1d_simd_part_04():
    return [
        [
            sym("routine"),
            "rt_w1x_f64_dot_sse",
            [[sym("pa"), sym("ptr")], [sym("pb"), sym("ptr")], [sym("m"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("x0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("x1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("x2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("x3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim8"), sym("i64"), [sym("and"), sym("m"), -8]],
                            [sym("res"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim8")],
                            [
                                sym("set!"),
                                sym("x0"),
                                [
                                    sym("vadd"),
                                    sym("x0"),
                                    [
                                        sym("vmul"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("x1"),
                                [
                                    sym("vadd"),
                                    sym("x1"),
                                    [
                                        sym("vmul"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 16],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 16]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("x2"),
                                [
                                    sym("vadd"),
                                    sym("x2"),
                                    [
                                        sym("vmul"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 32],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 32]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("x3"),
                                [
                                    sym("vadd"),
                                    sym("x3"),
                                    [
                                        sym("vmul"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 48],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 48]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 64]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 64]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                        ],
                        [sym("set!"), sym("x0"), [sym("vadd"), sym("x0"), sym("x1")]],
                        [sym("set!"), sym("x2"), [sym("vadd"), sym("x2"), sym("x3")]],
                        [sym("set!"), sym("x0"), [sym("vadd"), sym("x0"), sym("x2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 2], sym("m")],
                            [
                                sym("set!"),
                                sym("x0"),
                                [
                                    sym("vadd"),
                                    sym("x0"),
                                    [
                                        sym("vmul"),
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("ca"), 0],
                                        [sym("vload"), [sym("vec"), sym("f64"), 2], sym("cb"), 0]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 2]]
                        ],
                        [
                            sym("set!"),
                            sym("res"),
                            [sym("fadd"), [sym("vget"), sym("f64"), sym("x0"), 0], [sym("vget"), sym("f64"), sym("x0"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("k"), sym("m")],
                            [
                                sym("set!"),
                                sym("res"),
                                [
                                    sym("fadd"),
                                    sym("res"),
                                    [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0], [sym("load"), sym("f64"), sym("cb"), 0]]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("f"), 0.0]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1x_f64_axpy_avx",
            [
                [sym("dp"), sym("i64")],
                [sym("px"), sym("i64")],
                [sym("py"), sym("i64")],
                [sym("nf"), sym("i64")],
                [sym("nu"), sym("i64")],
                [sym("sc"), sym("f64")],
                [sym("res"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                            [sym("x"), sym("ptr"), [sym("i64->ptr"), sym("px")]],
                            [sym("y"), sym("ptr"), [sym("i64->ptr"), sym("py")]],
                            [sym("vs"), [sym("vec"), sym("f64"), 4], [sym("vbcast"), [sym("vec"), sym("f64"), 4], sym("sc")]],
                            [sym("k"), sym("i64"), [sym("shr"), sym("nf"), 2]]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("f64"), 4],
                                sym("d"),
                                0,
                                [
                                    sym("vfma"),
                                    sym("vs"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("x"), 0],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("y"), 0]
                                ]
                            ],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("f64"), 4],
                                sym("d"),
                                32,
                                [
                                    sym("vfma"),
                                    sym("vs"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("x"), 32],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("y"), 32]
                                ]
                            ],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("f64"), 4],
                                sym("d"),
                                64,
                                [
                                    sym("vfma"),
                                    sym("vs"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("x"), 64],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("y"), 64]
                                ]
                            ],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("f64"), 4],
                                sym("d"),
                                96,
                                [
                                    sym("vfma"),
                                    sym("vs"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("x"), 96],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("y"), 96]
                                ]
                            ],
                            [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 128]],
                            [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 128]],
                            [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 128]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [sym("set!"), sym("k"), [sym("and"), sym("nf"), 3]],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("f64"), 4],
                                sym("d"),
                                0,
                                [
                                    sym("vfma"),
                                    sym("vs"),
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("x"), 0],
                                    [sym("vload"), [sym("vec"), sym("f64"), 4], sym("y"), 0]
                                ]
                            ],
                            [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 32]],
                            [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 32]],
                            [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 32]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [sym("vzeroupper")],
                        [sym("set!"), sym("k"), sym("nu")],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("store"),
                                sym("f64"),
                                sym("d"),
                                0,
                                [
                                    sym("fadd"),
                                    [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 0], sym("sc")],
                                    [sym("load"), sym("f64"), sym("y"), 0]
                                ]
                            ],
                            [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 8]],
                            [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 8]],
                            [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 8]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let"),
                        [
                            [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                            [sym("x"), sym("ptr"), [sym("i64->ptr"), sym("px")]],
                            [sym("y"), sym("ptr"), [sym("i64->ptr"), sym("py")]],
                            [sym("vs"), [sym("vec"), sym("f64"), 2], [sym("vbcast"), [sym("vec"), sym("f64"), 2], sym("sc")]],
                            [sym("k"), sym("i64"), sym("nf")]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("y0"), [sym("vec"), sym("f64"), 2], [sym("vload"), [sym("vec"), sym("f64"), 2], sym("y"), 0]],
                                    [sym("y1"), [sym("vec"), sym("f64"), 2], [sym("vload"), [sym("vec"), sym("f64"), 2], sym("y"), 16]],
                                    [sym("x0"), [sym("vec"), sym("f64"), 2], [sym("vload"), [sym("vec"), sym("f64"), 2], sym("x"), 0]],
                                    [sym("x1"), [sym("vec"), sym("f64"), 2], [sym("vload"), [sym("vec"), sym("f64"), 2], sym("x"), 16]],
                                    [sym("r0"), [sym("vec"), sym("f64"), 2], [sym("vfma"), sym("vs"), sym("x0"), sym("y0")]],
                                    [sym("r1"), [sym("vec"), sym("f64"), 2], [sym("vfma"), sym("vs"), sym("x1"), sym("y1")]]
                                ],
                                [sym("vstore"), [sym("vec"), sym("f64"), 2], sym("d"), 0, sym("r0")],
                                [sym("vstore"), [sym("vec"), sym("f64"), 2], sym("d"), 16, sym("r1")]
                            ],
                            [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 32]],
                            [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 32]],
                            [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 32]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [sym("set!"), sym("k"), sym("nu")],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("store"),
                                sym("f64"),
                                sym("d"),
                                0,
                                [
                                    sym("fadd"),
                                    [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 0], sym("sc")],
                                    [sym("load"), sym("f64"), sym("y"), 0]
                                ]
                            ],
                            [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 8]],
                            [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 8]],
                            [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 8]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ],
                [sym("portable"), [sym("ret"), sym("res")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1x_f64_axpy_sse",
            [
                [sym("dp"), sym("i64")],
                [sym("px"), sym("i64")],
                [sym("py"), sym("i64")],
                [sym("nu"), sym("i64")],
                [sym("sc"), sym("f64")],
                [sym("res"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                            [sym("x"), sym("ptr"), [sym("i64->ptr"), sym("px")]],
                            [sym("y"), sym("ptr"), [sym("i64->ptr"), sym("py")]],
                            [sym("vs"), [sym("vec"), sym("f64"), 2], [sym("vbcast"), [sym("vec"), sym("f64"), 2], sym("sc")]],
                            [sym("k"), sym("i64"), [sym("shr"), sym("nu"), 1]]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("vstore"),
                                [sym("vec"), sym("f64"), 2],
                                sym("d"),
                                0,
                                [
                                    sym("vadd"),
                                    [sym("vmul"), [sym("vload"), [sym("vec"), sym("f64"), 2], sym("x"), 0], sym("vs")],
                                    [sym("vload"), [sym("vec"), sym("f64"), 2], sym("y"), 0]
                                ]
                            ],
                            [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 16]],
                            [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 16]],
                            [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 16]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("nu"), 1], 0],
                            [
                                sym("store"),
                                sym("f64"),
                                sym("d"),
                                0,
                                [
                                    sym("fadd"),
                                    [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 0], sym("sc")],
                                    [sym("load"), sym("f64"), sym("y"), 0]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ],
                [sym("portable"), [sym("ret"), sym("res")]]
            ]
        ]
    ]

# Part 5 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
# `rt_w1x_f32_sum_avx`, verbatim in template order.
# local
def xa_air_rt_w1d_simd_part_05():
    return [
        [
            sym("routine"),
            "rt_w1x_f32_sum_avx",
            [[sym("p"), sym("i64")], [sym("m"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("y0"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y1"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y2"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y3"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("cur"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16]],
                            [sym("lim32"), sym("i64"), [sym("and"), sym("m"), -32]],
                            [sym("acc"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim32")],
                            [
                                sym("set!"),
                                sym("y0"),
                                [
                                    sym("vadd"),
                                    sym("y0"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cur"), 0]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y1"),
                                [
                                    sym("vadd"),
                                    sym("y1"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cur"), 16]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y2"),
                                [
                                    sym("vadd"),
                                    sym("y2"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cur"), 32]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y3"),
                                [
                                    sym("vadd"),
                                    sym("y3"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cur"), 48]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y0"),
                                [
                                    sym("vadd"),
                                    sym("y0"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cur"), 64]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y1"),
                                [
                                    sym("vadd"),
                                    sym("y1"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cur"), 80]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y2"),
                                [
                                    sym("vadd"),
                                    sym("y2"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cur"), 96]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y3"),
                                [
                                    sym("vadd"),
                                    sym("y3"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cur"), 112]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 128]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 32]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [
                                sym("progn"),
                                [
                                    sym("set!"),
                                    sym("y0"),
                                    [
                                        sym("vadd"),
                                        sym("y0"),
                                        [
                                            sym("vwiden"),
                                            [sym("vec"), sym("f64"), 4],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cur"), 0]
                                        ]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("y1"),
                                    [
                                        sym("vadd"),
                                        sym("y1"),
                                        [
                                            sym("vwiden"),
                                            [sym("vec"), sym("f64"), 4],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cur"), 16]
                                        ]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("y2"),
                                    [
                                        sym("vadd"),
                                        sym("y2"),
                                        [
                                            sym("vwiden"),
                                            [sym("vec"), sym("f64"), 4],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cur"), 32]
                                        ]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("y3"),
                                    [
                                        sym("vadd"),
                                        sym("y3"),
                                        [
                                            sym("vwiden"),
                                            [sym("vec"), sym("f64"), 4],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cur"), 48]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 64]],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                            ]
                        ],
                        [sym("set!"), sym("y0"), [sym("vadd"), sym("y0"), sym("y1")]],
                        [sym("set!"), sym("y2"), [sym("vadd"), sym("y2"), sym("y3")]],
                        [sym("set!"), sym("y0"), [sym("vadd"), sym("y0"), sym("y2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                            [
                                sym("set!"),
                                sym("y0"),
                                [
                                    sym("vadd"),
                                    sym("y0"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cur"), 0]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 16]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("hi"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("y0"), 1]],
                                [sym("lo"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("y0"), 0]]
                            ],
                            [sym("vzeroupper")],
                            [
                                sym("set!"),
                                sym("acc"),
                                [
                                    sym("fadd"),
                                    [
                                        sym("fadd"),
                                        [
                                            sym("fadd"),
                                            [sym("fadd"), sym("acc"), [sym("vget"), sym("f64"), sym("lo"), 0]],
                                            [sym("vget"), sym("f64"), sym("lo"), 1]
                                        ],
                                        [sym("vget"), sym("f64"), sym("hi"), 0]
                                    ],
                                    [sym("vget"), sym("f64"), sym("hi"), 1]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("m")],
                            [
                                sym("set!"),
                                sym("acc"),
                                [sym("fadd"), sym("acc"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("cur"), 0]]]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 4]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("acc")]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let"),
                        [
                            [sym("a0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("cur"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16]],
                            [sym("acc"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [
                                sym("set!"),
                                sym("a0"),
                                [
                                    sym("vadd"),
                                    sym("a0"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cur"), 0]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [
                                    sym("vadd"),
                                    sym("b0"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cur"), 8]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a1"),
                                [
                                    sym("vadd"),
                                    sym("a1"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cur"), 16]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b1"),
                                [
                                    sym("vadd"),
                                    sym("b1"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cur"), 24]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a2"),
                                [
                                    sym("vadd"),
                                    sym("a2"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cur"), 32]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b2"),
                                [
                                    sym("vadd"),
                                    sym("b2"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cur"), 40]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a3"),
                                [
                                    sym("vadd"),
                                    sym("a3"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cur"), 48]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b3"),
                                [
                                    sym("vadd"),
                                    sym("b3"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cur"), 56]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 64]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                        ],
                        [sym("set!"), sym("a0"), [sym("vadd"), sym("a0"), sym("a1")]],
                        [sym("set!"), sym("b0"), [sym("vadd"), sym("b0"), sym("b1")]],
                        [sym("set!"), sym("a2"), [sym("vadd"), sym("a2"), sym("a3")]],
                        [sym("set!"), sym("b2"), [sym("vadd"), sym("b2"), sym("b3")]],
                        [sym("set!"), sym("a0"), [sym("vadd"), sym("a0"), sym("a2")]],
                        [sym("set!"), sym("b0"), [sym("vadd"), sym("b0"), sym("b2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                            [
                                sym("set!"),
                                sym("a0"),
                                [
                                    sym("vadd"),
                                    sym("a0"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cur"), 0]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [
                                    sym("vadd"),
                                    sym("b0"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cur"), 8]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 16]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                        ],
                        [
                            sym("set!"),
                            sym("acc"),
                            [
                                sym("fadd"),
                                [
                                    sym("fadd"),
                                    [
                                        sym("fadd"),
                                        [sym("fadd"), sym("acc"), [sym("vget"), sym("f64"), sym("a0"), 0]],
                                        [sym("vget"), sym("f64"), sym("a0"), 1]
                                    ],
                                    [sym("vget"), sym("f64"), sym("b0"), 0]
                                ],
                                [sym("vget"), sym("f64"), sym("b0"), 1]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("m")],
                            [
                                sym("set!"),
                                sym("acc"),
                                [sym("fadd"), sym("acc"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("cur"), 0]]]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 4]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("acc")]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("f"), 0.0]]]
            ]
        ]
    ]

# Part 6 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
# `rt_w1x_f32_dot_avx`, verbatim in template order.
# local
def xa_air_rt_w1d_simd_part_06():
    return [
        [
            sym("routine"),
            "rt_w1x_f32_dot_avx",
            [[sym("pa"), sym("i64")], [sym("pb"), sym("i64")], [sym("m"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("y0"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y1"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y2"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("y3"), [sym("vec"), sym("f64"), 4], [sym("vzero"), [sym("vec"), sym("f64"), 4]]],
                            [sym("ca"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
                            [sym("cb"), sym("ptr"), [sym("i64->ptr"), sym("pb")]],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16]],
                            [sym("lim32"), sym("i64"), [sym("and"), sym("m"), -32]],
                            [sym("acc"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim32")],
                            [
                                sym("set!"),
                                sym("y0"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("ca"), 0]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cb"), 0]
                                    ],
                                    sym("y0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y1"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("ca"), 16]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cb"), 16]
                                    ],
                                    sym("y1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y2"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("ca"), 32]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cb"), 32]
                                    ],
                                    sym("y2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y3"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("ca"), 48]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cb"), 48]
                                    ],
                                    sym("y3")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y0"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("ca"), 64]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cb"), 64]
                                    ],
                                    sym("y0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y1"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("ca"), 80]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cb"), 80]
                                    ],
                                    sym("y1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y2"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("ca"), 96]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cb"), 96]
                                    ],
                                    sym("y2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("y3"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("ca"), 112]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cb"), 112]
                                    ],
                                    sym("y3")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 128]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 128]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 32]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [
                                sym("progn"),
                                [
                                    sym("set!"),
                                    sym("y0"),
                                    [
                                        sym("vfma"),
                                        [
                                            sym("vwiden"),
                                            [sym("vec"), sym("f64"), 4],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("ca"), 0]
                                        ],
                                        [
                                            sym("vwiden"),
                                            [sym("vec"), sym("f64"), 4],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cb"), 0]
                                        ],
                                        sym("y0")
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("y1"),
                                    [
                                        sym("vfma"),
                                        [
                                            sym("vwiden"),
                                            [sym("vec"), sym("f64"), 4],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("ca"), 16]
                                        ],
                                        [
                                            sym("vwiden"),
                                            [sym("vec"), sym("f64"), 4],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cb"), 16]
                                        ],
                                        sym("y1")
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("y2"),
                                    [
                                        sym("vfma"),
                                        [
                                            sym("vwiden"),
                                            [sym("vec"), sym("f64"), 4],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("ca"), 32]
                                        ],
                                        [
                                            sym("vwiden"),
                                            [sym("vec"), sym("f64"), 4],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cb"), 32]
                                        ],
                                        sym("y2")
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("y3"),
                                    [
                                        sym("vfma"),
                                        [
                                            sym("vwiden"),
                                            [sym("vec"), sym("f64"), 4],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("ca"), 48]
                                        ],
                                        [
                                            sym("vwiden"),
                                            [sym("vec"), sym("f64"), 4],
                                            [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cb"), 48]
                                        ],
                                        sym("y3")
                                    ]
                                ],
                                [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 64]],
                                [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 64]],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                            ]
                        ],
                        [sym("set!"), sym("y0"), [sym("vadd"), sym("y0"), sym("y1")]],
                        [sym("set!"), sym("y2"), [sym("vadd"), sym("y2"), sym("y3")]],
                        [sym("set!"), sym("y0"), [sym("vadd"), sym("y0"), sym("y2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                            [
                                sym("set!"),
                                sym("y0"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("ca"), 0]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f32"), 4], sym("cb"), 0]
                                    ],
                                    sym("y0")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("hi"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("y0"), 1]],
                                [sym("lo"), [sym("vec"), sym("f64"), 2], [sym("vget"), [sym("vec"), sym("f64"), 2], sym("y0"), 0]]
                            ],
                            [sym("vzeroupper")],
                            [
                                sym("set!"),
                                sym("acc"),
                                [
                                    sym("fadd"),
                                    [
                                        sym("fadd"),
                                        [
                                            sym("fadd"),
                                            [sym("fadd"), sym("acc"), [sym("vget"), sym("f64"), sym("lo"), 0]],
                                            [sym("vget"), sym("f64"), sym("lo"), 1]
                                        ],
                                        [sym("vget"), sym("f64"), sym("hi"), 0]
                                    ],
                                    [sym("vget"), sym("f64"), sym("hi"), 1]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("m")],
                            [
                                sym("set!"),
                                sym("acc"),
                                [
                                    sym("fadd"),
                                    sym("acc"),
                                    [
                                        sym("fmul"),
                                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("ca"), 0]],
                                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("cb"), 0]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 4]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 4]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("acc")]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let"),
                        [
                            [sym("a0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b0"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b1"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b2"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("a3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("b3"), [sym("vec"), sym("f64"), 2], [sym("vzero"), [sym("vec"), sym("f64"), 2]]],
                            [sym("ca"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
                            [sym("cb"), sym("ptr"), [sym("i64->ptr"), sym("pb")]],
                            [sym("k"), sym("i64"), 0],
                            [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16]],
                            [sym("acc"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("lim16")],
                            [
                                sym("set!"),
                                sym("a0"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("ca"), 0]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cb"), 0]
                                    ],
                                    sym("a0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("ca"), 8]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cb"), 8]
                                    ],
                                    sym("b0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a1"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("ca"), 16]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cb"), 16]
                                    ],
                                    sym("a1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b1"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("ca"), 24]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cb"), 24]
                                    ],
                                    sym("b1")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a2"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("ca"), 32]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cb"), 32]
                                    ],
                                    sym("a2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b2"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("ca"), 40]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cb"), 40]
                                    ],
                                    sym("b2")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("a3"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("ca"), 48]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cb"), 48]
                                    ],
                                    sym("a3")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b3"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("ca"), 56]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cb"), 56]
                                    ],
                                    sym("b3")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 64]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 64]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                        ],
                        [sym("set!"), sym("a0"), [sym("vadd"), sym("a0"), sym("a1")]],
                        [sym("set!"), sym("b0"), [sym("vadd"), sym("b0"), sym("b1")]],
                        [sym("set!"), sym("a2"), [sym("vadd"), sym("a2"), sym("a3")]],
                        [sym("set!"), sym("b2"), [sym("vadd"), sym("b2"), sym("b3")]],
                        [sym("set!"), sym("a0"), [sym("vadd"), sym("a0"), sym("a2")]],
                        [sym("set!"), sym("b0"), [sym("vadd"), sym("b0"), sym("b2")]],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("k"), 4], sym("m")],
                            [
                                sym("set!"),
                                sym("a0"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("ca"), 0]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cb"), 0]
                                    ],
                                    sym("a0")
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("b0"),
                                [
                                    sym("vfma"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("ca"), 8]
                                    ],
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("f64"), 2],
                                        [sym("vload"), [sym("vec"), sym("f32"), 2], sym("cb"), 8]
                                    ],
                                    sym("b0")
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
                        ],
                        [
                            sym("set!"),
                            sym("acc"),
                            [
                                sym("fadd"),
                                [
                                    sym("fadd"),
                                    [
                                        sym("fadd"),
                                        [sym("fadd"), sym("acc"), [sym("vget"), sym("f64"), sym("a0"), 0]],
                                        [sym("vget"), sym("f64"), sym("a0"), 1]
                                    ],
                                    [sym("vget"), sym("f64"), sym("b0"), 0]
                                ],
                                [sym("vget"), sym("f64"), sym("b0"), 1]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("m")],
                            [
                                sym("set!"),
                                sym("acc"),
                                [
                                    sym("fadd"),
                                    sym("acc"),
                                    [
                                        sym("fmul"),
                                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("ca"), 0]],
                                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("cb"), 0]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 4]],
                            [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 4]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("acc")]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("f"), 0.0]]]
            ]
        ]
    ]

# Part 7 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
# `rt_w1x_i32_sum_avx` .. `rt_w1x_find_byte_avx` (3 routines), verbatim in template order.
# local
def xa_air_rt_w1d_simd_part_07():
    return [
        [
            sym("routine"),
            "rt_w1x_i32_sum_avx",
            [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("s0"), [sym("vec"), sym("i64"), 4], [sym("vzero"), [sym("vec"), sym("i64"), 4]]],
                            [sym("s1"), [sym("vec"), sym("i64"), 4], [sym("vzero"), [sym("vec"), sym("i64"), 4]]],
                            [sym("s2"), [sym("vec"), sym("i64"), 4], [sym("vzero"), [sym("vec"), sym("i64"), 4]]],
                            [sym("s3"), [sym("vec"), sym("i64"), 4], [sym("vzero"), [sym("vec"), sym("i64"), 4]]],
                            [sym("c"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                            [sym("k"), sym("i64"), [sym("shr"), sym("n"), 4]],
                            [sym("buf"), sym("ptr"), [sym("alloca"), 32]],
                            [sym("s"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("set!"),
                                sym("s0"),
                                [
                                    sym("vadd"),
                                    sym("s0"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("i64"), 4],
                                        [sym("vload"), [sym("vec"), sym("i32"), 4], sym("c"), 0]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("s1"),
                                [
                                    sym("vadd"),
                                    sym("s1"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("i64"), 4],
                                        [sym("vload"), [sym("vec"), sym("i32"), 4], sym("c"), 16]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("s2"),
                                [
                                    sym("vadd"),
                                    sym("s2"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("i64"), 4],
                                        [sym("vload"), [sym("vec"), sym("i32"), 4], sym("c"), 32]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("s3"),
                                [
                                    sym("vadd"),
                                    sym("s3"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("i64"), 4],
                                        [sym("vload"), [sym("vec"), sym("i32"), 4], sym("c"), 48]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 64]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [sym("set!"), sym("k"), [sym("and"), [sym("shr"), sym("n"), 2], 3]],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("set!"),
                                sym("s0"),
                                [
                                    sym("vadd"),
                                    sym("s0"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("i64"), 4],
                                        [sym("vload"), [sym("vec"), sym("i32"), 4], sym("c"), 0]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 16]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [
                            sym("vstore"),
                            [sym("vec"), sym("i64"), 4],
                            sym("buf"),
                            0,
                            [sym("vadd"), [sym("vadd"), sym("s0"), sym("s1")], [sym("vadd"), sym("s2"), sym("s3")]]
                        ],
                        [sym("vzeroupper")],
                        [
                            sym("set!"),
                            sym("s"),
                            [
                                sym("+"),
                                [sym("+"), [sym("load"), sym("i64"), sym("buf"), 0], [sym("load"), sym("i64"), sym("buf"), 8]],
                                [sym("+"), [sym("load"), sym("i64"), sym("buf"), 16], [sym("load"), sym("i64"), sym("buf"), 24]]
                            ]
                        ],
                        [sym("set!"), sym("k"), [sym("and"), sym("n"), 3]],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("set!"),
                                sym("s"),
                                [sym("+"), sym("s"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 0]]]
                            ],
                            [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 4]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("s")]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let"),
                        [
                            [sym("s0"), [sym("vec"), sym("i64"), 2], [sym("vzero"), [sym("vec"), sym("i64"), 2]]],
                            [sym("s1"), [sym("vec"), sym("i64"), 2], [sym("vzero"), [sym("vec"), sym("i64"), 2]]],
                            [sym("s2"), [sym("vec"), sym("i64"), 2], [sym("vzero"), [sym("vec"), sym("i64"), 2]]],
                            [sym("s3"), [sym("vec"), sym("i64"), 2], [sym("vzero"), [sym("vec"), sym("i64"), 2]]],
                            [sym("c"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                            [sym("k"), sym("i64"), [sym("shr"), sym("n"), 3]],
                            [sym("s"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("set!"),
                                sym("s0"),
                                [
                                    sym("vadd"),
                                    sym("s0"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("i64"), 2],
                                        [sym("vload"), [sym("vec"), sym("i32"), 2], sym("c"), 0]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("s1"),
                                [
                                    sym("vadd"),
                                    sym("s1"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("i64"), 2],
                                        [sym("vload"), [sym("vec"), sym("i32"), 2], sym("c"), 8]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("s2"),
                                [
                                    sym("vadd"),
                                    sym("s2"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("i64"), 2],
                                        [sym("vload"), [sym("vec"), sym("i32"), 2], sym("c"), 16]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("s3"),
                                [
                                    sym("vadd"),
                                    sym("s3"),
                                    [
                                        sym("vwiden"),
                                        [sym("vec"), sym("i64"), 2],
                                        [sym("vload"), [sym("vec"), sym("i32"), 2], sym("c"), 24]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 32]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [
                            sym("set!"),
                            sym("s"),
                            [
                                sym("vred"),
                                sym("add"),
                                [sym("vadd"), [sym("vadd"), sym("s0"), sym("s1")], [sym("vadd"), sym("s2"), sym("s3")]]
                            ]
                        ],
                        [sym("set!"), sym("k"), [sym("and"), sym("n"), 7]],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("set!"),
                                sym("s"),
                                [sym("+"), sym("s"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 0]]]
                            ],
                            [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 4]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("s")]
                    ]
                ],
                [sym("portable"), [sym("ret"), 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1x_eq_bytes",
            [[sym("pa"), sym("i64")], [sym("n"), sym("i64")], [sym("pb"), sym("i64")], [sym("lb"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [sym("if"), [sym("!="), sym("n"), sym("lb")], [sym("ret"), 0]],
                    [sym("if"), [sym("=="), sym("pa"), sym("pb")], [sym("ret"), 1]],
                    [
                        sym("if"),
                        [sym(">="), sym("n"), 16],
                        [
                            sym("let"),
                            [
                                [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
                                [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("pb")]]
                            ],
                            [
                                sym("if"),
                                [sym("<="), sym("n"), 32],
                                [
                                    sym("ret"),
                                    [
                                        sym("select"),
                                        [
                                            sym("=="),
                                            [
                                                sym("and"),
                                                [
                                                    sym("vmask"),
                                                    [
                                                        sym("veq"),
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), 0],
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), 0]
                                                    ]
                                                ],
                                                [
                                                    sym("vmask"),
                                                    [
                                                        sym("veq"),
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), [sym("-"), sym("n"), 16]],
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), [sym("-"), sym("n"), 16]]
                                                    ]
                                                ]
                                            ],
                                            65535
                                        ],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("n"), 64],
                                    [
                                        sym("!="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                        0
                                    ]
                                ],
                                [sym("tailcall"), "rt_w1x_eq_bytes_avx", sym("pa"), sym("pb"), sym("n")]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("a0"), sym("ptr"), sym("a")],
                                    [sym("b0"), sym("ptr"), sym("b")],
                                    [sym("k"), sym("i64"), [sym("shr"), [sym("-"), sym("n"), 1], 5]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("!="),
                                        [
                                            sym("and"),
                                            [
                                                sym("vmask"),
                                                [
                                                    sym("veq"),
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), [sym("-"), sym("n"), 32]],
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), [sym("-"), sym("n"), 32]]
                                                ]
                                            ],
                                            [
                                                sym("vmask"),
                                                [
                                                    sym("veq"),
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), [sym("-"), sym("n"), 16]],
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), [sym("-"), sym("n"), 16]]
                                                ]
                                            ]
                                        ],
                                        65535
                                    ],
                                    [sym("ret"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym(">"), sym("k"), 0],
                                    [
                                        sym("if"),
                                        [
                                            sym("!="),
                                            [
                                                sym("and"),
                                                [
                                                    sym("vmask"),
                                                    [
                                                        sym("veq"),
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), 0],
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), 0]
                                                    ]
                                                ],
                                                [
                                                    sym("vmask"),
                                                    [
                                                        sym("veq"),
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), 16],
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), 16]
                                                    ]
                                                ]
                                            ],
                                            65535
                                        ],
                                        [sym("ret"), 0]
                                    ],
                                    [sym("set!"), sym("a"), [sym("ptr+"), sym("a"), 32]],
                                    [sym("set!"), sym("b"), [sym("ptr+"), sym("b"), 32]],
                                    [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                                ],
                                [sym("ret"), 1]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
                            [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("pb")]]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("n"), 8],
                            [
                                sym("ret"),
                                [
                                    sym("select"),
                                    [
                                        sym("=="),
                                        [
                                            sym("or"),
                                            [sym("xor"), [sym("load"), sym("i64"), sym("a"), 0], [sym("load"), sym("i64"), sym("b"), 0]],
                                            [
                                                sym("xor"),
                                                [sym("load"), sym("i64"), sym("a"), [sym("-"), sym("n"), 8]],
                                                [sym("load"), sym("i64"), sym("b"), [sym("-"), sym("n"), 8]]
                                            ]
                                        ],
                                        0
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("n"), 4],
                            [
                                sym("ret"),
                                [
                                    sym("select"),
                                    [
                                        sym("=="),
                                        [
                                            sym("or"),
                                            [
                                                sym("xor"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("a"), 0]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("b"), 0]]
                                            ],
                                            [
                                                sym("xor"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("a"), [sym("-"), sym("n"), 4]]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("b"), [sym("-"), sym("n"), 4]]]
                                            ]
                                        ],
                                        0
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("n"), 2],
                            [
                                sym("ret"),
                                [
                                    sym("select"),
                                    [
                                        sym("=="),
                                        [
                                            sym("or"),
                                            [
                                                sym("xor"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("a"), 0]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("b"), 0]]
                                            ],
                                            [
                                                sym("xor"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("a"), [sym("-"), sym("n"), 2]]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("b"), [sym("-"), sym("n"), 2]]]
                                            ]
                                        ],
                                        0
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("n"), 1],
                            [
                                sym("ret"),
                                [
                                    sym("select"),
                                    [
                                        sym("=="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("a"), 0]],
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("b"), 0]]
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [sym("ret"), 1]
                    ]
                ],
                [sym("portable"), [sym("ret"), 0]]
            ]
        ]
    ]

# Part 7b of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
# `rt_w1x_find_byte_avx`, verbatim in template order.
# local
def xa_air_rt_w1d_simd_part_07b():
    return [
        [
            sym("routine"),
            "rt_w1x_find_byte_avx",
            [
                [sym("sp"), sym("ptr")],
                [sym("start"), sym("i64")],
                [sym("slen"), sym("i64")],
                [sym("target"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let*"),
                        [
                            [
                                sym("tv"),
                                [sym("vec"), sym("i8"), 32],
                                [sym("vbcast"), [sym("vec"), sym("i8"), 32], sym("target")]
                            ],
                            [sym("cur"), sym("ptr"), [sym("ptr+"), sym("sp"), sym("start")]],
                            [
                                sym("m0"),
                                sym("i64"),
                                [sym("vmask"), [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32], sym("cur"), 0], sym("tv")]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("m0"), 0],
                            [
                                sym("progn"),
                                [sym("vzeroupper")],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("start"), [sym("ctz"), sym("m0")]], 3]]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("m1"),
                                    sym("i64"),
                                    [sym("vmask"), [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32], sym("cur"), 32], sym("tv")]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("m1"), 0],
                                [
                                    sym("progn"),
                                    [sym("vzeroupper")],
                                    [
                                        sym("ret"),
                                        [
                                            sym("fix-word"),
                                            [sym("shl"), [sym("+"), [sym("+"), sym("start"), 32], [sym("ctz"), sym("m1")]], 3]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 64]],
                        [
                            sym("if"),
                            [sym("<="), [sym("+"), sym("start"), 96], sym("slen")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("m2"),
                                        sym("i64"),
                                        [sym("vmask"), [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32], sym("cur"), 0], sym("tv")]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("m2"), 0],
                                    [
                                        sym("progn"),
                                        [sym("vzeroupper")],
                                        [
                                            sym("ret"),
                                            [
                                                sym("fix-word"),
                                                [sym("shl"), [sym("+"), [sym("+"), sym("start"), 64], [sym("ctz"), sym("m2")]], 3]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 32]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("k"),
                                    sym("i64"),
                                    [
                                        sym("shr"),
                                        [sym("-"), sym("slen"), [sym("-"), [sym("ptr->i64"), sym("cur")], [sym("ptr->i64"), sym("sp")]]],
                                        7
                                    ]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym(">"), sym("k"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("e01"),
                                            [sym("vec"), sym("i8"), 32],
                                            [
                                                sym("vor"),
                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32], sym("cur"), 0], sym("tv")],
                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32], sym("cur"), 32], sym("tv")]
                                            ]
                                        ],
                                        [
                                            sym("e23"),
                                            [sym("vec"), sym("i8"), 32],
                                            [
                                                sym("vor"),
                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32], sym("cur"), 64], sym("tv")],
                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32], sym("cur"), 96], sym("tv")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("vmask"), [sym("vor"), sym("e01"), sym("e23")]], 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("vmask"), sym("e01")], 0],
                                                [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 64]]
                                            ],
                                            [sym("break")]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 128]],
                                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur")], [sym("ptr->i64"), sym("sp")]]]],
                            [
                                sym("while"),
                                [sym("<="), [sym("+"), sym("pos"), 32], sym("slen")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("m"),
                                            sym("i64"),
                                            [
                                                sym("vmask"),
                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32], sym("sp"), sym("pos")], sym("tv")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("m"), 0],
                                        [
                                            sym("progn"),
                                            [sym("vzeroupper")],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3]]]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 32]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("pos"), sym("slen")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("last"), sym("i64"), [sym("-"), sym("slen"), 32]],
                                        [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                                        [
                                            sym("m"),
                                            sym("i64"),
                                            [
                                                sym("and"),
                                                [
                                                    sym("vmask"),
                                                    [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32], sym("sp"), sym("last")], sym("tv")]
                                                ],
                                                [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("m"), 0],
                                        [
                                            sym("progn"),
                                            [sym("vzeroupper")],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3]]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("vzeroupper")],
                            [sym("ret"), [sym("i64->val"), -8]]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("i64->val"), -8]]]
            ]
        ]
    ]

# Part 8 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
# `rt_w1x_find_byte_sse`, verbatim in template order.
# local
def xa_air_rt_w1d_simd_part_08():
    return [
        [
            sym("routine"),
            "rt_w1x_find_byte_sse",
            [
                [sym("sp"), sym("ptr")],
                [sym("start"), sym("i64")],
                [sym("slen"), sym("i64")],
                [sym("target"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [[sym("rem"), sym("i64"), [sym("-"), sym("slen"), sym("start")]]],
                        [
                            sym("if"),
                            [sym("<"), sym("rem"), 8],
                            [
                                sym("let"),
                                [[sym("pos"), sym("i64"), sym("start")]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("pos"), sym("slen")],
                                    [
                                        sym("if"),
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                            sym("target")
                                        ],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                                ],
                                [sym("ret"), [sym("i64->val"), -8]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("rem"), 16],
                            [
                                sym("let*"),
                                [
                                    [sym("ones"), sym("i64"), 72340172838076673],
                                    [sym("highs"), sym("i64"), -9187201950435737472],
                                    [sym("pat"), sym("i64"), [sym("*"), sym("target"), sym("ones")]],
                                    [
                                        sym("x0"),
                                        sym("i64"),
                                        [sym("xor"), [sym("load"), sym("i64"), sym("sp"), sym("start")], sym("pat")]
                                    ],
                                    [
                                        sym("hz0"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [sym("and"), [sym("-"), sym("x0"), sym("ones")], [sym("xor"), sym("x0"), -1]],
                                            sym("highs")
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("hz0"), 0],
                                    [
                                        sym("ret"),
                                        [
                                            sym("fix-word"),
                                            [sym("shl"), [sym("+"), sym("start"), [sym("shr"), [sym("ctz"), sym("hz0")], 3]], 3]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("last8"), sym("i64"), [sym("-"), sym("slen"), 8]],
                                        [
                                            sym("x1"),
                                            sym("i64"),
                                            [sym("xor"), [sym("load"), sym("i64"), sym("sp"), sym("last8")], sym("pat")]
                                        ],
                                        [
                                            sym("hz1"),
                                            sym("i64"),
                                            [
                                                sym("and"),
                                                [sym("and"), [sym("-"), sym("x1"), sym("ones")], [sym("xor"), sym("x1"), -1]],
                                                sym("highs")
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("hz1"), 0],
                                        [
                                            sym("ret"),
                                            [
                                                sym("fix-word"),
                                                [sym("shl"), [sym("+"), sym("last8"), [sym("shr"), [sym("ctz"), sym("hz1")], 3]], 3]
                                            ]
                                        ]
                                    ],
                                    [sym("ret"), [sym("i64->val"), -8]]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("tv"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("vbcast"), [sym("vec"), sym("i8"), 16], sym("target")]
                                ],
                                [sym("cur"), sym("ptr"), [sym("ptr+"), sym("sp"), sym("start")]],
                                [sym("k"), sym("i64"), [sym("shr"), sym("rem"), 5]]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("k"), 0],
                                [
                                    sym("while"),
                                    [sym("=="), 0, 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("m"),
                                                sym("i64"),
                                                [
                                                    sym("or"),
                                                    [sym("vmask"), [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur"), 0], sym("tv")]],
                                                    [
                                                        sym("shl"),
                                                        [sym("vmask"), [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur"), 16], sym("tv")]],
                                                        16
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("m"), 0],
                                            [
                                                sym("ret"),
                                                [
                                                    sym("fix-word"),
                                                    [
                                                        sym("shl"),
                                                        [
                                                            sym("+"),
                                                            [sym("-"), [sym("ptr->i64"), sym("cur")], [sym("ptr->i64"), sym("sp")]],
                                                            [sym("ctz"), sym("m")]
                                                        ],
                                                        3
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 32]],
                                    [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]],
                                    [sym("if"), [sym("=="), sym("k"), 0], [sym("break")]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur")], [sym("ptr->i64"), sym("sp")]]]],
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("m"),
                                                sym("i64"),
                                                [sym("vmask"), [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur"), 0], sym("tv")]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("m"), 0],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3]]]
                                        ],
                                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("pos"), sym("slen")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("last"), sym("i64"), [sym("-"), sym("slen"), 16]],
                                            [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                                            [
                                                sym("m"),
                                                sym("i64"),
                                                [
                                                    sym("and"),
                                                    [
                                                        sym("vmask"),
                                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("last")], sym("tv")]
                                                    ],
                                                    [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3]]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("m"), 0],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3]]]
                                        ]
                                    ]
                                ],
                                [sym("ret"), [sym("i64->val"), -8]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("if"),
                        [sym(">"), [sym("+"), sym("start"), 16], sym("slen")],
                        [
                            sym("let"),
                            [[sym("pos"), sym("i64"), sym("start")]],
                            [
                                sym("while"),
                                [sym("<"), sym("pos"), sym("slen")],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                        sym("target")
                                    ],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                            ],
                            [sym("ret"), [sym("i64->val"), -8]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("tv"),
                                [sym("vec"), sym("i8"), 16],
                                [sym("vbcast"), [sym("vec"), sym("i8"), 16], sym("target")]
                            ],
                            [sym("cur"), sym("ptr"), [sym("ptr+"), sym("sp"), sym("start")]],
                            [sym("k"), sym("i64"), [sym("shr"), [sym("-"), sym("slen"), sym("start")], 5]]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("e0"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur"), 0], sym("tv")]
                                    ],
                                    [
                                        sym("e1"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur"), 16], sym("tv")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("vred"), sym("min"), [sym("vor"), sym("e0"), sym("e1")]], 0],
                                    [
                                        sym("let"),
                                        [
                                            [sym("at"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur")], [sym("ptr->i64"), sym("sp")]]],
                                            [sym("m0"), sym("i64"), [sym("vmask"), sym("e0")]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("m0"), 0],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("at"), [sym("ctz"), sym("m0")]], 3]]]
                                        ],
                                        [
                                            sym("ret"),
                                            [
                                                sym("fix-word"),
                                                [sym("shl"), [sym("+"), [sym("+"), sym("at"), 16], [sym("ctz"), [sym("vmask"), sym("e1")]]], 3]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 32]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [
                            sym("let"),
                            [[sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur")], [sym("ptr->i64"), sym("sp")]]]],
                            [
                                sym("if"),
                                [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("e"),
                                            [sym("vec"), sym("i8"), 16],
                                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur"), 0], sym("tv")]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("vred"), sym("min"), sym("e")], 0],
                                        [
                                            sym("ret"),
                                            [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), [sym("vmask"), sym("e")]]], 3]]
                                        ]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("pos"), sym("slen")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("last"), sym("i64"), [sym("-"), sym("slen"), 16]],
                                        [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                                        [
                                            sym("m"),
                                            sym("i64"),
                                            [
                                                sym("and"),
                                                [
                                                    sym("vmask"),
                                                    [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("last")], sym("tv")]
                                                ],
                                                [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("m"), 0],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3]]]
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("i64->val"), -8]]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("i64->val"), -8]]]
            ]
        ]
    ]

# Part 8b of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
# `rt_w1x_skip_ws_avx`, verbatim in template order.
# local
def xa_air_rt_w1d_simd_part_08b():
    return [
        [
            sym("routine"),
            "rt_w1x_skip_ws_avx",
            [[sym("sp"), sym("ptr")], [sym("pos"), sym("i64")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let*"),
                        [
                            [sym("tb"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_ws"]]]],
                            [sym("k0"), [sym("vec"), sym("i8"), 32], [sym("vload"), [sym("vec"), sym("i8"), 32], sym("tb"), 0]],
                            [sym("k1"), [sym("vec"), sym("i8"), 32], [sym("vload"), [sym("vec"), sym("i8"), 32], sym("tb"), 32]],
                            [sym("k2"), [sym("vec"), sym("i8"), 32], [sym("vload"), [sym("vec"), sym("i8"), 32], sym("tb"), 64]],
                            [sym("k3"), [sym("vec"), sym("i8"), 32], [sym("vload"), [sym("vec"), sym("i8"), 32], sym("tb"), 96]],
                            [sym("all"), sym("i64"), 4294967295],
                            [sym("cur"), sym("ptr"), [sym("ptr+"), sym("sp"), sym("pos")]],
                            [sym("k"), sym("i64"), [sym("shr"), [sym("-"), sym("slen"), sym("pos")], 6]]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("v0"), [sym("vec"), sym("i8"), 32], [sym("vload"), [sym("vec"), sym("i8"), 32], sym("cur"), 0]],
                                    [
                                        sym("v1"),
                                        [sym("vec"), sym("i8"), 32],
                                        [sym("vload"), [sym("vec"), sym("i8"), 32], sym("cur"), 32]
                                    ],
                                    [
                                        sym("m0"),
                                        sym("i64"),
                                        [
                                            sym("vmask"),
                                            [
                                                sym("vor"),
                                                [sym("vor"), [sym("veq"), sym("v0"), sym("k0")], [sym("veq"), sym("v0"), sym("k1")]],
                                                [sym("vor"), [sym("veq"), sym("v0"), sym("k2")], [sym("veq"), sym("v0"), sym("k3")]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("m1"),
                                        sym("i64"),
                                        [
                                            sym("vmask"),
                                            [
                                                sym("vor"),
                                                [sym("vor"), [sym("veq"), sym("v1"), sym("k0")], [sym("veq"), sym("v1"), sym("k1")]],
                                                [sym("vor"), [sym("veq"), sym("v1"), sym("k2")], [sym("veq"), sym("v1"), sym("k3")]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("m0"), sym("m1")], sym("all")],
                                    [
                                        sym("let"),
                                        [[sym("at"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur")], [sym("ptr->i64"), sym("sp")]]]],
                                        [sym("vzeroupper")],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("m0"), sym("all")],
                                            [
                                                sym("ret"),
                                                [
                                                    sym("fix-word"),
                                                    [sym("shl"), [sym("+"), sym("at"), [sym("ctz"), [sym("xor"), sym("m0"), sym("all")]]], 3]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("ret"),
                                            [
                                                sym("fix-word"),
                                                [
                                                    sym("shl"),
                                                    [sym("+"), [sym("+"), sym("at"), 32], [sym("ctz"), [sym("xor"), sym("m1"), sym("all")]]],
                                                    3
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 64]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [sym("set!"), sym("pos"), [sym("-"), [sym("ptr->i64"), sym("cur")], [sym("ptr->i64"), sym("sp")]]],
                        [
                            sym("if"),
                            [sym("<="), [sym("+"), sym("pos"), 32], sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [sym("v"), [sym("vec"), sym("i8"), 32], [sym("vload"), [sym("vec"), sym("i8"), 32], sym("cur"), 0]],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("vmask"),
                                            [
                                                sym("vor"),
                                                [sym("vor"), [sym("veq"), sym("v"), sym("k0")], [sym("veq"), sym("v"), sym("k1")]],
                                                [sym("vor"), [sym("veq"), sym("v"), sym("k2")], [sym("veq"), sym("v"), sym("k3")]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("m"), sym("all")],
                                    [
                                        sym("progn"),
                                        [sym("vzeroupper")],
                                        [
                                            sym("ret"),
                                            [
                                                sym("fix-word"),
                                                [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), [sym("xor"), sym("m"), sym("all")]]], 3]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 32]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [sym("last"), sym("i64"), [sym("-"), sym("slen"), 32]],
                                    [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                                    [
                                        sym("v"),
                                        [sym("vec"), sym("i8"), 32],
                                        [sym("vload"), [sym("vec"), sym("i8"), 32], sym("sp"), sym("last")]
                                    ],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("xor"),
                                                [
                                                    sym("vmask"),
                                                    [
                                                        sym("vor"),
                                                        [sym("vor"), [sym("veq"), sym("v"), sym("k0")], [sym("veq"), sym("v"), sym("k1")]],
                                                        [sym("vor"), [sym("veq"), sym("v"), sym("k2")], [sym("veq"), sym("v"), sym("k3")]]
                                                    ]
                                                ],
                                                sym("all")
                                            ],
                                            [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("m"), 0],
                                    [
                                        sym("progn"),
                                        [sym("vzeroupper")],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3]]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("vzeroupper")],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                    ]
                ],
                [
                    sym("windows"),
                    [
                        sym("let*"),
                        [
                            [sym("tb"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_ws"]]]],
                            [sym("k0"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("tb"), 0]],
                            [sym("k1"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("tb"), 32]],
                            [sym("k2"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("tb"), 64]],
                            [sym("k3"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("tb"), 96]],
                            [sym("cur"), sym("ptr"), [sym("ptr+"), sym("sp"), sym("pos")]]
                        ],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [sym("v"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur"), 0]],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("vmask"),
                                                [
                                                    sym("vor"),
                                                    [sym("vor"), [sym("veq"), sym("v"), sym("k0")], [sym("veq"), sym("v"), sym("k1")]],
                                                    [sym("vor"), [sym("veq"), sym("v"), sym("k2")], [sym("veq"), sym("v"), sym("k3")]]
                                                ]
                                            ],
                                            65535
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("m"), 0],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3]]]
                                ]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 16]],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [sym("last"), sym("i64"), [sym("-"), sym("slen"), 16]],
                                    [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                                    [
                                        sym("v"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("last")]
                                    ],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("xor"),
                                                [
                                                    sym("vmask"),
                                                    [
                                                        sym("vor"),
                                                        [sym("vor"), [sym("veq"), sym("v"), sym("k0")], [sym("veq"), sym("v"), sym("k1")]],
                                                        [sym("vor"), [sym("veq"), sym("v"), sym("k2")], [sym("veq"), sym("v"), sym("k3")]]
                                                    ]
                                                ],
                                                65535
                                            ],
                                            [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("m"), 0],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3]]]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let*"),
                        [
                            [sym("tb"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_ws"]]]],
                            [sym("k0"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("tb"), 0]],
                            [sym("k1"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("tb"), 32]],
                            [sym("k2"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("tb"), 64]],
                            [sym("k3"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("tb"), 96]],
                            [sym("cur"), sym("ptr"), [sym("ptr+"), sym("sp"), sym("pos")]]
                        ],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [sym("v"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur"), 0]],
                                    [
                                        sym("w"),
                                        [sym("vec"), sym("i8"), 16],
                                        [
                                            sym("vor"),
                                            [sym("vor"), [sym("veq"), sym("v"), sym("k0")], [sym("veq"), sym("v"), sym("k1")]],
                                            [sym("vor"), [sym("veq"), sym("v"), sym("k2")], [sym("veq"), sym("v"), sym("k3")]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("vred"), sym("max"), sym("w")], 0],
                                    [
                                        sym("ret"),
                                        [
                                            sym("fix-word"),
                                            [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), [sym("xor"), [sym("vmask"), sym("w")], 65535]]], 3]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 16]],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [sym("last"), sym("i64"), [sym("-"), sym("slen"), 16]],
                                    [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                                    [
                                        sym("v"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("last")]
                                    ],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("xor"),
                                                [
                                                    sym("vmask"),
                                                    [
                                                        sym("vor"),
                                                        [sym("vor"), [sym("veq"), sym("v"), sym("k0")], [sym("veq"), sym("v"), sym("k1")]],
                                                        [sym("vor"), [sym("veq"), sym("v"), sym("k2")], [sym("veq"), sym("v"), sym("k3")]]
                                                    ]
                                                ],
                                                65535
                                            ],
                                            [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("m"), 0],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3]]]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                    ]
                ],
                [sym("portable"), [sym("ret"), [None]]]
            ]
        ]
    ]

# Part 9 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
# `rt_w1x_scan_atom_avx`, verbatim in template order.
# local
def xa_air_rt_w1d_simd_part_09():
    return [
        [
            sym("routine"),
            "rt_w1x_scan_atom_avx",
            [[sym("sp"), sym("ptr")], [sym("pos"), sym("i64")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let*"),
                        [
                            [sym("ak"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_atom_k"]]]],
                            [sym("c45"), sym("i64"), [sym("or"), 45, [sym("and"), sym("pos"), 0]]],
                            [sym("k45"), [sym("vec"), sym("i8"), 32], [sym("vbcast"), [sym("vec"), sym("i8"), 32], sym("c45")]],
                            [
                                sym("k59"),
                                [sym("vec"), sym("i8"), 32],
                                [sym("vload"), [sym("vec"), sym("i8"), 32], sym("ak"), 32]
                            ],
                            [
                                sym("k96"),
                                [sym("vec"), sym("i8"), 32],
                                [sym("vload"), [sym("vec"), sym("i8"), 32], sym("ak"), 64]
                            ],
                            [sym("lut"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lut_delim"]]]]
                        ],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("pos"), 64], sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("v0"),
                                        [sym("vec"), sym("i8"), 32],
                                        [sym("vload"), [sym("vec"), sym("i8"), 32], sym("sp"), sym("pos")]
                                    ],
                                    [
                                        sym("v1"),
                                        [sym("vec"), sym("i8"), 32],
                                        [sym("vload"), [sym("vec"), sym("i8"), 32], sym("sp"), [sym("+"), sym("pos"), 32]]
                                    ],
                                    [
                                        sym("a0"),
                                        [sym("vec"), sym("i8"), 32],
                                        [
                                            sym("vor"),
                                            [sym("vgt"), sym("k45"), sym("v0")],
                                            [sym("vor"), [sym("veq"), sym("v0"), sym("k59")], [sym("veq"), sym("v0"), sym("k96")]]
                                        ]
                                    ],
                                    [
                                        sym("a1"),
                                        [sym("vec"), sym("i8"), 32],
                                        [
                                            sym("vor"),
                                            [sym("vgt"), sym("k45"), sym("v1")],
                                            [sym("vor"), [sym("veq"), sym("v1"), sym("k59")], [sym("veq"), sym("v1"), sym("k96")]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("vmask"), [sym("vor"), sym("a0"), sym("a1")]], 0],
                                    [
                                        sym("let"),
                                        [[sym("m0"), sym("i64"), [sym("vmask"), sym("a0")]]],
                                        [
                                            sym("while"),
                                            [sym("!="), sym("m0"), 0],
                                            [
                                                sym("let"),
                                                [[sym("idx"), sym("i64"), [sym("+"), sym("pos"), [sym("ctz"), sym("m0")]]]],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("!="),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [
                                                                sym("load"),
                                                                sym("i8"),
                                                                sym("lut"),
                                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                            ]
                                                        ],
                                                        0
                                                    ],
                                                    [sym("progn"), [sym("vzeroupper")], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]]
                                                ],
                                                [sym("set!"), sym("m0"), [sym("and"), sym("m0"), [sym("-"), sym("m0"), 1]]]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("m1"), sym("i64"), [sym("vmask"), sym("a1")]]],
                                            [
                                                sym("while"),
                                                [sym("!="), sym("m1"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("idx"), sym("i64"), [sym("+"), [sym("+"), sym("pos"), 32], [sym("ctz"), sym("m1")]]]],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("!="),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [
                                                                    sym("load"),
                                                                    sym("i8"),
                                                                    sym("lut"),
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                                ]
                                                            ],
                                                            0
                                                        ],
                                                        [sym("progn"), [sym("vzeroupper")], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]]
                                                    ],
                                                    [sym("set!"), sym("m1"), [sym("and"), sym("m1"), [sym("-"), sym("m1"), 1]]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 64]]
                        ],
                        [
                            sym("if"),
                            [sym("<="), [sym("+"), sym("pos"), 32], sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("v"),
                                        [sym("vec"), sym("i8"), 32],
                                        [sym("vload"), [sym("vec"), sym("i8"), 32], sym("sp"), sym("pos")]
                                    ],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("vmask"),
                                            [
                                                sym("vor"),
                                                [sym("vgt"), sym("k45"), sym("v")],
                                                [sym("vor"), [sym("veq"), sym("v"), sym("k59")], [sym("veq"), sym("v"), sym("k96")]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("m"), 0],
                                    [
                                        sym("let"),
                                        [[sym("idx"), sym("i64"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [
                                                        sym("load"),
                                                        sym("i8"),
                                                        sym("lut"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                    ]
                                                ],
                                                0
                                            ],
                                            [sym("progn"), [sym("vzeroupper")], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]]
                                        ],
                                        [sym("set!"), sym("m"), [sym("and"), sym("m"), [sym("-"), sym("m"), 1]]]
                                    ]
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 32]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [sym("last"), sym("i64"), [sym("-"), sym("slen"), 32]],
                                    [
                                        sym("v"),
                                        [sym("vec"), sym("i8"), 32],
                                        [sym("vload"), [sym("vec"), sym("i8"), 32], sym("sp"), sym("last")]
                                    ],
                                    [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("vmask"),
                                                [
                                                    sym("vor"),
                                                    [sym("vgt"), sym("k45"), sym("v")],
                                                    [sym("vor"), [sym("veq"), sym("v"), sym("k59")], [sym("veq"), sym("v"), sym("k96")]]
                                                ]
                                            ],
                                            [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("m"), 0],
                                    [
                                        sym("let"),
                                        [[sym("idx"), sym("i64"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [
                                                        sym("load"),
                                                        sym("i8"),
                                                        sym("lut"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                    ]
                                                ],
                                                0
                                            ],
                                            [sym("progn"), [sym("vzeroupper")], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]]
                                        ],
                                        [sym("set!"), sym("m"), [sym("and"), sym("m"), [sym("-"), sym("m"), 1]]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("vzeroupper")],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                    ]
                ],
                [
                    sym("windows"),
                    [
                        sym("let*"),
                        [
                            [sym("ak"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_atom_k"]]]],
                            [
                                sym("k211"),
                                [sym("vec"), sym("i8"), 16],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("ak"), 0]
                            ],
                            [
                                sym("k59"),
                                [sym("vec"), sym("i8"), 16],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("ak"), 32]
                            ],
                            [
                                sym("k96"),
                                [sym("vec"), sym("i8"), 16],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("ak"), 64]
                            ],
                            [sym("lut"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lut_delim"]]]]
                        ],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("v"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                    ],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("vmask"),
                                            [
                                                sym("vor"),
                                                [sym("vor"), [sym("vadd"), sym("v"), sym("k211")], sym("v")],
                                                [sym("vor"), [sym("veq"), sym("v"), sym("k59")], [sym("veq"), sym("v"), sym("k96")]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("m"), 0],
                                    [
                                        sym("let"),
                                        [[sym("idx"), sym("i64"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [
                                                        sym("load"),
                                                        sym("i8"),
                                                        sym("lut"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                    ]
                                                ],
                                                0
                                            ],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]
                                        ],
                                        [sym("set!"), sym("m"), [sym("and"), sym("m"), [sym("-"), sym("m"), 1]]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [sym("last"), sym("i64"), [sym("-"), sym("slen"), 16]],
                                    [
                                        sym("v"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("last")]
                                    ],
                                    [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("vmask"),
                                                [
                                                    sym("vor"),
                                                    [sym("vor"), [sym("vadd"), sym("v"), sym("k211")], sym("v")],
                                                    [sym("vor"), [sym("veq"), sym("v"), sym("k59")], [sym("veq"), sym("v"), sym("k96")]]
                                                ]
                                            ],
                                            [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("m"), 0],
                                    [
                                        sym("let"),
                                        [[sym("idx"), sym("i64"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [
                                                        sym("load"),
                                                        sym("i8"),
                                                        sym("lut"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                    ]
                                                ],
                                                0
                                            ],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]
                                        ],
                                        [sym("set!"), sym("m"), [sym("and"), sym("m"), [sym("-"), sym("m"), 1]]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let*"),
                        [
                            [sym("ak"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_atom_k"]]]],
                            [
                                sym("k211"),
                                [sym("vec"), sym("i8"), 16],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("ak"), 0]
                            ],
                            [
                                sym("k59"),
                                [sym("vec"), sym("i8"), 16],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("ak"), 32]
                            ],
                            [
                                sym("k96"),
                                [sym("vec"), sym("i8"), 16],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("ak"), 64]
                            ],
                            [sym("lut"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lut_delim"]]]]
                        ],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("v"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                    ],
                                    [
                                        sym("acc"),
                                        [sym("vec"), sym("i8"), 16],
                                        [
                                            sym("vor"),
                                            [sym("vor"), [sym("vadd"), sym("v"), sym("k211")], sym("v")],
                                            [sym("vor"), [sym("veq"), sym("v"), sym("k59")], [sym("veq"), sym("v"), sym("k96")]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), [sym("vred"), sym("min"), sym("acc")], 0],
                                    [
                                        sym("let"),
                                        [[sym("m"), sym("i64"), [sym("vmask"), sym("acc")]]],
                                        [
                                            sym("while"),
                                            [sym("!="), sym("m"), 0],
                                            [
                                                sym("let"),
                                                [[sym("idx"), sym("i64"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]]]],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("!="),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [
                                                                sym("load"),
                                                                sym("i8"),
                                                                sym("lut"),
                                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                            ]
                                                        ],
                                                        0
                                                    ],
                                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]
                                                ],
                                                [sym("set!"), sym("m"), [sym("and"), sym("m"), [sym("-"), sym("m"), 1]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [sym("last"), sym("i64"), [sym("-"), sym("slen"), 16]],
                                    [
                                        sym("v"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("last")]
                                    ],
                                    [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("vmask"),
                                                [
                                                    sym("vor"),
                                                    [sym("vor"), [sym("vadd"), sym("v"), sym("k211")], sym("v")],
                                                    [sym("vor"), [sym("veq"), sym("v"), sym("k59")], [sym("veq"), sym("v"), sym("k96")]]
                                                ]
                                            ],
                                            [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("m"), 0],
                                    [
                                        sym("let"),
                                        [[sym("idx"), sym("i64"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [
                                                        sym("load"),
                                                        sym("i8"),
                                                        sym("lut"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                    ]
                                                ],
                                                0
                                            ],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]
                                        ],
                                        [sym("set!"), sym("m"), [sym("and"), sym("m"), [sym("-"), sym("m"), 1]]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                    ]
                ],
                [sym("portable"), [sym("ret"), [None]]]
            ]
        ]
    ]

# Returns the register-resident SIMD kernels behind the f64/f32/i32/u8 vector primitives and byte scans. Each keeps the
# exact lane grouping and reduction order of its portable caller, so results are
# bit-identical; 256-bit (AVX2) regions end in a single vzeroupper. AArch64 mirrors the AVX2+FMA order
# (rt_has_avx2_fma = 1): the `_avx` routines carry 128-bit NEON arms of the same order and the 16-byte SSE2 bodies
# double as NEON arms (xa-air-rt-w1d-a64-shared). Only the x86-64 and aarch64 arms of the callers' `impl` forms reach
# them, so their portable arms are unreachable stubs.
# AVX2 range-filter count & write kernels for i32-vec (8/16 lanes per iter via vpcmpgtd + vmovmskps).
# local
def xa_air_rt_w1d_simd_filter_i32():
    return [
        [
            sym("routine"),
            "rt_w1x_i32_filter_count_avx",
            [
                [sym("vp"), sym("ptr")],
                [sym("lo"), sym("i64")],
                [sym("hi"), sym("i64")],
                [sym("mn"), sym("i64")],
                [sym("mx"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("vmn"), [sym("vec"), sym("i32"), 8], [sym("vbcast"), [sym("vec"), sym("i32"), 8], sym("mn")]],
                            [sym("vmx"), [sym("vec"), sym("i32"), 8], [sym("vbcast"), [sym("vec"), sym("i32"), 8], sym("mx")]],
                            [sym("cur"), sym("ptr"), [sym("ptr+"), sym("vp"), [sym("shl"), sym("lo"), 2]]],
                            [sym("i"), sym("i64"), sym("lo")],
                            [sym("lim16"), sym("i64"), [sym("-"), sym("hi"), 15]],
                            [sym("k"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("lim16")],
                            [
                                sym("let*"),
                                [
                                    [sym("x0"), [sym("vec"), sym("i32"), 8], [sym("vload"), [sym("vec"), sym("i32"), 8], sym("cur"), 0]],
                                    [
                                        sym("x1"),
                                        [sym("vec"), sym("i32"), 8],
                                        [sym("vload"), [sym("vec"), sym("i32"), 8], sym("cur"), 32]
                                    ],
                                    [
                                        sym("m0"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("vmask"),
                                                [sym("vor"), [sym("vgt"), sym("vmn"), sym("x0")], [sym("vgt"), sym("x0"), sym("vmx")]]
                                            ],
                                            255
                                        ]
                                    ],
                                    [
                                        sym("m1"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("vmask"),
                                                [sym("vor"), [sym("vgt"), sym("vmn"), sym("x1")], [sym("vgt"), sym("x1"), sym("vmx")]]
                                            ],
                                            255
                                        ]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("k"),
                                    [sym("+"), sym("k"), [sym("popcnt"), [sym("or"), sym("m0"), [sym("shl"), sym("m1"), 8]]]]
                                ],
                                [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 64]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 16]]
                            ]
                        ],
                        [sym("vzeroupper")],
                        [
                            sym("let"),
                            [[sym("span"), sym("i64"), [sym("-"), sym("mx"), sym("mn")]]],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("hi")],
                                [
                                    sym("set!"),
                                    sym("k"),
                                    [
                                        sym("+"),
                                        sym("k"),
                                        [
                                            sym("select"),
                                            [
                                                sym("u<="),
                                                [
                                                    sym("-"),
                                                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4, 0]],
                                                    sym("mn")
                                                ],
                                                sym("span")
                                            ],
                                            1,
                                            0
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ],
                        [sym("ret"), sym("k")]
                    ]
                ],
                [sym("portable"), [sym("ret"), 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1x_i32_filter_write_avx",
            [
                [sym("vp"), sym("ptr")],
                [sym("dst"), sym("ptr")],
                [sym("lo"), sym("i64")],
                [sym("hi"), sym("i64")],
                [sym("mn"), sym("i64")],
                [sym("mx"), sym("i64")],
                [sym("k_lim"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("vmn"), [sym("vec"), sym("i32"), 8], [sym("vbcast"), [sym("vec"), sym("i32"), 8], sym("mn")]],
                            [sym("vmx"), [sym("vec"), sym("i32"), 8], [sym("vbcast"), [sym("vec"), sym("i32"), 8], sym("mx")]],
                            [sym("lut"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_mask8_idx"]]],
                            [sym("cur"), sym("ptr"), [sym("ptr+"), sym("vp"), [sym("shl"), sym("lo"), 2]]],
                            [sym("i"), sym("i64"), sym("lo")],
                            [sym("lim8"), sym("i64"), [sym("-"), sym("hi"), 7]],
                            [sym("k"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("lim8")],
                            [
                                sym("let*"),
                                [
                                    [sym("x0"), [sym("vec"), sym("i32"), 8], [sym("vload"), [sym("vec"), sym("i32"), 8], sym("cur"), 0]],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("vmask"),
                                                [sym("vor"), [sym("vgt"), sym("vmn"), sym("x0")], [sym("vgt"), sym("x0"), sym("vmx")]]
                                            ],
                                            255
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("m"), 0],
                                    [
                                        sym("let"),
                                        [
                                            [sym("cnt"), sym("i64"), [sym("popcnt"), sym("m")]],
                                            [
                                                sym("w"),
                                                sym("i64"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("lut"), [sym("shl"), sym("m"), 3]]], 0]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("u<="), [sym("+"), sym("k"), 8], sym("k_lim")],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("storex"),
                                                    sym("i32"),
                                                    sym("dst"),
                                                    sym("k"),
                                                    4,
                                                    0,
                                                    [sym("trunc"), sym("i32"), [sym("+"), sym("i"), [sym("and"), sym("w"), 7]]]
                                                ],
                                                [
                                                    sym("storex"),
                                                    sym("i32"),
                                                    sym("dst"),
                                                    sym("k"),
                                                    4,
                                                    4,
                                                    [sym("trunc"), sym("i32"), [sym("+"), sym("i"), [sym("and"), [sym("shr"), sym("w"), 8], 7]]]
                                                ],
                                                [
                                                    sym("storex"),
                                                    sym("i32"),
                                                    sym("dst"),
                                                    sym("k"),
                                                    4,
                                                    8,
                                                    [sym("trunc"), sym("i32"), [sym("+"), sym("i"), [sym("and"), [sym("shr"), sym("w"), 16], 7]]]
                                                ],
                                                [
                                                    sym("storex"),
                                                    sym("i32"),
                                                    sym("dst"),
                                                    sym("k"),
                                                    4,
                                                    12,
                                                    [sym("trunc"), sym("i32"), [sym("+"), sym("i"), [sym("and"), [sym("shr"), sym("w"), 24], 7]]]
                                                ],
                                                [
                                                    sym("storex"),
                                                    sym("i32"),
                                                    sym("dst"),
                                                    sym("k"),
                                                    4,
                                                    16,
                                                    [sym("trunc"), sym("i32"), [sym("+"), sym("i"), [sym("and"), [sym("shr"), sym("w"), 32], 7]]]
                                                ],
                                                [
                                                    sym("storex"),
                                                    sym("i32"),
                                                    sym("dst"),
                                                    sym("k"),
                                                    4,
                                                    20,
                                                    [sym("trunc"), sym("i32"), [sym("+"), sym("i"), [sym("and"), [sym("shr"), sym("w"), 40], 7]]]
                                                ],
                                                [
                                                    sym("storex"),
                                                    sym("i32"),
                                                    sym("dst"),
                                                    sym("k"),
                                                    4,
                                                    24,
                                                    [sym("trunc"), sym("i32"), [sym("+"), sym("i"), [sym("and"), [sym("shr"), sym("w"), 48], 7]]]
                                                ],
                                                [
                                                    sym("storex"),
                                                    sym("i32"),
                                                    sym("dst"),
                                                    sym("k"),
                                                    4,
                                                    28,
                                                    [sym("trunc"), sym("i32"), [sym("+"), sym("i"), [sym("and"), [sym("shr"), sym("w"), 56], 7]]]
                                                ],
                                                [sym("set!"), sym("k"), [sym("+"), sym("k"), sym("cnt")]]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("rem"), sym("i64"), sym("cnt")]],
                                                [
                                                    sym("while"),
                                                    [sym(">"), sym("rem"), 0],
                                                    [
                                                        sym("storex"),
                                                        sym("i32"),
                                                        sym("dst"),
                                                        sym("k"),
                                                        4,
                                                        0,
                                                        [sym("trunc"), sym("i32"), [sym("+"), sym("i"), [sym("and"), sym("w"), 7]]]
                                                    ],
                                                    [sym("set!"), sym("w"), [sym("shr"), sym("w"), 8]],
                                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]],
                                                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 32]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                            ]
                        ],
                        [sym("vzeroupper")],
                        [
                            sym("let"),
                            [[sym("span"), sym("i64"), [sym("-"), sym("mx"), sym("mn")]]],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("hi")],
                                [
                                    sym("if"),
                                    [
                                        sym("u<="),
                                        [
                                            sym("-"),
                                            [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4, 0]],
                                            sym("mn")
                                        ],
                                        sym("span")
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("storex"), sym("i32"), sym("dst"), sym("k"), 4, 0, [sym("trunc"), sym("i32"), sym("i")]],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ],
                        [sym("ret"), sym("k")]
                    ]
                ],
                [sym("portable"), [sym("ret"), 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1x_i32_mask_range_avx",
            [
                [sym("vp"), sym("ptr")],
                [sym("dst"), sym("ptr")],
                [sym("lo"), sym("i64")],
                [sym("hi"), sym("i64")],
                [sym("mn"), sym("i64")],
                [sym("mx"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let*"),
                        [
                            [sym("vmn"), [sym("vec"), sym("i32"), 8], [sym("vbcast"), [sym("vec"), sym("i32"), 8], sym("mn")]],
                            [sym("vmx"), [sym("vec"), sym("i32"), 8], [sym("vbcast"), [sym("vec"), sym("i32"), 8], sym("mx")]],
                            [sym("cur"), sym("ptr"), [sym("ptr+"), sym("vp"), [sym("shl"), sym("lo"), 2]]],
                            [sym("dp"), sym("ptr"), sym("dst")],
                            [sym("n"), sym("i64"), [sym("-"), sym("hi"), sym("lo")]],
                            [sym("k"), sym("i64"), [sym("shr"), sym("n"), 4]]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("x0"), [sym("vec"), sym("i32"), 8], [sym("vload"), [sym("vec"), sym("i32"), 8], sym("cur"), 0]],
                                    [
                                        sym("x1"),
                                        [sym("vec"), sym("i32"), 8],
                                        [sym("vload"), [sym("vec"), sym("i32"), 8], sym("cur"), 32]
                                    ],
                                    [
                                        sym("m0"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("vmask"),
                                                [sym("vor"), [sym("vgt"), sym("vmn"), sym("x0")], [sym("vgt"), sym("x0"), sym("vmx")]]
                                            ],
                                            255
                                        ]
                                    ],
                                    [
                                        sym("m1"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("vmask"),
                                                [sym("vor"), [sym("vgt"), sym("vmn"), sym("x1")], [sym("vgt"), sym("x1"), sym("vmx")]]
                                            ],
                                            255
                                        ]
                                    ]
                                ],
                                [sym("store"), sym("i8"), sym("dp"), 0, [sym("trunc"), sym("i8"), sym("m0")]],
                                [sym("store"), sym("i8"), sym("dp"), 1, [sym("trunc"), sym("i8"), sym("m1")]],
                                [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 2]],
                                [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 64]],
                                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                            ]
                        ],
                        [sym("vzeroupper")],
                        [
                            sym("let"),
                            [
                                [sym("rem_b"), sym("i64"), [sym("and"), sym("n"), -16]],
                                [sym("span"), sym("i64"), [sym("-"), sym("mx"), sym("mn")]]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("rem_b"), sym("n")],
                                [
                                    sym("let"),
                                    [
                                        [sym("b"), sym("i64"), 0],
                                        [sym("bit"), sym("i64"), 0],
                                        [
                                            sym("lim"),
                                            sym("i64"),
                                            [
                                                sym("select"),
                                                [sym("<"), [sym("+"), sym("rem_b"), 8], sym("n")],
                                                [sym("+"), sym("rem_b"), 8],
                                                sym("n")
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), [sym("+"), sym("rem_b"), sym("bit")], sym("lim")],
                                        [
                                            sym("if"),
                                            [
                                                sym("u<="),
                                                [
                                                    sym("-"),
                                                    [
                                                        sym("sext"),
                                                        sym("i64"),
                                                        [
                                                            sym("loadx"),
                                                            sym("i32"),
                                                            sym("vp"),
                                                            [sym("+"), sym("lo"), [sym("+"), sym("rem_b"), sym("bit")]],
                                                            4,
                                                            0
                                                        ]
                                                    ],
                                                    sym("mn")
                                                ],
                                                sym("span")
                                            ],
                                            [sym("set!"), sym("b"), [sym("or"), sym("b"), [sym("shl"), 1, sym("bit")]]]
                                        ],
                                        [sym("set!"), sym("bit"), [sym("+"), sym("bit"), 1]]
                                    ],
                                    [sym("store"), sym("i8"), sym("dp"), 0, [sym("trunc"), sym("i8"), sym("b")]],
                                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 1]],
                                    [sym("set!"), sym("rem_b"), [sym("+"), sym("rem_b"), 8]]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1x_f64_mul_add1_avx",
            [
                [sym("pa"), sym("ptr")],
                [sym("pb"), sym("ptr")],
                [sym("pd"), sym("ptr")],
                [sym("n"), sym("i64")],
                [sym("alpha"), sym("f64")],
                [sym("one"), sym("f64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let"),
                        [
                            [sym("va"), [sym("vec"), sym("f64"), 4], [sym("vbcast"), [sym("vec"), sym("f64"), 4], sym("alpha")]],
                            [sym("v1"), [sym("vec"), sym("f64"), 4], [sym("vbcast"), [sym("vec"), sym("f64"), 4], sym("one")]],
                            [sym("ca"), sym("ptr"), sym("pa")],
                            [sym("cb"), sym("ptr"), sym("pb")],
                            [sym("cd"), sym("ptr"), sym("pd")],
                            [sym("k"), sym("i64"), [sym("shr"), sym("n"), 3]]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("let"),
                                [
                                    [sym("a0"), [sym("vec"), sym("f64"), 4], [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 0]],
                                    [sym("a1"), [sym("vec"), sym("f64"), 4], [sym("vload"), [sym("vec"), sym("f64"), 4], sym("ca"), 32]],
                                    [sym("b0"), [sym("vec"), sym("f64"), 4], [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 0]],
                                    [sym("b1"), [sym("vec"), sym("f64"), 4], [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cb"), 32]]
                                ],
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("f64"), 4],
                                    sym("cd"),
                                    0,
                                    [sym("vmul"), sym("a0"), [sym("vadd"), sym("v1"), [sym("vmul"), sym("va"), sym("b0")]]]
                                ],
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("f64"), 4],
                                    sym("cd"),
                                    32,
                                    [sym("vmul"), sym("a1"), [sym("vadd"), sym("v1"), [sym("vmul"), sym("va"), sym("b1")]]]
                                ],
                                [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 64]],
                                [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 64]],
                                [sym("set!"), sym("cd"), [sym("ptr+"), sym("cd"), 64]],
                                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                            ]
                        ],
                        [sym("vzeroupper")],
                        [
                            sym("let"),
                            [[sym("i"), sym("i64"), [sym("and"), sym("n"), -8]]],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("n")],
                                [
                                    sym("storex"),
                                    sym("f64"),
                                    sym("pd"),
                                    sym("i"),
                                    8,
                                    0,
                                    [
                                        sym("fmul"),
                                        [sym("loadx"), sym("f64"), sym("pa"), sym("i"), 8, 0],
                                        [
                                            sym("fadd"),
                                            1.0,
                                            [sym("fmul"), sym("alpha"), [sym("loadx"), sym("f64"), sym("pb"), sym("i"), 8, 0]]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ]
    ]

# AVX2 packed-bitmask f64 filter kernels (8 f64s/iter via vcmppd + vmovmskpd, 100% NaN-safe, zero branches!).
# local
def xa_air_rt_w1d_simd_mask_f64():
    return [
        [
            sym("routine"),
            "rt_w1x_f64_mask_range_avx",
            [
                [sym("vp"), sym("ptr")],
                [sym("mp"), sym("ptr")],
                [sym("dp"), sym("ptr")],
                [sym("lo"), sym("i64")],
                [sym("vn"), sym("i64")],
                [sym("nb"), sym("i64")],
                [sym("mn"), sym("f64")],
                [sym("mx"), sym("f64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let*"),
                        [
                            [sym("vmn"), [sym("vec"), sym("f64"), 4], [sym("vbcast"), [sym("vec"), sym("f64"), 4], sym("mn")]],
                            [sym("vmx"), [sym("vec"), sym("f64"), 4], [sym("vbcast"), [sym("vec"), sym("f64"), 4], sym("mx")]],
                            [sym("safe_b"), sym("i64"), [sym("shr"), [sym("-"), sym("vn"), sym("lo")], 3]],
                            [
                                sym("lim_b"),
                                sym("i64"),
                                [sym("select"), [sym("<"), sym("nb"), sym("safe_b")], sym("nb"), sym("safe_b")]
                            ],
                            [sym("bi"), sym("i64"), 0],
                            [sym("cur"), sym("ptr"), [sym("ptr+"), sym("vp"), [sym("shl"), sym("lo"), 3]]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("bi"), sym("lim_b")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("mb"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("mp"), sym("bi"), 1, 0]]
                                    ],
                                    [sym("x0"), [sym("vec"), sym("f64"), 4], [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 0]],
                                    [
                                        sym("x1"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 32]
                                    ],
                                    [
                                        sym("m0"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("vmask"),
                                                [sym("vor"), [sym("vgt"), sym("x0"), sym("vmn")], [sym("veq"), sym("x0"), sym("vmn")]]
                                            ],
                                            [
                                                sym("vmask"),
                                                [sym("vor"), [sym("vgt"), sym("vmx"), sym("x0")], [sym("veq"), sym("x0"), sym("vmx")]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("m1"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("vmask"),
                                                [sym("vor"), [sym("vgt"), sym("x1"), sym("vmn")], [sym("veq"), sym("x1"), sym("vmn")]]
                                            ],
                                            [
                                                sym("vmask"),
                                                [sym("vor"), [sym("vgt"), sym("vmx"), sym("x1")], [sym("veq"), sym("x1"), sym("vmx")]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("storex"),
                                    sym("i8"),
                                    sym("dp"),
                                    sym("bi"),
                                    1,
                                    0,
                                    [
                                        sym("trunc"),
                                        sym("i8"),
                                        [sym("and"), sym("mb"), [sym("or"), sym("m0"), [sym("shl"), sym("m1"), 4]]]
                                    ]
                                ],
                                [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 64]],
                                [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 1]]
                            ]
                        ],
                        [sym("vzeroupper")],
                        [
                            sym("while"),
                            [sym("<"), sym("bi"), sym("nb")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("mb"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("mp"), sym("bi"), 1, 0]]
                                    ],
                                    [sym("base"), sym("i64"), [sym("+"), sym("lo"), [sym("shl"), sym("bi"), 3]]],
                                    [sym("ob"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("mb"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("tz"), sym("i64"), [sym("ctz"), sym("mb")]],
                                            [sym("idx"), sym("i64"), [sym("+"), sym("base"), sym("tz")]]
                                        ],
                                        [sym("if"), [sym("u>="), sym("idx"), sym("vn")], [sym("tailcall"), "rt_prim_oob"]],
                                        [
                                            sym("let"),
                                            [[sym("x"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("idx"), 8, 0]]],
                                            [
                                                sym("set!"),
                                                sym("ob"),
                                                [
                                                    sym("or"),
                                                    sym("ob"),
                                                    [
                                                        sym("shl"),
                                                        [
                                                            sym("and"),
                                                            [sym("select"), [sym("f>="), sym("x"), sym("mn")], 1, 0],
                                                            [sym("select"), [sym("f<="), sym("x"), sym("mx")], 1, 0]
                                                        ],
                                                        sym("tz")
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("mb"), [sym("and"), sym("mb"), [sym("-"), sym("mb"), 1]]]
                                    ]
                                ],
                                [sym("storex"), sym("i8"), sym("dp"), sym("bi"), 1, 0, [sym("trunc"), sym("i8"), sym("ob")]]
                            ],
                            [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 1]]
                        ]
                    ]
                ],
                [
                    sym("windows"),
                    [
                        sym("let"),
                        [[sym("bi"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("bi"), sym("nb")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("mb"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("mp"), sym("bi"), 1, 0]]
                                    ],
                                    [sym("base"), sym("i64"), [sym("+"), sym("lo"), [sym("shl"), sym("bi"), 3]]],
                                    [sym("ob"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("mb"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("tz"), sym("i64"), [sym("ctz"), sym("mb")]],
                                            [sym("idx"), sym("i64"), [sym("+"), sym("base"), sym("tz")]]
                                        ],
                                        [sym("if"), [sym("u>="), sym("idx"), sym("vn")], [sym("tailcall"), "rt_prim_oob"]],
                                        [
                                            sym("let"),
                                            [[sym("x"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("idx"), 8, 0]]],
                                            [
                                                sym("set!"),
                                                sym("ob"),
                                                [
                                                    sym("or"),
                                                    sym("ob"),
                                                    [
                                                        sym("shl"),
                                                        [
                                                            sym("and"),
                                                            [sym("select"), [sym("f>="), sym("x"), sym("mn")], 1, 0],
                                                            [sym("select"), [sym("f<="), sym("x"), sym("mx")], 1, 0]
                                                        ],
                                                        sym("tz")
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("mb"), [sym("and"), sym("mb"), [sym("-"), sym("mb"), 1]]]
                                    ]
                                ],
                                [sym("storex"), sym("i8"), sym("dp"), sym("bi"), 1, 0, [sym("trunc"), sym("i8"), sym("ob")]]
                            ],
                            [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 1]]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1x_f64_mask_lt_avx",
            [
                [sym("vp"), sym("ptr")],
                [sym("mp"), sym("ptr")],
                [sym("dp"), sym("ptr")],
                [sym("lo"), sym("i64")],
                [sym("vn"), sym("i64")],
                [sym("nb"), sym("i64")],
                [sym("mx"), sym("f64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let*"),
                        [
                            [sym("vmx"), [sym("vec"), sym("f64"), 4], [sym("vbcast"), [sym("vec"), sym("f64"), 4], sym("mx")]],
                            [sym("safe_b"), sym("i64"), [sym("shr"), [sym("-"), sym("vn"), sym("lo")], 3]],
                            [
                                sym("lim_b"),
                                sym("i64"),
                                [sym("select"), [sym("<"), sym("nb"), sym("safe_b")], sym("nb"), sym("safe_b")]
                            ],
                            [sym("bi"), sym("i64"), 0],
                            [sym("cur"), sym("ptr"), [sym("ptr+"), sym("vp"), [sym("shl"), sym("lo"), 3]]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("bi"), sym("lim_b")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("mb"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("mp"), sym("bi"), 1, 0]]
                                    ],
                                    [sym("x0"), [sym("vec"), sym("f64"), 4], [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 0]],
                                    [
                                        sym("x1"),
                                        [sym("vec"), sym("f64"), 4],
                                        [sym("vload"), [sym("vec"), sym("f64"), 4], sym("cur"), 32]
                                    ],
                                    [sym("m0"), sym("i64"), [sym("vmask"), [sym("vgt"), sym("vmx"), sym("x0")]]],
                                    [sym("m1"), sym("i64"), [sym("vmask"), [sym("vgt"), sym("vmx"), sym("x1")]]]
                                ],
                                [
                                    sym("storex"),
                                    sym("i8"),
                                    sym("dp"),
                                    sym("bi"),
                                    1,
                                    0,
                                    [
                                        sym("trunc"),
                                        sym("i8"),
                                        [sym("and"), sym("mb"), [sym("or"), sym("m0"), [sym("shl"), sym("m1"), 4]]]
                                    ]
                                ],
                                [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 64]],
                                [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 1]]
                            ]
                        ],
                        [sym("vzeroupper")],
                        [
                            sym("while"),
                            [sym("<"), sym("bi"), sym("nb")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("mb"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("mp"), sym("bi"), 1, 0]]
                                    ],
                                    [sym("base"), sym("i64"), [sym("+"), sym("lo"), [sym("shl"), sym("bi"), 3]]],
                                    [sym("ob"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("mb"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("tz"), sym("i64"), [sym("ctz"), sym("mb")]],
                                            [sym("idx"), sym("i64"), [sym("+"), sym("base"), sym("tz")]]
                                        ],
                                        [sym("if"), [sym("u>="), sym("idx"), sym("vn")], [sym("tailcall"), "rt_prim_oob"]],
                                        [
                                            sym("set!"),
                                            sym("ob"),
                                            [
                                                sym("or"),
                                                sym("ob"),
                                                [
                                                    sym("shl"),
                                                    [
                                                        sym("select"),
                                                        [sym("f<"), [sym("loadx"), sym("f64"), sym("vp"), sym("idx"), 8, 0], sym("mx")],
                                                        1,
                                                        0
                                                    ],
                                                    sym("tz")
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("mb"), [sym("and"), sym("mb"), [sym("-"), sym("mb"), 1]]]
                                    ]
                                ],
                                [sym("storex"), sym("i8"), sym("dp"), sym("bi"), 1, 0, [sym("trunc"), sym("i8"), sym("ob")]]
                            ],
                            [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 1]]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ]
    ]

# Assembles all register-resident SIMD kernels behind the vector, equality, fill, and byte-scan primitives.
def xa_air_rt_w1d_x64_simd_routines():
    return xa_append_fast(
        xa_air_rt_w1d_x64_ew_routines(),
        xa_air_rt_w1d_share_x64_arms(xa_air_rt_w1d_a64_shared(), xa_air_rt_w1d_concat([
            xa_air_rt_w1d_simd_part_01(),
            xa_air_rt_w1d_simd_part_02(),
            xa_air_rt_w1d_simd_part_03(),
            xa_air_rt_w1d_simd_part_04(),
            xa_air_rt_w1d_simd_part_05(),
            xa_air_rt_w1d_simd_part_06(),
            xa_air_rt_w1d_simd_part_07(),
            xa_air_rt_w1d_simd_part_07b(),
            xa_air_rt_w1d_simd_part_08(),
            xa_air_rt_w1d_simd_part_08b(),
            xa_air_rt_w1d_simd_part_09(),
            xa_air_rt_w1d_simd_filter_i32(),
            xa_air_rt_w1d_simd_mask_f64(),
            xa_air_rt_w1d_simd_extra_a(),
            xa_air_rt_w1d_simd_extra_b()
        ]), None)
    )

# Beam-block checks and the pair kernels (reversal and the result max-heap sift) shared by the beam builtins.
# local
def xa_air_rt_w1d_beam_core():
    return [
        [
            sym("routine"),
            "rt_w1d_beam_chk",
            [[sym("s"), sym("val")], [sym("beam_v"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("beam_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("ws"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5], 248], 56]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f64v", sym("ws")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wb"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 3]],
                        [sym("b"), sym("i64"), [sym("sar"), sym("wb"), 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("b"), 0],
                            [sym(">"), sym("b"), sym("n")],
                            [sym(">"), [sym("+"), sym("b"), 4], sym("n")]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 11]]],
                            [sym("kf"), sym("f64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 0]],
                            [sym("cf"), sym("f64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 8]],
                            [sym("af"), sym("f64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 16]],
                            [sym("k"), sym("i64"), [sym("f64->i64"), sym("kf")]],
                            [sym("c"), sym("i64"), [sym("f64->i64"), sym("cf")]],
                            [sym("a"), sym("i64"), [sym("f64->i64"), sym("af")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("f64->bits"), [sym("i64->f64"), sym("k")]], [sym("f64->bits"), sym("kf")]],
                                [sym("!="), [sym("f64->bits"), [sym("i64->f64"), sym("c")]], [sym("f64->bits"), sym("cf")]],
                                [sym("!="), [sym("f64->bits"), [sym("i64->f64"), sym("a")]], [sym("f64->bits"), sym("af")]],
                                [sym("<"), sym("k"), 0],
                                [sym("<"), sym("c"), 0],
                                [sym("<"), sym("a"), 0],
                                [sym(">"), sym("c"), sym("a")],
                                [sym(">"), sym("k"), sym("n")],
                                [sym(">"), sym("a"), sym("n")],
                                [
                                    sym(">"),
                                    [sym("+"), [sym("+"), sym("b"), 4], [sym("shl"), [sym("+"), sym("k"), sym("a")], 1]],
                                    sym("n")
                                ]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                        ],
                        [sym("ret"), 1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_pairs_reverse",
            [[sym("h"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("h")]],
                    [sym("i"), sym("i64"), 0],
                    [sym("j"), sym("i64"), [sym("-"), sym("n"), 1]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("j")],
                    [
                        sym("let"),
                        [
                            [sym("ka"), sym("f64"), [sym("loadx"), sym("f64"), sym("hp"), sym("i"), 16, 0]],
                            [sym("pa"), sym("f64"), [sym("loadx"), sym("f64"), sym("hp"), sym("i"), 16, 8]]
                        ],
                        [
                            sym("storex"),
                            sym("f64"),
                            sym("hp"),
                            sym("i"),
                            16,
                            0,
                            [sym("loadx"), sym("f64"), sym("hp"), sym("j"), 16, 0]
                        ],
                        [
                            sym("storex"),
                            sym("f64"),
                            sym("hp"),
                            sym("i"),
                            16,
                            8,
                            [sym("loadx"), sym("f64"), sym("hp"), sym("j"), 16, 8]
                        ],
                        [sym("storex"), sym("f64"), sym("hp"), sym("j"), 16, 0, sym("ka")],
                        [sym("storex"), sym("f64"), sym("hp"), sym("j"), 16, 8, sym("pa")]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                    [sym("set!"), sym("j"), [sym("-"), sym("j"), 1]]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_heap_down_max",
            [
                [sym("h"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("i"), sym("i64")],
                [sym("key"), sym("f64")],
                [sym("pay"), sym("f64")],
                [sym("e"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("pe"), sym("i64"), [sym("+"), sym("h"), [sym("shl"), sym("n"), 4]]],
                    [sym("dh"), sym("i64"), [sym("-"), 16, sym("h")]],
                    [sym("pj"), sym("i64"), [sym("+"), sym("h"), [sym("shl"), sym("i"), 4]]],
                    [sym("pl"), sym("i64"), [sym("+"), [sym("+"), sym("pj"), sym("pj")], sym("dh")]],
                    [sym("x"), sym("f64"), sym("key")],
                    [sym("y"), sym("f64"), sym("pay")],
                    [sym("left"), sym("i64"), sym("e")]
                ],
                [
                    sym("while"),
                    [sym(">="), sym("left"), 0],
                    [
                        sym("while"),
                        [sym("u<"), sym("pl"), sym("pe")],
                        [
                            sym("let"),
                            [[sym("pc"), sym("i64"), sym("pl")], [sym("tie"), sym("i64"), 0]],
                            [
                                sym("if"),
                                [sym("<"), [sym("+"), sym("pl"), 16], sym("pe")],
                                [
                                    sym("let"),
                                    [
                                        [sym("ck"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 0]],
                                        [sym("rk"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 16]]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("tie"),
                                        [
                                            sym("select"),
                                            [sym("f<"), sym("ck"), sym("rk")],
                                            0,
                                            [sym("select"), [sym("f<"), sym("rk"), sym("ck")], 0, 1]
                                        ]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("pc"),
                                        [sym("select"), [sym("f<"), sym("ck"), sym("rk")], [sym("+"), sym("pl"), 16], sym("pl")]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("ck"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pc")], 0]]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("tie"), 0], [sym("f<"), sym("x"), sym("ck")]],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 0, sym("ck")],
                                        [
                                            sym("store"),
                                            sym("f64"),
                                            [sym("i64->ptr"), sym("pj")],
                                            8,
                                            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pc")], 8]
                                        ],
                                        [sym("set!"), sym("pj"), sym("pc")],
                                        [sym("set!"), sym("pl"), [sym("+"), [sym("+"), sym("pc"), sym("pc")], sym("dh")]]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("pl"),
                                        [
                                            sym("select"),
                                            [sym("and"), [sym("=="), sym("tie"), 0], [sym("f<"), sym("ck"), sym("x")]],
                                            sym("pe"),
                                            [sym("-"), 0, sym("pl")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("<"), sym("pl"), 0], [sym("set!"), sym("pl"), [sym("-"), 0, sym("pl")]]],
                    [
                        sym("while"),
                        [sym("<"), sym("pl"), sym("pe")],
                        [
                            sym("let"),
                            [[sym("pc"), sym("i64"), sym("pl")], [sym("d"), sym("i64"), 1]],
                            [
                                sym("if"),
                                [sym("<"), [sym("+"), sym("pl"), 16], sym("pe")],
                                [
                                    sym("let"),
                                    [
                                        [sym("ck"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 0]],
                                        [sym("rk"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 16]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("=="),
                                            [
                                                sym("or"),
                                                [sym("select"), [sym("f<"), sym("ck"), sym("rk")], 1, 0],
                                                [sym("select"), [sym("f<"), sym("rk"), sym("ck")], 1, 0]
                                            ],
                                            0
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("ta"),
                                                    sym("i64"),
                                                    [
                                                        sym("select"),
                                                        [sym("f-ord"), sym("ck"), sym("ck")],
                                                        [sym("f64->bits"), sym("ck")],
                                                        9223372036854775807
                                                    ]
                                                ],
                                                [
                                                    sym("tb"),
                                                    sym("i64"),
                                                    [
                                                        sym("select"),
                                                        [sym("f-ord"), sym("rk"), sym("rk")],
                                                        [sym("f64->bits"), sym("rk")],
                                                        9223372036854775807
                                                    ]
                                                ],
                                                [sym("cp"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 8]],
                                                [sym("rp"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pl")], 24]]
                                            ],
                                            [sym("set!"), sym("ta"), [sym("xor"), sym("ta"), [sym("shr"), [sym("sar"), sym("ta"), 63], 1]]],
                                            [sym("set!"), sym("tb"), [sym("xor"), sym("tb"), [sym("shr"), [sym("sar"), sym("tb"), 63], 1]]],
                                            [sym("set!"), sym("d"), [sym("select"), [sym("=="), sym("ta"), sym("tb")], 0, 1]],
                                            [sym("if"), [sym("<"), sym("ta"), sym("tb")], [sym("set!"), sym("d"), -1]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("d"), 0],
                                                [
                                                    sym("progn"),
                                                    [
                                                        sym("set!"),
                                                        sym("ta"),
                                                        [
                                                            sym("select"),
                                                            [sym("f-ord"), sym("cp"), sym("cp")],
                                                            [sym("f64->bits"), sym("cp")],
                                                            9223372036854775807
                                                        ]
                                                    ],
                                                    [
                                                        sym("set!"),
                                                        sym("tb"),
                                                        [
                                                            sym("select"),
                                                            [sym("f-ord"), sym("rp"), sym("rp")],
                                                            [sym("f64->bits"), sym("rp")],
                                                            9223372036854775807
                                                        ]
                                                    ],
                                                    [sym("set!"), sym("ta"), [sym("xor"), sym("ta"), [sym("shr"), [sym("sar"), sym("ta"), 63], 1]]],
                                                    [sym("set!"), sym("tb"), [sym("xor"), sym("tb"), [sym("shr"), [sym("sar"), sym("tb"), 63], 1]]],
                                                    [sym("set!"), sym("d"), [sym("select"), [sym("=="), sym("ta"), sym("tb")], 0, 1]],
                                                    [sym("if"), [sym("<"), sym("ta"), sym("tb")], [sym("set!"), sym("d"), -1]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("d"), 0],
                                                [
                                                    sym("progn"),
                                                    [sym("set!"), sym("ta"), [sym("f64->bits"), sym("ck")]],
                                                    [sym("set!"), sym("tb"), [sym("f64->bits"), sym("rk")]],
                                                    [sym("set!"), sym("d"), [sym("select"), [sym("=="), sym("ta"), sym("tb")], 0, 1]],
                                                    [sym("if"), [sym("<"), sym("ta"), sym("tb")], [sym("set!"), sym("d"), -1]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym("=="), sym("d"), 0],
                                                    [sym("<"), [sym("f64->bits"), sym("cp")], [sym("f64->bits"), sym("rp")]]
                                                ],
                                                [sym("set!"), sym("d"), -1]
                                            ],
                                            [
                                                sym("set!"),
                                                sym("pc"),
                                                [sym("select"), [sym("<"), sym("d"), 0], [sym("+"), sym("pl"), 16], sym("pl")]
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("pc"),
                                            [sym("select"), [sym("f<"), sym("ck"), sym("rk")], [sym("+"), sym("pl"), 16], sym("pl")]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("ck"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pc")], 0]]],
                                [sym("set!"), sym("d"), 1],
                                [
                                    sym("if"),
                                    [sym("f<"), sym("x"), sym("ck")],
                                    [sym("set!"), sym("d"), -1],
                                    [
                                        sym("if"),
                                        [sym("not"), [sym("f<"), sym("ck"), sym("x")]],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("ta"),
                                                    sym("i64"),
                                                    [
                                                        sym("select"),
                                                        [sym("f-ord"), sym("x"), sym("x")],
                                                        [sym("f64->bits"), sym("x")],
                                                        9223372036854775807
                                                    ]
                                                ],
                                                [
                                                    sym("tb"),
                                                    sym("i64"),
                                                    [
                                                        sym("select"),
                                                        [sym("f-ord"), sym("ck"), sym("ck")],
                                                        [sym("f64->bits"), sym("ck")],
                                                        9223372036854775807
                                                    ]
                                                ],
                                                [sym("cp"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pc")], 8]]
                                            ],
                                            [sym("set!"), sym("ta"), [sym("xor"), sym("ta"), [sym("shr"), [sym("sar"), sym("ta"), 63], 1]]],
                                            [sym("set!"), sym("tb"), [sym("xor"), sym("tb"), [sym("shr"), [sym("sar"), sym("tb"), 63], 1]]],
                                            [sym("set!"), sym("d"), [sym("select"), [sym("=="), sym("ta"), sym("tb")], 0, 1]],
                                            [sym("if"), [sym("<"), sym("ta"), sym("tb")], [sym("set!"), sym("d"), -1]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("d"), 0],
                                                [
                                                    sym("progn"),
                                                    [
                                                        sym("set!"),
                                                        sym("ta"),
                                                        [
                                                            sym("select"),
                                                            [sym("f-ord"), sym("y"), sym("y")],
                                                            [sym("f64->bits"), sym("y")],
                                                            9223372036854775807
                                                        ]
                                                    ],
                                                    [
                                                        sym("set!"),
                                                        sym("tb"),
                                                        [
                                                            sym("select"),
                                                            [sym("f-ord"), sym("cp"), sym("cp")],
                                                            [sym("f64->bits"), sym("cp")],
                                                            9223372036854775807
                                                        ]
                                                    ],
                                                    [sym("set!"), sym("ta"), [sym("xor"), sym("ta"), [sym("shr"), [sym("sar"), sym("ta"), 63], 1]]],
                                                    [sym("set!"), sym("tb"), [sym("xor"), sym("tb"), [sym("shr"), [sym("sar"), sym("tb"), 63], 1]]],
                                                    [sym("set!"), sym("d"), [sym("select"), [sym("=="), sym("ta"), sym("tb")], 0, 1]],
                                                    [sym("if"), [sym("<"), sym("ta"), sym("tb")], [sym("set!"), sym("d"), -1]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("d"), 0],
                                                [
                                                    sym("progn"),
                                                    [sym("set!"), sym("ta"), [sym("f64->bits"), sym("x")]],
                                                    [sym("set!"), sym("tb"), [sym("f64->bits"), sym("ck")]],
                                                    [sym("set!"), sym("d"), [sym("select"), [sym("=="), sym("ta"), sym("tb")], 0, 1]],
                                                    [sym("if"), [sym("<"), sym("ta"), sym("tb")], [sym("set!"), sym("d"), -1]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym("=="), sym("d"), 0],
                                                    [sym("<"), [sym("f64->bits"), sym("y")], [sym("f64->bits"), sym("cp")]]
                                                ],
                                                [sym("set!"), sym("d"), -1]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("d"), 0],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 0, sym("ck")],
                                        [
                                            sym("store"),
                                            sym("f64"),
                                            [sym("i64->ptr"), sym("pj")],
                                            8,
                                            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pc")], 8]
                                        ],
                                        [sym("set!"), sym("pj"), sym("pc")],
                                        [sym("set!"), sym("pl"), [sym("+"), [sym("+"), sym("pc"), sym("pc")], sym("dh")]]
                                    ],
                                    [sym("set!"), sym("pl"), sym("pe")]
                                ]
                            ]
                        ]
                    ],
                    [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 0, sym("x")],
                    [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 8, sym("y")],
                    [sym("set!"), sym("left"), [sym("-"), sym("left"), 1]],
                    [
                        sym("if"),
                        [sym(">="), sym("left"), 0],
                        [
                            sym("progn"),
                            [sym("set!"), sym("pe"), [sym("-"), sym("pe"), 16]],
                            [sym("set!"), sym("pj"), [sym("-"), 16, sym("dh")]],
                            [sym("set!"), sym("x"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pe")], 0]],
                            [sym("set!"), sym("y"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pe")], 8]],
                            [
                                sym("store"),
                                sym("f64"),
                                [sym("i64->ptr"), sym("pe")],
                                0,
                                [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], 0]
                            ],
                            [
                                sym("store"),
                                sym("f64"),
                                [sym("i64->ptr"), sym("pe")],
                                8,
                                [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], 8]
                            ],
                            [sym("set!"), sym("pl"), [sym("+"), sym("pj"), 16]]
                        ]
                    ]
                ],
                [sym("ret")]
            ]
        ]
    ]

# Beam merge kernels: keys and payloads into a beam block's result heap and candidate heap (min-heap sift).
# local
def xa_air_rt_w1d_beam_merge():
    return [
        [
            sym("routine"),
            "rt_w1d_beam_merge_run",
            [
                [sym("ws"), sym("i64")],
                [sym("ko"), sym("i64")],
                [sym("wi"), sym("i64")],
                [sym("io"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("b"), sym("i64")],
                [sym("wk"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("call-void"),
                "rt_w1d_beam_merge_core",
                sym("ws"),
                [sym("+"), [sym("+"), sym("ws"), 11], [sym("shl"), sym("ko"), 3]],
                [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], 3], 0],
                    0,
                    [sym("+"), [sym("+"), sym("wi"), 11], [sym("shl"), sym("io"), 2]]
                ],
                sym("io"),
                sym("cnt"),
                sym("b"),
                sym("wk")
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_w1d_beam_merge_core",
            [
                [sym("ws"), sym("i64")],
                [sym("kp"), sym("i64")],
                [sym("ip"), sym("i64")],
                [sym("io"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("b"), sym("i64")],
                [sym("wk"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 11]]],
                    [sym("k"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 0]]],
                    [sym("cn"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 8]]],
                    [sym("ccap"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 16]]],
                    [sym("rn"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 24]]],
                    [
                        sym("rb"),
                        sym("i64"),
                        [sym("+"), [sym("+"), sym("ws"), 11], [sym("shl"), [sym("+"), sym("b"), 4], 3]]
                    ],
                    [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("rb")]],
                    [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rb"), [sym("shl"), sym("k"), 4]]]],
                    [sym("nk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], 3]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("rn"), 0], [sym(">"), sym("rn"), sym("k")]],
                    [sym("set!"), sym("rn"), sym("k")]
                ],
                [sym("if"), [sym("<="), sym("k"), 0], [sym("set!"), sym("i"), sym("cnt")]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [
                        sym("let"),
                        [[sym("kr"), sym("f64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("kp")], sym("i"), 8, 0]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("rn"), sym("k")],
                                [sym("f<"), sym("kr"), [sym("load"), sym("f64"), sym("rp"), 0]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("key"),
                                        sym("f64"),
                                        [sym("if"), [sym("f=="), sym("kr"), sym("kr")], sym("kr"), [sym("bits->f64"), 9218868437227405312]]
                                    ],
                                    [
                                        sym("p"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("ip"), 0],
                                            [sym("+"), sym("io"), sym("i")],
                                            [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("ip")], sym("i"), 4, 0]]
                                        ]
                                    ],
                                    [sym("pf"), sym("f64"), [sym("i64->f64"), sym("p")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("cn"), sym("ccap")],
                                    [
                                        sym("let"),
                                        [[sym("j"), sym("i64"), sym("cn")], [sym("go"), sym("i64"), 1]],
                                        [
                                            sym("while"),
                                            [sym("and"), [sym("!="), sym("go"), 0], [sym(">"), sym("j"), 0]],
                                            [
                                                sym("let"),
                                                [[sym("pj"), sym("i64"), [sym("shr"), [sym("-"), sym("j"), 1], 1]]],
                                                [
                                                    sym("if"),
                                                    [sym("f>"), [sym("loadx"), sym("f64"), sym("cp"), sym("pj"), 16, 0], sym("key")],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("storex"),
                                                            sym("f64"),
                                                            sym("cp"),
                                                            sym("j"),
                                                            16,
                                                            0,
                                                            [sym("loadx"), sym("f64"), sym("cp"), sym("pj"), 16, 0]
                                                        ],
                                                        [
                                                            sym("storex"),
                                                            sym("f64"),
                                                            sym("cp"),
                                                            sym("j"),
                                                            16,
                                                            8,
                                                            [sym("loadx"), sym("f64"), sym("cp"), sym("pj"), 16, 8]
                                                        ],
                                                        [sym("set!"), sym("j"), sym("pj")]
                                                    ],
                                                    [sym("set!"), sym("go"), 0]
                                                ]
                                            ]
                                        ],
                                        [sym("storex"), sym("f64"), sym("cp"), sym("j"), 16, 0, sym("key")],
                                        [sym("storex"), sym("f64"), sym("cp"), sym("j"), 16, 8, sym("pf")],
                                        [sym("set!"), sym("cn"), [sym("+"), sym("cn"), 1]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("=="), sym("nk"), 0],
                                        [
                                            sym("=="),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("wk"), 11]], sym("p"), 1, 0]
                                            ],
                                            0
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("rn"), sym("k")],
                                        [
                                            sym("let"),
                                            [[sym("j"), sym("i64"), sym("rn")], [sym("go"), sym("i64"), 1]],
                                            [
                                                sym("while"),
                                                [sym("and"), [sym("!="), sym("go"), 0], [sym(">"), sym("j"), 0]],
                                                [
                                                    sym("let"),
                                                    [[sym("pj"), sym("i64"), [sym("shr"), [sym("-"), sym("j"), 1], 1]]],
                                                    [
                                                        sym("if"),
                                                        [sym("f<"), [sym("loadx"), sym("f64"), sym("rp"), sym("pj"), 16, 0], sym("key")],
                                                        [
                                                            sym("progn"),
                                                            [
                                                                sym("storex"),
                                                                sym("f64"),
                                                                sym("rp"),
                                                                sym("j"),
                                                                16,
                                                                0,
                                                                [sym("loadx"), sym("f64"), sym("rp"), sym("pj"), 16, 0]
                                                            ],
                                                            [
                                                                sym("storex"),
                                                                sym("f64"),
                                                                sym("rp"),
                                                                sym("j"),
                                                                16,
                                                                8,
                                                                [sym("loadx"), sym("f64"), sym("rp"), sym("pj"), 16, 8]
                                                            ],
                                                            [sym("set!"), sym("j"), sym("pj")]
                                                        ],
                                                        [sym("set!"), sym("go"), 0]
                                                    ]
                                                ]
                                            ],
                                            [sym("storex"), sym("f64"), sym("rp"), sym("j"), 16, 0, sym("key")],
                                            [sym("storex"), sym("f64"), sym("rp"), sym("j"), 16, 8, sym("pf")],
                                            [sym("set!"), sym("rn"), [sym("+"), sym("rn"), 1]]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("j"), sym("i64"), 0], [sym("go"), sym("i64"), 1]],
                                            [
                                                sym("while"),
                                                [sym("!="), sym("go"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("l"), sym("i64"), [sym("+"), [sym("shl"), sym("j"), 1], 1]]],
                                                    [
                                                        sym("if"),
                                                        [sym(">="), sym("l"), sym("k")],
                                                        [sym("set!"), sym("go"), 0],
                                                        [
                                                            sym("let*"),
                                                            [
                                                                [
                                                                    sym("c"),
                                                                    sym("i64"),
                                                                    [
                                                                        sym("if"),
                                                                        [sym("<"), [sym("+"), sym("l"), 1], sym("k")],
                                                                        [
                                                                            sym("select"),
                                                                            [
                                                                                sym("f>"),
                                                                                [sym("loadx"), sym("f64"), sym("rp"), [sym("+"), sym("l"), 1], 16, 0],
                                                                                [sym("loadx"), sym("f64"), sym("rp"), sym("l"), 16, 0]
                                                                            ],
                                                                            [sym("+"), sym("l"), 1],
                                                                            sym("l")
                                                                        ],
                                                                        sym("l")
                                                                    ]
                                                                ],
                                                                [sym("ck"), sym("f64"), [sym("loadx"), sym("f64"), sym("rp"), sym("c"), 16, 0]]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("f>"), sym("ck"), sym("key")],
                                                                [
                                                                    sym("progn"),
                                                                    [sym("storex"), sym("f64"), sym("rp"), sym("j"), 16, 0, sym("ck")],
                                                                    [
                                                                        sym("storex"),
                                                                        sym("f64"),
                                                                        sym("rp"),
                                                                        sym("j"),
                                                                        16,
                                                                        8,
                                                                        [sym("loadx"), sym("f64"), sym("rp"), sym("c"), 16, 8]
                                                                    ],
                                                                    [sym("set!"), sym("j"), sym("c")]
                                                                ],
                                                                [sym("set!"), sym("go"), 0]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("storex"), sym("f64"), sym("rp"), sym("j"), 16, 0, sym("key")],
                                            [sym("storex"), sym("f64"), sym("rp"), sym("j"), 16, 8, sym("pf")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("storex"), sym("f64"), sym("sp"), sym("b"), 8, 8, [sym("i64->f64"), sym("cn")]],
                [sym("storex"), sym("f64"), sym("sp"), sym("b"), 8, 24, [sym("i64->f64"), sym("rn")]],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_heap_down_min",
            [
                [sym("h"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("i"), sym("i64")],
                [sym("key"), sym("f64")],
                [sym("pay"), sym("f64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("h")]],
                    [sym("j"), sym("i64"), sym("i")],
                    [sym("go"), sym("i64"), 1]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("go"), 0],
                    [
                        sym("let"),
                        [[sym("l"), sym("i64"), [sym("+"), [sym("shl"), sym("j"), 1], 1]]],
                        [
                            sym("if"),
                            [sym(">="), sym("l"), sym("n")],
                            [sym("set!"), sym("go"), 0],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("c"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("<"), [sym("+"), sym("l"), 1], sym("n")],
                                            [
                                                sym("select"),
                                                [
                                                    sym("f<"),
                                                    [sym("loadx"), sym("f64"), sym("hp"), [sym("+"), sym("l"), 1], 16, 0],
                                                    [sym("loadx"), sym("f64"), sym("hp"), sym("l"), 16, 0]
                                                ],
                                                [sym("+"), sym("l"), 1],
                                                sym("l")
                                            ],
                                            sym("l")
                                        ]
                                    ],
                                    [sym("ck"), sym("f64"), [sym("loadx"), sym("f64"), sym("hp"), sym("c"), 16, 0]]
                                ],
                                [
                                    sym("if"),
                                    [sym("f<"), sym("ck"), sym("key")],
                                    [
                                        sym("progn"),
                                        [sym("storex"), sym("f64"), sym("hp"), sym("j"), 16, 0, sym("ck")],
                                        [
                                            sym("storex"),
                                            sym("f64"),
                                            sym("hp"),
                                            sym("j"),
                                            16,
                                            8,
                                            [sym("loadx"), sym("f64"), sym("hp"), sym("c"), 16, 8]
                                        ],
                                        [sym("set!"), sym("j"), sym("c")]
                                    ],
                                    [sym("set!"), sym("go"), 0]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("storex"), sym("f64"), sym("hp"), sym("j"), 16, 0, sym("key")],
                [sym("storex"), sym("f64"), sym("hp"), sym("j"), 16, 8, sym("pay")],
                [sym("ret")]
            ]
        ]
    ]

# Beam-block argument checks and in-place runners.
# local
def xa_air_rt_w1d_beam_run():
    return [
        [
            sym("routine"),
            "rt_w1d_f64v_copy",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], 3]],
                    [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("n"), 3]]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), sym("p")],
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 5]],
                    sym("totb")
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("p")],
                    0,
                    [sym("or"), [sym("shl"), sym("totb"), 8], 56]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_f64v_inplace",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("!="), [sym("and"), sym("ws"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5], 248], 56]
                    ],
                    [sym("ret"), 0]
                ],
                [sym("ret"), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("ws"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_beam_reset_chk",
            [
                [sym("s"), sym("val")],
                [sym("beam_v"), sym("val")],
                [sym("k_v"), sym("val")],
                [sym("a_v"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("beam_v")]],
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("k_v")]],
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("a_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("ws"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5], 248], 56]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f64v", sym("ws")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), sym("wb"), [sym("or"), sym("wk"), sym("wa")]], 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 3]],
                        [sym("b"), sym("i64"), [sym("sar"), sym("wb"), 3]],
                        [sym("k"), sym("i64"), [sym("sar"), sym("wk"), 3]],
                        [sym("a"), sym("i64"), [sym("sar"), sym("wa"), 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("b"), 0],
                            [sym("<"), sym("k"), 0],
                            [sym("<"), sym("a"), 0],
                            [sym(">"), sym("b"), sym("n")],
                            [sym(">"), sym("k"), sym("n")],
                            [sym(">"), sym("a"), sym("n")],
                            [
                                sym(">"),
                                [sym("+"), [sym("+"), sym("b"), 4], [sym("shl"), [sym("+"), sym("k"), sym("a")], 1]],
                                sym("n")
                            ]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("k"), 1]]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_beam_reset_run",
            [[sym("ws"), sym("i64")], [sym("b"), sym("i64")], [sym("k"), sym("i64")], [sym("a"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 11]]],
                    [
                        sym("p"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("ws"), 11], [sym("shl"), [sym("+"), sym("b"), 4], 3]]]
                    ],
                    [sym("big"), sym("f64"), [sym("f"), 1.0e+300]],
                    [sym("neg"), sym("f64"), [sym("f"), -1.0]],
                    [sym("i"), sym("i64"), 0]
                ],
                [sym("storex"), sym("f64"), sym("sp"), sym("b"), 8, 0, [sym("i64->f64"), sym("k")]],
                [sym("storex"), sym("f64"), sym("sp"), sym("b"), 8, 8, [sym("f"), 0.0]],
                [sym("storex"), sym("f64"), sym("sp"), sym("b"), 8, 16, [sym("i64->f64"), sym("a")]],
                [sym("storex"), sym("f64"), sym("sp"), sym("b"), 8, 24, [sym("f"), 0.0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("k")],
                    [sym("store"), sym("f64"), sym("p"), 0, sym("big")],
                    [sym("store"), sym("f64"), sym("p"), 8, sym("neg")],
                    [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 16]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_beam_merge_chk",
            [
                [sym("s"), sym("val")],
                [sym("ko_v"), sym("val")],
                [sym("ids"), sym("val")],
                [sym("io_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("beam_v"), sym("val")],
                [sym("skip"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("ids")]],
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("skip")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("ko_v")]],
                    [sym("wio"), sym("i64"), [sym("val->i64"), sym("io_v")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("cnt_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wi"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], -5], 248], 184]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_i32v", sym("wi")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wk"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], -5], 248], 248]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_u8v", sym("wk")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), sym("wo"), [sym("or"), sym("wio"), sym("wc")]], 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], 3]],
                        [sym("ni"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], 3]],
                        [sym("nk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], 3]],
                        [sym("ko"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("io"), sym("i64"), [sym("sar"), sym("wio"), 3]],
                        [sym("cnt"), sym("i64"), [sym("sar"), sym("wc"), 3]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("ko"), 0],
                            [sym("<"), sym("io"), 0],
                            [sym("<"), sym("cnt"), 0],
                            [sym(">"), sym("ko"), sym("n")],
                            [sym(">"), sym("cnt"), sym("n")],
                            [sym(">"), [sym("+"), sym("ko"), sym("cnt")], sym("n")],
                            [
                                sym("and"),
                                [sym(">"), sym("ni"), 0],
                                [
                                    sym("or"),
                                    [sym(">"), sym("io"), sym("ni")],
                                    [sym(">"), [sym("+"), sym("io"), sym("cnt")], sym("ni")]
                                ]
                            ],
                            [
                                sym("and"),
                                [sym("=="), sym("ni"), 0],
                                [
                                    sym("or"),
                                    [sym(">"), sym("io"), 4503599627370496],
                                    [sym(">"), [sym("+"), sym("io"), sym("cnt")], 4503599627370496]
                                ]
                            ]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("nk"), 0],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("cnt")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("p"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("ni"), 0],
                                            [sym("+"), sym("io"), sym("i")],
                                            [
                                                sym("sext"),
                                                sym("i64"),
                                                [
                                                    sym("loadx"),
                                                    sym("i32"),
                                                    [sym("i64->ptr"), [sym("+"), sym("wi"), 11]],
                                                    [sym("+"), sym("io"), sym("i")],
                                                    4,
                                                    0
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("<"), sym("p"), 0], [sym(">="), sym("p"), sym("nk")]],
                                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("cnt"), 1]]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_beam_pop_run",
            [[sym("ws"), sym("i64")], [sym("b"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 11]]],
                    [sym("k"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 0]]],
                    [sym("cn"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 8]]],
                    [
                        sym("cb"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("+"), sym("ws"), 11],
                            [sym("shl"), [sym("+"), [sym("+"), sym("b"), 4], [sym("shl"), sym("k"), 1]], 3]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("cn"), 0],
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("-"), sym("cn"), 1]]],
                        [sym("storex"), sym("f64"), sym("sp"), sym("b"), 8, 8, [sym("i64->f64"), sym("m")]],
                        [
                            sym("call-void"),
                            "rt_w1d_heap_down_min",
                            sym("cb"),
                            sym("m"),
                            0,
                            [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("cb")], sym("m"), 16, 0],
                            [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("cb")], sym("m"), 16, 8]
                        ]
                    ]
                ],
                [sym("ret")]
            ]
        ]
    ]

# The f64 beam-block routine bundle.
# local
def xa_air_rt_w1d_beam():
    return xa_air_rt_w1d_concat([
        xa_air_rt_w1d_beam_core(),
        xa_air_rt_w1d_beam_merge(),
        xa_air_rt_w1d_beam_run(),
        xa_air_rt_w1d_beam_sort(),
        xa_air_rt_w1d_beam_pub(),
        xa_air_rt_w1d_beam_step(),
        xa_air_rt_w1d_beam_search_routines(),
        xa_air_rt_w1d_code_scan_routines()
    ])

# Public export assembling all Wave 1 Data Alien-S v2 routine groups for AIR runtime lowering.
def xa_air_rt_w1d_routines():
    __th_1 = xa_air_rt_w1d_helper_routines()
    __th_2 = xa_append_fast(xa_air_rt_w1d_map_routines(), __th_1)
    __th_3 = xa_append_fast(xa_air_rt_w1d_slice_routines(), __th_2)
    __th_4 = xa_append_fast(xa_air_rt_w1d_vec_make_routines(), __th_3)
    __th_5 = xa_append_fast(xa_air_rt_w1d_strbuf_freeze_routines(), __th_4)
    __th_6 = xa_append_fast(xa_air_rt_w1d_pvec_routines(), __th_5)
    __th_7 = xa_append_fast(xa_air_rt_w1d_u8_2d_routines(), __th_6)
    __th_8 = xa_append_fast(xa_air_rt_w1d_x64_simd_routines(), __th_7)
    __th_9 = xa_append_fast(xa_air_rt_w1d_bytes_routines(), __th_8)
    __th_10 = xa_append_fast(xa_air_rt_w1d_html_scan_routines(), __th_9)
    __th_11 = xa_append_fast(xa_air_rt_w1d_beam(), __th_10)
    __th_12 = xa_append_fast(xa_air_rt_w1d_rng(), __th_11)
    __th_13 = xa_append_fast(xa_air_rt_w1d_crypto_routines(), __th_12)
    __th_14 = xa_append_fast(xa_air_rt_w1d_poly_routines(), __th_13)
    __th_15 = xa_append_fast(xa_air_rt_w1d_aead_routines(), __th_14)
    return xa_append_fast(
        xa_append_fast(
            xa_air_rt_w1d_blake2b_routines(),
            xa_append_fast(
                xa_air_rt_w1d_hmac_routines(),
                xa_append_fast(
                    xa_air_rt_w1d_sha1_routines(),
                    xa_append_fast(
                        xa_air_rt_w1d_modexp_routines(),
                        xa_append_fast(xa_air_rt_w1d_siv_routines(), xa_air_rt_w1d_zc_crypto_routines())
                    )
                )
            )
        ),
        __th_15
    )

