# [Alien pure view (python) | 150 fns, 0 structs | 0 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Leader flags of v[i, n): index 0, every label and every instruction after a branch, return or trap.
# local
def xav_a64_csp_leaders(v: list[Any], i: int, n: int, prev_br: bool, acc: list[Any]) -> list[Any]:
    if (i >= n):
        return reverse(acc)
    else:
        ld = (
            True
            if al_num_eq(i, 0)
            else (prev_br if al_truthy(prev_br) else al_eq(head(al_at(v, i)), sym("lbl")))
        )
        return xav_a64_csp_leaders(v, al_wrap((i + 1)), n, xav_a64_csp_br_p(al_at(v, i)), (cons(i, acc) if al_truthy(ld) else acc))

# Machine CFG of `v`: `(vec starts ends block-of-index succs preds refs)` over the basic blocks starting at the leaders
# (successors: fallthrough, local branch targets, and for `br` the arm labels of its jump table among the entry's
# manifests `jl`, xav-a64-csp-br-table); `refs` is the set of every atom an instruction operand or a jump table names
# (the labels a block without predecessors may still be entered through).
# local
def xav_a64_csp_cfg(v: list[Any], jl: Any) -> list[Any]:
    n = al_len(v)
    sv = vec(*(xav_a64_csp_leaders(v, 0, n, None, None)))
    nb = al_len(sv)
    ev = vec(*(xav_a64_csp_ends(sv, 1, nb, n, None)))
    bo = xav_a64_csp_range_vec(xav_a64_csp_blk_ranges(sv, ev, al_wrap((nb - 1)), None), n)
    lm = xav_a64_csp_lbl_map(v, 0, n, {})
    su = vec(*(xav_a64_csp_succ_list(v, sv, ev, bo, lm, jl, 0, nb, None)))
    return [
        sv,
        ev,
        bo,
        su,
        vec(*(xav_a64_csp_map_list(xav_a64_csp_preds(su, 0, nb, {}), al_wrap((nb - 1)), None, None))),
        xav_a64_csp_atoms(jl, xav_a64_csp_op_atoms(v, 0, n, {}))
    ]

# `m` with every atom of the operands of the non-label instructions of v[i, n).
# local
def xav_a64_csp_op_atoms(v: list[Any], i: int, n: int, m: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return m
    elif al_eq(head(al_at(v, i)), sym("lbl")):
        return xav_a64_csp_op_atoms(v, al_wrap((i + 1)), n, m)
    else:
        return xav_a64_csp_op_atoms(v, al_wrap((i + 1)), n, xav_a64_csp_atoms(tail(al_at(v, i)), m))

# `m` with every string and fixnum atom of the tree `x`.
# local
def xav_a64_csp_atoms(x, m: dict[Any, Any]) -> dict[Any, Any]:
    if (stringp(x) or al_truthy(fixnump(x))):
        return map_put(m, x, True)
    elif pairp(x):
        return xav_a64_csp_atoms(tail(x), xav_a64_csp_atoms(head(x), m))
    else:
        return m

# Block end indices (exclusive): the next leader, `n` for the last block.
# local
def xav_a64_csp_ends(sv: list[Any], i: int, nb: int, n: int, acc: list[Any]) -> list[Any]:
    if (i > nb):
        return reverse(acc)
    else:
        return xav_a64_csp_ends(sv, al_wrap((i + 1)), nb, n, cons((al_at(sv, i) if (i < nb) else n), acc))

# Ascending `(start end bid)` ranges of the blocks 0 .. `b`, onto `acc` (for the block-of-index vector).
# local
def xav_a64_csp_blk_ranges(sv: list[Any], ev: list[Any], b: int, acc: list[Any]) -> list[Any]:
    if (b < 0):
        return acc
    else:
        return xav_a64_csp_blk_ranges(sv, ev, al_wrap((b - 1)), cons([al_at(sv, b), al_at(ev, b), b], acc))

# Successor lists of blocks [b, nb).
# local
def xav_a64_csp_succ_list(v: list[Any], sv: list[Any], ev: list[Any], bo: list[Any], lm: dict[Any, Any], jl: Any, b: int, nb: int, acc: list[Any]) -> list[Any]:
    if (b >= nb):
        return reverse(acc)
    else:
        li = al_at(v, al_wrap((al_at(ev, b) - 1)))
        tgt = xav_a64_csp_br_tgt(li)
        ti = (-1 if (tgt is None) else al_map_get_or(lm, tgt, -1))
        s1 = (
            None
            if (al_truthy(xav_a64_csp_uncond_p(li)) or (al_wrap((b + 1)) >= nb))
            else [al_wrap((b + 1))]
        )
        s2 = (cons(al_at(bo, ti), s1) if (ti >= 0) else s1)
        s3 = (
            xav_list_fold(
                (lambda a, l: (cons(al_at(bo, lm.get(l)), a) if (l in lm) else a)),
                s2,
                xav_a64_csp_br_table(v, al_wrap((al_at(ev, b) - 2)), al_at(sv, b), jl)
            )
            if al_eq(head(li), sym("br"))
            else s2
        )
        return xav_a64_csp_succ_list(v, sv, ev, bo, lm, jl, al_wrap((b + 1)), nb, cons(s3, acc))

# Arm labels of the jump table a `br` dispatches through: the table named by the nearest `adr-lbl` of a jump-table
# label in its block (v[j] back to the block start `s`), every label of every table `jl` when none is found.
# local
def xav_a64_csp_br_table(v: list[Any], j: int, s: int, jl: Any) -> list[Any]:
    if (j < s):
        return xav_a64_csp_jt_lbls(jl, None)
    elif (al_truthy(member(head(al_at(v, j)), [sym("adr-lbl"), sym("adr-lbl-add")])) and
        stringp(xav_i2(al_at(v, j)))):
        t1 = xav_list_fold(
            (lambda acc, tb: (tb if ((acc is None) and pairp(tb) and al_equal(head(tb), xav_i2(al_at(v, j)))) else acc)),
            None,
            (jl if pairp(jl) else None)
        )
        if pairp(t1):
            return xav_a64_csp_jt_lbls(tail(t1), None)
        else:
            return xav_a64_csp_jt_lbls(jl, None)
    else:
        return xav_a64_csp_br_table(v, al_wrap((j - 1)), s, jl)

# Predecessor lists (a `bid -> list` map) from the successor lists.
# local
def xav_a64_csp_preds(su: list[Any], b: int, nb: int, pm: dict[Any, Any]) -> dict[Any, Any]:
    if (b >= nb):
        return pm
    else:
        return xav_a64_csp_preds(su, al_wrap((b + 1)), nb, xav_list_fold((lambda p, s: map_put(p, s, cons(b, al_map_get_or(p, s, None)))), pm, al_at(su, b)))

# Local labels named by the entry's jump-table manifests (any string inside them).
# local
def xav_a64_csp_jt_lbls(x: Any, acc: list[Any]) -> list[Any]:
    if stringp(x):
        return cons(x, acc)
    elif pairp(x):
        return xav_a64_csp_jt_lbls(tail(x), xav_a64_csp_jt_lbls(head(x), acc))
    else:
        return acc

# Rename alists, in application order, for the CFG edge ending at index `j - 1` (owner `o`) into the start of AIR block
# `bid` (`ax` = `(vec af fparams-layout owners aliases hot-map machine-vector param-registers tc-params gc-names consts)`): the edge
# arguments of the owner block's edge to `bid`
# become the block's parameters when the owner is its terminator or the last of its instructions with code, through a
# chain of codeless blocks when the owner block reaches `bid` only through them (their code fused away, so the machine
# edge skips them). When the owner block reaches `bid` by no such path but has a single successor and the edge leaves the
# owner's range (target owner `tw`), the edge goes to that successor (a pass may own its entry label by another block,
# such as a shrink-wrapped loop header). From the prologue into the entry block the function parameters' entry
# registers become the parameters.
# local
def xav_a64_csp_edge_ren(ax: list[Any], o: Any, bid: int, tw) -> list[Any]:
    af = al_at(ax, 0)
    if ((o is None) and al_num_eq(bid, 0)):
        return [al_at(ax, 1)]
    elif (o is None):
        ch = xav_a64_csp_edge_path(ax, 0, bid, 4)
        if al_eq(ch, sym("none")):
            return None
        else:
            return ch
    elif (not (vecp(o) and
        (not al_truthy(al_at(o, 3))) and
        al_truthy((
            lambda ni:
                (
                    True
                    if (not al_num_eq(al_at(o, 0), bid))
                    else (
                        True
                        if al_num_eq(al_at(o, 1), ni)
                        else xav_a64_csp_empty_between_p(al_at(ax, 4), al_at(o, 0), al_wrap((al_at(o, 1) + 1)), al_wrap((ni + 1)))
                    )
                )
        )(al_len(al_at(al_at(al_at(af, 10), al_at(o, 0)), 6)))))):
        return None
    else:
        ch = xav_a64_csp_edge_path(ax, al_at(o, 0), bid, 4)
        es = al_at(al_at(af, 7), al_at(o, 0))
        one = (
            al_eq(ch, sym("none")) and
            (pairp(es) and (al_bool((tail(es) is None)) and al_bool((not al_equal(tw, o)))))
        )
        if (not al_eq(ch, sym("none"))):
            return ch
        elif al_truthy(one):
            c2 = xav_a64_csp_edge_path(ax, al_at(o, 0), head(head(es)), 4)
            if al_eq(c2, sym("none")):
                return None
            else:
                return c2
        else:
            return xav_a64_csp_pred_edge_ren(ax, al_at(o, 0), bid)

# Rename alists of the AIR path from block `x` to block `bid`: the direct edge, else the shortest path through codeless
# blocks (breadth first, each block once), or `none`.
# local
def xav_a64_csp_edge_path(ax: list[Any], x: int, bid: int, fuel: int) -> Any:
    return xav_a64_csp_edge_paths(ax, x, bid)

# True when the hot ranges of block `bid` from position `i` through its terminator hold labels and unconditional
# branches only (`ax` slot 5: the machine vector): a block whose code a pass threaded or fused away, or whose only code
# is the jump a threaded branch skips (no data effect lies on the skipped path).
# local
def xav_a64_csp_codeless_p(ax: list[Any], bid: int, i: int) -> bool:
    ni = al_len(al_at(al_at(al_at(al_at(ax, 0), 10), bid), 6))
    h = al_map_get_or(al_at(ax, 4), xav_a64_csp_pk(bid, i), None)
    if (i > ni):
        return True
    elif (pairp(h) and (not al_truthy(xav_a64_csp_lbls_only_p(al_at(ax, 5), nth(0, h), nth(1, h))))):
        return None
    else:
        return xav_a64_csp_codeless_p(ax, bid, al_wrap((i + 1)))

# True when v[s, e) holds labels and unconditional `b` branches only.
# local
def xav_a64_csp_lbls_only_p(v: list[Any], s: int, e: int) -> bool:
    if (s >= e):
        return True
    elif (not al_truthy(member(head(al_at(v, s)), [sym("lbl"), sym("b")]))):
        return None
    else:
        return xav_a64_csp_lbls_only_p(v, al_wrap((s + 1)), e)

# Rename alist of the edges `es` into block `bid`: the first edge's, plus the register-specific pairs of every further
# edge to `bid` (a two-way branch into one block with different arguments: the register holding an argument decides, or
# a fresh word there, the branchless select of the two, `(sel . 0)`).
# local
def xav_a64_csp_edges_ren(ax: list[Any], es: list[Any], bid: int) -> list[Any]:
    ps = al_at(al_at(al_at(al_at(ax, 0), 10), bid), 2)
    n = xav_a64_csp_edges_to(es, bid, 0)
    al = head(xav_list_fold(
        (lambda acc, e: (acc if (not al_num_eq(head(e), bid)) else (cons(xav_a64_csp_arg_ren(tail(e), ps, head(acc), ax, al_bool(al_num_eq(n, 1))), True) if (not al_truthy(tail(acc))) else cons(xav_a64_csp_arg_ren(tail(e), ps, head(acc), ax, None), True)))),
        cons(None, None),
        es
    ))
    if (n > 1):
        return xav_a64_csp_add_sel_pairs(al)
    else:
        return al

# Number of the edges of `es` into block `bid`, plus `k`.
# local
def xav_a64_csp_edges_to(es: list[Any], bid: int, k: int) -> int:
    if (es is None):
        return k
    elif al_num_eq(head(head(es)), bid):
        return xav_a64_csp_edges_to(tail(es), bid, al_wrap((k + 1)))
    else:
        return xav_a64_csp_edges_to(tail(es), bid, k)

# Rename chain from the search root to block `u` (parents `par`), followed by the alists `tail`.
# local
def xav_a64_csp_edge_chain(ax: list[Any], par: dict[Any, Any], u: int, tail_2: list[Any]) -> list[Any]:
    p = al_map_get_or(par, u, cons(-1, None))
    if (head(p) < 0):
        return tail_2
    else:
        return xav_a64_csp_edge_chain(ax, par, head(p), cons(xav_a64_csp_edges_ren(ax, al_at(al_at(al_at(ax, 0), 7), head(p)), u), tail_2))

# `st` renamed by each alist of `chain` in turn (xav-a64-csp-rename).
# local
def xav_a64_csp_rename_chain(st: list[Any], chain: list[Any], gcs: dict[Any, Any]) -> list[Any]:
    return xav_list_fold((lambda s1, pairs: xav_a64_csp_rename(s1, pairs, gcs)), st, chain)

# `((v . arg) . (v . param))` pairs of edge arguments `as` and block parameters `ps` (variable arguments only, each
# argument through the alias map, `ax` slot 3), as `(slot . pair)` for a parameter whose entry register the binding
# records (`ax` slot 6, xav-a64-csp-param-locs): that register takes the parameter's name, and every other copy of the
# argument too when the edge is the only one from its block into the target (`uniq`; of a two-way branch into one
# block with different arguments only the register can tell which edge ran); a constant argument (`ax` slot 9) of a
# GC-safe parameter (slot 8) also matches a register holding any GC-safe word.
# local
def xav_a64_csp_arg_ren(as_: Any, ps: list[Any], acc: list[Any], ax: list[Any], uniq: bool) -> list[Any]:
    if ((not pairp(as_)) or (ps is None)):
        return acc
    else:
        return xav_a64_csp_arg_ren(tail(as_), tail(ps), ((
            lambda al:
                (
                    lambda fa:
                        (
                            lambda tp:
                                (
                                    lambda sl:
                                        (
                                            lambda kw:
                                                (
                                                    lambda acc0:
                                                        ((
                                                            lambda gt:
                                                                (
                                                                    lambda ck:
                                                                        (
                                                                            lambda a1:
                                                                                (
                                                                                    cons(
                                                                                        cons(cons(sym("v"), fa), cons(sym("v"), tp)),
                                                                                        cons(cons(cons(sym("w"), fa), cons(sym("w"), tp)), a1)
                                                                                    )
                                                                                    if al_truthy(uniq)
                                                                                    else a1
                                                                                )
                                                                        )(cons(
                                                                                cons(sl, cons(cons(ck, al_at(ax, 8)), cons(sym("w"), tp))),
                                                                                cons(
                                                                                    cons(sl, cons(cons(sym("v"), fa), cons(sym("v"), tp))),
                                                                                    cons(cons(sl, cons(cons(sym("w"), fa), cons(sym("w"), tp))), acc0)
                                                                                )
                                                                            ))
                                                                )((sym("c0") if al_eq(gt, sym("tag0")) else (sym("cf") if al_eq(gt, sym("b1")) else sym("c"))))
                                                        )((al_at(ax, 8)).get(tp)) if ((not al_num_eq(sl, -1)) and (tp in al_at(ax, 8))) else ((
                                                            lambda a1:
                                                                (
                                                                    cons(
                                                                        cons(cons(sym("v"), fa), cons(sym("v"), tp)),
                                                                        cons(cons(cons(sym("w"), fa), cons(sym("w"), tp)), a1)
                                                                    )
                                                                    if al_truthy(uniq)
                                                                    else a1
                                                                )
                                                        )(cons(
                                                                cons(sl, cons(cons(sym("v"), fa), cons(sym("v"), tp))),
                                                                cons(cons(sl, cons(cons(sym("w"), fa), cons(sym("w"), tp))), acc0)
                                                            )) if (not al_num_eq(sl, -1)) else cons(
                                                            cons(cons(sym("v"), fa), cons(sym("v"), tp)),
                                                            cons(cons(cons(sym("w"), fa), cons(sym("w"), tp)), acc0)
                                                        )))
                                                )((
                                                        cons(
                                                            (
                                                                cons(sl, cons(cons(sym("k"), kw), cons(sym("w"), tp)))
                                                                if (not al_num_eq(sl, -1))
                                                                else cons(cons(sym("k"), kw), cons(sym("w"), tp))
                                                            ),
                                                            acc
                                                        )
                                                        if al_truthy(fixnump(kw))
                                                        else acc
                                                    ))
                                        )(al_map_get_or(al_at(ax, 9), fa, None))
                                )(al_map_get_or(al_at(ax, 6), head(head(ps)), -1))
                        )(xav_a64_csp_root(al, head(head(ps)), 16))
                )(xav_a64_csp_root(al, str(head(as_)), 16))
        )(al_at(ax, 3)) if symbolp(head(as_)) else ((
            lambda al:
                (
                    lambda pty:
                        (
                            lambda n:
                                (
                                    lambda kw:
                                        (
                                            lambda tp:
                                                (
                                                    lambda sl:
                                                        (
                                                            lambda a0:
                                                                (
                                                                    cons(cons(sl, cons(cons(sym("k"), kw), cons(sym("v"), tp))), a0)
                                                                    if ((not al_num_eq(sl, -1)) and al_truthy(fixnump(kw)))
                                                                    else a0
                                                                )
                                                        )((
                                                                cons(cons(cons(sym("k"), kw), cons(sym("w"), tp)), acc)
                                                                if (al_truthy(uniq) and al_truthy(fixnump(kw)))
                                                                else acc
                                                            ))
                                                )(al_map_get_or(al_at(ax, 6), head(head(ps)), -1))
                                        )(xav_a64_csp_root(al, head(head(ps)), 16))
                                )(((lambda s: (s if al_num_eq((s >> 3), n) else None))(al_wrap((n << 3))) if al_equal(pty, "val") else (n if al_truthy(member(pty, ["i64", "i32", "i16", "i8", "b1"])) else None)))
                        )(head(tail(head(as_))))
                )(tail(head(ps)))
        )(al_at(ax, 3)) if (pairp(head(as_)) and
            al_eq(head(head(as_)), sym("i")) and
            pairp(tail(head(as_))) and
            al_truthy(fixnump(head(tail(head(as_)))))) else acc)), ax, uniq)

# Entry rename of the function parameters `fparams`: GPR-class parameters arrive in `x0..x7`, `f64`/`f32` ones in
# `d0..d7` (0..7) and `d16..d23` (8..15, raw-f64-v2 ABI), in order (others stay unbound or on the caller stack).
# local
def xav_a64_csp_param_ren(ps: list[Any], g: int, f: int, acc: list[Any], eqv: dict[Any, Any]) -> list[Any]:
    if (ps is None):
        return acc
    else:
        ty = tail(head(ps))
        fp_p = member(ty, ["f64", "f32"])
        vec_p = al_equal(ty, "vec")
        slot = (-1 if al_truthy(vec_p) else ((al_wrap((32 + f)) if (f < 8) else (al_wrap((40 + f)) if (f < 16) else -1)) if al_truthy(fp_p) else (g if (g < 8) else -1)))
        return xav_a64_csp_param_ren(tail(ps), (g if (al_truthy(fp_p) or al_truthy(vec_p)) else al_wrap((g + 1))), (al_wrap((f + 1)) if (al_truthy(fp_p) or al_truthy(vec_p)) else f), (
            cons(cons(cons(sym("e"), slot), cons(sym("v"), xav_a64_csp_root(eqv, head(head(ps)), 16))), acc)
            if (slot >= 0)
            else acc
        ), eqv)

# Thread-context and Tier-2 stack words `(key . token)` of the overflow parameters `ps`: GPR parameters past the eighth
# travel in `[x28 + 512 + 8 eidx]` (xav-a64-csp-tc-key); `f64`/`f32` parameters past the sixteenth travel on the caller
# stack at `[x29 + 16 + 8*(f - 16)]`.
# local
def xav_a64_csp_param_tc(ps: list[Any], g: int, f: int, e: int, acc: list[Any], eqv: dict[Any, Any]) -> list[Any]:
    if (ps is None):
        return acc
    else:
        ty = tail(head(ps))
        fp_p = member(ty, ["f64", "f32"])
        vec_p = al_equal(ty, "vec")
        fpv = (fp_p if al_truthy(fp_p) else vec_p)
        over_tc = (None if al_truthy(fp_p) else (al_bool((f >= 8)) if al_truthy(vec_p) else al_bool((g >= 8))))
        tk = cons(sym("v"), xav_a64_csp_root(eqv, head(head(ps)), 16))
        acc1 = (cons(cons(al_wrap((16 + al_wrap((8 * al_wrap((f - 16)))))), tk), acc) if (al_truthy(fp_p) and (f >= 16)) else (cons(cons(xav_a64_csp_tc_key(al_wrap((512 + al_wrap((8 * e))))), tk), acc) if (al_truthy(over_tc) and (not al_truthy(vec_p))) else acc))
        return xav_a64_csp_param_tc(tail(ps), (g if al_truthy(fpv) else al_wrap((g + 1))), (al_wrap((f + 1)) if al_truthy(fpv) else f), (al_wrap((e + (2 if al_truthy(vec_p) else 1))) if al_truthy(over_tc) else e), acc1, eqv)

# The thread-context and caller incoming stack-argument words of frame map `fm` (a frame push or pop starts a new frame,
# while the thread context and caller Tier-2 stack-argument window `[x29 + 16 ..)` stay).
# local
def xav_a64_csp_tc_words(fm: dict[Any, Any]) -> dict[Any, Any]:
    return al_map_fold((lambda m, k, t1: (map_put(m, k, t1) if ((k >= 1000000) or (k >= 16)) else m)), {}, fm)

# Frame-map key of the thread-context word `[x28 + off]` of the extra-argument area (offsets 512 up to 8704; a call
# clobbers them), or -1.
# local
def xav_a64_csp_tc_key(off: int) -> int:
    if ((off >= 512) and (off < 8704) and al_num_eq((off & 7), 0)):
        return al_wrap((1000000 + off))
    else:
        return -1

# In-state of machine block `b`: the join of its predecessors' out-states (each renamed on an edge into the AIR block
# that `b` starts or lies in, xav-a64-csp-edge-ren: a pass may place a block's entry label, such as a shrink-wrapped
# loop header, inside its range), the entry state for block 0 (its parameter registers already holding the parameters' tokens,
# so a prologue spill of a parameter stores its token), nil while no predecessor has a state.
# local
def xav_a64_csp_in_state(b: int, cfg: list[Any], outs: dict[Any, Any], ax: list[Any], bstart: dict[Any, Any], v: list[Any]) -> Any:
    s = al_at(al_at(cfg, 0), b)
    e = al_at(al_at(cfg, 1), b)
    ov = al_at(ax, 2)
    tw = al_at(ov, s)
    bid = (bstart.get(s) if (s in bstart) else (bstart.get(e) if (al_num_eq(e, al_wrap((s + 1))) and al_eq(head(al_at(v, s)), sym("lbl")) and (e in bstart)) else (al_at(tw, 0) if vecp(tw) else -1)))
    return xav_list_fold(
        (lambda acc, p: (
            lambda o:
                (
                    acc
                    if (o is None)
                    else (
                        lambda o1:
                            (
                                lambda ps:
                                    (
                                        lambda pe:
                                            (
                                                lambda dup_lbl:
                                                    (
                                                        lambda ch:
                                                            (
                                                                lambda r0:
                                                                    (
                                                                        lambda r:
                                                                            (r if (acc is None) else xav_a64_csp_st_join(acc, r, al_at(ax, 8)))
                                                                    )((xav_a64_csp_edge_mov_sync(r0, v, cfg, p) if (bid >= 0) else r0))
                                                            )((
                                                                    xav_a64_csp_bad_sel_clob(
                                                                        o1,
                                                                        xav_a64_csp_rename_chain(o1, ch, al_at(ax, 8)),
                                                                        v,
                                                                        cfg,
                                                                        p,
                                                                        ch,
                                                                        al_at(ax, 8)
                                                                    )
                                                                    if pairp(ch)
                                                                    else o1
                                                                ))
                                                    )((
                                                            xav_a64_csp_edge_ren(ax, xav_a64_csp_edge_owner(cfg, ov, p, 4), bid, tw)
                                                            if ((bid >= 0) and (not al_truthy(dup_lbl)))
                                                            else None
                                                        ))
                                            )((
                                                    al_bool((s in bstart)) and
                                                    (
                                                        al_bool((not (ps in bstart))) and
                                                        (
                                                            al_bool(al_num_eq(pe, s)) and
                                                            (al_bool(al_num_eq(pe, al_wrap((ps + 1)))) and al_eq(head(al_at(v, ps)), sym("lbl")))
                                                        )
                                                    )
                                                ))
                                    )(al_at(al_at(cfg, 1), p))
                            )(al_at(al_at(cfg, 0), p))
                    )(xav_a64_csp_edge_refine(o, v, cfg, p, b, ax, bid))
                )
        )(al_map_get_or(outs, p, None))),
        (
            (
                lambda s0:
                    map_put(s0, 64, xav_list_fold((lambda m, kt: map_put(m, head(kt), tail(kt))), al_at(s0, 64), al_at(ax, 7)))
            )(xav_a64_csp_rename(xav_a64_csp_st_entry(), al_at(ax, 1), al_at(ax, 8)))
            if al_num_eq(b, 0)
            else None
        ),
        al_at(al_at(cfg, 4), b)
    )

# AIR owner of the edge leaving machine block `p`: the owner of its last instruction with one, else (a block of prologue
# code only, such as a shrink-wrap bridge pushing the frame) the edge owner of its single predecessor (`k` such steps at
# most), else nil (the prologue).
# local
def xav_a64_csp_edge_owner(cfg: list[Any], ov: list[Any], p: int, k: int) -> Any:
    o = xav_a64_csp_last_owner(ov, al_wrap((al_at(al_at(cfg, 1), p) - 1)), al_at(al_at(cfg, 0), p))
    ps = al_at(al_at(cfg, 4), p)
    if vecp(o):
        return o
    elif ((k > 0) and pairp(ps) and (tail(ps) is None)):
        return xav_a64_csp_edge_owner(cfg, ov, head(ps), al_wrap((k - 1)))
    else:
        return None

# The owner of the last instruction of ov[s, j] with an AIR owner, or nil.
# local
def xav_a64_csp_last_owner(ov: list[Any], j: int, s: int) -> Any:
    if (j < s):
        return None
    elif vecp(al_at(ov, j)):
        return al_at(ov, j)
    else:
        return xav_a64_csp_last_owner(ov, al_wrap((j - 1)), s)

# Apply a mid-block AIR edge rename from `j - 1` into AIR block `bid` at `j`, clobbering any wrong-operand `csel`.
# local
def xav_a64_csp_mid_ren(st: list[Any], v: list[Any], j: int, bid: int, ax: list[Any]) -> list[Any]:
    ch = xav_a64_csp_edge_ren(ax, al_at(al_at(ax, 2), al_wrap((j - 1))), bid, al_at(al_at(ax, 2), j))
    if pairp(ch):
        return xav_a64_csp_bad_sel_clob_ins(
            st,
            xav_a64_csp_rename_chain(st, ch, al_at(ax, 8)),
            al_at(v, al_wrap((j - 1))),
            ch,
            al_at(ax, 8)
        )
    else:
        return st

# Out-state of block `b` from in-state `st` (mid-block AIR block starts renamed from the previous owner, a wrong-operand
# `csel` before the start clobbered on both arms, including the `csneg` arm that renames after its step).
# local
def xav_a64_csp_run_blk(v: list[Any], j: int, e: int, st: list[Any], cx: list[Any], ax: list[Any], bstart: dict[Any, Any], s: int) -> list[Any]:
    if (j >= e):
        return st
    else:
        bid = (al_map_get_or(bstart, j, -1) if (j > s) else -1)
        ins = al_at(v, j)
        if ((bid >= 0) and al_eq(head(ins), sym("csneg"))):
            st1 = xav_a64_csp_step(st, ins, j, cx)
            ch = xav_a64_csp_edge_ren(ax, al_at(al_at(ax, 2), al_wrap((j - 1))), bid, al_at(al_at(ax, 2), j))
            st2 = xav_a64_csp_rename_chain(st1, ch, al_at(ax, 8))
            st3 = (
                xav_a64_csp_bad_sel_clob_ins(st1, st2, al_at(v, al_wrap((j - 1))), ch, al_at(ax, 8))
                if pairp(ch)
                else st2
            )
            return xav_a64_csp_run_blk(v, al_wrap((j + 1)), e, st3, cx, ax, bstart, s)
        else:
            st1 = (xav_a64_csp_mid_ren(st, v, j, bid, ax) if (bid >= 0) else st)
            return xav_a64_csp_run_blk(v, al_wrap((j + 1)), e, xav_a64_csp_step(st1, ins, j, cx), cx, ax, bstart, s)

# Sweep budget of the token fixpoint: far above the loop nesting depth plus the lattice height that bound the sweeps
# of a monotone run.
# local
def xav_a64_csp_fix_sweeps() -> int:
    return 4096

# Worklist fixpoint of block in/out states: `(vec ins outs)` (vectors over the blocks), nil when it needs more than
# `fuel` sweeps; blocks without a reaching predecessor get the unknown state (handler and address-taken entries) once
# the worklist drains. The states live in `bid -> state` maps and the pending blocks in a set swept in block order
# (the emission order, close to a reverse postorder), so each step costs no copy of the block table.
# local
def xav_a64_csp_fix(v: list[Any], cfg: list[Any], cx: list[Any], ax: list[Any], bstart: dict[Any, Any], wl: list[Any], ins: dict[Any, Any], outs: dict[Any, Any], fuel: int) -> Any:
    nb = al_len(al_at(cfg, 0))
    return xav_a64_csp_fix_run(v, cfg, cx, ax, bstart, xav_a64_csp_set_of(wl), 0, ins, outs, fuel, nb, 0)

# Set of the elements of `xs`.
# local
def xav_a64_csp_set_of(xs: list[Any]) -> dict[Any, Any]:
    return xav_list_fold((lambda m, x: map_put(m, x, True)), {}, xs)

# First pending block of `pend` in [b, nb), or -1.
# local
def xav_a64_csp_next_pend(pend: dict[Any, Any], b: int, nb: int) -> int:
    if (b >= nb):
        return -1
    elif (b in pend):
        return b
    else:
        return xav_a64_csp_next_pend(pend, al_wrap((b + 1)), nb)

# Sweep loop of xav-a64-csp-fix from block `c` over the pending set `pend`; `u0` is the first block that may still
# lack an in-state, `fuel` the sweeps left.
# local
def xav_a64_csp_fix_run(v: list[Any], cfg: list[Any], cx: list[Any], ax: list[Any], bstart: dict[Any, Any], pend: dict[Any, Any], c: int, ins: dict[Any, Any], outs: dict[Any, Any], fuel: int, nb: int, u0: int) -> Any:
    b = (-1 if al_num_eq(al_len(pend), 0) else xav_a64_csp_next_pend(pend, c, nb))
    if (fuel <= 0):
        return None
    elif ((b < 0) and (al_len(pend) > 0)):
        return xav_a64_csp_fix_run(v, cfg, cx, ax, bstart, pend, 0, ins, outs, al_wrap((fuel - 1)), nb, u0)
    elif (b < 0):
        u = xav_a64_csp_first_null(ins, u0, nb, v, cfg)
        if (u < 0):
            return [
                vec(*(xav_a64_csp_map_list(ins, al_wrap((nb - 1)), None, None))),
                vec(*(xav_a64_csp_map_list(outs, al_wrap((nb - 1)), None, None)))
            ]
        else:
            return xav_a64_csp_fix_run(v, cfg, cx, ax, bstart, map_put({}, u, True), u, map_put(ins, u, xav_a64_csp_st_unknown()), outs, fuel, nb, al_wrap((u + 1)))
    else:
        rest = map_del(pend, b)
        in0 = (
            al_map_get_or(ins, b, None)
            if ((b > 0) and (al_at(al_at(cfg, 4), b) is None))
            else xav_a64_csp_in_state(b, cfg, outs, ax, bstart, v)
        )
        if (in0 is None):
            return xav_a64_csp_fix_run(v, cfg, cx, ax, bstart, rest, b, ins, outs, fuel, nb, u0)
        else:
            o1 = xav_a64_csp_run_blk(v, al_at(al_at(cfg, 0), b), al_at(al_at(cfg, 1), b), in0, cx, ax, bstart, al_at(al_at(cfg, 0), b))
            o0 = al_map_get_or(outs, b, None)
            o = (o1 if (o0 is None) else xav_a64_csp_st_join(o0, o1, al_at(ax, 8)))
            if ((not (o0 is None)) and al_truthy(xav_a64_csp_st_eq_p(o, o0))):
                return xav_a64_csp_fix_run(v, cfg, cx, ax, bstart, rest, b, map_put(ins, b, in0), outs, fuel, nb, u0)
            else:
                return xav_a64_csp_fix_run(v, cfg, cx, ax, bstart, xav_list_fold((lambda m, s: map_put(m, s, True)), rest, al_at(al_at(cfg, 3), b)), b, map_put(ins, b, in0), map_put(outs, b, o), fuel, nb, u0)

# First block in [i, nb) of `ins` without an in-state that may still be entered (it begins with a label some operand or
# jump table names), or -1: a block nothing reaches (code a pass left behind an unconditional branch) gets no state
# and is never checked, since it never runs.
# local
def xav_a64_csp_first_null(ins: dict[Any, Any], i: int, nb: int, v: list[Any], cfg: list[Any]) -> int:
    if (i >= nb):
        return -1
    elif ((not (i in ins)) and
        (al_at(al_at(cfg, 4), i) is None) and
        al_truthy((
            lambda l0:
                (
                    al_eq(head(l0), sym("lbl")) and
                    (stringp(xav_i1(l0)) and al_bool((xav_i1(l0) in al_at(cfg, 5))))
                )
        )(al_at(v, al_at(al_at(cfg, 0), i))))):
        return i
    else:
        return xav_a64_csp_first_null(ins, al_wrap((i + 1)), nb, v, cfg)

# Slot of a register location name ("x3" -> 3, "d5" -> 37), or -1.
# local
def xav_a64_csp_loc_slot(s: str) -> int:
    rg = xav_a64_csp_reg(s)
    if (rg is None):
        return -1
    elif al_equal(head(rg), "x"):
        if (tail(rg) < 31):
            return tail(rg)
        else:
            return -1
    else:
        return al_wrap((32 + tail(rg)))

# `(kind . num)` of a register name ("x3" -> (x . 3), "d16" -> (d . 16)), or nil.
# local
def xav_a64_csp_reg(s: str) -> Any:
    if (al_len(s) < 2):
        return None
    else:
        k = al_sub(s, 0, 1)
        ds = al_sub(s, 1, al_len(s))
        if ((al_equal(k, "x") or al_equal(k, "d")) and
            (al_len(ds) <= 2) and
            al_truthy(xav_a64_csp_digits_p(ds, 0))):
            return cons(k, al_int(ds))
        else:
            return None

# True when `s` from `i` holds only decimal digits.
# local
def xav_a64_csp_digits_p(s: str, i: int) -> bool:
    if (i >= al_len(s)):
        return True
    elif ((al_at(s, i) >= 48) and (al_at(s, i) <= 57)):
        return xav_a64_csp_digits_p(s, al_wrap((i + 1)))
    else:
        return None

# Diagnostic for a store outside every prologue region at `i` (frame span `fs`, count `nn`) whose bytes touch the count
# header or the GC footprint, or nil: no store writes the header; a footprint store is an aligned 8-byte X store whose
# every footprint word receives nil, a `val` token or a value of unknown provenance, never a raw AIR value, a frame
# address or a clobbered register.
# local
def xav_a64_csp_body_store_err(st: list[Any], ins: list[Any], i: int, nn: int, fs: Any, vt: Any, vr: dict[Any, Any]) -> str | None:
    op = head(ins)
    if ((head(fs) < 0) and (tail(fs) > -8)):
        return ("@" + str(i) + ": store to the count header [x29 - 8] outside the prologue")
    elif (not ((nn > 0) and (head(fs) < -8) and (tail(fs) > al_wrap((-8 * al_wrap((nn + 1))))))):
        return None
    elif (not (al_truthy(xav_a64_csp_xstore_p(op)) and al_num_eq((al_wrap((0 - head(fs))) & 7), 0))):
        return ("@" + str(i) + ": " + str(op) + " writes a raw, partial or misaligned word into the GC slot footprint")
    else:
        bad = xav_list_fold(
            (lambda acc, w: (
                acc
                if ((not (acc is None)) or (not al_truthy(xav_a64_csp_in_fp_p(head(w), nn))))
                else xav_a64_csp_gc_word_bad(tail(w), vt, vr)
            )),
            None,
            xav_a64_csp_xstore_words(st, ins, head(fs))
        )
        if (bad is None):
            return None
        else:
            return ("@" + str(i) + ": " + str(op) + " stores " + bad + " into a GC slot")

# `(off . token)` words an aligned X store `ins` of span start `lo` writes.
# local
def xav_a64_csp_xstore_words(st: list[Any], ins: list[Any], lo: int) -> list[Any]:
    if al_eq(head(ins), sym("stp-off")):
        return [
            cons(lo, xav_a64_csp_gtok(st, xav_i1(ins), None)),
            cons(al_wrap((lo + 8)), xav_a64_csp_gtok(st, xav_i2(ins), None))
        ]
    else:
        return [cons(lo, xav_a64_csp_gtok(st, xav_i1(ins), None))]

# Description of a token no GC slot may hold, or nil. A GC slot word is nil or a fixnum constant (low 3 bits clear),
# the token of a `val` value (strong or weak, by its identity class, xav-a64-csp-val-roots), or a `b1` value (0, or 1,
# whose tag-1 word points into page 0, outside every heap, so the collector skips it); any other token (a raw `i64`,
# `ptr`, `f64` or vector value, a frame address, a fresh or unknown word, an entry or clobbered register, a raw
# constant) is rejected. An AIR-free dump (`vt` nil) has no value tokens: only constants, frame addresses and
# clobbered registers are judged.
# local
def xav_a64_csp_gc_word_bad(x, vt, vr: dict[Any, Any]) -> str | None:
    ty = (
        al_map_get_or(vt, head(xav_a64_csp_tnames(x)), "?")
        if (pairp(xav_a64_csp_tnames(x)) and mapp(vt))
        else ""
    )
    if al_truthy(xav_a64_csp_frame_tok_p(x)):
        return "a frame address"
    elif al_eq(x, sym("clob")):
        return "a clobbered register"
    elif (al_eq(x, sym("gcok")) or
        al_eq(x, sym("fxk")) or
        al_eq(x, sym("tag0")) or
        al_eq(x, sym("eroot"))):
        return None
    elif (pairp(x) and al_eq(head(x), sym("f0"))):
        return None
    elif (pairp(x) and al_eq(head(x), sym("e")) and (tail(x) >= 19) and (tail(x) <= 22)):
        return None
    elif (pairp(x) and al_eq(head(x), sym("csel"))):
        return al_or(
            xav_a64_csp_gc_word_bad(nth(1, x), vt, vr),
            lambda: xav_a64_csp_gc_word_bad(nth(2, x), vt, vr)
        )
    elif (pairp(x) and al_eq(head(x), sym("k"))):
        if (al_num_eq(tail(x), 7) or al_num_eq(tail(x), 15) or al_num_eq((tail(x) & 7), 0)):
            return None
        else:
            return ("the raw constant " + str(tail(x)))
    elif (not mapp(vt)):
        return None
    elif pairp(xav_a64_csp_tnames(x)):
        if al_truthy(xav_list_fold(
            (lambda acc, nm: (
                acc
                if al_truthy(acc)
                else al_or(member(al_map_get_or(vt, nm, "?"), ["val", "b1"]), lambda: al_bool((nm in vr)))
            )),
            None,
            xav_a64_csp_tnames(x)
        )):
            return None
        else:
            return ("the raw " + ty + " value " + head(xav_a64_csp_tnames(x)))
    else:
        return ("a word of unproven type " + str(x))

# True when a register of `regs` or a frame word of `st` admitted by `ok-w` holds a token naming `name`.
# local
def xav_a64_csp_held_p(st: list[Any], name: str, regs: list[Any], ok_w: Callable[[int], bool]) -> bool:
    return al_or(
        xav_list_fold(
            (lambda acc, r: (acc if al_truthy(acc) else xav_a64_csp_tok_has_p(al_at(st, r), name))),
            None,
            regs
        ),
        lambda: al_map_fold((lambda acc, k, t1: (acc if al_truthy(acc) else (ok_w(k) if al_truthy(xav_a64_csp_tok_has_p(t1, name)) else None))), None, al_at(st, 64))
    )

# Register slot lists of xav-a64-csp-held-p: every slot, the root registers, the raw callee-saved ones.
# local
def xav_a64_csp_all_slots(r: int, acc: list[Any]) -> list[Any]:
    if (r < 0):
        return acc
    else:
        return xav_a64_csp_all_slots(al_wrap((r - 1)), (acc if al_num_eq(r, 31) else cons(r, acc)))

# A-CSP-2/3: diagnostic for the values `L(c)` (`(name . type)`) at a safepoint call `j` (pre-state `st`), or nil: no
# `ptr` or vector is live across it (P1); every `val` of `L(c)` that some location holds by name is held in a root
# register `x19..x22` or a counted GC slot (never only in a raw callee-saved register, a raw slot or a caller-saved
# register). The call's token semantics then make every other copy, and every GC-relevant word of unknown name outside
# the roots (`gcok`), stale, so no later instruction may read them (xav-a64-csp-stale).
# local
def xav_a64_csp_r1_err(st: list[Any], j: int, lc: list[Any], nn: int, pl: dict[Any, Any], gcs: dict[Any, Any], fp: dict[Any, Any]) -> str | None:
    return al_or(
        xav_list_fold(
            (lambda acc, nt: (
                lambda sl:
                    (acc if (not (acc is None)) else (("@" + str(j) + ": " + tail(nt) + " value " + head(nt) + " is live across a cold safepoint") if al_truthy(member(tail(nt), ["ptr", "vec"])) else (("@" + str(j) + ": val " + head(nt) + " live across a cold safepoint is in no root register or GC slot") if (al_equal(tail(nt), "val") and
                        (al_truthy(xav_a64_csp_held_p(st, head(nt), xav_a64_csp_all_slots(63, None), (lambda k: True))) or
                            ((head(nt) in fp) and
                                (sl >= 19) and
                                (sl <= 22) and
                                (not al_truthy(xav_a64_csp_gc_safe_p(al_at(st, sl), gcs))))) and
                        (not al_truthy(xav_a64_csp_held_p(st, head(nt), [19, 20, 21, 22], (lambda k: xav_a64_csp_in_fp_p(k, nn)))))) else None)))
            )(al_map_get_or(pl, head(nt), -1))),
            None,
            lc
        ),
        lambda: None
    )

# A-CSP-5: diagnostic for a value of `names` whose token no register or frame word holds at `j`, or nil.
# local
def xav_a64_csp_avail_err(st: list[Any], j: int, names: list[Any]) -> str | None:
    return xav_list_fold(
        (lambda acc, nm: (acc if (not (acc is None)) else (None if al_truthy(xav_a64_csp_held_p(st, nm, xav_a64_csp_all_slots(63, None), (lambda k: True))) else ("@" + str(j) + ": AIR value " + nm + " used after a cold safepoint is no longer held anywhere (missing or wrong" + " reload)")))),
        None,
        names
    )

# Address-index mask of a frame store `ins` (the stored registers themselves may hold anything: a store of a clobbered
# register into the frame is caught where its word is used, the GC footprint rejecting it outright).
# local
def xav_a64_csp_store_src_mask(ins: list[Any]) -> int:
    d = xav_a64_dyn_index(ins)
    if (al_truthy(fixnump(d)) and (d >= 0) and (d < 31)):
        return xav_bit(d)
    else:
        return 0

# Diagnostic for a read of a clobbered or stale register by `ins` at `j` (pre-state `st`), or nil: a value source of a
# computation, compare, branch or call, an address base, or the stored register of any store outside the x29 frame
# (only a frame store's token travels into a word the checks follow). A push through `sp` of a clobbered scratch
# register (the Typed Alien-S `l.cas` lowering) is exempt only in an AIR-free dump (`air-p` nil).
# local
def xav_a64_csp_clob_read_err(st: list[Any], ins: list[Any], j: int, air_p: bool, v: list[Any]) -> str | None:
    ss = xav_a64_csp_store_span(ins)
    frame_p = (
        pairp(ss) and
        (
            pairp(xav_a64_csp_gtok(st, head(ss), True)) and
            al_eq(head(xav_a64_csp_gtok(st, head(ss), True)), sym("f"))
        )
    )
    gm0 = (xav_a64_csp_gpr_reads(ins) | ((xav_bit(30) | al_wrap((127 << 19))) if al_eq(head(ins), sym("ret")) else 0))
    gm = ((xav_a64_csp_store_src_mask(ins) | (xav_bit(head(ss)) if (head(ss) < 31) else 0)) if al_truthy(frame_p) else (0 if ((not al_truthy(air_p)) and al_truthy(xav_a64_csp_sp_push_p(ins))) else (0 if al_truthy(xav_a64_csp_far_x16_save_p(v, j)) else (0 if al_truthy(xav_a64_csp_arena_uw_push_p(v, j)) else gm0))))
    fm = (0 if al_truthy(frame_p) else xav_a64_csp_fp_reads(ins))
    g = xav_a64_csp_first_clob(st, gm, 0, 31, 0)
    f = xav_a64_csp_first_clob(st, fm, 0, 32, 32)
    if (g >= 0):
        return ("@" + str(j) + ": x" + str(g) + " read after a call clobbered it (live across the call or a label)")
    elif (f >= 0):
        return ("@" + str(j) + ": d" + str(f) + " read after a call clobbered it")
    elif (xav_a64_csp_first_stale(st, gm, 0, 31, 0) >= 0):
        return ("@" + str(j) + ": x" + str(xav_a64_csp_first_stale(st, gm, 0, 31, 0)) + " read after a safepoint left it stale (a GC word outside the roots)")
    elif (xav_a64_csp_first_stale(st, fm, 0, 32, 32) >= 0):
        return ("@" + str(j) + ": d" + str(xav_a64_csp_first_stale(st, fm, 0, 32, 32)) + " read after a safepoint left it stale (a GC word outside the roots)")
    else:
        return None

# True when `v[j]` is one of the 5 `stp-pre` saves of the exact 13-instruction `h.catch-ret` `rt_arena_unwind_to`
# save/restore bracket (xav-a64-arena-uw-bracket-p): `stp-pre`/`ldp-post` preserves any clobbered tokens verbatim.
# local
def xav_a64_csp_arena_uw_push_p(v: list[Any], j: int) -> bool:
    n = al_len(v)
    return (
        (
            (
                al_or(
                    xav_a64_arena_uw_bracket_p(v, j, n),
                    lambda: al_or(
                        (xav_a64_arena_uw_bracket_p(v, al_wrap((j - 1)), n) if (j >= 1) else None),
                        lambda: al_or(
                            (xav_a64_arena_uw_bracket_p(v, al_wrap((j - 2)), n) if (j >= 2) else None),
                            lambda: al_or(
                                (xav_a64_arena_uw_bracket_p(v, al_wrap((j - 3)), n) if (j >= 3) else None),
                                lambda: (xav_a64_arena_uw_bracket_p(v, al_wrap((j - 4)), n) if (j >= 4) else None)
                            )
                        )
                    )
                )
                if al_eq(head(al_at(v, j)), sym("stp-pre"))
                else None
            )
            if (j < n)
            else None
        )
        if (j >= 0)
        else None
    )

# True for an X store or pair store through `sp` (a register push below the frame, as the Typed Alien-S `l.cas`
# lowering saves its scratch registers): the pushed registers' values travel into the stack, not into a computation.
# local
def xav_a64_csp_sp_push_p(ins: list[Any]) -> bool:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("stp-off")):
        return al_equal(xav_i3(ins), 31)
    elif al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-pre")):
        return al_equal(xav_i2(ins), 31)
    else:
        return None

# First register `r < lim` of mask `m` whose slot `base + r` is stale (a GC word a safepoint left outside the roots),
# or -1.
# local
def xav_a64_csp_first_stale(st: list[Any], m: int, r: int, lim: int, base: int) -> int:
    if ((r >= lim) or al_num_eq(m, 0)):
        return -1
    elif ((not al_num_eq((m & xav_bit(r)), 0)) and al_eq(al_at(st, al_wrap((base + r))), sym("stale"))):
        return r
    else:
        return xav_a64_csp_first_stale(st, m, al_wrap((r + 1)), lim, base)

# First register `r < lim` of mask `m` whose slot `base + r` is clobbered, or -1.
# local
def xav_a64_csp_first_clob(st: list[Any], m: int, r: int, lim: int, base: int) -> int:
    if ((r >= lim) or al_num_eq(m, 0)):
        return -1
    elif ((not al_num_eq((m & xav_bit(r)), 0)) and al_eq(al_at(st, al_wrap((base + r))), sym("clob"))):
        return r
    else:
        return xav_a64_csp_first_clob(st, m, al_wrap((r + 1)), lim, base)

# Diagnostic for instruction `ins` at `j` in pre-state `st`, or nil (`k` = `(vec nn pro-map v vt watch gc-names)`, `vt`
# nil for an AIR-free dump): clobbered reads, stores through an unknown x29-derived address, prologue and body
# footprint stores, loads of a frame word below x29 that no path to the load wrote (GC or raw slot), and the root and
# availability watches of the safepoint calls.
# local
def xav_a64_csp_ins_err(st: list[Any], ins: list[Any], j: int, k: list[Any]) -> str | None:
    nn = al_at(k, 0)
    ss = xav_a64_csp_store_span(ins)
    bt = (xav_a64_csp_gtok(st, head(ss), True) if pairp(ss) else None)
    fs = (
        cons(al_wrap((tail(bt) + head(tail(ss)))), al_wrap((tail(bt) + tail(tail(ss)))))
        if (pairp(bt) and al_eq(head(bt), sym("f")))
        else None
    )
    ls = (None if pairp(ss) else xav_a64_csp_load_span(ins))
    lt = (xav_a64_csp_gtok(st, head(ls), True) if pairp(ls) else None)
    lw = (al_wrap((tail(lt) + head(tail(ls)))) if (pairp(lt) and al_eq(head(lt), sym("f"))) else None)
    pro = al_at(al_at(k, 1), j)
    return al_or(
        xav_a64_csp_clob_read_err(st, ins, j, al_bool((not (al_at(k, 3) is None))), al_at(k, 2)),
        lambda: al_or(
            xav_a64_csp_dyn_addr_err(st, ins, j),
            lambda: al_or(
                xav_a64_csp_pp_err(st, ins, j, nn),
                lambda: al_or(
                    (("@" + str(j) + ": store through an x29-derived register of unknown offset") if (al_eq(bt, sym("fpu")) and (not al_truthy(xav_a64_csp_far_x16_save_p(al_at(k, 2), j)))) else (("@" + str(j) + ": load through an x29-derived register of unknown offset") if (al_eq(lt, sym("fpu")) and (not al_truthy(xav_a64_csp_far_x16_reload_p(al_at(k, 2), j)))) else (("@" + str(j) + ": load through a thread-context register of unknown offset") if al_eq(lt, sym("tcu")) else (xav_a64_csp_pro_store_err(al_at(k, 2), pro, j, nn, fs) if (pairp(fs) and (pro >= 0)) else (xav_a64_csp_body_store_err(st, ins, j, nn, fs, al_at(k, 3), al_at(k, 5)) if pairp(fs) else (("@" + str(j) + ": load of " + ("a GC" if al_truthy(xav_a64_csp_in_fp_p(lw, nn)) else "a raw") + " frame slot [x29 - " + str(al_wrap((0 - lw))) + "] that no store on some path to it writes") if (al_truthy(fixnump(lw)) and
                        (lw < 0) and
                        al_eq(al_map_get_or(al_at(st, 64), lw, al_at(st, 65)), sym("undef"))) else None)))))),
                    lambda: xav_list_fold(
                        (lambda acc, w: (acc if (not (acc is None)) else (xav_a64_csp_r1_err(st, j, tail(w), nn, al_at(k, 6), al_at(k, 5), al_at(k, 7)) if al_eq(head(w), sym("r1")) else xav_a64_csp_avail_err(st, j, tail(w))))),
                        None,
                        al_map_get_or(al_at(k, 4), j, None)
                    )
                )
            )
        )
    )

# Check pass over blocks [b, nb) from their fixpoint in-states: the first diagnostic, or nil; records the x29 frame
# span of every store and load on `spans` (`j -> (lo . hi)` / `j -> (lo . w)`).
# local
def xav_a64_csp_check_blks(v: list[Any], cfg: list[Any], ins_v: list[Any], cx: list[Any], ax: list[Any], bstart: dict[Any, Any], k: list[Any], b: int, nb: int) -> str | None:
    if (b >= nb):
        return None
    else:
        st = al_at(ins_v, b)
        if (st is None):
            return xav_a64_csp_check_blks(v, cfg, ins_v, cx, ax, bstart, k, al_wrap((b + 1)), nb)
        else:
            e = xav_a64_csp_check_run(v, al_at(al_at(cfg, 0), b), al_at(al_at(cfg, 1), b), st, cx, ax, bstart, k, al_at(al_at(cfg, 0), b))
            if (not (e is None)):
                return e
            else:
                return xav_a64_csp_check_blks(v, cfg, ins_v, cx, ax, bstart, k, al_wrap((b + 1)), nb)

# xav-a64-csp-check-blks over one block's instructions v[j, e) (block start `s`): each instruction's pre-state checks,
# then the post-instruction availability watches of xav-a64-csp-watches on its post-state.
# local
def xav_a64_csp_check_run(v: list[Any], j: int, e: int, st: list[Any], cx: list[Any], ax: list[Any], bstart: dict[Any, Any], k: list[Any], s: int) -> str | None:
    if (j >= e):
        return None
    else:
        bid = (al_map_get_or(bstart, j, -1) if (j > s) else -1)
        st1 = (xav_a64_csp_mid_ren(st, v, j, bid, ax) if (bid >= 0) else st)
        err = xav_a64_csp_ins_err(st1, al_at(v, j), j, k)
        st2 = (xav_a64_csp_step(st1, al_at(v, j), j, cx) if (err is None) else st1)
        pw = (al_map_get_or(al_at(k, 4), al_wrap((-2 - j)), None) if (err is None) else None)
        err2 = (
            None
            if (pw is None)
            else xav_list_fold(
                (lambda acc, w: (xav_a64_csp_avail_err(st2, j, tail(w)) if (acc is None) else acc)),
                None,
                pw
            )
        )
        if (not (err is None)):
            return err
        elif (not (err2 is None)):
            return err2
        else:
            return xav_a64_csp_check_run(v, al_wrap((j + 1)), e, st2, cx, ax, bstart, k, s)

# Straight-line x29 span vectors of `v`: `(vec stores loads)` with `stores[j] = (lo . hi)` and `loads[j] = (lo . w)`
# for frame accesses through x29 or an adjacent x29-derived address register (xav-a64-csp-xb-step, reset at labels).
# local
def xav_a64_csp_spans(v: list[Any], j: int, n: int, xb: Any, kb: Any, sa: list[Any], la: list[Any]) -> list[Any]:
    if (j >= n):
        return [vec(*reverse(sa)), vec(*reverse(la))]
    else:
        ins = al_at(v, j)
        fs = xav_a64_csp_fspan(ins, xb)
        ls = xav_a64_csp_load_span(ins)
        lb = (xav_a64_csp_fb(head(ls), xb) if pairp(ls) else None)
        lsp = (cons(al_wrap((lb + head(tail(ls)))), tail(tail(ls))) if al_truthy(fixnump(lb)) else None)
        lbl_p = al_eq(head(ins), sym("lbl"))
        return xav_a64_csp_spans(v, al_wrap((j + 1)), n, (None if al_truthy(lbl_p) else xav_a64_csp_xb_step(ins, xb, kb)), (None if al_truthy(lbl_p) else xav_a64_csp_kb_step(ins, kb)), cons((fs if pairp(fs) else None), sa), cons(lsp, la))

# True for a multi-value receiver label or branch (`.Lmvsng_`, `.Lmvdon_`, `.Lmv8n_`), which a site scan walks across.
# local
def xav_a64_csp_mv_cut_p(ins: list[Any]) -> bool:
    l = (xav_i1(ins) if al_eq(head(ins), sym("lbl")) else xav_a64_csp_br_tgt(ins))
    return (
        al_or(
            xav_str_starts_with_p(l, ".Lmvsng_"),
            lambda: al_or(xav_str_starts_with_p(l, ".Lmvdon_"), lambda: xav_str_starts_with_p(l, ".Lmv8n_"))
        )
        if stringp(l)
        else None
    )

# True for an instruction that ends a site scan: a cut other than a multi-value receiver label or branch, or an
# epilogue callee-saved restore `(ldp-off 20 19 29 -3)`.
# local
def xav_a64_csp_site_cut_p(ins: list[Any]) -> bool:
    return al_or(
        (
            al_bool((not al_truthy(xav_a64_csp_mv_cut_p(ins))))
            if al_truthy(xav_a64_csp_cut_p(ins))
            else None
        ),
        lambda: al_equal(ins, [sym("ldp-off"), 20, 19, 29, -3])
    )

# True for a caller-saved register a cold-safepoint plan may hold (`x0..x15`, `d0..d7`, `d16..d31`).
# local
def xav_a64_csp_cs_reg_p(rg: Any) -> bool:
    return (
        (
            (
                (
                    al_bool((tail(rg) <= 15))
                    if al_equal(head(rg), "x")
                    else (al_bool((tail(rg) <= 31)) and (al_bool((tail(rg) <= 7)) or al_bool((tail(rg) >= 16))))
                )
                if (tail(rg) >= 0)
                else None
            )
            if al_truthy(fixnump(tail(rg)))
            else None
        )
        if pairp(rg)
        else None
    )

# `(rg off)` entries of the 8-byte caller-saved register frame access at `j` (`ld-p`: loads, else stores), from the
# span vectors `sp`.
# local
def xav_a64_csp_acc_ents(v: list[Any], sp: list[Any], j: int, ld_p: bool) -> list[Any]:
    ins = al_at(v, j)
    op = head(ins)
    s = (al_at(al_at(sp, 1), j) if al_truthy(ld_p) else al_at(al_at(sp, 0), j))
    lo = (head(s) if pairp(s) else 0)
    raw = (None if (not pairp(s)) else ([[cons("x", xav_i1(ins)), lo]] if al_truthy(member(op, ([sym("ldur-x"), sym("ldr-x")] if al_truthy(ld_p) else [sym("stur-x"), sym("str-x")]))) else ([[cons("d", xav_i1(ins)), lo]] if al_truthy(member(op, ([sym("ldur-d"), sym("ldr-d")] if al_truthy(ld_p) else [sym("stur-d"), sym("str-d")]))) else ([[cons("x", xav_i1(ins)), lo], [cons("x", xav_i2(ins)), al_wrap((lo + 8))]] if al_eq(op, (sym("ldp-off") if al_truthy(ld_p) else sym("stp-off"))) else ([[cons("d", xav_i1(ins)), lo], [cons("d", xav_i2(ins)), al_wrap((lo + 8))]] if al_eq(op, (sym("ldp-d-off") if al_truthy(ld_p) else sym("stp-d-off"))) else None)))))
    return xav_list_fold(
        (lambda acc, e: (cons(e, acc) if al_truthy(xav_a64_csp_cs_reg_p(nth(0, e))) else acc)),
        None,
        raw
    )

# First index of the run containing `k` (just after the previous site cut).
# local
def xav_a64_csp_run_start(v: list[Any], k: int) -> int:
    if ((k < 0) or al_truthy(xav_a64_csp_site_cut_p(al_at(v, k)))):
        return al_wrap((k + 1))
    else:
        return xav_a64_csp_run_start(v, al_wrap((k - 1)))

# True when the span `s` (`(lo . hi)` or `(lo . w)` when `w-p`) overlaps the word `[off, off + 8)`.
# local
def xav_a64_csp_span_hits_p(s, off: int, w_p: bool) -> bool:
    return (
        pairp(s) and
        (
            al_bool((head(s) < al_wrap((off + 8)))) and
            al_bool(((al_wrap((head(s) + tail(s))) if al_truthy(w_p) else tail(s)) > off))
        )
    )

# Index of the last store to the word `off` in v[s, j], or -1 (scanning back from `j`).
# local
def xav_a64_csp_last_store(sp: list[Any], j: int, s: int, off: int) -> int:
    if (j < s):
        return -1
    elif al_truthy(xav_a64_csp_span_hits_p(al_at(al_at(sp, 0), j), off, None)):
        return j
    else:
        return xav_a64_csp_last_store(sp, al_wrap((j - 1)), s, off)

# True when no load in v(i, k) reads the word `off`.
# local
def xav_a64_csp_no_load_p(sp: list[Any], i: int, k: int, off: int) -> bool:
    if (i >= k):
        return True
    elif al_truthy(xav_a64_csp_span_hits_p(al_at(al_at(sp, 1), i), off, True)):
        return None
    else:
        return xav_a64_csp_no_load_p(sp, al_wrap((i + 1)), k, off)

# Index of the first instruction from `j` in its site scan that loads (`any-p`) or stores the word `off`, or -1.
# local
def xav_a64_csp_first_touch(v: list[Any], sp: list[Any], j: int, n: int, off: int, any_p: bool) -> int:
    if ((j >= n) or al_truthy(xav_a64_csp_site_cut_p(al_at(v, j)))):
        return -1
    elif ((al_truthy(any_p) and al_truthy(xav_a64_csp_span_hits_p(al_at(al_at(sp, 1), j), off, True))) or
        al_truthy(xav_a64_csp_span_hits_p(al_at(al_at(sp, 0), j), off, None))):
        return j
    else:
        return xav_a64_csp_first_touch(v, sp, al_wrap((j + 1)), n, off, any_p)

# Register stored to the frame word `off` by the X store at `j` (single or either half of a pair), or -1.
# local
def xav_a64_csp_word_src(v: list[Any], sp: list[Any], j: int, off: int) -> int:
    ins = al_at(v, j)
    s = al_at(al_at(sp, 0), j)
    if (not pairp(s)):
        return -1
    elif (al_truthy(member(head(ins), [sym("stur-x"), sym("str-x")])) and al_num_eq(head(s), off)):
        return xav_i1(ins)
    elif (al_eq(head(ins), sym("stp-off")) and al_num_eq(head(s), off)):
        return xav_i1(ins)
    elif (al_eq(head(ins), sym("stp-off")) and al_num_eq(al_wrap((head(s) + 8)), off)):
        return xav_i2(ins)
    else:
        return -1

# True when GPR `r` holds nil at the scrub store after `lo`: scanning back from `j`, a `(movz r 7 0)` comes before any
# instruction other than a store or a frame address computation that names `r`.
# local
def xav_a64_csp_nil_src_p(v: list[Any], j: int, lo: int, r: int) -> bool:
    if (j <= lo):
        return None
    elif al_equal(al_at(v, j), [sym("movz"), r, 7, 0]):
        return True
    elif pairp(xav_a64_csp_store_span(al_at(v, j))):
        return xav_a64_csp_nil_src_p(v, al_wrap((j - 1)), lo, r)
    elif (not al_num_eq((xav_a64_gpr_write_mask(al_at(v, j)) & xav_bit(r)), 0)):
        return None
    else:
        return xav_a64_csp_nil_src_p(v, al_wrap((j - 1)), lo, r)

# Reload index of save entry `e` = `(rg off)` of the `bl` at `k` (run start `s`), or -1 when it is no save/reload pair:
# the word's last store before the call is the save of `rg` and no load reads it before the call, and the first access
# after the call is the reload of `rg`.
# local
def xav_a64_csp_save_reload(v: list[Any], sp: list[Any], k: int, s: int, e: list[Any]) -> int:
    off = nth(1, e)
    si = xav_a64_csp_last_store(sp, al_wrap((k - 1)), s, off)
    ri = (
        xav_a64_csp_first_touch(v, sp, al_wrap((k + 1)), al_len(v), off, True)
        if ((si >= 0) and
            (not (member(e, xav_a64_csp_acc_ents(v, sp, si, None)) is None)) and
            al_truthy(xav_a64_csp_no_load_p(sp, al_wrap((si + 1)), k, off)))
        else -1
    )
    if ((ri >= 0) and (not (member(e, xav_a64_csp_acc_ents(v, sp, ri, True)) is None))):
        return ri
    else:
        return -1

# True when the GC slot `off` reloaded at `ri` is next stored with the nil scrub from `x16` / `x17` (set to nil after the
# call at `k`).
# local
def xav_a64_csp_scrubbed_p(v: list[Any], sp: list[Any], ri: int, off: int, k: int) -> bool:
    sc = xav_a64_csp_first_touch(v, sp, al_wrap((ri + 1)), al_len(v), off, None)
    return (
        (
            lambda r:
                (
                    xav_a64_csp_nil_src_p(v, al_wrap((sc - 1)), k, r)
                    if (al_num_eq(r, 16) or al_num_eq(r, 17))
                    else None
                )
        )(xav_a64_csp_word_src(v, sp, sc, off))
        if (sc >= 0)
        else None
    )

# Class of a plan entry: `fp` for a D register, `val` for a GC slot, `raw` otherwise.
# local
def xav_a64_csp_class(rg: Any, off: int, nn: int) -> str:
    if al_equal(head(rg), "d"):
        return "fp"
    elif al_truthy(xav_a64_csp_in_fp_p(off, nn)):
        return "val"
    else:
        return "raw"

# `(plan . unscrubbed)` of the `bl` at `k`: the save/reload pairs of caller-saved registers in its run (GC slots
# only when scrubbed with nil after the reload) as `(rg class off)`, and the GC slot pairs left unscrubbed.
def xav_a64_csp_recognize(v: list[Any], sp: list[Any], k: int, nn: int) -> Any:
    s = xav_a64_csp_run_start(v, al_wrap((k - 1)))
    ss = xav_list_fold(
        (lambda acc, j: append(xav_a64_csp_acc_ents(v, sp, j, None), acc)),
        None,
        xav_a64_csp_range(s, k, None)
    )
    return xav_list_fold(
        (lambda acc, e: (
            lambda cls:
                (
                    lambda ent:
                        (
                            lambda ri:
                                (acc if (ri < 0) else (cons(cons(ent, head(acc)), tail(acc)) if ((not al_equal(cls, "val")) or al_truthy(xav_a64_csp_scrubbed_p(v, sp, ri, nth(1, e), k))) else cons(head(acc), cons(ent, tail(acc)))))
                        )((-1 if al_truthy(member(ent, head(acc))) else xav_a64_csp_save_reload(v, sp, k, s, e)))
                )([nth(0, e), cls, nth(1, e)])
        )(xav_a64_csp_class(nth(0, e), nth(1, e), nn))),
        cons(None, None),
        ss
    )

# Indices [s, e) as a list.
# local
def xav_a64_csp_range(s: int, e: int, acc: list[Any]) -> list[Any]:
    if (s >= e):
        return reverse(acc)
    else:
        return xav_a64_csp_range(al_wrap((s + 1)), e, cons(s, acc))

# True when the entry lists `a` and `b` hold the same members.
# local
def xav_a64_csp_set_eq_p(a: list[Any], b: list[Any]) -> bool:
    return (
        xav_list_fold(
            (lambda ok, x: (al_bool((not (member(x, b) is None))) if al_truthy(ok) else None)),
            True,
            a
        )
        if al_num_eq(xav_list_len(a), xav_list_len(b))
        else None
    )

# True when `ins` writes plan register `rg`.
# local
def xav_a64_csp_writes_p(ins: list[Any], rg: Any) -> bool:
    if al_equal(head(rg), "x"):
        return al_bool((not al_num_eq((xav_a64_gpr_write_mask(ins) & xav_bit(tail(rg))), 0)))
    else:
        return al_or(
            member(head(ins), [sym("bl"), sym("blr")]),
            lambda: al_bool((not al_num_eq((xav_a64_fp_dest_mask(ins) & xav_bit(tail(rg))), 0)))
        )

# A-CSP-5: between the call at `k` and the reload at `ri`, a saved register (an ABI result register `x0..x7` / `d0..d7`
# included: a result is captured by reading it, never by writing the saved register) is never written, except by the
# far-offset address `sub Xr, x29, #k` of its own `ldr Xr, [Xr]` reload.
# local
def xav_a64_csp_reload_err(v: list[Any], j: int, ri: int, rg: Any) -> str | None:
    if (j >= ri):
        return None
    elif (al_equal(head(rg), "x") and
        al_equal(xav_i2(al_at(v, ri)), tail(rg)) and
        al_truthy(xav_a64_csp_addr_chain_p(v, j, ri, tail(rg)))):
        return None
    elif (al_equal(head(rg), "x") and
        (tail(rg) >= 1) and
        (tail(rg) <= 7) and
        al_equal(al_at(v, j), [sym("csel"), tail(rg), tail(rg), 16, "gt"]) and
        (j > 0) and
        al_eq(head(al_at(v, al_wrap((j - 1)))), sym("ccmp-i"))):
        return xav_a64_csp_reload_err(v, al_wrap((j + 1)), ri, rg)
    elif al_truthy(xav_a64_csp_writes_p(al_at(v, j), rg)):
        return ("@" + str(j) + ": saved " + head(rg) + str(tail(rg)) + " written between the call and its reload")
    else:
        return xav_a64_csp_reload_err(v, al_wrap((j + 1)), ri, rg)

# True when v[j, ri) is the far-offset address chain of register `r` for its reload at `ri`: immediate adds and
# subtracts into `r`, the first from x29, the others from `r`.
# local
def xav_a64_csp_addr_chain_p(v: list[Any], j: int, ri: int, r: int) -> bool:
    if (j >= ri):
        return True
    elif al_truthy((
        lambda ins:
            (
                (al_equal(xav_i1(ins), r) and (al_equal(xav_i2(ins), 29) or al_equal(xav_i2(ins), r)))
                if al_truthy(member(head(ins), [sym("sub-i"), sym("sub-i12"), sym("add-i"), sym("add-i12")]))
                else None
            )
    )(al_at(v, j))):
        return xav_a64_csp_addr_chain_p(v, al_wrap((j + 1)), ri, r)
    else:
        return None

# All per-entry site rules for the plan `ents` of the `bl` at `k` (`nn` the counted slot count): the save area matches
# the class and no saved register is overwritten before its reload.
# local
def xav_a64_csp_site_ents_err(v: list[Any], sp: list[Any], k: int, ents: list[Any], nn: int) -> str | None:
    if (ents is None):
        return None
    else:
        e = head(ents)
        off = nth(2, e)
        val_p = al_equal(nth(1, e), "val")
        s = xav_a64_csp_run_start(v, al_wrap((k - 1)))
        ri = xav_a64_csp_save_reload(v, sp, k, s, [nth(0, e), off])
        area_ok = (
            xav_a64_csp_in_fp_p(off, nn)
            if al_truthy(val_p)
            else al_bool((al_wrap((off + 8)) <= al_wrap((-8 * al_wrap((nn + 1))))))
        )
        re = (
            xav_a64_csp_reload_err(v, al_wrap((k + 1)), ri, nth(0, e))
            if (al_truthy(area_ok) and (ri >= 0))
            else None
        )
        if (not al_truthy(area_ok)):
            return ("plan entry " + str(e) + " save slot does not match its class")
        elif (ri < 0):
            return ("plan entry " + str(e) + " is not saved and reloaded around its call")
        elif (not (re is None)):
            return re
        else:
            return xav_a64_csp_site_ents_err(v, sp, k, tail(ents), nn)

# Normalized `(rg class off)` of a parsed plan entry, or nil when its register name is invalid.
# local
def xav_a64_csp_norm_ent(e: list[Any]) -> Any:
    rg = xav_a64_csp_reg(nth(0, e))
    if (rg is None):
        return None
    else:
        return [rg, xav_a64_csp_atom(nth(1, e)), nth(2, e)]

# Map `idx -> normalized plan` of the claimed sites, or a diagnostic (duplicate index, bad register name).
# local
def xav_a64_csp_sites_map(sites: Any, m: dict[Any, Any]) -> Any:
    if (sites is None):
        return m
    else:
        s = head(sites)
        pl = xav_list_fold(
            (lambda acc, e: (
                "bad"
                if (stringp(acc) or (xav_a64_csp_norm_ent(e) is None))
                else cons(xav_a64_csp_norm_ent(e), acc)
            )),
            None,
            tail(nth(2, s))
        )
        if (nth(1, s) in m):
            return ("duplicate site record at " + str(nth(1, s)))
        elif stringp(pl):
            return ("site " + str(nth(1, s)) + " names an invalid plan register")
        else:
            return xav_a64_csp_sites_map(tail(sites), map_put(m, nth(1, s), (sym("empty") if (pl is None) else pl)))

# True for a call origin whose cold path may carry a cold-safepoint save plan: an allocation slow path `(rt alloc)` or
# an unbound origin (a hot backend call such as a write-barrier `rt_rem_slot` keeps its spilled values in GC slots,
# which are roots, and needs no scrub).
# local
def xav_a64_csp_cold_capable_p(o: Any) -> bool:
    h = xav_a64_csp_head(o)
    return (
        al_equal(h, "none") or
        (al_equal(h, "rt") and (pairp(tail(o)) and al_equal(xav_a64_csp_atom(nth(1, o)), "alloc")))
    )

# local
def xav_a64_csp_sites_loop(v: list[Any], sp: list[Any], i: int, n: int, nn: int, sm: dict[Any, Any], k: int, cm: dict[Any, Any], skip: dict[Any, Any]) -> str | None:
    if (i >= n):
        if al_num_eq(k, al_len(sm)):
            return None
        else:
            return "site record names an instruction that is no bl"
    elif ((not al_eq(head(al_at(v, i)), sym("bl"))) or ((i in skip) and (not (i in sm)))):
        return xav_a64_csp_sites_loop(v, sp, al_wrap((i + 1)), n, nn, sm, k, cm, skip)
    else:
        rr = xav_a64_csp_recognize(v, sp, i, nn)
        rec = head(rr)
        cl0 = al_map_get_or(sm, i, None)
        cl = (None if al_eq(cl0, sym("empty")) else cl0)
        if (pairp(tail(rr)) and
            al_num_eq(nth(2, al_map_get_or(cm, i, [i, [sym("none")], 1])), 1) and
            ((not (cl0 is None)) or
                al_truthy(xav_a64_csp_cold_capable_p(nth(1, al_map_get_or(cm, i, [i, [sym("none")], 1])))))):
            return ("@" + str(i) + ": GC slot saved and reloaded around the call without a nil scrub: " + str(tail(rr)))
        elif ((rec is None) and (cl0 is None)):
            return xav_a64_csp_sites_loop(v, sp, al_wrap((i + 1)), n, nn, sm, k, cm, skip)
        elif (cl0 is None):
            return ("@" + str(i) + ": bl saves and reloads caller-saved registers but has no site record")
        elif al_num_eq(tail(xav_a64_csp_origin(v, i, n)), 0):
            return ("@" + str(i) + ": site record on a noreturn trap call")
        elif (not al_truthy(xav_a64_csp_set_eq_p(cl, rec))):
            return ("@" + str(i) + ": site plan " + str(cl) + " differs from the machine saves and reloads " + str(rec))
        else:
            ee = xav_a64_csp_site_ents_err(v, sp, i, cl, nn)
            if stringp(ee):
                return ("@" + str(i) + ": " + ee)
            else:
                return xav_a64_csp_sites_loop(v, sp, al_wrap((i + 1)), n, nn, sm, al_wrap((k + 1)), cm, skip)

# Set of the call indices whose record is an `(air ...)` origin of an AIR call that is no eligible cold safepoint: an
# ordinary call, whose frame stores and loads around it are spills, not a save plan.
# local
def xav_a64_csp_ordinary(prep: list[Any], af, cm: dict[Any, Any]) -> dict[Any, Any]:
    if (not vecp(af)):
        return {}
    else:
        return al_map_fold((lambda m, j, r: (
            lambda o:
                (
                    map_put(m, j, True)
                    if (al_equal(xav_a64_csp_head(o), "air") and
                        al_num_eq(xav_list_len(o), 4) and
                        al_truthy(fixnump(nth(1, o))) and
                        al_truthy(fixnump(nth(2, o))) and
                        (not al_truthy(xav_a64_csp_eligible_p(prep, af, nth(1, o), nth(2, o)))))
                    else m
                )
        )(nth(1, r))), {}, cm)

# A-CSP-1 eligibility in both directions: a site record on an AIR call is on the main-path call of an eligible one (a
# backend call of an AIR instruction's lowering, such as an `(rt alloc)` slow path, keeps its machine-checked save
# plan), and every eligible AIR call's machine call has a site record.
# local
def xav_a64_csp_elig_err(prep: list[Any], af: list[Any], cm: dict[Any, Any], sm: dict[Any, Any], bound: dict[Any, Any], ov: list[Any]) -> str | None:
    return al_or(
        al_map_fold((lambda acc, j, pl: (
            acc
            if (not (acc is None))
            else (
                lambda rec:
                    (
                        lambda o:
                            (
                                lambda ow:
                                    (None if (al_equal(xav_a64_csp_head(o), "air") and
                                        al_equal(xav_a64_csp_path(nth(3, o)), "main") and
                                        al_truthy(xav_a64_csp_eligible_p(prep, af, nth(1, o), nth(2, o)))) else (("@" + str(j) + ": site record on a call that is no eligible cold safepoint") if al_equal(xav_a64_csp_head(o), "air") else (None if (vecp(ow) or al_eq(ow, sym("any"))) else ("@" + str(j) + ": site record on a call outside every AIR instruction"))))
                            )((al_at(ov, j) if (j < al_len(ov)) else None))
                    )((nth(1, rec) if pairp(rec) else None))
            )(al_map_get_or(cm, j, None))
        )), None, sm),
        lambda: al_map_fold((lambda acc, key, cs: (
            acc
            if (not (acc is None))
            else (
                lambda bid:
                    (
                        lambda idx:
                            (
                                lambda m:
                                    (
                                        ("@" + str(head(m)) + ": eligible cold safepoint call (" + str(bid) + " " + str(idx) + ") has no site record")
                                        if (pairp(m) and al_truthy(xav_a64_csp_eligible_p(prep, af, bid, idx)) and (not (head(m) in sm)))
                                        else None
                                    )
                            )(xav_a64_csp_alist_v("main", cs))
                    )(al_wrap(((key & 65535) - 1)))
            )(al_wrap(((key >> 16) - 1)))
        )), None, bound)
    )

# Map `value name -> (bid idx pos)` of every instruction destination of `af`.
# local
def xav_a64_csp_def_sites(af: list[Any]) -> dict[Any, Any]:
    return xav_list_fold(
        (lambda m, b: head(xav_list_fold(
            (lambda acc, pi: cons(
                head(xav_list_fold(
                    (lambda a, d: cons(map_put(head(a), head(d), [al_at(b, 0), tail(acc), tail(a)]), al_wrap((tail(a) + 1)))),
                    cons(head(acc), 0),
                    nth(0, pi)
                )),
                al_wrap((tail(acc) + 1))
            )),
            cons(m, 0),
            al_at(b, 3)
        ))),
        {},
        al_at(af, 1)
    )

# Diagnostic for one def anchor `(path j res)` of value `nm` at `(bid idx pos)` with location `loc`, or nil: the
# anchor lies in the instruction's range for its path, carries the value's result position, and writes the location
# in a role of the op: an AIR call's result is written by its bound machine call (`x0`, `d0` for an `f64` / `f32`),
# any other result by an instruction writing the register (a backend runtime call of the op's lowering: its `x0`),
# never by the machine call of another AIR call.
# local
def xav_a64_csp_anchor_err(af: list[Any], v: list[Any], ov: list[Any], bound: dict[Any, Any], sp: list[Any], nm: str, ds: list[Any], a: list[Any], loc: str, hm: dict[Any, Any], cm: dict[Any, Any]) -> str | None:
    if al_truthy(xav_a64_csp_dup_anchor_p(a)):
        return xav_a64_csp_dup_anchor_err(af, v, ov, nm, ds, a)
    else:
        return xav_a64_csp_main_anchor_err(af, v, ov, bound, sp, nm, ds, a, loc, hm, cm)

# Diagnostic for a duplicate-range anchor `(dup J POS LOC)` of value `nm` at `(bid idx pos)`, or nil: index J lies in
# a duplicate range of the value's AIR instruction, which is no call or identity copy, result position 0, and writes
# register LOC.
# local
def xav_a64_csp_dup_anchor_err(af: list[Any], v: list[Any], ov: list[Any], nm: str, ds: list[Any], a: list[Any]) -> str | None:
    j = nth(1, a)
    ow = (al_at(ov, j) if ((j >= 0) and (j < al_len(v))) else None)
    pi = xav_a64_csp_air_ins(af, nth(0, ds), nth(1, ds))
    slot = xav_a64_csp_loc_slot(nth(3, a))
    if (not (vecp(ow) and
        al_equal(al_at(ow, 2), "dup") and
        al_num_eq(al_at(ow, 0), nth(0, ds)) and
        al_num_eq(al_at(ow, 1), nth(1, ds)))):
        return ("duplicate def anchor of " + nm + " lies outside the duplicates of its AIR instruction")
    elif ((pi is None) or
        al_truthy(xav_a64_csp_call_op_p(nth(1, pi))) or
        al_truthy(xav_a64_csp_copy_op_p(nth(1, pi))) or
        (not al_num_eq(nth(2, a), 0)) or
        (not al_num_eq(nth(2, ds), 0))):
        return ("duplicate def anchor of " + nm + " on no computed result")
    elif (slot < 0):
        return ("def location " + nth(3, a) + " of " + nm + " is no register")
    elif al_truthy((
        al_bool(al_num_eq((xav_a64_gpr_write_mask(al_at(v, j)) & xav_bit(slot)), 0))
        if (slot < 32)
        else al_bool(al_num_eq((xav_a64_fp_dest_mask(al_at(v, j)) & xav_bit(al_wrap((slot - 32)))), 0))
    )):
        return ("duplicate def anchor of " + nm + " does not write " + nth(3, a))
    else:
        return None

# xav-a64-csp-anchor-err of a main, fast, slow or cold path anchor.
# local
def xav_a64_csp_main_anchor_err(af: list[Any], v: list[Any], ov: list[Any], bound: dict[Any, Any], sp: list[Any], nm: str, ds: list[Any], a: list[Any], loc: str, hm: dict[Any, Any], cm: dict[Any, Any]) -> str | None:
    path = xav_a64_csp_path(nth(0, a))
    j = nth(1, a)
    pi = xav_a64_csp_air_ins(af, nth(0, ds), nth(1, ds))
    op = nth(1, pi)
    slot = xav_a64_csp_loc_slot(loc)
    ow = (al_at(ov, j) if ((j >= 0) and (j < al_len(v))) else None)
    ins = (al_at(v, j) if vecp(ow) else None)
    fp_p = member(al_map_get_or(al_at(af, 3), nm, "val"), ["f64", "f32"])
    if al_truthy(xav_str_starts_with_p(loc, "=")):
        return xav_a64_csp_alias_err(af, v, hm, nm, ds, a, al_sub(loc, 1, al_len(loc)))
    elif (not (vecp(ow) and
        al_num_eq(al_at(ow, 0), nth(0, ds)) and
        al_equal(al_at(ow, 2), path) and
        (al_num_eq(al_at(ow, 1), nth(1, ds)) or
            al_truthy(xav_a64_csp_fused_into_p(hm, v, nth(0, ds), nth(1, ds), al_at(ow, 1)))))):
        return ("def anchor of " + nm + " lies outside the " + path + " range of its AIR instruction")
    elif (not al_num_eq(nth(2, a), nth(2, ds))):
        return ("def anchor of " + nm + " names result position " + str(nth(2, a)))
    elif (slot < 0):
        return ("def location " + loc + " of " + nm + " is no register")
    elif (al_truthy(xav_a64_csp_call_op_p(op)) and al_num_eq(nth(2, ds), 0)):
        if (al_equal(xav_a64_csp_alist_v(path, al_map_get_or(bound, xav_a64_csp_pk(nth(0, ds), nth(1, ds)), None)), cons(j, path)) and
            al_equal(loc, ("d0" if al_truthy(fp_p) else "x0"))):
            return None
        else:
            return ("def of call result " + nm + " is not its machine call writing " + ("d0" if al_truthy(fp_p) else "x0"))
    elif (al_truthy(xav_a64_csp_call_op_p(op)) and
        al_equal(xav_a64_csp_alist_v(path, al_map_get_or(bound, xav_a64_csp_pk(nth(0, ds), nth(1, ds)), None)), cons(j, path))):
        if al_equal(loc, xav_a64_csp_abi_res(nth(0, pi), nth(2, ds), 0, 0, 0)):
            return None
        else:
            return ("def of call result " + nm + " at its call is not its ABI result register")
    elif (al_truthy(member(head(ins), [sym("bl"), sym("blr")])) and
        al_equal(xav_a64_csp_head(nth(1, al_map_get_or(cm, j, [j, [sym("air")], 0]))), "air")):
        return ("def of " + nm + " is bound to the call of another AIR instruction")
    elif (al_truthy(member(head(ins), [sym("bl"), sym("blr")])) and (not al_equal(loc, "x0"))):
        return ("def of " + nm + " at a backend call is not its result x0")
    elif al_truthy((
        al_bool(al_num_eq((xav_a64_gpr_write_mask(ins) & xav_bit(slot)), 0))
        if (slot < 32)
        else al_bool(al_num_eq((xav_a64_fp_dest_mask(ins) & xav_bit(al_wrap((slot - 32)))), 0))
    )):
        return ("def anchor of " + nm + " does not write " + loc)
    else:
        return None

# ABI register of result `pos` of the destinations `ds` (`(name . type)`) of a multi-result call: `x<g>` / `d<f>` with
# `g` / `f` the GPR and FP results before it (from position `i`), "" past the eighth of its class.
# local
def xav_a64_csp_abi_res(ds: list[Any], pos: int, i: int, g: int, f: int) -> str:
    fp_p = (member(tail(head(ds)), ["f64", "f32"]) if pairp(ds) else None)
    if (ds is None):
        return ""
    elif al_num_eq(i, pos):
        if ((f if al_truthy(fp_p) else g) >= 8):
            return ""
        elif al_truthy(fp_p):
            return ("d" + str(f))
        else:
            return ("x" + str(g))
    else:
        return xav_a64_csp_abi_res(tail(ds), pos, al_wrap((i + 1)), (g if al_truthy(fp_p) else al_wrap((g + 1))), (al_wrap((f + 1)) if al_truthy(fp_p) else f))

# True for the one-operand AIR-L identity ops (same-width bit reinterpretations, moves and refinements), whose result
# holds its operand's bits (a load is no identity: it reads memory at its operand).
# local
def xav_a64_csp_copy_op_p(op: str) -> bool:
    return member(op, ["l.val.bits", "l.bits.val", "l.bitcast", "l.mov", "h.refine", "l.ptr.val", "l.val.ptr"])

# True when no instruction of v[s, e) writes a register other than the scratch `x16` / `x17` (stores and compares
# only: RA glue of a copy).
# local
def xav_a64_csp_no_reg_write_p(v: list[Any], s: int, e: int) -> bool:
    if (s >= e):
        return True
    elif al_equal(al_at(v, s), [sym("mov-rr"), 29, 31]):
        return xav_a64_csp_no_reg_write_p(v, al_wrap((s + 1)), e)
    elif (not al_num_eq((xav_a64_gpr_write_mask(al_at(v, s)) & al_wrap((al_wrap((2147483647 - 65536)) - 131072))), 0)):
        return None
    elif (not al_num_eq(xav_a64_fp_dest_mask(al_at(v, s)), 0)):
        return None
    else:
        return xav_a64_csp_no_reg_write_p(v, al_wrap((s + 1)), e)

# Diagnostic for a copy binding `(main -1 0)` / `=SRC` of value `nm` at `(bid idx pos)`, or nil: an identity AIR
# instruction (xav-a64-csp-copy-op-p, or `l.fix.word` of a tag-0 word) whose range writes no register and whose only
# operand is `src` (the result shares its operand's token).
# local
def xav_a64_csp_alias_err(af: list[Any], v: list[Any], hm: dict[Any, Any], nm: str, ds: list[Any], a: list[Any], src: str) -> str | None:
    pi = xav_a64_csp_air_ins(af, nth(0, ds), nth(1, ds))
    h = al_map_get_or(hm, xav_a64_csp_pk(nth(0, ds), nth(1, ds)), None)
    op = nth(1, pi)
    if (al_num_eq(nth(1, a), -1) and
        al_num_eq(nth(2, a), 0) and
        pairp(h) and
        al_truthy(xav_a64_csp_no_reg_write_p(v, nth(0, h), nth(1, h))) and
        al_equal(xav_a64_csp_uses(pi, None), [src]) and
        (al_truthy(xav_a64_csp_copy_op_p(op)) or
            (al_equal(op, "l.fix.word") and al_truthy(xav_air_clauses_has_attr_p(nth(3, pi), "tag0"))))):
        return None
    else:
        return ("copy binding of " + nm + " to " + src + " is no codeless identity instruction")

# True when AIR instruction `(bid, idx)` has a hot range of no code (empty, or its block's label only) and `i2` is the
# nearest instruction of its block with code after it or before it (the neighbour its lowering was merged into).
# local
def xav_a64_csp_fused_into_p(hm: dict[Any, Any], v: list[Any], bid: int, idx: int, i2: int) -> bool:
    h = al_map_get_or(hm, xav_a64_csp_pk(bid, idx), None)
    return (
        (
            al_or(
                (xav_a64_csp_nocode_between_p(hm, v, bid, al_wrap((idx + 1)), i2) if (i2 > idx) else None),
                lambda: (xav_a64_csp_nocode_between_p(hm, v, bid, al_wrap((i2 + 1)), idx) if (i2 < idx) else None)
            )
            if al_truthy(xav_a64_csp_nocode_p(v, nth(0, h), nth(1, h)))
            else None
        )
        if pairp(h)
        else None
    )

# True when v[s, e) holds no instruction but labels.
# local
def xav_a64_csp_nocode_p(v: list[Any], s: int, e: int) -> bool:
    if (s >= e):
        return True
    elif (not al_eq(head(al_at(v, s)), sym("lbl"))):
        return None
    else:
        return xav_a64_csp_nocode_p(v, al_wrap((s + 1)), e)

# True when the hot ranges of instructions [i, k) of block `bid` hold no code (xav-a64-csp-nocode-p).
# local
def xav_a64_csp_nocode_between_p(hm: dict[Any, Any], v: list[Any], bid: int, i: int, k: int) -> bool:
    if (i >= k):
        return True
    elif al_truthy((
        lambda h:
            (pairp(h) and al_bool((not al_truthy(xav_a64_csp_nocode_p(v, nth(0, h), nth(1, h))))))
    )(al_map_get_or(hm, xav_a64_csp_pk(bid, i), None))):
        return None
    else:
        return xav_a64_csp_nocode_between_p(hm, v, bid, al_wrap((i + 1)), k)

# True when the hot ranges of instructions [i, k) of block `bid` are all empty.
# local
def xav_a64_csp_empty_between_p(hm: dict[Any, Any], bid: int, i: int, k: int) -> bool:
    if (i >= k):
        return True
    elif al_truthy((
        lambda h:
            (pairp(h) and al_bool((nth(0, h) < nth(1, h))))
    )(al_map_get_or(hm, xav_a64_csp_pk(bid, i), None))):
        return None
    else:
        return xav_a64_csp_empty_between_p(hm, bid, al_wrap((i + 1)), k)

# A-CSP-0 def check: `(values err defmap aliases)` with `defmap` mapping each anchor index to its `(name . slot)` writes
# (and -2 to the parameter register map of xav-a64-csp-param-locs); every record names an AIR value once, every anchor
# checks (xav-a64-csp-anchor-err) and no two values share an anchor.
# local
def xav_a64_csp_defs_check(af: list[Any], v: list[Any], ov: list[Any], bound: dict[Any, Any], sp: list[Any], ds0: list[Any], hm: dict[Any, Any], cm: dict[Any, Any]) -> tuple[str | None, dict[Any, Any], dict[Any, Any]]:
    dsites = xav_a64_csp_def_sites(af)
    prm_p = (lambda d: al_equal(nth(1, d), [[sym("main"), -2, 0]]))
    ds = xav_list_fold((lambda a, d: (a if al_truthy(prm_p(d)) else append(a, [d]))), None, ds0)
    pl = xav_a64_csp_param_locs(af, xav_list_fold((lambda a, d: (cons(d, a) if al_truthy(prm_p(d)) else a)), None, ds0))
    r = ([pl, {}] if stringp(pl) else xav_a64_csp_defs_fold(af, v, ov, bound, sp, ds, dsites, hm, cm))
    return (nth(0, r), (nth(1, r) if stringp(pl) else map_put(nth(1, r), -2, pl)), xav_list_fold(
        (lambda m, d: (
            map_put(m, nth(0, d), al_sub((nth(2, d)), 1, al_len(nth(2, d))))
            if al_truthy(xav_str_starts_with_p(nth(2, d), "="))
            else m
        )),
        {},
        ds
    ))

# Map `parameter -> register slot` of the block-parameter records `ps` (`(NAME ((main -2 0)) LOC)`: the register a block
# parameter takes at its block's entry), or a diagnostic (no block parameter of `af`, a duplicate, no register).
# local
def xav_a64_csp_param_locs(af: list[Any], ps: list[Any]) -> Any:
    all = xav_list_fold(
        (lambda m, b: xav_list_fold((lambda m2, p: map_put(m2, head(p), True)), m, al_at(b, 2))),
        {},
        al_at(af, 1)
    )
    return xav_list_fold(
        (lambda acc, d: (acc if stringp(acc) else (("parameter record names no block parameter: " + nth(0, d)) if (not (nth(0, d) in all)) else (("duplicate parameter record of " + nth(0, d)) if (nth(0, d) in acc) else (("parameter location " + nth(2, d) + " of " + nth(0, d) + " is no register") if al_num_eq(xav_a64_csp_param_loc_slot(nth(2, d)), -1) else map_put(acc, nth(0, d), xav_a64_csp_param_loc_slot(nth(2, d)))))))),
        {},
        ps
    )

# Fold of xav-a64-csp-defs-check over the def records `ds`: `(err defmap seen)`.
# local
def xav_a64_csp_defs_fold(af: list[Any], v: list[Any], ov: list[Any], bound: dict[Any, Any], sp: list[Any], ds: list[Any], dsites: dict[Any, Any], hm: dict[Any, Any], cm: dict[Any, Any]) -> list[Any]:
    return xav_list_fold(
        (lambda acc, d: (
            lambda err, dm, seen:
                (acc if (not (err is None)) else ([("duplicate def record of " + nth(0, d)), dm, seen] if (nth(0, d) in seen) else ([("def record names no AIR-L value: " + nth(0, d)), dm, seen] if (not (nth(0, d) in dsites)) else (
                    lambda ae:
                        ([ae, dm, seen] if (not (ae is None)) else ([("two values share the def anchor of " + nth(0, d)), dm, seen] if ((not al_truthy(xav_str_starts_with_p(nth(2, d), "="))) and
                            al_truthy(xav_list_fold(
                                (lambda acc2, a: (
                                    acc2
                                    if al_truthy(acc2)
                                    else xav_list_fold(
                                        (lambda x, w: (
                                            x
                                            if al_truthy(x)
                                            else al_equal(nth(1, w), xav_a64_csp_loc_slot(xav_a64_csp_anchor_loc(a, nth(2, d))))
                                        )),
                                        None,
                                        al_map_get_or(dm, nth(1, a), None)
                                    )
                                )),
                                None,
                                nth(1, d)
                            ))) else [
                            None,
                            (
                                dm
                                if al_truthy(xav_str_starts_with_p(nth(2, d), "="))
                                else xav_list_fold(
                                    (lambda m, a: map_put(m, nth(1, a), cons(
                                        [
                                            nth(0, d),
                                            xav_a64_csp_loc_slot(xav_a64_csp_anchor_loc(a, nth(2, d))),
                                            al_or(
                                                xav_a64_csp_dup_anchor_p(a),
                                                lambda: xav_a64_csp_in_own_p(hm, dsites.get(nth(0, d)), nth(1, a))
                                            )
                                        ],
                                        al_map_get_or(m, nth(1, a), None)
                                    ))),
                                    dm,
                                    nth(1, d)
                                )
                            ),
                            map_put(seen, nth(0, d), True)
                        ]))
                )(xav_list_fold(
                        (lambda e, a: (
                            xav_a64_csp_anchor_err(af, v, ov, bound, sp, nth(0, d), dsites.get(nth(0, d)), a, nth(2, d), hm, cm)
                            if (e is None)
                            else e
                        )),
                        None,
                        nth(1, d)
                    )))))
        )(nth(0, acc), nth(1, acc), nth(2, acc))),
        [None, {}, {}],
        ds
    )

# Watch map `j -> ((r1 . names) | (avail . names) ...)` of the site calls `sites` (`(j bid idx held)`, `held` the names
# some register or frame word holds just before the call): no `ptr` or vector live across the call and every `val` of
# `L(c)` rooted (xav-a64-csp-r1-err), and every value of `L(c)` held before the call and every result of the call still
# available after the call, at every later instruction of the call's block that reads it and,
# when it is live out, where the call's straight-line run ends or at the block's terminator, or after the block's last
# instruction when the terminator has no code of its own (key `-2 - j`, checked once instruction `j` ran) (A-CSP-5: a
# missing or wrong reload, or a reload overwriting a result before its capture, loses a token).
# local
def xav_a64_csp_watches(af: list[Any], li: list[Any], hm: dict[Any, Any], cm_cold: dict[Any, Any], sites: list[Any], w: dict[Any, Any], al: dict[Any, Any], v: list[Any], cs: dict[Any, Any], gcs: dict[Any, Any]) -> dict[Any, Any]:
    if (sites is None):
        return w
    else:
        s = head(sites)
        j = nth(0, s)
        bid = nth(1, s)
        idx = nth(2, s)
        la = xav_a64_csp_live_across(af, li, bid, idx)
        lc0 = xav_list_fold(
            (lambda a, nm: (a if (nm in cs) else cons(xav_a64_csp_root(al, nm, 16), a))),
            None,
            la
        )
        lty = xav_list_fold(
            (lambda m, nm: (
                m
                if (nm in cs)
                else (
                    lambda r:
                        (
                            lambda ty:
                                (m if al_equal(al_map_get_or(m, r, ""), "val") else map_put(m, r, ty))
                        )((
                                "i64"
                                if al_truthy(member(al_map_get_or(gcs, r, None), [sym("b1"), sym("tag0")]))
                                else al_map_get_or(al_at(af, 3), nm, "val")
                            ))
                )(xav_a64_csp_root(al, nm, 16))
            )),
            {},
            la
        )
        lc = xav_list_fold((lambda a, nm: (cons(nm, a) if (nm in nth(3, s)) else a)), None, lc0)
        pi = xav_a64_csp_air_ins(af, bid, idx)
        res = (
            xav_list_fold((lambda a, d: cons(xav_a64_csp_root(al, head(d), 16), a)), None, nth(0, pi))
            if al_truthy(xav_a64_csp_call_op_p(nth(1, pi)))
            else None
        )
        ni = al_len(al_at(al_at(al_at(af, 10), bid), 6))
        w1 = map_put(w, j, cons(
            cons(sym("r1"), al_map_fold((lambda a, nm, ty: cons(cons(nm, ty), a)), None, lty)),
            al_map_get_or(w, j, None)
        ))
        tr = al_map_get_or(hm, xav_a64_csp_pk(bid, ni), None)
        lt = xav_a64_csp_live_before(af, li, bid, al_wrap((ni - 1)))
        lco = xav_list_fold(
            (lambda a, nm: (cons(nm, a) if al_truthy(xav_a64_csp_live_root_p(lt, al, nm)) else a)),
            None,
            append(res, lc)
        )
        tj0 = (-1 if (not pairp(tr)) else (nth(0, tr) if (nth(0, tr) < nth(1, tr)) else al_wrap((xav_a64_csp_blk_last_end(hm, bid, ni, -1) - 1))))
        cut = xav_a64_csp_first_cut(v, al_wrap((j + 1)), tj0)
        lbl_cut_p = (
            (al_bool((cut >= 0)) and al_eq(head(al_at(v, cut)), sym("lbl"))) or
            (al_bool((cut < 0)) and (al_bool((tj0 > j)) and al_eq(head(al_at(v, tj0)), sym("lbl"))))
        )
        tj = (al_wrap((cut - 1)) if ((cut >= 0) and al_eq(head(al_at(v, cut)), sym("lbl"))) else (cut if (cut >= 0) else (al_wrap((tj0 - 1)) if al_truthy(lbl_cut_p) else tj0)))
        post_p = (
            lbl_cut_p
            if al_truthy(lbl_cut_p)
            else (al_bool((cut < 0)) and (pairp(tr) and al_bool((nth(0, tr) >= nth(1, tr)))))
        )
        wk = (al_wrap((-2 - tj)) if al_truthy(post_p) else tj)
        w2 = (
            map_put(w1, wk, cons(cons(sym("avail"), lco), al_map_get_or(w1, wk, None)))
            if ((tj > j) or (al_truthy(post_p) and al_num_eq(tj, j)))
            else w1
        )
        iv = al_at(al_at(al_at(af, 10), bid), 6)
        w3 = xav_a64_csp_cold_watch(v, cm_cold, bid, idx, j, lc, res, lco, iv, ni, al, w2)
        return xav_a64_csp_watches(af, li, hm, cm_cold, tail(sites), xav_a64_csp_blk_watches(
            iv,
            al_wrap((idx + 1)),
            ni,
            hm,
            bid,
            idx,
            j,
            tj,
            al,
            xav_a64_csp_set_of(append(res, lc)),
            w3
        ), al, v, cs, gcs)

# Watch point of a use at position `u` of block `bid` (hot range start `s0`) after the call at `j` (position `idx`):
# `s0` when the use's range has code, else the start of the nearest earlier position's non-empty range after `j` (its
# lowering merged into that code, which may read the value first), else `s0`.
# local
def xav_a64_csp_use_point(hm: dict[Any, Any], bid: int, u: int, idx: int, j: int, s0: int) -> int:
    h = al_map_get_or(hm, xav_a64_csp_pk(bid, u), None)
    if (pairp(h) and (nth(0, h) < nth(1, h))):
        if (nth(0, h) > j):
            return nth(0, h)
        else:
            return s0
    elif (u <= al_wrap((idx + 1))):
        return s0
    else:
        p = xav_a64_csp_use_point(hm, bid, al_wrap((u - 1)), idx, j, s0)
        if (p > j):
            return p
        else:
            return s0

# Set of the constant values of `af`: `h.const` results and the one-operand identities of no variable (a constant `f64`
# bit pattern), whose words the collector never moves, so they need no root and the register allocator rebuilds them at
# their uses.
# local
def xav_a64_csp_consts(af: list[Any]) -> dict[Any, Any]:
    return xav_list_fold(
        (lambda m, b: xav_list_fold(
            (lambda m2, pi: (
                lambda ds:
                    (
                        map_put(m2, head(head(ds)), xav_a64_csp_const_word(pi))
                        if (pairp(ds) and
                            (tail(ds) is None) and
                            pairp(head(ds)) and
                            (xav_a64_csp_uses(pi, None) is None) and
                            (al_equal(nth(1, pi), "h.const") or al_truthy(xav_a64_csp_copy_op_p(nth(1, pi)))))
                        else m2
                    )
            )(nth(0, pi))),
            m,
            al_at(b, 3)
        )),
        {},
        al_at(af, 1)
    )

# Set of the value names state `st` holds (a register or frame word with its strong or weak token), nil: none.
# local
def xav_a64_csp_held_names(st) -> dict[Any, Any]:
    if (not vecp(st)):
        return {}
    else:
        add = (lambda m, x: xav_list_fold((lambda m2, nm: map_put(m2, nm, True)), m, xav_a64_csp_tnames(x)))
        return al_map_fold((lambda m, k, x: add(m, x)), xav_list_fold((lambda m, r: add(m, al_at(st, r))), {}, xav_a64_csp_all_slots(63, None)), al_at(st, 64))

# Index of the first instruction of v[i, e) that ends a site scan (xav-a64-csp-site-cut-p), or -1: where the straight
# line after a site call leaves it (code a pass duplicated after the call stays inside its owner's range).
# local
def xav_a64_csp_first_cut(v: list[Any], i: int, e: int) -> int:
    if (i >= e):
        return -1
    elif al_truthy(xav_a64_csp_site_cut_p(al_at(v, i))):
        return i
    else:
        return xav_a64_csp_first_cut(v, al_wrap((i + 1)), e)

# End of the last non-empty hot range of block `bid` among its positions [0, i] (`best`: the largest so far), or -1.
# local
def xav_a64_csp_blk_last_end(hm: dict[Any, Any], bid: int, i: int, best: int) -> int:
    if (i < 0):
        return best
    else:
        h = al_map_get_or(hm, xav_a64_csp_pk(bid, i), None)
        return xav_a64_csp_blk_last_end(hm, bid, al_wrap((i - 1)), (nth(1, h) if (pairp(h) and (nth(0, h) < nth(1, h)) and (nth(1, h) > best)) else best))

# `(vec af ranges)` of the imap section `im` under prepared module `prep`: the bound AIR function (nil for an AIR-free
# dump or an `a64-aead-hw` leaf) and the range entries, or a diagnostic string.
# local
def xav_a64_csp_bind_fn(prep: list[Any], im: Any, ds: Any) -> Any:
    fnf = (nth(1, im) if pairp(tail(im)) else None)
    named = (
        pairp(fnf) and
        (al_equal(xav_a64_csp_head(fnf), "fn") and al_bool(al_num_eq(xav_list_len(fnf), 2)))
    )
    nm = (xav_a64_csp_atom(nth(1, fnf)) if al_truthy(named) else "")
    af = (al_map_get_or(al_at(prep, 2), nm, None) if al_truthy(named) else None)
    if (al_at(prep, 1) is None):
        if ((tail(im) is None) and (ds is None)):
            return [None, None]
        else:
            return "imap/def bindings in a dump without AIR-L"
    elif (not al_truthy(named)):
        return "csp-v1 imap does not name its AIR-L function"
    elif (af is None):
        return ("csp-v1 imap names no AIR-L function of the dump: " + nm)
    elif al_truthy(xav_air_list_has_id_p(al_at(af, 5), "a64-aead-hw")):
        if ((tail(tail(im)) is None) and (ds is None)):
            return [None, None]
        else:
            return "an a64-aead-hw leaf carries no AIR binding"
    else:
        return [af, tail(tail(im))]

# Diagnostic for the `(ev 1 ...)` element `ev` of entry `fent` over machine vector `v` (prepared module `prep`), or nil
# when every csp-v1 record checks.
def xav_a64_csp_check_ev(prep: list[Any], fent: list[Any], ev: Any, v: list[Any]) -> str | None:
    sec = (
        xav_a64_csp_find_sec(tail(tail(ev)), None)
        if (pairp(ev) and (xav_list_len(ev) >= 3))
        else "malformed evidence"
    )
    ok_shape = (
        (
            (
                (
                    (
                        al_bool((nth(1, sec) >= 0)) and
                        (
                            al_bool((nth(2, sec) >= -1)) and
                            (
                                al_equal(xav_a64_csp_head(nth(3, sec)), "imap") and
                                (
                                    al_equal(xav_a64_csp_head(nth(4, sec)), "def") and
                                    (al_equal(nth(5, sec), [sym("use")]) and al_equal(xav_a64_csp_head(nth(6, sec)), "calls"))
                                )
                            )
                        )
                    )
                    if al_truthy(fixnump(nth(2, sec)))
                    else None
                )
                if al_truthy(fixnump(nth(1, sec)))
                else None
            )
            if (xav_list_len(sec) >= 7)
            else None
        )
        if pairp(sec)
        else None
    )
    if stringp(sec):
        return sec
    elif (not al_truthy(ok_shape)):
        return "malformed (csp-v1 N PEND (imap ...) (def ...) (use) (calls ...) site ...) section"
    elif (not (xav_a64_csp_calls_shape_err(tail(nth(6, sec))) is None)):
        return xav_a64_csp_calls_shape_err(tail(nth(6, sec)))
    elif (not (xav_a64_csp_sites_shape_err(xav_a64_csp_drop(sec, 7)) is None)):
        return xav_a64_csp_sites_shape_err(xav_a64_csp_drop(sec, 7))
    elif (not (xav_a64_csp_def_shape_err(tail(nth(4, sec))) is None)):
        return xav_a64_csp_def_shape_err(tail(nth(4, sec)))
    else:
        bf = xav_a64_csp_bind_fn(prep, nth(3, sec), tail(nth(4, sec)))
        if stringp(bf):
            return bf
        elif (not (xav_a64_csp_imap_shape_err(al_at(bf, 1)) is None)):
            return xav_a64_csp_imap_shape_err(al_at(bf, 1))
        else:
            return xav_a64_csp_check_body(prep, fent, sec, al_at(bf, 0), al_at(bf, 1), v)

# Frame, binding and call checks of a well-formed csp-v1 section `sec` bound to `af` (nil: AIR-free).
# local
def xav_a64_csp_check_body(prep: list[Any], fent: list[Any], sec: list[Any], af, es: list[Any], v: list[Any]) -> str | None:
    n = al_len(v)
    nn = nth(1, sec)
    fr = xav_a64_csp_frame(v)
    cm = xav_a64_csp_calls_map(tail(nth(6, sec)), {})
    sm = xav_a64_csp_sites_map(xav_a64_csp_drop(sec, 7), {})
    if (not (al_num_eq(head(fr), nn) and al_num_eq(tail(fr), nth(2, sec)))):
        return ("csp-v1 frame (N " + str(nn) + ", PEND " + str(nth(2, sec)) + ") differs from the prologue (N " + str(head(fr)) + ", PEND " + str(tail(fr)) + ")")
    elif ((nn > 0) and (not al_equal(nth(1, fent), nn))):
        return ("csp-v1 N " + str(nn) + " differs from the entry's counted slots " + str(nth(1, fent)))
    elif stringp(cm):
        return cm
    elif stringp(sm):
        return sm
    elif (af is None):
        return xav_a64_csp_check_full(prep, None, v, cm, sm, None, tail(nth(4, sec)), nn, fent)
    else:
        e1, b = xav_a64_csp_imap_check(es, af, v)
        if (not (e1 is None)):
            return e1
        else:
            return xav_a64_csp_check_full(prep, af, v, cm, sm, b, tail(nth(4, sec)), nn, fent)

# Call inventory, eligibility, def anchors and the site and token checks of an entry (`af` nil: AIR-free). Every
# AIR-bearing function takes the full binding (no binding-free fallback): an imap, call or def record the machine code
# does not match is a rejection.
# local
def xav_a64_csp_check_full(prep: list[Any], af, v: list[Any], cm: dict[Any, Any], sm: dict[Any, Any], b, ds: list[Any], nn: int, fent: list[Any]) -> str | None:
    n = al_len(v)
    ov = (al_at(b, 0) if vecp(b) else vec(*(xav_a64_csp_nils(n, None))))
    e2, bound = xav_a64_csp_calls_loop(prep, af, v, 0, n, cm, ov, 0, {})
    sp = xav_a64_csp_spans(v, 0, n, None, None, None, None)
    e2m = (
        xav_a64_csp_missing_calls(prep, af, v, al_at(b, 1), al_at(b, 2), bound, 0)
        if ((e2 is None) and vecp(af))
        else None
    )
    if (not (e2 is None)):
        return e2
    elif (not (e2m is None)):
        return e2m
    elif (vecp(af) and al_truthy(xav_a64_csp_elig_err(prep, af, cm, sm, bound, ov))):
        return xav_a64_csp_elig_err(prep, af, cm, sm, bound, ov)
    elif al_truthy(xav_a64_csp_sites_loop(v, sp, 0, n, nn, sm, 0, cm, xav_a64_csp_ordinary(prep, af, cm))):
        return xav_a64_csp_sites_loop(v, sp, 0, n, nn, sm, 0, cm, xav_a64_csp_ordinary(prep, af, cm))
    elif (af is None):
        return xav_a64_csp_tokens(prep, None, v, cm, sm, None, {}, {}, nn, fent, sp, {})
    else:
        e3, dm, al = xav_a64_csp_defs_check(af, v, ov, bound, sp, ds, al_at(b, 1), cm)
        if (not (e3 is None)):
            return e3
        else:
            return xav_a64_csp_tokens(prep, af, v, cm, sm, b, bound, dm, nn, fent, sp, al)

# Map `j -> raw roots` over the safepoint calls of `cm` with an AIR owner in `ov`: the identity-class roots (`eqv`)
# whose members live across the owner's instruction are all raw (an `l.val.bits` copy of a `val`, no `val` member) or
# whose class is pointer-free anywhere (a `b1` or a fixnum, mapped to `b1` in the GC names `gcs`): the call leaves
# their words alone (xav-a64-csp-stale).
# local
def xav_a64_csp_raw_roots(af: list[Any], cm: dict[Any, Any], ov: list[Any], eqv: dict[Any, Any], gcs: dict[Any, Any]) -> dict[Any, Any]:
    li = xav_a64_csp_live_in(af)
    pf = al_map_fold((lambda a, nm, ty: (
        map_put(a, nm, True)
        if al_truthy(member(al_map_get_or(gcs, xav_a64_csp_root(eqv, nm, 16), None), [sym("b1"), sym("tag0")]))
        else a
    )), {}, al_at(af, 3))
    return al_map_fold((lambda m, j, r: (
        lambda ow:
            (
                (
                    lambda ty:
                        map_put(m, j, al_map_fold((lambda a, rt, t2: (
                            a
                            if (al_equal(t2, "val") and
                                (not al_truthy(member(al_map_get_or(gcs, rt, None), [sym("b1"), sym("tag0")]))))
                            else map_put(a, rt, True)
                        )), pf, ty))
                )(xav_list_fold(
                        (lambda t1, nm: (
                            lambda rt:
                                (
                                    t1
                                    if al_equal(al_map_get_or(t1, rt, ""), "val")
                                    else map_put(t1, rt, al_map_get_or(al_at(af, 3), nm, "val"))
                                )
                        )(xav_a64_csp_root(eqv, nm, 16))),
                        {},
                        xav_a64_csp_live_across(af, li, al_at(ow, 0), al_at(ow, 1))
                    ))
                if (vecp(ow) and al_num_eq(nth(2, r), 1))
                else m
            )
    )((al_at(ov, j) if ((j >= 0) and (j < al_len(ov))) else None))), {}, cm)

# Spec list `((v . root) ...)` / `((k . word) ...)` for one `l.select` arm `arg`, or `'skip` for non-scalar constants.
# local
def xav_a64_csp_lsel_arm_specs(arg, eqv: dict[Any, Any], consts: dict[Any, Any]) -> Any:
    if (arg is None):
        return [cons(sym("k"), 7)]
    elif al_eq(arg, True):
        return [cons(sym("k"), 15)]
    elif symbolp(arg):
        v = xav_a64_csp_atom(arg)
        r = xav_a64_csp_root(eqv, v, 16)
        if (v in consts):
            cw = consts.get(v)
            if al_truthy(fixnump(cw)):
                return [cons(sym("v"), r), cons(sym("k"), cw)]
            else:
                return sym("skip")
        else:
            return [cons(sym("v"), r)]
    elif (pairp(arg) and al_equal(xav_a64_csp_head(arg), "i") and al_truthy(fixnump(nth(1, arg)))):
        return [cons(sym("k"), al_wrap((nth(1, arg) << 3)))]
    else:
        return sym("skip")

# Map `root -> arm-specs` for heap-pointer `val`-typed `l.select` instructions in `af` with trackable arm operands.
# local
def xav_a64_csp_lsel_map(af: list[Any], eqv: dict[Any, Any], gcs: dict[Any, Any], consts: dict[Any, Any]) -> dict[Any, Any]:
    return xav_list_fold(
        (lambda m, b: xav_list_fold(
            (lambda m2, pi: (
                lambda ds, args:
                    (
                        (
                            lambda rt:
                                (
                                    m2
                                    if (not al_truthy(member(al_map_get_or(gcs, rt, None), [True, sym("tag0")])))
                                    else (
                                        lambda s1, s2:
                                            (m2 if (al_eq(s1, sym("skip")) or al_eq(s2, sym("skip"))) else map_put(m2, rt, append(s1, s2)))
                                    )(xav_a64_csp_lsel_arm_specs(nth(1, args), eqv, consts), xav_a64_csp_lsel_arm_specs(nth(2, args), eqv, consts))
                                )
                        )(xav_a64_csp_root(eqv, head(head(ds)), 16))
                        if (al_equal(nth(1, pi), "l.select") and
                            pairp(ds) and
                            (tail(ds) is None) and
                            al_num_eq(xav_list_len(args), 3))
                        else m2
                    )
            )(nth(0, pi), nth(2, pi))),
            m,
            al_at(b, 3)
        )),
        {},
        al_at(af, 1)
    )

# Refine `r` (and unmodified inputs of a preceding `orr-r`, skipping pure stores) to tag0, honoring GPR write mask `wr`.
# local
def xav_a64_csp_refine_tag0_pair_wr(st: list[Any], v: list[Any], ps: int, idx: int, r: int, wr: int, gcs: dict[Any, Any]) -> list[Any]:
    s1 = xav_a64_csp_refine_tag0(st, r, gcs)
    j0 = (
        al_wrap((idx - 2))
        if ((idx > al_wrap((ps + 1))) and
            al_truthy(member(head(al_at(v, al_wrap((idx - 1)))), [sym("stur-x"), sym("str-x"), sym("stp-off")])))
        else al_wrap((idx - 1))
    )
    if (j0 >= ps):
        p2 = al_at(v, j0)
        if (al_eq(head(p2), sym("orr-r")) and
            al_equal(xav_i1(p2), r) and
            al_truthy(fixnump(xav_i2(p2))) and
            al_truthy(fixnump(xav_i3(p2)))):
            a = xav_i2(p2)
            b = xav_i3(p2)
            s2 = (
                xav_a64_csp_refine_tag0(s1, a, gcs)
                if ((a >= 0) and (a < 31) and al_num_eq((wr & xav_bit(a)), 0))
                else s1
            )
            if ((b >= 0) and (b < 31) and al_num_eq((wr & xav_bit(b)), 0)):
                return xav_a64_csp_refine_tag0(s2, b, gcs)
            else:
                return s2
        else:
            return s1
    else:
        return s1

# Scan backward in basic block `v[ps, idx]` for `(and-bm r src 0 2)` defining `r` before a zero-branch on `r`,
# tracking GPRs written after the candidate in `wr` (stopping on calls or any other write to `r`); if found and
# `src` was not overwritten in `(idx, branch)`, refine `src` (and unmodified `orr-r` inputs) to `tag0`.
# local
def xav_a64_csp_refine_and_bm_zero(st: list[Any], v: list[Any], ps: int, idx: int, r: int, wr: int, gcs: dict[Any, Any]) -> list[Any]:
    if ((idx < ps) or (r < 0) or (r >= 31)):
        return st
    else:
        ins = al_at(v, idx)
        op = head(ins)
        if al_truthy(member(op, [sym("bl"), sym("blr"), sym("hvc"), sym("smc"), sym("svc")])):
            return st
        elif (al_eq(op, sym("and-bm")) and
            al_equal(xav_i1(ins), r) and
            al_truthy(fixnump(xav_i2(ins))) and
            al_equal(xav_i3(ins), 0) and
            al_equal(xav_i4(ins), 2)):
            src = xav_i2(ins)
            if ((src >= 0) and (src < 31) and al_num_eq((wr & xav_bit(src)), 0)):
                return xav_a64_csp_refine_tag0_pair_wr(st, v, ps, idx, src, wr, gcs)
            else:
                return st
        else:
            wm = xav_a64_gpr_write_mask(ins)
            if (not al_num_eq((wm & xav_bit(r)), 0)):
                return st
            else:
                return xav_a64_csp_refine_and_bm_zero(st, v, ps, al_wrap((idx - 1)), r, (wr | wm), gcs)

# Token abstract interpretation entry point (A-CSP-2..6) for one entry.
# local
def xav_a64_csp_tokens(prep: list[Any], af, v: list[Any], cm: dict[Any, Any], sm: dict[Any, Any], b, bound: dict[Any, Any], dm: dict[Any, Any], nn: int, fent: list[Any], sp: list[Any], al: dict[Any, Any]) -> str | None:
    n = al_len(v)
    ov = (al_at(b, 0) if vecp(b) else vec(*(xav_a64_csp_nils(n, None))))
    cfg = xav_a64_csp_cfg(v, (nth(5, fent) if (xav_list_len(fent) >= 6) else None))
    nb = al_len(al_at(cfg, 0))
    facts = al_map_fold((lambda m, j, r: map_put(m, j, xav_a64_csp_call_fact(af, r))), {}, cm)
    eqv = xav_a64_csp_eqv(af, al)
    gcs = xav_a64_csp_gc_names(eqv, af, al_at(prep, 7))
    consts = (xav_a64_csp_consts(af) if vecp(af) else {})
    cdm0 = xav_a64_csp_canon_defs((map_del(dm, -2) if (-2 in dm) else dm), eqv)
    cdm = (xav_a64_csp_dup_val_defs(af, v, ov, eqv, cdm0, 0, n) if vecp(af) else cdm0)
    smap = (xav_a64_csp_lsel_map(af, eqv, gcs, consts) if vecp(af) else {})
    cx0 = [
        cdm,
        facts,
        (al_at(af, 3) if vecp(af) else None),
        nn,
        {},
        (xav_a64_csp_raw_roots(af, cm, ov, eqv, gcs) if vecp(af) else {}),
        gcs,
        smap
    ]
    li = (xav_a64_csp_live_in(af) if vecp(af) else None)
    ax = [
        af,
        (xav_a64_csp_param_ren(al_at(af, 4), 0, 0, None, eqv) if vecp(af) else None),
        ov,
        eqv,
        (al_at(b, 1) if vecp(b) else {}),
        v,
        al_map_get_or(dm, -2, {}),
        (xav_a64_csp_param_tc(al_at(af, 4), 0, 0, 0, None, eqv) if vecp(af) else None),
        gcs,
        consts,
        li
    ]
    bstart = (xav_a64_csp_dup_starts(ov, 1, n, xav_a64_csp_bstarts(af, al_at(b, 1))) if vecp(b) else {})
    fx0 = xav_a64_csp_fix(v, cfg, cx0, ax, bstart, [0], {}, {}, xav_a64_csp_fix_sweeps())
    sg = (xav_a64_csp_move_names(v, cfg, al_at(fx0, 0), cx0, ax, bstart) if vecp(fx0) else {})
    cx = (cx0 if al_num_eq(al_len(sg), 0) else map_put(cx0, 4, sg))
    fx = (
        fx0
        if al_num_eq(al_len(sg), 0)
        else xav_a64_csp_fix(v, cfg, cx, ax, bstart, [0], {}, {}, xav_a64_csp_fix_sweeps())
    )
    sites = (
        al_map_fold((lambda acc, j, r: (
            lambda ow:
                (
                    cons(
                        [
                            j,
                            al_at(ow, 0),
                            al_at(ow, 1),
                            xav_a64_csp_held_names(xav_a64_csp_state_at(v, cfg, al_at(fx, 0), cx, ax, bstart, j))
                        ],
                        acc
                    )
                    if (vecp(ow) and al_num_eq(nth(2, r), 1))
                    else acc
                )
        )(al_at(ov, j))), None, cm)
        if vecp(fx)
        else None
    )
    watch = (
        xav_a64_csp_watches(af, li, al_at(b, 1), al_at(b, 2), sites, {}, eqv, v, al_at(ax, 9), gcs)
        if vecp(af)
        else {}
    )
    k = [nn, xav_a64_csp_pro_map(v, 0, n, None, -1, -1), v, cx, watch]
    if (not vecp(fx)):
        return "the token fixpoint does not converge"
    else:
        return xav_a64_csp_check_blks(v, cfg, al_at(fx, 0), cx, ax, bstart, [
            nn,
            al_at(k, 1),
            v,
            al_at(cx, 2),
            watch,
            (al_at(ax, 8) if vecp(af) else {}),
            al_at(ax, 6),
            (
                xav_list_fold((lambda m, p: map_put(m, xav_a64_csp_root(eqv, head(p), 16), True)), {}, al_at(af, 4))
                if vecp(af)
                else {}
            )
        ], 0, nb)

# Fresh-word names `J -> ((fresh . token) ...)` from the def anchors on register moves and frame reloads (first
# fixpoint `ins`): the fresh word `(i . n)` an anchored copy copies is the anchored value's word wherever it flows (its instruction `J = n / 64`
# computes it), so the second fixpoint names it where `J` writes it (xav-a64-csp-step).
# local
def xav_a64_csp_move_names(v: list[Any], cfg: list[Any], ins: list[Any], cx: list[Any], ax: list[Any], bstart: dict[Any, Any]) -> dict[Any, Any]:
    return al_map_fold((lambda m, j, ws: (
        lambda op:
            (
                lambda st:
                    (
                        lambda t0:
                            (
                                (
                                    lambda jj:
                                        map_put(m, jj, cons(cons(t0, head(head(ws))), al_map_get_or(m, jj, None)))
                                )((tail(t0) >> 6))
                                if (pairp(t0) and al_eq(head(t0), sym("i")) and pairp(ws))
                                else m
                            )
                    )((
                            None
                            if (st is None)
                            else xav_a64_csp_copy_src(st, al_at(v, j), (head(tail(head(ws))) if pairp(ws) else -1))
                        ))
            )((
                    xav_a64_csp_state_at(v, cfg, ins, cx, ax, bstart, j)
                    if al_truthy(member(
                        op,
                        [
                            sym("mov-rr"),
                            sym("fmov-dd"),
                            sym("v-mov"),
                            sym("fmov-xd"),
                            sym("fmov-dx"),
                            sym("ldur-x"),
                            sym("ldr-x"),
                            sym("ldur-d"),
                            sym("ldr-d")
                        ]
                    ))
                    else None
                ))
    )(head(al_at(v, j)))), {}, al_at(cx, 0))

# The state just before instruction `j` (its block's fixpoint in-state run up to `j`), or nil when unreached.
# local
def xav_a64_csp_state_at(v: list[Any], cfg: list[Any], ins: list[Any], cx: list[Any], ax: list[Any], bstart: dict[Any, Any], j: int) -> Any:
    b = al_at(al_at(cfg, 2), j)
    s0 = (None if (b is None) else al_at(ins, b))
    if (s0 is None):
        return None
    else:
        return xav_a64_csp_run_blk(v, al_at(al_at(cfg, 0), b), j, s0, cx, ax, bstart, al_at(al_at(cfg, 0), b))

# Mark `call`/`call.u`/`call.rt` destination lanes `dsts[i]` whose lane `i < 8` is proven fixnum in `air-fix` / `rt-fix` as `tag0`.
# local
def xav_a64_csp_call_tag0(eqv: dict[Any, Any], dsts: list[Any], i: int, cm: int, m: dict[Any, Any]) -> dict[Any, Any]:
    if ((not pairp(dsts)) or (i >= 8) or al_num_eq(cm, 0)):
        return m
    else:
        d = head(dsts)
        hit = (
            pairp(d) and
            (
                stringp(head(d)) and
                (al_equal(tail(d), "val") and al_bool((not al_num_eq((cm & xav_bit(i)), 0))))
            )
        )
        return xav_a64_csp_call_tag0(eqv, tail(dsts), al_wrap((i + 1)), cm, (map_put(m, xav_a64_csp_root(eqv, head(d), 16), sym("tag0")) if al_truthy(hit) else m))

# GC-safe value names of xav-a64-csp-gc-safe-p: the `val` identity-class roots (xav-a64-csp-val-roots), every `b1`
# value (0, or 1: a tag-1 word into page 0, outside every heap; mapped to `b1`) and the root of every class holding an
# `l.fix.word` of a tag-0 word, a verified-GFP fixnum call result (`air-fix`), or a declared fixnum (xav-a64-csp-fix-names).
# local
def xav_a64_csp_gc_names(eqv: dict[Any, Any], af, air_fix: dict[Any, Any]) -> dict[Any, Any]:
    if vecp(af):
        return xav_a64_csp_tag0_prop(
            af,
            eqv,
            xav_a64_csp_entry_fix_names(
                af,
                eqv,
                0,
                16,
                xav_list_fold(
                    (lambda m, b: xav_list_fold(
                        (lambda m2, pi: (
                            lambda op, dsts:
                                (map_put(m2, xav_a64_csp_root(eqv, head(head(dsts)), 16), sym("tag0")) if (pairp(dsts) and
                                    pairp(head(dsts)) and
                                    ((al_equal(op, "l.fix.word") and al_truthy(xav_air_clauses_has_attr_p(nth(3, pi), "tag0"))) or
                                        al_truthy(xav_a64_csp_air_tag0_p(pi)))) else ((
                                    lambda cm:
                                        (xav_a64_csp_call_tag0(eqv, dsts, 0, cm, m2) if (cm > 0) else m2)
                                )(al_map_get_or(air_fix, xav_a64_csp_callee(nth(2, pi)), 0)) if (pairp(dsts) and al_truthy(member(op, ["call", "call.u"]))) else (xav_a64_csp_call_tag0(eqv, dsts, 0, 1, m2) if (pairp(dsts) and
                                    al_equal(op, "call.rt") and
                                    al_truthy(xav_a64_gc_rt_fix_ret_p(xav_a64_csp_callee(nth(2, pi))))) else m2)))
                        )(nth(1, pi), nth(0, pi))),
                        m,
                        al_at(b, 3)
                    )),
                    al_map_fold((lambda m, nm, x: map_put(m, xav_a64_csp_root(eqv, nm, 16), sym("tag0"))), al_map_fold((lambda m, nm, ty: (map_put(m, nm, sym("b1")) if al_equal(ty, "b1") else m)), xav_a64_csp_val_roots(eqv, al_at(af, 3)), al_at(af, 3)), al_at(af, 11)),
                    al_at(af, 1)
                )
            ),
            3
        )
    else:
        return {}

# Token names a GC slot may hold: the identity-class root (xav-a64-csp-eqv) of every `val`-typed value (an
# `l.fix.word` of a tag-0 word or a re-typing copy reuses its operand's bits).
# local
def xav_a64_csp_val_roots(eqv: dict[Any, Any], vt) -> dict[Any, Any]:
    if mapp(vt):
        return al_map_fold((lambda m, nm, ty: (map_put(m, xav_a64_csp_root(eqv, nm, 16), True) if al_equal(ty, "val") else m)), {}, vt)
    else:
        return {}

# Identity classes of `af`: every destination of a one-operand identity instruction (xav-a64-csp-copy-op-p, or
# `l.fix.word` of a tag-0 word) maps to its operand, extended with the producer's copy bindings `al`; a value's
# class root (xav-a64-csp-root) names its token.
# local
def xav_a64_csp_eqv(af, al: dict[Any, Any]) -> dict[Any, Any]:
    if (not vecp(af)):
        return al
    else:
        return xav_list_fold(
            (lambda m, b: xav_list_fold(
                (lambda m2, pi: (
                    lambda vs:
                        (
                            map_put(m2, head(head(nth(0, pi))), head(vs))
                            if (pairp(nth(0, pi)) and
                                (tail(nth(0, pi)) is None) and
                                al_num_eq(xav_list_len(vs), 1) and
                                (al_truthy(xav_a64_csp_copy_op_p(nth(1, pi))) or
                                    (al_equal(nth(1, pi), "l.fix.word") and
                                        al_truthy(xav_air_clauses_has_attr_p(nth(3, pi), "tag0")))))
                            else m2
                        )
                )(xav_a64_csp_uses(pi, None))),
                m,
                al_at(b, 3)
            )),
            al,
            al_at(af, 1)
        )

# Def map `dm` (`j -> ((name slot strong-p) ...)`) as the token writes `j -> ((token slot . root-p) ...)`: `(v . ROOT)` for an
# anchor inside its instruction's own range, the weak `(w . ROOT)` for one in a neighbour its lowering merged into (a
# weak token proves availability but carries no type), ROOT the name's identity-class root.
# local
def xav_a64_csp_canon_defs(dm: dict[Any, Any], eqv: dict[Any, Any]) -> dict[Any, Any]:
    return al_map_fold((lambda m, j, ws: map_put(m, j, xav_list_fold(
        (lambda a, w: cons(
            cons(
                cons((sym("v") if al_truthy(nth(2, w)) else sym("w")), xav_a64_csp_root(eqv, nth(0, w), 16)),
                cons(nth(1, w), al_equal(xav_a64_csp_root(eqv, nth(0, w), 16), nth(0, w)))
            ),
            a
        )),
        None,
        ws
    ))), {}, dm)

# True when anchor index `j` lies inside the own hot range of the AIR position `ds` = `(bid idx pos)` and the next
# position of the block has code of its own (an empty next range means a two-instruction fusion whose code, owned by
# this position, computes the next instruction's result: the binding is then weak).
# local
def xav_a64_csp_in_own_p(hm: dict[Any, Any], ds: list[Any], j: int) -> bool:
    h = al_map_get_or(hm, xav_a64_csp_pk(nth(0, ds), nth(1, ds)), None)
    h2 = al_map_get_or(hm, xav_a64_csp_pk(nth(0, ds), al_wrap((nth(1, ds) + 1))), None)
    return (
        pairp(h) and
        (
            al_bool((j >= nth(0, h))) and
            (al_bool((j < nth(1, h))) and al_bool((not (pairp(h2) and al_num_eq(nth(0, h2), nth(1, h2))))))
        )
    )

# True when some value of the live set `live` has `nm` as its alias root.
# local
def xav_a64_csp_live_root_p(live: dict[Any, Any], al: dict[Any, Any], nm: str) -> bool:
    return al_map_fold((lambda acc, k, x: (acc if al_truthy(acc) else al_equal(xav_a64_csp_root(al, k, 16), nm))), None, live)

# `(g f sp-p)` call fact of call record `r`: result registers kept fresh (one GPR and one FP result for a single-result
# AIR call, all eight of each otherwise) and whether the call is a safepoint.
# local
def xav_a64_csp_call_fact(af, r: list[Any]) -> list[Any]:
    o = nth(1, r)
    if (vecp(af) and al_equal(xav_a64_csp_head(o), "air")):
        pi = xav_a64_csp_air_ins(af, nth(1, o), nth(2, o))
        if (pairp(pi) and (xav_list_len(nth(0, pi)) <= 1)):
            return [1, 1, al_bool(al_num_eq(nth(2, r), 1))]
        else:
            return [8, 8, al_bool(al_num_eq(nth(2, r), 1))]
    else:
        return [8, 8, al_bool(al_num_eq(nth(2, r), 1))]

# Root of value name `nm` through the alias map `al` (at most 16 steps).
# local
def xav_a64_csp_root(al: dict[Any, Any], nm: str, k: int) -> str:
    if ((k <= 0) or (not (nm in al))):
        return nm
    else:
        return xav_a64_csp_root(al, al.get(nm), al_wrap((k - 1)))

# `m` with the start of every duplicate run of the owners ov[j, n) (an instruction owned by a `dup` range whose
# predecessor is no duplicate of the same block) mapped to its block: control entering the copy enters that block (its
# edge renames apply there, a pass placed the copy after other code without a label).
# local
def xav_a64_csp_dup_starts(ov: list[Any], j: int, n: int, m: dict[Any, Any]) -> dict[Any, Any]:
    if (j >= n):
        return m
    else:
        o = al_at(ov, j)
        p = al_at(ov, al_wrap((j - 1)))
        return xav_a64_csp_dup_starts(ov, al_wrap((j + 1)), n, (
            map_put(m, j, al_at(o, 0))
            if (vecp(o) and
                al_equal(al_at(o, 2), "dup") and
                (not (vecp(p) and al_equal(al_at(p, 2), "dup") and al_num_eq(al_at(p, 0), al_at(o, 0)))) and
                (not (j in m)))
            else m
        ))

# Map `index -> bid` of the start of every AIR block whose hot ranges hold code (the rename points of the token pass).
# local
def xav_a64_csp_bstarts(af: list[Any], hm: dict[Any, Any]) -> dict[Any, Any]:
    return xav_list_fold(
        (lambda m, b: (
            lambda bid:
                (
                    lambda h0:
                        (
                            lambda ht:
                                (
                                    map_put(m, nth(0, h0), bid)
                                    if (pairp(h0) and pairp(ht) and (nth(0, h0) < nth(1, ht)) and (not (nth(0, h0) in m)))
                                    else m
                                )
                        )(al_map_get_or(hm, xav_a64_csp_pk(bid, al_len(al_at(b, 6))), None))
                )(al_map_get_or(hm, xav_a64_csp_pk(bid, 0), None))
        )(al_at(b, 0))),
        {},
        al_at(af, 1)
    )

# Check one verified AArch64 MIR entry `fent` (instruction vector `imap`, liveness CFG `cfg` or nil) against the cold
# safepoint rules under the prepared dump module `lmod` (xav-a64-csp-prep): (values ok msg). A `-v2` dump rejects an
# entry without its 7th evidence element before this shard runs, and a `-v1` dump reaches it only with `--legacy-dump`.
def xav_a64_csp_check(fent: list[Any], imap, cfg, lmod) -> tuple[bool, str]:
    if (not al_num_eq(xav_list_len(fent), 7)):
        return (True, "OK")
    else:
        prep = (
            lmod
            if (vecp(lmod) and (al_len(lmod) > 1) and al_eq(al_at(lmod, 0), sym("csp-prep")))
            else xav_a64_csp_prep(lmod, None, None)
        )
        ev = nth(6, fent)
        if (al_truthy(al_at(prep, 4)) and
            pairp(ev) and
            (xav_list_len(ev) >= 3) and
            al_equal(xav_a64_csp_find_sec(tail(tail(ev)), None), "evidence lacks its (csp-v1 ...) section")):
            return (True, "OK")
        else:
            err = xav_a64_csp_check_ev(prep, fent, ev, (imap if vecp(imap) else vec(*(nth(4, fent)))))
            if (err is None):
                return (True, "OK")
            else:
                return (None, (str(nth(0, fent)) + ": [A-CSP] " + err))

# Lexicographical `<` on two strings for canonical 2-way Tier-2 phi tokens.
# local
def xav_t2_phi_lt_loop(a: str, b: str, i: int, na: int, nb: int) -> bool:
    if (i >= na):
        return al_bool((na < nb))
    elif (i >= nb):
        return None
    else:
        ca = al_at(a, i)
        cb = al_at(b, i)
        if (ca < cb):
            return True
        elif (ca > cb):
            return None
        else:
            return xav_t2_phi_lt_loop(a, b, al_wrap((i + 1)), na, nb)

# True when `tok` is a non-nested Tier-2 base token (`param:*` or `call:*`) eligible for 2-way loop-phi joining.
def xav_t2_phi_base_p(tok) -> bool:
    return (
        al_or(xav_str_starts_with_p(tok, "param:"), lambda: xav_str_starts_with_p(tok, "call:"))
        if stringp(tok)
        else None
    )

# True when canonical 2-way `"(phi A B)"` token `phi` contains exact constituent `base`.
def xav_t2_phi_has_p(phi: str, base: str) -> bool:
    pre = ("(phi " + base + " ")
    suf = (" " + base + ")")
    return al_or(
        xav_str_starts_with_p(phi, pre),
        lambda: (
            string_eq_at(phi, al_wrap((al_len(phi) - al_len(suf))), suf)
            if (al_len(phi) >= al_len(suf))
            else None
        )
    )

# True when `ld1` is `"(load (phi ...) OFF)"` and `ld2` is `"(load BASE OFF)"` with the same `OFF` and `BASE` in `phi`.
# local
def xav_t2_load_phi_sub_p(ld1: str, ld2: str) -> bool:
    if (al_truthy(xav_str_starts_with_p(ld1, "(load (phi ")) and
        al_truthy(xav_str_starts_with_p(ld2, "(load "))):
        p1 = string_find(ld1, ") ", 11)
        p2 = string_find(ld2, " ", 6)
        return (
            (
                (
                    (
                        lambda phi, base:
                            (xav_t2_phi_has_p(phi, base) if al_truthy(xav_t2_phi_base_p(base)) else None)
                    )(al_sub(ld1, 6, al_wrap((p1 + 1))), al_sub(ld2, 6, p2))
                    if al_equal(al_sub(ld1, al_wrap((p1 + 2)), al_len(ld1)), al_sub(ld2, al_wrap((p2 + 1)), al_len(ld2)))
                    else None
                )
                if (p2 > 6)
                else None
            )
            if (p1 > 11)
            else None
        )
    else:
        return None

# Finite-height (height 3) semilattice meet of two Tier-2 tokens: equal, 2-way `"(phi A B)"` of base tokens,
# monotone `(load BASE OFF) <= (load (phi A B) OFF)` subsumption, or nil.
def xav_t2_phi_meet(va, vb):
    if ((not stringp(va)) or (not stringp(vb))):
        return None
    elif al_equal(va, vb):
        return va
    elif (al_truthy(xav_t2_phi_base_p(va)) and al_truthy(xav_t2_phi_base_p(vb))):
        if al_truthy(xav_t2_phi_lt_loop(vb, va, 0, al_len(vb), al_len(va))):
            return ("(phi " + vb + " " + va + ")")
        else:
            return ("(phi " + va + " " + vb + ")")
    elif (al_truthy(xav_str_starts_with_p(va, "(phi ")) and
        al_truthy(xav_t2_phi_base_p(vb)) and
        al_truthy(xav_t2_phi_has_p(va, vb))):
        return va
    elif (al_truthy(xav_str_starts_with_p(vb, "(phi ")) and
        al_truthy(xav_t2_phi_base_p(va)) and
        al_truthy(xav_t2_phi_has_p(vb, va))):
        return vb
    elif al_truthy(xav_t2_load_phi_sub_p(va, vb)):
        return va
    elif al_truthy(xav_t2_load_phi_sub_p(vb, va)):
        return vb
    else:
        return None

# True when `k` is a Tier-2 register/spill value key (`g:*`, `f:*`, `m:*`, or `tc:*`).
def xav_t2_val_key_p(k) -> bool:
    return (
        al_or(
            xav_str_starts_with_p(k, "g:"),
            lambda: al_or(
                xav_str_starts_with_p(k, "f:"),
                lambda: al_or(xav_str_starts_with_p(k, "m:"), lambda: xav_str_starts_with_p(k, "tc:"))
            )
        )
        if stringp(k)
        else None
    )

# True when any value slot in `m` holds token `tok`.
# local
def xav_t2_tmap_has_tok_p(ks, m, tok: str) -> bool:
    if (not pairp(ks)):
        return None
    elif (al_truthy(xav_t2_val_key_p(head(ks))) and al_equal(m.get(head(ks)), tok)):
        return True
    else:
        return xav_t2_tmap_has_tok_p(tail(ks), m, tok)

# True when neither `m1` nor `m2` already carries `phi` in a heap-dirty state (without `"pc:<phi>"`).
def xav_t2_phi_can_mint_p(m1, m2, phi: str) -> bool:
    pk = ("pc:" + phi)
    return (
        al_bool((not ((not (pk in m1)) and al_truthy(xav_t2_tmap_has_tok_p(map_keys(m1), m1, phi))))) and
        al_bool((not ((not (pk in m2)) and al_truthy(xav_t2_tmap_has_tok_p(map_keys(m2), m2, phi)))))
    )

# Drop any value slot in `tmap` whose token contains `sub` (invalidating prior-iteration copies of a loop call result).
def xav_t2_drop_tok_sub(ks, sub: str, tmap):
    if (not pairp(ks)):
        return tmap
    else:
        k = head(ks)
        if (al_truthy(xav_t2_val_key_p(k)) and
            stringp(tmap.get(k)) and
            (string_find(tmap.get(k), sub, 0) >= 0)):
            return xav_t2_drop_tok_sub(tail(ks), sub, map_del(tmap, k))
        else:
            return xav_t2_drop_tok_sub(tail(ks), sub, tmap)

# Remove `"hclean"` and all `"pc:*"` per-phi heap-clean epoch markers from `tmap` on any heap write.
def xav_t2_drop_hclean(tmap):
    return xav_t2_drop_pc_loop(map_keys(tmap), map_del(tmap, "hclean"))

# Tail loop dropping every `"pc:*"` key from `tmap`.
# local
def xav_t2_drop_pc_loop(ks, tmap):
    if (not pairp(ks)):
        return tmap
    else:
        k = head(ks)
        return xav_t2_drop_pc_loop(tail(ks), (map_del(tmap, k) if (stringp(k) and al_truthy(xav_str_starts_with_p(k, "pc:"))) else tmap))

# Meet two per-callee single-site sets (`nil < site-id < "!"`), returning updated map `acc`.
def xav_t2_us_meet(m1, m2):
    s1 = al_map_fold((lambda acc, k, v1: (
        (
            lambda v2:
                map_put(acc, k, (v1 if (al_equal(v1, v2) and (not al_equal(v1, "!"))) else "!"))
        )(m2.get(k))
        if (k in m2)
        else map_put(acc, k, v1)
    )), {}, m1)
    return al_map_fold((lambda acc, k, v2: (acc if (k in s1) else map_put(acc, k, v2))), s1, m2)

# True when two `us` maps have identical keys and equal values.
# local
def xav_t2_us_eq_p(ks, m1, m2) -> bool:
    if (not pairp(ks)):
        return True
    elif ((head(ks) in m2) and al_equal(m1.get(head(ks)), m2.get(head(ks)))):
        return xav_t2_us_eq_p(tail(ks), m1, m2)
    else:
        return None

# Step single-site call map `us` across one AIR-L block body `forms` in block `bnm` from statement index `i`.
# local
def xav_t2_air_us_body(forms, bnm: str, i: int, us):
    if (not pairp(forms)):
        return us
    else:
        f = head(forms)
        is_eq = (pairp(f) and (al_equal(xav_air_id(head(f)), "=") and al_bool((xav_list_len(f) >= 3))))
        rhs = (nth(2, f) if al_truthy(is_eq) else f)
        op = (xav_air_id(head(rhs)) if pairp(rhs) else "")
        if ((al_equal(op, "call") or al_equal(op, "call.dir") or al_equal(op, "l.call.dir")) and
            (xav_list_len(rhs) >= 2)):
            c0 = nth(1, rhs)
            cn = (xav_air_id(nth(1, c0)) if (pairp(c0) and (xav_list_len(c0) >= 2) and al_equal(xav_air_id(head(c0)), "sym")) else (xav_air_id(c0) if (not pairp(c0)) else None))
            sid = (bnm + ":" + str(i))
            us1 = (
                (
                    lambda pv:
                        map_put(us, cn, (sid if (pv is None) else (sid if al_equal(pv, sid) else "!")))
                )(al_map_get_or(us, cn, None))
                if (stringp(cn) and (al_len(cn) > 0))
                else us
            )
            return xav_t2_air_us_body(tail(forms), bnm, al_wrap((i + 1)), us1)
        else:
            return xav_t2_air_us_body(tail(forms), bnm, al_wrap((i + 1)), us)

# Compute per-AIR-block entry single-site call map (`bnm -> (map cname -> site-id | "!")`) via CFG fixpoint.
def xav_t2_air_us_fix(entry, bmap, succs_fn):
    if (entry is None):
        return {}
    else:
        return xav_t2_air_us_wl(bmap, map_put({}, entry, {}), [entry], succs_fn, al_wrap((32 * al_wrap((2 + al_len(bmap))))))

# Worklist loop for `xav-t2-air-us-fix`.
# local
def xav_t2_air_us_wl(bmap, in_m, wl, succs_fn, steps: int):
    if ((not pairp(wl)) or (steps <= 0)):
        return in_m
    else:
        b = head(wl)
        body = al_map_get_or(bmap, b, None)
        if (not pairp(body)):
            return xav_t2_air_us_wl(bmap, in_m, tail(wl), succs_fn, al_wrap((steps - 1)))
        else:
            out_us = xav_t2_air_us_body(body, b, 0, al_map_get_or(in_m, b, {}))
            succs = succs_fn(head(reverse(body)))
            in1, wl1 = xav_t2_air_us_succs(succs, out_us, in_m, tail(wl))
            return xav_t2_air_us_wl(bmap, in1, wl1, succs_fn, al_wrap((steps - 1)))

# Propagate `out-us` into CFG successors `succs`, returning `(values in-m wl)`.
# local
def xav_t2_air_us_succs(succs, out_us, in_m, wl):
    if (not pairp(succs)):
        return (in_m, wl)
    else:
        s = head(succs)
        if (not (s in in_m)):
            return xav_t2_air_us_succs(tail(succs), out_us, map_put(in_m, s, out_us), cons(s, wl))
        else:
            old = in_m.get(s)
            nv = xav_t2_us_meet(old, out_us)
            if (not (al_num_eq(al_len(nv), al_len(old)) and al_truthy(xav_t2_us_eq_p(map_keys(nv), nv, old)))):
                return xav_t2_air_us_succs(tail(succs), out_us, map_put(in_m, s, nv), cons(s, wl))
            else:
                return xav_t2_air_us_succs(tail(succs), out_us, in_m, wl)

# True when `k` is a per-callee single-site tracker key `"us:<cname>"`.
def xav_t2_us_key_p(k) -> bool:
    return (xav_str_starts_with_p(k, "us:") if stringp(k) else None)

# Copy one-sided `"us:*"` keys from `m2` into `acc` during `xav-t2-tmap-meet`.
def xav_t2_tmap_meet_us2(ks, m1, m2, acc):
    if (not pairp(ks)):
        return acc
    else:
        k = head(ks)
        return xav_t2_tmap_meet_us2(tail(ks), m1, m2, (map_put(acc, k, m2.get(k)) if (al_truthy(xav_t2_us_key_p(k)) and (not (k in m1))) else acc))

# Build per-block seed map (`bnm -> (map phi-tok -> t)`) for blocks defining `(phi ...)` block parameters.
# local
def xav_t2_air_pc_seeds(bks, bparams, air_toks, acc):
    if (not pairp(bks)):
        return acc
    else:
        b = head(bks)
        s = xav_list_fold(
            (lambda m, pn: (
                lambda tk:
                    (map_put(m, tk, True) if (stringp(tk) and al_truthy(xav_str_starts_with_p(tk, "(phi "))) else m)
            )(al_map_get_or(air_toks, pn, None))),
            {},
            bparams.get(b)
        )
        return xav_t2_air_pc_seeds(tail(bks), bparams, air_toks, (map_put(acc, b, s) if (al_len(s) > 0) else acc))

# Intersect two `phi-tok -> t` sets and union with block seed `sd`.
# local
def xav_t2_pc_meet_seed(m1, m2, sd):
    inter = al_map_fold((lambda acc, k, _v: (map_put(acc, k, True) if (k in m2) else acc)), {}, m1)
    return al_map_fold((lambda acc, k, _v: map_put(acc, k, True)), inter, sd)

# Compute per-AIR-block entry clean phi-token set `bnm -> (map phi-tok -> t)` via fixed-point intersection.
def xav_t2_air_pc_fix(entry, bmap, bparams, air_toks, writes_fn, succs_fn):
    seeds = xav_t2_air_pc_seeds(map_keys(bparams), bparams, air_toks, {})
    if ((entry is None) or al_num_eq(al_len(seeds), 0)):
        return {}
    else:
        return xav_t2_air_pc_wl(bmap, seeds, map_put({}, entry, al_map_get_or(seeds, entry, {})), [entry], writes_fn, succs_fn, al_wrap((32 * al_wrap((2 + al_len(bmap))))))

# Worklist loop for `xav-t2-air-pc-fix`.
# local
def xav_t2_air_pc_wl(bmap, seeds, in_m, wl, writes_fn, succs_fn, steps: int):
    if ((not pairp(wl)) or (steps <= 0)):
        return in_m
    else:
        b = head(wl)
        body = al_map_get_or(bmap, b, None)
        if (not pairp(body)):
            return xav_t2_air_pc_wl(bmap, seeds, in_m, tail(wl), writes_fn, succs_fn, al_wrap((steps - 1)))
        else:
            out_pc = ({} if al_truthy(writes_fn(body)) else al_map_get_or(in_m, b, {}))
            succs = succs_fn(head(reverse(body)))
            in1, wl1 = xav_t2_air_pc_succs(succs, out_pc, seeds, in_m, tail(wl))
            return xav_t2_air_pc_wl(bmap, seeds, in1, wl1, writes_fn, succs_fn, al_wrap((steps - 1)))

# Propagate `out-pc` into CFG successors `succs`, returning `(values in-m wl)`.
# local
def xav_t2_air_pc_succs(succs, out_pc, seeds, in_m, wl):
    if (not pairp(succs)):
        return (in_m, wl)
    else:
        s = head(succs)
        sd = al_map_get_or(seeds, s, {})
        if (not (s in in_m)):
            nv = al_map_fold((lambda acc, k, _v: map_put(acc, k, True)), out_pc, sd)
            return xav_t2_air_pc_succs(tail(succs), out_pc, seeds, map_put(in_m, s, nv), cons(s, wl))
        else:
            old = in_m.get(s)
            nv = xav_t2_pc_meet_seed(old, out_pc, sd)
            if (al_len(nv) < al_len(old)):
                return xav_t2_air_pc_succs(tail(succs), out_pc, seeds, map_put(in_m, s, nv), cons(s, wl))
            else:
                return xav_t2_air_pc_succs(tail(succs), out_pc, seeds, in_m, wl)

