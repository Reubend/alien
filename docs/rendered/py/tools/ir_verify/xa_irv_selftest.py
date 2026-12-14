# [Alien pure view (python) | 92 fns, 0 structs | 26 effectful]
# effects: sys-exec=1, spawn=1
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Two dump forms in one file: the first verifies, the second (never checked before) violates Rule P1.
def xav_air_trailing_form_case() -> list[Any]:
    return [
        [
            sym("air-module"),
            sym("ok"),
            [
                sym("func"),
                sym("f"),
                [[sym("x"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("block"), sym("entry"), [[sym("x"), sym("val")]], [sym("ret"), sym("x")]]
            ]
        ],
        [
            sym("air-module"),
            sym("bad"),
            [
                sym("func"),
                sym("g"),
                [[sym("x"), sym("val")]],
                sym("->"),
                [sym("val")],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("x"), sym("val")]],
                    [sym("="), [sym("p"), sym("ptr")], [sym("l.addr"), sym("x")]],
                    [
                        sym("="),
                        [sym("r"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                    ],
                    [
                        sym("="),
                        [sym("w"), sym("i64")],
                        [sym("l.load"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 0]]
                    ],
                    [sym("ret"), sym("r")]
                ]
            ]
        ]
    ]

# Helper for AIR positive MIR cases: a one-function (xa-air-mir-dump "pos" ...) like xav-amir-neg that must verify.
# macro
def xav_amir_pos(name, fn_lbl, meta_ngc, noguard, *insts):
    return [sym("cons"), name, [sym("list"), [sym("quote"), sym("xa-air-mir-dump")], "pos", None, None, [sym("list"), [sym("list"), fn_lbl, meta_ngc, 80, noguard, [sym("list"), *insts]]]]]

# Positive MIR fixtures 01, entries 1-22 of xav-air-mir-positive-tests, in original suite order.
# local
def xav_air_mir_pos_group_01() -> list[Any]:
    return [
        xav_amir_pos("air-mir-pos-fx-guard-raw-producer", "xfn_apos1", 2, True, [0, "xfn_apos1"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 7], [4, 11, 3], [37, 0, 11], [13, 0, 7], [5, "ne", 9], [3, 5, -24, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-lea-rip-commuted", "xfn_apos2", 2, True, [0, "xfn_apos2"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [15, 1, "xstr_pos2"], [4, 2, 328], [14, 6, 1, 2], [3, 5, -24, 6], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-copy-eq-join", "xfn_apos3", 2, True, [0, "xfn_apos3"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 2, 7], [4, 11, 3], [37, 2, 11], [10, 6, 0], [5, "e", 1], [1, 0, 2], [7, 2], [0, 1], [1, 0, 2], [0, 2], [13, 2, 7], [5, "ne", 9], [3, 5, -24, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-fx-slot-roundtrip", "xfn_apos4", 2, True, [0, "xfn_apos4"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 2, 7], [4, 11, 3], [37, 2, 11], [13, 2, 7], [5, "ne", 9], [3, 5, -56, 2], [9, "rt_b_cons"], [2, 0, 5, -56], [4, 11, 4], [37, 0, 11], [3, 5, -24, 0], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-fx-guard-slot-retest", "xfn_apos5", 2, True, [0, "xfn_apos5"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [3, 5, -56, 7], [2, 1, 5, -56], [13, 1, 7], [5, "ne", 9], [2, 0, 5, -56], [4, 11, 4], [37, 0, 11], [3, 5, -24, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-fx-flag-join", "xfn_apos6", 2, True, [0, "xfn_apos6"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 7], [1, 1, 0], [31, 1, 7], [140, "e", 2], [141, 2], [10, 6, 0], [5, "e", 1], [4, 1, 5], [7, 2], [0, 1], [4, 8, 9], [0, 2], [28, 2, 2], [5, "e", 9], [4, 11, 3], [37, 0, 11], [3, 5, -24, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        cons(
            "air-mir-pos-empty-dump",
            [sym("xa-air-mir-dump"), "m4b", [sym("air-module"), sym("m")], [sym("air-module"), sym("m")], None]
        ),
        xav_amir_pos("air-mir-pos-zero-guard-reuse", "xfn_apos8", 2, True, [0, "xfn_apos8"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [10, 7, 7], [140, "e", 0], [141, 0], [28, 0, 0], [5, "e", 1], [7, 9], [0, 1], [3, 5, -24, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-fixconst-guard", "xfn_apos9", 2, True, [0, "xfn_apos9"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 7], [10, 0, 64], [5, "ne", 9], [148, 1, 0, 0, 0, 0], [3, 5, -24, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-zero-guard-copy", "xfn_apos10", 2, True, [0, "xfn_apos10"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 2, 7], [1, 0, 2], [28, 2, 2], [5, "ne", 9], [148, 1, 0, 2, 0, 0], [3, 5, -24, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-frame-copy-fixed", "xfn_frame_fixed", 1, True, [0, "xfn_frame_fixed"], [18, 5], [1, 5, 4], [20, 1], [12, 4, 8], [14, 1, 5, -16], [4, 7, 7], [3, 1, 0, 7], [9, "rt_b_cons"], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-frame-copy-overwritten", "xfn_frame_overwritten", 0, True, [0, "xfn_frame_overwritten"], [1, 1, 4], [1, 1, 7], [45, 1, 2, 6], [21]),
        xav_amir_pos("air-mir-pos-frame-catch-enter", "xfn_frame_catch_enter", 0, True, [0, "xfn_frame_catch_enter"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [70, 1, 208], [10, 1, 0], [5, "e", 10], [14, 2, 1, 32], [70, 0, 0], [11, 0, 63392], [22, 2, 0], [5, "ae", "rt_err_catch_depth"], [7, 11], [0, 10], [70, 2, 0], [11, 2, 8704], [0, 11], [3, 2, 0, 1], [3, 2, 8, 5], [3, 2, 16, 4], [15, 0, 12], [3, 2, 24, 0], [71, 208, 2], [70, 11, 208], [2, 11, 11, 0], [71, 208, 11], [4, 0, 7], [7, 13], [0, 12], [7, 13], [0, 13], [2, 3, 5, -16], [2, 14, 5, -24], [2, 15, 5, -32], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-tc-extra-args", "xfn_tc_extra_args", 0, True, [0, "xfn_tc_extra_args"], [18, 5], [1, 5, 4], [20, 0], [70, 11, 0], [3, 11, 520, 7], [97, 2, 11, 520], [70, 11, 0], [14, 1, 11, 512], [3, 1, 16, 7], [2, 6, 11, 528], [1, 8, 11], [76, "e", 8, 11], [3, 8, 536, 7], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-catch-enter-sched", "xfn_catch_enter_sched", 0, True, [0, "xfn_catch_enter_sched"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [70, 1, 208], [10, 1, 0], [5, "e", 10], [14, 2, 1, 32], [70, 0, 0], [11, 0, 63392], [22, 2, 0], [5, "ae", "rt_err_catch_depth"], [7, 11], [0, 10], [70, 2, 0], [11, 2, 8704], [0, 11], [15, 0, 12], [3, 2, 0, 1], [3, 2, 8, 5], [3, 2, 16, 4], [3, 2, 24, 0], [71, 208, 2], [70, 11, 208], [2, 11, 11, 0], [71, 208, 11], [4, 0, 7], [7, 13], [0, 12], [7, 13], [0, 13], [2, 3, 5, -16], [2, 14, 5, -24], [2, 15, 5, -32], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-frame-mv-marker", "xfn_frame_mv_marker", 0, True, [0, "xfn_frame_mv_marker"], [18, 5], [1, 5, 4], [20, 0], [4, 11, 2], [71, 216, 11], [14, 11, 5, 16], [71, 224, 11], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-frame-mv-marker-unframed", "xfn_frame_mv_marker_unframed", 0, True, [0, "xfn_frame_mv_marker_unframed"], [4, 11, 2], [71, 216, 11], [14, 11, 4, 8], [71, 224, 11], [21]),
        xav_amir_pos("air-mir-pos-r48-setcc-movzx-tc", "xfn_r48_pos_setcc_movzx_tc", 0, True, [0, "xfn_r48_pos_setcc_movzx_tc"], [18, 5], [1, 5, 4], [20, 0], [20, 7], [70, 2, 0], [10, 7, 0], [140, "e", 2], [141, 2], [3, 5, -16, 2], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r48-setcc-movzx-rbp", "xfn_r48_pos_setcc_movzx_rbp", 0, True, [0, "xfn_r48_pos_setcc_movzx_rbp"], [18, 5], [1, 5, 4], [20, 0], [20, 7], [1, 2, 5], [10, 7, 0], [140, "e", 2], [141, 2], [3, 5, -16, 2], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r48-bsf-cmove", "xfn_r48_pos_bsf_cmove", 0, True, [0, "xfn_r48_pos_bsf_cmove"], [18, 5], [1, 5, 4], [20, 0], [20, 7], [70, 2, 0], [163, 1, 1], [4, 11, 64], [78, 2, 1], [76, "e", 2, 11], [3, 5, -16, 2], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r48-sandbox-fuel", "xfn_r48_pos_sandbox_fuel", 0, True, [0, "xfn_r48_pos_sandbox_fuel"], [18, 5], [1, 5, 4], [20, 0], [70, 11, 328], [12, 11, 1], [71, 328, 11], [5, "l", "rt_sandbox_fuel_err"], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r48-ffi-hp-hl", "xfn_r48_pos_ffi_hp_hl", 0, True, [0, "xfn_r48_pos_ffi_hp_hl"], [18, 5], [1, 5, 4], [20, 0], [71, 70016, 12], [71, 70024, 13], [1, 4, 5], [19, 5], [21])
    ]

# Positive MIR fixtures 02, entries 23-31 of xav-air-mir-positive-tests, in original suite order.
# local
def xav_air_mir_pos_group_02() -> list[Any]:
    return [
        xav_amir_pos("air-mir-pos-r48-tcb-public-slots", "xfn_r48_pos_tcb_public_slots", 0, True, [0, "xfn_r48_pos_tcb_public_slots"], [18, 5], [1, 5, 4], [20, 0], [70, 2, 0], [142, 2, 520, 8], [3, 2, 8696, 7], [142, 2, 200, 3], [3, 2, 232, 7], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r48-extra-argc-counts", "xfn_r48_pos_extra_argc_counts", 0, True, [0, "xfn_r48_pos_extra_argc_counts"], [18, 5], [1, 5, 4], [20, 0], [150, 200, 1024], [70, 2, 0], [142, 2, 200, 5], [150, 200, 0], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r48-handler-reload", "xfn_r48_pos_handler_reload", 3, True, [0, "xfn_r48_pos_handler_reload"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [70, 1, 208], [10, 1, 0], [5, "e", 9], [2, 3, 5, -16], [2, 14, 5, -24], [2, 15, 5, -32], [1, 4, 5], [19, 5], [21], [0, 9], [70, 2, 0], [11, 2, 8704], [3, 2, 0, 1], [3, 2, 8, 5], [3, 2, 16, 4], [15, 0, 12], [3, 2, 24, 0], [71, 208, 2], [9, "rt_b_cons"], [70, 11, 208], [2, 11, 11, 0], [71, 208, 11], [2, 3, 5, -16], [2, 14, 5, -24], [2, 15, 5, -32], [1, 4, 5], [19, 5], [21], [0, 12], [2, 3, 5, -16], [2, 14, 5, -24], [2, 15, 5, -32], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r48-handler-rsp-scheduled", "xfn_r48_pos_handler_rsp_scheduled", 3, True, [0, "xfn_r48_pos_handler_rsp_scheduled"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [70, 1, 208], [10, 1, 0], [5, "e", 9], [2, 3, 5, -16], [2, 14, 5, -24], [2, 15, 5, -32], [1, 4, 5], [19, 5], [21], [0, 9], [70, 2, 0], [11, 2, 8704], [3, 2, 0, 1], [3, 2, 8, 5], [3, 2, 16, 4], [15, 0, 12], [12, 4, 16], [3, 2, 24, 0], [11, 4, 16], [71, 208, 2], [9, "rt_b_cons"], [70, 11, 208], [2, 11, 11, 0], [71, 208, 11], [2, 3, 5, -16], [2, 14, 5, -24], [2, 15, 5, -32], [1, 4, 5], [19, 5], [21], [0, 12], [2, 3, 5, -16], [2, 14, 5, -24], [2, 15, 5, -32], [1, 4, 5], [19, 5], [21]),
        cons(
            "air-mir-pos-r34-mv-catch-return",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_r34_pos_mv_thrower",
                        3,
                        96,
                        None,
                        [
                            [0, "xfn_r34_pos_mv_thrower"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 3],
                            [18, 3],
                            [18, 14],
                            [18, 15],
                            [4, 0, 80],
                            [4, 7, 80],
                            [4, 11, 240],
                            [4, 2, 160],
                            [4, 1, 240],
                            [70, 9, 208],
                            [10, 9, 0],
                            [5, "e", "rt_unwind_return"],
                            [70, 0, 65496],
                            [10, 0, 0],
                            [5, "e", 2228],
                            [18, 7],
                            [18, 2],
                            [18, 1],
                            [18, 8],
                            [18, 9],
                            [1, 10, 4],
                            [31, 4, -16],
                            [18, 10],
                            [12, 4, 8],
                            [2, 7, 9, 8],
                            [1, 6, 9],
                            [9, "rt_arena_unwind_to"],
                            [11, 4, 8],
                            [19, 10],
                            [1, 4, 10],
                            [19, 9],
                            [19, 8],
                            [19, 1],
                            [19, 2],
                            [19, 7],
                            [0, 2228],
                            [4, 11, 3],
                            [71, 216, 11],
                            [2, 10, 9, 16],
                            [71, 224, 10],
                            [2, 10, 9, 0],
                            [71, 208, 10],
                            [2, 5, 9, 8],
                            [2, 4, 9, 16],
                            [2, 11, 9, 24],
                            [1, 0, 7],
                            [60, 11]
                        ]
                    ],
                    [
                        "xfn_r34_pos_mv_catcher",
                        5,
                        112,
                        None,
                        [
                            [0, "xfn_r34_pos_mv_catcher"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 5],
                            [18, 3],
                            [18, 14],
                            [18, 15],
                            [20, 7],
                            [20, 7],
                            [12, 4, 64],
                            [9, "rt_arena_enter"],
                            [70, 1, 208],
                            [10, 1, 0],
                            [5, "e", 2232],
                            [14, 2, 1, 32],
                            [70, 0, 0],
                            [11, 0, 63392],
                            [22, 2, 0],
                            [5, "ae", 2234],
                            [7, 2233],
                            [0, 2232],
                            [70, 2, 0],
                            [11, 2, 8704],
                            [0, 2233],
                            [3, 2, 0, 1],
                            [3, 2, 8, 5],
                            [3, 2, 16, 4],
                            [15, 0, 2230],
                            [3, 2, 24, 0],
                            [71, 208, 2],
                            [9, "xfn_r34_pos_mv_thrower"],
                            [163, 3, 3],
                            [163, 14, 14],
                            [163, 15, 15],
                            [70, 11, 208],
                            [2, 11, 11, 0],
                            [71, 208, 11],
                            [163, 2, 2],
                            [7, 2231],
                            [0, 2230],
                            [2, 15, 5, -32],
                            [70, 11, 224],
                            [22, 11, 4],
                            [5, "ne", 2235],
                            [3, 5, -64, 0],
                            [70, 11, 216],
                            [4, 0, 7],
                            [10, 11, 1],
                            [76, "le", 2, 0],
                            [10, 11, 2],
                            [76, "le", 1, 0],
                            [1, 11, 1],
                            [1, 1, 2],
                            [1, 2, 11],
                            [2, 0, 5, -64],
                            [7, 2236],
                            [0, 2235],
                            [4, 1, 7],
                            [4, 2, 7],
                            [0, 2236],
                            [163, 11, 11],
                            [71, 224, 11],
                            [1, 3, 0],
                            [1, 14, 1],
                            [0, 2231],
                            [4, 6, 7],
                            [14, 11, 12, 72],
                            [22, 11, 13],
                            [5, "a", 2237],
                            [1, 0, 12],
                            [11, 12, 24],
                            [0, 2238],
                            [142, 0, 0, 6152],
                            [3, 0, 8, 2],
                            [3, 0, 16, 6],
                            [14, 2, 0, 1],
                            [1, 0, 12],
                            [11, 12, 24],
                            [142, 0, 0, 6152],
                            [3, 0, 8, 14],
                            [3, 0, 16, 2],
                            [14, 2, 0, 1],
                            [1, 0, 12],
                            [11, 12, 24],
                            [142, 0, 0, 6152],
                            [3, 0, 8, 3],
                            [3, 0, 16, 2],
                            [14, 7, 0, 1],
                            [4, 3, 7],
                            [4, 14, 7],
                            [4, 15, 7],
                            [163, 11, 11],
                            [71, 224, 11],
                            [9, "rt_arena_exit"],
                            [150, 224, 0],
                            [2, 3, 5, -16],
                            [2, 14, 5, -24],
                            [2, 15, 5, -32],
                            [1, 4, 5],
                            [19, 5],
                            [21],
                            [0, 2234],
                            [9, "rt_err_catch_depth"],
                            [75],
                            [0, 2237],
                            [3, 5, -40, 2],
                            [3, 5, -48, 6],
                            [4, 7, 72],
                            [9, "rt_alloc"],
                            [2, 2, 5, -40],
                            [142, 5, -40, 7],
                            [2, 6, 5, -48],
                            [142, 5, -48, 7],
                            [14, 12, 0, 24],
                            [7, 2238]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-pos-r34-sv-catch-return",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_r34_pos_sv_thrower",
                        3,
                        96,
                        None,
                        [
                            [0, "xfn_r34_pos_sv_thrower"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 3],
                            [18, 3],
                            [18, 14],
                            [18, 15],
                            [1, 3, 7],
                            [13, 7, 7],
                            [5, "ne", 2245],
                            [10, 7, 16],
                            [5, "e", 2246],
                            [0, 2247],
                            [1, 0, 3],
                            [150, 224, 0],
                            [2, 3, 5, -16],
                            [2, 14, 5, -24],
                            [2, 15, 5, -32],
                            [1, 4, 5],
                            [19, 5],
                            [21],
                            [0, 2246],
                            [150, 224, 0],
                            [1, 7, 3],
                            [7, "rt_unwind_return"],
                            [0, 2245],
                            [4, 6, 16],
                            [9, "rt_b_num_eq"],
                            [10, 0, 7],
                            [5, "ne", 2246],
                            [7, 2247]
                        ]
                    ],
                    [
                        "xfn_r34_pos_sv_catcher",
                        5,
                        112,
                        None,
                        [
                            [0, "xfn_r34_pos_sv_catcher"],
                            [70, 11, 504],
                            [22, 4, 11],
                            [5, "be", "rt_sb_stack_err"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 5],
                            [18, 3],
                            [18, 14],
                            [18, 15],
                            [20, 7],
                            [20, 7],
                            [1, 3, 7],
                            [70, 1, 208],
                            [10, 1, 0],
                            [5, "e", 2233],
                            [14, 2, 1, 32],
                            [70, 0, 0],
                            [11, 0, 63392],
                            [22, 2, 0],
                            [5, "ae", 2235],
                            [7, 2234],
                            [0, 2233],
                            [70, 2, 0],
                            [11, 2, 8704],
                            [0, 2234],
                            [3, 2, 0, 1],
                            [3, 2, 8, 5],
                            [3, 2, 16, 4],
                            [15, 0, 2231],
                            [3, 2, 24, 0],
                            [71, 208, 2],
                            [9, "rt_b_make_map"],
                            [1, 14, 0],
                            [15, 6, "xclo_lam_f192_0"],
                            [11, 6, 4],
                            [1, 7, 0],
                            [1, 2, 3],
                            [9, "rt_fbip_map_put"],
                            [1, 2, 0],
                            [4, 6, 7],
                            [14, 11, 12, 24],
                            [22, 11, 13],
                            [5, "a", 2236],
                            [1, 0, 12],
                            [1, 12, 11],
                            [0, 2237],
                            [142, 0, 0, 6152],
                            [3, 0, 8, 2],
                            [3, 0, 16, 6],
                            [14, 3, 0, 1],
                            [70, 11, 208],
                            [2, 11, 11, 0],
                            [71, 208, 11],
                            [1, 0, 3],
                            [7, 2232],
                            [0, 2231],
                            [150, 224, 0],
                            [0, 2232],
                            [150, 224, 0],
                            [2, 3, 5, -16],
                            [2, 14, 5, -24],
                            [2, 15, 5, -32],
                            [1, 4, 5],
                            [19, 5],
                            [21],
                            [0, 2235],
                            [9, "rt_err_catch_depth"],
                            [75],
                            [0, 2236],
                            [3, 5, -40, 2],
                            [3, 5, -48, 6],
                            [4, 7, 24],
                            [9, "rt_alloc"],
                            [2, 2, 5, -40],
                            [142, 5, -40, 7],
                            [2, 6, 5, -48],
                            [142, 5, -48, 7],
                            [7, 2237]
                        ]
                    ],
                    ["xfn_lam_0", 0, 80, True, [[0, "xfn_lam_0"], [4, 0, 7], [21]]]
                ]
            ]
        ),
        xav_amir_pos("air-mir-pos-r34-tc-clean-loads", "xfn_r34_pos_tc_clean", 0, True, [0, "xfn_r34_pos_tc_clean"], [18, 5], [1, 5, 4], [20, 0], [12, 4, 40], [70, 0, 320], [3, 5, -16, 0], [70, 10, 16], [3, 5, -24, 10], [70, 10, 32], [3, 5, -32, 10], [70, 11, 65496], [3, 5, -40, 11], [70, 2, 0], [2, 1, 2, 328], [3, 5, -48, 1], [1, 4, 5], [19, 5], [21]),
        cons(
            "air-pos-r48-builtin-clo-shm-ffi",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    None,
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        None,
                        [sym("="), [sym("a"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("shm-ring-attach")]]],
                        [sym("="), [sym("b"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("shm-ring-call")]]],
                        [sym("="), [sym("c"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("shm-ring-close")]]],
                        [sym("="), [sym("d"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("ffi-read-i64")]]],
                        [sym("="), [sym("e"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("ffi-write-bytes")]]],
                        [sym("="), [sym("g"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("ffi-ptr-null?")]]],
                        [sym("ret"), sym("a")]
                    ]
                ]
            ]
        ),
        xav_amir_pos("air-mir-pos-r28-self-tailguard", "xfn_r28_pos_1", 0, True, [0, "xfn_r28_pos_1"], [18, 5], [1, 5, 4], [20, 0], [1, 4, 5], [19, 5], [15, 11, "xfn_r28_pos_1"], [4, 0, 8], [7, "rt_tail_guard"])
    ]

# Builtin closure-name fixture covering strbuf, bytes scanners, fd reads/writes, FFI, and u8-vec word/copy/fill.
# local
def xav_air_pos_builtin_clo_fixture() -> tuple[Any, Any]:
    return cons(
        "air-pos-r28-builtin-clo-strbuf-fd",
        [
            sym("air-module"),
            sym("m"),
            [
                sym("func"),
                sym("f"),
                None,
                sym("->"),
                [sym("val")],
                [
                    sym("block"),
                    sym("entry"),
                    None,
                    [sym("="), [sym("a"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("strbuf-new")]]],
                    [sym("="), [sym("b"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("bytes-find-non-ascii")]]],
                    [sym("="), [sym("c"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("sys-fd-read-ptr")]]],
                    [sym("="), [sym("d"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("u8-vec-copy-str")]]],
                    [sym("="), [sym("e"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("ffi-memcpy")]]],
                    [sym("="), [sym("f"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("u8-vec-copy-str-2d")]]],
                    [sym("="), [sym("g"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("u8-vec-blit-2d")]]],
                    [sym("="), [sym("h"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("bytes-find-html-special")]]],
                    [sym("="), [sym("i"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("u8-vec-u16-at")]]],
                    [sym("="), [sym("j"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("u8-vec-u32-at")]]],
                    [sym("="), [sym("k"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("u8-vec-u56-at")]]],
                    [sym("="), [sym("l"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("u8-vec-set-u16")]]],
                    [sym("="), [sym("m"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("u8-vec-set-u32")]]],
                    [sym("="), [sym("n"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("u8-vec-set-u56")]]],
                    [sym("="), [sym("o"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("u8-vec-copy")]]],
                    [sym("="), [sym("p"), sym("val")], [sym("h.clo.new"), [sym("sym"), sym("u8-vec-fill")]]],
                    [sym("ret"), sym("a")]
                ]
            ]
        ]
    )

# Positive MIR fixtures 03, entries 32-51 of xav-air-mir-positive-tests, in original suite order.
# local
def xav_air_mir_pos_group_03() -> list[Any]:
    return [
        xav_amir_pos("air-mir-pos-r28-handler-r11-rewritten", "xfn_r28_pos_2", 1, True, [0, "xfn_r28_pos_2"], [18, 5], [1, 5, 4], [20, 1], [12, 4, 8], [142, 5, -16, 7], [70, 1, 208], [10, 1, 0], [5, "e", 9], [14, 2, 1, 32], [70, 0, 0], [11, 0, 63392], [22, 2, 0], [5, "ae", "rt_err_catch_depth"], [7, 11], [0, 9], [70, 2, 0], [11, 2, 8704], [0, 11], [3, 2, 0, 1], [3, 2, 8, 5], [3, 2, 16, 4], [15, 0, 12], [3, 2, 24, 0], [71, 208, 2], [4, 7, 7], [9, "rt_b_cons"], [70, 11, 208], [2, 11, 11, 0], [71, 208, 11], [1, 4, 5], [19, 5], [21], [0, 12], [4, 11, 7], [3, 5, -16, 11], [1, 7, 0], [4, 6, 7], [9, "rt_b_cons"], [9, "rt_type_err"]),
        cons(
            "air-mir-pos-r28-jtbl-dispatch-arms",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_r28_pos_3",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_r28_pos_3"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [4, 1, 0],
                            [15, 10, "xjtbl_14"],
                            [44, 11, 10, 1],
                            [60, 11],
                            [0, "xjta_14"],
                            [4, 0, 7],
                            [7, 50],
                            [0, "xjtd_14"],
                            [4, 0, 15],
                            [0, 50],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ],
                        [["xjtbl_14", "xjta_14", "xjtd_14"]]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-pos-r31-alloc-clo-entry",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_r31_pos_1",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_r31_pos_1"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [15, 7, "xfn_r31_pos_1b"],
                            [4, 6, 8],
                            [4, 2, 0],
                            [4, 1, 7],
                            [9, "rt_alloc_clo"],
                            [4, 7, 7],
                            [15, 11, "xfn_r31_pos_1b"],
                            [1, 10, 11],
                            [14, 9, 10, 0],
                            [59, 9],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    ["xfn_r31_pos_1b", 0, 80, True, [[0, "xfn_r31_pos_1b"], [4, 0, 7], [21]]]
                ]
            ]
        ),
        xav_amir_pos("air-mir-pos-r31-static-tags-and-heap-entry", "xfn_r31_pos_2", 2, True, [0, "xfn_r31_pos_2"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [15, 1, "xstr_r31_pos_2"], [4, 2, 328], [14, 6, 1, 2], [3, 5, -24, 6], [15, 0, "xclo_r31_pos_2"], [11, 0, 4], [3, 5, -32, 0], [9, "rt_b_cons"], [15, 11, "xfn_r31_pos_2"], [3, 0, 8, 11], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r31-code-free-tc-loads", "xfn_r31_pos_3", 0, True, [0, "xfn_r31_pos_3"], [70, 11, 504], [22, 4, 11], [5, "be", "rt_sb_stack_err"], [18, 5], [1, 5, 4], [20, 0], [70, 10, 224], [22, 10, 4], [70, 11, 216], [70, 9, 0], [70, 8, 208], [2, 7, 9, 16], [2, 6, 9, 504], [1, 4, 5], [19, 5], [21]),
        cons(
            "air-mir-pos-r31-jtbl-restore-gap",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_r31_pos_4",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_r31_pos_4"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [12, 4, 8],
                            [142, 5, -16, 7],
                            [3, 5, -16, 0],
                            [4, 0, 1],
                            [10, 0, 2],
                            [5, "ae", "xjtd_r31_pos_4"],
                            [15, 11, "xjtbl_r31_pos_4"],
                            [44, 11, 11, 0],
                            [2, 0, 5, -16],
                            [60, 11],
                            [0, "xjta_r31_pos_4"],
                            [4, 0, 7],
                            [1, 4, 5],
                            [19, 5],
                            [21],
                            [0, "xjtd_r31_pos_4"],
                            [4, 0, 7],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ],
                        [["xjtbl_r31_pos_4", "xjta_r31_pos_4", "xjtd_r31_pos_4"]]
                    ]
                ]
            ]
        ),
        xav_amir_pos("air-mir-pos-r33-rip-data-allowlist", "xfn_r33_pos_1", 0, True, [0, "xfn_r33_pos_1"], [18, 5], [1, 5, 4], [20, 0], [16, 0, "xsym_r33_pos_1"], [16, 11, "rt_has_avx2_fma"], [28, 11, 11], [16, 11, "xpc_33_c"], [11, 11, 1], [17, "xpc_33_c", 11], [15, 10, "xstr_r33_pos_1"], [11, 10, 2], [2, 11, 10, -2], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r33-local-dot-label", "xfn_r33_pos_2", 0, True, [0, "xfn_r33_pos_2"], [18, 5], [1, 5, 4], [20, 0], [10, 7, 7], [5, "e", ".Lr33_skip"], [4, 0, 7], [7, "xjtd_r33_pos_2"], [0, ".Lr33_skip"], [1, 0, 7], [0, "xjtd_r33_pos_2"], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-o2r37-xclo-xfn-name-tag", "xfn_o2r37_pos_1", 1, True, [0, "xfn_o2r37_pos_1"], [18, 5], [1, 5, 4], [20, 1], [12, 4, 8], [142, 5, -16, 7], [15, 0, "xclo:foo_xfn_1"], [11, 0, 4], [3, 5, -16, 0], [9, "rt_b_cons"], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-o2r37-std-static-tags", "xfn_o2r37_pos_2", 2, True, [0, "xfn_o2r37_pos_2"], [18, 5], [1, 5, 4], [20, 2], [12, 4, 16], [142, 5, -16, 7], [142, 5, -24, 7], [15, 0, "std_xclo:foo_xfn_1"], [11, 0, 4], [3, 5, -16, 0], [15, 0, "std_xstr_1"], [11, 0, 2], [3, 5, -24, 0], [9, "rt_b_cons"], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-o2r37-prefixed-value-slots", "xfn_o2r37_pos_3", 2, True, [0, "xfn_o2r37_pos_3"], [18, 5], [1, 5, 4], [20, 2], [12, 4, 16], [142, 5, -16, 7], [142, 5, -24, 7], [16, 0, "std_xsym_1"], [3, 5, -16, 0], [16, 0, "o1a2b3c4d_2_xq_3"], [3, 5, -24, 0], [9, "rt_b_cons"], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-o2r37-entries-named-like-data", "xfn_o2r37_pos_4", 0, True, [0, "xfn_o2r37_pos_4"], [18, 5], [1, 5, 4], [20, 0], [4, 10, 7], [15, 11, "xfn:foo_xjtbl_1"], [59, 11], [15, 11, "std_xfn:foo_xclo_1"], [59, 11], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r16-ror64-op183", "xfn_r16r_pos_1", 0, True, [0, "xfn_r16r_pos_1"], [1, 0, 7], [183, 0, 33], [1, 1, 6], [183, 1, 1], [183, 1, 63], [21]),
        xav_amir_pos("air-mir-pos-p1c-sib-tzcnt-rmw", "xfn_p1c_pos_1", 0, True, [0, "xfn_p1c_pos_1"], [187, 0, 7, 6], [188, 7, 6, 0, 8], [189, 1, 0], [190, 7, 6, 1, 16, 26], [190, 7, 6, 2, 0, 23], [1, 0, 1], [21]),
        xav_amir_pos("air-mir-pos-t18f1-sse-sib", "xfn_t18f1_pos_1", 0, True, [0, "xfn_t18f1_pos_1"], [196, 0, 7, 6, 11, 0], [196, 15, 12, 13, 0, 3], [197, 8, 13, 12, -8, 2], [197, 9, 7, 1, 0, 1], [1, 0, 7], [21]),
        xav_amir_pos("air-mir-pos-sibvec", "xfn_sibvec_pos_1", 0, True, [0, "xfn_sibvec_pos_1"], [210, 0, 7, 6, 0, 0, 0], [210, 15, 12, 13, 8, 3, 1], [210, 8, 13, 12, -129, 0, 2], [210, 9, 7, 1, 4096, 3, 3], [211, 7, 6, 15, 0, 0, 0], [211, 7, 6, 8, 127, 3, 1], [211, 6, 7, 0, -128, 0, 2], [211, 6, 7, 9, 128, 3, 3], [1, 0, 7], [21]),
        xav_amir_pos("air-mir-pos-s2-io-fence-op186", "xfn_s2_pos_1", 0, True, [0, "xfn_s2_pos_1"], [1, 0, 7], [186, 0], [186, 1], [186, 2], [21]),
        xav_amir_pos("air-mir-pos-o2r37-quad-label-lrip-classes", "xfn_o2r37_pos_5", 0, True, [0, "xfn_o2r37_pos_5"], [18, 5], [1, 5, 4], [20, 0], [7, 30], [0, ".Ldat_o2r37_pos_5"], [47, "xstr_0"], [47, "xfn_o2r37_pos_5"], [47, "std_xclo:foo_xfn_1"], [0, 30], [1, 4, 5], [19, 5], [21]),
        xav_air_pos_builtin_clo_fixture(),
        xav_amir_pos("air-mir-pos-r61-leasib-scale3-fx", "xfn_n3r61_pos_1", 2, True, [0, "xfn_n3r61_pos_1"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 0, 0], [24, 1, 1], [148, 3, 1, 0, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r61-shl3-fx", "xfn_n3r61_pos_2", 2, True, [0, "xfn_n3r61_pos_2"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 0, 0], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r63-handler-clears-adr-rax", "xfn_n3r63_pos_1", 4, True, [0, "xfn_n3r63_pos_1"], [18, 5], [1, 5, 4], [20, 4], [18, 3], [18, 14], [18, 15], [20, 7], [70, 1, 208], [10, 1, 0], [5, "e", 9], [14, 2, 1, 32], [70, 0, 0], [11, 0, 63392], [22, 2, 0], [5, "ae", "rt_err_catch_depth"], [7, 11], [0, 9], [70, 2, 0], [11, 2, 8704], [0, 11], [3, 2, 0, 1], [3, 2, 8, 5], [3, 2, 16, 4], [15, 0, 12], [3, 2, 24, 0], [71, 208, 2], [2, 0, 5, 8], [4, 7, 7], [9, "rt_b_cons"], [70, 11, 208], [2, 11, 11, 0], [71, 208, 11], [2, 3, 5, -16], [2, 14, 5, -24], [2, 15, 5, -32], [1, 4, 5], [19, 5], [21], [0, 12], [2, 3, 5, -16], [2, 14, 5, -24], [2, 15, 5, -32], [3, 5, -40, 0], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [2, 3, 5, -16], [2, 14, 5, -24], [2, 15, 5, -32], [1, 4, 5], [19, 5], [21])
    ]

# Positive MIR fixtures 04: R65 MED-1 nil-only fxand (including across spills and and-rr) and LOW-1/LOW-2 controls.
# local
def xav_air_mir_pos_group_04() -> list[Any]:
    return [
        xav_amir_pos("air-mir-pos-r65-m01-maynil-fxand-gcslot", "xfn_n3r65_pos_1", 2, True, [0, "xfn_n3r65_pos_1"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 1, 8], [28, 2, 2], [5, "e", 77], [4, 1, 7], [0, 77], [31, 1, 1073741816], [3, 5, -24, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r65-m02-maynil-fxand-rbx", "xfn_n3r65_pos_2", 2, True, [0, "xfn_n3r65_pos_2"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 1, 8], [28, 2, 2], [5, "e", 77], [4, 1, 7], [0, 77], [31, 1, 1073741816], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r65-m03-mvdefault-cmov-fxand", "xfn_n3r65_pos_3", 2, True, [0, "xfn_n3r65_pos_3"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 2, 8], [70, 11, 216], [4, 0, 7], [10, 11, 1], [76, "le", 2, 0], [1, 1, 2], [31, 1, 1073741816], [3, 5, -24, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r65-m06-mvdefault-spill-fxand", "xfn_n3r65_pos_4", 3, True, [0, "xfn_n3r65_pos_4"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [20, 7], [20, 7], [12, 4, 64], [4, 2, 8], [70, 11, 216], [4, 0, 7], [10, 11, 1], [76, "le", 2, 0], [3, 5, -32, 2], [4, 7, 24], [9, "rt_alloc"], [0, 50], [2, 1, 5, -32], [31, 1, 1073741816], [3, 5, -24, 1], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r65-m07-nil-andrr-fx", "xfn_n3r65_pos_5", 2, True, [0, "xfn_n3r65_pos_5"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, -24], [4, 1, -8], [26, 0, 1], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r65-c01-cvt-imm", "xfn_n3r65_pos_6", 2, True, [0, "xfn_n3r65_pos_6"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 12345], [92, 0, 0], [93, 0, 0], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r65-g03-xpc-incr", "xfn_n3r65_pos_7", 2, True, [0, "xfn_n3r65_pos_7"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [16, 0, "xpc_0"], [11, 0, 1], [17, "xpc_0", 0], [16, 1, "xpc_0"], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r65-t08-gs328-imm", "xfn_n3r65_pos_8", 2, True, [0, "xfn_n3r65_pos_8"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 0, 328], [12, 0, 1000], [71, 328, 0], [5, "l", ".Lr65t08"], [70, 1, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21], [0, ".Lr65t08"], [9, "rt_sandbox_fuel_err"], [75]),
        xav_amir_pos("air-mir-pos-r65-t12-tcb-imm", "xfn_n3r65_pos_9", 2, True, [0, "xfn_n3r65_pos_9"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [4, 0, 1000], [3, 2, 216, 0], [2, 1, 2, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r67-tcb-clean-xchg73", "xfn_n3r67_pos_1", 2, True, [0, "xfn_n3r67_pos_1"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [4, 1, 1000], [73, 2, 216, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r67-tcb-clean-xmm95", "xfn_n3r67_pos_2", 2, True, [0, "xfn_n3r67_pos_2"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [95, 0, 2, 328], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r67-tcb-clean-xmmst96", "xfn_n3r67_pos_3", 2, True, [0, "xfn_n3r67_pos_3"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [4, 0, 1000], [79, 0, 0], [96, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r67-tcb-other-slot-xmm95", "xfn_n3r67_pos_4", 2, True, [0, "xfn_n3r67_pos_4"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [3, 2, 216, 0], [95, 0, 2, 32], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r69-nhr-r12r13-arith-and-call", "xfn_n3r69_pos_1", 0, True, [0, "xfn_n3r69_pos_1"], [18, 5], [1, 5, 4], [20, 1515870755], [12, 4, 32], [3, 5, -16, 12], [3, 5, -24, 13], [4, 12, 40], [34, 12, 3], [77, 12, 12, 8], [31, 12, -8], [4, 13, 16], [148, 0, 13, 12, 3, 0], [3, 5, -32, 12], [4, 7, 8], [4, 6, 16], [9, "rt_b_fxand"], [34, 12, 3], [2, 1, 5, -32], [34, 1, 3], [2, 12, 5, -16], [2, 13, 5, -24], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r69-nhr-r12-deliver-after-overwrite", "xfn_n3r69_pos_2", 0, True, [0, "xfn_n3r69_pos_2"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [4, 12, 40], [35, 12, 3], [34, 12, 3], [1, 7, 12], [1, 0, 7], [2, 12, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r69-nhr-r13-deliver-after-overwrite", "xfn_n3r69_pos_3", 0, True, [0, "xfn_n3r69_pos_3"], [18, 5], [1, 5, 4], [20, 1515870722], [12, 4, 24], [3, 5, -16, 13], [4, 13, 40], [35, 13, 3], [34, 13, 3], [1, 7, 13], [1, 0, 7], [2, 13, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r69-nhr-r12-deliver-after-call", "xfn_n3r69_pos_4", 0, True, [0, "xfn_n3r69_pos_4"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [4, 12, 40], [4, 7, 8], [4, 6, 16], [9, "rt_b_fxand"], [35, 12, 3], [34, 12, 3], [1, 7, 12], [1, 0, 7], [2, 12, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r82-nhr-r12-generic-compares", "xfn_r82_pos_1", 0, True, [0, "xfn_r82_pos_1"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [4, 12, 40], [4, 7, 8], [4, 6, 16], [9, "rt_b_ge"], [4, 7, 8], [4, 6, 16], [9, "rt_b_lt"], [4, 7, 8], [4, 6, 16], [9, "rt_b_le"], [4, 7, 8], [4, 6, 16], [9, "rt_b_gt"], [4, 7, 8], [4, 6, 16], [9, "rt_b_num_eq"], [35, 12, 3], [34, 12, 3], [1, 7, 12], [1, 0, 7], [2, 12, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r71-ctl-fixnum-xchg", "xfn_n3r71_pos_1", 2, True, [0, "xfn_n3r71_pos_1"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 1, 40], [4, 0, 48], [3, 5, -40, 0], [73, 5, -40, 1], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r71-nhr-r12-lea0-fx", "xfn_n3r71_pos_2", 0, True, [0, "xfn_n3r71_pos_2"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [4, 12, 40], [14, 7, 12, 0], [1, 0, 7], [2, 12, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r73-a5-push-add-push-fx", "xfn_n3r73_pos_1", 2, True, [0, "xfn_n3r73_pos_1"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [18, 1], [11, 4, 8], [4, 2, 8], [18, 2], [19, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r73-r1c-rc-fx-across-gc", "xfn_n3r73_pos_2", 4, True, [0, "xfn_n3r73_pos_2"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [4, 0, 8], [3, 5, -64, 0], [9, "rt_b_cons"], [2, 3, 5, -64], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r73-a6b-teardown-reframe-fresh", "xfn_n3r73_pos_3", 2, True, [0, "xfn_n3r73_pos_3"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 3, 5, -16], [1, 4, 5], [19, 5], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 1, 8], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21])
    ]

# Positive MIR fixtures 05: R75 LOW-2 benign controls paired with the need-ptr60, bsr, and nfx-nil XMM fixtures.
# local
def xav_air_mir_pos_group_05() -> list[Any]:
    callee = ["xfn_n3r75_pos_callee", 0, 80, True, [[0, "xfn_n3r75_pos_callee"], [4, 0, 8], [21]]]
    return [
        cons(
            "air-mir-pos-r75-b56dc-nil-andm8-ctl",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_n3r75_pos_1",
                        2,
                        80,
                        True,
                        [
                            [0, "xfn_n3r75_pos_1"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 2],
                            [18, 3],
                            [20, 7],
                            [12, 4, 64],
                            [9, "xfn_n3r75_pos_callee"],
                            [4, 1, 8],
                            [4, 7, 8],
                            [4, 6, 16],
                            [4, 2, 24],
                            [9, "rt_b_cons"],
                            [4, 1, 7],
                            [31, 1, -8],
                            [1, 3, 1],
                            [4, 7, 7],
                            [4, 6, 7],
                            [9, "rt_b_cons"],
                            [0, 9],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    callee
                ]
            ]
        ),
        xav_amir_pos("air-mir-pos-r75-p3d-bsr-fx-ctl", "xfn_n3r75_pos_2", 2, True, [0, "xfn_n3r75_pos_2"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 1, 16], [189, 2, 1], [13, 2, 7], [5, "ne", 9], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r75-x8-nfxnil-xmm-back-ctl", "xfn_n3r75_pos_3", 2, True, [0, "xfn_n3r75_pos_3"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 7], [3, 5, -40, 0], [95, 0, 5, -40], [80, 1, 0], [13, 1, 7], [5, "ne", 9], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21])
    ]

# Positive group 08 (W7-4; once a second definition of group 04, which silently replaced the R65..R73 group above): the
# compiler sandbox fuel ticks and the closure call shapes the x86-64 closure CFI admits.
# local
def xav_air_mir_pos_group_08() -> list[Any]:
    return [
        xav_amir_pos("air-mir-pos-w7-fuel-entry-tick", "xfn_w7p_1", 0, True, [0, "xfn_w7p_1"], [70, 11, 328], [12, 11, 1], [71, 328, 11], [5, "l", "rt_sandbox_fuel_err"], [18, 5], [1, 5, 4], [20, 0], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-w7-fuel-loop-tick", "xfn_w7p_2", 0, True, [0, "xfn_w7p_2"], [18, 5], [1, 5, 4], [20, 0], [4, 1, 0], [0, ".Lw7l"], [70, 11, 328], [12, 11, 1], [71, 328, 11], [5, "l", ".Lsbf_w7"], [11, 1, 8], [10, 1, 80], [5, "l", ".Lw7l"], [1, 4, 5], [19, 5], [21], [0, ".Lsbf_w7"], [9, "rt_sandbox_fuel_err"], [75]),
        xav_amir_pos("air-mir-pos-w7-fuel-copy-tick", "xfn_w7p_3", 0, True, [0, "xfn_w7p_3"], [70, 1, 328], [1, 2, 1], [12, 2, 3], [71, 328, 2], [5, "l", "rt_sandbox_fuel_err"], [21]),
        xav_amir_pos("air-mir-pos-w7-closure-tail-call", "xfn_w7p_4", 1, True, [0, "xfn_w7p_4"], [18, 5], [1, 5, 4], [20, 1], [20, 7], [14, 11, 7, -4], [13, 11, 7], [5, "ne", 2399], [2, 11, 7, 12], [10, 11, 1], [5, "ne", 2399], [1, 10, 7], [1, 7, 6], [1, 4, 5], [19, 5], [2, 11, 10, 4], [60, 11], [0, 2399], [3, 5, -16, 6], [4, 6, 1], [14, 2, 5, -16], [163, 11, 11], [71, 224, 11], [9, "rt_call_clo"], [142, 5, -16, 7], [70, 9, 224], [22, 9, 4], [5, "ne", 2400], [14, 9, 5, 16], [71, 224, 9], [0, 2400], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-w7-slot-guard-call", "xfn_w7p_5", 1, True, [0, "xfn_w7p_5"], [18, 5], [1, 5, 4], [20, 1], [12, 4, 8], [3, 5, -16, 7], [2, 11, 5, -16], [31, 11, 7], [10, 11, 4], [5, "ne", ".Lw7x"], [2, 11, 5, -16], [2, 11, 11, 12], [10, 11, 1], [5, "ne", ".Lw7x"], [2, 10, 5, -16], [2, 11, 10, 4], [59, 11], [0, ".Lw7x"], [142, 5, -16, 7], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r142-spill-and-guard", "xfn_r142p_1", 1, True, [0, "xfn_r142p_1"], [18, 5], [1, 5, 4], [20, 1], [12, 4, 8], [3, 5, -16, 7], [31, 7, 7], [10, 7, 4], [5, "ne", ".Lr142x"], [2, 10, 5, -16], [2, 11, 10, 4], [59, 11], [0, ".Lr142x"], [142, 5, -16, 7], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r142-prespill-reg-guard", "xfn_r142p_2", 1, True, [0, "xfn_r142p_2"], [18, 5], [1, 5, 4], [20, 1], [12, 4, 8], [3, 5, -16, 7], [10, 6, 0], [5, "e", ".Lr142x"], [14, 11, 7, -4], [13, 11, 7], [5, "ne", ".Lr142x"], [1, 7, 6], [2, 10, 5, -16], [2, 11, 10, 4], [59, 11], [0, ".Lr142x"], [142, 5, -16, 7], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r142-guard-then-spill", "xfn_r142p_3", 1, True, [0, "xfn_r142p_3"], [18, 5], [1, 5, 4], [20, 1], [12, 4, 8], [14, 11, 7, -4], [13, 11, 7], [5, "ne", ".Lr142x"], [3, 5, -16, 7], [1, 7, 6], [2, 10, 5, -16], [2, 11, 10, 4], [59, 11], [0, ".Lr142x"], [142, 5, -16, 7], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-w7-copy-before-guard", "xfn_w7p_6", 0, True, [0, "xfn_w7p_6"], [1, 1, 7], [14, 11, 7, -4], [13, 11, 7], [5, "ne", ".Lw7x"], [1, 10, 1], [2, 11, 10, 4], [60, 11], [0, ".Lw7x"], [21]),
        xav_amir_pos("air-mir-pos-w7-static-closure-call", "xfn_w7p_7", 0, True, [0, "xfn_w7p_7"], [15, 7, "xclo_w7p_7"], [11, 7, 4], [14, 11, 7, -4], [13, 11, 7], [5, "ne", ".Lw7x"], [1, 10, 7], [2, 11, 10, 4], [60, 11], [0, ".Lw7x"], [21]),
        xav_amir_pos("air-mir-pos-w7-dead-const-fastpath", "xfn_w7p_8", 0, True, [0, "xfn_w7p_8"], [4, 0, 40], [14, 11, 0, -4], [13, 11, 7], [5, "ne", ".Lw7x"], [4, 10, 40], [2, 11, 10, 4], [60, 11], [0, ".Lw7x"], [21]),
        xav_amir_pos("air-mir-pos-w7-tailguard-closure", "xfn_w7p_9", 0, True, [0, "xfn_w7p_9"], [14, 11, 7, -4], [13, 11, 7], [5, "ne", ".Lw7x"], [1, 10, 7], [2, 11, 10, 4], [4, 0, 1], [7, "rt_tail_guard"], [0, ".Lw7x"], [21]),
        xav_amir_pos("air-mir-pos-w7-tailguard-entry", "xfn_w7p_10", 0, True, [0, "xfn_w7p_10"], [15, 11, "xfn_w7p_10"], [4, 0, 1], [7, "rt_tail_guard"]),
        xav_amir_pos("air-mir-pos-w7-callclo-param", "xfn_w7p_11", 0, True, [0, "xfn_w7p_11"], [18, 5], [1, 5, 4], [20, 0], [12, 4, 8], [4, 6, 0], [4, 2, 0], [9, "rt_call_clo"], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-w7-funcall-param", "xfn_w7p_12", 1, True, [0, "xfn_w7p_12"], [18, 5], [1, 5, 4], [20, 1], [12, 4, 8], [3, 5, -16, 7], [4, 7, 1], [14, 6, 5, -16], [9, "rt_b_funcall"], [142, 5, -16, 7], [1, 4, 5], [19, 5], [21]),
        cons(
            "air-mir-pos-w7-env-self-tail",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_lam_w7p13",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_lam_w7p13"],
                            [2, 7, 10, 36],
                            [10, 7, 7],
                            [5, "e", ".Lw7q"],
                            [2, 7, 7, 15],
                            [7, "xfn_lam_w7p13"],
                            [0, ".Lw7q"],
                            [21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-pos-w9-env-self-call",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_w7p_14",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w7p_14"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [15, 7, "xfn_lam_w7p14"],
                            [4, 6, 8],
                            [4, 2, 1],
                            [4, 1, 7],
                            [9, "rt_alloc_clo"],
                            [14, 11, 0, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw7x"],
                            [1, 10, 0],
                            [4, 7, 8],
                            [2, 11, 10, 4],
                            [59, 11],
                            [0, ".Lw7x"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    [
                        "xfn_lam_w7p14",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_lam_w7p14"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [2, 0, 10, 36],
                            [10, 0, 0],
                            [5, "e", ".Lw7q"],
                            [9, "xfn_lam_w7p14"],
                            [0, ".Lw7q"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-pos-w7-unwind-call-clean",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_w7p_15",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w7p_15"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [70, 1, 208],
                            [10, 1, 0],
                            [5, "e", 9],
                            [14, 2, 1, 32],
                            [70, 0, 0],
                            [11, 0, 63392],
                            [22, 2, 0],
                            [5, "ae", "rt_err_catch_depth"],
                            [7, 11],
                            [0, 9],
                            [70, 2, 0],
                            [11, 2, 8704],
                            [0, 11],
                            [3, 2, 0, 1],
                            [3, 2, 8, 5],
                            [3, 2, 16, 4],
                            [15, 0, 12],
                            [3, 2, 24, 0],
                            [71, 208, 2],
                            [1, 7, 6],
                            [9, "rt_unwind_return"],
                            [0, 12],
                            [14, 11, 0, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw7h"],
                            [4, 1, 0],
                            [4, 2, 0],
                            [4, 9, 0],
                            [1, 10, 0],
                            [2, 11, 0, 4],
                            [59, 11],
                            [0, ".Lw7h"],
                            [9, "rt_type_err"]
                        ]
                    ]
                ]
            ]
        )
    ]

# Positive group 06 (W8-1): closure calls whose environment r10 is the very closure the code word came from (copied
# before or after the guard, loaded through a copy of r10, one of two guarded closures), and a dead closure body.
# local
def xav_air_mir_pos_group_06() -> list[Any]:
    return [
        xav_amir_pos("air-mir-pos-w8-copy-then-load", "xfn_w8p_1", 0, True, [0, "xfn_w8p_1"], [14, 11, 6, -4], [13, 11, 7], [5, "ne", ".Lw8x"], [1, 10, 6], [2, 11, 6, 4], [60, 11], [0, ".Lw8x"], [21]),
        xav_amir_pos("air-mir-pos-w8-load-via-env-copy", "xfn_w8p_2", 0, True, [0, "xfn_w8p_2"], [14, 11, 7, -4], [13, 11, 7], [5, "ne", ".Lw8x"], [1, 10, 7], [1, 2, 10], [2, 11, 2, 4], [60, 11], [0, ".Lw8x"], [21]),
        xav_amir_pos("air-mir-pos-w8-two-closures-matched", "xfn_w8p_3", 0, True, [0, "xfn_w8p_3"], [14, 11, 7, -4], [13, 11, 7], [5, "ne", ".Lw8x"], [14, 11, 6, -4], [13, 11, 7], [5, "ne", ".Lw8x"], [1, 10, 6], [2, 11, 10, 4], [60, 11], [0, ".Lw8x"], [21]),
        xav_amir_pos("air-mir-pos-w8-cmov-same-env", "xfn_w8p_4", 0, True, [0, "xfn_w8p_4"], [14, 11, 7, -4], [13, 11, 7], [5, "ne", ".Lw8x"], [1, 10, 7], [1, 1, 7], [10, 2, 0], [76, "e", 10, 1], [2, 11, 7, 4], [60, 11], [0, ".Lw8x"], [21]),
        xav_amir_pos("air-mir-pos-w8-tailguard-env", "xfn_w8p_5", 0, True, [0, "xfn_w8p_5"], [14, 11, 7, -4], [13, 11, 7], [5, "ne", ".Lw8x"], [1, 10, 7], [2, 11, 7, 4], [4, 0, 1], [7, "rt_tail_guard"], [0, ".Lw8x"], [21]),
        cons(
            "air-mir-pos-w8-dead-lambda-reader",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [["xfn_lam_w8p6", 0, 80, True, [[0, "xfn_lam_w8p6"], [2, 0, 10, 36], [21]]]]
            ]
        )
    ]

# Positive group 07: AIR tail calls the result-typing rules keep accepting (paired with negatives 756-766): a guarded or
# tagged-val tail call from a val caller, a module-defined tailcall.rt callee returning the caller's raw type or fewer
# vals, and the never-returning rt_b_error from a function with no results.
# local
def xav_air_mir_pos_group_07() -> list[Any]:
    return [
        cons(
            "air-pos-tcclo-guard-val-ret",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("c"), sym("val")], [sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("c"), sym("val")], [sym("x"), sym("val")]],
                        [
                            sym("tailcall.clo"),
                            sym("c"),
                            sym("x"),
                            [sym("attr"), sym("ret-guard"), "f64"],
                            [sym("attr"), sym("pure"), True]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-pos-tcrt-funcall-val-ret",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("c"), sym("val")], [sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("c"), sym("val")], [sym("x"), sym("val")]],
                        [sym("tailcall.rt"), [sym("sym"), sym("rt_b_funcall")], sym("c"), sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-pos-tcrt-module-raw-f64-callee-raw-f64-ret",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("rt_raw_f64"),
                    [[sym("y"), sym("f64")]],
                    sym("->"),
                    [sym("f64")],
                    [sym("block"), sym("entry"), [[sym("y"), sym("f64")]], [sym("ret"), sym("y")]]
                ],
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("f64")]],
                    sym("->"),
                    [sym("f64")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("f64")]],
                        [sym("tailcall.rt"), [sym("sym"), sym("rt_raw_f64")], sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-pos-tcrt-module-val-callee-val2-ret",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("g"),
                    [[sym("y"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("block"), sym("entry"), [[sym("y"), sym("val")]], [sym("ret"), sym("y")]]
                ],
                [
                    sym("func"),
                    sym("f"),
                    [[sym("x"), sym("val")]],
                    sym("->"),
                    [sym("val"), sym("val")],
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("x"), sym("val")]],
                        [sym("tailcall.rt"), [sym("sym"), sym("g")], sym("x")]
                    ]
                ]
            ]
        ),
        cons(
            "air-pos-tcrt-error-void-ret",
            [
                sym("air-module"),
                sym("m"),
                [
                    sym("func"),
                    sym("f"),
                    [[sym("c"), sym("val")], [sym("x"), sym("val")]],
                    sym("->"),
                    None,
                    [
                        sym("block"),
                        sym("entry"),
                        [[sym("c"), sym("val")], [sym("x"), sym("val")]],
                        [sym("tailcall.rt"), [sym("sym"), sym("rt_b_error")], sym("c"), sym("x")]
                    ]
                ]
            ]
        )
    ]

# Positive group 09 (W8-7): static closure records of functions that never read r10 (called through their code word,
# handed to a dispatcher or another function, a lambda that calls another closure), a capturing lambda reached only
# through its heap closure, and the exported record of another unit (Tier A trusts that unit's own verification).
# local
def xav_air_mir_pos_group_09() -> list[Any]:
    return [
        cons(
            "air-mir-pos-w87-sclo-codeword-call",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_w87p_1",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87p_1"],
                            [15, 7, "xclo_lam_t_8721"],
                            [11, 7, 4],
                            [14, 11, 7, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87x"],
                            [1, 10, 7],
                            [2, 11, 10, 4],
                            [60, 11],
                            [0, ".Lw87x"],
                            [21]
                        ]
                    ],
                    ["xfn_lam_8721", 0, 80, True, [[0, "xfn_lam_8721"], [1, 0, 7], [21]]]
                ]
            ]
        ),
        cons(
            "air-mir-pos-w87-sclo-callclo",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_w87p_2",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87p_2"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [15, 7, "xclo_lam_f9_8722"],
                            [11, 7, 4],
                            [4, 6, 0],
                            [4, 2, 0],
                            [9, "rt_call_clo"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    ["xfn_lam_8722", 0, 80, True, [[0, "xfn_lam_8722"], [4, 0, 8], [21]]]
                ]
            ]
        ),
        cons(
            "air-mir-pos-w87-sclo-lambda-calls-closure",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_w87p_3",
                        0,
                        80,
                        True,
                        [[0, "xfn_w87p_3"], [15, 7, "xclo_lam_t_8724"], [11, 7, 4], [7, "xfn_w87p_3b"]]
                    ],
                    [
                        "xfn_w87p_3b",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87p_3b"],
                            [14, 11, 7, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87x"],
                            [1, 10, 7],
                            [2, 11, 10, 4],
                            [60, 11],
                            [0, ".Lw87x"],
                            [21]
                        ]
                    ],
                    [
                        "xfn_lam_8724",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_lam_8724"],
                            [14, 11, 7, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87y"],
                            [1, 10, 7],
                            [2, 11, 10, 4],
                            [60, 11],
                            [0, ".Lw87y"],
                            [21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-pos-w87-sclo-heap-capturing-sibling",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_w87p_4",
                        0,
                        80,
                        True,
                        [
                            [0, "xfn_w87p_4"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [15, 7, "xfn_lam_8725"],
                            [4, 6, 8],
                            [4, 2, 8],
                            [4, 1, 7],
                            [9, "rt_alloc_clo"],
                            [14, 11, 0, -4],
                            [13, 11, 7],
                            [5, "ne", ".Lw87x"],
                            [1, 10, 0],
                            [4, 7, 8],
                            [2, 11, 10, 4],
                            [59, 11],
                            [15, 7, "xclo_lam_t_8726"],
                            [11, 7, 4],
                            [0, ".Lw87x"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    ["xfn_lam_8725", 0, 80, True, [[0, "xfn_lam_8725"], [2, 0, 10, 36], [21]]],
                    ["xfn_lam_8726", 0, 80, True, [[0, "xfn_lam_8726"], [1, 0, 7], [21]]]
                ]
            ]
        ),
        xav_amir_pos("air-mir-pos-w87-sclo-cross-unit-export", "xfn_w87p_5", 0, True, [0, "xfn_w87p_5"], [15, 0, "xclo:w87ext"], [11, 0, 4], [21]),
        cons(
            "air-mir-pos-r85d-objpfx-entries",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "o5a1_xfn:p",
                        0,
                        80,
                        True,
                        [[0, "o5a1_xfn:p"], [4, 0, 7], [5, "e", ".Lq"], [0, ".Lq"], [0, 12], [21]]
                    ],
                    ["std_xfn_3", 0, 80, True, [[0, "std_xfn_3"], [4, 0, 7], [21]]],
                    ["o12ab_2_xfn:r", 0, 80, True, [[0, "o12ab_2_xfn:r"], [4, 0, 7], [21]]],
                    ["xfn:q", 0, 80, True, [[0, "xfn:q"], [4, 0, 7], [21]]]
                ]
            ]
        ),
        xav_amir_pos("air-mir-pos-r86-fx-guard-spill-je", "xfn_r86p1", 2, True, [0, "xfn_r86p1"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 1, 7], [3, 5, -56, 1], [13, 1, 7], [5, "e", 1], [7, 9], [0, 1], [2, 0, 5, -56], [12, 0, 8], [3, 5, -24, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r86-fx-guard-spill-jne", "xfn_r86p2", 2, True, [0, "xfn_r86p2"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 1, 7], [3, 5, -56, 1], [13, 1, 7], [5, "ne", 9], [2, 0, 5, -56], [12, 0, 8], [3, 5, -24, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r86-setcc-zero-reuse", "xfn_r86p3", 2, True, [0, "xfn_r86p3"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [10, 7, 7], [140, "e", 6], [141, 6], [5, "e", 9], [3, 5, -24, 6], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_pos("air-mir-pos-r86-setcc-zero-negated", "xfn_r86p4", 2, True, [0, "xfn_r86p4"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [10, 7, 7], [140, "ne", 6], [141, 6], [5, "e", 1], [7, 9], [0, 1], [3, 5, -24, 6], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21])
    ]

# Positive group 10 (W9-3): closure bodies entered through their own closure that re-enter themselves keeping their
# entry r10 (a self rt_tail_guard, a jump back after a copy round trip), and rt_alloc_clo calls whose slot count covers
# every captured slot the body reads (directly, through a derived pointer, or none beyond the closure head).
# local
def xav_air_mir_pos_group_10() -> list[Any]:
    return [
        cons(
            "air-mir-pos-w93-alloc-exact",
            tail(xav_w93_heap(
                "",
                "xfn_w93p_1",
                "xfn_lam_9351",
                3,
                [[2, 11, 10, 4], [59, 11]],
                [xav_w93_fn("xfn_lam_9351", [[2, 0, 10, 36], [2, 1, 10, 44], [2, 2, 10, 52], [21]])]
            ))
        ),
        cons(
            "air-mir-pos-w93-alloc-head-only",
            tail(xav_w93_heap(
                "",
                "xfn_w93p_2",
                "xfn_lam_9352",
                0,
                [[2, 11, 10, 4], [59, 11]],
                [xav_w93_fn("xfn_lam_9352", [[2, 0, 10, 4], [2, 1, 10, 28], [21]])]
            ))
        ),
        cons(
            "air-mir-pos-w93-alloc-derived",
            tail(xav_w93_heap(
                "",
                "xfn_w93p_3",
                "xfn_lam_9353",
                2,
                [[2, 11, 10, 4], [59, 11]],
                [xav_w93_fn("xfn_lam_9353", [[14, 0, 10, 8], [2, 1, 0, 36], [21]])]
            ))
        ),
        cons(
            "air-mir-pos-w93-self-tailguard",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    xav_w93_fn(
                        "xfn_lam_9354",
                        [
                            [2, 0, 10, 36],
                            [10, 0, 0],
                            [5, "e", ".Lw93q"],
                            [15, 11, "xfn_lam_9354"],
                            [4, 0, 1],
                            [7, "rt_tail_guard"],
                            [0, ".Lw93q"],
                            [21]
                        ]
                    )
                ]
            ]
        ),
        cons(
            "air-mir-pos-w93-stale-env-copy-closure-call",
            tail(xav_w93_heap(
                "",
                "xfn_w93p_6",
                "xfn_lam_9356",
                1,
                [[2, 11, 10, 4], [59, 11]],
                [xav_w93_clo_reader("xfn_lam_9356", 1)]
            ))
        ),
        cons(
            "air-mir-pos-w93-alloc-arity-exact",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    xav_w93_fn(
                        "xfn_w93p_7",
                        [
                            [18, 5],
                            [1, 5, 4],
                            [20, 0],
                            [12, 4, 8],
                            [15, 7, "xfn_lam_9357"],
                            [4, 6, 2],
                            [4, 2, 0],
                            [4, 1, 7],
                            [9, "rt_alloc_clo"],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ),
                    xav_w93_fn("xfn_lam_9357", [[1, 0, 7], [23, 0, 6], [21]])
                ]
            ]
        ),
        cons(
            "air-mir-pos-w93-copy-round-trip-back-edge",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    xav_w93_fn(
                        "xfn_lam_9355",
                        [
                            [1, 1, 10],
                            [2, 0, 10, 36],
                            [1, 10, 1],
                            [10, 0, 0],
                            [5, "e", ".Lw93q"],
                            [7, "xfn_lam_9355"],
                            [0, ".Lw93q"],
                            [21]
                        ]
                    )
                ]
            ]
        )
    ]

# Hand-written MIR shapes of compiler output that earlier verifiers falsely rejected (opus-4 R13 `alien-ir-verify
# --file` triage), each paired with the negative mutants named in its comment so the suite pins both sides.
def xav_air_mir_positive_tests():
    return xav_amir_cat_segs(
        [
            xav_air_mir_pos_group_01(),
            xav_air_mir_pos_group_02(),
            xav_air_mir_pos_group_03(),
            xav_air_mir_pos_group_04(),
            xav_air_mir_pos_group_05(),
            xav_air_mir_pos_group_06(),
            xav_air_mir_pos_group_07(),
            xav_air_mir_pos_group_08(),
            xav_air_mir_pos_group_09(),
            xav_air_mir_pos_group_10()
        ],
        None
    )

# Verify every positive MIR fixture, failing on the first false rejection.
def xav_run_air_pos_rt_loop(tests: XaiNegCaseList, rt_tbls: list[Any], verbose, logs_rev: XaiStrList):
    if (tests is None):
        return (True, reverse(logs_rev), None)
    else:
        name = head(head(tests))
        ok, msg, _af, _mf, _mi = xav_verify_air_form_rt(tail(head(tests)), rt_tbls)
        if (ok is None):
            return (None, reverse(logs_rev), ("AIR positive MIR test falsely rejected: " + name + " (" + msg + ")"))
        else:
            return xav_run_air_pos_rt_loop(tail(tests), rt_tbls, verbose, (cons(("  [ACCEPT OK] " + name), logs_rev) if al_truthy(verbose) else logs_rev))

# Expected rejection reasons 01, entries 1-125 of xav-air-neg-expected, in original suite order.
# local
def xav_air_neg_expected_group_01() -> XaiStrPairList:
    return [
        cons("air-neg-missing-term", "f/entry: block does not end in a valid terminator"),
        cons("air-neg-mid-block-term", "f/entry: terminator 'ret' in middle of block"),
        cons("air-neg-bad-jump-target", "branch/jump to non-existent block 'nonexistent_blk'"),
        cons("air-neg-bad-br-target", "branch/jump to non-existent block 'missing_else'"),
        cons("air-neg-bad-block-arity", "block arg arity mismatch to 'join' (got 2, want 1)"),
        cons("air-neg-dup-ssa-def", "duplicate SSA definition of 'v0'"),
        cons("air-neg-undef-ssa-use", "use of undefined SSA value 'ghost_var'"),
        cons("air-neg-non-dom-use", "non-dominating SSA use of 'lv'"),
        cons("air-neg-p1-ptr-across-safepoint", "Rule P1 violation: derived ptr 'p' used after safepoint"),
        cons(
            "air-neg-p1-untagged-alloc",
            "Alloc-Init-Tag violation: untagged l.alloc ptr 'p' live at safepoint"
        ),
        cons(
            "air-neg-p1-ptr-passed-to-call",
            "Rule P1 violation: live heap ptr 'p' passed to safepointing call.rt"
        ),
        cons(
            "air-neg-p1-ptr-tailcall",
            "Rule P1 violation: live heap ptr 'p' passed to safepointing tailcall.rt"
        ),
        cons("air-neg-p1-lying-callee-attrs", "Rule P1 violation: derived ptr 'p' used after safepoint"),
        cons("air-mir-neg-fallthrough-eof", "xfn_aneg12@1: control falls off end of function"),
        cons("air-mir-neg-bad-jmp-target", "xfn_aneg13@1: jmp target neither local nor valid fn entry"),
        cons("air-mir-neg-missing-guard", "xfn_aneg14: missing entry stack guard"),
        cons("air-mir-neg-stack-merge", "xfn_aneg15 blk#2: MIR stack depth mismatch at merge"),
        cons(
            "air-mir-neg-r1-raw-gc-slot",
            "xfn_aneg16@10: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r1-raw-root-reg",
            "xfn_aneg17@7: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r2-float-in-gc",
            "xfn_aneg18@8: R2 violation: unboxed float/SIMD write overlaps GC-root slots"
        ),
        cons("air-mir-neg-r3-dirty-rbx", "xfn_aneg19@9: R3 violation: ret with unrestored callee-saved reg"),
        cons("air-mir-neg-r3-write-retaddr", "xfn_aneg20@7: R3/R4 write overlaps protected frame header"),
        cons(
            "air-mir-neg-r4-unframed-gc",
            "xfn_aneg21@2: R4 violation: GC-capable call rt_b_cons without counted frame header"
        ),
        cons("air-mir-neg-r4-nslots-oob", "xfn_aneg22@5: R4 violation: nslots=40 exceeds allocated stack"),
        cons(
            "air-mir-neg-launder-shr8-sub8",
            "xfn_aneg23@11: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-launder-nil-imul",
            "xfn_aneg24@11: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-launder-or-fx-nil",
            "xfn_aneg24b@13: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-launder-lea-fx-disp",
            "xfn_aneg24c@12: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-jtbl-clobber-spoof",
            "xfn_aneg25@10: R3 violation: indirect tail jmp-r with rsp=-88"
        ),
        cons(
            "air-mir-neg-fx-guard-self-fallthrough",
            "xfn_aneg26@16: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r1-atomic-gc-slot",
            "xfn_aneg27@9: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-hdr-mask-rbp-launder",
            "xfn_aneg28@10: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-nongc-call-clobbers-r12b",
            "xfn_aneg29@9: unauthorized write to nursery pointer r12"
        ),
        cons(
            "air-mir-neg-nongc-call-clobbers-amask",
            "xfn_aneg30@11: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-call-clobbered-rcx-gc-slot",
            "xfn_aneg31@9: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons("air-mir-neg-lea-neg-r12-rewind", "xfn_aneg32@8: unauthorized write to nursery pointer r12"),
        cons("air-mir-neg-r5-8-add-rsp-smash", "xfn_aneg33@7: invalid add rsp, 88"),
        cons(
            "air-mir-neg-r5-9-corrupt-gc-ptr",
            "xfn_aneg34@10: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r5-9-codeptr-gc",
            "xfn_aneg35@8: rip-relative label address escapes into a frame slot"
        ),
        cons("air-mir-neg-rev-h1-epilogue-add-rsp-rbp", "xfn_aneg36@8: invalid add rsp, 8"),
        cons(
            "air-mir-neg-rev-h1-preframe-pop-rbp",
            "xfn_aneg37@2: R3/R4 violation: pop rises above saved rbp slot"
        ),
        cons(
            "air-mir-neg-rev-h3-and-ri-tag-forge",
            "xfn_aneg38@10: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-rev-h3-not-r-tag-forge",
            "xfn_aneg39@10: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-rev-h3-neg-nil-tag-forge",
            "xfn_aneg40@10: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-rev-h3-lea-sib-nil-forge",
            "xfn_aneg41@10: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-rev-m2-xstr-code-lbl",
            "xfn_aneg42@7: forbidden label definition outside the user code namespaces: xstr_mir_code"
        ),
        cons(
            "air-mir-neg-gcd-count-covers-uninit",
            "xfn_aneg43@8: GC slot count 4 covers a raw/uninit slot"
        ),
        cons(
            "air-mir-neg-gcd-count-covers-stale",
            "xfn_aneg44@13: GC slot count 4 covers a raw/uninit slot"
        ),
        cons(
            "air-mir-neg-gcd-count-below-roots",
            "xfn_aneg45@8: GC slot count 2 below the saved callee roots"
        ),
        cons(
            "air-mir-neg-gcd-live-slot-uncounted",
            "xfn_aneg46@15: read of a GC slot never written or left unscanned"
        ),
        cons(
            "air-mir-neg-gcd-read-never-written",
            "xfn_aneg47@8: read of a GC slot never written or left unscanned"
        ),
        cons(
            "air-mir-neg-gcd-merge-raw-in-scanned-slot",
            "xfn_aneg48@17: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-gcd-staged-outside-window",
            "xfn_aneg49@9: address of GC slot [rbp-40] escapes outside the counted window"
        ),
        cons(
            "air-mir-neg-gcd-count-above-limit",
            "xfn_aneg50@8: GC slot count 55 above the running-count limit 50"
        ),
        cons(
            "air-mir-neg-gcd-stale-movss-launder",
            "xfn_aneg51@17: read of a GC slot never written or left unscanned"
        ),
        cons(
            "air-mir-neg-gcd-unaligned-movsd-stale",
            "xfn_aneg52@17: read of a GC slot never written or left unscanned"
        ),
        cons(
            "air-mir-neg-gcd-partial-gpr-below-window",
            "xfn_aneg53@14: GC slot count 5 covers a raw/uninit slot"
        ),
        cons("air-neg-catch-nonhandler", "h.catch.enter target 'hnd' must carry (attrs handler)"),
        cons("air-neg-catch-ptr-param", "block arg arity mismatch to 'hnd' (got 0, want 1)"),
        cons(
            "air-mir-neg-untag-rbp-launder",
            "xfn_aneg55@11: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-untag-raw-launder",
            "xfn_aneg56@13: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-untag-fx-launder",
            "xfn_aneg57@13: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-untag-rbp-copy",
            "xfn_aneg58@12: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-untag-r13-copy",
            "xfn_aneg59@13: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-n22-rbp-write-fallthrough",
            "xfn_aneg60@10: unauthorized write to frame pointer rbp"
        ),
        cons(
            "air-mir-neg-n22-rbp-write-no-catch-prov",
            "xfn_aneg61@13: catch chain gs:[208] set to a value that is not a catch record"
        ),
        cons(
            "air-mir-neg-n22-rbp-write-r9-clobbered",
            "xfn_aneg62@16: catch chain gs:[208] set to a value that is not a catch record"
        ),
        cons(
            "air-mir-neg-n22-rbp-write-bad-merge",
            "xfn_aneg63@21: catch chain gs:[208] set to a value that is not a catch record"
        ),
        cons(
            "air-mir-neg-n22-tail-missing-jmp",
            "xfn_aneg64@13: frame-derived address escapes through a memory store"
        ),
        cons("air-mir-neg-n22-arena-and-rsp-no-prov", "xfn_aneg65@14: unauthorized write to rsp"),
        cons(
            "air-mir-neg-n22-arena-wrong-callee",
            "xfn_aneg66@14: thread-context address escapes through push"
        ),
        cons(
            "air-mir-neg-n22-mv-recv-unguarded-rdx",
            "xfn_aneg67@35: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-n22-mv-cmov-raw-launder",
            "xfn_aneg68@43: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons("air-mir-neg-jtbl-own-arm-raw", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-jtbl-alias-raw", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-cond-tail-framed", "R3 violation: conditional tail jcc to xfn_actgt71"),
        cons("air-mir-neg-cond-tail-rbp-saved", "R3 violation: conditional tail jcc to xfn_actgt72"),
        cons("air-mir-neg-cond-tail-dirty-rbx", "R3 violation: conditional tail jcc to xfn_actgt73"),
        cons("air-mir-neg-cond-tail-not-entry", "xfn_aneg74@2: jcc target"),
        cons("air-mir-neg-funcall-mv-unclamped-rdx", "R1 violation: raw/uninit value live in GC-root slot"),
        cons(
            "air-mir-neg-r203-rbp0-launder",
            "xfn_aneg76@12: frame-derived address escapes through a memory store"
        ),
        cons("air-mir-neg-r203-tls16-launder", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-r203-uninit-launder", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-r203-hdr-word-launder", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-r203-retaddr-gc-slot", "R1 violation: raw/uninit value live in GC-root slot"),
        cons(
            "air-mir-neg-r203-sib-frame-retaddr",
            "xfn_aneg81@9: frame-derived address escapes through a memory store"
        ),
        cons("air-mir-neg-r203-hdr-gc-slot", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-r203-pop-uninit", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-shape-bigint-opcode", "xfn_aneg84"),
        cons("air-mir-neg-shape-bigint-meta-ngc", "xfn_aneg85"),
        cons(
            "air-mir-neg-jtbl-nometa-unnumbered-arm",
            "xfn_aneg86@10: jump-table dispatch xjtbl_3 missing jump-table metadata"
        ),
        cons(
            "air-mir-neg-jtbl-nometa-cross-table",
            "xfn_aneg87@10: jump-table dispatch xjtbl_3 missing jump-table metadata"
        ),
        cons("air-mir-neg-jtbl-meta-unaccounted-arm", "xfn_aneg88"),
        cons("air-mir-neg-jtbl-meta-missing-table", "xfn_aneg89"),
        cons("air-mir-neg-jtbl-meta-unreached-table", "xfn_aneg90"),
        cons("air-mir-neg-jtbl-meta-unknown-target", "xfn_aneg91"),
        cons("air-mir-neg-imul-mov-imm-param", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-imul-mov-imm-any", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-imul-mov-imm-bigint-odd", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-r203-tc-unaligned-233", "R1 violation: raw/uninit value live in GC-root slot"),
        cons(
            "air-mir-neg-r203-tc-unaligned-260-launder",
            "xfn_aneg95@12: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r203-unframed-rsp-overlap-launder",
            "R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r203-unframed-rsp-overlap-direct",
            "R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons("air-mir-neg-r203-rbp-copy-retaddr", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-r203-rbp-lea-retaddr", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-r203-rbp-add-retaddr", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-r203-rbp-sub-retaddr", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-r203-unframed-rsp-copy", "R1 violation: raw/uninit value live in GC-root slot"),
        cons("air-mir-neg-r203-rbp-copy-launder", "R1 violation: raw/uninit value live in GC-root slot"),
        cons(
            "air-mir-neg-r203-rsp-copy-across-frame",
            "R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r203-rbp-chain-saved-rbp",
            "xfn_aneg105@10: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r203-rbp-cmov-copy",
            "xfn_aneg106@10: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r203-rbp-add-rr",
            "xfn_aneg107@10: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r203-rbp-and-raw",
            "xfn_aneg108@10: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r203-rbp-lea-sib",
            "xfn_aneg109@9: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r203-unframed-rsp-unaligned",
            "R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-deep-movsd-reload",
            "xfn_aneg112@13: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-deep-partial-reload",
            "xfn_aneg113@13: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-misaligned-load-launder",
            "xfn_aneg114@12: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-xchg-dest-launder",
            "xfn_aneg115@12: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-xadd-dest-launder",
            "xfn_aneg116@12: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-cmpxchg-dest-launder",
            "xfn_aneg117@13: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-gcd-xchg-read-never-written",
            "xfn_aneg118@9: read of a GC slot never written or left unscanned"
        ),
        cons(
            "air-mir-neg-gcd-xchg-read-partial-uninit",
            "xfn_aneg119@11: read of a GC slot never written or left unscanned"
        ),
        cons(
            "air-mir-neg-count-word-launder",
            "xfn_aneg120@9: R1 violation: raw/uninit value live in GC-root slot"
        )
    ]

# Expected rejection reasons 02, entries 126-247 of xav-air-neg-expected, in original suite order.
# local
def xav_air_neg_expected_group_02() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-uninit-gc-load-launder",
            "xfn_aneg121@11: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-uninit-gc-xchg-launder",
            "xfn_aneg122@12: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-unframed-saved-rbp-launder",
            "xfn_aneg126@8: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-unframed-stack-launder",
            "xfn_aneg127@13: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-unframed-push-pop-raw",
            "xfn_aneg128@11: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-gcd-pop-uninit",
            "xfn_aneg129@8: read of a GC slot never written or left unscanned"
        ),
        cons(
            "air-mir-neg-gcd-lea-rsp-outside-window",
            "xfn_aneg130@10: address of GC slot [rbp-40] escapes outside the counted window"
        ),
        cons(
            "air-mir-neg-xgetbv-launder",
            "xfn_aneg131@9: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-cpuid-launder",
            "xfn_aneg132@10: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-rdtsc-launder",
            "xfn_aneg133@9: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-pop-rbp-launder",
            "xfn_aneg134@12: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-unframed-caller-arg-launder",
            "xfn_aneg135@8: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-fx-guard-vk-other-reg",
            "xfn_aneg123@13: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-lea-rip-base-overwritten",
            "xfn_aneg124@11: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-copy-eq-one-pred",
            "xfn_aneg125@20: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-slot-overwritten-raw",
            "xfn_aneg136@22: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-slot-merge-tagged",
            "xfn_aneg137@23: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-guard-slot-other-slot",
            "xfn_aneg138@15: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-flag-polarity",
            "xfn_aneg139@24: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-flag-witness-killed",
            "xfn_aneg140@24: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-flag-sete-ne",
            "xfn_aneg141@24: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-flag-redefined",
            "xfn_aneg142@24: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons("air-mir-neg-empty-air-with-mir", "[neg AIR-H] air-module contains zero functions"),
        cons(
            "air-mir-neg-fx-guard-rbp-copy",
            "xfn_aneg144@10: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-fx-guard-alloc-copy",
            "xfn_aneg145@11: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-slot-rbp-copy",
            "xfn_aneg146@10: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-fx-guard-slot-raw-slot",
            "xfn_aneg147@16: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-copy-eq-handler-path",
            "xfn_aneg148@45: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-flag-handler-path",
            "xfn_aneg149@48: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-slot-stale-at-handler",
            "xfn_aneg150@45: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-guard-rbp-imul-launder",
            "xfn_aneg151@12: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-fx-guard-alloc-imul-launder",
            "xfn_aneg152@13: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-slot-rbp-imul-launder",
            "xfn_aneg153@12: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-zero-guard-polarity",
            "xfn_aneg154@13: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-zero-guard-rbp-copy",
            "xfn_aneg155@12: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-fixconst-guard-nontag0",
            "xfn_aneg146@12: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fixconst-guard-polarity",
            "xfn_aneg147@12: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-zero-guard-copy-clobbered",
            "xfn_aneg148@13: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-guard-untag-ptr",
            "xfn_aneg149@12: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-fx-guard-untag-imul-launder",
            "xfn_aneg150@14: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-rdgsbase-launder",
            "xfn_aneg151@8: forbidden rdgsbase: the GS base is the thread-context pointer"
        ),
        cons("air-mir-neg-wrgsbase-bad-reg", "xfn_aneg152@7: invalid FSGSBASE reg operand in op 178"),
        cons("air-neg-r16-addr-dst-i64", "f/entry: l.addr must produce exactly 1 ptr destination"),
        cons("air-neg-r16-addr-dst-val", "f/entry: l.addr must produce exactly 1 ptr destination"),
        cons("air-neg-r16-unknown-op", "f/entry: unknown AIR op 'h.bogus.alloc'"),
        cons(
            "air-neg-r16-priv-ptr-launder",
            "f/entry: privileged AIR op 'l.ptr.to.i64' requires a privileged module"
        ),
        cons(
            "air-neg-r16-priv-val-from-bits",
            "f/entry: privileged AIR op 'l.val.from.i64' requires a privileged module"
        ),
        cons("air-neg-r16-edge-ptr-to-i64", "f/entry: edge to 'nxt' operand 0 must be i64 (got ptr)"),
        cons("air-neg-r16-ret-raw-bits", "f/entry: ret operand 0 must be val (got i64)"),
        cons("air-neg-r16-call-arg-type", "f/entry: call argument operand 0 must be val (got i64)"),
        cons("air-neg-r16-br-val-cond", "f/entry: br condition must be b1 (got val)"),
        cons(
            "air-neg-r16-entry-extra-param",
            "f: entry block parameters must be empty or mirror the function parameters"
        ),
        cons("air-neg-r16-tag-non-ptr", "f/entry: l.tag operand must be ptr (got i64)"),
        cons("air-neg-r16-const-ptr-dst", "f/entry: h.const must produce exactly 1 val destination"),
        cons("air-neg-r16-op-arity", "f/entry: AIR op 'h.add' arity mismatch (got 3 operands)"),
        cons("air-neg-r16-empty-dump", "empty xa-air-mir-dump (no AIR or MIR input)"),
        cons("air-neg-r16-unknown-item", "unknown air-module item: (junk 1)"),
        cons("air-mir-neg-r16-bigint-imm64", "xfn_aneg171@11: R3 violation: ret with non-zero rsp=-8"),
        cons(
            "air-neg-r16-ptr-through-memory",
            "f/entry: l.store moves a raw ptr through memory or the TC block, which Rule P1 cannot track"
        ),
        cons("air-neg-r16-trailing-form", "unexpected top-level forms after the AIR dump in self-test"),
        cons("air-neg-r26-h1-ptr-via-i64-memory", "f/entry: l.store stored value must be i64 (got ptr)"),
        cons("air-neg-r26-h1-load-ptr-dst", "f/entry: l.load destination type ptr mismatches (type i64)"),
        cons("air-neg-r26-h1-xchg-ptr", "f/entry: l.xchg value must be i64 (got ptr)"),
        cons("air-neg-r26-h2-tc-ptr-launder", "f/entry: Unknown or invalid TC slot in l.tc.store"),
        cons(
            "air-neg-r26-h2-tc-public-slot-ptr",
            "f/entry: l.tc.store cannot store a raw ptr (it would leave SSA and escape Rule P1)"
        ),
        cons(
            "air-neg-r26-h2-tc-ptr-dst",
            "f/entry: l.tc.load cannot define a ptr destination (a raw ptr never crosses the TC block)"
        ),
        cons(
            "air-neg-r26-h2-tc-scanned-raw",
            "f/entry: Cannot store non-val type i64 into GC-scanned TC slot extra-args"
        ),
        cons(
            "air-neg-r26-h2-tc-privileged-slot",
            "f/entry: l.tc.load on privileged TC slot requires privileged module: nursery-start"
        ),
        cons("air-neg-r26-h3-bitcast-val", "f/entry: Illegal l.bitcast between i64 and val"),
        cons("air-neg-r26-h3-raw-int-ptr", "f/entry: l.add operand 0 must be raw-int (got ptr)"),
        cons("air-neg-r26-h3-raw-int-val-dst", "f/entry: l.add must produce exactly 1 raw-int destination"),
        cons("air-neg-r26-h3-select-val", "f/entry: l.select arm types must match its destination type"),
        cons(
            "air-neg-r26-m1-tailcall-ret-type",
            "f/entry: tailcall to g return types do not match the caller's result types"
        ),
        cons(
            "air-neg-r26-l1-call-rt-ptr-dst",
            "f/entry: call.rt cannot define a ptr destination (its result types are unchecked)"
        ),
        cons("air-neg-r26-l1-call-clo-ptr-dst", "f/entry: call.clo destination 'p' must be val (got ptr)"),
        cons(
            "air-neg-r26-l1-handler-omit-unit",
            "hnd/entry: handler edge to 'hnd' omits its arguments but the target has non-val parameters"
        ),
        cons("air-neg-t2-str-call-missing-abi", "caller: call to callee missing required (abi ...) clause"),
        cons("air-neg-r26-nogc-call-rt", "f/entry: Rule P1 violation: derived ptr 'p' used after safepoint"),
        cons(
            "air-neg-r26-nogc-tailcall-rt",
            "f/entry: Rule P1 violation: live heap ptr 'p' passed to safepointing tailcall.rt"
        ),
        cons(
            "air-neg-r26-privileged-module",
            "air-module declares the privileged attr: alien-ir-verify checks unprivileged modules only"
        ),
        cons("air-neg-r26-catch-ret-ptr", "f/entry: h.catch-ret operand 0 must be val (got ptr)"),
        cons("air-neg-r26-switch-ptr", "f/entry: switch scrutinee must be val-or-raw-int (got ptr)"),
        cons("air-neg-r26-zext-val-dst", "f/entry: l.zext must produce exactly 1 raw-int destination"),
        cons("air-neg-r26-fadd-val-dst", "f/entry: l.fadd must produce exactly 1 float destination"),
        cons("air-neg-r26-closure-capture-ptr", "f/entry: h.clo.new operand 1 must be val (got ptr)"),
        cons(
            "air-neg-r26-closure-raw-sig",
            "f/entry: h.clo.new target g must have an all-val signature (closure calls are untyped)"
        ),
        cons(
            "air-neg-r26-ptr-result-sig",
            "f: function result cannot be a raw ptr (Rule P1 tracks ptrs within one function only)"
        ),
        cons(
            "air-neg-r26-call-unknown-fn",
            "f/entry: call target must be a function of this module (got ext_fn)"
        ),
        cons(
            "air-neg-r26-tailcall-unknown-fn",
            "f/entry: tailcall target must be a function of this module (got ext_fn)"
        ),
        cons("air-neg-r26-cycles-val-dst", "f/entry: l.cycles must produce exactly 1 i64 destination"),
        cons("air-neg-r26-term-as-inst", "f/entry: terminator 'unreachable' used as an instruction"),
        cons(
            "air-neg-r26-invalid-dst-type",
            "f/entry: call.rt destination 'p' has invalid AIR type pointer"
        ),
        cons("air-neg-r26-var-results-raw", "f: var-results requires eight val result slots"),
        cons(
            "air-neg-r26-ret-guard-raw-target",
            "f/entry: tailcall.rt ret-guard target must return tagged val: rt_raw_word"
        ),
        cons(
            "air-neg-r26-catch-enter-non-blk",
            "f/entry: h.catch.enter requires exactly 1 (blk HANDLER) argument"
        ),
        cons("air-neg-r26-cas-ptr", "f/entry: l.cas new value must be i64 (got ptr)"),
        cons("air-neg-r26-store-wb-raw", "f/entry: l.store.wb value must be val (got i64)"),
        cons("air-neg-r26-h-op-ptr-arg", "f/entry: h.cons operand 0 must be val (got ptr)"),
        cons(
            "air-neg-r26-handler-ptr-param",
            "f/entry: handler block 'hnd' cannot take a raw ptr parameter (it is entered after a safepoint)"
        ),
        cons(
            "air-neg-r29-h1-dead-priv-op",
            "f/dead: privileged AIR op 'l.hp.set' requires a privileged module"
        ),
        cons("air-neg-r29-h1-dead-type-err", "f/dead: l.add must produce exactly 1 raw-int destination"),
        cons("air-neg-r29-h1-dead-unknown-op", "f/dead: unknown AIR op 'l.bogus.dead'"),
        cons("air-neg-r29-h2-clo-new-raw-cap", "f/entry: h.clo.new operand 1 must be val (got i64)"),
        cons(
            "air-neg-r29-h2-clo-new-unknown-fn",
            "f/entry: h.clo.new target must be a module function or 0-capture builtin closure (got nonexistent_rt_fn)"
        ),
        cons(
            "air-neg-r29-h2-clo-new-builtin-cap",
            "f/entry: h.clo.new target must be a module function or 0-capture builtin closure (got car)"
        ),
        cons("air-neg-r29-h2-call-clo-raw-dst", "f/entry: call.clo destination 'r' must be val (got i64)"),
        cons("air-neg-r29-h2-call-clo-raw-arg", "f/entry: call.clo operand 1 must be val (got i64)"),
        cons("air-neg-r29-h2-call-clo-raw-callee", "f/entry: call.clo operand 0 must be val (got i64)"),
        cons(
            "air-neg-r29-h2-tailcall-clo-raw-ret",
            "f/entry: tailcall.clo requires an all-val caller return signature"
        ),
        cons("air-neg-r29-h2-tailcall-clo-raw-arg", "f/entry: tailcall.clo operand 1 must be val (got i64)"),
        cons("air-neg-r29-h2-mv-call-raw-dst", "f/entry: h.mv.call destination 'r' must be val (got i64)"),
        cons("air-neg-r29-h2-mv-call-raw-arg", "f/entry: h.mv.call operand 1 must be val (got i64)"),
        cons(
            "air-neg-r29-h2-arena-exit-raw-dst",
            "f/entry: h.arena.exit destination 'r' must be val (got i64)"
        ),
        cons(
            "air-neg-r29-l1-struct-get-raw-dst",
            "f/entry: h.struct.get must produce exactly 1 val destination"
        ),
        cons("air-neg-r29-l1-case-raw-scrut", "f/entry: h.case scrutinee must be val (got i64)"),
        cons("air-neg-r29-l1-case-raw-dst", "f/entry: h.case destination 'r' must be val (got i64)"),
        cons("air-mir-neg-frame-copy-sib-base", "xfn_frame_sib_base@6: forbidden SIB store via rcx"),
        cons(
            "air-mir-neg-frame-copy-sib-index",
            "xfn_frame_sib_index@6: forbidden SIB store with frame-derived index"
        ),
        cons(
            "air-mir-neg-frame-address-spill",
            "xfn_frame_addr_spill@6: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-frame-address-push",
            "xfn_frame_addr_push@5: frame-derived address escapes through push"
        ),
        cons(
            "air-mir-neg-frame-copy-ambiguous-base",
            "xfn_frame_ambiguous@12: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-frame-copy-retaddr",
            "xfn_frame_retaddr_copy@7: R3/R4 write overlaps protected frame header/retaddr"
        ),
        cons(
            "air-mir-neg-frame-copy-saved-cs",
            "xfn_frame_saved_cs_copy@7: R3/R4 write overwrites saved callee-saved register slot"
        )
    ]

# Expected rejection reasons 03, entries 248-372 of xav-air-neg-expected, in original suite order.
# local
def xav_air_neg_expected_group_03() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-frame-copy-r2-float",
            "xfn_frame_r2_float_copy@7: R2 violation: unboxed float/SIMD write overlaps GC-root slots"
        ),
        cons(
            "air-mir-neg-frame-copy-unframed-retaddr",
            "xfn_frame_unframed_retaddr@2: unframed write overlaps saved rbp/caller frame"
        ),
        cons(
            "air-mir-neg-frame-copy-count-hdr",
            "xfn_frame_count_hdr_copy@6: R3/R4 write overlaps protected frame header/retaddr"
        ),
        cons(
            "air-mir-neg-frame-spill-heap",
            "xfn_frame_spill_heap@7: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-frame-spill-gs",
            "xfn_frame_spill_gs@7: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-frame-spill-partial",
            "xfn_frame_spill_partial@8: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-frame-xmm-cvt",
            "xfn_frame_xmm_cvt@7: frame-derived address escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-frame-xmm-movq",
            "xfn_frame_xmm_movq@7: frame-derived address escapes into an XMM register"
        ),
        cons("air-mir-neg-frame-xor-sib", "xfn_frame_xor_sib@8: forbidden SIB store via rcx"),
        cons(
            "air-mir-neg-frame-xor-gc",
            "xfn_frame_xor_gc@9: store through frame-derived address of unknown offset"
        ),
        cons("air-mir-neg-frame-or-sib", "xfn_frame_or_sib@8: forbidden SIB store via rcx"),
        cons(
            "air-mir-neg-frame-imul-gc",
            "xfn_frame_imul_gc@9: store through frame-derived address of unknown offset"
        ),
        cons("air-mir-neg-frame-shift-sib", "xfn_frame_shift_sib@8: forbidden SIB store via rcx"),
        cons("air-mir-neg-frame-halves-sib", "xfn_frame_halves_sib@11: forbidden SIB store via rcx"),
        cons("air-mir-neg-frame-neg-sib", "xfn_frame_neg_sib@9: forbidden SIB store via rcx"),
        cons(
            "air-mir-neg-frame-lea-raw-base",
            "xfn_frame_lea_raw_base@9: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-frame-spill-rip",
            "xfn_frame_spill_rip@7: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-frame-spill-word",
            "xfn_frame_spill_word@7: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-frame-spill-byte",
            "xfn_frame_spill_byte@7: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-frame-spill-sib-data",
            "xfn_frame_spill_sib_data@7: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-frame-spill-xchg",
            "xfn_frame_spill_xchg@7: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-frame-push-rsp",
            "xfn_frame_push_rsp@1: frame-derived address escapes through push"
        ),
        cons(
            "air-mir-neg-frame-catch-save-other-base",
            "xfn_frame_catch_other@6: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-frame-catch-save-wrong-off",
            "xfn_frame_catch_wrong_off@8: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-frame-catch-save-copy",
            "xfn_frame_catch_copy@9: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-frame-catch-save-fake-slot",
            "xfn_frame_catch_fake@8: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-frame-mv-marker-wrong-off",
            "xfn_frame_mv_wrong_off@7: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-frame-mv-marker-wrong-slot",
            "xfn_frame_mv_wrong_slot@7: frame-derived address escapes through a memory store"
        ),
        cons("air-mir-neg-frame-rep-movs", "xfn_frame_rep_movs@8: rep movs through a frame-derived rsi/rdi"),
        cons(
            "air-mir-neg-frame-syscall-arg",
            "xfn_frame_syscall_arg@10: frame-derived address passed to syscall"
        ),
        cons(
            "air-mir-neg-frame-tc-stack-word",
            "xfn_frame_tc_stack_word@7: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-frame-stale-copy",
            "xfn_frame_stale_copy@9: unframed write overlaps saved rbp/caller frame"
        ),
        cons(
            "air-mir-neg-frame-pop-rbp-rbx",
            "xfn_frame_pop_rbp_rbx@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-frame-guard-rbx",
            "xfn_frame_guard_rbx@10: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-frame-guard-imul-rbx",
            "xfn_frame_guard_imul_rbx@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-frame-zero-guard-rbx",
            "xfn_frame_zero_guard_rbx@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-frame-catch-chain-forged",
            "xfn_frame_chain_forged@6: catch chain gs:[208] set to a value that is not a catch record"
        ),
        cons(
            "air-mir-neg-frame-catch-chain-imm",
            "xfn_frame_chain_imm@6: catch chain gs:[208] cleared or set to a value that is not a catch record"
        ),
        cons(
            "air-mir-neg-frame-n22-no-prov-rbp",
            "xfn_frame_n22_no_prov@12: unauthorized write to frame pointer rbp"
        ),
        cons(
            "air-mir-neg-frame-n22-r9-clobbered-rbp",
            "xfn_frame_n22_r9_clobbered@15: unauthorized write to frame pointer rbp"
        ),
        cons(
            "air-mir-neg-frame-n22-bad-merge-rbp",
            "xfn_frame_n22_bad_merge@20: unauthorized write to frame pointer rbp"
        ),
        cons(
            "air-mir-neg-r30-h1-cmpxchg-retaddr",
            "xfn_r30_h1_retaddr@6: store through frame-derived address of unknown offset"
        ),
        cons("air-mir-neg-r30-h1-cmpxchg-sib", "xfn_r30_h1_sib@6: forbidden SIB store via rax"),
        cons(
            "air-mir-neg-r30-h1-cmpxchg-gc-rbp",
            "xfn_r30_h1_gc_rbp@7: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r30-h1-cmpxchg-raw-r1",
            "xfn_r30_h1_raw_r1@8: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r30-h2-forge-gs0-reg",
            "xfn_r30_h2_gs0_reg@4: forbidden write to thread-context base gs:[0]"
        ),
        cons(
            "air-mir-neg-r30-h2-forge-gs0-imm150",
            "xfn_r30_h2_gs0_imm@4: forbidden write to thread-context base gs:[0]"
        ),
        cons(
            "air-mir-neg-r30-h2-unaligned-gs0",
            "xfn_r30_h2_gs0_unaligned@4: forbidden write to thread-context base gs:[0]"
        ),
        cons(
            "air-mir-neg-r30-h2-unaligned-gs208",
            "xfn_r30_h2_gs208_unaligned@4: catch chain gs:[208] set to a value that is not a catch record"
        ),
        cons(
            "air-mir-neg-r30-m1-gcd-mov-sub",
            "xfn_r30_m1_mov_sub@7: address of GC slot [rbp-24] escapes outside the counted window (nslots=0)"
        ),
        cons(
            "air-mir-neg-r30-m1-gcd-mov-add",
            "xfn_r30_m1_mov_add@8: address of GC slot [rbp-24] escapes outside the counted window (nslots=0)"
        ),
        cons(
            "air-mir-neg-r30-m1-gcd-mov-rsp",
            "xfn_r30_m1_mov_rsp@6: address of GC slot [rbp-24] escapes outside the counted window (nslots=0)"
        ),
        cons(
            "air-mir-neg-r30-m1-gcd-lower-count",
            "xfn_r30_m1_lower_cnt@11: address of GC slot [rbp-24] escapes outside the counted window (nslots=0)"
        ),
        cons(
            "air-mir-neg-r30-l1-cslot-rbp-roundtrip",
            "xfn_r30_l1_cslot_rbp@15: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r30-l1-cslot-rsp-roundtrip",
            "xfn_r30_l1_cslot_rsp@15: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r30-l1-tcb-gs224-roundtrip",
            "xfn_r30_l1_tcb_224@8: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r30-l1-tcb-catch-slot-roundtrip",
            "xfn_r30_l1_tcb_8712@16: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r30-l1-cslot-xmm-roundtrip",
            "xfn_r30_l1_cslot_xmm@14: frame-derived address escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r30-m1-gcd-alu-sub",
            "xfn_r30_m1_alu_sub@10: frame-derived address of unknown offset in rsi escapes at GC call outside the counted window (nslots=0)"
        ),
        cons(
            "air-mir-neg-r30-m1-gcd-lea-sib",
            "xfn_r30_m1_lea_sib@9: frame-derived address of unknown offset in rsi escapes at GC call outside the counted window (nslots=0)"
        ),
        cons(
            "air-mir-neg-r33-h1-add-gs0-retaddr",
            "xfn_r33_294@6: forbidden write to thread-context base gs:[0]"
        ),
        cons(
            "air-mir-neg-r33-h1-add-gs208-chain",
            "xfn_r33_295@6: forbidden write to thread-context base gs:[0]"
        ),
        cons(
            "air-mir-neg-r33-h1-add-gs208-direct",
            "xfn_r33_296@6: catch chain gs:[208] set to a value that is not a catch record"
        ),
        cons("air-mir-neg-r33-h1-sub-gs0", "xfn_r33_297@6: forbidden write to thread-context base gs:[0]"),
        cons(
            "air-mir-neg-r33-h1-cmov-gs0",
            "xfn_r33_298@6: store through thread-context address of unknown offset"
        ),
        cons("air-mir-neg-r33-h1-lea-gs0", "xfn_r33_299@6: forbidden write to thread-context base gs:[0]"),
        cons(
            "air-mir-neg-r33-l1-cslot-laundered-reload",
            "xfn_r33_300@16: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r33-tc-join-launder",
            "xfn_r33_301@9: store through thread-context address of unknown offset"
        ),
        cons(
            "air-mir-neg-r33-tc-self-ptr-reload",
            "xfn_r33_302@6: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r33-tc-gs208-reload-via-tcb",
            "xfn_r33_303@6: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r33-tc-alu-rr",
            "xfn_r33_304@7: store through thread-context address of unknown offset"
        ),
        cons(
            "air-mir-neg-r33-tc-xmm-roundtrip",
            "xfn_r33_305@5: thread-context address escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r33-tc-xmm-load-gs0",
            "xfn_r33_306@5: frame-derived address escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r33-tc-unaligned-gs-load",
            "xfn_r33_307@6: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r33-tc-partial-load",
            "xfn_r33_308@6: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r33-tc-spill-roundtrip",
            "xfn_r33_309@6: thread-context address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r33-tc-push-roundtrip",
            "xfn_r33_310@5: thread-context address escapes through push"
        ),
        cons("air-mir-neg-r33-tc-sib-store", "xfn_r33_311@6: forbidden SIB store into the thread context"),
        cons("air-mir-neg-r33-tc-syscall-arg", "xfn_r33_312@8: thread-context address passed to syscall"),
        cons("air-mir-neg-r33-tc-rep-movs", "xfn_r33_313@7: rep movs through a thread-context rsi/rdi"),
        cons(
            "air-mir-neg-r33-tc-cmpxchg-rax",
            "xfn_r33_314@6: store through thread-context address of unknown offset"
        ),
        cons("air-mir-neg-r33-cslot-forged-rbp", "xfn_r33_315@13: catch record saved rbp is not rbp"),
        cons("air-mir-neg-r33-cslot-forged-rsp", "xfn_r33_316@14: catch record saved rsp is not rsp"),
        cons(
            "air-mir-neg-r33-cslot-forged-prev",
            "xfn_r33_317@13: catch record prev link is not the catch chain top"
        ),
        cons(
            "air-mir-neg-r33-cslot-active-record",
            "xfn_r33_318@8: malformed write into the free catch record"
        ),
        cons("air-mir-neg-r33-ctop-write", "xfn_r33_319@5: forbidden write into an active catch record"),
        cons(
            "air-mir-neg-r33-tcb-catch-stack-write",
            "xfn_r33_320@5: forbidden write into the catch-record stack through gs:[0]"
        ),
        cons(
            "air-mir-neg-r33-unproven-slot-install",
            "xfn_r33_321@6: catch chain gs:[208] set to a value that is not a catch record"
        ),
        cons(
            "air-mir-neg-r33-ctop-saved-rbp-reload",
            "xfn_r33_322@6: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r33-stale-ctop-slot",
            "xfn_r33_323@20: catch chain gs:[208] set to a value that is not a catch record"
        ),
        cons(
            "air-mir-neg-r33-stale-cempty-proof",
            "xfn_r33_324@30: catch chain gs:[208] set to a value that is not a catch record"
        ),
        cons(
            "air-mir-neg-r33-cslot-forged-handler",
            "xfn_r33_325@13: catch record handler is not a local code label"
        ),
        cons(
            "air-mir-neg-r33-cslot-handler-not-local",
            "xfn_r33_326@14: catch record handler is not a local code label"
        ),
        cons(
            "air-mir-neg-r48-h1-setcc-tc-retaddr",
            "xfn_r48_327@7: store through thread-context address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h1-setcc-frame-bits",
            "xfn_r48_328@23: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h1-setcc-cslot-reload",
            "xfn_r48_329@17: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h1-setcc-tc-spill",
            "xfn_r48_330@8: thread-context address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r48-h1-setcc-movzx-split",
            "xfn_r48_331@10: thread-context address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r48-h1-bsf-zero-keeps-tc",
            "xfn_r48_332@7: store through thread-context address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h1-bsr-zero-keeps-rbp",
            "xfn_r48_333@7: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h1-bsr-cmove-self",
            "xfn_r48_334@8: store through thread-context address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h1-bsr-cmovne",
            "xfn_r48_335@9: store through thread-context address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h2-gs-catch-stack-chain",
            "xfn_r48_336@13: forbidden direct gs: write into the catch-record stack"
        ),
        cons(
            "air-mir-neg-r48-h2-gs-catch-frame-hijack",
            "xfn_r48_337@4: forbidden direct gs: write into the catch-record stack"
        ),
        cons(
            "air-mir-neg-r48-h2-gs-below-tc",
            "xfn_r48_338@4: direct gs: write outside the 128 KiB thread-context block"
        ),
        cons(
            "air-mir-neg-r48-h2-gsi-above-tc",
            "xfn_r48_339@4: direct gs: write outside the 128 KiB thread-context block"
        ),
        cons(
            "air-mir-neg-r48-h2-gs-overflow-records",
            "xfn_r48_340@4: forbidden direct gs: write into the catch-record stack"
        ),
        cons(
            "air-mir-neg-r48-h3-catch-rsp-desync",
            "xfn_r48_341@20: catch record saved rsp differs from the rsp of its handler's catch edge"
        ),
        cons(
            "air-mir-neg-r48-h3-catch-rsp-desync-adj",
            "xfn_r48_342@19: catch record saved rsp differs from the rsp of its handler's catch edge"
        ),
        cons(
            "air-mir-neg-r48-h3-uninit-record-install",
            "xfn_r48_343@13: catch record installed before its four h.catch.enter fields were written"
        ),
        cons(
            "air-mir-neg-r48-h3-record-no-handler",
            "xfn_r48_344@16: catch record installed before its four h.catch.enter fields were written"
        ),
        cons(
            "air-mir-neg-r48-h3-catch-depth-loop",
            "xfn_r48_345 blk#1: MIR catch record nesting mismatch at merge"
        ),
        cons(
            "air-mir-neg-r48-h3-catch-depth-single",
            "xfn_r48_346@8: catch record slot not proven inside the catch-record stack (missing catch depth check)"
        ),
        cons(
            "air-mir-neg-r48-h3-ctop32-empty-chain",
            "xfn_r48_347@8: thread-context address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r48-h3-handler-rbx-tc",
            "xfn_r48_348@24: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h3-handler-rbx-rbp",
            "xfn_r48_349@24: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h3-handler-rbx-root",
            "xfn_r48_350@37: R1 violation: raw unboxed value in callee-saved GC root reg at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r48-h3-handler-ret-dirty",
            "xfn_r48_351@38: R3 violation: ret with unrestored callee-saved reg"
        ),
        cons(
            "air-mir-neg-r48-h4-tcb-mv-count",
            "xfn_r48_352@19: R1 violation: raw unboxed value in callee-saved GC root reg at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r48-h4-tcb-mv-xchg",
            "xfn_r48_353@20: R1 violation: raw unboxed value in callee-saved GC root reg at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r48-h5-load-sb-rbp",
            "xfn_r48_354@5: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h5-load-sb-rsp-tcb",
            "xfn_r48_355@6: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h5-tcb-sb-record",
            "xfn_r48_356@5: forbidden write to private thread-context slot gs:[344] through gs:[0]"
        ),
        cons(
            "air-mir-neg-r48-h5-gs-sb-handler",
            "xfn_r48_357@4: forbidden direct gs: write to private thread-context slot gs:[360]"
        ),
        cons(
            "air-mir-neg-r48-h5-load-sb-rbx",
            "xfn_r48_358@5: store through frame-derived address of unknown offset"
        )
    ]

# Expected rejection reasons 04, entries 373-497 of xav-air-neg-expected, in original suite order.
# local
def xav_air_neg_expected_group_04() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-r48-h5-tcb-xmm-sb",
            "xfn_r48_359@5: forbidden write to private thread-context slot gs:[344] through gs:[0]"
        ),
        cons(
            "air-mir-neg-r48-h5-gs-caps-mask",
            "xfn_r48_360@4: forbidden direct gs: write to private thread-context slot gs:[496]"
        ),
        cons(
            "air-mir-neg-r48-h5-gs-stack-limit",
            "xfn_r48_361@4: forbidden direct gs: write to private thread-context slot gs:[504]"
        ),
        cons(
            "air-mir-neg-r48-h5-tcb-sandbox-mode",
            "xfn_r48_362@5: forbidden write to private thread-context slot gs:[320] through gs:[0]"
        ),
        cons(
            "air-mir-neg-r48-h5-tcb-nursery-start",
            "xfn_r48_363@5: forbidden write to private thread-context slot gs:[16] through gs:[0]"
        ),
        cons(
            "air-mir-neg-r48-h5-gs-actor-hook",
            "xfn_r48_364@4: forbidden direct gs: write to private thread-context slot gs:[63392]"
        ),
        cons(
            "air-mir-neg-r48-h5-gs-past-mv-roots",
            "xfn_r48_365@4: forbidden direct gs: write to private thread-context slot gs:[264]"
        ),
        cons(
            "air-mir-neg-r48-h5-gs-ffi-hp",
            "xfn_r48_366@4: forbidden direct gs: write to private thread-context slot gs:[70016]"
        ),
        cons(
            "air-mir-neg-r48-h5-tcb-ffi-hp",
            "xfn_r48_367@5: forbidden write to private thread-context slot gs:[70016] through gs:[0]"
        ),
        cons(
            "air-mir-neg-r48-h5-load-overflow-prev",
            "xfn_r48_368@5: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h5-load-overflow-rbp",
            "xfn_r48_369@5: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h5-load-past-tc",
            "xfn_r48_370@5: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r48-h5-gs-argc-too-big",
            "xfn_r48_371@4: extra-argc gs:[200] set to anything but an immediate count in 0..1024"
        ),
        cons(
            "air-mir-neg-r48-h5-gs-argc-register",
            "xfn_r48_372@5: extra-argc gs:[200] set to anything but an immediate count in 0..1024"
        ),
        cons(
            "air-mir-neg-r48-h5-tcb-argc-register",
            "xfn_r48_373@6: extra-argc gs:[200] set to anything but an immediate count in 0..1024"
        ),
        cons(
            "air-mir-neg-r48-h5-tcb-argc-negative",
            "xfn_r48_374@5: extra-argc gs:[200] set to anything but an immediate count in 0..1024"
        ),
        cons(
            "air-mir-neg-r34-h1-arena-stack-rbp",
            "xfn_r34_375@6: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h1-arena-stack-rbp-tcb",
            "xfn_r34_376@7: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h1-arena-stack-ctop",
            "xfn_r34_377@7: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h1-arena-stack-xmm",
            "xfn_r34_378@6: frame-derived address escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r34-h1-acr-saved-try",
            "xfn_r34_379@5: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h1-acr-saved-try-xmm",
            "xfn_r34_380@5: frame-derived address escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r34-h1-acr-stack-base",
            "xfn_r34_381@5: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h1-acr-tc-freelist",
            "xfn_r34_382@5: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h1-acr-dirty-io-job",
            "xfn_r34_383@5: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h1-jit-root-range",
            "xfn_r34_384@5: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h1-ffi-host-gs",
            "xfn_r34_385@5: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h1-acr-actor-two-hop",
            "xfn_r34_386@5: R4 violation: load through a frame address of unknown offset in no-heap-regs function"
        ),
        cons(
            "air-mir-neg-r34-h1-unaligned-past-clean",
            "xfn_r34_387@5: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h2-tail-rbp",
            "xfn_r34_388@26: catch-return value rdi is a frame or thread-context pointer or a raw word"
        ),
        cons(
            "air-mir-neg-r34-h2-tail-tcb",
            "xfn_r34_389@26: catch-return value rdi is a frame or thread-context pointer or a raw word"
        ),
        cons(
            "air-mir-neg-r34-h2-tail-raw",
            "xfn_r34_390@31: catch-return value rdi is a frame or thread-context pointer or a raw word"
        ),
        cons(
            "air-mir-neg-r34-h2-tail-mv-raw",
            "xfn_r34_391@33: catch-return value rdx is a frame or thread-context pointer or a raw word"
        ),
        cons(
            "air-mir-neg-r34-h2-unwind-rbp",
            "xfn_r34_392@24: catch-return value rdi is a frame or thread-context pointer or a raw word"
        ),
        cons(
            "air-mir-neg-r34-h2-unwind-tcb",
            "xfn_r34_393@24: catch-return value rdi is a frame or thread-context pointer or a raw word"
        ),
        cons(
            "air-mir-neg-r34-h2-unwind-raw",
            "xfn_r34_394@29: catch-return value rdi is a frame or thread-context pointer or a raw word"
        ),
        cons(
            "air-mir-neg-r34-h2-unwind-jmp",
            "xfn_r34_395@24: catch-return value rdi is a frame or thread-context pointer or a raw word"
        ),
        cons(
            "air-mir-neg-r34-h2-unwind-jcc",
            "xfn_r34_396@25: catch-return value rdi is a frame or thread-context pointer or a raw word"
        ),
        cons(
            "air-mir-neg-r34-h2-arena-block-rdx",
            "xfn_r34_397@12: catch-return value rdx is a frame or thread-context pointer or a raw word"
        ),
        cons(
            "air-mir-neg-r34-h2-mv-root-raw",
            "xfn_r34_398@5: raw word stored into the GC-scanned mv-roots gs:[232..264)"
        ),
        cons(
            "air-mir-neg-r34-h2-mv-root-xmm",
            "xfn_r34_399@5: XMM or atomic store into the GC-scanned mv-roots gs:[232..264)"
        ),
        cons(
            "air-mir-neg-r34-h2-handler-r9",
            "xfn_r34_400@26: store through thread-context address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h2-handler-r10",
            "xfn_r34_401@26: store through thread-context address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h2-handler-rcx",
            "xfn_r34_402@27: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h2-arena-block-r10",
            "xfn_r34_403@12: h.catch-ret arena-unwind block must fall through directly to a catch-ret unwind tail"
        ),
        cons(
            "air-mir-neg-r34-h3-stale-nfx-slot",
            "xfn_r34_404@35: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r34-h3-stale-float-slot",
            "xfn_r34_405@35: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r34-h3-add-rsp-throw",
            "xfn_r34_406@33: unwind from rsp=-56 above the saved rsp=-112 of the catch record it targets"
        ),
        cons(
            "air-mir-neg-r34-h3-running-count-desync",
            "xfn_r34_407@39: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r34-h3-running-count-uaf",
            "xfn_r34_408@41: read of a GC slot never written or left unscanned across a GC call"
        ),
        cons(
            "air-mir-neg-r34-h3-ret-record-installed",
            "xfn_r34_409@25: R3 violation: ret with a catch record still installed"
        ),
        cons(
            "air-mir-neg-r34-h3-tail-record-installed",
            "xfn_r34_410@25: R3 violation: tail jmp to xfn_r34_410b with a catch record still installed"
        ),
        cons(
            "air-mir-neg-r34-h3-pop-below-entry",
            "xfn_r34_411@6: catch chain gs:[208] popped below the catch records this function installed"
        ),
        cons(
            "air-mir-neg-r34-h3-chain-cleared",
            "xfn_r34_412@4: catch chain gs:[208] cleared or set to a value that is not a catch record"
        ),
        cons(
            "air-mir-neg-r34-h3-nesting-mismatch",
            "xfn_r34_413 blk#6: MIR catch record nesting mismatch at merge"
        ),
        cons(
            "air-mir-neg-r34-h3-trap-throw-raw-root",
            "xfn_r34_414@36: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r34-h4-ctop32-null-record",
            "xfn_r34_415@10: thread-context address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r34-h4-ctop32-add-null-record",
            "xfn_r34_416@11: thread-context address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r34-h3-call-throw-r8-rbp",
            "xfn_r34_417@32: store through frame-derived address of unknown offset"
        ),
        cons(
            "air-mir-neg-r34-h3-uninstalled-handler-checked",
            "xfn_r34_418@9: R3/R4 write overlaps protected frame header/retaddr [rbp-8..+inf)"
        ),
        cons(
            "air-mir-neg-r34-extra-arg-raw",
            "xfn_r34_419@6: raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ),
        cons(
            "air-mir-neg-r34-extra-arg-tcb-raw",
            "xfn_r34_420@7: raw word stored into the GC-scanned extra-args gs:[512..8704)"
        ),
        cons(
            "air-mir-neg-r34-extra-arg-xmm",
            "xfn_r34_421@6: XMM or atomic store into the GC-scanned extra-args gs:[512..8704)"
        ),
        cons(
            "air-mir-neg-r35-h1-pop-rbp-retaddr",
            "xfn_r35_422@37: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r35-h1-pop-tcb-overwrite",
            "xfn_r35_423@37: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r35-h1-pop-stale-rslots",
            "xfn_r35_424@43: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r35-h1-pop-rc-nslots",
            "xfn_r35_425@46: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r35-h1-nested-wrong-handler",
            "xfn_r35_426@53: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r35-h1-pop-add-rsp",
            "xfn_r35_427@44: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r35-h2-tcb-328-raw",
            "xfn_r35_428@11: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r35-h2-tcb-320-plus-8-raw",
            "xfn_r35_429@12: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r35-h2-tcb-216-raw",
            "xfn_r35_430@11: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r35-h2-tcb-233-unaligned",
            "xfn_r35_431@9: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r35-h2-tcb-513-unaligned",
            "xfn_r35_432@9: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r35-h2-tcb-16-nursery",
            "xfn_r35_433@9: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r35-h2-tcb-70016-ffi-hp",
            "xfn_r35_434@9: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r35-h2-tcb-328-xchg",
            "xfn_r35_435@12: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r35-h2-tcb-328-cmpxchg",
            "xfn_r35_436@13: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r35-h2-tcb-328-untag",
            "xfn_r35_437@15: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r35-h2-ctop24-handler-r1",
            "xfn_r35_438@8: local code label escapes register file outside h.catch.enter handler slot"
        ),
        cons(
            "air-mir-neg-r35-h2-tcb-328-xadd",
            "xfn_r35_439@12: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r35-h2-sib-fp-idx-r1",
            "xfn_r35_440@9: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r35-h3-callr-unwind-rbp",
            "xfn_r35_441@25: forbidden lea-rip of trap/unwind/non-local label: rt_unwind_return"
        ),
        cons(
            "air-mir-neg-r35-h3-callr-unwind-tcb",
            "xfn_r35_442@25: forbidden lea-rip of trap/unwind/non-local label: rt_unwind_return"
        ),
        cons(
            "air-mir-neg-r35-h3-callr-unwind-raw",
            "xfn_r35_443@29: forbidden lea-rip of trap/unwind/non-local label: rt_unwind_return"
        ),
        cons(
            "air-mir-neg-r35-h3-jmpr-unwind-rbp",
            "xfn_r35_444b@1: forbidden lea-rip of trap/unwind/non-local label: rt_unwind_return"
        ),
        cons(
            "air-mir-neg-r35-h3-jmpr-unwind-raw",
            "xfn_r35_445b@2: forbidden lea-rip of trap/unwind/non-local label: rt_unwind_return"
        ),
        cons(
            "air-mir-neg-r35-h3-2fn-callr-unwind-raw",
            "xfn_r35_446b@5: forbidden lea-rip of trap/unwind/non-local label: rt_unwind_return"
        ),
        cons(
            "air-mir-neg-r35-h3-lrip-dot-ur-noar",
            "xfn_r35_447@25: forbidden lea-rip of trap/unwind/non-local label: .Lm4b_ur_noar"
        ),
        cons(
            "air-mir-neg-r35-h3-call-sb-longjmp",
            "xfn_r35_448@5: forbidden branch/call to internal runtime unwind trampoline: rt_sb_longjmp"
        ),
        cons(
            "air-mir-neg-r35-h3-call-catch-barrier",
            "xfn_r35_449@4: forbidden branch/call to internal runtime unwind trampoline: rt_catch_barrier"
        ),
        cons(
            "air-mir-neg-r35-h3-local-lbl-callr",
            "xfn_r35_450@6: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r35-h3-local-lbl-jmpr",
            "xfn_r35_451@8: forbidden indirect jmp-r to local code label"
        ),
        cons(
            "air-mir-neg-r35-h3-ctop24-reload-callr",
            "xfn_r35_452@26: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r35-h4-arena-push-rcx-rbp",
            "xfn_r35_453@12: h.catch-ret arena-unwind block must fall through directly to a catch-ret unwind tail"
        ),
        cons(
            "air-mir-neg-r35-h4-arena-push-r9-ctop",
            "xfn_r35_454@12: h.catch-ret arena-unwind block must fall through directly to a catch-ret unwind tail"
        ),
        cons(
            "air-mir-neg-r35-h4-arena-push-r10-rsp",
            "xfn_r35_455@12: h.catch-ret arena-unwind block must fall through directly to a catch-ret unwind tail"
        ),
        cons(
            "air-mir-neg-r35-h5-rc-catch-hi-above-rsp",
            "xfn_r35_456@34: unwind to saved rsp=-48 above active GC root slots (nhi=6)"
        ),
        cons("air-mir-neg-r35-h5-rc-add-rsp-hi-above-rsp", "xfn_r35_457@16: invalid add rsp, 32"),
        cons(
            "air-mir-neg-r35-h5-rc-pop-hi-above-rsp",
            "xfn_r35_458@18: R3/R4 violation: pop rises into protected frame slot"
        ),
        cons(
            "air-mir-neg-r35-cempty-nonzero-fixconst",
            "xfn_r35_459@13: thread-context address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r28-h1-handler-recurse-retaddr",
            "xfn_r28_460@35: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r28-h1-handler-recurse-after-call",
            "xfn_r28_461@39: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r28-h1-handler-r11-callr",
            "xfn_r28_462@33: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r28-h1-handler-r11-copy-callr",
            "xfn_r28_463@34: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r28-h2-xmm-handler-retaddr",
            "xfn_r28_464@24: local code label escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r28-h2-xmm-handler-r1",
            "xfn_r28_465@26: local code label escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r28-h2-movsd-ctop24-callr",
            "xfn_r28_466@24: local code label escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r28-h2-vbroadcastsd-ctop24",
            "xfn_r28_467@24: local code label escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r28-h2-movss-ctop24",
            "xfn_r28_468@24: local code label escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r28-h3-quad-label-callr",
            "xfn_r28_469@6: quad-label data word names a non-entry code label or forbidden runtime label: 12"
        ),
        cons(
            "air-mir-neg-r28-h3-inline-jtbl-callr",
            "xfn_r28_470@5: forbidden label definition outside the user code namespaces: xjtbl_6"
        ),
        cons(
            "air-mir-neg-r28-h4-tailguard-local",
            "xfn_r28_471@8: forbidden indirect transfer through rt_tail_guard to local code label in r11"
        ),
        cons(
            "air-mir-neg-r28-h4-tailguard-state-mismatch",
            "xfn_r28_472@9: forbidden indirect transfer through rt_tail_guard to local code label in r11"
        ),
        cons(
            "air-mir-neg-r28-h4-quad-tailguard",
            "xfn_r28_473@6: quad-label data word names a non-entry code label or forbidden runtime label: 12"
        ),
        cons(
            "air-mir-neg-r28-h1-registration-edge-r11",
            "xfn_r28_474@10: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r28-h2-movsd-cprev24",
            "xfn_r28_475@25: local code label escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r28-h3-jtbl-word-callr",
            "xfn_r28_476@8: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r28-h3-jtbl-rrip-callr",
            "xfn_r28_477@4: forbidden mov-rrip of a label that is no value slot, flag or counter: xjtbl_10"
        ),
        cons("air-mir-neg-r28-h3-jtbl-xmm", "xfn_r28_478@5: local code label escapes into an XMM register"),
        cons(
            "air-mir-neg-r28-h3-jtbl-store",
            "xfn_r28_479@6: store through a local code label or jump-table address"
        ),
        cons(
            "air-mir-neg-r28-h3-jtbl-rep-movs",
            "xfn_r28_480@7: rep movs through a local code label or jump-table rsi/rdi"
        ),
        cons(
            "air-mir-neg-r28-h3-foreign-label-lrip",
            "xfn_r28_481@4: rip-relative reference to another function's internal code label: 112"
        ),
        cons(
            "air-mir-neg-r28-h3-foreign-label-quad",
            "xfn_r28_482@6: quad-label data word names a non-entry code label or forbidden runtime label: 113"
        ),
        cons(
            "air-mir-neg-r28-h3-reachable-data",
            "xfn_r28_483@4: data pseudo-op 46 reached by control flow"
        )
    ]

# Expected rejection reasons 05, entries 498-622 of xav-air-neg-expected, in original suite order.
# local
def xav_air_neg_expected_group_05() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-r28-h3-syscall-rcx-callr",
            "xfn_r28_484@6: forbidden indirect call-r to local code label"
        ),
        cons("air-mir-neg-r28-h3-syscall-label-arg", "xfn_r28_485@8: local code label passed to syscall"),
        cons(
            "air-mir-neg-r28-h4-call-tailguard",
            "xfn_r28_486@6: forbidden indirect transfer through rt_tail_guard to local code label in r11"
        ),
        cons(
            "air-mir-neg-r28-h4-jmps-tailguard",
            "xfn_r28_487@8: forbidden indirect transfer through rt_tail_guard to local code label in r11"
        ),
        cons(
            "air-mir-neg-r28-h4-clone-thread-local",
            "xfn_r28_488@8: forbidden branch/call to non-user-callable runtime routine: rt_clone_thread"
        ),
        cons(
            "air-mir-neg-r28-h4-lrip-clone-thread",
            "xfn_r28_489@4: forbidden lea-rip of trap/unwind/non-local label: rt_clone_thread"
        ),
        cons(
            "air-mir-neg-r28-h4-jit-tramp-local",
            "xfn_r28_490@7: forbidden branch/call to non-user-callable runtime routine: rt_jit_invoke_tramp"
        ),
        cons(
            "air-mir-neg-r28-entry-label-mismatch",
            "xfn_r28_491: AIR MIR function must start with (0 fn-lbl)"
        ),
        cons(
            "air-mir-neg-r30-h1-cslot-m8-retaddr",
            "xfn_r30_492@29: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r30-h1-cprev-p56-retaddr",
            "xfn_r30_493@27: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r30-h1-ctop-m8-retaddr",
            "xfn_r30_494@26: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r30-h1-lea-ctop-m8-tailguard",
            "xfn_r30_495@9: forbidden indirect transfer through rt_tail_guard to local code label in r11"
        ),
        cons(
            "air-mir-neg-r30-h1-cslot-m8-r1-gc",
            "xfn_r30_496@31: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r30-h2-jtbl-rrip-deliver",
            "xfn_r30_497@26: forbidden mov-rrip of a label that is no value slot, flag or counter: xjtbl_r30_1"
        ),
        cons(
            "air-mir-neg-r30-h2-jtbl-sib-deliver",
            "xfn_r30_498@29: catch-return value rdi is a local code label or label address"
        ),
        cons(
            "air-mir-neg-r30-h2-aligned-llbl-fxguard",
            "xfn_r30_499@26: catch-return value rdi is a local code label or label address"
        ),
        cons(
            "air-mir-neg-r30-h2-aligned-llbl-inline-tail",
            "xfn_r30_500@29: catch-return value rdi is a local code label or label address"
        ),
        cons(
            "air-mir-neg-r30-h2-jtbl-rrip-deliver-r1",
            "xfn_r30_501@27: forbidden mov-rrip of a label that is no value slot, flag or counter: xjtbl_r30_6"
        ),
        cons(
            "air-mir-neg-r30-h3-gs360-callr",
            "xfn_r30_502@5: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r30-h3-tcb360-callr",
            "xfn_r30_503@6: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r30-h3-gs63392-callr",
            "xfn_r30_504@5: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r30-h3-tcb360-tailguard",
            "xfn_r30_505@8: forbidden indirect transfer through rt_tail_guard to local code label in r11"
        ),
        cons(
            "air-mir-neg-r30-h4-jtbl-call-clobber",
            "xfn_r30_506@8: R3 violation: indirect tail jmp-r with rsp=-16"
        ),
        cons(
            "air-mir-neg-r30-h4-jtbl-callr-clobber",
            "xfn_r30_507@9: R3 violation: indirect tail jmp-r with rsp=-16"
        ),
        cons(
            "air-mir-neg-r30-h4-jtbl-disp32",
            "xfn_r30_508@7: forbidden indirect jmp-r to local code label"
        ),
        cons(
            "air-mir-neg-r30-h4-lctbl-bypass-meta",
            "xfn_r30_509@5: forbidden lea-rip of a label outside the user code and static data namespaces: foo.Lctbl_1"
        ),
        cons(
            "air-mir-neg-r30-h4-lctbl-callr",
            "xfn_r30_510@5: forbidden lea-rip of a label outside the user code and static data namespaces: foo.Lctbl_1"
        ),
        cons(
            "air-mir-neg-r30-h5-alloc-clo-call-clo",
            "xfn_r30_511@8: forbidden indirect transfer through rt_alloc_clo to local code label in rdi"
        ),
        cons(
            "air-mir-neg-r30-h5-alloc-clo-reload",
            "xfn_r30_512@8: forbidden indirect transfer through rt_alloc_clo to local code label in rdi"
        ),
        cons(
            "air-mir-neg-r30-h5-pal-spawn-thread",
            "xfn_r30_513@10: forbidden branch/call to non-user-callable runtime routine: rt_pal_spawn_thread"
        ),
        cons(
            "air-mir-neg-r30-h5-pal-thread-spawn",
            "xfn_r30_514@8: forbidden branch/call to non-user-callable runtime routine: rt_pal_thread_spawn"
        ),
        cons(
            "air-mir-neg-r30-h5-pal-thread-spawn-tc",
            "xfn_r30_515@9: forbidden branch/call to non-user-callable runtime routine: rt_pal_thread_spawn_tc"
        ),
        cons(
            "air-mir-neg-r30-h5-lrip-pal-spawn-thread",
            "xfn_r30_516@4: forbidden lea-rip of trap/unwind/non-local label: rt_pal_spawn_thread"
        ),
        cons(
            "air-mir-neg-r30-h6-dup-fn-lbl",
            "xfn_r30_517: duplicate label definition xfn_r30_517 (already defined by xfn_r30_517)"
        ),
        cons(
            "air-mir-neg-r30-h6-cross-fn-dup-entry",
            "xfn_r30_518a: duplicate label definition xfn_r30_518b (already defined by xfn_r30_518b)"
        ),
        cons(
            "air-mir-neg-r30-h6-dup-local-lbl",
            "xfn_r30_519: duplicate label definition 12 (already defined by xfn_r30_519)"
        ),
        cons(
            "air-mir-neg-r30-m1-entry-add-off",
            "xfn_r30_520@7: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-m1-other-entry-add",
            "xfn_r31_521@6: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-m1-rt-routine-add",
            "xfn_r31_522@4: forbidden lea-rip of a label outside the user code and static data namespaces: rt_b_cons"
        ),
        cons(
            "air-mir-neg-r31-m1-data-label-add",
            "xfn_r31_523@6: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-m1-entry-lea-disp",
            "xfn_r31_524@6: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-m1-entry-add-rr",
            "xfn_r31_525@7: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-m1-entry-copy-add",
            "xfn_r31_526@7: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-m1-entry-frame-spill",
            "xfn_r31_527@6: rip-relative label address escapes into a frame slot"
        ),
        cons(
            "air-mir-neg-r31-m1-entry-xmm-roundtrip",
            "xfn_r31_528@5: rip-relative label address escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r31-m1-entry-push-pop",
            "xfn_r31_529@5: rip-relative label address escapes into a frame slot"
        ),
        cons(
            "air-mir-neg-r31-m1-entry-add-tailguard",
            "xfn_r31_530@8: forbidden indirect transfer through rt_tail_guard to local code label in r11"
        ),
        cons(
            "air-mir-neg-r31-m1-entry-cmov-add",
            "xfn_r31_531@9: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-m1-entry-join-add",
            "xfn_r31_532@12: unverified call-r target r11: not the code word of a tag-4-guarded closure"
        ),
        cons(
            "air-mir-neg-r31-m1-static-wrong-tag",
            "xfn_r31_533@6: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-h3-tcb-lea360-load",
            "xfn_r31_534@7: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-h3-tcb360-partial",
            "xfn_r31_535@6: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-h3-gs368-callr",
            "xfn_r31_536@5: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-h3-tcb63392-add",
            "xfn_r31_537@7: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-h1-ctop-m8-partial",
            "xfn_r31_538@25: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-h1-cslot-lea-m8",
            "xfn_r31_539@29: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r31-h2-rrip-entry-root",
            "xfn_r31_540@6: forbidden mov-rrip of a label that is no value slot, flag or counter: xfn_r31_540"
        ),
        cons(
            "air-mir-neg-r31-h6-dup-numeric-cross-fn",
            "xfn_r31_541b: duplicate label definition 12 (already defined by xfn_r31_541a)"
        ),
        cons(
            "air-mir-neg-r31-h6-label-names-jtbl",
            "xfn_r31_542b: duplicate label definition xjtbl_r31_542 (already defined by table of xfn_r31_542a)"
        ),
        cons(
            "air-mir-neg-r31-h6-dup-jtbl-meta",
            "xfn_r31_543b: jump table xjtbl_r31_543 already defined by table of xfn_r31_543a"
        ),
        cons(
            "air-mir-neg-r31-h3-lrip-thr-start",
            "xfn_r31_544@4: forbidden lea-rip of trap/unwind/non-local label: rt_thr_pthread_start"
        ),
        cons(
            "air-mir-neg-r31-h3-call-actor-catch",
            "xfn_r31_545@4: forbidden branch/call to internal runtime unwind trampoline: rt_acr_actor_catch"
        ),
        cons(
            "air-mir-neg-r31-m1-entry-gs-fuel",
            "xfn_r31_546@5: rip-relative label address escapes into the thread context"
        ),
        cons(
            "air-mir-neg-r31-m1-entry-tcb-mv-marker",
            "xfn_r31_547@6: rip-relative label address escapes into the thread context"
        ),
        cons(
            "air-mir-neg-r31-h6-define-rt-dot-label",
            "xfn_r31_548@8: forbidden label definition in a runtime-reserved namespace: .Lm4b_ur_noar"
        ),
        cons(
            "air-mir-neg-r31-h6-define-start",
            "xfn_r31_549@8: forbidden label definition in a runtime-reserved namespace: _start"
        ),
        cons(
            "air-mir-neg-r31-h5-lrip-start",
            "xfn_r31_550@4: forbidden lea-rip of trap/unwind/non-local label: _start"
        ),
        cons(
            "air-mir-neg-r33-h1-repmovsb-rcx0-retaddr",
            "xfn_r33_551@6: rep movs reads through a rip-relative label address in rsi"
        ),
        cons(
            "air-mir-neg-r33-h1-repmovsb-rcx40-add",
            "xfn_r33_552@6: rep movs reads through a rip-relative label address in rsi"
        ),
        cons(
            "air-mir-neg-r33-h1-repmovsq-tailguard",
            "xfn_r33_553@6: rep movs reads through a rip-relative label address in rsi"
        ),
        cons(
            "air-mir-neg-r33-h1-repmovsb-alloc-clo",
            "xfn_r33_554@6: rep movs writes through a rip-relative label address in rdi"
        ),
        cons(
            "air-mir-neg-r33-h1-repmovsb-fxguard-r1",
            "xfn_r33_555@8: rep movs writes through a rip-relative label address in rdi"
        ),
        cons(
            "air-mir-neg-r33-h1-repmovsb-fxguard-deliver",
            "xfn_r33_556@25: rep movs writes through a rip-relative label address in rdi"
        ),
        cons(
            "air-mir-neg-r33-h1-cmpxchg-keeps-rax-mark",
            "xfn_r33_557@9: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r33-h1-repmovsb-frame-spill",
            "xfn_r33_558@7: rep movs writes through a rip-relative label address in rdi"
        ),
        cons(
            "air-mir-neg-r33-h1-repmovsb-rcx-mark",
            "xfn_r33_559@10: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-r33-h2-call-acr-ctx-switch",
            "xfn_r33_560@4: forbidden branch/call to internal runtime unwind trampoline: rt_acr_ctx_switch"
        ),
        cons(
            "air-mir-neg-r33-h2-call-acr-ctx-init-frame",
            "xfn_r33_561@5: forbidden branch/call to internal runtime unwind trampoline: rt_acr_ctx_init_frame"
        ),
        cons(
            "air-mir-neg-r33-h2-call-acr-ctx-trampoline",
            "xfn_r33_562@4: forbidden branch/call to internal runtime unwind trampoline: rt_acr_ctx_trampoline"
        ),
        cons(
            "air-mir-neg-r33-h2-call-acr-ctx-switch-sublabel",
            "xfn_r33_563@4: forbidden branch/call to internal runtime unwind trampoline: rt_acr_ctx_switch.gs_done"
        ),
        cons(
            "air-mir-neg-r33-h2-call-lib-run-init-on-tc",
            "xfn_r33_564@4: forbidden branch/call to internal runtime unwind trampoline: rt_lib_run_init_on_tc"
        ),
        cons(
            "air-mir-neg-r33-h2-call-lib-enter",
            "xfn_r33_565@4: forbidden branch/call to internal runtime unwind trampoline: rt_lib_enter"
        ),
        cons(
            "air-mir-neg-r33-h2-call-m4b-ur-arena-r15",
            "xfn_r33_566@4: forbidden branch/call to internal runtime unwind trampoline: rt_m4b_ur_arena_r15"
        ),
        cons(
            "air-mir-neg-r33-h2-lrip-acr-ctx-switch",
            "xfn_r33_567@4: forbidden lea-rip of trap/unwind/non-local label: rt_acr_ctx_switch"
        ),
        cons(
            "air-mir-neg-r33-h2-lrip-main",
            "xfn_r33_568@4: forbidden lea-rip of trap/unwind/non-local label: main"
        ),
        cons(
            "air-mir-neg-r33-h2-jmp-acr-ctx-init-frame",
            "xfn_r33_569@7: forbidden branch/call to internal runtime unwind trampoline: rt_acr_ctx_init_frame"
        ),
        cons(
            "air-mir-neg-r33-h3-rrip-rt-code",
            "xfn_r33_570@6: forbidden mov-rrip of a label that is no value slot, flag or counter: rt_b_cons"
        ),
        cons(
            "air-mir-neg-r33-h3-rrip-start",
            "xfn_r33_571@6: forbidden mov-rrip of a label that is no value slot, flag or counter: _start"
        ),
        cons(
            "air-mir-neg-r33-h3-rrip-sa-main-tc",
            "xfn_r33_572@4: forbidden mov-rrip of a label that is no value slot, flag or counter: rt_sa_main_tc"
        ),
        cons(
            "air-mir-neg-r33-h3-rrip-sa-main-sp-hi",
            "xfn_r33_573@4: forbidden mov-rrip of a label that is no value slot, flag or counter: rt_sa_main_sp_hi"
        ),
        cons(
            "air-mir-neg-r33-h3-ripr-rt-globals",
            "xfn_r33_574@5: forbidden mov-ripr to a label that is no profiling counter: rt_opt_sbworker"
        ),
        cons(
            "air-mir-neg-r33-h3-rrip-xstr-header",
            "xfn_r33_575@6: forbidden mov-rrip of a label that is no value slot, flag or counter: xstr_0"
        ),
        cons(
            "air-mir-neg-r33-h3-rrip-rt-code-deliver",
            "xfn_r33_576@23: forbidden mov-rrip of a label that is no value slot, flag or counter: rt_b_cons"
        ),
        cons(
            "air-mir-neg-r33-h3-rrip-rt-clo-header",
            "xfn_r33_577@6: forbidden mov-rrip of a label that is no value slot, flag or counter: rt_clo_car"
        ),
        cons(
            "air-mir-neg-r33-h3-rrip-feature-flag-raw",
            "xfn_r33_578@8: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r33-h3-rrip-rt-dot-label",
            "xfn_r33_579@6: forbidden mov-rrip of a label that is no value slot, flag or counter: .Lm4b_ur_noar"
        ),
        cons(
            "air-mir-neg-r33-h3-ripr-sa-main-tc",
            "xfn_r33_580@5: forbidden mov-ripr to a label that is no profiling counter: rt_sa_main_tc"
        ),
        cons(
            "air-mir-neg-r33-h4-define-main",
            "xfn_r33_581@8: forbidden label definition outside the user code namespaces: main"
        ),
        cons(
            "air-mir-neg-r33-h4-define-x64-cmain",
            "xfn_r33_582@8: forbidden label definition in a runtime-reserved namespace: .Lx64_cmain_done"
        ),
        cons(
            "air-mir-neg-r33-h4-define-jit-veneer",
            "xfn_r33_583@8: forbidden label definition in a runtime-reserved namespace: .Ljit_ven_0"
        ),
        cons(
            "air-mir-neg-r33-h4-define-alien-lib-init",
            "xfn_r33_584@8: forbidden label definition outside the user code namespaces: alien_lib_init"
        ),
        cons(
            "air-mir-neg-r33-h4-define-jtbl-in-text",
            "xfn_r33_585@13: forbidden label definition outside the user code namespaces: xjtbl_r33_585"
        ),
        cons(
            "air-mir-neg-r33-h4-define-xclo",
            "xfn_r33_586@8: forbidden label definition outside the user code namespaces: xclo_1"
        ),
        cons(
            "air-mir-neg-r33-h4-define-xstr",
            "xfn_r33_587@8: forbidden label definition outside the user code namespaces: xstr_0"
        ),
        cons(
            "air-mir-neg-r33-h3-store-lrip-rt-global",
            "xfn_r33_588@4: forbidden lea-rip of a label outside the user code and static data namespaces: rt_opt_sbworker"
        ),
        cons(
            "air-mir-neg-r33-h3-sib-store-lrip-rt-global",
            "xfn_r33_589@4: forbidden lea-rip of a label outside the user code and static data namespaces: rt_sa_main_tc"
        ),
        cons(
            "air-mir-neg-r33-h1-syscall-label-arg",
            "xfn_r33_590@11: rip-relative label address passed to syscall"
        ),
        cons(
            "air-mir-neg-r33-h3-ripr-label-into-counter",
            "xfn_r33_591@5: rip-relative label address escapes into a global"
        ),
        cons(
            "air-mir-neg-o2r35-h1-lrip-sa-main-tc-load",
            "xfn_o2r35_592@4: forbidden lea-rip of a label outside the user code and static data namespaces: rt_sa_main_tc"
        ),
        cons(
            "air-mir-neg-o2r35-h1-lrip-sa-main-sp-hi-load",
            "xfn_o2r35_593@4: forbidden lea-rip of a label outside the user code and static data namespaces: rt_sa_main_sp_hi"
        ),
        cons(
            "air-mir-neg-o2r35-h1-lrip-rt-code-load",
            "xfn_o2r35_594@6: forbidden lea-rip of a label outside the user code and static data namespaces: rt_b_cons"
        ),
        cons(
            "air-mir-neg-o2r35-h1-load-fn-entry",
            "xfn_o2r35_595@7: load through a rip-relative label address"
        ),
        cons(
            "air-mir-neg-o2r35-h1-load-xstr-header-root",
            "xfn_o2r35_596@8: local code label escapes register file outside h.catch.enter handler slot"
        ),
        cons(
            "air-mir-neg-o2r35-h1-lrip-feature-flag",
            "xfn_o2r35_597@6: forbidden lea-rip of a label outside the user code and static data namespaces: rt_has_fsgsbase"
        ),
        cons(
            "air-mir-neg-o2r35-h1-lrip-prof-counter",
            "xfn_o2r35_598@6: forbidden lea-rip of a label outside the user code and static data namespaces: xpc_0_c"
        ),
        cons(
            "air-mir-neg-o2r35-h1-load-fn-entry-deliver",
            "xfn_o2r35_599@24: load through a rip-relative label address"
        ),
        cons(
            "air-mir-neg-o2r35-h1-load-rt-clo-code-callr",
            "xfn_o2r35_600@7: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-o2r35-h1-lrip-val-slot-disp",
            "xfn_o2r35_601@4: forbidden lea-rip of a label outside the user code and static data namespaces: rt_val_t"
        ),
        cons(
            "air-mir-neg-o2r35-h1-xmm-load-fn-entry",
            "xfn_o2r35_602@5: load through a rip-relative label address"
        ),
        cons(
            "air-mir-neg-o2r35-h1-sib-load-fn-entry-base",
            "xfn_o2r35_603@6: load through a rip-relative label address"
        ),
        cons(
            "air-mir-neg-o2r35-h1-sib-load-fn-entry-index",
            "xfn_o2r35_604@6: load through a rip-relative label address"
        ),
        cons(
            "air-mir-neg-o2r35-h1-load32-fn-entry",
            "xfn_o2r35_605@5: load through a rip-relative label address"
        ),
        cons(
            "air-mir-neg-o2r35-h1-lrip-acr-global",
            "xfn_o2r35_606@4: forbidden lea-rip of a label outside the user code and static data namespaces: acr_use_fsgsbase"
        ),
        cons(
            "air-mir-neg-o2r35-h1-lrip-xa-table",
            "xfn_o2r35_607@4: forbidden lea-rip of a label outside the user code and static data namespaces: xa_exports_table"
        ),
        cons(
            "air-mir-neg-o2r35-h1-callr-sa-main-tc",
            "xfn_o2r35_608@4: forbidden lea-rip of a label outside the user code and static data namespaces: rt_sa_main_tc"
        )
    ]

# Expected rejection reasons 06, entries 623-707 of xav-air-neg-expected, in original suite order.
# local
def xav_air_neg_expected_group_06() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-o2r35-h1-callr-xstr",
            "xfn_o2r35_609@5: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-o2r35-h1-repmovs-rsi-fn-entry",
            "xfn_o2r35_610@10: rep movs reads through a rip-relative label address in rsi"
        ),
        cons(
            "air-mir-neg-o2r35-h1-call-sa-main-tc",
            "xfn_o2r35_611@4: forbidden branch/call to a runtime data label: rt_sa_main_tc"
        ),
        cons(
            "air-mir-neg-o2r35-h1-jmp-rt-clo-object",
            "xfn_o2r35_612@6: forbidden branch/call to a runtime data label: rt_clo_car"
        ),
        cons(
            "air-mir-neg-o2r35-h1-call-data-table",
            "xfn_o2r35_613@4: forbidden branch/call to a runtime data label: rt_d_bit32"
        ),
        cons(
            "air-mir-neg-o2r35-h1-lrip-rt-clo-name-code",
            "xfn_o2r35_614@6: forbidden lea-rip of a label outside the user code and static data namespaces: rt_clo_name"
        ),
        cons(
            "air-mir-neg-o2r35-h1-store-xstr-raw-heap",
            "xfn_o2r35_615@8: local code label escapes register file outside h.catch.enter handler slot"
        ),
        cons(
            "air-mir-neg-o2r35-h1-alloc-clo-xstr",
            "xfn_o2r35_616@8: forbidden indirect transfer through rt_alloc_clo to local code label in rdi"
        ),
        cons(
            "air-mir-neg-o2r35-h1-xstr-wrong-tag",
            "xfn_o2r35_617@8: local code label escapes register file outside h.catch.enter handler slot"
        ),
        cons(
            "air-mir-neg-o2r35-h1-lrip-undefined-numeric",
            "xfn_o2r35_618@4: forbidden lea-rip of a label outside the user code and static data namespaces: 99999"
        ),
        cons(
            "air-mir-neg-o2r35-h1-lrip-value-slot",
            "xfn_o2r35_619@4: forbidden lea-rip of a label outside the user code and static data namespaces: xsym_0"
        ),
        cons(
            "air-mir-neg-o2r35-h1-store-fn-entry",
            "xfn_o2r35_620@5: store through a rip-relative label address"
        ),
        cons(
            "air-mir-neg-o2r35-h1-xclo-copy-callr",
            "xfn_o2r35_621@6: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-o2r35-h2-spawn-tc-opts-local",
            "xfn_o2r35_622@5: forbidden branch/call to non-user-callable runtime routine: rt_pal_thread_spawn_tc_opts"
        ),
        cons(
            "air-mir-neg-o2r35-h2-spawn-tc-lib-local",
            "xfn_o2r35_623@5: forbidden branch/call to non-user-callable runtime routine: rt_pal_thread_spawn_tc_lib"
        ),
        cons(
            "air-mir-neg-o2r35-h2-lrip-spawn-tc-opts",
            "xfn_o2r35_624@4: forbidden lea-rip of trap/unwind/non-local label: rt_pal_thread_spawn_tc_opts"
        ),
        cons(
            "air-mir-neg-o2r35-h2-jmp-spawn-tc-lib-local",
            "xfn_o2r35_625@7: forbidden branch/call to non-user-callable runtime routine: rt_pal_thread_spawn_tc_lib"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-node-conn-loop",
            "xfn_o2r35_626@4: forbidden branch/call to internal runtime unwind trampoline: rt_acr_node_conn_loop"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-node-accept-loop",
            "xfn_o2r35_627@4: forbidden branch/call to internal runtime unwind trampoline: rt_acr_node_accept_loop"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-peer-watch-loop",
            "xfn_o2r35_628@4: forbidden branch/call to internal runtime unwind trampoline: rt_acr_peer_watch_loop"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-w2p-tcp-conn-loop",
            "xfn_o2r35_629@4: forbidden branch/call to internal runtime unwind trampoline: rt_w2p_tcp_conn_loop"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-w2p-tcp-accept-loop",
            "xfn_o2r35_630@4: forbidden branch/call to internal runtime unwind trampoline: rt_w2p_tcp_accept_loop"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-dio-worker-loop",
            "xfn_o2r35_631@4: forbidden branch/call to internal runtime unwind trampoline: rt_acr_dio_worker_loop"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-gc-scan-loop",
            "xfn_o2r35_632@4: forbidden branch/call to internal runtime unwind trampoline: rt_w1s_gc_scan_minor_loop"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-par-fut-worker",
            "xfn_o2r35_633@4: forbidden branch/call to internal runtime unwind trampoline: rt_acr_par_fut_worker"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-clear-tc-tcb",
            "xfn_o2r35_634@5: forbidden branch/call to internal runtime unwind trampoline: rt_acr_clear_tc"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-clear-tc-rsp",
            "xfn_o2r35_635@5: forbidden branch/call to internal runtime unwind trampoline: rt_acr_clear_tc"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-scrub-tc",
            "xfn_o2r35_636@5: forbidden branch/call to internal runtime unwind trampoline: rt_acr_scrub_tc"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-tc-snapshot",
            "xfn_o2r35_637@5: forbidden branch/call to internal runtime unwind trampoline: rt_acr_tc_snapshot"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-park-evac",
            "xfn_o2r35_638@4: forbidden branch/call to internal runtime unwind trampoline: rt_acr_park_evac"
        ),
        cons(
            "air-mir-neg-o2r35-h2-jmp-acr-park-restore",
            "xfn_o2r35_639@6: forbidden branch/call to internal runtime unwind trampoline: rt_acr_park_restore"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-actor-finish",
            "xfn_o2r35_640@4: forbidden branch/call to internal runtime unwind trampoline: rt_acr_actor_finish"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-w2s-jit-cli-exec",
            "xfn_o2r35_641@4: forbidden branch/call to internal runtime unwind trampoline: rt_w2s_jit_cli_exec"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-w2s-jit-cli-cleanup",
            "xfn_o2r35_642@4: forbidden branch/call to internal runtime unwind trampoline: rt_w2s_jit_cli_cleanup"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-clear-desc-rsp",
            "xfn_o2r35_643@5: forbidden branch/call to internal runtime unwind trampoline: rt_acr_clear_desc"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-scrub-qwords-rsp",
            "xfn_o2r35_644@6: forbidden branch/call to internal runtime unwind trampoline: rt_acr_scrub_qwords"
        ),
        cons(
            "air-mir-neg-o2r35-h2-lrip-acr-clear-tc",
            "xfn_o2r35_645@4: forbidden lea-rip of trap/unwind/non-local label: rt_acr_clear_tc"
        ),
        cons(
            "air-mir-neg-o2r35-h2-call-acr-signal-worker",
            "xfn_o2r35_646@5: forbidden branch/call to internal runtime unwind trampoline: rt_acr_signal_worker"
        ),
        cons(
            "air-mir-neg-o2r35-l2-define-lswdr",
            "xfn_o2r35_647@8: forbidden label definition in a runtime-reserved namespace: .Lswdr_0"
        ),
        cons(
            "air-mir-neg-o2r35-l2-define-lctbl",
            "xfn_o2r35_648@8: forbidden label definition in a runtime-reserved namespace: .Lctbl_0"
        ),
        cons(
            "air-mir-neg-o2r35-fs-rdgsbase-tc-launder",
            "xfn_o2r35_649@4: forbidden rdgsbase: the GS base is the thread-context pointer"
        ),
        cons(
            "air-mir-neg-o2r35-fs-wrgsbase-any",
            "xfn_o2r35_650@5: forbidden wrgsbase: the GS base is the thread-context pointer"
        ),
        cons(
            "air-mir-neg-o2r35-fs-wrgsbase-forged-tc",
            "xfn_o2r35_651@6: forbidden wrgsbase: the GS base is the thread-context pointer"
        ),
        cons(
            "air-mir-neg-o2r35-fs-wrgsbase-same-tc",
            "xfn_o2r35_652@5: forbidden wrgsbase: the GS base is the thread-context pointer"
        ),
        cons(
            "air-mir-neg-o2r37-h1-std-xjtbl-callr",
            "xfn_o2r37_653@5: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-o2r37-h1-std-xjtbl-jmpr",
            "xfn_o2r37_654@7: forbidden indirect jmp-r to local code label"
        ),
        cons(
            "air-mir-neg-o2r37-h1-std-xjtbl-alloc-clo",
            "xfn_o2r37_655@8: forbidden indirect transfer through rt_alloc_clo to local code label in rdi"
        ),
        cons(
            "air-mir-neg-o2r37-h1-std-xjtbl-spawn-tc-opts",
            "xfn_o2r37_656@5: forbidden branch/call to non-user-callable runtime routine: rt_pal_thread_spawn_tc_opts"
        ),
        cons(
            "air-mir-neg-o2r37-h1-std-xjtbl-heap-store",
            "xfn_o2r37_657@8: local code label escapes register file outside h.catch.enter handler slot"
        ),
        cons(
            "air-mir-neg-o2r37-h1-unit-xjtbl-callr",
            "xfn_o2r37_658@5: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-o2r37-l2-std-xjtbl-dispatch",
            "xfn_o2r37_659@7: jump-table dispatch through another unit's table std_xjtbl_1"
        ),
        cons(
            "air-mir-neg-o2r37-l2-std-xjtbl-dispatch-meta",
            "xfn_o2r37_660@7: jump-table dispatch through another unit's table std_xjtbl_1"
        ),
        cons(
            "air-mir-neg-o2r37-h2-xclo-xfn-name-callr",
            "xfn_o2r37_661@5: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-o2r37-h2-std-xclo-xfn-name-callr",
            "xfn_o2r37_662@5: forbidden indirect call-r to local code label"
        ),
        cons(
            "air-mir-neg-o2r37-h2-xclo-xstr-name-tag2",
            "xfn_o2r37_663@8: local code label escapes register file outside h.catch.enter handler slot"
        ),
        cons(
            "air-mir-neg-o2r37-h2-rrip-xfn-colon-xsym",
            "xfn_o2r37_664@6: forbidden mov-rrip of a label that is no value slot, flag or counter: xfn:foo_xsym_1"
        ),
        cons(
            "air-mir-neg-o2r37-h2-rrip-xfn-xbig",
            "xfn_o2r37_665@6: forbidden mov-rrip of a label that is no value slot, flag or counter: xfn_foo_xbig_1"
        ),
        cons(
            "air-mir-neg-o2r37-h2-rrip-alien-xq",
            "xfn_o2r37_666@6: forbidden mov-rrip of a label that is no value slot, flag or counter: alien_foo_xq_1"
        ),
        cons(
            "air-mir-neg-o2r37-h2-rrip-alien-bare-xq",
            "xfn_o2r37_667@6: forbidden mov-rrip of a label that is no value slot, flag or counter: alien_xq_1"
        ),
        cons(
            "air-mir-neg-o2r37-h2-rrip-std-xclo-xsym",
            "xfn_o2r37_668@6: forbidden mov-rrip of a label that is no value slot, flag or counter: std_xclo:foo_xsym_1"
        ),
        cons(
            "air-mir-neg-o2r37-l2-quad-sa-main-tc",
            "xfn_o2r37_669@6: quad-label data word names a non-entry code label or forbidden runtime label: rt_sa_main_tc"
        ),
        cons(
            "air-mir-neg-o2r37-l2-quad-value-slot",
            "xfn_o2r37_670@6: quad-label data word names a non-entry code label or forbidden runtime label: xsym_0"
        ),
        cons(
            "air-mir-neg-o2r37-l2-quad-acr-global",
            "xfn_o2r37_671@6: quad-label data word names a non-entry code label or forbidden runtime label: acr_o2r37_global"
        ),
        cons(
            "air-mir-neg-o2r37-l2-quad-undefined-numeric",
            "xfn_o2r37_672@6: quad-label data word names a non-entry code label or forbidden runtime label: 99999"
        ),
        cons(
            "air-mir-neg-r16-strbuf-writable-raw-root",
            "xfn_r16w_673@8: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r16-in-nursery-raw-root",
            "xfn_r16w_674@8: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-u64-unbox-raw-root",
            "xfn_u64w_674b@8: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-u64-raw-to-val-arg",
            "xfn_u64w_674c@6: raw/unboxed value passed in rdi to rt_w1d_val_to_low_u64"
        ),
        cons("air-mir-neg-r16-ror64-count-64", "xfn_r16r_675@2: rotate immediate out of 0..63 in op 183"),
        cons("air-mir-neg-r16-win64-probe-op182", "xfn_r16r_676@2: MIR opcode out of range 0..265: 182"),
        cons("air-mir-neg-w10-nhr-unsaved-r12", "xfn_w10_677@5: unauthorized write to nursery pointer r12"),
        cons(
            "air-mir-neg-w10-nhr-wrong-slot",
            "xfn_w10_678@5: R4 violation: read of unsaved/uninitialized heap reg r12 in no-heap-regs function"
        ),
        cons(
            "air-mir-neg-w10-nhr-dirty-r12-ret",
            "xfn_w10_679@9: R3 violation: ret with unrestored callee-saved reg"
        ),
        cons(
            "air-mir-neg-w10-nhr-dirty-r13-ret",
            "xfn_w10_680@9: R3 violation: ret with unrestored callee-saved reg"
        ),
        cons(
            "air-mir-neg-w10-nhr-alloc-call",
            "xfn_w10_681@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-w10-nhr-user-call",
            "xfn_w10_682@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-w10-nhr-trap-before-save",
            "xfn_w10_683@5: R4 violation: call/trap rt_err_type before declared r12/r13 save"
        ),
        cons("air-mir-neg-s2-fence-kind-3", "xfn_s2_684@2: fence kind out of 0..2 in op 186"),
        cons("air-mir-neg-s2-fence-kind-float", "xfn_s2_685@2: fence kind out of 0..2 in op 186"),
        cons("air-mir-neg-s2-fence-extra-arg", "xfn_s2_686@2: fence kind out of 0..2 in op 186"),
        cons(
            "air-mir-neg-p1c-rmw-cmp-alu",
            "xfn_p1c_687@2: invalid SIB read-modify-write operand in op 190"
        ),
        cons("air-mir-neg-p1c-rmw-rsp-index", "xfn_p1c_688@2: forbidden rsp (reg 4) as SIB index in op 190"),
        cons("air-mir-neg-p1c-tzcnt-arity", "xfn_p1c_689@2: invalid tzcnt-rr operands"),
        cons(
            "air-mir-neg-p1c-rmw-float-alu",
            "xfn_p1c_690@2: invalid SIB read-modify-write operand in op 190"
        ),
        cons(
            "air-mir-neg-t18f1-sse-sib-rsp-index",
            "xfn_t18f1_691@2: forbidden rsp (reg 4) as SIB index in op 196"
        ),
        cons("air-mir-neg-t18f1-sse-sib-scale", "xfn_t18f1_692@2: invalid SSE SIB load operand in op 197"),
        cons("air-mir-neg-t18f1-sse-sib-arity", "xfn_t18f1_693@2: invalid SSE SIB load operand in op 196"),
        cons(
            "air-mir-neg-t18f1-sse-sib-float-scale",
            "xfn_t18f1_694@2: invalid SSE SIB load operand in op 197"
        ),
        cons(
            "air-mir-neg-t18f1-sse-sib-handler-xmm",
            "xfn_t18f1_695@25: frame, thread-context or code-label word escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-t18f1-sse-sib-frame-xmm",
            "xfn_t18f1_696@25: frame, thread-context or code-label word escapes into an XMM register"
        ),
        cons("air-mir-neg-t18f1-sse-sib-jtbl-xmm", "xfn_t18f1_697@6: unscaled SIB load from a jump table"),
        cons(
            "air-mir-neg-r16-dec-nfx-src",
            "xfn_r16d_691@11: R1 violation: raw unboxed value in callee-saved GC root reg at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r16-dec-overwritten",
            "xfn_r16d_692@12: R1 violation: raw unboxed value in callee-saved GC root reg at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-r16-dec-times-dec",
            "xfn_r16d_693@11: R1 violation: raw unboxed value in callee-saved GC root reg at call rt_b_cons"
        )
    ]

# Expected rejection reasons of the W7-4 negative groups 40..42 (closure CFI, sandbox fuel integrity and closure
# environments).
# local
def xav_air_neg_expected_group_07() -> XaiStrPairList:
    return [
        cons("air-mir-neg-w7-jmpr-const", "xfn_w7c_1@2: unverified jmp-r target r11"),
        cons("air-mir-neg-w7-callr-const", "xfn_w7c_2@5: unverified call-r target r11"),
        cons(
            "air-mir-neg-w7-callclo-const",
            "xfn_w7c_3@8: closure dispatcher rt_call_clo called with a forged closure value in rdi"
        ),
        cons(
            "air-mir-neg-w7-tail-callclo-const",
            "xfn_w7c_4@4: closure dispatcher rt_call_clo called with a forged closure value in rdi"
        ),
        cons("air-mir-neg-w7-tailguard-const", "xfn_w7c_5@2: unverified rt_tail_guard target r11"),
        cons(
            "air-mir-neg-w7-allocclo-const",
            "xfn_w7c_6@9: rt_alloc_clo code pointer rdi is not the address of a user function entry"
        ),
        cons("air-mir-neg-w7-entry-heap-launder", "xfn_w7c_7@5: unverified jmp-r target r11"),
        cons(
            "air-mir-neg-w7-funcall-argv0-alu",
            "xfn_w7c_8@9: closure dispatcher rt_b_funcall called with a forged closure in argv[0]"
        ),
        cons("air-mir-neg-w7-inline-fake-closure", "xfn_w7c_9@13: unverified jmp-r target r11"),
        cons("air-mir-neg-w7-param-offset-closure", "xfn_w7c_10@7: unverified jmp-r target r11"),
        cons(
            "air-mir-neg-w7-env-not-guarded",
            "xfn_w7c_11@6: jmp-r through r11 with a closure environment r10 that is not a guarded closure"
        ),
        cons("air-mir-neg-w7-arity-word-target", "xfn_w7c_12@6: unverified jmp-r target r11"),
        cons("air-mir-neg-w7-guard-then-clobber", "xfn_w7c_13@7: unverified jmp-r target r11"),
        cons("air-mir-neg-w7-codeword-across-call", "xfn_w7c_14@10: unverified call-r target r11"),
        cons("air-mir-neg-w7-tag4-const-guard", "xfn_w7c_15@7: unverified jmp-r target r11"),
        cons("air-mir-neg-w7-static-bytes-closure", "xfn_w7c_16@9: unverified jmp-r target r11"),
        cons("air-mir-neg-w7-static-closure-offset", "xfn_w7c_17@9: unverified jmp-r target r11"),
        cons("air-mir-neg-w7-frame-slot-launder", "xfn_w7c_18@15: unverified jmp-r target r11"),
        cons("air-mir-neg-w7-push-pop-launder", "xfn_w7c_19@9: unverified jmp-r target r11"),
        cons("air-mir-neg-w7-tc-word-launder", "xfn_w7c_20@9: unverified jmp-r target r11"),
        cons("air-mir-neg-w7-xmm-launder", "xfn_w7c_21@9: unverified jmp-r target r11"),
        cons("air-mir-neg-w7-cmov-forged", "xfn_w7c_22@9: unverified jmp-r target r11"),
        cons("air-mir-neg-w7-merge-forged", "xfn_w7c_23@10: unverified jmp-r target r11"),
        cons("air-mir-neg-w7-slot-guard-then-store", "xfn_w7c_24@14: unverified call-r target r11"),
        cons("air-mir-neg-w7-slot-guard-forged", "xfn_w7c_25@13: unverified call-r target r11"),
        cons(
            "air-mir-neg-w7-apply-argv0-alu",
            "xfn_w7c_26@9: closure dispatcher rt_b_apply called with a forged closure in argv[0]"
        ),
        cons("air-mir-neg-w7-callr-funcall-label", "xfn_w7c_27@5: unverified call-r target r11"),
        cons("air-mir-neg-w7-tailguard-apply-label", "xfn_w7c_28@3: unverified rt_tail_guard target r11"),
        cons(
            "air-mir-neg-w7-tailguard-env-forged",
            "xfn_w7c_29@7: rt_tail_guard through r11 with a closure environment r10 that is not a guarded closure"
        ),
        cons("air-mir-neg-w7-callr-tc-word", "xfn_w7c_30@5: unverified call-r target r11"),
        cons("air-mir-neg-w7-abs-const-load", "xfn_w7c_47@8: unverified jmp-r target r11"),
        cons(
            "air-mir-neg-w7-xatry-forged-thunk",
            "xfn_w7c_48@6: runtime routine rt_b_xa_try called with a forged closure value in rdi"
        ),
        cons(
            "air-mir-neg-w7-mapfold-forged-fn",
            "xfn_w7c_49@8: runtime routine rt_b_map_fold called with a forged closure value in rdi"
        ),
        cons(
            "air-mir-neg-w7-pfold-forged-combine",
            "xfn_w7c_50@8: runtime routine rt_b_pfold called with a forged closure value in rsi"
        ),
        cons(
            "air-mir-neg-w7-fuel-imm-reset",
            "xfn_w7c_31@1: forbidden direct gs: write to private thread-context slot gs:[328]"
        ),
        cons(
            "air-mir-neg-w7-fuel-const-reset",
            "xfn_w7c_32@2: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-w7-fuel-tcb-store",
            "xfn_w7c_33@3: forbidden write to private thread-context slot gs:[328] through gs:[0]"
        ),
        cons(
            "air-mir-neg-w7-fuel-tcb-xadd",
            "xfn_w7c_34@3: forbidden write to private thread-context slot gs:[328] through gs:[0]"
        ),
        cons(
            "air-mir-neg-w7-fuel-tcb-xchg",
            "xfn_w7c_35@3: forbidden write to private thread-context slot gs:[328] through gs:[0]"
        ),
        cons(
            "air-mir-neg-w7-fuel-tcb-byte",
            "xfn_w7c_36@3: forbidden write to private thread-context slot gs:[335] through gs:[0]"
        ),
        cons(
            "air-mir-neg-w7-fuel-tcb-imm",
            "xfn_w7c_37@2: forbidden write to private thread-context slot gs:[328] through gs:[0]"
        ),
        cons(
            "air-mir-neg-w7-fuel-increment",
            "xfn_w7c_38@3: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-w7-fuel-noop-store",
            "xfn_w7c_39@2: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-w7-fuel-stale-across-call",
            "xfn_w7c_40@8: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-w7-fuel-two-copies",
            "xfn_w7c_41@7: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-w7-fuel-sub-zero",
            "xfn_w7c_42@3: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-w7-fuel-sub-negative",
            "xfn_w7c_43@3: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-w7-fuel-sub-reg",
            "xfn_w7c_44@4: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-w7-fuel-merge-forged",
            "xfn_w7c_45@7: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-w7-fuel-lea-dec",
            "xfn_w7c_46@3: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-w7-fuel-fd-loop-wrap",
            "xfn_w7c_55@6: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-w7-fuel-double-sub",
            "xfn_w7c_56@4: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-w7-fuel-store-no-trap",
            "xfn_w7c_57@3: sandbox fuel gs:[328] store not directly followed by the jl rt_sandbox_fuel_err trap of its fuel tick"
        ),
        cons(
            "air-mir-neg-w7-fuel-trap-flags-clobbered",
            "xfn_w7c_58@3: sandbox fuel gs:[328] store not directly followed by the jl rt_sandbox_fuel_err trap of its fuel tick"
        ),
        cons(
            "air-mir-neg-w7-fuel-trap-bogus-label",
            "xfn_w7c_59@3: sandbox fuel gs:[328] store not directly followed by the jl rt_sandbox_fuel_err trap of its fuel tick"
        ),
        cons(
            "air-mir-neg-w7-fuel-sub-not-adjacent",
            "xfn_w7c_60@4: sandbox fuel gs:[328] store not directly after the subtraction of its fuel tick"
        ),
        cons(
            "air-mir-neg-w7-fuel-trap-not-jl",
            "xfn_w7c_61@3: sandbox fuel gs:[328] store not directly followed by the jl rt_sandbox_fuel_err trap of its fuel tick"
        ),
        cons(
            "air-mir-neg-w7-env-direct-tail",
            "xfn_w7c_51@2: function xfn_lam_w7c51 reads r10 as its closure environment but is entered with an r10 that is not a guarded closure"
        ),
        cons(
            "air-mir-neg-w7-env-direct-call",
            "xfn_w7c_52@5: function xfn_lam_w7c52 reads r10 as its closure environment but is entered with an r10 that is not a guarded closure"
        ),
        cons(
            "air-mir-neg-w7-env-tailguard-entry",
            "xfn_w7c_53@4: function xfn_lam_w7c53 reads r10 as its closure environment but is entered with an r10 that is not a guarded closure"
        ),
        cons(
            "air-mir-neg-w7-env-callr-entry",
            "xfn_w7c_54@6: function xfn_lam_w7c54 reads r10 as its closure environment but is entered with an r10 that is not a guarded closure"
        ),
        cons("air-mir-neg-w7-unwind-call-forged", "xfn_w7c_62@34: unverified call-r target r11")
    ]

# Expected rejection reasons 08: R2-03 address provenance, SIB-indexed load, XMM round-trip, and catch-return delivery cases.
# local
def xav_air_neg_expected_group_08() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-adr-shr3-shl3-imul1-rbp",
            "xfn_n3r49_673@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-shr3-shl3-rbp",
            "xfn_n3r49_674@11: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-shr3-shl3-guard-rbp",
            "xfn_n3r49_675@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-shr3-imul8-tcbase",
            "xfn_n3r49_676@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-shr3-imulrri8-rbp",
            "xfn_n3r49_677@10: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-andri-rbp",
            "xfn_n3r49_678@10: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-andri-retaddr",
            "xfn_n3r49_679@10: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-andri-fresh-ptr",
            "xfn_n3r49_680@10: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-sub-neg-shr-shl-rbp",
            "xfn_n3r49_681@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-push-pop-r12",
            "xfn_n3r49_682@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-leasib-scale3-rbp-shr",
            "xfn_n3r61_683@11: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-leasib-scale3-rbp",
            "xfn_n3r61_684@10: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-leasib-scale3-rbp-d8",
            "xfn_n3r61_685@10: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-leasib-scale3-r12",
            "xfn_n3r61_686@9: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-leasib-scale3-retaddr",
            "xfn_n3r61_687@10: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-shr4-shl4-rbp",
            "xfn_n3r61_688@11: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-shr3-imulrri16-rbp",
            "xfn_n3r61_689@10: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-andrr-rbp",
            "xfn_n3r61_690@11: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-andrr-fresh-ptr",
            "xfn_n3r61_691@11: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-sib44-retaddr-shr-shl",
            "xfn_n3r63_692@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-sib44-savedrbp-andri",
            "xfn_n3r63_693@11: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-sib44-savedrbp-andrr",
            "xfn_n3r63_694@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-sib44-retaddr-leasib3",
            "xfn_n3r63_695@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-sib44-retaddr-imul8",
            "xfn_n3r63_696@11: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-xmm95-retaddr-shr-shl",
            "xfn_n3r63_697@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-xmm95-savedrbp-andrr",
            "xfn_n3r63_698@7: saved frame link escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-adr-sib44-rspbase-retaddr",
            "xfn_n3r63_699@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-r12spill-sib44-shr-shl",
            "xfn_n3r63_700@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-sib120-retaddr-shl3",
            "xfn_n3r63_701@11: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-sib44-rbpcopy-retaddr",
            "xfn_n3r63_702@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-xmm79-r12-shr-shl",
            "xfn_n3r63_703@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-retaddr-xmm79-shr-shl",
            "xfn_n3r63_704@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-freshptr-xmm79-andri",
            "xfn_n3r63_705@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-sib40-retaddr-2byte-or",
            "xfn_n3r63_706@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-sib42-retaddr-2dword-or",
            "xfn_n3r63_707@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-sib44-gcslot-andrr",
            "xfn_n3r63_708@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-adr-xmm97-retaddr-andrr",
            "xfn_n3r63_709@7: saved frame link escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-adr-xmm114-savedrbp-shl3",
            "xfn_n3r63_710@7: saved frame link escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-adr-sib44-retaddr-cmov-andrr",
            "xfn_n3r63_711@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r63-deliver-adr-k38",
            "xfn_n3r63_712@5: catch-return value rdi is a frame or thread-context pointer or a raw word"
        )
    ]

# Expected rejection reasons 09: R65/R67/R69 XMM, counter, TC-word, pointer-control, op 183, and Wave-10 nhr bypasses.
# local
def xav_air_neg_expected_group_09() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-r65-cvt92-93-retaddr",
            "xfn_n3r65_713@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-cvt92-93-r12",
            "xfn_n3r65_714@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-cvt92-93-savedrbp-andri",
            "xfn_n3r65_715@8: frame-derived address escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r65-movq-magic-cvtt-retaddr",
            "xfn_n3r65_716@17: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-pmovmskb84-retaddr",
            "xfn_n3r65_717@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-vpmovmskb132-retaddr",
            "xfn_n3r65_718@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-xmmst96-scratch-reload",
            "xfn_n3r65_719@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-xmmst151-scratch-reload",
            "xfn_n3r65_720@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-ymm127-hdr-span-hi",
            "xfn_n3r65_721@7: saved frame link escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r65-ymm106-hdr-span-lane3",
            "xfn_n3r65_722@7: saved frame link escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-r65-xmm81-adr-upper-lane",
            "xfn_n3r65_723@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-cvt92-93-freshptr-andri",
            "xfn_n3r65_724@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-xmmst115-ss-reload",
            "xfn_n3r65_725@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-ymmst128-scratch-reload",
            "xfn_n3r65_726@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-xmm95-nfxslot-andri",
            "xfn_n3r65_727@16: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-xmm95-nfxslot-shrshl",
            "xfn_n3r65_728@17: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-xmm81-nfxslot-lane-andri",
            "xfn_n3r65_729@17: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-join-xmm-taint-one-arm",
            "xfn_n3r65_730@16: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-xpc-retaddr-retag",
            "xfn_n3r65_731@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-xpc-r12-retag",
            "xfn_n3r65_732@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-xpc-join-one-arm",
            "xfn_n3r65_733@16: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-xpc-freshptr-andri",
            "xfn_n3r65_734@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-gs328-fuel-retaddr",
            "xfn_n3r65_735@8: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r65-gs216-mvcnt-retaddr",
            "xfn_n3r65_736@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-gs328-fuel-r12-andri",
            "xfn_n3r65_737@7: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r65-tcb-fuel-store-reload",
            "xfn_n3r65_738@9: forbidden write to private thread-context slot gs:[328] through gs:[0]"
        ),
        cons(
            "air-mir-neg-r65-gs-store-tcb-reload",
            "xfn_n3r65_739@9: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r65-tcb-store-gs-reload-mvcnt",
            "xfn_n3r65_740@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r65-ptr-path-fxand",
            "xfn_n3r65_741@18: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r65-ptr-spill-fxand",
            "xfn_n3r65_742@19: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r67-tcb-fuel-xadd72",
            "xfn_n3r67_743@9: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r67-tcb-fuel-xchg73",
            "xfn_n3r67_744@9: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r67-tcb-fuel-cmpxchg74",
            "xfn_n3r67_745@9: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r67-tcb-mvcnt-xchg73",
            "xfn_n3r67_746@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r67-tcb-xadd72-store-gs-reload",
            "xfn_n3r67_747@9: forbidden write to private thread-context slot gs:[328] through gs:[0]"
        ),
        cons(
            "air-mir-neg-r67-tcb-xchg73-store-gs-reload",
            "xfn_n3r67_748@9: forbidden write to private thread-context slot gs:[328] through gs:[0]"
        ),
        cons(
            "air-mir-neg-r67-tcb-cmpxchg74-store-gs-reload",
            "xfn_n3r67_749@10: forbidden write to private thread-context slot gs:[328] through gs:[0]"
        ),
        cons(
            "air-mir-neg-r67-tcb-fuel-xmm95-movq",
            "xfn_n3r67_750@9: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r67-tcb-mvcnt-xmm111-movq",
            "xfn_n3r67_751@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r67-tcb-fuel-xmm114-shl3",
            "xfn_n3r67_752@9: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r67-tcb-mvcnt-xmm126-shl3",
            "xfn_n3r67_753@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r67-tcb-fuel-xmm81-span16",
            "xfn_n3r67_754@9: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r67-tcb-fuel-xmm97-span16",
            "xfn_n3r67_755@9: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r67-tcb-fuel-xmm134-span16",
            "xfn_n3r67_756@9: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r67-tcb-fuel-xmm171-span16",
            "xfn_n3r67_757@9: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r67-tcb-fuel-xmm95-cvtt93",
            "xfn_n3r67_758@9: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r67-tcb-fuel-xmm95-pmovmskb84",
            "xfn_n3r67_759@9: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r67-xmm-st96-tcb-fuel-reload",
            "xfn_n3r67_760@10: forbidden write to private thread-context slot gs:[328] through gs:[0]"
        ),
        cons(
            "air-mir-neg-r67-xmm-st115-tcb-fuel-reload",
            "xfn_n3r67_761@10: forbidden write to private thread-context slot gs:[328] through gs:[0]"
        ),
        cons(
            "air-mir-neg-r67-xmm-st98-tcb-mvcnt-reload",
            "xfn_n3r67_762@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r67-xmm-st151-tcb-mvcnt-reload",
            "xfn_n3r67_763@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r69-adr-ror183-shl3-rbp",
            "xfn_n3r69_764@11: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r69-nhr-r12-before-overwrite",
            "xfn_n3r69_765@3: R4 violation: no-heap-regs frame header push-i 1515870752 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-r69-nhr-r13-before-overwrite",
            "xfn_n3r69_766@3: R4 violation: no-heap-regs frame header push-i 1515870722 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-r69-nhr-r12-one-arm-launder",
            "xfn_n3r69_767@3: R4 violation: no-heap-regs frame header push-i 1515870752 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-r69-nhr-r12-saved-slot-reload",
            "xfn_n3r69_768@3: R4 violation: no-heap-regs frame header push-i 1515870752 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-r69-nhr-r12-after-restore",
            "xfn_n3r69_769@3: R4 violation: no-heap-regs frame header push-i 1515870752 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-r69-adr-retaddr-fxguard",
            "xfn_n3r69_770@11: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-rmw-xchg-retaddr",
            "xfn_n3r71_771@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-rmw-xadd-retaddr",
            "xfn_n3r71_772@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-rmw-cmpxchg-retaddr",
            "xfn_n3r71_773@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-rmw-xchg-r12copy",
            "xfn_n3r71_774@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-rmw-xchg-savedrbp",
            "xfn_n3r71_775@10: frame-derived address escapes through a memory store"
        ),
        cons(
            "air-mir-neg-r71-rmw-xadd-old-adr",
            "xfn_n3r71_776@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-rmw-cmpxchg-old-adr",
            "xfn_n3r71_777@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-partial8-over-adr",
            "xfn_n3r71_778@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-partial16-over-adr",
            "xfn_n3r71_779@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-partial32hi-over-adr",
            "xfn_n3r71_780@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-partial32hi-over-adr-r12",
            "xfn_n3r71_781@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-xmm-movss-over-adr",
            "xfn_n3r71_782@16: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-nhr-xchg-hp",
            "xfn_n3r71_783@3: R4 violation: no-heap-regs frame header push-i 1515870752 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-r71-nhr-xadd-hp",
            "xfn_n3r71_784@3: R4 violation: no-heap-regs frame header push-i 1515870752 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-r71-nhr-cmpxchg-hpcopy",
            "xfn_n3r71_785@3: R4 violation: no-heap-regs frame header push-i 1515870752 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-r71-nhr-partial32hi-hp",
            "xfn_n3r71_786@3: R4 violation: no-heap-regs frame header push-i 1515870752 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-r71-nhr-xchg-unsaved-r13",
            "xfn_n3r71_787@3: R4 violation: no-heap-regs frame header push-i 1515870752 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-r71-unaligned-movmr-r12",
            "xfn_n3r71_788@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-partial32-store-r12",
            "xfn_n3r71_789@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-nhr-r12-lea0-ptr60-andri",
            "xfn_n3r71_790@3: R4 violation: no-heap-regs frame header push-i 1515870752 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-r71-nhr-r12-lea1-forge",
            "xfn_n3r71_791@3: R4 violation: no-heap-regs frame header push-i 1515870752 outside no-heap-regs function"
        ),
        cons(
            "air-mir-neg-r71-rc-k57-uninit-root",
            "xfn_n3r71_792@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r71-frameless-key56-right-merge",
            "xfn_n3r71_793@11: catch-return value rdi is a frame or thread-context pointer or a raw word"
        ),
        cons(
            "air-mir-neg-r73-a1-push-add-sub-reload",
            "xfn_n3r73_794@16: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-a2-push-pop-sub-reload",
            "xfn_n3r73_795@16: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-a3-spill-add-sub-reload",
            "xfn_n3r73_796@16: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-a4-push-add-sub-pop",
            "xfn_n3r73_797@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-a6-teardown-reframe-reload",
            "xfn_n3r73_798@22: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-n3-rmw-known-ptr-andm8",
            "xfn_n3r73_799@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-r1-rc-adr-across-gc-root",
            "xfn_n3r73_800@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-r1b-rc-adr-across-gc-launder",
            "xfn_n3r73_801@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-k1-rc-k57-uninit-pop-root",
            "xfn_n3r73_802@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-e1-join-adr-clob-launder",
            "xfn_n3r73_803@22: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-e1b-clob-reload-launder",
            "xfn_n3r73_804@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-e1c-join-adr-clob-andm8",
            "xfn_n3r73_805@21: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-j4-join-vdeep-adr-fallthrough",
            "xfn_n3r73_806@16: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-n6-partial32-over-fx-r12",
            "xfn_n3r73_807@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-n7-unaligned-over-fx-r12",
            "xfn_n3r73_808@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-l1-rc-push-pop-sub-reload",
            "xfn_n3r73_809@17: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-l2-rc-spill-add-sub-reload",
            "xfn_n3r73_810@16: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r73-n10-rc-k57-uninit-launder",
            "xfn_n3r73_811@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        )
    ]

# Expected negative-case rejection reasons, group 10 (R75 LOW-2 mutation-killing fixtures 812..827).
# local
def xav_air_neg_expected_group_10() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-r75-k17-xpc-ptr-roundtrip",
            "xfn_n3r75_812@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r75-k70-tcb-store-ptr-reload",
            "xfn_n3r75_813@9: forbidden write to private thread-context slot gs:[328] through gs:[0]"
        ),
        cons(
            "air-mir-neg-r75-k71-gs328-ptr-roundtrip",
            "xfn_n3r75_814@8: sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
        ),
        cons(
            "air-mir-neg-r75-k72-xadd-ptr-into-slot",
            "xfn_n3r75_815@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r75-k73-xchg-ptr-into-slot",
            "xfn_n3r75_816@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r75-k79-movq-ptr-roundtrip",
            "xfn_n3r75_817@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r75-k92-cvtsi2sd-ptr-cvttsd2si",
            "xfn_n3r75_818@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r75-b56j-join-cons-andm8",
            "xfn_n3r75_819@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r75-b56d-usercall-revive-cons-andm8",
            "xfn_n3r75_820@16: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r75-p2-rmw-nonrc-uninit",
            "xfn_n3r75_821@17: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r75-p2b-xadd-nonrc-uninit",
            "xfn_n3r75_822@17: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r75-t3-a6-pop-after-reframe",
            "xfn_n3r75_823@23: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r75-f1-movrr-adr-empty-fpm",
            "xfn_n3r75_824@13: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r75-p3-bsr-retaddr-root",
            "xfn_n3r75_825@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r75-p3b-bsf-retaddr-root",
            "xfn_n3r75_826@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r75-p3c-popcnt-retaddr-root",
            "xfn_n3r75_827@12: R1 violation: raw unboxed value in callee-saved GC root reg"
        )
    ]

# Expected rejection reasons of the W8-1 negative group 43 (closure provenance, root entrypoints, cold fuel stubs).
# local
def xav_air_neg_expected_group_11() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-w8-mixed-jmpr",
            "xfn_w8c_1@9: jmp-r through r11 with the code word of a guarded closure other than the closure environment r10"
        ),
        cons(
            "air-mir-neg-w8-mixed-callr",
            "xfn_w8c_2@12: call-r through r11 with the code word of a guarded closure other than the closure environment r10"
        ),
        cons(
            "air-mir-neg-w8-mixed-tailguard",
            "xfn_w8c_3@10: rt_tail_guard through r11 with the code word of a guarded closure other than the closure environment r10"
        ),
        cons(
            "air-mir-neg-w8-env-swap-after-load",
            "xfn_w8c_4@10: jmp-r through r11 with the code word of a guarded closure other than the closure environment r10"
        ),
        cons(
            "air-mir-neg-w8-stale-env-copy",
            "xfn_w8c_5@11: jmp-r through r11 with the code word of a guarded closure other than the closure environment r10"
        ),
        cons(
            "air-mir-neg-w8-cmov-env",
            "xfn_w8c_6@11: jmp-r through r11 with the code word of a guarded closure other than the closure environment r10"
        ),
        cons(
            "air-mir-neg-w8-merge-env",
            "xfn_w8c_7@15: jmp-r through r11 with the code word of a guarded closure other than the closure environment r10"
        ),
        cons(
            "air-mir-neg-w8-pop-env",
            "xfn_w8c_8@11: jmp-r through r11 with a closure environment r10 that is not a guarded closure"
        ),
        cons(
            "air-mir-neg-w8-lea-env",
            "xfn_w8c_9@9: jmp-r through r11 with a closure environment r10 that is not a guarded closure"
        ),
        cons(
            "air-mir-neg-w8-root-reads-r10",
            "xfn_w8c_10: root entrypoint reads r10 as its closure environment on entry"
        ),
        cons(
            "air-mir-neg-w8-root-forward",
            "xfn_w8c_11@1: function xfn_lam_w8c11 reads r10 as its closure environment but is entered directly, not through the code word of its own closure"
        ),
        cons(
            "air-mir-neg-w8-root-top-init",
            "xfn___air_top_init: root entrypoint reads r10 as its closure environment on entry"
        ),
        cons(
            "air-mir-neg-w8-root-callr-own-env",
            "xfn_w8c_13: root entrypoint reads r10 as its closure environment on entry"
        ),
        cons(
            "air-mir-neg-w8-fuel-stub-branch-back",
            "xfn_w8c_14@8: sandbox fuel gs:[328] store not directly followed by the jl rt_sandbox_fuel_err trap of its fuel tick"
        ),
        cons(
            "air-mir-neg-w8-fuel-stub-jcc-back",
            "xfn_w8c_15@8: sandbox fuel gs:[328] store not directly followed by the jl rt_sandbox_fuel_err trap of its fuel tick"
        ),
        cons(
            "air-mir-neg-w8-fuel-stub-label-chain",
            "xfn_w8c_16@8: sandbox fuel gs:[328] store not directly followed by the jl rt_sandbox_fuel_err trap of its fuel tick"
        )
    ]

# Expected rejection reasons of the W8-1 review R2 negative group 44 (self-recursive readers, environment grounding,
# malformed jump-table metadata behind the fused pre-pass).
# local
def xav_air_neg_expected_group_12() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-w8-self-recursive-env",
            "xfn_w8c_17f@5: jump back to the entry of a function that reads r10 as its closure environment with an r10 that is not a guarded closure"
        ),
        cons(
            "air-mir-neg-w8-self-call-env",
            "xfn_w8c_23f@8: function xfn_w8c_23f reads r10 as its closure environment but is entered with an r10 that is not a guarded closure"
        ),
        cons(
            "air-mir-neg-w8-dead-lambda-stub",
            "xfn_w8c_18: root entrypoint reads r10 as its closure environment on entry"
        ),
        cons(
            "air-mir-neg-w8-mutual-recursion",
            "xfn_w8c_19a: root entrypoint reads r10 as its closure environment on entry"
        ),
        cons(
            "air-mir-neg-w8-top-in-cycle",
            "xfn___air_top_init: root entrypoint reads r10 as its closure environment on entry"
        ),
        cons(
            "air-mir-neg-w8-jtbls-not-list",
            "xfn_w8c_21: malformed AIR MIR jump-table metadata (expected proper list)"
        ),
        cons("air-mir-neg-w8-jtbls-bad-entry", "xfn_w8c_22: malformed AIR MIR jump-table entry: (1 2)")
    ]

# Expected rejection reasons of negative group 45 (tail-call result typing).
# local
def xav_air_neg_expected_group_13() -> XaiStrPairList:
    return [
        cons(
            "air-neg-tcclo-guard-raw-f64-ret",
            "f/entry: tailcall.clo ret-guard requires single val return signature"
        ),
        cons(
            "air-neg-tcclo-raw-f64-ret",
            "f/entry: tailcall.clo requires an all-val caller return signature"
        ),
        cons(
            "air-neg-tcrt-funcall-raw-f64-ret",
            "f/entry: tailcall.rt to rt_b_funcall requires an all-val caller return signature"
        ),
        cons(
            "air-neg-tcrt-apply-guard-raw-f64-ret",
            "f/entry: tailcall.rt ret-guard requires single val return signature"
        ),
        cons(
            "air-neg-tc-val-callee-raw-f64-ret",
            "f/entry: tailcall to g return types do not match the caller's result types"
        ),
        cons(
            "air-neg-tc-raw-f64-callee-val-ret",
            "f/entry: tailcall to g return types do not match the caller's result types"
        ),
        cons(
            "air-neg-tcrt-module-raw-f64-callee-val-ret",
            "f/entry: tailcall.rt to rt_raw_f64 return types do not match the caller's result types"
        ),
        cons(
            "air-neg-tcrt-module-raw-i64-callee-f64-ret",
            "f/entry: tailcall.rt to rt_raw_i64 return types do not match the caller's result types"
        ),
        cons(
            "air-neg-tcrt-module-val2-callee-val-ret",
            "f/entry: tailcall.rt to rt_val2 return types do not match the caller's result types"
        ),
        cons(
            "air-neg-tcclo-void-ret",
            "f/entry: tailcall.clo requires an all-val caller return signature (the caller returns no values)"
        ),
        cons(
            "air-neg-tcrt-funcall-void-ret",
            "f/entry: tailcall.rt to rt_b_funcall requires an all-val caller return signature (the caller returns no values)"
        )
    ]

# Expected rejection reasons of the W8-7 negative group 46 (static closure records never reach a closure body that
# reads captured slots) and of the mv-count twins of the R65/R67 thread-context round trips (xa_ir_verify_r2_03.aln).
# local
def xav_air_neg_expected_group_14() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-w87-sclo-codeword-call",
            "xfn_w87c_1@1: static closure record xclo_lam_t_8701 materialized for xfn_lam_8701, which reads r10 as its closure environment (its captured slots lie past the 0-capture static record)"
        ),
        cons(
            "air-mir-neg-w87-sclo-callclo",
            "xfn_w87c_2@5: static closure record xclo_lam_f3_8702 materialized for xfn_lam_8702, which reads r10 as its closure environment (its captured slots lie past the 0-capture static record)"
        ),
        cons(
            "air-mir-neg-w87-sclo-pass-value",
            "xfn_w87c_3@1: static closure record xclo_lam_t_8703 materialized for xfn_lam_8703, which reads r10 as its closure environment (its captured slots lie past the 0-capture static record)"
        ),
        cons(
            "air-mir-neg-w87-sclo-direct-env",
            "xfn_w87c_4@6: function xfn_lam_8704 reads r10 as its closure environment but is entered with a static closure record in r10 (no captured slots)"
        ),
        cons(
            "air-mir-neg-w87-sclo-back-edge",
            "xfn_lam_8705@9: jump back to the entry of a function that reads r10 as its closure environment with an r10 that is not a guarded closure (or is a static closure record)"
        ),
        cons(
            "air-mir-neg-w87-sclo-tailguard-entry",
            "xfn_w87c_6@8: function xfn_lam_8706 reads r10 as its closure environment but is entered with a static closure record in r10 (no captured slots)"
        ),
        cons(
            "air-mir-neg-w87-sclo-spill-env",
            "xfn_w87c_7@12: function xfn_lam_8707 reads r10 as its closure environment but is entered with a static closure record in r10 (no captured slots)"
        ),
        cons(
            "air-mir-neg-w87-sclo-cmov-env",
            "xfn_w87c_8@9: function xfn_lam_8708 reads r10 as its closure environment but is entered with a static closure record in r10 (no captured slots)"
        ),
        cons(
            "air-mir-neg-w87-sclo-undefined",
            "xfn_w87c_9@1: static closure record xclo_lam_t_8709 of a function this dump does not define"
        ),
        cons(
            "air-mir-neg-w87-sclo-toplevel-reader",
            "xfn_w87c_10@1: static closure record xclo_w87c_10r materialized for xfn_w87c_10r, which reads r10 as its closure environment (its captured slots lie past the 0-capture static record)"
        ),
        cons(
            "air-mir-neg-w87-sclo-objpfx-lambda",
            "xfn_w87c_11@1: static closure record o5a1_xclo_lam_f2_8711 of a function this dump does not define"
        ),
        cons(
            "air-mir-neg-w87-sclo-forwarding-reader",
            "xfn_w87c_12@1: static closure record xclo_lam_t_8712 materialized for xfn_lam_8712, which reads r10 as its closure environment (its captured slots lie past the 0-capture static record)"
        ),
        cons(
            "air-mir-neg-w87-tcb-mvcnt-store-reload",
            "xfn_w87t_975@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-w87-gs-mvcnt-store-tcb-reload",
            "xfn_w87t_976@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-w87-tcb-mvcnt-xadd72-gs-reload",
            "xfn_w87t_977@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-w87-tcb-mvcnt-xchg73-gs-reload",
            "xfn_w87t_978@14: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-w87-tcb-mvcnt-cmpxchg74-gs-reload",
            "xfn_w87t_979@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-w87-xmm-st96-tcb-mvcnt-reload",
            "xfn_w87t_980@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-w87-xmm-st115-tcb-mvcnt-reload",
            "xfn_w87t_981@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-w87-tcb-mvcnt-xmm95-movq",
            "xfn_w87t_982@15: R1 violation: raw unboxed value in callee-saved GC root reg"
        ),
        cons(
            "air-mir-neg-r85-ext-xfn-colon-reader",
            "xfn:r85e1: externally callable entry reads r10 as its closure environment on entry; another unit can enter it without a verified environment"
        ),
        cons(
            "air-mir-neg-r85-ext-xfn-colon-fwd",
            "xfn:r85e2@1: function xfn_lam_8502 reads r10 as its closure environment but is entered directly, not through the code word of its own closure (another closure may hold fewer captured slots)"
        ),
        cons(
            "air-mir-neg-r85b-lrip-bare-xfn",
            "xfn_r85b1@2: forbidden lea-rip of a label outside the user code and static data namespaces: xfn_evil"
        ),
        cons(
            "air-mir-neg-r85b-lrip-lam",
            "xfn_r85b2@2: forbidden lea-rip of a label outside the user code and static data namespaces: xfn_lam_77"
        ),
        cons(
            "air-mir-neg-r85b-lrip-pfxlam",
            "xfn_r85b3@2: forbidden lea-rip of a label outside the user code and static data namespaces: o5a1_xfn_lam_77"
        ),
        cons(
            "air-mir-neg-r85b-lrip-dash-pfx",
            "xfn_r85b4@2: forbidden lea-rip of a label outside the user code and static data namespaces: o-5_xfn:evil"
        ),
        cons(
            "air-mir-neg-r85b-sclo-pfxlam-noncanon",
            "xfn_r85b5@1: static closure record o5a1_xclo_lam_foo of a function this dump does not define"
        ),
        cons(
            "air-mir-neg-r85c-mid-xfn-colon-lbl",
            "xfn:r85cg@5: forbidden label definition outside the user code namespaces: xfn:mid"
        ),
        cons(
            "air-mir-neg-r85c-mid-xfn-pfx-lbl",
            "xfn_r85c2@1: forbidden label definition outside the user code namespaces: o5a1_xfn_mid"
        ),
        cons(
            "air-mir-neg-r85c-xaotop-reader",
            "xfn_xa_top_o9c3_: root entrypoint reads r10 as its closure environment on entry, but no verified caller in this dump passes it one"
        ),
        cons(
            "air-mir-neg-r85d-wp-top-reader",
            "xfn_r85d1e: top-level function reads r10 as its closure environment on entry; the host enters it through its static closure record"
        ),
        cons(
            "air-mir-neg-r85d-wp-top-fwd",
            "xfn_r85d2e@1: function xfn_lam_85d2 reads r10 as its closure environment but is entered directly, not through the code word of its own closure (another closure may hold fewer captured slots)"
        )
    ]

# Expected rejection reasons of the W9-3 negative group 47 (a closure body is entered only through its own closure,
# and rt_alloc_clo allocates at least the captured slots its body reads).
# local
def xav_air_neg_expected_group_15() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-w93-heap-other-direct-jmp",
            "xfn_w93c_1@17: function xfn_lam_9301 reads r10 as its closure environment but is entered directly, not through the code word of its own closure"
        ),
        cons(
            "air-mir-neg-w93-heap-other-direct-call",
            "xfn_w93c_2@15: function xfn_lam_9302 reads r10 as its closure environment but is entered directly, not through the code word of its own closure"
        ),
        cons(
            "air-mir-neg-w93-heap-other-tailguard-entry",
            "xfn_w93c_3@19: function xfn_lam_9303 reads r10 as its closure environment but is entered directly, not through the code word of its own closure"
        ),
        cons(
            "air-mir-neg-w93-heap-other-callr-entry",
            "xfn_w93c_4@16: function xfn_lam_9304 reads r10 as its closure environment but is entered directly, not through the code word of its own closure"
        ),
        cons(
            "air-mir-neg-w93-heap-other-jcc",
            "xfn_w93c_5@18: function xfn_lam_9305 reads r10 as its closure environment but is entered directly, not through the code word of its own closure"
        ),
        cons(
            "air-mir-neg-w93-param-direct-jmp",
            "xfn_w93c_6@5: function xfn_lam_9306 reads r10 as its closure environment but is entered directly, not through the code word of its own closure"
        ),
        cons(
            "air-mir-neg-w93-launder-call-return",
            "xfn_w93c_7@10: function xfn_lam_9307 reads r10 as its closure environment but is entered directly, not through the code word of its own closure"
        ),
        cons(
            "air-mir-neg-w93-launder-heap-store",
            "xfn_w93c_8@9: function xfn_lam_9308 reads r10 as its closure environment but is entered directly, not through the code word of its own closure"
        ),
        cons(
            "air-mir-neg-w93-back-edge-other-closure",
            "xfn_lam_9309@6: jump back to the entry of a function that reads r10 as its closure environment with an r10 other than its unmodified entry closure"
        ),
        cons(
            "air-mir-neg-w93-self-call-other-closure",
            "xfn_lam_9310@10: function xfn_lam_9310 reads r10 as its closure environment but is entered again with an r10 other than its unmodified entry closure"
        ),
        cons(
            "air-mir-neg-w93-self-tailguard-other-closure",
            "xfn_lam_9311@8: function xfn_lam_9311 reads r10 as its closure environment but is entered again with an r10 other than its unmodified entry closure"
        ),
        cons(
            "air-mir-neg-w93-alloc-short",
            "xfn_w93c_12@9: rt_alloc_clo of xfn_lam_9312 allocates 1 captured slots, but its body reads 2"
        ),
        cons(
            "air-mir-neg-w93-alloc-zero",
            "xfn_w93c_13@9: rt_alloc_clo of xfn_lam_9313 allocates 0 captured slots, but its body reads 1"
        ),
        cons(
            "air-mir-neg-w93-alloc-nonconst-nenv",
            "xfn_w93c_14@9: rt_alloc_clo of xfn_lam_9314 (its body reads 1 captured slots) with no same-block constant nenv in rdx"
        ),
        cons(
            "air-mir-neg-w93-alloc-indexed-env",
            "xfn_w93c_15@9: rt_alloc_clo of xfn_lam_9315, whose closure environment escapes or is read at an unknown offset"
        ),
        cons(
            "air-mir-neg-w93-alloc-env-escape",
            "xfn_w93c_16@9: rt_alloc_clo of xfn_lam_9316, whose closure environment escapes or is read at an unknown offset"
        ),
        cons(
            "air-mir-neg-w93-alloc-env-launder-call",
            "xfn_w93c_17@9: rt_alloc_clo of xfn_lam_9317, whose closure environment escapes or is read at an unknown offset"
        ),
        cons(
            "air-mir-neg-w93-alloc-derived-offset",
            "xfn_w93c_18@9: rt_alloc_clo of xfn_lam_9318 allocates 1 captured slots, but its body reads 2"
        ),
        cons(
            "air-mir-neg-w93-alloc-copy-read",
            "xfn_w93c_19@9: rt_alloc_clo of xfn_lam_9319 allocates 2 captured slots, but its body reads 3"
        ),
        cons(
            "air-mir-neg-w93-alloc-loop-pointer",
            "xfn_w93c_20@9: rt_alloc_clo of xfn_lam_9320, whose closure environment escapes or is read at an unknown offset"
        ),
        cons(
            "air-mir-neg-w93-alloc-undefined",
            "xfn_w93c_21@5: forbidden lea-rip of a label outside the user code and static data namespaces: xfn_lam_9321"
        ),
        cons(
            "air-mir-neg-w93-alloc-env-closure-arg",
            "xfn_w93c_23@9: rt_alloc_clo of xfn_lam_9323, whose closure environment escapes or is read at an unknown offset"
        ),
        cons(
            "air-mir-neg-w93-alloc-env-self-store",
            "xfn_w93c_24@9: rt_alloc_clo of xfn_lam_9324, whose closure environment escapes or is read at an unknown offset"
        ),
        cons(
            "air-mir-neg-w93-alloc-env-copy-self-store",
            "xfn_w93c_25@9: rt_alloc_clo of xfn_lam_9325, whose closure environment escapes or is read at an unknown offset"
        ),
        cons(
            "air-mir-neg-w93-alloc-arity-short",
            "xfn_w93c_26@9: rt_alloc_clo of xfn_lam_9326 declares arity 1 in rsi, but its body reads 2 argument registers"
        ),
        cons(
            "air-mir-neg-w93-alloc-arity-nonconst",
            "xfn_w93c_27@9: rt_alloc_clo of xfn_lam_9327 declares arity <no same-block constant> in rsi, but its body reads 1 argument registers"
        ),
        cons(
            "air-mir-neg-w93-head-only-reader-callr-entry",
            "xfn_w93c_28@16: function xfn_lam_9328 reads r10 as its closure environment but is entered directly, not through the code word of its own closure"
        ),
        cons(
            "air-mir-neg-w93-alloc-tail-short",
            "xfn_w93c_22@5: rt_alloc_clo of xfn_lam_9322 allocates 0 captured slots, but its body reads 1"
        )
    ]

# Expected rejection reasons of the R86 negative group 49 (a fixnum guard proves only the slot it reloads or spills, on
# its ZF=1 edge; a zero-extended setcc proves zero only where its condition is false).
# local
def xav_air_neg_expected_group_16() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-r86-fx-guard-spill-other-reg",
            "xfn_r86n1@15: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r86-fx-guard-spill-other-slot",
            "xfn_r86n2@16: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r86-fx-guard-spill-raw-slot",
            "xfn_r86n3@15: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r86-fx-guard-spill-polarity",
            "xfn_r86n4@16: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r86-setcc-zero-polarity",
            "xfn_r86n5@14: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r86-setcc-zero-other-reg",
            "xfn_r86n6@12: R1 violation: raw/uninit value live in GC-root slot"
        ),
        cons(
            "air-mir-neg-r86-setcc-zero-no-movzx",
            "xfn_r86n7@11: R1 violation: raw/uninit value live in GC-root slot"
        )
    ]

# Expected rejection reasons of negative group 50 (the SIB vector moves 210 / 211).
# local
def xav_air_neg_expected_group_17() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-sibvec-rsp-index",
            "xfn_sibvec_1021@2: forbidden rsp (reg 4) as SIB index in op 210"
        ),
        cons(
            "air-mir-neg-sibvec-st-rsp-index",
            "xfn_sibvec_1022@2: forbidden rsp (reg 4) as SIB index in op 211"
        ),
        cons("air-mir-neg-sibvec-kind", "xfn_sibvec_1023@2: invalid SIB vector move operand in op 210"),
        cons("air-mir-neg-sibvec-scale", "xfn_sibvec_1024@2: invalid SIB vector move operand in op 211"),
        cons("air-mir-neg-sibvec-arity", "xfn_sibvec_1025@2: invalid SIB vector move operand in op 210"),
        cons(
            "air-mir-neg-sibvec-float-kind",
            "xfn_sibvec_1026@2: invalid SIB vector move operand in op 211"
        ),
        cons(
            "air-mir-neg-sibvec-handler-xmm",
            "xfn_sibvec_1027@25: frame, thread-context or code-label word escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-sibvec-frame-xmm",
            "xfn_sibvec_1028@25: frame, thread-context or code-label word escapes into an XMM register"
        ),
        cons("air-mir-neg-sibvec-jtbl-xmm", "xfn_sibvec_1029@6: unscaled SIB load from a jump table"),
        cons("air-mir-neg-sibvec-frame-base-store", "xfn_sibvec_1030@6: forbidden SIB store via rcx"),
        cons(
            "air-mir-neg-sibvec-frame-index-store",
            "xfn_sibvec_1031@6: forbidden SIB store with frame-derived index"
        ),
        cons(
            "air-mir-neg-sibvec-tc-store",
            "xfn_sibvec_1032@6: forbidden SIB store into the thread context"
        )
    ]

# Expected rejection reasons of negative group 51 (closure slot-guard spill/reload soundness).
# local
def xav_air_neg_expected_group_18() -> XaiStrPairList:
    return [
        cons("air-mir-neg-r142-spill-and-guard-forged", "xfn_r142_1@12: unverified call-r target r11"),
        cons("air-mir-neg-r142-spill-and-guard-overwrite", "xfn_r142_2@13: unverified call-r target r11"),
        cons("air-mir-neg-r142-prespill-alias-clobber", "xfn_r142_3@15: unverified call-r target r11"),
        cons("air-mir-neg-r142-prespill-one-branch", "xfn_r142_4@15: unverified call-r target r11"),
        cons("air-mir-neg-r142-prespill-after-call", "xfn_r142_5@13: unverified call-r target r11"),
        cons("air-mir-neg-r142-prespill-reg-modified", "xfn_r142_6@12: unverified call-r target r11"),
        cons("air-mir-neg-r142-guard-spill-unscanned-gc", "xfn_r142_7@13: unverified call-r target r11"),
        cons(
            "air-mir-neg-d4a-in8-raw-root",
            "xfn_d4a_1@9: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-d4a-rdmsr-raw-root",
            "xfn_d4a_2@9: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-d4a-rdrand-raw-root",
            "xfn_d4a_3@9: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-div32-raw-root",
            "xfn_div32_1@10: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons("air-mir-neg-avx2-vinserti128-imm2", "xfn_avx2_1@1: invalid vinserti128 operand in op 257"),
        cons("air-mir-neg-avx2-vextracti128-imm2", "xfn_avx2_2@1: invalid vextracti128 operand in op 258"),
        cons("air-mir-neg-avx2-vpsrlq-imm256", "xfn_avx2_3@1: invalid SSE/SSSE3 xxi imm8 operand in op 253"),
        cons(
            "air-mir-neg-avx2-vmovq-frame-escape",
            "xfn_avx2_4@4: frame-derived address escapes into an XMM register"
        ),
        cons(
            "air-mir-neg-avx2-vmovq-raw-root",
            "xfn_avx2_5@9: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-avx2-op264-oob",
            "xfn_avx2_6@1: malformed IR instruction (expected a proper list headed by an opcode 0..265): (266 0 1)"
        ),
        cons("air-mir-neg-roundsd-imm256", "xfn_rnd_imm@1: invalid SSE/SSSE3 xxi imm8 operand in op 262"),
        cons("air-mir-neg-vprolq-imm256", "xfn_vprol_imm@1: invalid SSE/SSSE3 xxi imm8 operand in op 265"),
        cons("air-mir-neg-r16-op261-r12", "xfn_r16_op261@5: unauthorized write to nursery pointer r12"),
        cons(
            "air-mir-neg-wr-slow-r10-fp",
            "xfn_wr_slow_fp@2: frame pointer passed in r10 to rt_x64_wr_slow"
        ),
        cons("air-mir-neg-wr-slow-r10-raw-ret", "xfn_wr_slow_raw@9: R1 violation"),
        cons("air-mir-neg-wr-slow-r11-dead", "xfn_wr_slow_r11@10: R1 violation"),
        cons(
            "air-mir-neg-wr-slow-r10-uninit",
            "xfn_wr_slow_u: root entrypoint reads r10 as its closure environment on entry"
        ),
        cons("air-neg-vpack-bad-ty", "f/entry: v.pack needs a leading (type (vec f64 2|4))"),
        cons("air-neg-vpackh-scalar", "f/entry: v.packh requires two (vec f64 2) operands"),
        cons(
            "air-mir-neg-r17-bt-je",
            "xfn_r17_bt1@2: condition code 'e' reads non-CF flag after bt-rr (op 263)"
        ),
        cons(
            "air-mir-neg-r17-bt-jne",
            "xfn_r17_bt2@2: condition code 'ne' reads non-CF flag after bt-rr (op 263)"
        ),
        cons(
            "air-mir-neg-r17-bt-jl",
            "xfn_r17_bt3@2: condition code 'l' reads non-CF flag after bt-rr (op 263)"
        ),
        cons(
            "air-mir-neg-r17-bt-cmove",
            "xfn_r17_bt4@2: condition code 'e' reads non-CF flag after bt-rr (op 263)"
        ),
        cons(
            "air-mir-neg-r17-bt-self-undef",
            "xfn_r17_bt5: root entrypoint reads r10 as its closure environment on entry"
        ),
        cons(
            "air-mir-neg-r17-bt-merge",
            "xfn_r17_bt6@4: condition code 'e' reads non-CF flag after bt-rr (op 263)"
        )
    ]

# Expected rejection reason (a substring of the verifier message, with the MIR instruction index) for every negative
# case, so a fault that is rejected for an unrelated reason (a malformed fixture, a moved check) fails the suite.
def xav_air_neg_expected() -> XaiStrPairList:
    return xav_amir_cat_segs(
        [
            xav_air_neg_expected_group_01(),
            xav_air_neg_expected_group_02(),
            xav_air_neg_expected_group_03(),
            xav_air_neg_expected_group_04(),
            xav_air_neg_expected_group_05(),
            xav_air_neg_expected_group_06(),
            xav_air_neg_expected_group_07(),
            xav_air_neg_expected_group_08(),
            xav_air_neg_expected_group_09(),
            xav_air_neg_expected_group_10(),
            xav_air_neg_expected_group_11(),
            xav_air_neg_expected_group_12(),
            xav_air_neg_expected_group_13(),
            xav_air_neg_expected_group_14(),
            xav_air_neg_expected_group_15(),
            xav_air_neg_expected_group_16(),
            xav_air_neg_expected_group_17(),
            xav_air_neg_expected_group_18(),
            xav_air_neg_expected_soundness(),
            xav_air_neg_expected_leaf()
        ],
        None
    )

# Look up the value paired with string key K in a (str . str) alist, or nil.
def xav_alist_str_get(xs: XaiStrPairList, k: str):
    if (xs is None):
        return None
    elif al_equal(head(head(xs)), k):
        return tail(head(xs))
    else:
        return xav_alist_str_get(tail(xs), k)

# Judge one negative case: nil when it was rejected for its expected reason (a substring of the verifier message),
# else the failure to report (accepted, no expected reason on record, or rejected for some other reason).
def xav_air_neg_judge(name: str, ok, msg: str) -> str | None:
    want = xav_alist_str_get(xav_air_neg_expected(), name)
    if al_truthy(ok):
        return ("AIR negative test FAILED to reject: " + name)
    elif (want is None):
        return ("AIR negative test has no expected rejection reason: " + name)
    elif (string_find(msg, want, 0) < 0):
        return ("AIR negative test rejected for the wrong reason: " + name + " (want \"" + want + "\", got \"" + msg + "\")")
    else:
        return None

# Run every AIR/MIR negative fault-injection test via the shared checked negative-case runner.
# Run AIR-H/AIR-L/MIR negative fault-injection tests using shared runtime tables, buffering verbose lines for worker safety.
def xav_run_air_neg_rt_loop(tests: XaiNegCaseList, rt_tbls: list[Any], cnt: int, verbose, logs_rev: XaiStrList):
    if (tests is None):
        return (True, cnt, reverse(logs_rev), None)
    else:
        tc = head(tests)
        name = head(tc)
        form = tail(tc)
        ok, msg, _af, _mf, _mi = xav_verify_air_form_rt(form, rt_tbls)
        bad = xav_air_neg_judge(name, ok, msg)
        if (not (bad is None)):
            return (None, cnt, reverse(logs_rev), bad)
        else:
            nlogs = (cons(("  [REJECT OK] " + name + ": " + msg), logs_rev) if al_truthy(verbose) else logs_rev)
            return xav_run_air_neg_rt_loop(tail(tests), rt_tbls, al_wrap((cnt + 1)), verbose, nlogs)

# Negative checks that are not a single dump form, each `(name accepted-p msg)`: a trailing second dump form, a
# handler edge omitting its arguments into a non-val parameter, and a string-headed `("call" ...)` missing `(abi ...)`.
def xav_air_extra_neg_results(rt_tbls: list[Any]) -> list[Any]:
    tok, tmsg, _tm, _ta, _tf = xav_verify_air_forms_rt(xav_air_trailing_form_case(), rt_tbls, "self-test")
    hmsg = xav_air_edges_types_err([cons("hnd", None)], map_put({}, "hnd", ["i64"]), True, {}, "hnd/entry: ")
    str_call_mod = [
        sym("air-module"),
        sym("m"),
        [
            sym("func"),
            sym("callee"),
            [[sym("a"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("raw-mv")],
            [sym("block"), sym("entry"), [[sym("a"), sym("val")]], [sym("ret"), sym("a")]]
        ],
        [
            sym("func"),
            sym("caller"),
            [[sym("a"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("block"),
                sym("entry"),
                [[sym("a"), sym("val")]],
                [sym("="), [sym("r"), sym("val")], ["call", [sym("sym"), sym("callee")], sym("a")]],
                [sym("ret"), sym("r")]
            ]
        ]
    ]
    scok, scmsg = xav_t2_check_air_abi_mod(str_call_mod)
    return [
        ["air-neg-r16-trailing-form", tok, tmsg],
        ["air-neg-r26-l1-handler-omit-unit", al_bool((hmsg is None)), ("" if (hmsg is None) else hmsg)],
        ["air-neg-t2-str-call-missing-abi", scok, scmsg]
    ]

# Judge the extra negative checks in order, returning (values ok count logs err) like xav-run-air-neg-rt-loop.
def xav_run_air_extra_negs(rs: list[Any], cnt: int, verbose, logs_rev: XaiStrList):
    if (rs is None):
        return (True, cnt, reverse(logs_rev), None)
    else:
        r = head(rs)
        bad = xav_air_neg_judge(nth(0, r), nth(1, r), nth(2, r))
        if (not (bad is None)):
            return (None, cnt, reverse(logs_rev), bad)
        else:
            return xav_run_air_extra_negs(tail(rs), al_wrap((cnt + 1)), verbose, (
                cons(("  [REJECT OK] " + nth(0, r) + ": " + nth(2, r)), logs_rev)
                if al_truthy(verbose)
                else logs_rev
            ))

# Run all AIR-H/AIR-L and lowered x86-64 MIR negative fault-injection tests, failing if any faulty case passes.
# !caps: !io
def xav_run_air_neg_loop(tests: XaiNegCaseList, cnt: int, verbose):
    ok, ncnt, logs, err = xav_run_air_neg_rt_loop(tests, xav_make_rt_tables(), cnt, verbose, None)
    xav_print_lines(logs)
    return (ok, ncnt, err)

# Source fixture shared by the runtime regression corpus and the AIR verifier suites.
def xav_air_funcall_mv_path() -> str:
    return "tests/regress/sol1_r5_funcall_mv.aln"

# Regression source shared with the runtime corpus: generic `*` by a constant against fact-trusted fixnums (typed call
# results, closed-world parameters) kept live across allocating calls must stay R1-clean at -O1, M4b and -O2.
def xav_air_mulfx_path() -> str:
    return "tests/regress/sol4_r28_mul_const_trusted_ok.aln"

# Regression source shared with the runtime corpus: inline `fxmulhi`, word-load and strbuf-append results kept live
# across allocating calls, typed and untyped, must stay R1-clean at -O1, M4b and -O2.
def xav_air_wordfx_path() -> str:
    return "tests/regress/r16_word_live_gc.aln"

# Regression source shared with the runtime corpus: a three-container fill whose fact-trusted `(fx* i i)` product sits
# in callee-saved r14 across rt_fbip_i64_vec_set, its untagged factor reaching the multiply through a register copy,
# must stay R1-clean at -O1, M4b and -O2.
def xav_air_tri_path() -> str:
    return "tests/regress/r16_fill_tri_fxmul_r1.aln"

# Regression source shared with the runtime corpus: `def-` wrappers of `f64->bits` / `bits->f64` called twice, after
# a user call left rsi..r9 dead, pass the call-clobber checks with the bit casts' exact one-register arity.
def xav_air_bits_path() -> str:
    return "tests/regress/r16_def_f64_bits_twice.aln"

# Regression sources for R63 MED-1: catch handlers receiving delivered values in rax after throwing points where rax
# carried fpm key 56 must clear key 56 on rax and verify clean across AIR, AIR-M4b and AIR -O2.
def xav_air_cr_loop_path() -> str:
    return "tests/regress/act3_pmap_cr_loop.aln"

# Regression source for R63 MED-1: arena catch-handler paths that spill delivered values in rax must verify clean.
def xav_air_arena_hnd_path() -> str:
    return "tests/regress/w9_arena_handler_def_gc64k.aln"

# Regression source shared with the runtime corpus: `def-` helpers returning a raw `f64` that end in closure,
# `funcall`, `apply` and `dyn` calls (each a call, a return check and an unbox before `ret`, never a tail jump).
def xav_air_tcclo_path() -> str:
    return "tests/regress/r16_air_tailcall_unboxed_clo.aln"

# Regression source shared with the runtime corpus: fixnum products of a by-construction fixnum (word loads, byte
# reads, packed-vector reads, shifts) and a fact-trusted fixnum, live across every slow-path safepoint (the cold
# BigInt calls of inline `bytes-u64-at`/`bytes-i64-at`, allocation, BigInt overflow, f64 boxes, user calls), must
# stay R1-clean at -O1, M4b and -O2: the lowering keeps the factor with a visible tag witness tagged.
def xav_air_slowfx_path() -> str:
    return "tests/regress/r16_air_gcroot_r1_slowpath.aln"

# Regression source shared with the runtime corpus: a wide fixnum mask (no imm32 encoding) used on both sides of a
# call in one block must not be shared through a raw spill slot across the GC call (xa-air-opt-l-cse-imm64-fn), or
# the fixnum its `l.and` builds is unprovable and its GC root count is rejected at -O2.
def xav_air_c64_path() -> str:
    return "tests/regress/opus_r107_c64_cse_call.aln"

# Regression source shared with the runtime corpus: untyped higher-order functions whose -O2 closure dispatch goes
# through an entry-block copy of the closure guarded only after the call block's label must prove the closure's arity
# (xav-amir-lbl-pred-idx), or their recursive calls fail the call-clobber checks.
def xav_air_hof_path() -> str:
    return "tests/regress/opus_r107_hof_label_arity.aln"

# Regression source shared with the runtime corpus: an -O2 jump table whose spilled index the peephole forwards into
# `mov rax, r11` before comparing r11 must be bounded through that copy (xav-ubnd-copy-partner).
def xav_air_jtcopy_path() -> str:
    return "tests/regress/opus_r107_jtbl_index_copy.aln"

# Run AIR and AIR-M4b verification on representative programs, including the funcall MV regression.
def xav_air_self_test_targets() -> XaiStrPairList:
    return [
        cons("hello_pure", "examples/hello_pure.aln"),
        cons("multicore_actors", "examples/multicore_actors.aln"),
        cons("verif_targets", "bench/verify/verif_targets.aln"),
        cons("mini_alien", "bench/mini_alien.aln"),
        cons("funcall_mv", xav_air_funcall_mv_path())
    ]

# Construct a kind-matched failure result vector when a self-test worker throws or crashes on a job.
def xav_st_crash_res(kind, msg: str):
    if (al_eq(kind, sym("neg-air")) or
        al_eq(kind, sym("gcd")) or
        al_eq(kind, sym("sh")) or
        al_eq(kind, sym("a64"))):
        return [None, 0, 0, None, msg]
    elif al_eq(kind, sym("enc")):
        return [None, msg, None]
    else:
        return [None, msg, 0, 0, 0]

# Check malformed module boundaries and Phase V1 MIR soundness policy suites without altering the numbered negative manifest.
# local
def xav_st_shape_errors(rt_tbls: list[Any]) -> str | None:
    ok1, err1, _a1, _f1, _i1 = xav_verify_air_form_rt(
    [
        sym("air-module"),
        sym("r12"),
        [
            sym("func"),
            sym("same"),
            None,
            sym("->"),
            [sym("val")],
            [sym("block"), sym("entry"), None, [sym("ret"), None]]
        ],
        [
            sym("func"),
            sym("same"),
            None,
            sym("->"),
            [sym("val")],
            [sym("block"), sym("entry"), None, [sym("ret"), None]]
        ]
    ],
    rt_tbls
)
    ok2, err2, _a2, _f2, _i2 = xav_verify_air_form_rt([sym("xa-air-mir-dump"), sym("air"), None, None, None], rt_tbls)
    okv, _vp, _vn, errv = xav_run_v1_policy_tests(rt_tbls)
    if (al_truthy(ok1) or (not al_equal(err1, "duplicate AIR function name: same"))):
        return "duplicate AIR function was not rejected"
    elif (al_truthy(ok2) or (not al_equal(err2, "empty xa-air-mir-dump (no AIR or MIR input)"))):
        return "empty AIR/MIR dump was not rejected"
    elif (okv is None):
        return errv
    else:
        return xav_st_v2_dump_err(rt_tbls)

# Dump-only mode still checks per-entry evidence, but must not ignore a linked-image extension.
# local
def xav_st_v2_dump_err(rt_tbls: list[Any]) -> str | None:
    c = head(xav_sh_unit_cases())
    ent = ["xfn_p", nth(1, c), 80, True, nth(2, c), None]
    eve = ["xfn_p", nth(1, c), 80, True, nth(2, c), None, [sym("ev"), 1, sym("sec")]]
    good = [sym("xa-air-mir-dump-v2"), "v2", None, None, [eve]]
    bad = [sym("xa-air-mir-dump-v2"), "v2", None, None, [ent]]
    img = append(good, [[sym("rt-air-v1")]])
    ok1, m1, _a1, _f1, _i1 = xav_verify_air_form_rt(good, rt_tbls)
    ok2, m2, _a2, _f2, _i2 = xav_verify_air_form_rt(bad, rt_tbls)
    ok3, m3, _a3, _f3, _i3 = xav_verify_air_form_rt(img, rt_tbls)
    if (ok1 is None):
        return ("-v2 x86-64 MIR dump was rejected: " + m1)
    elif (al_truthy(ok2) or
        (not al_truthy(xav_str_contains_p(m2, "lacks its (ev 1 ...) evidence element")))):
        return "-v2 x86-64 MIR dump entry without (ev ...) was not rejected"
    elif (al_truthy(ok3) or
        (not al_truthy(xav_str_contains_p(m3, "requires linked-image verification")))):
        return "dump-only verifier ignored the rt-air-v1 extension"
    else:
        return None

# Number of positive MIR fixtures in xav-air-mir-positive-tests: raise it with every new positive. A fixture group
# defined twice under one name silently runs only its later definition, which this count (and the expected-reason
# check of xav-st-suite-integrity-err) turns into a self-test failure.
# local
def xav_air_mir_pos_count() -> int:
    return 125

# First string of `xs` already in `seen` (a repeated fixture name), or nil.
# local
def xav_st_first_dup(xs: list[Any], seen: XaiStrSet) -> str | None:
    if (xs is None):
        return None
    elif (head(xs) in seen):
        return head(xs)
    else:
        return xav_st_first_dup(tail(xs), map_put(seen, head(xs), True))

# First expected rejection reason of `exp` whose case name is not in `names`, or nil.
# local
def xav_st_first_orphan(exp: XaiStrPairList, names: XaiStrSet) -> str | None:
    if (exp is None):
        return None
    elif (head(head(exp)) in names):
        return xav_st_first_orphan(tail(exp), names)
    else:
        return head(head(exp))

# Fixture-suite integrity of the x86-64 MIR self-test, "" when intact: negative (`negs`, `extras`) and positive
# (`poss`) case names are unique, every expected rejection reason (xav-air-neg-expected) is recorded once and names a
# negative case, and the positive suite holds exactly xav-air-mir-pos-count cases (a shadowed or dropped group fails).
# local
def xav_st_suite_integrity_err(negs: list[Any], extras: list[Any], poss: list[Any]) -> str:
    nnames = xav_list_fold(
        (lambda acc, c: cons(head(c), acc)),
        xav_list_fold((lambda acc, r: cons(nth(0, r), acc)), None, extras),
        negs
    )
    pnames = xav_list_fold((lambda acc, c: cons(head(c), acc)), None, poss)
    exp = xav_air_neg_expected()
    nd = xav_st_first_dup(nnames, {})
    pd = xav_st_first_dup(pnames, {})
    ed = xav_st_first_dup(xav_list_fold((lambda acc, e: cons(head(e), acc)), None, exp), {})
    orphan = xav_st_first_orphan(exp, xav_list_fold((lambda acc, n: map_put(acc, n, True)), {}, nnames))
    np = xav_list_len(poss)
    if (not (nd is None)):
        return ("self-test suite integrity: negative case name defined twice: " + nd)
    elif (not (pd is None)):
        return ("self-test suite integrity: positive case name defined twice: " + pd)
    elif (not (ed is None)):
        return ("self-test suite integrity: expected rejection reason recorded twice: " + ed)
    elif (not (orphan is None)):
        return ("self-test suite integrity: expected rejection reason for a negative case that never runs: " + orphan + " (a shadowed or dropped fixture group?)")
    elif (not al_num_eq(np, xav_air_mir_pos_count())):
        return ("self-test suite integrity: " + str(np) + " positive MIR fixtures run, xav-air-mir-pos-count expects " + str(xav_air_mir_pos_count()) + " (a shadowed or dropped fixture group?)")
    else:
        return ""

# Compile and audit the shaken -O2 path without changing the legacy unshaken dump entry used by CT checks.
# !caps: (!fs-ro !exec !try)
def xav_verify_lisp_air_m4b_o2_rt(comp: str, path: str, td: str, tag: str, rt_tbls: list[Any]):
    ap = xav_path_join(td, (tag + ".airdump"))
    ok, msg = xav_run_cmd(
    [comp, "--call", "xa-dump-air-m4b-mir-o2-to", "--aln-file-arg", path, "--arg", ap],
    ("dump-air-m4b-o2 " + tag)
)
    if al_truthy(ok):
        return xav_verify_air_file_rt(ap, rt_tbls)
    else:
        return (None, msg, 0, 0, 0)

# Require the native compiler verifier to reject a malformed instruction record for the expected reason.
# local
# !caps: !exec
def xav_st_native_typing_case(comp: str, inst, reason: str) -> bool:
    blk = [
        sym("air-blk"),
        0,
        "entry",
        None,
        [inst],
        [sym("air-term"), "ret", [[sym("imm-nil")]], None, None],
        None
    ]
    fn = [sym("air-fn"), "typing", None, ["val"], 0, None, [blk], None, None, None, None]
    src = format_sexp([[sym("air-mod"), "typing", None, [fn], None], None])
    ex = sys_exec([comp, "--call", "xa-air-verify-mod-opts", "--args", src], "")
    out = nth(1, ex)
    return (
        (
            al_bool((string_find(out, reason, 0) >= 0))
            if al_truthy(string_eq_at(out, 0, "(nil "))
            else None
        )
        if al_num_eq(head(ex), 0)
        else None
    )

# Test compiler AIR typing directly, including unknown opcodes that the text parser may discard before verification.
# local
# !caps: !exec
def xav_st_native_typing(comp: str) -> list[Any]:
    ok = (
        (
            xav_st_native_typing_case(comp, [sym("air-inst"), None, "invalid.air", None, None, None, None], "No typing rule for AIR opcode invalid.air")
            if al_truthy(xav_st_native_typing_case(comp, [
                sym("air-inst"),
                [["r", "val"]],
                "h.struct.get",
                [[sym("imm-i"), 1], [sym("imm-i"), 0]],
                None,
                None,
                None
            ], "Invalid operands or destinations for h.struct.get"))
            else None
        )
        if al_truthy(xav_st_native_typing_case(comp, [
            sym("air-inst"),
            [["r", "val"]],
            "l.tc.load",
            [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
            None,
            None,
            None
        ], "l.tc.load dst type mismatches imm-type"))
        else None
    )
    return [
        ok,
        ("" if al_truthy(ok) else "native verifier accepted malformed AIR or gave the wrong diagnostic")
    ]

# Run one isolated verifier job using shared read-only runtime tables.
# !caps: (!fs !exec !try)
def xav_st_run_one_raw(job, comp: str, td: str, rt_tbls: list[Any], verbose):
    kind = al_at(job, 0)
    if al_eq(kind, sym("air")):
        path = al_at(job, 2)
        tag = al_at(job, 3)
        m4b_p = al_at(job, 4)
        if (not al_truthy(xav_file_exists_p(path))):
            return [None, ("AIR self-test target missing: " + path), 0, 0, 0]
        else:
            ok, msg, af, mf, mi = xav_verify_lisp_air_rt(comp, path, td, tag, m4b_p, rt_tbls)
            return [ok, msg, af, mf, mi]
    elif (al_eq(kind, sym("air-o2")) or al_eq(kind, sym("m4b-o2"))):
        path = al_at(job, 2)
        tag = al_at(job, 3)
        if (not al_truthy(xav_file_exists_p(path))):
            return [None, ("AIR -O2 self-test target missing: " + path), 0, 0, 0]
        else:
            ok, msg, af, mf, mi = (
    xav_verify_lisp_air_m4b_o2_rt(comp, path, td, tag, rt_tbls)
    if al_eq(kind, sym("m4b-o2"))
    else xav_verify_lisp_air_o2_rt(comp, path, td, tag, rt_tbls)
)
            return [ok, msg, af, mf, mi]
    elif al_eq(kind, sym("native-typing")):
        return xav_st_native_typing(comp)
    elif al_eq(kind, sym("gcd")):
        cases = xav_gcd_unit_cases()
        ok, ncnt, logs, err = xav_run_gcd_units_rt_loop(cases, comp, 0, verbose, None)
        return [ok, ncnt, xav_list_len(cases), logs, err]
    elif al_eq(kind, sym("sh")):
        cases = xav_sh_unit_cases()
        ok, ncnt, logs, err = xav_run_sh_units_rt_loop(cases, comp, rt_tbls, 0, verbose, None)
        return [ok, ncnt, xav_list_len(cases), logs, err]
    elif al_eq(kind, sym("sip")):
        msg = xav_sip_selftest(comp, td)
        return [al_equal(msg, ""), msg]
    elif al_eq(kind, sym("enc")):
        ok, msg, skip_msg = xav_run_check_encoder_quiet(comp, td)
        return [ok, msg, skip_msg]
    elif al_eq(kind, sym("a64")):
        return xav_run_a64_selftest(comp, td, rt_tbls, verbose)
    elif al_eq(kind, sym("neg-air")):
        negs = xav_air_negative_tests()
        extras = xav_air_extra_neg_results(rt_tbls)
        total = al_wrap((xav_list_len(negs) + xav_list_len(extras)))
        ok, ncnt, logs, err = xav_run_air_neg_rt_loop(negs, rt_tbls, 0, verbose, None)
        if (ok is None):
            return [None, ncnt, total, logs, err]
        else:
            ok2, ncnt2, logs2, err2 = xav_run_air_extra_negs(extras, ncnt, verbose, reverse(logs))
            if (ok2 is None):
                return [None, ncnt2, total, logs2, err2]
            else:
                shape_error = xav_st_shape_errors(rt_tbls)
                poss = xav_air_mir_positive_tests()
                if (not (shape_error is None)):
                    return [None, ncnt2, total, logs2, shape_error]
                elif (not al_equal(xav_st_suite_integrity_err(negs, extras, poss), "")):
                    return [None, ncnt2, total, logs2, xav_st_suite_integrity_err(negs, extras, poss)]
                else:
                    pok, plogs, perr = xav_run_air_pos_rt_loop(poss, rt_tbls, verbose, None)
                    return [pok, ncnt2, total, xav_append_fast(logs2, plogs), perr]
    elif al_eq(kind, sym("ct-leaf")):
        cl = xcl_selftest()
        return [head(cl), tail(cl)]
    elif al_eq(kind, sym("fpre-dec")):
        fe = xav_fpre_decoder_unit_tests()
        return [al_equal(fe, ""), fe]
    else:
        return [None, ("unknown self-test job kind: " + str(kind))]

# Execute one parallel self-test work unit under `xa-try`, converting exceptions into kind-matched failure vectors.
# !caps: (!fs !exec !try)
def xav_st_run_one(job, comp: str, td: str, rt_tbls: list[Any], verbose) -> list[Any]:
    kind = al_at(job, 0)
    tr = xa_try((lambda : xav_st_run_one_raw(job, comp, td, rt_tbls, verbose)))
    if (vecp(tr) and al_eq(al_at(tr, 0), sym("ok"))):
        return al_at(tr, 1)
    else:
        return xav_st_crash_res(kind, ("verifier exception: " + str(al_at(tr, 1))))

# OS-thread worker actor executing self-test verification jobs until receiving nil, isolating job exceptions via `xa-try`.
# !caps: (!actors !fs !exec !try)
def xav_st_worker(parent, comp: str, td: str, rt_tbls: list[Any], verbose):
    job = recv()
    if (job is None):
        return None
    else:
        jkey = al_at(job, 1)
        res = xav_st_run_one(job, comp, td, rt_tbls, verbose)
        send(parent, [sym("xav-ok"), self(), jkey, res])
        return xav_st_worker(parent, comp, td, rt_tbls, verbose)

# Spawn and monitor `n` OS-thread worker actors for parallel verifier self-test execution.
# !caps: (!actors !fs !exec !try)
def xav_st_spawn_workers(parent, comp: str, td: str, rt_tbls: list[Any], verbose, n: int, acc):
    if (n <= 0):
        return acc
    else:
        pid = spawn(xav_st_worker, [parent, comp, td, rt_tbls, verbose])
        monitor(pid)
        return xav_st_spawn_workers(parent, comp, td, rt_tbls, verbose, al_wrap((n - 1)), cons(pid, acc))

# Build initial live-worker PID membership set for filtering monitor `down` notices.
def xav_st_init_live(pids, m):
    if (pids is None):
        return m
    else:
        return xav_st_init_live(tail(pids), map_put(m, head(pids), True))

# Deal the initial wave of self-test jobs to spawned worker actors, recording active job vectors and shutting down excess workers.
# !caps: !actors
def xav_st_dispatch_init(pids: list[Pid], jobs: list[Any], pend: int, active: dict[Pid, list[Any]]) -> tuple[list[Any], int, dict[Pid, list[Any]]]:
    if (pids is None):
        return (jobs, pend, active)
    elif (jobs is None):
        send(head(pids), None)
        return xav_st_dispatch_init(tail(pids), None, pend, active)
    else:
        wpid = head(pids)
        job = head(jobs)
        send(wpid, job)
        return xav_st_dispatch_init(tail(pids), tail(jobs), al_wrap((pend + 1)), map_put(active, wpid, job))

# Mark remaining queued jobs with kind-matched crash failure vectors if all monitored workers die before draining the queue.
def xav_st_fail_queued(rem_jobs, reason, res_map):
    if (rem_jobs is None):
        return res_map
    else:
        job = head(rem_jobs)
        kind = al_at(job, 0)
        jkey = al_at(job, 1)
        return xav_st_fail_queued(tail(rem_jobs), reason, map_put(res_map, jkey, xav_st_crash_res(kind, ("verifier worker crashed: " + str(reason)))))

# Coordinator loop collecting worker completions and draining monitored `down` notices until all live workers exit.
# !caps: !actors
def xav_st_pool_loop(rem_jobs, pending: int, alive: int, res_map, active, live):
    if ((pending <= 0) and (alive <= 0)):
        return res_map
    else:
        msg = recv()
        if (pairp(msg) and al_eq(head(msg), sym("down")) and (nth(1, msg) in live)):
            wpid = nth(1, msg)
            reason = nth(2, msg)
            job = active.get(wpid)
            nlive = map_del(live, wpid)
            nalive = al_wrap((alive - 1))
            if (job is None):
                return xav_st_pool_loop(rem_jobs, pending, nalive, res_map, active, nlive)
            else:
                nactive = map_del(active, wpid)
                kind = al_at(job, 0)
                jkey = al_at(job, 1)
                nrmap = map_put(res_map, jkey, xav_st_crash_res(kind, ("verifier worker crashed: " + str(reason))))
                npend = al_wrap((pending - 1))
                if ((npend <= 0) and pairp(rem_jobs)):
                    return xav_st_pool_loop(None, 0, nalive, xav_st_fail_queued(rem_jobs, reason, nrmap), nactive, nlive)
                else:
                    return xav_st_pool_loop(rem_jobs, npend, nalive, nrmap, nactive, nlive)
        elif (vecp(msg) and
            al_num_eq(al_len(msg), 4) and
            al_eq(al_at(msg, 0), sym("xav-ok")) and
            (al_at(msg, 1) in live)):
            wpid = al_at(msg, 1)
            jkey = al_at(msg, 2)
            nrmap = map_put(res_map, jkey, al_at(msg, 3))
            nactive = (map_del(active, wpid) if (wpid in active) else active)
            if (rem_jobs is None):
                send(wpid, None)
                return xav_st_pool_loop(None, al_wrap((pending - 1)), alive, nrmap, nactive, live)
            else:
                njob = head(rem_jobs)
                send(wpid, njob)
                return xav_st_pool_loop(tail(rem_jobs), pending, alive, nrmap, map_put(nactive, wpid, njob), live)
        else:
            return xav_st_pool_loop(rem_jobs, pending, alive, res_map, active, live)

# Execute a list of self-test jobs sequentially into a key-indexed result map (used when `--jobs 1`).
# !caps: (!fs !exec !try)
def xav_st_run_serial(job_list, comp: str, td: str, rt_tbls: list[Any], verbose, res_map):
    if (job_list is None):
        return res_map
    else:
        job = head(job_list)
        res = xav_st_run_one(job, comp, td, rt_tbls, verbose)
        return xav_st_run_serial(tail(job_list), comp, td, rt_tbls, verbose, map_put(res_map, al_at(job, 1), res))

# Run a list of self-test jobs serially (when `jobs <= 1`) or across up to `jobs` monitored worker actors.
# !caps: (!fs !exec !actors !try)
def xav_st_run_pool(job_list, comp: str, td: str, rt_tbls: list[Any], verbose, jobs: int):
    nj = xav_list_len(job_list)
    if al_num_eq(nj, 0):
        return {}
    elif (jobs <= 1):
        return xav_st_run_serial(job_list, comp, td, rt_tbls, verbose, {})
    else:
        nw = (jobs if (jobs < nj) else nj)
        pids = xav_st_spawn_workers(self(), comp, td, rt_tbls, verbose, nw, None)
        live0 = xav_st_init_live(pids, {})
        rem, pend, active = xav_st_dispatch_init(pids, job_list, 0, {})
        return xav_st_pool_loop(rem, pend, nw, {}, active, live0)

# Aggregate AIR positive target results (AIR and AIR m4b) from the parallel result map in canonical order.
# !caps: !io
def xav_collect_air_pos(targets: XaiStrPairList, rmap, tot_af: int, tot_mf: int, tot_mi: int, verbose):
    if (targets is None):
        return (True, tot_af, tot_mf, tot_mi, None)
    else:
        ent = head(targets)
        tag = head(ent)
        path = tail(ent)
        r1 = rmap.get(("air:" + tag + ":air"))
        r2 = rmap.get(("air:" + tag + ":m4b"))
        if ((r1 is None) or (al_at(r1, 0) is None)):
            return (None, tot_af, tot_mf, tot_mi, (path + " (AIR): " + ("missing worker result" if (r1 is None) else al_at(r1, 1))))
        else:
            if al_truthy(verbose):
                print(("  [OK] " + path + " AIR: air_fns=" + str(al_at(r1, 2)) + " mir_fns=" + str(al_at(r1, 3)) + " mir_insts=" + str(al_at(r1, 4))))
            if ((r2 is None) or (al_at(r2, 0) is None)):
                return (None, tot_af, tot_mf, tot_mi, (path + " (AIR m4b): " + ("missing worker result" if (r2 is None) else al_at(r2, 1))))
            else:
                if al_truthy(verbose):
                    print(("  [OK] " + path + " AIR m4b: air_fns=" + str(al_at(r2, 2)) + " mir_fns=" + str(al_at(r2, 3)) + " mir_insts=" + str(al_at(r2, 4))))
                return xav_collect_air_pos(tail(targets), rmap, al_wrap((tot_af + al_wrap((al_at(r1, 2) + al_at(r2, 2))))), al_wrap((tot_mf + al_wrap((al_at(r1, 3) + al_at(r2, 3))))), al_wrap((tot_mi + al_wrap((al_at(r1, 4) + al_at(r2, 4))))), verbose)

# The positive AIR targets whose `-O2` MIR (running GC slot counts) is verified in `--self-test`.
def xav_air_o2_self_test_targets() -> XaiStrPairList:
    return [
        cons("hello_pure", "examples/hello_pure.aln"),
        cons("multicore_actors", "examples/multicore_actors.aln"),
        cons("verif_targets", "bench/verify/verif_targets.aln"),
        cons("mini_alien", "bench/mini_alien.aln"),
        cons("funcall_mv", xav_air_funcall_mv_path()),
        cons("vecn_bce", "tests/regress/t14_vecn_bce_dot_ok.aln")
    ]

# Collect the positive AIR, M4b and -O2 target results, totaling the verified AIR and MIR counts.
# !caps: !io
def xav_collect_air_o2(targets: XaiStrPairList, rmap, tot_af: int, tot_mf: int, tot_mi: int, verbose):
    ok_p, af, mf, mi, err_p = xav_collect_air_pos(xav_air_self_test_targets(), rmap, tot_af, tot_mf, tot_mi, verbose)
    if (ok_p is None):
        return (None, af, mf, mi, err_p)
    else:
        return xav_collect_air_o2_loop(targets, rmap, af, mf, mi, verbose)

# Fold the `-O2` AIR target results into the running totals, failing on the first missing or failed result.
# !caps: !io
def xav_collect_air_o2_loop(targets: XaiStrPairList, rmap, tot_af: int, tot_mf: int, tot_mi: int, verbose):
    if (targets is None):
        return (True, tot_af, tot_mf, tot_mi, None)
    else:
        ent = head(targets)
        r = rmap.get(("air:" + head(ent) + ":o2"))
        if ((r is None) or (al_at(r, 0) is None)):
            return (None, tot_af, tot_mf, tot_mi, (tail(ent) + " (AIR -O2): " + ("missing worker result" if (r is None) else al_at(r, 1))))
        else:
            if al_truthy(verbose):
                print(("  [OK] " + tail(ent) + " AIR -O2: air_fns=" + str(al_at(r, 2)) + " mir_fns=" + str(al_at(r, 3)) + " mir_insts=" + str(al_at(r, 4))))
            return xav_collect_air_o2_loop(tail(targets), rmap, al_wrap((tot_af + al_at(r, 2))), al_wrap((tot_mf + al_at(r, 3))), al_wrap((tot_mi + al_at(r, 4))), verbose)

# Final self-test summary: fail when the xa-gcd-run unit job `rg` or the stub-hoist pass unit job `rs` failed
# (printing their logs), else join the AIR part HEAD, both unit counts and the encoder part REST.
# !caps: !io
def xav_st_gcd_summary(rg, rs, head_2: str, rest: str):
    if (rg is None):
        return (None, "xa-gcd-run unit checks: missing worker result")
    elif (rs is None):
        return (None, "stub-hoist unit checks: missing worker result")
    else:
        if pairp(al_at(rg, 3)):
            xav_print_lines(al_at(rg, 3))
        if pairp(al_at(rs, 3)):
            xav_print_lines(al_at(rs, 3))
        if (al_at(rg, 0) is None):
            return (None, str(al_at(rg, 4)))
        elif (al_at(rs, 0) is None):
            return (None, str(al_at(rs, 4)))
        else:
            return (True, (head_2 + " gcd_units=" + str(al_at(rg, 1)) + "/" + str(al_at(rg, 2)) + " sh_units=" + str(al_at(rs, 1)) + "/" + str(al_at(rs, 2)) + " " + rest))

# Collect one positive AIR regression source's (`tag`: reg_n22, reg_r3) AIR/M4b/AIR-O2 results from `rmap` and add
# them to the running totals.
# !caps: !io
def xav_collect_air_reg(rmap, tag: str, af: int, mf: int, mi: int, verbose):
    r1 = rmap.get(("air:" + tag + ":air"))
    r2 = rmap.get(("air:" + tag + ":m4b"))
    r3 = rmap.get(("air:" + tag + ":o2"))
    if ((r1 is None) or (al_at(r1, 0) is None)):
        return (None, af, mf, mi, (tag + " (AIR): " + ("missing worker result" if (r1 is None) else al_at(r1, 1))))
    elif ((r2 is None) or (al_at(r2, 0) is None)):
        return (None, af, mf, mi, (tag + " (AIR m4b): " + ("missing worker result" if (r2 is None) else al_at(r2, 1))))
    elif ((r3 is None) or (al_at(r3, 0) is None)):
        return (None, af, mf, mi, (tag + " (AIR -O2): " + ("missing worker result" if (r3 is None) else al_at(r3, 1))))
    else:
        if al_truthy(verbose):
            print(("  [OK] " + tag + " AIR: air_fns=" + str(al_at(r1, 2)) + " mir_fns=" + str(al_at(r1, 3)) + " mir_insts=" + str(al_at(r1, 4))))
            print(("  [OK] " + tag + " AIR m4b: air_fns=" + str(al_at(r2, 2)) + " mir_fns=" + str(al_at(r2, 3)) + " mir_insts=" + str(al_at(r2, 4))))
            print(("  [OK] " + tag + " AIR -O2: air_fns=" + str(al_at(r3, 2)) + " mir_fns=" + str(al_at(r3, 3)) + " mir_insts=" + str(al_at(r3, 4))))
        return (True, al_wrap((af + al_wrap((al_at(r1, 2) + al_wrap((al_at(r2, 2) + al_at(r3, 2))))))), al_wrap((mf + al_wrap((al_at(r1, 3) + al_wrap((al_at(r2, 3) + al_at(r3, 3))))))), al_wrap((mi + al_wrap((al_at(r1, 4) + al_wrap((al_at(r2, 4) + al_at(r3, 4))))))), None)

# Collect a two-mode positive AIR regression source's (`tag`: reg_gql, reg_tailfall) AIR / AIR-M4b results into the
# running totals.
# !caps: !io
def xav_collect_air_reg_2mode(rmap, tag: str, af: int, mf: int, mi: int, verbose):
    r1 = rmap.get(("air:" + tag + ":air"))
    r2 = rmap.get(("air:" + tag + ":m4b"))
    if ((r1 is None) or (al_at(r1, 0) is None)):
        return (None, af, mf, mi, (tag + " (AIR): " + ("missing worker result" if (r1 is None) else al_at(r1, 1))))
    elif ((r2 is None) or (al_at(r2, 0) is None)):
        return (None, af, mf, mi, (tag + " (AIR m4b): " + ("missing worker result" if (r2 is None) else al_at(r2, 1))))
    else:
        if al_truthy(verbose):
            print(("  [OK] " + tag + " AIR: air_fns=" + str(al_at(r1, 2)) + " mir_fns=" + str(al_at(r1, 3)) + " mir_insts=" + str(al_at(r1, 4))))
            print(("  [OK] " + tag + " AIR m4b: air_fns=" + str(al_at(r2, 2)) + " mir_fns=" + str(al_at(r2, 3)) + " mir_insts=" + str(al_at(r2, 4))))
        return (True, al_wrap((af + al_wrap((al_at(r1, 2) + al_at(r2, 2))))), al_wrap((mf + al_wrap((al_at(r1, 3) + al_at(r2, 3))))), al_wrap((mi + al_wrap((al_at(r1, 4) + al_at(r2, 4))))), None)

# Resolve the `alien` CLI binary next to `comp` (preferred), next to this verifier, or at `build/alien`.
# local
# !caps: (!fs-ro !exec !try)
def xav_find_alien_cli(comp: str) -> str:
    i = xav_last_slash(comp, al_wrap((al_len(comp) - 1)))
    cdir = (al_sub(comp, 0, i) if (i > 0) else ("/" if al_num_eq(i, 0) else None))
    p1 = ("" if (cdir is None) else xav_default_path(cdir, "alien"))
    p2 = xav_default_path(xav_self_dir(), "alien")
    if ((al_len(p1) > 0) and al_truthy(xav_file_exists_p(p1))):
        return p1
    elif ((al_len(p2) > 0) and al_truthy(xav_file_exists_p(p2))):
        return p2
    else:
        return "build/alien"

# Flatten `tests/graphql_test.aln` with `--expand-macros` into `td/reg_gql.aln` for the MED-1 regress job.
# local
# !caps: (!fs-ro !exec !try)
def xav_write_gql_reg(comp: str, td: str) -> str:
    out_p = (td + "/reg_gql.aln")
    cli = xav_find_alien_cli(comp)
    _ok, _out = xav_run_cmd(
    [
        cli,
        "--compiler",
        comp,
        "--lib-dir",
        "lib",
        "--file",
        "tests/graphql_test.aln",
        "--expand-macros",
        "--out",
        out_p
    ],
    "reg_gql"
)
    return out_p

# Tags of the positive AIR regression sources verified as AIR, M4b and AIR -O2 (reg_gql and reg_tailfall, AIR and M4b
# only, are collected afterwards).
def xav_air_reg3_tags() -> XaiStrList:
    return [
        "reg_n22",
        "reg_r3",
        "reg_mulfx",
        "reg_wordfx",
        "reg_tri",
        "reg_bits",
        "reg_cr_loop",
        "reg_arena_hnd",
        "reg_tcclo",
        "reg_slowfx",
        "reg_c64",
        "reg_hof",
        "reg_jtcopy"
    ]

# Collect all positive AIR regression sources (xav-air-reg3-tags, then reg_gql and reg_tailfall) into the totals.
# !caps: !io
def xav_collect_air_regs(rmap, af: int, mf: int, mi: int, verbose):
    return xav_collect_air_regs_loop(xav_air_reg3_tags(), rmap, af, mf, mi, verbose)

# xav-collect-air-reg over the tags `tags`, stopping at the first failure, then reg_gql and reg_tailfall.
# !caps: !io
def xav_collect_air_regs_loop(tags: XaiStrList, rmap, af: int, mf: int, mi: int, verbose):
    if (tags is None):
        ok1, af1, mf1, mi1, err1 = xav_collect_air_reg_2mode(rmap, "reg_gql", af, mf, mi, verbose)
        if (ok1 is None):
            return (None, af1, mf1, mi1, err1)
        else:
            return xav_collect_air_reg_2mode(rmap, "reg_tailfall", af1, mf1, mi1, verbose)
    else:
        ok, af1, mf1, mi1, err = xav_collect_air_reg(rmap, head(tags), af, mf, mi, verbose)
        if (ok is None):
            return (None, af1, mf1, mi1, err)
        else:
            return xav_collect_air_regs_loop(tail(tags), rmap, af1, mf1, mi1, verbose)

# Direct unit checks of the compiler's running GC slot count pass (xa-gcd-run): (name args expected), ARGS the
# --args list (chunks ns base dnew dold nogc cold) and EXPECTED its printed (initmask plan count) result.
def xav_gcd_unit_cases():
    return [
        [
            "gcd-jt-unrelated-jmpr",
            "((((3 5 -40 0) (9 \"rt_b_cons\") (15 10 \"jtbl\") (0 \"L_ind\") (60 11) (0 \"L_a\") (4 0 8) (7 \"L_end\") (0 \"L_b\") (2 0 5 -40) (0 \"L_end\") (2 15 5 -32) (1 4 5) (19 5) (21))) 5 3 ((0 \"jtbl\") (47 \"L_a\")) nil nil 1000)",
            "(0 ((1 0 4)) 3)"
        ],
        [
            "gcd-jt-exact",
            "((((4 0 8) (9 \"rt_b_cons\") (15 1 \"jtbl\") (44 2 1 0) (60 2) (0 \"L_a\") (2 0 5 -40) (1 4 5) (19 5) (21) (0 \"L_b\") (3 5 -40 0) (9 \"rt_b_cons\") (2 0 5 -40) (1 4 5) (19 5) (21))) 5 3 ((0 \"jtbl\") (47 \"L_a\") (47 \"L_b\")) nil nil 1000)",
            "(8 ((1 0 4) (12 0 4)) 3)"
        ],
        [
            "gcd-simd-store-width",
            "((((98 5 -48 0) (9 \"rt_b_cons\") (1 4 5) (19 5) (21))) 4 3 nil nil nil 1000)",
            "nil"
        ],
        [
            "gcd-raw-immediate-store",
            "((((142 5 -40 1) (9 \"rt_b_cons\") (2 0 5 -40) (1 4 5) (19 5) (21))) 5 3 nil nil nil 1000)",
            "nil"
        ],
        [
            "gcd-staged-window",
            "((((3 5 -48 0) (3 5 -40 0) (4 7 2) (14 6 5 -48) (9 \"rt_b_list\") (1 4 5) (19 5) (21))) 5 3 nil nil nil 1000)",
            "(0 ((3 0 5)) 3)"
        ],
        [
            "gcd-loop-floor",
            "((((0 \"L\") (3 5 -40 0) (9 \"rt_b_cons\") (2 0 5 -40) (5 \"ne\" \"L\") (1 4 5) (19 5) (21))) 5 3 nil nil nil 1000)",
            "(8 nil 4)"
        ],
        [
            "gcd-cold-path-store",
            "((((0 \"L\") (3 5 -40 0) (5 \"ne\" \"C\") (0 \"K\") (2 0 5 -40) (5 \"ne\" \"L\") (1 4 5) (19 5) (21) (0 \"C\") (9 \"rt_b_cons\") (7 \"K\"))) 5 3 nil nil nil 9)",
            "(0 ((10 0 4)) 3)"
        ],
        [
            "gcd-staged-window-gc-rw",
            "((((3 5 -56 10) (14 7 5 -40) (2 9 5 -56) (3 5 -64 9) (9 \"rt_b_list\") (2 0 5 -64) (1 4 5) (19 5) (21))) 7 3 nil nil nil 1000)",
            "nil"
        ],
        [
            "gcd-active-lea-rsp",
            "((((3 5 -40 0) (14 6 4 8) (9 \"rt_b_cons\") (2 0 5 -40) (1 4 5) (19 5) (21))) 5 3 nil nil nil 1000)",
            "nil"
        ]
    ]

# Run every xa-gcd-run unit check against the compiler, collecting log lines instead of printing (worker-safe):
# (values ok-p passed logs err), failing on the first mismatch.
# !caps: !exec
def xav_run_gcd_units_rt_loop(cases, comp: str, cnt: int, verbose, logs_rev):
    if (cases is None):
        return (True, cnt, reverse(logs_rev), None)
    else:
        c = head(cases)
        name = nth(0, c)
        ok, out = xav_run_cmd([comp, "--call", "xa-gcd-run", "--args", nth(1, c)], name)
        if (ok is None):
            return (None, cnt, reverse(logs_rev), ("gcd unit check " + name + ": " + out))
        elif (not al_equal(xav_trim(out), nth(2, c))):
            return (None, cnt, reverse(logs_rev), ("gcd unit check " + name + ": expected " + nth(2, c) + " got " + xav_trim(out)))
        else:
            return xav_run_gcd_units_rt_loop(tail(cases), comp, al_wrap((cnt + 1)), verbose, (
                cons(("  [OK] " + name + " -> " + xav_trim(out)), logs_rev)
                if al_truthy(verbose)
                else logs_rev
            ))

# Counted two-slot frame prologue shared by the stub-hoist pass units: `push-i 2` and two nil-initialized GC slots.
def xav_sh_pro2() -> list[Any]:
    return [[0, "xfn_p"], [18, 5], [1, 5, 4], [20, 2], [20, 7], [20, 7], [12, 4, 16]]

# Stub-hoist pass units `(name gc-count mir hoisted-p)` over verifier-clean functions. The six fixnum-guard hazards
# (a GC-root or raw-area store above `test r, 7`, an `or`/`and`/reload guard split, a copy across an implied
# `test f, f` guard) must stay unrewritten, and two `sete`-function copies whose implied proof an in-block write
# kills (a `cmov` of the flag, a reload of the copied register) must still hoist.
def xav_sh_unit_cases() -> list[Any]:
    return [
        [
            "sh-fx-groot",
            2,
            xav_append_fast(
                xav_sh_pro2(),
                [
                    [0, ".L1"],
                    [1, 0, 7],
                    [4, 11, 3],
                    [37, 0, 11],
                    [13, 0, 7],
                    [5, "e", ".Ls"],
                    [142, 5, -24, 7],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [7, ".Lt"],
                    [0, ".Ls"],
                    [3, 5, -24, 0],
                    [7, ".Lt"],
                    [0, ".Lt"],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            None
        ],
        [
            "sh-fx-or",
            2,
            xav_append_fast(
                xav_sh_pro2(),
                [
                    [0, ".L1"],
                    [1, 6, 7],
                    [4, 11, 3],
                    [37, 6, 11],
                    [1, 0, 7],
                    [25, 0, 6],
                    [13, 0, 7],
                    [5, "e", ".Ls"],
                    [4, 8, 7],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [7, ".Lend"],
                    [0, ".Ls"],
                    [4, 8, 16],
                    [7, ".Lt"],
                    [0, ".Lt"],
                    [3, 5, -24, 6],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [0, ".Lend"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            None
        ],
        [
            "sh-fx-and",
            2,
            xav_append_fast(
                xav_sh_pro2(),
                [
                    [0, ".L1"],
                    [1, 6, 7],
                    [4, 11, 3],
                    [37, 6, 11],
                    [1, 0, 6],
                    [31, 0, 7],
                    [28, 0, 0],
                    [5, "ne", ".Ls"],
                    [3, 5, -24, 6],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [7, ".Lend"],
                    [0, ".Ls"],
                    [4, 8, 16],
                    [7, ".Lt"],
                    [0, ".Lt"],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [7, ".Lend"],
                    [0, ".Lend"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            None
        ],
        [
            "sh-fx-rld",
            2,
            xav_append_fast(
                xav_sh_pro2(),
                [
                    [0, ".L1"],
                    [3, 5, -24, 7],
                    [2, 1, 5, -24],
                    [13, 1, 7],
                    [5, "e", ".Ls"],
                    [4, 8, 7],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [7, ".Lend"],
                    [0, ".Ls"],
                    [4, 8, 16],
                    [7, ".Lt"],
                    [0, ".Lt"],
                    [2, 0, 5, -24],
                    [4, 11, 3],
                    [37, 0, 11],
                    [3, 5, -16, 0],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [0, ".Lend"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            None
        ],
        [
            "sh-fx-impl2",
            2,
            xav_append_fast(
                xav_sh_pro2(),
                [
                    [0, ".L1"],
                    [1, 6, 7],
                    [4, 11, 3],
                    [37, 6, 11],
                    [1, 1, 6],
                    [31, 1, 7],
                    [140, "e", 2],
                    [141, 2],
                    [7, ".L2"],
                    [0, ".L2"],
                    [28, 2, 2],
                    [5, "ne", ".Ls"],
                    [4, 8, 7],
                    [7, ".Lend"],
                    [0, ".Ls"],
                    [1, 8, 6],
                    [7, ".Lt"],
                    [0, ".Lt"],
                    [3, 5, -24, 8],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [0, ".Lend"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            None
        ],
        [
            "sh-fx-rawslot",
            4,
            [
                [0, "xfn_p"],
                [18, 5],
                [1, 5, 4],
                [20, 4],
                [20, 7],
                [20, 7],
                [20, 7],
                [20, 7],
                [12, 4, 16],
                [0, ".L1"],
                [1, 0, 7],
                [4, 11, 3],
                [37, 0, 11],
                [13, 0, 7],
                [5, "e", ".Ls"],
                [3, 5, -56, 6],
                [4, 7, 7],
                [4, 6, 7],
                [9, "rt_b_cons"],
                [7, ".Lend"],
                [0, ".Ls"],
                [3, 5, -56, 0],
                [7, ".Lt"],
                [0, ".Lt"],
                [4, 2, 8],
                [2, 1, 5, -56],
                [3, 5, -40, 1],
                [4, 7, 7],
                [4, 6, 7],
                [9, "rt_b_cons"],
                [0, ".Lend"],
                [1, 4, 5],
                [19, 5],
                [21]
            ],
            None
        ],
        [
            "sh-sete-cmov",
            2,
            xav_append_fast(
                xav_sh_pro2(),
                [
                    [0, ".L1"],
                    [1, 6, 7],
                    [4, 11, 3],
                    [37, 6, 11],
                    [1, 1, 6],
                    [31, 1, 7],
                    [140, "e", 2],
                    [141, 2],
                    [7, ".L2"],
                    [0, ".L2"],
                    [76, "ne", 2, 7],
                    [28, 2, 2],
                    [5, "ne", ".Ls"],
                    [4, 8, 7],
                    [7, ".Lend"],
                    [0, ".Ls"],
                    [1, 8, 7],
                    [7, ".Lt"],
                    [0, ".Lt"],
                    [3, 5, -24, 8],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [0, ".Lend"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            True
        ],
        [
            "sh-sete-reload",
            2,
            xav_append_fast(
                xav_sh_pro2(),
                [
                    [0, ".L1"],
                    [1, 6, 7],
                    [4, 11, 3],
                    [37, 6, 11],
                    [1, 1, 6],
                    [31, 1, 7],
                    [140, "e", 2],
                    [141, 2],
                    [7, ".L2"],
                    [0, ".L2"],
                    [2, 6, 5, -16],
                    [28, 2, 2],
                    [5, "ne", ".Ls"],
                    [4, 8, 7],
                    [7, ".Lend"],
                    [0, ".Ls"],
                    [1, 8, 6],
                    [7, ".Lt"],
                    [0, ".Lt"],
                    [3, 5, -24, 8],
                    [4, 7, 7],
                    [4, 6, 7],
                    [9, "rt_b_cons"],
                    [0, ".Lend"],
                    [1, 4, 5],
                    [19, 5],
                    [21]
                ]
            ),
            True
        ]
    ]

# One MIR function wrapped as the xa-air-mir-dump form the verifier checks (frame metadata `gc-count`, 80, guarded).
def xav_sh_dump(mir: list[Any], ngc: int) -> list[Any]:
    return [sym("xa-air-mir-dump"), "sh", None, None, [["xfn_p", ngc, 80, True, mir, None]]]

# Check one stub-hoist pass unit end to end: the fixture verifies, the live compiler's `xa-be-x64-stub-hoist` output
# still verifies, and the pass rewrote the fixture exactly when expected. Returns nil or an error message.
# !caps: (!exec !try)
def xav_sh_unit_err(c, comp: str, rt_tbls: list[Any]) -> str | None:
    name = nth(0, c)
    ngc = nth(1, c)
    mir = nth(2, c)
    ok0, msg0, _a0, _f0, _i0 = xav_verify_air_form_rt(xav_sh_dump(mir, ngc), rt_tbls)
    if (ok0 is None):
        return (name + ": fixture is not verifier-clean (" + msg0 + ")")
    else:
        okc, out = xav_run_cmd(
    [comp, "--call", "xa-be-x64-stub-hoist", "--args", ("(" + str(mir) + " nil nil -1000000000)")],
    name
)
        if (okc is None):
            return (name + ": " + out)
        else:
            pr = xa_try((lambda : parse_lisp(out)))
            if (not (vecp(pr) and
                al_eq(al_at(pr, 0), sym("ok")) and
                pairp(al_at(pr, 1)) and
                pairp(head(al_at(pr, 1))))):
                return (name + ": unreadable stub-hoist output " + xav_trunc(out, 120))
            else:
                res = head(al_at(pr, 1))
                hoisted = al_bool((not al_equal(res, mir)))
                ok1, msg1, _a1, _f1, _i1 = xav_verify_air_form_rt(xav_sh_dump(res, ngc), rt_tbls)
                if (ok1 is None):
                    return (name + ": stub-hoist output fails verification: " + msg1)
                elif (not al_eq(hoisted, nth(3, c))):
                    return (name + ": stub-hoist " + ("rewrote" if al_truthy(hoisted) else "refused") + " the fixture (expected " + ("a hoist" if al_truthy(nth(3, c)) else "no rewrite") + ")")
                else:
                    return None

# Run every stub-hoist pass unit against the compiler, collecting log lines instead of printing (worker-safe):
# (values ok-p passed logs err), failing on the first mismatch.
# !caps: (!exec !try)
def xav_run_sh_units_rt_loop(cases, comp: str, rt_tbls: list[Any], cnt: int, verbose, logs_rev):
    if (cases is None):
        return (True, cnt, reverse(logs_rev), None)
    else:
        e = xav_sh_unit_err(head(cases), comp, rt_tbls)
        if (not (e is None)):
            return (None, cnt, reverse(logs_rev), ("stub-hoist unit " + e))
        else:
            return xav_run_sh_units_rt_loop(tail(cases), comp, rt_tbls, al_wrap((cnt + 1)), verbose, (
                cons(("  [OK] " + nth(0, head(cases)) + " -> output verifies"), logs_rev)
                if al_truthy(verbose)
                else logs_rev
            ))

# Run compiler fixtures, rejection tests, encoder and ELF-binding checks with the heaviest jobs first.
# !caps: (!io !fs !exec !actors !try)
def xav_run_self_test(comp: str, td: str, verbose, jobs: int):
    rt_tbls = xav_make_rt_tables()
    n22_lp = xav_write_n22_reg(td)
    r3_lp = xav_write_r3_reg(td)
    tf_lp = xav_write_tailfall_reg(td)
    gql_lp = xav_write_gql_reg(comp, td)
    all_jobs = [
        [sym("air-o2"), "air:mini_alien:o2", "bench/mini_alien.aln", "mini_alien_air_o2"],
        [sym("neg-air"), "neg:air"],
        [sym("a64"), "a64"],
        [sym("sip"), "sip"],
        [sym("air"), "air:mini_alien:air", "bench/mini_alien.aln", "mini_alien_air", None],
        [sym("air"), "air:mini_alien:m4b", "bench/mini_alien.aln", "mini_alien_m4b", True],
        [sym("m4b-o2"), "m4b-o2", "bench/verify/verif_targets.aln", "verif_targets_m4b_o2"],
        [sym("native-typing"), "native-typing"],
        [sym("ct-leaf"), "ct-leaf"],
        [sym("fpre-dec"), "fpre-dec"],
        [sym("air"), "air:reg_gql:air", gql_lp, "reg_gql_air", None],
        [sym("air"), "air:reg_gql:m4b", gql_lp, "reg_gql_m4b", True],
        [sym("enc"), "enc"],
        [sym("air"), "air:hello_pure:air", "examples/hello_pure.aln", "hello_pure_air", None],
        [
            sym("air"),
            "air:multicore_actors:air",
            "examples/multicore_actors.aln",
            "multicore_actors_air",
            None
        ],
        [sym("air"), "air:verif_targets:air", "bench/verify/verif_targets.aln", "verif_targets_air", None],
        [sym("air"), "air:hello_pure:m4b", "examples/hello_pure.aln", "hello_pure_m4b", True],
        [
            sym("air"),
            "air:multicore_actors:m4b",
            "examples/multicore_actors.aln",
            "multicore_actors_m4b",
            True
        ],
        [sym("air"), "air:verif_targets:m4b", "bench/verify/verif_targets.aln", "verif_targets_m4b", True],
        [sym("air-o2"), "air:hello_pure:o2", "examples/hello_pure.aln", "hello_pure_air_o2"],
        [
            sym("air-o2"),
            "air:multicore_actors:o2",
            "examples/multicore_actors.aln",
            "multicore_actors_air_o2"
        ],
        [sym("air-o2"), "air:verif_targets:o2", "bench/verify/verif_targets.aln", "verif_targets_air_o2"],
        [sym("air"), "air:reg_n22:air", n22_lp, "reg_n22_air", None],
        [sym("air"), "air:reg_n22:m4b", n22_lp, "reg_n22_m4b", True],
        [sym("air-o2"), "air:reg_n22:o2", n22_lp, "reg_n22_air_o2"],
        [sym("air"), "air:reg_r3:air", r3_lp, "reg_r3_air", None],
        [sym("air"), "air:reg_r3:m4b", r3_lp, "reg_r3_m4b", True],
        [sym("air-o2"), "air:reg_r3:o2", r3_lp, "reg_r3_air_o2"],
        [sym("air"), "air:reg_tailfall:air", tf_lp, "reg_tailfall_air", None],
        [sym("air"), "air:reg_tailfall:m4b", tf_lp, "reg_tailfall_m4b", True],
        [sym("air"), "air:reg_mulfx:air", xav_air_mulfx_path(), "reg_mulfx_air", None],
        [sym("air"), "air:reg_mulfx:m4b", xav_air_mulfx_path(), "reg_mulfx_m4b", True],
        [sym("air-o2"), "air:reg_mulfx:o2", xav_air_mulfx_path(), "reg_mulfx_air_o2"],
        [sym("air"), "air:reg_wordfx:air", xav_air_wordfx_path(), "reg_wordfx_air", None],
        [sym("air"), "air:reg_wordfx:m4b", xav_air_wordfx_path(), "reg_wordfx_m4b", True],
        [sym("air-o2"), "air:reg_wordfx:o2", xav_air_wordfx_path(), "reg_wordfx_air_o2"],
        [sym("air"), "air:reg_tri:air", xav_air_tri_path(), "reg_tri_air", None],
        [sym("air"), "air:reg_tri:m4b", xav_air_tri_path(), "reg_tri_m4b", True],
        [sym("air-o2"), "air:reg_tri:o2", xav_air_tri_path(), "reg_tri_air_o2"],
        [sym("air"), "air:reg_bits:air", xav_air_bits_path(), "reg_bits_air", None],
        [sym("air"), "air:reg_bits:m4b", xav_air_bits_path(), "reg_bits_m4b", True],
        [sym("air-o2"), "air:reg_bits:o2", xav_air_bits_path(), "reg_bits_air_o2"],
        [sym("air"), "air:reg_cr_loop:air", xav_air_cr_loop_path(), "reg_cr_loop_air", None],
        [sym("air"), "air:reg_cr_loop:m4b", xav_air_cr_loop_path(), "reg_cr_loop_m4b", True],
        [sym("air-o2"), "air:reg_cr_loop:o2", xav_air_cr_loop_path(), "reg_cr_loop_air_o2"],
        [sym("air"), "air:reg_arena_hnd:air", xav_air_arena_hnd_path(), "reg_arena_hnd_air", None],
        [sym("air"), "air:reg_arena_hnd:m4b", xav_air_arena_hnd_path(), "reg_arena_hnd_m4b", True],
        [sym("air-o2"), "air:reg_arena_hnd:o2", xav_air_arena_hnd_path(), "reg_arena_hnd_air_o2"],
        [sym("air"), "air:reg_tcclo:air", xav_air_tcclo_path(), "reg_tcclo_air", None],
        [sym("air"), "air:reg_tcclo:m4b", xav_air_tcclo_path(), "reg_tcclo_m4b", True],
        [sym("air-o2"), "air:reg_tcclo:o2", xav_air_tcclo_path(), "reg_tcclo_air_o2"],
        [sym("air"), "air:reg_slowfx:air", xav_air_slowfx_path(), "reg_slowfx_air", None],
        [sym("air"), "air:reg_slowfx:m4b", xav_air_slowfx_path(), "reg_slowfx_m4b", True],
        [sym("air-o2"), "air:reg_slowfx:o2", xav_air_slowfx_path(), "reg_slowfx_air_o2"],
        [sym("air"), "air:reg_c64:air", xav_air_c64_path(), "reg_c64_air", None],
        [sym("air"), "air:reg_c64:m4b", xav_air_c64_path(), "reg_c64_m4b", True],
        [sym("air-o2"), "air:reg_c64:o2", xav_air_c64_path(), "reg_c64_air_o2"],
        [sym("air"), "air:reg_hof:air", xav_air_hof_path(), "reg_hof_air", None],
        [sym("air"), "air:reg_hof:m4b", xav_air_hof_path(), "reg_hof_m4b", True],
        [sym("air-o2"), "air:reg_hof:o2", xav_air_hof_path(), "reg_hof_air_o2"],
        [sym("air"), "air:reg_jtcopy:air", xav_air_jtcopy_path(), "reg_jtcopy_air", None],
        [sym("air"), "air:reg_jtcopy:m4b", xav_air_jtcopy_path(), "reg_jtcopy_m4b", True],
        [sym("air-o2"), "air:reg_jtcopy:o2", xav_air_jtcopy_path(), "reg_jtcopy_air_o2"],
        [sym("air"), "air:funcall_mv:air", xav_air_funcall_mv_path(), "funcall_mv_air", None],
        [sym("air"), "air:funcall_mv:m4b", xav_air_funcall_mv_path(), "funcall_mv_m4b", True],
        [sym("air-o2"), "air:funcall_mv:o2", xav_air_funcall_mv_path(), "funcall_mv_air_o2"],
        [sym("air-o2"), "air:vecn_bce:o2", "tests/regress/t14_vecn_bce_dot_ok.aln", "vecn_bce_air_o2"],
        [sym("gcd"), "gcd"],
        [sym("sh"), "sh"]
    ]
    rmap = xav_st_run_pool(all_jobs, comp, td, rt_tbls, verbose, jobs)
    ok_ap0, af0, mf0, mi0, err_ap0 = xav_collect_air_o2(xav_air_o2_self_test_targets(), rmap, 0, 0, 0, verbose)
    if (ok_ap0 is None):
        return (None, ("AIR verification failed: " + err_ap0))
    else:
        ok_ap, af, mf, mi, err_ap = xav_collect_air_regs(rmap, af0, mf0, mi0, verbose)
        if (ok_ap is None):
            return (None, ("AIR verification failed: " + err_ap))
        else:
            rn_air = rmap.get("neg:air")
            if (rn_air is None):
                return (None, "AIR verification failed: missing negative test worker result")
            else:
                if pairp(al_at(rn_air, 3)):
                    xav_print_lines(al_at(rn_air, 3))
                if (al_at(rn_air, 0) is None):
                    return (None, ("AIR verification failed: " + str(al_at(rn_air, 4))))
                else:
                    renc = rmap.get("enc")
                    if (renc is None):
                        return (None, "encoder cross-check failed: missing worker result")
                    else:
                        if stringp(al_at(renc, 2)):
                            print(al_at(renc, 2))
                        if (al_at(renc, 0) is None):
                            return (None, ("encoder cross-check failed: " + al_at(renc, 1)))
                        else:
                            ra64 = rmap.get("a64")
                            if (ra64 is None):
                                return (None, "AArch64 MIR verifier: missing worker result")
                            else:
                                if pairp(al_at(ra64, 3)):
                                    xav_print_lines(al_at(ra64, 3))
                                cl = al_map_get_or(rmap, "ct-leaf", [None, "missing worker result"])
                                fp = al_map_get_or(rmap, "fpre-dec", [None, "missing worker result"])
                                if (al_at(ra64, 0) is None):
                                    return (None, ("AArch64 MIR verification failed: " + str(al_at(ra64, 4))))
                                elif (al_at(cl, 0) is None):
                                    return (None, ("CT leaf auditor unit failed: " + str(al_at(cl, 1))))
                                elif (not al_truthy(al_at(al_map_get_or(rmap, "m4b-o2", [None, "missing worker result"]), 0))):
                                    return (None, ("Shaken -O2 self-test: " + al_at(al_map_get_or(rmap, "m4b-o2", [None, "missing worker result"]), 1)))
                                elif (not al_truthy(al_at(al_map_get_or(rmap, "native-typing", [None, "missing worker result"]), 0))):
                                    return (None, ("Compiler AIR typing self-test: " + al_at(al_map_get_or(rmap, "native-typing", [None, "missing worker result"]), 1)))
                                elif (not al_truthy(rmap.get("sip"))):
                                    return (None, "ELF/MIR binding self-test: missing worker result")
                                elif (not al_truthy(al_at(rmap.get("sip"), 0))):
                                    return (None, ("ELF/MIR binding self-test: " + al_at(rmap.get("sip"), 1)))
                                elif (al_at(fp, 0) is None):
                                    return (None, ("fpre decoder hardening unit failed: " + str(al_at(fp, 1))))
                                else:
                                    return xav_st_gcd_summary(rmap.get("gcd"), rmap.get("sh"), ("targets=5x2+6xO2 air_fns=" + str(af) + " mir_fns=" + str(mf) + " mir_insts=" + str(mi) + " neg_rejected=" + str(al_at(rn_air, 1)) + "/" + str(al_at(rn_air, 2)) + " a64_neg=" + str(al_at(ra64, 1)) + " " + str(al_at(ra64, 4)) + " ct_leaf_units=" + al_at(cl, 1)), (al_at(renc, 1) + " elf_mir_binding=OK"))

