# [Alien pure view (python) | 153 fns, 0 structs | 2 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Emit a 0xFD-prefixed SIMD128 memory instruction with `(align, offset)` memarg.
# local
def xa_r4w_vmem(sub, align, off, acc):
    return xa_obj_wasm_uleb(off, xa_obj_wasm_uleb(align, xa_obj_wasm_simd(sub, acc)))

# Emit `v128.load align=0 offset=off`.
# local
def xa_r4w_vld(off, acc):
    return xa_r4w_vmem(0, 0, off, acc)

# Emit `v128.store align=0 offset=off`.
# local
def xa_r4w_vst(off, acc):
    return xa_r4w_vmem(11, 0, off, acc)

# Emit `i8x16.shuffle` with 16 lane-index immediate bytes.
# local
def xa_r4w_shuf(lanes, acc):
    return xa_obj_wasm_simd_bytes(13, lanes, acc)

# Emit `v128.const` with 16 raw immediate bytes.
# local
def xa_r4w_vconst(bs, acc):
    return xa_obj_wasm_simd_bytes(12, bs, acc)

# Emit `v128.const` all-zero vector.
# local
def xa_r4w_vzero(acc):
    return xa_r4w_vconst([0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0], acc)

# Emit `local.set dst (i32.wrap_i64 (local.get src))`.
# local
def xa_r4w_wrap(src, dst, acc):
    return xa_be_wasm_asm(acc, lget(src), op(167), lset(dst))

# Emit `local.set loc (i32.add (local.get loc) (i32.const imm))`.
# local
def xa_r4w_add32(loc, imm, acc):
    return xa_be_wasm_asm(acc, lget(loc), i32(imm), op(106), lset(loc))

# Emit `if ((local.tee loc (i32.sub (local.get loc) step)) > 0) br_if 0`.
# local
def xa_r4w_loop_dec(loc, step, acc):
    return xa_be_wasm_asm(acc, lget(loc), i32(step), op(107), ltee(loc), i32(0), op(74), xa_obj_wasm_br_if(0))

# Emit a list of `n` repeated valtype bytes onto `acc`.
# local
def xa_r4w_rep(n, vt, acc):
    if (n <= 0):
        return acc
    else:
        return xa_r4w_rep(al_wrap((n - 1)), vt, cons(vt, acc))

# Emit one 16B/iter SIMD128 byte-op loop for `rt_r4_byte_op_hw` (locals: 6=dp, 7=ap, 8=bp, 9=rem, 11=va, 12=vb, 13=vone).
# local
def xa_r4w_byte_op_loop(kind, acc):
    a0 = xa_be_wasm_asm(acc, xa_obj_wasm_loop(64), lget(6), lget(7), xa_r4w_vld(0), lget(8), xa_r4w_vld(0))
    a1 = (xa_obj_wasm_simd(110, a0) if al_num_eq(kind, 0) else (xa_obj_wasm_simd(113, a0) if al_num_eq(kind, 1) else (xa_be_wasm_asm(
        a0,
        lset(12),
        lset(11),
        lget(11),
        lget(12),
        xa_obj_wasm_simd(123),
        lget(11),
        lget(12),
        xa_obj_wasm_simd(81),
        lget(13),
        xa_obj_wasm_simd(78),
        xa_obj_wasm_simd(113)
    ) if al_num_eq(kind, 2) else (xa_be_wasm_asm(
        a0,
        lset(12),
        lset(11),
        lget(11),
        lget(12),
        xa_obj_wasm_simd(121),
        lget(11),
        lget(12),
        xa_obj_wasm_simd(119),
        xa_obj_wasm_simd(113)
    ) if al_num_eq(kind, 3) else (xa_obj_wasm_simd(119, a0) if al_num_eq(kind, 4) else xa_obj_wasm_simd(121, a0))))))
    return xa_be_wasm_asm(
        a1,
        xa_r4w_vst(0),
        xa_r4w_add32(6, 16),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(8, 16),
        xa_r4w_loop_dec(9, 16),
        end()
    )

# Emit `rt_r4_byte_op_hw(op, dst, a, b, cnt16, mode) -> 0` using 16B/iter SIMD128 ops 0..5.
# local
def xa_r4w_byte_op_rec():
    body = xa_be_wasm_asm(
        None,
        xa_r4w_wrap(1, 6),
        xa_r4w_wrap(2, 7),
        xa_r4w_wrap(3, 8),
        xa_r4w_wrap(4, 9),
        xa_r4w_wrap(0, 10),
        lget(10),
        op(69),
        if_(64),
        xa_r4w_byte_op_loop(0),
        else_(),
        lget(10),
        i32(1),
        op(70),
        if_(64),
        xa_r4w_byte_op_loop(1),
        else_(),
        lget(10),
        i32(2),
        op(70),
        if_(64),
        i32(1),
        xa_obj_wasm_simd(15),
        lset(13),
        xa_r4w_byte_op_loop(2),
        else_(),
        lget(10),
        i32(3),
        op(70),
        if_(64),
        xa_r4w_byte_op_loop(3),
        else_(),
        lget(10),
        i32(4),
        op(70),
        if_(64),
        xa_r4w_byte_op_loop(4),
        else_(),
        xa_r4w_byte_op_loop(5),
        end(),
        end(),
        end(),
        end(),
        end(),
        i64(0)
    )
    return [
        "rt_r4_byte_op_hw",
        xa_r4w_rep(6, 126, None),
        [126],
        [127, 127, 127, 127, 127, 123, 123, 123],
        body
    ]

# Pack one 3-bit swizzle lane `k` (0..3) from local 7 (`perm`) into locals 9 (`idx4`) and 10 (`or4`).
# local
def xa_r4w_swizzle_lane(k, acc):
    sh = al_wrap((k * 3))
    bsh = al_wrap((k * 8))
    return xa_be_wasm_asm(
        acc,
        lget(7),
        i32(sh),
        op(118),
        i32(7),
        op(113),
        ltee(11),
        i32(4),
        op(72),
        if_(127),
        lget(11),
        else_(),
        i32(255),
        end(),
        i32(bsh),
        op(116),
        lget(9),
        op(114),
        lset(9),
        lget(11),
        i32(5),
        op(70),
        if_(64),
        lget(10),
        i32(255),
        i32(bsh),
        op(116),
        op(114),
        lset(10),
        end()
    )

# Emit `rt_r4_swizzle4_hw(dst, src, perm, cnt_px4, mode) -> 0` using `i8x16.swizzle` + `v128.or` at 4 px/iter.
# local
def xa_r4w_swizzle4_rec():
    body = xa_be_wasm_asm(
        None,
        xa_r4w_wrap(0, 5),
        xa_r4w_wrap(1, 6),
        xa_r4w_wrap(2, 7),
        xa_r4w_wrap(3, 8),
        xa_r4w_swizzle_lane(0),
        xa_r4w_swizzle_lane(1),
        xa_r4w_swizzle_lane(2),
        xa_r4w_swizzle_lane(3),
        lget(9),
        xa_obj_wasm_simd(17),
        xa_r4w_vconst([0, 0, 0, 0, 4, 4, 4, 4, 8, 8, 8, 8, 12, 12, 12, 12]),
        xa_obj_wasm_simd(112),
        lset(12),
        lget(10),
        xa_obj_wasm_simd(17),
        lset(13),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(6),
        xa_r4w_vld(0),
        lget(12),
        xa_obj_wasm_simd(14),
        lget(13),
        xa_obj_wasm_simd(80),
        xa_r4w_vst(0),
        xa_r4w_add32(5, 16),
        xa_r4w_add32(6, 16),
        xa_r4w_loop_dec(8, 4),
        end(),
        i64(0)
    )
    return [
        "rt_r4_swizzle4_hw",
        xa_r4w_rep(5, 126, None),
        [126],
        [127, 127, 127, 127, 127, 127, 127, 123, 123],
        body
    ]

# Emit the 2-channel 16-pixel deinterleave loop onto `acc` (6=d0, 7=d1, 10=sp, 11=rem, 14=v0, 15=v1).
# local
def xa_r4w_deint2_loop(acc):
    return xa_be_wasm_asm(
        acc,
        xa_obj_wasm_loop(64),
        lget(10),
        xa_r4w_vld(0),
        lset(14),
        lget(10),
        xa_r4w_vld(16),
        lset(15),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30]),
        xa_r4w_vst(0),
        lget(7),
        lget(14),
        lget(15),
        xa_r4w_shuf([1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31]),
        xa_r4w_vst(0),
        xa_r4w_add32(6, 16),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(10, 32),
        xa_r4w_loop_dec(11, 16),
        end()
    )

# Emit the 3-channel 16-pixel deinterleave loop onto `acc` (6..8=d0..d2, 10=sp, 11=rem, 14..16=v0..v2).
# local
def xa_r4w_deint3_loop(acc):
    return xa_be_wasm_asm(
        acc,
        xa_obj_wasm_loop(64),
        lget(10),
        xa_r4w_vld(0),
        lset(14),
        lget(10),
        xa_r4w_vld(16),
        lset(15),
        lget(10),
        xa_r4w_vld(32),
        lset(16),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([0, 3, 6, 9, 12, 15, 18, 21, 24, 27, 30, 0, 0, 0, 0, 0]),
        lget(16),
        xa_r4w_shuf([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 17, 20, 23, 26, 29]),
        xa_r4w_vst(0),
        lget(7),
        lget(14),
        lget(15),
        xa_r4w_shuf([1, 4, 7, 10, 13, 16, 19, 22, 25, 28, 31, 0, 0, 0, 0, 0]),
        lget(16),
        xa_r4w_shuf([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 18, 21, 24, 27, 30]),
        xa_r4w_vst(0),
        lget(8),
        lget(14),
        lget(15),
        xa_r4w_shuf([2, 5, 8, 11, 14, 17, 20, 23, 26, 29, 0, 0, 0, 0, 0, 0]),
        lget(16),
        xa_r4w_shuf([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 16, 19, 22, 25, 28, 31]),
        xa_r4w_vst(0),
        xa_r4w_add32(6, 16),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(8, 16),
        xa_r4w_add32(10, 48),
        xa_r4w_loop_dec(11, 16),
        end()
    )

# Emit the 4-channel 16-pixel deinterleave loop onto `acc` (6..9=d0..d3, 10=sp, 11=rem, 14..21=v0..v3,t0..t3).
# local
def xa_r4w_deint4_loop(acc):
    lo8 = [0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23]
    hi8 = [8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29, 30, 31]
    g01 = [0, 4, 8, 12, 16, 20, 24, 28, 1, 5, 9, 13, 17, 21, 25, 29]
    g23 = [2, 6, 10, 14, 18, 22, 26, 30, 3, 7, 11, 15, 19, 23, 27, 31]
    return xa_be_wasm_asm(
        acc,
        xa_obj_wasm_loop(64),
        lget(10),
        xa_r4w_vld(0),
        lset(14),
        lget(10),
        xa_r4w_vld(16),
        lset(15),
        lget(10),
        xa_r4w_vld(32),
        lset(16),
        lget(10),
        xa_r4w_vld(48),
        lset(17),
        lget(14),
        lget(15),
        xa_r4w_shuf(g01),
        lset(18),
        lget(16),
        lget(17),
        xa_r4w_shuf(g01),
        lset(19),
        lget(14),
        lget(15),
        xa_r4w_shuf(g23),
        lset(20),
        lget(16),
        lget(17),
        xa_r4w_shuf(g23),
        lset(21),
        lget(6),
        lget(18),
        lget(19),
        xa_r4w_shuf(lo8),
        xa_r4w_vst(0),
        lget(7),
        lget(18),
        lget(19),
        xa_r4w_shuf(hi8),
        xa_r4w_vst(0),
        lget(8),
        lget(20),
        lget(21),
        xa_r4w_shuf(lo8),
        xa_r4w_vst(0),
        lget(9),
        lget(20),
        lget(21),
        xa_r4w_shuf(hi8),
        xa_r4w_vst(0),
        xa_r4w_add32(6, 16),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(8, 16),
        xa_r4w_add32(9, 16),
        xa_r4w_add32(10, 64),
        xa_r4w_loop_dec(11, 16),
        end()
    )

# Emit `rt_r4_deinterleave_hw(dst, dstr, src, ch, cnt16, mode) -> 0` using `i8x16.shuffle` at 16 px/iter.
# local
def xa_r4w_deinterleave_rec():
    body = xa_be_wasm_asm(
        None,
        xa_r4w_wrap(0, 6),
        xa_r4w_wrap(1, 13),
        xa_r4w_wrap(2, 10),
        xa_r4w_wrap(3, 12),
        xa_r4w_wrap(4, 11),
        lget(6),
        lget(13),
        op(106),
        ltee(7),
        lget(13),
        op(106),
        ltee(8),
        lget(13),
        op(106),
        lset(9),
        lget(12),
        i32(2),
        op(70),
        if_(64),
        xa_r4w_deint2_loop(),
        else_(),
        lget(12),
        i32(3),
        op(70),
        if_(64),
        xa_r4w_deint3_loop(),
        else_(),
        xa_r4w_deint4_loop(),
        end(),
        end(),
        i64(0)
    )
    return [
        "rt_r4_deinterleave_hw",
        xa_r4w_rep(6, 126, None),
        [126],
        xa_r4w_rep(8, 127, xa_r4w_rep(8, 123, None)),
        body
    ]

# Emit the 2-channel 16-pixel interleave loop onto `acc` (6=dp, 7=s0, 8=s1, 11=rem, 14=c0, 15=c1).
# local
def xa_r4w_int2_loop(acc):
    return xa_be_wasm_asm(
        acc,
        xa_obj_wasm_loop(64),
        lget(7),
        xa_r4w_vld(0),
        lset(14),
        lget(8),
        xa_r4w_vld(0),
        lset(15),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23]),
        xa_r4w_vst(0),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([8, 24, 9, 25, 10, 26, 11, 27, 12, 28, 13, 29, 14, 30, 15, 31]),
        xa_r4w_vst(16),
        xa_r4w_add32(6, 32),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(8, 16),
        xa_r4w_loop_dec(11, 16),
        end()
    )

# Emit the 3-channel 16-pixel interleave loop onto `acc` (6=dp, 7..9=s0..s2, 11=rem, 14..16=c0..c2).
# local
def xa_r4w_int3_loop(acc):
    return xa_be_wasm_asm(
        acc,
        xa_obj_wasm_loop(64),
        lget(7),
        xa_r4w_vld(0),
        lset(14),
        lget(8),
        xa_r4w_vld(0),
        lset(15),
        lget(9),
        xa_r4w_vld(0),
        lset(16),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([0, 16, 0, 1, 17, 0, 2, 18, 0, 3, 19, 0, 4, 20, 0, 5]),
        lget(16),
        xa_r4w_shuf([0, 1, 16, 3, 4, 17, 6, 7, 18, 9, 10, 19, 12, 13, 20, 15]),
        xa_r4w_vst(0),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([21, 0, 6, 22, 0, 7, 23, 0, 8, 24, 0, 9, 25, 0, 10, 26]),
        lget(16),
        xa_r4w_shuf([0, 21, 2, 3, 22, 5, 6, 23, 8, 9, 24, 11, 12, 25, 14, 15]),
        xa_r4w_vst(16),
        lget(6),
        lget(14),
        lget(15),
        xa_r4w_shuf([0, 11, 27, 0, 12, 28, 0, 13, 29, 0, 14, 30, 0, 15, 31, 0]),
        lget(16),
        xa_r4w_shuf([26, 1, 2, 27, 4, 5, 28, 7, 8, 29, 10, 11, 30, 13, 14, 31]),
        xa_r4w_vst(32),
        xa_r4w_add32(6, 48),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(8, 16),
        xa_r4w_add32(9, 16),
        xa_r4w_loop_dec(11, 16),
        end()
    )

# Emit the 4-channel 16-pixel interleave loop onto `acc` (6=dp, 7..10=s0..s3, 11=rem, 14..21=c0..c3,t0..t3).
# local
def xa_r4w_int4_loop(acc):
    z0 = [0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23]
    z1 = [8, 24, 9, 25, 10, 26, 11, 27, 12, 28, 13, 29, 14, 30, 15, 31]
    w0 = [0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23]
    w1 = [8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31]
    return xa_be_wasm_asm(
        acc,
        xa_obj_wasm_loop(64),
        lget(7),
        xa_r4w_vld(0),
        lset(14),
        lget(8),
        xa_r4w_vld(0),
        lset(15),
        lget(9),
        xa_r4w_vld(0),
        lset(16),
        lget(10),
        xa_r4w_vld(0),
        lset(17),
        lget(14),
        lget(15),
        xa_r4w_shuf(z0),
        lset(18),
        lget(14),
        lget(15),
        xa_r4w_shuf(z1),
        lset(19),
        lget(16),
        lget(17),
        xa_r4w_shuf(z0),
        lset(20),
        lget(16),
        lget(17),
        xa_r4w_shuf(z1),
        lset(21),
        lget(6),
        lget(18),
        lget(20),
        xa_r4w_shuf(w0),
        xa_r4w_vst(0),
        lget(6),
        lget(18),
        lget(20),
        xa_r4w_shuf(w1),
        xa_r4w_vst(16),
        lget(6),
        lget(19),
        lget(21),
        xa_r4w_shuf(w0),
        xa_r4w_vst(32),
        lget(6),
        lget(19),
        lget(21),
        xa_r4w_shuf(w1),
        xa_r4w_vst(48),
        xa_r4w_add32(6, 64),
        xa_r4w_add32(7, 16),
        xa_r4w_add32(8, 16),
        xa_r4w_add32(9, 16),
        xa_r4w_add32(10, 16),
        xa_r4w_loop_dec(11, 16),
        end()
    )

# Emit `rt_r4_interleave_hw(dst, src, sstr, ch, cnt16, mode) -> 0` using `i8x16.shuffle` at 16 px/iter.
# local
def xa_r4w_interleave_rec():
    body = xa_be_wasm_asm(
        None,
        xa_r4w_wrap(0, 6),
        xa_r4w_wrap(1, 7),
        xa_r4w_wrap(2, 13),
        xa_r4w_wrap(3, 12),
        xa_r4w_wrap(4, 11),
        lget(7),
        lget(13),
        op(106),
        ltee(8),
        lget(13),
        op(106),
        ltee(9),
        lget(13),
        op(106),
        lset(10),
        lget(12),
        i32(2),
        op(70),
        if_(64),
        xa_r4w_int2_loop(),
        else_(),
        lget(12),
        i32(3),
        op(70),
        if_(64),
        xa_r4w_int3_loop(),
        else_(),
        xa_r4w_int4_loop(),
        end(),
        end(),
        i64(0)
    )
    return [
        "rt_r4_interleave_hw",
        xa_r4w_rep(6, 126, None),
        [126],
        xa_r4w_rep(8, 127, xa_r4w_rep(8, 123, None)),
        body
    ]

# Emit the 7-stride 16B lane loader for `rt_r4_macc_u8_hw` (12=cur_p, 13=stk, 23=v, 27=t0, 28=t1).
# local
def xa_r4w_macc_load(acc):
    return xa_be_wasm_asm(
        acc,
        lget(13),
        i32(1),
        op(70),
        if_(64),
        lget(12),
        xa_r4w_vld(0),
        lset(23),
        xa_r4w_add32(12, 16),
        else_(),
        lget(13),
        i32(-4),
        op(70),
        if_(64),
        lget(12),
        xa_r4w_vld(0),
        ltee(27),
        lget(27),
        xa_r4w_shuf([0, 0, 2, 2, 4, 4, 6, 6, 8, 8, 10, 10, 12, 12, 14, 14]),
        lset(23),
        xa_r4w_add32(12, 16),
        else_(),
        lget(13),
        i32(-2),
        op(70),
        if_(64),
        lget(12),
        xa_r4w_vmem(93, 0, 0),
        ltee(27),
        lget(27),
        xa_r4w_shuf([0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7]),
        lset(23),
        xa_r4w_add32(12, 8),
        else_(),
        lget(13),
        op(69),
        if_(64),
        lget(12),
        xa_r4w_vmem(7, 0, 0),
        lset(23),
        else_(),
        lget(13),
        i32(2),
        op(70),
        if_(64),
        lget(12),
        xa_r4w_vld(0),
        lget(12),
        xa_r4w_vld(16),
        xa_r4w_shuf([0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30]),
        lset(23),
        xa_r4w_add32(12, 32),
        else_(),
        lget(13),
        i32(3),
        op(70),
        if_(64),
        lget(12),
        xa_r4w_vld(0),
        lget(12),
        xa_r4w_vld(16),
        xa_r4w_shuf([0, 3, 6, 9, 12, 15, 18, 21, 24, 27, 30, 0, 0, 0, 0, 0]),
        lget(12),
        xa_r4w_vld(32),
        xa_r4w_shuf([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 17, 20, 23, 26, 29]),
        lset(23),
        xa_r4w_add32(12, 48),
        else_(),
        lget(12),
        xa_r4w_vld(0),
        lget(12),
        xa_r4w_vld(16),
        xa_r4w_shuf([0, 4, 8, 12, 16, 20, 24, 28, 0, 0, 0, 0, 0, 0, 0, 0]),
        lset(27),
        lget(12),
        xa_r4w_vld(32),
        lget(12),
        xa_r4w_vld(48),
        xa_r4w_shuf([0, 4, 8, 12, 16, 20, 24, 28, 0, 0, 0, 0, 0, 0, 0, 0]),
        lset(28),
        lget(27),
        lget(28),
        xa_r4w_shuf([0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23]),
        lset(23),
        xa_r4w_add32(12, 64),
        end(),
        end(),
        end(),
        end(),
        end(),
        end()
    )

# Emit `acc_loc = i32x4.add(acc_loc, i32x4.mul(extend(src_loc), vc))` for one quarter of 16 bytes.
# local
def xa_r4w_macc_q(acc_loc, src_loc, ext_op, acc):
    return xa_be_wasm_asm(
        acc,
        lget(acc_loc),
        lget(src_loc),
        xa_obj_wasm_simd(ext_op),
        lget(24),
        xa_obj_wasm_simd(181),
        xa_obj_wasm_simd(174),
        lset(acc_loc)
    )

# Emit `rt_r4_macc_u8_hw(dst, ptrs, spec, cnt16, mode) -> 0` with exact 32-bit SIMD128 accumulation at 16 B/iter.
# local
def xa_r4w_macc_u8_rec():
    body = xa_be_wasm_asm(
        None,
        xa_r4w_wrap(0, 5),
        xa_r4w_wrap(1, 6),
        xa_r4w_wrap(2, 7),
        xa_r4w_wrap(3, 8),
        lget(6),
        mem(40, 2, 0),
        lset(14),
        lget(6),
        mem(40, 2, 8),
        lset(15),
        lget(6),
        mem(40, 2, 16),
        lset(16),
        lget(6),
        mem(40, 2, 24),
        lset(17),
        lget(7),
        mem(40, 2, 0),
        lset(9),
        lget(7),
        mem(40, 2, 80),
        xa_obj_wasm_simd(17),
        lset(18),
        lget(7),
        mem(40, 2, 88),
        lset(10),
        xa_obj_wasm_loop(64),
        lget(18),
        lset(19),
        lget(18),
        lset(20),
        lget(18),
        lset(21),
        lget(18),
        lset(22),
        i32(0),
        lset(11),
        xa_obj_wasm_loop(64),
        lget(11),
        op(69),
        if_(127),
        lget(14),
        else_(),
        lget(11),
        i32(1),
        op(70),
        if_(127),
        lget(15),
        else_(),
        lget(11),
        i32(2),
        op(70),
        if_(127),
        lget(16),
        else_(),
        lget(17),
        end(),
        end(),
        end(),
        lset(12),
        lget(7),
        lget(11),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 48),
        lset(13),
        xa_r4w_macc_load(),
        lget(11),
        op(69),
        if_(64),
        lget(12),
        lset(14),
        else_(),
        lget(11),
        i32(1),
        op(70),
        if_(64),
        lget(12),
        lset(15),
        else_(),
        lget(11),
        i32(2),
        op(70),
        if_(64),
        lget(12),
        lset(16),
        else_(),
        lget(12),
        lset(17),
        end(),
        end(),
        end(),
        lget(7),
        lget(11),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 16),
        xa_obj_wasm_simd(17),
        lset(24),
        lget(23),
        xa_obj_wasm_simd(137),
        lset(25),
        lget(23),
        xa_obj_wasm_simd(138),
        lset(26),
        xa_r4w_macc_q(19, 25, 169),
        xa_r4w_macc_q(20, 25, 170),
        xa_r4w_macc_q(21, 26, 169),
        xa_r4w_macc_q(22, 26, 170),
        lget(11),
        i32(1),
        op(106),
        ltee(11),
        lget(9),
        op(72),
        xa_obj_wasm_br_if(0),
        end(),
        lget(5),
        lget(19),
        lget(10),
        xa_obj_wasm_simd(172),
        lget(20),
        lget(10),
        xa_obj_wasm_simd(172),
        xa_obj_wasm_simd(133),
        lget(21),
        lget(10),
        xa_obj_wasm_simd(172),
        lget(22),
        lget(10),
        xa_obj_wasm_simd(172),
        xa_obj_wasm_simd(133),
        xa_obj_wasm_simd(102),
        xa_r4w_vst(0),
        xa_r4w_add32(5, 16),
        xa_r4w_loop_dec(8, 16),
        end(),
        i64(0)
    )
    return [
        "rt_r4_macc_u8_hw",
        xa_r4w_rep(5, 126, None),
        [126],
        xa_r4w_rep(13, 127, xa_r4w_rep(11, 123, None)),
        body
    ]

# Finalize one 64-bit accumulator lane of `rt_r4_resample_h_hw` and store clamped i32 at `[dp + off]`.
# local
def xa_r4w_rh_store_lane(vloc, lane, off, acc):
    return xa_be_wasm_asm(
        acc,
        lget(6),
        lget(vloc),
        xa_obj_wasm_simd_lane(29, lane),
        lset(19),
        lget(13),
        if_(126),
        lget(19),
        i64(8),
        op(134),
        lget(17),
        op(124),
        lget(18),
        op(128),
        else_(),
        lget(19),
        lget(17),
        op(124),
        lget(18),
        op(135),
        end(),
        ltee(19),
        i64(-2147483648),
        op(83),
        if_(126),
        i64(-2147483648),
        else_(),
        lget(19),
        i64(2147483647),
        op(85),
        if_(126),
        i64(2147483647),
        else_(),
        lget(19),
        end(),
        end(),
        op(167),
        mem(54, 2, off)
    )

# Emit `rt_r4_resample_h_hw(dst16, src, tidx, tw, toff, params) -> 0` using exact 64-bit `i64x2.extmul` (ch == 4).
# local
def xa_r4w_resample_h_rec():
    body = xa_be_wasm_asm(
        None,
        xa_r4w_wrap(0, 6),
        xa_r4w_wrap(1, 7),
        xa_r4w_wrap(2, 8),
        xa_r4w_wrap(3, 9),
        xa_r4w_wrap(4, 10),
        xa_r4w_wrap(5, 11),
        lget(11),
        mem(40, 2, 0),
        lset(12),
        lget(11),
        mem(40, 2, 16),
        lset(13),
        lget(11),
        mem(41, 3, 24),
        lset(17),
        lget(11),
        mem(41, 3, 32),
        lset(18),
        i32(0),
        lset(14),
        xa_obj_wasm_block(64),
        xa_obj_wasm_loop(64),
        lget(14),
        lget(12),
        op(78),
        xa_obj_wasm_br_if(1),
        lget(10),
        lget(14),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 0),
        lset(15),
        lget(10),
        lget(14),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 8),
        lset(16),
        xa_r4w_vzero(),
        lset(20),
        xa_r4w_vzero(),
        lset(21),
        xa_obj_wasm_block(64),
        xa_obj_wasm_loop(64),
        lget(15),
        lget(16),
        op(78),
        xa_obj_wasm_br_if(1),
        lget(7),
        lget(8),
        lget(15),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 0),
        i32(2),
        op(116),
        op(106),
        xa_r4w_vmem(92, 0, 0),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(169),
        lset(22),
        lget(9),
        lget(15),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 0),
        xa_obj_wasm_simd(17),
        lset(23),
        lget(20),
        lget(22),
        lget(23),
        xa_obj_wasm_simd(220),
        xa_obj_wasm_simd(206),
        lset(20),
        lget(21),
        lget(22),
        lget(23),
        xa_obj_wasm_simd(221),
        xa_obj_wasm_simd(206),
        lset(21),
        xa_r4w_add32(15, 1),
        br(0),
        end(),
        end(),
        xa_r4w_rh_store_lane(20, 0, 0),
        xa_r4w_rh_store_lane(20, 1, 4),
        xa_r4w_rh_store_lane(21, 0, 8),
        xa_r4w_rh_store_lane(21, 1, 12),
        xa_r4w_add32(6, 16),
        xa_r4w_add32(14, 1),
        br(0),
        end(),
        end(),
        i64(0)
    )
    return [
        "rt_r4_resample_h_hw",
        xa_r4w_rep(6, 126, None),
        [126],
        xa_r4w_rep(11, 127, xa_r4w_rep(3, 126, xa_r4w_rep(4, 123, None))),
        body
    ]

# Finalize one 64-bit accumulator lane of `rt_r4_resample_v16_hw` and store clamped u8 at `[dp + off]`.
# local
def xa_r4w_rv_store_lane(vloc, lane, off, acc):
    return xa_be_wasm_asm(
        acc,
        lget(6),
        lget(vloc),
        xa_obj_wasm_simd_lane(29, lane),
        lget(19),
        op(124),
        lset(21),
        lget(14),
        if_(126),
        lget(21),
        i64(0),
        op(87),
        if_(126),
        i64(0),
        else_(),
        lget(21),
        lget(20),
        op(128),
        end(),
        else_(),
        lget(21),
        lget(20),
        op(135),
        end(),
        ltee(21),
        i64(0),
        op(83),
        if_(126),
        i64(0),
        else_(),
        lget(21),
        i64(255),
        op(85),
        if_(126),
        i64(255),
        else_(),
        lget(21),
        end(),
        end(),
        op(167),
        mem(58, 0, off)
    )

# Emit `rt_r4_resample_v16_hw(dst, hbuf, hstr, tidx, tw, desc) -> 0` using exact 64-bit `i64x2.extmul` at 4 B/iter.
# local
def xa_r4w_resample_v16_rec():
    body = xa_be_wasm_asm(
        None,
        xa_r4w_wrap(0, 6),
        xa_r4w_wrap(1, 7),
        xa_r4w_wrap(2, 8),
        xa_r4w_wrap(3, 9),
        xa_r4w_wrap(4, 10),
        xa_r4w_wrap(5, 11),
        lget(11),
        mem(40, 2, 8),
        lset(12),
        lget(11),
        mem(40, 2, 16),
        lset(18),
        lget(11),
        mem(40, 2, 24),
        lset(17),
        lget(11),
        mem(40, 2, 32),
        lset(13),
        lget(11),
        mem(40, 2, 40),
        lset(14),
        lget(11),
        mem(41, 3, 48),
        lset(19),
        lget(11),
        mem(41, 3, 56),
        lset(20),
        i32(0),
        lset(15),
        xa_obj_wasm_block(64),
        xa_obj_wasm_loop(64),
        lget(15),
        lget(12),
        op(78),
        xa_obj_wasm_br_if(1),
        lget(18),
        lset(16),
        xa_r4w_vzero(),
        lset(22),
        xa_r4w_vzero(),
        lset(23),
        xa_obj_wasm_block(64),
        xa_obj_wasm_loop(64),
        lget(16),
        lget(17),
        op(78),
        xa_obj_wasm_br_if(1),
        lget(7),
        lget(9),
        lget(16),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 0),
        lget(13),
        op(107),
        lget(8),
        op(108),
        lget(15),
        op(106),
        i32(2),
        op(116),
        op(106),
        xa_r4w_vld(0),
        lset(24),
        lget(10),
        lget(16),
        i32(3),
        op(116),
        op(106),
        mem(40, 2, 0),
        xa_obj_wasm_simd(17),
        lset(25),
        lget(22),
        lget(24),
        lget(25),
        xa_obj_wasm_simd(220),
        xa_obj_wasm_simd(206),
        lset(22),
        lget(23),
        lget(24),
        lget(25),
        xa_obj_wasm_simd(221),
        xa_obj_wasm_simd(206),
        lset(23),
        xa_r4w_add32(16, 1),
        br(0),
        end(),
        end(),
        xa_r4w_rv_store_lane(22, 0, 0),
        xa_r4w_rv_store_lane(22, 1, 1),
        xa_r4w_rv_store_lane(23, 0, 2),
        xa_r4w_rv_store_lane(23, 1, 3),
        xa_r4w_add32(6, 4),
        xa_r4w_add32(15, 4),
        br(0),
        end(),
        end(),
        i64(0)
    )
    return [
        "rt_r4_resample_v16_hw",
        xa_r4w_rep(6, 126, None),
        [126],
        xa_r4w_rep(13, 127, xa_r4w_rep(3, 126, xa_r4w_rep(4, 123, None))),
        body
    ]

# Returns true when nm is a registered Wasm32 R4 or R5 media leaf routine name.
# local
def xa_be_wasm_media_leaf_known_p(nm):
    return (
        al_equal(nm, "rt_r4_byte_op_hw") or
        (
            al_equal(nm, "rt_r4_swizzle4_hw") or
            (
                al_equal(nm, "rt_r4_deinterleave_hw") or
                (
                    al_equal(nm, "rt_r4_interleave_hw") or
                    (
                        al_equal(nm, "rt_r4_macc_u8_hw") or
                        (
                            al_equal(nm, "rt_r4_resample_h_hw") or
                            (
                                al_equal(nm, "rt_r4_resample_v16_hw") or
                                (
                                    al_equal(nm, "rt_r5_png_unfilter_hw") or
                                    (
                                        al_equal(nm, "rt_r5_vp8l_xform_hw") or
                                        (
                                            al_equal(nm, "rt_r5_idct8x8_hw") or
                                            (al_equal(nm, "rt_r5_fdct8x8_hw") or al_equal(nm, "rt_r5_vp8_lpf_hw"))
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

# Dispatch Wasm32 SIMD128 R4/R5 media leaf routines and `rt_media_hw_probe`; fails closed on any unregistered
# rt_r4_* / rt_r5_* leaf name even under --wasm-no-simd, and returns nil for known leaves when --wasm-no-simd is set.
def xa_be_wasm_media_leaf_rec(nm, ns):
    if al_equal(nm, "rt_media_hw_probe"):
        return [nm, [126], [126], None, xa_obj_wasm_i64_const((0 if al_truthy(ns) else 1), None)]
    elif al_equal(nm, "rt_w1x_fill64"):
        return xa_be_wasm_fill64_rec(ns)
    elif (stringp(nm) and
        (al_len(nm) >= 6) and
        (al_truthy(string_eq_at(nm, 0, "rt_r4_")) or al_truthy(string_eq_at(nm, 0, "rt_r5_"))) and
        (not al_truthy(xa_be_wasm_media_leaf_known_p(nm)))):
        raise RuntimeError(("xa-be-wasm-media-leaf-rec: unknown wasm media leaf " + nm))
    elif al_truthy(ns):
        return None
    elif al_equal(nm, "rt_r4_byte_op_hw"):
        return xa_r4w_byte_op_rec()
    elif al_equal(nm, "rt_r4_swizzle4_hw"):
        return xa_r4w_swizzle4_rec()
    elif al_equal(nm, "rt_r4_deinterleave_hw"):
        return xa_r4w_deinterleave_rec()
    elif al_equal(nm, "rt_r4_interleave_hw"):
        return xa_r4w_interleave_rec()
    elif al_equal(nm, "rt_r4_macc_u8_hw"):
        return xa_r4w_macc_u8_rec()
    elif al_equal(nm, "rt_r4_resample_h_hw"):
        return xa_r4w_resample_h_rec()
    elif al_equal(nm, "rt_r4_resample_v16_hw"):
        return xa_r4w_resample_v16_rec()
    else:
        return xa_be_wasm_r5_media_leaf_rec(nm)

# AIR fixture (part A) with negative diamond/bounds/strbuf/veclen counterexamples that MUST NOT outline.
# local
def xa_be_wasm_diet_neg_fixture_a():
    return [
        sym("air-module"),
        sym("wasmdietnega"),
        [
            sym("func"),
            sym("neg_stricter_bounds"),
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("attrs"),
                [
                    sym("effects"),
                    sym("read"),
                    sym("write"),
                    sym("alloc"),
                    sym("move"),
                    sym("hp"),
                    sym("trap"),
                    sym("div"),
                    sym("noreturn")
                ],
                [sym("caps")]
            ],
            [
                sym("block"),
                sym("entry"),
                [[sym("v"), sym("val")]],
                [sym("="), [sym("c1"), sym("val")], [sym("h.const"), [sym("i"), 1]]],
                [sym("="), [sym("w"), sym("i64")], [sym("l.val.bits"), sym("v")]],
                [sym("="), [sym("tg"), sym("i64")], [sym("l.and"), sym("w"), [sym("i"), 7]]],
                [sym("="), [sym("is5"), sym("b1")], [sym("l.eq"), sym("tg"), [sym("i"), 5]]],
                [sym("br"), sym("is5"), sym("bsub"), sym("bc")]
            ],
            [
                sym("block"),
                sym("bsub"),
                None,
                [
                    sym("="),
                    [sym("h"), sym("i64")],
                    [sym("l.load"), [sym("type"), sym("i64")], sym("v"), [sym("i"), -5]]
                ],
                [sym("="), [sym("s"), sym("i64")], [sym("l.and"), sym("h"), [sym("i"), 248]]],
                [sym("="), [sym("i104"), sym("b1")], [sym("l.eq"), sym("s"), [sym("i"), 104]]],
                [sym("br"), sym("i104"), sym("bt"), sym("bc")]
            ],
            [
                sym("block"),
                sym("bt"),
                None,
                [
                    sym("="),
                    [sym("ln"), sym("i64")],
                    [sym("l.load"), [sym("type"), sym("i64")], sym("v"), [sym("i"), 3]]
                ],
                [sym("="), [sym("ok"), sym("b1")], [sym("l.ult"), [sym("i"), 2], sym("ln")]],
                [sym("br"), sym("ok"), sym("bld"), sym("btr")]
            ],
            [
                sym("block"),
                sym("bld"),
                None,
                [
                    sym("="),
                    [sym("r"), sym("val")],
                    [sym("l.load"), [sym("type"), sym("val")], sym("v"), [sym("i"), 19]]
                ],
                [sym("jump"), sym("bj"), sym("r")]
            ],
            [sym("block"), sym("btr"), None, [sym("trap"), [sym("sym"), sym("bounds")]]],
            [
                sym("block"),
                sym("bc"),
                None,
                [
                    sym("="),
                    [sym("r2"), sym("val")],
                    [sym("call.rt"), [sym("sym"), sym("rt_b_vec_ref")], sym("v"), sym("c1")]
                ],
                [sym("jump"), sym("bj"), sym("r2")]
            ],
            [sym("block"), sym("bj"), [[sym("res"), sym("val")]], [sym("ret"), sym("res")]]
        ],
        [
            sym("func"),
            sym("neg_k1_unrel"),
            [[sym("v"), sym("val")], [sym("p"), sym("b1")]],
            sym("->"),
            [sym("val")],
            [
                sym("attrs"),
                [
                    sym("effects"),
                    sym("read"),
                    sym("write"),
                    sym("alloc"),
                    sym("move"),
                    sym("hp"),
                    sym("trap"),
                    sym("div"),
                    sym("noreturn")
                ],
                [sym("caps")]
            ],
            [
                sym("block"),
                sym("entry"),
                [[sym("v"), sym("val")], [sym("p"), sym("b1")]],
                [sym("="), [sym("c1"), sym("val")], [sym("h.const"), [sym("i"), 1]]],
                [sym("br"), sym("p"), sym("bld"), sym("bc")]
            ],
            [
                sym("block"),
                sym("bld"),
                None,
                [
                    sym("="),
                    [sym("r"), sym("val")],
                    [sym("l.load"), [sym("type"), sym("val")], sym("v"), [sym("i"), 19]]
                ],
                [sym("jump"), sym("bj"), sym("r")]
            ],
            [
                sym("block"),
                sym("bc"),
                None,
                [
                    sym("="),
                    [sym("r2"), sym("val")],
                    [sym("call.rt"), [sym("sym"), sym("rt_b_vec_ref")], sym("v"), sym("c1")]
                ],
                [sym("jump"), sym("bj"), sym("r2")]
            ],
            [sym("block"), sym("bj"), [[sym("res"), sym("val")]], [sym("ret"), sym("res")]]
        ],
        [
            sym("func"),
            sym("neg_veclen_2arg"),
            [[sym("v"), sym("val")], [sym("ex"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), [sym("effects"), sym("read")], [sym("caps")]],
            [
                sym("block"),
                sym("entry"),
                [[sym("v"), sym("val")], [sym("ex"), sym("i64")]],
                [
                    sym("="),
                    [sym("h"), sym("i64")],
                    [sym("l.load"), [sym("type"), sym("i64")], sym("v"), [sym("i"), -5]]
                ],
                [sym("="), [sym("s"), sym("i64")], [sym("l.and"), sym("h"), [sym("i"), 248]]],
                [sym("="), [sym("i104"), sym("b1")], [sym("l.eq"), sym("s"), [sym("i"), 104]]],
                [sym("br"), sym("i104"), sym("b104"), sym("braw")]
            ],
            [
                sym("block"),
                sym("b104"),
                None,
                [
                    sym("="),
                    [sym("d0"), sym("i64")],
                    [sym("l.load"), [sym("type"), sym("i64")], sym("v"), [sym("i"), 3]]
                ],
                [sym("="), [sym("d1"), sym("i64")], [sym("l.shl"), sym("d0"), [sym("i"), 3]]],
                [sym("="), [sym("d2"), sym("val")], [sym("l.fix.word"), sym("d1")]],
                [sym("jump"), sym("bj"), sym("d2"), sym("ex")]
            ],
            [
                sym("block"),
                sym("braw"),
                None,
                [sym("="), [sym("e0"), sym("i64")], [sym("l.shr"), sym("h"), [sym("i"), 8]]],
                [sym("="), [sym("e1"), sym("i64")], [sym("l.sub"), sym("e0"), [sym("i"), 8]]],
                [sym("="), [sym("e2"), sym("val")], [sym("l.fix.word"), sym("e1")]],
                [sym("jump"), sym("bj"), sym("e2"), sym("ex")]
            ],
            [
                sym("block"),
                sym("bj"),
                [[sym("res"), sym("val")], [sym("y"), sym("i64")]],
                [sym("ret"), sym("res")]
            ]
        ],
        [
            sym("func"),
            sym("neg_sb_extra"),
            [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("attrs"),
                [
                    sym("effects"),
                    sym("read"),
                    sym("write"),
                    sym("alloc"),
                    sym("move"),
                    sym("hp"),
                    sym("trap"),
                    sym("div"),
                    sym("noreturn")
                ],
                [sym("caps")]
            ],
            [
                sym("block"),
                sym("entry"),
                [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
                [
                    sym("="),
                    [sym("s0"), sym("i64")],
                    [sym("l.tc.load"), [sym("type"), sym("i64")], [sym("sym"), sym("sandbox")]]
                ],
                [sym("="), [sym("c0"), sym("b1")], [sym("l.ne"), sym("s0"), [sym("i"), 2]]],
                [sym("br"), sym("c0"), sym("bw"), sym("bc")]
            ],
            [
                sym("block"),
                sym("bw"),
                None,
                [sym("="), [sym("vw"), sym("i64")], [sym("l.val.bits"), sym("sb")]],
                [sym("="), [sym("ob"), sym("i64")], [sym("l.sub"), sym("vw"), [sym("i"), 5]]],
                [
                    sym("="),
                    [sym("ow"), sym("i64")],
                    [sym("call.rt"), [sym("sym"), sym("rt_w1d_vec_writable")], sym("ob")]
                ],
                [sym("="), [sym("cw"), sym("b1")], [sym("l.ne"), sym("ow"), [sym("i"), 0]]],
                [sym("br"), sym("cw"), sym("bcap"), sym("bc")]
            ],
            [
                sym("block"),
                sym("bcap"),
                None,
                [
                    sym("="),
                    [sym("nr"), sym("i64")],
                    [sym("l.load"), [sym("type"), sym("i64")], sym("sb"), [sym("i"), 3]]
                ],
                [
                    sym("="),
                    [sym("cp"), sym("i64")],
                    [sym("l.load"), [sym("type"), sym("i64")], sym("sb"), [sym("i"), 11]]
                ],
                [sym("="), [sym("cc"), sym("b1")], [sym("l.ult"), sym("nr"), sym("cp")]],
                [sym("br"), sym("cc"), sym("bst"), sym("bc")]
            ],
            [
                sym("block"),
                sym("bst"),
                None,
                [sym("="), [sym("b8"), sym("i8")], [sym("l.trunc"), [sym("type"), sym("i8")], [sym("i"), 99]]],
                [
                    sym("l.storex"),
                    [sym("type"), sym("i8")],
                    sym("sb"),
                    sym("nr"),
                    [sym("i"), 1],
                    [sym("i"), 19],
                    sym("b8")
                ],
                [sym("="), [sym("n1"), sym("i64")], [sym("l.add"), sym("nr"), [sym("i"), 1]]],
                [sym("l.store"), [sym("type"), sym("i64")], sym("sb"), [sym("i"), 3], sym("n1")],
                [sym("jump"), sym("bj"), sym("sb")]
            ],
            [
                sym("block"),
                sym("bc"),
                None,
                [
                    sym("="),
                    [sym("r"), sym("val")],
                    [sym("call.rt"), [sym("sym"), sym("rt_fbip_strbuf_push_byte")], sym("sb"), sym("x")]
                ],
                [sym("jump"), sym("bj"), sym("r")]
            ],
            [sym("block"), sym("bj"), [[sym("res"), sym("val")]], [sym("ret"), sym("res")]]
        ],
        [
            sym("func"),
            sym("neg_sb_nonpwf"),
            [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("attrs"),
                [
                    sym("effects"),
                    sym("read"),
                    sym("write"),
                    sym("alloc"),
                    sym("move"),
                    sym("hp"),
                    sym("trap"),
                    sym("div"),
                    sym("noreturn")
                ],
                [sym("caps")]
            ],
            [
                sym("block"),
                sym("entry"),
                [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
                [
                    sym("="),
                    [sym("s0"), sym("i64")],
                    [sym("l.tc.load"), [sym("type"), sym("i64")], [sym("sym"), sym("sandbox")]]
                ],
                [sym("="), [sym("c0"), sym("b1")], [sym("l.ne"), sym("s0"), [sym("i"), 2]]],
                [sym("br"), sym("c0"), sym("bw"), sym("bc")]
            ],
            [
                sym("block"),
                sym("bw"),
                None,
                [sym("="), [sym("vw"), sym("i64")], [sym("l.val.bits"), sym("sb")]],
                [sym("="), [sym("ob"), sym("i64")], [sym("l.sub"), sym("vw"), [sym("i"), 5]]],
                [
                    sym("="),
                    [sym("ow"), sym("i64")],
                    [sym("call.rt"), [sym("sym"), sym("rt_w1d_vec_writable")], sym("ob")]
                ],
                [sym("="), [sym("cw"), sym("b1")], [sym("l.ne"), sym("ow"), [sym("i"), 0]]],
                [sym("br"), sym("cw"), sym("bcap"), sym("bc")]
            ],
            [
                sym("block"),
                sym("bcap"),
                None,
                [
                    sym("="),
                    [sym("nr"), sym("i64")],
                    [sym("l.load"), [sym("type"), sym("i64")], sym("sb"), [sym("i"), 3]]
                ],
                [
                    sym("="),
                    [sym("cp"), sym("i64")],
                    [sym("l.load"), [sym("type"), sym("i64")], sym("sb"), [sym("i"), 11]]
                ],
                [sym("="), [sym("cc"), sym("b1")], [sym("l.ult"), sym("nr"), sym("cp")]],
                [sym("br"), sym("cc"), sym("bst"), sym("bc")]
            ],
            [
                sym("block"),
                sym("bst"),
                None,
                [sym("="), [sym("xw"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                [sym("="), [sym("rv"), sym("i64")], [sym("l.sar"), sym("xw"), [sym("i"), 3]]],
                [sym("="), [sym("b8"), sym("i8")], [sym("l.trunc"), [sym("type"), sym("i8")], sym("rv")]],
                [
                    sym("l.storex"),
                    [sym("type"), sym("i8")],
                    sym("sb"),
                    sym("nr"),
                    [sym("i"), 1],
                    [sym("i"), 19],
                    sym("b8")
                ],
                [sym("="), [sym("n1"), sym("i64")], [sym("l.add"), sym("nr"), [sym("i"), 1]]],
                [sym("l.store"), [sym("type"), sym("i64")], sym("sb"), [sym("i"), 3], sym("n1")],
                [sym("jump"), sym("bj"), sym("sb"), [sym("i"), 42]]
            ],
            [
                sym("block"),
                sym("bc"),
                None,
                [
                    sym("="),
                    [sym("r"), sym("val")],
                    [sym("call.rt"), [sym("sym"), sym("rt_fbip_strbuf_push_byte")], sym("sb"), sym("x")]
                ],
                [sym("jump"), sym("bj"), sym("r"), [sym("i"), 0]]
            ],
            [
                sym("block"),
                sym("bj"),
                [[sym("res"), sym("val")], [sym("liveflag"), sym("i64")]],
                [sym("ret"), sym("res")]
            ]
        ],
        [
            sym("func"),
            sym("neg_veclen_shared_braw"),
            [[sym("v"), sym("val")], [sym("p"), sym("b1")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), [sym("effects"), sym("read"), sym("div")], [sym("caps")]],
            [
                sym("block"),
                sym("entry"),
                [[sym("v"), sym("val")], [sym("p"), sym("b1")]],
                [
                    sym("="),
                    [sym("h"), sym("i64")],
                    [sym("l.load"), [sym("type"), sym("i64")], sym("v"), [sym("i"), -5]]
                ],
                [sym("="), [sym("s"), sym("i64")], [sym("l.and"), sym("h"), [sym("i"), 248]]],
                [sym("="), [sym("i104"), sym("b1")], [sym("l.eq"), sym("s"), [sym("i"), 104]]],
                [sym("br"), sym("i104"), sym("b104"), sym("braw")]
            ],
            [
                sym("block"),
                sym("b104"),
                None,
                [
                    sym("="),
                    [sym("d0"), sym("i64")],
                    [sym("l.load"), [sym("type"), sym("i64")], sym("v"), [sym("i"), 3]]
                ],
                [sym("="), [sym("d1"), sym("i64")], [sym("l.shl"), sym("d0"), [sym("i"), 3]]],
                [sym("="), [sym("d2"), sym("val")], [sym("l.fix.word"), sym("d1")]],
                [sym("jump"), sym("bj"), sym("d2")]
            ],
            [
                sym("block"),
                sym("braw"),
                None,
                [sym("="), [sym("e0"), sym("i64")], [sym("l.shr"), sym("h"), [sym("i"), 8]]],
                [sym("="), [sym("e1"), sym("i64")], [sym("l.sub"), sym("e0"), [sym("i"), 8]]],
                [sym("="), [sym("e2"), sym("val")], [sym("l.fix.word"), sym("e1")]],
                [sym("jump"), sym("bj"), sym("e2")]
            ],
            [
                sym("block"),
                sym("bj"),
                [[sym("res"), sym("val")]],
                [sym("br"), sym("p"), sym("bret"), sym("braw")]
            ],
            [sym("block"), sym("bret"), None, [sym("ret"), sym("res")]]
        ]
    ]

# AIR fixture (part B) with negative match2/ADT/const-ret counterexamples and valid positive patterns.
# local
def xa_be_wasm_diet_neg_fixture_b():
    return [
        sym("air-module"),
        sym("wasmdietnegb"),
        [sym("data"), sym("str_rt"), sym("string"), "Runtime type error"],
        [sym("data"), sym("str_ma"), sym("string"), "corrupted ADT arity"],
        [sym("data"), sym("str_mf"), sym("string"), "Match failure"],
        [
            sym("func"),
            sym("neg_match2_esc"),
            [[sym("v"), sym("val")], [sym("vl"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("attrs"),
                [
                    sym("effects"),
                    sym("read"),
                    sym("write"),
                    sym("alloc"),
                    sym("move"),
                    sym("hp"),
                    sym("trap"),
                    sym("div"),
                    sym("noreturn")
                ],
                [sym("caps")]
            ],
            [
                sym("block"),
                sym("entry"),
                [[sym("v"), sym("val")], [sym("vl"), sym("val")]],
                [sym("="), [sym("lb"), sym("i64")], [sym("l.val.bits"), sym("vl")]],
                [sym("="), [sym("c0"), sym("b1")], [sym("l.ge"), sym("lb"), [sym("i"), 8]]],
                [sym("br"), sym("c0"), sym("brt"), sym("bmf")]
            ],
            [
                sym("block"),
                sym("brt"),
                None,
                [sym("="), [sym("r"), sym("val")], [sym("call.rt"), [sym("sym"), sym("rt_wasm_vref0")], sym("v")]],
                [sym("jump"), sym("bt"), sym("r")]
            ],
            [
                sym("block"),
                sym("bt"),
                [[sym("tp"), sym("val")]],
                [sym("="), [sym("eb"), sym("i64")], [sym("l.val.bits"), sym("tp")]],
                [sym("="), [sym("ce0"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 80]]],
                [sym("br"), sym("ce0"), sym("ch0"), sym("cx1")]
            ],
            [
                sym("block"),
                sym("ch0"),
                None,
                [sym("="), [sym("ci0"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16]]],
                [sym("br"), sym("ci0"), sym("a0"), sym("bma")]
            ],
            [
                sym("block"),
                sym("cx1"),
                None,
                [sym("="), [sym("xi1"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 88]]],
                [sym("br"), sym("xi1"), sym("ch1"), sym("bmf")]
            ],
            [
                sym("block"),
                sym("ch1"),
                None,
                [sym("="), [sym("ci1"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16]]],
                [sym("br"), sym("ci1"), sym("a1"), sym("bma")]
            ],
            [sym("block"), sym("a0"), None, [sym("ret"), sym("tp")]],
            [sym("block"), sym("a1"), None, [sym("ret"), sym("v")]],
            [
                sym("block"),
                sym("bma"),
                None,
                [sym("="), [sym("em"), sym("val")], [sym("h.const"), [sym("data"), sym("str_ma")]]],
                [sym("trap"), [sym("sym"), sym("user")], sym("em")]
            ],
            [
                sym("block"),
                sym("bmf"),
                None,
                [sym("="), [sym("ef"), sym("val")], [sym("h.const"), [sym("data"), sym("str_mf")]]],
                [sym("trap"), [sym("sym"), sym("user")], sym("ef")]
            ]
        ],
        [
            sym("func"),
            sym("neg_adt_inv"),
            [[sym("a"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("attrs"),
                [
                    sym("effects"),
                    sym("read"),
                    sym("write"),
                    sym("alloc"),
                    sym("move"),
                    sym("hp"),
                    sym("trap"),
                    sym("div"),
                    sym("noreturn")
                ],
                [sym("caps")]
            ],
            [
                sym("block"),
                sym("entry"),
                [[sym("a"), sym("val")]],
                [sym("="), [sym("l0"), sym("i64")], [sym("l.val.bits"), sym("a")]],
                [sym("="), [sym("l1"), sym("i64")], [sym("l.and"), sym("l0"), [sym("i"), 7]]],
                [sym("="), [sym("l2"), sym("b1")], [sym("l.eq"), sym("l1"), [sym("i"), 5]]],
                [sym("br"), sym("l2"), sym("lb0"), sym("els1")]
            ],
            [
                sym("block"),
                sym("lb0"),
                None,
                [
                    sym("="),
                    [sym("l3"), sym("i64")],
                    [sym("l.load"), [sym("type"), sym("i64")], sym("a"), [sym("i"), -5]]
                ],
                [sym("="), [sym("l4"), sym("i64")], [sym("l.and"), sym("l3"), [sym("i"), 248]]],
                [sym("="), [sym("l5"), sym("b1")], [sym("l.eq"), sym("l4"), [sym("i"), 104]]],
                [sym("br"), sym("l5"), sym("and2"), sym("els1")]
            ],
            [
                sym("block"),
                sym("and2"),
                None,
                [
                    sym("="),
                    [sym("l8"), sym("i64")],
                    [sym("l.load"), [sym("type"), sym("i64")], sym("a"), [sym("i"), 3]]
                ],
                [sym("="), [sym("c8"), sym("b1")], [sym("l.ge"), sym("l8"), [sym("i"), 1]]],
                [sym("br"), sym("c8"), sym("and4"), sym("els1")]
            ],
            [
                sym("block"),
                sym("and4"),
                None,
                [
                    sym("="),
                    [sym("v10"), sym("val")],
                    [sym("l.load"), [sym("type"), sym("val")], sym("a"), [sym("i"), 11]]
                ],
                [sym("="), [sym("l11"), sym("i64")], [sym("l.val.bits"), sym("v10")]],
                [sym("="), [sym("l12"), sym("i64")], [sym("l.and"), sym("l11"), [sym("i"), 7]]],
                [sym("="), [sym("c11"), sym("b1")], [sym("l.eq"), sym("l12"), [sym("i"), 0]]],
                [sym("br"), sym("c11"), sym("and6"), sym("lb3")]
            ],
            [
                sym("block"),
                sym("and6"),
                None,
                [sym("="), [sym("c14"), sym("b1")], [sym("l.ge"), sym("l11"), [sym("i"), 80]]],
                [sym("br"), sym("c14"), sym("and7"), [sym("lb4"), sym("c11")]]
            ],
            [
                sym("block"),
                sym("and7"),
                None,
                [sym("="), [sym("c16"), sym("b1")], [sym("l.lt"), sym("l11"), [sym("i"), 96]]],
                [sym("br"), sym("c16"), sym("ok"), [sym("lb4"), sym("c11")]]
            ],
            [
                sym("block"),
                sym("lb3"),
                None,
                [sym("="), [sym("l18"), sym("b1")], [sym("l.eq"), sym("l12"), [sym("i"), 6]]],
                [sym("br"), sym("l18"), sym("and8"), sym("els1")]
            ],
            [
                sym("block"),
                sym("lb4"),
                [[sym("l19"), sym("b1")]],
                [sym("br"), sym("l19"), sym("and8"), sym("els1")]
            ],
            [
                sym("block"),
                sym("and8"),
                None,
                [sym("="), [sym("v19"), sym("val")], [sym("h.const"), [sym("i"), 10]]],
                [sym("br"), sym("c11"), sym("lb5"), sym("lb6")]
            ],
            [
                sym("block"),
                sym("lb5"),
                None,
                [sym("="), [sym("l26"), sym("b1")], [sym("l.ge"), sym("l11"), [sym("i"), 80]]],
                [sym("br"), sym("l26"), sym("and9"), sym("els1")]
            ],
            [
                sym("block"),
                sym("lb6"),
                None,
                [
                    sym("="),
                    [sym("l27"), sym("val")],
                    [sym("call.rt"), [sym("sym"), sym("rt_b_ge")], sym("v10"), sym("v19")]
                ],
                [sym("="), [sym("l28"), sym("i64")], [sym("l.val.bits"), sym("l27")]],
                [sym("="), [sym("l29"), sym("b1")], [sym("l.ne"), sym("l28"), [sym("i"), 7]]],
                [sym("br"), sym("l29"), sym("and9"), sym("els1")]
            ],
            [
                sym("block"),
                sym("and9"),
                None,
                [sym("="), [sym("v21"), sym("val")], [sym("h.const"), [sym("i"), 12]]],
                [sym("="), [sym("l30"), sym("i64")], [sym("l.val.bits"), sym("v10")]],
                [sym("="), [sym("l31"), sym("i64")], [sym("l.and"), sym("l30"), [sym("i"), 7]]],
                [sym("="), [sym("l32"), sym("b1")], [sym("l.eq"), sym("l31"), [sym("i"), 0]]],
                [sym("br"), sym("l32"), sym("lb8"), sym("lb9")]
            ],
            [
                sym("block"),
                sym("lb8"),
                None,
                [sym("="), [sym("l33"), sym("b1")], [sym("l.lt"), sym("l30"), [sym("i"), 96]]],
                [sym("br"), sym("l33"), sym("ok"), sym("els1")]
            ],
            [
                sym("block"),
                sym("lb9"),
                None,
                [
                    sym("="),
                    [sym("l34"), sym("val")],
                    [sym("call.rt"), [sym("sym"), sym("rt_b_lt")], sym("v10"), sym("v21")]
                ],
                [sym("="), [sym("l35"), sym("i64")], [sym("l.val.bits"), sym("l34")]],
                [sym("="), [sym("l36"), sym("b1")], [sym("l.eq"), sym("l35"), [sym("i"), 7]]],
                [sym("br"), sym("l36"), sym("ok"), sym("els1")]
            ],
            [sym("block"), sym("ok"), None, [sym("ret"), sym("a")]],
            [
                sym("block"),
                sym("els1"),
                None,
                [sym("="), [sym("er"), sym("val")], [sym("h.const"), [sym("data"), sym("str_rt")]]],
                [sym("trap"), [sym("sym"), sym("user")], sym("er")]
            ]
        ],
        [
            sym("func"),
            sym("neg_constret_coll"),
            [[sym("p"), sym("b1")]],
            sym("->"),
            [sym("val")],
            [
                sym("attrs"),
                [
                    sym("effects"),
                    sym("read"),
                    sym("write"),
                    sym("alloc"),
                    sym("move"),
                    sym("hp"),
                    sym("trap"),
                    sym("div"),
                    sym("noreturn")
                ],
                [sym("caps")]
            ],
            [sym("block"), sym("entry"), [[sym("p"), sym("b1")]], [sym("br"), sym("p"), sym("b0"), sym("b1")]],
            [
                sym("block"),
                sym("b0"),
                None,
                [sym("="), [sym("x0"), sym("val")], [sym("h.const"), [sym("sym"), sym("a,s:b")]]],
                [sym("="), [sym("x1"), sym("val")], [sym("h.const"), [sym("sym"), sym("c")]]],
                [
                    sym("="),
                    [sym("r0"), sym("val")],
                    [sym("call.rt"), [sym("sym"), sym("rt_alloc_vec2_wasm")], sym("x0"), sym("x1")]
                ],
                [sym("ret"), sym("r0")]
            ],
            [
                sym("block"),
                sym("b1"),
                None,
                [sym("="), [sym("y0"), sym("val")], [sym("h.const"), [sym("sym"), sym("a")]]],
                [sym("="), [sym("y1"), sym("val")], [sym("h.const"), [sym("sym"), sym("b,s:c")]]],
                [
                    sym("="),
                    [sym("r1"), sym("val")],
                    [sym("call.rt"), [sym("sym"), sym("rt_alloc_vec2_wasm")], sym("y0"), sym("y1")]
                ],
                [sym("ret"), sym("r1")]
            ]
        ],
        [
            sym("func"),
            sym("pos_constret_same"),
            [[sym("p"), sym("b1")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), [sym("effects")], [sym("caps")]],
            [sym("block"), sym("entry"), [[sym("p"), sym("b1")]], [sym("br"), sym("p"), sym("b0"), sym("b1")]],
            [
                sym("block"),
                sym("b0"),
                None,
                [sym("="), [sym("x0"), sym("val")], [sym("h.const"), [sym("i"), 7]]],
                [sym("ret"), sym("x0")]
            ],
            [
                sym("block"),
                sym("b1"),
                None,
                [sym("="), [sym("x1"), sym("val")], [sym("h.const"), [sym("i"), 7]]],
                [sym("ret"), sym("x1")]
            ]
        ],
        [
            sym("func"),
            sym("pos_match2_ok"),
            [[sym("v"), sym("val")], [sym("vl"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("attrs"),
                [
                    sym("effects"),
                    sym("read"),
                    sym("write"),
                    sym("alloc"),
                    sym("move"),
                    sym("hp"),
                    sym("trap"),
                    sym("div"),
                    sym("noreturn")
                ],
                [sym("caps")]
            ],
            [
                sym("block"),
                sym("entry"),
                [[sym("v"), sym("val")], [sym("vl"), sym("val")]],
                [sym("="), [sym("lb"), sym("i64")], [sym("l.val.bits"), sym("vl")]],
                [sym("="), [sym("c0"), sym("b1")], [sym("l.ge"), sym("lb"), [sym("i"), 8]]],
                [sym("br"), sym("c0"), sym("brt"), sym("bmf")]
            ],
            [
                sym("block"),
                sym("brt"),
                None,
                [sym("="), [sym("r"), sym("val")], [sym("call.rt"), [sym("sym"), sym("rt_wasm_vref0")], sym("v")]],
                [sym("jump"), sym("bt"), sym("r")]
            ],
            [
                sym("block"),
                sym("bt"),
                [[sym("tp"), sym("val")]],
                [sym("="), [sym("eb"), sym("i64")], [sym("l.val.bits"), sym("tp")]],
                [sym("="), [sym("ce0"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 80]]],
                [sym("br"), sym("ce0"), sym("ch0"), sym("cx1")]
            ],
            [
                sym("block"),
                sym("ch0"),
                None,
                [sym("="), [sym("ci0"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16]]],
                [sym("br"), sym("ci0"), sym("a0"), sym("bma")]
            ],
            [
                sym("block"),
                sym("cx1"),
                None,
                [sym("="), [sym("xi1"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 88]]],
                [sym("br"), sym("xi1"), sym("ch1"), sym("bmf")]
            ],
            [
                sym("block"),
                sym("ch1"),
                None,
                [sym("="), [sym("ci1"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16]]],
                [sym("br"), sym("ci1"), sym("a1"), sym("bma")]
            ],
            [sym("block"), sym("a0"), None, [sym("ret"), sym("v")]],
            [sym("block"), sym("a1"), None, [sym("ret"), sym("vl")]],
            [
                sym("block"),
                sym("bma"),
                None,
                [sym("="), [sym("em"), sym("val")], [sym("h.const"), [sym("data"), sym("str_ma")]]],
                [sym("trap"), [sym("sym"), sym("user")], sym("em")]
            ],
            [
                sym("block"),
                sym("bmf"),
                None,
                [sym("="), [sym("ef"), sym("val")], [sym("h.const"), [sym("data"), sym("str_mf")]]],
                [sym("trap"), [sym("sym"), sym("user")], sym("ef")]
            ]
        ],
        [
            sym("func"),
            sym("neg_match2_shared_ch0"),
            [[sym("v"), sym("val")], [sym("vl"), sym("val")], [sym("p"), sym("b1")]],
            sym("->"),
            [sym("val")],
            [
                sym("attrs"),
                [
                    sym("effects"),
                    sym("read"),
                    sym("write"),
                    sym("alloc"),
                    sym("move"),
                    sym("hp"),
                    sym("trap"),
                    sym("div"),
                    sym("noreturn")
                ],
                [sym("caps")]
            ],
            [
                sym("block"),
                sym("entry"),
                [[sym("v"), sym("val")], [sym("vl"), sym("val")], [sym("p"), sym("b1")]],
                [sym("="), [sym("lb"), sym("i64")], [sym("l.val.bits"), sym("vl")]],
                [sym("="), [sym("c0"), sym("b1")], [sym("l.ge"), sym("lb"), [sym("i"), 8]]],
                [sym("br"), sym("c0"), sym("brt"), sym("bmf")]
            ],
            [
                sym("block"),
                sym("brt"),
                None,
                [sym("="), [sym("r"), sym("val")], [sym("call.rt"), [sym("sym"), sym("rt_wasm_vref0")], sym("v")]],
                [sym("jump"), sym("bt"), sym("r")]
            ],
            [
                sym("block"),
                sym("bt"),
                [[sym("tp"), sym("val")]],
                [sym("="), [sym("eb"), sym("i64")], [sym("l.val.bits"), sym("tp")]],
                [sym("="), [sym("ce0"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 80]]],
                [sym("br"), sym("ce0"), sym("ch0"), sym("cx1")]
            ],
            [
                sym("block"),
                sym("ch0"),
                None,
                [sym("="), [sym("ci0"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16]]],
                [sym("br"), sym("ci0"), sym("a0"), sym("bma")]
            ],
            [
                sym("block"),
                sym("cx1"),
                None,
                [sym("="), [sym("xi1"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 88]]],
                [sym("br"), sym("xi1"), sym("ch1"), sym("bmf")]
            ],
            [
                sym("block"),
                sym("ch1"),
                None,
                [sym("="), [sym("ci1"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16]]],
                [sym("br"), sym("ci1"), sym("a1"), sym("bma")]
            ],
            [sym("block"), sym("a0"), None, [sym("br"), sym("p"), sym("a1"), sym("ch0")]],
            [sym("block"), sym("a1"), None, [sym("ret"), sym("vl")]],
            [
                sym("block"),
                sym("bma"),
                None,
                [sym("="), [sym("em"), sym("val")], [sym("h.const"), [sym("data"), sym("str_ma")]]],
                [sym("trap"), [sym("sym"), sym("user")], sym("em")]
            ],
            [
                sym("block"),
                sym("bmf"),
                None,
                [sym("="), [sym("ef"), sym("val")], [sym("h.const"), [sym("data"), sym("str_mf")]]],
                [sym("trap"), [sym("sym"), sym("user")], sym("ef")]
            ]
        ],
        [
            sym("func"),
            sym("pos_match2_coll"),
            [
                [sym("v"), sym("val")],
                [sym("vl"), sym("val")],
                [sym("__wm2a_0"), sym("val")],
                [sym("__wm2f_0"), sym("val")],
                [sym("__wm2r_0"), sym("val")],
                [sym("__wm2c_0"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("attrs"),
                [
                    sym("effects"),
                    sym("read"),
                    sym("write"),
                    sym("alloc"),
                    sym("move"),
                    sym("hp"),
                    sym("trap"),
                    sym("div"),
                    sym("noreturn")
                ],
                [sym("caps")]
            ],
            [
                sym("block"),
                sym("entry"),
                [
                    [sym("v"), sym("val")],
                    [sym("vl"), sym("val")],
                    [sym("__wm2a_0"), sym("val")],
                    [sym("__wm2f_0"), sym("val")],
                    [sym("__wm2r_0"), sym("val")],
                    [sym("__wm2c_0"), sym("val")]
                ],
                [sym("="), [sym("lb"), sym("i64")], [sym("l.val.bits"), sym("vl")]],
                [sym("="), [sym("c0"), sym("b1")], [sym("l.ge"), sym("lb"), [sym("i"), 8]]],
                [sym("br"), sym("c0"), sym("brt"), sym("bmf")]
            ],
            [
                sym("block"),
                sym("brt"),
                None,
                [sym("="), [sym("r"), sym("val")], [sym("call.rt"), [sym("sym"), sym("rt_wasm_vref0")], sym("v")]],
                [sym("jump"), sym("bt"), sym("r")]
            ],
            [
                sym("block"),
                sym("bt"),
                [[sym("tp"), sym("val")]],
                [sym("="), [sym("eb"), sym("i64")], [sym("l.val.bits"), sym("tp")]],
                [sym("="), [sym("ce0"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 80]]],
                [sym("br"), sym("ce0"), sym("ch0"), sym("cx1")]
            ],
            [
                sym("block"),
                sym("ch0"),
                None,
                [sym("="), [sym("ci0"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16]]],
                [sym("br"), sym("ci0"), sym("a0"), sym("bma")]
            ],
            [
                sym("block"),
                sym("cx1"),
                None,
                [sym("="), [sym("xi1"), sym("b1")], [sym("l.eq"), sym("eb"), [sym("i"), 88]]],
                [sym("br"), sym("xi1"), sym("ch1"), sym("bmf")]
            ],
            [
                sym("block"),
                sym("ch1"),
                None,
                [sym("="), [sym("ci1"), sym("b1")], [sym("l.eq"), sym("lb"), [sym("i"), 16]]],
                [sym("br"), sym("ci1"), sym("a1"), sym("bma")]
            ],
            [sym("block"), sym("a0"), None, [sym("ret"), sym("__wm2a_0")]],
            [sym("block"), sym("a1"), None, [sym("ret"), sym("__wm2r_0")]],
            [
                sym("block"),
                sym("bma"),
                None,
                [sym("="), [sym("em"), sym("val")], [sym("h.const"), [sym("data"), sym("str_ma")]]],
                [sym("trap"), [sym("sym"), sym("user")], sym("em")]
            ],
            [
                sym("block"),
                sym("bmf"),
                None,
                [sym("="), [sym("ef"), sym("val")], [sym("h.const"), [sym("data"), sym("str_mf")]]],
                [sym("trap"), [sym("sym"), sym("user")], sym("ef")]
            ]
        ]
    ]

# Return true iff AIR function `fn` contains a `call.rt` to `callee`.
# local
def xa_be_wasm_diet_fn_calls_p(fn, callee):
    blks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blks)
    return xa_be_wasm_diet_blks_call_p(blks, 0, nb, callee)

# Scan `blks[bi..nb-1]` for a `call.rt` to `callee`.
# local
def xa_be_wasm_diet_blks_call_p(blks, bi, nb, callee):
    if (bi >= nb):
        return None
    else:
        is_ = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        ni = xa_air_v_ninsts(is_)
        if al_truthy(xa_be_wasm_diet_insts_call_p(is_, 0, ni, callee)):
            return True
        else:
            return xa_be_wasm_diet_blks_call_p(blks, al_wrap((bi + 1)), nb, callee)

# Scan `insts[i..ni-1]` for a `call.rt` to `callee`.
# local
def xa_be_wasm_diet_insts_call_p(insts, i, ni, callee):
    if (i >= ni):
        return None
    else:
        ins = xa_air_v_inst_at(insts, i)
        a = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "call.rt") and
            pairp(a) and
            al_eq(xa_air_v_op_tag(head(a)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(head(a))), callee)):
            return True
        else:
            return xa_be_wasm_diet_insts_call_p(insts, al_wrap((i + 1)), ni, callee)

# Normalize internal `"user_str"` traps back to `"user"` across `blks[bi..nb-1]` for post-diet AIR verification.
# local
def xa_be_wasm_diet_norm_ustr_blks(blks, bi, nb, acc):
    if (bi >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b = xa_air_v_blk_at(blks, bi)
        tm = xa_air_blk_term(b)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "trap"))
            else None
        )
        ntm = (
            xa_air_mk_term(
                "trap",
                [[sym("imm-sym"), "user"], nth(1, ta)],
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
            if (al_num_eq(xa_list_len(ta), 2) and al_equal(str(xa_air_v_op_arg1(head(ta))), "user_str"))
            else tm
        )
        return xa_be_wasm_diet_norm_ustr_blks(blks, al_wrap((bi + 1)), nb, cons(
            xa_air_mk_blk(
                xa_air_blk_id(b),
                xa_air_blk_name(b),
                xa_air_blk_params(b),
                xa_air_blk_insts(b),
                ntm,
                xa_air_blk_attrs(b)
            ),
            acc
        ))

# Normalize `"user_str"` traps across all functions in `fns` for post-diet AIR verification.
# local
def xa_be_wasm_diet_norm_ustr_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        bs = xa_air_fn_blocks(fn)
        return xa_be_wasm_diet_norm_ustr_fns(tail(fns), cons(
            xa_air_mk_fn(
                xa_air_fn_name(fn),
                xa_air_fn_params(fn),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                xa_be_wasm_diet_norm_ustr_blks(bs, 0, xa_air_v_nblks(bs), None),
                xa_air_fn_valtbl(fn),
                xa_air_fn_valord(fn),
                xa_air_fn_blkidx(fn),
                xa_air_fn_attrs(fn)
            ),
            acc
        ))

# Verify post-diet AIR module `m` with `xa-air-verify-mod-opts` after normalizing internal `user_str` traps.
# local
def xa_be_wasm_diet_verify_post(m):
    m1 = xa_air_mk_mod(
        xa_air_mod_name(m),
        xa_air_mod_data(m),
        xa_be_wasm_diet_norm_ustr_fns(xa_air_mod_funcs(m), None),
        xa_air_mod_attrs(m)
    )
    chk = xa_air_verify_mod_opts(m1, True)
    if al_truthy(head(chk)):
        return True
    else:
        raise RuntimeError(("post-diet AIR verify failed: " + xa_air_drv_join_errs(nth(1, chk), "")))

# CLI self-test (`alien-compiler --call xa-be-wasm-diet-neg-selftest-cli`) verifying all negative diamond/guard/dedup
# counterexamples stay un-rewritten and positive rewrites pass `xa-air-verify-mod-opts` post-diet.
# !caps: (!io !try)
def xa_be_wasm_diet_neg_selftest_cli():
    pa = xa_air_parse_mod(xa_be_wasm_diet_neg_fixture_a())
    ma = (raise_err(tail(pa)) if al_truthy(xa_air_err_p(pa)) else tail(pa))
    ca = xa_air_verify_mod_opts(ma, True)
    _a0 = (True if al_truthy(head(ca)) else raise_err(xa_air_drv_join_errs(nth(1, ca), "")))
    pb = xa_air_parse_mod(xa_be_wasm_diet_neg_fixture_b())
    mb0 = (raise_err(tail(pb)) if al_truthy(xa_air_err_p(pb)) else tail(pb))
    cb = xa_air_verify_mod_opts(mb0, True)
    _b0 = (True if al_truthy(head(cb)) else raise_err(xa_air_drv_join_errs(nth(1, cb), "")))
    dmb = xa_air_build_data_map_loop(xa_air_mod_data(mb0), {})
    mb = xa_be_wasm_spec_print_mod(mb0, dmb)
    td_cmp = [None, None, None, None, None, None, None, None, map_put({}, "compact", True)]
    td_dbg = [None, None, None, None, None, None, None, None, map_put(map_put({}, "compact", True), "dbg", True)]
    oa = xa_be_wasm_spec_f64_mod(ma, None, td_cmp)
    ob = xa_be_wasm_spec_f64_mod(mb, None, td_cmp)
    obd = xa_be_wasm_spec_f64_mod(mb, None, td_dbg)
    _v1 = xa_be_wasm_diet_verify_post(oa)
    _v2 = xa_be_wasm_diet_verify_post(ob)
    _v3 = xa_be_wasm_diet_verify_post(obd)
    fa = xa_air_mod_funcs(oa)
    fb = xa_air_mod_funcs(ob)
    fbd = xa_air_mod_funcs(obd)
    ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        xa_be_wasm_diet_fn_calls_p(nth(6, fb), "rt_wasm_match_adt2")
                                                        if (not al_truthy(xa_be_wasm_diet_fn_calls_p(nth(5, fb), "rt_wasm_match_adt2")))
                                                        else None
                                                    )
                                                    if al_truthy(xa_be_wasm_diet_fn_calls_p(nth(4, fb), "rt_wasm_match_adt2"))
                                                    else None
                                                )
                                                if al_num_eq(xa_air_v_nblks(xa_air_fn_blocks(nth(3, fbd))), 3)
                                                else None
                                            )
                                            if al_num_eq(xa_air_v_nblks(xa_air_fn_blocks(nth(3, fb))), 2)
                                            else None
                                        )
                                        if al_num_eq(xa_air_v_nblks(xa_air_fn_blocks(nth(2, fb))), 3)
                                        else None
                                    )
                                    if (not al_truthy(xa_be_wasm_diet_fn_calls_p(nth(1, fb), "rt_wasm_chk_adt")))
                                    else None
                                )
                                if (not al_truthy(xa_be_wasm_diet_fn_calls_p(nth(0, fb), "rt_wasm_match_adt2")))
                                else None
                            )
                            if (not al_truthy(xa_be_wasm_diet_fn_calls_p(nth(5, fa), "rt_b_vec_len")))
                            else None
                        )
                        if al_num_eq(xa_air_v_nblks(xa_air_fn_blocks(nth(4, fa))), 6)
                        else None
                    )
                    if al_num_eq(xa_air_v_nblks(xa_air_fn_blocks(nth(3, fa))), 6)
                    else None
                )
                if (not al_truthy(xa_be_wasm_diet_fn_calls_p(nth(2, fa), "rt_b_vec_len")))
                else None
            )
            if (not al_truthy(xa_be_wasm_diet_fn_calls_p(nth(1, fa), "rt_wasm_vref1")))
            else None
        )
        if (not al_truthy(xa_be_wasm_diet_fn_calls_p(nth(0, fa), "rt_wasm_vref1")))
        else None
    )
    if al_truthy(ok):
        print("[PASS] wasm compact diet negative/positive + post-diet AIR verify self-test")
        return 0
    else:
        raise RuntimeError("wasm compact diet negative/positive assertion failed")

# Verify a 0-param non-handler 1-inst compare-and-branch block `(= (c b1) (op (var lhs) (imm-i imm))) ; (br c ok err)`.
# local
def xa_be_wasm_gd_adt_cmp_br_p(blk, op, lhs, imm, ok, err, uc):
    if ((blk is None) or
        pairp(xa_air_blk_params(blk)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
        (not al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(blk)), 1))):
        return None
    else:
        i0 = xa_air_v_inst_at(xa_air_blk_insts(blk), 0)
        c = xa_be_wasm_gd_dst(i0)
        a0 = xa_air_inst_args(i0)
        tm = xa_air_blk_term(blk)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "br"))
            else None
        )
        return (
            (
                al_equal(uc.get(c), 1) and
                (
                    al_equal(str(xa_air_inst_op(i0)), op) and
                    (
                        al_bool(al_num_eq(xa_list_len(a0), 2)) and
                        (
                            al_eq(xa_air_v_op_tag(nth(0, a0)), sym("var")) and
                            (
                                al_equal(xa_air_v_op_arg1(nth(0, a0)), lhs) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, a0)), sym("imm-i")) and
                                    (
                                        al_equal(xa_air_v_op_arg1(nth(1, a0)), imm) and
                                        (
                                            al_bool(al_num_eq(xa_list_len(ta), 3)) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
                                                (
                                                    al_equal(xa_air_v_op_arg1(nth(0, ta)), c) and
                                                    (
                                                        al_equal(nth(1, nth(1, ta)), ok) and
                                                        (
                                                            al_bool((nth(2, nth(1, ta)) is None)) and
                                                            (al_equal(nth(1, nth(2, ta)), err) and al_bool((nth(2, nth(2, ta)) is None)))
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
            if al_truthy(c)
            else None
        )

# Return dst name when `ins` is a single-use `(= (d val) (h.const (i k)))`, else nil.
# local
def xa_be_wasm_gd_hconst_i(ins, k, uc):
    hd = xa_be_wasm_gd_dst(ins)
    ha = xa_air_inst_args(ins)
    if (al_truthy(hd) and
        al_equal(uc.get(hd), 1) and
        al_equal(str(xa_air_inst_op(ins)), "h.const") and
        al_num_eq(xa_list_len(ha), 1) and
        al_eq(xa_air_v_op_tag(head(ha)), sym("imm-i")) and
        al_equal(xa_air_v_op_arg1(head(ha)), k)):
        return hd
    else:
        return None

# Verify a 0-param non-handler BigInt compare block (`[h.const k-imm]; call.rt rnm a0 a1; l.val.bits; l.ne 7; br ok err`).
# local
def xa_be_wasm_gd_adt_rt_br_p(blk, rnm, a0, a1, k_imm, ok, err, uc):
    is_ = (None if (blk is None) else xa_air_blk_insts(blk))
    ni = (0 if (is_ is None) else xa_air_v_ninsts(is_))
    off = (1 if (a1 is None) else 0)
    if ((blk is None) or
        pairp(xa_air_blk_params(blk)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
        (not al_num_eq(ni, al_wrap((3 + off))))):
        return None
    else:
        kv = (a1 if al_num_eq(off, 0) else xa_be_wasm_gd_hconst_i(xa_air_v_inst_at(is_, 0), k_imm, uc))
        i0 = xa_air_v_inst_at(is_, off)
        i1 = xa_air_v_inst_at(is_, al_wrap((off + 1)))
        i2 = xa_air_v_inst_at(is_, al_wrap((off + 2)))
        r = xa_be_wasm_gd_dst(i0)
        w = xa_be_wasm_gd_dst(i1)
        c = xa_be_wasm_gd_dst(i2)
        g0 = xa_air_inst_args(i0)
        g1 = xa_air_inst_args(i1)
        g2 = xa_air_inst_args(i2)
        tm = xa_air_blk_term(blk)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "br"))
            else None
        )
        return (
            (
                (
                    (
                        (
                            al_equal(uc.get(r), 1) and
                            (
                                al_equal(uc.get(w), 1) and
                                (
                                    al_equal(uc.get(c), 1) and
                                    (
                                        al_equal(str(xa_air_inst_op(i0)), "call.rt") and
                                        (
                                            al_bool(al_num_eq(xa_list_len(g0), 3)) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(0, g0)), sym("imm-sym")) and
                                                (
                                                    al_equal(str(xa_air_v_op_arg1(nth(0, g0))), rnm) and
                                                    (
                                                        al_eq(xa_air_v_op_tag(nth(1, g0)), sym("var")) and
                                                        (
                                                            al_equal(xa_air_v_op_arg1(nth(1, g0)), a0) and
                                                            (
                                                                al_eq(xa_air_v_op_tag(nth(2, g0)), sym("var")) and
                                                                (
                                                                    al_equal(xa_air_v_op_arg1(nth(2, g0)), kv) and
                                                                    (
                                                                        al_equal(str(xa_air_inst_op(i1)), "l.val.bits") and
                                                                        (
                                                                            al_bool(al_num_eq(xa_list_len(g1), 1)) and
                                                                            (
                                                                                al_eq(xa_air_v_op_tag(head(g1)), sym("var")) and
                                                                                (
                                                                                    al_equal(xa_air_v_op_arg1(head(g1)), r) and
                                                                                    (
                                                                                        al_equal(str(xa_air_inst_op(i2)), "l.ne") and
                                                                                        (
                                                                                            al_bool(al_num_eq(xa_list_len(g2), 2)) and
                                                                                            (
                                                                                                al_eq(xa_air_v_op_tag(nth(0, g2)), sym("var")) and
                                                                                                (
                                                                                                    al_equal(xa_air_v_op_arg1(nth(0, g2)), w) and
                                                                                                    (
                                                                                                        al_eq(xa_air_v_op_tag(nth(1, g2)), sym("imm-i")) and
                                                                                                        (
                                                                                                            al_equal(xa_air_v_op_arg1(nth(1, g2)), 7) and
                                                                                                            (
                                                                                                                al_bool(al_num_eq(xa_list_len(ta), 3)) and
                                                                                                                (
                                                                                                                    al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
                                                                                                                    (
                                                                                                                        al_equal(xa_air_v_op_arg1(nth(0, ta)), c) and
                                                                                                                        (
                                                                                                                            al_equal(nth(1, nth(1, ta)), ok) and
                                                                                                                            (
                                                                                                                                al_bool((nth(2, nth(1, ta)) is None)) and
                                                                                                                                (al_equal(nth(1, nth(2, ta)), err) and al_bool((nth(2, nth(2, ta)) is None)))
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
                        if al_truthy(c)
                        else None
                    )
                    if al_truthy(w)
                    else None
                )
                if al_truthy(r)
                else None
            )
            if al_truthy(kv)
            else None
        )

# Verify upper-bound tail `b14 -> {b15, blt} -> {ok, err}` of the ADT slow BigInt range check (sunk or unsunk `h.const`).
# local
def xa_be_wasm_gd_adt_hi_ok_p(b14, tv, hi_w, ok, err, bmap, uc):
    ni = (-1 if (b14 is None) else xa_air_v_ninsts(xa_air_blk_insts(b14)))
    if ((b14 is None) or
        pairp(xa_air_blk_params(b14)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b14), "handler")) or
        ((not al_num_eq(ni, 4)) and (not al_num_eq(ni, 3)))):
        return None
    else:
        is_ = xa_air_blk_insts(b14)
        off = (1 if al_num_eq(ni, 4) else 0)
        hi_k = (hi_w >> 3)
        v21 = (None if al_num_eq(off, 0) else xa_be_wasm_gd_hconst_i(xa_air_v_inst_at(is_, 0), hi_k, uc))
        n1 = xa_air_v_inst_at(is_, off)
        n2 = xa_air_v_inst_at(is_, al_wrap((off + 1)))
        n3 = xa_air_v_inst_at(is_, al_wrap((off + 2)))
        w14 = xa_be_wasm_gd_dst(n1)
        t14 = xa_be_wasm_gd_dst(n2)
        c14 = xa_be_wasm_gd_dst(n3)
        a1 = xa_air_inst_args(n1)
        a2 = xa_air_inst_args(n2)
        a3 = xa_air_inst_args(n3)
        tm = xa_air_blk_term(b14)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "br"))
            else None
        )
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                (
                                                                                                                    (
                                                                                                                        (
                                                                                                                            xa_be_wasm_gd_adt_rt_br_p(bmap.get(nth(1, nth(2, ta))), "rt_b_lt", tv, v21, hi_k, ok, err, uc)
                                                                                                                            if al_truthy(xa_be_wasm_gd_adt_cmp_br_p(bmap.get(nth(1, nth(1, ta))), "l.lt", w14, hi_w, ok, err, uc))
                                                                                                                            else None
                                                                                                                        )
                                                                                                                        if (nth(2, nth(2, ta)) is None)
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if (nth(2, nth(1, ta)) is None)
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_equal(xa_air_v_op_arg1(nth(0, ta)), c14)
                                                                                                                else None
                                                                                                            )
                                                                                                            if al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var"))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_num_eq(xa_list_len(ta), 3)
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_equal(xa_air_v_op_arg1(nth(1, a3)), 0)
                                                                                                    else None
                                                                                                )
                                                                                                if al_eq(xa_air_v_op_tag(nth(1, a3)), sym("imm-i"))
                                                                                                else None
                                                                                            )
                                                                                            if al_equal(xa_air_v_op_arg1(nth(0, a3)), t14)
                                                                                            else None
                                                                                        )
                                                                                        if al_eq(xa_air_v_op_tag(nth(0, a3)), sym("var"))
                                                                                        else None
                                                                                    )
                                                                                    if al_num_eq(xa_list_len(a3), 2)
                                                                                    else None
                                                                                )
                                                                                if al_equal(str(xa_air_inst_op(n3)), "l.eq")
                                                                                else None
                                                                            )
                                                                            if al_equal(xa_air_v_op_arg1(nth(1, a2)), 7)
                                                                            else None
                                                                        )
                                                                        if al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i"))
                                                                        else None
                                                                    )
                                                                    if al_equal(xa_air_v_op_arg1(nth(0, a2)), w14)
                                                                    else None
                                                                )
                                                                if al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var"))
                                                                else None
                                                            )
                                                            if al_num_eq(xa_list_len(a2), 2)
                                                            else None
                                                        )
                                                        if al_equal(str(xa_air_inst_op(n2)), "l.and")
                                                        else None
                                                    )
                                                    if al_equal(xa_air_v_op_arg1(head(a1)), tv)
                                                    else None
                                                )
                                                if al_eq(xa_air_v_op_tag(head(a1)), sym("var"))
                                                else None
                                            )
                                            if al_num_eq(xa_list_len(a1), 1)
                                            else None
                                        )
                                        if al_equal(str(xa_air_inst_op(n1)), "l.val.bits")
                                        else None
                                    )
                                    if al_equal(uc.get(c14), 1)
                                    else None
                                )
                                if al_equal(uc.get(t14), 1)
                                else None
                            )
                            if al_equal(uc.get(w14), 2)
                            else None
                        )
                        if al_truthy(c14)
                        else None
                    )
                    if al_truthy(t14)
                    else None
                )
                if al_truthy(w14)
                else None
            )
            if al_truthy((True if al_num_eq(off, 0) else v21))
            else None
        )

# Verify `b_a13 -> {b12, bge} -> b14 -> {b15, blt}` tail of ADT slow BigInt range check (sunk or unsunk `h.const`).
# local
def xa_be_wasm_gd_adt_a13_ok_p(b_a13, cse_ct, tv, tb, ta, ct0, lo_w, hi_w, ok, err, bmap, uc):
    ni = (-1 if (b_a13 is None) else xa_air_v_ninsts(xa_air_blk_insts(b_a13)))
    base = (0 if al_truthy(cse_ct) else 1)
    sunk = al_bool(al_num_eq(ni, base))
    if ((b_a13 is None) or
        pairp(xa_air_blk_params(b_a13)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_a13), "handler")) or
        ((not al_truthy(sunk)) and (not al_num_eq(ni, al_wrap((base + 1)))))):
        return None
    else:
        is_ = xa_air_blk_insts(b_a13)
        lo_k = (lo_w >> 3)
        v19 = (None if al_truthy(sunk) else xa_be_wasm_gd_hconst_i(xa_air_v_inst_at(is_, 0), lo_k, uc))
        tm3 = xa_air_blk_term(b_a13)
        t3a = (
            xa_air_term_args(tm3)
            if ((not (tm3 is None)) and al_equal(str(xa_air_term_op(tm3)), "br"))
            else None
        )
        bc_ok = (
            (
                al_bool(al_num_eq(xa_list_len(t3a), 3)) and
                (
                    al_eq(xa_air_v_op_tag(nth(0, t3a)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, t3a)), ct0)
                )
            )
            if al_truthy(cse_ct)
            else (
                lambda k1:
                    (
                        lambda ck:
                            (
                                lambda ka1:
                                    (
                                        (
                                            al_equal(uc.get(ck), 1) and
                                            (
                                                al_equal(str(xa_air_inst_op(k1)), "l.eq") and
                                                (
                                                    al_bool(al_num_eq(xa_list_len(ka1), 2)) and
                                                    (
                                                        al_eq(xa_air_v_op_tag(nth(0, ka1)), sym("var")) and
                                                        (
                                                            al_equal(xa_air_v_op_arg1(nth(0, ka1)), ta) and
                                                            (
                                                                al_eq(xa_air_v_op_tag(nth(1, ka1)), sym("imm-i")) and
                                                                (
                                                                    al_equal(xa_air_v_op_arg1(nth(1, ka1)), 0) and
                                                                    (
                                                                        al_bool(al_num_eq(xa_list_len(t3a), 3)) and
                                                                        (
                                                                            al_eq(xa_air_v_op_tag(nth(0, t3a)), sym("var")) and
                                                                            al_equal(xa_air_v_op_arg1(nth(0, t3a)), ck)
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                        if al_truthy(ck)
                                        else None
                                    )
                            )(xa_air_inst_args(k1))
                    )(xa_be_wasm_gd_dst(k1))
            )(xa_air_v_inst_at(is_, (0 if al_truthy(sunk) else 1)))
        )
        if (al_truthy(bc_ok) and
            (al_truthy(sunk) or al_truthy(v19)) and
            (nth(2, nth(1, t3a)) is None) and
            (nth(2, nth(2, t3a)) is None)):
            b12 = bmap.get(nth(1, nth(1, t3a)))
            bge = bmap.get(nth(1, nth(2, t3a)))
            t12 = (
                xa_air_term_args(xa_air_blk_term(b12))
                if ((not (b12 is None)) and
                    (not (xa_air_blk_term(b12) is None)) and
                    al_equal(str(xa_air_term_op(xa_air_blk_term(b12))), "br"))
                else None
            )
            b14_nm = (nth(1, nth(1, t12)) if al_num_eq(xa_list_len(t12), 3) else None)
            return (
                (
                    (
                        xa_be_wasm_gd_adt_hi_ok_p(bmap.get(b14_nm), tv, hi_w, ok, err, bmap, uc)
                        if al_truthy(xa_be_wasm_gd_adt_rt_br_p(bge, "rt_b_ge", tv, v19, lo_k, b14_nm, err, uc))
                        else None
                    )
                    if al_truthy(xa_be_wasm_gd_adt_cmp_br_p(b12, "l.ge", tb, lo_w, b14_nm, err, uc))
                    else None
                )
                if (not (b14_nm is None))
                else None
            )
        else:
            return None

# Verify every block, operand, truth conversion, and use-count in the ADT slow BigInt range check
# (`b_big -> [b_j ->] b_a13 -> {b12, bge} -> b14 -> {b15, blt}`) across both CSE'd `ct0` and block-local `b1` shapes.
def xa_be_wasm_gd_adt_slow_ok_p(b_big, b_j, bj_nm, tv, tb, ta, ct0, lo_w, hi_w, ok, err, bmap, uc):
    if ((b_big is None) or
        (b_j is None) or
        pairp(xa_air_blk_params(b_big)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_big), "handler")) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b_j), "handler")) or
        (not al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(b_big)), 1))):
        return None
    else:
        cse_ct = al_equal(uc.get(ct0), 4)
        j0 = xa_air_v_inst_at(xa_air_blk_insts(b_big), 0)
        j0d = xa_be_wasm_gd_dst(j0)
        ja0 = xa_air_inst_args(j0)
        tm1 = xa_air_blk_term(b_big)
        tm1_op = ("" if (tm1 is None) else str(xa_air_term_op(tm1)))
        t1a = (None if (tm1 is None) else xa_air_term_args(tm1))
        tm2 = xa_air_blk_term(b_j)
        t2a = (
            xa_air_term_args(tm2)
            if ((not (tm2 is None)) and al_equal(str(xa_air_term_op(tm2)), "br"))
            else None
        )
        bjp = xa_air_blk_params(b_j)
        bjni = xa_air_v_ninsts(xa_air_blk_insts(b_j))
        j_res = ((
            cons(nth(1, nth(1, t2a)), 2)
            if (al_num_eq(xa_list_len(bjp), 1) and
                al_num_eq(bjni, 0) and
                al_equal(uc.get(head(head(bjp))), 1) and
                al_num_eq(xa_list_len(t2a), 3) and
                al_eq(xa_air_v_op_tag(nth(0, t2a)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, t2a)), head(head(bjp))) and
                (nth(2, nth(1, t2a)) is None) and
                al_equal(nth(1, nth(2, t2a)), err) and
                (nth(2, nth(2, t2a)) is None))
            else None
        ) if al_truthy(cse_ct) else ((
            lambda m1:
                (None if (m1 is None) else (cons(nth(1, m1), 4) if al_equal(nth(2, m1), xa_air_blk_name(b_big)) else cons(bj_nm, 3)))
        )(xa_be_wasm_dm_eq_br(b_j, ta, 0, uc)) if ((bjp is None) and al_num_eq(bjni, 1)) else (cons(bj_nm, 3) if ((bjp is None) and al_num_eq(bjni, 2)) else None)))
        a13_nm = (None if (j_res is None) else head(j_res))
        tm1_ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                al_or(
                                                    (
                                                        (
                                                            al_equal(tm1_op, "jump") and
                                                            (
                                                                al_bool(al_num_eq(xa_list_len(t1a), 1)) and
                                                                (
                                                                    al_eq(head(head(t1a)), sym("blk-ref")) and
                                                                    (
                                                                        al_equal(nth(1, head(t1a)), bj_nm) and
                                                                        (
                                                                            al_bool(al_num_eq(xa_list_len(nth(2, head(t1a))), 1)) and
                                                                            (
                                                                                al_eq(xa_air_v_op_tag(head(nth(2, head(t1a)))), sym("var")) and
                                                                                al_equal(xa_air_v_op_arg1(head(nth(2, head(t1a)))), j0d)
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                        if al_truthy(cse_ct)
                                                        else None
                                                    ),
                                                    lambda: (
                                                        al_equal(tm1_op, "br") and
                                                        (
                                                            al_bool(al_num_eq(xa_list_len(t1a), 3)) and
                                                            (
                                                                al_eq(xa_air_v_op_tag(nth(0, t1a)), sym("var")) and
                                                                (
                                                                    al_equal(xa_air_v_op_arg1(nth(0, t1a)), j0d) and
                                                                    (
                                                                        al_equal(nth(1, nth(1, t1a)), a13_nm) and
                                                                        (
                                                                            al_bool((nth(2, nth(1, t1a)) is None)) and
                                                                            (al_equal(nth(1, nth(2, t1a)), err) and al_bool((nth(2, nth(2, t1a)) is None)))
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                                if al_equal(xa_air_v_op_arg1(nth(1, ja0)), 6)
                                                else None
                                            )
                                            if al_eq(xa_air_v_op_tag(nth(1, ja0)), sym("imm-i"))
                                            else None
                                        )
                                        if al_equal(xa_air_v_op_arg1(nth(0, ja0)), ta)
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(nth(0, ja0)), sym("var"))
                                    else None
                                )
                                if al_num_eq(xa_list_len(ja0), 2)
                                else None
                            )
                            if al_equal(str(xa_air_inst_op(j0)), "l.eq")
                            else None
                        )
                        if al_equal(uc.get(j0d), 1)
                        else None
                    )
                    if al_truthy(j0d)
                    else None
                )
                if al_equal(uc.get(ta), tail(j_res))
                else None
            )
            if (not (j_res is None))
            else None
        )
        if al_truthy(tm1_ok):
            return xa_be_wasm_gd_adt_a13_ok_p(bmap.get(a13_nm), cse_ct, tv, tb, ta, ct0, lo_w, hi_w, ok, err, bmap, uc)
        else:
            return None

# Increment incoming edge counts in `m` for every `(blk-ref tgt ...)` operand in terminator args `ops`.
# local
def xa_be_wasm_gd_pred_ops(ops, m):
    if (ops is None):
        return m
    else:
        x = head(ops)
        if (pairp(x) and al_eq(head(x), sym("blk-ref"))):
            tn = nth(1, x)
            c = m.get(tn)
            return xa_be_wasm_gd_pred_ops(tail(ops), map_put(m, tn, (1 if (c is None) else al_wrap((c + 1)))))
        elif (pairp(x) and
            al_eq(head(x), sym("sw-arm")) and
            pairp(nth(2, x)) and
            al_eq(head(nth(2, x)), sym("blk-ref"))):
            tn = nth(1, nth(2, x))
            c = m.get(tn)
            return xa_be_wasm_gd_pred_ops(tail(ops), map_put(m, tn, (1 if (c is None) else al_wrap((c + 1)))))
        else:
            return xa_be_wasm_gd_pred_ops(tail(ops), m)

# Count incoming terminator edge references for every block across `blks[bi..nb-1]`.
def xa_be_wasm_gd_pred_counts(blks, bi, nb, m):
    if (bi >= nb):
        return m
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(blks, bi))
        return xa_be_wasm_gd_pred_counts(blks, al_wrap((bi + 1)), nb, (m if (tm is None) else xa_be_wasm_gd_pred_ops(xa_air_term_args(tm), m)))

# Match a 0-param 1-inst non-handler jump block `(= (r val) (l.load (type val) v (i off))) ; (jump j r)` with `uc[r]==1`.
def xa_be_wasm_dm_load_jump(blk, uc):
    if ((blk is None) or
        pairp(xa_air_blk_params(blk)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
        (not al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(blk)), 1))):
        return None
    else:
        i0 = xa_air_v_inst_at(xa_air_blk_insts(blk), 0)
        dn = xa_be_wasm_gd_dst(i0)
        a0 = xa_air_inst_args(i0)
        tm = xa_air_blk_term(blk)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "jump"))
            else None
        )
        if (al_truthy(dn) and
            al_equal(uc.get(dn), 1) and
            al_equal(str(xa_air_inst_op(i0)), "l.load") and
            al_num_eq(xa_list_len(a0), 3) and
            al_equal(xa_air_v_op_arg1(nth(0, a0)), "val") and
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) and
            al_num_eq(xa_list_len(ta), 1) and
            al_eq(head(head(ta)), sym("blk-ref")) and
            al_num_eq(xa_list_len(nth(2, head(ta))), 1) and
            al_eq(xa_air_v_op_tag(head(nth(2, head(ta)))), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(nth(2, head(ta)))), dn)):
            return [xa_air_v_op_arg1(nth(1, a0)), xa_air_v_op_arg1(nth(2, a0)), nth(1, head(ta))]
        else:
            return None

# Match a 0-param non-handler jump block `(= (r val) (call.rt (sym rnm) args...)) ; (jump j r [(i 0)])` with `uc[r]==1`,
# allowing a cold-sunk single-use `(= (kv val) (h.const (i 1)))` prefix feeding `rt_b_vec_ref` (dropped by `rt_wasm_vref1`).
def xa_be_wasm_dm_rt_jump(blk, uc):
    is_ = (None if (blk is None) else xa_air_blk_insts(blk))
    ni = (0 if (is_ is None) else xa_air_v_ninsts(is_))
    h1 = (xa_be_wasm_gd_hconst_i(xa_air_v_inst_at(is_, 0), 1, uc) if al_num_eq(ni, 2) else None)
    if ((blk is None) or
        pairp(xa_air_blk_params(blk)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
        ((not al_num_eq(ni, 1)) and (not al_truthy(h1)))):
        return None
    else:
        i0 = xa_air_v_inst_at(is_, (1 if al_truthy(h1) else 0))
        dn = xa_be_wasm_gd_dst(i0)
        a0 = xa_air_inst_args(i0)
        tm = xa_air_blk_term(blk)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "jump"))
            else None
        )
        ja = (
            nth(2, head(ta))
            if (al_num_eq(xa_list_len(ta), 1) and al_eq(head(head(ta)), sym("blk-ref")))
            else None
        )
        ex = (tail(ja) if pairp(ja) else None)
        if (al_truthy(dn) and
            al_equal(uc.get(dn), 1) and
            al_equal(str(xa_air_inst_op(i0)), "call.rt") and
            pairp(a0) and
            al_eq(xa_air_v_op_tag(head(a0)), sym("imm-sym")) and
            ((not al_truthy(h1)) or
                (al_equal(str(xa_air_v_op_arg1(head(a0))), "rt_b_vec_ref") and
                    al_num_eq(xa_list_len(a0), 3) and
                    al_eq(xa_air_v_op_tag(nth(2, a0)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(2, a0)), h1))) and
            pairp(ja) and
            al_eq(xa_air_v_op_tag(head(ja)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(ja)), dn) and
            ((ex is None) or
                ((tail(ex) is None) and
                    al_eq(xa_air_v_op_tag(head(ex)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(head(ex)), 0)))):
            return [str(xa_air_v_op_arg1(head(a0))), tail(a0), nth(1, head(ta)), ex]
        else:
            return None

# Match a 0-param non-handler 1-inst `l.eq` branch block `(= (c b1) (l.eq (var lhs) (imm-i imm))) ; (br c t f)` with `uc[c]==1`.
# local
def xa_be_wasm_dm_eq_br(blk, lhs, imm, uc):
    if ((blk is None) or
        pairp(xa_air_blk_params(blk)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
        (not al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(blk)), 1))):
        return None
    else:
        i0 = xa_air_v_inst_at(xa_air_blk_insts(blk), 0)
        c = xa_be_wasm_gd_dst(i0)
        a0 = xa_air_inst_args(i0)
        tm = xa_air_blk_term(blk)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "br"))
            else None
        )
        if (al_truthy(c) and
            al_equal(uc.get(c), 1) and
            al_equal(str(xa_air_inst_op(i0)), "l.eq") and
            al_num_eq(xa_list_len(a0), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a0)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a0)), lhs) and
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("imm-i")) and
            ((imm is None) or al_equal(xa_air_v_op_arg1(nth(1, a0)), imm)) and
            al_num_eq(xa_list_len(ta), 3) and
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, ta)), c) and
            (nth(2, nth(1, ta)) is None) and
            (nth(2, nth(2, ta)) is None)):
            return [xa_air_v_op_arg1(nth(1, a0)), nth(1, nth(1, ta)), nth(1, nth(2, ta))]
        else:
            return None

# Match a 2-arm 1-field ADT dispatch starting at `b` with zero escaping defs and single-predecessor `bt`.
# Returns `(list v-op vlen-op t0-imm t1-imm ma-str mf-str arm0 arm1)` or nil.
# local
def xa_be_wasm_gd_match2_check(is_, ni, ta, entry, bmap, uc, in_cnt):
    if ((ni < 2) or
        (not al_num_eq(xa_list_len(ta), 3)) or
        (not al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var"))) or
        (not (nth(2, nth(1, ta)) is None)) or
        (not (nth(2, nth(2, ta)) is None))):
        return None
    else:
        i0 = xa_air_v_inst_at(is_, al_wrap((ni - 2)))
        i1 = xa_air_v_inst_at(is_, al_wrap((ni - 1)))
        lb = xa_be_wasm_gd_dst(i0)
        c0 = xa_be_wasm_gd_dst(i1)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        rt0_nm = nth(1, nth(1, ta))
        err_nm = nth(1, nth(2, ta))
        rt0 = xa_be_wasm_dm_rt_jump(bmap.get(rt0_nm), uc)
        mf = xa_be_wasm_gd_err_str(bmap.get(err_nm))
        bt_nm = (None if (rt0 is None) else nth(2, rt0))
        bt = (
            bmap.get(bt_nm)
            if (al_truthy(lb) and
                al_truthy(c0) and
                al_truthy(rt0) and
                al_truthy(mf) and
                al_equal(uc.get(lb), 3) and
                al_equal(uc.get(c0), 1) and
                al_equal(str(xa_air_inst_op(i0)), "l.val.bits") and
                al_num_eq(xa_list_len(a0), 1) and
                al_eq(xa_air_v_op_tag(head(a0)), sym("var")) and
                al_equal(str(xa_air_inst_op(i1)), "l.ge") and
                al_num_eq(xa_list_len(a1), 2) and
                al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, a1)), lb) and
                al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, a1)), 8) and
                al_equal(xa_air_v_op_arg1(nth(0, ta)), c0) and
                al_equal(nth(0, rt0), "rt_wasm_vref0") and
                al_num_eq(xa_list_len(nth(1, rt0)), 1) and
                al_eq(xa_air_v_op_tag(head(nth(1, rt0))), sym("var")) and
                (nth(3, rt0) is None) and
                (not al_equal(rt0_nm, entry)) and
                al_equal(in_cnt.get(rt0_nm), 1) and
                (not al_equal(bt_nm, entry)) and
                al_equal(in_cnt.get(bt_nm), 1))
            else None
        )
        if ((not (bt is None)) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bt), "handler"))) and
            al_num_eq(xa_list_len(xa_air_blk_params(bt)), 1) and
            al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(bt)), 2) and
            (not (xa_air_blk_term(bt) is None)) and
            al_equal(str(xa_air_term_op(xa_air_blk_term(bt))), "br")):
            tp = head(head(xa_air_blk_params(bt)))
            tis = xa_air_blk_insts(bt)
            tta = xa_air_term_args(xa_air_blk_term(bt))
            t0 = xa_air_v_inst_at(tis, 0)
            t1 = xa_air_v_inst_at(tis, 1)
            eb = xa_be_wasm_gd_dst(t0)
            ce0 = xa_be_wasm_gd_dst(t1)
            ta0 = xa_air_inst_args(t0)
            ta1 = xa_air_inst_args(t1)
            bt_ok = (
                (
                    (
                        al_equal(uc.get(tp), 1) and
                        (
                            al_equal(uc.get(eb), 2) and
                            (
                                al_equal(uc.get(ce0), 1) and
                                (
                                    al_equal(str(xa_air_inst_op(t0)), "l.val.bits") and
                                    (
                                        al_bool(al_num_eq(xa_list_len(ta0), 1)) and
                                        (
                                            al_eq(xa_air_v_op_tag(head(ta0)), sym("var")) and
                                            (
                                                al_equal(xa_air_v_op_arg1(head(ta0)), tp) and
                                                (
                                                    al_equal(str(xa_air_inst_op(t1)), "l.eq") and
                                                    (
                                                        al_bool(al_num_eq(xa_list_len(ta1), 2)) and
                                                        (
                                                            al_eq(xa_air_v_op_tag(nth(0, ta1)), sym("var")) and
                                                            (
                                                                al_equal(xa_air_v_op_arg1(nth(0, ta1)), eb) and
                                                                (
                                                                    al_eq(xa_air_v_op_tag(nth(1, ta1)), sym("imm-i")) and
                                                                    (
                                                                        al_bool(al_num_eq(xa_list_len(tta), 3)) and
                                                                        (
                                                                            al_eq(xa_air_v_op_tag(nth(0, tta)), sym("var")) and
                                                                            (
                                                                                al_equal(xa_air_v_op_arg1(nth(0, tta)), ce0) and
                                                                                (al_bool((nth(2, nth(1, tta)) is None)) and al_bool((nth(2, nth(2, tta)) is None)))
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
                    if al_truthy(ce0)
                    else None
                )
                if al_truthy(eb)
                else None
            )
            ch0_nm = (nth(1, nth(1, tta)) if al_truthy(bt_ok) else None)
            cx1_nm = (nth(1, nth(2, tta)) if al_truthy(bt_ok) else None)
            m_ch0 = (
                xa_be_wasm_dm_eq_br(bmap.get(ch0_nm), lb, 16, uc)
                if (al_truthy(bt_ok) and (not al_equal(ch0_nm, entry)) and al_equal(in_cnt.get(ch0_nm), 1))
                else None
            )
            m_cx1 = (
                xa_be_wasm_dm_eq_br(bmap.get(cx1_nm), eb, None, uc)
                if ((not (m_ch0 is None)) and (not al_equal(cx1_nm, entry)) and al_equal(in_cnt.get(cx1_nm), 1))
                else None
            )
            ch1_nm = (nth(1, m_cx1) if ((not (m_cx1 is None)) and al_equal(nth(2, m_cx1), err_nm)) else None)
            m_ch1 = (
                xa_be_wasm_dm_eq_br(bmap.get(ch1_nm), lb, 16, uc)
                if ((not (ch1_nm is None)) and (not al_equal(ch1_nm, entry)) and al_equal(in_cnt.get(ch1_nm), 1))
                else None
            )
            ma0 = (None if (m_ch0 is None) else xa_be_wasm_gd_err_str(bmap.get(nth(2, m_ch0))))
            ma1 = (None if (m_ch1 is None) else xa_be_wasm_gd_err_str(bmap.get(nth(2, m_ch1))))
            if (al_truthy(ma0) and al_equal(ma1, ma0)):
                arm0 = nth(1, m_ch0)
                arm1 = nth(1, m_ch1)
                if (al_equal(arm0, rt0_nm) or
                    al_equal(arm0, bt_nm) or
                    al_equal(arm0, ch0_nm) or
                    al_equal(arm0, cx1_nm) or
                    al_equal(arm0, ch1_nm) or
                    al_equal(arm1, rt0_nm) or
                    al_equal(arm1, bt_nm) or
                    al_equal(arm1, ch0_nm) or
                    al_equal(arm1, cx1_nm) or
                    al_equal(arm1, ch1_nm)):
                    return None
                else:
                    return [head(nth(1, rt0)), head(a0), xa_air_v_op_arg1(nth(1, ta1)), nth(0, m_cx1), ma0, mf, arm0, arm1]
            else:
                return None
        else:
            return None

# Collapse 2-arm 1-field ADT `match` (`l.val.bits vlen; l.ge 8 -> rt_wasm_vref0 -> ==t0/==16 | ==t1/==16`)
# into one `rt_wasm_match_adt2` call across `blks[bi..nb-1]`.
def xa_be_wasm_gd_match2_blks(blks, bi, nb, entry, bmap, uc, in_cnt, vt, nid, acc):
    if (bi >= nb):
        return [xa_air_list_to_vec(reverse(acc)), vt, nid]
    else:
        b = xa_air_v_blk_at(blks, bi)
        is_ = xa_air_blk_insts(b)
        ni = xa_air_v_ninsts(is_)
        tm = xa_air_blk_term(b)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "br"))
            else None
        )
        m2 = (None if (ta is None) else xa_be_wasm_gd_match2_check(is_, ni, ta, entry, bmap, uc, in_cnt))
        if (m2 is None):
            return xa_be_wasm_gd_match2_blks(blks, al_wrap((bi + 1)), nb, entry, bmap, uc, in_cnt, vt, nid, cons(b, acc))
        else:
            tsrc = xa_air_term_src(tm)
            vma = head(xa_be_wasm_gd_fresh("__wm2a_", vt, uc, nid))
            vmf = head(xa_be_wasm_gd_fresh("__wm2f_", vt, uc, nid))
            vr = head(xa_be_wasm_gd_fresh("__wm2r_", vt, uc, nid))
            vc = head(xa_be_wasm_gd_fresh("__wm2c_", vt, uc, nid))
            p0 = xa_be_wasm_gd_prefix_rev(is_, 0, al_wrap((ni - 2)), None)
            p1 = cons(
                xa_air_mk_inst([[vc, "b1"]], "l.ne", [[sym("var"), vr], [sym("imm-i"), 0]], None, tsrc, None),
                cons(
                    xa_air_mk_inst(
                        [[vr, "i64"]],
                        "call.rt",
                        [
                            [sym("imm-sym"), "rt_wasm_match_adt2"],
                            nth(0, m2),
                            nth(1, m2),
                            [sym("imm-i"), nth(2, m2)],
                            [sym("imm-i"), nth(3, m2)],
                            [sym("var"), vma],
                            [sym("var"), vmf]
                        ],
                        None,
                        tsrc,
                        None
                    ),
                    cons(
                        xa_air_mk_inst([[vmf, "val"]], "h.const", [[sym("imm-data"), nth(5, m2)]], None, tsrc, None),
                        cons(
                            xa_air_mk_inst([[vma, "val"]], "h.const", [[sym("imm-data"), nth(4, m2)]], None, tsrc, None),
                            p0
                        )
                    )
                )
            )
            vt1 = map_put(map_put(map_put(map_put(vt, vma, [vma, "val", None]), vmf, [vmf, "val", None]), vr, [vr, "i64", None]), vc, [vc, "b1", None])
            return xa_be_wasm_gd_match2_blks(blks, al_wrap((bi + 1)), nb, entry, bmap, uc, in_cnt, vt1, al_wrap((nid + 1)), cons(
                xa_air_mk_blk(
                    xa_air_blk_id(b),
                    xa_air_blk_name(b),
                    xa_air_blk_params(b),
                    xa_air_list_to_vec(reverse(p1)),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), vc], [sym("blk-ref"), nth(6, m2), None], [sym("blk-ref"), nth(7, m2), None]],
                        tsrc,
                        None
                    ),
                    xa_air_blk_attrs(b)
                ),
                acc
            ))

# Scan `insts[i..n-1]` collecting `h.const (i k)` (`icm`), `l.load -5` (`hdrm`), `l.and 248` (`subm`),
# `l.eq 104` (`s104m`), `l.val.bits` (`vbitsm`), `l.sar 3` of `val.bits` (`usarm`), and `l.fix.word` (`fixm`).
# local
def xa_be_wasm_dm_scan_insts(insts, i, n, icm, hdrm, subm, s104m, vbitsm, usarm, fixm):
    if (i >= n):
        return [icm, hdrm, subm, s104m, vbitsm, usarm, fixm]
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        dn = xa_be_wasm_gd_dst(ins)
        a = xa_air_inst_args(ins)
        icm1 = (
            map_put(icm, dn, xa_air_v_op_arg1(head(a)))
            if (al_truthy(dn) and
                al_equal(op, "h.const") and
                al_num_eq(xa_list_len(a), 1) and
                al_eq(xa_air_v_op_tag(head(a)), sym("imm-i")) and
                numberp(xa_air_v_op_arg1(head(a))))
            else icm
        )
        hdrm1 = (
            map_put(hdrm, dn, xa_air_v_op_arg1(nth(1, a)))
            if (al_truthy(dn) and
                al_equal(op, "l.load") and
                al_num_eq(xa_list_len(a), 3) and
                al_equal(xa_air_v_op_arg1(nth(0, a)), "i64") and
                al_eq(xa_air_v_op_tag(nth(1, a)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(2, a)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(2, a)), -5))
            else hdrm
        )
        subm1 = (
            (
                lambda v:
                    (subm if (v is None) else map_put(subm, dn, v))
            )(hdrm1.get(xa_air_v_op_arg1(nth(0, a))))
            if (al_truthy(dn) and
                al_equal(op, "l.and") and
                al_num_eq(xa_list_len(a), 2) and
                al_eq(xa_air_v_op_tag(nth(0, a)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, a)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, a)), 248))
            else subm
        )
        s104m1 = (
            (
                lambda v:
                    (s104m if (v is None) else map_put(s104m, dn, v))
            )(subm1.get(xa_air_v_op_arg1(nth(0, a))))
            if (al_truthy(dn) and
                al_equal(op, "l.eq") and
                al_num_eq(xa_list_len(a), 2) and
                al_eq(xa_air_v_op_tag(nth(0, a)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, a)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, a)), 104))
            else s104m
        )
        vbitsm1 = (
            map_put(vbitsm, dn, xa_air_v_op_arg1(head(a)))
            if (al_truthy(dn) and
                al_equal(op, "l.val.bits") and
                al_num_eq(xa_list_len(a), 1) and
                al_eq(xa_air_v_op_tag(head(a)), sym("var")))
            else vbitsm
        )
        usarm1 = (
            (
                lambda v:
                    (usarm if (v is None) else map_put(usarm, dn, v))
            )(vbitsm1.get(xa_air_v_op_arg1(nth(0, a))))
            if (al_truthy(dn) and
                al_equal(op, "l.sar") and
                al_num_eq(xa_list_len(a), 2) and
                al_eq(xa_air_v_op_tag(nth(0, a)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, a)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, a)), 3))
            else usarm
        )
        fixm1 = (
            map_put(fixm, dn, xa_air_v_op_arg1(head(a)))
            if (al_truthy(dn) and
                al_equal(op, "l.fix.word") and
                al_num_eq(xa_list_len(a), 1) and
                al_eq(xa_air_v_op_tag(head(a)), sym("var")))
            else fixm
        )
        return xa_be_wasm_dm_scan_insts(insts, al_wrap((i + 1)), n, icm1, hdrm1, subm1, s104m1, vbitsm1, usarm1, fixm1)

# Collect `(list icm hdrm subm s104m vbitsm usarm fixm)` across blocks `blks[bi..nb-1]`.
# local
def xa_be_wasm_dm_scan_blks(blks, bi, nb, icm, hdrm, subm, s104m, vbitsm, usarm, fixm):
    if (bi >= nb):
        return [icm, hdrm, subm, s104m, vbitsm, usarm, fixm]
    else:
        is_ = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        r = xa_be_wasm_dm_scan_insts(is_, 0, xa_air_v_ninsts(is_), icm, hdrm, subm, s104m, vbitsm, usarm, fixm)
        return xa_be_wasm_dm_scan_blks(blks, al_wrap((bi + 1)), nb, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r), nth(6, r))

# Match `b_104` / `b_raw` blocks of a `vec-len` diamond for `v` -> `j` with exact 1-arg joins and no escaping defs.
# local
def xa_be_wasm_dm_veclen_arms_p(b104, braw, v, hv, j, uc):
    if ((b104 is None) or
        (braw is None) or
        pairp(xa_air_blk_params(b104)) or
        pairp(xa_air_blk_params(braw)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b104), "handler")) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(braw), "handler")) or
        (not al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(b104)), 3)) or
        (not al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(braw)), 3))):
        return None
    else:
        is1 = xa_air_blk_insts(b104)
        tm1 = xa_air_blk_term(b104)
        is2 = xa_air_blk_insts(braw)
        tm2 = xa_air_blk_term(braw)
        p0 = xa_air_v_inst_at(is1, 0)
        p1 = xa_air_v_inst_at(is1, 1)
        p2 = xa_air_v_inst_at(is1, 2)
        q0 = xa_air_v_inst_at(is2, 0)
        q1 = xa_air_v_inst_at(is2, 1)
        q2 = xa_air_v_inst_at(is2, 2)
        d0 = xa_be_wasm_gd_dst(p0)
        d1 = xa_be_wasm_gd_dst(p1)
        d2 = xa_be_wasm_gd_dst(p2)
        e0 = xa_be_wasm_gd_dst(q0)
        e1 = xa_be_wasm_gd_dst(q1)
        e2 = xa_be_wasm_gd_dst(q2)
        t1a = (
            xa_air_term_args(tm1)
            if ((not (tm1 is None)) and al_equal(str(xa_air_term_op(tm1)), "jump"))
            else None
        )
        t2a = (
            xa_air_term_args(tm2)
            if ((not (tm2 is None)) and al_equal(str(xa_air_term_op(tm2)), "jump"))
            else None
        )
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    al_equal(uc.get(d0), 1) and
                                    (
                                        al_equal(uc.get(d1), 1) and
                                        (
                                            al_equal(uc.get(d2), 1) and
                                            (
                                                al_equal(uc.get(e0), 1) and
                                                (
                                                    al_equal(uc.get(e1), 1) and
                                                    (
                                                        al_equal(uc.get(e2), 1) and
                                                        (
                                                            al_equal(str(xa_air_inst_op(p0)), "l.load") and
                                                            (
                                                                al_bool(al_num_eq(xa_list_len(xa_air_inst_args(p0)), 3)) and
                                                                (
                                                                    al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(p0))), "i64") and
                                                                    (
                                                                        al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(p0))), sym("var")) and
                                                                        (
                                                                            al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(p0))), v) and
                                                                            (
                                                                                al_eq(xa_air_v_op_tag(nth(2, xa_air_inst_args(p0))), sym("imm-i")) and
                                                                                (
                                                                                    al_equal(xa_air_v_op_arg1(nth(2, xa_air_inst_args(p0))), 3) and
                                                                                    (
                                                                                        al_equal(str(xa_air_inst_op(p1)), "l.shl") and
                                                                                        (
                                                                                            al_bool(al_num_eq(xa_list_len(xa_air_inst_args(p1)), 2)) and
                                                                                            (
                                                                                                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(p1))), sym("var")) and
                                                                                                (
                                                                                                    al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(p1))), d0) and
                                                                                                    (
                                                                                                        al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(p1))), sym("imm-i")) and
                                                                                                        (
                                                                                                            al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(p1))), 3) and
                                                                                                            (
                                                                                                                al_equal(str(xa_air_inst_op(p2)), "l.fix.word") and
                                                                                                                (
                                                                                                                    al_bool(al_num_eq(xa_list_len(xa_air_inst_args(p2)), 1)) and
                                                                                                                    (
                                                                                                                        al_eq(xa_air_v_op_tag(head(xa_air_inst_args(p2))), sym("var")) and
                                                                                                                        (
                                                                                                                            al_equal(xa_air_v_op_arg1(head(xa_air_inst_args(p2))), d1) and
                                                                                                                            (
                                                                                                                                al_bool(al_num_eq(xa_list_len(t1a), 1)) and
                                                                                                                                (
                                                                                                                                    al_eq(head(head(t1a)), sym("blk-ref")) and
                                                                                                                                    (
                                                                                                                                        al_equal(nth(1, head(t1a)), j) and
                                                                                                                                        (
                                                                                                                                            al_bool(al_num_eq(xa_list_len(nth(2, head(t1a))), 1)) and
                                                                                                                                            (
                                                                                                                                                al_eq(xa_air_v_op_tag(head(nth(2, head(t1a)))), sym("var")) and
                                                                                                                                                (
                                                                                                                                                    al_equal(xa_air_v_op_arg1(head(nth(2, head(t1a)))), d2) and
                                                                                                                                                    (
                                                                                                                                                        al_equal(str(xa_air_inst_op(q0)), "l.shr") and
                                                                                                                                                        (
                                                                                                                                                            al_bool(al_num_eq(xa_list_len(xa_air_inst_args(q0)), 2)) and
                                                                                                                                                            (
                                                                                                                                                                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(q0))), sym("var")) and
                                                                                                                                                                (
                                                                                                                                                                    al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(q0))), hv) and
                                                                                                                                                                    (
                                                                                                                                                                        al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(q0))), sym("imm-i")) and
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(q0))), 8) and
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(str(xa_air_inst_op(q1)), "l.sub") and
                                                                                                                                                                                (
                                                                                                                                                                                    al_bool(al_num_eq(xa_list_len(xa_air_inst_args(q1)), 2)) and
                                                                                                                                                                                    (
                                                                                                                                                                                        al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(q1))), sym("var")) and
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(q1))), e0) and
                                                                                                                                                                                            (
                                                                                                                                                                                                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(q1))), sym("imm-i")) and
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(q1))), 8) and
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(str(xa_air_inst_op(q2)), "l.fix.word") and
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_bool(al_num_eq(xa_list_len(xa_air_inst_args(q2)), 1)) and
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(q2))), sym("var")) and
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_equal(xa_air_v_op_arg1(head(xa_air_inst_args(q2))), e1) and
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_bool(al_num_eq(xa_list_len(t2a), 1)) and
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            al_eq(head(head(t2a)), sym("blk-ref")) and
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                al_equal(nth(1, head(t2a)), j) and
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    al_bool(al_num_eq(xa_list_len(nth(2, head(t2a))), 1)) and
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        al_eq(xa_air_v_op_tag(head(nth(2, head(t2a)))), sym("var")) and
                                                                                                                                                                                                                                        al_equal(xa_air_v_op_arg1(head(nth(2, head(t2a)))), e2)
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
                                if al_truthy(e2)
                                else None
                            )
                            if al_truthy(e1)
                            else None
                        )
                        if al_truthy(e0)
                        else None
                    )
                    if al_truthy(d2)
                    else None
                )
                if al_truthy(d1)
                else None
            )
            if al_truthy(d0)
            else None
        )

# Return byte width (`1`/`2`/`4`/`8`) for the 4 FBIP strbuf scalar push runtime helpers, else 0.
# local
def xa_be_wasm_dm_sbpush_width(rnm):
    if al_equal(rnm, "rt_fbip_strbuf_push_byte"):
        return 1
    elif al_equal(rnm, "rt_fbip_strbuf_push_u16"):
        return 2
    elif al_equal(rnm, "rt_fbip_strbuf_push_u32"):
        return 4
    elif al_equal(rnm, "rt_fbip_strbuf_push_u64"):
        return 8
    else:
        return 0

# Verify `sis[0..r-end-1]` computes `raw-op == sar(val.bits(xv), 3)` with zero extra instructions or escaping defs.
# local
def xa_be_wasm_dm_sbpush_raw_p(sis, r_end, raw_op, xv, xc, uc, vbitsm, usarm, fixm):
    if al_num_eq(r_end, 0):
        return (
            (
                al_eq(xa_air_v_op_tag(raw_op), sym("imm-i")) and
                (al_bool((not (xc is None))) and al_equal(xa_air_v_op_arg1(raw_op), xc))
            ) or
            (
                al_eq(xa_air_v_op_tag(raw_op), sym("var")) and
                al_equal(usarm.get(xa_air_v_op_arg1(raw_op)), xv)
            )
        )
    elif al_num_eq(r_end, 1):
        i0 = xa_air_v_inst_at(sis, 0)
        rv = xa_be_wasm_gd_dst(i0)
        a0 = xa_air_inst_args(i0)
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (al_eq(xa_air_v_op_tag(nth(1, a0)), sym("imm-i")) and al_equal(xa_air_v_op_arg1(nth(1, a0)), 3))
                                        if al_truthy((
                                            lambda xw:
                                                (al_equal(vbitsm.get(xw), xv) or al_equal(fixm.get(xv), xw))
                                        )(xa_air_v_op_arg1(nth(0, a0))))
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(nth(0, a0)), sym("var"))
                                    else None
                                )
                                if al_num_eq(xa_list_len(a0), 2)
                                else None
                            )
                            if al_equal(str(xa_air_inst_op(i0)), "l.sar")
                            else None
                        )
                        if al_equal(xa_air_v_op_arg1(raw_op), rv)
                        else None
                    )
                    if al_eq(xa_air_v_op_tag(raw_op), sym("var"))
                    else None
                )
                if al_equal(uc.get(rv), 1)
                else None
            )
            if al_truthy(rv)
            else None
        )
    elif al_num_eq(r_end, 2):
        i0 = xa_air_v_inst_at(sis, 0)
        i1 = xa_air_v_inst_at(sis, 1)
        xw = xa_be_wasm_gd_dst(i0)
        rv = xa_be_wasm_gd_dst(i1)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        return (
            (
                (
                    al_equal(uc.get(xw), 1) and
                    (
                        al_equal(uc.get(rv), 1) and
                        (
                            al_eq(xa_air_v_op_tag(raw_op), sym("var")) and
                            (
                                al_equal(xa_air_v_op_arg1(raw_op), rv) and
                                (
                                    al_equal(str(xa_air_inst_op(i0)), "l.val.bits") and
                                    (
                                        al_bool(al_num_eq(xa_list_len(a0), 1)) and
                                        (
                                            al_eq(xa_air_v_op_tag(head(a0)), sym("var")) and
                                            (
                                                al_equal(xa_air_v_op_arg1(head(a0)), xv) and
                                                (
                                                    al_equal(str(xa_air_inst_op(i1)), "l.sar") and
                                                    (
                                                        al_bool(al_num_eq(xa_list_len(a1), 2)) and
                                                        (
                                                            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
                                                            (
                                                                al_equal(xa_air_v_op_arg1(nth(0, a1)), xw) and
                                                                (al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and al_equal(xa_air_v_op_arg1(nth(1, a1)), 3))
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
                if al_truthy(rv)
                else None
            )
            if al_truthy(xw)
            else None
        )
    else:
        return None

# Verify every instruction, store width/address/payload, length bump, and join edge of fast strbuf store block `bst`.
# local
def xa_be_wasm_dm_sbpush_store_p(bst, sb, xv, nr, endr, k, j, ex, uc, icm, vbitsm, usarm, fixm):
    if ((bst is None) or
        pairp(xa_air_blk_params(bst)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bst), "handler"))):
        return None
    else:
        sis = xa_air_blk_insts(bst)
        sni = xa_air_v_ninsts(sis)
        stm = xa_air_blk_term(bst)
        sta = (
            xa_air_term_args(stm)
            if ((not (stm is None)) and al_equal(str(xa_air_term_op(stm)), "jump"))
            else None
        )
        ja = (
            nth(2, head(sta))
            if (al_num_eq(xa_list_len(sta), 1) and
                al_eq(head(head(sta)), sym("blk-ref")) and
                al_equal(nth(1, head(sta)), j))
            else None
        )
        ja_ok = (
            (
                (
                    (
                        al_bool((tail(ja) is None))
                        if (ex is None)
                        else (
                            al_bool(al_num_eq(xa_list_len(ja), 2)) and
                            (al_eq(xa_air_v_op_tag(nth(1, ja)), sym("imm-i")) and al_equal(xa_air_v_op_arg1(nth(1, ja)), 1))
                        )
                    )
                    if al_equal(xa_air_v_op_arg1(head(ja)), sb)
                    else None
                )
                if al_eq(xa_air_v_op_tag(head(ja)), sym("var"))
                else None
            )
            if pairp(ja)
            else None
        )
        st_len = (xa_air_v_inst_at(sis, al_wrap((sni - 1))) if (al_truthy(ja_ok) and (sni >= 2)) else None)
        la = (None if (st_len is None) else xa_air_inst_args(st_len))
        n1 = (
            xa_air_v_op_arg1(nth(3, la))
            if ((not (st_len is None)) and
                (xa_air_inst_dsts(st_len) is None) and
                al_equal(str(xa_air_inst_op(st_len)), "l.store") and
                al_num_eq(xa_list_len(la), 4) and
                al_equal(xa_air_v_op_arg1(nth(0, la)), "i64") and
                al_eq(xa_air_v_op_tag(nth(1, la)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(1, la)), sb) and
                al_eq(xa_air_v_op_tag(nth(2, la)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(2, la)), 3) and
                al_eq(xa_air_v_op_tag(nth(3, la)), sym("var")))
            else None
        )
        si = (-1 if (n1 is None) else (al_wrap((sni - 2)) if ((not (endr is None)) and
            al_equal(n1, endr) and
            al_equal(uc.get(nr), 2) and
            al_equal(uc.get(endr), 2)) else ((
            lambda ai:
                (
                    lambda aa:
                        (
                            al_wrap((sni - 3))
                            if (al_equal(xa_be_wasm_gd_dst(ai), n1) and
                                al_equal(uc.get(n1), 1) and
                                al_equal(str(xa_air_inst_op(ai)), "l.add") and
                                al_num_eq(xa_list_len(aa), 2) and
                                al_eq(xa_air_v_op_tag(nth(0, aa)), sym("var")) and
                                al_equal(xa_air_v_op_arg1(nth(0, aa)), nr) and
                                al_eq(xa_air_v_op_tag(nth(1, aa)), sym("imm-i")) and
                                al_equal(xa_air_v_op_arg1(nth(1, aa)), k))
                            else -1
                        )
                )(xa_air_inst_args(ai))
        )(xa_air_v_inst_at(sis, al_wrap((sni - 2)))) if ((sni >= 3) and al_equal(uc.get(nr), 3) and ((endr is None) or al_equal(uc.get(endr), 1))) else -1)))
        sty = ("i8" if al_num_eq(k, 1) else ("i16" if al_num_eq(k, 2) else ("i32" if al_num_eq(k, 4) else "i64")))
        st_v = (xa_air_v_inst_at(sis, si) if (si >= 0) else None)
        va = (None if (st_v is None) else xa_air_inst_args(st_v))
        if ((not (st_v is None)) and
            (xa_air_inst_dsts(st_v) is None) and
            al_equal(str(xa_air_inst_op(st_v)), "l.storex") and
            al_num_eq(xa_list_len(va), 6) and
            al_equal(xa_air_v_op_arg1(nth(0, va)), sty) and
            al_eq(xa_air_v_op_tag(nth(1, va)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, va)), sb) and
            al_eq(xa_air_v_op_tag(nth(2, va)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(2, va)), nr) and
            al_eq(xa_air_v_op_tag(nth(3, va)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(3, va)), 1) and
            al_eq(xa_air_v_op_tag(nth(4, va)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(4, va)), 19)):
            vop = nth(5, va)
            xc = icm.get(xv)
            if al_num_eq(k, 8):
                return xa_be_wasm_dm_sbpush_raw_p(sis, si, vop, xv, xc, uc, vbitsm, usarm, fixm)
            elif (al_num_eq(si, 0) and al_eq(xa_air_v_op_tag(vop), sym("imm-i")) and (not (xc is None))):
                mask = (255 if al_num_eq(k, 1) else (65535 if al_num_eq(k, 2) else 4294967295))
                return al_equal((xa_air_v_op_arg1(vop) & mask), (xc & mask))
            elif (si >= 1):
                ti = xa_air_v_inst_at(sis, al_wrap((si - 1)))
                tr = xa_be_wasm_gd_dst(ti)
                ta = xa_air_inst_args(ti)
                return (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            xa_be_wasm_dm_sbpush_raw_p(sis, al_wrap((si - 1)), nth(1, ta), xv, xc, uc, vbitsm, usarm, fixm)
                                            if al_equal(xa_air_v_op_arg1(nth(0, ta)), sty)
                                            else None
                                        )
                                        if al_num_eq(xa_list_len(ta), 2)
                                        else None
                                    )
                                    if al_equal(str(xa_air_inst_op(ti)), "l.trunc")
                                    else None
                                )
                                if al_equal(xa_air_v_op_arg1(vop), tr)
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(vop), sym("var"))
                            else None
                        )
                        if al_equal(uc.get(tr), 1)
                        else None
                    )
                    if al_truthy(tr)
                    else None
                )
            else:
                return None
        else:
            return None

# Verify ownership probe block `bw` (`[val.bits sb;] sub 5; rt_w1d_vec_writable; ne 0; br bcap bc`); return `bcap-nm` or nil.
# local
def xa_be_wasm_dm_sbpush_own(bw, bc_nm, sb, uc, vbitsm):
    wni = (
        -1
        if ((bw is None) or
            pairp(xa_air_blk_params(bw)) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bw), "handler")))
        else xa_air_v_ninsts(xa_air_blk_insts(bw))
    )
    if ((not al_num_eq(wni, 3)) and (not al_num_eq(wni, 4))):
        return None
    else:
        wis = xa_air_blk_insts(bw)
        o = al_wrap((wni - 3))
        w0 = xa_air_v_inst_at(wis, 0)
        wsub = xa_air_v_inst_at(wis, o)
        wcall = xa_air_v_inst_at(wis, al_wrap((o + 1)))
        wne = xa_air_v_inst_at(wis, al_wrap((o + 2)))
        dsub = xa_be_wasm_gd_dst(wsub)
        dcall = xa_be_wasm_gd_dst(wcall)
        dne = xa_be_wasm_gd_dst(wne)
        asub = xa_air_inst_args(wsub)
        acall = xa_air_inst_args(wcall)
        ane = xa_air_inst_args(wne)
        wtm = xa_air_blk_term(bw)
        wta = (
            xa_air_term_args(wtm)
            if ((not (wtm is None)) and al_equal(str(xa_air_term_op(wtm)), "br"))
            else None
        )
        vw_ok = (
            (
                lambda d0, a0:
                    (
                        (
                            al_equal(uc.get(d0), 1) and
                            (
                                al_equal(str(xa_air_inst_op(w0)), "l.val.bits") and
                                (
                                    al_bool(al_num_eq(xa_list_len(a0), 1)) and
                                    (
                                        al_eq(xa_air_v_op_tag(head(a0)), sym("var")) and
                                        (
                                            al_equal(xa_air_v_op_arg1(head(a0)), sb) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(0, asub)), sym("var")) and
                                                al_equal(xa_air_v_op_arg1(nth(0, asub)), d0)
                                            )
                                        )
                                    )
                                )
                            )
                        )
                        if al_truthy(d0)
                        else None
                    )
            )(xa_be_wasm_gd_dst(w0), xa_air_inst_args(w0))
            if al_num_eq(wni, 4)
            else (
                al_eq(xa_air_v_op_tag(nth(0, asub)), sym("var")) and
                al_equal(vbitsm.get(xa_air_v_op_arg1(nth(0, asub))), sb)
            )
        )
        if (al_truthy(vw_ok) and
            al_truthy(dsub) and
            al_truthy(dcall) and
            al_truthy(dne) and
            al_equal(uc.get(dsub), 1) and
            al_equal(uc.get(dcall), 1) and
            al_equal(uc.get(dne), 1) and
            al_equal(str(xa_air_inst_op(wsub)), "l.sub") and
            al_num_eq(xa_list_len(asub), 2) and
            al_eq(xa_air_v_op_tag(nth(1, asub)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, asub)), 5) and
            al_equal(str(xa_air_inst_op(wcall)), "call.rt") and
            al_num_eq(xa_list_len(acall), 2) and
            al_eq(xa_air_v_op_tag(nth(0, acall)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, acall))), "rt_w1d_vec_writable") and
            al_eq(xa_air_v_op_tag(nth(1, acall)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, acall)), dsub) and
            al_equal(str(xa_air_inst_op(wne)), "l.ne") and
            al_num_eq(xa_list_len(ane), 2) and
            al_eq(xa_air_v_op_tag(nth(0, ane)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, ane)), dcall) and
            al_eq(xa_air_v_op_tag(nth(1, ane)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, ane)), 0) and
            al_num_eq(xa_list_len(wta), 3) and
            al_eq(xa_air_v_op_tag(nth(0, wta)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, wta)), dne) and
            (nth(2, nth(1, wta)) is None) and
            al_equal(nth(1, nth(2, wta)), bc_nm) and
            (nth(2, nth(2, wta)) is None)):
            return nth(1, nth(1, wta))
        else:
            return None

# Verify full `bw -> bcap -> bst -> jump j (sb [1])` body of a `strbuf-push-{byte,u16,u32,u64}` diamond; return `bcap-nm` or nil.
# local
def xa_be_wasm_dm_sbpush_body(bw_nm, bc_nm, k, sb, xv, j, ex, bmap, uc, icm, vbitsm, usarm, fixm):
    jb = bmap.get(j)
    jps = (None if (jb is None) else xa_air_blk_params(jb))
    jp_ok = (
        (
            al_bool(al_num_eq(xa_list_len(jps), 1))
            if (ex is None)
            else (
                (string_eq_at(head(nth(1, jps)), 0, "pwf_") if al_equal(nth(1, nth(1, jps)), "i64") else None)
                if al_num_eq(xa_list_len(jps), 2)
                else None
            )
        )
        if (not (jb is None))
        else None
    )
    bcap_nm = (xa_be_wasm_dm_sbpush_own(bmap.get(bw_nm), bc_nm, sb, uc, vbitsm) if al_truthy(jp_ok) else None)
    bc = (None if (bcap_nm is None) else bmap.get(bcap_nm))
    cni = (
        -1
        if ((bc is None) or
            pairp(xa_air_blk_params(bc)) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bc), "handler")))
        else xa_air_v_ninsts(xa_air_blk_insts(bc))
    )
    want_cni = (3 if al_num_eq(k, 1) else 4)
    if (not al_num_eq(cni, want_cni)):
        return None
    else:
        cis = xa_air_blk_insts(bc)
        c0 = xa_air_v_inst_at(cis, 0)
        c1 = xa_air_v_inst_at(cis, 1)
        nr = xa_be_wasm_gd_dst(c0)
        cap = xa_be_wasm_gd_dst(c1)
        a0 = xa_air_inst_args(c0)
        a1 = xa_air_inst_args(c1)
        ctm = xa_air_blk_term(bc)
        cta = (
            xa_air_term_args(ctm)
            if ((not (ctm is None)) and al_equal(str(xa_air_term_op(ctm)), "br"))
            else None
        )
        hdr_ok = (
            (
                (
                    al_equal(uc.get(cap), 1) and
                    (
                        al_equal(str(xa_air_inst_op(c0)), "l.load") and
                        (
                            al_bool(al_num_eq(xa_list_len(a0), 3)) and
                            (
                                al_equal(xa_air_v_op_arg1(nth(0, a0)), "i64") and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) and
                                    (
                                        al_equal(xa_air_v_op_arg1(nth(1, a0)), sb) and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) and
                                            (
                                                al_equal(xa_air_v_op_arg1(nth(2, a0)), 3) and
                                                (
                                                    al_equal(str(xa_air_inst_op(c1)), "l.load") and
                                                    (
                                                        al_bool(al_num_eq(xa_list_len(a1), 3)) and
                                                        (
                                                            al_equal(xa_air_v_op_arg1(nth(0, a1)), "i64") and
                                                            (
                                                                al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) and
                                                                (
                                                                    al_equal(xa_air_v_op_arg1(nth(1, a1)), sb) and
                                                                    (
                                                                        al_eq(xa_air_v_op_tag(nth(2, a1)), sym("imm-i")) and
                                                                        (
                                                                            al_equal(xa_air_v_op_arg1(nth(2, a1)), 11) and
                                                                            (
                                                                                al_bool(al_num_eq(xa_list_len(cta), 3)) and
                                                                                (
                                                                                    al_eq(xa_air_v_op_tag(nth(0, cta)), sym("var")) and
                                                                                    (
                                                                                        al_bool((nth(2, nth(1, cta)) is None)) and
                                                                                        (al_equal(nth(1, nth(2, cta)), bc_nm) and al_bool((nth(2, nth(2, cta)) is None)))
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
                if al_truthy(cap)
                else None
            )
            if al_truthy(nr)
            else None
        )
        cap_res = (None if (not al_truthy(hdr_ok)) else ((
            lambda c2:
                (
                    lambda cc:
                        (
                            lambda a2:
                                (
                                    cons(True, None)
                                    if (al_truthy(cc) and
                                        al_equal(uc.get(cc), 1) and
                                        al_equal(xa_air_v_op_arg1(nth(0, cta)), cc) and
                                        al_equal(str(xa_air_inst_op(c2)), "l.ult") and
                                        al_num_eq(xa_list_len(a2), 2) and
                                        al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) and
                                        al_equal(xa_air_v_op_arg1(nth(0, a2)), nr) and
                                        al_eq(xa_air_v_op_tag(nth(1, a2)), sym("var")) and
                                        al_equal(xa_air_v_op_arg1(nth(1, a2)), cap))
                                    else None
                                )
                        )(xa_air_inst_args(c2))
                )(xa_be_wasm_gd_dst(c2))
        )(xa_air_v_inst_at(cis, 2)) if al_num_eq(k, 1) else (
            lambda c2:
                (
                    lambda c3:
                        (
                            lambda endr:
                                (
                                    lambda cc:
                                        (
                                            lambda a2:
                                                (
                                                    lambda a3:
                                                        (
                                                            cons(True, endr)
                                                            if (al_truthy(endr) and
                                                                al_truthy(cc) and
                                                                al_equal(uc.get(cc), 1) and
                                                                al_equal(xa_air_v_op_arg1(nth(0, cta)), cc) and
                                                                al_equal(str(xa_air_inst_op(c2)), "l.add") and
                                                                al_num_eq(xa_list_len(a2), 2) and
                                                                al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) and
                                                                al_equal(xa_air_v_op_arg1(nth(0, a2)), nr) and
                                                                al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) and
                                                                al_equal(xa_air_v_op_arg1(nth(1, a2)), k) and
                                                                al_equal(str(xa_air_inst_op(c3)), "l.ule") and
                                                                al_num_eq(xa_list_len(a3), 2) and
                                                                al_eq(xa_air_v_op_tag(nth(0, a3)), sym("var")) and
                                                                al_equal(xa_air_v_op_arg1(nth(0, a3)), endr) and
                                                                al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) and
                                                                al_equal(xa_air_v_op_arg1(nth(1, a3)), cap))
                                                            else None
                                                        )
                                                )(xa_air_inst_args(c3))
                                        )(xa_air_inst_args(c2))
                                )(xa_be_wasm_gd_dst(c3))
                        )(xa_be_wasm_gd_dst(c2))
                )(xa_air_v_inst_at(cis, 3))
        )(xa_air_v_inst_at(cis, 2))))
        if ((not (cap_res is None)) and
            al_truthy(xa_be_wasm_dm_sbpush_store_p(bmap.get(nth(1, nth(1, cta))), sb, xv, nr, tail(cap_res), k, j, ex, uc, icm, vbitsm, usarm, fixm))):
            return bcap_nm
        else:
            return None

# True when `i0`/`i1` are `sv = l.tc.load sandbox; cv = l.ne sv 2` with `cv == cn` and single uses.
# local
def xa_be_wasm_dm_sandbox_pair_p(i0, i1, cn, uc):
    sv = xa_be_wasm_gd_dst(i0)
    cv = xa_be_wasm_gd_dst(i1)
    a0 = xa_air_inst_args(i0)
    a1 = xa_air_inst_args(i1)
    return (
        (
            (
                al_equal(cv, cn) and
                (
                    al_equal(uc.get(sv), 1) and
                    (
                        al_equal(uc.get(cv), 1) and
                        (
                            al_equal(str(xa_air_inst_op(i0)), "l.tc.load") and
                            (
                                al_bool(al_num_eq(xa_list_len(a0), 2)) and
                                (
                                    al_equal(xa_air_v_op_arg1(nth(0, a0)), "i64") and
                                    (
                                        al_eq(xa_air_v_op_tag(nth(1, a0)), sym("imm-sym")) and
                                        (
                                            al_equal(str(xa_air_v_op_arg1(nth(1, a0))), "sandbox") and
                                            (
                                                al_equal(str(xa_air_inst_op(i1)), "l.ne") and
                                                (
                                                    al_bool(al_num_eq(xa_list_len(a1), 2)) and
                                                    (
                                                        al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
                                                        (
                                                            al_equal(xa_air_v_op_arg1(nth(0, a1)), sv) and
                                                            (al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and al_equal(xa_air_v_op_arg1(nth(1, a1)), 2))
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
            if al_truthy(cv)
            else None
        )
        if al_truthy(sv)
        else None
    )

# Match direct `(l.tc.load sandbox; l.ne 2; br bw bc)` or `pwf` `(l.eq pwf_* 0; br pwfb bcap)` strbuf-push diamond.
# local
def xa_be_wasm_dm_match_sbpush(insts, ni, cn, t1, f1, bmap, uc, icm, vbitsm, usarm, fixm):
    rtj = xa_be_wasm_dm_rt_jump(bmap.get(f1), uc)
    k1 = (0 if (rtj is None) else xa_be_wasm_dm_sbpush_width(nth(0, rtj)))
    if ((ni >= 2) and
        (k1 > 0) and
        al_num_eq(xa_list_len(nth(1, rtj)), 2) and
        al_eq(xa_air_v_op_tag(nth(0, nth(1, rtj))), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, nth(1, rtj))), sym("var")) and
        al_truthy(xa_be_wasm_dm_sandbox_pair_p(xa_air_v_inst_at(insts, al_wrap((ni - 2))), xa_air_v_inst_at(insts, al_wrap((ni - 1))), cn, uc)) and
        (not (xa_be_wasm_dm_sbpush_body(t1, f1, k1, xa_air_v_op_arg1(nth(0, nth(1, rtj))), xa_air_v_op_arg1(nth(1, nth(1, rtj))), nth(2, rtj), nth(3, rtj), bmap, uc, icm, vbitsm, usarm, fixm) is None))):
        return cons(2, rtj)
    elif ((ni >= 1) and
        al_truthy((
            lambda i0:
                (
                    lambda pv:
                        (
                            lambda a0:
                                (
                                    lambda pwfb:
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        al_eq(xa_air_v_op_tag(nth(1, a0)), sym("imm-i")) and
                                                                        (
                                                                            al_equal(xa_air_v_op_arg1(nth(1, a0)), 0) and
                                                                            (
                                                                                al_bool((not (pwfb is None))) and
                                                                                (
                                                                                    al_bool((xa_air_blk_params(pwfb) is None)) and
                                                                                    (
                                                                                        al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(pwfb), "handler")))) and
                                                                                        (
                                                                                            al_bool(al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(pwfb)), 2)) and
                                                                                            (
                                                                                                al_bool((not (xa_air_blk_term(pwfb) is None))) and
                                                                                                al_equal(str(xa_air_term_op(xa_air_blk_term(pwfb))), "br")
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                    if al_truthy(string_eq_at(xa_air_v_op_arg1(nth(0, a0)), 0, "pwf_"))
                                                                    else None
                                                                )
                                                                if al_eq(xa_air_v_op_tag(nth(0, a0)), sym("var"))
                                                                else None
                                                            )
                                                            if al_num_eq(xa_list_len(a0), 2)
                                                            else None
                                                        )
                                                        if al_equal(str(xa_air_inst_op(i0)), "l.eq")
                                                        else None
                                                    )
                                                    if al_equal(uc.get(pv), 1)
                                                    else None
                                                )
                                                if al_equal(pv, cn)
                                                else None
                                            )
                                            if al_truthy(pv)
                                            else None
                                        )
                                )(bmap.get(t1))
                        )(xa_air_inst_args(i0))
                )(xa_be_wasm_gd_dst(i0))
        )(xa_air_v_inst_at(insts, al_wrap((ni - 1)))))):
        pwfb = bmap.get(t1)
        pta = xa_air_term_args(xa_air_blk_term(pwfb))
        p0 = xa_air_v_inst_at(xa_air_blk_insts(pwfb), 0)
        p1 = xa_air_v_inst_at(xa_air_blk_insts(pwfb), 1)
        pcn = (
            xa_air_v_op_arg1(nth(0, pta))
            if (al_num_eq(xa_list_len(pta), 3) and
                al_eq(xa_air_v_op_tag(nth(0, pta)), sym("var")) and
                (nth(2, nth(1, pta)) is None) and
                (nth(2, nth(2, pta)) is None))
            else None
        )
        rtj2 = (None if (pcn is None) else xa_be_wasm_dm_rt_jump(bmap.get(nth(1, nth(2, pta))), uc))
        k2 = (0 if (rtj2 is None) else xa_be_wasm_dm_sbpush_width(nth(0, rtj2)))
        if ((k2 > 0) and
            al_num_eq(xa_list_len(nth(1, rtj2)), 2) and
            al_eq(xa_air_v_op_tag(nth(0, nth(1, rtj2))), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, nth(1, rtj2))), sym("var")) and
            al_truthy(xa_be_wasm_dm_sandbox_pair_p(p0, p1, pcn, uc)) and
            al_equal(xa_be_wasm_dm_sbpush_body(nth(1, nth(1, pta)), nth(1, nth(2, pta)), k2, xa_air_v_op_arg1(nth(0, nth(1, rtj2))), xa_air_v_op_arg1(nth(1, nth(1, rtj2))), nth(2, rtj2), nth(3, rtj2), bmap, uc, icm, vbitsm, usarm, fixm), f1)):
            return cons(1, rtj2)
        else:
            return None
    else:
        return None

# Verify bounds-check block `bt` (`lr = l.load i64 v 3; bc = (k < lr); br bc load_blk trap_bounds`) for exact index `k >= 0`.
# local
def xa_be_wasm_dm_bounds_blk_p(bt, v, k, j, bmap, uc):
    if ((bt is None) or
        pairp(xa_air_blk_params(bt)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bt), "handler")) or
        (not al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(bt)), 2))):
        return None
    else:
        bis = xa_air_blk_insts(bt)
        b0 = xa_air_v_inst_at(bis, 0)
        b1 = xa_air_v_inst_at(bis, 1)
        lr = xa_be_wasm_gd_dst(b0)
        bc = xa_be_wasm_gd_dst(b1)
        a0 = xa_air_inst_args(b0)
        a1 = xa_air_inst_args(b1)
        op1 = str(xa_air_inst_op(b1))
        cmp_ok = (
            al_bool(al_num_eq(xa_list_len(a1), 2)) and
            (
                (
                    (al_equal(op1, "l.ult") or al_equal(op1, "l.lt")) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, a1)), sym("imm-i")) and
                        (
                            al_equal(xa_air_v_op_arg1(nth(0, a1)), k) and
                            (al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) and al_equal(xa_air_v_op_arg1(nth(1, a1)), lr))
                        )
                    )
                ) or
                (
                    (al_equal(op1, "l.ugt") or al_equal(op1, "l.gt")) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
                        (
                            al_equal(xa_air_v_op_arg1(nth(0, a1)), lr) and
                            (al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and al_equal(xa_air_v_op_arg1(nth(1, a1)), k))
                        )
                    )
                )
            )
        )
        btm = xa_air_blk_term(bt)
        bta = (
            xa_air_term_args(btm)
            if ((not (btm is None)) and al_equal(str(xa_air_term_op(btm)), "br"))
            else None
        )
        lj1 = (
            xa_be_wasm_dm_load_jump(bmap.get(nth(1, nth(1, bta))), uc)
            if (al_num_eq(xa_list_len(bta), 3) and
                (nth(2, nth(1, bta)) is None) and
                (nth(2, nth(2, bta)) is None))
            else None
        )
        eb = (None if (lj1 is None) else bmap.get(nth(1, nth(2, bta))))
        return (
            (
                (
                    (
                        al_equal(uc.get(lr), 1) and
                        (
                            al_equal(uc.get(bc), 1) and
                            (
                                al_equal(str(xa_air_inst_op(b0)), "l.load") and
                                (
                                    al_bool(al_num_eq(xa_list_len(a0), 3)) and
                                    (
                                        al_equal(xa_air_v_op_arg1(nth(0, a0)), "i64") and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) and
                                            (
                                                al_equal(xa_air_v_op_arg1(nth(1, a0)), v) and
                                                (
                                                    al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) and
                                                    (
                                                        al_equal(xa_air_v_op_arg1(nth(2, a0)), 3) and
                                                        (
                                                            al_eq(xa_air_v_op_tag(nth(0, bta)), sym("var")) and
                                                            (
                                                                al_equal(xa_air_v_op_arg1(nth(0, bta)), bc) and
                                                                (
                                                                    al_bool((not (lj1 is None))) and
                                                                    (
                                                                        al_equal(nth(0, lj1), v) and
                                                                        (
                                                                            al_equal(nth(1, lj1), al_wrap((11 + al_wrap((8 * k))))) and
                                                                            (
                                                                                al_equal(nth(2, lj1), j) and
                                                                                (
                                                                                    al_bool((not (eb is None))) and
                                                                                    (
                                                                                        al_bool((xa_air_blk_params(eb) is None)) and
                                                                                        (
                                                                                            al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(eb), "handler")))) and
                                                                                            (
                                                                                                al_bool(al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(eb)), 0)) and
                                                                                                (
                                                                                                    al_bool((not (xa_air_blk_term(eb) is None))) and
                                                                                                    (
                                                                                                        al_equal(str(xa_air_term_op(xa_air_blk_term(eb))), "trap") and
                                                                                                        (
                                                                                                            al_bool(al_num_eq(xa_list_len(xa_air_term_args(xa_air_blk_term(eb))), 1)) and
                                                                                                            al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(xa_air_blk_term(eb))))), "bounds")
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
                    if al_truthy(cmp_ok)
                    else None
                )
                if al_truthy(bc)
                else None
            )
            if al_truthy(lr)
            else None
        )

# Verify `b120 -> b152 -> {braw-nm, bc-nm}` raw-struct subtag dispatch on `sv`; return `braw-nm` or nil.
# local
def xa_be_wasm_dm_raw_sub_chain(f1, sv, bc_nm, bmap, uc):
    m120 = xa_be_wasm_dm_eq_br(bmap.get(f1), sv, 120, uc)
    if (m120 is None):
        return None
    else:
        braw_nm = nth(1, m120)
        m152 = xa_be_wasm_dm_eq_br(bmap.get(nth(2, m120)), sv, 152, uc)
        if ((not (m152 is None)) and al_equal(nth(1, m152), braw_nm) and al_equal(nth(2, m152), bc_nm)):
            return braw_nm
        else:
            return None

# Match full `tag==5 -> sub==104[/120/152] -> [bounds] -> load` vs `cold rt_b_vec_ref` / `rt_b_vec_len`; return `(list rnm args j nil)` or nil.
# local
def xa_be_wasm_dm_match_tag5_vec(v, bsub_nm, bc_nm, bmap, uc, icm):
    rtj = xa_be_wasm_dm_rt_jump(bmap.get(bc_nm), uc)
    rnm = ("" if (rtj is None) else nth(0, rtj))
    ra = (None if (rtj is None) else nth(1, rtj))
    j = (None if (rtj is None) else nth(2, rtj))
    bsub = bmap.get(bsub_nm)
    if ((rtj is None) or
        (not (nth(3, rtj) is None)) or
        (bsub is None) or
        pairp(xa_air_blk_params(bsub)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bsub), "handler")) or
        (not al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(bsub)), 3)) or
        (xa_air_blk_term(bsub) is None) or
        (not al_equal(str(xa_air_term_op(xa_air_blk_term(bsub))), "br")) or
        (not pairp(ra)) or
        (not al_eq(xa_air_v_op_tag(head(ra)), sym("var"))) or
        (not al_equal(xa_air_v_op_arg1(head(ra)), v))):
        return None
    else:
        is_ = xa_air_blk_insts(bsub)
        ta = xa_air_term_args(xa_air_blk_term(bsub))
        i0 = xa_air_v_inst_at(is_, 0)
        i1 = xa_air_v_inst_at(is_, 1)
        i2 = xa_air_v_inst_at(is_, 2)
        hv = xa_be_wasm_gd_dst(i0)
        sv = xa_be_wasm_gd_dst(i1)
        c1 = xa_be_wasm_gd_dst(i2)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        a2 = xa_air_inst_args(i2)
        ok_hdr = (
            (
                (
                    (
                        al_equal(uc.get(c1), 1) and
                        (
                            al_equal(str(xa_air_inst_op(i0)), "l.load") and
                            (
                                al_bool(al_num_eq(xa_list_len(a0), 3)) and
                                (
                                    al_equal(xa_air_v_op_arg1(nth(0, a0)), "i64") and
                                    (
                                        al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) and
                                        (
                                            al_equal(xa_air_v_op_arg1(nth(1, a0)), v) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) and
                                                (
                                                    al_equal(xa_air_v_op_arg1(nth(2, a0)), -5) and
                                                    (
                                                        al_equal(str(xa_air_inst_op(i1)), "l.and") and
                                                        (
                                                            al_bool(al_num_eq(xa_list_len(a1), 2)) and
                                                            (
                                                                al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
                                                                (
                                                                    al_equal(xa_air_v_op_arg1(nth(0, a1)), hv) and
                                                                    (
                                                                        al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and
                                                                        (
                                                                            al_equal(xa_air_v_op_arg1(nth(1, a1)), 248) and
                                                                            (
                                                                                al_equal(str(xa_air_inst_op(i2)), "l.eq") and
                                                                                (
                                                                                    al_bool(al_num_eq(xa_list_len(a2), 2)) and
                                                                                    (
                                                                                        al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) and
                                                                                        (
                                                                                            al_equal(xa_air_v_op_arg1(nth(0, a2)), sv) and
                                                                                            (
                                                                                                al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) and
                                                                                                (
                                                                                                    al_equal(xa_air_v_op_arg1(nth(1, a2)), 104) and
                                                                                                    (
                                                                                                        al_bool(al_num_eq(xa_list_len(ta), 3)) and
                                                                                                        (
                                                                                                            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
                                                                                                            (
                                                                                                                al_equal(xa_air_v_op_arg1(nth(0, ta)), c1) and
                                                                                                                (al_bool((nth(2, nth(1, ta)) is None)) and al_bool((nth(2, nth(2, ta)) is None)))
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
                    if al_truthy(c1)
                    else None
                )
                if al_truthy(sv)
                else None
            )
            if al_truthy(hv)
            else None
        )
        t1 = (nth(1, nth(1, ta)) if al_truthy(ok_hdr) else None)
        f1 = (nth(1, nth(2, ta)) if al_truthy(ok_hdr) else None)
        if (not al_truthy(ok_hdr)):
            return None
        elif (al_equal(rnm, "rt_b_vec_len") and
            al_num_eq(xa_list_len(ra), 1) and
            al_equal(uc.get(hv), 2) and
            al_equal(uc.get(sv), 3)):
            braw_nm = xa_be_wasm_dm_raw_sub_chain(f1, sv, bc_nm, bmap, uc)
            if ((not (braw_nm is None)) and
                al_truthy(xa_be_wasm_dm_veclen_arms_p(bmap.get(t1), bmap.get(braw_nm), v, hv, j, uc))):
                return rtj
            else:
                return None
        elif (al_equal(rnm, "rt_b_vec_ref") and
            al_num_eq(xa_list_len(ra), 2) and
            al_eq(xa_air_v_op_tag(nth(1, ra)), sym("var"))):
            k0 = icm.get(xa_air_v_op_arg1(nth(1, ra)))
            k = (k0 if ((not (k0 is None)) and (k0 >= 0)) else None)
            bt = bmap.get(t1)
            lj0 = (None if (k is None) else xa_be_wasm_dm_load_jump(bt, uc))
            t_ok = (
                (
                    True
                    if ((not (lj0 is None)) and
                        al_equal(nth(0, lj0), v) and
                        al_equal(nth(1, lj0), al_wrap((11 + al_wrap((8 * k))))) and
                        al_equal(nth(2, lj0), j))
                    else xa_be_wasm_dm_bounds_blk_p(bt, v, k, j, bmap, uc)
                )
                if (not (k is None))
                else None
            )
            if (not al_truthy(t_ok)):
                return None
            elif (al_equal(f1, bc_nm) and al_equal(uc.get(hv), 1) and al_equal(uc.get(sv), 1)):
                if al_num_eq(k, 1):
                    return ["rt_wasm_vref1", [head(ra)], j, None]
                else:
                    return rtj
            elif (al_num_eq(k, 0) and al_equal(uc.get(hv), 1) and al_equal(uc.get(sv), 3)):
                braw_nm = xa_be_wasm_dm_raw_sub_chain(f1, sv, bc_nm, bmap, uc)
                ljr = (None if (braw_nm is None) else xa_be_wasm_dm_load_jump(bmap.get(braw_nm), uc))
                if ((not (ljr is None)) and
                    al_equal(nth(0, ljr), v) and
                    al_equal(nth(1, ljr), 3) and
                    al_equal(nth(2, ljr), j)):
                    return rtj
                else:
                    return None
            else:
                return None
        else:
            return None

# Prefix length before `cn`: drops a trailing single-use `(= (cn b1) (l.eq sv 104))` left by AIR-L local-b1 GVN.
# local
def xa_be_wasm_dm_trim_cn(insts, ni, cn, uc):
    if ((ni >= 1) and
        al_equal(xa_be_wasm_gd_dst(xa_air_v_inst_at(insts, al_wrap((ni - 1)))), cn) and
        al_equal(uc.get(cn), 1)):
        return al_wrap((ni - 1))
    else:
        return ni

# Construct rewritten block ending with `(= (rv val) (call.rt (sym rnm) args...))` and `(jump (blk-ref j (rv . extra)))`.
# local
def xa_be_wasm_dm_mk_blk(b, p0, rv, rnm, args, j, ex, tsrc):
    p1 = cons(
        xa_air_mk_inst([[rv, "val"]], "call.rt", cons([sym("imm-sym"), rnm], args), None, tsrc, None),
        p0
    )
    return xa_air_mk_blk(
        xa_air_blk_id(b),
        xa_air_blk_name(b),
        xa_air_blk_params(b),
        xa_air_list_to_vec(reverse(p1)),
        xa_air_mk_term("jump", [[sym("blk-ref"), j, cons([sym("var"), rv], ex)]], tsrc, None),
        xa_air_blk_attrs(b)
    )

# Pass 1 of diamond outlining: collapse fast `vref`/`vref0`, full `vec-ref`/`vec-len`, and `strbuf-push-*` diamonds.
# local
def xa_be_wasm_dm_pass1(blks, bi, nb, bmap, uc, icm, s104m, vbitsm, usarm, fixm, vt, nid, acc):
    if (bi >= nb):
        return [xa_air_list_to_vec(reverse(acc)), vt, nid]
    else:
        b = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(b)
        ni = xa_air_v_ninsts(insts)
        tm = xa_air_blk_term(b)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "br"))
            else None
        )
        br_ok = (
            al_bool(al_num_eq(xa_list_len(ta), 3)) and
            (
                al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
                (al_bool((nth(2, nth(1, ta)) is None)) and al_bool((nth(2, nth(2, ta)) is None)))
            )
        )
        cn = (xa_air_v_op_arg1(nth(0, ta)) if al_truthy(br_ok) else None)
        t1 = (nth(1, nth(1, ta)) if al_truthy(br_ok) else None)
        f1 = (nth(1, nth(2, ta)) if al_truthy(br_ok) else None)
        tsrc = (None if (tm is None) else xa_air_term_src(tm))
        sbm = (
            xa_be_wasm_dm_match_sbpush(insts, ni, cn, t1, f1, bmap, uc, icm, vbitsm, usarm, fixm)
            if al_truthy(br_ok)
            else None
        )
        tt = (xa_be_wasm_gd_tag_tail(insts, ni) if (al_truthy(br_ok) and (sbm is None)) else None)
        t5m = (
            xa_be_wasm_dm_match_tag5_vec(nth(0, tt), t1, f1, bmap, uc, icm)
            if ((not (tt is None)) and al_equal(nth(3, tt), cn) and al_num_eq(nth(4, tt), 5))
            else None
        )
        lj1 = (
            xa_be_wasm_dm_load_jump(bmap.get(t1), uc)
            if (al_truthy(br_ok) and (sbm is None) and (t5m is None))
            else None
        )
        rtj = (xa_be_wasm_dm_rt_jump(bmap.get(f1), uc) if (not (lj1 is None)) else None)
        lj2 = (xa_be_wasm_dm_load_jump(bmap.get(f1), uc) if ((not (lj1 is None)) and (rtj is None)) else None)
        fr = xa_be_wasm_gd_fresh("__wdm_", vt, uc, nid)
        rv = head(fr)
        nid1 = tail(fr)
        if (not (sbm is None)):
            return xa_be_wasm_dm_pass1(blks, al_wrap((bi + 1)), nb, bmap, uc, icm, s104m, vbitsm, usarm, fixm, map_put(vt, rv, [rv, "val", None]), nid1, cons(
                xa_be_wasm_dm_mk_blk(b, xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - nth(0, sbm))), None), rv, nth(1, sbm), nth(2, sbm), nth(3, sbm), nth(4, sbm), tsrc),
                acc
            ))
        elif (not (t5m is None)):
            p0 = xa_be_wasm_gd_keep_tail(
                insts,
                ni,
                nth(1, tt),
                nth(2, tt),
                nth(3, tt),
                uc,
                xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None)
            )
            return xa_be_wasm_dm_pass1(blks, al_wrap((bi + 1)), nb, bmap, uc, icm, s104m, vbitsm, usarm, fixm, map_put(vt, rv, [rv, "val", None]), nid1, cons(xa_be_wasm_dm_mk_blk(b, p0, rv, nth(0, t5m), nth(1, t5m), nth(2, t5m), None, tsrc), acc))
        elif ((not (lj1 is None)) and
            (not (rtj is None)) and
            (nth(3, rtj) is None) and
            al_equal(s104m.get(cn), nth(0, lj1)) and
            al_equal(nth(0, rtj), "rt_b_vec_ref") and
            al_num_eq(xa_list_len(nth(1, rtj)), 2) and
            al_eq(xa_air_v_op_tag(head(nth(1, rtj))), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(nth(1, rtj))), nth(0, lj1)) and
            al_equal(nth(2, rtj), nth(2, lj1)) and
            al_eq(xa_air_v_op_tag(nth(1, nth(1, rtj))), sym("var")) and
            al_truthy((
                lambda k:
                    (
                        al_bool((not (k is None))) and
                        (al_bool((k >= 1)) and al_equal(nth(1, lj1), al_wrap((11 + al_wrap((8 * k))))))
                    )
            )(icm.get(xa_air_v_op_arg1(nth(1, nth(1, rtj))))))):
            k = icm.get(xa_air_v_op_arg1(nth(1, nth(1, rtj))))
            return xa_be_wasm_dm_pass1(blks, al_wrap((bi + 1)), nb, bmap, uc, icm, s104m, vbitsm, usarm, fixm, map_put(vt, rv, [rv, "val", None]), nid1, cons(
                xa_be_wasm_dm_mk_blk(b, xa_be_wasm_gd_prefix_rev(insts, 0, xa_be_wasm_dm_trim_cn(insts, ni, cn, uc), None), rv, ("rt_wasm_vref1" if al_num_eq(k, 1) else "rt_b_vec_ref"), ([head(nth(1, rtj))] if al_num_eq(k, 1) else nth(1, rtj)), nth(2, lj1), None, tsrc),
                acc
            ))
        elif ((not (lj1 is None)) and
            (not (lj2 is None)) and
            al_equal(nth(0, lj1), s104m.get(cn)) and
            al_equal(nth(0, lj2), nth(0, lj1)) and
            al_equal(nth(2, lj1), nth(2, lj2)) and
            al_equal(nth(1, lj1), 11) and
            al_equal(nth(1, lj2), 3)):
            return xa_be_wasm_dm_pass1(blks, al_wrap((bi + 1)), nb, bmap, uc, icm, s104m, vbitsm, usarm, fixm, map_put(vt, rv, [rv, "val", None]), nid1, cons(
                xa_be_wasm_dm_mk_blk(b, xa_be_wasm_gd_prefix_rev(insts, 0, xa_be_wasm_dm_trim_cn(insts, ni, cn, uc), None), rv, "rt_wasm_vref0", [[sym("var"), nth(0, lj1)]], nth(2, lj1), None, tsrc),
                acc
            ))
        else:
            return xa_be_wasm_dm_pass1(blks, al_wrap((bi + 1)), nb, bmap, uc, icm, s104m, vbitsm, usarm, fixm, vt, nid, cons(b, acc))

# Pass 2 of diamond outlining: collapse known-vec `sub == 104` `vec-len` diamonds once `is104` has no external uses.
# local
def xa_be_wasm_dm_pass2(blks, bi, nb, entry, bmap, uc, in_cnt, vt, nid, acc):
    if (bi >= nb):
        return [xa_air_list_to_vec(reverse(acc)), vt, nid]
    else:
        b = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(b)
        ni = xa_air_v_ninsts(insts)
        tm = xa_air_blk_term(b)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "br"))
            else None
        )
        hit = (
            (
                lambda i0:
                    (
                        lambda i1:
                            (
                                lambda i2:
                                    (
                                        lambda hv:
                                            (
                                                lambda sv:
                                                    (
                                                        lambda c1:
                                                            (
                                                                lambda a0:
                                                                    (
                                                                        lambda a1:
                                                                            (
                                                                                lambda a2:
                                                                                    (
                                                                                        lambda braw_nm:
                                                                                            (
                                                                                                lambda b104:
                                                                                                    (
                                                                                                        lambda braw:
                                                                                                            (
                                                                                                                lambda j:
                                                                                                                    (
                                                                                                                        cons(xa_air_v_op_arg1(nth(1, a0)), j)
                                                                                                                        if (al_truthy(hv) and
                                                                                                                            al_truthy(sv) and
                                                                                                                            al_truthy(c1) and
                                                                                                                            al_truthy(j) and
                                                                                                                            al_equal(xa_air_v_op_arg1(nth(0, ta)), c1) and
                                                                                                                            (not al_equal(braw_nm, entry)) and
                                                                                                                            al_equal(in_cnt.get(braw_nm), 1) and
                                                                                                                            al_equal(uc.get(hv), 2) and
                                                                                                                            al_equal(uc.get(sv), 1) and
                                                                                                                            al_equal(uc.get(c1), 1) and
                                                                                                                            al_equal(str(xa_air_inst_op(i0)), "l.load") and
                                                                                                                            al_num_eq(xa_list_len(a0), 3) and
                                                                                                                            al_equal(xa_air_v_op_arg1(nth(0, a0)), "i64") and
                                                                                                                            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) and
                                                                                                                            al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) and
                                                                                                                            al_equal(xa_air_v_op_arg1(nth(2, a0)), -5) and
                                                                                                                            al_equal(str(xa_air_inst_op(i1)), "l.and") and
                                                                                                                            al_num_eq(xa_list_len(a1), 2) and
                                                                                                                            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
                                                                                                                            al_equal(xa_air_v_op_arg1(nth(0, a1)), hv) and
                                                                                                                            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and
                                                                                                                            al_equal(xa_air_v_op_arg1(nth(1, a1)), 248) and
                                                                                                                            al_equal(str(xa_air_inst_op(i2)), "l.eq") and
                                                                                                                            al_num_eq(xa_list_len(a2), 2) and
                                                                                                                            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) and
                                                                                                                            al_equal(xa_air_v_op_arg1(nth(0, a2)), sv) and
                                                                                                                            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) and
                                                                                                                            al_equal(xa_air_v_op_arg1(nth(1, a2)), 104) and
                                                                                                                            al_truthy(xa_be_wasm_dm_veclen_arms_p(b104, braw, xa_air_v_op_arg1(nth(1, a0)), hv, j, uc)))
                                                                                                                        else None
                                                                                                                    )
                                                                                                            )((
                                                                                                                    nth(1, head(xa_air_term_args(xa_air_blk_term(b104))))
                                                                                                                    if ((not (b104 is None)) and
                                                                                                                        (not (xa_air_blk_term(b104) is None)) and
                                                                                                                        al_equal(str(xa_air_term_op(xa_air_blk_term(b104))), "jump"))
                                                                                                                    else None
                                                                                                                ))
                                                                                                    )(bmap.get(braw_nm))
                                                                                            )(bmap.get(nth(1, nth(1, ta))))
                                                                                    )(nth(1, nth(2, ta)))
                                                                            )(xa_air_inst_args(i2))
                                                                    )(xa_air_inst_args(i1))
                                                            )(xa_air_inst_args(i0))
                                                    )(xa_be_wasm_gd_dst(i2))
                                            )(xa_be_wasm_gd_dst(i1))
                                    )(xa_be_wasm_gd_dst(i0))
                            )(xa_air_v_inst_at(insts, al_wrap((ni - 1))))
                    )(xa_air_v_inst_at(insts, al_wrap((ni - 2))))
            )(xa_air_v_inst_at(insts, al_wrap((ni - 3))))
            if ((ni >= 3) and
                al_num_eq(xa_list_len(ta), 3) and
                al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
                (nth(2, nth(1, ta)) is None) and
                (nth(2, nth(2, ta)) is None))
            else None
        )
        if (not (hit is None)):
            fr = xa_be_wasm_gd_fresh("__wdm_", vt, uc, nid)
            rv = head(fr)
            return xa_be_wasm_dm_pass2(blks, al_wrap((bi + 1)), nb, entry, bmap, uc, in_cnt, map_put(vt, rv, [rv, "val", None]), tail(fr), cons(
                xa_be_wasm_dm_mk_blk(b, xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None), rv, "rt_b_vec_len", [[sym("var"), head(hit)]], tail(hit), None, xa_air_term_src(tm)),
                acc
            ))
        else:
            return xa_be_wasm_dm_pass2(blks, al_wrap((bi + 1)), nb, entry, bmap, uc, in_cnt, vt, nid, cons(b, acc))

# Apply compact Wasm32 fast/slow diamond outlining across all functions in `fns`.
def xa_be_wasm_diet_diamonds_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        blks0 = xa_air_fn_blocks(fn)
        nb = xa_air_v_nblks(blks0)
        return xa_be_wasm_diet_diamonds_fns(tail(fns), cons(
            (
                fn
                if (nb <= 1)
                else (
                    lambda sc0:
                        (
                            lambda dm0:
                                (
                                    lambda vt0:
                                        (
                                            lambda r1:
                                                (
                                                    lambda blks1:
                                                        (
                                                            lambda sc1:
                                                                (
                                                                    lambda in1:
                                                                        (
                                                                            lambda entry:
                                                                                (
                                                                                    lambda r2:
                                                                                        xa_air_mk_fn(
                                                                                            xa_air_fn_name(fn),
                                                                                            xa_air_fn_params(fn),
                                                                                            xa_air_fn_rets(fn),
                                                                                            xa_air_fn_effects(fn),
                                                                                            xa_air_fn_caps(fn),
                                                                                            nth(0, r2),
                                                                                            nth(1, r2),
                                                                                            xa_air_fn_valord(fn),
                                                                                            xa_air_fn_blkidx(fn),
                                                                                            xa_air_fn_attrs(fn)
                                                                                        )
                                                                                )(xa_be_wasm_dm_pass2(blks1, 0, nb, entry, head(sc1), tail(sc1), in1, nth(1, r1), nth(2, r1), None))
                                                                        )(xa_air_blk_name(xa_air_v_blk_at(blks1, 0)))
                                                                )(xa_be_wasm_gd_pred_counts(blks1, 0, nb, {}))
                                                        )(xa_be_wasm_gd_scan_blks(blks1, 0, nb, {}, {}))
                                                )(nth(0, r1))
                                        )(xa_be_wasm_dm_pass1(blks0, 0, nb, head(sc0), tail(sc0), nth(0, dm0), nth(3, dm0), nth(4, dm0), nth(5, dm0), nth(6, dm0), vt0, 0, None))
                                )((lambda v: ({} if (v is None) else v))(xa_air_fn_valtbl(fn)))
                        )(xa_be_wasm_dm_scan_blks(blks0, 0, nb, {}, {}, {}, {}, {}, {}, {}))
                )(xa_be_wasm_gd_scan_blks(blks0, 0, nb, {}, {}))
            ),
            acc
        ))

# Merge linear jump chain starting from `head-b` (currently at `cur-b`) into `(cons merged-blk consumed-set)`.
# local
def xa_be_wasm_gd_merge_chain(head_b, cur_b, entry, bmap, in_cnt, emitted, consumed, irev):
    tm = xa_air_blk_term(cur_b)
    ta = (
        xa_air_term_args(tm)
        if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "jump"))
        else None
    )
    tn = (
        nth(1, head(ta))
        if (al_num_eq(xa_list_len(ta), 1) and
            al_eq(head(head(ta)), sym("blk-ref")) and
            (nth(2, head(ta)) is None))
        else None
    )
    tb = (
        bmap.get(tn)
        if ((not (tn is None)) and
            (not al_equal(tn, entry)) and
            (not al_equal(tn, xa_air_blk_name(cur_b))) and
            (not al_equal(tn, xa_air_blk_name(head_b))) and
            (emitted.get(tn) is None) and
            (consumed.get(tn) is None) and
            al_equal(in_cnt.get(tn), 1))
        else None
    )
    if ((not (tb is None)) and
        (xa_air_blk_params(tb) is None) and
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tb), "handler")))):
        tis = xa_air_blk_insts(tb)
        irev1 = xa_be_wasm_gd_prefix_rev(tis, 0, xa_air_v_ninsts(tis), irev)
        return xa_be_wasm_gd_merge_chain(head_b, tb, entry, bmap, in_cnt, emitted, map_put(consumed, tn, True), irev1)
    else:
        return cons(
            xa_air_mk_blk(
                xa_air_blk_id(head_b),
                xa_air_blk_name(head_b),
                xa_air_blk_params(head_b),
                xa_air_list_to_vec(reverse(irev)),
                tm,
                xa_air_blk_attrs(head_b)
            ),
            consumed
        )

# Filter `blks[bi..nb-1]` to reachable non-consumed blocks and merge single-predecessor jump chains.
def xa_be_wasm_gd_prune_merge(blks, bi, nb, entry, reach, bmap, in_cnt, emitted, consumed, acc):
    if (bi >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b = xa_air_v_blk_at(blks, bi)
        bn = xa_air_blk_name(b)
        if ((reach.get(bn) is None) or (not (consumed.get(bn) is None))):
            return xa_be_wasm_gd_prune_merge(blks, al_wrap((bi + 1)), nb, entry, reach, bmap, in_cnt, emitted, consumed, acc)
        else:
            is_ = xa_air_blk_insts(b)
            pr = xa_be_wasm_gd_merge_chain(b, b, entry, bmap, in_cnt, map_put(emitted, bn, True), consumed, xa_be_wasm_gd_prefix_rev(is_, 0, xa_air_v_ninsts(is_), None))
            return xa_be_wasm_gd_prune_merge(blks, al_wrap((bi + 1)), nb, entry, reach, bmap, in_cnt, map_put(emitted, bn, True), tail(pr), cons(head(pr), acc))

# True when no other loop header in `hs` lies strictly inside `(lh, le]`.
def xa_be_wasm_lh_innermost_p(hs, lh, le):
    if (hs is None):
        return True
    elif ((head(hs) > lh) and (head(hs) <= le)):
        return None
    else:
        return xa_be_wasm_lh_innermost_p(tail(hs), lh, le)

# Try to match a fused 2x128-bit `v.load`/`v.store` pair at `(bi, ii)` against loop counter `iv-nm`, updating `cands`.
def xa_be_wasm_lh_match_vpair(insts, ii, n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, cands):
    key = al_wrap((al_wrap((bi * 4294967296)) + ii))
    if ((al_wrap((ii + 1)) >= n) or (vp_pos is None) or (vp_pos.get(key) is None)):
        return None
    else:
        ins0 = xa_air_v_inst_at(insts, ii)
        ins1 = xa_air_v_inst_at(insts, al_wrap((ii + 1)))
        op0 = str(xa_air_inst_op(ins0))
        op1 = str(xa_air_inst_op(ins1))
        if (not (al_equal(op0, op1) and (al_equal(op0, "v.load") or al_equal(op0, "v.store")))):
            return None
        else:
            a0 = xa_air_inst_args(ins0)
            a1 = xa_air_inst_args(ins1)
            bop0 = nth(1, a0)
            oop0 = nth(2, a0)
            bop1 = nth(1, a1)
            oop1 = nth(2, a1)
            v128_ok = (
                (
                    xa_be_wasm_v128_ty_p(xa_air_v_dst_type(head(xa_air_inst_dsts(ins1))))
                    if al_truthy(xa_be_wasm_v128_ty_p(xa_air_v_dst_type(head(xa_air_inst_dsts(ins0)))))
                    else None
                )
                if al_equal(op0, "v.load")
                else (
                    xa_be_wasm_v128_ty_p(xa_air_v_op_type(nth(3, a1), valtbl))
                    if al_truthy(xa_be_wasm_v128_ty_p(xa_air_v_op_type(nth(3, a0), valtbl)))
                    else None
                )
            )
            if (not (al_truthy(v128_ok) and
                al_equal(bop0, bop1) and
                al_eq(xa_air_v_op_tag(bop0), sym("var")) and
                al_eq(xa_air_v_op_tag(oop0), sym("var")) and
                al_eq(xa_air_v_op_tag(oop1), sym("var")))):
                return None
            else:
                bsym = xa_air_v_op_arg1(bop0)
                bnm = str(bsym)
                onm0 = str(xa_air_v_op_arg1(oop0))
                onm1 = str(xa_air_v_op_arg1(oop1))
                m0 = xa_be_wasm_lh_match_idx(onm0, 1, 0, iv_nm, aff, sar3)
                m1 = xa_be_wasm_lh_match_idx(onm1, 1, 0, iv_nm, aff, sar3)
                if ((not (m0 is None)) and
                    (not (m1 is None)) and
                    al_num_eq(head(m0), head(m1)) and
                    al_num_eq(tail(m1), (tail(m0) + 16)) and
                    al_truthy(xa_be_wasm_lh_inv_p(bnm, defs, hpm, inv_map))):
                    sh = head(m0)
                    k = tail(m0)
                    e = (k + 32)
                    ck = (bnm + (bytes_byte(0) + ("1:" + str(sh))))
                    prev = cands.get(ck)
                    ent = (
                        [bsym, 1, sh, k, e, None, is_body, [key]]
                        if (prev is None)
                        else [
                            bsym,
                            1,
                            sh,
                            (k if (k < nth(3, prev)) else nth(3, prev)),
                            (e if (e > nth(4, prev)) else nth(4, prev)),
                            nth(5, prev),
                            al_or(nth(6, prev), lambda: is_body),
                            cons(key, nth(7, prev))
                        ]
                    )
                    return map_put(cands, ck, ent)
                else:
                    return None

# Collect all eligible `l.loadx`/`l.storex`/32B-`vpair` candidates across blocks `bi..le` for guarded hoisting.
def xa_be_wasm_lh_collect_all_blks(blks, bi, le, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, cands):
    if (bi > le):
        return cands
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        c2 = xa_be_wasm_lh_collect_insts(
            insts,
            0,
            xa_air_v_ninsts(insts),
            bi,
            True,
            iv_nm,
            defs,
            hpm,
            inv_map,
            valtbl,
            aff,
            sar3,
            vp_pos,
            cands
        )
        return xa_be_wasm_lh_collect_all_blks(blks, al_wrap((bi + 1)), le, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, c2)

# Commit valid candidate spans from `cands` into `(list skip vp-skip hoist-list)` for a loop.
def xa_be_wasm_lh_commit_v(cks, cands, iv_sym, lim_op, step, le_p, skip, vp_skip, hacc):
    if (cks is None):
        return [skip, vp_skip, hacc]
    else:
        e = cands.get(head(cks))
        lo = nth(3, e)
        hi = nth(4, e)
        if (al_truthy(nth(6, e)) and
            (lo >= -2147483648) and
            (hi <= 2147483647) and
            ((hi - lo) <= 4096) and
            (hi > lo)):
            return xa_be_wasm_lh_commit_v(tail(cks), cands, iv_sym, lim_op, step, le_p, xa_be_wasm_lh_mark_skip(nth(5, e), skip), xa_be_wasm_lh_mark_skip(nth(7, e), vp_skip), cons([nth(0, e), iv_sym, lim_op, nth(1, e), nth(2, e), step, lo, hi, le_p], hacc))
        else:
            return xa_be_wasm_lh_commit_v(tail(cks), cands, iv_sym, lim_op, step, le_p, skip, vp_skip, hacc)

# Plan Mode 1 (trapping preheader) or Mode 2 (non-trapping guarded fast/slow split) hoisting for one validated loop.
def xa_be_wasm_lh_plan_loop(blks, lh, le, body_bi, bidx, all_hs, iv_sym, iv_nm, lim_norm, step, le_p, trap_ok, ninsts, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, skip, vp_skip, lhoist, ghoist):
    cm1 = (
        (
            lambda c1:
                xa_be_wasm_lh_commit_v(map_keys(c1), c1, iv_sym, lim_norm, step, le_p, skip, vp_skip, None)
        )(xa_be_wasm_lh_collect_chain(
                blks,
                body_bi,
                lh,
                le,
                bidx,
                iv_nm,
                defs,
                hpm,
                inv_map,
                valtbl,
                aff,
                xa_be_wasm_lh_sar3_zero(map_keys(sar3), sar3, {}),
                vp_pos,
                {}
            ))
        if al_truthy(trap_ok)
        else None
    )
    if ((not (cm1 is None)) and (not (nth(2, cm1) is None))):
        return [nth(0, cm1), nth(1, cm1), map_put(lhoist, lh, nth(2, cm1)), ghoist]
    elif (al_truthy(xa_be_wasm_lh_innermost_p(all_hs, lh, le)) and (ninsts <= 80)):
        c2 = xa_be_wasm_lh_collect_all_blks(blks, al_wrap((lh + 1)), le, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, {})
        cm2 = xa_be_wasm_lh_commit_v(map_keys(c2), c2, iv_sym, lim_norm, step, le_p, {}, {}, None)
        if (nth(2, cm2) is None):
            return [skip, vp_skip, lhoist, ghoist]
        else:
            return [skip, vp_skip, lhoist, map_put(ghoist, lh, [nth(2, cm2), nth(0, cm2), nth(1, cm2)])]
    else:
        return [skip, vp_skip, lhoist, ghoist]

# Merge all keys `ks` from map `src` into map `dst` (with value `t`).
def xa_be_wasm_lh_merge_map(ks, src, dst):
    if (ks is None):
        return dst
    else:
        k = head(ks)
        return xa_be_wasm_lh_merge_map(tail(ks), src, (dst if (src.get(k) is None) else map_put(dst, k, True)))

# Emit non-trapping `oob_lo | oob_hi` check for one entry in `hlst` (`tb` holds precomputed `iv_max`).
# local
def xa_be_wasm_ghoist_emit_one_chk(ent, iv_op, tb, fx, mc, acc, first_p):
    base_op = [sym("var"), nth(0, ent)]
    sc = nth(3, ent)
    sh = nth(4, ent)
    lo = nth(6, ent)
    span = (nth(7, ent) - lo)
    r0 = xa_be_wasm_op(base_op, 126, None, fx, mc, acc)
    r1 = xa_be_wasm_op(iv_op, 126, None, fx, tail(r0), head(r0))
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_be_wasm_chk_limit_fx(span, fx, __th_4))(xa_obj_wasm_op(124, __th_3))
                    )(xa_obj_wasm_i64_const((lo - 4096), __th_2))
            )(xa_obj_wasm_op(124, __th_1))
    )(xa_be_wasm_lhoist_scale(sc, sh, head(r1)))
    a1b = (a1 if al_truthy(first_p) else xa_obj_wasm_op(114, a1))
    r2 = xa_be_wasm_op(base_op, 126, None, fx, tail(r1), a1b)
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
                                            (lambda __th_6: xa_obj_wasm_op(114, __th_6))(xa_be_wasm_chk_limit_fx(span, fx, __th_5))
                                    )(xa_obj_wasm_op(124, __th_4))
                            )(xa_obj_wasm_i64_const((lo - 4096), __th_3))
                    )(xa_obj_wasm_op(124, __th_2))
            )(xa_be_wasm_lhoist_scale(sc, sh, __th_1))
    )(xa_obj_wasm_local_get(tb, head(r2)))
    return cons(a2, tail(r2))

# Emit OR-ed OOB checks for every hoisted span in `hlst`, leaving `0` iff all spans are in `[4096, g_memlim)`.
# local
def xa_be_wasm_ghoist_emit_chks(hlst, iv_op, tb, fx, mc, acc, first_p):
    if (hlst is None):
        return cons(acc, mc)
    else:
        r = xa_be_wasm_ghoist_emit_one_chk(head(hlst), iv_op, tb, fx, mc, acc, first_p)
        return xa_be_wasm_ghoist_emit_chks(tail(hlst), iv_op, tb, fx, tail(r), head(r), None)

# Emit non-trapping preheader boolean guard (`i32` 1 = all hoisted spans safe for fast loop, 0 = run slow fallback).
def xa_be_wasm_ghoist_emit_guard(hlst, fx, mc, acc):
    e0 = head(hlst)
    iv_op = [sym("var"), nth(1, e0)]
    lim_op = nth(2, e0)
    step = nth(5, e0)
    le_p = nth(8, e0)
    is_imm = al_eq(xa_air_v_op_tag(lim_op), sym("imm-i"))
    tb = fx.get("tb")
    r0 = xa_be_wasm_op(iv_op, 126, None, fx, mc, acc)
    r1 = xa_be_wasm_op(lim_op, 126, None, fx, tail(r0), head(r0))
    a1 = xa_obj_wasm_op((87 if al_truthy(le_p) else 83), head(r1))
    r2 = xa_be_wasm_op(iv_op, 126, None, fx, tail(r1), a1)
    a2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: xa_obj_wasm_op(113, __th_3))(xa_obj_wasm_op(89, __th_2))
            )(xa_obj_wasm_i64_const(-34359738368, __th_1))
    )(head(r2))
    r3 = (
        cons(a2, tail(r2))
        if al_truthy(is_imm)
        else (
            lambda rl:
                cons(
                    (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    (lambda __th_3: xa_obj_wasm_op(113, __th_3))(xa_obj_wasm_op(87, __th_2))
                            )(xa_obj_wasm_i64_const(34359738368, __th_1))
                    )(head(rl)),
                    tail(rl)
                )
        )(xa_be_wasm_op(lim_op, 126, None, fx, tail(r2), a2))
    )
    a_if = xa_obj_wasm_if(127, head(r3))
    rmx = xa_be_wasm_lhoist_push_ivmax(iv_op, lim_op, step, le_p, fx, tail(r3), a_if)
    amx = xa_obj_wasm_local_set(tb, head(rmx))
    rc = xa_be_wasm_ghoist_emit_chks(hlst, iv_op, tb, fx, tail(rmx), amx, True)
    a_end = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_obj_wasm_end(__th_4))(xa_obj_wasm_i32_const(0, __th_3))
                    )(xa_obj_wasm_else(__th_2))
            )(xa_obj_wasm_op(69, __th_1))
    )(head(rc))
    return cons(a_end, tail(rc))

# Emit blocks `cur..end-bi` inside an already-opened innermost `(loop 64)`, preserving `lstack` and `inlif`.
# local
def xa_be_wasm_scfg_emit_range(blks, cur, hdr_bi, end_bi, nlbl, inlif, iskip, lstack, fx, mc, acc):
    if (cur > end_bi):
        return [lstack, acc, mc]
    elif (not (iskip.get(cur) is None)):
        return xa_be_wasm_scfg_emit_range(blks, al_wrap((cur + 1)), hdr_bi, end_bi, nlbl, inlif, iskip, lstack, fx, mc, acc)
    else:
        close_b = (
            al_bool((cur > hdr_bi)) and
            (
                pairp(lstack) and
                (al_eq(head(head(lstack)), sym("blk")) and al_bool(al_num_eq(tail(head(lstack)), cur)))
            )
        )
        _chk = (
            raise_err("xa-be-wasm: misaligned structured block label in guarded loop")
            if ((cur > hdr_bi) and (not (nlbl.get(cur) is None)) and (not al_truthy(close_b)))
            else True
        )
        ls1 = (tail(lstack) if al_truthy(close_b) else lstack)
        a1 = (xa_obj_wasm_end(acc) if al_truthy(close_b) else acc)
        fx1 = map_put(map_put(fx, "lstack", ls1), "cur-bi", cur)
        il = inlif.get(cur)
        r = (
            xa_be_wasm_emit_blk(xa_air_v_blk_at(blks, cur), cur, fx1, mc, a1)
            if (il is None)
            else xa_be_wasm_scfg_emit_inlif(blks, cur, il, fx1, mc, a1)
        )
        return xa_be_wasm_scfg_emit_range(blks, al_wrap((cur + 1)), hdr_bi, end_bi, nlbl, inlif, iskip, ls1, fx, tail(r), head(r))

# Emit one innermost `(loop 64 ... end)` for `bi..le` with label stack `ls-base` and function context `fx`.
# Map `iv-nm` and all zero-offset affine copy aliases of `iv-nm` in `aff` to `tiv32` in `bm`.
# local
def xa_be_wasm_hoist_iv_aliases(ks, aff, iv_nm, tiv32, bm):
    if (ks is None):
        return bm
    else:
        k = head(ks)
        ap = aff.get(k)
        return xa_be_wasm_hoist_iv_aliases(tail(ks), aff, iv_nm, tiv32, (
            map_put(bm, k, tiv32)
            if ((not (ap is None)) and al_equal(head(ap), iv_nm) and al_num_eq(tail(ap), 0))
            else bm
        ))

# Hoist up to 2 unique loop-invariant base pointers from `hlst` into `tb32a`/`tb32b` before entering a fast loop.
# local
def xa_be_wasm_hoist_b32_bases(hlst, slots, bm, fx, mc, acc):
    if ((hlst is None) or (slots is None)):
        return [bm, acc, mc]
    else:
        bsym = nth(0, head(hlst))
        bnm = str(bsym)
        if (not (bm.get(bnm) is None)):
            return xa_be_wasm_hoist_b32_bases(tail(hlst), slots, bm, fx, mc, acc)
        else:
            r = xa_be_wasm_op([sym("var"), bsym], 126, None, fx, mc, acc)
            a1 = xa_obj_wasm_local_set(head(slots), xa_obj_wasm_op(167, head(r)))
            return xa_be_wasm_hoist_b32_bases(tail(hlst), tail(slots), map_put(bm, bnm, head(slots)), fx, tail(r), a1)

# local
def xa_be_wasm_scfg_emit_inner_loop(blks, bi, le, nlbl, stgts, inlif, iskip, ls_base, fx, mc, acc, iv_sym):
    ls2 = cons(cons(sym("loop"), bi), ls_base)
    a2 = xa_obj_wasm_loop(64, acc)
    iv_r = (
        (
            lambda r:
                cons(xa_obj_wasm_local_set(fx.get("tiv32"), xa_obj_wasm_op(167, head(r))), tail(r))
        )(xa_be_wasm_op([sym("var"), iv_sym], 126, None, fx, mc, a2))
        if ((not (iv_sym is None)) and (not (fx.get("tiv32") is None)))
        else cons(a2, mc)
    )
    opn = xa_be_wasm_scfg_open_blks(stgts.get(bi), ls2, head(iv_r))
    rr = xa_be_wasm_scfg_emit_range(blks, bi, bi, le, nlbl, inlif, iskip, head(opn), fx, tail(iv_r), tail(opn))
    ls_end = nth(0, rr)
    if (pairp(ls_end) and al_eq(head(head(ls_end)), sym("loop")) and al_num_eq(tail(head(ls_end)), bi)):
        return cons(xa_obj_wasm_end(nth(1, rr)), nth(2, rr))
    else:
        raise RuntimeError("xa-be-wasm: misaligned inner loop close in guarded split")

# Emit a Mode 2 non-trapping guarded fast/slow loop split for innermost loop `bi..le` and close any outer loops at `le`.
def xa_be_wasm_scfg_emit_guarded_loop(blks, bi, le, lend, nlbl, stgts, inlif, iskip, gh, ls1, fx, mc, acc):
    hlst = nth(0, gh)
    fskip = nth(1, gh)
    fvp = nth(2, gh)
    gr = xa_be_wasm_ghoist_emit_guard(hlst, fx, mc, acc)
    ls_if = cons(cons(sym("guard"), bi), ls1)
    a_if = xa_obj_wasm_if(64, head(gr))
    sk0 = (lambda s: ({} if (s is None) else s))(fx.get("mchk-skip"))
    sk_fast = xa_be_wasm_lh_merge_map(map_keys(fskip), fskip, sk0)
    vp0 = (
        lambda sp:
            (lambda v: ({} if (v is None) else v))((None if (sp is None) else sp.get("vp-skip")))
    )(fx.get("mchk-span"))
    vp_fast = xa_be_wasm_lh_merge_map(map_keys(fvp), fvp, vp0)
    can_b32 = (
        al_bool((fx.get("b32-map") is None)) and
        (al_bool((not (fx.get("tb32a") is None))) and pairp(hlst))
    )
    hb = (
        xa_be_wasm_hoist_b32_bases(hlst, [fx.get("tb32a"), fx.get("tb32b")], {}, fx, tail(gr), a_if)
        if al_truthy(can_b32)
        else [None, a_if, tail(gr)]
    )
    iv_sym = (nth(1, head(hlst)) if al_truthy(can_b32) else None)
    aff0 = (lambda sp: (None if (sp is None) else sp.get("aff")))(fx.get("mchk-span"))
    bm1 = (
        (
            lambda bm0:
                (
                    bm0
                    if (aff0 is None)
                    else xa_be_wasm_hoist_iv_aliases(map_keys(aff0), aff0, str(iv_sym), fx.get("tiv32"), bm0)
                )
        )(map_put(nth(0, hb), str(iv_sym), fx.get("tiv32")))
        if (al_truthy(can_b32) and (not (iv_sym is None)) and (not (fx.get("tiv32") is None)))
        else nth(0, hb)
    )
    fx_fast0 = map_put(map_put(fx, "mchk-skip", sk_fast), "vp-skip", vp_fast)
    fx_fast = (map_put(fx_fast0, "b32-map", bm1) if (not (bm1 is None)) else fx_fast0)
    simd_m = (
        xa_be_wasm_f64x2_match_dist(blks, bi, le, iv_sym, bm1, fx_fast)
        if (al_truthy(can_b32) and
            (not al_truthy(xa_be_wasm_o(mc, "no-simd"))) and
            (not al_truthy(xa_be_wasm_o(mc, "compact"))))
        else None
    )
    pre_r = (
        cons(nth(1, hb), nth(2, hb))
        if (simd_m is None)
        else xa_be_wasm_emit_f64x2_dist_preloop(simd_m, fx_fast, nth(2, hb), nth(1, hb))
    )
    rf = xa_be_wasm_scfg_emit_inner_loop(blks, bi, le, nlbl, stgts, inlif, iskip, ls_if, fx_fast, tail(pre_r), head(pre_r), iv_sym)
    rs = xa_be_wasm_scfg_emit_inner_loop(blks, bi, le, nlbl, stgts, inlif, iskip, ls_if, fx, tail(rf), xa_obj_wasm_else(head(rf)), None)
    a_end = xa_obj_wasm_end(head(rs))
    cl = xa_be_wasm_scfg_close_loops(le, lend, ls1, a_end)
    return [head(cl), tail(cl), tail(rs)]

# Compile one AIR-L fixture function with `mc` and type index `ti`, returning `(list ti locals body)`.
# local
def xa_be_wasm_airl_fx_fn(fn, ti, mc):
    fx = xa_be_wasm_mk_fx(fn, None, None, None, mc)
    r = xa_be_wasm_emit_body(fn, fx, mc)
    pv = xa_be_wasm_param_vts(xa_air_fn_params(fn), None)
    rv = xa_be_wasm_res_vts(xa_air_fn_rets(fn))
    pp = xa_obj_wasm_pp_body(reverse(head(r)), xa_list_len(pv), reverse(fx.get("ltypes")), rv, 0)
    rm = map_put(map_put({}, 0, 0), 1, 1)
    return [ti, nth(2, pp), xa_obj_wasm_pp_fix(nth(0, pp), rm, nth(3, pp), None)]

# Compile all AIR-L fixture functions `fs` starting at type `ti` / func `fi`, collecting types, bodies, exports, names.
# local
def xa_be_wasm_airl_fx_loop(fs, ti, fi, mc, tys, fns, exps, nms):
    if (fs is None):
        return [reverse(tys), reverse(fns), reverse(exps), reverse(nms)]
    else:
        fn = head(fs)
        nm = str(xa_air_fn_name(fn))
        pv = xa_be_wasm_param_vts(xa_air_fn_params(fn), None)
        rv = xa_be_wasm_res_vts(xa_air_fn_rets(fn))
        return xa_be_wasm_airl_fx_loop(tail(fs), al_wrap((ti + 1)), al_wrap((fi + 1)), mc, cons([pv, rv], tys), cons(xa_be_wasm_airl_fx_fn(fn, ti, mc), fns), cons([nm, 0, fi], exps), cons(nm, nms))

# CLI entry (`--call xa-be-wasm-airl-fixture-cli -- IN.air OUT.wasm`) lowering an AIR-L module to a runnable `.wasm`.
# !caps: (!io !fs)
def xa_be_wasm_airl_fixture_cli():
    av = xa_obj_cli_after_dd(sys_argv())
    pr = xa_air_parse_str(read_file(nth(0, av)))
    m = (raise_err(tail(pr)) if al_truthy(xa_air_err_p(pr)) else tail(pr))
    chk = xa_air_verify_mod_opts(m, True)
    fs = (
        xa_air_mod_funcs(m)
        if al_truthy(head(chk))
        else raise_err(xa_air_drv_join_errs(nth(1, chk), ""))
    )
    infos = map_put(map_put({}, "rt_wasm_oob_trap", [0]), "rt_div_zero", [1])
    mc = map_put(map_put(map_put({}, "nogc", {}), "fns", infos), "wo", {})
    r = xa_be_wasm_airl_fx_loop(fs, 1, 2, mc, [[None, None]], None, [["memory", 2, 0]], ["host:div0", "host:trap"])
    bytes = xa_obj_wasm_emit(
        [
            cons(sym("types"), nth(0, r)),
            cons(sym("imports"), [["host", "trap", 0], ["host", "div0", 0]]),
            cons(sym("funcs"), nth(1, r)),
            cons(sym("memory"), [2, 2]),
            cons(sym("globals"), xa_be_wasm_globals(126976, 0, 0, {})),
            cons(sym("exports"), nth(2, r)),
            cons(sym("names"), nth(3, r))
        ]
    )
    xa_obj_write_file(nth(1, av), bytes)
    return 0

# Return the shadow-stack slot index of SSA destination `name` when slot-resident, or nil.
def xa_be_wasm_slot_of(name, fx):
    srm = fx.get("slot-res")
    if (srm is None):
        return None
    else:
        return srm.get(name)

# Pre-push `local.get $tsb` ahead of a single-value producer targeting slot-resident slot `sk` (omitted for `__wasm_w<k>`).
def xa_be_wasm_slot_pre(sk, fx, acc):
    if ((sk is None) or (not (xa_be_wasm_wslot_id(sk, fx) is None))):
        return acc
    else:
        return xa_obj_wasm_local_get(fx.get("tsb"), acc)

# Store the top-of-stack value (valtype `from`) directly into slot `sk` (`__wasm_w<k>` or pre-pushed `$tsb`) or its local.
def xa_be_wasm_set_pre(name, sk, from_, fx, acc):
    if (not (sk is None)):
        wf = xa_be_wasm_wslot_id(sk, fx)
        a1 = xa_be_wasm_conv(from_, 126, acc)
        if (not (wf is None)):
            return xa_obj_wasm_call(wf, a1)
        else:
            return xa_obj_wasm_mem(55, 3, al_wrap((8 * sk)), a1)
    else:
        return xa_obj_wasm_local_set(
            xa_be_wasm_loc(name, fx),
            xa_be_wasm_conv(from_, xa_be_wasm_lvt(name, fx), acc)
        )

# Store i64 value already held in Wasm local `src-loc` into destination `name` (direct slot store when slot-resident).
def xa_be_wasm_set_from_local(name, src_loc, fx, acc):
    sk = xa_be_wasm_slot_of(name, fx)
    wf = xa_be_wasm_wslot_id(sk, fx)
    if (not (wf is None)):
        return xa_obj_wasm_call(wf, xa_obj_wasm_local_get(src_loc, acc))
    elif (not (sk is None)):
        return xa_obj_wasm_mem(
            55,
            3,
            al_wrap((8 * sk)),
            xa_obj_wasm_local_get(src_loc, xa_obj_wasm_local_get(fx.get("tsb"), acc))
        )
    else:
        return xa_obj_wasm_local_set(
            xa_be_wasm_loc(name, fx),
            xa_be_wasm_conv(126, xa_be_wasm_lvt(name, fx), xa_obj_wasm_local_get(src_loc, acc))
        )

# Build set map `param-name -> t` of edge destination parameters.
# local
def xa_be_wasm_edge_pset(ps, m):
    if (ps is None):
        return m
    else:
        return xa_be_wasm_edge_pset(tail(ps), map_put(m, head(ps), True))

# Tail-recursively check whether operand worklist `ops` (unfolding treed defs) references any variable name in `pset`.
# local
def xa_be_wasm_edge_uses_any_p(ops, pset, fx):
    if (ops is None):
        return None
    else:
        op = head(ops)
        if al_eq(xa_air_v_op_tag(op), sym("var")):
            nm = xa_air_v_op_arg1(op)
            if (not (pset.get(nm) is None)):
                return True
            else:
                tr = xa_be_wasm_tree_of(nm, fx)
                return xa_be_wasm_edge_uses_any_p((tail(ops) if (tr is None) else xa_append_fast(xa_air_inst_args(tr), tail(ops))), pset, fx)
        else:
            return xa_be_wasm_edge_uses_any_p(tail(ops), pset, fx)

# Emit a conflict-free multi-parameter edge sequentially, pre-pushing `$tsb` for every slot-resident target.
# local
def xa_be_wasm_edge_seq(eargs, params, fx, mc, acc):
    if ((eargs is None) or (params is None)):
        return cons(acc, mc)
    else:
        nm = head(params)
        sk = xa_be_wasm_slot_of(nm, fx)
        vt = (xa_be_wasm_lvt(nm, fx) if (sk is None) else 126)
        r = xa_be_wasm_op(head(eargs), vt, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
        return xa_be_wasm_edge_seq(tail(eargs), tail(params), fx, tail(r), xa_be_wasm_set_pre(nm, sk, vt, fx, head(r)))

# Emit edge copy for `(eargs, params)`: drops trivial self-moves, peels conflict-free sequential stores, stack-copies cycles.
def xa_be_wasm_edge_copy_opt(eargs, params, fx, mc, acc):
    if ((params is None) and (eargs is None)):
        return cons(acc, mc)
    elif (not al_num_eq(xa_list_len(eargs), xa_list_len(params))):
        r = xa_be_wasm_edge_push(eargs, params, fx, mc, acc)
        return cons(xa_be_wasm_edge_pop(reverse(params), fx, head(r)), tail(r))
    else:
        return xa_be_wasm_edge_copy_topo(eargs, params, fx, mc, acc)

# Peek next non-`dbg` item in forward post-coloring stream `xs`, returning `(cons rest-from-item dbg-rev)` or nil.
# local
def xa_be_wasm_pcp_next(xs, drev):
    if (xs is None):
        return None
    elif (pairp(head(xs)) and al_eq(head(head(xs)), sym("dbg"))):
        return xa_be_wasm_pcp_next(tail(xs), cons(head(xs), drev))
    else:
        return cons(xs, drev)

# Prepend reversed debug markers `drev` onto reversed output accumulator `acc`.
# local
def xa_be_wasm_pcp_emit_dbg(drev, acc):
    if (drev is None):
        return acc
    else:
        return xa_be_wasm_pcp_emit_dbg(tail(drev), cons(head(drev), acc))

# Match post-coloring `if 64; end` -> `drop` or `if 64; br L; end` -> `br_if (L - 1)` / `drop`, preserving `(dbg src)`.
# local
def xa_be_wasm_pcp_if(rest, acc):
    if (not (pairp(rest) and (not pairp(head(rest))) and al_num_eq(head(rest), 64))):
        return None
    else:
        nx1 = xa_be_wasm_pcp_next(tail(rest), None)
        if (nx1 is None):
            return None
        else:
            y = head(head(nx1))
            yr = tail(head(nx1))
            d1 = tail(nx1)
            if ((not pairp(y)) and al_num_eq(y, 11)):
                return cons(yr, xa_be_wasm_pcp_emit_dbg(reverse(d1), cons(26, acc)))
            elif ((not pairp(y)) and al_num_eq(y, 12)):
                ul = xa_obj_wasm_pp_uleb(yr, 0, 1)
                lvl = head(ul)
                nx2 = xa_be_wasm_pcp_next(tail(ul), d1)
                if ((not (nx2 is None)) and (not pairp(head(head(nx2)))) and al_num_eq(head(head(nx2)), 11)):
                    a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), acc)
                    return cons(
                        tail(head(nx2)),
                        (cons(26, a1) if al_num_eq(lvl, 0) else xa_obj_wasm_br_if(al_wrap((lvl - 1)), a1))
                    )
                else:
                    return None
            else:
                return None

# Instruction-aligned forward pass over post-coloring `(loc/call/dbg/byte)` stream eliding self-moves and dead `if`s.
# local
def xa_be_wasm_pcp_pass(xs, acc, changed):
    if (xs is None):
        return cons(acc, changed)
    else:
        x = head(xs)
        if pairp(x):
            if al_eq(head(x), sym("loc")):
                op = nth(1, x)
                v = nth(2, x)
                nx = xa_be_wasm_pcp_next(tail(xs), None)
                y = (None if (nx is None) else head(head(nx)))
                yr = (None if (nx is None) else tail(head(nx)))
                dr = (None if (nx is None) else tail(nx))
                if (al_num_eq(op, 32) and
                    pairp(y) and
                    al_eq(head(y), sym("loc")) and
                    al_num_eq(nth(1, y), 33) and
                    al_num_eq(nth(2, y), v)):
                    return xa_be_wasm_pcp_pass(yr, xa_be_wasm_pcp_emit_dbg(reverse(dr), acc), True)
                elif (al_num_eq(op, 32) and
                    pairp(y) and
                    al_eq(head(y), sym("loc")) and
                    al_num_eq(nth(1, y), 34) and
                    al_num_eq(nth(2, y), v)):
                    return xa_be_wasm_pcp_pass(yr, xa_be_wasm_pcp_emit_dbg(reverse(dr), cons(x, acc)), True)
                elif (al_num_eq(op, 32) and (not pairp(y)) and numberp(y) and al_num_eq(y, 26)):
                    return xa_be_wasm_pcp_pass(yr, xa_be_wasm_pcp_emit_dbg(reverse(dr), acc), True)
                elif (al_num_eq(op, 33) and
                    pairp(y) and
                    al_eq(head(y), sym("loc")) and
                    al_num_eq(nth(1, y), 32) and
                    al_num_eq(nth(2, y), v)):
                    return xa_be_wasm_pcp_pass(yr, cons([sym("loc"), 34, v], xa_be_wasm_pcp_emit_dbg(reverse(dr), acc)), True)
                elif (al_num_eq(op, 34) and (not pairp(y)) and numberp(y) and al_num_eq(y, 26)):
                    return xa_be_wasm_pcp_pass(yr, xa_be_wasm_pcp_emit_dbg(reverse(dr), cons([sym("loc"), 33, v], acc)), True)
                else:
                    return xa_be_wasm_pcp_pass(tail(xs), cons(x, acc), changed)
            else:
                return xa_be_wasm_pcp_pass(tail(xs), cons(x, acc), changed)
        elif al_num_eq(x, 4):
            m = xa_be_wasm_pcp_if(tail(xs), acc)
            if (not (m is None)):
                return xa_be_wasm_pcp_pass(head(m), tail(m), True)
            else:
                cp = xa_obj_wasm_pp_copy_imm(x, tail(xs), cons(x, acc))
                return xa_be_wasm_pcp_pass(head(cp), tail(cp), changed)
        else:
            cp = xa_obj_wasm_pp_copy_imm(x, tail(xs), cons(x, acc))
            return xa_be_wasm_pcp_pass(head(cp), tail(cp), changed)

# Fixpoint driver for post-coloring local and `if` peepholes (bounded by `fuel` passes).
# local
def xa_be_wasm_pcp_fix(crev, fuel):
    if (fuel <= 0):
        return crev
    else:
        r = xa_be_wasm_pcp_pass(reverse(crev), None, None)
        if (not al_truthy(tail(r))):
            return head(r)
        else:
            return xa_be_wasm_pcp_fix(head(r), al_wrap((fuel - 1)))

# Run post-coloring local and `if` peepholes to fixpoint on reversed `pp-body-rw` stream `crev`, preserving `(dbg src)`.
def xa_be_wasm_post_color_peep(crev):
    return xa_be_wasm_pcp_fix(crev, 16)

# Decode signed LEB128 integer from forward byte stream `xs`, returning `(val . rest)`.
def xa_be_wasm_peep_sleb(xs, v, sh):
    if ((xs is None) or pairp(head(xs))):
        return cons(0, xs)
    else:
        b = head(xs)
        v1 = (v + ((b & 127) * sh))
        sh1 = (sh * 128)
        if al_num_eq((b & 128), 0):
            return cons(((v1 - sh1) if (not al_num_eq((b & 64), 0)) else v1), tail(xs))
        else:
            return xa_be_wasm_peep_sleb(tail(xs), v1, sh1)

# Match `i64.const C` (1 <= C <= 0xffffffff) + `i64.and` + `i64.const 0` + `i64.ne` + `(br_if|if)` -> 32-bit masked test.
def xa_be_wasm_peep_i64and_ne0(rest, acc):
    sr = xa_be_wasm_peep_sleb(rest, 0, 1)
    c = head(sr)
    if ((c < 1) or (c > 4294967295)):
        return None
    else:
        sk1 = xa_obj_wasm_pp_skip_dbg(tail(sr), acc)
        r1 = head(sk1)
        if (not (pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 131))):
            return None
        else:
            sk2 = xa_obj_wasm_pp_skip_dbg(tail(r1), tail(sk1))
            r2 = head(sk2)
            if (not (pairp(r2) and
                (not pairp(head(r2))) and
                al_num_eq(head(r2), 66) and
                pairp(tail(r2)) and
                (not pairp(head(tail(r2)))) and
                al_num_eq(head(tail(r2)), 0))):
                return None
            else:
                sk3 = xa_obj_wasm_pp_skip_dbg(tail(tail(r2)), tail(sk2))
                r3 = head(sk3)
                if (not (pairp(r3) and (not pairp(head(r3))) and al_num_eq(head(r3), 82))):
                    return None
                else:
                    sk4 = xa_obj_wasm_pp_skip_dbg(tail(r3), tail(sk3))
                    r4 = head(sk4)
                    if (pairp(r4) and (not pairp(head(r4))) and (al_num_eq(head(r4), 13) or al_num_eq(head(r4), 4))):
                        return cons(r4, cons(113, xa_obj_wasm_i32_const(c, cons(167, tail(sk4)))))
                    else:
                        return None

# Match `i64.extend_i32_{s,u}` followed by `i64.eqz`, `i64.const 0; i64.eq`, or `i64.const 0; i64.ne; (br_if|if)`.
def xa_be_wasm_peep_ext_z(rest, acc):
    sk1 = xa_obj_wasm_pp_skip_dbg(rest, acc)
    r1 = head(sk1)
    if (not (pairp(r1) and (not pairp(head(r1))))):
        return None
    elif al_num_eq(head(r1), 167):
        return cons(tail(r1), cons(None, tail(sk1)))
    elif al_num_eq(head(r1), 80):
        return cons(tail(r1), cons(sym("eqz"), cons(69, tail(sk1))))
    elif (al_num_eq(head(r1), 66) and
        pairp(tail(r1)) and
        (not pairp(head(tail(r1)))) and
        al_num_eq(head(tail(r1)), 0)):
        sk2 = xa_obj_wasm_pp_skip_dbg(tail(tail(r1)), tail(sk1))
        r2 = head(sk2)
        if (not (pairp(r2) and (not pairp(head(r2))))):
            return None
        elif al_num_eq(head(r2), 81):
            return cons(tail(r2), cons(sym("eqz"), cons(69, tail(sk2))))
        elif al_num_eq(head(r2), 82):
            sk3 = xa_obj_wasm_pp_skip_dbg(tail(r2), tail(sk2))
            r3 = head(sk3)
            if (pairp(r3) and (not pairp(head(r3))) and (al_num_eq(head(r3), 13) or al_num_eq(head(r3), 4))):
                return cons(r3, cons(None, tail(sk3)))
            else:
                return None
        else:
            return None
    else:
        return None

# Match `if 64; br L; end` -> splice `br_if 0` back onto input when `L == 1` (enabling `brif0-br` fusion),
# else `br_if (L - 1)` when `L >= 2` or `drop` when `L == 0`, preserving `(dbg src)` markers.
def xa_be_wasm_peep_if_br(rest, prev_op, acc):
    if (not (pairp(rest) and (not pairp(head(rest))) and al_num_eq(head(rest), 64))):
        return None
    else:
        sk1 = xa_obj_wasm_pp_skip_dbg(tail(rest), acc)
        r1 = head(sk1)
        if (not (pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 12))):
            return None
        else:
            ul = xa_obj_wasm_pp_uleb(tail(r1), 0, 1)
            lvl = head(ul)
            sk2 = xa_obj_wasm_pp_skip_dbg(tail(ul), tail(sk1))
            r2 = head(sk2)
            if (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 11)):
                if al_num_eq(lvl, 0):
                    return [tail(r2), None, cons(26, tail(sk2))]
                elif al_num_eq(lvl, 1):
                    return [cons(13, cons(0, tail(r2))), prev_op, tail(sk2)]
                else:
                    return [tail(r2), None, xa_obj_wasm_br_if(al_wrap((lvl - 1)), tail(sk2))]
            else:
                return None

# Pop one known byte from reversed `acc` across any trailing `(dbg src)` markers, re-pushing `repl` (list of bytes) + dbgs.
# local
def xa_be_wasm_peep_pop1_repl(acc, n, repl, dbgs):
    if (acc is None):
        return None
    elif (pairp(head(acc)) and al_eq(head(head(acc)), sym("dbg"))):
        return xa_be_wasm_peep_pop1_repl(tail(acc), n, repl, cons(head(acc), dbgs))
    elif (n > 1):
        return xa_be_wasm_peep_pop1_repl(tail(acc), al_wrap((n - 1)), repl, dbgs)
    else:
        return xa_be_wasm_pcp_emit_dbg(dbgs, xa_be_wasm_pcp_emit_dbg(repl, tail(acc)))

# Invert preceding `i32.eqz`, comparison, or `i64.const 0; i64.ne` on `br_if 0; br L; end` inside `block 64`.
def xa_be_wasm_peep_brif0_br(rest, cstk, prev_op, acc):
    if (not (pairp(cstk) and
        al_num_eq(head(cstk), 0) and
        pairp(rest) and
        (not pairp(head(rest))) and
        al_num_eq(head(rest), 0))):
        return None
    else:
        sk1 = xa_obj_wasm_pp_skip_dbg(tail(rest), None)
        r1 = head(sk1)
        if (not (pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 12))):
            return None
        else:
            ul = xa_obj_wasm_pp_uleb(tail(r1), 0, 1)
            lvl = head(ul)
            sk2 = xa_obj_wasm_pp_skip_dbg(tail(ul), tail(sk1))
            r2 = head(sk2)
            if (not (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 11))):
                return None
            elif al_num_eq(lvl, 0):
                return cons(r2, xa_be_wasm_pcp_emit_dbg(reverse(tail(sk2)), cons(26, acc)))
            elif al_eq(prev_op, sym("eqz")):
                a1 = xa_be_wasm_peep_pop1_repl(acc, 1, None, None)
                return cons(r2, xa_obj_wasm_br_if(lvl, xa_be_wasm_pcp_emit_dbg(reverse(tail(sk2)), a1)))
            elif (pairp(prev_op) and al_eq(head(prev_op), sym("inv"))):
                inv = xa_obj_wasm_pp_inv_cmp(tail(prev_op))
                a1 = xa_be_wasm_peep_pop1_repl(acc, 1, [inv], None)
                return cons(r2, xa_obj_wasm_br_if(lvl, xa_be_wasm_pcp_emit_dbg(reverse(tail(sk2)), a1)))
            elif al_eq(prev_op, sym("i64ne0")):
                a1 = xa_be_wasm_peep_pop1_repl(acc, 3, [80], None)
                return cons(r2, xa_obj_wasm_br_if(lvl, xa_be_wasm_pcp_emit_dbg(reverse(tail(sk2)), a1)))
            else:
                return None

# Mark frame at depth `d` on open-frame stack `stk` (`(kind . id)`) as targeted in `used`.
# local
def xa_be_wasm_dblk_mark(stk, d, used):
    if (stk is None):
        return used
    elif (d <= 0):
        return map_put(used, tail(head(stk)), True)
    else:
        return xa_be_wasm_dblk_mark(tail(stk), al_wrap((d - 1)), used)

# Mark all `rem` target depths of a `br_table` in `xs` onto `used`.
# local
def xa_be_wasm_dblk_mark_brt(xs, rem, stk, used):
    if (rem <= 0):
        return cons(xs, used)
    else:
        r = xa_obj_wasm_pp_uleb(xs, 0, 1)
        return xa_be_wasm_dblk_mark_brt(tail(r), al_wrap((rem - 1)), stk, xa_be_wasm_dblk_mark(stk, head(r), used))

# Scan forward body `xs` recording every `block 64` id targeted by any branch; returns `(has-try . used-map)`.
# local
def xa_be_wasm_dblk_scan(xs, stk, nid, used):
    if (xs is None):
        return cons(None, used)
    elif pairp(head(xs)):
        return xa_be_wasm_dblk_scan(tail(xs), stk, nid, used)
    else:
        op = head(xs)
        if (al_num_eq(op, 6) or al_num_eq(op, 24)):
            return cons(True, used)
        elif al_num_eq(op, 2):
            bt = head(tail(xs))
            kind = (0 if al_num_eq(bt, 64) else 1)
            return xa_be_wasm_dblk_scan(tail(tail(xs)), cons(cons(kind, nid), stk), al_wrap((nid + 1)), used)
        elif (al_num_eq(op, 3) or al_num_eq(op, 4)):
            return xa_be_wasm_dblk_scan(tail(tail(xs)), cons(cons(1, nid), stk), al_wrap((nid + 1)), used)
        elif al_num_eq(op, 11):
            return xa_be_wasm_dblk_scan(tail(xs), (tail(stk) if pairp(stk) else None), nid, used)
        elif (al_num_eq(op, 12) or al_num_eq(op, 13)):
            r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
            return xa_be_wasm_dblk_scan(tail(r), stk, nid, xa_be_wasm_dblk_mark(stk, head(r), used))
        elif al_num_eq(op, 14):
            r0 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
            r1 = xa_be_wasm_dblk_mark_brt(tail(r0), al_wrap((head(r0) + 1)), stk, used)
            return xa_be_wasm_dblk_scan(head(r1), stk, nid, tail(r1))
        else:
            cp = xa_obj_wasm_pp_copy_imm(op, tail(xs), None)
            return xa_be_wasm_dblk_scan(head(cp), stk, nid, used)

# Count how many kept frames sit strictly above depth `d` on kept-flag stack `kstk`.
# local
def xa_be_wasm_dblk_depth(kstk, d, n):
    if (d <= 0):
        return n
    elif (kstk is None):
        return al_wrap((n + d))
    else:
        return xa_be_wasm_dblk_depth(tail(kstk), al_wrap((d - 1)), (al_wrap((n + 1)) if al_truthy(head(kstk)) else n))

# Remap `rem` target depths of a `br_table` through `kstk`.
# local
def xa_be_wasm_dblk_rw_brt(xs, rem, kstk, acc):
    if (rem <= 0):
        return cons(xs, acc)
    else:
        r = xa_obj_wasm_pp_uleb(xs, 0, 1)
        return xa_be_wasm_dblk_rw_brt(tail(r), al_wrap((rem - 1)), kstk, xa_obj_wasm_uleb(xa_be_wasm_dblk_depth(kstk, head(r), 0), acc))

# Strip unreferenced `block 64 ... end` wrappers from `xs` and remap branch depths crossing them.
# local
def xa_be_wasm_dblk_rw(xs, kstk, nid, used, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(head(xs)):
        return xa_be_wasm_dblk_rw(tail(xs), kstk, nid, used, cons(head(xs), acc))
    else:
        op = head(xs)
        if al_num_eq(op, 2):
            bt = head(tail(xs))
            keep = (al_bool((not al_num_eq(bt, 64))) or al_bool((not (used.get(nid) is None))))
            return xa_be_wasm_dblk_rw(tail(tail(xs)), cons(keep, kstk), al_wrap((nid + 1)), used, (cons(bt, cons(2, acc)) if al_truthy(keep) else acc))
        elif (al_num_eq(op, 3) or al_num_eq(op, 4)):
            bt = head(tail(xs))
            return xa_be_wasm_dblk_rw(tail(tail(xs)), cons(True, kstk), al_wrap((nid + 1)), used, cons(bt, cons(op, acc)))
        elif al_num_eq(op, 11):
            keep = (head(kstk) if pairp(kstk) else True)
            return xa_be_wasm_dblk_rw(tail(xs), (tail(kstk) if pairp(kstk) else None), nid, used, (cons(11, acc) if al_truthy(keep) else acc))
        elif (al_num_eq(op, 12) or al_num_eq(op, 13)):
            r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
            nd = xa_be_wasm_dblk_depth(kstk, head(r), 0)
            return xa_be_wasm_dblk_rw(tail(r), kstk, nid, used, xa_obj_wasm_uleb(nd, cons(op, acc)))
        elif al_num_eq(op, 14):
            r0 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
            r1 = xa_be_wasm_dblk_rw_brt(tail(r0), al_wrap((head(r0) + 1)), kstk, xa_obj_wasm_uleb(head(r0), cons(14, acc)))
            return xa_be_wasm_dblk_rw(head(r1), kstk, nid, used, tail(r1))
        else:
            cp = xa_obj_wasm_pp_copy_imm(op, tail(xs), cons(op, acc))
            return xa_be_wasm_dblk_rw(head(cp), kstk, nid, used, tail(cp))

# Remove unreferenced `block 64 ... end` wrappers when no `try`/`delegate` is present, remapping branch depths cleanly.
def xa_be_wasm_peep_dead_blocks(xs):
    sc = xa_be_wasm_dblk_scan(xs, None, 0, {})
    if al_truthy(head(sc)):
        return xs
    else:
        return xa_be_wasm_dblk_rw(xs, None, 0, tail(sc), None)

# Return Wasm local index of `op` if it is a plain, non-treed, non-kconst, non-slot-resident i64 SSA var, else nil.
# local
def xa_be_wasm_plain_i64_loc(op, fx):
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return None
    else:
        nm = xa_air_v_op_arg1(op)
        if ((xa_be_wasm_tree_of(nm, fx) is None) and
            (xa_be_wasm_kconst_of(nm, fx) is None) and
            (xa_be_wasm_slot_of(nm, fx) is None) and
            al_num_eq(xa_be_wasm_lvt(nm, fx), 126)):
            return xa_be_wasm_loc(nm, fx)
        else:
            return None

# Bind i64 operand `op` to its existing plain Wasm local or spill into scratch local `tmp`, returning `(list loc acc mc)`.
# local
def xa_be_wasm_bind_i64(op, tmp, fx, mc, acc):
    lp = xa_be_wasm_plain_i64_loc(op, fx)
    if (not (lp is None)):
        return [lp, acc, mc]
    else:
        r = xa_be_wasm_op(op, 126, None, fx, mc, acc)
        return [tmp, xa_obj_wasm_local_set(tmp, head(r)), tail(r)]

# Emit `add.ovf`/`sub.ovf` with constant RHS `k` (exact 1-compare overflow test, 0 temp spill for plain local LHS).
# local
def xa_be_wasm_ovf_const_rhs(a_op, k, add_p, rn, fn0, fx, mc, acc):
    if al_num_eq(k, 0):
        sk = xa_be_wasm_slot_of(rn, fx)
        r = xa_be_wasm_op(a_op, 126, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
        a1 = xa_be_wasm_set_pre(rn, sk, 126, fx, head(r))
        a2 = (a1 if (fn0 is None) else xa_be_wasm_set(fn0, 127, fx, xa_obj_wasm_i32_const(0, a1)))
        return cons(a2, tail(r))
    else:
        ba = xa_be_wasm_bind_i64(a_op, fx.get("ta"), fx, mc, acc)
        la = nth(0, ba)
        a0 = nth(1, ba)
        mc1 = nth(2, ba)
        sk = xa_be_wasm_slot_of(rn, fx)
        lr = (xa_be_wasm_loc(rn, fx) if (sk is None) else fx.get("tc"))
        cmp = ((83 if (k > 0) else 85) if al_truthy(add_p) else (85 if (k > 0) else 83))
        a1 = xa_be_wasm_asm(
            a0,
            lget(la),
            i64(k),
            op((124 if al_truthy(add_p) else 125)),
            ltee(lr),
            lget(la),
            op(cmp)
        )
        a2 = (xa_obj_wasm_drop(a1) if (fn0 is None) else xa_be_wasm_set(fn0, 127, fx, a1))
        a3 = (a2 if (sk is None) else xa_be_wasm_set_from_local(rn, lr, fx, a2))
        return cons(a3, mc1)

# Emit `mul.ovf` with any signed i64 constant `k` (`k != 0, 1` and not handled by pow2), or `a * a` squaring.
# local
def xa_be_wasm_mul_ovf_range(a_op, k, sq_p, rn, fn0, fx, mc, acc):
    ba = xa_be_wasm_bind_i64(a_op, fx.get("ta"), fx, mc, acc)
    la = nth(0, ba)
    a0 = nth(1, ba)
    mc1 = nth(2, ba)
    sk = xa_be_wasm_slot_of(rn, fx)
    a1 = (
        xa_be_wasm_set_pre(rn, sk, 126, fx, cons(126, xa_obj_wasm_local_get(la, xa_obj_wasm_local_get(la, xa_be_wasm_slot_pre(sk, fx, a0)))))
        if al_truthy(sq_p)
        else xa_be_wasm_set_pre(rn, sk, 126, fx, cons(126, xa_obj_wasm_i64_const(k, xa_obj_wasm_local_get(la, xa_be_wasm_slot_pre(sk, fx, a0)))))
    )
    lo = (-3037000499 if al_truthy(sq_p) else ((0 - al_div(9223372036854775808, k)) if (k > 0) else (0 - al_div(9223372036854775807, (0 - k)))))
    hi = (3037000499 if al_truthy(sq_p) else (al_div(9223372036854775807, k) if (k > 0) else al_div(9223372036854775808, (0 - k))))
    span = (hi - lo)
    a2 = (
        a1
        if (fn0 is None)
        else xa_be_wasm_set(fn0, 127, fx, xa_be_wasm_asm(a1, lget(la), i64(lo), op(125), i64(span), op(86)))
    )
    return cons(a2, mc1)

# Emit `l.mul.ovf` with fast paths for constant multipliers (0, 1, -1, pow2, general constant range) and `a * a`.
def xa_be_wasm_mul_ovf_fast(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    a = nth(0, args)
    b = nth(1, args)
    dsts = xa_air_inst_dsts(ins)
    rn = xa_air_v_dst_name(nth(0, dsts))
    fn0 = (xa_air_v_dst_name(nth(1, dsts)) if (xa_list_len(dsts) >= 2) else None)
    b_imm = al_eq(xa_air_v_op_tag(b), sym("imm-i"))
    a_imm = (al_bool((not al_truthy(b_imm))) and al_eq(xa_air_v_op_tag(a), sym("imm-i")))
    vop = (a if al_truthy(b_imm) else (b if al_truthy(a_imm) else None))
    k = (xa_obj_wasm_norm_i64(xa_air_v_op_arg1(b)) if al_truthy(b_imm) else (xa_obj_wasm_norm_i64(xa_air_v_op_arg1(a)) if al_truthy(a_imm) else None))
    if ((not (k is None)) and al_num_eq(k, 0)):
        sk = xa_be_wasm_slot_of(rn, fx)
        a1 = xa_be_wasm_set_pre(rn, sk, 126, fx, xa_obj_wasm_i64_const(0, xa_be_wasm_slot_pre(sk, fx, acc)))
        a2 = (a1 if (fn0 is None) else xa_be_wasm_set(fn0, 127, fx, xa_obj_wasm_i32_const(0, a1)))
        return cons(a2, mc)
    elif ((not (k is None)) and al_num_eq(k, 1)):
        sk = xa_be_wasm_slot_of(rn, fx)
        r = xa_be_wasm_op(vop, 126, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
        a1 = xa_be_wasm_set_pre(rn, sk, 126, fx, head(r))
        a2 = (a1 if (fn0 is None) else xa_be_wasm_set(fn0, 127, fx, xa_obj_wasm_i32_const(0, a1)))
        return cons(a2, tail(r))
    elif ((not (k is None)) and al_num_eq(k, -1)):
        ba = xa_be_wasm_bind_i64(vop, fx.get("ta"), fx, mc, acc)
        la = nth(0, ba)
        sk = xa_be_wasm_slot_of(rn, fx)
        a1 = xa_be_wasm_set_pre(rn, sk, 126, fx, cons(
            125,
            xa_obj_wasm_local_get(la, xa_obj_wasm_i64_const(0, xa_be_wasm_slot_pre(sk, fx, nth(1, ba))))
        ))
        a2 = (
            a1
            if (fn0 is None)
            else xa_be_wasm_set(fn0, 127, fx, xa_be_wasm_asm(a1, lget(la), i64(-9223372036854775808), op(81)))
        )
        return cons(a2, nth(2, ba))
    elif ((not (k is None)) and
        (k > 0) and
        al_truthy((lambda p: (al_bool((p > 0)) and al_bool((p < 63))))(xa_air_opt_u64_pow2_exp(k)))):
        p = xa_air_opt_u64_pow2_exp(k)
        ba = xa_be_wasm_bind_i64(vop, fx.get("ta"), fx, mc, acc)
        la = nth(0, ba)
        sk = xa_be_wasm_slot_of(rn, fx)
        lr = (xa_be_wasm_loc(rn, fx) if (sk is None) else fx.get("tc"))
        a1 = xa_be_wasm_asm(nth(1, ba), lget(la), i64(p), op(134), ltee(lr), i64(p), op(135), lget(la), op(82))
        a2 = (xa_obj_wasm_drop(a1) if (fn0 is None) else xa_be_wasm_set(fn0, 127, fx, a1))
        a3 = (a2 if (sk is None) else xa_be_wasm_set_from_local(rn, lr, fx, a2))
        return cons(a3, nth(2, ba))
    elif (not (k is None)):
        return xa_be_wasm_mul_ovf_range(vop, k, None, rn, fn0, fx, mc, acc)
    elif (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(a, b)):
        return xa_be_wasm_mul_ovf_range(a, 0, True, rn, fn0, fx, mc, acc)
    else:
        return xa_be_wasm_ovf_fast(ins, "mul", fx, mc, acc)

# Emit overflow-checked and carry ops with constant-RHS fast paths and direct plain-local reads (avoiding `ta`/`tb`/`tc`).
def xa_be_wasm_ovf_fast(ins, kind, fx, mc, acc):
    args = xa_air_inst_args(ins)
    a = nth(0, args)
    b = nth(1, args)
    dsts = xa_air_inst_dsts(ins)
    rn = xa_air_v_dst_name(nth(0, dsts))
    fn0 = (xa_air_v_dst_name(nth(1, dsts)) if (xa_list_len(dsts) >= 2) else None)
    if (al_equal(kind, "add") and al_eq(xa_air_v_op_tag(b), sym("imm-i"))):
        return xa_be_wasm_ovf_const_rhs(a, xa_obj_wasm_norm_i64(xa_air_v_op_arg1(b)), True, rn, fn0, fx, mc, acc)
    elif (al_equal(kind, "add") and al_eq(xa_air_v_op_tag(a), sym("imm-i"))):
        return xa_be_wasm_ovf_const_rhs(b, xa_obj_wasm_norm_i64(xa_air_v_op_arg1(a)), True, rn, fn0, fx, mc, acc)
    elif (al_equal(kind, "sub") and al_eq(xa_air_v_op_tag(b), sym("imm-i"))):
        return xa_be_wasm_ovf_const_rhs(a, xa_obj_wasm_norm_i64(xa_air_v_op_arg1(b)), None, rn, fn0, fx, mc, acc)
    elif (al_equal(kind, "sub") and
        al_eq(xa_air_v_op_tag(a), sym("imm-i")) and
        al_num_eq(xa_air_v_op_arg1(a), 0)):
        bb = xa_be_wasm_bind_i64(b, fx.get("tb"), fx, mc, acc)
        lb = nth(0, bb)
        sk = xa_be_wasm_slot_of(rn, fx)
        a1 = xa_be_wasm_set_pre(rn, sk, 126, fx, cons(
            125,
            xa_obj_wasm_local_get(lb, xa_obj_wasm_i64_const(0, xa_be_wasm_slot_pre(sk, fx, nth(1, bb))))
        ))
        a2 = (
            a1
            if (fn0 is None)
            else xa_be_wasm_set(fn0, 127, fx, xa_be_wasm_asm(a1, lget(lb), i64(-9223372036854775808), op(81)))
        )
        return cons(a2, nth(2, bb))
    else:
        ba = xa_be_wasm_bind_i64(a, fx.get("ta"), fx, mc, acc)
        la = nth(0, ba)
        bb = xa_be_wasm_bind_i64(b, fx.get("tb"), fx, nth(2, ba), nth(1, ba))
        lb = nth(0, bb)
        a1 = nth(1, bb)
        mc2 = nth(2, bb)
        sk = xa_be_wasm_slot_of(rn, fx)
        lr = (xa_be_wasm_loc(rn, fx) if (sk is None) else fx.get("tc"))
        a2 = xa_be_wasm_str_case(
            kind,
            "add"(
                xa_be_wasm_asm(
                    a1,
                    lget(la),
                    lget(lb),
                    op(124),
                    ltee(lr),
                    lget(la),
                    op(133),
                    lget(lr),
                    lget(lb),
                    op(133),
                    op(131),
                    i64(0),
                    op(83)
                )
            ),
            "sub"(
                xa_be_wasm_asm(
                    a1,
                    lget(la),
                    lget(lb),
                    op(125),
                    lset(lr),
                    lget(la),
                    lget(lb),
                    op(133),
                    lget(la),
                    lget(lr),
                    op(133),
                    op(131),
                    i64(0),
                    op(83)
                )
            ),
            "addc"(xa_be_wasm_asm(a1, lget(la), lget(lb), op(124), ltee(lr), lget(la), op(84))),
            "subc"(xa_be_wasm_asm(a1, lget(la), lget(lb), op(125), lset(lr), lget(la), lget(lb), op(84))),
            else_(
                xa_be_wasm_asm(
                    a1,
                    lget(la),
                    lget(lb),
                    op(126),
                    lset(lr),
                    lget(la),
                    op(80),
                    if_(127),
                    i32(0),
                    else_(),
                    lget(la),
                    i64(-1),
                    op(81),
                    if_(127),
                    lget(lb),
                    i64(-9223372036854775808),
                    op(81),
                    else_(),
                    lget(lr),
                    lget(la),
                    op(127),
                    lget(lb),
                    op(82),
                    end(),
                    end()
                )
            )
        )
        a3 = (xa_obj_wasm_drop(a2) if (fn0 is None) else xa_be_wasm_set(fn0, 127, fx, a2))
        a4 = (a3 if (sk is None) else xa_be_wasm_set_from_local(rn, lr, fx, a3))
        return cons(a4, mc2)

# True when `st` is a positive power-of-two SIMD induction step in `{1, 8, 16, 32, 64, 128, 256}`.
# local
def xa_be_wasm_vlh_step_p(st):
    return (
        al_bool(al_num_eq(st, 1)) or
        (
            al_bool(al_num_eq(st, 8)) or
            (
                al_bool(al_num_eq(st, 16)) or
                (
                    al_bool(al_num_eq(st, 32)) or
                    (al_bool(al_num_eq(st, 64)) or (al_bool(al_num_eq(st, 128)) or al_bool(al_num_eq(st, 256))))
                )
            )
        )
    )

# True when AIR type `ty` is a 64-bit integer/word type (`i64`, `val`, or `ptr`).
def xa_be_wasm_vlh_i64_ty_p(ty):
    s = xa_be_wasm_tyname(ty)
    return (al_equal(s, "i64") or (al_equal(s, "val") or al_equal(s, "ptr")))

# Collect `(l.sar x (i sh))` (`sh in {1, 2, 3}`) and `(l.shl sar-v (i k))` (`k in {1, 2, 3}`) into `sarm` (`dn -> (root sh sc delta)`).
# local
def xa_be_wasm_vlh_sar_inst(ins, aff, sarm):
    op = str(xa_air_inst_op(ins))
    ds = xa_air_inst_dsts(ins)
    args = xa_air_inst_args(ins)
    if (not (pairp(ds) and
        (tail(ds) is None) and
        al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(head(ds)))) and
        pairp(args) and
        pairp(tail(args)))):
        return sarm
    else:
        a0 = nth(0, args)
        a1 = nth(1, args)
        dn = str(xa_air_v_dst_name(head(ds)))
        if (al_equal(op, "l.sar") and
            al_eq(xa_air_v_op_tag(a0), sym("var")) and
            al_eq(xa_air_v_op_tag(a1), sym("imm-i"))):
            sh = xa_air_v_op_arg1(a1)
            if (al_num_eq(sh, 1) or al_num_eq(sh, 2) or al_num_eq(sh, 3)):
                vn = str(xa_air_v_op_arg1(a0))
                p = aff.get(vn)
                pow = (2 if al_num_eq(sh, 1) else (4 if al_num_eq(sh, 2) else 8))
                if (p is None):
                    return map_put(sarm, dn, [vn, sh, 1, 0])
                elif al_num_eq((al_div(tail(p), pow) * pow), tail(p)):
                    return map_put(sarm, dn, [head(p), sh, 1, al_div(tail(p), pow)])
                else:
                    return sarm
            else:
                return sarm
        elif (al_equal(op, "l.shl") and
            al_eq(xa_air_v_op_tag(a0), sym("var")) and
            al_eq(xa_air_v_op_tag(a1), sym("imm-i"))):
            k = xa_air_v_op_arg1(a1)
            if (al_num_eq(k, 1) or al_num_eq(k, 2) or al_num_eq(k, 3)):
                vn = str(xa_air_v_op_arg1(a0))
                sp = sarm.get(vn)
                sc = (2 if al_num_eq(k, 1) else (4 if al_num_eq(k, 2) else 8))
                if ((not (sp is None)) and al_num_eq(nth(2, sp), 1)):
                    return map_put(sarm, dn, [nth(0, sp), nth(1, sp), sc, (nth(3, sp) * sc)])
                else:
                    return sarm
            else:
                return sarm
        else:
            return sarm

# Collect shift/scale index descriptors across instructions `ii..n-1` of one block.
# local
def xa_be_wasm_vlh_sar_insts(insts, ii, n, aff, sarm):
    if (ii >= n):
        return sarm
    else:
        return xa_be_wasm_vlh_sar_insts(insts, al_wrap((ii + 1)), n, aff, xa_be_wasm_vlh_sar_inst(xa_air_v_inst_at(insts, ii), aff, sarm))

# Collect shift/scale index descriptors across all blocks `bi..nb-1`.
# local
def xa_be_wasm_vlh_sar_blks(blks, bi, nb, aff, sarm):
    if (bi >= nb):
        return sarm
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        return xa_be_wasm_vlh_sar_blks(blks, al_wrap((bi + 1)), nb, aff, xa_be_wasm_vlh_sar_insts(insts, 0, xa_air_v_ninsts(insts), aff, sarm))

# Match SIMD byte-offset var `onm` against `((iv >> sh) * sc) + k`, returning `(list sh sc k)` or nil.
# local
def xa_be_wasm_vlh_match_off(onm, iv_nm, aff, sarm):
    ap = aff.get(onm)
    u = (onm if (ap is None) else head(ap))
    du = (0 if (ap is None) else tail(ap))
    if al_equal(u, iv_nm):
        return [0, 1, du]
    else:
        sp = sarm.get(u)
        if ((not (sp is None)) and al_equal(nth(0, sp), iv_nm)):
            return [nth(1, sp), nth(2, sp), (nth(3, sp) + du)]
        else:
            return None

# Scan body instructions `ii..n-1` collecting hoistable `v.load`/`v.store` spans `(base, sh, sc) -> (bsym sh sc lo hi keys)`.
# local
def xa_be_wasm_vlh_collect(insts, ii, n, bi, iv_nm, defs, hpm, inv_map, aff, sarm, cands):
    if (ii >= n):
        return cands
    else:
        ins = xa_air_v_inst_at(insts, ii)
        op = str(xa_air_inst_op(ins))
        if (not (al_equal(op, "v.load") or al_equal(op, "v.store"))):
            return xa_be_wasm_vlh_collect(insts, al_wrap((ii + 1)), n, bi, iv_nm, defs, hpm, inv_map, aff, sarm, cands)
        else:
            args = xa_air_inst_args(ins)
            bop = nth(1, args)
            oop = nth(2, args)
            if (not (al_eq(xa_air_v_op_tag(bop), sym("var")) and al_eq(xa_air_v_op_tag(oop), sym("var")))):
                return xa_be_wasm_vlh_collect(insts, al_wrap((ii + 1)), n, bi, iv_nm, defs, hpm, inv_map, aff, sarm, cands)
            else:
                bsym = xa_air_v_op_arg1(bop)
                bnm = str(bsym)
                inv_ok = (
                    al_bool((not (inv_map.get(bnm) is None)))
                    if (not (hpm.get(bnm) is None))
                    else al_bool((defs.get(bnm) is None))
                )
                mt = (
                    xa_be_wasm_vlh_match_off(str(xa_air_v_op_arg1(oop)), iv_nm, aff, sarm)
                    if al_truthy(inv_ok)
                    else None
                )
                if (mt is None):
                    return xa_be_wasm_vlh_collect(insts, al_wrap((ii + 1)), n, bi, iv_nm, defs, hpm, inv_map, aff, sarm, cands)
                else:
                    sh = nth(0, mt)
                    sc = nth(1, mt)
                    k = nth(2, mt)
                    e = (k + 16)
                    ck = (bnm + (bytes_byte(0) + (str(sh) + (":" + str(sc)))))
                    prev = cands.get(ck)
                    key = al_wrap((al_wrap((bi * 4294967296)) + ii))
                    ent = (
                        [bsym, sh, sc, k, e, [key]]
                        if (prev is None)
                        else [
                            bsym,
                            sh,
                            sc,
                            (k if (k < nth(3, prev)) else nth(3, prev)),
                            (e if (e > nth(4, prev)) else nth(4, prev)),
                            cons(key, nth(5, prev))
                        ]
                    )
                    return xa_be_wasm_vlh_collect(insts, al_wrap((ii + 1)), n, bi, iv_nm, defs, hpm, inv_map, aff, sarm, map_put(cands, ck, ent))

# Verify a 2-block loop `(lh, body)` has no safepoints/growth and collect all defs in `lh..body`.
# local
def xa_be_wasm_vlh_scan_pure(insts, ii, n, ng, defs):
    if (ii >= n):
        return cons(True, defs)
    else:
        ins = xa_air_v_inst_at(insts, ii)
        if (al_truthy(xa_be_wasm_safepoint_p(ins, ng)) or al_truthy(xa_be_wasm_may_grow_p(ins, ng))):
            return cons(None, defs)
        else:
            return xa_be_wasm_vlh_scan_pure(insts, al_wrap((ii + 1)), n, ng, xa_be_wasm_lh_add_params(xa_air_inst_dsts(ins), defs))

# Validate single back-edge from `body` to `lh`, returning `(cons step inv-map)` or nil.
# local
def xa_be_wasm_vlh_chk_back(args, iv_pi, iv_nm, hps, aff, hpm):
    if (iv_pi >= xa_list_len(args)):
        return None
    else:
        a = nth(iv_pi, args)
        if (not al_eq(xa_air_v_op_tag(a), sym("var"))):
            return None
        else:
            ap = aff.get(str(xa_air_v_op_arg1(a)))
            if ((not (ap is None)) and
                al_equal(head(ap), iv_nm) and
                al_truthy(xa_be_wasm_vlh_step_p(tail(ap)))):
                return cons(tail(ap), xa_be_wasm_vlh_keep_inv(hps, args, hpm))
            else:
                return None

# Keep only header params in `inv` passed unchanged on the back-edge.
# local
def xa_be_wasm_vlh_keep_inv(hps, args, inv):
    if ((hps is None) or (args is None)):
        return inv
    else:
        pn = str(xa_air_v_dst_name(head(hps)))
        a = head(args)
        same = (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(str(xa_air_v_op_arg1(a)), pn))
        return xa_be_wasm_vlh_keep_inv(tail(hps), tail(args), (inv if al_truthy(same) else map_put(inv, pn, None)))

# Find instruction defining `nm` in `insts` (0..n-1), or nil.
# local
def xa_be_wasm_vlh_find_def(insts, ii, n, nm):
    if (ii >= n):
        return None
    else:
        ins = xa_air_v_inst_at(insts, ii)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and al_equal(str(xa_air_v_dst_name(head(ds))), nm)):
            return ins
        else:
            return xa_be_wasm_vlh_find_def(insts, al_wrap((ii + 1)), n, nm)

# Find index of header parameter named `nm` in `ps`, or -1.
# local
def xa_be_wasm_vlh_param_idx(ps, nm, i):
    if (ps is None):
        return -1
    elif al_equal(str(xa_air_v_dst_name(head(ps))), nm):
        return i
    else:
        return xa_be_wasm_vlh_param_idx(tail(ps), nm, al_wrap((i + 1)))

# Build header parameter name map `pn -> t`.
# local
def xa_be_wasm_vlh_hpm(ps, m):
    if (ps is None):
        return m
    else:
        return xa_be_wasm_vlh_hpm(tail(ps), map_put(m, str(xa_air_v_dst_name(head(ps))), True))

# Normalize `inm` through `aff` with scale 1, returning `(root . delta)`.
# local
def xa_be_wasm_vlh_norm1(inm, aff):
    ap = aff.get(inm)
    if (ap is None):
        return cons(inm, 0)
    else:
        return ap

# Commit valid SIMD candidate spans `cks` into `(cons skip-map check-specs)`.
# local
def xa_be_wasm_vlh_commit(cks, cands, iv_sym, lim_op, step, incl_p, skip, specs):
    if (cks is None):
        return cons(skip, specs)
    else:
        e = cands.get(head(cks))
        lo = nth(3, e)
        hi = nth(4, e)
        if ((hi > lo) and ((hi - lo) <= 4096) and (lo >= -2147483648) and (hi <= 2147483647)):
            return xa_be_wasm_vlh_commit(tail(cks), cands, iv_sym, lim_op, step, incl_p, xa_be_wasm_vlh_add_keys(nth(5, e), skip), cons([nth(0, e), iv_sym, lim_op, nth(1, e), nth(2, e), step, lo, hi, incl_p], specs))
        else:
            return xa_be_wasm_vlh_commit(tail(cks), cands, iv_sym, lim_op, step, incl_p, skip, specs)

# Add instruction keys `ks` into skip map `m`.
# local
def xa_be_wasm_vlh_add_keys(ks, m):
    if (ks is None):
        return m
    else:
        return xa_be_wasm_vlh_add_keys(tail(ks), map_put(m, head(ks), True))

# Analyze one clean 2-block SIMD loop `(lh, lh+1)` for 2-version hoisted bounds checks, returning `(cons skip specs)` or nil.
# local
def xa_be_wasm_vlh_one_loop(blks, lh, le, stgts, bidx, ng, valtbl, aff, sarm):
    if ((not al_num_eq(le, al_wrap((lh + 1)))) or (not (stgts.get(lh) is None))):
        return None
    else:
        hb = xa_air_v_blk_at(blks, lh)
        bb = xa_air_v_blk_at(blks, le)
        htm = xa_air_blk_term(hb)
        btm = xa_air_blk_term(bb)
        if (not ((not (htm is None)) and
            al_equal(str(xa_air_term_op(htm)), "br") and
            (not (btm is None)) and
            al_equal(str(xa_air_term_op(btm)), "jump") and
            (xa_air_blk_params(bb) is None) and
            al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(btm)))), str(xa_air_blk_name(hb))))):
            return None
        else:
            targs = xa_air_term_args(htm)
            ti0 = bidx.get(str(xa_air_v_op_arg1(nth(1, targs))))
            ti1 = bidx.get(str(xa_air_v_op_arg1(nth(2, targs))))
            body_true = (
                al_equal(ti0, le) and
                (al_bool((not (ti1 is None))) and (al_bool((ti1 < lh)) or al_bool((ti1 > le))))
            )
            exit_true = (
                al_equal(ti1, le) and
                (al_bool((not (ti0 is None))) and (al_bool((ti0 < lh)) or al_bool((ti0 > le))))
            )
            if (not (al_truthy(body_true) or al_truthy(exit_true))):
                return None
            else:
                hinsts = xa_air_blk_insts(hb)
                binsts = xa_air_blk_insts(bb)
                ca = nth(0, targs)
                cins = (
                    xa_be_wasm_vlh_find_def(hinsts, 0, xa_air_v_ninsts(hinsts), str(xa_air_v_op_arg1(ca)))
                    if al_eq(xa_air_v_op_tag(ca), sym("var"))
                    else None
                )
                cop = ("" if (cins is None) else str(xa_air_inst_op(cins)))
                incl_p = al_or(
                    (al_equal(cop, "l.le") if al_truthy(body_true) else None),
                    lambda: (al_equal(cop, "l.gt") if al_truthy(exit_true) else None)
                )
                excl_p = al_or(
                    (al_equal(cop, "l.lt") if al_truthy(body_true) else None),
                    lambda: (al_equal(cop, "l.ge") if al_truthy(exit_true) else None)
                )
                if (not (al_truthy(incl_p) or al_truthy(excl_p))):
                    return None
                else:
                    cargs = xa_air_inst_args(cins)
                    lhs = nth(0, cargs)
                    lim_op = nth(1, cargs)
                    iv_ap = (
                        xa_be_wasm_vlh_norm1(str(xa_air_v_op_arg1(lhs)), aff)
                        if al_eq(xa_air_v_op_tag(lhs), sym("var"))
                        else None
                    )
                    hps = xa_air_blk_params(hb)
                    iv_nm = (head(iv_ap) if ((not (iv_ap is None)) and al_num_eq(tail(iv_ap), 0)) else None)
                    iv_pi = (-1 if (iv_nm is None) else xa_be_wasm_vlh_param_idx(hps, iv_nm, 0))
                    iv_ok = (xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(nth(iv_pi, hps))) if (iv_pi >= 0) else None)
                    p1 = (
                        cons(None, None)
                        if (not al_truthy(iv_ok))
                        else xa_be_wasm_vlh_scan_pure(hinsts, 0, xa_air_v_ninsts(hinsts), ng, {})
                    )
                    p2 = (
                        cons(None, None)
                        if (not al_truthy(head(p1)))
                        else xa_be_wasm_vlh_scan_pure(binsts, 0, xa_air_v_ninsts(binsts), ng, tail(p1))
                    )
                    if ((not al_truthy(iv_ok)) or (not al_truthy(head(p2))) or (xa_air_v_ninsts(binsts) > 64)):
                        return None
                    else:
                        defs = tail(p2)
                        hpm = xa_be_wasm_vlh_hpm(hps, {})
                        ber = xa_be_wasm_vlh_chk_back(xa_air_v_op_arg2(head(xa_air_term_args(btm))), iv_pi, iv_nm, hps, aff, hpm)
                        if (ber is None):
                            return None
                        else:
                            step = head(ber)
                            inv = tail(ber)
                            lim_ok = (
                                True
                                if (al_eq(xa_air_v_op_tag(lim_op), sym("imm-i")) and
                                    (xa_air_v_op_arg1(lim_op) > -34359738368) and
                                    (xa_air_v_op_arg1(lim_op) <= 34359738368))
                                else (
                                    (
                                        (
                                            lambda lnm:
                                                (
                                                    al_bool((not (inv.get(lnm) is None)))
                                                    if (not (hpm.get(lnm) is None))
                                                    else al_bool((defs.get(lnm) is None))
                                                )
                                        )(str(xa_air_v_op_arg1(lim_op)))
                                        if al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_op_type(lim_op, valtbl)))
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(lim_op), sym("var"))
                                    else None
                                )
                            )
                            if (not al_truthy(lim_ok)):
                                return None
                            else:
                                cands = xa_be_wasm_vlh_collect(binsts, 0, xa_air_v_ninsts(binsts), le, iv_nm, defs, hpm, inv, aff, sarm, {})
                                cm = (
                                    None
                                    if al_num_eq(al_len(cands), 0)
                                    else xa_be_wasm_vlh_commit(map_keys(cands), cands, xa_air_v_dst_name(nth(iv_pi, hps)), lim_op, step, incl_p, {}, None)
                                )
                                if ((cm is None) or (tail(cm) is None)):
                                    return None
                                else:
                                    return cm

# Plan 2-version SIMD loop bounds-check hoisting across all loops `hs` in `scfg`; returns map `lh -> (skip . specs)`.
# local
def xa_be_wasm_vlh_all(hs, blks, lend, stgts, bidx, ng, valtbl, aff, sarm, acc):
    if (hs is None):
        return acc
    else:
        lh = head(hs)
        r = xa_be_wasm_vlh_one_loop(blks, lh, lend.get(lh), stgts, bidx, ng, valtbl, aff, sarm)
        return xa_be_wasm_vlh_all(tail(hs), blks, lend, stgts, bidx, ng, valtbl, aff, sarm, (acc if (r is None) else map_put(acc, lh, r)))

# Map block name strings to block indices `0..nb-1` for SIMD loop hoisting.
# local
def xa_be_wasm_vlh_bidx(blks, bi, nb, m):
    if (bi >= nb):
        return m
    else:
        return xa_be_wasm_vlh_bidx(blks, al_wrap((bi + 1)), nb, map_put(m, str(xa_air_blk_name(xa_air_v_blk_at(blks, bi))), bi))

# Build map `lh -> (skip-map . check-specs)` of hoistable 2-block SIMD loops for structured CFG `scfg`.
def xa_be_wasm_vlh_plan(blks, nb, scfg, ng, valtbl, aff):
    if (scfg is None):
        return {}
    else:
        lend = nth(1, scfg)
        if al_num_eq(al_len(lend), 0):
            return {}
        else:
            sarm = xa_be_wasm_vlh_sar_blks(blks, 0, nb, aff, {})
            return xa_be_wasm_vlh_all(map_keys(lend), blks, lend, nth(3, scfg), xa_be_wasm_vlh_bidx(blks, 0, nb, {}), ng, valtbl, aff, sarm, {})

# Apply `(x >> sh) * sc` on i64 top-of-stack for SIMD hoisted bounds check.
# local
def xa_be_wasm_vlh_scale(sh, sc, acc):
    a0 = (xa_obj_wasm_op(135, xa_obj_wasm_i64_const(sh, acc)) if (sh > 0) else acc)
    if al_num_eq(sc, 1):
        return a0
    elif al_num_eq(sc, 2):
        return xa_obj_wasm_op(134, xa_obj_wasm_i64_const(1, a0))
    elif al_num_eq(sc, 4):
        return xa_obj_wasm_op(134, xa_obj_wasm_i64_const(2, a0))
    else:
        return xa_obj_wasm_op(134, xa_obj_wasm_i64_const(3, a0))

# Push exact last loop-counter value `iv_max` (handles both inclusive `<= lim` and exclusive `< lim`).
# local
def xa_be_wasm_vlh_push_ivmax(iv_op, lim_op, step, incl_p, fx, mc, acc):
    r0 = xa_be_wasm_op(lim_op, 126, None, fx, mc, acc)
    a0 = (head(r0) if al_truthy(incl_p) else xa_obj_wasm_op(125, xa_obj_wasm_i64_const(1, head(r0))))
    if al_num_eq(step, 1):
        return cons(a0, tail(r0))
    else:
        ta = fx.get("ta")
        a1 = xa_obj_wasm_local_tee(ta, a0)
        r1 = xa_be_wasm_op(iv_op, 126, None, fx, tail(r0), xa_obj_wasm_local_get(ta, a1))
        a2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: xa_obj_wasm_op(125, __th_4))(xa_obj_wasm_op(131, __th_3))
                        )(xa_obj_wasm_i64_const((step - 1), __th_2))
                )(xa_obj_wasm_op(125, __th_1))
        )(head(r1))
        return cons(a2, tail(r1))

# Push i32 boolean (`1` = safe, `0` = fallback) checking `[base + off - 4096] <=u (memlim - span)`.
# local
def xa_be_wasm_vlh_chk_le(span, fx, acc):
    lim = xa_be_wasm_g_lim(span)
    if (lim is None):
        __th_1 = acc
        __th_2 = xa_obj_wasm_global_get(xa_be_wasm_g_memlim(), __th_1)
        __th_3 = xa_obj_wasm_i64_const(span, __th_2)
        __th_4 = xa_obj_wasm_op(125, __th_3)
        return xa_obj_wasm_op(88, __th_4)
    else:
        return xa_obj_wasm_op(88, xa_obj_wasm_global_get(lim, acc))

# Push non-trapping i32 boolean (`1` if all SIMD accesses in `specs` stay in `[4096, memlim)`, else `0`).
def xa_be_wasm_vlh_emit_guard(specs, fx, mc, acc):
    s0 = head(specs)
    iv_op = [sym("var"), nth(1, s0)]
    lim_op = nth(2, s0)
    step = nth(5, s0)
    incl_p = nth(8, s0)
    r0 = xa_be_wasm_op(iv_op, 126, None, fx, mc, acc)
    r1 = xa_be_wasm_op(lim_op, 126, None, fx, tail(r0), head(r0))
    a1 = xa_obj_wasm_if(127, xa_obj_wasm_op((85 if al_truthy(incl_p) else 89), head(r1)))
    a2 = xa_obj_wasm_else(xa_obj_wasm_i32_const(1, a1))
    r2 = xa_be_wasm_op(iv_op, 126, None, fx, tail(r1), a2)
    a3 = xa_obj_wasm_op(89, xa_obj_wasm_i64_const(-34359738368, head(r2)))
    r3 = xa_be_wasm_op(lim_op, 126, None, fx, tail(r2), a3)
    a4 = xa_obj_wasm_op(113, xa_obj_wasm_op(87, xa_obj_wasm_i64_const(34359738368, head(r3))))
    r4 = xa_be_wasm_vlh_push_ivmax(iv_op, lim_op, step, incl_p, fx, tail(r3), a4)
    a5 = xa_obj_wasm_local_set(fx.get("tb"), head(r4))
    r4b = xa_be_wasm_op(iv_op, 126, None, fx, tail(r4), xa_obj_wasm_local_get(fx.get("tb"), a5))
    a5b = xa_obj_wasm_op(
        113,
        xa_obj_wasm_op(89, xa_obj_wasm_i64_const(al_wrap((step * 8)), xa_obj_wasm_op(125, head(r4b))))
    )
    r5 = xa_be_wasm_vlh_guard_specs(specs, iv_op, fx, tail(r4b), a5b)
    return cons(xa_obj_wasm_end(head(r5)), tail(r5))

# AND per-spec endpoint checks `[iv_0, iv_max]` onto the i32 guard value on top of stack (`$tb` holds `iv_max`).
# local
def xa_be_wasm_vlh_guard_specs(specs, iv_op, fx, mc, acc):
    if (specs is None):
        return cons(acc, mc)
    else:
        s = head(specs)
        base_op = [sym("var"), nth(0, s)]
        sh = nth(3, s)
        sc = nth(4, s)
        lo = nth(6, s)
        span = (nth(7, s) - lo)
        r0 = xa_be_wasm_op(base_op, 126, None, fx, mc, acc)
        r1 = xa_be_wasm_op(iv_op, 126, None, fx, tail(r0), head(r0))
        a1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (lambda __th_5: xa_obj_wasm_op(113, __th_5))(xa_be_wasm_vlh_chk_le(span, fx, __th_4))
                                )(xa_obj_wasm_op(124, __th_3))
                        )(xa_obj_wasm_i64_const((lo - 4096), __th_2))
                )(xa_obj_wasm_op(124, __th_1))
        )(xa_be_wasm_vlh_scale(sh, sc, head(r1)))
        r2 = xa_be_wasm_op(base_op, 126, None, fx, tail(r1), a1)
        a2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (lambda __th_5: xa_obj_wasm_op(113, __th_5))(xa_be_wasm_vlh_chk_le(span, fx, __th_4))
                                )(xa_obj_wasm_op(124, __th_3))
                        )(xa_obj_wasm_i64_const((lo - 4096), __th_2))
                )(xa_obj_wasm_op(124, __th_1))
        )(xa_be_wasm_vlh_scale(sh, sc, xa_obj_wasm_local_get(fx.get("tb"), head(r2))))
        return xa_be_wasm_vlh_guard_specs(tail(specs), iv_op, fx, tail(r2), a2)

# Emit unchecked i32 address `wrap(base + off)` for a loop-hoisted proven-in-bounds SIMD access; returns `(list acc mc mo)`.
# Compute an already-proven-safe unchecked i32 address `(base + off)` for `v.load`/`v.store`, reusing hoisted
# `b32-map` locals and `mchk-span["aff"]` constant displacements when available so SIMD loops emit `i32.add` + `off=k`.
def xa_be_wasm_vmem_addr_unck(base, off, max_mo, fx, mc, acc):
    bm = fx.get("b32-map")
    bl = (
        bm.get(str(xa_air_v_op_arg1(base)))
        if ((not (bm is None)) and al_eq(xa_air_v_op_tag(base), sym("var")))
        else None
    )
    sp = fx.get("mchk-span")
    aff = (None if (sp is None) else sp.get("aff"))
    ap = (
        aff.get(str(xa_air_v_op_arg1(off)))
        if ((not (aff is None)) and al_eq(xa_air_v_op_tag(off), sym("var")))
        else None
    )
    il = (
        bm.get(head(ap))
        if ((not (bm is None)) and (not (ap is None)) and (tail(ap) >= 0) and (tail(ap) <= max_mo))
        else None
    )
    if (not (il is None)):
        r0 = (
            cons(xa_obj_wasm_local_get(bl, acc), mc)
            if (not (bl is None))
            else (
                lambda rb:
                    cons(xa_obj_wasm_op(167, head(rb)), tail(rb))
            )(xa_be_wasm_op(base, 126, None, fx, mc, acc))
        )
        return [xa_obj_wasm_op(106, xa_obj_wasm_local_get(il, head(r0))), tail(r0), tail(ap)]
    elif al_eq(xa_air_v_op_tag(off), sym("imm-i")):
        k = xa_air_v_op_arg1(off)
        r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc)
        if ((k >= 0) and (k <= max_mo)):
            return [xa_obj_wasm_op(167, head(r0)), tail(r0), k]
        else:
            return [xa_obj_wasm_op(167, xa_obj_wasm_op(124, xa_obj_wasm_i64_const(k, head(r0)))), tail(r0), 0]
    else:
        r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc)
        r1 = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0))
        return [xa_obj_wasm_op(167, xa_obj_wasm_op(124, head(r1))), tail(r1), 0]

# Merge extra skip keys `ks` from `extra` into `base-skip` map.
def xa_be_wasm_vlh_merge_skip(ks, extra, base_skip):
    if (ks is None):
        return base_skip
    else:
        return xa_be_wasm_vlh_merge_skip(tail(ks), extra, map_put(base_skip, head(ks), True))

# Emit `v.load` or `v.store` (unchecked fast path when `mchk-skip` covers `(bi, ii)`, else `xa-be-wasm-vmem-addr`).
def xa_be_wasm_emit_vmem(ins, bi, ii, store_p, fx, mc, acc):
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    _vi = xa_be_wasm_vinfo((xa_be_wasm_vop_ty(nth(3, args), fx) if al_truthy(store_p) else xa_air_v_dst_type(head(dsts))))
    skip = fx.get("mchk-skip")
    unck = (
        al_bool((not (skip is None))) and
        al_bool((not (skip.get(al_wrap((al_wrap((bi * 4294967296)) + ii))) is None)))
    )
    r0 = (xa_be_wasm_vmem_addr_unck(nth(1, args), nth(2, args), 4096, fx, mc, acc) if al_truthy(unck) else ((
        lambda ri:
            [head(ri), tail(ri), xa_be_wasm_moff(nth(2, args))]
    )(xa_be_wasm_addr_inline(nth(1, args), nth(2, args), 16, fx, mc, acc)) if al_truthy(xa_be_wasm_inline_mem_p(bi, fx, mc)) else xa_be_wasm_vmem_addr(nth(1, args), nth(2, args), fx, mc, acc)))
    if al_truthy(store_p):
        r1 = xa_be_wasm_op(nth(3, args), 123, None, fx, nth(1, r0), head(r0))
        return cons(xa_be_wasm_store_ty_o("vec", nth(2, r0), head(r1)), tail(r1))
    else:
        return cons(
            xa_be_wasm_set(
                xa_air_v_dst_name(head(dsts)),
                123,
                fx,
                xa_be_wasm_load_ty_o("vec", nth(2, r0), head(r0))
            ),
            nth(1, r0)
        )

# Emit `h.const`, `l.fix.word`, `l.tag`, or `l.addr` with direct shadow-slot pre-push when `d0` is slot-resident.
def xa_be_wasm_emit_slot_op(ins, op, d0, fx, mc, acc):
    args = xa_air_inst_args(ins)
    sk = xa_be_wasm_slot_of(d0, fx)
    return xa_be_wasm_str_case(
        op,
        "h.const"(
            (
                cons(acc, mc)
                if (not (xa_be_wasm_kconst_of(d0, fx) is None))
                else (
                    lambda vt:
                        (
                            lambda r:
                                cons(xa_be_wasm_set_pre(d0, sk, vt, fx, head(r)), tail(r))
                        )(xa_be_wasm_op(head(args), vt, True, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc)))
                )(xa_be_wasm_lvt(d0, fx))
            )
        ),
        "l.fix.word"(
            (
                xa_be_wasm_move(ins, fx, mc, acc)
                if al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0"))
                else (
                    lambda r:
                        cons(xa_be_wasm_set_pre(d0, sk, 126, fx, cons(131, xa_obj_wasm_i64_const(-8, head(r)))), tail(r))
                )(xa_be_wasm_op(head(args), 126, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc)))
            )
        ),
        "l.tag"(
            (
                lambda r:
                    cons(
                        xa_be_wasm_set_pre(d0, sk, 126, fx, cons(124, xa_obj_wasm_i64_const(xa_air_v_op_arg1(nth(1, args)), head(r)))),
                        tail(r)
                    )
            )(xa_be_wasm_op(head(args), 126, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc)))
        ),
        else_(
            (
                lambda r:
                    cons(xa_be_wasm_set_pre(d0, sk, 126, fx, cons(131, xa_obj_wasm_i64_const(-8, head(r)))), tail(r))
            )(xa_be_wasm_op(head(args), 126, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc)))
        )
    )

# Fast exact f32 bit pattern for common float constants, avoiding `f64.const + f32.demote_f64` (returns u32 bits or nil).
def xa_be_wasm_f32_exact_bits(f64_bits):
    if al_num_eq(f64_bits, 0):
        return 0
    elif al_num_eq(f64_bits, -9223372036854775808):
        return 2147483648
    elif al_num_eq(f64_bits, 4607182418800017408):
        return 1065353216
    elif al_num_eq(f64_bits, -4616189618054758400):
        return 3212836864
    elif al_num_eq(f64_bits, 4602678819172646912):
        return 1056964608
    elif al_num_eq(f64_bits, 4611686018427387904):
        return 1073741824
    else:
        return None

