# [Alien pure view (python) | 70 fns, 0 structs | 3 effectful]
from __future__ import annotations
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Build a `-v2` AArch64 MIR dump of one entry `(fname ngc 80 t insts nil ev)` without AIR-L.
# local
def xav_a64_csp_v2(fname: str, ngc: int, insts: list[Any], ev: Any) -> list[Any]:
    return [sym("xa-air-a64-mir-dump-v2"), "a64-test", None, None, [[fname, ngc, 80, True, insts, None, ev]]]

# `(IDX ORIGIN SP)` records of every call of `v` from `i`, re-derived by xav-a64-csp-origin.
# local
def xav_a64_csp_t_calls(v: list[Any], i: int, acc: list[Any]) -> list[Any]:
    if (i >= al_len(v)):
        return reverse(acc)
    elif al_truthy(member(head(al_at(v, i)), [sym("bl"), sym("blr")])):
        o = xav_a64_csp_origin(v, i, al_len(v))
        return xav_a64_csp_t_calls(v, al_wrap((i + 1)), cons([i, head(parse_lisp(head(o))), tail(o)], acc))
    else:
        return xav_a64_csp_t_calls(v, al_wrap((i + 1)), acc)

# Evidence element of machine-only `insts` re-derived with the verifier's own rules (empty binding, no site).
def xav_a64_csp_t_ev(insts: list[Any]) -> list[Any]:
    v = vec(*insts)
    fr = xav_a64_csp_frame(v)
    return [
        sym("ev"),
        1,
        [
            sym("csp-v1"),
            head(fr),
            tail(fr),
            [sym("imap")],
            [sym("def")],
            [sym("use")],
            cons(sym("calls"), xav_a64_csp_t_calls(v, 0, None))
        ]
    ]

# `-v2` dump of `insts` with its derived evidence.
# local
def xav_a64_csp_t_dump(fname: str, ngc: int, insts: list[Any]) -> list[Any]:
    return xav_a64_csp_v2(fname, ngc, insts, xav_a64_csp_t_ev(insts))

# `xs` with the first element equal to `old` replaced by the elements of `new` (none: deleted).
# local
def xav_a64_csp_subst(xs: list[Any], old: Any, new: list[Any]) -> list[Any]:
    return xav_a64_csp_subst_acc(xs, old, new, None)

# Tail loop of xav-a64-csp-subst with the passed prefix reversed on `acc`.
# local
def xav_a64_csp_subst_acc(xs: list[Any], old: Any, new: list[Any], acc: list[Any]) -> list[Any]:
    if (xs is None):
        return reverse(acc)
    elif al_equal(head(xs), old):
        return append(reverse(acc), append(new, tail(xs)))
    else:
        return xav_a64_csp_subst_acc(tail(xs), old, new, cons(head(xs), acc))

# `ev` (an `(ev 1 (csp-v1 ...))` element) with its csp-v1 section transformed by `f`.
# local
def xav_a64_csp_map_sec(ev: list[Any], f: Callable[[list[Any]], list[Any]]) -> list[Any]:
    return [sym("ev"), 1, f(nth(2, ev))]

# `trap user` fixture: two staged arguments, `bl rt_b_error`, the stage scrub and the forwarding epilogue.
# local
def xav_a64_csp_f_trapu(fname: str) -> list[Any]:
    return append(
        [[sym("lbl"), fname]],
        [
            [sym("ldr-x"), 16, 28, 504],
            [sym("cmp-sp"), 31, 16],
            [sym("bcond"), "ls", "rt_sb_stack_err"],
            [sym("stp-pre"), 29, 30, 31, -2],
            [sym("mov-rr"), 29, 31],
            [sym("sub-i"), 31, 31, 48],
            [sym("movz"), 16, 5, 0],
            [sym("movz"), 17, 7, 0],
            [sym("stp-off"), 17, 16, 29, -2],
            [sym("stp-off"), 17, 17, 29, -4],
            [sym("stp-off"), 17, 17, 29, -6],
            [sym("cmp-i"), 0, 0],
            [sym("bcond"), "le", 7],
            [sym("str-x"), 31, 28, 224],
            [sym("mov-rr"), 31, 29],
            [sym("ldp-post"), 29, 30, 31, 2],
            [sym("ret")],
            [sym("lbl"), 7],
            [sym("adr-lbl-add"), 2, "xstr_9", 2],
            [sym("stp-off"), 2, 0, 29, -5],
            [sym("stur-x"), 1, 29, -24],
            [sym("movz"), 0, 3, 0],
            [sym("sub-i"), 1, 29, 40],
            [sym("bl"), "rt_b_error"],
            [sym("movz"), 16, 7, 0],
            [sym("stp-off"), 16, 16, 29, -4],
            [sym("stur-x"), 16, 29, -40],
            [sym("ldr-x"), 16, 28, 224],
            [sym("cmp-r"), 16, 29],
            [sym("bcond"), "ne", 10],
            [sym("ldr-x"), 16, 29, 0],
            [sym("str-x"), 16, 28, 224],
            [sym("lbl"), 10],
            [sym("mov-rr"), 31, 29],
            [sym("ldp-post"), 29, 30, 31, 2],
            [sym("ret")]
        ]
    )

# Divide fixture: the hot `sdiv` / `msub` remainder with frameless `rt_div_zero` noreturn trap pads.
# local
def xav_a64_csp_f_div(fname: str) -> list[Any]:
    return append(
        [[sym("lbl"), fname]],
        [
            [sym("ldr-x"), 16, 28, 504],
            [sym("cmp-sp"), 31, 16],
            [sym("bcond"), "ls", "rt_sb_stack_err"],
            [sym("cbz"), 1, 13],
            [sym("sbfm"), 0, 0, 3, 63],
            [sym("sbfm"), 2, 1, 3, 63],
            [sym("cbz"), 2, 16],
            [sym("sdiv"), 3, 0, 2],
            [sym("msub"), 0, 3, 2, 0],
            [sym("ubfm"), 0, 0, 61, 60],
            [sym("str-x"), 31, 28, 224],
            [sym("ret")],
            [sym("lbl"), 13],
            [sym("stp-pre"), 29, 30, 31, -2],
            [sym("mov-rr"), 29, 31],
            [sym("bl"), "rt_div_zero"],
            [sym("brk"), 0],
            [sym("lbl"), 16],
            [sym("stp-pre"), 29, 30, 31, -2],
            [sym("mov-rr"), 29, 31],
            [sym("bl"), "rt_div_zero"],
            [sym("brk"), 0]
        ]
    )

# The trap-user fixture with `ins` inserted after its counted prologue (before `(cmp-i 0 0)`).
# local
def xav_a64_csp_f_body(fname: str, ins: list[Any]) -> list[Any]:
    return xav_a64_csp_subst(xav_a64_csp_f_trapu(fname), [sym("cmp-i"), 0, 0], append(ins, [[sym("cmp-i"), 0, 0]]))

# The trap-user fixture with an explicit, continuing `rt_b_error` call followed by `ins`.
# local
def xav_a64_csp_f_call(fname: str, ins: list[Any]) -> list[Any]:
    return xav_a64_csp_subst(xav_a64_csp_f_trapu(fname), [sym("movz"), 16, 7, 0], append(ins, [[sym("movz"), 0, 7, 0], [sym("movz"), 16, 7, 0]]))

# Positive machine-only csp-v1 fixtures.
# local
def xav_a64_csp_pos_cases() -> list[Any]:
    return append(
        xav_a64_csp_pos_r1074_cases(),
        append(
            [
                ["a64-csp-pos-trap-user", None, xav_a64_csp_t_dump("xfn_csp3", 5, xav_a64_csp_f_trapu("xfn_csp3"))],
                [
                    "a64-csp-pos-trap-user-far-scrub",
                    None,
                    xav_a64_csp_t_dump("xfn_csp3f", 5, xav_a64_csp_subst(xav_a64_csp_f_trapu("xfn_csp3f"), [sym("stur-x"), 16, 29, -40], [[sym("sub-i"), 17, 29, 40], [sym("str-x"), 16, 17, 0]]))
                ],
                [
                    "a64-pos-x27-dyn-bounded-aligned",
                    None,
                    xav_a64_csp_t_dump("xfn_x27_dyn_ok", 0, [
                        [sym("lbl"), "xfn_x27_dyn_ok"],
                        [sym("movz"), 16, 8192, 1],
                        [sym("cmp-r"), 0, 16],
                        [sym("bcond"), "hi", ".Lslow"],
                        [sym("cmp-i"), 0, 0],
                        [sym("bcond"), "gt", ".Lnz"],
                        [sym("movz"), 0, 8, 0],
                        [sym("lbl"), ".Lnz"],
                        [sym("add-i"), 0, 0, 7],
                        [sym("and-bm"), 0, 0, 61, 60],
                        [sym("add-r"), 16, 27, 0],
                        [sym("cmp-r"), 16, 26],
                        [sym("bcond"), "hi", ".Lslow"],
                        [sym("mov-rr"), 27, 16],
                        [sym("movz"), 0, 0, 0],
                        [sym("ret")],
                        [sym("lbl"), ".Lslow"],
                        [sym("movz"), 0, 0, 0],
                        [sym("ret")]
                    ])
                ],
                ["a64-csp-pos-div-trap", None, xav_a64_csp_t_dump("xfn_csp4", 0, xav_a64_csp_f_div("xfn_csp4"))],
                [
                    "a64-csp-pos-x16-across-lbl",
                    None,
                    xav_a64_csp_t_dump("xfn_csp7", 5, xav_a64_csp_f_body("xfn_csp7", [[sym("movz"), 16, 9, 0], [sym("lbl"), 98], [sym("mov-rr"), 3, 16]]))
                ],
                [
                    "a64-csp-pos-frame-store",
                    None,
                    xav_a64_csp_t_dump("xfn_csp6", 5, xav_a64_csp_f_body("xfn_csp6", [[sym("sub-i"), 8, 29, 24], [sym("stur-x"), 0, 8, 0]]))
                ],
                [
                    "a64-csp-pos-air-rt-b-error",
                    None,
                    xav_a64_csp_t_dump("xfn_csp5", 5, xav_a64_csp_f_call("xfn_csp5", None))
                ],
                [
                    "a64-r14-pos-counted-nil-root",
                    None,
                    xav_a64_csp_t_dump("xfn_r14p1", 3, [
                        [sym("lbl"), "xfn_r14p1"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("sub-i"), 31, 31, 48],
                        [sym("movz"), 16, 3, 0],
                        [sym("stp-off"), 19, 16, 29, -2],
                        [sym("movz"), 16, 7, 0],
                        [sym("stp-off"), 16, 16, 29, -4],
                        [sym("tst-bm"), 0, 0, 2],
                        [sym("bcond"), "ne", ".Lskip"],
                        [sym("add-i"), 19, 0, 8],
                        [sym("stur-x"), 19, 29, -24],
                        [sym("bl"), "rt_b_cons"],
                        [sym("lbl"), ".Lskip"],
                        [sym("ldur-x"), 19, 29, -16],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ])
                ],
                [
                    "a64-r14-pos-fixnum-guard-mul",
                    None,
                    xav_a64_csp_t_dump("xfn_r14p2", 2, [
                        [sym("lbl"), "xfn_r14p2"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("sub-i"), 31, 31, 32],
                        [sym("movz"), 16, 2, 0],
                        [sym("stp-off"), 19, 16, 29, -2],
                        [sym("movz"), 16, 7, 0],
                        [sym("stur-x"), 16, 29, -24],
                        [sym("tst-bm"), 0, 0, 2],
                        [sym("bcond"), "ne", ".Lskip"],
                        [sym("movz"), 11, 3, 0],
                        [sym("mul"), 19, 0, 11],
                        [sym("stur-x"), 19, 29, -24],
                        [sym("bl"), "rt_b_cons"],
                        [sym("lbl"), ".Lskip"],
                        [sym("ldur-x"), 19, 29, -16],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ])
                ],
                [
                    "a64-r14-pos-neon-nil-fill",
                    None,
                    xav_a64_csp_t_dump("xfn_r14p3", 5, [
                        [sym("lbl"), "xfn_r14p3"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("sub-i"), 31, 31, 64],
                        [sym("movz"), 16, 5, 0],
                        [sym("stp-off"), 19, 16, 29, -2],
                        [sym("movz"), 16, 7, 0],
                        [sym("v-dup-gpr"), sym("d2"), 31, 16],
                        [sym("stp-q-off"), 31, 31, 29, -3],
                        [sym("bl"), "rt_b_cons"],
                        [sym("ldur-x"), 19, 29, -16],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ])
                ],
                ["a64-csp-pos-lit-i64", None, xav_a64_csp_lit_i64_dump("xfn_liti64_ok", 40, True)],
                ["a64-r14-pos-air-phi-fixret", None, xav_a64_r14_phi_dump("xfn_phip", sym("ok"))],
                [
                    "a64-r14-pos-ubfiz-shift3",
                    None,
                    xav_a64_csp_t_dump("xfn_r525p1", 6, [
                        [sym("lbl"), "xfn_r525p1"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("sub-i"), 31, 31, 64],
                        [sym("movz"), 16, 6, 0],
                        [sym("stp-off"), 19, 16, 29, -2],
                        [sym("movz"), 16, 7, 0],
                        [sym("stp-off"), 16, 16, 29, -4],
                        [sym("stp-off"), 16, 16, 29, -6],
                        [sym("stur-x"), 16, 29, -56],
                        [sym("movz"), 1, 5, 0],
                        [sym("ubfm"), 1, 1, 61, 0],
                        [sym("stur-x"), 1, 29, -56],
                        [sym("bl"), "rt_fbip_i64_vec_ecc"],
                        [sym("ldur-x"), 19, 29, -16],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ])
                ],
                [
                    "a64-r14-pos-sbfm-keeps-gpr-tag",
                    None,
                    xav_a64_csp_t_dump("xfn_r525p2", 2, [
                        [sym("lbl"), "xfn_r525p2"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("sub-i"), 31, 31, 32],
                        [sym("movz"), 16, 2, 0],
                        [sym("stp-off"), 19, 16, 29, -2],
                        [sym("movz"), 16, 7, 0],
                        [sym("stur-x"), 16, 29, -24],
                        [sym("and-bm"), 10, 2, 0, 2],
                        [sym("sbfm"), 11, 3, 3, 63],
                        [sym("cbnz"), 10, ".Lskip"],
                        [sym("add-i"), 19, 2, 8],
                        [sym("bl"), "rt_b_cons"],
                        [sym("lbl"), ".Lskip"],
                        [sym("ldur-x"), 19, 29, -16],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ])
                ],
                [
                    "a64-r14-pos-popcnt-fixret",
                    None,
                    xav_a64_csp_t_dump("xfn_r525p3", 2, [
                        [sym("lbl"), "xfn_r525p3"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("sub-i"), 31, 31, 32],
                        [sym("movz"), 16, 2, 0],
                        [sym("stp-off"), 19, 16, 29, -2],
                        [sym("movz"), 16, 7, 0],
                        [sym("stur-x"), 16, 29, -24],
                        [sym("bl"), "rt_b_i64_popcnt"],
                        [sym("add-r"), 19, 0, 0],
                        [sym("movz"), 1, 7, 0],
                        [sym("bl"), "rt_b_cons"],
                        [sym("ldur-x"), 19, 29, -16],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ])
                ],
                [
                    "a64-r14-pos-ccmp-fixnum-guard",
                    None,
                    xav_a64_csp_t_dump("xfn_r581p1", 3, [
                        [sym("lbl"), "xfn_r581p1"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("sub-i"), 31, 31, 48],
                        [sym("movz"), 16, 3, 0],
                        [sym("stp-off"), 19, 16, 29, -2],
                        [sym("stp-off"), 21, 20, 29, -4],
                        [sym("mov-rr"), 19, 0],
                        [sym("tst-bm"), 19, 0, 2],
                        [sym("ccmp-i"), 19, 0, 4, "eq"],
                        [sym("bcond"), "le", ".Lskip"],
                        [sym("sbfm"), 1, 19, 3, 63],
                        [sym("mul"), 1, 1, 19],
                        [sym("add-r-lsl"), 21, 1, 1, 1],
                        [sym("bl"), "rt_b_cons"],
                        [sym("lbl"), ".Lskip"],
                        [sym("ldp-off"), 20, 19, 29, -3],
                        [sym("ldur-x"), 21, 29, -32],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ])
                ],
                [
                    "a64-r14-pos-x25-copy-fixnum-guard",
                    None,
                    xav_a64_csp_t_dump("xfn_r581p2", 2, [
                        [sym("lbl"), "xfn_r581p2"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("sub-i"), 31, 31, 48],
                        [sym("movz"), 16, 2, 0],
                        [sym("stp-off"), 19, 16, 29, -2],
                        [sym("movz"), 16, 7, 0],
                        [sym("stur-x"), 16, 29, -24],
                        [sym("stur-x"), 25, 29, -32],
                        [sym("mov-rr"), 25, 2],
                        [sym("tst-bm"), 2, 0, 2],
                        [sym("bcond"), "ne", ".Lskip"],
                        [sym("add-i"), 19, 25, 8],
                        [sym("bl"), "rt_b_cons"],
                        [sym("lbl"), ".Lskip"],
                        [sym("ldur-x"), 19, 29, -16],
                        [sym("ldur-x"), 25, 29, -32],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ])
                ],
                [
                    "a64-r672-pos-tcb-store-keeps-slot-alias",
                    None,
                    xav_a64_csp_t_dump("xfn_r672p1", 2, [
                        [sym("lbl"), "xfn_r672p1"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("sub-i"), 31, 31, 32],
                        [sym("movz"), 16, 2, 0],
                        [sym("stp-off"), 19, 16, 29, -2],
                        [sym("movz"), 16, 7, 0],
                        [sym("stur-x"), 16, 29, -24],
                        [sym("stur-x"), 0, 29, -24],
                        [sym("ldur-x"), 1, 29, -24],
                        [sym("str-x"), 31, 28, 200],
                        [sym("tst-bm"), 1, 0, 2],
                        [sym("bcond"), "ne", ".Lskip"],
                        [sym("ldur-x"), 2, 29, -24],
                        [sym("add-i"), 19, 2, 8],
                        [sym("bl"), "rt_b_cons"],
                        [sym("lbl"), ".Lskip"],
                        [sym("ldur-x"), 19, 29, -16],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ])
                ],
                [
                    "a64-r672-pos-movz-csel-pfix",
                    None,
                    xav_a64_csp_t_dump("xfn_r672p2", 2, [
                        [sym("lbl"), "xfn_r672p2"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("sub-i"), 31, 31, 32],
                        [sym("movz"), 16, 2, 0],
                        [sym("stp-off"), 19, 16, 29, -2],
                        [sym("movz"), 16, 7, 0],
                        [sym("stur-x"), 16, 29, -24],
                        [sym("tst-bm"), 0, 0, 2],
                        [sym("movz"), 2, 0, 0],
                        [sym("csel"), 0, 0, 2, "eq"],
                        [sym("add-i"), 19, 0, 8],
                        [sym("bl"), "rt_b_cons"],
                        [sym("ldur-x"), 19, 29, -16],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ])
                ],
                [
                    "a64-r672-pos-orrbm-tag0-gcslot",
                    None,
                    xav_a64_csp_t_dump("xfn_r672p3", 2, [
                        [sym("lbl"), "xfn_r672p3"],
                        [sym("stp-pre"), 29, 30, 31, -2],
                        [sym("mov-rr"), 29, 31],
                        [sym("sub-i"), 31, 31, 32],
                        [sym("movz"), 16, 2, 0],
                        [sym("stp-off"), 19, 16, 29, -2],
                        [sym("movz"), 16, 7, 0],
                        [sym("stur-x"), 16, 29, -24],
                        [sym("orr-bm"), 16, 31, 61, 51],
                        [sym("stur-x"), 16, 29, -24],
                        [sym("bl"), "rt_b_cons"],
                        [sym("ldur-x"), 19, 29, -16],
                        [sym("mov-rr"), 31, 29],
                        [sym("ldp-post"), 29, 30, 31, 2],
                        [sym("ret")]
                    ])
                ]
            ],
            xav_a64_pos_r703_cases()
        )
    )

# Build an AIR-bound `-v2` dump with a verified all-fixnum quote vector `xq_r703` for R703 bounds-checked load fixtures.
# local
def xav_a64_r703_fxv_dump(fname: str, tail_2: list[Any]) -> list[Any]:
    ins = append(
        [
            [sym("lbl"), fname],
            [sym("stp-pre"), 29, 30, 31, -2],
            [sym("mov-rr"), 29, 31],
            [sym("sub-i"), 31, 31, 32],
            [sym("movz"), 16, 2, 0],
            [sym("stp-off"), 19, 16, 29, -2],
            [sym("movz"), 16, 7, 0],
            [sym("stur-x"), 16, 29, -24],
            [sym("adr-ldr-x"), 0, "xq_r703"]
        ],
        tail_2,
        [
            [sym("lbl"), ".Lskip"],
            [sym("ldur-x"), 19, 29, -16],
            [sym("mov-rr"), 31, 29],
            [sym("ldp-post"), 29, 30, 31, 2],
            [sym("ret")]
        ]
    )
    ni = xav_list_len(ins)
    ci = xav_list_len(append([0, 0, 0, 0, 0, 0, 0, 0, 0], tail_2))
    return [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-r703fxv",
        None,
        [
            sym("air-module"),
            sym("m"),
            [sym("data"), sym("v_r703"), sym("vec"), [8, 16, 24]],
            [
                sym("func"),
                string_to_symbol(fname),
                [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                    [sym("="), [sym("q"), sym("val")], [sym("h.const"), [sym("data"), sym("v_r703")]]],
                    [
                        sym("="),
                        [sym("r"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("q"), sym("b")]
                    ],
                    [sym("ret"), sym("r")]
                ]
            ]
        ],
        [
            [
                fname,
                2,
                48,
                True,
                ins,
                None,
                [
                    sym("ev"),
                    1,
                    [
                        sym("csp-v1"),
                        2,
                        7,
                        [
                            sym("imap"),
                            [sym("fn"), fname],
                            [0, 0, sym("main"), 8, 9],
                            [0, 1, sym("main"), 9, ci],
                            [0, 2, sym("main"), ci, ni]
                        ],
                        [
                            sym("def"),
                            ["a", [[sym("main"), -2, 0]], "x0"],
                            ["b", [[sym("main"), -2, 0]], "x1"],
                            ["q", [[sym("main"), 8, 0]], "x0"],
                            ["r", [[sym("main"), al_wrap((ci - 1)), 0]], "x0"]
                        ],
                        [sym("use")],
                        [sym("calls"), [al_wrap((ci - 1)), [sym("air"), 0, 1, sym("main")], 1]]
                    ],
                    [sym("air-fn"), fname],
                    [
                        sym("tier2-v1"),
                        [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                        [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ]
        ]
    ]

# Build an AIR-bound 2-fn `-v2` dump testing GFP `raw-mv` fixnum return propagation into A-CSP (`x23` across safepoint).
# local
def xav_a64_r703_rawmv_dump(fname: str, nonfix_p: bool) -> list[Any]:
    cnm = (fname + "_cal")
    cins = [
        [sym("lbl"), cnm],
        [sym("cbnz"), 1, ".Lb1"],
        [sym("movz"), 0, 8, 0],
        [sym("movz"), 1, 16, 0],
        [sym("ret")],
        [sym("lbl"), ".Lb1"],
        [sym("movz"), 0, 8, 0],
        ([sym("mov-rr"), 1, 0] if al_truthy(nonfix_p) else [sym("movz"), 1, 24, 0]),
        [sym("ret")]
    ]
    minss = [
        [sym("lbl"), fname],
        [sym("stp-pre"), 29, 30, 31, -2],
        [sym("mov-rr"), 29, 31],
        [sym("sub-i"), 31, 31, 48],
        [sym("movz"), 16, 2, 0],
        [sym("stp-off"), 19, 16, 29, -2],
        [sym("movz"), 16, 7, 0],
        [sym("stur-x"), 16, 29, -24],
        [sym("stur-x"), 23, 29, -40],
        [sym("mov-rr"), 19, 0],
        [sym("bl"), cnm],
        [sym("stur-x"), 1, 29, -24],
        [sym("mov-rr"), 23, 1],
        [sym("mov-rr"), 0, 19],
        [sym("mov-rr"), 1, 19],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 1, 29, -24],
        [sym("mov-rr"), 0, 19],
        [sym("bl"), "rt_b_cons"],
        [sym("add-i"), 0, 23, 8],
        [sym("ldur-x"), 19, 29, -16],
        [sym("ldur-x"), 23, 29, -40],
        [sym("mov-rr"), 31, 29],
        [sym("ldp-post"), 29, 30, 31, 2],
        [sym("ret")]
    ]
    return [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-r703mv",
        None,
        [
            sym("air-module"),
            sym("m"),
            [
                sym("func"),
                string_to_symbol(cnm),
                [[sym("p"), sym("val")], [sym("c"), sym("b1")]],
                sym("->"),
                [sym("val"), sym("val")],
                [sym("attrs"), sym("raw-mv")],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("p"), sym("val")], [sym("c"), sym("b1")]],
                    [sym("br"), sym("c"), sym("b1"), sym("b0")]
                ],
                [
                    sym("block"),
                    sym("b0"),
                    None,
                    [sym("="), [sym("a"), sym("val")], [sym("h.const"), [sym("i"), 1]], [sym("facts"), sym("fix")]],
                    [sym("="), [sym("b"), sym("val")], [sym("h.const"), [sym("i"), 2]], [sym("facts"), sym("fix")]],
                    [sym("ret"), sym("a"), sym("b")]
                ],
                (
                    [
                        sym("block"),
                        sym("b1"),
                        None,
                        [sym("="), [sym("a2"), sym("val")], [sym("h.const"), [sym("i"), 1]], [sym("facts"), sym("fix")]],
                        [sym("ret"), sym("a2"), sym("p")]
                    ]
                    if al_truthy(nonfix_p)
                    else [
                        sym("block"),
                        sym("b1"),
                        None,
                        [sym("="), [sym("a2"), sym("val")], [sym("h.const"), [sym("i"), 1]], [sym("facts"), sym("fix")]],
                        [sym("="), [sym("b2"), sym("val")], [sym("h.const"), [sym("i"), 3]], [sym("facts"), sym("fix")]],
                        [sym("ret"), sym("a2"), sym("b2")]
                    ]
                )
            ],
            [
                sym("func"),
                string_to_symbol(fname),
                [[sym("x"), sym("val")], [sym("c"), sym("b1")]],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("x"), sym("val")], [sym("c"), sym("b1")]],
                    [
                        sym("="),
                        [[sym("r0"), sym("val")], [sym("r1"), sym("val")]],
                        [sym("call"), [sym("sym"), string_to_symbol(cnm)], sym("x"), sym("c")],
                        [sym("attr"), sym("mv-exact"), True],
                        [
                            sym("attr"),
                            sym("abi"),
                            [[sym("raw-mv")], [sym("params"), "val", "b1"], [sym("rets"), "val", "val"]]
                        ]
                    ],
                    [sym("="), [sym("b1"), sym("i64")], [sym("l.val.bits"), sym("r1")]],
                    [
                        sym("="),
                        [sym("k"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("x")]
                    ],
                    [
                        sym("="),
                        [sym("k2"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("x"), sym("r1")]
                    ],
                    [sym("="), [sym("b2"), sym("i64")], [sym("l.add"), sym("b1"), [sym("i"), 8]]],
                    [sym("="), [sym("v"), sym("val")], [sym("l.fix.word"), sym("b2")], [sym("attr"), sym("tag0"), True]],
                    [sym("ret"), sym("v")]
                ]
            ]
        ],
        [
            [
                cnm,
                0,
                16,
                True,
                cins,
                None,
                [
                    sym("ev"),
                    1,
                    [
                        sym("csp-v1"),
                        0,
                        -1,
                        append(
                            [
                                sym("imap"),
                                [sym("fn"), cnm],
                                [0, 0, sym("main"), 1, 2],
                                [1, 0, sym("main"), 2, 3],
                                [1, 1, sym("main"), 3, 4],
                                [1, 2, sym("main"), 4, 5],
                                [2, 0, sym("main"), 5, 7]
                            ],
                            (
                                [[2, 1, sym("main"), 7, 9]]
                                if al_truthy(nonfix_p)
                                else [[2, 1, sym("main"), 7, 8], [2, 2, sym("main"), 8, 9]]
                            )
                        ),
                        (
                            [
                                sym("def"),
                                ["p", [[sym("main"), -2, 0]], "x0"],
                                ["c", [[sym("main"), -2, 0]], "x1"],
                                ["a", [[sym("main"), 2, 0]], "x0"],
                                ["b", [[sym("main"), 3, 0]], "x1"],
                                ["a2", [[sym("main"), 6, 0]], "x0"]
                            ]
                            if al_truthy(nonfix_p)
                            else [
                                sym("def"),
                                ["p", [[sym("main"), -2, 0]], "x0"],
                                ["c", [[sym("main"), -2, 0]], "x1"],
                                ["a", [[sym("main"), 2, 0]], "x0"],
                                ["b", [[sym("main"), 3, 0]], "x1"],
                                ["a2", [[sym("main"), 6, 0]], "x0"],
                                ["b2", [[sym("main"), 7, 0]], "x1"]
                            ]
                        ),
                        [sym("use")],
                        [sym("calls")]
                    ],
                    [sym("air-fn"), cnm],
                    [
                        sym("tier2-v1"),
                        [
                            sym("sig"),
                            [sym("params"), sym("val"), sym("b1")],
                            [sym("rets"), sym("val"), sym("val")],
                            [sym("raw-mv")]
                        ],
                        [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("b1"), sym("gpr"), 1]],
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ],
            [
                fname,
                2,
                64,
                True,
                minss,
                None,
                [
                    sym("ev"),
                    1,
                    [
                        sym("csp-v1"),
                        2,
                        7,
                        [
                            sym("imap"),
                            [sym("fn"), fname],
                            [0, 0, sym("main"), 9, 12],
                            [0, 1, sym("main"), 12, 13],
                            [0, 2, sym("main"), 13, 16],
                            [0, 3, sym("main"), 16, 19],
                            [0, 4, sym("main"), 19, 20],
                            [0, 5, sym("main"), 20, 20],
                            [0, 6, sym("main"), 20, 25]
                        ],
                        [
                            sym("def"),
                            ["x", [[sym("main"), -2, 0]], "x19"],
                            ["c", [[sym("main"), -2, 0]], "x1"],
                            ["r0", [[sym("main"), 10, 0]], "x0"],
                            ["r1", [[sym("main"), 10, 1]], "x1"],
                            ["b1", [[sym("main"), 12, 0]], "x23"],
                            ["k", [[sym("main"), 15, 0]], "x0"],
                            ["k2", [[sym("main"), 18, 0]], "x0"],
                            ["b2", [[sym("main"), 19, 0]], "x0"],
                            ["v", [[sym("main"), -1, 0]], "=b2"]
                        ],
                        [sym("use")],
                        [
                            sym("calls"),
                            [10, [sym("air"), 0, 0, sym("main")], 0],
                            [15, [sym("air"), 0, 2, sym("main")], 1],
                            [18, [sym("air"), 0, 3, sym("main")], 1]
                        ]
                    ],
                    [sym("air-fn"), fname],
                    [
                        sym("tier2-v1"),
                        [sym("sig"), [sym("params"), sym("val"), sym("b1")], [sym("rets"), sym("val")], sym("legacy")],
                        [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("b1"), sym("gpr"), 1]],
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ]
        ]
    ]

# R703 positive fixtures for `N=0` bitmask `orr-bm0`/`and-bm0`, `SP`-adj preserving tag-tests, store between `orr-r`
# and `tst-bm`, bounds-checked quote-fixvec indexed load, and GFP `raw-mv` fixnum return across safepoint.
# local
def xav_a64_pos_r703_cases() -> list[Any]:
    return [
        [
            "a64-r703-pos-orrbm0-es32-gcslot",
            None,
            xav_a64_csp_t_dump("xfn_r703p1", 2, [
                [sym("lbl"), "xfn_r703p1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("orr-bm0"), 16, 31, 29, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-r703-pos-orrbm0-es4-gcslot",
            None,
            xav_a64_csp_t_dump("xfn_r703p2", 2, [
                [sym("lbl"), "xfn_r703p2"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("orr-bm0"), 16, 31, 1, 56],
                [sym("stur-x"), 16, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-r703-pos-andbm0-es32-gcslot",
            None,
            xav_a64_csp_t_dump("xfn_r703p3", 2, [
                [sym("lbl"), "xfn_r703p3"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("and-bm0"), 16, 0, 29, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-r703-pos-sp-adj-keeps-tagtest",
            None,
            xav_a64_csp_t_dump("xfn_r703p4", 2, [
                [sym("lbl"), "xfn_r703p4"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("and-bm"), 12, 0, 0, 2],
                [sym("sub-i"), 31, 31, 16],
                [sym("str-x"), 16, 31, 0],
                [sym("ldr-x"), 16, 31, 0],
                [sym("add-i"), 31, 31, 16],
                [sym("cbnz"), 12, ".Lskip"],
                [sym("add-i"), 19, 0, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-r703-pos-orr-store-tstbm-mul",
            None,
            xav_a64_csp_t_dump("xfn_r703p5", 2, [
                [sym("lbl"), "xfn_r703p5"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 48],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("orr-r"), 16, 0, 1],
                [sym("stur-x"), 16, 29, -40],
                [sym("tst-bm"), 16, 0, 2],
                [sym("bcond"), "ne", ".Lskip"],
                [sym("mul"), 16, 0, 1],
                [sym("stur-x"), 16, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-r703-pos-fxv-bchk-ldur11",
            None,
            xav_a64_r703_fxv_dump("xfn_r703p6", [
                [sym("ldur-x"), 2, 0, 3],
                [sym("movz"), 16, 0, 0],
                [sym("cmp-r-lsl"), 16, 2, 3],
                [sym("bcond"), "cs", ".Lskip"],
                [sym("add-r"), 16, 0, 16],
                [sym("ldur-x"), 0, 16, 11],
                [sym("add-i"), 19, 0, 8],
                [sym("bl"), "rt_b_cons"]
            ])
        ],
        ["a64-r703-pos-rawmv-gfp-x23", None, xav_a64_r703_rawmv_dump("xfn_r703p7", None)],
        ["a64-csp-pos-r5ub-fix-step8", None, xav_a64_csp_r5ub_dump("xfn_r5ub_p1", True, 8, None)],
        ["a64-csp-pos-r5ub-fix-step1", None, xav_a64_csp_r5ub_dump("xfn_r5ub_p2", True, 1, None)],
        [
            "a64-r14-pos-andbm-merge-intp",
            None,
            xav_a64_csp_t_dump("xfn_intp_p1", 2, [
                [sym("lbl"), "xfn_intp_p1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("and-bm"), 10, 0, 0, 2],
                [sym("cbz"), 10, ".Ljoin"],
                [sym("cmp-i"), 10, 6],
                [sym("bcond"), "eq", ".Ljoin"],
                [sym("b"), ".Lskip"],
                [sym("lbl"), ".Ljoin"],
                [sym("cbnz"), 10, ".Lskip"],
                [sym("add-i"), 19, 0, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        [
            "a64-r14-pos-cmpi-cmni-fixconst",
            None,
            xav_a64_csp_t_dump("xfn_fxc_p1", 2, [
                [sym("lbl"), "xfn_fxc_p1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("cmp-i"), 0, 64],
                [sym("bcond"), "eq", ".Lfx"],
                [sym("cmn-i"), 0, 32],
                [sym("bcond"), "ne", ".Lskip"],
                [sym("lbl"), ".Lfx"],
                [sym("add-i"), 19, 0, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ])
        ],
        ["a64-csp-pos-andbm-gap-raw-spill", None, xav_a64_csp_andbm_gap_dump("xfn_abgap_p1", None)]
    ]

# Build a `csp-v1` dump testing `and-bm r src 0 2` separated from `cbnz r` by unrelated instructions (`clob-src-p` nil)
# vs a clobber of `src` (`clob-src-p` t), followed by a raw-slot spill of `src` across a safepoint and reload into `x17`.
# local
def xav_a64_csp_andbm_gap_dump(fname: str, clob_src_p: bool) -> list[Any]:
    mid = ([sym("mov-rr"), 1, 0] if al_truthy(clob_src_p) else [sym("sub-i"), 16, 16, 8])
    insts = [
        [sym("lbl"), fname],
        [sym("stp-pre"), 29, 30, 31, -2],
        [sym("mov-rr"), 29, 31],
        [sym("sub-i"), 31, 31, 48],
        [sym("movz"), 16, 2, 0],
        [sym("stp-off"), 19, 16, 29, -2],
        [sym("movz"), 16, 7, 0],
        [sym("stur-x"), 16, 29, -24],
        [sym("mov-rr"), 19, 0],
        [sym("and-bm"), 10, 1, 0, 2],
        mid,
        [sym("stur-x"), 16, 29, -40],
        [sym("cbnz"), 10, ".Ltrap"],
        [sym("stur-x"), 1, 29, -48],
        [sym("mov-rr"), 0, 19],
        [sym("mov-rr"), 1, 19],
        [sym("bl"), "rt_b_cons"],
        [sym("ldur-x"), 17, 29, -48],
        [sym("add-i"), 0, 17, 8],
        [sym("ldur-x"), 19, 29, -16],
        [sym("mov-rr"), 31, 29],
        [sym("ldp-post"), 29, 30, 31, 2],
        [sym("ret")],
        [sym("lbl"), ".Ltrap"],
        [sym("mov-rr"), 0, 1],
        [sym("bl"), "rt_err_i64_val"],
        [sym("brk"), 0]
    ]
    return [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-abgap",
        None,
        [
            sym("air-module"),
            sym("m"),
            [
                sym("func"),
                string_to_symbol(fname),
                [[sym("a"), sym("val")], [sym("p"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("a"), sym("val")], [sym("p"), sym("val")]],
                    [sym("="), [sym("b0"), sym("i64")], [sym("l.val.bits"), sym("p")]],
                    [sym("="), [sym("t0"), sym("i64")], [sym("l.and"), sym("b0"), [sym("i"), 7]]],
                    [sym("="), [sym("c0"), sym("b1")], [sym("l.eq"), sym("t0"), [sym("i"), 0]]],
                    [sym("br"), sym("c0"), sym("ok"), sym("bad")]
                ],
                [
                    sym("block"),
                    sym("ok"),
                    None,
                    [
                        sym("="),
                        [sym("r"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("a")]
                    ],
                    [sym("="), [sym("s0"), sym("i64")], [sym("l.add"), sym("b0"), [sym("i"), 8]]],
                    [
                        sym("="),
                        [sym("rv"), sym("val")],
                        [sym("l.fix.word"), sym("s0")],
                        [sym("attr"), sym("tag0"), True]
                    ],
                    [sym("ret"), sym("rv")]
                ],
                [
                    sym("block"),
                    sym("bad"),
                    None,
                    [sym("attrs"), sym("cold")],
                    [sym("trap"), [sym("sym"), sym("i64")], sym("p")]
                ]
            ]
        ],
        [
            [
                fname,
                2,
                64,
                True,
                insts,
                None,
                [
                    sym("ev"),
                    1,
                    [
                        sym("csp-v1"),
                        2,
                        7,
                        [
                            sym("imap"),
                            [sym("fn"), fname],
                            [0, 0, sym("main"), 9, 9],
                            [0, 1, sym("main"), 9, 12],
                            [0, 2, sym("main"), 12, 12],
                            [0, 3, sym("main"), 12, 13],
                            [1, 0, sym("main"), 13, 17],
                            [1, 1, sym("main"), 17, 19],
                            [1, 2, sym("main"), 19, 19],
                            [1, 3, sym("main"), 19, 23],
                            [2, 0, sym("main"), 23, 27]
                        ],
                        [
                            sym("def"),
                            ["a", [[sym("main"), -2, 0]], "x19"],
                            ["p", [[sym("main"), -2, 0]], "x1"],
                            ["b0", [[sym("main"), -1, 0]], "=p"],
                            ["t0", [[sym("main"), 9, 0]], "x10"],
                            ["r", [[sym("main"), 16, 0]], "x0"],
                            ["s0", [[sym("main"), 18, 0]], "x0"],
                            ["rv", [[sym("main"), -1, 0]], "=s0"]
                        ],
                        [sym("use")],
                        [sym("calls"), [16, [sym("air"), 1, 0, sym("main")], 1], [25, [sym("rt"), sym("trap")], 0]]
                    ],
                    [sym("air-fn"), fname],
                    [
                        sym("tier2-v1"),
                        [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                        [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ]
        ]
    ]

# Build an AIR-bound `-v2` bottom-test loop dump exercising an R5-unboxed `l.val.bits` param (`fix-p`) carried in `x24`
# across a safepoint call with step `step` and optional GC-slot store (`spill-gc-p`).
# local
def xav_a64_csp_r5ub_dump(fname: str, fix_p: bool, step: int, spill_gc_p: bool) -> list[Any]:
    pp = (
        [sym("p"), sym("val"), [[sym("range"), 0, 1000], sym("fix")]]
        if al_truthy(fix_p)
        else [sym("p"), sym("val")]
    )
    sp_ins = ([[sym("stur-x"), 24, 29, -24]] if al_truthy(spill_gc_p) else None)
    ci = (16 if al_truthy(spill_gc_p) else 15)
    sub_i = al_wrap((ci + 2))
    hdr_i = al_wrap((sub_i + 1))
    done_i = al_wrap((hdr_i + 2))
    end_i = al_wrap((done_i + 7))
    insts = append(
        [
            [sym("lbl"), fname],
            [sym("stp-pre"), 29, 30, 31, -2],
            [sym("mov-rr"), 29, 31],
            [sym("sub-i"), 31, 31, 48],
            [sym("movz"), 16, 2, 0],
            [sym("stp-off"), 19, 16, 29, -2],
            [sym("movz"), 16, 7, 0],
            [sym("stur-x"), 16, 29, -24],
            [sym("stur-x"), 24, 29, -40],
            [sym("mov-rr"), 19, 0],
            [sym("mov-rr"), 24, 1],
            [sym("b"), ".Lhdr"],
            [sym("lbl"), ".Lbody"],
            [sym("mov-rr"), 0, 19],
            [sym("mov-rr"), 1, 19]
        ],
        sp_ins,
        [
            [sym("bl"), "rt_b_cons"],
            [sym("mov-rr"), 19, 0],
            [sym("sub-i"), 24, 24, step],
            [sym("lbl"), ".Lhdr"],
            [sym("tbz"), 24, 63, ".Lbody"],
            [sym("lbl"), ".Ldone"],
            [sym("mov-rr"), 0, 19],
            [sym("ldur-x"), 19, 29, -16],
            [sym("ldur-x"), 24, 29, -40],
            [sym("mov-rr"), 31, 29],
            [sym("ldp-post"), 29, 30, 31, 2],
            [sym("ret")]
        ]
    )
    return [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-r5ub",
        None,
        [
            sym("air-module"),
            sym("m"),
            [
                sym("func"),
                string_to_symbol(fname),
                [[sym("a"), sym("val")], pp],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [
                    sym("block"),
                    sym("pre"),
                    [[sym("a"), sym("val")], pp],
                    [sym("="), [sym("_r5ub_0"), sym("i64")], [sym("l.val.bits"), sym("p")]],
                    [sym("jump"), sym("entry"), sym("a"), sym("_r5ub_0")]
                ],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("a1"), sym("val")], [sym("l_0"), sym("i64")]],
                    [sym("="), [sym("c"), sym("b1")], [sym("l.ge"), sym("l_0"), [sym("i"), 0]]],
                    [sym("br"), sym("c"), sym("body"), sym("done")]
                ],
                [
                    sym("block"),
                    sym("body"),
                    None,
                    [
                        sym("="),
                        [sym("r"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a1"), sym("a1")]
                    ],
                    [sym("="), [sym("l_next"), sym("i64")], [sym("l.sub"), sym("l_0"), [sym("i"), step]]],
                    [sym("jump"), sym("entry"), sym("r"), sym("l_next")]
                ],
                [sym("block"), sym("done"), None, [sym("ret"), sym("a1")]]
            ]
        ],
        [
            [
                fname,
                2,
                64,
                True,
                insts,
                None,
                [
                    sym("ev"),
                    1,
                    [
                        sym("csp-v1"),
                        2,
                        7,
                        [
                            sym("imap"),
                            [sym("fn"), fname],
                            [0, 0, sym("main"), 10, 11],
                            [0, 1, sym("main"), 11, 11],
                            [1, 0, sym("main"), 11, 11],
                            [1, 1, sym("main"), 11, 12],
                            [2, 0, sym("main"), 12, al_wrap((ci + 2))],
                            [2, 1, sym("main"), al_wrap((ci + 2)), done_i],
                            [2, 2, sym("main"), done_i, done_i],
                            [3, 0, sym("main"), done_i, end_i]
                        ],
                        [
                            sym("def"),
                            ["a", [[sym("main"), -2, 0]], "x19"],
                            ["p", [[sym("main"), -2, 0]], "x1"],
                            ["a1", [[sym("main"), -2, 0]], "x19"],
                            ["l_0", [[sym("main"), -2, 0]], "x24"],
                            ["_r5ub_0", [[sym("main"), 10, 0]], "x24"],
                            ["r", [[sym("main"), ci, 0]], "x0"],
                            ["l_next", [[sym("main"), sub_i, 0]], "x24"]
                        ],
                        [sym("use")],
                        [sym("calls"), [ci, [sym("air"), 2, 0, sym("main")], 1]]
                    ],
                    [sym("air-fn"), fname],
                    [
                        sym("tier2-v1"),
                        [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                        [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ]
        ]
    ]

# Build an AIR-bound `-v2` dump passing a `gcok`-joined heap pointer in `x24` into a `(fix)` block parameter `tp` across
# a safepoint call, verifying `c0` never upgrades `gcok` to `tag0`.
# local
def xav_a64_csp_c0_gcok_dump(fname: str) -> list[Any]:
    insts = [
        [sym("lbl"), fname],
        [sym("stp-pre"), 29, 30, 31, -2],
        [sym("mov-rr"), 29, 31],
        [sym("sub-i"), 31, 31, 48],
        [sym("movz"), 16, 2, 0],
        [sym("stp-off"), 19, 16, 29, -2],
        [sym("movz"), 16, 7, 0],
        [sym("stur-x"), 16, 29, -24],
        [sym("stur-x"), 24, 29, -40],
        [sym("mov-rr"), 19, 0],
        [sym("cbnz"), 2, ".Lb1"],
        [sym("mov-rr"), 24, 1],
        [sym("b"), ".Lj1"],
        [sym("lbl"), ".Lb1"],
        [sym("mov-rr"), 24, 0],
        [sym("lbl"), ".Lj1"],
        [sym("b"), ".Lj2"],
        [sym("lbl"), ".Lj2"],
        [sym("mov-rr"), 0, 19],
        [sym("mov-rr"), 1, 19],
        [sym("bl"), "rt_b_cons"],
        [sym("mov-rr"), 0, 24],
        [sym("ldur-x"), 19, 29, -16],
        [sym("ldur-x"), 24, 29, -40],
        [sym("mov-rr"), 31, 29],
        [sym("ldp-post"), 29, 30, 31, 2],
        [sym("ret")]
    ]
    return [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-c0neg",
        None,
        [
            sym("air-module"),
            sym("m"),
            [
                sym("func"),
                string_to_symbol(fname),
                [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("c"), sym("b1")]],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("c"), sym("b1")]],
                    [sym("br"), sym("c"), sym("b1"), sym("b2")]
                ],
                [sym("block"), sym("b1"), None, [sym("jump"), sym("j1"), sym("a")]],
                [sym("block"), sym("b2"), None, [sym("jump"), sym("j1"), sym("b")]],
                [sym("block"), sym("j1"), [[sym("m"), sym("val")]], [sym("jump"), sym("j2"), sym("m")]],
                [
                    sym("block"),
                    sym("j2"),
                    [[sym("tp"), sym("val"), [sym("fix")]]],
                    [
                        sym("="),
                        [sym("r"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("a")]
                    ],
                    [sym("ret"), sym("tp")]
                ]
            ]
        ],
        [
            [
                fname,
                2,
                64,
                True,
                insts,
                None,
                [
                    sym("ev"),
                    1,
                    [
                        sym("csp-v1"),
                        2,
                        7,
                        [
                            sym("imap"),
                            [sym("fn"), fname],
                            [0, 0, sym("main"), 10, 11],
                            [2, 0, sym("main"), 11, 13],
                            [1, 0, sym("main"), 13, 15],
                            [3, 0, sym("main"), 15, 17],
                            [4, 0, sym("main"), 17, 21],
                            [4, 1, sym("main"), 21, 27]
                        ],
                        [
                            sym("def"),
                            ["a", [[sym("main"), -2, 0]], "x19"],
                            ["b", [[sym("main"), -2, 0]], "x1"],
                            ["c", [[sym("main"), -2, 0]], "x2"],
                            ["m", [[sym("main"), -2, 0]], "x24"],
                            ["tp", [[sym("main"), -2, 0]], "x24"],
                            ["r", [[sym("main"), 20, 0]], "x0"]
                        ],
                        [sym("use")],
                        [sym("calls"), [20, [sym("air"), 4, 0, sym("main")], 1]]
                    ],
                    [sym("air-fn"), fname],
                    [
                        sym("tier2-v1"),
                        [
                            sym("sig"),
                            [sym("params"), sym("val"), sym("val"), sym("b1")],
                            [sym("rets"), sym("val")],
                            sym("legacy")
                        ],
                        [
                            sym("layout"),
                            [0, sym("val"), sym("gpr"), 0],
                            [1, sym("val"), sym("gpr"), 1],
                            [2, sym("b1"), sym("gpr"), 2]
                        ],
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ]
        ]
    ]

# Build an AIR-bound AArch64 MIR dump testing two-predecessor `(jump join b)` vs `(jump join (i 40))` with optional reload.
# local
def xav_a64_csp_lit_i64_dump(fname: str, w: int, reload_p: bool) -> list[Any]:
    return [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-liti64",
        None,
        [
            sym("air-module"),
            sym("m"),
            [
                sym("func"),
                string_to_symbol(fname),
                [[sym("a"), sym("val")], [sym("b"), sym("i64")], [sym("c"), sym("b1")]],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("a"), sym("val")], [sym("b"), sym("i64")], [sym("c"), sym("b1")]],
                    [sym("br"), sym("c"), sym("b1"), sym("b2")]
                ],
                [sym("block"), sym("b1"), None, [sym("jump"), sym("join"), sym("b")]],
                [sym("block"), sym("b2"), None, [sym("jump"), sym("join"), [sym("i"), 40]]],
                [
                    sym("block"),
                    sym("join"),
                    [[sym("p"), sym("i64")]],
                    [sym("attrs"), sym("cold")],
                    [sym("="), [sym("v"), sym("val")], [sym("l.fix.word"), sym("p")], [sym("attr"), sym("tag0"), True]],
                    [
                        sym("="),
                        [sym("r"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("a")]
                    ],
                    [sym("ret"), sym("v")]
                ]
            ]
        ],
        [
            [
                fname,
                2,
                32,
                True,
                [
                    [sym("lbl"), fname],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("movz"), 16, 2, 0],
                    [sym("stp-off"), 19, 16, 29, -2],
                    [sym("movz"), 16, 7, 0],
                    [sym("stur-x"), 16, 29, -24],
                    [sym("cbnz"), 2, ".Lb1"],
                    [sym("lbl"), ".Lb2"],
                    [sym("movz"), 3, w, 0],
                    [sym("b"), ".Ljoin"],
                    [sym("lbl"), ".Lb1"],
                    [sym("mov-rr"), 3, 1],
                    [sym("lbl"), ".Ljoin"],
                    [sym("stur-x"), 3, 29, -24],
                    [sym("mov-rr"), 1, 0],
                    [sym("bl"), "rt_b_cons"],
                    ([sym("ldur-x"), 3, 29, -24] if al_truthy(reload_p) else [sym("movz"), 3, 0, 0]),
                    [sym("movz"), 16, 7, 0],
                    [sym("stur-x"), 16, 29, -24],
                    [sym("mov-rr"), 0, 3],
                    [sym("ldur-x"), 19, 29, -16],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ],
                None,
                [
                    sym("ev"),
                    1,
                    [
                        sym("csp-v1"),
                        2,
                        7,
                        [
                            sym("imap"),
                            [sym("fn"), fname],
                            [0, 0, sym("main"), 8, 9],
                            [2, 0, sym("main"), 9, 12],
                            [1, 0, sym("main"), 12, 14],
                            [3, 0, sym("main"), 14, 14],
                            [3, 1, sym("main"), 14, 21],
                            [3, 2, sym("main"), 21, 26]
                        ],
                        [
                            sym("def"),
                            ["a", [[sym("main"), -2, 0]], "x0"],
                            ["b", [[sym("main"), -2, 0]], "x1"],
                            ["c", [[sym("main"), -2, 0]], "x2"],
                            ["p", [[sym("main"), -2, 0]], "x3"],
                            ["v", [[sym("main"), -1, 0]], "=p"],
                            ["r", [[sym("main"), 17, 0]], "x0"]
                        ],
                        [sym("use")],
                        [sym("calls"), [17, [sym("air"), 3, 1, sym("main")], 1]],
                        [sym("site"), 17, [sym("plan"), ["x3", sym("val"), -24]]]
                    ],
                    [sym("air-fn"), fname],
                    [
                        sym("tier2-v1"),
                        [
                            sym("sig"),
                            [sym("params"), sym("val"), sym("i64"), sym("b1")],
                            [sym("rets"), sym("val")],
                            sym("legacy")
                        ],
                        [
                            sym("layout"),
                            [0, sym("val"), sym("gpr"), 0],
                            [1, sym("i64"), sym("gpr"), 1],
                            [2, sym("b1"), sym("gpr"), 2]
                        ],
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ]
        ]
    ]

# Build a 2-function AArch64 R1-R4 dump where caller adds 8 to `h`'s return and stores into a GC slot.
# `mode`: `'ok` (fixnum join), `'nonfix` (mixed edge), `'handler` (`(attrs handler)`), `'entry` (entry backedge), `'switch`.
# local
def xav_a64_r14_phi_dump(prefix: str, mode: str) -> list[Any]:
    hnm = (prefix + "_h")
    cnm = (prefix + "_c")
    hsym = string_to_symbol(hnm)
    h_air = ([
        sym("func"),
        hsym,
        [[sym("x"), sym("val")], [sym("c"), sym("b1")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")], [sym("c"), sym("b1")]],
            [sym("="), [sym("z"), sym("val")], [sym("h.const"), [sym("i"), 0]]],
            [sym("br"), sym("c"), [sym("done")], [sym("entry"), sym("z"), sym("c")]]
        ],
        [sym("block"), sym("done"), None, [sym("ret"), sym("x")]]
    ] if al_eq(mode, sym("entry")) else ([
        sym("func"),
        hsym,
        [
            [sym("x"), sym("val"), [sym("fix")]],
            [sym("y"), sym("val")],
            [sym("k"), sym("i64")],
            [sym("c"), sym("b1")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
            sym("block"),
            sym("entry"),
            [
                [sym("x"), sym("val"), [sym("fix")]],
                [sym("y"), sym("val")],
                [sym("k"), sym("i64")],
                [sym("c"), sym("b1")]
            ],
            [sym("br"), sym("c"), [sym("join"), sym("x")], sym("swb")]
        ],
        [
            sym("block"),
            sym("swb"),
            None,
            [
                sym("switch"),
                sym("k"),
                [[[sym("i"), 1], [sym("join"), sym("y")]]],
                [sym("default"), [sym("join"), sym("x")]]
            ]
        ],
        [sym("block"), sym("join"), [[sym("p"), sym("val")]], [sym("ret"), sym("p")]]
    ] if al_eq(mode, sym("switch")) else [
        sym("func"),
        hsym,
        (
            [[sym("x"), sym("val"), [sym("fix")]], [sym("y"), sym("val")], [sym("c"), sym("b1")]]
            if al_eq(mode, sym("nonfix"))
            else [[sym("x"), sym("val"), [sym("fix")]], [sym("y"), sym("val"), [sym("fix")]], [sym("c"), sym("b1")]]
        ),
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")], [sym("y"), sym("val")], [sym("c"), sym("b1")]],
            [sym("br"), sym("c"), [sym("join"), sym("x")], [sym("join"), sym("y")]]
        ],
        (
            [
                sym("block"),
                sym("join"),
                [[sym("p"), sym("val")]],
                [sym("attrs"), sym("handler")],
                [sym("ret"), sym("p")]
            ]
            if al_eq(mode, sym("handler"))
            else [sym("block"), sym("join"), [[sym("p"), sym("val")]], [sym("ret"), sym("p")]]
        )
    ]))
    c_air = ([
        sym("func"),
        string_to_symbol(cnm),
        [[sym("x"), sym("val")], [sym("c"), sym("b1")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val")], [sym("c"), sym("b1")]],
            [sym("="), [sym("r"), sym("val")], [sym("call"), [sym("sym"), hsym], sym("x"), sym("c")]],
            [sym("ret"), sym("r")]
        ]
    ] if al_eq(mode, sym("entry")) else ([
        sym("func"),
        string_to_symbol(cnm),
        [
            [sym("x"), sym("val"), [sym("fix")]],
            [sym("y"), sym("val")],
            [sym("k"), sym("i64")],
            [sym("c"), sym("b1")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
            sym("block"),
            sym("entry"),
            [
                [sym("x"), sym("val"), [sym("fix")]],
                [sym("y"), sym("val")],
                [sym("k"), sym("i64")],
                [sym("c"), sym("b1")]
            ],
            [
                sym("="),
                [sym("r"), sym("val")],
                [sym("call"), [sym("sym"), hsym], sym("x"), sym("y"), sym("k"), sym("c")]
            ],
            [sym("ret"), sym("r")]
        ]
    ] if al_eq(mode, sym("switch")) else [
        sym("func"),
        string_to_symbol(cnm),
        [[sym("x"), sym("val"), [sym("fix")]], [sym("y"), sym("val")], [sym("c"), sym("b1")]],
        sym("->"),
        [sym("val")],
        [sym("attrs")],
        [
            sym("block"),
            sym("entry"),
            [[sym("x"), sym("val"), [sym("fix")]], [sym("y"), sym("val")], [sym("c"), sym("b1")]],
            [sym("="), [sym("r"), sym("val")], [sym("call"), [sym("sym"), hsym], sym("x"), sym("y"), sym("c")]],
            [sym("ret"), sym("r")]
        ]
    ]))
    return [
        sym("xa-air-a64-mir-dump"),
        "a64-r14-phi",
        None,
        [sym("air-module"), sym("m"), h_air, c_air],
        [
            [hnm, 0, 16, True, [[sym("lbl"), hnm], [sym("ret")]], None],
            [
                cnm,
                2,
                32,
                True,
                [
                    [sym("lbl"), cnm],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 32],
                    [sym("movz"), 16, 2, 0],
                    [sym("stp-off"), 19, 16, 29, -2],
                    [sym("movz"), 16, 7, 0],
                    [sym("stur-x"), 16, 29, -24],
                    [sym("bl"), hnm],
                    [sym("add-i"), 1, 0, 8],
                    [sym("stur-x"), 1, 29, -24],
                    [sym("bl"), "rt_b_cons"],
                    [sym("ldur-x"), 19, 29, -16],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ],
                None
            ]
        ]
    ]

# Machine-fault negative with re-derived evidence (`want` the rejecting rule's message).
# local
def xav_a64_csp_mfault(nm: str, ngc: int, insts: list[Any], want: str) -> list[Any]:
    return [nm, None, xav_a64_csp_t_dump("xfn_cspm", ngc, insts), want]

# Negative machine-only fixtures: evidence shape, frame and prologue footprint stores (A-CSP-4).
# local
def xav_a64_neg_csp_cases_a() -> list[Any]:
    f = xav_a64_csp_f_trapu("xfn_cspn")
    ev = xav_a64_csp_t_ev(f)
    fm = xav_a64_csp_f_trapu("xfn_cspm")
    pro = (lambda ins: xav_a64_csp_subst(fm, [sym("stp-off"), 17, 17, 29, -6], cons([sym("stp-off"), 17, 17, 29, -6], ins)))
    return [
        [
            "a64-csp-neg-no-ev",
            None,
            [sym("xa-air-a64-mir-dump-v2"), "a64-test", None, None, [["xfn_cspn", 5, 80, True, f, None]]],
            "lacks its (ev 1"
        ],
        [
            "a64-csp-neg-no-csp-sec",
            None,
            xav_a64_csp_v2("xfn_cspn", 5, f, [sym("ev"), 1, [sym("tier2-v1")]]),
            "lacks its (csp-v1"
        ],
        [
            "a64-csp-neg-unknown-sec",
            None,
            xav_a64_csp_v2("xfn_cspn", 5, f, append(ev, [[sym("bogus-v9")]])),
            "unknown evidence section"
        ],
        [
            "a64-csp-neg-imap-claim",
            None,
            xav_a64_csp_v2("xfn_cspn", 5, f, xav_a64_csp_map_sec(ev, (lambda s: xav_a64_csp_subst(s, [sym("imap")], [[sym("imap"), [sym("fn"), "f"], [0, 0, sym("main"), 0, 1]]])))),
            "bindings in a dump without AIR-L"
        ],
        [
            "a64-csp-neg-site-no-air",
            None,
            xav_a64_csp_v2("xfn_cspn", 5, f, xav_a64_csp_map_sec(ev, (lambda s: append(s, [[sym("site"), 24, [sym("plan")]]])))),
            "site record on a noreturn trap call"
        ],
        [
            "a64-csp-neg-use-claim",
            None,
            xav_a64_csp_v2("xfn_cspn", 5, f, xav_a64_csp_map_sec(ev, (lambda s: xav_a64_csp_subst(s, [sym("use")], [[sym("use"), [sym("x")]]])))),
            "malformed (csp-v1"
        ],
        [
            "a64-csp-neg-delete-call",
            None,
            xav_a64_csp_v2("xfn_cspn", 5, f, xav_a64_csp_map_sec(ev, (lambda s: xav_a64_csp_subst(s, nth(6, s), [[sym("calls")]])))),
            "has no call record"
        ],
        [
            "a64-csp-neg-pend",
            None,
            xav_a64_csp_v2("xfn_cspn", 5, f, xav_a64_csp_map_sec(ev, (lambda s: cons(nth(0, s), cons(nth(1, s), cons(3, xav_a64_csp_drop_n(s, 3))))))),
            "differs from the prologue"
        ],
        [
            "a64-csp-neg-ngc",
            None,
            xav_a64_csp_v2("xfn_cspn", 4, f, ev),
            "differs from the entry's counted slots"
        ],
        xav_a64_csp_mfault("a64-csp-neg-pro-stur-d", 5, pro([[sym("stur-d"), 8, 29, -24]]), "raw, FP or non-root word"),
        xav_a64_csp_mfault("a64-csp-neg-pro-stp-d", 5, pro([[sym("stp-d-off"), 8, 9, 29, -4]]), "raw, FP or non-root word"),
        xav_a64_csp_mfault("a64-csp-neg-pro-x23", 5, pro([[sym("stur-x"), 23, 29, -24]]), "raw, FP or non-root word"),
        xav_a64_csp_mfault("a64-csp-neg-pro-xzr", 5, pro([[sym("stur-x"), 31, 29, -48]]), "raw, FP or non-root word"),
        xav_a64_csp_mfault("a64-csp-neg-prologue-count", 5, xav_a64_csp_subst(fm, [sym("movz"), 16, 5, 0], [[sym("movz"), 16, 2, 0]]), "differs from the entry's counted slots")
    ]

# Negative machine-only fixtures: body stores through x29-derived registers, the count header, raw words in GC slots
# and clobbered scratch reads (A-CSP-4/6).
# local
def xav_a64_neg_csp_cases_b() -> list[Any]:
    bd = (lambda ins: xav_a64_csp_f_body("xfn_cspm", ins))
    return [
        xav_a64_csp_mfault("a64-csp-neg-str-d-top", 5, bd([[sym("stur-d"), 0, 29, -16]]), "into the GC slot footprint"),
        xav_a64_csp_mfault("a64-csp-neg-str-d-bottom", 5, bd([[sym("stur-d"), 0, 29, -48]]), "into the GC slot footprint"),
        xav_a64_csp_mfault("a64-csp-neg-str-w-slot", 5, bd([[sym("stur-w"), 3, 29, -40]]), "into the GC slot footprint"),
        xav_a64_csp_mfault("a64-csp-neg-hdr-store", 5, bd([[sym("stur-x"), 2, 29, -8]]), "store to the count header"),
        xav_a64_csp_mfault("a64-csp-neg-mov-x29-d", 5, bd([[sym("mov-rr"), 8, 29], [sym("stur-d"), 0, 8, -16]]), "into the GC slot footprint"),
        xav_a64_csp_mfault("a64-csp-neg-sub-i-x29-d", 5, bd([[sym("sub-i"), 8, 29, 16], [sym("stur-d"), 0, 8, 0]]), "into the GC slot footprint"),
        xav_a64_csp_mfault("a64-csp-neg-sub-r-hdr", 5, bd([[sym("movz"), 17, 8, 0], [sym("sub-r"), 17, 29, 17], [sym("stur-x"), 0, 17, 0]]), "store to the count header"),
        xav_a64_csp_mfault("a64-csp-neg-sub-i12-slot", 5, bd([[sym("sub-i12"), 17, 29, 1], [sym("add-i"), 17, 17, 4080], [sym("stur-d"), 0, 17, 0]]), "into the GC slot footprint"),
        xav_a64_csp_mfault("a64-csp-neg-sub-r-unknown", 5, bd([[sym("sub-r"), 17, 29, 9], [sym("stur-x"), 0, 17, 0]]), "unknown-offset"),
        xav_a64_csp_mfault("a64-csp-neg-clob-into-slot", 5, xav_a64_csp_f_call("xfn_cspm", [[sym("stur-x"), 9, 29, -24]]), "a clobbered register"),
        xav_a64_csp_mfault("a64-csp-neg-x16-after-call", 5, xav_a64_csp_f_call("xfn_cspm", [[sym("mov-rr"), 3, 16]]), "x16 read after a call"),
        xav_a64_csp_mfault("a64-csp-neg-x16-fallthrough-lbl", 5, xav_a64_csp_f_call("xfn_cspm", [[sym("lbl"), 99], [sym("mov-rr"), 3, 16]]), "x16 read after a call"),
        xav_a64_csp_mfault("a64-csp-neg-x9-after-call", 5, xav_a64_csp_f_call("xfn_cspm", [[sym("mov-rr"), 3, 9]]), "x9 read after a call")
    ]

# Negatives over the trap fixtures: forwarding-trap and noreturn-trap origins must match their machine shapes.
# local
def xav_a64_neg_csp_cases_c() -> list[Any]:
    tu = xav_a64_csp_f_trapu("xfn_cspt")
    dv = xav_a64_csp_f_div("xfn_cspt")
    ev_tu = xav_a64_csp_t_ev(tu)
    ev_dv = xav_a64_csp_t_ev(dv)
    ab = xav_a64_csp_f_call("xfn_cspt", None)
    cs = (lambda ev, c: xav_a64_csp_map_sec(ev, (lambda s: xav_a64_csp_subst(s, nth(6, s), c))))
    return [
        [
            "a64-csp-neg-trap-user-as-trap",
            None,
            xav_a64_csp_v2("xfn_cspt", 5, tu, cs(ev_tu, [[sym("calls"), [24, [sym("rt"), sym("trap")], 0]]])),
            "does not match its machine shape"
        ],
        [
            "a64-csp-neg-trap-user-brk",
            None,
            xav_a64_csp_v2("xfn_cspt", 5, xav_a64_csp_subst(tu, [sym("movz"), 16, 7, 0], [[sym("brk"), 0], [sym("movz"), 16, 7, 0]]), ev_tu),
            "does not match its machine shape"
        ],
        [
            "a64-csp-neg-trap-user-no-ret",
            None,
            xav_a64_csp_v2("xfn_cspt", 5, xav_a64_csp_subst(tu, [sym("lbl"), 10], [[sym("lbl"), 10], [sym("b"), 10]]), ev_tu),
            "does not match its machine shape"
        ],
        [
            "a64-csp-neg-trap-user-bne-target",
            None,
            xav_a64_csp_v2("xfn_cspt", 5, xav_a64_csp_subst(xav_a64_csp_subst(tu, [sym("bcond"), "ne", 10], [[sym("bcond"), "ne", 11]]), [sym("lbl"), 10], [[sym("lbl"), 10], [sym("lbl"), 11]]), ev_tu),
            "does not match its machine shape"
        ],
        [
            "a64-csp-neg-trap-user-no-forward",
            None,
            xav_a64_csp_v2("xfn_cspt", 5, xav_a64_csp_subst(tu, [sym("str-x"), 16, 28, 224], [[sym("nop")]]), ev_tu),
            "does not match its machine shape"
        ],
        [
            "a64-csp-neg-air-rt-b-error-as-trap-user",
            None,
            xav_a64_csp_v2("xfn_cspt", 5, ab, cs(xav_a64_csp_t_ev(ab), [[sym("calls"), [24, [sym("rt"), sym("trap-user")], 0]]])),
            "does not match its machine shape"
        ],
        [
            "a64-csp-neg-div-trap-as-call",
            None,
            xav_a64_csp_v2("xfn_cspt", 0, dv, cs(ev_dv, [[sym("calls"), [16, [sym("call"), "rt_div_zero"], 1], [21, [sym("rt"), sym("trap")], 0]]])),
            "does not match its machine shape"
        ],
        [
            "a64-csp-neg-div-trap-as-trap-user",
            None,
            xav_a64_csp_v2("xfn_cspt", 0, dv, cs(ev_dv, [[sym("calls"), [16, [sym("rt"), sym("trap-user")], 0], [21, [sym("rt"), sym("trap")], 0]]])),
            "does not match its machine shape"
        ],
        [
            "a64-csp-neg-sp-bit",
            None,
            xav_a64_csp_v2("xfn_cspt", 5, ab, cs(xav_a64_csp_t_ev(ab), [[sym("calls"), [24, [sym("call"), "rt_b_error"], 0]]])),
            "recorded safepoint bit"
        ],
        [
            "a64-csp-neg-dup-call",
            None,
            xav_a64_csp_v2("xfn_cspt", 5, ab, cs(xav_a64_csp_t_ev(ab), [[sym("calls"), [24, [sym("call"), "rt_b_error"], 1], [24, [sym("call"), "rt_b_error"], 1]]])),
            "duplicate call record"
        ]
    ]

# Build an unprivileged AIR-bound AArch64 MIR dump with one function `fname` and instruction list `insts`.
# local
def xav_a64_l2_air_dump(fname: str, insts: list[Any]) -> list[Any]:
    return [
        sym("xa-air-a64-mir-dump-v2"),
        "l2-neg",
        None,
        [
            sym("air-module"),
            sym("m"),
            [
                sym("func"),
                string_to_symbol(fname),
                [[sym("a"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [sym("block"), sym("b0"), [[sym("a"), sym("val")]], [sym("ret"), sym("a")]]
            ]
        ],
        [[fname, 0, 16, True, insts, None, [sym("ev"), 1]]]
    ]

# L2-Opus (privileged D4a/system opcodes in unprivileged AArch64 AIR-bound MIR) and L1-Opus (large rt_alloc > 32768 B).
# local
def xav_a64_neg_l2_cases() -> list[Any]:
    return [
        [
            "l2-neg-a64-unpriv-air-msr",
            None,
            xav_a64_l2_air_dump("xfn_a64l2_1", [[sym("lbl"), "xfn_a64l2_1"], [sym("msr-sysreg"), 0, 24345], [sym("movz"), 0, 7, 0], [sym("ret")]]),
            "xfn_a64l2_1@1: forbidden privileged/system instruction in unprivileged AIR-bound MIR: msr-sysreg"
        ],
        [
            "l2-neg-a64-unpriv-air-dc-ivac",
            None,
            xav_a64_l2_air_dump("xfn_a64l2_2", [[sym("lbl"), "xfn_a64l2_2"], [sym("dc-ivac"), 0], [sym("movz"), 0, 7, 0], [sym("ret")]]),
            "xfn_a64l2_2@1: forbidden privileged/system instruction in unprivileged AIR-bound MIR: dc-ivac"
        ],
        [
            "l2-neg-a64-unpriv-air-wfi-dead",
            None,
            xav_a64_l2_air_dump("xfn_a64l2_3", [[sym("lbl"), "xfn_a64l2_3"], [sym("movz"), 0, 7, 0], [sym("ret")], [sym("wfi")]]),
            "xfn_a64l2_3@3: forbidden privileged/system instruction in unprivileged AIR-bound MIR: wfi"
        ],
        [
            "l1-neg-a64-x27-large-rt-alloc",
            None,
            xav_a64_csp_t_dump("xfn_a64l1_1", 0, [
                [sym("lbl"), "xfn_a64l1_1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 16],
                [sym("movz"), 0, 16, 1],
                [sym("bl"), "rt_alloc"],
                [sym("add-i"), 27, 0, 8],
                [sym("movz"), 0, 7, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "xfn_a64l1_1@6: unaligned or unchecked batch bump on x27 after rt_alloc"
        ],
        [
            "a64-neg-x27-unbounded-add-r",
            None,
            xav_a64_csp_t_dump("xfn_x27_n1", 0, [
                [sym("lbl"), "xfn_x27_n1"],
                [sym("add-r"), 16, 27, 0],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Lslow"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Lslow"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_n1@4: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-neg-const-add-r",
            None,
            xav_a64_csp_t_dump("xfn_x27_n2", 0, [
                [sym("lbl"), "xfn_x27_n2"],
                [sym("movn"), 1, 7, 0],
                [sym("add-r"), 16, 27, 1],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Lslow"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Lslow"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_n2@5: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-unaligned-add-i",
            None,
            xav_a64_csp_t_dump("xfn_x27_n3", 0, [
                [sym("lbl"), "xfn_x27_n3"],
                [sym("add-i"), 16, 27, 3],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Lslow"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Lslow"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_n3@4: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-bounded-unaligned-add-r",
            None,
            xav_a64_csp_t_dump("xfn_x27_n4", 0, [
                [sym("lbl"), "xfn_x27_n4"],
                [sym("movz"), 16, 8192, 1],
                [sym("cmp-r"), 0, 16],
                [sym("bcond"), "hi", ".Lslow"],
                [sym("add-r"), 16, 27, 0],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Lslow"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Lslow"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_n4@7: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-stale-hp-pre-across-call",
            None,
            xav_a64_csp_t_dump("xfn_x27_n6", 0, [
                [sym("lbl"), "xfn_x27_n6"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("stp-off"), 19, 20, 31, 0],
                [sym("add-i"), 19, 27, 16],
                [sym("movz"), 0, 16, 0],
                [sym("bl"), "rt_alloc"],
                [sym("cmp-r"), 19, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 19],
                [sym("lbl"), ".Ls"],
                [sym("ldp-off"), 19, 20, 31, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("movz"), 0, 7, 0],
                [sym("ret")]
            ]),
            "xfn_x27_n6@10: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-stale-dyn-hp-pre-across-call",
            None,
            xav_a64_csp_t_dump("xfn_x27_n7", 0, [
                [sym("lbl"), "xfn_x27_n7"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("stp-off"), 19, 20, 31, 0],
                [sym("movz"), 16, 64, 0],
                [sym("cmp-r"), 0, 16],
                [sym("bcond"), "hi", ".Ls"],
                [sym("and-bm"), 0, 0, 61, 60],
                [sym("add-r"), 19, 27, 0],
                [sym("movz"), 0, 16, 0],
                [sym("bl"), "rt_alloc"],
                [sym("cmp-r"), 19, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 19],
                [sym("lbl"), ".Ls"],
                [sym("ldp-off"), 19, 20, 31, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("movz"), 0, 7, 0],
                [sym("ret")]
            ]),
            "xfn_x27_n7@14: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-stale-hp-cand-across-call",
            None,
            xav_a64_csp_t_dump("xfn_x27_n8", 0, [
                [sym("lbl"), "xfn_x27_n8"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("stp-off"), 19, 20, 31, 0],
                [sym("add-i"), 19, 27, 16],
                [sym("cmp-r"), 19, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("movz"), 0, 16, 0],
                [sym("bl"), "rt_alloc"],
                [sym("mov-rr"), 27, 19],
                [sym("lbl"), ".Ls"],
                [sym("ldp-off"), 19, 20, 31, 0],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("movz"), 0, 7, 0],
                [sym("ret")]
            ]),
            "xfn_x27_n8@10: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-aligned-unbounded-add-r",
            None,
            xav_a64_csp_t_dump("xfn_x27_n5", 0, [
                [sym("lbl"), "xfn_x27_n5"],
                [sym("and-bm"), 0, 0, 61, 60],
                [sym("add-r"), 16, 27, 0],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Lslow"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Lslow"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_n5@5: corrupted heap pointer x27"
        ],
        [
            "t2-neg-a64-raw-mv-stur-tc216",
            None,
            [
                sym("xa-air-a64-mir-dump-v2"),
                "a64-t2",
                None,
                [
                    sym("air-module"),
                    "m",
                    [
                        sym("func"),
                        "f_rmv",
                        [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), [sym("conv"), sym("raw-mv")]],
                        [
                            sym("block"),
                            sym("entry"),
                            [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                            [sym("ret"), sym("x"), sym("y")]
                        ]
                    ]
                ],
                [
                    [
                        "xfn_f_rmv",
                        0,
                        16,
                        None,
                        [[sym("lbl"), "xfn_f_rmv"], [sym("stur-x"), 31, 28, 216], [sym("ret")]],
                        None,
                        [
                            sym("ev"),
                            1,
                            [
                                sym("csp-v1"),
                                0,
                                -1,
                                [sym("imap"), [sym("fn"), "f_rmv"], [0, 0, sym("main"), 1, 3]],
                                [sym("def"), ["x", [[sym("main"), -2, 0]], "x0"], ["y", [[sym("main"), -2, 0]], "x1"]],
                                [sym("use")],
                                [sym("calls")]
                            ],
                            [sym("air-fn"), "f_rmv"],
                            [
                                sym("tier2-v1"),
                                [
                                    sym("sig"),
                                    [sym("params"), sym("val"), sym("val")],
                                    [sym("rets"), sym("val"), sym("val")],
                                    [sym("raw-mv")]
                                ],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "xfn_f_rmv@1: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)"
        ]
    ]

# Pin fixtures for AArch64 x27 bump bounds/alignment/merge, raw-mv TC with call, and non-x28 TC copy stores.
# local
def xav_a64_neg_x27_pin_cases() -> list[Any]:
    return [
        [
            "a64-neg-x27-cmp-r-signed-gt",
            None,
            xav_a64_csp_t_dump("xfn_x27_c04", 0, [
                [sym("lbl"), "xfn_x27_c04"],
                [sym("movz"), 16, 64, 0],
                [sym("cmp-r"), 0, 16],
                [sym("bcond"), "gt", ".Ls"],
                [sym("and-bm"), 0, 0, 61, 60],
                [sym("add-r"), 16, 27, 0],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Ls"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_c04@8: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-cmp-r-1g-hi",
            None,
            xav_a64_csp_t_dump("xfn_x27_h02", 0, [
                [sym("lbl"), "xfn_x27_h02"],
                [sym("movz"), 16, 16384, 1],
                [sym("cmp-r"), 0, 16],
                [sym("bcond"), "hi", ".Ls"],
                [sym("and-bm"), 0, 0, 61, 60],
                [sym("add-r"), 16, 27, 0],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Ls"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_h02@8: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-cmp-r-flag-collision",
            None,
            xav_a64_csp_t_dump("xfn_x27_c02", 0, [
                [sym("lbl"), "xfn_x27_c02"],
                [sym("movz"), 16, 4, 0],
                [sym("movk"), 16, 32768, 1],
                [sym("cmp-r"), 0, 16],
                [sym("bcond"), "hi", ".Ls"],
                [sym("and-bm"), 0, 0, 61, 60],
                [sym("add-r"), 16, 27, 0],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Ls"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_c02@9: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-const-unaligned-add-r",
            None,
            xav_a64_csp_t_dump("xfn_x27_h04", 0, [
                [sym("lbl"), "xfn_x27_h04"],
                [sym("movz"), 1, 12, 0],
                [sym("add-r"), 16, 27, 1],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Ls"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_h04@5: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-chain-unaligned-step",
            None,
            xav_a64_csp_t_dump("xfn_x27_h10", 0, [
                [sym("lbl"), "xfn_x27_h10"],
                [sym("add-i"), 16, 27, 8],
                [sym("add-i"), 17, 16, 7],
                [sym("cmp-r"), 17, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 17],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Ls"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_h10@5: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-aligned-plus-add-i4",
            None,
            xav_a64_csp_t_dump("xfn_x27_h12", 0, [
                [sym("lbl"), "xfn_x27_h12"],
                [sym("movz"), 16, 64, 0],
                [sym("and-bm"), 0, 0, 61, 60],
                [sym("add-i"), 0, 0, 4],
                [sym("cmp-r"), 0, 16],
                [sym("bcond"), "hi", ".Ls"],
                [sym("add-r"), 16, 27, 0],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Ls"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_h12@9: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-ubfm-lsl2",
            None,
            xav_a64_csp_t_dump("xfn_x27_h14", 0, [
                [sym("lbl"), "xfn_x27_h14"],
                [sym("movz"), 16, 64, 0],
                [sym("cmp-r"), 0, 16],
                [sym("bcond"), "hi", ".Ls"],
                [sym("ubfm"), 0, 0, 62, 61],
                [sym("add-r"), 16, 27, 0],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Ls"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_h14@8: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-movrr-unaligned",
            None,
            xav_a64_csp_t_dump("xfn_x27_h15", 0, [
                [sym("lbl"), "xfn_x27_h15"],
                [sym("add-i"), 17, 27, 8],
                [sym("mov-rr"), 1, 0],
                [sym("movz"), 16, 64, 0],
                [sym("cmp-r"), 1, 16],
                [sym("bcond"), "hi", ".Ls"],
                [sym("add-r"), 16, 27, 1],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Ls"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_h15@9: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-andbm-lowmask",
            None,
            xav_a64_csp_t_dump("xfn_x27_h16", 0, [
                [sym("lbl"), "xfn_x27_h16"],
                [sym("add-i"), 17, 27, 8],
                [sym("and-bm"), 0, 0, 0, 5],
                [sym("add-r"), 16, 27, 0],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Ls"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_h16@6: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-aligned-then-ldrb",
            None,
            xav_a64_csp_t_dump("xfn_x27_h17", 0, [
                [sym("lbl"), "xfn_x27_h17"],
                [sym("add-i"), 17, 27, 8],
                [sym("and-bm"), 0, 0, 61, 60],
                [sym("ldr-b"), 0, 1, 0],
                [sym("add-r"), 16, 27, 0],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Ls"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_h17@7: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-merge-nonempty-align",
            None,
            xav_a64_csp_t_dump("xfn_x27_h18", 0, [
                [sym("lbl"), "xfn_x27_h18"],
                [sym("add-i"), 17, 27, 8],
                [sym("and-bm"), 1, 1, 61, 60],
                [sym("movz"), 16, 64, 0],
                [sym("cmp-r"), 0, 16],
                [sym("bcond"), "hi", ".Ls"],
                [sym("cbz"), 2, ".Lj"],
                [sym("and-bm"), 0, 0, 61, 60],
                [sym("lbl"), ".Lj"],
                [sym("add-r"), 16, 27, 0],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Ls"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_h18@12: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-merge-left-delta",
            None,
            xav_a64_csp_t_dump("xfn_x27_h19", 0, [
                [sym("lbl"), "xfn_x27_h19"],
                [sym("cbz"), 2, ".La"],
                [sym("add-i"), 16, 27, 8],
                [sym("b"), ".Lj"],
                [sym("lbl"), ".La"],
                [sym("add-i"), 17, 27, 8],
                [sym("sub-i"), 16, 27, 64],
                [sym("lbl"), ".Lj"],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Ls"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_h19@10: corrupted heap pointer x27"
        ],
        [
            "a64-neg-x27-merge-right-delta",
            None,
            xav_a64_csp_t_dump("xfn_x27_h19b", 0, [
                [sym("lbl"), "xfn_x27_h19b"],
                [sym("cbz"), 2, ".La"],
                [sym("add-i"), 17, 27, 8],
                [sym("sub-i"), 16, 27, 64],
                [sym("b"), ".Lj"],
                [sym("lbl"), ".La"],
                [sym("add-i"), 16, 27, 8],
                [sym("lbl"), ".Lj"],
                [sym("cmp-r"), 16, 26],
                [sym("bcond"), "hi", ".Ls"],
                [sym("mov-rr"), 27, 16],
                [sym("movz"), 0, 0, 0],
                [sym("ret")],
                [sym("lbl"), ".Ls"],
                [sym("movz"), 0, 0, 0],
                [sym("ret")]
            ]),
            "xfn_x27_h19b@10: corrupted heap pointer x27"
        ],
        [
            "t2-neg-a64-raw-mv-xzr216-with-call",
            None,
            [
                sym("xa-air-a64-mir-dump-v2"),
                "a64-t2",
                None,
                [
                    sym("air-module"),
                    "m",
                    [
                        sym("func"),
                        "f_rmv2",
                        [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), [sym("conv"), sym("raw-mv")]],
                        [
                            sym("block"),
                            sym("entry"),
                            [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                            [sym("ret"), sym("x"), sym("y")]
                        ]
                    ]
                ],
                [
                    [
                        "xfn_f_rmv2",
                        0,
                        16,
                        None,
                        [
                            [sym("lbl"), "xfn_f_rmv2"],
                            [sym("stp-pre"), 29, 30, 31, -2],
                            [sym("mov-rr"), 29, 31],
                            [sym("sub-i"), 31, 31, 16],
                            [sym("stur-x"), 31, 28, 216],
                            [sym("movz"), 0, 16, 0],
                            [sym("bl"), "rt_alloc"],
                            [sym("movz"), 0, 7, 0],
                            [sym("movz"), 1, 7, 0],
                            [sym("add-i"), 31, 31, 16],
                            [sym("ldp-post"), 29, 30, 31, 2],
                            [sym("ret")]
                        ],
                        None,
                        [
                            sym("ev"),
                            1,
                            [
                                sym("csp-v1"),
                                0,
                                -1,
                                [sym("imap"), [sym("fn"), "f_rmv2"], [0, 0, sym("main"), 1, 12]],
                                [sym("def"), ["x", [[sym("main"), -2, 0]], "x0"], ["y", [[sym("main"), -2, 0]], "x1"]],
                                [sym("use")],
                                [sym("calls"), [6, [sym("rt"), sym("alloc")], 1]]
                            ],
                            [sym("air-fn"), "f_rmv2"],
                            [
                                sym("tier2-v1"),
                                [
                                    sym("sig"),
                                    [sym("params"), sym("val"), sym("val")],
                                    [sym("rets"), sym("val"), sym("val")],
                                    [sym("raw-mv")]
                                ],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "xfn_f_rmv2@4: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)"
        ],
        [
            "t2-neg-a64-raw-mv-tc232-copy",
            None,
            [
                sym("xa-air-a64-mir-dump-v2"),
                "a64-t2",
                None,
                [
                    sym("air-module"),
                    "m",
                    [
                        sym("func"),
                        "f_rmv3",
                        [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), [sym("conv"), sym("raw-mv")]],
                        [
                            sym("block"),
                            sym("entry"),
                            [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                            [sym("ret"), sym("x"), sym("y")]
                        ]
                    ]
                ],
                [
                    [
                        "xfn_f_rmv3",
                        0,
                        16,
                        None,
                        [[sym("lbl"), "xfn_f_rmv3"], [sym("add-i"), 5, 28, 232], [sym("stur-x"), 31, 5, 0], [sym("ret")]],
                        None,
                        [
                            sym("ev"),
                            1,
                            [
                                sym("csp-v1"),
                                0,
                                -1,
                                [sym("imap"), [sym("fn"), "f_rmv3"], [0, 0, sym("main"), 1, 4]],
                                [sym("def"), ["x", [[sym("main"), -2, 0]], "x0"], ["y", [[sym("main"), -2, 0]], "x1"]],
                                [sym("use")],
                                [sym("calls")]
                            ],
                            [sym("air-fn"), "f_rmv3"],
                            [
                                sym("tier2-v1"),
                                [
                                    sym("sig"),
                                    [sym("params"), sym("val"), sym("val")],
                                    [sym("rets"), sym("val"), sym("val")],
                                    [sym("raw-mv")]
                                ],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "xfn_f_rmv3@2: raw-mv function must not write TC mv-count/mv-marker/mv-roots through non-x28 TC copy [x28 + 232]"
        ],
        [
            "t2-neg-a64-raw-mv-tc240-strx-copy",
            None,
            [
                sym("xa-air-a64-mir-dump-v2"),
                "a64-t2",
                None,
                [
                    sym("air-module"),
                    "m",
                    [
                        sym("func"),
                        "f_rmv4",
                        [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                        sym("->"),
                        [sym("val"), sym("val")],
                        [sym("attrs"), [sym("conv"), sym("raw-mv")]],
                        [
                            sym("block"),
                            sym("entry"),
                            [[sym("x"), sym("val")], [sym("y"), sym("val")]],
                            [sym("ret"), sym("x"), sym("y")]
                        ]
                    ]
                ],
                [
                    [
                        "xfn_f_rmv4",
                        0,
                        16,
                        None,
                        [[sym("lbl"), "xfn_f_rmv4"], [sym("add-i"), 5, 28, 8], [sym("str-x"), 0, 5, 240], [sym("ret")]],
                        None,
                        [
                            sym("ev"),
                            1,
                            [
                                sym("csp-v1"),
                                0,
                                -1,
                                [sym("imap"), [sym("fn"), "f_rmv4"], [0, 0, sym("main"), 1, 4]],
                                [sym("def"), ["x", [[sym("main"), -2, 0]], "x0"], ["y", [[sym("main"), -2, 0]], "x1"]],
                                [sym("use")],
                                [sym("calls")]
                            ],
                            [sym("air-fn"), "f_rmv4"],
                            [
                                sym("tier2-v1"),
                                [
                                    sym("sig"),
                                    [sym("params"), sym("val"), sym("val")],
                                    [sym("rets"), sym("val"), sym("val")],
                                    [sym("raw-mv")]
                                ],
                                [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                                0,
                                0,
                                [sym("entry-copy"), 0, 0],
                                [sym("calls")]
                            ]
                        ]
                    ]
                ]
            ],
            "xfn_f_rmv4@2: raw-mv function must not write TC mv-count/mv-marker/mv-roots through non-x28 TC copy [x28 + 248]"
        ]
    ]

# Helper building a `-v1` AArch64 MIR dump with explicit `ngc` so `xav-a64-gc-r14-verify-mod` is exercised directly.
# local
def xav_a64_r14_v1(fname: str, ngc: int, insts: list[Any]) -> list[Any]:
    return [sym("xa-air-a64-mir-dump"), "a64-test", None, None, [[fname, ngc, 64, True, insts]]]

# P9-2 AArch64 GC-root value-kind R1-R4 negative fault-injection fixtures (13 cases covering R1, R2, R3, R4).
# local
def xav_a64_neg_gc_r14_cases() -> list[Any]:
    return [
        [
            "a64-r14-neg-r1-uninit-slot",
            None,
            xav_a64_csp_t_dump("xfn_r14n1", 2, [
                [sym("lbl"), "xfn_r14n1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r1-raw-alu-slot",
            None,
            xav_a64_csp_t_dump("xfn_r14n2", 2, [
                [sym("lbl"), "xfn_r14n2"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("add-i"), 1, 0, 1],
                [sym("stur-x"), 1, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r1-raw-x19",
            None,
            xav_a64_csp_t_dump("xfn_r14n3", 2, [
                [sym("lbl"), "xfn_r14n3"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("sbfm"), 19, 0, 3, 63],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r14-neg-r1-fmov-x20",
            None,
            xav_a64_csp_t_dump("xfn_r14n4", 2, [
                [sym("lbl"), "xfn_r14n4"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 20, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("fmov-xd"), 20, 0],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 20, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x20"
        ],
        [
            "a64-r14-neg-r1-raw-stack-smuggle",
            None,
            xav_a64_csp_t_dump("xfn_r14n5", 2, [
                [sym("lbl"), "xfn_r14n5"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 48],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("add-i"), 1, 0, 1],
                [sym("stur-x"), 1, 29, -32],
                [sym("ldur-x"), 2, 29, -32],
                [sym("stur-x"), 2, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r3-post-call-scratch",
            None,
            xav_a64_csp_t_dump("xfn_r14n6", 2, [
                [sym("lbl"), "xfn_r14n6"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("stur-x"), 1, 29, -24],
                [sym("movz"), 1, 7, 0],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r2-fp-in-gc-slot",
            None,
            xav_a64_r14_v1("xfn_r14n7", 2, [
                [sym("lbl"), "xfn_r14n7"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("str-d"), 0, 31, 8],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R2 violation: unboxed float/narrow write"
        ],
        [
            "a64-r14-neg-r2-simd-in-gc-slot",
            None,
            xav_a64_r14_v1("xfn_r14n8", 3, [
                [sym("lbl"), "xfn_r14n8"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 48],
                [sym("movz"), 16, 3, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stp-off"), 16, 16, 29, -4],
                [sym("str-q"), 0, 31, 16],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R2 violation: unboxed SIMD write"
        ],
        [
            "a64-r14-neg-r2-narrow-in-gc-slot",
            None,
            xav_a64_r14_v1("xfn_r14n9", 2, [
                [sym("lbl"), "xfn_r14n9"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("str-w"), 0, 31, 8],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R2 violation: unboxed float/narrow write"
        ],
        [
            "a64-r14-neg-r3-corrupt-hdr",
            None,
            xav_a64_r14_v1("xfn_r14n10", 2, [
                [sym("lbl"), "xfn_r14n10"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("str-x"), 0, 31, 24],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R3/R4 violation: non-constant or invalid GC frame header"
        ],
        [
            "a64-r14-neg-r4-missing-hdr",
            None,
            xav_a64_r14_v1("xfn_r14n11", 2, [
                [sym("lbl"), "xfn_r14n11"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("bl"), "rt_b_cons"],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R4 violation: GC-capable call rt_b_cons without counted frame header"
        ],
        [
            "a64-r14-neg-r4-hdr-too-small",
            None,
            xav_a64_r14_v1("xfn_r14n12", 3, [
                [sym("lbl"), "xfn_r14n12"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 48],
                [sym("movz"), 16, 1, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R4 violation: GC frame header count N=1 < required 3"
        ],
        [
            "a64-r14-neg-r4-csroot-in-raw",
            None,
            xav_a64_r14_v1("xfn_r14n13", 2, [
                [sym("lbl"), "xfn_r14n13"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 48],
                [sym("movz"), 16, 2, 0],
                [sym("stur-x"), 16, 29, -8],
                [sym("movz"), 16, 7, 0],
                [sym("stp-off"), 16, 16, 29, -3],
                [sym("stur-x"), 19, 29, -32],
                [sym("mov-rr"), 19, 0],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -32],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R4 violation: modified callee-saved GC root reg x19 not saved in counted GC slot"
        ],
        [
            "a64-r14-neg-r1-unguarded-param-add",
            None,
            xav_a64_r14_v1("xfn_r14n14", 2, [
                [sym("lbl"), "xfn_r14n14"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("add-r"), 1, 0, 0],
                [sym("stur-x"), 1, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r1-unrelated-cbz-tst",
            None,
            xav_a64_r14_v1("xfn_r14n15", 2, [
                [sym("lbl"), "xfn_r14n15"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("movz"), 8, 1, 0],
                [sym("movz"), 1, 0, 0],
                [sym("tst-bm"), 8, 0, 2],
                [sym("cbz"), 1, ".Ltaken"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")],
                [sym("lbl"), ".Ltaken"],
                [sym("stur-x"), 8, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r2-unaligned-stur-gc",
            None,
            xav_a64_r14_v1("xfn_r14n16", 3, [
                [sym("lbl"), "xfn_r14n16"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 48],
                [sym("movz"), 16, 3, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stp-off"), 16, 16, 29, -4],
                [sym("movz"), 8, 1, 0],
                [sym("stur-x"), 8, 29, -31],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R2/R3 violation: unaligned store (stur-x) overlaps GC-root or header slots"
        ],
        [
            "a64-r14-neg-r4-uncounted-csroot",
            None,
            xav_a64_r14_v1("xfn_r14n17", 0, [
                [sym("lbl"), "xfn_r14n17"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("stur-x"), 19, 29, -16],
                [sym("mov-rr"), 19, 0],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R4 violation: modified callee-saved GC root reg x19 not saved in counted GC slot"
        ],
        [
            "a64-r14-neg-r2-movrr-fp-alias",
            None,
            xav_a64_r14_v1("xfn_r14n18", 2, [
                [sym("lbl"), "xfn_r14n18"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("mov-rr"), 8, 29],
                [sym("stur-d"), 0, 8, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R2 violation: unboxed float/narrow write"
        ]
    ]

# Extra P9-2 R1-R4 negative fixtures pinning strict pfix closure on ubfm/lslv/madd/and-r-lsl & killed mod-8 aliases.
# local
def xav_a64_neg_gc_r14_cases_b() -> list[Any]:
    return [
        [
            "a64-r14-neg-r1-copied-fp-alias-kill",
            None,
            xav_a64_csp_t_dump("xfn_r14n5b", 2, [
                [sym("lbl"), "xfn_r14n5b"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("stur-x"), 0, 29, -24],
                [sym("ldur-x"), 10, 29, -24],
                [sym("mov-rr"), 11, 29],
                [sym("movz"), 12, 7, 0],
                [sym("stur-x"), 12, 11, -24],
                [sym("tst-bm"), 10, 0, 2],
                [sym("bcond"), "ne", 1],
                [sym("ldur-x"), 13, 29, -24],
                [sym("ubfm"), 13, 13, 63, 62],
                [sym("stur-x"), 13, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), 1],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r1-cmprlsl-clobbers-tst",
            None,
            xav_a64_csp_t_dump("xfn_r14n5c", 2, [
                [sym("lbl"), "xfn_r14n5c"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("ldur-x"), 10, 29, -24],
                [sym("tst-bm"), 10, 0, 2],
                [sym("movz"), 11, 0, 0],
                [sym("cmp-r-lsl"), 11, 11, 1],
                [sym("bcond"), "ne", 1],
                [sym("ldur-x"), 13, 29, -24],
                [sym("ubfm"), 13, 13, 63, 62],
                [sym("stur-x"), 13, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), 1],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r1-ubfm-lsl1-raw",
            None,
            xav_a64_r14_v1("xfn_r14n17", 2, [
                [sym("lbl"), "xfn_r14n17"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("movz"), 8, 1, 0],
                [sym("ubfm"), 8, 8, 63, 62],
                [sym("stur-x"), 8, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r1-lslv-raw",
            None,
            xav_a64_r14_v1("xfn_r14n18", 2, [
                [sym("lbl"), "xfn_r14n18"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("movz"), 8, 1, 0],
                [sym("movz"), 1, 3, 0],
                [sym("lslv"), 8, 8, 1],
                [sym("stur-x"), 8, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r1-madd-raw-acc",
            None,
            xav_a64_r14_v1("xfn_r14n19", 2, [
                [sym("lbl"), "xfn_r14n19"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("movz"), 1, 8, 0],
                [sym("movz"), 2, 3, 0],
                [sym("movz"), 8, 1, 0],
                [sym("madd"), 8, 1, 2, 8],
                [sym("stur-x"), 8, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r1-and-r-lsl-raw",
            None,
            xav_a64_r14_v1("xfn_r14n20", 2, [
                [sym("lbl"), "xfn_r14n20"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("movz"), 8, 5, 0],
                [sym("movz"), 1, 1, 0],
                [sym("and-r-lsl"), 8, 8, 1, 2],
                [sym("stur-x"), 8, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r1-mod8-alias-killed",
            None,
            xav_a64_r14_v1("xfn_r14n21", 2, [
                [sym("lbl"), "xfn_r14n21"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("add-i"), 3, 0, 32],
                [sym("movz"), 0, 0, 0],
                [sym("tst-bm"), 0, 0, 2],
                [sym("bcond"), "ne", ".Ltrap"],
                [sym("stur-x"), 3, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Ltrap"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-csp-neg-lit-i64-drop-reload",
            None,
            xav_a64_csp_lit_i64_dump("xfn_liti64_bad", 40, None),
            "differs from the machine saves"
        ],
        [
            "a64-r14-neg-air-phi-nonfix",
            None,
            xav_a64_r14_phi_dump("xfn_phin1", sym("nonfix")),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-air-phi-handler",
            None,
            xav_a64_r14_phi_dump("xfn_phin2", sym("handler")),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-air-entry-backedge",
            None,
            xav_a64_r14_phi_dump("xfn_phin3", sym("entry")),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-air-switch-nonfix",
            None,
            xav_a64_r14_phi_dump("xfn_phin4", sym("switch")),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r1-ubfiz-shift2-raw",
            None,
            xav_a64_r14_v1("xfn_r525n1", 2, [
                [sym("lbl"), "xfn_r525n1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("movz"), 8, 1, 0],
                [sym("ubfm"), 8, 8, 62, 0],
                [sym("stur-x"), 8, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r1-ubfx-61-61-raw",
            None,
            xav_a64_r14_v1("xfn_r525n2", 2, [
                [sym("lbl"), "xfn_r525n2"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("movz"), 8, 1, 0],
                [sym("ubfm"), 8, 8, 61, 61],
                [sym("stur-x"), 8, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r14-neg-r1-sbfm-clobbers-tag",
            None,
            xav_a64_r14_v1("xfn_r525n3", 2, [
                [sym("lbl"), "xfn_r525n3"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("and-bm"), 10, 2, 0, 2],
                [sym("sbfm"), 10, 3, 3, 63],
                [sym("cbnz"), 10, ".Lskip"],
                [sym("add-i"), 19, 2, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r14-neg-r1-csel-unverified-mv",
            None,
            xav_a64_r14_v1("xfn_r525n4", 2, [
                [sym("lbl"), "xfn_r525n4"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("movz"), 5, 8, 0],
                [sym("movz"), 16, 7, 0],
                [sym("csel"), 5, 5, 16, "gt"],
                [sym("add-i"), 19, 5, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r14-neg-r1-ccmp-wrong-nzcv",
            None,
            xav_a64_r14_v1("xfn_r581n1", 2, [
                [sym("lbl"), "xfn_r581n1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("mov-rr"), 19, 0],
                [sym("tst-bm"), 19, 0, 2],
                [sym("ccmp-i"), 19, 0, 0, "eq"],
                [sym("bcond"), "le", ".Lskip"],
                [sym("add-i"), 19, 19, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r14-neg-r1-ccmp-wrong-cond",
            None,
            xav_a64_r14_v1("xfn_r581n2", 2, [
                [sym("lbl"), "xfn_r581n2"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("mov-rr"), 19, 0],
                [sym("tst-bm"), 19, 0, 2],
                [sym("ccmp-i"), 19, 0, 4, "ne"],
                [sym("bcond"), "le", ".Lskip"],
                [sym("add-i"), 19, 19, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r14-neg-r1-x30-lr-fixnum-guard",
            None,
            xav_a64_r14_v1("xfn_r581n3", 2, [
                [sym("lbl"), "xfn_r581n3"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("tst-bm"), 30, 0, 2],
                [sym("bcond"), "ne", ".Lskip"],
                [sym("add-i"), 19, 30, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ]
    ]

# Negative R1-R4 GC-root fixtures for `csinc`/`csinv`: reject invalid-tag constants (8+1=9, ~8=-9), non-constant r2,
# and treating a `nil|1` `csinc` result as a fixnum (`pfix`).
# local
def xav_a64_neg_gc_csop_cases() -> list[Any]:
    return [
        [
            "a64-r14-neg-r1-csinc-bad-tag",
            None,
            xav_a64_r14_v1("xfn_csopn1", 2, [
                [sym("lbl"), "xfn_csopn1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("movz"), 5, 8, 0],
                [sym("csinc"), 19, 5, 5, "eq"],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r14-neg-r1-csinv-bad-tag",
            None,
            xav_a64_r14_v1("xfn_csopn2", 2, [
                [sym("lbl"), "xfn_csopn2"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("movz"), 5, 8, 0],
                [sym("csinv"), 19, 5, 5, "eq"],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r14-neg-r1-csinc-nonconst",
            None,
            xav_a64_r14_v1("xfn_csopn3", 2, [
                [sym("lbl"), "xfn_csopn3"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("csinc"), 19, 0, 0, "eq"],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r14-neg-r1-csinc-nil-not-pfix",
            None,
            xav_a64_r14_v1("xfn_csopn4", 2, [
                [sym("lbl"), "xfn_csopn4"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("movz"), 5, 7, 0],
                [sym("csinc"), 5, 5, 5, "eq"],
                [sym("add-i"), 19, 5, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ]
    ]

# R672 negative soundness pins for stack-alias kill, wrong `csel` cc after `tst-bm`, and non-tag0 `orr-bm` in GC slot.
# local
def xav_a64_neg_r672_cases() -> list[Any]:
    return [
        [
            "a64-r672-neg-stk-store-kills-slot-alias",
            None,
            xav_a64_r14_v1("xfn_r672n1", 2, [
                [sym("lbl"), "xfn_r672n1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("stur-x"), 0, 29, -24],
                [sym("ldur-x"), 1, 29, -24],
                [sym("movz"), 5, 5, 0],
                [sym("stur-x"), 5, 29, -24],
                [sym("tst-bm"), 1, 0, 2],
                [sym("bcond"), "ne", ".Lskip"],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r672-neg-csel-wrong-cc-raw",
            None,
            xav_a64_r14_v1("xfn_r672n2", 2, [
                [sym("lbl"), "xfn_r672n2"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("tst-bm"), 0, 0, 2],
                [sym("movz"), 2, 0, 0],
                [sym("csel"), 0, 0, 2, "ne"],
                [sym("add-i"), 19, 0, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r672-neg-orrbm-tag7-gcslot",
            None,
            xav_a64_csp_t_dump("xfn_r672n3", 2, [
                [sym("lbl"), "xfn_r672n3"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("orr-bm"), 16, 31, 0, 51],
                [sym("stur-x"), 16, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "stur-x stores the raw constant 4503599627370495 into a GC slot"
        ],
        [
            "a64-r14-neg-andbm-src-clobber",
            None,
            xav_a64_r14_v1("xfn_intp_n1", 2, [
                [sym("lbl"), "xfn_intp_n1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("and-bm"), 10, 0, 0, 2],
                [sym("mov-rr"), 0, 1],
                [sym("cbnz"), 10, ".Lskip"],
                [sym("add-i"), 19, 0, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r14-neg-cmpi-nonfixconst",
            None,
            xav_a64_r14_v1("xfn_fxc_n1", 2, [
                [sym("lbl"), "xfn_fxc_n1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("cmp-i"), 0, 7],
                [sym("bcond"), "ne", ".Lskip"],
                [sym("add-i"), 19, 0, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r14-neg-cmpi-fixconst-wrong-pol",
            None,
            xav_a64_r14_v1("xfn_fxc_n2", 2, [
                [sym("lbl"), "xfn_fxc_n2"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("cmp-i"), 0, 64],
                [sym("bcond"), "eq", ".Lskip"],
                [sym("add-i"), 19, 0, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ]
    ]

# Negative AArch64 GC-root & indirect-call fixtures for `orr-bm0`, fixnum-guarded `csel`, and static-closure `adr-lbl-add`.
# local
def xav_a64_neg_gc_bm0_csel_cases() -> list[Any]:
    return [
        [
            "a64-r14-neg-r1-orrbm0-bad-tag",
            None,
            xav_a64_r14_v1("xfn_bm0n1", 2, [
                [sym("lbl"), "xfn_bm0n1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("orr-bm0"), 19, 31, 0, 0],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r14-neg-r1-csel-wrong-cc",
            None,
            xav_a64_r14_v1("xfn_csfxn1", 2, [
                [sym("lbl"), "xfn_csfxn1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("tst-bm"), 0, 0, 2],
                [sym("csel"), 1, 31, 0, "eq"],
                [sym("add-i"), 19, 1, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r14-neg-r1-csel-untested-reg",
            None,
            xav_a64_r14_v1("xfn_csfxn2", 2, [
                [sym("lbl"), "xfn_csfxn2"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("tst-bm"), 0, 0, 2],
                [sym("csel"), 1, 31, 2, "ne"],
                [sym("add-i"), 19, 1, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-neg-adr-lbl-add-nonclo-blr",
            None,
            xav_a64_r14_v1("xfn_adrcn1", 0, [
                [sym("lbl"), "xfn_adrcn1"],
                [sym("adr-lbl-add"), 9, "xstr_1", 4],
                [sym("ldur-x"), 16, 9, 4],
                [sym("blr"), 16],
                [sym("ret")]
            ]),
            "unvalidated indirect call blr x16"
        ],
        [
            "a64-neg-adr-lbl-add-wrong-tag-blr",
            None,
            xav_a64_r14_v1("xfn_adrcn2", 0, [
                [sym("lbl"), "xfn_adrcn2"],
                [sym("adr-lbl-add"), 9, "xclo_lam_1", 2],
                [sym("ldur-x"), 16, 9, 4],
                [sym("blr"), 16],
                [sym("ret")]
            ]),
            "unvalidated indirect call blr x16"
        ]
    ]

# R703 hostile negative soundness pins for N=0 bitmask masks, SP-adj tag-test clobber, store-skipping clobber,
# quote-fixvec bounds/offset/cc/clobber attacks, and non-fixnum `raw-mv` lane across safepoint.
# local
def xav_a64_neg_r703_cases() -> list[Any]:
    return [
        [
            "a64-r703-neg-orrbm0-tag4-gcslot",
            None,
            xav_a64_r14_v1("xfn_r703n1", 2, [
                [sym("lbl"), "xfn_r703n1"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("orr-bm0"), 16, 31, 30, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r703-neg-orrbm0-es4-s1-gcslot",
            None,
            xav_a64_r14_v1("xfn_r703n2", 2, [
                [sym("lbl"), "xfn_r703n2"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("orr-bm0"), 16, 31, 1, 57],
                [sym("stur-x"), 16, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r703-neg-orrbm0-es2-gcslot",
            None,
            xav_a64_r14_v1("xfn_r703n3", 2, [
                [sym("lbl"), "xfn_r703n3"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("orr-bm0"), 16, 31, 1, 60],
                [sym("stur-x"), 16, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r703-neg-orrbm0-nonfix-src",
            None,
            xav_a64_r14_v1("xfn_r703n4", 2, [
                [sym("lbl"), "xfn_r703n4"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("orr-bm0"), 16, 0, 29, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r703-neg-sp-adj-clob-src",
            None,
            xav_a64_r14_v1("xfn_r703n5", 2, [
                [sym("lbl"), "xfn_r703n5"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("and-bm"), 12, 0, 0, 2],
                [sym("sub-i"), 31, 31, 16],
                [sym("movz"), 0, 5, 0],
                [sym("add-i"), 31, 31, 16],
                [sym("cbnz"), 12, ".Lskip"],
                [sym("add-i"), 19, 0, 8],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r703-neg-orr-movz-tstbm-mul",
            None,
            xav_a64_csp_t_dump("xfn_r703n6", 2, [
                [sym("lbl"), "xfn_r703n6"],
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 32],
                [sym("movz"), 16, 2, 0],
                [sym("stp-off"), 19, 16, 29, -2],
                [sym("movz"), 16, 7, 0],
                [sym("stur-x"), 16, 29, -24],
                [sym("orr-r"), 16, 0, 1],
                [sym("movz"), 1, 5, 0],
                [sym("tst-bm"), 16, 0, 2],
                [sym("bcond"), "ne", ".Lskip"],
                [sym("mul"), 16, 0, 1],
                [sym("stur-x"), 16, 29, -24],
                [sym("bl"), "rt_b_cons"],
                [sym("lbl"), ".Lskip"],
                [sym("ldur-x"), 19, 29, -16],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]),
            "R1 violation: raw/uninit value live in GC-root slot"
        ],
        [
            "a64-r703-neg-fxv-unchecked-add",
            None,
            xav_a64_r703_fxv_dump("xfn_r703n7", [
                [sym("movn"), 16, 7, 0],
                [sym("add-r"), 16, 0, 16],
                [sym("ldur-x"), 0, 16, 11],
                [sym("add-i"), 19, 0, 8],
                [sym("bl"), "rt_b_cons"]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r703-neg-fxv-wrong-cc",
            None,
            xav_a64_r703_fxv_dump("xfn_r703n8", [
                [sym("ldur-x"), 2, 0, 3],
                [sym("movn"), 16, 7, 0],
                [sym("cmp-r-lsl"), 16, 2, 3],
                [sym("bcond"), "cc", ".Lskip"],
                [sym("add-r"), 16, 0, 16],
                [sym("ldur-x"), 0, 16, 11],
                [sym("add-i"), 19, 0, 8],
                [sym("bl"), "rt_b_cons"]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r703-neg-fxv-wrong-off19",
            None,
            xav_a64_r703_fxv_dump("xfn_r703n9", [
                [sym("ldur-x"), 2, 0, 3],
                [sym("movz"), 16, 0, 0],
                [sym("cmp-r-lsl"), 16, 2, 3],
                [sym("bcond"), "cs", ".Lskip"],
                [sym("add-r"), 16, 0, 16],
                [sym("ldur-x"), 0, 16, 19],
                [sym("add-i"), 19, 0, 8],
                [sym("bl"), "rt_b_cons"]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r703-neg-fxv-movrr-kills-rv",
            None,
            xav_a64_r703_fxv_dump("xfn_r703n10", [
                [sym("ldur-x"), 2, 0, 3],
                [sym("mov-rr"), 0, 2],
                [sym("movz"), 16, 0, 0],
                [sym("cmp-r-lsl"), 16, 0, 3],
                [sym("bcond"), "cs", ".Lskip"],
                [sym("add-r"), 16, 0, 16],
                [sym("ldur-x"), 0, 16, 11],
                [sym("add-i"), 19, 0, 8],
                [sym("bl"), "rt_b_cons"]
            ]),
            "R1 violation: raw unboxed value in callee-saved GC root reg x19"
        ],
        [
            "a64-r703-neg-rawmv-nonfix-x23",
            None,
            xav_a64_r703_rawmv_dump("xfn_r703n11", True),
            "x23 read after a safepoint left it stale"
        ],
        [
            "a64-csp-neg-r5ub-nonfix-stale",
            None,
            xav_a64_csp_r5ub_dump("xfn_r5ub_n1", None, 8, None),
            "x24 read after a safepoint left it stale"
        ],
        [
            "a64-csp-neg-r5ub-step1-gcslot",
            None,
            xav_a64_csp_r5ub_dump("xfn_r5ub_n2", True, 1, True),
            "stores a word of unproven type"
        ],
        [
            "a64-csp-neg-c0-gcok-tag0-param",
            None,
            xav_a64_csp_c0_gcok_dump("xfn_r5ub_n3"),
            "x24 read after a safepoint left it stale"
        ],
        [
            "a64-csp-neg-andbm-gap-src-clob",
            None,
            xav_a64_csp_andbm_gap_dump("xfn_abgap_n1", True),
            "x17 read after a safepoint left it stale"
        ]
    ]

# Build an A-CSP dump testing slot-scoped constant edge-rename: `x1` holds raw `i64` `l_1` refined to `(k . 7)` while
# `x5` carries `h.const 7` for `val` param `mr`; when `bad-p`, `x5` omits `7` and only `x1` holds `7`.
# local
def xav_a64_csp_r1074_const_ren_dump(fname: str, bad_p: bool) -> list[Any]:
    return [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-r1074-cren",
        None,
        [
            sym("air-module"),
            sym("m"),
            [
                sym("func"),
                string_to_symbol(fname),
                [[sym("a"), sym("val")], [sym("x"), sym("i64")]],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("a"), sym("val")], [sym("x"), sym("i64")]],
                    [sym("="), [sym("c"), sym("b1")], [sym("l.eq"), sym("x"), [sym("i"), 7]]],
                    [sym("br"), sym("c"), sym("b1"), sym("b2")]
                ],
                [
                    sym("block"),
                    sym("b1"),
                    None,
                    [sym("="), [sym("k"), sym("val")], [sym("h.const"), [sym("i"), 7]]],
                    [sym("jump"), sym("j1"), sym("k")]
                ],
                [sym("block"), sym("b2"), None, [sym("jump"), sym("j1"), sym("a")]],
                [
                    sym("block"),
                    sym("j1"),
                    [[sym("mr"), sym("val")]],
                    [sym("attrs"), sym("cold")],
                    [
                        sym("="),
                        [sym("r"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("a")]
                    ],
                    [sym("="), [sym("sh"), sym("i64")], [sym("l.shl"), sym("x"), [sym("i"), 3]]],
                    [
                        sym("="),
                        [sym("fv"), sym("val")],
                        [sym("l.fix.word"), sym("sh")],
                        [sym("attr"), sym("tag0"), True]
                    ],
                    [sym("ret"), sym("fv")]
                ]
            ]
        ],
        [
            [
                fname,
                2,
                48,
                True,
                [
                    [sym("lbl"), fname],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 48],
                    [sym("movz"), 16, 2, 0],
                    [sym("stp-off"), 19, 16, 29, -2],
                    [sym("movz"), 16, 7, 0],
                    [sym("stur-x"), 16, 29, -24],
                    [sym("cmp-i"), 1, 7],
                    [sym("bcond"), "eq", ".Lb1"],
                    [sym("mov-rr"), 5, 0],
                    [sym("b"), ".Lj1"],
                    [sym("lbl"), ".Lb1"],
                    ([sym("movz"), 5, 0, 0] if al_truthy(bad_p) else [sym("movz"), 5, 7, 0]),
                    [sym("lbl"), ".Lj1"],
                    [sym("stur-x"), 1, 29, -32],
                    [sym("stur-x"), 5, 29, -24],
                    [sym("mov-rr"), 1, 0],
                    [sym("bl"), "rt_b_cons"],
                    [sym("ldur-x"), 1, 29, -32],
                    [sym("ldur-x"), 5, 29, -24],
                    [sym("movz"), 16, 7, 0],
                    [sym("stur-x"), 16, 29, -24],
                    [sym("ubfm"), 0, 1, 61, 60],
                    [sym("ldur-x"), 19, 29, -16],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ],
                None,
                [
                    sym("ev"),
                    1,
                    [
                        sym("csp-v1"),
                        2,
                        7,
                        [
                            sym("imap"),
                            [sym("fn"), fname],
                            [0, 0, sym("main"), 8, 8],
                            [0, 1, sym("main"), 8, 10],
                            [2, 0, sym("main"), 10, 12],
                            [1, 0, sym("main"), 12, 14],
                            [1, 1, sym("main"), 14, 14],
                            [3, 0, sym("main"), 14, 23],
                            [3, 1, sym("main"), 23, 24],
                            [3, 2, sym("main"), 24, 24],
                            [3, 3, sym("main"), 24, 28]
                        ],
                        [
                            sym("def"),
                            ["a", [[sym("main"), -2, 0]], "x0"],
                            ["x", [[sym("main"), -2, 0]], "x1"],
                            ["mr", [[sym("main"), -2, 0]], "x5"],
                            ["k", [[sym("main"), 13, 0]], "x5"],
                            ["r", [[sym("main"), 18, 0]], "x0"],
                            ["sh", [[sym("main"), 23, 0]], "x0"],
                            ["fv", [[sym("main"), -1, 0]], "=sh"]
                        ],
                        [sym("use")],
                        [sym("calls"), [18, [sym("air"), 3, 0, sym("main")], 1]],
                        [sym("site"), 18, [sym("plan"), ["x1", sym("raw"), -32], ["x5", sym("val"), -24]]]
                    ],
                    [sym("air-fn"), fname],
                    [
                        sym("tier2-v1"),
                        [sym("sig"), [sym("params"), sym("val"), sym("i64")], [sym("rets"), sym("val")], sym("legacy")],
                        [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("i64"), sym("gpr"), 1]],
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ]
        ]
    ]

# Build an A-CSP dump testing empty-range `tj`-clamped watch: `bl rt_b_cons` followed by fused `cbnz 0 ".Lret"` inside
# block 1's call range before merge label `.Lm` (also reached from block 0 skipping the call); `clob-p` clobbers `x0`.
# local
def xav_a64_csp_r1074_tj_clamp_dump(fname: str, clob_p: bool) -> list[Any]:
    body = (
        [
            [sym("lbl"), fname],
            [sym("stp-pre"), 29, 30, 31, -2],
            [sym("mov-rr"), 29, 31],
            [sym("sub-i"), 31, 31, 32],
            [sym("movz"), 16, 2, 0],
            [sym("stp-off"), 19, 16, 29, -2],
            [sym("movz"), 16, 7, 0],
            [sym("stur-x"), 16, 29, -24],
            [sym("cbnz"), 1, ".Lm"],
            [sym("mov-rr"), 1, 0],
            [sym("bl"), "rt_b_cons"],
            [sym("movz"), 0, 0, 0],
            [sym("cbnz"), 0, ".Lret"],
            [sym("lbl"), ".Lm"],
            [sym("movz"), 0, 7, 0],
            [sym("lbl"), ".Lret"],
            [sym("ldur-x"), 19, 29, -16],
            [sym("mov-rr"), 31, 29],
            [sym("ldp-post"), 29, 30, 31, 2],
            [sym("ret")]
        ]
        if al_truthy(clob_p)
        else [
            [sym("lbl"), fname],
            [sym("stp-pre"), 29, 30, 31, -2],
            [sym("mov-rr"), 29, 31],
            [sym("sub-i"), 31, 31, 32],
            [sym("movz"), 16, 2, 0],
            [sym("stp-off"), 19, 16, 29, -2],
            [sym("movz"), 16, 7, 0],
            [sym("stur-x"), 16, 29, -24],
            [sym("cbnz"), 1, ".Lm"],
            [sym("mov-rr"), 1, 0],
            [sym("bl"), "rt_b_cons"],
            [sym("cbnz"), 0, ".Lret"],
            [sym("lbl"), ".Lm"],
            [sym("movz"), 0, 7, 0],
            [sym("lbl"), ".Lret"],
            [sym("ldur-x"), 19, 29, -16],
            [sym("mov-rr"), 31, 29],
            [sym("ldp-post"), 29, 30, 31, 2],
            [sym("ret")]
        ]
    )
    me = (13 if al_truthy(clob_p) else 12)
    ee = (20 if al_truthy(clob_p) else 19)
    return [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-r1074-tj",
        None,
        [
            sym("air-module"),
            sym("m"),
            [
                sym("func"),
                string_to_symbol(fname),
                [[sym("a"), sym("val")], [sym("c"), sym("b1")]],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("a"), sym("val")], [sym("c"), sym("b1")]],
                    [sym("br"), sym("c"), sym("bm"), sym("b1")]
                ],
                [
                    sym("block"),
                    sym("b1"),
                    None,
                    [
                        sym("="),
                        [sym("r"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("a")]
                    ],
                    [sym("="), [sym("rb"), sym("i64")], [sym("l.val.bits"), sym("r")]],
                    [sym("="), [sym("rz"), sym("b1")], [sym("l.eq"), sym("rb"), [sym("i"), 0]]],
                    [sym("br"), sym("rz"), sym("bm"), sym("bret")]
                ],
                [sym("block"), sym("bret"), None, [sym("ret"), sym("r")]],
                [
                    sym("block"),
                    sym("bm"),
                    None,
                    [sym("="), [sym("z"), sym("val")], [sym("h.const"), [sym("i"), 7]]],
                    [sym("ret"), sym("z")]
                ]
            ]
        ],
        [
            [
                fname,
                2,
                32,
                True,
                body,
                None,
                [
                    sym("ev"),
                    1,
                    [
                        sym("csp-v1"),
                        2,
                        7,
                        [
                            sym("imap"),
                            [sym("fn"), fname],
                            [0, 0, sym("main"), 8, 9],
                            [1, 0, sym("main"), 9, me],
                            [1, 1, sym("main"), me, me],
                            [1, 2, sym("main"), me, me],
                            [1, 3, sym("main"), me, me],
                            [3, 0, sym("main"), me, al_wrap((me + 2))],
                            [3, 1, sym("main"), al_wrap((me + 2)), ee],
                            [2, 0, sym("main"), ee, ee]
                        ],
                        [
                            sym("def"),
                            ["a", [[sym("main"), -2, 0]], "x0"],
                            ["c", [[sym("main"), -2, 0]], "x1"],
                            ["r", [[sym("main"), 10, 0]], "x0"],
                            ["rb", [[sym("main"), -1, 0]], "=r"],
                            ["z", [[sym("main"), al_wrap((me + 1)), 0]], "x0"]
                        ],
                        [sym("use")],
                        [sym("calls"), [10, [sym("air"), 1, 0, sym("main")], 1]]
                    ],
                    [sym("air-fn"), fname],
                    [
                        sym("tier2-v1"),
                        [sym("sig"), [sym("params"), sym("val"), sym("b1")], [sym("rets"), sym("val")], sym("legacy")],
                        [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("b1"), sym("gpr"), 1]],
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ]
        ]
    ]

# Build an A-CSP negative twin of `xav-a64-csp-r1074-const-ren-dump`: when `x` is a `val` (not `i64`) saved in raw
# slot `[x29-32]` across `bl rt_b_cons`, reading `x1` after the safepoint MUST still be rejected as stale.
# local
def xav_a64_csp_r1074_const_val_neg(fname: str) -> list[Any]:
    return [
        sym("xa-air-a64-mir-dump-v2"),
        "a64-r1074-cvaln",
        None,
        [
            sym("air-module"),
            sym("m"),
            [
                sym("func"),
                string_to_symbol(fname),
                [[sym("a"), sym("val")], [sym("x"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs")],
                [
                    sym("block"),
                    sym("entry"),
                    [[sym("a"), sym("val")], [sym("x"), sym("val")]],
                    [sym("="), [sym("xb"), sym("i64")], [sym("l.val.bits"), sym("x")]],
                    [sym("="), [sym("c"), sym("b1")], [sym("l.eq"), sym("xb"), [sym("i"), 7]]],
                    [sym("br"), sym("c"), sym("b1"), sym("b2")]
                ],
                [
                    sym("block"),
                    sym("b1"),
                    None,
                    [sym("="), [sym("k"), sym("val")], [sym("h.const"), [sym("i"), 7]]],
                    [sym("jump"), sym("j1"), sym("k")]
                ],
                [sym("block"), sym("b2"), None, [sym("jump"), sym("j1"), sym("a")]],
                [
                    sym("block"),
                    sym("j1"),
                    [[sym("mr"), sym("val")]],
                    [sym("attrs"), sym("cold")],
                    [
                        sym("="),
                        [sym("r"), sym("val")],
                        [sym("call.rt"), [sym("sym"), sym("rt_b_cons")], sym("a"), sym("a")]
                    ],
                    [sym("ret"), sym("x")]
                ]
            ]
        ],
        [
            [
                fname,
                2,
                48,
                True,
                [
                    [sym("lbl"), fname],
                    [sym("stp-pre"), 29, 30, 31, -2],
                    [sym("mov-rr"), 29, 31],
                    [sym("sub-i"), 31, 31, 48],
                    [sym("movz"), 16, 2, 0],
                    [sym("stp-off"), 19, 16, 29, -2],
                    [sym("movz"), 16, 7, 0],
                    [sym("stur-x"), 16, 29, -24],
                    [sym("cmp-i"), 1, 7],
                    [sym("bcond"), "eq", ".Lb1"],
                    [sym("mov-rr"), 5, 0],
                    [sym("b"), ".Lj1"],
                    [sym("lbl"), ".Lb1"],
                    [sym("movz"), 5, 7, 0],
                    [sym("lbl"), ".Lj1"],
                    [sym("stur-x"), 1, 29, -32],
                    [sym("stur-x"), 5, 29, -24],
                    [sym("mov-rr"), 1, 0],
                    [sym("bl"), "rt_b_cons"],
                    [sym("ldur-x"), 1, 29, -32],
                    [sym("ldur-x"), 5, 29, -24],
                    [sym("movz"), 16, 7, 0],
                    [sym("stur-x"), 16, 29, -24],
                    [sym("mov-rr"), 0, 1],
                    [sym("ldur-x"), 19, 29, -16],
                    [sym("mov-rr"), 31, 29],
                    [sym("ldp-post"), 29, 30, 31, 2],
                    [sym("ret")]
                ],
                None,
                [
                    sym("ev"),
                    1,
                    [
                        sym("csp-v1"),
                        2,
                        7,
                        [
                            sym("imap"),
                            [sym("fn"), fname],
                            [0, 0, sym("main"), 8, 8],
                            [0, 1, sym("main"), 8, 8],
                            [0, 2, sym("main"), 8, 10],
                            [2, 0, sym("main"), 10, 12],
                            [1, 0, sym("main"), 12, 14],
                            [1, 1, sym("main"), 14, 14],
                            [3, 0, sym("main"), 14, 23],
                            [3, 1, sym("main"), 23, 28]
                        ],
                        [
                            sym("def"),
                            ["a", [[sym("main"), -2, 0]], "x0"],
                            ["x", [[sym("main"), -2, 0]], "x1"],
                            ["xb", [[sym("main"), -1, 0]], "=x"],
                            ["mr", [[sym("main"), -2, 0]], "x5"],
                            ["k", [[sym("main"), 13, 0]], "x5"],
                            ["r", [[sym("main"), 18, 0]], "x0"]
                        ],
                        [sym("use")],
                        [sym("calls"), [18, [sym("air"), 3, 0, sym("main")], 1]],
                        [sym("site"), 18, [sym("plan"), ["x1", sym("raw"), -32], ["x5", sym("val"), -24]]]
                    ],
                    [sym("air-fn"), fname],
                    [
                        sym("tier2-v1"),
                        [sym("sig"), [sym("params"), sym("val"), sym("val")], [sym("rets"), sym("val")], sym("legacy")],
                        [sym("layout"), [0, sym("val"), sym("gpr"), 0], [1, sym("val"), sym("gpr"), 1]],
                        0,
                        0,
                        [sym("entry-copy"), 0, 0],
                        [sym("calls")]
                    ]
                ]
            ]
        ]
    ]

# Positive A-CSP fixtures for R1074 (slot-scoped constant edge-rename and empty-range `tj`-clamped watches).
# local
def xav_a64_csp_pos_r1074_cases() -> list[Any]:
    return [
        ["a64-csp-pos-r1074-const-ren-scoped", None, xav_a64_csp_r1074_const_ren_dump("xfn_r1074crp", None)],
        [
            "a64-csp-pos-r1074-empty-use-tj-clamp",
            None,
            xav_a64_csp_r1074_tj_clamp_dump("xfn_r1074tjp", None)
        ]
    ]

# Negative A-CSP fixtures for R1074 (val-in-raw-slot still stale and clobbered value before `tj`-clamped watch).
# local
def xav_a64_csp_neg_r1074_cases() -> list[Any]:
    return [
        [
            "a64-csp-neg-r1074-const-ren-val-stale",
            None,
            xav_a64_csp_r1074_const_val_neg("xfn_r1074crn"),
            "val x live across a cold safepoint is in no root register or GC slot"
        ],
        [
            "a64-csp-neg-r1074-empty-use-clob-tj",
            None,
            xav_a64_csp_r1074_tj_clamp_dump("xfn_r1074tjn", True),
            "no longer held anywhere"
        ]
    ]

# All machine-only csp-v1, P9-2 R1-R4 GC-root, and L2-Opus AIR-bound negative fixtures.
# local
def xav_a64_neg_csp_cases() -> list[Any]:
    return append(
        xav_a64_neg_csp_cases_a(),
        append(
            xav_a64_neg_csp_cases_b(),
            append(
                xav_a64_neg_csp_cases_c(),
                append(
                    xav_a64_neg_gc_r14_cases(),
                    append(
                        xav_a64_neg_gc_r14_cases_b(),
                        append(
                            xav_a64_neg_gc_csop_cases(),
                            append(
                                xav_a64_neg_r672_cases(),
                                append(
                                    xav_a64_neg_gc_bm0_csel_cases(),
                                    append(
                                        xav_a64_neg_r703_cases(),
                                        append(xav_a64_neg_l2_cases(), append(xav_a64_csp_neg_r1074_cases(), xav_a64_neg_x27_pin_cases()))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# `xs` without its first `k` elements.
# local
def xav_a64_csp_drop_n(xs: list[Any], k: int) -> list[Any]:
    if ((k <= 0) or (xs is None)):
        return xs
    else:
        return xav_a64_csp_drop_n(tail(xs), al_wrap((k - 1)))

# Cold-call kernel compiled for the real-dump csp fixtures: `val` values live across cold `call.rt` slow paths.
# local
def xav_a64_csp_real_src() -> str:
    return ("(def walk (xs k acc big)\n" + "  (if (null xs) (list acc big k)\n" + "    (let* ((s (car xs)) (b2 (+ big (* big 3))) (k2 (+ k (len s))))\n" + "      (walk (cdr xs) k2 (+ acc (len s)) (if (> b2 100000000000000000000000000000) 7 b2)))))\n" + "(def main () !io (print (walk (list \"a\" \"bb\") 0 0 4611686018427387000)) 0)\n(main)\n")

# Far-offset kernel: 48 `val` values live across a cold `rt_mul2` call, so its save slots lie below `x29 - 256`; `usemv`
# keeps two `val`s across the cold slow path of an argument and receives eight results of a branching `values` call.
# local
def xav_a64_csp_far_src() -> str:
    return ("(def big (a b) (let* (" + xav_a64_csp_far_binds(0, None) + " (s (+ b (* b 3)))) (list " + xav_a64_csp_far_uses(0, None) + " s)))\n" + "(def mv8 (a) (if (> a 5) (values a 1 2 3 4 5 6 7) (values 7 6 5 4 3 2 1 a)))\n" + "(def usemv (a b) (let* ((x (cons a b)) (y (cons b a)))\n" + "  (bind (p0 p1 p2 p3 p4 p5 p6 p7) (mv8 (+ a (* b 4611686018427387000))) (list x y p0 p7))))\n" + "(def main () !io (print (len (big 1 4611686018427387000))) (print (usemv 3 4)) 0)\n(main)\n")

# Binding text `(v0 (cons a 0)) ...` of the far-offset kernel from `i` to 47.
# local
def xav_a64_csp_far_binds(i: int, acc: list[Any]) -> str:
    if (i >= 48):
        return bytes_concat(reverse(acc))
    else:
        return xav_a64_csp_far_binds(al_wrap((i + 1)), cons((" (v" + str(i) + " (cons a " + str(i) + "))"), acc))

# Use text `v0 v1 ...` of the far-offset kernel from `i` to 47.
# local
def xav_a64_csp_far_uses(i: int, acc: list[Any]) -> str:
    if (i >= 48):
        return bytes_concat(reverse(acc))
    else:
        return xav_a64_csp_far_uses(al_wrap((i + 1)), cons((" v" + str(i)), acc))

# `(e k (REG CLASS OFF))` of the first site of `fents` with a plan entry below `x29 - 256`, or nil.
# local
def xav_a64_csp_pick_far(fents: list[Any], e: int) -> Any:
    if (fents is None):
        return None
    else:
        hit = xav_list_fold(
            (lambda acc, st: (
                acc
                if (not (acc is None))
                else (
                    lambda p:
                        (None if (p is None) else [e, nth(1, st), p])
                )(xav_list_fold(
                        (lambda a, q: (q if ((a is None) and (nth(2, q) < -256)) else a)),
                        None,
                        tail(nth(2, st))
                    ))
            )),
            None,
            xav_a64_csp_drop_n(nth(2, nth(6, head(fents))), 7)
        )
        if (hit is None):
            return xav_a64_csp_pick_far(tail(fents), al_wrap((e + 1)))
        else:
            return hit

# Far-offset real-dump cases of dump `form`: `(pos negs)`; the negatives drop the far nil scrub of one save slot and
# reload one saved register from the neighbouring slot.
# local
def xav_a64_csp_far_muts(form: list[Any], pick: list[Any]) -> list[Any]:
    e = nth(0, pick)
    k = nth(1, pick)
    ent = nth(2, pick)
    v = vec(*(nth(4, nth(e, nth(4, form)))))
    r = xav_a64_csp_rnum(nth(0, ent))
    no = al_wrap((0 - nth(2, ent)))
    ri = xav_a64_csp_find(v, al_wrap((k + 1)), 1, (lambda x: al_equal(x, [sym("sub-i"), r, 29, no])))
    sc = xav_a64_csp_find(v, al_wrap((k + 1)), 1, (lambda x: al_equal(x, [sym("sub-i"), 17, 29, no])))
    ins_f = (lambda g: xav_a64_csp_upd_ent(form, e, (lambda x: xav_a64_csp_set_nth(x, 4, g(nth(4, x))))))
    return [
        [["a64-csp-real-pos-far", None, form]],
        (
            [["a64-csp-real-far-shape", None, "far-offset kernel lacks its reload or scrub"]]
            if ((ri < 0) or (sc < 0))
            else [
                [
                    "a64-csp-real-neg-far-drop-scrub",
                    ins_f((lambda xs: xav_a64_csp_set_nth(xav_a64_csp_set_nth(xs, sc, [sym("nop")]), al_wrap((sc + 1)), [sym("nop")]))),
                    "without a nil scrub"
                ],
                [
                    "a64-csp-real-neg-far-wrong-reload",
                    ins_f((lambda xs: xav_a64_csp_set_nth(xs, ri, [sym("sub-i"), r, 29, al_wrap((no + 8))]))),
                    "differs from the machine saves"
                ]
            ]
        )
    ]

# `xs` with element `i` replaced by `x`.
# local
def xav_a64_csp_set_nth(xs: list[Any], i: int, x) -> list[Any]:
    return xav_a64_csp_set_nth_acc(xs, i, x, None)

# Tail loop of xav-a64-csp-set-nth.
# local
def xav_a64_csp_set_nth_acc(xs: list[Any], i: int, x, acc: list[Any]) -> list[Any]:
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(i, 0):
        return append(reverse(acc), cons(x, tail(xs)))
    else:
        return xav_a64_csp_set_nth_acc(tail(xs), al_wrap((i - 1)), x, cons(head(xs), acc))

# `xs` with `x` inserted before element `i`.
# local
def xav_a64_csp_ins_nth(xs: list[Any], i: int, x) -> list[Any]:
    return append(xav_a64_csp_take_n(xs, i), cons(x, xav_a64_csp_drop_n(xs, i)))

# The first `k` elements of `xs`.
# local
def xav_a64_csp_take_n(xs: list[Any], k: int) -> list[Any]:
    if ((k <= 0) or (xs is None)):
        return None
    else:
        return cons(head(xs), xav_a64_csp_take_n(tail(xs), al_wrap((k - 1))))

# Dump `form` with entry `e` transformed by `f`.
# local
def xav_a64_csp_upd_ent(form: list[Any], e: int, f: Callable[[list[Any]], list[Any]]) -> list[Any]:
    return xav_a64_csp_set_nth(form, 4, xav_a64_csp_set_nth(nth(4, form), e, f(nth(e, nth(4, form)))))

# Entry `fe` with its csp-v1 section transformed by `f`.
# local
def xav_a64_csp_upd_sec(fe: list[Any], f: Callable[[list[Any]], list[Any]]) -> list[Any]:
    ev = nth(6, fe)
    return xav_a64_csp_set_nth(fe, 6, xav_a64_csp_set_nth(ev, 2, f(nth(2, ev))))

# Index `x` shifted for an instruction inserted before index `j`.
# local
def xav_a64_csp_sh(x: Any, j: int) -> Any:
    if (al_truthy(fixnump(x)) and (x >= j)):
        return al_wrap((x + 1))
    else:
        return x

# csp-v1 section `s` with every machine index shifted for an instruction inserted before `j`.
# local
def xav_a64_csp_shift_sec(s: list[Any], j: int) -> list[Any]:
    im = nth(3, s)
    return append(
        [
            nth(0, s),
            nth(1, s),
            nth(2, s),
            cons(
                sym("imap"),
                cons(
                    nth(1, im),
                    xav_a64_csp_lmap((lambda r: [
                        nth(0, r),
                        nth(1, r),
                        nth(2, r),
                        (al_wrap((nth(3, r) + 1)) if (nth(3, r) > j) else nth(3, r)),
                        (al_wrap((nth(4, r) + 1)) if (nth(4, r) > j) else nth(4, r))
                    ]), tail(tail(im)))
                )
            ),
            cons(
                sym("def"),
                xav_a64_csp_lmap((lambda d: [
                    nth(0, d),
                    xav_a64_csp_lmap((lambda a: [nth(0, a), xav_a64_csp_sh(nth(1, a), j), nth(2, a)]), nth(1, d)),
                    nth(2, d)
                ]), tail(nth(4, s)))
            ),
            nth(5, s),
            cons(
                sym("calls"),
                xav_a64_csp_lmap((lambda r: cons(xav_a64_csp_sh(nth(0, r), j), tail(r))), tail(nth(6, s)))
            )
        ],
        xav_a64_csp_lmap((lambda x: [sym("site"), xav_a64_csp_sh(nth(1, x), j), nth(2, x)]), xav_a64_csp_drop_n(s, 7))
    )

# Entry `fe` with `ins` inserted before instruction `j` and its evidence shifted.
# local
def xav_a64_csp_insert(fe: list[Any], j: int, ins: list[Any]) -> list[Any]:
    return xav_a64_csp_upd_sec(xav_a64_csp_set_nth(fe, 4, xav_a64_csp_ins_nth(nth(4, fe), j, ins)), (lambda s: xav_a64_csp_shift_sec(s, j)))

# `(e k ent)` of the first entry with a site on an AIR-origin call whose plan holds the one `val` entry `ent` (a
# single-register save, reload and scrub), or nil.
# local
def xav_a64_csp_pick_site(fents: list[Any], e: int) -> Any:
    if (fents is None):
        return None
    else:
        s = nth(2, nth(6, head(fents)))
        calls = tail(nth(6, s))
        hit = xav_list_fold(
            (lambda acc, st: (
                acc
                if ((not (acc is None)) or (tail(nth(2, st)) is None) or pairp(tail(tail(nth(2, st)))))
                else (
                    lambda rec:
                        (
                            [e, nth(1, st), head(tail(nth(2, st)))]
                            if (pairp(rec) and al_equal(xav_a64_csp_head(nth(1, rec)), "air"))
                            else None
                        )
                )(xav_list_fold((lambda a, r: (r if al_equal(nth(0, r), nth(1, st)) else a)), None, calls))
            )),
            None,
            xav_a64_csp_drop_n(s, 7)
        )
        if (hit is None):
            return xav_a64_csp_pick_site(tail(fents), al_wrap((e + 1)))
        else:
            return hit

# Index of the first instruction of `insts` from `i` satisfying `p`, or -1 (scanning toward `step`).
# local
def xav_a64_csp_find(v: list[Any], i: int, step: int, p: Callable[[list[Any]], bool]) -> int:
    if ((i < 0) or (i >= al_len(v))):
        return -1
    elif al_truthy(p(al_at(v, i))):
        return i
    else:
        return xav_a64_csp_find(v, al_wrap((i + step)), step, p)

# `f` applied to every element of `xs`, in order.
# local
def xav_a64_csp_lmap(f: Callable[[Any], Any], xs: Any) -> list[Any]:
    return reverse(xav_list_fold((lambda acc, x: cons(f(x), acc)), None, (xs if pairp(xs) else None)))

# Register number of a plan register name ("x3" -> 3).
# local
def xav_a64_csp_rnum(s: str) -> int:
    return al_int(al_sub(s, 1, al_len(s)))

# Real-dump mutations around the site `(e k (REG CLASS OFF))` of dump `form`: `(name dump want)` cases (nil when the
# machine shape a mutation needs is absent).
# local
def xav_a64_csp_site_muts(form: list[Any], pick: list[Any]) -> list[Any]:
    e = nth(0, pick)
    k = nth(1, pick)
    ent = nth(2, pick)
    fe = nth(e, nth(4, form))
    v = vec(*(nth(4, fe)))
    r = xav_a64_csp_rnum(nth(0, ent))
    off = nth(2, ent)
    si = xav_a64_csp_find(v, al_wrap((k - 1)), -1, (lambda x: al_equal(tail(x), [r, 29, off])))
    ri = xav_a64_csp_find(v, al_wrap((k + 1)), 1, (lambda x: (
        al_equal(tail(x), [r, 29, off])
        if al_truthy(member(head(x), [sym("ldur-x"), sym("ldr-x")]))
        else None
    )))
    sc = (
        -1
        if (ri < 0)
        else xav_a64_csp_find(v, al_wrap((ri + 1)), 1, (lambda x: al_equal(tail(x), [16, 29, off])))
    )
    sec_f = (lambda f: xav_a64_csp_upd_ent(form, e, (lambda x: xav_a64_csp_upd_sec(x, f))))
    ins_f = (lambda g: xav_a64_csp_upd_ent(form, e, (lambda x: xav_a64_csp_set_nth(x, 4, g(nth(4, x))))))
    nop3 = (lambda xs: xav_a64_csp_set_nth(xav_a64_csp_set_nth(xav_a64_csp_set_nth(xs, si, [sym("nop")]), ri, [sym("nop")]), sc, [sym("nop")]))
    no_site = (lambda s: xav_list_fold(
        (lambda a, x: (
            a
            if (pairp(x) and al_equal(xav_a64_csp_head(x), "site") and al_equal(nth(1, x), k))
            else append(a, [x])
        )),
        None,
        s
    ))
    return append(
        [
            ["a64-csp-real-neg-delete-site", sec_f(no_site), "has no site record"],
            [
                "a64-csp-real-neg-sp-bit",
                sec_f((lambda s: xav_a64_csp_set_nth(s, 6, cons(
                    sym("calls"),
                    xav_a64_csp_lmap((lambda c: ([k, nth(1, c), 0] if al_equal(nth(0, c), k) else c)), tail(nth(6, s)))
                )))),
                "recorded safepoint bit"
            ],
            [
                "a64-csp-real-neg-relabel",
                sec_f((lambda s: xav_a64_csp_set_nth(s, 6, cons(
                    sym("calls"),
                    xav_a64_csp_lmap((lambda c: ([k, [sym("call"), nth(1, al_at(v, k))], 1] if al_equal(nth(0, c), k) else c)), tail(nth(6, s)))
                )))),
                "carries the backend origin"
            ],
            [
                "a64-csp-real-neg-plan-class",
                sec_f((lambda s: xav_a64_csp_lmap((lambda x: (
                    [
                        sym("site"),
                        k,
                        cons(
                            sym("plan"),
                            xav_a64_csp_lmap((lambda p: ([nth(0, p), sym("raw"), nth(2, p)] if al_equal(p, ent) else p)), tail(nth(2, x)))
                        )
                    ]
                    if (pairp(x) and al_equal(xav_a64_csp_head(x), "site") and al_equal(nth(1, x), k))
                    else x
                )), s))),
                "differs from the machine saves"
            ],
            [
                "a64-csp-real-neg-plan-delete",
                sec_f((lambda s: xav_a64_csp_lmap((lambda x: (
                    [
                        sym("site"),
                        k,
                        cons(
                            sym("plan"),
                            xav_list_fold((lambda a, p: (a if al_equal(p, ent) else append(a, [p]))), None, tail(nth(2, x)))
                        )
                    ]
                    if (pairp(x) and al_equal(xav_a64_csp_head(x), "site") and al_equal(nth(1, x), k))
                    else x
                )), s))),
                "differs from the machine saves"
            ]
        ],
        (
            None
            if ((si < 0) or (ri < 0) or (sc < 0))
            else [
                [
                    "a64-csp-real-neg-clob-into-slot",
                    xav_a64_csp_upd_ent(form, e, (lambda x: xav_a64_csp_insert(x, al_wrap((sc + 1)), [sym("stur-x"), 9, 29, off]))),
                    "a clobbered register"
                ],
                [
                    "a64-csp-real-neg-x16-across-lbl",
                    xav_a64_csp_upd_ent(form, e, (lambda x: (
                        lambda li:
                            xav_a64_csp_insert(xav_a64_csp_insert(x, al_wrap((li + 1)), [sym("mov-rr"), 16, 16]), li, [sym("movz"), 16, 9, 0])
                    )(xav_a64_csp_find(v, al_wrap((sc + 1)), 1, (lambda y: al_eq(head(y), sym("lbl"))))))),
                    "x16 read after a call clobbered it (live across the call or a label)"
                ],
                [
                    "a64-csp-real-neg-drop-scrub",
                    ins_f((lambda xs: xav_a64_csp_set_nth(xs, sc, [sym("nop")]))),
                    "without a nil scrub"
                ],
                [
                    "a64-csp-real-neg-delete-site-and-saves",
                    xav_a64_csp_upd_ent(sec_f(no_site), e, (lambda x: xav_a64_csp_set_nth(x, 4, nop3(nth(4, x))))),
                    "has no site record"
                ],
                [
                    "a64-csp-real-neg-wrong-reload-slot",
                    ins_f((lambda xs: xav_a64_csp_set_nth(xs, ri, [head(al_at(v, ri)), r, 29, al_wrap((off - 8))]))),
                    "differs from the machine saves"
                ],
                [
                    "a64-csp-real-neg-saved-reg-clobbered",
                    xav_a64_csp_upd_ent(sec_f((lambda s: xav_a64_csp_lmap((lambda x: (
                        [
                            sym("site"),
                            k,
                            cons(
                                sym("plan"),
                                xav_a64_csp_lmap((lambda p: (["x9", nth(1, p), nth(2, p)] if al_equal(p, ent) else p)), tail(nth(2, x)))
                            )
                        ]
                        if (pairp(x) and al_equal(xav_a64_csp_head(x), "site") and al_equal(nth(1, x), k))
                        else x
                    )), s))), e, (lambda x: xav_a64_csp_insert(xav_a64_csp_set_nth(x, 4, xav_a64_csp_set_nth(xav_a64_csp_set_nth(nth(4, x), si, [head(al_at(v, si)), 9, 29, off]), ri, [head(al_at(v, ri)), 9, 29, off])), al_wrap((k + 1)), [sym("movz"), 9, 0, 0]))),
                    "written between the call and its reload"
                ]
            ]
        )
    )

# The reload-before-capture mutation of the site `(e k ...)`: when `x0` is saved and the call's result is captured by
# `mov Xd, x0` before the `x0` reload, the reload and the capture swap places (the result token is lost).
# local
def xav_a64_csp_capture_mut(form: list[Any], pick: list[Any]) -> list[Any]:
    e = nth(0, pick)
    k = nth(1, pick)
    fe = nth(e, nth(4, form))
    v = vec(*(nth(4, fe)))
    site = xav_list_fold(
        (lambda a, x: (x if (pairp(x) and al_equal(xav_a64_csp_head(x), "site") and al_equal(nth(1, x), k)) else a)),
        None,
        xav_a64_csp_drop_n(nth(2, nth(6, fe)), 7)
    )
    x0 = xav_list_fold((lambda a, p: (p if al_equal(nth(0, p), "x0") else a)), None, tail(nth(2, site)))
    ri = (
        -1
        if (x0 is None)
        else xav_a64_csp_find(v, al_wrap((k + 1)), 1, (lambda x: (
            al_equal(tail(x), [0, 29, nth(2, x0)])
            if al_truthy(member(head(x), [sym("ldur-x"), sym("ldr-x")]))
            else None
        )))
    )
    ci = (
        -1
        if (ri < 0)
        else xav_a64_csp_find(v, al_wrap((k + 1)), 1, (lambda x: (al_eq(head(x), sym("mov-rr")) and al_equal(nth(2, x), 0))))
    )
    if ((ci < 0) or (ci > ri)):
        return None
    else:
        return [
            [
                "a64-csp-real-neg-reload-before-capture",
                xav_a64_csp_upd_ent(form, e, (lambda x: xav_a64_csp_set_nth(x, 4, xav_a64_csp_set_nth(xav_a64_csp_set_nth(nth(4, x), ci, al_at(v, ri)), ri, al_at(v, ci))))),
                "no longer held anywhere"
            ]
        ]

# Binding mutations of entry `e` of dump `form`: a deleted or shifted imap range, a def bound outside its range, an
# unknown AIR function, a moved call origin.
# local
def xav_a64_csp_bind_muts(form: list[Any], e: int) -> list[Any]:
    fe = nth(e, nth(4, form))
    s = nth(2, nth(6, fe))
    rs = tail(tail(nth(3, s)))
    sec_f = (lambda f: xav_a64_csp_upd_ent(form, e, (lambda x: xav_a64_csp_upd_sec(x, f))))
    ds = tail(nth(4, s))
    d0 = xav_list_fold(
        (lambda a, d: (d if ((a is None) and (not al_truthy(xav_str_starts_with_p(nth(2, d), "=")))) else a)),
        None,
        ds
    )
    ds_2 = xav_list_fold((lambda a, d: (a if al_equal(d, d0) else append(a, [d]))), None, ds)
    far = xav_list_fold(
        (lambda a, r: (r if ((a is None) and (nth(4, r) < nth(3, head(rs)))) else a)),
        None,
        reverse(rs)
    )
    return [
        [
            "a64-csp-real-neg-imap-delete",
            sec_f((lambda x: xav_a64_csp_set_nth(x, 3, cons(sym("imap"), cons(nth(1, nth(3, x)), tail(rs)))))),
            "imap"
        ],
        [
            "a64-csp-real-neg-imap-shift",
            sec_f((lambda x: (
                lambda r0:
                    xav_a64_csp_set_nth(x, 3, cons(
                        sym("imap"),
                        cons(
                            nth(1, nth(3, x)),
                            cons([nth(0, r0), nth(1, r0), nth(2, r0), nth(3, r0), al_wrap((nth(4, r0) + 1))], tail(rs))
                        )
                    ))
            )(head(rs)))),
            "imap"
        ],
        [
            "a64-csp-real-neg-imap-fn",
            sec_f((lambda x: xav_a64_csp_set_nth(x, 3, cons(sym("imap"), cons([sym("fn"), "no_such_fn"], rs))))),
            "names no AIR-L function"
        ],
        [
            "a64-csp-real-neg-def-anchor",
            sec_f((lambda x: xav_a64_csp_set_nth(x, 4, cons(
                sym("def"),
                cons(
                    [nth(0, d0), [[sym("main"), al_wrap((nth(1, head(nth(1, d0))) + 1)), 0]], nth(2, d0)],
                    tail(ds_2)
                )
            )))),
            "def"
        ]
    ]

# Kernel exercising -O2 PTW cold range traps (`rt_err_i32_rng`, `rt_err_u8_rng`) and nogc `u8-vec-u16-at` under [A-CSP].
# local
def xav_a64_csp_ptw_rng_src() -> str:
    return ("(def noinl-id ((x i64)) -> i64 (if (fx= x 999999999) (fx+ x 1) x))\n" + "(def i32-fill ((v !i32-vec) (i i64) (n i64) (b i64)) -> !i32-vec\n" + "  (if (fx>= i n) v (i32-fill (i32-vec-set v i (fx- b (fx* i 17))) (fx+ i 1) n b)))\n" + "(def u8-fill ((v !u8-vec) (i i64) (n i64) (b i64)) -> !u8-vec\n" + "  (if (fx>= i n) v (u8-fill (u8-vec-set v i (fx+ b i)) (fx+ i 1) n b)))\n" + "(def main () -> i64\n" + "  (let ((a (i32-fill (i32-vec-make 8 0) 0 8 (noinl-id 77)))\n" + "        (u (u8-fill (u8-vec-make 8 0) 0 8 (noinl-id 7))))\n" + "    (fx+ (i32-vec-ref a 0) (u8-vec-u16-at u 0))))\n" + "(main)\n")

# Kernel exercising -O2 R5-unboxed `(fix)` loop IV (`_r5ub_0` in `x24`) across a cold `rt_fbip_i32_vec_set` safepoint.
# local
def xav_a64_csp_r5ub_shift_src() -> str:
    return ("(def- shift-loop ((a !i32-vec) (ub i64) (j i64) (key i64) (ks i64)) -> !i32-vec\n" + "  (if (and (fx>= j 0) (fx> (i32-vec-ref a (fx+ ub j)) ks))\n" + "    (let ((uj (i32-vec-ref a (fx+ ub j))))\n" + "      (shift-loop (i32-vec-set a (fx+ ub (fx+ j 1)) uj) ub (fx- j 1) key ks))\n" + "    (i32-vec-set a (fx+ ub (fx+ j 1)) key)))\n" + "(def main () -> i64\n" + "  (let* (((a !i32-vec) (i32-vec-make 16 5))\n" + "         ((b !i32-vec) (shift-loop a 0 10 1 2)))\n" + "    (i32-vec-ref b 0)))\n" + "(main)\n")

# Kernel exercising back-to-back fused `l.<cmp>` + `l.select` chains reusing `x0` under [A-CSP] (`xa-be-a64-ev-anchor`).
# local
def xav_a64_csp_fused_sel_chain_src() -> str:
    return ("(def sink (ok a b) (if ok (len a) (len b)))\n" + "(def probe ((s str) (n i64)) -> i64 (if (fx= n 999999999) 0 (fx+ (len s) n)))\n" + "(def check-chain ((s str) b0 b1 b2)\n" + "  (let* ((m (if (fx>= (len s) 4) (probe s (fx- (len s) 4)) -1))\n" + "         (a8 (and (fx>= m 0) (fx= (fxand m 7) 0))))\n" + "    (sink (and b0 b1 b2 a8) (cat \"x=\" (str m)) (cat (str b0) (str b1) (str b2) (str m)))))\n" + "(def main () (check-chain \"0123456789\" t t t))\n" + "(main)\n")

# Kernel exercising an SLP-vectorized function (`has-simd = t`, `ldur-q` + `v-dup-d`) whose `f64` call result is saved
# into a callee-saved FPR via `v-mov` across a second call and used afterwards under [A-CSP].
# local
def xav_a64_csp_simd_vmov_src() -> str:
    return ("(struct Pose (x f64) (y f64) (th f64))\n" + "(def fcos-w (x)\n" + "  (if (f64> x 100.0) (fcos-w (f64- x 1.0)) (f64- 1.0 (f64* 0.5 (f64* x x)))))\n" + "(def fsin-w (x)\n" + "  (if (f64> x 100.0) (fsin-w (f64- x 1.0)) (f64- x (f64* 0.16666666666666666 (f64* x (f64* x x))))))\n" + "(def- wrap ((x f64)) -> f64 (if (f64> x 3.14) (wrap (f64- x 6.28)) x))\n" + "(def- compose ((a Pose) (b Pose)) -> Pose\n" + "  (let* ((u (wrap (Pose-th a))) (v (wrap (Pose-th b)))\n" + "         (c (fcos-w u)) (s (fsin-w u)) (x (Pose-x b)) (y (Pose-y b)))\n" + "    (make-Pose (f64+ (Pose-x a) (f64- (f64* c x) (f64* s y)))\n" + "               (f64+ (Pose-y a) (f64+ (f64* s x) (f64* c y))) (wrap (f64+ u v)))))\n" + "(def se2-compose ((a Pose) (b Pose)) -> Pose (compose a b))\n" + "(def main () -> i64\n" + "  (let* ((r1 (se2-compose (make-Pose 1.5 -2.0 0.25) (make-Pose 3.0 4.0 0.5)))\n" + "         (r2 (se2-compose r1 (make-Pose -1.0 2.5 -0.3))))\n" + "    (if (f64> (Pose-x r2) 0.0) 1 0)))\n" + "(main)\n")

# Real-dump csp fixtures: `(pos negs strict-negs)` built from compiled `-v2` dumps, or a diagnostic string.
# !caps: (!fs !exec !try)
def xav_a64_csp_real_cases(comp: str, td: str) -> Any:
    fa = xav_a64_csp_real_dump(comp, td, "a64_csp_real", xav_a64_csp_real_src(), None)
    fb = xav_a64_csp_real_dump(comp, td, "a64_csp_far", xav_a64_csp_far_src(), None)
    fc = xav_a64_csp_real_dump(comp, td, "a64_csp_ptw_rng", xav_a64_csp_ptw_rng_src(), True)
    fd = xav_a64_csp_real_dump(comp, td, "a64_csp_r5ub_shift", xav_a64_csp_r5ub_shift_src(), True)
    fe = xav_a64_csp_real_dump(comp, td, "a64_csp_fused_sel", xav_a64_csp_fused_sel_chain_src(), True)
    ff = xav_a64_csp_real_dump(comp, td, "a64_csp_simd_vmov", xav_a64_csp_simd_vmov_src(), True)
    if stringp(fa):
        return fa
    elif stringp(fb):
        return fb
    elif stringp(fc):
        return fc
    elif stringp(fd):
        return fd
    elif stringp(fe):
        return fe
    elif stringp(ff):
        return ff
    else:
        pick = xav_a64_csp_pick_site(nth(4, fa), 0)
        pfar = xav_a64_csp_pick_far(nth(4, fb), 0)
        if (pick is None):
            return "real csp dump has no val cold-safepoint site"
        elif (pfar is None):
            return "far-offset csp dump has no save slot below x29 - 256"
        else:
            far = xav_a64_csp_far_muts(fb, pfar)
            return [
                cons(
                    ["a64-csp-real-pos", None, fa],
                    cons(
                        ["a64-csp-real-ptw-rng-o2", None, fc],
                        cons(
                            ["a64-csp-real-r5ub-shift-o2", None, fd],
                            cons(
                                ["a64-csp-real-fused-sel-chain-o2", None, fe],
                                cons(["a64-csp-real-simd-vmov-o2", None, ff], nth(0, far))
                            )
                        )
                    )
                ),
                append(
                    xav_a64_csp_site_muts(fa, pick),
                    append(
                        xav_a64_csp_capture_mut(fa, pick),
                        append(xav_a64_csp_bind_muts(fa, nth(0, pick)), nth(1, far))
                    )
                ),
                [
                    [
                        "a64-csp-real-neg-v1-root",
                        cons(sym("xa-air-a64-mir-dump"), tail(xav_a64_csp_take_n(fa, 5))),
                        "requires --legacy-dump"
                    ]
                ]
            ]

# Parsed `-v2` dump form of the kernel `src` compiled under the name `nm` in `td` (`o2` selects `-O2`), or a diagnostic.
# local
# !caps: (!fs !exec !try)
def xav_a64_csp_real_dump(comp: str, td: str, nm: str, src: str, o2: bool) -> Any:
    sp = xav_path_join(td, (nm + ".aln"))
    dp = xav_path_join(td, (nm + ".a64dump"))
    _w = write_file(sp, src)
    fn = ("xa-dump-air-a64-mir-o2-to" if al_truthy(o2) else "xa-dump-air-a64-mir-to")
    ok, msg = xav_run_cmd([comp, "--call", fn, "--aln-file-arg", sp, "--arg", dp], ("dump-a64 " + nm))
    if (not al_truthy(ok)):
        return msg
    else:
        return head(parse_lisp(read_file(dp)))

# Run the real-dump csp fixtures (xav-a64-csp-real-cases) under Tier A with `--strict-binding` and without
# `--legacy-dump` (the -v1 root case): the number of cases, or the first failure.
# local
# !caps: (!fs !exec !try)
def xav_a64_csp_run_real(comp: str, td: str, rt_a: list[Any]) -> Any:
    rc = xav_a64_csp_real_cases(comp, td)
    if stringp(rc):
        return ("A64 csp real-dump fixtures: " + rc)
    else:
        okp, np, errp = xav_a64_run_pos_loop(nth(0, rc), xav_a64_csp_strict_tbls(rt_a), rt_a, 0)
        if (okp is None):
            return errp
        else:
            okn, nn, errn = xav_a64_run_neg_loop(
    xav_a64_csp_lmap((lambda c: [nth(0, c), None, nth(1, c), nth(2, c)]), append(nth(1, rc), nth(2, rc))),
    xav_a64_csp_strict_tbls(rt_a),
    rt_a,
    0
)
            if (okn is None):
                return errn
            else:
                return al_wrap((np + nn))

