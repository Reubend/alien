# [Alien pure view (python) | 103 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Emit a 0xFD-prefixed SIMD128 memory instruction with (align, offset) memarg.
# local
def xa_r5w_vmem(sub, align, off, acc):
    return xa_obj_wasm_uleb(off, xa_obj_wasm_uleb(align, xa_obj_wasm_simd(sub, acc)))

# Emit v128.load align=0 offset=off.
# local
def xa_r5w_vld(off, acc):
    return xa_r5w_vmem(0, 0, off, acc)

# Emit v128.store align=0 offset=off.
# local
def xa_r5w_vst(off, acc):
    return xa_r5w_vmem(11, 0, off, acc)

# Emit v128.load32_zero align=0 offset=off (sub=92).
# local
def xa_r5w_vld32z(off, acc):
    return xa_r5w_vmem(92, 0, off, acc)

# Emit v128.load64_zero align=0 offset=off (sub=93).
# local
def xa_r5w_vld64z(off, acc):
    return xa_r5w_vmem(93, 0, off, acc)

# Emit v128.store16/32/64_lane (sub=89/90/91) align=0 offset=off lane=lane.
# local
def xa_r5w_vst_lane(sub, off, lane, acc):
    return cons(lane, xa_r5w_vmem(sub, 0, off, acc))

# Emit i8x16.shuffle (sub=13) with 16 lane bytes.
# local
def xa_r5w_shuf(lanes, acc):
    return xa_obj_wasm_simd_bytes(13, lanes, acc)

# Emit v128.const with 16 raw immediate bytes.
# local
def xa_r5w_vconst(bs, acc):
    return xa_obj_wasm_simd_bytes(12, bs, acc)

# Emit local.set dst (i32.wrap_i64 (local.get src)).
# local
def xa_r5w_wrap(src, dst, acc):
    return xa_be_wasm_asm(acc, lget(src), op(167), lset(dst))

# Emit local.set loc (i32.add (local.get loc) (i32.const imm)).
# local
def xa_r5w_add32(loc, imm, acc):
    return xa_be_wasm_asm(acc, lget(loc), i32(imm), op(106), lset(loc))

# Emit a list of n repeated valtype bytes onto acc.
# local
def xa_r5w_rep(n, vt, acc):
    if (n <= 0):
        return acc
    else:
        return xa_r5w_rep(al_wrap((n - 1)), vt, cons(vt, acc))

# Emit exact 2-byte (bpp==2), 3-byte (bpp==3), or 4-byte (bpp==4) store of i32 local `vloc` to [dp=local 6].
# Params/locals: 6=dp, 7=rp, 8=pp, 9=rb, 10=bpp, 11=done, vloc=pixel i32.
# local
def xa_r5w_png_st_px(vloc, acc):
    return xa_be_wasm_asm(
        acc,
        lget(10),
        i32(4),
        op(70),
        if_(64),
        lget(6),
        lget(vloc),
        op(54),
        xa_obj_wasm_uleb(0),
        xa_obj_wasm_uleb(0),
        else_(),
        lget(6),
        lget(vloc),
        op(59),
        xa_obj_wasm_uleb(0),
        xa_obj_wasm_uleb(0),
        lget(10),
        i32(3),
        op(70),
        if_(64),
        lget(6),
        lget(vloc),
        i32(16),
        op(118),
        op(58),
        xa_obj_wasm_uleb(0),
        xa_obj_wasm_uleb(2),
        end(),
        end(),
        lget(6),
        lget(10),
        op(106),
        lset(6),
        lget(7),
        lget(10),
        op(106),
        lset(7),
        lget(8),
        lget(10),
        op(106),
        lset(8),
        lget(11),
        lget(10),
        op(106),
        ltee(11),
        i32(4),
        op(106),
        lget(9),
        op(77),
        xa_obj_wasm_br_if(0)
    )

# Emit tight Wasm32 bpp=1 PNG unfilter loops for Sub/FirstPaeth (1/6), Avg (3), FirstRowAvg (5, no pp load), Paeth (4).
# Uses i32 locals: 5=flt, 6=dp, 7=rp, 8=pp, 9=rb, 11=done, 12=cnt, 22=a, 23=c, 24=b, 25=pa/min, 26=pb, 27=pc, 28=pr.
# local
def xa_r5w_png_bpp1(acc):
    return xa_be_wasm_asm(
        acc,
        lget(9),
        i32(0),
        op(74),
        if_(64),
        lget(5),
        i32(1),
        op(70),
        lget(5),
        i32(6),
        op(70),
        op(114),
        if_(64),
        i32(0),
        lset(22),
        lget(9),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(6),
        lget(22),
        lget(7),
        mem(45, 0, 0),
        op(106),
        i32(255),
        op(113),
        ltee(22),
        mem(58, 0, 0),
        xa_r5w_add32(6, 1),
        xa_r5w_add32(7, 1),
        lget(12),
        i32(1),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(5),
        i32(3),
        op(70),
        if_(64),
        i32(0),
        lset(22),
        lget(9),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(6),
        lget(22),
        lget(8),
        mem(45, 0, 0),
        op(106),
        i32(1),
        op(118),
        lget(7),
        mem(45, 0, 0),
        op(106),
        i32(255),
        op(113),
        ltee(22),
        mem(58, 0, 0),
        xa_r5w_add32(6, 1),
        xa_r5w_add32(7, 1),
        xa_r5w_add32(8, 1),
        lget(12),
        i32(1),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(5),
        i32(5),
        op(70),
        if_(64),
        i32(0),
        lset(22),
        lget(9),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(6),
        lget(22),
        i32(1),
        op(118),
        lget(7),
        mem(45, 0, 0),
        op(106),
        i32(255),
        op(113),
        ltee(22),
        mem(58, 0, 0),
        xa_r5w_add32(6, 1),
        xa_r5w_add32(7, 1),
        lget(12),
        i32(1),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(5),
        i32(4),
        op(70),
        if_(64),
        i32(0),
        lset(22),
        i32(0),
        lset(23),
        lget(9),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(8),
        mem(45, 0, 0),
        ltee(24),
        lget(23),
        op(107),
        ltee(25),
        lget(22),
        lget(23),
        op(107),
        ltee(26),
        op(106),
        lset(27),
        lget(25),
        i32(0),
        op(72),
        if_(64),
        i32(0),
        lget(25),
        op(107),
        lset(25),
        end(),
        lget(26),
        i32(0),
        op(72),
        if_(64),
        i32(0),
        lget(26),
        op(107),
        lset(26),
        end(),
        lget(27),
        i32(0),
        op(72),
        if_(64),
        i32(0),
        lget(27),
        op(107),
        lset(27),
        end(),
        lget(22),
        lset(28),
        lget(26),
        lget(25),
        op(72),
        if_(64),
        lget(26),
        lset(25),
        lget(24),
        lset(28),
        end(),
        lget(27),
        lget(25),
        op(72),
        if_(64),
        lget(23),
        lset(28),
        end(),
        lget(6),
        lget(28),
        lget(7),
        mem(45, 0, 0),
        op(106),
        i32(255),
        op(113),
        ltee(22),
        mem(58, 0, 0),
        lget(24),
        lset(23),
        xa_r5w_add32(6, 1),
        xa_r5w_add32(7, 1),
        xa_r5w_add32(8, 1),
        lget(12),
        i32(1),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        end(),
        end(),
        end(),
        end()
    )

# Emit SIMD128 `rt_r5_png_unfilter_hw(fbm, dp, rp, pp, rb) -> done`.
# Accelerates Up (16B/iter across all bpp), bpp=1 tight loops, and bpp in {2, 3, 4} SIMD loops.
# local
def xa_r5w_png_unfilter_rec():
    body = xa_be_wasm_asm(
        None,
        xa_r5w_wrap(0, 5),
        xa_r5w_wrap(1, 6),
        xa_r5w_wrap(2, 7),
        xa_r5w_wrap(3, 8),
        xa_r5w_wrap(4, 9),
        lget(5),
        i32(4),
        op(118),
        i32(15),
        op(113),
        lset(10),
        lget(5),
        i32(15),
        op(113),
        lset(5),
        i32(0),
        lset(11),
        lget(5),
        i32(2),
        op(70),
        if_(64),
        lget(9),
        i32(16),
        op(79),
        if_(64),
        lget(9),
        i32(-16),
        op(113),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(6),
        lget(7),
        xa_r5w_vld(0),
        lget(8),
        xa_r5w_vld(0),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(6, 16),
        xa_r5w_add32(7, 16),
        xa_r5w_add32(8, 16),
        lget(12),
        i32(16),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        else_(),
        lget(10),
        i32(1),
        op(70),
        if_(64),
        xa_r5w_png_bpp1(),
        else_(),
        lget(9),
        i32(4),
        op(79),
        lget(10),
        i32(2),
        op(70),
        lget(10),
        i32(3),
        op(70),
        op(114),
        lget(10),
        i32(4),
        op(70),
        op(114),
        op(113),
        if_(64),
        lget(5),
        i32(4),
        op(70),
        if_(64),
        i32(0),
        xa_obj_wasm_simd(17),
        ltee(13),
        lset(14),
        i32(255),
        xa_obj_wasm_simd(16),
        lset(21),
        xa_obj_wasm_loop(64),
        lget(7),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(137),
        lset(15),
        lget(8),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(137),
        lset(16),
        lget(16),
        lget(14),
        xa_obj_wasm_simd(145),
        ltee(17),
        lget(13),
        lget(14),
        xa_obj_wasm_simd(145),
        ltee(18),
        xa_obj_wasm_simd(142),
        xa_obj_wasm_simd(128),
        lset(19),
        lget(17),
        xa_obj_wasm_simd(128),
        lset(17),
        lget(18),
        xa_obj_wasm_simd(128),
        lset(18),
        lget(17),
        lget(18),
        xa_obj_wasm_simd(150),
        lget(19),
        xa_obj_wasm_simd(150),
        lset(20),
        lget(13),
        lget(16),
        lget(14),
        lget(18),
        lget(20),
        xa_obj_wasm_simd(45),
        xa_obj_wasm_simd(82),
        lget(17),
        lget(20),
        xa_obj_wasm_simd(45),
        xa_obj_wasm_simd(82),
        lget(15),
        xa_obj_wasm_simd(142),
        lget(21),
        xa_obj_wasm_simd(78),
        ltee(13),
        lget(13),
        xa_obj_wasm_simd(102),
        xa_obj_wasm_simd_bytes(27, [0]),
        lset(12),
        lget(16),
        lset(14),
        xa_r5w_png_st_px(12),
        end(),
        else_(),
        lget(5),
        i32(1),
        op(70),
        lget(5),
        i32(6),
        op(70),
        op(114),
        if_(64),
        i32(0),
        xa_obj_wasm_simd(17),
        lset(13),
        xa_obj_wasm_loop(64),
        lget(13),
        lget(7),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(13),
        xa_obj_wasm_simd_bytes(27, [0]),
        lset(12),
        xa_r5w_png_st_px(12),
        end(),
        else_(),
        lget(5),
        i32(3),
        op(70),
        lget(5),
        i32(5),
        op(70),
        op(114),
        if_(64),
        i32(0),
        xa_obj_wasm_simd(17),
        ltee(13),
        lset(16),
        i32(1),
        xa_obj_wasm_simd(15),
        lset(21),
        xa_obj_wasm_loop(64),
        lget(5),
        i32(3),
        op(70),
        if_(64),
        lget(8),
        xa_r5w_vld32z(0),
        lset(16),
        end(),
        lget(13),
        lget(16),
        xa_obj_wasm_simd(123),
        lget(13),
        lget(16),
        xa_obj_wasm_simd(81),
        lget(21),
        xa_obj_wasm_simd(78),
        xa_obj_wasm_simd(113),
        lget(7),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(13),
        xa_obj_wasm_simd_bytes(27, [0]),
        lset(12),
        xa_r5w_png_st_px(12),
        end(),
        end(),
        end(),
        end(),
        end(),
        end(),
        end(),
        lget(11),
        op(173)
    )
    return [
        "rt_r5_png_unfilter_hw",
        xa_r5w_rep(5, 126, None),
        [126],
        xa_r5w_rep(8, 127, xa_r5w_rep(9, 123, xa_r5w_rep(7, 127, None))),
        body
    ]

# Emit SIMD128 VP8L serial modes 5, 6, 10 (exact floor ~avgr_u(~a,~b)) and 12, 13 (exact ClampAddSubtract Full/Half).
# Locals: 4=op, 5=dp, 6=pp, 7=px, 8=done, 9=cnt, 10=v_ff/v_L, 11=v_L/v_TL, 12=v_T, 13=v_TR/v_df, 14=v_tmp.
# local
def xa_r5w_vp8l_ext(acc):
    return xa_be_wasm_asm(
        acc,
        lget(4),
        i32(5),
        op(70),
        if_(64),
        i32(-1),
        xa_obj_wasm_simd(15),
        lset(10),
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(11),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(6),
        xa_r5w_vld32z(8),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        lget(6),
        xa_r5w_vld32z(4),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(4),
        i32(6),
        op(70),
        if_(64),
        i32(-1),
        xa_obj_wasm_simd(15),
        lset(10),
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(11),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(6),
        xa_r5w_vld32z(0),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(4),
        i32(10),
        op(70),
        if_(64),
        i32(-1),
        xa_obj_wasm_simd(15),
        lset(10),
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(11),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(6),
        xa_r5w_vld32z(0),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        lget(6),
        xa_r5w_vld32z(4),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(6),
        xa_r5w_vld32z(8),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        xa_obj_wasm_simd(123),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(4),
        i32(12),
        op(70),
        if_(64),
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(11),
        xa_obj_wasm_simd(137),
        lget(6),
        xa_r5w_vld32z(4),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(142),
        lget(6),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(145),
        ltee(12),
        lget(12),
        xa_obj_wasm_simd(102),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(4),
        i32(13),
        op(70),
        if_(64),
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(11),
        xa_obj_wasm_simd(137),
        lget(6),
        xa_r5w_vld32z(4),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(142),
        i32(1),
        xa_obj_wasm_simd(141),
        ltee(12),
        lget(6),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(145),
        ltee(13),
        lget(13),
        i32(15),
        xa_obj_wasm_simd(141),
        xa_obj_wasm_simd(142),
        i32(1),
        xa_obj_wasm_simd(140),
        lget(12),
        xa_obj_wasm_simd(142),
        lset(14),
        lget(5),
        lget(14),
        lget(14),
        xa_obj_wasm_simd(102),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        end(),
        end(),
        end(),
        end()
    )

# Emit SIMD128 `rt_r5_vp8l_xform_hw(opm, dp, pp, px) -> done`.
# Accelerates op 0, parallel ops 2/3/4/8/9 (4px/iter), and serial ops 5/6/10/12/13.
# local
def xa_r5w_vp8l_xform_rec():
    body = xa_be_wasm_asm(
        None,
        xa_r5w_wrap(0, 4),
        xa_r5w_wrap(1, 5),
        xa_r5w_wrap(2, 6),
        xa_r5w_wrap(3, 7),
        lget(4),
        i32(255),
        op(113),
        lset(4),
        i32(0),
        lset(8),
        lget(4),
        op(69),
        if_(64),
        lget(7),
        i32(4),
        op(79),
        if_(64),
        xa_r5w_vconst([1, 255, 1, 255, 5, 255, 5, 255, 9, 255, 9, 255, 13, 255, 13, 255]),
        lset(10),
        lget(7),
        i32(-4),
        op(113),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(5),
        xa_r5w_vld(0),
        ltee(11),
        lget(11),
        lget(10),
        xa_obj_wasm_simd(14),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(5, 16),
        lget(9),
        i32(4),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        else_(),
        lget(4),
        i32(14),
        op(70),
        if_(64),
        lget(7),
        i32(4),
        op(79),
        if_(64),
        lget(6),
        op(44),
        op(0),
        op(0),
        i32(65535),
        op(113),
        xa_obj_wasm_simd(17),
        lset(10),
        lget(6),
        op(44),
        op(0),
        op(1),
        i32(65535),
        op(113),
        xa_obj_wasm_simd(17),
        lset(11),
        lget(6),
        op(44),
        op(0),
        op(2),
        i32(65535),
        op(113),
        xa_obj_wasm_simd(17),
        lset(12),
        i32(16711680),
        xa_obj_wasm_simd(17),
        lset(13),
        i32(255),
        xa_obj_wasm_simd(17),
        lset(14),
        lget(7),
        i32(-4),
        op(113),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        xa_r5w_vld(0),
        ltee(15),
        i32(8),
        xa_obj_wasm_simd(140),
        ltee(16),
        lget(10),
        xa_obj_wasm_simd(149),
        i32(5),
        xa_obj_wasm_simd(140),
        i32(16),
        xa_obj_wasm_simd(171),
        lget(13),
        xa_obj_wasm_simd(78),
        lget(15),
        xa_obj_wasm_simd(110),
        lset(15),
        lget(5),
        lget(15),
        lget(16),
        lget(11),
        xa_obj_wasm_simd(149),
        i32(5),
        xa_obj_wasm_simd(140),
        lget(15),
        i32(8),
        xa_obj_wasm_simd(139),
        i32(8),
        xa_obj_wasm_simd(140),
        i32(16),
        xa_obj_wasm_simd(173),
        lget(12),
        xa_obj_wasm_simd(149),
        i32(5),
        xa_obj_wasm_simd(140),
        xa_obj_wasm_simd(142),
        lget(14),
        xa_obj_wasm_simd(78),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(5, 16),
        lget(9),
        i32(4),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        else_(),
        lget(4),
        i32(2),
        op(70),
        lget(4),
        i32(3),
        op(70),
        op(114),
        lget(4),
        i32(4),
        op(70),
        op(114),
        if_(64),
        lget(7),
        i32(4),
        op(79),
        if_(64),
        lget(4),
        i32(2),
        op(70),
        if_(64),
        xa_r5w_add32(6, 4),
        else_(),
        lget(4),
        i32(3),
        op(70),
        if_(64),
        xa_r5w_add32(6, 8),
        end(),
        end(),
        lget(7),
        i32(-4),
        op(113),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(5),
        xa_r5w_vld(0),
        lget(6),
        xa_r5w_vld(0),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(5, 16),
        xa_r5w_add32(6, 16),
        lget(9),
        i32(4),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        else_(),
        lget(4),
        i32(8),
        op(70),
        lget(4),
        i32(9),
        op(70),
        op(114),
        if_(64),
        lget(7),
        i32(4),
        op(79),
        if_(64),
        lget(4),
        i32(9),
        op(70),
        if_(64),
        xa_r5w_add32(6, 4),
        end(),
        i32(1),
        xa_obj_wasm_simd(15),
        lset(10),
        lget(7),
        i32(-4),
        op(113),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(6),
        xa_r5w_vld(0),
        lset(11),
        lget(6),
        xa_r5w_vld(4),
        lset(12),
        lget(5),
        lget(5),
        xa_r5w_vld(0),
        lget(11),
        lget(12),
        xa_obj_wasm_simd(123),
        lget(11),
        lget(12),
        xa_obj_wasm_simd(81),
        lget(10),
        xa_obj_wasm_simd(78),
        xa_obj_wasm_simd(113),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(5, 16),
        xa_r5w_add32(6, 16),
        lget(9),
        i32(4),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        else_(),
        xa_r5w_vp8l_ext(),
        end(),
        end(),
        end(),
        end(),
        lget(8),
        op(173)
    )
    return [
        "rt_r5_vp8l_xform_hw",
        xa_r5w_rep(4, 126, None),
        [126],
        xa_r5w_rep(6, 127, xa_r5w_rep(7, 123, None)),
        body
    ]

# Pack two signed 16-bit constants into one 32-bit word for i32x4.splat.
# local
def xa_r5w_p16(a, b):
    return (((a + 65536) % 65536) + (((b + 65536) % 65536) * 65536))

# Emit 8x8 i16 in-register transpose on v128 locals [base..base+7] using scratch [tmp..tmp+7].
# local
def xa_r5w_tr8x8_i16(base, tmp, acc):
    lo16 = [0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23]
    hi16 = [8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31]
    lo32 = [0, 1, 2, 3, 16, 17, 18, 19, 4, 5, 6, 7, 20, 21, 22, 23]
    hi32 = [8, 9, 10, 11, 24, 25, 26, 27, 12, 13, 14, 15, 28, 29, 30, 31]
    lo64 = [0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23]
    hi64 = [8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29, 30, 31]
    r0 = base
    r1 = (base + 1)
    r2 = (base + 2)
    r3 = (base + 3)
    r4 = (base + 4)
    r5 = (base + 5)
    r6 = (base + 6)
    r7 = (base + 7)
    t0 = tmp
    t1 = (tmp + 1)
    t2 = (tmp + 2)
    t3 = (tmp + 3)
    t4 = (tmp + 4)
    t5 = (tmp + 5)
    t6 = (tmp + 6)
    t7 = (tmp + 7)
    return xa_be_wasm_asm(
        acc,
        lget(r0),
        lget(r1),
        xa_r5w_shuf(lo16),
        lset(t0),
        lget(r0),
        lget(r1),
        xa_r5w_shuf(hi16),
        lset(t1),
        lget(r2),
        lget(r3),
        xa_r5w_shuf(lo16),
        lset(t2),
        lget(r2),
        lget(r3),
        xa_r5w_shuf(hi16),
        lset(t3),
        lget(r4),
        lget(r5),
        xa_r5w_shuf(lo16),
        lset(t4),
        lget(r4),
        lget(r5),
        xa_r5w_shuf(hi16),
        lset(t5),
        lget(r6),
        lget(r7),
        xa_r5w_shuf(lo16),
        lset(t6),
        lget(r6),
        lget(r7),
        xa_r5w_shuf(hi16),
        lset(t7),
        lget(t0),
        lget(t2),
        xa_r5w_shuf(lo32),
        lset(r0),
        lget(t0),
        lget(t2),
        xa_r5w_shuf(hi32),
        lset(r1),
        lget(t1),
        lget(t3),
        xa_r5w_shuf(lo32),
        lset(r2),
        lget(t1),
        lget(t3),
        xa_r5w_shuf(hi32),
        lset(r3),
        lget(t4),
        lget(t6),
        xa_r5w_shuf(lo32),
        lset(r4),
        lget(t4),
        lget(t6),
        xa_r5w_shuf(hi32),
        lset(r5),
        lget(t5),
        lget(t7),
        xa_r5w_shuf(lo32),
        lset(r6),
        lget(t5),
        lget(t7),
        xa_r5w_shuf(hi32),
        lset(r7),
        lget(r0),
        lget(r4),
        xa_r5w_shuf(lo64),
        lset(t0),
        lget(r0),
        lget(r4),
        xa_r5w_shuf(hi64),
        lset(t1),
        lget(r1),
        lget(r5),
        xa_r5w_shuf(lo64),
        lset(t2),
        lget(r1),
        lget(r5),
        xa_r5w_shuf(hi64),
        lset(t3),
        lget(r2),
        lget(r6),
        xa_r5w_shuf(lo64),
        lset(t4),
        lget(r2),
        lget(r6),
        xa_r5w_shuf(hi64),
        lset(t5),
        lget(r3),
        lget(r7),
        xa_r5w_shuf(lo64),
        lset(t6),
        lget(r3),
        lget(r7),
        xa_r5w_shuf(hi64),
        lset(t7),
        lget(t0),
        lset(r0),
        lget(t1),
        lset(r1),
        lget(t2),
        lset(r2),
        lget(t3),
        lset(r3),
        lget(t4),
        lset(r4),
        lget(t5),
        lset(r5),
        lget(t6),
        lset(r6),
        lget(t7),
        lset(r7)
    )

# Push i32x4.dot_i16x8_s(pA, splat(cA)) + i32x4.dot_i16x8_s(pB, splat(cB)) onto Wasm stack.
# local
def xa_r5w_dot4(pa, ca, pb, cb, acc):
    return xa_be_wasm_asm(
        acc,
        lget(pa),
        i32(ca),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lget(pb),
        i32(cb),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        xa_obj_wasm_simd(174)
    )

# Store one IDCT 4-col half output lane k: hi-p=nil stores to t_k (18+k), hi-p=t narrows (t_k, hi_k) to r_k (10+k).
# local
def xa_r5w_idct_st(hi_p, shift, k, tloc, op_sign, sloc, a):
    if al_truthy(hi_p):
        return xa_be_wasm_asm(
            a,
            lget((18 + k)),
            lget(tloc),
            lget(sloc),
            xa_obj_wasm_simd(op_sign),
            i32(shift),
            xa_obj_wasm_simd(172),
            xa_obj_wasm_simd(133),
            lset((10 + k))
        )
    else:
        return xa_be_wasm_asm(
            a,
            lget(tloc),
            lget(sloc),
            xa_obj_wasm_simd(op_sign),
            i32(shift),
            xa_obj_wasm_simd(172),
            lset((18 + k))
        )

# Emit one 4-col IDCT half (hi-p=nil stores 8 i32x4 into t0..t7; hi-p=t narrows (t_k, hi_k) into r0..r7).
# Locals: r0..r7 at base (10..17), t0..t7 at tmp (18..25), e0..e7 at 26..33, p0..p3 at 34..37.
# local
def xa_r5w_idct_half(hi_p, bias, shift, acc):
    shf = (
        [8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31]
        if al_truthy(hi_p)
        else [0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23]
    )
    a0 = xa_be_wasm_asm(
        acc,
        lget(10),
        lget(14),
        xa_r5w_shuf(shf),
        lset(34),
        lget(12),
        lget(16),
        xa_r5w_shuf(shf),
        lset(35),
        lget(17),
        lget(15),
        xa_r5w_shuf(shf),
        lset(36),
        lget(13),
        lget(11),
        xa_r5w_shuf(shf),
        lset(37),
        lget(34),
        i32(xa_r5w_p16(8192, 8192)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lset(30),
        lget(34),
        i32(xa_r5w_p16(8192, -8192)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lset(31),
        lget(35),
        i32(xa_r5w_p16(4433, -10704)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lset(32),
        lget(35),
        i32(xa_r5w_p16(10703, 4433)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lset(33),
        lget(30),
        lget(33),
        xa_obj_wasm_simd(174),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        lset(26),
        lget(30),
        lget(33),
        xa_obj_wasm_simd(177),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        lset(27),
        lget(31),
        lget(32),
        xa_obj_wasm_simd(174),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        lset(28),
        lget(31),
        lget(32),
        xa_obj_wasm_simd(177),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        lset(29),
        xa_r5w_dot4(36, xa_r5w_p16(-11363, 9633), 37, xa_r5w_p16(-6436, 2260)),
        lset(30),
        xa_r5w_dot4(36, xa_r5w_p16(9633, 2261), 37, xa_r5w_p16(-11362, 6437)),
        lset(31),
        xa_r5w_dot4(36, xa_r5w_p16(-6436, -11362), 37, xa_r5w_p16(-2259, 9633)),
        lset(32),
        xa_r5w_dot4(36, xa_r5w_p16(2260, 6437), 37, xa_r5w_p16(9633, 11363)),
        lset(33)
    )
    return xa_r5w_idct_st(hi_p, shift, 7, 26, 177, 33, xa_r5w_idct_st(hi_p, shift, 6, 28, 177, 32, xa_r5w_idct_st(hi_p, shift, 5, 29, 177, 31, xa_r5w_idct_st(hi_p, shift, 4, 27, 177, 30, xa_r5w_idct_st(hi_p, shift, 3, 27, 174, 30, xa_r5w_idct_st(hi_p, shift, 2, 29, 174, 31, xa_r5w_idct_st(hi_p, shift, 1, 28, 174, 32, xa_r5w_idct_st(hi_p, shift, 0, 26, 174, 33, a0))))))))

# Load 8 i64 coefficients of row `r` from `[cp + r*64]`, OR (cv+1024) into local 8, pack 8 i16s into local (10+r).
# local
def xa_r5w_idct_ld_row(r, c, acc):
    if (c >= 8):
        return acc
    else:
        return xa_r5w_idct_ld_row(r, al_wrap((c + 1)), xa_be_wasm_asm(
            acc,
            lget(6),
            mem(41, 3, al_wrap((al_wrap((al_wrap((r * 8)) + c)) * 8))),
            ltee(9),
            i64(1024),
            op(124),
            lget(8),
            op(132),
            lset(8),
            lget(9),
            op(167),
            xa_obj_wasm_simd_bytes(26, [c])
        ))

# Load all 8 rows of i64 coefficients into v128 locals 10..17 with single-pass [-1024, 1023] range accumulator.
# local
def xa_r5w_idct_ld_all(r, acc):
    if (r >= 8):
        return acc
    else:
        return xa_r5w_idct_ld_all(al_wrap((r + 1)), xa_be_wasm_asm(
            xa_r5w_idct_ld_row(r, 0, xa_be_wasm_asm(acc, i32(0), xa_obj_wasm_simd(17))),
            lset((10 + r))
        ))

# Store 8 rows of 8 clamped u8 pixels from v128 locals 10..17 into [dp + r * stride_b].
# local
def xa_r5w_idct_st_all(r, acc):
    if (r >= 8):
        return acc
    else:
        return xa_r5w_idct_st_all(al_wrap((r + 1)), xa_be_wasm_asm(
            acc,
            lget(4),
            lget((10 + r)),
            i32(128),
            xa_obj_wasm_simd(16),
            xa_obj_wasm_simd(142),
            ltee(18),
            lget(18),
            xa_obj_wasm_simd(102),
            xa_r5w_vst_lane(91, 0, 0),
            lget(4),
            lget(5),
            op(106),
            lset(4)
        ))

# Emit SIMD128 `rt_r5_idct8x8_hw(dp, stride4, cp, mode) -> 1` (returns 0 if any |c| > 1023).
# local
def xa_r5w_idct8x8_rec():
    body = xa_be_wasm_asm(
        None,
        xa_r5w_wrap(0, 4),
        xa_r5w_wrap(1, 5),
        xa_r5w_wrap(2, 6),
        lget(5),
        i32(2),
        op(116),
        lset(5),
        i64(0),
        lset(8),
        xa_r5w_idct_ld_all(0),
        lget(8),
        i64(-2048),
        op(131),
        op(80),
        if_(126),
        xa_r5w_idct_half(None, 1024, 11),
        xa_r5w_idct_half(True, 1024, 11),
        xa_r5w_tr8x8_i16(10, 18),
        xa_r5w_idct_half(None, 131072, 18),
        xa_r5w_idct_half(True, 131072, 18),
        xa_r5w_tr8x8_i16(10, 18),
        xa_r5w_idct_st_all(0),
        i64(1),
        else_(),
        i64(0),
        end()
    )
    return [
        "rt_r5_idct8x8_hw",
        xa_r5w_rep(4, 126, None),
        [126],
        xa_r5w_rep(4, 127, xa_r5w_rep(2, 126, xa_r5w_rep(28, 123, None))),
        body
    ]

# Store one FDCT 4-col half output lane k: hi-p=nil stores to t_k (26+k), hi-p=t narrows (t_k, hi_k) to r_k (18+k).
# local
def xa_r5w_fdct_st(hi_p, k, a):
    if al_truthy(hi_p):
        return xa_be_wasm_asm(a, lset(42), lget((26 + k)), lget(42), xa_obj_wasm_simd(133), lset((18 + k)))
    else:
        return xa_be_wasm_asm(a, lset((26 + k)))

# Emit one 4-col FDCT half on v128 locals 18..25 (hi-p=nil -> t0..t7 at 26..33; hi-p=t -> narrow into 18..25).
# Scratch: b0..b3 at 34..37 (t10,t13,t11,t12 / t4..t7), p0..p3 at 38..41.
# local
def xa_r5w_fdct_half(hi_p, p2, acc):
    shf = (
        [8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31]
        if al_truthy(hi_p)
        else [0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23]
    )
    bias = (16384 if al_truthy(p2) else 1024)
    sh = (15 if al_truthy(p2) else 11)
    a0 = xa_be_wasm_asm(
        acc,
        lget(18),
        lget(25),
        xa_obj_wasm_simd(142),
        lset(34),
        lget(19),
        lget(24),
        xa_obj_wasm_simd(142),
        lset(35),
        lget(20),
        lget(23),
        xa_obj_wasm_simd(142),
        lset(36),
        lget(21),
        lget(22),
        xa_obj_wasm_simd(142),
        lset(37),
        lget(18),
        lget(25),
        xa_obj_wasm_simd(145),
        lset(38),
        lget(19),
        lget(24),
        xa_obj_wasm_simd(145),
        lset(39),
        lget(20),
        lget(23),
        xa_obj_wasm_simd(145),
        lset(40),
        lget(21),
        lget(22),
        xa_obj_wasm_simd(145),
        lset(41),
        lget(41),
        lget(40),
        xa_r5w_shuf(shf),
        lset(42),
        lget(39),
        lget(38),
        xa_r5w_shuf(shf),
        lset(39),
        lget(42),
        lset(38),
        lget(34),
        lget(37),
        xa_obj_wasm_simd(142),
        lget(35),
        lget(36),
        xa_obj_wasm_simd(142),
        xa_r5w_shuf(shf),
        lset(40),
        lget(35),
        lget(36),
        xa_obj_wasm_simd(145),
        lget(34),
        lget(37),
        xa_obj_wasm_simd(145),
        xa_r5w_shuf(shf),
        lset(41)
    )
    a1 = xa_r5w_fdct_st(hi_p, 0, (
        xa_be_wasm_asm(
            a0,
            lget(40),
            i32(xa_r5w_p16(1, 1)),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(186),
            i32(2),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(174),
            i32(2),
            xa_obj_wasm_simd(172)
        )
        if al_truthy(p2)
        else xa_be_wasm_asm(
            a0,
            lget(40),
            i32(xa_r5w_p16(1, 1)),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(186),
            i32(2),
            xa_obj_wasm_simd(171)
        )
    ))
    a2 = xa_r5w_fdct_st(hi_p, 4, (
        xa_be_wasm_asm(
            a1,
            lget(40),
            i32(xa_r5w_p16(1, -1)),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(186),
            i32(2),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(174),
            i32(2),
            xa_obj_wasm_simd(172)
        )
        if al_truthy(p2)
        else xa_be_wasm_asm(
            a1,
            lget(40),
            i32(xa_r5w_p16(1, -1)),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(186),
            i32(2),
            xa_obj_wasm_simd(171)
        )
    ))
    a3 = xa_r5w_fdct_st(hi_p, 2, xa_be_wasm_asm(
        a2,
        lget(41),
        i32(xa_r5w_p16(4433, 10703)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        i32(sh),
        xa_obj_wasm_simd(172)
    ))
    a4 = xa_r5w_fdct_st(hi_p, 6, xa_be_wasm_asm(
        a3,
        lget(41),
        i32(xa_r5w_p16(-10704, 4433)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        i32(sh),
        xa_obj_wasm_simd(172)
    ))
    a5 = xa_r5w_fdct_st(hi_p, 7, xa_be_wasm_asm(
        a4,
        xa_r5w_dot4(38, xa_r5w_p16(-11363, 9633), 39, xa_r5w_p16(-6436, 2260)),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        i32(sh),
        xa_obj_wasm_simd(172)
    ))
    a6 = xa_r5w_fdct_st(hi_p, 5, xa_be_wasm_asm(
        a5,
        xa_r5w_dot4(38, xa_r5w_p16(9633, 2261), 39, xa_r5w_p16(-11362, 6437)),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        i32(sh),
        xa_obj_wasm_simd(172)
    ))
    a7 = xa_r5w_fdct_st(hi_p, 3, xa_be_wasm_asm(
        a6,
        xa_r5w_dot4(38, xa_r5w_p16(-6436, -11362), 39, xa_r5w_p16(-2259, 9633)),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        i32(sh),
        xa_obj_wasm_simd(172)
    ))
    return xa_r5w_fdct_st(hi_p, 1, xa_be_wasm_asm(
        a7,
        xa_r5w_dot4(38, xa_r5w_p16(2260, 6437), 39, xa_r5w_p16(9633, 11363)),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        i32(sh),
        xa_obj_wasm_simd(172)
    ))

# Load 8 rows of 8 u8s - 128 from [sp + r*stride] into v128 locals 18..25.
# local
def xa_r5w_fdct_ld_all(r, acc):
    if (r >= 8):
        return acc
    else:
        return xa_r5w_fdct_ld_all(al_wrap((r + 1)), xa_be_wasm_asm(
            acc,
            lget(8),
            xa_r5w_vld64z(0),
            xa_obj_wasm_simd(137),
            i32(128),
            xa_obj_wasm_simd(16),
            xa_obj_wasm_simd(145),
            lset((18 + r)),
            lget(8),
            lget(9),
            op(106),
            lset(8)
        ))

# Quantize + zigzag scatter 8 lanes (c=0..7) of current row `v42` at row index `local 12`.
# Uses divide-free 24-bit reciprocal table at `local 11` (`rtab`); updates `local 13` (`lnz`).
# local
def xa_r5w_fdct_quant_cols(c, acc):
    if (c >= 8):
        return acc
    else:
        return xa_r5w_fdct_quant_cols(al_wrap((c + 1)), xa_be_wasm_asm(
            acc,
            lget(42),
            xa_obj_wasm_simd_bytes(24, [c]),
            ltee(14),
            i32(31),
            op(117),
            ltee(16),
            lget(14),
            op(115),
            lget(16),
            op(107),
            lset(14),
            lget(10),
            lget(12),
            i32(3),
            op(116),
            i32(c),
            op(106),
            i32(3),
            op(116),
            op(106),
            mem(40, 2, 0),
            lset(15),
            lget(14),
            lget(15),
            i32(2),
            op(116),
            op(106),
            i32(3),
            op(118),
            op(173),
            lget(11),
            lget(15),
            i32(2),
            op(116),
            op(106),
            mem(53, 2, 0),
            op(126),
            i64(24),
            op(136),
            lset(17),
            lget(16),
            if_(64),
            i64(0),
            lget(17),
            op(125),
            lset(17),
            end(),
            lget(12),
            i32(c),
            op(106),
            ltee(15),
            i32(7),
            op(76),
            if_(127),
            lget(15),
            lget(15),
            i32(1),
            op(106),
            op(108),
            i32(1),
            op(118),
            lget(15),
            i32(1),
            op(113),
            if_(127),
            lget(12),
            else_(),
            i32(c),
            end(),
            op(106),
            else_(),
            i32(14),
            lget(15),
            op(107),
            lset(14),
            i32(64),
            lget(14),
            i32(1),
            op(106),
            lget(14),
            i32(2),
            op(106),
            op(108),
            i32(1),
            op(118),
            op(107),
            lget(15),
            i32(1),
            op(113),
            if_(127),
            lget(12),
            else_(),
            i32(c),
            end(),
            lget(15),
            i32(7),
            op(107),
            op(107),
            op(106),
            end(),
            lset(14),
            lget(7),
            lget(14),
            i32(3),
            op(116),
            op(106),
            lget(17),
            mem(55, 3, 0),
            lget(17),
            i64(0),
            op(82),
            lget(14),
            lget(13),
            op(74),
            op(113),
            if_(64),
            lget(14),
            lset(13),
            end()
        ))

# Emit SIMD128 `rt_r5_fdct8x8_hw(wsp, coff, sp, stride, qp, rtab) -> 1`.
# local
def xa_r5w_fdct8x8_rec():
    body = xa_be_wasm_asm(
        None,
        xa_r5w_wrap(0, 6),
        xa_r5w_wrap(1, 7),
        xa_r5w_wrap(2, 8),
        xa_r5w_wrap(3, 9),
        xa_r5w_wrap(4, 10),
        xa_r5w_wrap(5, 11),
        lget(6),
        lget(7),
        i32(3),
        op(116),
        op(106),
        lset(7),
        xa_r5w_fdct_ld_all(0),
        xa_r5w_tr8x8_i16(18, 26),
        xa_r5w_fdct_half(None, None),
        xa_r5w_fdct_half(True, None),
        xa_r5w_tr8x8_i16(18, 26),
        xa_r5w_fdct_half(None, True),
        xa_r5w_fdct_half(True, True),
        i32(0),
        lset(12),
        i32(0),
        lset(13),
        xa_obj_wasm_loop(64),
        lget(12),
        op(69),
        if_(123),
        lget(18),
        else_(),
        lget(12),
        i32(1),
        op(70),
        if_(123),
        lget(19),
        else_(),
        lget(12),
        i32(2),
        op(70),
        if_(123),
        lget(20),
        else_(),
        lget(12),
        i32(3),
        op(70),
        if_(123),
        lget(21),
        else_(),
        lget(12),
        i32(4),
        op(70),
        if_(123),
        lget(22),
        else_(),
        lget(12),
        i32(5),
        op(70),
        if_(123),
        lget(23),
        else_(),
        lget(12),
        i32(6),
        op(70),
        if_(123),
        lget(24),
        else_(),
        lget(25),
        end(),
        end(),
        end(),
        end(),
        end(),
        end(),
        end(),
        lset(42),
        xa_r5w_fdct_quant_cols(0),
        lget(12),
        i32(1),
        op(106),
        ltee(12),
        i32(8),
        op(72),
        xa_obj_wasm_br_if(0),
        end(),
        lget(6),
        lget(13),
        op(173),
        mem(55, 3, 0),
        i64(1)
    )
    return [
        "rt_r5_fdct8x8_hw",
        xa_r5w_rep(6, 126, None),
        [126],
        xa_r5w_rep(11, 127, xa_r5w_rep(1, 126, xa_r5w_rep(25, 123, None))),
        body
    ]

# Push unsigned byte |a - b| of two v128 locals onto Wasm stack.
# local
def xa_r5w_lpf_adiff(a, b, acc):
    return xa_be_wasm_asm(
        acc,
        lget(a),
        lget(b),
        xa_obj_wasm_simd(115),
        lget(b),
        lget(a),
        xa_obj_wasm_simd(115),
        xa_obj_wasm_simd(80)
    )

# Apply signed saturating delta dloc to u8 v128 local rloc via XOR 0x80 (local 29): add-p -> add_sat_s else sub_sat_s.
# local
def xa_r5w_lpf_apply(rloc, dloc, add_p, acc):
    return xa_be_wasm_asm(
        acc,
        lget(rloc),
        lget(29),
        xa_obj_wasm_simd(81),
        lget(dloc),
        xa_obj_wasm_simd((111 if al_truthy(add_p) else 114)),
        lget(29),
        xa_obj_wasm_simd(81),
        lset(rloc)
    )

# Compute MB delta (a_nh_lo/hi in 30/31, 63 in 32) * fac + 63 >> 7 -> narrow_s into local 27.
# local
def xa_r5w_lpf_mb_delta(fac, acc):
    return xa_be_wasm_asm(
        acc,
        lget(30),
        i32(fac),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(149),
        lget(32),
        xa_obj_wasm_simd(142),
        i32(7),
        xa_obj_wasm_simd(140),
        lget(31),
        i32(fac),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(149),
        lget(32),
        xa_obj_wasm_simd(142),
        i32(7),
        xa_obj_wasm_simd(140),
        xa_obj_wasm_simd(101),
        lset(27)
    )

# Emit 8x8 u8 in-register transpose on v128 locals 14..21 (p3..q3) using scratch 22..25.
# local
def xa_r5w_lpf_tr8x8(acc):
    lo8 = [0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23]
    lo16 = [0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23]
    hi16 = [8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31]
    lo32 = [0, 1, 2, 3, 16, 17, 18, 19, 4, 5, 6, 7, 20, 21, 22, 23]
    hi32 = [8, 9, 10, 11, 24, 25, 26, 27, 12, 13, 14, 15, 28, 29, 30, 31]
    hi64 = [8, 9, 10, 11, 12, 13, 14, 15, 8, 9, 10, 11, 12, 13, 14, 15]
    return xa_be_wasm_asm(
        acc,
        lget(14),
        lget(15),
        xa_r5w_shuf(lo8),
        lset(22),
        lget(16),
        lget(17),
        xa_r5w_shuf(lo8),
        lset(23),
        lget(18),
        lget(19),
        xa_r5w_shuf(lo8),
        lset(24),
        lget(20),
        lget(21),
        xa_r5w_shuf(lo8),
        lset(25),
        lget(22),
        lget(23),
        xa_r5w_shuf(lo16),
        lset(14),
        lget(22),
        lget(23),
        xa_r5w_shuf(hi16),
        lset(15),
        lget(24),
        lget(25),
        xa_r5w_shuf(lo16),
        lset(16),
        lget(24),
        lget(25),
        xa_r5w_shuf(hi16),
        lset(17),
        lget(14),
        lget(16),
        xa_r5w_shuf(lo32),
        lset(22),
        lget(14),
        lget(16),
        xa_r5w_shuf(hi32),
        lset(23),
        lget(15),
        lget(17),
        xa_r5w_shuf(lo32),
        lset(24),
        lget(15),
        lget(17),
        xa_r5w_shuf(hi32),
        lset(25),
        lget(22),
        lset(14),
        lget(22),
        lget(22),
        xa_r5w_shuf(hi64),
        lset(15),
        lget(23),
        lset(16),
        lget(23),
        lget(23),
        xa_r5w_shuf(hi64),
        lset(17),
        lget(24),
        lset(18),
        lget(24),
        lget(24),
        xa_r5w_shuf(hi64),
        lset(19),
        lget(25),
        lset(20),
        lget(25),
        lget(25),
        xa_r5w_shuf(hi64),
        lset(21)
    )

# Mask upper 8 bytes of v128 local 25 (fmask) when eight-only or when local 7 == 8.
# local
def xa_r5w_lpf_mask8(eight_only, acc):
    if al_truthy(eight_only):
        return xa_be_wasm_asm(
            acc,
            lget(25),
            xa_r5w_vconst([255, 255, 255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0, 0]),
            xa_obj_wasm_simd(78),
            lset(25)
        )
    else:
        return xa_be_wasm_asm(
            acc,
            lget(7),
            i32(8),
            op(70),
            if_(64),
            lget(25),
            xa_r5w_vconst([255, 255, 255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0, 0]),
            xa_obj_wasm_simd(78),
            lset(25),
            end()
        )

# Emit v128.load64_zero when ld64-p else v128.load.
# local
def xa_r5w_vld_sel(ld64_p, acc):
    if al_truthy(ld64_p):
        return xa_r5w_vld64z(0, acc)
    else:
        return xa_r5w_vld(0, acc)

# Emit v128.store64_lane 0 when st64-p else v128.store.
# local
def xa_r5w_vst_sel(st64_p, acc):
    if al_truthy(st64_p):
        return xa_r5w_vst_lane(91, 0, 0, acc)
    else:
        return xa_r5w_vst(0, acc)

# Core SIMD128 VP8 normal filter on v128 locals 14..21 (p3..q3).
# Inputs: i32 locals 7=cnt, 8=thresh2, 9=lim, 10=hev, 11=is_mb.
# Sets i32 local 12 = any_filtered (0/1), local 13 = nonhev_any (0/1).
# local
def xa_r5w_lpf_core(eight_only, acc):
    return xa_be_wasm_asm(
        acc,
        i32(0),
        xa_obj_wasm_simd(17),
        lset(28),
        i32(128),
        xa_obj_wasm_simd(15),
        lset(29),
        xa_r5w_lpf_adiff(16, 17),
        xa_r5w_lpf_adiff(18, 19),
        xa_obj_wasm_simd(121),
        ltee(22),
        lget(10),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(115),
        lget(28),
        xa_obj_wasm_simd(35),
        xa_obj_wasm_simd(77),
        lset(24),
        lget(22),
        xa_r5w_lpf_adiff(15, 16),
        xa_obj_wasm_simd(121),
        xa_r5w_lpf_adiff(19, 20),
        xa_obj_wasm_simd(121),
        xa_r5w_lpf_adiff(14, 15),
        xa_obj_wasm_simd(121),
        xa_r5w_lpf_adiff(20, 21),
        xa_obj_wasm_simd(121),
        lget(9),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(115),
        lget(28),
        xa_obj_wasm_simd(35),
        lset(25),
        xa_r5w_lpf_adiff(17, 18),
        lset(22),
        xa_r5w_lpf_adiff(16, 19),
        lset(23),
        lget(8),
        i32(1),
        op(106),
        xa_obj_wasm_simd(16),
        ltee(26),
        lget(22),
        xa_obj_wasm_simd(137),
        i32(2),
        xa_obj_wasm_simd(139),
        lget(23),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(142),
        xa_obj_wasm_simd(49),
        lget(26),
        lget(22),
        xa_obj_wasm_simd(138),
        i32(2),
        xa_obj_wasm_simd(139),
        lget(23),
        xa_obj_wasm_simd(138),
        xa_obj_wasm_simd(142),
        xa_obj_wasm_simd(49),
        xa_obj_wasm_simd(101),
        lget(25),
        xa_obj_wasm_simd(78),
        lset(25),
        xa_r5w_lpf_mask8(eight_only),
        lget(25),
        xa_obj_wasm_simd(83),
        ltee(12),
        if_(64),
        lget(25),
        lget(24),
        xa_obj_wasm_simd(79),
        ltee(26),
        xa_obj_wasm_simd(83),
        lset(13),
        lget(18),
        xa_obj_wasm_simd(137),
        lget(17),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(145),
        i32(3),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(149),
        lset(30),
        lget(18),
        xa_obj_wasm_simd(138),
        lget(17),
        xa_obj_wasm_simd(138),
        xa_obj_wasm_simd(145),
        i32(3),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(149),
        lset(31),
        lget(16),
        lget(29),
        xa_obj_wasm_simd(81),
        lget(19),
        lget(29),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(114),
        lset(27),
        lget(30),
        lget(27),
        xa_obj_wasm_simd(135),
        xa_obj_wasm_simd(142),
        lget(31),
        lget(27),
        xa_obj_wasm_simd(136),
        xa_obj_wasm_simd(142),
        xa_obj_wasm_simd(101),
        lget(25),
        xa_obj_wasm_simd(78),
        ltee(27),
        i32(4),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(111),
        i32(3),
        xa_obj_wasm_simd(108),
        lset(22),
        lget(27),
        i32(3),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(111),
        i32(3),
        xa_obj_wasm_simd(108),
        lset(23),
        lget(11),
        if_(64),
        lget(27),
        lget(24),
        xa_obj_wasm_simd(79),
        ltee(27),
        xa_obj_wasm_simd(135),
        lset(30),
        lget(27),
        xa_obj_wasm_simd(136),
        lset(31),
        i32(63),
        xa_obj_wasm_simd(16),
        lset(32),
        xa_r5w_lpf_mb_delta(27),
        lget(23),
        lget(27),
        lget(24),
        xa_obj_wasm_simd(82),
        lset(33),
        xa_r5w_lpf_apply(17, 33, True),
        lget(22),
        lget(27),
        lget(24),
        xa_obj_wasm_simd(82),
        lset(33),
        xa_r5w_lpf_apply(18, 33, None),
        lget(13),
        if_(64),
        xa_r5w_lpf_mb_delta(18),
        xa_r5w_lpf_apply(16, 27, True),
        xa_r5w_lpf_apply(19, 27, None),
        xa_r5w_lpf_mb_delta(9),
        xa_r5w_lpf_apply(15, 27, True),
        xa_r5w_lpf_apply(20, 27, None),
        end(),
        else_(),
        lget(30),
        lget(31),
        xa_obj_wasm_simd(101),
        lget(26),
        xa_obj_wasm_simd(78),
        ltee(27),
        i32(4),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(111),
        i32(3),
        xa_obj_wasm_simd(108),
        lset(32),
        lget(27),
        i32(3),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(111),
        i32(3),
        xa_obj_wasm_simd(108),
        lset(33),
        lget(23),
        lget(33),
        lget(24),
        xa_obj_wasm_simd(82),
        lset(27),
        xa_r5w_lpf_apply(17, 27, True),
        lget(22),
        lget(32),
        lget(24),
        xa_obj_wasm_simd(82),
        lset(27),
        xa_r5w_lpf_apply(18, 27, None),
        lget(13),
        if_(64),
        lget(32),
        xa_obj_wasm_simd(135),
        i32(1),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(142),
        i32(1),
        xa_obj_wasm_simd(140),
        lget(32),
        xa_obj_wasm_simd(136),
        i32(1),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(142),
        i32(1),
        xa_obj_wasm_simd(140),
        xa_obj_wasm_simd(101),
        lset(27),
        xa_r5w_lpf_apply(16, 27, True),
        xa_r5w_lpf_apply(19, 27, None),
        end(),
        end(),
        end()
    )

# Load 8 rows of 16B (or 8B when ld64-p) at [ptr=local 4] advancing by stride (local 6) into v128 locals 14..21.
# local
def xa_r5w_lpf_ld8(r, ld64_p, acc):
    if (r >= 8):
        return acc
    else:
        return xa_r5w_lpf_ld8(al_wrap((r + 1)), ld64_p, xa_be_wasm_asm(
            acc,
            lget(4),
            xa_r5w_vld_sel(ld64_p),
            lset((14 + r)),
            lget(4),
            lget(6),
            op(106),
            lset(4)
        ))

# Store 8 transposed V-chunk rows from v128 locals 14..21 into [local 4 + r*stride]: kind 0=2B, 1=4B, 2=6B.
# local
def xa_r5w_lpf_vst8(r, kind, acc):
    if (r >= 8):
        return acc
    else:
        return xa_r5w_lpf_vst8(al_wrap((r + 1)), kind, (xa_be_wasm_asm(
            acc,
            lget(4),
            i32(1),
            op(107),
            lget((14 + r)),
            xa_obj_wasm_simd_bytes(29, [0]),
            i64(24),
            op(136),
            op(167),
            mem(59, 0, 0),
            lget(4),
            lget(6),
            op(106),
            lset(4)
        ) if al_num_eq(kind, 0) else (xa_be_wasm_asm(
            acc,
            lget(4),
            i32(2),
            op(107),
            lget((14 + r)),
            xa_obj_wasm_simd_bytes(29, [0]),
            i64(16),
            op(136),
            op(167),
            mem(54, 0, 0),
            lget(4),
            lget(6),
            op(106),
            lset(4)
        ) if al_num_eq(kind, 1) else xa_be_wasm_asm(
            acc,
            lget(4),
            i32(3),
            op(107),
            lget((14 + r)),
            xa_obj_wasm_simd_bytes(29, [0]),
            i64(8),
            op(136),
            op(167),
            mem(54, 0, 0),
            lget(4),
            i32(1),
            op(106),
            lget((14 + r)),
            xa_obj_wasm_simd_bytes(29, [0]),
            i64(40),
            op(136),
            op(167),
            mem(59, 0, 0),
            lget(4),
            lget(6),
            op(106),
            lset(4)
        ))))

# Store one H-16 or H-8 LPF row v into [local 4].
# local
def xa_r5w_lpf_hst1(st64_p, v, acc):
    return xa_be_wasm_asm(acc, lget(4), lget(v), xa_r5w_vst_sel(st64_p))

# Emit H-16 or H-8 store (st64-p=nil -> v128.store; st64-p=t -> v128.store64_lane 0) for p2..q2 respecting HEV/inner.
# local
def xa_r5w_lpf_hst(st64_p, acc):
    return xa_be_wasm_asm(
        acc,
        lget(5),
        lget(6),
        i32(3),
        op(108),
        op(107),
        lset(4),
        lget(13),
        if_(64),
        lget(11),
        if_(64),
        xa_r5w_lpf_hst1(st64_p, 15),
        end(),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(st64_p, 16),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(st64_p, 17),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(st64_p, 18),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(st64_p, 19),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        lget(11),
        if_(64),
        xa_r5w_lpf_hst1(st64_p, 20),
        end(),
        else_(),
        lget(4),
        lget(6),
        i32(2),
        op(108),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(st64_p, 17),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(st64_p, 18),
        end()
    )

# Emit SIMD128 `rt_r5_vp8_lpf_hw(mcm, dp, stride, blh) -> cnt` (full H-16/H-8/V-16/V-8 MB & inner).
# local
def xa_r5w_vp8_lpf_rec():
    body = xa_be_wasm_asm(
        None,
        xa_r5w_wrap(0, 4),
        xa_r5w_wrap(1, 5),
        xa_r5w_wrap(2, 6),
        xa_r5w_wrap(3, 8),
        lget(4),
        i32(4),
        op(118),
        i32(255),
        op(113),
        lset(7),
        lget(4),
        i32(15),
        op(113),
        ltee(4),
        i32(2),
        op(72),
        lset(11),
        lget(8),
        i32(255),
        op(113),
        lset(10),
        lget(8),
        i32(8),
        op(118),
        i32(255),
        op(113),
        lset(9),
        lget(8),
        i32(16),
        op(118),
        i32(255),
        op(113),
        i32(1),
        op(116),
        i32(1),
        op(106),
        lset(8),
        lget(4),
        i32(1),
        op(113),
        op(69),
        if_(64),
        lget(5),
        lget(6),
        i32(2),
        op(116),
        op(107),
        lset(4),
        lget(7),
        i32(16),
        op(70),
        if_(64),
        xa_r5w_lpf_ld8(0, None),
        else_(),
        xa_r5w_lpf_ld8(0, True),
        end(),
        xa_r5w_lpf_core(None),
        lget(12),
        if_(64),
        lget(7),
        i32(16),
        op(70),
        if_(64),
        xa_r5w_lpf_hst(None),
        else_(),
        xa_r5w_lpf_hst(True),
        end(),
        end(),
        else_(),
        lget(7),
        i32(3),
        op(118),
        op(173),
        lset(0),
        xa_obj_wasm_loop(64),
        lget(5),
        i32(4),
        op(107),
        lset(4),
        xa_r5w_lpf_ld8(0, True),
        xa_r5w_lpf_tr8x8(),
        xa_r5w_lpf_core(True),
        lget(12),
        if_(64),
        xa_r5w_lpf_tr8x8(),
        lget(5),
        lset(4),
        lget(13),
        if_(64),
        lget(11),
        if_(64),
        xa_r5w_lpf_vst8(0, 2),
        else_(),
        xa_r5w_lpf_vst8(0, 1),
        end(),
        else_(),
        xa_r5w_lpf_vst8(0, 0),
        end(),
        end(),
        lget(5),
        lget(6),
        i32(3),
        op(116),
        op(106),
        lset(5),
        lget(0),
        i64(1),
        op(125),
        ltee(0),
        i64(0),
        op(82),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        lget(7),
        op(173)
    )
    return [
        "rt_r5_vp8_lpf_hw",
        xa_r5w_rep(4, 126, None),
        [126],
        xa_r5w_rep(10, 127, xa_r5w_rep(20, 123, None)),
        body
    ]

# Dispatch Wasm32 SIMD128 R5 media leaf routines by name (never called when --wasm-no-simd is active).
def xa_be_wasm_r5_media_leaf_rec(nm):
    if al_equal(nm, "rt_r5_png_unfilter_hw"):
        return xa_r5w_png_unfilter_rec()
    elif al_equal(nm, "rt_r5_vp8l_xform_hw"):
        return xa_r5w_vp8l_xform_rec()
    elif al_equal(nm, "rt_r5_idct8x8_hw"):
        return xa_r5w_idct8x8_rec()
    elif al_equal(nm, "rt_r5_fdct8x8_hw"):
        return xa_r5w_fdct8x8_rec()
    elif al_equal(nm, "rt_r5_vp8_lpf_hw"):
        return xa_r5w_vp8_lpf_rec()
    else:
        return None

# True when any instruction in `insts[i..n)` is an `f64` `l.loadx` (candidates for SIMD128 f64x2 pre-loop).
# local
def xa_be_wasm_blk_has_f64_loadx_p(insts, i, n):
    if (i >= n):
        return None
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.loadx") and
            pairp(ds) and
            al_equal(str(xa_air_v_dst_type(head(ds))), "f64")):
            return True
        else:
            return xa_be_wasm_blk_has_f64_loadx_p(insts, al_wrap((i + 1)), n)

# True when any block in `blks[bi..nb)` contains an `f64` `l.loadx`.
def xa_be_wasm_fn_has_f64_loadx_p(blks, bi, nb):
    if (bi >= nb):
        return None
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        if al_truthy(xa_be_wasm_blk_has_f64_loadx_p(insts, 0, xa_air_v_ninsts(insts))):
            return True
        else:
            return xa_be_wasm_fn_has_f64_loadx_p(blks, al_wrap((bi + 1)), nb)

# True when block named `bnm` in `blks[0..nb)` is a 0-param, 0-inst block returning `(var iv-nm)` directly.
# local
def xa_be_wasm_f64x2_ret_iv_blk_p(blks, i, nb, bnm, iv_nm):
    if (i >= nb):
        return None
    else:
        b = xa_air_v_blk_at(blks, i)
        if al_equal(str(xa_air_blk_name(b)), bnm):
            tm = xa_air_blk_term(b)
            return (
                al_bool((xa_air_blk_params(b) is None)) and
                (
                    al_bool(al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(b)), 0)) and
                    (
                        al_bool((not (tm is None))) and
                        (
                            al_equal(str(xa_air_term_op(tm)), "ret") and
                            (
                                al_bool(al_num_eq(xa_list_len(xa_air_term_args(tm)), 1)) and
                                (
                                    al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("var")) and
                                    al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(tm)))), iv_nm)
                                )
                            )
                        )
                    )
                )
            )
        else:
            return xa_be_wasm_f64x2_ret_iv_blk_p(blks, al_wrap((i + 1)), nb, bnm, iv_nm)

# True when `ins` matches `(= (d f64) (l.loadx (type f64) base iv (i 1) (i off)))` with `iv` matching `iv-nm` and `base` in `bm`.
# local
def xa_be_wasm_f64x2_ld_p(ins, iv_nm, bm, tiv32):
    op = str(xa_air_inst_op(ins))
    as_ = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    if (al_equal(op, "l.loadx") and
        pairp(ds) and
        al_equal(str(xa_air_v_dst_type(head(ds))), "f64") and
        al_num_eq(xa_list_len(as_), 5) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
        al_equal(str(xa_air_v_op_arg1(nth(2, as_))), iv_nm) and
        al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
        al_num_eq(xa_air_v_op_arg1(nth(3, as_)), 1) and
        al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
        (xa_air_v_op_arg1(nth(4, as_)) >= 0) and
        (xa_air_v_op_arg1(nth(4, as_)) <= 4294967295)):
        bnm = str(xa_air_v_op_arg1(nth(1, as_)))
        bloc = bm.get(bnm)
        if ((bloc is None) or ((not (tiv32 is None)) and al_num_eq(bloc, tiv32))):
            return None
        else:
            return [str(xa_air_v_dst_name(head(ds))), bloc, xa_air_v_op_arg1(nth(4, as_))]
    else:
        return None

# True when `ins` matches `(= (d f64) (l.fsub (var src-nm) (var rhs)))` returning `(dst-nm . rhs-op)`.
# local
def xa_be_wasm_f64x2_sub_p(ins, src_nm):
    as_ = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    if (al_equal(str(xa_air_inst_op(ins)), "l.fsub") and
        pairp(ds) and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
        al_equal(str(xa_air_v_op_arg1(nth(0, as_))), src_nm) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        return cons(str(xa_air_v_dst_name(head(ds))), nth(1, as_))
    else:
        return None

# True when `ins` matches `(= (d f64) (l.fmul (var v) (var v)))` returning `dst-nm`.
# local
def xa_be_wasm_f64x2_sq_p(ins, vnm):
    as_ = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    if (al_equal(str(xa_air_inst_op(ins)), "l.fmul") and
        pairp(ds) and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
        al_equal(str(xa_air_v_op_arg1(nth(0, as_))), vnm) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
        al_equal(str(xa_air_v_op_arg1(nth(1, as_))), vnm)):
        return str(xa_air_v_dst_name(head(ds)))
    else:
        return None

# Verify `b2`'s `jump b0` args: `iv-nm` receives `step-dst`, and every other `b0` param is passed unchanged to itself.
# local
def xa_be_wasm_f64x2_b2_args_ok_p(bps, jargs, iv_nm, step_dst):
    if ((bps is None) and (jargs is None)):
        return True
    elif ((bps is None) or (jargs is None)):
        return None
    else:
        pnm = str(xa_air_v_param_name(head(bps)))
        a = head(jargs)
        want = (step_dst if al_equal(pnm, iv_nm) else pnm)
        if (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(str(xa_air_v_op_arg1(a)), want)):
            return xa_be_wasm_f64x2_b2_args_ok_p(tail(bps), tail(jargs), iv_nm, step_dst)
        else:
            return None

# True when variable name `vnm` is not defined by any instruction in `insts[i..n)`.
# local
def xa_be_wasm_f64x2_not_def_in_p(vnm, insts, i, n):
    if (i >= n):
        return True
    else:
        ds = xa_air_inst_dsts(xa_air_v_inst_at(insts, i))
        if (pairp(ds) and al_equal(str(xa_air_v_dst_name(head(ds))), vnm)):
            return None
        else:
            return xa_be_wasm_f64x2_not_def_in_p(vnm, insts, al_wrap((i + 1)), n)

# True when `op` is a loop-invariant variable (not `iv-nm` and not defined in `b0`, `b1`, or `b2`).
# local
def xa_be_wasm_f64x2_inv_var_p(op, iv_nm, i0, n0, i1, n1, i2, n2):
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return None
    else:
        nm = str(xa_air_v_op_arg1(op))
        return (
            (
                (
                    xa_be_wasm_f64x2_not_def_in_p(nm, i2, 0, n2)
                    if al_truthy(xa_be_wasm_f64x2_not_def_in_p(nm, i1, 0, n1))
                    else None
                )
                if al_truthy(xa_be_wasm_f64x2_not_def_in_p(nm, i0, 0, n0))
                else None
            )
            if (not al_equal(nm, iv_nm))
            else None
        )

# Match canonical 3-block read-only early-exit 2D f64 distance search loop `bi..bi+2` safe for f64x2 SIMD128 pre-loop.
# Returns `(list iv-loc end-op bx-loc by-loc off xi-op yi-op thr-op dir-ret)` or nil.
def xa_be_wasm_f64x2_match_dist(blks, bi, le, iv_sym, bm, fx):
    if ((not al_num_eq(al_wrap((le - bi)), 2)) or (iv_sym is None) or (bm is None)):
        return None
    else:
        iv_nm = str(iv_sym)
        iv_loc = fx.get("loc").get(iv_nm)
        iv_slot = fx.get("slots").get(iv_nm)
        b0 = xa_air_v_blk_at(blks, bi)
        b1 = xa_air_v_blk_at(blks, al_wrap((bi + 1)))
        b2 = xa_air_v_blk_at(blks, al_wrap((bi + 2)))
        i0 = xa_air_blk_insts(b0)
        n0 = xa_air_v_ninsts(i0)
        i1 = xa_air_blk_insts(b1)
        n1 = xa_air_v_ninsts(i1)
        i2 = xa_air_blk_insts(b2)
        n2 = xa_air_v_ninsts(i2)
        t0 = xa_air_blk_term(b0)
        t1 = xa_air_blk_term(b1)
        t2 = xa_air_blk_term(b2)
        if ((iv_loc is None) or
            (not (iv_slot is None)) or
            (n0 < 2) or
            (n0 > 3) or
            (not al_num_eq(n1, 8)) or
            (n2 < 1) or
            (n2 > 2) or
            (not (xa_air_blk_params(b1) is None)) or
            (not (xa_air_blk_params(b2) is None)) or
            (not al_equal(str(xa_air_term_op(t0)), "br")) or
            (not al_num_eq(xa_list_len(xa_air_term_args(t0)), 3)) or
            (not al_equal(str(xa_air_term_op(t1)), "br")) or
            (not al_num_eq(xa_list_len(xa_air_term_args(t1)), 3)) or
            (not al_equal(str(xa_air_term_op(t2)), "jump")) or
            (not al_num_eq(xa_list_len(xa_air_term_args(t2)), 1))):
            return None
        else:
            in00 = xa_air_v_inst_at(i0, 0)
            ivb_ok = (
                al_equal(str(xa_air_inst_op(in00)), "l.val.bits") and
                (
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(in00))), sym("var")) and
                    al_equal(str(xa_air_v_op_arg1(nth(0, xa_air_inst_args(in00)))), iv_nm)
                )
            )
            ivb_nm = (str(xa_air_v_dst_name(head(xa_air_inst_dsts(in00)))) if al_truthy(ivb_ok) else "")
            in0c = xa_air_v_inst_at(i0, al_wrap((n0 - 1)))
            end_r = ((
                lambda in01:
                    (
                        lambda eok:
                            (
                                lambda enm:
                                    (
                                        nth(0, xa_air_inst_args(in01))
                                        if (al_truthy(eok) and
                                            al_equal(str(xa_air_inst_op(in0c)), "l.lt") and
                                            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(in0c))), sym("var")) and
                                            al_equal(str(xa_air_v_op_arg1(nth(0, xa_air_inst_args(in0c)))), ivb_nm) and
                                            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(in0c))), sym("var")) and
                                            al_equal(str(xa_air_v_op_arg1(nth(1, xa_air_inst_args(in0c)))), enm))
                                        else None
                                    )
                            )((str(xa_air_v_dst_name(head(xa_air_inst_dsts(in01)))) if al_truthy(eok) else ""))
                    )(al_equal(str(xa_air_inst_op(in01)), "l.val.bits"))
            )(xa_air_v_inst_at(i0, 1)) if al_num_eq(n0, 3) else (nth(1, xa_air_inst_args(in0c)) if (al_equal(str(xa_air_inst_op(in0c)), "l.lt") and
                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(in0c))), sym("var")) and
                al_equal(str(xa_air_v_op_arg1(nth(0, xa_air_inst_args(in0c)))), ivb_nm) and
                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(in0c))), sym("imm-i"))) else None))
            c0_dst = (
                str(xa_air_v_dst_name(head(xa_air_inst_dsts(in0c))))
                if (al_truthy(ivb_ok) and pairp(xa_air_inst_dsts(in0c)))
                else ""
            )
            t0_cond = nth(0, xa_air_term_args(t0))
            cmp0_ok = (
                (
                    al_bool((not (end_r is None))) and
                    (
                        al_eq(xa_air_v_op_tag(t0_cond), sym("var")) and
                        (
                            al_equal(str(xa_air_v_op_arg1(t0_cond)), c0_dst) and
                            al_bool((xa_air_v_op_arg2(nth(1, xa_air_term_args(t0))) is None))
                        )
                    )
                )
                if al_truthy(ivb_ok)
                else None
            )
            end_op = end_r
            b0_thn = str(xa_air_v_op_arg1(nth(1, xa_air_term_args(t0))))
            b1_els = str(xa_air_v_op_arg1(nth(2, xa_air_term_args(t1))))
            b2_tgt = str(xa_air_v_op_arg1(nth(0, xa_air_term_args(t2))))
            tiv32 = fx.get("tiv32")
            ld0 = (
                xa_be_wasm_f64x2_ld_p(xa_air_v_inst_at(i1, 0), ivb_nm, bm, tiv32)
                if al_truthy(cmp0_ok)
                else None
            )
            sub0 = (None if (ld0 is None) else xa_be_wasm_f64x2_sub_p(xa_air_v_inst_at(i1, 1), nth(0, ld0)))
            ld1 = (None if (sub0 is None) else xa_be_wasm_f64x2_ld_p(xa_air_v_inst_at(i1, 2), ivb_nm, bm, tiv32))
            sub1 = (None if (ld1 is None) else xa_be_wasm_f64x2_sub_p(xa_air_v_inst_at(i1, 3), nth(0, ld1)))
            sq0 = (None if (sub1 is None) else xa_be_wasm_f64x2_sq_p(xa_air_v_inst_at(i1, 4), head(sub0)))
            sq1 = (None if (sq0 is None) else xa_be_wasm_f64x2_sq_p(xa_air_v_inst_at(i1, 5), head(sub1)))
            in16 = xa_air_v_inst_at(i1, 6)
            in17 = xa_air_v_inst_at(i1, 7)
            add_ok = (
                al_bool((not (sq1 is None))) and
                (
                    al_equal(str(xa_air_inst_op(in16)), "l.fadd") and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(in16))), sym("var")) and
                        (
                            al_equal(str(xa_air_v_op_arg1(nth(0, xa_air_inst_args(in16)))), sq0) and
                            (
                                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(in16))), sym("var")) and
                                al_equal(str(xa_air_v_op_arg1(nth(1, xa_air_inst_args(in16)))), sq1)
                            )
                        )
                    )
                )
            )
            sum_nm = (str(xa_air_v_dst_name(head(xa_air_inst_dsts(in16)))) if al_truthy(add_ok) else "")
            t1_cond = nth(0, xa_air_term_args(t1))
            fcmp_ok = (
                (
                    al_equal(str(xa_air_inst_op(in17)), "l.fcmp") and
                    (
                        pairp(xa_air_inst_dsts(in17)) and
                        (
                            al_bool(al_num_eq(xa_list_len(xa_air_inst_args(in17)), 3)) and
                            (
                                al_equal(str(xa_air_v_op_arg1(nth(0, xa_air_inst_args(in17)))), "olt") and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(in17))), sym("var")) and
                                    (
                                        al_equal(str(xa_air_v_op_arg1(nth(1, xa_air_inst_args(in17)))), sum_nm) and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(2, xa_air_inst_args(in17))), sym("var")) and
                                            (
                                                al_eq(xa_air_v_op_tag(t1_cond), sym("var")) and
                                                (
                                                    al_equal(str(xa_air_v_op_arg1(t1_cond)), str(xa_air_v_dst_name(head(xa_air_inst_dsts(in17))))) and
                                                    al_bool((xa_air_v_op_arg2(nth(2, xa_air_term_args(t1))) is None))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
                if al_truthy(add_ok)
                else None
            )
            in20 = xa_air_v_inst_at(i2, 0)
            step_ok = (
                al_equal(str(xa_air_inst_op(in20)), "l.add") and
                (
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(in20))), sym("var")) and
                    (
                        al_equal(str(xa_air_v_op_arg1(nth(0, xa_air_inst_args(in20)))), ivb_nm) and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(in20))), sym("imm-i")) and
                            al_bool(al_num_eq(xa_air_v_op_arg1(nth(1, xa_air_inst_args(in20))), 8))
                        )
                    )
                )
            )
            step_add_nm = (
                str(xa_air_v_dst_name(head(xa_air_inst_dsts(in20))))
                if (al_truthy(step_ok) and pairp(xa_air_inst_dsts(in20)))
                else ""
            )
            step_dst = (None if (not al_truthy(step_ok)) else (step_add_nm if al_num_eq(n2, 1) else (
                lambda in21:
                    (
                        str(xa_air_v_dst_name(head(xa_air_inst_dsts(in21))))
                        if (al_equal(str(xa_air_inst_op(in21)), "l.fix.word") and
                            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(in21))), sym("var")) and
                            al_equal(str(xa_air_v_op_arg1(nth(0, xa_air_inst_args(in21)))), step_add_nm) and
                            pairp(xa_air_inst_dsts(in21)))
                        else None
                    )
            )(xa_air_v_inst_at(i2, 1))))
            b2_jargs = xa_air_v_op_arg2(nth(0, xa_air_term_args(t2)))
            b2_ok = (
                xa_be_wasm_f64x2_b2_args_ok_p(xa_air_blk_params(b0), b2_jargs, iv_nm, step_dst)
                if (not (step_dst is None))
                else None
            )
            if (al_truthy(fcmp_ok) and
                al_truthy(b2_ok) and
                al_equal(b0_thn, str(xa_air_blk_name(b1))) and
                al_equal(b1_els, str(xa_air_blk_name(b2))) and
                al_equal(b2_tgt, str(xa_air_blk_name(b0))) and
                al_num_eq(nth(2, ld0), nth(2, ld1)) and
                al_truthy(xa_be_wasm_f64x2_inv_var_p(tail(sub0), iv_nm, i0, n0, i1, n1, i2, n2)) and
                al_truthy(xa_be_wasm_f64x2_inv_var_p(tail(sub1), iv_nm, i0, n0, i1, n1, i2, n2)) and
                al_truthy(xa_be_wasm_f64x2_inv_var_p(nth(2, xa_air_inst_args(in17)), iv_nm, i0, n0, i1, n1, i2, n2)) and
                (al_eq(xa_air_v_op_tag(end_op), sym("imm-i")) or
                    al_truthy(xa_be_wasm_f64x2_inv_var_p(end_op, iv_nm, i0, n0, i1, n1, i2, n2))) and
                (not (fx.get("tv3") is None))):
                hit_nm = str(xa_air_v_op_arg1(nth(1, xa_air_term_args(t1))))
                dir_ret = (
                    (
                        (
                            (
                                (
                                    (
                                        xa_be_wasm_f64x2_ret_iv_blk_p(blks, 0, fx.get("nb"), hit_nm, iv_nm)
                                        if (xa_air_v_op_arg2(nth(1, xa_air_term_args(t1))) is None)
                                        else None
                                    )
                                    if al_equal(fx.get("res"), [126])
                                    else None
                                )
                                if al_num_eq(al_or(fx.get("nat"), lambda: 0), 0)
                                else None
                            )
                            if (not al_truthy(fx.get("has-hnd")))
                            else None
                        )
                        if (not al_truthy(fx.get("cold-wrap")))
                        else None
                    )
                    if (not al_truthy(fx.get("framed")))
                    else None
                )
                return [
                    iv_loc,
                    end_op,
                    nth(1, ld0),
                    nth(1, ld1),
                    nth(2, ld0),
                    tail(sub0),
                    tail(sub1),
                    nth(2, xa_air_inst_args(in17)),
                    dir_ret
                ]
            else:
                return None

# Emit `f64x2.lt(dx*dx + dy*dy, tv2)` for two contiguous f64 lanes at `bx+tiv+off` / `by+tiv+off` using `tmp`.
# local
def xa_be_wasm_f64x2_pair_lt(bx, by, tiv, off, tv0, tv1, tv2, tmp, acc):
    __th_1 = acc
    __th_2 = xa_obj_wasm_local_get(bx, __th_1)
    __th_3 = xa_obj_wasm_local_get(tiv, __th_2)
    __th_4 = xa_obj_wasm_op(106, __th_3)
    __th_5 = xa_obj_wasm_simd(0, __th_4)
    __th_6 = xa_obj_wasm_uleb(3, __th_5)
    __th_7 = xa_obj_wasm_uleb(off, __th_6)
    __th_8 = xa_obj_wasm_local_get(tv0, __th_7)
    __th_9 = xa_obj_wasm_simd(241, __th_8)
    __th_10 = xa_obj_wasm_local_tee(tmp, __th_9)
    __th_11 = xa_obj_wasm_local_get(tmp, __th_10)
    __th_12 = xa_obj_wasm_simd(242, __th_11)
    __th_13 = xa_obj_wasm_local_get(by, __th_12)
    __th_14 = xa_obj_wasm_local_get(tiv, __th_13)
    __th_15 = xa_obj_wasm_op(106, __th_14)
    __th_16 = xa_obj_wasm_simd(0, __th_15)
    __th_17 = xa_obj_wasm_uleb(3, __th_16)
    __th_18 = xa_obj_wasm_uleb(off, __th_17)
    __th_19 = xa_obj_wasm_local_get(tv1, __th_18)
    __th_20 = xa_obj_wasm_simd(241, __th_19)
    __th_21 = xa_obj_wasm_local_tee(tmp, __th_20)
    __th_22 = xa_obj_wasm_local_get(tmp, __th_21)
    __th_23 = xa_obj_wasm_simd(242, __th_22)
    __th_24 = xa_obj_wasm_simd(240, __th_23)
    __th_25 = xa_obj_wasm_local_get(tv2, __th_24)
    return xa_obj_wasm_simd(73, __th_25)

# Emit exact hit-offset exit: `hit = tiv + (((tmsk & 1) == 0) << 3)` -> set `$mvn = 1` + `return`, or `br br-depth`.
# local
def xa_be_wasm_f64x2_hit_exit(tiv, tmsk, dir_ret, br_depth, acc):
    ah = xa_obj_wasm_op(
        106,
        xa_obj_wasm_op(
            116,
            xa_obj_wasm_i32_const(
                3,
                xa_obj_wasm_op(
                    69,
                    xa_obj_wasm_op(
                        113,
                        xa_obj_wasm_i32_const(1, xa_obj_wasm_local_get(tmsk, xa_obj_wasm_local_get(tiv, acc)))
                    )
                )
            )
        )
    )
    if al_truthy(dir_ret):
        return xa_obj_wasm_op(
            15,
            xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), xa_obj_wasm_i32_const(1, xa_obj_wasm_op(173, ah)))
        )
    else:
        return xa_obj_wasm_br(br_depth, xa_obj_wasm_local_set(tiv, ah))

# Emit hoisted v128-local f64x2 SIMD128 2-wide pre-loop with i64x2.bitmask exact hit index for early-exit 2D search.
def xa_be_wasm_emit_f64x2_dist_preloop(m, fx, mc, acc):
    iv_loc = nth(0, m)
    end_op = nth(1, m)
    bx = nth(2, m)
    by = nth(3, m)
    off = nth(4, m)
    xi_op = nth(5, m)
    yi_op = nth(6, m)
    thr_op = nth(7, m)
    dir_ret = nth(8, m)
    tiv = fx.get("tiv32")
    tend = fx.get("ti2")
    tmsk = fx.get("ti")
    tv0 = fx.get("tv0")
    tv1 = fx.get("tv1")
    tv2 = fx.get("tv2")
    tv3 = fx.get("tv3")
    r_end = xa_be_wasm_op(end_op, 126, None, fx, mc, acc)
    g0 = xa_obj_wasm_op(
        88,
        xa_obj_wasm_i64_const(2147483632, xa_obj_wasm_local_tee(fx.get("ta"), head(r_end)))
    )
    g1 = xa_obj_wasm_op(
        113,
        xa_obj_wasm_op(88, xa_obj_wasm_i64_const(2147483632, xa_obj_wasm_local_get(iv_loc, g0)))
    )
    a0 = xa_obj_wasm_if(64, g1)
    a1 = xa_obj_wasm_local_set(tend, xa_obj_wasm_op(167, xa_obj_wasm_local_get(fx.get("ta"), a0)))
    a2 = xa_obj_wasm_local_set(tiv, xa_obj_wasm_op(167, xa_obj_wasm_local_get(iv_loc, a1)))
    a2b = xa_obj_wasm_if(
        64,
        xa_obj_wasm_op(
            77,
            xa_obj_wasm_local_get(
                tend,
                xa_obj_wasm_op(106, xa_obj_wasm_i32_const(16, xa_obj_wasm_local_get(tiv, a2)))
            )
        )
    )
    a2c = xa_obj_wasm_local_set(
        tend,
        xa_obj_wasm_op(107, xa_obj_wasm_i32_const(16, xa_obj_wasm_local_get(tend, a2b)))
    )
    r_xi = xa_be_wasm_op(xi_op, 124, None, fx, tail(r_end), a2c)
    a_xi = xa_obj_wasm_local_set(tv0, xa_obj_wasm_simd(20, head(r_xi)))
    r_yi = xa_be_wasm_op(yi_op, 124, None, fx, tail(r_xi), a_xi)
    a_yi = xa_obj_wasm_local_set(tv1, xa_obj_wasm_simd(20, head(r_yi)))
    r_th = xa_be_wasm_op(thr_op, 124, None, fx, tail(r_yi), a_yi)
    a_th = xa_obj_wasm_local_set(tv2, xa_obj_wasm_simd(20, head(r_th)))
    a3 = xa_obj_wasm_loop(64, xa_obj_wasm_block(64, a_th))
    a4 = xa_obj_wasm_br_if(
        1,
        xa_obj_wasm_op(75, xa_obj_wasm_local_get(tend, xa_obj_wasm_local_get(tiv, a3)))
    )
    a7 = xa_obj_wasm_if(
        64,
        xa_obj_wasm_local_tee(
            tmsk,
            xa_obj_wasm_simd(196, xa_be_wasm_f64x2_pair_lt(bx, by, tiv, off, tv0, tv1, tv2, tv3, a4))
        )
    )
    a8 = xa_obj_wasm_end(xa_be_wasm_f64x2_hit_exit(tiv, tmsk, dir_ret, 2, a7))
    a10 = xa_obj_wasm_end(
        xa_obj_wasm_end(
            xa_obj_wasm_br(
                0,
                xa_obj_wasm_local_set(
                    tiv,
                    xa_obj_wasm_op(106, xa_obj_wasm_i32_const(16, xa_obj_wasm_local_get(tiv, a8)))
                )
            )
        )
    )
    a11 = xa_obj_wasm_end(xa_obj_wasm_end(xa_obj_wasm_local_set(iv_loc, xa_obj_wasm_op(173, xa_obj_wasm_local_get(tiv, a10)))))
    return cons(a11, tail(r_th))

# Emit SIMD128 (when `not ns`) or scalar 4x-unrolled unchecked 64-bit word fill loop for `rt_w1x_fill64`.
# Params: 0=dp, 1=nw, 2=w64, 3=res; Locals: 6=p32 (i32), 7=cnt32 (i32), 8=v (v128 when `not ns`).
# local
def xa_be_wasm_fill64_loop(ns, acc):
    if al_truthy(ns):
        return xa_be_wasm_asm(
            acc,
            lget(7),
            i32(4),
            op(79),
            if_(64),
            xa_obj_wasm_loop(64),
            lget(6),
            lget(2),
            mem(55, 3, 0),
            lget(6),
            lget(2),
            mem(55, 3, 8),
            lget(6),
            lget(2),
            mem(55, 3, 16),
            lget(6),
            lget(2),
            mem(55, 3, 24),
            lget(6),
            i32(32),
            op(106),
            lset(6),
            lget(7),
            i32(4),
            op(107),
            ltee(7),
            i32(4),
            op(79),
            xa_obj_wasm_br_if(0),
            end(),
            end(),
            lget(7),
            if_(64),
            xa_obj_wasm_loop(64),
            lget(6),
            lget(2),
            mem(55, 3, 0),
            lget(6),
            i32(8),
            op(106),
            lset(6),
            lget(7),
            i32(1),
            op(107),
            ltee(7),
            xa_obj_wasm_br_if(0),
            end(),
            end()
        )
    else:
        return xa_be_wasm_asm(
            acc,
            lget(2),
            xa_obj_wasm_simd(18),
            lset(8),
            lget(7),
            i32(4),
            op(79),
            if_(64),
            xa_obj_wasm_loop(64),
            lget(6),
            lget(8),
            xa_r5w_vmem(11, 3, 0),
            lget(6),
            lget(8),
            xa_r5w_vmem(11, 3, 16),
            lget(6),
            i32(32),
            op(106),
            lset(6),
            lget(7),
            i32(4),
            op(107),
            ltee(7),
            i32(4),
            op(79),
            xa_obj_wasm_br_if(0),
            end(),
            end(),
            lget(7),
            i32(2),
            op(79),
            if_(64),
            lget(6),
            lget(8),
            xa_r5w_vmem(11, 3, 0),
            lget(6),
            i32(16),
            op(106),
            lset(6),
            lget(7),
            i32(2),
            op(107),
            lset(7),
            end(),
            lget(7),
            if_(64),
            lget(6),
            lget(2),
            mem(55, 3, 0),
            end()
        )

# Native Wasm32 bulk-memory leaf for `rt_w1x_fill64`: single bounds check, `memory.fill` for 0/-1, and unchecked
# SIMD128 (or scalar under `--wasm-no-simd`) stores for arbitrary 64-bit words.
def xa_be_wasm_fill64_rec(ns):
    body = xa_be_wasm_asm(
        None,
        lget(1),
        i64(0),
        op(87),
        if_(64),
        i32(1),
        gset(xa_be_wasm_g_mvn()),
        lget(3),
        op(15),
        end(),
        lget(1),
        i64(536870911),
        op(86),
        xa_be_wasm_oob_br(),
        lget(1),
        i64(3),
        op(134),
        ltee(4),
        gget(xa_be_wasm_g_memlim()),
        ltee(5),
        op(86),
        xa_be_wasm_oob_br(),
        lget(0),
        i64(4096),
        op(125),
        lget(5),
        lget(4),
        op(125),
        op(86),
        xa_be_wasm_oob_br(),
        lget(2),
        op(80),
        lget(2),
        i64(-1),
        op(81),
        op(114),
        if_(64),
        lget(0),
        op(167),
        lget(2),
        op(167),
        lget(4),
        op(167),
        mfill(),
        i32(1),
        gset(xa_be_wasm_g_mvn()),
        lget(3),
        op(15),
        end(),
        lget(0),
        op(167),
        lset(6),
        lget(1),
        op(167),
        lset(7),
        xa_be_wasm_fill64_loop(ns),
        i32(1),
        gset(xa_be_wasm_g_mvn()),
        lget(3)
    )
    return [
        "rt_w1x_fill64",
        [126, 126, 126, 126],
        [126],
        ([126, 126, 127, 127] if al_truthy(ns) else [126, 126, 127, 127, 123]),
        body
    ]

# Bulk-memory Wasm32 overrides for strbuf/string/GC copy routines (replaces per-16B `__wasm_chk16` SIMD copy ladders
# with single hardware `memory.copy` ops; compatible with default, `--wasm-compact`, and `--wasm-embedded`).
def xa_be_wasm_bulk_rt_overrides():
    return [
        [
            sym("routine"),
            "rt_w1d_strbuf_reserve",
            [[sym("sb"), sym("val")], [sym("extra"), sym("i64")], [sym("unique"), sym("i64")]],
            sym("->"),
            [sym("val"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("w"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 248], 208]
                    ],
                    [sym("progn"), [sym("call"), "rt_w1d_strbuf_err", sym("sb")], [sym("ret"), [None], 0]]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), sym("sb")]]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3]],
                    [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 11]],
                    [sym("need"), sym("i64"), [sym("+"), sym("n"), sym("extra")]]
                ],
                [
                    sym("if"),
                    [sym("u>"), sym("need"), 268435456],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None], 0]]
                ],
                [sym("if"), [sym("=="), sym("extra"), 0], [sym("ret"), sym("sb"), sym("n")]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("unique"), 0],
                        [sym("<="), sym("need"), sym("cap")],
                        [sym("!="), [sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0]
                    ],
                    [sym("ret"), sym("sb"), sym("n")]
                ],
                [
                    sym("let"),
                    [[sym("next"), sym("i64"), sym("cap")]],
                    [
                        sym("while"),
                        [sym("<"), sym("next"), sym("need")],
                        [
                            sym("set!"),
                            sym("next"),
                            [sym("if"), [sym(">"), sym("next"), 134217728], 268435456, [sym("shl"), sym("next"), 1]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("out"), sym("val"), [sym("call"), "rt_w1d_strbuf_alloc", sym("next"), sym("n")]]],
                        [
                            sym("if"),
                            [sym(">"), sym("n"), 0],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("out")], 19]],
                                [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sb")], 19]],
                                sym("n")
                            ]
                        ],
                        [sym("ret"), sym("out"), sym("n")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_copy_long",
            [
                [sym("sb"), sym("val")],
                [sym("src_i"), sym("i64")],
                [sym("dst_i"), sym("i64")],
                [sym("count"), sym("i64")],
                [sym("new_n"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("memcpy"), [sym("i64->ptr"), sym("dst_i")], [sym("i64->ptr"), sym("src_i")], sym("count")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("sb")]], 3, sym("new_n")],
            [sym("ret"), sym("sb")]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_to_str_slow",
            [[sym("sb"), sym("val")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
            [
                sym("let"),
                [[sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("n")]]],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("out")], 14]],
                    [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sb")], 19]],
                    sym("n")
                ],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_str_fill_long",
            [[sym("dst"), sym("i64")], [sym("src_i"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("dst"), 16]],
                [sym("i64->ptr"), sym("src_i")],
                sym("n")
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("dst"), 2]]]
        ],
        [
            sym("routine"),
            "rt_w1s_gc_copy_2gen",
            [
                [sym("v"), sym("i64")],
                [sym("ns"), sym("i64")],
                [sym("ne"), sym("i64")],
                [sym("os"), sym("i64")],
                [sym("oe"), sym("i64")],
                [sym("to_slot"), sym("i64")],
                [sym("is_maj"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tg"), sym("i64"), [sym("and"), sym("v"), 7]]],
                [sym("if"), [sym("u>="), [sym("-"), sym("tg"), 1], 6], [sym("ret"), sym("v")]],
                [
                    sym("let*"),
                    [
                        [sym("obj"), sym("i64"), [sym("-"), sym("v"), sym("tg")]],
                        [
                            sym("nsz"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("ns"), 0], [sym("u>"), sym("ne"), sym("ns")]],
                                [sym("-"), sym("ne"), sym("ns")],
                                0
                            ]
                        ],
                        [
                            sym("osz"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("is_maj"), 0],
                                    [sym("!="), sym("os"), 0],
                                    [sym("u>"), sym("oe"), sym("os")]
                                ],
                                [sym("-"), sym("oe"), sym("os")],
                                0
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("not"),
                            [
                                sym("or"),
                                [sym("u<"), [sym("-"), sym("obj"), sym("os")], sym("osz")],
                                [sym("u<"), [sym("-"), sym("obj"), sym("ns")], sym("nsz")]
                            ]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("or"), [sym("=="), sym("tg"), 2], [sym("=="), sym("tg"), 5]],
                                    [sym("or"), [sym("!="), sym("is_maj"), 0], [sym("=="), sym("os"), 0]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("!="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69648]], 0],
                                        0
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("!="), [sym("and"), sym("hdr"), 4], 0],
                                                [sym("=="), [sym("and"), sym("hdr"), 248], 144]
                                            ],
                                            [sym("call-void"), "rt_w1s_sbin_mark", [sym("-"), sym("obj"), 16]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), sym("v")]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("hdr"), 1], 0],
                            [sym("ret"), [sym("or"), [sym("-"), sym("hdr"), 1], sym("tg")]]
                        ],
                        [
                            sym("let"),
                            [[sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]]],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("is_maj"), 0], [sym("u>="), sym("totb"), 262144]],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("lv"),
                                            sym("i64"),
                                            [sym("call"), "rt_w1s_los_try_promote", sym("obj"), sym("hdr"), sym("tg"), 1]
                                        ]
                                    ],
                                    [sym("if"), [sym("!="), sym("lv"), 0], [sym("ret"), sym("lv")]]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("dst"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("to_slot")], 0]],
                                    [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("obj")]],
                                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("to_slot")],
                                    0,
                                    [sym("+"), sym("dst"), sym("totb")]
                                ],
                                [sym("store"), sym("i64"), sym("dp"), 0, sym("hdr")],
                                [
                                    sym("if"),
                                    [sym("=="), sym("totb"), 24],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), sym("dp"), 8, [sym("load"), sym("i64"), sym("op"), 8]],
                                        [sym("store"), sym("i64"), sym("dp"), 16, [sym("load"), sym("i64"), sym("op"), 16]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("totb"), 16],
                                        [sym("store"), sym("i64"), sym("dp"), 8, [sym("load"), sym("i64"), sym("op"), 8]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("totb"), 32],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), sym("dp"), 8, [sym("load"), sym("i64"), sym("op"), 8]],
                                                [sym("store"), sym("i64"), sym("dp"), 16, [sym("load"), sym("i64"), sym("op"), 16]],
                                                [sym("store"), sym("i64"), sym("dp"), 24, [sym("load"), sym("i64"), sym("op"), 24]]
                                            ],
                                            [
                                                sym("memcpy"),
                                                [sym("i64->ptr"), [sym("+"), sym("dst"), 8]],
                                                [sym("i64->ptr"), [sym("+"), sym("obj"), 8]],
                                                [sym("-"), sym("totb"), 8]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("store"), sym("i64"), sym("op"), 0, [sym("or"), sym("dst"), 1]],
                                [sym("ret"), [sym("or"), sym("dst"), sym("tg")]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Checked Wasm32 no-HW fallback for x86-64-only R5 filter modes 13..17 (inflate/jpeg_emit/jpeg_enc_row/jpeg_dec/vp8l_dec).
# Preserves tag/bounds validation, sandbox fuel, copy-on-write aliasing, and status-zeroing without pulling x86-64 routines.
# local
def xa_be_wasm_r5_noop_ext_routine():
    return [
        sym("routine"),
        "rt_w1r5_wasm_noop_ext",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            [
                sym("let"),
                [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7]]],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7],
                        0
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("val->i64"), sym("doff_v")],
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("roff_v")],
                                    [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3]],
                        [
                            sym("rhdr"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("rtg"), 5],
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248],
                                0
                            ]
                        ],
                        [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                        [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                        [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("flt"), 15],
                        [sym("if"), [sym("!="), sym("rhdr"), 248], [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("rw")]],
                        [
                            sym("if"),
                            [sym("=="), sym("flt"), 14],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("rhdr"), 248], [sym("!="), sym("rhdr"), 184]],
                                [sym("tailcall"), "rt_err_type_val"]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("flt"), 17],
                                [sym("if"), [sym("!="), sym("rtg"), 2], [sym("tailcall"), "rt_err_type_val"]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("rtg"), 2], [sym("!="), sym("rhdr"), 248]],
                                    [sym("tailcall"), "rt_err_type_val"]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("flt"), 13],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("u>"), sym("doff"), sym("dlen")],
                                [sym("u<"), [sym("-"), sym("dlen"), sym("doff")], 40]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("flt"), 14], [sym("=="), sym("flt"), 15]],
                            [sym("if"), [sym("<"), sym("dlen"), 64], [sym("tailcall"), "rt_prim_oob_val"]],
                            [
                                sym("if"),
                                [sym("=="), sym("flt"), 16],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("u>"), sym("poff"), sym("dlen")],
                                        [sym("u<"), [sym("-"), sym("dlen"), sym("poff")], 64]
                                    ],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("u>"), sym("doff"), sym("dlen")],
                                        [sym("u<"), [sym("-"), sym("dlen"), sym("doff")], 80]
                                    ],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("sb"), 2], [sym("call-void"), "rt_w1d_sb_charge", 1]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("in_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("affine"), 0],
                                        [sym("!="), sym("sb"), 2],
                                        [sym("!="), sym("dw"), sym("pw")],
                                        [sym("or"), [sym("!="), sym("rtg"), 5], [sym("!="), sym("dw"), sym("rw")]],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("out"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            [sym("dp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("out")], 11]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("flt"), 13],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 32], 0],
                            [
                                sym("if"),
                                [sym("=="), sym("flt"), 14],
                                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56, [sym("trunc"), sym("i32"), 0]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("flt"), 15],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 56, [sym("trunc"), sym("i32"), 0]],
                                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("dp")], 60, [sym("trunc"), sym("i32"), 0]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("flt"), 16],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("poff"), 48], 0],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("poff"), 56], 0]
                                        ],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], [sym("+"), sym("doff"), 72], 0]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Wasm32 override for `rt_w1r5_png_unfilter` routing x86-64-only modes 13..17 to `rt_w1r5_wasm_noop_ext` so decode-only
# Wasm32 builds never retain `rt_w1r5_jpeg_enc_row_ext` or other dead x86-64-only AVX2/SWAR helpers.
def xa_be_wasm_r5_png_overrides():
    return [
        xa_be_wasm_r5_noop_ext_routine(),
        [
            sym("routine"),
            "rt_w1r5_png_unfilter",
            [
                [sym("flt_v"), sym("val")],
                [sym("bpp_v"), sym("val")],
                [sym("dst"), sym("val")],
                [sym("doff_v"), sym("val")],
                [sym("raw"), sym("val")],
                [sym("roff_v"), sym("val")],
                [sym("prev"), sym("val")],
                [sym("poff_v"), sym("val")],
                [sym("rb_v"), sym("val")],
                [sym("affine"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("flt_v")], 7], 0],
                    [sym("u>"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3], 6]
                ],
                [
                    sym("let"),
                    [[sym("f0"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3]]],
                    [
                        sym("if"),
                        [sym("and"), [sym(">="), sym("f0"), 13], [sym("<="), sym("f0"), 17]],
                        [
                            sym("tailcall"),
                            "rt_w1r5_wasm_noop_ext",
                            sym("flt_v"),
                            sym("bpp_v"),
                            sym("dst"),
                            sym("doff_v"),
                            sym("raw"),
                            sym("roff_v"),
                            sym("prev"),
                            sym("poff_v"),
                            sym("rb_v"),
                            sym("affine")
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("f0"), 18],
                            [
                                sym("tailcall"),
                                "rt_w1r5_vp8l_xform_u8_ext",
                                sym("flt_v"),
                                sym("bpp_v"),
                                sym("dst"),
                                sym("doff_v"),
                                sym("raw"),
                                sym("roff_v"),
                                sym("prev"),
                                sym("poff_v"),
                                sym("rb_v"),
                                sym("affine")
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("f0"), 19],
                                [
                                    sym("tailcall"),
                                    "rt_w1r5_jpeg_prog_ext",
                                    sym("flt_v"),
                                    sym("bpp_v"),
                                    sym("dst"),
                                    sym("doff_v"),
                                    sym("raw"),
                                    sym("roff_v"),
                                    sym("prev"),
                                    sym("poff_v"),
                                    sym("rb_v"),
                                    sym("affine")
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("f0"), 20],
                                    [
                                        sym("tailcall"),
                                        "rt_w1r5_vp8_ext",
                                        sym("flt_v"),
                                        sym("bpp_v"),
                                        sym("dst"),
                                        sym("doff_v"),
                                        sym("raw"),
                                        sym("roff_v"),
                                        sym("prev"),
                                        sym("poff_v"),
                                        sym("rb_v"),
                                        sym("affine")
                                    ],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym(">="), sym("f0"), 9], [sym("<="), sym("f0"), 11]],
                                        [
                                            sym("tailcall"),
                                            "rt_w1r5_color_ext",
                                            sym("flt_v"),
                                            sym("bpp_v"),
                                            sym("dst"),
                                            sym("doff_v"),
                                            sym("raw"),
                                            sym("roff_v"),
                                            sym("prev"),
                                            sym("poff_v"),
                                            sym("rb_v"),
                                            sym("affine")
                                        ],
                                        [
                                            sym("tailcall"),
                                            "rt_w1r5_media_ext",
                                            sym("flt_v"),
                                            sym("bpp_v"),
                                            sym("dst"),
                                            sym("doff_v"),
                                            sym("raw"),
                                            sym("roff_v"),
                                            sym("prev"),
                                            sym("poff_v"),
                                            sym("rb_v"),
                                            sym("affine")
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let"),
                [
                    [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                    [sym("rw"), sym("i64"), [sym("val->i64"), sym("raw")]],
                    [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("dw"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("pw"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 248]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
                ],
                [
                    sym("let"),
                    [[sym("rtg"), sym("i64"), [sym("and"), sym("rw"), 7]]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("rtg"), 2],
                            [
                                sym("or"),
                                [sym("!="), sym("rtg"), 5],
                                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 248]
                            ]
                        ],
                        [sym("tailcall"), "rt_err_type_val"]
                    ],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7],
                            0
                        ],
                        [sym("tailcall"), "rt_w1d_err_not_num_val"]
                    ],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("doff_v")],
                                    [
                                        sym("or"),
                                        [sym("val->i64"), sym("roff_v")],
                                        [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                                    ]
                                ],
                                7
                            ],
                            0
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3]],
                            [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                            [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                            [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                            [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                            [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]],
                            [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                            [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]],
                            [
                                sym("rlen"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("rtg"), 2],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 6],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]
                                ]
                            ],
                            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                            [
                                sym("bpp_ok"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("=="), sym("bpp"), 1],
                                        [sym("=="), sym("bpp"), 2],
                                        [sym("=="), sym("bpp"), 3],
                                        [sym("=="), sym("bpp"), 4],
                                        [sym("=="), sym("bpp"), 6],
                                        [sym("=="), sym("bpp"), 8]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("uprev"),
                                sym("i64"),
                                [sym("if"), [sym("and"), [sym(">="), sym("flt"), 2], [sym("<="), sym("flt"), 4]], 1, 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("u>"), sym("flt"), 6],
                                [sym("=="), sym("bpp_ok"), 0],
                                [sym("u>"), sym("doff"), sym("dlen")],
                                [sym("u>"), sym("rb"), [sym("-"), sym("dlen"), sym("doff")]],
                                [sym("u>"), sym("roff"), sym("rlen")],
                                [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
                                [sym("u>"), sym("poff"), sym("plen")],
                                [
                                    sym("and"),
                                    [sym("!="), sym("uprev"), 0],
                                    [sym("u>"), sym("rb"), [sym("-"), sym("plen"), sym("poff")]]
                                ]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [sym("if"), [sym("=="), sym("rb"), 0], [sym("ret"), sym("dst")]],
                        [
                            sym("if"),
                            [sym("=="), sym("sb"), 2],
                            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("rb"), 5]]]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("p_ov"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("uprev"), 0],
                                            [sym("=="), sym("dw"), sym("pw")],
                                            [
                                                sym("or"),
                                                [
                                                    sym("and"),
                                                    [sym("u<"), sym("poff"), sym("doff")],
                                                    [sym("u<"), [sym("-"), sym("doff"), sym("poff")], sym("rb")]
                                                ],
                                                [
                                                    sym("and"),
                                                    [sym("u<="), sym("doff"), sym("poff")],
                                                    [sym("u<"), [sym("-"), sym("poff"), sym("doff")], sym("rb")]
                                                ]
                                            ]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    sym("r_bwd"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("=="), sym("rtg"), 5],
                                            [sym("=="), sym("dw"), sym("rw")],
                                            [sym("u<"), sym("roff"), sym("doff")],
                                            [sym("u<"), [sym("-"), sym("doff"), sym("roff")], sym("rb")]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    sym("in_p"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("affine"), 0],
                                            [sym("!="), sym("sb"), 2],
                                            [sym("=="), sym("p_ov"), 0],
                                            [sym("=="), sym("r_bwd"), 0],
                                            [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    sym("out"),
                                    sym("val"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("in_p"), 0],
                                        sym("dst"),
                                        [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                    ]
                                ],
                                [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                                [
                                    sym("rp"),
                                    sym("i64"),
                                    [
                                        sym("+"),
                                        [sym("+"), [sym("val->i64"), sym("raw")], [sym("if"), [sym("=="), sym("rtg"), 2], 14, 11]],
                                        sym("roff")
                                    ]
                                ],
                                [sym("pp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("prev")], 11], sym("poff")]],
                                [sym("done"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("flt"), 0],
                                [
                                    sym("if"),
                                    [sym("=="), sym("dp"), sym("rp")],
                                    [sym("set!"), sym("done"), sym("rb")],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("!="), [sym("val->i64"), sym("out")], [sym("val->i64"), sym("raw")]],
                                            [sym("u<="), [sym("+"), sym("doff"), sym("rb")], sym("roff")],
                                            [sym("u<="), [sym("+"), sym("roff"), sym("rb")], sym("doff")]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("rp")], sym("rb")],
                                            [sym("set!"), sym("done"), sym("rb")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("disj"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [
                                                    sym("or"),
                                                    [sym("=="), sym("rtg"), 2],
                                                    [sym("!="), [sym("val->i64"), sym("out")], [sym("val->i64"), sym("raw")]],
                                                    [sym("u<="), [sym("+"), sym("doff"), sym("rb")], sym("roff")],
                                                    [sym("u<="), [sym("+"), sym("roff"), sym("rb")], sym("doff")]
                                                ],
                                                4096,
                                                0
                                            ]
                                        ],
                                        [
                                            sym("fb"),
                                            sym("i64"),
                                            [sym("or"), sym("flt"), [sym("or"), [sym("shl"), sym("bpp"), 4], sym("disj")]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("hd"),
                                                    sym("i64"),
                                                    [
                                                        sym("call"),
                                                        "rt_r5_png_unfilter_hw",
                                                        [sym("or"), sym("fb"), 256],
                                                        sym("dp"),
                                                        sym("rp"),
                                                        sym("pp"),
                                                        sym("rb")
                                                    ]
                                                ]
                                            ],
                                            [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("done"), sym("rb")],
                                [
                                    sym("call-void"),
                                    "rt_w1r5_png_unfilter_sw",
                                    sym("flt"),
                                    sym("bpp"),
                                    sym("dp"),
                                    sym("rp"),
                                    sym("pp"),
                                    sym("rb"),
                                    sym("done")
                                ]
                            ],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Map Wasm valtype byte to canonical declaration group rank (`i64` first so hottest 64-bit locals take `np+0..`).
# local
def xa_be_wasm_rf_vt_rank(vt):
    if al_num_eq(vt, 126):
        return 0
    elif al_num_eq(vt, 127):
        return 1
    elif al_num_eq(vt, 124):
        return 2
    elif al_num_eq(vt, 125):
        return 3
    else:
        return 4

# Scan forward `(loc/call/dbg/byte)` stream counting loop-weighted (`8x` inside `loop`) accesses per local.
# local
def xa_be_wasm_rf_count(xs, cstk, ldepth, m):
    if (xs is None):
        return m
    else:
        x = head(xs)
        if pairp(x):
            if al_eq(head(x), sym("loc")):
                v = nth(2, x)
                w = (8 if (ldepth > 0) else 1)
                cur = m.get(v)
                nv = al_wrap(((0 if (cur is None) else cur) + w))
                return xa_be_wasm_rf_count(tail(xs), cstk, ldepth, map_put(m, v, (500000 if (nv > 500000) else nv)))
            else:
                return xa_be_wasm_rf_count(tail(xs), cstk, ldepth, m)
        else:
            cp = xa_obj_wasm_pp_copy_imm(x, tail(xs), None)
            cstk2 = (cons(True, cstk) if al_num_eq(x, 3) else (cons(None, cstk) if (al_num_eq(x, 2) or al_num_eq(x, 4) or al_num_eq(x, 6)) else ((tail(cstk) if pairp(cstk) else None) if (al_num_eq(x, 11) or al_num_eq(x, 24)) else cstk)))
            ld2 = (al_wrap((ldepth + 1)) if al_num_eq(x, 3) else (al_wrap((ldepth - 1)) if ((al_num_eq(x, 11) or al_num_eq(x, 24)) and pairp(cstk) and al_truthy(head(cstk))) else ldepth))
            return xa_be_wasm_rf_count(head(cp), cstk2, ld2, m)

# Build `(sort-key . (neg-w idx vt))` entries for used locals sorted by descending loop-weighted frequency.
# local
def xa_be_wasm_rf_ents(ls, i, cnt, acc):
    if (ls is None):
        return reverse(acc)
    else:
        w = cnt.get(i)
        return xa_be_wasm_rf_ents(tail(ls), al_wrap((i + 1)), cnt, (acc if (w is None) else cons([al_wrap((0 - w)), i, head(ls)], acc)))

# Re-key `(neg-w idx vt)` entries by `(vt-rank * 1000000 - w) * 65536 + idx` for grouped descending-frequency ordering.
# local
def xa_be_wasm_rf_bytype(es, acc):
    if (es is None):
        return reverse(acc)
    else:
        e = head(es)
        nw = nth(0, e)
        idx = nth(1, e)
        vt = nth(2, e)
        k = al_wrap((al_wrap((al_wrap((al_wrap((xa_be_wasm_rf_vt_rank(vt) * 1000000)) + nw)) * 65536)) + idx))
        return xa_be_wasm_rf_bytype(tail(es), cons(cons(k, e), acc))

# Loop-weighted frequency-sorted local relocalizer: top `128 - np` locals in 1-byte ULEB128 indices, `i64` first,
# descending frequency within each valtype run for both raw LEB128 savings and cross-function gzip LZ77 uniformity.
def xa_be_wasm_relocal_freq(rev, np, locals):
    cnt = xa_be_wasm_rf_count(reverse(rev), None, 0, {})
    es = xa_air_ra_sort_car(xa_be_wasm_rf_ents(locals, np, cnt, None))
    sp = xa_obj_wasm_pp_split(es, al_wrap((128 - np)), None)
    hot = xa_air_ra_sort_car(xa_be_wasm_rf_bytype(head(sp), None))
    cold = xa_air_ra_sort_car(xa_be_wasm_rf_bytype(tail(sp), None))
    a1 = xa_obj_wasm_pp_lassign(hot, np, None, {})
    a2 = xa_obj_wasm_pp_lassign(cold, al_wrap((np + xa_obj_wasm_len(hot))), head(a1), tail(a1))
    return cons(reverse(head(a2)), tail(a2))

# Tokenize resolved forward Wasm byte stream `xs` into a list of single-instruction token lists (or nil if EH ops exist).
# local
def xa_be_wasm_hs_tok(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(head(xs)):
        return xa_be_wasm_hs_tok(tail(xs), cons([head(xs)], acc))
    else:
        op = head(xs)
        if (al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 9) or
            al_num_eq(op, 24) or
            al_num_eq(op, 25)):
            return None
        else:
            cp = xa_obj_wasm_pp_copy_imm(op, tail(xs), [op])
            return xa_be_wasm_hs_tok(head(cp), cons(reverse(tail(cp)), acc))

# True when instruction `ins` is a pure 0-arity push (`local.get`, `global.get`, or scalar `*.const`).
# local
def xa_be_wasm_hs_push_p(ins):
    return (
        (
            (
                lambda op:
                    (
                        al_bool(al_num_eq(op, 32)) or
                        (al_bool(al_num_eq(op, 35)) or (al_bool((op >= 65)) and al_bool((op <= 68))))
                    )
            )(head(ins))
            if (not pairp(head(ins)))
            else None
        )
        if pairp(ins)
        else None
    )

# True when instruction `ins` is `local.set D` (`33 ...`).
# local
def xa_be_wasm_hs_set_p(ins):
    return (pairp(ins) and (al_bool((not pairp(head(ins)))) and al_bool(al_num_eq(head(ins), 33))))

# True when instruction `ins` is an unconditional control transfer (`unreachable`/`br`/`br_table`/`return`/`return_call*`).
# local
def xa_be_wasm_hs_uncond_p(ins):
    return (
        (
            (
                lambda op:
                    (
                        al_bool(al_num_eq(op, 0)) or
                        (
                            al_bool(al_num_eq(op, 12)) or
                            (
                                al_bool(al_num_eq(op, 14)) or
                                (al_bool(al_num_eq(op, 15)) or (al_bool(al_num_eq(op, 18)) or al_bool(al_num_eq(op, 19))))
                            )
                        )
                    )
            )(head(ins))
            if (not pairp(head(ins)))
            else None
        )
        if pairp(ins)
        else None
    )

# True when every index in `ends` has a matching `(push; local.set D)` pair at offset `-2*k` equal to `p-ref`/`s-ref`.
# local
def xa_be_wasm_hs_all_eq_p(iv, ends, start, k, p_ref, s_ref, touched):
    if (ends is None):
        return True
    else:
        e = al_wrap((head(ends) - al_wrap((2 * k))))
        p = al_wrap((e - 1))
        if ((p > start) and
            (touched.get(e) is None) and
            (touched.get(p) is None) and
            al_equal(al_vec_ref(iv, e), s_ref) and
            al_equal(al_vec_ref(iv, p), p_ref)):
            return xa_be_wasm_hs_all_eq_p(iv, tail(ends), start, k, p_ref, s_ref, touched)
        else:
            return None

# Count maximal number of matching trailing `(push; local.set D)` copy units across `ends`, returning `(cnt . rev-units)`.
# local
def xa_be_wasm_hs_match_suf(iv, ends, start, k, touched, acc):
    e0 = al_wrap((head(ends) - al_wrap((2 * k))))
    p0 = al_wrap((e0 - 1))
    if (not ((p0 > start) and (touched.get(e0) is None) and (touched.get(p0) is None))):
        return cons(k, acc)
    else:
        s_ref = al_vec_ref(iv, e0)
        p_ref = al_vec_ref(iv, p0)
        if (al_truthy(xa_be_wasm_hs_set_p(s_ref)) and
            al_truthy(xa_be_wasm_hs_push_p(p_ref)) and
            al_truthy(xa_be_wasm_hs_all_eq_p(iv, tail(ends), start, k, p_ref, s_ref, touched))):
            return xa_be_wasm_hs_match_suf(iv, ends, start, al_wrap((k + 1)), touched, cons(p_ref, cons(s_ref, acc)))
        else:
            return cons(k, acc)

# Mark deleted indices `[e - 2*m + 1 .. e]` for every `e` in `ends` into `del-m` and `touched`.
# local
def xa_be_wasm_hs_mark_one(e, rem, del_m, touched):
    if (rem <= 0):
        return cons(del_m, touched)
    else:
        return xa_be_wasm_hs_mark_one(al_wrap((e - 1)), al_wrap((rem - 1)), map_put(del_m, e, True), map_put(touched, e, True))

# Mark all `m` hoisted copy units across every exit index in `ends`.
# local
def xa_be_wasm_hs_mark_ends(ends, nins, del_m, touched):
    if (ends is None):
        return cons(del_m, touched)
    else:
        r = xa_be_wasm_hs_mark_one(head(ends), nins, del_m, touched)
        return xa_be_wasm_hs_mark_ends(tail(ends), nins, head(r), tail(r))

# Update stack frame at depth `d`: when `is-br` add `pos` to `br-list`, else mark `has-brif = t`.
# local
def xa_be_wasm_hs_stk_mark(stk, d, pos, is_br, prev):
    if (stk is None):
        return xa_rev_prepend(prev, stk)
    elif al_num_eq(d, 0):
        f = head(stk)
        f2 = (
            [nth(0, f), nth(1, f), nth(2, f), cons(pos, nth(3, f)), nth(4, f), nth(5, f)]
            if al_truthy(is_br)
            else [nth(0, f), nth(1, f), nth(2, f), nth(3, f), True, nth(5, f)]
        )
        return xa_rev_prepend(prev, cons(f2, tail(stk)))
    else:
        return xa_be_wasm_hs_stk_mark(tail(stk), al_wrap((d - 1)), pos, is_br, cons(head(stk), prev))

# Mark all `rem` target depths of a `br_table` instruction on `stk` as `has-brif = t`.
# local
def xa_be_wasm_hs_mark_brt(bs, rem, stk):
    if (rem <= 0):
        return stk
    else:
        r = xa_obj_wasm_pp_uleb(bs, 0, 1)
        return xa_be_wasm_hs_mark_brt(tail(r), al_wrap((rem - 1)), xa_be_wasm_hs_stk_mark(stk, head(r), 0, None, None))

# Map branch positions `bs` to their immediately preceding instruction indices `(b - 1)`.
# local
def xa_be_wasm_hs_br_prevs(bs, acc):
    if (bs is None):
        return acc
    else:
        return xa_be_wasm_hs_br_prevs(tail(bs), cons(al_wrap((head(bs) - 1)), acc))

# Try hoisting common trailing `(push; local.set D)` units out of closed frame `fr` at `end-idx`.
# local
def xa_be_wasm_hs_try_end(iv, fr, end_idx, del_m, ins_m, touched):
    kind = nth(0, fr)
    bt = nth(1, fr)
    st = nth(2, fr)
    brs = nth(3, fr)
    bad = nth(4, fr)
    el = nth(5, fr)
    ends = (None if (al_truthy(bad) or (not (touched.get(end_idx) is None)) or (not al_num_eq(bt, 64))) else ((
        lambda ft_ok:
            xa_be_wasm_hs_br_prevs(brs, ([al_wrap((end_idx - 1))] if al_truthy(ft_ok) else None))
    )((
            al_bool((al_wrap((end_idx - 1)) > st)) and
            al_bool((not al_truthy(xa_be_wasm_hs_uncond_p(al_vec_ref(iv, al_wrap((end_idx - 1)))))))
        )) if (al_num_eq(kind, 2) and pairp(brs)) else ([al_wrap((el - 1)), al_wrap((end_idx - 1))] if (al_num_eq(kind, 4) and
        (brs is None) and
        (el > st) and
        (al_wrap((el - 1)) > st) and
        (al_wrap((end_idx - 1)) > el) and
        (not al_truthy(xa_be_wasm_hs_uncond_p(al_vec_ref(iv, al_wrap((el - 1)))))) and
        (not al_truthy(xa_be_wasm_hs_uncond_p(al_vec_ref(iv, al_wrap((end_idx - 1))))))) else None)))
    if ((ends is None) or (tail(ends) is None)):
        return [del_m, ins_m, touched, None]
    else:
        m = xa_be_wasm_hs_match_suf(iv, ends, st, 0, touched, None)
        cnt = head(m)
        if (cnt <= 0):
            return [del_m, ins_m, touched, None]
        else:
            mk = xa_be_wasm_hs_mark_ends(ends, al_wrap((2 * cnt)), del_m, map_put(touched, end_idx, True))
            return [head(mk), map_put(ins_m, end_idx, tail(m)), tail(mk), True]

# Forward structured scan over instruction vector `iv[i..n)` collecting common-suffix hoists.
# local
def xa_be_wasm_hs_scan(iv, i, n, stk, del_m, ins_m, touched, chg):
    if (i >= n):
        return [del_m, ins_m, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = (-1 if pairp(head(ins)) else head(ins))
        if (al_num_eq(op, 2) or al_num_eq(op, 3) or al_num_eq(op, 4)):
            bt = (head(tail(ins)) if pairp(tail(ins)) else 0)
            return xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, cons([op, bt, i, None, None, -1], stk), del_m, ins_m, touched, chg)
        elif (al_num_eq(op, 5) and pairp(stk)):
            f = head(stk)
            f2 = [nth(0, f), nth(1, f), nth(2, f), nth(3, f), nth(4, f), i]
            return xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, cons(f2, tail(stk)), del_m, ins_m, touched, chg)
        elif al_num_eq(op, 12):
            d = head(xa_obj_wasm_pp_uleb(tail(ins), 0, 1))
            return xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, xa_be_wasm_hs_stk_mark(stk, d, i, True, None), del_m, ins_m, touched, chg)
        elif al_num_eq(op, 13):
            d = head(xa_obj_wasm_pp_uleb(tail(ins), 0, 1))
            return xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, xa_be_wasm_hs_stk_mark(stk, d, i, None, None), del_m, ins_m, touched, chg)
        elif al_num_eq(op, 14):
            rn = xa_obj_wasm_pp_uleb(tail(ins), 0, 1)
            stk2 = xa_be_wasm_hs_mark_brt(tail(rn), al_wrap((head(rn) + 1)), stk)
            return xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, stk2, del_m, ins_m, touched, chg)
        elif (al_num_eq(op, 11) and pairp(stk)):
            r = xa_be_wasm_hs_try_end(iv, head(stk), i, del_m, ins_m, touched)
            return xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, tail(stk), nth(0, r), nth(1, r), nth(2, r), (chg if al_truthy(chg) else nth(3, r)))
        else:
            return xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, stk, del_m, ins_m, touched, chg)

# Flatten a list of single-instruction token lists onto reversed accumulator `acc`.
# local
def xa_be_wasm_hs_emit_list(insns, acc):
    if (insns is None):
        return acc
    else:
        return xa_be_wasm_hs_emit_list(tail(insns), xa_rev_prepend(head(insns), acc))

# Rebuild flat forward byte stream from `iv[i..n)` applying `del-m` deletions and `ins-m` post-`end` insertions.
# local
def xa_be_wasm_hs_rebuild(iv, i, n, del_m, ins_m, acc):
    if (i >= n):
        return reverse(acc)
    else:
        a1 = (acc if (not (del_m.get(i) is None)) else xa_rev_prepend(al_vec_ref(iv, i), acc))
        ex = ins_m.get(i)
        a2 = (a1 if (ex is None) else xa_be_wasm_hs_emit_list(ex, a1))
        return xa_be_wasm_hs_rebuild(iv, al_wrap((i + 1)), n, del_m, ins_m, a2)

# Run up to `fuel` passes of `block 64` & `if 64 .. else .. end` common-suffix `(push; local.set)` hoisting.
# local
def xa_be_wasm_hoist_blk_suf_fix(xs, fuel):
    if (fuel <= 0):
        return xs
    else:
        toks = xa_be_wasm_hs_tok(xs, None)
        if (toks is None):
            return xs
        else:
            iv = xa_air_list_to_vec(toks)
            n = al_len(iv)
            sc = xa_be_wasm_hs_scan(iv, 0, n, None, {}, {}, {}, None)
            if (not al_truthy(nth(2, sc))):
                return xs
            else:
                return xa_be_wasm_hoist_blk_suf_fix(xa_be_wasm_hs_rebuild(iv, 0, n, nth(0, sc), nth(1, sc), None), al_wrap((fuel - 1)))

# Hoist identical trailing `(push; local.set D)` edge copies out of `block 64` and `if 64 .. else .. end` frames.
def xa_be_wasm_hoist_blk_suf(xs):
    return xa_be_wasm_hoist_blk_suf_fix(xs, 2)

# Body of multi-value 2-slot shadow-stack reload `__wasm_r{a}{b}` `() -> (i64, i64)`.
def xa_be_wasm_rslot2_body(a, b):
    return [
        None,
        xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * a))),
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * b)))
        )
    ]

# Body of multi-value 3-slot shadow-stack reload `__wasm_r012` `() -> (i64, i64, i64)`.
def xa_be_wasm_rslot3_body(a, b, c):
    return [
        None,
        xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * a))),
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * b))),
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * c)))
        )
    ]

# Body of 2-slot shadow-stack spill `__wasm_w{a}{b}` `(i64, i64) -> ()`.
def xa_be_wasm_wslot2_body(a, b):
    return [
        None,
        xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_tsb()),
            lget(0),
            mem(55, 3, al_wrap((8 * a))),
            gget(xa_be_wasm_g_tsb()),
            lget(1),
            mem(55, 3, al_wrap((8 * b)))
        )
    ]

# Body of 3-slot shadow-stack spill `__wasm_w012` `(i64, i64, i64) -> ()`.
def xa_be_wasm_wslot3_body(a, b, c):
    return [
        None,
        xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_tsb()),
            lget(0),
            mem(55, 3, al_wrap((8 * a))),
            gget(xa_be_wasm_g_tsb()),
            lget(1),
            mem(55, 3, al_wrap((8 * b))),
            gget(xa_be_wasm_g_tsb()),
            lget(2),
            mem(55, 3, al_wrap((8 * c)))
        )
    ]

# Register paired reload/spill stub targets into `stub-m` when `--wasm-compact` is active.
def xa_be_wasm_stub_peep_map_ext(mc, m):
    if (not al_truthy(xa_be_wasm_o(mc, "compact"))):
        return m
    else:
        r0 = xa_be_wasm_fn_info("__wasm_r0", mc)
        r1 = xa_be_wasm_fn_info("__wasm_r1", mc)
        r2 = xa_be_wasm_fn_info("__wasm_r2", mc)
        r3 = xa_be_wasm_fn_info("__wasm_r3", mc)
        w0 = xa_be_wasm_fn_info("__wasm_w0", mc)
        w1 = xa_be_wasm_fn_info("__wasm_w1", mc)
        w2 = xa_be_wasm_fn_info("__wasm_w2", mc)
        w3 = xa_be_wasm_fn_info("__wasm_w3", mc)
        r01 = xa_be_wasm_fn_info("__wasm_r01", mc)
        r012 = xa_be_wasm_fn_info("__wasm_r012", mc)
        r23 = xa_be_wasm_fn_info("__wasm_r23", mc)
        w01 = xa_be_wasm_fn_info("__wasm_w01", mc)
        w012 = xa_be_wasm_fn_info("__wasm_w012", mc)
        w23 = xa_be_wasm_fn_info("__wasm_w23", mc)
        m1 = (
            map_put(m, nth(0, r0), [
                sym("rpair"),
                nth(0, r1),
                nth(0, r01),
                (nth(0, r2) if al_truthy(r2) else -1),
                (nth(0, r012) if al_truthy(r012) else -1)
            ])
            if (al_truthy(r0) and al_truthy(r1) and al_truthy(r01))
            else m
        )
        m2 = (
            map_put(m1, nth(0, r2), [sym("rpair"), nth(0, r3), nth(0, r23), -1, -1])
            if (al_truthy(r2) and al_truthy(r3) and al_truthy(r23))
            else m1
        )
        m3 = (
            map_put(m2, nth(0, w0), [
                sym("wpair"),
                nth(0, w1),
                nth(0, w01),
                (nth(0, w2) if al_truthy(w2) else -1),
                (nth(0, w012) if al_truthy(w012) else -1)
            ])
            if (al_truthy(w0) and al_truthy(w1) and al_truthy(w01))
            else m2
        )
        m4 = (
            map_put(m3, nth(0, w2), [sym("wpair"), nth(0, w3), nth(0, w23), -1, -1])
            if (al_truthy(w2) and al_truthy(w3) and al_truthy(w23))
            else m3
        )
        m5 = (map_put(m4, sym("r01"), nth(0, r01)) if al_truthy(r01) else m4)
        m6 = (map_put(m5, sym("r012"), nth(0, r012)) if al_truthy(r012) else m5)
        m7 = (map_put(m6, sym("r23"), nth(0, r23)) if al_truthy(r23) else m6)
        m8 = (map_put(m7, sym("w01"), nth(0, w01)) if al_truthy(w01) else m7)
        m9 = (map_put(m8, sym("w012"), nth(0, w012)) if al_truthy(w012) else m8)
        if al_truthy(w23):
            return map_put(m9, sym("w23"), nth(0, w23))
        else:
            return m9

# Match `local.set L` at head of forward byte stream `xs`, returning `(list L rest dbg-rev)` or nil.
# local
def xa_be_wasm_match_lset(xs, d0):
    sk = xa_obj_wasm_pp_skip_dbg(xs, d0)
    r = head(sk)
    if (pairp(r) and (not pairp(head(r))) and al_num_eq(head(r), 33)):
        u = xa_obj_wasm_pp_uleb(tail(r), 0, 1)
        return [head(u), tail(u), tail(sk)]
    else:
        return None

# Match `call target` at head of forward byte stream `xs`, returning `(rest . dbg-rev)` or nil.
# local
def xa_be_wasm_match_call_fi(xs, target, d0):
    sk = xa_obj_wasm_pp_skip_dbg(xs, d0)
    r = head(sk)
    if (pairp(r) and (not pairp(head(r))) and al_num_eq(head(r), 16)):
        u = xa_obj_wasm_pp_uleb(tail(r), 0, 1)
        if al_num_eq(head(u), target):
            return cons(tail(u), tail(sk))
        else:
            return None
    else:
        return None

# Fold `call __wasm_r0; lset A; call __wasm_r1; lset B [; call __wasm_r2; lset C]` -> multi-value `r01`/`r012` (distinct locals).
def xa_be_wasm_peep_rslot_pair(ent, rest, acc):
    ma = xa_be_wasm_match_lset(rest, None)
    if (ma is None):
        return None
    else:
        la = nth(0, ma)
        mc1 = xa_be_wasm_match_call_fi(nth(1, ma), nth(1, ent), nth(2, ma))
        if (mc1 is None):
            return None
        else:
            mb = xa_be_wasm_match_lset(head(mc1), tail(mc1))
            if ((mb is None) or al_num_eq(nth(0, mb), la)):
                return None
            else:
                lb = nth(0, mb)
                f2 = nth(3, ent)
                f012 = nth(4, ent)
                mc2 = (xa_be_wasm_match_call_fi(nth(1, mb), f2, nth(2, mb)) if ((f2 >= 0) and (f012 >= 0)) else None)
                mc3 = (None if (mc2 is None) else xa_be_wasm_match_lset(head(mc2), tail(mc2)))
                if ((not (mc3 is None)) and (not al_num_eq(nth(0, mc3), la)) and (not al_num_eq(nth(0, mc3), lb))):
                    lc = nth(0, mc3)
                    a1 = (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    (
                                        lambda __th_3:
                                            (
                                                lambda __th_4:
                                                    (lambda __th_5: xa_obj_wasm_local_set(la, __th_5))(xa_obj_wasm_local_set(lb, __th_4))
                                            )(xa_obj_wasm_local_set(lc, __th_3))
                                    )(xa_obj_wasm_pp_revcat(reverse(nth(2, mc3)), __th_2))
                            )(xa_obj_wasm_call(f012, __th_1))
                    )(acc)
                    return cons(nth(1, mc3), a1)
                else:
                    a1 = (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    (
                                        lambda __th_3:
                                            (lambda __th_4: xa_obj_wasm_local_set(la, __th_4))(xa_obj_wasm_local_set(lb, __th_3))
                                    )(xa_obj_wasm_pp_revcat(reverse(nth(2, mb)), __th_2))
                            )(xa_obj_wasm_call(nth(2, ent), __th_1))
                    )(acc)
                    return cons(nth(1, mb), a1)

# Fold `call __wasm_w0; <push1>; call __wasm_w1 [; <push2>; call __wasm_w2]` -> `<push1> [<push2>]; call __wasm_w01/w012`.
def xa_be_wasm_peep_wslot_pair(ent, rest, acc):
    sk = xa_obj_wasm_pp_skip_dbg(rest, None)
    r = head(sk)
    if (not (pairp(r) and
        (not pairp(head(r))) and
        (al_num_eq(head(r), 32) or al_num_eq(head(r), 66) or al_num_eq(head(r), 35)))):
        return None
    else:
        op = head(r)
        cp = xa_obj_wasm_pp_copy_imm(op, tail(r), [op])
        mc1 = xa_be_wasm_match_call_fi(head(cp), nth(1, ent), tail(sk))
        if (mc1 is None):
            return None
        else:
            f2 = nth(3, ent)
            f012 = nth(4, ent)
            sk2 = (xa_obj_wasm_pp_skip_dbg(head(mc1), tail(mc1)) if ((f2 >= 0) and (f012 >= 0)) else None)
            r2 = (None if (sk2 is None) else head(sk2))
            cp2 = (
                xa_obj_wasm_pp_copy_imm(head(r2), tail(r2), [head(r2)])
                if (pairp(r2) and
                    (not pairp(head(r2))) and
                    (al_num_eq(head(r2), 32) or al_num_eq(head(r2), 66) or al_num_eq(head(r2), 35)))
                else None
            )
            mc2 = (None if (cp2 is None) else xa_be_wasm_match_call_fi(head(cp2), f2, tail(sk2)))
            if (not (mc2 is None)):
                a1 = xa_obj_wasm_pp_revcat(reverse(tail(mc2)), acc)
                a2 = xa_obj_wasm_pp_revcat(reverse(tail(cp)), a1)
                a3 = xa_obj_wasm_pp_revcat(reverse(tail(cp2)), a2)
                return cons(head(mc2), xa_obj_wasm_call(f012, a3))
            else:
                a1 = xa_obj_wasm_pp_revcat(reverse(tail(mc1)), acc)
                a2 = xa_obj_wasm_pp_revcat(reverse(tail(cp)), a1)
                return cons(head(mc1), xa_obj_wasm_call(nth(2, ent), a2))

# Fold `i32.wrap_i64 (167); i64.extend_i32_s (172)` -> 1-byte `i64.extend32_s (196)`, preserving `(dbg src)`.
# Defers when followed by `167`, `80`, or `66 0` so downstream `peep-ext-dup`/`peep-ext-z` folds still fire.
def xa_be_wasm_peep_wrap_ext(rest, acc):
    sk = xa_obj_wasm_pp_skip_dbg(rest, acc)
    r = head(sk)
    if (pairp(r) and (not pairp(head(r))) and al_num_eq(head(r), 172)):
        r2 = tail(r)
        nx = (head(r2) if (pairp(r2) and (not pairp(head(r2)))) else -1)
        defer = (
            al_bool(al_num_eq(nx, 167)) or
            (
                al_bool(al_num_eq(nx, 80)) or
                (
                    al_bool(al_num_eq(nx, 66)) and
                    (
                        pairp(tail(r2)) and
                        (al_bool((not pairp(head(tail(r2))))) and al_bool(al_num_eq(head(tail(r2)), 0)))
                    )
                )
            )
        )
        if al_truthy(defer):
            return None
        else:
            return [r2, None, cons(196, tail(sk))]
    else:
        return None

# True when frame at depth `d` on `cstk` is a void `block` (0) or void `loop` (1).
# local
def xa_be_wasm_cstk_void_p(cstk, d):
    if (cstk is None):
        return None
    elif al_num_eq(d, 0):
        return (al_bool(al_num_eq(head(cstk), 0)) or al_bool(al_num_eq(head(cstk), 1)))
    else:
        return xa_be_wasm_cstk_void_p(tail(cstk), al_wrap((d - 1)))

# Post-coloring `i32.eqz` folds: `i32.eqz; if A else B end` -> `if B else A end`, `i32.eqz; br_if L1; br L2` -> `br_if L2; br L1`,
# and `i32.eqz; i32.eqz; (br_if|if)` -> `(br_if|if)`. Returns `(rest . acc)` or nil.
def xa_be_wasm_pcp_eqz(rest, cstk, acc):
    nx1 = xa_be_wasm_pcp_next(rest, None)
    if ((nx1 is None) or pairp(head(head(nx1)))):
        return None
    else:
        op1 = head(head(nx1))
        r1 = tail(head(nx1))
        d1 = tail(nx1)
        if (al_num_eq(op1, 4) and pairp(r1) and (not pairp(head(r1)))):
            sp = xa_be_wasm_peep_split_if(tail(r1), 0, None, None, None)
            if (sp is None):
                return None
            else:
                reord = xa_append_fast(nth(1, sp), cons(5, xa_append_fast(nth(0, sp), cons(11, nth(2, sp)))))
                return cons(cons(4, cons(head(r1), reord)), xa_be_wasm_pcp_emit_dbg(reverse(d1), acc))
        elif al_num_eq(op1, 13):
            u1 = xa_obj_wasm_pp_uleb(r1, 0, 1)
            l1 = head(u1)
            nx2 = xa_be_wasm_pcp_next(tail(u1), d1)
            if ((not (nx2 is None)) and (not pairp(head(head(nx2)))) and al_num_eq(head(head(nx2)), 12)):
                u2 = xa_obj_wasm_pp_uleb(tail(head(nx2)), 0, 1)
                l2 = head(u2)
                if (al_truthy(xa_be_wasm_cstk_void_p(cstk, l1)) and al_truthy(xa_be_wasm_cstk_void_p(cstk, l2))):
                    a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), acc)
                    return cons(tail(u2), xa_obj_wasm_br(l1, xa_obj_wasm_br_if(l2, a1)))
                else:
                    return None
            else:
                return None
        elif al_num_eq(op1, 69):
            nx2 = xa_be_wasm_pcp_next(r1, d1)
            if ((not (nx2 is None)) and
                (not pairp(head(head(nx2)))) and
                (al_num_eq(head(head(nx2)), 13) or al_num_eq(head(head(nx2)), 4))):
                return cons(head(nx2), xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), acc))
            else:
                return None
        else:
            return None

# Post-coloring 2-push sinking: `p-rev; (loc 33 X); <push Y>; <push Z>; (loc 32 X)` (`X >= np`, 1-use) -> `<push Y>; <push Z>; p-rev`.
def xa_be_wasm_pcp_sink2(p_rev, after, np, gcnt, stub_m, acc):
    nx1 = xa_be_wasm_pcp_next(after, None)
    if (not ((not (nx1 is None)) and
        pairp(head(head(nx1))) and
        al_eq(head(head(head(nx1))), sym("loc")) and
        al_num_eq(nth(1, head(head(nx1))), 33))):
        return None
    else:
        x = nth(2, head(head(nx1)))
        if (not ((x >= np) and al_equal(gcnt.get(x), 1))):
            return None
        else:
            nx2 = xa_be_wasm_pcp_next(tail(head(nx1)), None)
            if (nx2 is None):
                return None
            else:
                py = xa_be_wasm_pcp_push(head(nx2), x, stub_m)
                if (py is None):
                    return None
                else:
                    nx3 = xa_be_wasm_pcp_next(head(py), None)
                    if (nx3 is None):
                        return None
                    else:
                        pz = xa_be_wasm_pcp_push(head(nx3), x, stub_m)
                        if (pz is None):
                            return None
                        else:
                            nx4 = xa_be_wasm_pcp_next(head(pz), None)
                            if ((not (nx4 is None)) and
                                pairp(head(head(nx4))) and
                                al_eq(head(head(head(nx4))), sym("loc")) and
                                al_num_eq(nth(1, head(head(nx4))), 32) and
                                al_num_eq(nth(2, head(head(nx4))), x)):
                                a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), acc)
                                a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), a1)
                                a3 = xa_be_wasm_pcp_emit_dbg(reverse(tail(py)), a2)
                                a4 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx3)), a3)
                                a5 = xa_be_wasm_pcp_emit_dbg(reverse(tail(pz)), a4)
                                a6 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx4)), a5)
                                return cons(tail(head(nx4)), xa_be_wasm_pcp_emit_dbg(reverse(p_rev), a6))
                            else:
                                return None

# True when `cond-op` is a treed `(l.not b1)` or `(l.ne x 0)` whose inverted form emits fewer bytes (`i64.eqz` vs `i64.eqz; i32.eqz`).
def xa_be_wasm_br_prefer_inv_p(cond_op, fx):
    if (not al_eq(xa_air_v_op_tag(cond_op), sym("var"))):
        return None
    else:
        tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(cond_op), fx)
        if (tr is None):
            return None
        else:
            op = str(xa_air_inst_op(tr))
            as_ = xa_air_inst_args(tr)
            return (
                al_equal(op, "l.not") or
                (
                    al_equal(op, "l.ne") and
                    (
                        pairp(as_) and
                        (
                            pairp(tail(as_)) and
                            (
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                                    al_bool(al_num_eq(xa_air_v_op_arg1(nth(1, as_)), 0))
                                ) or
                                (
                                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) and
                                    al_bool(al_num_eq(xa_air_v_op_arg1(nth(0, as_)), 0))
                                )
                            )
                        )
                    )
                )
            )

# Emit branchless `select` when `br c bt bf` targets the same block `j` with 1 non-`v128` block param, or return nil.
def xa_be_wasm_emit_br_select(c0, bt, bf, bi, fx, mc, acc):
    ti = xa_be_wasm_edge_idx(bt, fx)
    fi = xa_be_wasm_edge_idx(bf, fx)
    if (not al_num_eq(ti, fi)):
        return None
    else:
        ps = fx.get("bparams").get(ti)
        ta = xa_air_v_op_arg2(bt)
        fa = xa_air_v_op_arg2(bf)
        if (not (pairp(ps) and
            (tail(ps) is None) and
            pairp(ta) and
            (tail(ta) is None) and
            pairp(fa) and
            (tail(fa) is None))):
            return None
        else:
            p = head(ps)
            sk = xa_be_wasm_slot_of(p, fx)
            vt = (xa_be_wasm_lvt(p, fx) if (sk is None) else 126)
            if al_num_eq(vt, 123):
                return None
            else:
                inv = xa_be_wasm_br_prefer_inv_p(c0, fx)
                v1 = (head(fa) if al_truthy(inv) else head(ta))
                v2 = (head(ta) if al_truthy(inv) else head(fa))
                a0 = xa_be_wasm_slot_pre(sk, fx, acc)
                r1 = xa_be_wasm_op(v1, vt, None, fx, mc, a0)
                r2 = xa_be_wasm_op(v2, vt, None, fx, tail(r1), head(r1))
                r3 = xa_be_wasm_push_br_cond(c0, inv, fx, tail(r2), head(r2))
                a1 = xa_be_wasm_set_pre(p, sk, vt, fx, cons(27, head(r3)))
                return cons(
                    (a1 if al_num_eq(ti, al_wrap((bi + 1))) else (xa_obj_wasm_br(xa_be_wasm_fwd_depth(bi, ti, 0, fx), a1) if (ti > bi) else xa_be_wasm_back_edge(bi, ti, 0, fx, a1))),
                    tail(r3)
                )

# True when block `b` is a single-pred param-free non-loop block ending in `(jump (join ...))`.
# local
def xa_be_wasm_inlif2_arm_p(blks1, bidx1, preds1, lend, ends, bi, arm, join):
    b = xa_air_v_blk_at(blks1, arm)
    tm = xa_air_blk_term(b)
    return (
        al_equal(preds1.get(arm), [bi]) and
        (
            al_bool((xa_air_blk_params(b) is None)) and
            (
                al_bool((lend.get(arm) is None)) and
                (
                    al_bool((ends.get(arm) is None)) and
                    (
                        al_bool((not (tm is None))) and
                        (
                            al_equal(str(xa_air_term_op(tm)), "jump") and
                            al_bool(al_num_eq(bidx1.get(xa_air_v_op_arg1(head(xa_air_term_args(tm)))), join))
                        )
                    )
                )
            )
        )
    )

# Detect 2-arm acyclic `if-else` diamond `(bi -> (bi+1, bi+2) -> bi+3)`, returning `(list t-blk join f-blk inv-p 'sel2)` or nil.
def xa_be_wasm_scfg_inlif2_try(blks1, bidx1, preds1, lend, ends, bi, nr):
    if (al_wrap((bi + 3)) >= nr):
        return None
    else:
        b1 = al_wrap((bi + 1))
        b2 = al_wrap((bi + 2))
        join = al_wrap((bi + 3))
        tm = xa_air_blk_term(xa_air_v_blk_at(blks1, bi))
        if (not ((not (tm is None)) and
            al_equal(str(xa_air_term_op(tm)), "br") and
            (ends.get(bi) is None) and
            (lend.get(join) is None) and
            al_truthy(xa_be_wasm_inlif2_arm_p(blks1, bidx1, preds1, lend, ends, bi, b1, join)) and
            al_truthy(xa_be_wasm_inlif2_arm_p(blks1, bidx1, preds1, lend, ends, bi, b2, join)))):
            return None
        else:
            args = xa_air_term_args(tm)
            bt = nth(1, args)
            bf = nth(2, args)
            ti = bidx1.get(xa_air_v_op_arg1(bt))
            fi = bidx1.get(xa_air_v_op_arg1(bf))
            if (al_num_eq(ti, b1) and
                al_num_eq(fi, b2) and
                (xa_air_v_op_arg2(bt) is None) and
                (xa_air_v_op_arg2(bf) is None)):
                return [b1, join, b2, None, sym("sel2")]
            elif (al_num_eq(ti, b2) and
                al_num_eq(fi, b1) and
                (xa_air_v_op_arg2(bt) is None) and
                (xa_air_v_op_arg2(bf) is None)):
                return [b1, join, b2, True, sym("sel2")]
            else:
                return None

# Emit 2-arm diamond `(bi -> (b1, b2) -> join)` as branchless `select` when pure 1-param, else `if 64 ... else ... end`.
def xa_be_wasm_scfg_emit_inlif2(blks, bi, il, fx, mc, acc):
    b1 = nth(0, il)
    join = nth(1, il)
    b2 = nth(2, il)
    inv_p = nth(3, il)
    b0 = xa_air_v_blk_at(blks, bi)
    i0 = xa_air_blk_insts(b0)
    r0 = xa_be_wasm_emit_insts(i0, 0, xa_air_v_ninsts(i0), bi, fx, mc, acc)
    c0 = nth(0, xa_air_term_args(xa_air_blk_term(b0)))
    ba = xa_air_v_blk_at(blks, b1)
    bb = xa_air_v_blk_at(blks, b2)
    ia = xa_air_blk_insts(ba)
    ib = xa_air_blk_insts(bb)
    jp = fx.get("bparams").get(join)
    ea = xa_air_v_op_arg2(head(xa_air_term_args(xa_air_blk_term(ba))))
    eb = xa_air_v_op_arg2(head(xa_air_term_args(xa_air_blk_term(bb))))
    if (pairp(jp) and
        (tail(jp) is None) and
        pairp(ea) and
        (tail(ea) is None) and
        pairp(eb) and
        (tail(eb) is None) and
        al_truthy(xa_be_wasm_inlif_all_skipped_p(ia, 0, xa_air_v_ninsts(ia), fx)) and
        al_truthy(xa_be_wasm_inlif_all_skipped_p(ib, 0, xa_air_v_ninsts(ib), fx)) and
        (not al_num_eq((
            lambda sk:
                (xa_be_wasm_lvt(head(jp), fx) if (sk is None) else 126)
        )(xa_be_wasm_slot_of(head(jp), fx)), 123))):
        p = head(jp)
        sk = xa_be_wasm_slot_of(p, fx)
        vt = (xa_be_wasm_lvt(p, fx) if (sk is None) else 126)
        a0 = xa_be_wasm_slot_pre(sk, fx, head(r0))
        r1 = xa_be_wasm_op(head(ea), vt, None, fx, tail(r0), a0)
        r2 = xa_be_wasm_op(head(eb), vt, None, fx, tail(r1), head(r1))
        r3 = xa_be_wasm_push_br_cond(c0, inv_p, fx, tail(r2), head(r2))
        return cons(xa_be_wasm_set_pre(p, sk, vt, fx, cons(27, head(r3))), tail(r3))
    else:
        r1 = xa_be_wasm_push_br_cond(c0, inv_p, fx, tail(r0), head(r0))
        ra0 = xa_be_wasm_emit_insts(
            ia,
            0,
            xa_air_v_ninsts(ia),
            b1,
            map_put(fx, "cur-bi", b1),
            tail(r1),
            xa_obj_wasm_if(64, head(r1))
        )
        ra1 = xa_be_wasm_edge_copy(
            head(xa_air_term_args(xa_air_blk_term(ba))),
            join,
            map_put(fx, "cur-bi", b1),
            tail(ra0),
            head(ra0)
        )
        rb0 = xa_be_wasm_emit_insts(
            ib,
            0,
            xa_air_v_ninsts(ib),
            b2,
            map_put(fx, "cur-bi", b2),
            tail(ra1),
            xa_obj_wasm_else(head(ra1))
        )
        rb1 = xa_be_wasm_edge_copy(
            head(xa_air_term_args(xa_air_blk_term(bb))),
            join,
            map_put(fx, "cur-bi", b2),
            tail(rb0),
            head(rb0)
        )
        return cons(xa_obj_wasm_end(head(rb1)), tail(rb1))

# Unit self-test for Wave-2 Wasm32 passes (positive + hostile-negative: relocal, hoist, wrap-ext, eqz, pairs, sink2).
def xa_be_wasm_wave2_selftest():
    rf_fwd = [3, 64, [sym("loc"), 32, 2], [sym("loc"), 33, 2], 11, [sym("loc"), 32, 1], [sym("loc"), 33, 1], 11]
    rf = xa_be_wasm_relocal_freq(reverse(rf_fwd), 1, [126, 126])
    hs_ok = xa_be_wasm_hoist_blk_suf([2, 64, 32, 0, 4, 64, 32, 1, 33, 5, 12, 1, 11, 32, 1, 33, 5, 11, 11])
    hs_neg = xa_be_wasm_hoist_blk_suf([2, 64, 32, 0, 13, 0, 32, 1, 33, 5, 11, 11])
    we_ok = xa_be_wasm_peep_wrap_ext([172, 11], None)
    we_def = xa_be_wasm_peep_wrap_ext([172, 167, 11], None)
    eq_ok = xa_be_wasm_pcp_eqz([13, 0, 12, 1, 11], [0, 0], None)
    eq_nv = xa_be_wasm_pcp_eqz([13, 0, 12, 1, 11], [2, 0], None)
    sm = map_put(map_put(map_put(map_put(map_put(map_put({}, 100, [sym("rpair"), 101, 105, -1, -1]), 101, cons(sym("rslot"), 1)), 102, [sym("wpair"), 103, 106, -1, -1]), 103, cons(sym("wslot"), 1)), sym("r01"), 105), sym("w01"), 106)
    rp_ok = xa_be_wasm_peep_rslot_pair([sym("rpair"), 101, 105, -1, -1], [33, 5, 16, 101, 33, 6, 11], None)
    rp_al = xa_be_wasm_peep_rslot_pair([sym("rpair"), 101, 105, -1, -1], [33, 5, 16, 101, 33, 5, 11], None)
    wp_ok = xa_be_wasm_peep_wslot_pair([sym("wpair"), 103, 106, -1, -1], [32, 6, 16, 103, 11], None)
    gc = map_put({}, 5, 1)
    s2_ok = xa_be_wasm_pcp_sink2([[sym("loc"), 32, 1]], [[sym("loc"), 33, 5], [sym("loc"), 32, 2], [sym("loc"), 32, 3], [sym("loc"), 32, 5], 11], 1, gc, sm, None)
    s2_al = xa_be_wasm_pcp_sink2([[sym("loc"), 32, 1]], [[sym("loc"), 33, 5], [sym("loc"), 32, 5], [sym("loc"), 32, 3], [sym("loc"), 32, 5], 11], 1, gc, sm, None)
    return (
        al_equal(tail(rf).get(2), 1) and
        (
            al_equal(tail(rf).get(1), 2) and
            (
                al_equal(hs_ok, [2, 64, 32, 0, 4, 64, 12, 1, 11, 11, 32, 1, 33, 5, 11]) and
                (
                    al_equal(hs_neg, [2, 64, 32, 0, 13, 0, 32, 1, 33, 5, 11, 11]) and
                    (
                        al_bool((not (we_ok is None))) and
                        (
                            al_equal(nth(2, we_ok), [196]) and
                            (
                                al_bool((we_def is None)) and
                                (
                                    al_bool((not (eq_ok is None))) and
                                    (
                                        al_equal(reverse(tail(eq_ok)), [13, 1, 12, 0]) and
                                        (
                                            al_bool((eq_nv is None)) and
                                            (
                                                al_bool((not (rp_ok is None))) and
                                                (
                                                    al_equal(reverse(tail(rp_ok)), [16, 105, 33, 6, 33, 5]) and
                                                    (
                                                        al_bool((rp_al is None)) and
                                                        (
                                                            al_bool((not (wp_ok is None))) and
                                                            (
                                                                al_equal(reverse(tail(wp_ok)), [32, 6, 16, 106]) and
                                                                (
                                                                    al_bool((not (s2_ok is None))) and
                                                                    (
                                                                        al_equal(reverse(tail(s2_ok)), [[sym("loc"), 32, 2], [sym("loc"), 32, 3], [sym("loc"), 32, 1]]) and
                                                                        al_bool((s2_al is None))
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

