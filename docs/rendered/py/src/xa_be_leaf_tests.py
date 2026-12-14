# [Alien pure view (python) | 95 fns, 0 structs | 0 effectful]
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Parse AIR module text src and return its function named fname (or the first function when fname is "").
def xa_be_leaf_st_fn(src, fname):
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        raise RuntimeError(("xa-be-leaf-st-fn: AIR parse failed: " + str(tail(pr))))
    else:
        return xa_be_leaf_st_pick(xa_air_mod_funcs(tail(pr)), fname)

def xa_be_leaf_st_pick(fs, fname):
    if (fs is None):
        raise RuntimeError(("xa-be-leaf-st-fn: no function " + fname))
    elif (al_equal(fname, "") or al_equal(str(xa_air_fn_name(head(fs))), fname)):
        return head(fs)
    else:
        return xa_be_leaf_st_pick(tail(fs), fname)

# Seeds map from an alist `((pname . tag) ...)`.
def xa_be_leaf_st_seeds(al, m):
    if (al is None):
        return m
    else:
        return xa_be_leaf_st_seeds(tail(al), map_put(m, head(head(al)), xa_be_leaf_iv_seed(tail(head(al)))))

# Development probe: analyze function fname of AIR text src under seeds alist; returns one row per block
# `(name reached decision)` followed by the AV of every key in keys.
def xa_be_leaf_st_iv_probe(src, fname, seeds, keys):
    fn = xa_be_leaf_st_fn(src, fname)
    st = xa_be_leaf_iv_analyze(fn, xa_be_leaf_st_seeds(seeds, {}))
    if al_eq(st, sym("fail")):
        return sym("fail")
    else:
        return [xa_be_leaf_st_rows(st, st.get("cfg").get("blks"), 0, None), xa_be_leaf_st_keys(st, keys, None)]

def xa_be_leaf_st_rows(st, blks, b, acc):
    if (b >= xa_air_v_nblks(blks)):
        return reverse(acc)
    else:
        return xa_be_leaf_st_rows(st, blks, al_wrap((b + 1)), cons(
            [
                xa_air_blk_name(xa_air_v_blk_at(blks, b)),
                xa_be_leaf_iv_reached_p(st, b),
                xa_be_leaf_iv_decision(st, b)
            ],
            acc
        ))

def xa_be_leaf_st_keys(st, ks, acc):
    if (ks is None):
        return reverse(acc)
    else:
        return xa_be_leaf_st_keys(st, tail(ks), cons(cons(head(ks), xa_be_leaf_iv_base(st, head(ks))), acc))

# Check each case `(name actual expected)`, raising on the first mismatch; returns the number checked.
def xa_be_leaf_st_loop(who, cases, n):
    if (cases is None):
        return n
    elif al_equal(nth(1, head(cases)), nth(2, head(cases))):
        return xa_be_leaf_st_loop(who, tail(cases), al_wrap((n + 1)))
    else:
        raise RuntimeError((who + ": case " + nth(0, head(cases)) + " got " + str(nth(1, head(cases))) + " want " + str(nth(2, head(cases)))))

# Run the unified pipeline on fixture text src (first function) for C params cps and C return cret.
def xa_be_leaf_st_unify(src, cps, cret):
    return xa_be_leaf_unify(xa_be_leaf_st_fn(src, ""), cps, cret)

# Number of `(trap "leaf_bail")` blocks of AIR function f.
def xa_be_leaf_st_nbail(f):
    return xa_be_leaf_st_nbail_b(xa_air_fn_blocks(f), 0, 0)

def xa_be_leaf_st_nbail_b(bs, i, n):
    if (i >= xa_air_v_nblks(bs)):
        return n
    else:
        return xa_be_leaf_st_nbail_b(bs, al_wrap((i + 1)), (
            al_wrap((n + 1))
            if al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(xa_air_v_blk_at(bs, i))))
            else n
        ))

# True when AIR function f contains opcode op (and, when attr is non-nil, carrying that instruction attribute).
def xa_be_leaf_st_has_op_p(f, op, attr):
    return xa_be_leaf_st_has_op_b(xa_air_fn_blocks(f), 0, op, attr)

def xa_be_leaf_st_has_op_b(bs, i, op, attr):
    if (i >= xa_air_v_nblks(bs)):
        return None
    elif al_truthy(xa_be_leaf_st_has_op_is(xa_air_blk_insts(xa_air_v_blk_at(bs, i)), 0, op, attr)):
        return True
    else:
        return xa_be_leaf_st_has_op_b(bs, al_wrap((i + 1)), op, attr)

def xa_be_leaf_st_has_op_is(is_, k, op, attr):
    if (k >= xa_air_v_ninsts(is_)):
        return None
    elif al_truthy((
        lambda x:
            (
                al_equal(str(xa_air_inst_op(x)), op) and
                (
                    al_bool((attr is None)) or
                    al_bool((not (xa_air_v_get_attr(xa_air_inst_attrs(x), attr) is None)))
                )
            )
    )(xa_air_v_inst_at(is_, k))):
        return True
    else:
        return xa_be_leaf_st_has_op_is(is_, al_wrap((k + 1)), op, attr)

# Rules of a script, in order.
def xa_be_leaf_st_rules(sc):
    return xa_be_leaf_st_rules_acc(sc, None)

def xa_be_leaf_st_rules_acc(sc, acc):
    if (sc is None):
        return reverse(acc)
    else:
        return xa_be_leaf_st_rules_acc(tail(sc), cons(str(nth(1, head(sc))), acc))

# Summary of a unified result: `(tags rets nbail)` or 'decline.
def xa_be_leaf_st_sum(r):
    if (r is None):
        return sym("decline")
    else:
        return [
            xa_be_leaf_ub_tag_list(xa_air_fn_params(nth(1, r)), nth(3, r)),
            xa_air_fn_rets(nth(1, r)),
            xa_be_leaf_st_nbail(nth(1, r))
        ]

# Fixture text with every occurrence of old replaced by new (exactly one occurrence required).
def xa_be_leaf_st_mut(src, old, new):
    k = string_find(src, old, 0)
    if ((k < 0) or (string_find(src, old, al_wrap((k + 1))) >= 0)):
        raise RuntimeError(("xa-be-leaf-st-mut: pattern not unique: " + old))
    else:
        return (al_sub(src, 0, k) + new + al_sub(src, al_wrap((k + al_len(old))), al_len(src)))

# Loop fixture: header hd with val word x from init (h.const k0), step (i 8), bound (l.lt w (i 800)), and an `i64`
# lockstep parameter q from (i 0) stepping (i 32).
def xa_be_leaf_st_loop_src(k0):
    return ("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i " + str(k0) + ")))" + " (jump hd z (i 0))) (block hd ((x val) (q i64)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 800)))" + " (br c body done)) (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2))" + " (= (q2 i64) (l.add q (i 32))) (= (qq i64) (l.add q (i 1))) (jump hd x2 q2)) (block done () (ret x))))")

# Self-tail loop into the entry block (synthetic entry edge): parameter x enters from the C call and steps by 8.
def xa_be_leaf_st_entry_loop_src():
    return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" + " (= (c b1) (l.lt w (i 800))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 8)))" + " (= (x2 val) (l.fix.word w2)) (jump entry x2)) (block done () (ret x))))")

# Decreasing counted loop: x from 800 stepping -8 while `(l.gt w 0)`.
def xa_be_leaf_st_dec_loop_src():
    return ("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 100))) (jump hd z))" + " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.gt w (i 0))) (br c body done))" + " (block body () (= (w2 i64) (l.add w (i -8))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))")

# Unmatched loop (multiplicative step): the header parameter widens to top under the budget.
def xa_be_leaf_st_mul_loop_src():
    return ("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (jump hd (i 1)))" + " (block hd ((x i64)) (= (c b1) (l.lt x (i 800))) (br c body done))" + " (block body () (= (x2 i64) (l.mul x (i 3))) (jump hd x2)) (block done () (ret n))))")

# Irreducible CFG: two blocks a/b each entered from entry and from each other.
def xa_be_leaf_st_irred_src():
    return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" + " (= (c b1) (l.eq w (i 0))) (br c a b)) (block a () (= (c2 b1) (l.eq w (i 8))) (br c2 b out))" + " (block b () (= (c3 b1) (l.eq w (i 16))) (br c3 a out)) (block out () (ret x))))")

# AV of key k at block named bn of analysis st, as `(lo hi z)`.
def xa_be_leaf_st_av(st, bn, k):
    v = xa_be_leaf_iv_at(st, xa_be_leaf_iv_bidx(st, bn), [sym("var"), k])
    return [xa_be_leaf_iv_lo(v), xa_be_leaf_iv_hi(v), xa_be_leaf_iv_z(v)]

# Analyze AIR text src with seeds alist.
def xa_be_leaf_st_an(src, seeds):
    return xa_be_leaf_iv_analyze(xa_be_leaf_st_fn(src, ""), xa_be_leaf_st_seeds(seeds, {}))

# Interval-domain unit cases.
def xa_be_leaf_st_iv_cases_a():
    two63 = 9223372036854775808
    two64 = 18446744073709551616
    top = xa_be_leaf_iv_top()
    return [
        ["4k-imm-2^63-s", xa_be_leaf_iv_lo(xa_be_leaf_iv_const(two63)), (0 - two63)],
        ["4k-imm-2^63-u", xa_be_leaf_iv_ulo(xa_be_leaf_iv_const(two63)), two63],
        [
            "4k-imm-2^64-zero-word",
            [xa_be_leaf_iv_lo(xa_be_leaf_iv_const(two64)), xa_be_leaf_iv_z(xa_be_leaf_iv_const(two64))],
            [0, True]
        ],
        [
            "4k-raw-lt-2^63-0-folds-true",
            xa_be_leaf_iv_cmp_eval("l.lt", xa_be_leaf_iv_const(two63), xa_be_leaf_iv_const(0)),
            sym("true")
        ],
        [
            "4k-ult-2^63-0-folds-false",
            xa_be_leaf_iv_cmp_eval("l.ult", xa_be_leaf_iv_const(two63), xa_be_leaf_iv_const(0)),
            sym("false")
        ],
        [
            "4h-shl-count-64-top",
            xa_be_leaf_iv_top_p(
                xa_be_leaf_iv_xfer(
                    "l.shl",
                    xa_be_leaf_iv_const(1),
                    None,
                    [sym("var"), "x"],
                    [sym("imm-i"), 64],
                    "i64"
                )
            ),
            True
        ],
        [
            "4h-shl-count-65-top",
            xa_be_leaf_iv_top_p(
                xa_be_leaf_iv_xfer(
                    "l.shl",
                    xa_be_leaf_iv_const(1),
                    None,
                    [sym("var"), "x"],
                    [sym("imm-i"), 65],
                    "i64"
                )
            ),
            True
        ],
        [
            "4h-shr-count-neg64-top",
            xa_be_leaf_iv_top_p(
                xa_be_leaf_iv_xfer(
                    "l.shr",
                    xa_be_leaf_iv_const(8),
                    None,
                    [sym("var"), "x"],
                    [sym("imm-i"), -64],
                    "i64"
                )
            ),
            True
        ],
        [
            "shl-3-low3-zero",
            xa_be_leaf_iv_z(
                xa_be_leaf_iv_xfer(
                    "l.shl",
                    xa_be_leaf_iv_const(5),
                    None,
                    [sym("var"), "x"],
                    [sym("imm-i"), 3],
                    "i64"
                )
            ),
            True
        ],
        [
            "shl-2-no-z",
            xa_be_leaf_iv_z(
                xa_be_leaf_iv_xfer(
                    "l.shl",
                    xa_be_leaf_iv_const(5),
                    None,
                    [sym("var"), "x"],
                    [sym("imm-i"), 2],
                    "i64"
                )
            ),
            None
        ],
        [
            "hconst-2^60-bigint-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_hconst([sym("imm-i"), 1152921504606846976], "val")),
            True
        ],
        ["hconst-in-range-8n", xa_be_leaf_iv_lo(xa_be_leaf_iv_hconst([sym("imm-i"), -5], "val")), -40],
        ["hconst-imm-t-sym-t", xa_be_leaf_iv_top_p(xa_be_leaf_iv_hconst([sym("imm-t")], "val")), True],
        ["hconst-nil-word-7", xa_be_leaf_iv_lo(xa_be_leaf_iv_hconst([sym("imm-nil")], "val")), 7],
        [
            "add-signed-wrap-top",
            xa_be_leaf_iv_hi(
                xa_be_leaf_iv_xfer(
                    "l.add",
                    xa_be_leaf_iv_const((two63 - 1)),
                    xa_be_leaf_iv_const(1),
                    [sym("var"), "a"],
                    [sym("var"), "b"],
                    "i64"
                )
            ),
            (two63 - 1)
        ],
        [
            "add-unsigned-exact",
            xa_be_leaf_iv_uhi(
                xa_be_leaf_iv_xfer(
                    "l.add",
                    xa_be_leaf_iv_const((two63 - 1)),
                    xa_be_leaf_iv_const(1),
                    [sym("var"), "a"],
                    [sym("var"), "b"],
                    "i64"
                )
            ),
            two63
        ],
        [
            "and-z-mask-7-zero",
            xa_be_leaf_iv_hi(
                xa_be_leaf_iv_xfer(
                    "l.and",
                    xa_be_leaf_iv_seed("tagged-61-signed"),
                    xa_be_leaf_iv_const(7),
                    [sym("var"), "a"],
                    [sym("imm-i"), 7],
                    "i64"
                )
            ),
            0
        ],
        [
            "mul-const-range",
            [
                xa_be_leaf_iv_lo(
                    xa_be_leaf_iv_mul(
                        xa_be_leaf_iv_norm(1, 3, 1, 3, None),
                        xa_be_leaf_iv_const(8),
                        [sym("var"), "x"],
                        [sym("imm-i"), 8]
                    )
                ),
                xa_be_leaf_iv_hi(
                    xa_be_leaf_iv_mul(
                        xa_be_leaf_iv_norm(1, 3, 1, 3, None),
                        xa_be_leaf_iv_const(8),
                        [sym("var"), "x"],
                        [sym("imm-i"), 8]
                    )
                )
            ],
            [8, 24]
        ],
        [
            "ovf-fits-flag-false",
            xa_be_leaf_iv_ovf_fits_p(
                "l.add.ovf",
                xa_be_leaf_iv_norm(0, 2040, 0, 2040, True),
                xa_be_leaf_iv_norm(0, (xa_be_leaf_iv_pow2(35) - 8), 0, (xa_be_leaf_iv_pow2(35) - 8), True)
            ),
            True
        ],
        [
            "ovf-tagged-61-plus-8-unknown",
            xa_be_leaf_iv_ovf_fits_p(
                "l.add.ovf",
                xa_be_leaf_iv_seed("tagged-61-signed"),
                xa_be_leaf_iv_const(8)
            ),
            None
        ],
        [
            "sar-floor-negative",
            xa_be_leaf_iv_lo(
                xa_be_leaf_iv_xfer(
                    "l.sar",
                    xa_be_leaf_iv_norm(-9, -1, 0, xa_be_leaf_iv_umax(), None),
                    None,
                    [sym("var"), "x"],
                    [sym("imm-i"), 3],
                    "i64"
                )
            ),
            -2
        ],
        [
            "bridge-signed-nonneg-to-u",
            xa_be_leaf_iv_uhi(xa_be_leaf_iv_norm(0, 5, 0, xa_be_leaf_iv_umax(), None)),
            5
        ],
        [
            "bridge-unsigned-small-to-s",
            xa_be_leaf_iv_lo(xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 3, 9, None)),
            3
        ],
        [
            "z-eq-6-folds-false",
            xa_be_leaf_iv_cmp_eval("l.eq", xa_be_leaf_iv_seed("tagged-56-ptr"), xa_be_leaf_iv_const(6)),
            sym("false")
        ],
        ["seed-raw-u64-mod-no-z", xa_be_leaf_iv_z(xa_be_leaf_iv_seed("raw-u64-mod")), None],
        [
            "umulh-bound",
            xa_be_leaf_iv_uhi(
                xa_be_leaf_iv_xfer(
                    "l.umulh",
                    xa_be_leaf_iv_norm(0, 3, 0, 3, None),
                    xa_be_leaf_iv_norm(0, 5, 0, 5, None),
                    [sym("var"), "a"],
                    [sym("var"), "b"],
                    "i64"
                )
            ),
            0
        ],
        [
            "zext-i8",
            xa_be_leaf_iv_hi(xa_be_leaf_iv_xfer("l.zext", top, None, [sym("var"), "b"], None, "i8")),
            255
        ],
        [
            "sext-i32",
            xa_be_leaf_iv_lo(xa_be_leaf_iv_xfer("l.sext", top, None, [sym("var"), "b"], None, "i32")),
            (0 - xa_be_leaf_iv_pow2(31))
        ]
    ]

# Interval-domain CFG cases: counted loop (f), lockstep (g), zero-trip guard, synthetic entry edge, reducibility,
# and the containment-checked post-fixpoint against forged states.
def xa_be_leaf_st_iv_cases_b():
    st = xa_be_leaf_st_an(xa_be_leaf_st_loop_src(0), [cons("n", "tagged-61-signed")])
    zt = xa_be_leaf_st_an(xa_be_leaf_st_loop_src(1000), [cons("n", "tagged-61-signed")])
    se = xa_be_leaf_st_an(xa_be_leaf_st_entry_loop_src(), [cons("x", "tagged-61-signed")])
    hd = xa_be_leaf_iv_bidx(st, "hd")
    return [
        ["f-header-word", xa_be_leaf_st_av(st, "hd", "x"), [0, 800, True]],
        ["f-continuation-edge", xa_be_leaf_st_av(st, "body", "w"), [0, 792, True]],
        ["g-lockstep-header", xa_be_leaf_st_av(st, "hd", "q"), [0, 3200, True]],
        ["g-lockstep-continuation", xa_be_leaf_st_av(st, "body", "q"), [0, 3168, True]],
        ["g-step-1-derived", xa_be_leaf_st_av(st, "body", "qq"), [1, 3169, None]],
        ["f-exit-refined", xa_be_leaf_st_av(st, "done", "x"), [800, 800, True]],
        ["zero-trip-decision-exit", xa_be_leaf_iv_decision(zt, xa_be_leaf_iv_bidx(zt, "hd")), sym("false")],
        ["zero-trip-body-unreachable", xa_be_leaf_iv_reached_p(zt, xa_be_leaf_iv_bidx(zt, "body")), None],
        ["zero-trip-header-entry-hull", xa_be_leaf_st_av(zt, "hd", "x"), [8000, 8000, True]],
        ["zero-trip-q-entry-hull", xa_be_leaf_st_av(zt, "hd", "q"), [0, 0, True]],
        [
            "synthetic-entry-edge-header",
            xa_be_leaf_st_av(se, "entry", "x"),
            [xa_be_leaf_iv_smin(), (xa_be_leaf_iv_p63() - 8), True]
        ],
        [
            "synthetic-entry-edge-cont",
            xa_be_leaf_iv_hi(xa_be_leaf_iv_at(se, xa_be_leaf_iv_bidx(se, "body"), [sym("var"), "w"])),
            792
        ],
        [
            "irreducible-declines",
            xa_be_leaf_st_an(xa_be_leaf_st_irred_src(), [cons("x", "tagged-61-signed")]),
            sym("fail")
        ],
        ["post-fixpoint-accepts-converged", xa_be_leaf_iv_chk_all(st, st.get("rpo")), True],
        [
            "post-fixpoint-rejects-narrowed-header",
            xa_be_leaf_iv_chk_all(
                map_put(st, "vals", map_put(st.get("vals"), "x", xa_be_leaf_iv_norm(0, 792, 0, 792, True))),
                st.get("rpo")
            ),
            None
        ],
        [
            "post-fixpoint-rejects-missing-latch",
            xa_be_leaf_iv_chk_all(
                map_put(st, "vals", map_put(st.get("vals"), "q", xa_be_leaf_iv_norm(0, 0, 0, 0, True))),
                st.get("rpo")
            ),
            None
        ],
        [
            "post-fixpoint-rejects-bot-header",
            xa_be_leaf_iv_chk_all(map_put(st, "vals", map_put(st.get("vals"), "x", sym("bot"))), st.get("rpo")),
            None
        ],
        ["norm-never-forms-inverted", xa_be_leaf_iv_norm(9, 3, 0, xa_be_leaf_iv_umax(), None), sym("bot")],
        ["reach-header", xa_be_leaf_iv_reached_p(st, hd), True],
        [
            "f-decreasing-header",
            xa_be_leaf_st_av(xa_be_leaf_st_an(xa_be_leaf_st_dec_loop_src(), [cons("n", "tagged-61-signed")]), "hd", "x"),
            [0, 800, True]
        ],
        [
            "f-decreasing-continuation",
            xa_be_leaf_st_av(xa_be_leaf_st_an(xa_be_leaf_st_dec_loop_src(), [cons("n", "tagged-61-signed")]), "body", "w"),
            [8, 800, True]
        ],
        [
            "unmatched-loop-widens-top-s",
            xa_be_leaf_iv_hi(
                xa_be_leaf_iv_base(
                    xa_be_leaf_st_an(xa_be_leaf_st_mul_loop_src(), [cons("n", "tagged-61-signed")]),
                    "x"
                )
            ),
            xa_be_leaf_iv_smax()
        ]
    ]

# Item 1 (ctz/clz/popcnt bounds) and Item 2 (l.sar/l.shr 3 back-propagation under Z=true) unit cases.
def xa_be_leaf_st_p2b_iv_cases():
    top = xa_be_leaf_iv_top()
    z0 = xa_be_leaf_iv_const(0)
    pos = xa_be_leaf_iv_norm(1, 100, 1, 100, None)
    neg = xa_be_leaf_iv_norm(-10, -1, 0, xa_be_leaf_iv_umax(), None)
    sar_src = ("(air-module m (func f ((p val)) -> (val)" + " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (s i64) (l.sar w (i 3))) (jump j s))" + " (block j ((u i64)) (= (c b1) (l.eq u (i 0))) (br c tz nz))" + " (block tz () (ret p)) (block nz () (ret p))))")
    shr_src = ("(air-module m (func f ((p val)) -> (val)" + " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (s i64) (l.shr w (i 3)))" + " (= (c b1) (l.eq s (i 0))) (br c tz nz))" + " (block tz () (ret p)) (block nz () (ret p))))")
    noz_src = ("(air-module m (func f ((w i64)) -> (i64)" + " (block entry ((w i64)) (= (s i64) (l.sar w (i 3))) (= (c b1) (l.eq s (i 0))) (br c tz nz))" + " (block tz () (ret w)) (block nz () (ret w))))")
    st_sar = xa_be_leaf_st_an(sar_src, [cons("p", "tagged-56-ptr")])
    st_shr = xa_be_leaf_st_an(shr_src, [cons("p", "tagged-56-ptr")])
    st_noz = xa_be_leaf_st_an(noz_src, [cons("w", "raw-u64-mod")])
    ctz_top = xa_be_leaf_iv_xfer("l.ctz", top, None, [sym("var"), "x"], None, "i64")
    ctz_z0 = xa_be_leaf_iv_xfer("l.ctz", z0, None, [sym("var"), "x"], None, "i64")
    ctz_pos = xa_be_leaf_iv_xfer("l.ctz", pos, None, [sym("var"), "x"], None, "i64")
    ctz_neg = xa_be_leaf_iv_xfer("l.ctz", neg, None, [sym("var"), "x"], None, "i64")
    clz_top = xa_be_leaf_iv_xfer("l.clz", top, None, [sym("var"), "x"], None, "i64")
    clz_z0 = xa_be_leaf_iv_xfer("l.clz", z0, None, [sym("var"), "x"], None, "i64")
    clz_pos = xa_be_leaf_iv_xfer("l.clz", pos, None, [sym("var"), "x"], None, "i64")
    pop_top = xa_be_leaf_iv_xfer("l.popcnt", top, None, [sym("var"), "x"], None, "i64")
    pop_z0 = xa_be_leaf_iv_xfer("l.popcnt", z0, None, [sym("var"), "x"], None, "i64")
    pop_pos = xa_be_leaf_iv_xfer("l.popcnt", pos, None, [sym("var"), "x"], None, "i64")
    pop_neg = xa_be_leaf_iv_xfer("l.popcnt", neg, None, [sym("var"), "x"], None, "i64")
    return [
        [
            "ctz-top-0-64",
            [xa_be_leaf_iv_lo(ctz_top), xa_be_leaf_iv_hi(ctz_top), xa_be_leaf_iv_uhi(ctz_top)],
            [0, 64, 64]
        ],
        [
            "ctz-zero-64",
            [xa_be_leaf_iv_lo(ctz_z0), xa_be_leaf_iv_hi(ctz_z0), xa_be_leaf_iv_z(ctz_z0)],
            [64, 64, True]
        ],
        ["ctz-pos-0-63", [xa_be_leaf_iv_lo(ctz_pos), xa_be_leaf_iv_hi(ctz_pos)], [0, 63]],
        ["ctz-neg-0-63", [xa_be_leaf_iv_lo(ctz_neg), xa_be_leaf_iv_hi(ctz_neg)], [0, 63]],
        [
            "ctz-i32-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.ctz", top, None, [sym("var"), "x"], None, "i32")),
            True
        ],
        ["clz-top-0-64", [xa_be_leaf_iv_lo(clz_top), xa_be_leaf_iv_hi(clz_top)], [0, 64]],
        ["clz-zero-64", [xa_be_leaf_iv_lo(clz_z0), xa_be_leaf_iv_hi(clz_z0)], [64, 64]],
        ["clz-pos-0-63", [xa_be_leaf_iv_lo(clz_pos), xa_be_leaf_iv_hi(clz_pos)], [0, 63]],
        [
            "clz-i32-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.clz", top, None, [sym("var"), "x"], None, "i32")),
            True
        ],
        ["popcnt-top-0-64", [xa_be_leaf_iv_lo(pop_top), xa_be_leaf_iv_hi(pop_top)], [0, 64]],
        ["popcnt-zero-0", [xa_be_leaf_iv_lo(pop_z0), xa_be_leaf_iv_hi(pop_z0)], [0, 0]],
        ["popcnt-pos-1-64", [xa_be_leaf_iv_lo(pop_pos), xa_be_leaf_iv_hi(pop_pos)], [1, 64]],
        ["popcnt-neg-1-64", [xa_be_leaf_iv_lo(pop_neg), xa_be_leaf_iv_hi(pop_neg)], [1, 64]],
        [
            "popcnt-i32-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.popcnt", top, None, [sym("var"), "x"], None, "i32")),
            True
        ],
        [
            "sar3-join-nz-refines-ptr",
            xa_be_leaf_iv_lo(xa_be_leaf_iv_at(st_sar, xa_be_leaf_iv_bidx(st_sar, "nz"), [sym("var"), "p"])),
            8
        ],
        ["sar3-join-tz-refines-zero", xa_be_leaf_st_av(st_sar, "tz", "p"), [0, 0, True]],
        [
            "shr3-nz-refines-ptr",
            xa_be_leaf_iv_lo(xa_be_leaf_iv_at(st_shr, xa_be_leaf_iv_bidx(st_shr, "nz"), [sym("var"), "p"])),
            8
        ],
        [
            "sar3-without-z-does-not-refine",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_at(st_noz, xa_be_leaf_iv_bidx(st_noz, "tz"), [sym("var"), "w"])),
            True
        ]
    ]

# Interval-domain self-test entry: "OK <n>" or raises.
def xa_be_leaf_iv_selftest():
    return ("OK " + str(xa_be_leaf_st_loop("xa-be-leaf-iv-selftest", xa_append_fast(
        xa_be_leaf_st_iv_cases_a(),
        xa_append_fast(
            xa_be_leaf_st_iv_cases_b(),
            xa_append_fast(xa_be_leaf_st_r2_iv_cases(), xa_be_leaf_st_p2b_iv_cases())
        )
    ), 0)))

# C parameter lists of the fixtures.
def xa_be_leaf_st_pp():
    return [cons("p", "c-ptr"), cons("out", "c-ptr")]

def xa_be_leaf_st_uu():
    return [cons("a", "u64"), cons("b", "u64")]

def xa_be_leaf_st_ff():
    return [cons("a", "f64"), cons("b", "f64")]

# Unified-pipeline positive cases (tier, tags, uniform return, collapsed builtins, witnesses).
def xa_be_leaf_st_unify_cases_a():
    pkt = xa_be_leaf_st_unify(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int")
    mix = xa_be_leaf_st_unify(xa_be_leaf_fx_u64mix(), xa_be_leaf_st_uu(), "u64")
    add1 = xa_be_leaf_st_unify(xa_be_leaf_fx_add1(), [cons("x", "i64")], "i64")
    rd8 = xa_be_leaf_st_unify(xa_be_leaf_fx_readu8(), [cons("p", "c-ptr")], "i64")
    wr32 = xa_be_leaf_st_unify(xa_be_leaf_fx_writei32(), [cons("p", "c-ptr"), cons("v", "i64")], "i64")
    rd64 = xa_be_leaf_st_unify(xa_be_leaf_fx_rdi64(), [cons("p", "c-ptr")], "int")
    rdbe = xa_be_leaf_st_unify(xa_be_leaf_fx_rdu64be(), [cons("p", "c-ptr")], "u64")
    return [
        ["pkt-parse-tier1", xa_be_leaf_st_sum(pkt), [["tagged-56-ptr", "tagged-56-ptr"], ["i64"], 0]],
        ["pkt-parse-store-kept", xa_be_leaf_st_has_op_p(nth(1, pkt), "l.store", None), True],
        ["pkt-parse-no-tc-load", xa_be_leaf_st_has_op_p(nth(1, pkt), "l.tc.load", None), None],
        [
            "pkt-parse-lfn-attrs",
            (
                xa_air_v_has_attr_p(xa_air_fn_attrs(nth(0, pkt)), "noguard")
                if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(nth(0, pkt)), "no-tc"))
                else None
            ),
            True
        ],
        [
            "pkt-parse-unpriv-attrs",
            al_or(
                xa_air_v_has_attr_p(xa_air_fn_attrs(nth(1, pkt)), "no-tc"),
                lambda: xa_air_v_has_attr_p(xa_air_fn_attrs(nth(1, pkt)), "noguard")
            ),
            None
        ],
        ["u64-mix-raw-carriers", xa_be_leaf_st_sum(mix), [["raw-u64-mod", "raw-u64-mod"], ["i64"], 0]],
        ["u64-mix-script", xa_be_leaf_st_rules(nth(2, mix)), ["r11u", "r11u", "r5", "r6", "r6final"]],
        ["add1-tier2-one-bail", xa_be_leaf_st_sum(add1), [["tagged-61-signed"], ["i64"], 1]],
        ["read-u8-tier1", xa_be_leaf_st_sum(rd8), [["tagged-56-ptr"], ["i64"], 0]],
        [
            "write-i32-tier2-two-bails",
            xa_be_leaf_st_sum(wr32),
            [["tagged-56-ptr", "tagged-61-signed"], ["i64"], 2]
        ],
        ["read-i64-collapsed-tier1", xa_be_leaf_st_sum(rd64), [["tagged-56-ptr"], ["i64"], 0]],
        ["read-i64-r3", al_bool((not (member("r3", xa_be_leaf_st_rules(nth(2, rd64))) is None))), True],
        ["read-i64-no-cold-call", xa_be_leaf_st_has_op_p(nth(1, rd64), "call.rt", None), None],
        [
            "read-u64-be-r3-unsigned",
            al_bool((not (member("r3", xa_be_leaf_st_rules(nth(2, rdbe))) is None))),
            True
        ],
        ["read-u64-be-neg-ret-pre-check", xa_be_leaf_st_sum(rdbe), [["tagged-56-ptr"], ["i64"], 1]]
    ]

# Second batch: division witnesses, `f64`/`bool` carriers, controls that must decline.
def xa_be_leaf_st_unify_cases_b():
    divs = xa_be_leaf_st_unify(xa_be_leaf_fx_divs(), [cons("a", "i64"), cons("b", "i64")], "i64")
    divg = xa_be_leaf_st_unify(xa_be_leaf_fx_divg(), xa_be_leaf_st_uu(), "u64")
    fadd = xa_be_leaf_st_unify(xa_be_leaf_fx_f64add(), xa_be_leaf_st_ff(), "f64")
    flt = xa_be_leaf_st_unify(xa_be_leaf_fx_f64lt(), xa_be_leaf_st_ff(), "bool")
    fmax = xa_be_leaf_st_unify(xa_be_leaf_fx_f64max(), xa_be_leaf_st_ff(), "f64")
    mix4 = xa_be_leaf_st_unify(xa_be_leaf_fx_mix4(), [cons("a", "f64"), cons("n", "i64"), cons("b", "f64"), cons("c", "bool")], "f64")
    mri = xa_be_leaf_st_unify(xa_be_leaf_fx_mixreti64(), [cons("a", "f64"), cons("b", "f64"), cons("n", "i64")], "i64")
    return [
        ["div-s-w2-nz", xa_be_leaf_st_has_op_p(nth(1, divs), "l.sdiv", "nz"), True],
        ["div-u64-w2-nz-through-param", xa_be_leaf_st_has_op_p(nth(1, divg), "l.udiv", "nz"), True],
        ["div-u64-no-u32", xa_be_leaf_st_has_op_p(nth(1, divg), "l.udiv", "u32"), None],
        ["f64-add-raw", xa_be_leaf_st_sum(fadd), [["raw-f64", "raw-f64"], ["f64"], 0]],
        ["f64-add-box-gone", xa_be_leaf_st_has_op_p(nth(1, fadd), "l.alloc", None), None],
        ["f64-add-fadd-kept", xa_be_leaf_st_has_op_p(nth(1, fadd), "l.fadd", None), True],
        ["f64-lt-bool-ret", xa_be_leaf_st_sum(flt), [["raw-f64", "raw-f64"], ["i64"], 0]],
        ["f64-max-select-promoted", xa_be_leaf_st_sum(fmax), [["raw-f64", "raw-f64"], ["f64"], 0]],
        [
            "mix-4-carriers",
            xa_be_leaf_st_sum(mix4),
            [["raw-f64", "tagged-61-signed", "raw-f64", "raw-bool"], ["f64"], 0]
        ],
        ["mix-ret-i64", xa_be_leaf_st_sum(mri), [["raw-f64", "raw-f64", "tagged-61-signed"], ["i64"], 0]],
        [
            "e-s3-f64-truthiness-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_s3(), [cons("x", "f64")], "i64"),
            None
        ],
        ["noop-alloc-declines", xa_be_leaf_st_unify(xa_be_leaf_fx_noop(), [cons("x", "i64")], "i64"), None],
        [
            "read-i64-fx-never-collapses",
            xa_be_leaf_st_unify(xa_be_leaf_fx_rdi64fx(), [cons("p", "c-ptr")], "i64"),
            None
        ],
        [
            "f32-param-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_f64add(), [cons("a", "f32"), cons("b", "f32")], "f32"),
            None
        ]
    ]

# Unified-pipeline self-test entry: "OK <n>" or raises.
def xa_be_leaf_unify_selftest():
    return ("OK " + str(xa_be_leaf_st_loop("xa-be-leaf-unify-selftest", xa_append_fast(xa_be_leaf_st_unify_cases_a(), xa_be_leaf_st_unify_cases_b()), 0)))

# Rebuild AIR function f with function attributes attrs.
def xa_be_leaf_st_with_attrs(f, attrs):
    return xa_air_mk_fn(
        xa_air_fn_name(f),
        xa_air_fn_params(f),
        xa_air_fn_rets(f),
        xa_air_fn_effects(f),
        xa_air_fn_caps(f),
        xa_air_fn_blocks(f),
        xa_air_fn_valtbl(f),
        xa_air_fn_valord(f),
        xa_air_fn_blkidx(f),
        attrs
    )

# A forged clone from replay-state ref keeping f's effect mask (only the mutation differs).
def xa_be_leaf_st_forge(f, ref):
    g = xa_be_leaf_rw_to_fn(ref)
    return xa_air_mk_fn(
        xa_air_fn_name(g),
        xa_air_fn_params(g),
        xa_air_fn_rets(g),
        xa_air_fn_effects(f),
        xa_air_fn_caps(g),
        xa_air_fn_blocks(g),
        xa_air_fn_valtbl(g),
        xa_air_fn_valord(g),
        xa_air_fn_blkidx(g),
        xa_air_fn_attrs(g)
    )

# Clone f with the first instruction of opcode op in block bn deleted.
def xa_be_leaf_st_drop_op(f, bn, op):
    ref = xa_be_leaf_rw_of_fn(f, None, None)
    b = xa_be_leaf_rw_blk(ref, bn)
    return xa_be_leaf_st_forge(f, xa_be_leaf_rw_put_blk(
        ref,
        xa_be_leaf_rb_mk(
            bn,
            xa_be_leaf_rb_params(b),
            xa_be_leaf_st_rm_op(xa_be_leaf_rb_insts(b), op),
            xa_be_leaf_rb_term(b),
            xa_be_leaf_rb_attrs(b)
        )
    ))

def xa_be_leaf_st_rm_op(is_, op):
    return xa_be_leaf_st_rm_op_acc(is_, op, None)

def xa_be_leaf_st_rm_op_acc(is_, op, acc):
    if (is_ is None):
        return reverse(acc)
    elif al_equal(xa_be_leaf_rw_op(head(is_)), op):
        return xa_rev_prepend(acc, tail(is_))
    else:
        return xa_be_leaf_st_rm_op_acc(tail(is_), op, cons(head(is_), acc))

# Clone f with the instructions k and k+1 of block bn swapped.
def xa_be_leaf_st_swap2(f, bn, k):
    ref = xa_be_leaf_rw_of_fn(f, None, None)
    b = xa_be_leaf_rw_blk(ref, bn)
    return xa_be_leaf_st_forge(f, xa_be_leaf_rw_put_blk(
        ref,
        xa_be_leaf_rb_mk(
            bn,
            xa_be_leaf_rb_params(b),
            xa_be_leaf_st_swap_at(xa_be_leaf_rb_insts(b), k),
            xa_be_leaf_rb_term(b),
            xa_be_leaf_rb_attrs(b)
        )
    ))

def xa_be_leaf_st_swap_at(is_, k):
    return xa_be_leaf_st_swap_at_acc(is_, k, None)

def xa_be_leaf_st_swap_at_acc(is_, k, acc):
    if al_num_eq(k, 0):
        return xa_rev_prepend(acc, cons(nth(1, is_), cons(head(is_), tail(tail(is_)))))
    else:
        return xa_be_leaf_st_swap_at_acc(tail(is_), al_wrap((k - 1)), cons(head(is_), acc))

# Clone f with block bn's terminator replaced by tm, or its parameters dropped.
def xa_be_leaf_st_set_term(f, bn, tm):
    return xa_be_leaf_st_forge(f, xa_be_leaf_rw_set_term(xa_be_leaf_rw_of_fn(f, None, None), bn, tm))

def xa_be_leaf_st_drop_params(f, bn):
    ref = xa_be_leaf_rw_of_fn(f, None, None)
    b = xa_be_leaf_rw_blk(ref, bn)
    return xa_be_leaf_st_forge(f, xa_be_leaf_rw_put_blk(
        ref,
        xa_be_leaf_rb_mk(bn, None, xa_be_leaf_rb_insts(b), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b))
    ))

# Validator verdict on fixture src with clone u and script sc.
def xa_be_leaf_st_val(src, cps, cret, u, sc):
    return xa_be_leaf_ub_verify_fn(xa_be_leaf_st_fn(src, ""), u, cps, cret, sc)

# Script without its k-th step / with its last two steps swapped / with an extra step.
def xa_be_leaf_st_drop_nth(xs, k):
    return xa_be_leaf_rw_drop_nth(xs, k)

def xa_be_leaf_st_swap_last2(xs):
    r = reverse(xs)
    return reverse(cons(nth(1, r), cons(head(r), tail(tail(r)))))

# Forged-clone and forged-script rejections on real kernels.
def xa_be_leaf_st_replay_cases_a():
    pk = xa_be_leaf_fx_pkt()
    pp = xa_be_leaf_st_pp()
    r = xa_be_leaf_st_unify(pk, pp, "int")
    u = nth(1, r)
    sc = nth(2, r)
    fm = xa_be_leaf_fx_mix4()
    fcp = [cons("a", "f64"), cons("n", "i64"), cons("b", "f64"), cons("c", "bool")]
    rm = xa_be_leaf_st_unify(fm, fcp, "f64")
    fpre = xa_be_leaf_st_fn(fm, "")
    return [
        ["sanity-pkt-validates", xa_be_leaf_st_val(pk, pp, "int", u, sc), True],
        ["sanity-mix4-validates", xa_be_leaf_st_val(fm, fcp, "f64", nth(1, rm), nth(2, rm)), True],
        ["missing-step-rejects", xa_be_leaf_st_val(pk, pp, "int", u, xa_be_leaf_st_drop_nth(sc, 4)), None],
        [
            "reordered-steps-reject",
            xa_be_leaf_st_val(pk, pp, "int", u, xa_append_fast(tail(sc), [head(sc)])),
            None
        ],
        [
            "commuting-r10-steps-still-validate",
            xa_be_leaf_st_val(pk, pp, "int", u, xa_be_leaf_st_swap_last2(sc)),
            True
        ],
        [
            "extra-step-rejects",
            xa_be_leaf_st_val(pk, pp, "int", u, xa_append_fast(sc, [[99, sym("r1"), "entry"]])),
            None
        ],
        [
            "unproven-fold-rejects",
            xa_be_leaf_st_val(pk, pp, "int", u, cons([1, sym("r1"), "lb_0"], tail(tail(tail(tail(sc)))))),
            None
        ],
        [
            "no-tc-on-unpriv-rejects",
            xa_be_leaf_st_val(pk, pp, "int", xa_be_leaf_st_with_attrs(u, cons("no-tc", xa_air_fn_attrs(u))), sc),
            None
        ],
        [
            "noguard-on-unpriv-rejects",
            xa_be_leaf_st_val(pk, pp, "int", xa_be_leaf_st_with_attrs(u, cons("noguard", xa_air_fn_attrs(u))), sc),
            None
        ],
        [
            "deleted-store-rejects",
            xa_be_leaf_st_val(pk, pp, "int", xa_be_leaf_st_drop_op(u, "ffv_34", "l.store"), sc),
            None
        ],
        [
            "deleted-store-effects-check",
            xa_be_leaf_ub_effects_ok_p(
                xa_be_leaf_st_fn(pk, ""),
                xa_be_leaf_st_drop_op(u, "ffv_34", "l.store"),
                (xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(pk, ""), pp, "int"), sc)).get("log")
            ),
            None
        ],
        [
            "reordered-fp-effects-check",
            xa_be_leaf_ub_effects_ok_p(
                fpre,
                xa_be_leaf_st_swap2(nth(1, rm), "thn_0", 1),
                (xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(fpre, fcp, "f64"), nth(2, rm))).get("log")
            ),
            None
        ],
        [
            "reordered-fp-rejects",
            xa_be_leaf_st_val(fm, fcp, "f64", xa_be_leaf_st_swap2(nth(1, rm), "thn_0", 1), nth(2, rm)),
            None
        ],
        [
            "dropped-ret-for-bail-rejects",
            xa_be_leaf_st_val(pk, pp, "int", xa_be_leaf_st_set_term(u, "els_11", xa_be_leaf_rw_bail_term()), sc),
            None
        ],
        [
            "dropped-ret-exits-check",
            xa_be_leaf_ub_exits_ok_p(
                xa_be_leaf_st_fn(pk, ""),
                xa_be_leaf_st_set_term(u, "els_11", xa_be_leaf_rw_bail_term()),
                (xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(pk, ""), pp, "int"), sc)).get("log")
            ),
            None
        ],
        [
            "exits-check-accepts-real-clone",
            xa_be_leaf_ub_exits_ok_p(
                xa_be_leaf_st_fn(pk, ""),
                u,
                (xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(pk, ""), pp, "int"), sc)).get("log")
            ),
            True
        ],
        [
            "param-pruned-arg-kept-rejects",
            xa_be_leaf_st_val(pk, pp, "int", xa_be_leaf_st_drop_params(u, "ffjn_14"), sc),
            None
        ]
    ]

# Hostile reference IR: each mutation removes a proof obligation, so the transaction rejects and cloning declines (or
# the carrier falls back to its tagged tag).
def xa_be_leaf_st_replay_cases_b():
    rd = xa_be_leaf_fx_rdi64()
    p1 = [cons("p", "c-ptr")]
    mx = xa_be_leaf_fx_u64mix()
    uu = xa_be_leaf_st_uu()
    fa = xa_be_leaf_fx_f64add()
    return [
        [
            "r3-wrong-offset-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_mut(rd, "(= (v8 val) (h.const (i 0)) (facts fix))", "(= (v8 val) (h.const (i 1)) (facts fix))"), p1, "int"),
            None
        ],
        [
            "r3-other-builtin-fits-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_mut(rd, "rt_ffi_read_i64", "rt_ffi_read_u64_be"), p1, "int"),
            None
        ],
        [
            "r3-missing-base-positive-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_mut(xa_be_leaf_st_mut(rd, "(br l_7 thn_5 orfx_20)", "(jump thn_5)"), "(= (fpp14 b1) (l.gt fpw11 (i 0)))", "(= (fpp14 b1) (l.ge fpw11 (i 0)))"), p1, "int"),
            None
        ],
        [
            "r3-ffok-store-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_mut(rd, "(jump ffjn_8 ffx27)", "(l.store (type i64) ffp21 (i 8) ffv23) (jump ffjn_8 ffx27)"), p1, "int"),
            None
        ],
        [
            "r3-narrow-ret-guard-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_mut(rd, "(br mgk31 orok_18 orn_16)", "(br mgk31 orok_18 ortr_19)"), p1, "int"),
            None
        ],
        ["r3-u64-ret-of-signed-post-effect-declines", xa_be_leaf_st_unify(rd, p1, "u64"), None],
        [
            "r3-cold-sunk-offset-const-collapses",
            (
                lambda sunk:
                    xa_be_leaf_st_sum(xa_be_leaf_st_unify(sunk, p1, "int"))
            )(xa_be_leaf_st_mut(xa_be_leaf_st_mut(rd, "(= (v8 val) (h.const (i 0)) (facts fix))", ""), "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))", "(= (v8 val) (h.const (i 0)) (facts fix)) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))")),
            [["tagged-56-ptr"], ["i64"], 0]
        ],
        [
            "r3-cold-sunk-extra-store-declines",
            (
                lambda bad:
                    xa_be_leaf_st_unify(bad, p1, "int")
            )(xa_be_leaf_st_mut(rd, "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))", "(l.store (type i64) ffp21 (i 8) ffv23) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))")),
            None
        ],
        [
            "r3-cold-sunk-wrong-offset-declines",
            (
                lambda bad:
                    xa_be_leaf_st_unify(bad, p1, "int")
            )(xa_be_leaf_st_mut(xa_be_leaf_st_mut(rd, "(= (v8 val) (h.const (i 0)) (facts fix))", ""), "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))", "(= (v8 val) (h.const (i 8)) (facts fix)) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))")),
            None
        ],
        [
            "r4-shr-fast-arm-no-raw",
            head(head(xa_be_leaf_st_sum(xa_be_leaf_st_unify(xa_be_leaf_st_mut(mx, "(l.sar l_0 (i 3))", "(l.shr l_0 (i 3))"), uu, "u64")))),
            "tagged-60-unsigned"
        ],
        [
            "r4-swapped-polarity-no-raw",
            xa_be_leaf_st_raw_a_p(xa_be_leaf_st_unify(xa_be_leaf_st_mut(mx, "(br l_11 lb_0 lb_1)", "(br l_11 lb_1 lb_0)"), uu, "u64")),
            None
        ],
        [
            "r11-leftover-use-no-raw",
            xa_be_leaf_st_raw_a_p(xa_be_leaf_st_unify(xa_be_leaf_st_mut(mx, "(l.add l_8 l_14)", "(l.add l_0 l_14)"), uu, "u64")),
            None
        ],
        [
            "r5f-box-escapes-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_mut(fa, "(ret r4)", "(= (esc val) (call.rt (sym rt_b_cons) r4 r4)) (ret r4)"), xa_be_leaf_st_ff(), "f64"),
            None
        ],
        [
            "hconst-out-of-range-declines",
            xa_be_leaf_st_unify("(air-module m (func f ((x val)) -> (val) (attrs (effects trap)) (block entry ((x val)) (= (v val) (h.const (i 1152921504606846976))) (ret v))))", [cons("x", "i64")], "i64"),
            None
        ]
    ]

def xa_be_leaf_st_raw_a_p(r):
    return (pairp(r) and al_equal(head(head(xa_be_leaf_st_sum(r))), "raw-u64-mod"))

# Replay-validator self-test entry: "OK <n>" or raises.
def xa_be_leaf_replay_selftest():
    return ("OK " + str(xa_be_leaf_st_loop("xa-be-leaf-replay-selftest", xa_append_fast(
        xa_be_leaf_st_replay_cases_a(),
        xa_append_fast(xa_be_leaf_st_replay_cases_b(), xa_be_leaf_st_r2_rw_cases())
    ), 0)))

# `(ok . joined-errors)` of the compiler verifier on the first function of AIR text src through the 5-argument
# `xa-air-v-verify-fn-opts` (unprivileged) or `xa-air-v-verify-fn-opts2` with allow-leaf-bail-p.
def xa_be_leaf_st_v5(src):
    f = xa_be_leaf_st_fn(src, "")
    r = xa_air_v_verify_fn_opts(f, None, map_put({}, xa_air_fn_name(f), f), {}, None)
    return cons(head(r), xa_be_leaf_st_join(nth(1, r), ""))

def xa_be_leaf_st_v6(src, lb):
    f = xa_be_leaf_st_fn(src, "")
    r = xa_air_v_verify_fn_opts2(f, None, map_put({}, xa_air_fn_name(f), f), {}, None, lb)
    return cons(head(r), xa_be_leaf_st_join(nth(1, r), ""))

def xa_be_leaf_st_join(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_be_leaf_st_join(tail(xs), (acc + str(head(xs)) + "; "))

def xa_be_leaf_st_says_p(r, needle):
    return (al_bool((not al_truthy(head(r)))) and al_bool((string_find(tail(r), needle, 0) >= 0)))

# Number of errors the trap-kind checker pushes for terminator operands targs under allow-leaf-bail-p.
def xa_be_leaf_st_trap_errs(targs, lb):
    return xa_list_len(xa_air_v_check_trap_term(targs, "f", "b", None, lb, None))

# Verifier rejection cases: separate unprivileged `"noguard"` and `"no-tc"` fixtures, and the normalized `leaf_bail`
# deny rule through the public parse path and injected at the checker for spellings the parser cannot express.
def xa_be_leaf_st_verify_cases():
    ng = "(air-module m (func f ((x val)) -> (val) (attrs noguard) (block entry ((x val)) (ret x))))"
    nt = "(air-module m (func f ((x val)) -> (val) (attrs no-tc) (block entry ((x val)) (ret x))))"
    lb = "(air-module m (func f ((x val)) -> (val) (attrs (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\"))))"
    lbx = "(air-module m (func f ((x val)) -> (val) (attrs (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\" x))))"
    ok = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))"
    return [
        [
            "noguard-only-opts",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v5(ng), "noguard requires privileged module"),
            True
        ],
        [
            "noguard-only-opts2",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v6(ng, True), "noguard requires privileged module"),
            True
        ],
        [
            "no-tc-only-opts",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v5(nt), "no-tc requires privileged module"),
            True
        ],
        [
            "no-tc-only-opts2",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v6(nt, True), "no-tc requires privileged module"),
            True
        ],
        ["no-tc-only-no-noguard-msg", xa_be_leaf_st_says_p(xa_be_leaf_st_v5(nt), "noguard"), None],
        ["plain-fn-accepted", head(xa_be_leaf_st_v5(ok)), True],
        [
            "leaf-bail-opts-5arg-rejects",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v5(lb), "leaf_bail is reserved"),
            True
        ],
        [
            "leaf-bail-opts2-nil-rejects",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v6(lb, None), "leaf_bail is reserved"),
            True
        ],
        ["leaf-bail-opts2-t-accepts", head(xa_be_leaf_st_v6(lb, True)), True],
        [
            "leaf-bail-extra-operand-rejects",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v6(lbx, True), "takes no extra operands"),
            True
        ],
        ["inject-imm-kind", xa_be_leaf_st_trap_errs([[sym("imm-kind"), "leaf_bail"]], None), 1],
        ["inject-imm-sym", xa_be_leaf_st_trap_errs([[sym("imm-sym"), "leaf_bail"]], None), 1],
        ["inject-imm-str", xa_be_leaf_st_trap_errs([[sym("imm-str"), "leaf_bail"]], None), 1],
        ["inject-bare-string", xa_be_leaf_st_trap_errs(["leaf_bail"], None), 1],
        ["inject-bare-symbol", xa_be_leaf_st_trap_errs([sym("leaf_bail")], None), 1],
        ["inject-allowed-imm-str", xa_be_leaf_st_trap_errs([[sym("imm-str"), "leaf_bail"]], True), 0],
        ["inject-allowed-bare-symbol", xa_be_leaf_st_trap_errs([sym("leaf_bail")], True), 0],
        ["inject-type-trap-unchanged", xa_be_leaf_st_trap_errs([[sym("imm-sym"), "type"]], None), 0]
    ]

# Verifier self-test entry: "OK <n>" or raises.
def xa_be_leaf_verify_selftest():
    return ("OK " + str(xa_be_leaf_st_loop("xa-be-leaf-verify-selftest", xa_be_leaf_st_verify_cases(), 0)))

# A `no-tc` function holding `(trap "leaf_bail")` (the attribute alone is never a clone context).
def xa_be_leaf_st_bail_fn():
    return xa_be_leaf_st_fn("(air-module m (func f ((x val)) -> (val) (attrs no-tc (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\"))))", "")

# Compile it for x86-64 (must raise the hard compiler error).
def xa_be_leaf_st_bail_lower_x64():
    f = xa_be_leaf_st_bail_fn()
    return xa_be_x64_compile_fn_ra_sv_td_nhr(
        f,
        map_put({}, xa_air_fn_name(f), ["f", ""]),
        {},
        xa_cmod_new(),
        None,
        True,
        xa_be_x64_leaf_ra_tgt_sysv(),
        {},
        None,
        None,
        None
    )

# Compile it for AArch64 (must raise the hard compiler error).
def xa_be_leaf_st_bail_lower_a64():
    f = xa_be_leaf_st_bail_fn()
    return xa_be_a64_compile_fn_with_tgt_sv_nhr(
        f,
        map_put({}, xa_air_fn_name(f), ["f", ""]),
        {},
        xa_cmod_new(),
        None,
        True,
        xa_be_a64_leaf_ra_tgt(),
        {},
        None
    )

# Neon R1 CRITICAL-1: `x != y` against a COMPUTED negative singleton (`l.sub 0 8` on a c-ptr word, `l.neg 8` on a
# non-negative int word) keeps `U(y) = top_u`, so the stripped unsigned point must be the word of the signed singleton.
def xa_be_leaf_st_ne_ptr_src():
    return ("(air-module m (func f ((p val)) -> (val) (block entry ((p val)) (= (w i64) (l.val.bits p))" + " (= (n1 i64) (l.sub (i 0) (i 8))) (= (c b1) (l.eq w n1)) (br c yes no)) (block yes () (ret p))" + " (block no () (= (c2 b1) (l.eq w (i 0))) (br c2 z nz)) (block z () (ret p)) (block nz () (ret p))))")

def xa_be_leaf_st_ne_int_src():
    return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" + " (= (g b1) (l.ge w (i 0))) (br g pos out)) (block pos () (= (n1 i64) (l.neg (i 8))) (= (c b1) (l.ne w n1))" + " (br c yes out)) (block yes () (= (c2 b1) (l.eq w (i 0))) (br c2 z nz)) (block z () (ret x)) (block nz () (ret x))" + " (block out () (ret x))))")

# Neon R1 CRITICAL-2 / Sol R1 A1: a high product with bit 63 set takes the negative edge; the clone keeps the -2 return.
def xa_be_leaf_st_umulh_src():
    return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (h i64) (l.umulh (i -1) (i -1)))" + " (= (c b1) (l.lt h (i 0))) (br c neg pos)) (block neg () (= (m val) (h.const (i -2))) (ret m))" + " (block pos () (= (z val) (h.const (i 0))) (ret z))))")

# Neon R1 CRITICAL-3: a self-comparison `(l.le x x)` is never a loop bound, and a nested inner loop whose invariant
# bound widens from -1 to top loses its stale zero-trip `bottom` continuation fact.
def xa_be_leaf_st_le_self_src():
    return ("(air-module m (func f ((n val)) -> (val) (block b0 ((n val)) (jump h (i 0)))" + " (block h ((x i64)) (= (c b1) (l.le x x)) (br c body exit)) (block body () (= (c2 b1) (l.lt x (i 10))) (br c2 step exit))" + " (block step () (= (x1 i64) (l.add x (i 1))) (jump h x1)) (block exit () (ret n))))")

def xa_be_leaf_st_nested_src():
    return ("(air-module m (func f ((n val)) -> (val) (block b0 ((n val)) (= (w i64) (l.val.bits n)) (jump oh (i -1)))" + " (block oh ((m i64)) (= (oc b1) (l.lt w (i 800))) (br oc obody exit)) (block obody () (= (nv i64) (l.add m (i 0))) (jump ih (i 0)))" + " (block ih ((i i64)) (= (ic b1) (l.lt i nv)) (br ic ibody ostep)) (block ibody () (= (i2 i64) (l.add i (i 3))) (jump ih i2))" + " (block ostep () (= (m2 i64) (l.mul m (i 2))) (jump oh m2)) (block exit () (ret n))))")

# Neon R1 LOW-1: a narrow `l.select` over immediates is opaque top at its declared width.
def xa_be_leaf_st_sel32_src():
    return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0)))" + " (= (s i32) (l.select c (i 1) (i 2))) (ret x))))")

# Values `(imm-i v)` returned by the `ret` terminators of AIR function f.
def xa_be_leaf_st_ret_imms(f):
    return xa_be_leaf_st_ret_imms_b(xa_air_fn_blocks(f), 0, None)

def xa_be_leaf_st_ret_imms_b(bs, i, acc):
    if (i >= xa_air_v_nblks(bs)):
        return reverse(acc)
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(bs, i))
        a = xa_air_term_args(tm)
        return xa_be_leaf_st_ret_imms_b(bs, al_wrap((i + 1)), (
            cons(nth(1, head(a)), acc)
            if (al_equal(str(xa_air_term_op(tm)), "ret") and
                pairp(a) and
                pairp(head(a)) and
                al_eq(head(head(a)), sym("imm-i")))
            else acc
        ))

# Round-2 interval-domain cases.
def xa_be_leaf_st_r2_iv_cases():
    top = xa_be_leaf_iv_top()
    umax = xa_be_leaf_iv_umax()
    np = xa_be_leaf_st_an(xa_be_leaf_st_ne_ptr_src(), [cons("p", "tagged-56-ptr")])
    ni = xa_be_leaf_st_an(xa_be_leaf_st_ne_int_src(), [cons("x", "tagged-61-signed")])
    ls = xa_be_leaf_st_an(xa_be_leaf_st_le_self_src(), [cons("n", "tagged-61-signed")])
    ns = xa_be_leaf_st_an(xa_be_leaf_st_nested_src(), [cons("n", "tagged-61-signed")])
    sl = xa_be_leaf_st_an(xa_be_leaf_st_sel32_src(), [cons("x", "tagged-61-signed")])
    mh = xa_be_leaf_iv_xfer("l.umulh", top, top, [sym("var"), "a"], [sym("var"), "b"], "i64")
    mm = xa_be_leaf_iv_xfer(
        "l.umulh",
        xa_be_leaf_iv_const(-1),
        xa_be_leaf_iv_const(-1),
        [sym("imm-i"), -1],
        [sym("imm-i"), -1],
        "i64"
    )
    rf = xa_be_leaf_iv_refine(
        "l.ne",
        xa_be_leaf_iv_norm(0, 576460752303423480, 0, 576460752303423480, True),
        xa_be_leaf_iv_norm(-8, -8, 0, umax, True),
        True
    )
    ru = xa_be_leaf_iv_refine(
        "l.ne",
        xa_be_leaf_iv_norm(-1, 10, 0, umax, None),
        xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), umax, umax, None),
        True
    )
    ub = xa_be_leaf_st_unify(xa_be_leaf_st_umulh_src(), [cons("x", "i64")], "i64")
    return [
        ["r2-ne-computed-neg-singleton-keeps-zero", xa_be_leaf_iv_lo(head(rf)), 0],
        [
            "r2-ne-unsigned-singleton-strips-its-signed-word",
            [xa_be_leaf_iv_lo(head(ru)), xa_be_leaf_iv_uhi(head(ru))],
            [0, 10]
        ],
        [
            "r2-ne-cptr-l-sub-neg-branch-undecided",
            xa_be_leaf_iv_decision(np, xa_be_leaf_iv_bidx(np, "no")),
            None
        ],
        ["r2-ne-cptr-zero-arm-reachable", xa_be_leaf_iv_reached_p(np, xa_be_leaf_iv_bidx(np, "z")), True],
        [
            "r2-ne-int-l-neg-branch-undecided",
            xa_be_leaf_iv_decision(ni, xa_be_leaf_iv_bidx(ni, "yes")),
            None
        ],
        ["r2-ne-int-zero-arm-reachable", xa_be_leaf_iv_reached_p(ni, xa_be_leaf_iv_bidx(ni, "z")), True],
        [
            "r2-umulh-top-top-s-full",
            [xa_be_leaf_iv_lo(mh), xa_be_leaf_iv_hi(mh)],
            [xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax()]
        ],
        ["r2-umulh-top-top-u", [xa_be_leaf_iv_ulo(mh), xa_be_leaf_iv_uhi(mh)], [0, (umax - 1)]],
        [
            "r2-umulh-max-max-not-nonneg",
            [xa_be_leaf_iv_lo(mm), xa_be_leaf_iv_uhi(mm)],
            [xa_be_leaf_iv_smin(), (umax - 1)]
        ],
        [
            "r2-umulh-small-bridges-to-s",
            xa_be_leaf_iv_hi(
                xa_be_leaf_iv_xfer(
                    "l.umulh",
                    xa_be_leaf_iv_norm(0, 3, 0, 3, None),
                    xa_be_leaf_iv_norm(0, 5, 0, 5, None),
                    [sym("var"), "a"],
                    [sym("var"), "b"],
                    "i64"
                )
            ),
            0
        ],
        [
            "r2-umulh-negative-branch-replay-keeps-minus-2",
            (pairp(ub) and al_bool((not (member(-2, xa_be_leaf_st_ret_imms(nth(1, ub))) is None)))),
            True
        ],
        ["r2-le-self-not-a-loop-bound", (ls.get("loops").get(xa_be_leaf_iv_bidx(ls, "h"))).get("f"), None],
        ["r2-le-self-body-undecided", xa_be_leaf_iv_decision(ls, xa_be_leaf_iv_bidx(ls, "body")), None],
        ["r2-le-self-step-reachable", xa_be_leaf_iv_reached_p(ls, xa_be_leaf_iv_bidx(ls, "step")), True],
        [
            "r2-nested-inner-body-reachable",
            xa_be_leaf_iv_reached_p(ns, xa_be_leaf_iv_bidx(ns, "ibody")),
            True
        ],
        ["r2-nested-inner-header-undecided", xa_be_leaf_iv_decision(ns, xa_be_leaf_iv_bidx(ns, "ih")), None],
        [
            "r2-nested-no-stale-ef",
            xa_be_leaf_iv_ef_stale(ns.get("ef"), xa_be_leaf_iv_bidx(ns, "ih"), None),
            None
        ],
        [
            "r2-chk-rejects-stale-bot-ef",
            xa_be_leaf_iv_chk_all(
                map_put(ns, "ef", map_put(ns.get("ef"), (str(xa_be_leaf_iv_bidx(ns, "ih")) + ":1"), sym("bot"))),
                ns.get("rpo")
            ),
            None
        ],
        ["r2-select-i32-top", xa_be_leaf_iv_top_p(xa_be_leaf_iv_base(sl, "s")), True]
    ]

# Neon R1 CRITICAL-4: P4C reads `p + off` on the `off <= 0` arm while the only `wp + wo` sum (with `S lo = 16`) lives
# in the sibling `off > 0` arm, which does not dominate the load; R3 must decline. `p4` (the real `-O2` shape with its
# dominating `(l.gt sum 0)` guard) stays a positive control.
def xa_be_leaf_st_p4_head():
    return [
        "  (func p4c ((p val) (o val)) -> (val)",
        "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
        "    (block entry ((p val) (o val)) (= (l_0 i64) (l.val.bits p)) (= (l_1 i64) (l.and l_0 (i 7))) (= (mgk1 b1) (l.eq l_1 (i 0)))",
        "      (br mgk1 orok_3 orn_1))",
        "    (block orn_1 () (= (mgk3 b1) (l.eq l_1 (i 6))) (br mgk3 orok_3 ortr_4))",
        "    (block ortr_4 () (attrs cold) (trap (sym type)))",
        "    (block orok_3 () (= (l_4 i64) (l.val.bits o)) (= (l_5 i64) (l.and l_4 (i 7))) (= (mgk6 b1) (l.eq l_5 (i 0))) (br mgk6 orok_8 orn_6))",
        "    (block orn_6 () (= (mgk8 b1) (l.eq l_5 (i 6))) (br mgk8 orok_8 ortr_9))",
        "    (block ortr_9 () (attrs cold) (trap (sym type)))",
        "    (block orok_8 () (= (v12 val) (h.const (i 0)) (facts fix)) (= (l_10 b1) (l.eq l_1 (i 0))) (br l_10 lb_0 lb_1))",
        "    (block lb_0 () (= (l_11 b1) (l.gt l_0 (i 0))) (br l_11 thn_10 orfx_25))",
        "    (block lb_1 () (attrs cold) (= (l_12 val) (call.rt (sym rt_b_gt) p v12)) (= (l_13 i64) (l.val.bits l_12))",
        "      (= (l_14 b1) (l.ne l_13 (i 7))) (br l_14 thn_10 orfx_25))",
        "    (block thn_10 () (= (sbm14 i64) (l.tc.load (type i64) (sym sandbox))) (= (sbc15 b1) (l.eq sbm14 (i 2))) (br sbc15 ffcl_12 sbo_14))",
        "    (block sbo_14 () (= (fpw16 i64) (l.val.bits p)) (= (fpt17 i64) (l.and fpw16 (i 7))) (= (fpf18 b1) (l.eq fpt17 (i 0)))",
        "      (br fpf18 ffp_15 ffcl_12))",
        "    (block ffp_15 () (= (fpp19 b1) (l.gt fpw16 (i 0))) (br fpp19 ffo_16 ffcl_12))",
        "    (block ffo_16 () (= (fow20 i64) (l.val.bits o)) (= (fot21 i64) (l.and fow20 (i 7))) (= (fof22 b1) (l.eq fot21 (i 0)))"
    ]

def xa_be_leaf_st_p4_tail():
    return [
        "    (block fff_18 () (= (ffb25 i64) (l.shr fpw16 (i 3))) (= (ffp26 ptr) (l.i64.to.ptr ffb25) (cap ffi)) (= (ffo27 i64) (l.sar fow20 (i 3)))",
        "      (= (ffv28 i64) (l.loadx (type i64) ffp26 ffo27 (i 1) (i 0))) (= (ffh29 i64) (l.shl ffv28 (i 3))) (= (ffk30 i64) (l.sar ffh29 (i 3)))",
        "      (= (ffq31 b1) (l.eq ffk30 ffv28)) (br ffq31 ffok_19 ffcl_12))",
        "    (block ffok_19 () (= (ffx32 val) (l.fix.word ffh29) (attr tag0 t)) (jump ffjn_13 ffx32))",
        "    (block ffcl_12 () (attrs cold) (= (ffc33 val) (call.rt (sym rt_ffi_read_i64) p o) (cap ffi)) (jump ffjn_13 ffc33))",
        "    (block ffjn_13 ((ffr_34 val)) (= (l_15 i64) (l.val.bits ffr_34)) (= (l_16 i64) (l.and l_15 (i 7))) (= (mgk36 b1) (l.eq l_16 (i 0)))",
        "      (br mgk36 orok_23 orn_21))",
        "    (block orn_21 () (= (mgk38 b1) (l.eq l_16 (i 6))) (br mgk38 orok_23 ortr_24))",
        "    (block ortr_24 () (attrs cold) (trap (sym type)))",
        "    (block orok_23 () (ret ffr_34))",
        "    (block orfx_25 () (= (rfx43 val) (h.const (i -1)) (facts fix)) (ret rfx43)))"
    ]

def xa_be_leaf_st_p4c_src():
    return xa_be_leaf_fx_mod(
        xa_append_fast(
            xa_be_leaf_st_p4_head(),
            xa_append_fast(
                [
                    "      (br fof22 okp ffcl_12))",
                    "    (block okp () (= (opos b1) (l.gt fow20 (i 0))) (br opos sib fff_18))",
                    "    (block sib () (= (fsu23 i64) (l.add fpw16 fow20)) (= (r5 val) (h.const (i 5)) (facts fix)) (ret r5))"
                ],
                xa_be_leaf_st_p4_tail()
            )
        )
    )

def xa_be_leaf_st_p4_src():
    return xa_be_leaf_fx_mod(
        xa_append_fast(
            xa_be_leaf_st_p4_head(),
            xa_append_fast(
                [
                    "      (br fof22 ffs_17 ffcl_12))",
                    "    (block ffs_17 () (= (fsu23 i64) (l.add fpw16 fow20)) (= (fsk24 b1) (l.gt fsu23 (i 0))) (br fsk24 fff_18 ffcl_12))"
                ],
                xa_be_leaf_st_p4_tail()
            )
        )
    )

# Sol R1 A2: unused effectful AIR-L results that R10 must never delete and the replay must never let a clone drop.
def xa_be_leaf_st_eff_src(inst):
    return ("(air-module m (func f ((p val)) -> (val) (attrs (effects read write alloc trap sync) (caps ffi))" + " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (b i64) (l.shr w (i 3))) (= (cp ptr) (l.i64.to.ptr b) (cap ffi))" + " " + inst + " (= (r val) (h.const (i 1)) (facts fix)) (ret r))))")

def xa_be_leaf_st_eff_insts():
    return [
        ["o", "l.xadd", "(= (o i64) (l.xadd (type i64) cp (i 0) (i 1)) (ord sc))"],
        ["q", "l.alloc.fill", "(= (q ptr) (l.alloc.fill (i 24) (i 6152) (i 1)))"],
        ["o", "l.cas", "(= (o i64) (l.cas (type i64) cp (i 8) (i 0) (i 1)) (ord sc))"],
        ["s", "l.sys", "(= (s i64) (l.sys getpid))"]
    ]

# Per effectful fixture: R10 refuses the dead result, and a clone with the instruction dropped fails effect accounting.
def xa_be_leaf_st_eff_cases(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        f = xa_be_leaf_st_fn(xa_be_leaf_st_eff_src(nth(2, x)), "")
        ref = xa_be_leaf_rw_of_fn(f, [cons("p", "c-ptr")], "i64")
        return xa_be_leaf_st_eff_cases(tail(xs), cons(
            [
                ("r2-replay-rejects-dropped-unused-" + nth(1, x)),
                xa_be_leaf_ub_effects_ok_p(f, xa_be_leaf_st_drop_op(f, "entry", nth(1, x)), None),
                None
            ],
            cons(
                [("r2-r10-refuses-unused-" + nth(1, x)), xa_be_leaf_rw_r10(ref, nth(0, x)), sym("fail")],
                cons([("r2-effect-class-" + nth(1, x)), xa_be_leaf_rw_effect_op_p(nth(1, x)), True], acc)
            )
        ))

# Sol R1 A3 / Sol R2-M1: R8 cold-block footprints; positive dead boxing and negatives (an effect after a non-terminal
# call, a PURE instruction after the call, a second call, a box stored as a VALUE into a non-box destination, a box
# escaping through the terminator). The single slow call must be the block's last instruction (Sections 3.4-3.5).
def xa_be_leaf_st_r8_src(cold_body):
    return ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc trap) (caps ffi))" + " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0))) (br c ok cl)) (block ok () (ret x))" + " (block cl () (attrs cold) " + cold_body + ") (block sink ((v val)) (ret v))))")

def xa_be_leaf_st_r8(cold_body):
    return xa_be_leaf_rw_r8(
        xa_be_leaf_rw_of_fn(
            xa_be_leaf_st_fn(xa_be_leaf_st_r8_src(cold_body), ""),
            [cons("x", "i64")],
            "i64"
        ),
        "cl"
    )

def xa_be_leaf_st_r8_cases():
    box = "(= (p ptr) (l.alloc (i 16) (i 4312))) (l.store (type i64) p (i 8) w) (= (b val) (l.tag p (i 5)))"
    q = "(= (qb i64) (l.shr w (i 3))) (= (q ptr) (l.i64.to.ptr qb) (cap ffi))"
    return [
        [
            "r2-r8-dead-boxing-accepted",
            al_eq(xa_be_leaf_st_r8((box + " (= (r val) (call.rt (sym rt_ffi_write_f64) x b)) (ret r)")), sym("fail")),
            None
        ],
        [
            "r2-r8-trap-block-accepted",
            al_eq(xa_be_leaf_st_r8("(= (k i64) (l.add w (i 8))) (trap (sym type))"), sym("fail")),
            None
        ],
        [
            "r2-r8-effect-after-call-declines",
            xa_be_leaf_st_r8((q + " (= (r val) (call.rt (sym rt_b_gt) x x)) (l.store (type i64) q (i 0) w) (ret r)")),
            sym("fail")
        ],
        [
            "r2-r8-second-call-declines",
            xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (r2 val) (call.rt (sym rt_b_gt) r x)) (ret r2)"),
            sym("fail")
        ],
        [
            "r2-r8-box-stored-as-value-declines",
            xa_be_leaf_st_r8((box + " " + q + " (l.store (type i64) q (i 0) b) (= (r val) (call.rt (sym rt_b_gt) x x)) (ret r)")),
            sym("fail")
        ],
        [
            "r2-r8-box-escapes-terminator-declines",
            xa_be_leaf_st_r8((box + " (= (r val) (call.rt (sym rt_b_gt) x b)) (jump sink b)")),
            sym("fail")
        ],
        [
            "r2-r8-no-call-no-trap-declines",
            xa_be_leaf_st_r8("(= (k i64) (l.add w (i 8))) (jump ok)"),
            sym("fail")
        ],
        [
            "r3-r8-pure-add-after-call-declines",
            xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (k i64) (l.add w (i 8))) (ret r)"),
            sym("fail")
        ],
        [
            "r3-r8-pure-after-call-then-jump-declines",
            xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (k i64) (l.shr w (i 3))) (jump sink r)"),
            sym("fail")
        ],
        [
            "r3-r8-pure-before-terminal-call-accepted",
            al_eq(xa_be_leaf_st_r8("(= (k i64) (l.add w (i 8))) (= (r val) (call.rt (sym rt_b_gt) x x)) (ret r)"), sym("fail")),
            None
        ],
        [
            "r3-r8-terminal-call-then-jump-accepted",
            al_eq(xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (jump sink r)"), sym("fail")),
            None
        ]
    ]

# Sol R1 C4: a chain of nb blocks whose entry holds ni dead pure instructions and whose last block returns a constant
# (ni + 1 AIR-L instructions in all).
def xa_be_leaf_st_chain_src(nb, ni):
    return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val))" + xa_be_leaf_st_dead_insts(ni, 0, "") + (" (jump c1))" if (nb > 1) else " (= (r val) (h.const (i 1))) (ret r))") + xa_be_leaf_st_chain_blks(1, nb, "") + "))")

def xa_be_leaf_st_dead_insts(n, k, acc):
    if (k >= n):
        return acc
    else:
        return xa_be_leaf_st_dead_insts(n, al_wrap((k + 1)), (acc + " (= (d" + str(k) + " i64) (l.add (i " + str(k) + ") (i 1)))"))

def xa_be_leaf_st_chain_blks(k, nb, acc):
    if (k >= nb):
        return acc
    elif al_num_eq(k, al_wrap((nb - 1))):
        return (acc + " (block c" + str(k) + " () (= (r val) (h.const (i 1))) (ret r))")
    else:
        return xa_be_leaf_st_chain_blks(al_wrap((k + 1)), nb, (acc + " (block c" + str(k) + " () (jump c" + str(al_wrap((k + 1))) + "))"))

def xa_be_leaf_st_chain(nb, ni):
    return xa_be_leaf_st_unify(xa_be_leaf_st_chain_src(nb, ni), [cons("x", "i64")], "i64")

# Wave 4C post-unbox size-cap helpers: `k` data-dependent non-collapsible `br` steps (`2k + 1` live blocks) and
# `n` live chained `l.add` instructions (`n + 2` live AIR-L insts in 1 block).
def xa_be_leaf_st_brchain_src(k):
    return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" + " (jump b0))" + xa_be_leaf_st_brchain_blks(0, k, "") + "))")

def xa_be_leaf_st_brchain_blks(i, k, acc):
    if (i >= k):
        return (acc + " (block b" + str(i) + " () (ret x))")
    else:
        return xa_be_leaf_st_brchain_blks(al_wrap((i + 1)), k, (acc + " (block b" + str(i) + " () (= (c" + str(i) + " b1) (l.eq w (i " + str(al_wrap((al_wrap((i + 1)) * 8))) + ")))" + " (br c" + str(i) + " t" + str(i) + " b" + str(al_wrap((i + 1))) + "))" + " (block t" + str(i) + " () (= (r" + str(i) + " val) (h.const (i " + str(i) + "))) (ret r" + str(i) + "))"))

def xa_be_leaf_st_liveinst_src(n):
    return ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (a0 i64) (l.val.bits x))" + xa_be_leaf_st_live_adds(1, n, "") + " (= (r val) (l.fix.word a" + str(n) + ")) (ret r))))")

def xa_be_leaf_st_live_adds(i, n, acc):
    if (i > n):
        return acc
    else:
        return xa_be_leaf_st_live_adds(al_wrap((i + 1)), n, (acc + " (= (a" + str(i) + " i64) (l.add a" + str(al_wrap((i - 1))) + " (i 8)))"))

def xa_be_leaf_st_size_cases():
    c96 = xa_be_leaf_st_chain(96, 0)
    f385 = xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(385, 0), "")
    f769 = xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(769, 0), "")
    md_str_mod = tail(xa_air_parse_str("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block entry ((x val)) (= (k val) (h.const (data s0))) (ret x))))"))
    md_str_fn = head(xa_air_mod_funcs(md_str_mod))
    md_str_md = xa_be_leaf_mod_data_pack(xa_air_mod_data(md_str_mod))
    md_live_mod = tail(xa_air_parse_str("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block entry ((x val)) (= (k val) (h.const (data s0))) (ret k))))"))
    md_live_fn = head(xa_air_mod_funcs(md_live_mod))
    md_live_md = xa_be_leaf_mod_data_pack(xa_air_mod_data(md_live_mod))
    c512 = xa_be_leaf_st_chain(512, 0)
    mref = (
        xa_be_leaf_ub_replay(
            xa_be_leaf_rw_of_fn(
                xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(512, 0), ""),
                [cons("x", "i64")],
                "i64"
            ),
            nth(2, c512)
        )
        if pairp(c512)
        else None
    )
    return [
        ["r2-cap-96-blocks-accepted", pairp(c96), True],
        ["w4c-cap-pre-512-blocks-collapses-accepted", pairp(c512), True],
        [
            "w4c-cap-pre-512-idx-clean",
            (
                mapp(mref) and
                (
                    al_bool(al_num_eq(xa_list_len(mref.get("order")), 1)) and
                    al_bool(al_num_eq(al_len(mref.get("pc")), 0))
                )
            ),
            True
        ],
        ["w4e-cap-pre-768-blocks-collapses-accepted", pairp(xa_be_leaf_st_chain(768, 0)), True],
        ["w4e-cap-pre-769-blocks-declines", xa_be_leaf_st_chain(769, 0), None],
        ["w4e-cap-pre-4096-insts-dce-accepted", pairp(xa_be_leaf_st_chain(2, 4095)), True],
        ["w4e-cap-pre-4097-insts-declines", xa_be_leaf_st_chain(2, 4096), None],
        [
            "w4d-cap-post-383-live-blocks-accepted",
            pairp(xa_be_leaf_st_unify(xa_be_leaf_st_brchain_src(191), [cons("x", "i64")], "i64")),
            True
        ],
        [
            "w4d-cap-post-385-live-blocks-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_brchain_src(192), [cons("x", "i64")], "i64"),
            None
        ],
        [
            "w4d-cap-post-3000-live-insts-accepted",
            pairp(xa_be_leaf_st_unify(xa_be_leaf_st_liveinst_src(3000), [cons("x", "i64")], "i64")),
            True
        ],
        [
            "w4d-cap-post-3073-live-insts-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_liveinst_src(3073), [cons("x", "i64")], "i64"),
            None
        ],
        [
            "w4c-r3-dead-nonbigint-data-accepted",
            pairp(xa_be_leaf_unify_data(md_str_fn, [cons("x", "i64")], "i64", md_str_md)),
            True
        ],
        [
            "w4c-r3-live-nonbigint-data-declines",
            xa_be_leaf_unify_data(md_live_fn, [cons("x", "i64")], "i64", md_live_md),
            None
        ],
        ["r2-cap-size-ok-385-blocks", xa_be_leaf_ub_size_ok_p(f385), None],
        ["w4e-cap-pre-size-ok-769-blocks", xa_be_leaf_ub_pre_size_ok_p(f769), None],
        [
            "r2-cap-validator-rejects-oversize-fn-pre",
            (
                xa_be_leaf_ub_verify_fn(f769, nth(1, c96), [cons("x", "i64")], "i64", nth(2, c96))
                if pairp(c96)
                else sym("no-clone")
            ),
            None
        ],
        [
            "w4c-cap-validator-rejects-oversize-lfn",
            (
                xa_be_leaf_ub_verify_fn(
                    xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(96, 0), ""),
                    f385,
                    [cons("x", "i64")],
                    "i64",
                    nth(2, c96)
                )
                if pairp(c96)
                else sym("no-clone")
            ),
            None
        ],
        [
            "r2-cap-validator-accepts-96",
            (
                xa_be_leaf_ub_verify_fn(
                    xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(96, 0), ""),
                    nth(1, c96),
                    [cons("x", "i64")],
                    "i64",
                    nth(2, c96)
                )
                if pairp(c96)
                else sym("no-clone")
            ),
            True
        ]
    ]

# Scaling guards: linear iv visits on a 301-block multi-`l.val.bits` DAG, and `"r6-an"` invalidation on non-R6 steps.
def xa_be_leaf_st_alias_dag_blks(i, k, acc):
    if (i >= k):
        return (acc + " (block b" + str(i) + " () (ret x))")
    else:
        return xa_be_leaf_st_alias_dag_blks(al_wrap((i + 1)), k, (acc + " (block b" + str(i) + " () (= (w" + str(i) + " i64) (l.val.bits x)) (= (c" + str(i) + " b1) (l.eq w" + str(i) + " (i " + str(al_wrap((al_wrap((i + 1)) * 8))) + ")))" + " (br c" + str(i) + " t" + str(i) + " b" + str(al_wrap((i + 1))) + "))" + " (block t" + str(i) + " () (= (r" + str(i) + " val) (h.const (i " + str(i) + "))) (ret r" + str(i) + "))"))

def xa_be_leaf_st_scale_cases():
    dag_src = ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b0))" + xa_be_leaf_st_alias_dag_blks(0, 150, "") + "))")
    dag_fn = xa_be_leaf_st_fn(dag_src, "")
    dag_an = xa_be_leaf_iv_analyze(dag_fn, map_put({}, "x", xa_be_leaf_iv_seed("tagged-61-signed")))
    r6_src = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (dead i64) (l.add w (i 8))) (= (c b1) (l.eq w (i 8))) (br c t0 b1)) (block t0 () (= (r0 val) (h.const (i 1))) (ret r0)) (block b1 () (ret x))))"
    r0 = xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(r6_src, ""), [cons("x", "i64")], "i64")
    r1 = xa_be_leaf_ub_step(r0, [1, sym("r6"), "t0"])
    r2 = (sym("fail") if al_eq(r1, sym("fail")) else xa_be_leaf_ub_step(r1, [1, sym("r10"), "dead"]))
    r3 = (sym("fail") if al_eq(r2, sym("fail")) else xa_be_leaf_ub_step(r2, [1, sym("r6"), "b1"]))
    return [
        [
            "iv-dependents-ck-301-lvalbits-dag-succeeds",
            (al_bool((not al_eq(dag_an, sym("fail")))) and mapp(dag_an)),
            True
        ],
        [
            "r6-an-cached-after-inplace-r6",
            (al_bool((not al_eq(r1, sym("fail")))) and al_bool((not (r1.get("r6-an") is None)))),
            True
        ],
        [
            "r6-an-cleared-by-non-r6-step",
            (al_bool((not al_eq(r2, sym("fail")))) and al_bool((r2.get("r6-an") is None))),
            True
        ],
        [
            "r6-after-non-r6-step-reproves",
            (al_bool((not al_eq(r3, sym("fail")))) and al_bool((not (r3.get("r6-an") is None)))),
            True
        ]
    ]

# Self-compare rf-map 'bot normalization (l.lt x x on [0, 1]) and R6 post-effect block rejection.
def xa_be_leaf_st_r735_cases():
    sc_src = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (y i64) (l.and w (i 1))) (= (c b1) (l.lt y y)) (br c bad ok)) (block bad () (ret x)) (block ok () (= (r val) (h.const (i 1))) (ret r))))"
    sc_fn = xa_be_leaf_st_fn(sc_src, "")
    sc_an = xa_be_leaf_iv_analyze(sc_fn, map_put({}, "x", xa_be_leaf_iv_seed("tagged-61-signed")))
    sc_bi = (None if al_eq(sc_an, sym("fail")) else xa_be_leaf_iv_br_info(sc_an, 0))
    r6_src = "(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects write) (caps ffi)) (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p)) (= (b i64) (l.shr wp (i 3))) (= (q ptr) (l.i64.to.ptr b) (cap ffi)) (l.store (type i32) q (i 0) wp) (ret x))))"
    r6_ref = xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(r6_src, ""), [cons("p", "c-ptr"), cons("x", "i64")], "u32")
    return [
        ["rf-map-same-key-bot-normalized", (pairp(sc_bi) and al_eq(nth(1, sc_bi), sym("bot"))), True],
        ["rf-map-same-key-proves-false", (pairp(sc_bi) and al_eq(nth(0, sc_bi), sym("false"))), True],
        ["r6-rejects-chk-bail-after-own-block-store", xa_be_leaf_rw_r6(r6_ref, "entry"), sym("fail")]
    ]

# Wave 4E adversarial regression pins (R5u64a fake head / unchecked fast-arm / nc==4 side effect / maybe-rebox cm /
# non-deleted head l.select; R5s aliased mutable subtag-104 vector).
def xa_be_leaf_st_w4e_rt_cases():
    md = xa_be_leaf_mod_data_pack([["bg_u64max", "bigint", 18446744073709551615], ["bg_smin", "bigint", -9223372036854775808]])
    p_fa = ("(air-module m (data bg_u64max bigint 18446744073709551615) (data bg_smin bigint -9223372036854775808)" + " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))" + "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (ks val) (h.const (data bg_smin)))" + "   (= (u val) (call.rt (sym rt_div2) ku n)) (= (xw i64) (l.val.bits x)) (= (xs i64) (l.sar xw (i 3)))" + "   (= (xt i64) (l.and xs (i 7))) (= (xc b1) (l.eq xt (i 0))) (br xc fn cn))" + "  (block fn () (= (k0 val) (h.const (i 0))) (jump jn k0))" + "  (block cn () (attrs cold) (= (ad val) (call.rt (sym rt_add2) ks u)) (jump jn ad))" + "  (block jn ((rv val)) (= (rw i64) (l.val.bits rv)) (= (rt i64) (l.and rw (i 7))) (= (rc b1) (l.eq rt (i 0))) (br rc cf cc))" + "  (block cf () (= (fc b1) (l.lt rw (i 0))) (br fc r1 r0))" + "  (block cc () (attrs cold) (= (z1 val) (h.const (i 0))) (= (cr val) (call.rt (sym rt_b_lt) rv z1))" + "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))" + "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))" + "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))")
    p_fc = ("(air-module m (data bg_u64max bigint 18446744073709551615)" + " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))" + "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))" + "   (= (xw i64) (l.val.bits x)) (= (xs i64) (l.sar xw (i 3))) (= (xt i64) (l.and xs (i 7))) (= (xc b1) (l.eq xt (i 0))) (br xc cf cc))" + "  (block cf () (= (fc b1) (l.eq xw (i 80))) (br fc r1 r0))" + "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_lt) u n))" + "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))" + "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))" + "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))")
    p_rc = ("(air-module m (data bg_u64max bigint 18446744073709551615)" + " (func f ((n val) (m val) (b val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block entry ((n val) (m val) (b val)) (= (nw i64) (l.val.bits n)) (= (mw i64) (l.val.bits m))" + "   (= (bw i64) (l.val.bits b)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b0 bad))" + "  (block b0 () (= (c1 b1) (l.gt mw (i 0))) (br c1 b0b bad))" + "  (block b0b () (= (c2 b1) (l.ge bw (i 0))) (br c2 b1 bad))" + "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u1 val) (call.rt (sym rt_div2) ku n)) (jump b2))" + "  (block b2 () (= (u2 val) (call.rt (sym rt_div2) ku m)) (= (uw i64) (l.val.bits u1)) (= (orw i64) (l.or uw bw))" + "   (= (tg i64) (l.and orw (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))" + "  (block cf () (= (fc b1) (l.lt uw bw)) (br fc (jn u1) (jn u2)))" + "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_lt) u1 b)) (= (cw i64) (l.val.bits cr))" + "   (= (cc0 b1) (l.ne cw (i 7))) (br cc0 (jn u1) (jn u2)))" + "  (block jn ((c val)) (= (cw2 i64) (l.val.bits c)) (= (orw2 i64) (l.or cw2 bw)) (= (tg2 i64) (l.and orw2 (i 7)))" + "   (= (tc2 b1) (l.eq tg2 (i 0))) (br tc2 cf2 cc2))" + "  (block cf2 () (= (fc2 b1) (l.lt cw2 bw)) (br fc2 r1 r0))" + "  (block cc2 () (attrs cold) (= (cr2 val) (call.rt (sym rt_b_lt) c b)) (= (cw3 i64) (l.val.bits cr2))" + "   (= (cc20 b1) (l.ne cw3 (i 7))) (br cc20 r1 r0))" + "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))" + "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))")
    p_hs = ("(air-module m (data bg_u64max bigint 18446744073709551615)" + " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))" + "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))" + "   (= (s val) (l.select c0 u x)) (ret s))" + "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))")
    p_vm = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + " (block entry ((x val)) (= (p ptr) (l.alloc (i 32) (i 8296))) (l.store (type i64) p (i 8) (i 2))" + "  (l.store (type val) p (i 16) x) (l.store (type val) p (i 24) x) (= (b val) (l.tag p (i 5))) (jump b1 b))" + " (block b1 ((al val)) (= (k99 val) (h.const (i 99))) (l.store (type val) al (i 11) k99)" + "  (= (v val) (l.load (type val) b (i 11))) (ret v))))")
    p_nc4 = ("(air-module m (data bg_u64max bigint 18446744073709551615)" + " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))" + "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))" + "   (= (uw i64) (l.val.bits u)) (= (ow i64) (l.or uw nw)) (= (tg i64) (l.and ow (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))" + "  (block cf () (= (fc b1) (l.lt uw nw)) (br fc r1 r0))" + "  (block cc () (attrs cold) (= (sd val) (call.rt (sym rt_b_println) x)) (= (cr val) (call.rt (sym rt_b_lt) u n))" + "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))" + "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))" + "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))")
    p_ge = ("(air-module m (data bg_u64max bigint 18446744073709551615)" + " (func f ((n val) (b val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block entry ((n val) (b val)) (= (nw i64) (l.val.bits n)) (= (bw i64) (l.val.bits b))" + "   (= (c0 b1) (l.gt nw (i 0))) (br c0 b0 bad))" + "  (block b0 () (= (c1 b1) (l.ge bw (i 0))) (br c1 b1 bad))" + "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))" + "   (= (uw i64) (l.val.bits u)) (= (ow i64) (l.or uw bw)) (= (tg i64) (l.and ow (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))" + "  (block cf () (= (fc b1) (l.ge uw bw)) (br fc (jn u) (jn b)))" + "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_ge) u b)) (= (cw i64) (l.val.bits cr))" + "   (= (cc0 b1) (l.ne cw (i 7))) (br cc0 (jn u) (jn b)))" + "  (block jn ((rv val)) (ret rv)) (block bad () (= (vb val) (h.const (i -1))) (ret vb))))")
    return [
        [
            "w4e-rt-r5u64a-fake-head-arith-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(p_fa, ""),
                    [cons("n", "int"), cons("x", "int")],
                    "i64",
                    xa_be_leaf_md_bigs(md)
                )
            ),
            sym("fail")
        ],
        [
            "w4e-rt-r5u64a-fake-head-cmp-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(p_fc, ""),
                    [cons("n", "int"), cons("x", "int")],
                    "i64",
                    xa_be_leaf_md_bigs(md)
                )
            ),
            sym("fail")
        ],
        [
            "w4e-rt-r5u64a-cmp-nc4-sideeff-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(p_nc4, ""),
                    [cons("n", "int"), cons("x", "int")],
                    "i64",
                    xa_be_leaf_md_bigs(md)
                )
            ),
            sym("fail")
        ],
        [
            "w4e-rt-r5u64a-cmp-nonrebox-arm-escape-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(p_ge, ""),
                    [cons("n", "int"), cons("b", "int")],
                    "i64",
                    xa_be_leaf_md_bigs(md)
                )
            ),
            sym("fail")
        ],
        [
            "w4e-rt-r5u64a-rebox-cm-param-accepts-clean",
            pairp(
                xa_be_leaf_unify_data(
                    xa_be_leaf_st_fn(p_rc, ""),
                    [cons("n", "int"), cons("m", "int"), cons("b", "int")],
                    "i64",
                    md
                )
            ),
            True
        ],
        [
            "w4e-rt-r5u64a-head-select-escape-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(p_hs, ""),
                    [cons("n", "int"), cons("x", "int")],
                    "i64",
                    xa_be_leaf_md_bigs(md)
                )
            ),
            sym("fail")
        ],
        [
            "w4e-rt-r5s-aliased-vec-mut-declines",
            xa_be_leaf_rw_r5s(
                xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(p_vm, ""), [cons("x", "int")], "i64", {}),
                "p"
            ),
            sym("fail")
        ]
    ]

# Round-2 rewrite / replay / admission cases.
def xa_be_leaf_st_r2_rw_cases():
    p4 = xa_be_leaf_st_unify(xa_be_leaf_st_p4_src(), [cons("p", "c-ptr"), cons("o", "i32")], "int")
    p4c = xa_be_leaf_st_unify(xa_be_leaf_st_p4c_src(), [cons("p", "c-ptr"), cons("o", "i32")], "int")
    xadd = xa_be_leaf_st_unify(xa_be_leaf_st_eff_src(nth(2, head(xa_be_leaf_st_eff_insts()))), [cons("p", "c-ptr")], "i64")
    return xa_append_fast(
        [
            [
                "r2-p4-dominating-sum-guard-r3",
                (pairp(p4) and al_bool((not (member("r3", xa_be_leaf_st_rules(nth(2, p4))) is None)))),
                True
            ],
            ["r2-p4c-sibling-sum-declines", p4c, None],
            ["r2-live-unused-xadd-declines", xadd, None],
            [
                "r2-effects-ok-identity",
                (
                    lambda f:
                        xa_be_leaf_ub_effects_ok_p(f, f, None)
                )(xa_be_leaf_st_fn(xa_be_leaf_st_eff_src(nth(2, head(xa_be_leaf_st_eff_insts()))), "")),
                True
            ],
            ["r2-pure-op-whitelist-l-add", xa_be_leaf_rw_pure_op_p("l.add"), True],
            ["r2-unknown-op-effectful", xa_be_leaf_rw_effect_op_p("l.future.op"), True],
            ["r2-fp-op-effectful", xa_be_leaf_rw_effect_op_p("l.fadd"), True]
        ],
        xa_append_fast(
            xa_be_leaf_st_eff_cases(xa_be_leaf_st_eff_insts(), None),
            xa_append_fast(
                xa_be_leaf_st_r8_cases(),
                xa_append_fast(
                    xa_be_leaf_st_size_cases(),
                    xa_append_fast(
                        xa_be_leaf_st_scale_cases(),
                        xa_append_fast(xa_be_leaf_st_r735_cases(), xa_be_leaf_st_w4e_rt_cases())
                    )
                )
            )
        )
    )

# All Part A and Part B self-tests: "OK <n>" or raises.
def xa_be_leaf_selftest_all():
    a = xa_be_leaf_iv_selftest()
    b = xa_be_leaf_unify_selftest()
    c = xa_be_leaf_replay_selftest()
    d = xa_be_leaf_verify_selftest()
    e = xa_be_leaf_backend_selftest()
    f = xa_be_leaf_partc_selftest()
    return ("OK iv=" + a + " unify=" + b + " replay=" + c + " verify=" + d + " backend=" + e + " partc=" + f)

