# [Alien pure view (python) | 107 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Emit `dst = SubWord(src)` for a 32-bit word: broadcast it to all four columns so ShiftRows is the identity, then
# AESE against the zero key in v6 (clobbers v7).
# local
def xa_a64ae_subword(acc, dst, src):
    __th_1 = acc
    __th_2 = cons([sym("v-dup-gpr"), sym("s4"), 7, src], __th_1)
    __th_3 = cons([sym("v-aese"), 7, 6], __th_2)
    return cons([sym("v-umov-s"), dst, 7, 0], __th_3)

# Store 32-bit words from registers `regs` to consecutive `[sp + off]` slots.
# local
def xa_a64ae_store_words(acc, regs, off):
    if (regs is None):
        return acc
    else:
        return xa_a64ae_store_words(cons([sym("str-w"), head(regs), 31, off], acc), tail(regs), (off + 4))

# Load 32-bit words from `[base + off]` into registers `regs`.
# local
def xa_a64ae_load_words(acc, regs, base, off):
    if (regs is None):
        return acc
    else:
        return xa_a64ae_load_words(cons([sym("ldr-w"), head(regs), base, off], acc), tail(regs), base, (off + 4))

# Apply the FIPS 197 prefix chain `w[0] ^= t; w[i] ^= w[i-1]` over registers `regs`.
# local
def xa_a64ae_chain(acc, prev, regs):
    if (regs is None):
        return acc
    else:
        return xa_a64ae_chain(cons([sym("eor-r"), head(regs), head(regs), prev], acc), head(regs), tail(regs))

# Emit one expansion step: `t` = SubWord(`src`) (rotated with rcon when `rcon` > 0), chain over `regs`, store at
# `[sp + off]` (uses x9, x10).
# local
def xa_a64ae_exp_step(acc, src, rcon, regs, off):
    a0 = xa_a64ae_subword(acc, 9, src)
    a1 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                cons([sym("eor-r"), 9, 9, 10], __th_3)
                        )(cons([sym("movz"), 10, rcon, 0], __th_2))
                )(cons([sym("ror-i32"), 9, 9, 8], __th_1))
        )(a0)
        if (rcon > 0)
        else a0
    )
    return xa_a64ae_store_words(xa_a64ae_chain(a1, 9, regs), regs, off)

# AES-128 schedule rounds from words x1..x4 into `[sp + off]`.
# local
def xa_a64ae_exp128_loop(acc, rcons, off):
    if (rcons is None):
        return acc
    else:
        return xa_a64ae_exp128_loop(xa_a64ae_exp_step(acc, 4, head(rcons), [1, 2, 3, 4], off), tail(rcons), (off + 16))

# AES-256 schedule rounds from words x1..x8: even keys from SubWord(RotWord(w7)) + rcon, odd keys from SubWord(w3).
# local
def xa_a64ae_exp256_loop(acc, rcons, off):
    a1 = xa_a64ae_exp_step(acc, 8, head(rcons), [1, 2, 3, 4], off)
    if (tail(rcons) is None):
        return a1
    else:
        return xa_a64ae_exp256_loop(xa_a64ae_exp_step(a1, 4, 0, [5, 6, 7, 8], (off + 16)), tail(rcons), (off + 32))

# Load round keys rk[i..nr] from `[sp + 16 * i]` into v(16 + i).
# local
def xa_a64ae_load_keys(acc, i, nr):
    if (i > nr):
        return acc
    else:
        return xa_a64ae_load_keys(cons([sym("ldr-q"), (16 + i), 31, (16 * i)], acc), (i + 1), nr)

# Expand the AES key at `[x11]` (`nr` = 10: 16 bytes, 14: 32 bytes) into `[sp + 0..]` and v16..v(16 + nr).
# Clobbers x1..x10, v6 and v7.
# local
def xa_a64ae_expand(acc, nr):
    a0 = cons([sym("v-movi0"), 6], acc)
    return xa_a64ae_load_keys((
        xa_a64ae_exp256_loop(xa_a64ae_store_words(xa_a64ae_load_words(a0, [1, 2, 3, 4, 5, 6, 7, 8], 11, 0), [1, 2, 3, 4, 5, 6, 7, 8], 0), [1, 2, 4, 8, 16, 32, 64], 32)
        if al_num_eq(nr, 14)
        else xa_a64ae_exp128_loop(xa_a64ae_store_words(xa_a64ae_load_words(a0, [1, 2, 3, 4], 11, 0), [1, 2, 3, 4], 0), [1, 2, 4, 8, 16, 32, 64, 128, 27, 54], 16)
    ), 0, nr)

# Apply AES rounds r..nr to block register `b` (AESE + AESMC pairs, final AESE + EOR with rk[nr]).
# local
def xa_a64ae_enc1_loop(acc, b, r, nr):
    if al_num_eq(r, (nr - 1)):
        return cons([sym("v-eor"), b, b, (16 + nr)], cons([sym("v-aese"), b, (16 + r)], acc))
    else:
        return xa_a64ae_enc1_loop(cons([sym("v-aesmc"), b, b], cons([sym("v-aese"), b, (16 + r)], acc)), b, (r + 1), nr)

# Encrypt block register `b` in place with `nr` rounds.
# local
def xa_a64ae_enc1(acc, b, nr):
    return xa_a64ae_enc1_loop(acc, b, 0, nr)

# Emit one round across v0..v3, keeping each AESE/AESMC pair adjacent except in the final round.
# local
def xa_a64ae_round4(acc, r, nr, b):
    if al_num_eq(b, 4):
        return acc
    else:
        return xa_a64ae_round4(cons(
            ([sym("v-eor"), b, b, (16 + nr)] if al_num_eq(r, (nr - 1)) else [sym("v-aesmc"), b, b]),
            cons([sym("v-aese"), b, (16 + r)], acc)
        ), r, nr, (b + 1))

# Emit rounds in [r, end) of the four independent counter blocks.
# local
def xa_a64ae_enc4(acc, r, end, nr):
    if al_num_eq(r, end):
        return acc
    else:
        return xa_a64ae_enc4(xa_a64ae_round4(acc, r, nr, 0), (r + 1), end, nr)

# Emit one carry-less product, initializing or XORing into its accumulator. v31 is the temporary for accumulation.
# local
def xa_a64ae_product(acc, op, dst, a, h, first):
    if al_truthy(first):
        return cons([op, dst, a, h], acc)
    else:
        __th_1 = acc
        __th_2 = cons([op, 31, a, h], __th_1)
        return cons([sym("v-eor"), dst, dst, 31], __th_2)

# Accumulate a Karatsuba product in v4/v5/v6. The cross term is reconstructed once after all products are summed.
# Clobbers `a` and v31; PMULL reduces four half-products to three using (a.lo ^ a.hi) * (h.lo ^ h.hi).
# local
def xa_a64ae_mul(acc, a, h, first):
    a0 = xa_a64ae_product(acc, sym("v-pmull"), 4, a, h, first)
    a1 = xa_a64ae_product(a0, sym("v-pmull2"), 5, a, h, first)
    return xa_a64ae_product((
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    cons([sym("v-eor"), 31, 31, h], __th_4)
                            )(cons([sym("v-ext"), 31, h, h, 8], __th_3))
                    )(cons([sym("v-eor"), a, a, 31], __th_2))
            )(cons([sym("v-ext"), 31, a, a, 8], __th_1))
    )(a1), sym("v-pmull"), 6, a, 31, first)

# Recover the middle term and fold word 3 then word 2 by 0x87 (v15) to reduce to 128 bits.
# local
def xa_a64ae_reduce(acc, out):
    __th_1 = acc
    __th_2 = cons([sym("v-eor"), 6, 6, 4], __th_1)
    __th_3 = cons([sym("v-eor"), 6, 6, 5], __th_2)
    __th_4 = cons([sym("v-ext"), 7, 4, 5, 8], __th_3)
    __th_5 = cons([sym("v-eor"), 6, 6, 7], __th_4)
    __th_6 = cons([sym("v-pmull2"), 7, 5, 15], __th_5)
    __th_7 = cons([sym("v-eor"), 6, 6, 7], __th_6)
    __th_8 = cons([sym("v-pmull2"), 7, 6, 15], __th_7)
    __th_9 = cons([sym("v-zip1-d"), out, 4, 6], __th_8)
    return cons([sym("v-eor"), out, out, 7], __th_9)

# GHASH one raw block in v0 into X (v8): X = (X ^ rbit(v0)) * H.
# local
def xa_a64ae_hash1(acc):
    return xa_a64ae_reduce(xa_a64ae_mul((
        lambda __th_1:
            (lambda __th_2: cons([sym("v-eor"), 0, 0, 8], __th_2))(cons([sym("v-rbit"), 0, 0], __th_1))
    )(acc), 0, 11, True), 8)

# GHASH four blocks at [ptr]: (X ^ C0) * H^4 ^ C1 * H^3 ^ C2 * H^2 ^ C3 * H, followed by one reduction.
# In the stitched seal loop, emit an AES round before each product and before the reduction of the previous batch.
# local
def xa_a64ae_hash4(acc, ptr, i, nr):
    a0 = (xa_a64ae_round4(acc, i, nr, 0) if (nr > 0) else acc)
    if al_num_eq(i, 4):
        return xa_a64ae_reduce(a0, 8)
    else:
        a1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        cons([sym("v-rbit"), 7, 7], __th_2)
                )(cons([sym("ldr-q"), 7, ptr, (16 * i)], __th_1))
        )(a0)
        a2 = (cons([sym("v-eor"), 7, 7, 8], a1) if al_num_eq(i, 0) else a1)
        return xa_a64ae_hash4(xa_a64ae_mul(a2, 7, (14 - i), al_bool(al_num_eq(i, 0))), ptr, (i + 1), nr)

# Copy `cnt` (1..15) bytes from `[src]` into the zeroed `[sp + 240]` block and load it into v0. The up-counting
# frame index x16 = 240 + i < 240 + cnt bounds every stack store to the block (clobbers `src`, `cnt`, x16, x17).
# local
def xa_a64ae_partial(acc, lbl, src, cnt):
    __th_1 = acc
    __th_2 = cons([sym("str-x"), 31, 31, 240], __th_1)
    __th_3 = cons([sym("str-x"), 31, 31, 248], __th_2)
    __th_4 = cons([sym("movz"), 16, 240, 0], __th_3)
    __th_5 = cons([sym("sub-i"), src, src, 240], __th_4)
    __th_6 = cons([sym("add-i"), cnt, cnt, 240], __th_5)
    __th_7 = cons([sym("lbl"), lbl], __th_6)
    __th_8 = cons([sym("ldr-rb"), 17, src, 16, 0], __th_7)
    __th_9 = cons([sym("str-rb"), 17, 31, 16, 0], __th_8)
    __th_10 = cons([sym("add-i"), 16, 16, 1], __th_9)
    __th_11 = cons([sym("cmp-r"), 16, cnt], __th_10)
    __th_12 = cons([sym("bcond"), "lo", lbl], __th_11)
    return cons([sym("ldr-q"), 0, 31, 240], __th_12)

# GHASH `len` bytes at `[ptr]` (4-block aggregated, then 1-block, then zero-padded partial) into X; label prefix
# `p` must be unique per call site. Clobbers `ptr` and `len` (the partial-block copy leaves them biased, not at
# the buffer end), so callers reload them before reuse.
# local
def xa_a64ae_hash_buf(acc, p, ptr, len_2):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            cons([sym("bcond"), "lo", (p + "1")], __th_3)
                    )(cons([sym("cmp-i"), len_2, 64], __th_2))
            )(cons([sym("lbl"), (p + "4")], __th_1))
    )(acc)
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            cons([sym("sub-i"), len_2, len_2, 16], __th_9)
                                                                    )(cons([sym("add-i"), ptr, ptr, 16], __th_8))
                                                            )(cons([sym("ldr-q"), 0, ptr, 0], __th_7))
                                                    )(cons([sym("bcond"), "lo", (p + "r")], __th_6))
                                            )(cons([sym("cmp-i"), len_2, 16], __th_5))
                                    )(cons([sym("lbl"), (p + "1")], __th_4))
                            )(cons([sym("b"), (p + "4")], __th_3))
                    )(cons([sym("sub-i"), len_2, len_2, 64], __th_2))
            )(cons([sym("add-i"), ptr, ptr, 64], __th_1))
    )(xa_a64ae_hash4(a0, ptr, 0, 0))
    a2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            cons([sym("cbz"), len_2, (p + "d")], __th_3)
                    )(cons([sym("lbl"), (p + "r")], __th_2))
            )(cons([sym("b"), (p + "1")], __th_1))
    )(xa_a64ae_hash1(a1))
    return cons([sym("lbl"), (p + "d")], xa_a64ae_hash1(xa_a64ae_partial(a2, (p + "c"), ptr, len_2)))

# Advance the CTR state and write the next big-endian counter block into `b`.
# local
def xa_a64ae_ctr_next(acc, b):
    __th_1 = acc
    __th_2 = cons([sym("v-add"), sym("s4"), 9, 9, 10], __th_1)
    return cons([sym("v-rev32"), b, 9], __th_2)

# Load round keys rk[i..nr] from `[base + off + 16*i]` into v(16 + i).
# local
def xa_a64ae_load_keys_base(acc, base, off, i, nr):
    if (i > nr):
        return acc
    else:
        return xa_a64ae_load_keys_base(cons([sym("ldr-q"), (16 + i), base, (off + (16 * i))], acc), base, off, (i + 1), nr)

# Store round keys v(16 + i)..v(16 + nr) into `[base + off + 16*i]`.
# local
def xa_a64ae_store_keys_base(acc, base, off, i, nr):
    if (i > nr):
        return acc
    else:
        return xa_a64ae_store_keys_base(cons([sym("str-q"), (16 + i), base, (off + (16 * i))], acc), base, off, (i + 1), nr)

# Emit the leaf prologue: frame, d8..d15 saves, ctx in x15.
# Supports expanded schedule cache via ctx[88]=cep, ctx[96]=cmode (2=HIT: load rk[0..nr] & H^1..H^4 from cep;
# 1=FILL: expand rk[0..nr] & H^1..H^4 and save into [cep+64] / [cep+304]; 0=uncached).
# local
def xa_a64ae_gcm_prologue(acc, nr, p):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    cons([sym("bcond"), "ne", (p + "_kexp")], __th_12)
                                                                                            )(cons([sym("cmp-i"), 12, 2], __th_11))
                                                                                    )(cons([sym("ldr-x"), 12, 15, 96], __th_10))
                                                                            )(cons([sym("ldr-x"), 11, 15, 88], __th_9))
                                                                    )(cons([sym("v-dup-gpr"), sym("d2"), 15, 9], __th_8))
                                                            )(cons([sym("movz"), 9, 135, 0], __th_7))
                                                    )(cons([sym("mov-rr"), 15, 0], __th_6))
                                            )(cons([sym("stp-d-off"), 14, 15, 31, 42], __th_5))
                                    )(cons([sym("stp-d-off"), 12, 13, 31, 40], __th_4))
                            )(cons([sym("stp-d-off"), 10, 11, 31, 38], __th_3))
                    )(cons([sym("stp-d-off"), 8, 9, 31, 36], __th_2))
            )(cons([sym("sub-i"), 31, 31, 352], __th_1))
    )(acc)
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            cons([sym("ldr-x"), 11, 15, 0], __th_7)
                                                    )(cons([sym("lbl"), (p + "_kexp")], __th_6))
                                            )(cons([sym("b"), (p + "_kdone")], __th_5))
                                    )(cons([sym("ldr-q"), 14, 11, 352], __th_4))
                            )(cons([sym("ldr-q"), 13, 11, 336], __th_3))
                    )(cons([sym("ldr-q"), 12, 11, 320], __th_2))
            )(cons([sym("ldr-q"), 11, 11, 304], __th_1))
    )(xa_a64ae_load_keys_base(a0, 11, 64, 0, nr))
    a2 = (
        lambda __th_1:
            (lambda __th_2: cons([sym("v-mov"), 0, 11], __th_2))(cons([sym("v-rbit"), 11, 0], __th_1))
    )(xa_a64ae_enc1(cons([sym("v-movi0"), 0], xa_a64ae_expand(a1, nr)), 0, nr))
    a3 = xa_a64ae_reduce(xa_a64ae_mul(a2, 0, 11, True), 12)
    a4 = xa_a64ae_reduce(xa_a64ae_mul(cons([sym("v-mov"), 0, 12], a3), 0, 11, True), 13)
    a5 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    cons([sym("bcond"), "ne", (p + "_kdone")], __th_4)
                            )(cons([sym("cmp-i"), 12, 1], __th_3))
                    )(cons([sym("ldr-x"), 12, 15, 96], __th_2))
            )(cons([sym("ldr-x"), 11, 15, 88], __th_1))
    )(xa_a64ae_reduce(xa_a64ae_mul(cons([sym("v-mov"), 0, 13], a4), 0, 11, True), 14))
    a6 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            cons([sym("lbl"), (p + "_kdone")], __th_5)
                                    )(cons([sym("str-q"), 14, 11, 352], __th_4))
                            )(cons([sym("str-q"), 13, 11, 336], __th_3))
                    )(cons([sym("str-q"), 12, 11, 320], __th_2))
            )(cons([sym("str-q"), 11, 11, 304], __th_1))
    )(xa_a64ae_store_keys_base(a5, 11, 64, 0, nr))
    return a6

# Compute J0 in big-endian byte order into v9 (12-byte fast path or SP 800-38D §7.1 GHASH over arbitrary IV).
# Keeps x15 = ctx and v11..v15 intact; uses [sp + 240..255] scratch.
# local
def xa_a64ae_gcm_j0(acc, p):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    cons([sym("v-movi0"), 8], __th_14)
                                                                                                            )(cons([sym("lbl"), (p + "_j0_iv")], __th_13))
                                                                                                    )(cons([sym("b"), (p + "_j0_done")], __th_12))
                                                                                            )(cons([sym("ldr-q"), 9, 31, 240], __th_11))
                                                                                    )(cons([sym("str-w"), 12, 31, 252], __th_10))
                                                                            )(cons([sym("movz"), 12, 256, 1], __th_9))
                                                                    )(cons([sym("str-w"), 11, 31, 248], __th_8))
                                                            )(cons([sym("str-x"), 10, 31, 240], __th_7))
                                                    )(cons([sym("ldr-w"), 11, 2, 8], __th_6))
                                            )(cons([sym("ldr-x"), 10, 2, 0], __th_5))
                                    )(cons([sym("bcond"), "ne", (p + "_j0_iv")], __th_4))
                            )(cons([sym("cmp-i"), 3, 12], __th_3))
                    )(cons([sym("ldr-x"), 3, 15, 80], __th_2))
            )(cons([sym("ldr-x"), 2, 15, 8], __th_1))
    )(acc)
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    cons([sym("ldr-q"), 0, 31, 240], __th_6)
                                            )(cons([sym("str-x"), 14, 31, 248], __th_5))
                                    )(cons([sym("rev"), 14, 14], __th_4))
                            )(cons([sym("ubfm"), 14, 14, 61, 60], __th_3))
                    )(cons([sym("ldr-x"), 14, 15, 80], __th_2))
            )(cons([sym("str-x"), 31, 31, 240], __th_1))
    )(xa_a64ae_hash_buf(a0, (p + "_iv"), 2, 3))
    __th_1 = xa_a64ae_hash1(a1)
    __th_2 = cons([sym("v-rbit"), 9, 8], __th_1)
    return cons([sym("lbl"), (p + "_j0_done")], __th_2)

# Emit GCM setup: J0, E(K, J0) at `[sp + 256]`, CTR state, increment, zero X, ctx fields in x3..x9.
# Round keys v16..v(16+nr), H^1..H^4 (v11..v14), and G (v15) are already populated by xa-a64ae-gcm-prologue.
# local
def xa_a64ae_gcm_setup(acc, nr, p):
    a4 = cons([sym("v-mov"), 0, 9], xa_a64ae_gcm_j0(acc, p))
    __th_1 = xa_a64ae_enc1(a4, 0, nr)
    __th_2 = cons([sym("str-q"), 0, 31, 256], __th_1)
    __th_3 = cons([sym("v-rev32"), 9, 9], __th_2)
    __th_4 = cons([sym("v-movi0"), 10], __th_3)
    __th_5 = cons([sym("movz"), 12, 1, 0], __th_4)
    __th_6 = cons([sym("v-ins-s"), 10, 12, 3], __th_5)
    __th_7 = cons([sym("v-movi0"), 8], __th_6)
    __th_8 = cons([sym("ldr-x"), 3, 15, 16], __th_7)
    __th_9 = cons([sym("ldr-x"), 4, 15, 24], __th_8)
    __th_10 = cons([sym("ldr-x"), 5, 15, 32], __th_9)
    __th_11 = cons([sym("ldr-x"), 6, 15, 40], __th_10)
    __th_12 = cons([sym("ldr-x"), 7, 15, 48], __th_11)
    __th_13 = cons([sym("ldr-x"), 8, 15, 56], __th_12)
    return cons([sym("ldr-x"), 9, 15, 64], __th_13)

# Emit the next batch of CTR blocks in v0..v3, then load all input before storing any output.
# local
def xa_a64ae_ctr4_blocks(acc, b):
    if al_num_eq(b, 4):
        return acc
    else:
        return xa_a64ae_ctr4_blocks(xa_a64ae_ctr_next(acc, b), (b + 1))

# XOR the four input blocks against the just-encrypted counters and store the resulting batch.
# local
def xa_a64ae_ctr4_store(acc):
    __th_1 = acc
    __th_2 = cons([sym("ldr-q"), 4, 10, 0], __th_1)
    __th_3 = cons([sym("ldr-q"), 5, 10, 16], __th_2)
    __th_4 = cons([sym("ldr-q"), 6, 10, 32], __th_3)
    __th_5 = cons([sym("ldr-q"), 7, 10, 48], __th_4)
    __th_6 = cons([sym("v-eor"), 0, 0, 4], __th_5)
    __th_7 = cons([sym("v-eor"), 1, 1, 5], __th_6)
    __th_8 = cons([sym("v-eor"), 2, 2, 6], __th_7)
    __th_9 = cons([sym("v-eor"), 3, 3, 7], __th_8)
    __th_10 = cons([sym("str-q"), 0, 12, 0], __th_9)
    __th_11 = cons([sym("str-q"), 1, 12, 16], __th_10)
    __th_12 = cons([sym("str-q"), 2, 12, 32], __th_11)
    return cons([sym("str-q"), 3, 12, 48], __th_12)

# Pipeline AES for the next batch with GHASH of the preceding batch (seal only). x13 is the pending output
# pointer, or zero for the first batch and for every open batch, since open authenticates before this loop.
# local
def xa_a64ae_gcm_ctr4(acc, nr, p):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    cons([sym("bcond"), "lo", (p + "_drain")], __th_8)
                                                            )(cons([sym("cmp-i"), 11, 64], __th_7))
                                                    )(cons([sym("lbl"), (p + "_b4")], __th_6))
                                            )(cons([sym("movz"), 13, 0, 0], __th_5))
                                    )(cons([sym("mov-rr"), 12, 7], __th_4))
                            )(cons([sym("mov-rr"), 11, 6], __th_3))
                    )(cons([sym("mov-rr"), 10, 5], __th_2))
            )(cons([sym("lbl"), (p + "_ctr")], __th_1))
    )(acc)
    a1 = cons([sym("cbnz"), 13, (p + "_stitched")], xa_a64ae_ctr4_blocks(a0, 0))
    a2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    cons([sym("lbl"), (p + "_stitched")], __th_2)
            )(cons([sym("b"), (p + "_aes_rest")], __th_1))
    )(xa_a64ae_enc4(a1, 0, 5, nr))
    a3 = cons([sym("lbl"), (p + "_aes_rest")], xa_a64ae_hash4(a2, 13, 0, nr))
    a4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            cons([sym("cbz"), 13, (p + "_b1")], __th_9)
                                                                    )(cons([sym("lbl"), (p + "_drain")], __th_8))
                                                            )(cons([sym("b"), (p + "_b4")], __th_7))
                                                    )(cons([sym("sub-i"), 11, 11, 64], __th_6))
                                            )(cons([sym("add-i"), 12, 12, 64], __th_5))
                                    )(cons([sym("add-i"), 10, 10, 64], __th_4))
                            )(cons([sym("lbl"), (p + "_next4")], __th_3))
                    )(cons([sym("mov-rr"), 13, 12], __th_2))
            )(cons([sym("cbnz"), 9, (p + "_next4")], __th_1))
    )(xa_a64ae_ctr4_store(xa_a64ae_enc4(a3, 5, nr, nr)))
    return xa_a64ae_hash4(a4, 13, 0, 0)

# Hash any remaining complete ciphertext blocks on seal; on open only XOR the keystream.
# local
def xa_a64ae_gcm_ctr_bulk(acc, nr, p):
    a3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            cons([sym("bcond"), "lo", (p + "_rem")], __th_3)
                    )(cons([sym("cmp-i"), 11, 16], __th_2))
            )(cons([sym("lbl"), (p + "_b1")], __th_1))
    )(xa_a64ae_gcm_ctr4(acc, nr, p))
    a4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            cons([sym("cbnz"), 9, (p + "_b1")], __th_7)
                                                    )(cons([sym("sub-i"), 11, 11, 16], __th_6))
                                            )(cons([sym("add-i"), 12, 12, 16], __th_5))
                                    )(cons([sym("add-i"), 10, 10, 16], __th_4))
                            )(cons([sym("str-q"), 0, 12, 0], __th_3))
                    )(cons([sym("v-eor"), 0, 0, 4], __th_2))
            )(cons([sym("ldr-q"), 4, 10, 0], __th_1))
    )(xa_a64ae_enc1(xa_a64ae_ctr_next(a3, 0), 0, nr))
    return cons([sym("b"), (p + "_b1")], xa_a64ae_hash1(a4))

# Emit the 0..15 byte CTR tail plus optional zero-copy 1-byte TLS 1.3 trailer (`ctx[104] = 256 | ict`, seal only).
# Keystream lives at `[sp + 240]` and zero-padded ciphertext copy at `[sp + 272]`. Up-counting index
# x16 = 240 + i (x17 = x16 + 32) keeps every stack access strictly inside `[sp + 240..287]`.
# local
def xa_a64ae_gcm_ctr_tail(acc, nr, p):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    cons([sym("lbl"), (p + "_hasrem")], __th_6)
                                            )(cons([sym("cbz"), 13, (p + "_pdone")], __th_5))
                                    )(cons([sym("ldr-x"), 13, 15, 104], __th_4))
                            )(cons([sym("cbnz"), 9, (p + "_pdone")], __th_3))
                    )(cons([sym("cbnz"), 11, (p + "_hasrem")], __th_2))
            )(cons([sym("lbl"), (p + "_rem")], __th_1))
    )(acc)
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (
                                                                                                                                        lambda __th_17:
                                                                                                                                            (
                                                                                                                                                lambda __th_18:
                                                                                                                                                    (
                                                                                                                                                        lambda __th_19:
                                                                                                                                                            (
                                                                                                                                                                lambda __th_20:
                                                                                                                                                                    (
                                                                                                                                                                        lambda __th_21:
                                                                                                                                                                            (
                                                                                                                                                                                lambda __th_22:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda __th_23:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda __th_24:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda __th_25:
                                                                                                                                                                                                            (
                                                                                                                                                                                                                lambda __th_26:
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        lambda __th_27:
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                lambda __th_28:
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        lambda __th_29:
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                lambda __th_30:
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        lambda __th_31:
                                                                                                                                                                                                                                                            cons([sym("ldr-q"), 0, 31, 272], __th_31)
                                                                                                                                                                                                                                                    )(cons([sym("lbl"), (p + "_rhash")], __th_30))
                                                                                                                                                                                                                                            )(cons([sym("str-rb"), 13, 31, 17, 0], __th_29))
                                                                                                                                                                                                                                    )(cons([sym("add-i"), 17, 16, 32], __th_28))
                                                                                                                                                                                                                            )(cons([sym("str-rb"), 13, 12, 16, 0], __th_27))
                                                                                                                                                                                                                    )(cons([sym("eor-r"), 13, 13, 14], __th_26))
                                                                                                                                                                                                            )(cons([sym("ldr-rb"), 14, 31, 16, 0], __th_25))
                                                                                                                                                                                                    )(cons([sym("ubfm"), 13, 13, 0, 7], __th_24))
                                                                                                                                                                                            )(cons([sym("cbz"), 13, (p + "_rhash")], __th_23))
                                                                                                                                                                                    )(cons([sym("ldr-x"), 13, 15, 104], __th_22))
                                                                                                                                                                            )(cons([sym("cbnz"), 9, (p + "_ok")], __th_21))
                                                                                                                                                                    )(cons([sym("lbl"), (p + "_rtrl")], __th_20))
                                                                                                                                                            )(cons([sym("bcond"), "lo", (p + "_rlp")], __th_19))
                                                                                                                                                    )(cons([sym("cmp-r"), 16, 11], __th_18))
                                                                                                                                            )(cons([sym("add-i"), 16, 16, 1], __th_17))
                                                                                                                                    )(cons([sym("str-rb"), 13, 31, 17, 0], __th_16))
                                                                                                                            )(cons([sym("add-i"), 17, 16, 32], __th_15))
                                                                                                                    )(cons([sym("str-rb"), 13, 12, 16, 0], __th_14))
                                                                                                            )(cons([sym("eor-r"), 13, 13, 14], __th_13))
                                                                                                    )(cons([sym("ldr-rb"), 14, 31, 16, 0], __th_12))
                                                                                            )(cons([sym("ldr-rb"), 13, 10, 16, 0], __th_11))
                                                                                    )(cons([sym("lbl"), (p + "_rlp")], __th_10))
                                                                            )(cons([sym("bcond"), "hs", (p + "_rtrl")], __th_9))
                                                                    )(cons([sym("cmp-r"), 16, 11], __th_8))
                                                            )(cons([sym("add-i"), 11, 11, 240], __th_7))
                                                    )(cons([sym("sub-i"), 12, 12, 240], __th_6))
                                            )(cons([sym("sub-i"), 10, 10, 240], __th_5))
                                    )(cons([sym("movz"), 16, 240, 0], __th_4))
                            )(cons([sym("str-x"), 31, 31, 280], __th_3))
                    )(cons([sym("str-x"), 31, 31, 272], __th_2))
            )(cons([sym("str-q"), 0, 31, 240], __th_1))
    )(xa_a64ae_enc1(xa_a64ae_ctr_next(a0, 0), 0, nr))
    __th_1 = xa_a64ae_hash1(a1)
    __th_2 = cons([sym("lbl"), (p + "_pdone")], __th_1)
    return cons([sym("cbnz"), 9, (p + "_ok")], __th_2)

# Emit tag computation, seal store / open constant-time compare, and the common epilogue. Erase all 32 vector
# registers before restoring only the AAPCS64-preserved D halves, then erase the entire frame.
# local
def xa_a64ae_gcm_final(acc, p):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            cons([sym("ldr-q"), 0, 31, 240], __th_15)
                                                                                                                    )(cons([sym("str-x"), 14, 31, 248], __th_14))
                                                                                                            )(cons([sym("str-x"), 13, 31, 240], __th_13))
                                                                                                    )(cons([sym("rev"), 14, 14], __th_12))
                                                                                            )(cons([sym("rev"), 13, 13], __th_11))
                                                                                    )(cons([sym("ubfm"), 14, 14, 61, 60], __th_10))
                                                                            )(cons([sym("ubfm"), 13, 13, 61, 60], __th_9))
                                                                    )(cons([sym("lbl"), (p + "_len_nt")], __th_8))
                                                            )(cons([sym("add-i"), 14, 14, 1], __th_7))
                                                    )(cons([sym("cbz"), 16, (p + "_len_nt")], __th_6))
                                            )(cons([sym("ldr-x"), 16, 15, 104], __th_5))
                                    )(cons([sym("cbnz"), 9, (p + "_len_nt")], __th_4))
                            )(cons([sym("ldr-x"), 14, 15, 40], __th_3))
                    )(cons([sym("ldr-x"), 13, 15, 24], __th_2))
            )(cons([sym("lbl"), (p + "_len")], __th_1))
    )(acc)
    __th_1 = xa_a64ae_hash1(a0)
    __th_2 = cons([sym("v-rbit"), 0, 8], __th_1)
    __th_3 = cons([sym("ldr-q"), 1, 31, 256], __th_2)
    __th_4 = cons([sym("v-eor"), 0, 0, 1], __th_3)
    __th_5 = cons([sym("cbz"), 9, (p + "_st")], __th_4)
    __th_6 = cons([sym("ldr-q"), 1, 8, 0], __th_5)
    __th_7 = cons([sym("v-eor"), 0, 0, 1], __th_6)
    __th_8 = cons([sym("v-umov-d"), 13, 0, 0], __th_7)
    __th_9 = cons([sym("v-umov-d"), 14, 0, 1], __th_8)
    __th_10 = cons([sym("orr-r"), 13, 13, 14], __th_9)
    __th_11 = cons([sym("cbz"), 13, (p + "_ctr")], __th_10)
    __th_12 = cons([sym("movz"), 0, 0, 0], __th_11)
    __th_13 = cons([sym("b"), (p + "_ret")], __th_12)
    __th_14 = cons([sym("lbl"), (p + "_st")], __th_13)
    __th_15 = cons([sym("str-q"), 0, 8, 0], __th_14)
    __th_16 = cons([sym("lbl"), (p + "_ok")], __th_15)
    __th_17 = cons([sym("movz"), 0, 1, 0], __th_16)
    __th_18 = cons([sym("lbl"), (p + "_ret")], __th_17)
    __th_19 = xa_a64ae_wipe_all_vregs(__th_18)
    __th_20 = cons([sym("ldp-d-off"), 8, 9, 31, 36], __th_19)
    __th_21 = cons([sym("ldp-d-off"), 10, 11, 31, 38], __th_20)
    __th_22 = cons([sym("ldp-d-off"), 12, 13, 31, 40], __th_21)
    __th_23 = cons([sym("ldp-d-off"), 14, 15, 31, 42], __th_22)
    __th_24 = xa_a64ae_wipe_gcm_frame(__th_23)
    __th_25 = cons([sym("movz"), 1, 0, 0], __th_24)
    __th_26 = cons([sym("movz"), 13, 0, 0], __th_25)
    __th_27 = cons([sym("movz"), 14, 0, 0], __th_26)
    __th_28 = cons([sym("movz"), 17, 0, 0], __th_27)
    __th_29 = cons([sym("add-i"), 31, 31, 352], __th_28)
    return cons([sym("ret")], __th_29)

# Emit a complete AES-GCM leaf at label `lbl` for `nr` rounds with local label prefix `p`.
# Flow: AAD hash; open hashes the ciphertext, verifies, then runs CTR; seal runs CTR + hash, then the tag.
# local
def xa_a64ae_gcm_ir(lbl, nr, p):
    a0 = xa_a64ae_gcm_setup(xa_a64ae_gcm_prologue([[sym("lbl"), lbl]], nr, p), nr, p)
    a1 = cons([sym("cbz"), 9, (p + "_ctr")], xa_a64ae_hash_buf(a0, (p + "_aad"), 3, 4))
    a2 = (
        lambda __th_1:
            (lambda __th_2: cons([sym("mov-rr"), 11, 6], __th_2))(cons([sym("mov-rr"), 10, 5], __th_1))
    )(a1)
    a3 = cons([sym("b"), (p + "_len")], xa_a64ae_hash_buf(a2, (p + "_auth"), 10, 11))
    a4 = xa_a64ae_gcm_ctr_tail(xa_a64ae_gcm_ctr_bulk(a3, nr, p), nr, p)
    return reverse(xa_a64ae_gcm_final(a4, p))

# Zero v0..v7 and v16..v31, then store v0 over the frame `[sp + 0, n)` (round keys and scratch blocks), so no key
# schedule, keystream or GHASH state survives a leaf's return.
# local
def xa_a64ae_wipe_tail(n, acc):
    return xa_a64ae_wipe_frame(xa_a64ae_zero_vregs(acc, [0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31]), 0, n)

# Wipe all vector registers, before restoring the eight callee-saved D halves.
# local
def xa_a64ae_wipe_all_vregs(acc):
    return xa_a64ae_zero_vregs(acc, [
        0,
        1,
        2,
        3,
        4,
        5,
        6,
        7,
        8,
        9,
        10,
        11,
        12,
        13,
        14,
        15,
        16,
        17,
        18,
        19,
        20,
        21,
        22,
        23,
        24,
        25,
        26,
        27,
        28,
        29,
        30,
        31
    ])

# Erase the entire GCM frame, including the now-restored saved D register pairs.
# local
def xa_a64ae_wipe_gcm_frame(acc):
    return xa_a64ae_wipe_frame(acc, 0, 352)

# Emit zero stores of v0 over `[sp + off, n)` in 16-byte steps.
# local
def xa_a64ae_wipe_frame(acc, off, n):
    if (off >= n):
        return acc
    else:
        return xa_a64ae_wipe_frame(cons([sym("str-q"), 0, 31, off], acc), (off + 16), n)

# Clear scalar registers that held key schedule words, limbs, or tag differences.
# local
def xa_a64ae_zero_gprs(regs, acc):
    if (regs is None):
        return acc
    else:
        return xa_a64ae_zero_gprs(tail(regs), cons([sym("movz"), head(regs), 0, 0], acc))

# Apply ARMv8 AES decryption rounds r down to 1 on block register `b` (forward round keys in v16..v(16+nr), scratch v7).
# local
def xa_a64ae_dec1_loop(acc, b, r):
    if al_num_eq(r, 1):
        __th_1 = acc
        __th_2 = cons([sym("v-aesimc"), 7, 17], __th_1)
        __th_3 = cons([sym("v-aesd"), b, 7], __th_2)
        return cons([sym("v-eor"), b, b, 16], __th_3)
    else:
        return xa_a64ae_dec1_loop((
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: cons([sym("v-aesimc"), b, b], __th_3))(cons([sym("v-aesd"), b, 7], __th_2))
                )(cons([sym("v-aesimc"), 7, (16 + r)], __th_1))
        )(acc), b, (r - 1))

# Decrypt block register `b` in place with `nr` rounds (10 or 14) from forward round keys in v16..v(16+nr).
# local
def xa_a64ae_dec1(acc, b, nr):
    return xa_a64ae_dec1_loop((
        lambda __th_1:
            (
                lambda __th_2:
                    cons([sym("v-aesimc"), b, b], __th_2)
            )(cons([sym("v-aesd"), b, (16 + nr)], __th_1))
    )(acc), b, (nr - 1))

# Emit `rt_aead_aes_ecb_hw(x0 = ctx {key, in, out, nr, is_dec}) -> 0` (AES-128/256 ECB enc/dec, full wipe).
# local
def xa_a64ae_ecb_gen_ir(lbl):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    cons([sym("bcond"), "eq", ".La_aecb_256"], __th_6)
                                            )(cons([sym("cmp-i"), 14, 14], __th_5))
                                    )(cons([sym("ldr-x"), 14, 15, 24], __th_4))
                            )(cons([sym("ldr-x"), 11, 15, 0], __th_3))
                    )(cons([sym("mov-rr"), 15, 0], __th_2))
            )(cons([sym("sub-i"), 31, 31, 240], __th_1))
    )([[sym("lbl"), lbl]])
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    cons([sym("cbnz"), 14, ".La_aecb_128d"], __th_4)
                            )(cons([sym("ldr-x"), 14, 15, 32], __th_3))
                    )(cons([sym("ldr-q"), 0, 12, 0], __th_2))
            )(cons([sym("ldr-x"), 12, 15, 8], __th_1))
    )(xa_a64ae_expand(a0, 10))
    a2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    cons([sym("lbl"), ".La_aecb_128d"], __th_2)
            )(cons([sym("b"), ".La_aecb_st"], __th_1))
    )(xa_a64ae_enc1(a1, 0, 10))
    a3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    cons([sym("lbl"), ".La_aecb_256"], __th_2)
            )(cons([sym("b"), ".La_aecb_st"], __th_1))
    )(xa_a64ae_dec1(a2, 0, 10))
    a4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    cons([sym("cbnz"), 14, ".La_aecb_256d"], __th_4)
                            )(cons([sym("ldr-x"), 14, 15, 32], __th_3))
                    )(cons([sym("ldr-q"), 0, 12, 0], __th_2))
            )(cons([sym("ldr-x"), 12, 15, 8], __th_1))
    )(xa_a64ae_expand(a3, 14))
    a5 = (
        lambda __th_1:
            (
                lambda __th_2:
                    cons([sym("lbl"), ".La_aecb_256d"], __th_2)
            )(cons([sym("b"), ".La_aecb_st"], __th_1))
    )(xa_a64ae_enc1(a4, 0, 14))
    return reverse(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (lambda __th_8: cons([sym("ret")], __th_8))(cons([sym("movz"), 0, 0, 0], __th_7))
                                                        )(cons([sym("add-i"), 31, 31, 240], __th_6))
                                                )(xa_a64ae_zero_gprs([1, 2, 3, 4, 5, 6, 7, 8, 9], __th_5))
                                        )(xa_a64ae_wipe_tail(240, __th_4))
                                )(cons([sym("str-q"), 0, 13, 0], __th_3))
                        )(cons([sym("ldr-x"), 13, 15, 16], __th_2))
                )(cons([sym("lbl"), ".La_aecb_st"], __th_1))
        )(xa_a64ae_dec1(a5, 0, 14))
    )

# Emit `rt_aead_aes128_cbcmac_hw(x0 = ctx {key, iv, in, nblocks, out}) -> 0` (1 key expansion, full wipe).
# local
def xa_a64ae_cbcmac_ir(lbl):
    a0 = xa_a64ae_expand((
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: cons([sym("ldr-x"), 11, 15, 0], __th_3))(cons([sym("mov-rr"), 15, 0], __th_2))
            )(cons([sym("sub-i"), 31, 31, 176], __th_1))
    )([[sym("lbl"), lbl]]), 10)
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (lambda __th_8: cons([sym("v-eor"), 0, 0, 1], __th_8))(cons([sym("ldr-q"), 1, 12, 0], __th_7))
                                                    )(cons([sym("cbz"), 13, ".La_cm_dn"], __th_6))
                                            )(cons([sym("lbl"), ".La_cm_lp"], __th_5))
                                    )(cons([sym("ldr-x"), 13, 15, 24], __th_4))
                            )(cons([sym("ldr-x"), 12, 15, 16], __th_3))
                    )(cons([sym("ldr-q"), 0, 12, 0], __th_2))
            )(cons([sym("ldr-x"), 12, 15, 8], __th_1))
    )(a0)
    return reverse(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (lambda __th_11: cons([sym("ret")], __th_11))(cons([sym("movz"), 0, 0, 0], __th_10))
                                                                                )(cons([sym("add-i"), 31, 31, 176], __th_9))
                                                                        )(xa_a64ae_zero_gprs([1, 2, 3, 4, 9], __th_8))
                                                                )(xa_a64ae_wipe_tail(176, __th_7))
                                                        )(cons([sym("str-q"), 0, 13, 0], __th_6))
                                                )(cons([sym("ldr-x"), 13, 15, 32], __th_5))
                                        )(cons([sym("lbl"), ".La_cm_dn"], __th_4))
                                )(cons([sym("b"), ".La_cm_lp"], __th_3))
                        )(cons([sym("sub-i"), 13, 13, 1], __th_2))
                )(cons([sym("add-i"), 12, 12, 16], __th_1))
        )(xa_a64ae_enc1(a1, 0, 10))
    )

# Emit `rt_aead_aes128_ctr_hw(x0 = ctx {key, iv, in, in_len, out}) -> 0` (4-block CTR32BE, full wipe).
# local
def xa_a64ae_ctr_ir(lbl):
    a0 = xa_a64ae_expand((
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: cons([sym("ldr-x"), 11, 15, 0], __th_3))(cons([sym("mov-rr"), 15, 0], __th_2))
            )(cons([sym("sub-i"), 31, 31, 192], __th_1))
    )([[sym("lbl"), lbl]]), 10)
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (
                                                                                                                                        lambda __th_17:
                                                                                                                                            (
                                                                                                                                                lambda __th_18:
                                                                                                                                                    (
                                                                                                                                                        lambda __th_19:
                                                                                                                                                            (
                                                                                                                                                                lambda __th_20:
                                                                                                                                                                    cons([sym("v-add"), sym("s4"), 27, 27, 28], __th_20)
                                                                                                                                                            )(cons([sym("v-rev32"), 3, 27], __th_19))
                                                                                                                                                    )(cons([sym("v-add"), sym("s4"), 27, 27, 28], __th_18))
                                                                                                                                            )(cons([sym("v-rev32"), 2, 27], __th_17))
                                                                                                                                    )(cons([sym("v-add"), sym("s4"), 27, 27, 28], __th_16))
                                                                                                                            )(cons([sym("v-rev32"), 1, 27], __th_15))
                                                                                                                    )(cons([sym("v-add"), sym("s4"), 27, 27, 28], __th_14))
                                                                                                            )(cons([sym("v-rev32"), 0, 27], __th_13))
                                                                                                    )(cons([sym("bcond"), "lo", ".La_ctr_b1"], __th_12))
                                                                                            )(cons([sym("cmp-i"), 11, 64], __th_11))
                                                                                    )(cons([sym("lbl"), ".La_ctr_b4"], __th_10))
                                                                            )(cons([sym("ldr-x"), 12, 15, 32], __th_9))
                                                                    )(cons([sym("ldr-x"), 11, 15, 24], __th_8))
                                                            )(cons([sym("ldr-x"), 10, 15, 16], __th_7))
                                                    )(cons([sym("v-ins-s"), 28, 12, 3], __th_6))
                                            )(cons([sym("movz"), 12, 1, 0], __th_5))
                                    )(cons([sym("v-movi0"), 28], __th_4))
                            )(cons([sym("v-rev32"), 27, 27], __th_3))
                    )(cons([sym("ldr-q"), 27, 12, 0], __th_2))
            )(cons([sym("ldr-x"), 12, 15, 8], __th_1))
    )(a0)
    a2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            cons([sym("v-add"), sym("s4"), 27, 27, 28], __th_9)
                                                                    )(cons([sym("v-rev32"), 0, 27], __th_8))
                                                            )(cons([sym("bcond"), "lo", ".La_ctr_rem"], __th_7))
                                                    )(cons([sym("cmp-i"), 11, 16], __th_6))
                                            )(cons([sym("lbl"), ".La_ctr_b1"], __th_5))
                                    )(cons([sym("b"), ".La_ctr_b4"], __th_4))
                            )(cons([sym("sub-i"), 11, 11, 64], __th_3))
                    )(cons([sym("add-i"), 12, 12, 64], __th_2))
            )(cons([sym("add-i"), 10, 10, 64], __th_1))
    )(xa_a64ae_ctr4_store(xa_a64ae_enc4(a1, 0, 10, 10)))
    a3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    cons([sym("v-rev32"), 0, 27], __th_10)
                                                                            )(cons([sym("cbz"), 11, ".La_ctr_dn"], __th_9))
                                                                    )(cons([sym("lbl"), ".La_ctr_rem"], __th_8))
                                                            )(cons([sym("b"), ".La_ctr_b1"], __th_7))
                                                    )(cons([sym("sub-i"), 11, 11, 16], __th_6))
                                            )(cons([sym("add-i"), 12, 12, 16], __th_5))
                                    )(cons([sym("add-i"), 10, 10, 16], __th_4))
                            )(cons([sym("str-q"), 0, 12, 0], __th_3))
                    )(cons([sym("v-eor"), 0, 0, 4], __th_2))
            )(cons([sym("ldr-q"), 4, 10, 0], __th_1))
    )(xa_a64ae_enc1(a2, 0, 10))
    return reverse(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        (
                                                                                                            lambda __th_13:
                                                                                                                (
                                                                                                                    lambda __th_14:
                                                                                                                        (
                                                                                                                            lambda __th_15:
                                                                                                                                (
                                                                                                                                    lambda __th_16:
                                                                                                                                        (
                                                                                                                                            lambda __th_17:
                                                                                                                                                (
                                                                                                                                                    lambda __th_18:
                                                                                                                                                        (lambda __th_19: cons([sym("ret")], __th_19))(cons([sym("movz"), 0, 0, 0], __th_18))
                                                                                                                                                )(cons([sym("add-i"), 31, 31, 192], __th_17))
                                                                                                                                        )(xa_a64ae_zero_gprs([1, 2, 3, 4, 9, 13, 14], __th_16))
                                                                                                                                )(xa_a64ae_wipe_tail(192, __th_15))
                                                                                                                        )(cons([sym("lbl"), ".La_ctr_dn"], __th_14))
                                                                                                                )(cons([sym("bcond"), "lo", ".La_ctr_rlp"], __th_13))
                                                                                                        )(cons([sym("cmp-r"), 16, 11], __th_12))
                                                                                                )(cons([sym("add-i"), 16, 16, 1], __th_11))
                                                                                        )(cons([sym("str-rb"), 13, 12, 16, 0], __th_10))
                                                                                )(cons([sym("eor-r"), 13, 13, 14], __th_9))
                                                                        )(cons([sym("ldr-rb"), 14, 31, 16, 0], __th_8))
                                                                )(cons([sym("ldr-rb"), 13, 10, 16, 0], __th_7))
                                                        )(cons([sym("lbl"), ".La_ctr_rlp"], __th_6))
                                                )(cons([sym("add-i"), 11, 11, 176], __th_5))
                                        )(cons([sym("sub-i"), 12, 12, 176], __th_4))
                                )(cons([sym("sub-i"), 10, 10, 176], __th_3))
                        )(cons([sym("movz"), 16, 176, 0], __th_2))
                )(cons([sym("str-q"), 0, 31, 176], __th_1))
        )(xa_a64ae_enc1(a3, 0, 10))
    )

# Emit `rt_aead_aes128_ecb_hw(x0 = ctx {key, in, out}) -> 0`, wiping the scalar and vector schedule and its frame.
# local
def xa_a64ae_ecb_ir(lbl):
    a0 = xa_a64ae_expand((
        lambda __th_1:
            (
                lambda __th_2:
                    cons([sym("ldr-x"), 11, 0, 0], __th_2)
            )(cons([sym("sub-i"), 31, 31, 176], __th_1))
    )([[sym("lbl"), lbl]]), 10)
    return reverse(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (lambda __th_7: cons([sym("ret")], __th_7))(cons([sym("movz"), 0, 0, 0], __th_6))
                                                )(cons([sym("add-i"), 31, 31, 176], __th_5))
                                        )(xa_a64ae_zero_gprs([1, 2, 3, 4, 9], __th_4))
                                )(xa_a64ae_wipe_tail(176, __th_3))
                        )(cons([sym("str-q"), 0, 13, 0], __th_2))
                )(cons([sym("ldr-x"), 13, 0, 16], __th_1))
        )(xa_a64ae_enc1((
                lambda __th_1:
                    (lambda __th_2: cons([sym("ldr-q"), 0, 12, 0], __th_2))(cons([sym("ldr-x"), 12, 0, 8], __th_1))
            )(a0), 0, 10))
    )

# Little-endian 32-bit word of the bytes of `s` at `off..off+3`, zero past the end.
# local
def xa_a64ae_str_u32(s, off):
    b0 = (al_at(s, off) if (off < al_len(s)) else 0)
    b1 = (al_at(s, (off + 1)) if ((off + 1) < al_len(s)) else 0)
    b2 = (al_at(s, (off + 2)) if ((off + 2) < al_len(s)) else 0)
    b3 = (al_at(s, (off + 3)) if ((off + 3) < al_len(s)) else 0)
    return (b0 + (256 * (b1 + (256 * (b2 + (256 * b3))))))

# Materialize the NUL-terminated string `s` at `[sp + off..]` with movz/movk + str-w (uses x12).
# local
def xa_a64ae_stack_str(acc, s, off):
    if (off > al_len(s)):
        return acc
    else:
        return xa_a64ae_stack_str(cons([sym("str-w"), 12, 31, off], xa_be_a64_emit_imm64_onto(12, xa_a64ae_str_u32(s, off), acc)), s, (off + 4))

# Emit `x = rotl(x, n)` on 4 lanes through the temporary `t` (rotate by 16 is one REV32 on halfwords).
# local
def xa_a64cc_rot(acc, x, t, n):
    if al_num_eq(n, 16):
        return cons([sym("v-rev32-h"), x, x], acc)
    else:
        __th_1 = acc
        __th_2 = cons([sym("v-shl-s4"), t, x, n], __th_1)
        __th_3 = cons([sym("v-sri-s4"), t, x, (32 - n)], __th_2)
        return cons([sym("v-mov"), x, t], __th_3)

# Emit `w[x] += w[y]` (4 lanes) for every quarter round in `qs`.
# local
def xa_a64cc_adds(acc, qs, x, y):
    if (qs is None):
        return acc
    else:
        return xa_a64cc_adds(cons([sym("v-add"), sym("s4"), nth(x, head(qs)), nth(x, head(qs)), nth(y, head(qs))], acc), tail(qs), x, y)

# Emit `w[z] ^= w[x]` for every quarter round in `qs`.
# local
def xa_a64cc_eors(acc, qs, z, x):
    if (qs is None):
        return acc
    else:
        return xa_a64cc_eors(cons([sym("v-eor"), nth(z, head(qs)), nth(z, head(qs)), nth(x, head(qs))], acc), tail(qs), z, x)

# Rotate word `z` of every quarter round in `qs` by `n`, each through its own temporary from v`t`.
# local
def xa_a64cc_rots(acc, qs, z, n, t):
    if (qs is None):
        return acc
    else:
        return xa_a64cc_rots(xa_a64cc_rot(acc, nth(z, head(qs)), t, n), tail(qs), z, n, (t + 1))

# Emit one ChaCha20 step `w[x] += w[y]; w[z] ^= w[x]; w[z] <<<= n` for every quarter round in `qs` (temporaries
# v16..v19).
# local
def xa_a64cc_step(acc, qs, x, y, z, n):
    return xa_a64cc_rots(xa_a64cc_eors(xa_a64cc_adds(acc, qs, x, y), qs, z, x), qs, z, n, 16)

# Emit the 4 quarter rounds `qs` (each (a b c d) word registers) interleaved step by step.
# local
def xa_a64cc_qr4(acc, qs):
    a0 = xa_a64cc_step(acc, qs, 0, 1, 3, 16)
    a1 = xa_a64cc_step(a0, qs, 2, 3, 1, 12)
    a2 = xa_a64cc_step(a1, qs, 0, 1, 3, 8)
    return xa_a64cc_step(a2, qs, 2, 3, 1, 7)

# Emit one double round: 4 column quarter rounds, then 4 diagonal ones.
# local
def xa_a64cc_dround(acc):
    return xa_a64cc_qr4(xa_a64cc_qr4(acc, [[0, 4, 8, 12], [1, 5, 9, 13], [2, 6, 10, 14], [3, 7, 11, 15]]), [[0, 5, 10, 15], [1, 6, 11, 12], [2, 7, 8, 13], [3, 4, 9, 14]])

# Emit `[sp + off] = splat(w9)` through v16.
# local
def xa_a64cc_splat(acc, off):
    __th_1 = acc
    __th_2 = cons([sym("v-dup-gpr"), sym("s4"), 16, 9], __th_1)
    return cons([sym("str-q"), 16, 31, off], __th_2)

# Emit the splats of the 32-bit words at `[base + 4 i]`, i = 0.., into frame slots from `off`.
# local
def xa_a64cc_splat_words(acc, base, i, n, off):
    if (i >= n):
        return acc
    else:
        return xa_a64cc_splat_words(xa_a64cc_splat(cons([sym("ldr-w"), 9, base, (4 * i)], acc), (off + (16 * i))), base, (i + 1), n, off)

# Emit the sigma constant splats into frame slots 0..3.
# local
def xa_a64cc_sigma(acc, ws, i):
    if (ws is None):
        return acc
    else:
        return xa_a64cc_sigma(xa_a64cc_splat(xa_be_a64_emit_imm64_onto(9, head(ws), acc), (16 * i)), tail(ws), (i + 1))

# Emit the initial state splats, with block counters 0..3 (x15 = ctx).
# local
def xa_a64cc_setup(acc):
    a0 = xa_a64cc_sigma(acc, [1634760805, 857760878, 2036477234, 1797285236], 0)
    a1 = xa_a64cc_splat_words(cons([sym("ldr-x"), 10, 15, 0], a0), 10, 0, 8, 64)
    a2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            cons([sym("str-q"), 16, 31, 192], __th_9)
                                                                    )(cons([sym("v-ins-s"), 16, 10, 3], __th_8))
                                                            )(cons([sym("movz"), 10, 3, 0], __th_7))
                                                    )(cons([sym("v-ins-s"), 16, 10, 2], __th_6))
                                            )(cons([sym("movz"), 10, 2, 0], __th_5))
                                    )(cons([sym("v-ins-s"), 16, 10, 1], __th_4))
                            )(cons([sym("movz"), 10, 1, 0], __th_3))
                    )(cons([sym("v-dup-gpr"), sym("s4"), 16, 9], __th_2))
            )(cons([sym("movz"), 9, 0, 0], __th_1))
    )(a1)
    return xa_a64cc_splat_words(cons([sym("ldr-x"), 10, 15, 8], a2), 10, 0, 3, 208)

# Load two starting words at a time, or add them back to the corresponding round results.
# local
def xa_a64cc_words(acc, i, add):
    if (i >= 16):
        return acc
    else:
        return xa_a64cc_words((
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    cons([sym("v-add"), sym("s4"), (i + 1), (i + 1), 17], __th_3)
                            )(cons([sym("v-add"), sym("s4"), i, i, 16], __th_2))
                    )(cons([sym("ldp-q-off"), 16, 17, 31, i], __th_1))
            )(acc)
            if al_truthy(add)
            else cons([sym("ldp-q-off"), i, (i + 1), 31, i], acc)
        ), (i + 2), add)

# Transpose words 4g..4g+3 into group g of each of the four consecutive keystream blocks.
# local
def xa_a64cc_out_group(acc, g):
    w = (4 * g)
    off = (256 + (16 * g))
    __th_1 = acc
    __th_2 = cons([sym("v-zip1-s4"), 16, w, (w + 1)], __th_1)
    __th_3 = cons([sym("v-zip2-s4"), 17, w, (w + 1)], __th_2)
    __th_4 = cons([sym("v-zip1-s4"), 18, (w + 2), (w + 3)], __th_3)
    __th_5 = cons([sym("v-zip2-s4"), 19, (w + 2), (w + 3)], __th_4)
    __th_6 = cons([sym("v-zip1-d"), 20, 16, 18], __th_5)
    __th_7 = cons([sym("v-zip2-d"), 21, 16, 18], __th_6)
    __th_8 = cons([sym("v-zip1-d"), 22, 17, 19], __th_7)
    __th_9 = cons([sym("v-zip2-d"), 23, 17, 19], __th_8)
    __th_10 = cons([sym("str-q"), 20, 31, off], __th_9)
    __th_11 = cons([sym("str-q"), 21, 31, (off + 64)], __th_10)
    __th_12 = cons([sym("str-q"), 22, 31, (off + 128)], __th_11)
    return cons([sym("str-q"), 23, 31, (off + 192)], __th_12)

# Generate one four-block keystream batch (label prefix `p`) and continue with the pending payload chunk: `.La_cc`
# returns to `.La_cc_chunk` (x4 = 3: the first batch, back to `.La_cc_otk`), `.La_cd` to the open decrypt loop.
# local
def xa_a64cc_batch(acc, p):
    a0 = xa_a64cc_words(cons([sym("lbl"), (p + "_batch")], acc), 0, None)
    a1 = xa_a64cc_dround((
        lambda __th_1:
            (
                lambda __th_2:
                    cons([sym("lbl"), (p + "_round")], __th_2)
            )(cons([sym("movz"), 14, 10, 0], __th_1))
    )(a0))
    a2 = xa_a64cc_words((
        lambda __th_1:
            (
                lambda __th_2:
                    cons([sym("cbnz"), 14, (p + "_round")], __th_2)
            )(cons([sym("sub-i"), 14, 14, 1], __th_1))
    )(a1), 0, True)
    a3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    cons([sym("movz"), 3, 256, 0], __th_6)
                                            )(cons([sym("str-q"), 17, 31, 192], __th_5))
                                    )(cons([sym("v-add"), sym("s4"), 17, 17, 16], __th_4))
                            )(cons([sym("ldr-q"), 17, 31, 192], __th_3))
                    )(cons([sym("v-dup-gpr"), sym("s4"), 16, 14], __th_2))
            )(cons([sym("movz"), 14, 4, 0], __th_1))
    )(xa_a64cc_out_group(xa_a64cc_out_group(xa_a64cc_out_group(xa_a64cc_out_group(a2, 0), 1), 2), 3))
    if al_equal(p, ".La_cd"):
        return cons([sym("b"), ".La_cd_chunk"], a3)
    else:
        __th_1 = a3
        __th_2 = cons([sym("cmp-i"), 4, 3], __th_1)
        __th_3 = cons([sym("bcond"), "eq", ".La_cc_otk"], __th_2)
        return cons([sym("b"), ".La_cc_chunk"], __th_3)

# Clamp the one-time r from keystream block 0, save the pad s at [sp + 528], and zero the Poly1305 accumulator.
# local
def xa_a64cc_poly_key(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".La_cc_otk"], __th_1)
    __th_3 = cons([sym("ldr-x"), 6, 31, 272], __th_2)
    __th_4 = cons([sym("ldr-x"), 7, 31, 280], __th_3)
    __th_5 = cons([sym("str-x"), 6, 31, 528], __th_4)
    __th_6 = cons([sym("str-x"), 7, 31, 536], __th_5)
    __th_7 = xa_be_a64_emit_imm64_onto(16, 1152921487695413247, __th_6)
    __th_8 = cons([sym("ldr-x"), 11, 31, 256], __th_7)
    __th_9 = cons([sym("ldr-x"), 12, 31, 264], __th_8)
    __th_10 = cons([sym("and-r"), 11, 11, 16], __th_9)
    __th_11 = cons([sym("and-r"), 12, 12, 16], __th_10)
    __th_12 = cons([sym("and-bm"), 12, 12, 62, 61], __th_11)
    __th_13 = cons([sym("add-r-lsr"), 13, 12, 12, 2], __th_12)
    __th_14 = cons([sym("movz"), 8, 0, 0], __th_13)
    __th_15 = cons([sym("movz"), 9, 0, 0], __th_14)
    return cons([sym("movz"), 10, 0, 0], __th_15)

# Add block x7:x6 and its implicit 2^128 bit, then multiply by r and fold bits above 130 back with factor 5.
# r1 is a multiple of four, hence terms crossing bit 128 use s1 = 5*r1/4. As on x86-64, the reduced high limb
# is at most 4, so before multiplication h2 <= 6 and h2*r0, h2*s1 and the top product word fit in 64 bits.
# local
def xa_a64cc_poly_block(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".La_cc_poly"], __th_1)
    __th_3 = cons([sym("adds-r"), 8, 8, 6], __th_2)
    __th_4 = cons([sym("adcs"), 9, 9, 7], __th_3)
    __th_5 = cons([sym("adc"), 10, 10, 31], __th_4)
    __th_6 = cons([sym("add-i"), 10, 10, 1], __th_5)
    __th_7 = cons([sym("mul"), 14, 8, 11], __th_6)
    __th_8 = cons([sym("umulh"), 16, 8, 11], __th_7)
    __th_9 = cons([sym("mul"), 7, 9, 13], __th_8)
    __th_10 = cons([sym("umulh"), 6, 9, 13], __th_9)
    __th_11 = cons([sym("adds-r"), 14, 14, 7], __th_10)
    __th_12 = cons([sym("adc"), 16, 16, 6], __th_11)
    __th_13 = cons([sym("mul"), 7, 8, 12], __th_12)
    __th_14 = cons([sym("umulh"), 17, 8, 12], __th_13)
    __th_15 = cons([sym("mul"), 6, 9, 11], __th_14)
    __th_16 = cons([sym("umulh"), 9, 9, 11], __th_15)
    __th_17 = cons([sym("adds-r"), 7, 7, 6], __th_16)
    __th_18 = cons([sym("adc"), 17, 17, 9], __th_17)
    __th_19 = cons([sym("mul"), 6, 10, 13], __th_18)
    __th_20 = cons([sym("adds-r"), 7, 7, 6], __th_19)
    __th_21 = cons([sym("adc"), 17, 17, 31], __th_20)
    __th_22 = cons([sym("mul"), 6, 10, 11], __th_21)
    __th_23 = cons([sym("adds-r"), 9, 16, 7], __th_22)
    __th_24 = cons([sym("adc"), 17, 17, 6], __th_23)
    __th_25 = cons([sym("ubfm"), 6, 17, 2, 63], __th_24)
    __th_26 = cons([sym("and-bm"), 10, 17, 0, 1], __th_25)
    __th_27 = cons([sym("add-r-lsl"), 6, 6, 6, 2], __th_26)
    __th_28 = cons([sym("adds-r"), 8, 14, 6], __th_27)
    __th_29 = cons([sym("adcs"), 9, 9, 31], __th_28)
    __th_30 = cons([sym("adc"), 10, 10, 31], __th_29)
    __th_31 = cons([sym("cmp-i"), 4, 2], __th_30)
    return cons([sym("bcond"), "ne", ".La_cc_next"], __th_31)

# Read a whole AAD or payload chunk: phase 0 (AAD, or the open ciphertext pass) only authenticates it, the seal
# payload (phase 1) is transformed and the output authenticated.
# local
def xa_a64cc_chunks(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".La_cc_next"], __th_1)
    __th_3 = cons([sym("cbz"), 2, ".La_cc_phase"], __th_2)
    __th_4 = cons([sym("cbz"), 4, ".La_cc_chunk"], __th_3)
    __th_5 = cons([sym("cmp-i"), 3, 512], __th_4)
    __th_6 = cons([sym("bcond"), "hs", ".La_cc_batch"], __th_5)
    __th_7 = cons([sym("lbl"), ".La_cc_chunk"], __th_6)
    __th_8 = cons([sym("cmp-i"), 2, 16], __th_7)
    __th_9 = cons([sym("bcond"), "lo", ".La_cc_tail"], __th_8)
    __th_10 = cons([sym("ldr-q"), 24, 0, 0], __th_9)
    __th_11 = cons([sym("add-i"), 0, 0, 16], __th_10)
    __th_12 = cons([sym("sub-i"), 2, 2, 16], __th_11)
    __th_13 = cons([sym("cbz"), 4, ".La_cc_auth"], __th_12)
    __th_14 = cons([sym("ubfm"), 17, 3, 0, 8], __th_13)
    __th_15 = cons([sym("ldr-rq"), 25, 31, 17, 0], __th_14)
    __th_16 = cons([sym("v-eor"), 25, 25, 24], __th_15)
    __th_17 = cons([sym("str-q"), 25, 1, 0], __th_16)
    __th_18 = cons([sym("add-i"), 1, 1, 16], __th_17)
    __th_19 = cons([sym("add-i"), 3, 3, 16], __th_18)
    __th_20 = cons([sym("v-mov"), 24, 25], __th_19)
    __th_21 = cons([sym("lbl"), ".La_cc_auth"], __th_20)
    __th_22 = cons([sym("v-umov-d"), 6, 24, 0], __th_21)
    __th_23 = cons([sym("v-umov-d"), 7, 24, 1], __th_22)
    return cons([sym("b"), ".La_cc_poly"], __th_23)

# Transform the last 1..15 bytes without accessing past either buffer, and zero-pad the authentication block.
# local
def xa_a64cc_tail(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".La_cc_tail"], __th_1)
    __th_3 = cons([sym("str-x"), 31, 31, 512], __th_2)
    __th_4 = cons([sym("str-x"), 31, 31, 520], __th_3)
    __th_5 = cons([sym("movz"), 16, 0, 0], __th_4)
    __th_6 = cons([sym("lbl"), ".La_cc_tail_byte"], __th_5)
    __th_7 = cons([sym("ldr-rb"), 6, 0, 16, 0], __th_6)
    __th_8 = cons([sym("cbz"), 4, ".La_cc_tail_auth"], __th_7)
    __th_9 = cons([sym("add-r"), 17, 3, 16], __th_8)
    __th_10 = cons([sym("ubfm"), 17, 17, 0, 8], __th_9)
    __th_11 = cons([sym("ldr-rb"), 7, 31, 17, 0], __th_10)
    __th_12 = cons([sym("eor-r"), 7, 7, 6], __th_11)
    __th_13 = cons([sym("str-rb"), 7, 1, 16, 0], __th_12)
    __th_14 = cons([sym("cmp-i"), 5, 0], __th_13)
    __th_15 = cons([sym("csel"), 6, 7, 6, "eq"], __th_14)
    __th_16 = cons([sym("lbl"), ".La_cc_tail_auth"], __th_15)
    __th_17 = cons([sym("add-i"), 14, 16, 512], __th_16)
    __th_18 = cons([sym("str-rb"), 6, 31, 14, 0], __th_17)
    __th_19 = cons([sym("add-i"), 16, 16, 1], __th_18)
    __th_20 = cons([sym("cmp-i"), 16, 15], __th_19)
    __th_21 = cons([sym("bcond"), "hs", ".La_cc_tail_done"], __th_20)
    __th_22 = cons([sym("cmp-r"), 16, 2], __th_21)
    __th_23 = cons([sym("bcond"), "lo", ".La_cc_tail_byte"], __th_22)
    __th_24 = cons([sym("lbl"), ".La_cc_tail_done"], __th_23)
    __th_25 = cons([sym("movz"), 2, 0, 0], __th_24)
    __th_26 = cons([sym("ldr-x"), 6, 31, 512], __th_25)
    __th_27 = cons([sym("ldr-x"), 7, 31, 520], __th_26)
    return cons([sym("b"), ".La_cc_poly"], __th_27)

# End a phase: after the AAD, seal starts its payload and open hashes the input ciphertext first (x4 = 0, x3 = 1);
# then authenticate the original lengths as a final full block.
# local
def xa_a64cc_phase(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".La_cc_phase"], __th_1)
    __th_3 = cons([sym("cbnz"), 4, ".La_cc_lengths"], __th_2)
    __th_4 = cons([sym("cmp-i"), 3, 1], __th_3)
    __th_5 = cons([sym("bcond"), "eq", ".La_cc_lengths"], __th_4)
    __th_6 = cons([sym("ldr-x"), 0, 15, 32], __th_5)
    __th_7 = cons([sym("ldr-x"), 2, 15, 40], __th_6)
    __th_8 = cons([sym("movz"), 3, 1, 0], __th_7)
    __th_9 = cons([sym("cbnz"), 5, ".La_cc_next"], __th_8)
    __th_10 = cons([sym("movz"), 4, 1, 0], __th_9)
    __th_11 = cons([sym("ldr-x"), 1, 15, 48], __th_10)
    __th_12 = cons([sym("movz"), 3, 320, 0], __th_11)
    __th_13 = cons([sym("b"), ".La_cc_next"], __th_12)
    __th_14 = cons([sym("lbl"), ".La_cc_lengths"], __th_13)
    __th_15 = cons([sym("movz"), 4, 2, 0], __th_14)
    __th_16 = cons([sym("ldr-x"), 6, 15, 24], __th_15)
    return cons([sym("ldr-x"), 7, 15, 40], __th_16)

# Freeze h modulo 2^130-5 and add the pad modulo 2^128. The open verdict follows both tag-word comparisons.
# local
def xa_a64cc_tag(acc):
    __th_1 = acc
    __th_2 = cons([sym("movz"), 14, 5, 0], __th_1)
    __th_3 = cons([sym("adds-r"), 6, 8, 14], __th_2)
    __th_4 = cons([sym("adcs"), 7, 9, 31], __th_3)
    __th_5 = cons([sym("adc"), 10, 10, 31], __th_4)
    __th_6 = cons([sym("cmp-i"), 10, 4], __th_5)
    __th_7 = cons([sym("csel"), 8, 6, 8, "hs"], __th_6)
    __th_8 = cons([sym("csel"), 9, 7, 9, "hs"], __th_7)
    __th_9 = cons([sym("ldr-x"), 6, 31, 528], __th_8)
    __th_10 = cons([sym("ldr-x"), 7, 31, 536], __th_9)
    __th_11 = cons([sym("adds-r"), 8, 8, 6], __th_10)
    __th_12 = cons([sym("adc"), 9, 9, 7], __th_11)
    __th_13 = cons([sym("movz"), 0, 1, 0], __th_12)
    __th_14 = cons([sym("cbnz"), 5, ".La_cc_verify"], __th_13)
    __th_15 = cons([sym("ldr-x"), 14, 15, 56], __th_14)
    __th_16 = cons([sym("str-x"), 8, 14, 0], __th_15)
    __th_17 = cons([sym("str-x"), 9, 14, 8], __th_16)
    __th_18 = cons([sym("b"), ".La_cc_exit"], __th_17)
    __th_19 = cons([sym("lbl"), ".La_cc_verify"], __th_18)
    __th_20 = cons([sym("ldr-x"), 14, 15, 56], __th_19)
    __th_21 = cons([sym("ldr-x"), 6, 14, 0], __th_20)
    __th_22 = cons([sym("ldr-x"), 7, 14, 8], __th_21)
    __th_23 = cons([sym("eor-r"), 8, 8, 6], __th_22)
    __th_24 = cons([sym("eor-r"), 9, 9, 7], __th_23)
    __th_25 = cons([sym("orr-r"), 8, 8, 9], __th_24)
    return cons([sym("cbz"), 8, ".La_cc_decrypt"], __th_25)

# A mismatch returns 0 with the output untouched (open has written nothing). A match decrypts the input into the
# output in a keystream-only loop of its own (from the kept first batch at offset 320, then `.La_cd_batch`), which
# never reaches the hashing or verdict code again, and returns 1.
# local
def xa_a64cc_open_end(acc):
    __th_1 = acc
    __th_2 = cons([sym("movz"), 0, 0, 0], __th_1)
    __th_3 = cons([sym("b"), ".La_cc_exit"], __th_2)
    __th_4 = cons([sym("lbl"), ".La_cc_decrypt"], __th_3)
    __th_5 = cons([sym("ldr-x"), 0, 15, 32], __th_4)
    __th_6 = cons([sym("ldr-x"), 2, 15, 40], __th_5)
    __th_7 = cons([sym("ldr-x"), 1, 15, 48], __th_6)
    __th_8 = cons([sym("movz"), 3, 320, 0], __th_7)
    __th_9 = cons([sym("lbl"), ".La_cd_next"], __th_8)
    __th_10 = cons([sym("cbz"), 2, ".La_cd_done"], __th_9)
    __th_11 = cons([sym("cmp-i"), 3, 512], __th_10)
    __th_12 = cons([sym("bcond"), "hs", ".La_cd_batch"], __th_11)
    __th_13 = cons([sym("lbl"), ".La_cd_chunk"], __th_12)
    __th_14 = cons([sym("cmp-i"), 2, 16], __th_13)
    __th_15 = cons([sym("bcond"), "lo", ".La_cd_tail"], __th_14)
    __th_16 = cons([sym("ldr-q"), 24, 0, 0], __th_15)
    __th_17 = cons([sym("add-i"), 0, 0, 16], __th_16)
    __th_18 = cons([sym("sub-i"), 2, 2, 16], __th_17)
    __th_19 = cons([sym("ubfm"), 17, 3, 0, 8], __th_18)
    __th_20 = cons([sym("ldr-rq"), 25, 31, 17, 0], __th_19)
    __th_21 = cons([sym("v-eor"), 25, 25, 24], __th_20)
    __th_22 = cons([sym("str-q"), 25, 1, 0], __th_21)
    __th_23 = cons([sym("add-i"), 1, 1, 16], __th_22)
    __th_24 = cons([sym("add-i"), 3, 3, 16], __th_23)
    __th_25 = cons([sym("b"), ".La_cd_next"], __th_24)
    __th_26 = cons([sym("lbl"), ".La_cd_tail"], __th_25)
    __th_27 = cons([sym("movz"), 16, 0, 0], __th_26)
    __th_28 = cons([sym("lbl"), ".La_cd_byte"], __th_27)
    __th_29 = cons([sym("ldr-rb"), 6, 0, 16, 0], __th_28)
    __th_30 = cons([sym("add-r"), 17, 3, 16], __th_29)
    __th_31 = cons([sym("ubfm"), 17, 17, 0, 8], __th_30)
    __th_32 = cons([sym("ldr-rb"), 7, 31, 17, 0], __th_31)
    __th_33 = cons([sym("eor-r"), 7, 7, 6], __th_32)
    __th_34 = cons([sym("str-rb"), 7, 1, 16, 0], __th_33)
    __th_35 = cons([sym("add-i"), 16, 16, 1], __th_34)
    __th_36 = cons([sym("cmp-r"), 16, 2], __th_35)
    __th_37 = cons([sym("bcond"), "lo", ".La_cd_byte"], __th_36)
    __th_38 = cons([sym("lbl"), ".La_cd_done"], __th_37)
    return cons([sym("movz"), 0, 1, 0], __th_38)

# Wipe starting words and keystream two vectors at a time with zero in v0.
# local
def xa_a64cc_wipe_pairs(acc, i):
    if (i >= 32):
        return cons([sym("str-q"), 0, 31, 528], cons([sym("str-q"), 0, 31, 512], acc))
    else:
        return xa_a64cc_wipe_pairs(cons([sym("stp-q-off"), 0, 0, 31, i], acc), (i + 2))

# Emit the fused leaf with one NEON round loop, one Poly1305 block body and a shared wipe epilogue.
# local
def xa_a64cc_ir(lbl):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (lambda __th_7: cons([sym("mov-rr"), 15, 0], __th_7))(cons([sym("sub-i"), 31, 31, 544], __th_6))
                                            )(cons([sym("stp-d-off"), 14, 15, 31, 6], __th_5))
                                    )(cons([sym("stp-d-off"), 12, 13, 31, 4], __th_4))
                            )(cons([sym("stp-d-off"), 10, 11, 31, 2], __th_3))
                    )(cons([sym("stp-d-off"), 8, 9, 31, 0], __th_2))
            )(cons([sym("sub-i"), 31, 31, 64], __th_1))
    )([[sym("lbl"), lbl]])
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: cons([sym("movz"), 4, 0, 0], __th_4))(cons([sym("ldr-x"), 5, 15, 64], __th_3))
                    )(cons([sym("ldr-x"), 2, 15, 24], __th_2))
            )(cons([sym("ldr-x"), 0, 15, 16], __th_1))
    )(xa_a64cc_poly_key((
            lambda __th_1:
                (lambda __th_2: cons([sym("b"), ".La_cc_batch"], __th_2))(cons([sym("movz"), 4, 3, 0], __th_1))
        )(xa_a64cc_setup(a0))))
    a2 = xa_a64cc_phase(xa_a64cc_tail(xa_a64cc_chunks(a1)))
    a3 = xa_a64cc_open_end(xa_a64cc_tag(xa_a64cc_poly_block(a2)))
    wiped = xa_a64cc_wipe_pairs(xa_a64ae_wipe_all_vregs(cons([sym("lbl"), ".La_cc_exit"], a3)), 0)
    a4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            cons([sym("stp-q-off"), 0, 0, 31, 2], __th_7)
                                                    )(cons([sym("stp-q-off"), 0, 0, 31, 0], __th_6))
                                            )(cons([sym("ldp-d-off"), 14, 15, 31, 6], __th_5))
                                    )(cons([sym("ldp-d-off"), 12, 13, 31, 4], __th_4))
                            )(cons([sym("ldp-d-off"), 10, 11, 31, 2], __th_3))
                    )(cons([sym("ldp-d-off"), 8, 9, 31, 0], __th_2))
            )(cons([sym("add-i"), 31, 31, 544], __th_1))
    )(wiped)
    a5 = xa_a64ae_zero_gprs([6, 7, 8, 9, 10, 11, 12, 13, 14, 16, 17], a4)
    return reverse(
        xa_a64cc_batch(xa_a64cc_batch((
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: cons([sym("ret")], __th_3))(cons([sym("add-i"), 31, 31, 64], __th_2))
                )(cons([sym("cmp-i"), 0, 0], __th_1))
        )(a5), ".La_cc"), ".La_cd")
    )

# Rotating working-state register roles (i0 i1 i2 i3 i4) of double round `d` (period 5).
# local
def xa_a64ae_sha512_roles(d):
    return nth((d % 5), [[0, 1, 2, 3, 4], [3, 0, 4, 2, 1], [2, 3, 1, 4, 0], [4, 2, 0, 1, 3], [1, 4, 3, 0, 2]])

# Message register holding words 2(d + k) and 2(d + k) + 1.
# local
def xa_a64ae_sha512_wreg(d, k):
    return (24 + ((d + k) % 8))

# Emit double round `d` (rounds 2d, 2d + 1): add K + W, SHA512H / SHA512H2, and for d < 32 the SHA512SU0 / SHA512SU1
# expansion of the message pair used 8 double rounds later (K table base in x4).
# local
def xa_a64ae_sha512_dround(acc, d):
    r = xa_a64ae_sha512_roles(d)
    i0 = nth(0, r)
    i1 = nth(1, r)
    i2 = nth(2, r)
    i3 = nth(3, r)
    i4 = nth(4, r)
    w0 = xa_a64ae_sha512_wreg(d, 0)
    w1 = xa_a64ae_sha512_wreg(d, 1)
    w2 = xa_a64ae_sha512_wreg(d, 7)
    w3 = xa_a64ae_sha512_wreg(d, 4)
    w4 = xa_a64ae_sha512_wreg(d, 5)
    su = al_bool((d < 32))
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    cons([sym("v-add"), sym("d2"), i3, i3, 5], __th_6)
                                            )(cons([sym("v-ext"), 7, i1, i2, 8], __th_5))
                                    )(cons([sym("v-ext"), 5, 5, 5, 8], __th_4))
                            )(cons([sym("v-ext"), 6, i2, i3, 8], __th_3))
                    )(cons([sym("v-add"), sym("d2"), 5, 16, w0], __th_2))
            )(cons([sym("ldr-q"), 16, 4, (16 * d)], __th_1))
    )(acc)
    a1 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        cons([sym("v-sha512su0"), w0, w1], __th_2)
                )(cons([sym("v-ext"), 5, w3, w4, 8], __th_1))
        )(a0)
        if al_truthy(su)
        else a0
    )
    a2 = cons([sym("v-sha512h"), i3, 6, 7], a1)
    a3 = (cons([sym("v-sha512su1"), w0, w2, 5], a2) if al_truthy(su) else a2)
    __th_1 = a3
    __th_2 = cons([sym("v-add"), sym("d2"), i4, i1, i3], __th_1)
    return cons([sym("v-sha512h2"), i3, i1, i0], __th_2)

# Emit double rounds d..39.
# local
def xa_a64ae_sha512_drounds(acc, d):
    if (d > 39):
        return acc
    else:
        return xa_a64ae_sha512_drounds(xa_a64ae_sha512_dround(acc, d), (d + 1))

# Load message pair i..7 from `[x1 + 16 i]` into v(24 + i) and byte-reverse each 64-bit word.
# local
def xa_a64ae_load_wq(acc, i):
    if (i > 7):
        return acc
    else:
        return xa_a64ae_load_wq((
            lambda __th_1:
                (
                    lambda __th_2:
                        cons([sym("v-rev64"), (24 + i), (24 + i)], __th_2)
                )(cons([sym("ldr-q"), (24 + i), 1, (16 * i)], __th_1))
        )(acc), (i + 1))

# Emit `movi vN.2d, #0` for each register in `regs`.
# local
def xa_a64ae_zero_vregs(acc, regs):
    if (regs is None):
        return acc
    else:
        return xa_a64ae_zero_vregs(cons([sym("v-movi0"), head(regs)], acc), tail(regs))

# Emit `rt_sha512_blocks_hw` at label `lbl`; the scratch vector registers are zeroed before return.
# local
def xa_a64ae_sha512_ir(lbl):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    cons([sym("lbl"), ".La_sha512_blk"], __th_6)
                                            )(cons([sym("mov-rr"), 4, 3], __th_5))
                                    )(cons([sym("ldr-q"), 23, 0, 48], __th_4))
                            )(cons([sym("ldr-q"), 22, 0, 32], __th_3))
                    )(cons([sym("ldr-q"), 21, 0, 16], __th_2))
            )(cons([sym("ldr-q"), 20, 0, 0], __th_1))
    )([[sym("lbl"), lbl]])
    a1 = xa_a64ae_load_wq(a0, 0)
    a2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (lambda __th_5: cons([sym("v-mov"), 3, 23], __th_5))(cons([sym("v-mov"), 2, 22], __th_4))
                            )(cons([sym("v-mov"), 1, 21], __th_3))
                    )(cons([sym("v-mov"), 0, 20], __th_2))
            )(cons([sym("add-i"), 1, 1, 128], __th_1))
    )(a1)
    a3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    cons([sym("str-q"), 23, 0, 48], __th_10)
                                                                            )(cons([sym("str-q"), 22, 0, 32], __th_9))
                                                                    )(cons([sym("str-q"), 21, 0, 16], __th_8))
                                                            )(cons([sym("str-q"), 20, 0, 0], __th_7))
                                                    )(cons([sym("cbnz"), 2, ".La_sha512_blk"], __th_6))
                                            )(cons([sym("sub-i"), 2, 2, 1], __th_5))
                                    )(cons([sym("v-add"), sym("d2"), 23, 23, 3], __th_4))
                            )(cons([sym("v-add"), sym("d2"), 22, 22, 2], __th_3))
                    )(cons([sym("v-add"), sym("d2"), 21, 21, 1], __th_2))
            )(cons([sym("v-add"), sym("d2"), 20, 20, 0], __th_1))
    )(xa_a64ae_sha512_drounds(a2, 0))
    return reverse(
        (
            lambda __th_1:
                (lambda __th_2: cons([sym("ret")], __th_2))(cons([sym("movz"), 0, 1, 0], __th_1))
        )(xa_a64ae_zero_vregs(a3, [0, 1, 2, 3, 4, 5, 6, 7, 16, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31]))
    )

# Add flags for each required AT_HWCAP bit, stopping at the first missing bit.
# local
def xa_a64ae_cap_flags(caps, ret_lbl, acc):
    if (caps is None):
        return acc
    else:
        return xa_a64ae_cap_flags(tail(caps), ret_lbl, cons([sym("movz"), 0, nth(1, head(caps)), 0], cons([sym("tbz"), 11, caar(caps), ret_lbl], acc)))

# Emit a Linux feature probe with an exact environment override.
# Standalone executables (`rt_cli_envp` != 0) walk envp and auxv; `--lib` builds (`rt_cli_envp` == 0) decode a
# caller-supplied `(AT_HWCAP << 1) | 1` word in x0 (x0 == 0 returns 1 portable).
# local
def xa_a64ae_cap_probe(lbl, env, caps):
    a0 = xa_a64ae_stack_str(cons([sym("sub-i"), 31, 31, 32], [[sym("lbl"), lbl]]), env, 0)
    p = (".La_" + lbl)
    env_lbl = (p + "_env")
    cmp_lbl = (p + "_cmp")
    aux_lbl = (p + "_aux")
    cap_lbl = (p + "_cap")
    ret_lbl = (p + "_ret")
    return reverse(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        (
                                                                                                            lambda __th_13:
                                                                                                                (
                                                                                                                    lambda __th_14:
                                                                                                                        (
                                                                                                                            lambda __th_15:
                                                                                                                                (
                                                                                                                                    lambda __th_16:
                                                                                                                                        (
                                                                                                                                            lambda __th_17:
                                                                                                                                                (
                                                                                                                                                    lambda __th_18:
                                                                                                                                                        (
                                                                                                                                                            lambda __th_19:
                                                                                                                                                                (
                                                                                                                                                                    lambda __th_20:
                                                                                                                                                                        (
                                                                                                                                                                            lambda __th_21:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda __th_22:
                                                                                                                                                                                        (
                                                                                                                                                                                            lambda __th_23:
                                                                                                                                                                                                (
                                                                                                                                                                                                    lambda __th_24:
                                                                                                                                                                                                        (
                                                                                                                                                                                                            lambda __th_25:
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    lambda __th_26:
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            lambda __th_27:
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    lambda __th_28:
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            lambda __th_29:
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    lambda __th_30:
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            lambda __th_31:
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    lambda __th_32:
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            lambda __th_33:
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    lambda __th_34:
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            lambda __th_35:
                                                                                                                                                                                                                                                                                                (lambda __th_36: cons([sym("ret")], __th_36))(cons([sym("add-i"), 31, 31, 32], __th_35))
                                                                                                                                                                                                                                                                                        )(cons([sym("lbl"), ret_lbl], __th_34))
                                                                                                                                                                                                                                                                                )(xa_a64ae_cap_flags(caps, ret_lbl, __th_33))
                                                                                                                                                                                                                                                                        )(cons([sym("lbl"), cap_lbl], __th_32))
                                                                                                                                                                                                                                                                )(cons([sym("bcond"), "ne", aux_lbl], __th_31))
                                                                                                                                                                                                                                                        )(cons([sym("cmp-i"), 10, 16], __th_30))
                                                                                                                                                                                                                                                )(cons([sym("cbz"), 10, ret_lbl], __th_29))
                                                                                                                                                                                                                                        )(cons([sym("add-i"), 9, 9, 16], __th_28))
                                                                                                                                                                                                                                )(cons([sym("ldr-x"), 11, 9, 8], __th_27))
                                                                                                                                                                                                                        )(cons([sym("ldr-x"), 10, 9, 0], __th_26))
                                                                                                                                                                                                                )(cons([sym("lbl"), aux_lbl], __th_25))
                                                                                                                                                                                                        )(cons([sym("b"), ret_lbl], __th_24))
                                                                                                                                                                                                )(cons([sym("bcond"), "lo", cmp_lbl], __th_23))
                                                                                                                                                                                        )(cons([sym("cmp-i"), 11, (1 + al_len(env))], __th_22))
                                                                                                                                                                                )(cons([sym("add-i"), 11, 11, 1], __th_21))
                                                                                                                                                                        )(cons([sym("add-i"), 10, 10, 1], __th_20))
                                                                                                                                                                )(cons([sym("cbz"), 13, ret_lbl], __th_19))
                                                                                                                                                        )(cons([sym("bcond"), "ne", env_lbl], __th_18))
                                                                                                                                                )(cons([sym("cmp-r"), 12, 13], __th_17))
                                                                                                                                        )(cons([sym("ldr-rb"), 13, 31, 11, 0], __th_16))
                                                                                                                                )(cons([sym("ldr-b"), 12, 10, 0], __th_15))
                                                                                                                        )(cons([sym("lbl"), cmp_lbl], __th_14))
                                                                                                                )(cons([sym("movz"), 11, 0, 0], __th_13))
                                                                                                        )(cons([sym("cbz"), 10, aux_lbl], __th_12))
                                                                                                )(cons([sym("add-i"), 9, 9, 8], __th_11))
                                                                                        )(cons([sym("ldr-x"), 10, 9, 0], __th_10))
                                                                                )(cons([sym("lbl"), env_lbl], __th_9))
                                                                        )(cons([sym("b"), cap_lbl], __th_8))
                                                                )(cons([sym("ubfm"), 11, 11, 1, 63], __th_7))
                                                        )(cons([sym("cbz"), 11, ret_lbl], __th_6))
                                                )(cons([sym("cbnz"), 9, env_lbl], __th_5))
                                        )(cons([sym("movz"), 0, 1, 0], __th_4))
                                )(cons([sym("mov-rr"), 11, 0], __th_3))
                        )(cons([sym("ldr-x"), 9, 9, 0], __th_2))
                )(cons([sym("adr-lbl"), 9, "rt_cli_envp"], __th_1))
        )(a0)
    )

# Load or store the 25 lanes as individual 64-bit words, without reaching past the 200-byte state.
# local
def xa_a64kk_lanes(acc, op, i):
    if al_num_eq(i, 25):
        return acc
    else:
        return xa_a64kk_lanes(cons([op, i, 0, (8 * i)], acc), op, (i + 1))

# Compute all five original column parities before changing any state lane.
# local
def xa_a64kk_parity(acc, x):
    if al_num_eq(x, 5):
        return acc
    else:
        c = (25 + x)
        return xa_a64kk_parity((
            lambda __th_1:
                (
                    lambda __th_2:
                        cons([sym("v-eor3"), c, c, (x + 15), (x + 20)], __th_2)
                )(cons([sym("v-eor3"), c, x, (x + 5), (x + 10)], __th_1))
        )(acc), (x + 1))

# XOR theta's column adjustment into each of the five lanes of the column.
# local
def xa_a64kk_xor_column(acc, i):
    if (i >= 25):
        return acc
    else:
        return xa_a64kk_xor_column(cons([sym("v-eor"), i, i, 30], acc), (i + 5))

# Apply theta to each column with D[x] = C[x-1] ^ rotl(C[x+1], 1).
# local
def xa_a64kk_theta(acc, x):
    if al_num_eq(x, 5):
        return acc
    else:
        a0 = cons([sym("v-rax1"), 30, (25 + ((x + 4) % 5)), (25 + ((x + 1) % 5))], acc)
        return xa_a64kk_theta(xa_a64kk_xor_column(a0, x), (x + 1))

# Walk the single 24-lane pi cycle backwards, so the source still holds its original value. Lane 0 is fixed;
# lane 1 was saved in v30 before it was overwritten on the first iteration.
# local
def xa_a64kk_rhopi(acc, dst, rho):
    y = (dst % 5)
    x = ((75 + (3 * (al_wrap(((dst - y) // 5)) - (3 * y)))) % 5)
    src = (x + (5 * y))
    a0 = cons([sym("v-xar"), dst, (30 if al_num_eq(src, 1) else src), 31, (64 - nth(src, rho))], acc)
    if al_num_eq(src, 1):
        return a0
    else:
        return xa_a64kk_rhopi(a0, src, rho)

# Update chi one row at a time, saving its first two lanes for the wraparound operands.
# local
def xa_a64kk_chi(acc, i):
    if al_num_eq(i, 25):
        return acc
    else:
        x = (i % 5)
        a0 = (
            (
                lambda __th_1:
                    (lambda __th_2: cons([sym("v-mov"), 26, (i + 1)], __th_2))(cons([sym("v-mov"), 25, i], __th_1))
            )(acc)
            if al_num_eq(x, 0)
            else acc
        )
        b1 = (25 if al_num_eq(x, 4) else (i + 1))
        b2 = (25 if al_num_eq(x, 3) else (26 if al_num_eq(x, 4) else (i + 2)))
        return xa_a64kk_chi(cons([sym("v-bcax"), i, i, b2, b1], a0), (i + 1))

# Emit a constant-time 24-round Keccak permutation for rt_keccak1x_hw(stp, round-constants).
# local
def xa_a64kk_ir(lbl):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            cons([sym("stp-d-off"), 14, 15, 31, 6], __th_5)
                                    )(cons([sym("stp-d-off"), 12, 13, 31, 4], __th_4))
                            )(cons([sym("stp-d-off"), 10, 11, 31, 2], __th_3))
                    )(cons([sym("stp-d-off"), 8, 9, 31, 0], __th_2))
            )(cons([sym("sub-i"), 31, 31, 64], __th_1))
    )([[sym("lbl"), lbl]])
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            cons([sym("lbl"), ".La_keccak_round"], __th_3)
                    )(cons([sym("v-movi0"), 31], __th_2))
            )(cons([sym("movz"), 2, 24, 0], __th_1))
    )(xa_a64kk_lanes(a0, sym("ldr-d"), 0))
    a2 = cons([sym("v-mov"), 30, 1], xa_a64kk_theta(xa_a64kk_parity(a1, 0), 0))
    a3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            cons([sym("cbnz"), 2, ".La_keccak_round"], __th_5)
                                    )(cons([sym("sub-i"), 2, 2, 1], __th_4))
                            )(cons([sym("add-i"), 1, 1, 8], __th_3))
                    )(cons([sym("v-eor"), 0, 0, 30], __th_2))
            )(cons([sym("ldr-d"), 30, 1, 0], __th_1))
    )(xa_a64kk_chi(xa_a64kk_rhopi(a2, 1, xa_air_rt_w1d_kk_rho()), 0))
    return reverse(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (lambda __th_11: cons([sym("ret")], __th_11))(cons([sym("movz"), 0, 1, 0], __th_10))
                                                                                )(cons([sym("add-i"), 31, 31, 64], __th_9))
                                                                        )(cons([sym("str-q"), 0, 31, 48], __th_8))
                                                                )(cons([sym("str-q"), 0, 31, 32], __th_7))
                                                        )(cons([sym("str-q"), 0, 31, 16], __th_6))
                                                )(cons([sym("str-q"), 0, 31, 0], __th_5))
                                        )(cons([sym("ldp-d-off"), 14, 15, 31, 6], __th_4))
                                )(cons([sym("ldp-d-off"), 12, 13, 31, 4], __th_3))
                        )(cons([sym("ldp-d-off"), 10, 11, 31, 2], __th_2))
                )(cons([sym("ldp-d-off"), 8, 9, 31, 0], __th_1))
        )(xa_a64ae_wipe_all_vregs(xa_a64kk_lanes(a3, sym("str-d"), 0)))
    )

# Form the low 64 bits of each product from the low product and the two cross products.
# local
def xa_a64pq_mul(d, a, b, acc):
    __th_1 = acc
    __th_2 = cons([sym("v-rev64-s4"), 16, b], __th_1)
    __th_3 = cons([sym("v-mul"), sym("s4"), 16, a, 16], __th_2)
    __th_4 = cons([sym("v-addp-s4"), 16, 16, 16], __th_3)
    __th_5 = cons([sym("v-uzp1-s4"), 17, a, a], __th_4)
    __th_6 = cons([sym("v-uzp1-s4"), 18, b, b], __th_5)
    __th_7 = cons([sym("v-umull-s2"), d, 17, 18], __th_6)
    __th_8 = cons([sym("v-shll-s2"), 16, 16], __th_7)
    return cons([sym("v-add"), sym("d2"), d, d, 16], __th_8)

# Emit a signed right shift, optionally wrapping its input to a signed 61-bit fixnum first.
# local
def xa_a64pq_shift(d, src, sh, wrap, acc):
    if al_truthy(wrap):
        __th_1 = acc
        __th_2 = cons([sym("v-shl-d2"), d, src, 3], __th_1)
        return cons([sym("v-sshr"), sym("d2"), d, d, (sh + 3)], __th_2)
    else:
        return cons([sym("v-sshr"), sym("d2"), d, src, sh], acc)

# Emit Montgomery reduction using q in v21.2s and the low-word inverse in v22.2s.
# local
def xa_a64pq_mont(d, src, kem, wrap, acc):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    cons([sym("v-mul"), sym("s2"), 16, 16, 22], __th_2)
            )(cons([sym("v-uzp1-s4"), 16, src, src], __th_1))
    )(acc)
    a1 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        cons([sym("v-sshr"), sym("s2"), 16, 16, 16], __th_2)
                )(cons([sym("v-shl-s2"), 16, 16, 16], __th_1))
        )(a0)
        if al_truthy(kem)
        else a0
    )
    return xa_a64pq_shift(d, d, (16 if al_truthy(kem) else 32), wrap, (
        lambda __th_1:
            (
                lambda __th_2:
                    cons([sym("v-sub"), sym("d2"), d, src, 16], __th_2)
            )(cons([sym("v-smull-s2"), 16, 16, 21], __th_1))
    )(a1))

# Broadcast a nonnegative 32-bit constant through x12.
# local
def xa_a64pq_const(arr, vd, n, acc):
    a0 = cons([sym("movz"), 12, (n & 65535), 0], acc)
    return cons(
        [sym("v-dup-gpr"), arr, vd, 12],
        (cons([sym("movk"), 12, (n >> 16), 1], a0) if (n > 65535) else a0)
    )

# Set up the modulus, Montgomery inverse and rounded reduction constants.
# local
def xa_a64pq_constants(kem, acc):
    q = (3329 if al_truthy(kem) else 8380417)
    __th_1 = acc
    __th_2 = xa_a64pq_const(sym("d2"), 20, q, __th_1)
    __th_3 = cons([sym("v-dup-gpr"), sym("s2"), 21, 12], __th_2)
    __th_4 = xa_a64pq_const(sym("s2"), 22, (62209 if al_truthy(kem) else 58728449), __th_3)
    return xa_a64pq_const(sym("d2"), 23, (33554432 if al_truthy(kem) else 4194304), __th_4)

# Emit ML-DSA reduce32 or ML-KEM Barrett on d. Wrapped reduce32 is used by pqmul.
# local
def xa_a64pq_reduce(d, kem, wrap, acc):
    a0 = (xa_a64pq_mul(19, d, 24, acc) if al_truthy(kem) else cons([sym("v-mov"), 19, d], acc))
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    cons([sym("v-sub"), sym("d2"), d, d, 19], __th_4)
                            )(xa_a64pq_mul(19, 19, 20, __th_3))
                    )(xa_a64pq_shift(19, 19, (26 if al_truthy(kem) else 23), wrap, __th_2))
            )(cons([sym("v-add"), sym("d2"), 19, 19, 23], __th_1))
    )(a0)
    if al_truthy(wrap):
        return xa_a64pq_shift(d, d, 0, True, a1)
    else:
        return a1

# Emit one butterfly on v0, v1 using the broadcast twiddle in v25.
# The two ML-KEM inverse layers that reduce their sum are selected by public step.
# local
def xa_a64pq_butterfly(p, kem, inv, acc):
    if al_truthy(inv):
        a0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: xa_a64pq_mont(1, 1, kem, None, __th_4))(xa_a64pq_mul(1, 1, 25, __th_3))
                        )(cons(
                                ([sym("v-sub"), sym("d2"), 1, 1, 0] if al_truthy(kem) else [sym("v-sub"), sym("d2"), 1, 0, 1]),
                                __th_2
                            ))
                )(cons([sym("v-add"), sym("d2"), 2, 0, 1], __th_1))
        )(acc)
        a1 = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (
                                                lambda __th_5:
                                                    cons([sym("lbl"), (p + "red")], __th_5)
                                            )(cons([sym("bcond"), "ne", (p + "sum")], __th_4))
                                    )(cons([sym("cmp-i"), 3, 256], __th_3))
                            )(cons([sym("bcond"), "eq", (p + "red")], __th_2))
                    )(cons([sym("cmp-i"), 3, 64], __th_1))
            )(a0)
            if al_truthy(kem)
            else a0
        )
        __th_1 = a1
        __th_2 = xa_a64pq_reduce(2, kem, None, __th_1)
        __th_3 = cons([sym("lbl"), (p + "sum")], __th_2)
        return cons([sym("v-mov"), 0, 2], __th_3)
    else:
        a0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                cons([sym("v-mov"), 1, 2], __th_5)
                                        )(cons([sym("v-add"), sym("d2"), 0, 0, 1], __th_4))
                                )(cons([sym("v-sub"), sym("d2"), 2, 0, 1], __th_3))
                        )(xa_a64pq_mont(1, 1, kem, None, __th_2))
                )(xa_a64pq_mul(1, 1, 25, __th_1))
        )(acc)
        if al_truthy(kem):
            return a0
        else:
            __th_1 = a0
            __th_2 = xa_a64pq_reduce(0, None, None, __th_1)
            return xa_a64pq_reduce(1, None, None, __th_2)

# Load or store the two butterfly sides. ML-DSA's step 1 uses one lane from each side.
# local
def xa_a64pq_ntt_io(p, kem, store, acc):
    qop = (sym("str-q") if al_truthy(store) else sym("ldr-q"))
    dop = (sym("str-d") if al_truthy(store) else sym("ldr-d"))
    wide = (p + ("storeq" if al_truthy(store) else "loadq"))
    end = (p + ("stored" if al_truthy(store) else "loadd"))
    a0 = (
        acc
        if al_truthy(kem)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (lambda __th_6: cons([sym("lbl"), wide], __th_6))(cons([sym("b"), end], __th_5))
                                        )(cons([dop, 1, 5, 0], __th_4))
                                )(cons([dop, 0, 4, 0], __th_3))
                        )(cons([sym("bcond"), "ne", wide], __th_2))
                )(cons([sym("cmp-i"), 3, 8], __th_1))
        )(acc)
    )
    __th_1 = a0
    __th_2 = cons([qop, 0, 4, 0], __th_1)
    __th_3 = cons([qop, 1, 5, 0], __th_2)
    return cons([sym("lbl"), end], __th_3)

# Emit the public layer, block and butterfly loops for one transform.
# x3 is step in bytes, x4/x5 walk each block, x6 is the lower half's end and x9 walks zetas.
# local
def xa_a64pq_ntt_layers(p, kem, inv, acc):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (lambda __th_6: cons([sym("movz"), 11, 16, 0], __th_6))(cons([sym("mov-rr"), 4, 0], __th_5))
                                    )(cons([sym("lbl"), (p + "layer")], __th_4))
                            )(cons(
                                    (
                                        [sym("movz"), 10, (127 if al_truthy(kem) else 255), 0]
                                        if al_truthy(inv)
                                        else [sym("add-i"), 9, 2, 4]
                                    ),
                                    __th_3
                                ))
                    )(cons([sym("movz"), 3, ((16 if al_truthy(kem) else 8) if al_truthy(inv) else 1024), 0], __th_2))
            )(cons([sym("add-i"), 7, 0, 2048], __th_1))
    )(acc)
    a1 = (
        a0
        if al_truthy(kem)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        cons([sym("lbl"), (p + "stride")], __th_4)
                                )(cons([sym("movz"), 11, 8, 0], __th_3))
                        )(cons([sym("bcond"), "ne", (p + "stride")], __th_2))
                )(cons([sym("cmp-i"), 3, 8], __th_1))
        )(a0)
    )
    a2 = (cons([sym("add-r-lsl"), 9, 2, 10, 2], a1) if al_truthy(inv) else a1)
    a3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            cons(([sym("sub-i"), 9, 9, 4] if al_truthy(inv) else [sym("add-i"), 9, 9, 4]), __th_5)
                                    )(cons([sym("ldrsw-x"), 12, 9, 0], __th_4))
                            )(cons([sym("mov-rr"), 6, 5], __th_3))
                    )(cons([sym("add-r"), 5, 4, 3], __th_2))
            )(cons([sym("lbl"), (p + "block")], __th_1))
    )(a2)
    a4 = (cons([sym("neg-r"), 12, 12], a3) if (al_truthy(inv) and (not al_truthy(kem))) else a3)
    a5 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    cons([sym("bcond"), "ne", (p + "block")], __th_12)
                                                                                            )(cons([sym("cmp-r"), 4, 7], __th_11))
                                                                                    )(cons([sym("mov-rr"), 4, 5], __th_10))
                                                                            )(cons([sym("bcond"), "ne", (p + "pair")], __th_9))
                                                                    )(cons([sym("cmp-r"), 4, 6], __th_8))
                                                            )(cons([sym("add-r"), 5, 5, 11], __th_7))
                                                    )(cons([sym("add-r"), 4, 4, 11], __th_6))
                                            )(xa_a64pq_ntt_io(p, kem, True, __th_5))
                                    )(xa_a64pq_butterfly(p, kem, inv, __th_4))
                            )(xa_a64pq_ntt_io(p, kem, None, __th_3))
                    )(cons([sym("lbl"), (p + "pair")], __th_2))
            )(cons([sym("v-dup-gpr"), sym("d2"), 25, 12], __th_1))
    )(a4)
    if al_truthy(inv):
        __th_1 = a5
        __th_2 = cons([sym("ubfm"), 10, 10, 1, 63], __th_1)
        __th_3 = cons([sym("add-r"), 3, 3, 3], __th_2)
        __th_4 = cons([sym("cmp-i"), 3, (1024 if al_truthy(kem) else 2048)], __th_3)
        return cons([sym("bcond"), "ne", (p + "layer")], __th_4)
    else:
        __th_1 = a5
        __th_2 = cons([sym("ubfm"), 3, 3, 1, 63], __th_1)
        __th_3 = cons([sym("cmp-i"), 3, (16 if al_truthy(kem) else 8)], __th_2)
        return cons([sym("bcond"), "hs", (p + "layer")], __th_3)

# Finish the ML-KEM inverse with layer 128 fused with its two Montgomery scales.
# local
def xa_a64pq_kem_inv_final(acc, p):
    __th_1 = acc
    __th_2 = xa_a64pq_const(sym("d2"), 25, 1441, __th_1)
    __th_3 = xa_a64pq_const(sym("d2"), 26, 1397, __th_2)
    __th_4 = cons([sym("mov-rr"), 4, 0], __th_3)
    __th_5 = cons([sym("add-i"), 5, 0, 1024], __th_4)
    __th_6 = cons([sym("mov-rr"), 6, 5], __th_5)
    __th_7 = cons([sym("lbl"), (p + "scale")], __th_6)
    __th_8 = cons([sym("ldr-q"), 0, 4, 0], __th_7)
    __th_9 = cons([sym("ldr-q"), 1, 5, 0], __th_8)
    __th_10 = cons([sym("v-add"), sym("d2"), 2, 0, 1], __th_9)
    __th_11 = cons([sym("v-sub"), sym("d2"), 1, 1, 0], __th_10)
    __th_12 = xa_a64pq_mul(0, 2, 25, __th_11)
    __th_13 = xa_a64pq_mul(1, 1, 26, __th_12)
    __th_14 = xa_a64pq_mont(0, 0, True, None, __th_13)
    __th_15 = xa_a64pq_mont(1, 1, True, None, __th_14)
    __th_16 = cons([sym("str-q"), 0, 4, 0], __th_15)
    __th_17 = cons([sym("str-q"), 1, 5, 0], __th_16)
    __th_18 = cons([sym("add-i"), 4, 4, 16], __th_17)
    __th_19 = cons([sym("add-i"), 5, 5, 16], __th_18)
    __th_20 = cons([sym("cmp-r"), 4, 6], __th_19)
    return cons([sym("bcond"), "ne", (p + "scale")], __th_20)

# Finish the remaining modes with the scalar routine's last reduction/scale and fixnum normalization.
# local
def xa_a64pq_ntt_final(p, kem, inv, acc):
    if (al_truthy(kem) and al_truthy(inv)):
        return xa_a64pq_kem_inv_final(acc, p)
    else:
        a0 = (xa_a64pq_const(sym("d2"), 25, 41978, acc) if al_truthy(inv) else acc)
        a1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                cons([sym("ldr-q"), 0, 4, 0], __th_3)
                        )(cons([sym("lbl"), (p + "scale")], __th_2))
                )(cons([sym("mov-rr"), 4, 0], __th_1))
        )(a0)
        a2 = ((
            lambda __th_1:
                (lambda __th_2: xa_a64pq_mont(0, 0, None, None, __th_2))(xa_a64pq_mul(0, 0, 25, __th_1))
        )(a1) if al_truthy(inv) else (xa_a64pq_reduce(0, True, None, a1) if al_truthy(kem) else a1))
        __th_1 = a2
        __th_2 = xa_a64pq_shift(0, 0, 0, True, __th_1)
        __th_3 = cons([sym("str-q"), 0, 4, 0], __th_2)
        __th_4 = cons([sym("add-i"), 4, 4, 16], __th_3)
        __th_5 = cons([sym("cmp-r"), 4, 7], __th_4)
        return cons([sym("bcond"), "ne", (p + "scale")], __th_5)

# Emit one NTT mode and share register clearing and return across all four modes.
# local
def xa_a64pq_ntt_mode(p, kem, inv, acc):
    a0 = xa_a64pq_constants(kem, cons([sym("lbl"), p], acc))
    a1 = (xa_a64pq_const(sym("d2"), 24, 20159, a0) if al_truthy(kem) else a0)
    __th_1 = a1
    __th_2 = xa_a64pq_ntt_layers(p, kem, inv, __th_1)
    __th_3 = xa_a64pq_ntt_final(p, kem, inv, __th_2)
    return cons([sym("b"), ".La_pqn_done"], __th_3)

# Clear the vector registers that held polynomial data before returning.
# local
def xa_a64pq_clear(regs, acc):
    return xa_a64ae_zero_vregs(acc, regs)

# Emit rt_ntt_avx2 (vp, mode, zetas, x86_aux) -> 1 for a validated mode 0..3.
# local
def xa_a64pq_ntt_ir(lbl):
    return reverse(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        (
                                                                                                            lambda __th_13:
                                                                                                                (lambda __th_14: cons([sym("ret")], __th_14))(cons([sym("movz"), 0, 1, 0], __th_13))
                                                                                                        )(xa_a64pq_clear([0, 1, 2, 16, 17, 18, 19, 25], __th_12))
                                                                                                )(cons([sym("lbl"), ".La_pqn_done"], __th_11))
                                                                                        )(xa_a64pq_ntt_mode(".La_pqn_ki", True, True, __th_10))
                                                                                )(xa_a64pq_ntt_mode(".La_pqn_kf", True, None, __th_9))
                                                                        )(xa_a64pq_ntt_mode(".La_pqn_di", None, True, __th_8))
                                                                )(xa_a64pq_ntt_mode(".La_pqn_df", None, None, __th_7))
                                                        )(cons([sym("b"), ".La_pqn_ki"], __th_6))
                                                )(cons([sym("bcond"), "eq", ".La_pqn_kf"], __th_5))
                                        )(cons([sym("cmp-i"), 1, 2], __th_4))
                                )(cons([sym("bcond"), "eq", ".La_pqn_di"], __th_3))
                        )(cons([sym("cmp-i"), 1, 1], __th_2))
                )(cons([sym("cbz"), 1, ".La_pqn_df"], __th_1))
        )([[sym("lbl"), lbl]])
    )

# Emit ML-DSA pointwise multiplication, optionally accumulating with reduce32.
# Offsets are traversed in increasing order as in the portable runtime.
# local
def xa_a64pq_mul_dsa(acc):
    __th_1 = acc
    __th_2 = xa_a64pq_constants(None, __th_1)
    __th_3 = cons([sym("add-i"), 6, 0, 2048], __th_2)
    __th_4 = cons([sym("lbl"), ".La_pqm_dsa"], __th_3)
    __th_5 = cons([sym("ldr-q"), 0, 1, 0], __th_4)
    __th_6 = cons([sym("ldr-q"), 1, 2, 0], __th_5)
    __th_7 = xa_a64pq_mul(0, 0, 1, __th_6)
    __th_8 = xa_a64pq_mont(0, 0, None, True, __th_7)
    __th_9 = cons([sym("cbz"), 3, ".La_pqm_store"], __th_8)
    __th_10 = cons([sym("ldr-q"), 1, 0, 0], __th_9)
    __th_11 = cons([sym("v-add"), sym("d2"), 0, 0, 1], __th_10)
    __th_12 = xa_a64pq_reduce(0, None, True, __th_11)
    __th_13 = cons([sym("lbl"), ".La_pqm_store"], __th_12)
    __th_14 = cons([sym("str-q"), 0, 0, 0], __th_13)
    __th_15 = cons([sym("add-i"), 0, 0, 16], __th_14)
    __th_16 = cons([sym("add-i"), 1, 1, 16], __th_15)
    __th_17 = cons([sym("add-i"), 2, 2, 16], __th_16)
    __th_18 = cons([sym("cmp-r"), 0, 6], __th_17)
    __th_19 = cons([sym("bcond"), "ne", ".La_pqm_dsa"], __th_18)
    return cons([sym("b"), ".La_pqm_done"], __th_19)

# Emit one ML-KEM coefficient pair at a time, summing products over the public term count first.
# v4 holds S00/S11; v5 holds the two halves of S01 until their horizontal sum.
# local
def xa_a64pq_mul_kem(acc):
    __th_1 = acc
    __th_2 = cons([sym("lbl"), ".La_pqm_kem"], __th_1)
    __th_3 = xa_a64pq_constants(True, __th_2)
    __th_4 = cons([sym("ubfm"), 3, 3, 2, 63], __th_3)
    __th_5 = cons([sym("add-i"), 6, 0, 2048], __th_4)
    __th_6 = cons([sym("lbl"), ".La_pqm_pair"], __th_5)
    __th_7 = cons([sym("mov-rr"), 7, 1], __th_6)
    __th_8 = cons([sym("mov-rr"), 9, 2], __th_7)
    __th_9 = cons([sym("mov-rr"), 10, 3], __th_8)
    __th_10 = cons([sym("v-movi0"), 4], __th_9)
    __th_11 = cons([sym("v-movi0"), 5], __th_10)
    __th_12 = cons([sym("lbl"), ".La_pqm_term"], __th_11)
    __th_13 = cons([sym("ldr-q"), 0, 7, 0], __th_12)
    __th_14 = cons([sym("ldr-q"), 1, 9, 0], __th_13)
    __th_15 = xa_a64pq_mul(2, 0, 1, __th_14)
    __th_16 = cons([sym("v-add"), sym("d2"), 4, 4, 2], __th_15)
    __th_17 = cons([sym("v-ext"), 1, 1, 1, 8], __th_16)
    __th_18 = xa_a64pq_mul(2, 0, 1, __th_17)
    __th_19 = cons([sym("v-add"), sym("d2"), 5, 5, 2], __th_18)
    __th_20 = cons([sym("add-r"), 7, 7, 4], __th_19)
    __th_21 = cons([sym("add-i"), 9, 9, 2048], __th_20)
    __th_22 = cons([sym("sub-i"), 10, 10, 1], __th_21)
    __th_23 = cons([sym("cbnz"), 10, ".La_pqm_term"], __th_22)
    __th_24 = cons([sym("ldrsw-x"), 12, 5, 0], __th_23)
    __th_25 = cons([sym("v-dup-gpr"), sym("d2"), 25, 12], __th_24)
    __th_26 = cons([sym("v-dup-elt"), sym("d2"), 0, 4, 1], __th_25)
    __th_27 = xa_a64pq_mont(0, 0, True, True, __th_26)
    __th_28 = xa_a64pq_mul(0, 0, 25, __th_27)
    __th_29 = cons([sym("v-add"), sym("d2"), 0, 0, 4], __th_28)
    __th_30 = cons([sym("v-ext"), 1, 5, 5, 8], __th_29)
    __th_31 = cons([sym("v-add"), sym("d2"), 1, 1, 5], __th_30)
    __th_32 = xa_a64pq_mont(0, 0, True, True, __th_31)
    __th_33 = xa_a64pq_mont(1, 1, True, True, __th_32)
    __th_34 = cons([sym("v-zip1-d"), 0, 0, 1], __th_33)
    __th_35 = cons([sym("str-q"), 0, 0, 0], __th_34)
    __th_36 = cons([sym("add-i"), 0, 0, 16], __th_35)
    __th_37 = cons([sym("add-i"), 1, 1, 16], __th_36)
    __th_38 = cons([sym("add-i"), 2, 2, 16], __th_37)
    __th_39 = cons([sym("add-i"), 5, 5, 8], __th_38)
    __th_40 = cons([sym("cmp-r"), 0, 6], __th_39)
    return cons([sym("bcond"), "ne", ".La_pqm_pair"], __th_40)

# Emit rt_pqmul_avx2 (d, a, b, ctl, a_stride, signed_zetas) -> 1 for the validated spec.
# local
def xa_a64pq_mul_ir(lbl):
    return reverse(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (lambda __th_8: cons([sym("ret")], __th_8))(cons([sym("movz"), 0, 1, 0], __th_7))
                                                        )(xa_a64pq_clear([0, 1, 2, 4, 5, 16, 17, 18, 19, 25], __th_6))
                                                )(cons([sym("lbl"), ".La_pqm_done"], __th_5))
                                        )(xa_a64pq_mul_kem(__th_4))
                                )(xa_a64pq_mul_dsa(__th_3))
                        )(cons([sym("bcond"), "hs", ".La_pqm_kem"], __th_2))
                )(cons([sym("cmp-i"), 3, 2], __th_1))
        )([[sym("lbl"), lbl]])
    )

# Hand-written AArch64 IR for the `a64-aead-hw` runtime stub `fname`, labelled `lbl`; raises for unknown names.
def xa_a64_aead_leaf_ir(fname, lbl):
    if al_equal(fname, "rt_aead_hw_probe"):
        return xa_a64ae_cap_probe(lbl, "ALIEN_NO_HW_AEAD=1", [[1, 65], [3, 65], [4, 67]])
    elif al_equal(fname, "rt_aead_aes128_ecb_hw"):
        return xa_a64ae_ecb_ir(lbl)
    elif al_equal(fname, "rt_aead_aes_ecb_hw"):
        return xa_a64ae_ecb_gen_ir(lbl)
    elif al_equal(fname, "rt_aead_aes128_cbcmac_hw"):
        return xa_a64ae_cbcmac_ir(lbl)
    elif al_equal(fname, "rt_aead_aes128_ctr_hw"):
        return xa_a64ae_ctr_ir(lbl)
    elif al_equal(fname, "rt_aead_aes128_gcm_hw"):
        return xa_a64ae_gcm_ir(lbl, 10, ".La_g128")
    elif al_equal(fname, "rt_aead_aes256_gcm_hw"):
        return xa_a64ae_gcm_ir(lbl, 14, ".La_g256")
    elif al_equal(fname, "rt_aead_chacha20_avx2"):
        return xa_a64cc_ir(lbl)
    elif al_equal(fname, "rt_sha512_hw_probe"):
        return xa_a64ae_cap_probe(lbl, "ALIEN_NO_HW_SHA=1", [[21, 3]])
    elif al_equal(fname, "rt_pqc_hw_probe"):
        return xa_a64ae_cap_probe(lbl, "ALIEN_NO_HW_PQC=1", [[1, 3], [17, 7]])
    elif al_equal(fname, "rt_keccak1x_hw"):
        return xa_a64kk_ir(lbl)
    elif al_equal(fname, "rt_ntt_avx2"):
        return cons([sym("lbl"), "rt_ntt_a64"], xa_a64pq_ntt_ir(lbl))
    elif al_equal(fname, "rt_pqmul_avx2"):
        return cons([sym("lbl"), "rt_pqmul_a64"], xa_a64pq_mul_ir(lbl))
    elif al_equal(fname, "rt_sha512_blocks_hw"):
        return xa_a64ae_sha512_ir(lbl)
    else:
        raise RuntimeError(("xa-a64-aead-leaf-ir: unknown AEAD leaf " + fname))

# Materialize a 32-bit SHA-1 round constant (`lo` | `hi << 16`) broadcast across all 4S lanes of `vreg`.
# local
def xa_a64_sha1_k(acc, vreg, lo, hi):
    __th_1 = acc
    __th_2 = cons([sym("movz"), 3, lo, 0], __th_1)
    __th_3 = cons([sym("movk"), 3, hi, 1], __th_2)
    return cons([sym("v-dup-gpr"), sym("s4"), vreg, 3], __th_3)

# Emit one 4-round ARMv8 SHA-1 group g (0..19) with inline SHA1SU0/SHA1SU1 schedule update onto reversed acc.
# local
def xa_a64_sha1_group(acc, g):
    m0 = (4 + (g & 3))
    m1 = (4 + ((g + 1) & 3))
    m2 = (4 + ((g + 2) & 3))
    m3 = (4 + ((g + 3) & 3))
    kreg = (16 + al_div(g, 5))
    e_cur = (1 if al_num_eq((g & 1), 0) else 2)
    e_nxt = (2 if al_num_eq((g & 1), 0) else 1)
    op = (sym("v-sha1c") if (g < 5) else (sym("v-sha1p") if (g < 10) else (sym("v-sha1m") if (g < 15) else sym("v-sha1p"))))
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: cons([op, 0, e_cur, 3], __th_3))(cons([sym("v-sha1h"), e_nxt, 0], __th_2))
            )(cons([sym("v-add"), sym("s4"), 3, m0, kreg], __th_1))
    )(acc)
    if (g < 16):
        __th_1 = a1
        __th_2 = cons([sym("v-sha1su0"), m0, m1, m2], __th_1)
        return cons([sym("v-sha1su1"), m0, m3], __th_2)
    else:
        return a1

# Tail-recursively emit all 20 4-round ARMv8 SHA-1 groups (rounds 0..79).
# local
def xa_a64_sha1_groups(acc, g):
    if (g >= 20):
        return acc
    else:
        return xa_a64_sha1_groups(xa_a64_sha1_group(acc, g), (g + 1))

# Emit the frameless ARMv8.0-Crypto multi-block SHA-1 leaf at label `lbl`; zeroes scratch vector regs before ret.
def xa_a64_sha1_hw_ir(lbl):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    cons([sym("bcond"), "le", ".La_sha1_done"], __th_2)
            )(cons([sym("cmp-i"), 2, 0], __th_1))
    )([[sym("lbl"), lbl]])
    a1 = xa_a64_sha1_k(xa_a64_sha1_k(xa_a64_sha1_k(xa_a64_sha1_k(a0, 16, 31129, 23170), 17, 60321, 28377), 18, 48348, 36635), 19, 49622, 51810)
    a2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (lambda __th_15: cons([sym("add-i"), 1, 1, 64], __th_15))(cons([sym("v-rev32"), 7, 7], __th_14))
                                                                                                            )(cons([sym("ldr-q"), 7, 1, 48], __th_13))
                                                                                                    )(cons([sym("v-rev32"), 6, 6], __th_12))
                                                                                            )(cons([sym("ldr-q"), 6, 1, 32], __th_11))
                                                                                    )(cons([sym("v-rev32"), 5, 5], __th_10))
                                                                            )(cons([sym("ldr-q"), 5, 1, 16], __th_9))
                                                                    )(cons([sym("v-rev32"), 4, 4], __th_8))
                                                            )(cons([sym("ldr-q"), 4, 1, 0], __th_7))
                                                    )(cons([sym("v-mov"), 21, 1], __th_6))
                                            )(cons([sym("v-mov"), 20, 0], __th_5))
                                    )(cons([sym("lbl"), ".La_sha1_blk"], __th_4))
                            )(cons([sym("ldr-s"), 1, 0, 16], __th_3))
                    )(cons([sym("ldr-q"), 0, 0, 0], __th_2))
            )(cons([sym("movz"), 3, 0, 0], __th_1))
    )(a1)
    a3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (lambda __th_6: cons([sym("str-s"), 1, 0, 16], __th_6))(cons([sym("str-q"), 0, 0, 0], __th_5))
                                    )(cons([sym("bcond"), "ne", ".La_sha1_blk"], __th_4))
                            )(cons([sym("subs-i"), 2, 2, 1], __th_3))
                    )(cons([sym("v-add"), sym("s4"), 1, 1, 21], __th_2))
            )(cons([sym("v-add"), sym("s4"), 0, 0, 20], __th_1))
    )(xa_a64_sha1_groups(a2, 0))
    return reverse(
        (
            lambda __th_1:
                (lambda __th_2: cons([sym("ret")], __th_2))(cons([sym("lbl"), ".La_sha1_done"], __th_1))
        )(xa_a64ae_zero_vregs(a3, [0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21]))
    )

